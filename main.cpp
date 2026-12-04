#define UNICODE
#define _UNICODE
#ifndef NOMINMAX
#define NOMINMAX 1
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <mmsystem.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <unordered_map>
#include <condition_variable>

#include "src_cpp/Common.hpp"
#include "src_cpp/Renderer3D.hpp"
#include "src_cpp/Models.hpp"
#include "src_cpp/Audio.hpp"
#include "src_cpp/Unit.hpp"
#include "src_cpp/UI.hpp"
#include "src_cpp/TomeOfLore.hpp"
#include "src_cpp/MainMenu.hpp"
#include "src_cpp/UpgradeManager.hpp"
#include "src_cpp/SkinShop.hpp"
#include "src_cpp/UpgradeMenu.hpp"
#include "src_cpp/Casino.hpp"
#include "src_cpp/StoryDialogue.hpp"
#include "src_cpp/StoryArchive.hpp"
#include "src_cpp/VladNeneCutscene.hpp"
#include "src_cpp/Stage11IntroCutscene.hpp"
#include "src_cpp/CampaignMap.hpp"
#include "src_cpp/GameManager.hpp"
#include "src_cpp/Minigame.hpp"
#include "src_cpp/AccountManager.hpp"

using namespace MedievalTD;

// Global Application State
static HWND g_hWnd = NULL;
static HDC g_hDC = NULL;
static HGLRC g_hRC = NULL;
static int g_windowWidth = 1280;
static int g_windowHeight = 720;
static bool g_running = true;

static GameScreen g_currentScreen = GameScreen::MainMenu;
static GameManager g_game;
static MainMenuView g_mainMenu;
static CampaignMapView g_campaignMap;
static TomeOfLoreView g_tomeOfLore;
static UpgradeManager g_upgrades;
static AccountManager g_accounts;
static UpgradeMenuView g_upgradeMenu;
namespace MedievalTD {
    SkinManager g_skins;
}
static SkinShopView g_skinShop;
static CasinoView g_casino;
static StoryDialogueView g_storyDialogue;
static StoryArchiveView g_storyArchive;
static VladNeneCutsceneView g_vladNeneCutscene;
static Stage11IntroCutsceneView g_stage11Cutscene;
static bool g_storyReplayFromArchive = false;
static bool g_cutsceneReplayFromArchive = false;
static bool g_stage11CutsceneReplayFromArchive = false;
static MinigameSelectView g_minigameSelect;
static BarrelRollMinigame g_barrelRollMinigame;
static BoneSniperMinigame g_sniperDrillMinigame;
static RoyalMinigameArcade g_arcadeMinigame;

static float g_cameraOrbitAngle = 0.0f;
static float g_globalTime = 0.0f;
static float g_autoSaveTimer = 0.0f;
static float g_autoSaveToastTimer = 0.0f;
static float g_autoSaveToastCooldown = 0.0f;
static bool g_battlePauseMenuOpen = false;
static GameScreen g_tomeReturnScreen = GameScreen::MainMenu;
static GameScreen g_minigameReturnScreen = GameScreen::MainMenu;

// Startup Loading Screen & 10-Player Co-op Session State
static CoopManager g_coop;
static int g_loadingStage = 0;
static float g_loadingProgress = 0.0f;
static float g_loadingVisualProgress = 0.0f;
static float g_loadingTimer = 0.0f;
static std::string g_loadingStatusText = "AWAKENING ROYAL CITADEL ENGINE...";
static float g_coopSyncTimer = 0.0f;
static bool g_menuSnapshotCacheDirty = true;
static float g_menuSnapshotPollTimer = 0.0f;
static std::string g_cachedResumeLabel;

// Non-blocking background save worker: commits 0.01s autosave buffers atomically without stalling OpenGL FPS
struct AsyncSaveWorker {
    std::mutex mtx;
    std::condition_variable cv;
    bool running = false;
    bool hasPendingMain = false;
    bool hasPendingBattle = false;
    std::string pendingMainPath;
    std::string pendingBattlePath;
    std::vector<uint8_t> pendingMain;
    std::vector<uint8_t> pendingBattle;
    std::thread worker;

    void start() {
        if (running) return;
        running = true;
        worker = std::thread([this]() {
            std::vector<uint8_t> localMain;
            std::vector<uint8_t> localBattle;
            std::string localMainPath;
            std::string localBattlePath;
            while (true) {
                bool writeM = false, writeB = false;
                {
                    std::unique_lock<std::mutex> lk(mtx);
                    cv.wait(lk, [&]() { return !running || hasPendingMain || hasPendingBattle; });
                    if (!running && !hasPendingMain && !hasPendingBattle) break;
                    if (hasPendingMain) {
                        localMain.swap(pendingMain);
                        localMainPath = pendingMainPath;
                        hasPendingMain = false;
                        writeM = true;
                    }
                    if (hasPendingBattle) {
                        localBattle.swap(pendingBattle);
                        localBattlePath = pendingBattlePath;
                        hasPendingBattle = false;
                        writeB = true;
                    }
                }
                if (writeM && !localMain.empty() && !localMainPath.empty()) {
                    UpgradeManager::WriteProtectedSaveBytes(localMainPath, localMain, false);
                }
                if (writeB && !localBattle.empty() && !localBattlePath.empty()) {
                    AtomicWriteFileBytes(localBattlePath.c_str(), localBattle.data(), localBattle.size());
                }
            }
        });
    }

    void submit(std::vector<uint8_t>& mainBytes, std::vector<uint8_t>* battleBytes,
                const std::string& mainPath, const std::string& battlePath) {
        if (!running) start();
        std::lock_guard<std::mutex> lk(mtx);
        pendingMain.swap(mainBytes);
        pendingMainPath = mainPath;
        hasPendingMain = true;
        if (battleBytes && !battleBytes->empty()) {
            pendingBattle.swap(*battleBytes);
            pendingBattlePath = battlePath;
            hasPendingBattle = true;
        }
        cv.notify_one();
    }

    void clearPending() {
        std::lock_guard<std::mutex> lk(mtx);
        hasPendingMain = false;
        hasPendingBattle = false;
        pendingMain.clear();
        pendingBattle.clear();
    }

    void clearPendingBattle() {
        std::lock_guard<std::mutex> lk(mtx);
        hasPendingBattle = false;
        pendingBattle.clear();
    }

    void shutdown() {
        if (!running) return;
        {
            std::lock_guard<std::mutex> lk(mtx);
            running = false;
        }
        cv.notify_all();
        if (worker.joinable()) worker.join();
    }
};
static AsyncSaveWorker g_asyncSaver;

struct BattlePauseMenuLayout {
    float pX, pY, pW, pH;
    float btnX, btnW, btnH, btnGap;
    float btnStartY;
    float resumeY, resumeH;
};

inline BattlePauseMenuLayout ComputeBattlePauseMenuLayout(int winW, int winH) {
    BattlePauseMenuLayout L{};
    L.pW = std::clamp((float)winW * 0.45f, 520.0f, 640.0f);
    L.pH = 446.0f;
    L.pX = ((float)winW - L.pW) * 0.5f;
    L.pY = ((float)winH - L.pH) * 0.5f;
    L.btnW = L.pW - 76.0f;
    L.btnX = L.pX + 38.0f;
    L.btnH = 44.0f;
    L.btnGap = 12.0f;
    L.btnStartY = L.pY + 106.0f;
    L.resumeH = 54.0f;
    L.resumeY = L.pY + L.pH - L.resumeH - 22.0f;
    return L;
}

// Elevated Tactical Camera Pan & Zoom state (Ultra-High Wide Battlefield Overview)
static float g_cameraZoom = 1.0f;           // Zoom level: 1.0x (high wide overview) to 7.5x close-up
static constexpr float BATTLE_CAM_FOV = 45.0f;
static constexpr float BATTLE_CAM_BASE_Y = 620.0f;
static constexpr float BATTLE_CAM_BASE_Z = 430.0f;
static float g_cameraTargetX = 110.0f;      // Battlefield camera target center X (shows Castle Wall through 1.5x compact East frontline)
static float g_cameraTargetZ = 0.0f;        // Battlefield camera target center Z
static int g_adjustCardIdx = 0;             // Last clicked/selected card index for live [-] xN [+] squad sizing

inline float GetDefaultCamTargetX() { return std::clamp(80.0f + (g_game.getFieldMaxX() - 1480.0f) * 0.22f, 10.0f, 210.0f); }
inline float GetDefaultCamTargetZ() { return 0.0f; }
inline float GetBattleCamEyeY() { return BATTLE_CAM_BASE_Y / std::max(0.50f, g_cameraZoom); }
inline float GetBattleCamEyeZ() { return g_cameraTargetZ + BATTLE_CAM_BASE_Z / std::max(0.50f, g_cameraZoom); }

// Part 1 Third-Person Over-the-Shoulder Camera State (smooth follow & smooth hero-switch glide)
static float g_tpCamYaw = 0.0f;
static float g_tpCamDesiredYaw = 0.0f;
static float g_tpCamPitch = 0.24f;
static float g_tpCamDist = 56.0f;
static Vec3  g_tpCamCurEye(0.0f, 34.0f, 0.0f);
static Vec3  g_tpCamCurLook(80.0f, 14.0f, 0.0f);
static bool  g_tpCamInitialized = false;
static const Unit* g_tpLastHeroPtr = nullptr;

inline void SyncCampaignMapPartState() {
    g_campaignMap.part1Unlocked = g_upgrades.isPart1Unlocked();
    g_campaignMap.part1MaxUnlocked = std::clamp(g_upgrades.part1MaxUnlocked, 0, PART1_STAGE_COUNT - 1);
    g_campaignMap.part1ClearedMask = g_upgrades.part1ClearedMask;
}

void SetScreen(GameScreen screen);

inline void LaunchPart1StageNode(int p1Idx) {
    int idx = std::clamp(p1Idx, 0, PART1_STAGE_COUNT - 1);
    const Part1StageSpec& psp = GetPart1StageSpec(idx);
    g_campaignMap.currentPart = 1;
    g_campaignMap.selectedPart1Stage = idx;
    g_storyReplayFromArchive = false;
    g_tpCamInitialized = false;
    g_tpLastHeroPtr = nullptr;
    g_storyDialogue.startPart1Dialogue(idx, psp.kind == CampaignNodeKind::StoryNode);
    SetScreen(GameScreen::StoryDialogue);
}

inline void ComputeThirdPersonEyeLook(const Vec3& heroPos, float yaw, float pitch, float dist, Vec3& outEye, Vec3& outLook) {
    float cp = std::cos(pitch), sp = std::sin(pitch);
    float cy = std::cos(yaw), sy = std::sin(yaw);
    float eyeDistH = dist * cp;
    outEye = Vec3(heroPos.x - cy * eyeDistH, heroPos.y + 13.5f + dist * sp, heroPos.z - sy * eyeDistH);
    outLook = Vec3(heroPos.x + cy * 30.0f, heroPos.y + 14.0f, heroPos.z + sy * 30.0f);
}

inline void UpdateThirdPersonCamera(float dt, bool snapImmediate = false) {
    Unit* hero = g_game.getActiveGeneral();
    if (!hero) return;
    if (hero != g_tpLastHeroPtr) {
        g_tpLastHeroPtr = hero;
        float heroRad = -hero->rotationY * 0.0174532925f;
        g_tpCamDesiredYaw = heroRad;
        if (!g_tpCamInitialized) {
            g_tpCamYaw = g_tpCamDesiredYaw;
        }
    }
    // Smoothly align yaw toward desired angle when hero switches
    float yawDiff = std::atan2(std::sin(g_tpCamDesiredYaw - g_tpCamYaw), std::cos(g_tpCamDesiredYaw - g_tpCamYaw));
    float yk = 1.0f - std::exp(-std::max(0.001f, dt) * 6.5f);
    g_tpCamYaw += yawDiff * yk;

    Vec3 tgtEye, tgtLook;
    ComputeThirdPersonEyeLook(hero->pos, g_tpCamYaw, g_tpCamPitch, g_tpCamDist, tgtEye, tgtLook);
    if (!g_tpCamInitialized || snapImmediate) {
        g_tpCamCurEye = tgtEye;
        g_tpCamCurLook = tgtLook;
        g_tpCamInitialized = true;
    } else {
        float k = 1.0f - std::exp(-std::max(0.001f, dt) * 9.5f);
        g_tpCamCurEye = g_tpCamCurEye + (tgtEye - g_tpCamCurEye) * k;
        g_tpCamCurLook = g_tpCamCurLook + (tgtLook - g_tpCamCurLook) * k;
    }
}

// Camera Panning States (AoE MMB/RMB drag & edge scrolling)
static bool g_isMButtonDragging = false;
static int g_dragCamLastX = 0;
static int g_dragCamLastY = 0;

static bool g_isRButtonDown = false;
static int g_rButtonDownX = 0;
static int g_rButtonDownY = 0;
static bool g_isRButtonDragging = false;

// Age of Empires RTS Marquee Drag Box Selection State
static bool g_isBoxSelecting = false;
static int g_dragStartX = 0;
static int g_dragStartY = 0;
static int g_dragCurrentX = 0;
static int g_dragCurrentY = 0;

// Hold Left Mouse Button (Hold Still or Drag) on Battlefield to Rapidly Deploy Troops + Separate Batch Cooldown
static bool  g_isDragDeployingCard     = false;
static bool  g_dragDeployStartedInDeck = false;
static int   g_dragDeployCount         = 0;
static float g_dragDeployIntervalCd    = 0.0f; // Rapid per-drop cooldown (0.105s) while holding LMB on map
static float g_dragDeployLastX         = 1e9f;
static float g_dragDeployLastZ         = 1e9f;
static int g_mouseX = 0;
static int g_mouseY = 0;
static Vec3 ScreenToGround(int screenX, int screenY);
static void FinishBatchCardDeployment();
static bool TryDeploySelectedCardAt(int mx, int my, bool isDragStroke, Vec3* outGround = nullptr, bool addStationaryScatter = false);

// Bottom Deck Category Filter & 2-Row Scroll State
static CardCategory g_deckCategory = CardCategory::All;
static int g_deckScrollRow = 0;

// In-Battle Game Speed Slider (0.5x to 10.0x)
static bool g_isDraggingSpeedSlider = false;

struct SpeedSliderLayout {
    float boxX, boxY, boxW, boxH;
    float trackX, trackY, trackW, trackH;
};

struct BattleHudLayout {
    float autoX, autoW;
    float resetX, resetW;
    float zoomX, zoomW;
    float codexX, codexW;
    SpeedSliderLayout speed;
    float pauseX, pauseW;
    float soundX, soundW;
    float menuX, menuW;
    float hudRightStart;
};

inline BattleHudLayout ComputeBattleHudLayout(int winW) {
    BattleHudLayout H{};
    float rw = (float)winW;
    H.menuW  = 68.0f; H.menuX  = rw - 78.0f;
    H.soundW = 64.0f; H.soundX = H.menuX  - 68.0f;
    H.pauseW = 64.0f; H.pauseX = H.soundX - 68.0f;

    H.speed.boxW   = 164.0f;
    H.speed.boxX   = H.pauseX - 170.0f;
    H.speed.boxY   = 6.0f;
    H.speed.boxH   = 36.0f;
    H.speed.trackX = H.speed.boxX + 10.0f;
    H.speed.trackW = H.speed.boxW - 20.0f;
    H.speed.trackY = 30.0f;
    H.speed.trackH = 5.0f;

    H.codexW = 60.0f; H.codexX = H.speed.boxX - 66.0f;
    H.zoomW  = 72.0f; H.zoomX  = H.codexX - 78.0f;
    H.resetW = 78.0f; H.resetX = H.zoomX  - 84.0f;
    H.autoW  = 92.0f; H.autoX  = H.resetX - 98.0f;
    H.hudRightStart = H.autoX - 10.0f;
    return H;
}

inline SpeedSliderLayout ComputeSpeedSliderLayout(int winW) {
    return ComputeBattleHudLayout(winW).speed;
}

struct StageClearLayout {
    float pX, pY, pW, pH;
    float btnY, btnH, btnW;
    float menuBtnX;
    float campaignBtnX;
    float nextBtnX;
    bool hasNextMainStage = false;
    int  nextMainStageIdx = 0;
    bool hasNextSubStage = false;
    int  nextSubStageIdx = 0;
    bool hasNextPart1Stage = false;
    int  nextPart1StageIdx = -1;
    bool hasNextFarmTier = false;
    int  nextFarmTier = 1;
};

inline StageClearLayout ComputeStageClearLayout(int winW, int winH) {
    StageClearLayout L{};
    L.pW = 736.0f;
    L.pH = 472.0f;
    L.pX = (float)winW * 0.5f - L.pW * 0.5f;
    L.pY = (float)winH * 0.5f - L.pH * 0.5f;
    L.btnH = 46.0f;
    L.btnY = L.pY + L.pH - 60.0f;
    float gap = 14.0f;
    L.btnW = (L.pW - 70.0f - 2.0f * gap) / 3.0f;
    L.menuBtnX     = L.pX + 35.0f;
    L.campaignBtnX = L.menuBtnX + L.btnW + gap;
    L.nextBtnX     = L.campaignBtnX + L.btnW + gap;

    if (g_game.isPart1Mode) {
        if (g_game.activePart1StageIdx >= 0 && g_game.activePart1StageIdx < PART1_STAGE_COUNT - 1) {
            L.hasNextPart1Stage = true;
            L.nextPart1StageIdx = g_game.activePart1StageIdx + 1;
        }
    } else if (g_game.isFarmDomainMode) {
        if (g_game.activeFarmDomain == FarmDomainType::Boss) {
            if (g_game.activeRaidBossIdx < RAID_BOSS_COUNT - 1) {
                L.hasNextFarmTier = true;
                L.nextFarmTier = g_game.activeRaidBossIdx + 1;
            }
        } else if (g_game.activeFarmTier < 10) {
            L.hasNextFarmTier = true;
            L.nextFarmTier = g_game.activeFarmTier + 1;
        }
    } else if (!g_game.isEndlessMode && !g_game.isSubStageMode && g_game.currentStage >= 1 && g_game.currentStage < TOTAL_CAMPAIGN_STAGES) {
        L.hasNextMainStage = true;
        L.nextMainStageIdx = g_game.currentStage; // 1-based currentStage equals 0-based next stage!
    } else if (!g_game.isEndlessMode && !g_game.isSubStageMode && g_game.currentStage == TOTAL_CAMPAIGN_STAGES) {
        // After Stage 12-20, seamlessly advance into Part 1 Stage 1-1!
        L.hasNextPart1Stage = true;
        L.nextPart1StageIdx = 0;
    } else if (g_game.isSubStageMode && g_game.activeSubStageIdx >= 0 && g_game.activeSubStageIdx < 19) {
        L.hasNextSubStage = true;
        L.nextSubStageIdx = g_game.activeSubStageIdx + 1;
    }
    return L;
}

inline void SetGameSpeedFromSliderMouse(int mx, int winW) {
    if (g_coop.isGuest()) return;
    SpeedSliderLayout S = ComputeSpeedSliderLayout(winW);
    float t = std::clamp(((float)mx - S.trackX) / std::max(1.0f, S.trackW), 0.0f, 1.0f);
    float raw = 0.5f + t * 9.5f;
    g_game.gameSpeed = std::clamp(std::round(raw * 10.0f) * 0.1f, 0.5f, 10.0f);
}

struct DeckGridLayout {
    float deckBarH;
    float deckBarY;
    float catBarH;
    float catBarY;
    float cardW;
    float cardH;
    float colGap;
    float rowGap;
    float scrollCtrlW;
    int cols;
    float startX;
    float gridW;
    float ctrlX;
};

inline DeckGridLayout ComputeDeckGridLayout(int winW, int winH) {
    DeckGridLayout L;
    L.deckBarH = 226.0f;
    L.deckBarY = (float)winH - L.deckBarH;
    L.catBarH = 28.0f;
    L.catBarY = L.deckBarY - L.catBarH;
    L.cardW = 118.0f;
    L.cardH = 188.0f;
    L.colGap = 8.0f;
    L.rowGap = 0.0f; // 1 tall row of vertical portrait cards for crisp visibility
    L.scrollCtrlW = 86.0f;
    float availW = std::max(560.0f, (float)winW - 36.0f - L.scrollCtrlW - 16.0f);
    L.cols = std::clamp((int)((availW + L.colGap) / (L.cardW + L.colGap)), 5, 12);
    L.gridW = (float)L.cols * L.cardW + (float)(L.cols - 1) * L.colGap;
    float totalW = L.gridW + 10.0f + L.scrollCtrlW;
    L.startX = ((float)winW - totalW) * 0.5f;
    L.ctrlX = L.startX + L.gridW + 10.0f;
    return L;
}

struct GeneralCommandLayout {
    float x, y, w, h;
    float autoGenX, autoGenY, autoGenW, autoGenH;
    float rallyX, rallyY, rallyW, rallyH;
    float chargeX, chargeY, chargeW, chargeH;
    float closeX, closeY, closeW, closeH;
    float skillX[3], skillY, skillW, skillH;
};

inline GeneralCommandLayout ComputeGeneralCommandPanel(int winW, const DeckGridLayout& deckL, int selCount, bool menuOpen) {
    GeneralCommandLayout G{};
    if (!menuOpen) {
        G.w = std::min(780.0f, (float)winW - 40.0f);
        G.h = 28.0f;
        G.x = ((float)winW - G.w) * 0.5f;
        G.y = deckL.catBarY - (selCount > 0 ? 70.0f : 34.0f);
        G.autoGenW = 148.0f;
        G.autoGenH = 22.0f;
        G.autoGenX = G.x + G.w - G.autoGenW - 6.0f;
        G.autoGenY = G.y + 3.0f;
        return G;
    }
    G.w = std::min(880.0f, (float)winW - 36.0f);
    G.h = 88.0f;
    G.x = ((float)winW - G.w) * 0.5f;
    G.y = deckL.catBarY - (selCount > 0 ? 130.0f : 94.0f);

    G.closeW = 24.0f;   G.closeH = 22.0f;   G.closeX = G.x + G.w - 30.0f;          G.closeY = G.y + 5.0f;
    G.chargeW = 104.0f; G.chargeH = 22.0f;  G.chargeX = G.closeX - G.chargeW - 6.0f; G.chargeY = G.y + 5.0f;
    G.rallyW = 94.0f;   G.rallyH = 22.0f;   G.rallyX = G.chargeX - G.rallyW - 6.0f;  G.rallyY = G.y + 5.0f;
    G.autoGenW = 128.0f; G.autoGenH = 22.0f; G.autoGenX = G.rallyX - G.autoGenW - 6.0f; G.autoGenY = G.y + 5.0f;

    float pad = 10.0f;
    float gap = 8.0f;
    G.skillW = (G.w - 2.0f * pad - 2.0f * gap) / 3.0f;
    G.skillH = 48.0f;
    G.skillY = G.y + 34.0f;
    for (int i = 0; i < 3; i++) {
        G.skillX[i] = G.x + pad + (float)i * (G.skillW + gap);
    }
    return G;
}

struct OpenWorldHudLayout {
    float barX, barY, barW, barH;
    float skillX[3], skillY, skillW, skillH;
    float autoX, autoY, autoW, autoH;
    float partyX, partyY0, partyW, partyH, partyGap;
};

inline OpenWorldHudLayout ComputeOpenWorldHudLayout(int winW, int winH) {
    OpenWorldHudLayout O{};
    O.barW = std::min(690.0f, (float)winW - 36.0f);
    O.barH = 74.0f;
    O.barX = ((float)winW - O.barW) * 0.5f;
    O.barY = (float)winH - O.barH - 14.0f;

    O.autoW = 114.0f;
    O.autoH = 56.0f;
    O.autoX = O.barX + O.barW - O.autoW - 10.0f;
    O.autoY = O.barY + 9.0f;

    float skillsAvailW = O.autoX - (O.barX + 10.0f) - 10.0f;
    float skGap = 8.0f;
    O.skillW = (skillsAvailW - 2.0f * skGap) / 3.0f;
    O.skillH = 56.0f;
    O.skillY = O.barY + 9.0f;
    for (int i = 0; i < 3; i++) {
        O.skillX[i] = O.barX + 10.0f + (float)i * (O.skillW + skGap);
    }

    O.partyW = 196.0f;
    O.partyH = 44.0f;
    O.partyGap = 7.0f;
    O.partyX = (float)winW - O.partyW - 14.0f;
    O.partyY0 = 96.0f;
    return O;
}

struct Stage11TutorialLayout {
    float modalX, modalY, modalW, modalH;
    float newBtnX, newBtnY, newBtnW, newBtnH;
    float vetBtnX, vetBtnY, vetBtnW, vetBtnH;
    float cardX, cardY, cardW, cardH;
    float nextBtnX, nextBtnY, nextBtnW, nextBtnH;
    float skipBtnX, skipBtnY, skipBtnW, skipBtnH;
};

inline Stage11TutorialLayout ComputeStage11TutorialLayout(int winW, int winH) {
    Stage11TutorialLayout T{};
    T.modalW = std::min(620.0f, (float)winW - 48.0f);
    T.modalH = 264.0f;
    T.modalX = ((float)winW - T.modalW) * 0.5f;
    T.modalY = ((float)winH - T.modalH) * 0.5f;
    float btnGap = 16.0f;
    float btnW = (T.modalW - 48.0f - btnGap) * 0.5f;
    T.newBtnW = btnW; T.newBtnH = 74.0f;
    T.newBtnX = T.modalX + 24.0f;
    T.newBtnY = T.modalY + T.modalH - T.newBtnH - 22.0f;
    T.vetBtnW = btnW; T.vetBtnH = 74.0f;
    T.vetBtnX = T.newBtnX + btnW + btnGap;
    T.vetBtnY = T.newBtnY;

    T.cardW = std::min(680.0f, (float)winW - 60.0f);
    T.cardH = 88.0f;
    T.cardX = ((float)winW - T.cardW) * 0.5f;
    T.cardY = 58.0f;
    T.skipBtnW = 74.0f; T.skipBtnH = 24.0f;
    T.skipBtnX = T.cardX + T.cardW - T.skipBtnW - 10.0f;
    T.skipBtnY = T.cardY + 10.0f;
    T.nextBtnW = 92.0f; T.nextBtnH = 28.0f;
    T.nextBtnX = T.cardX + T.cardW - T.nextBtnW - 10.0f;
    T.nextBtnY = T.cardY + T.cardH - T.nextBtnH - 10.0f;
    return T;
}

static std::unordered_map<int, GLuint> g_cardAvatarTextures;

inline void CleanupCardAvatarTextures() {
    for (auto& kv : g_cardAvatarTextures) {
        if (kv.second && !AvatarLoader::isSharedPortraitTexture(static_cast<UnitType>(kv.first))) {
            glDeleteTextures(1, &kv.second);
        }
    }
    g_cardAvatarTextures.clear();
}

inline GLuint BakeSingleCardAvatarTexture(UnitType t) {
    if (IsGeneralUnitType(t)) {
        return AvatarLoader::getOrBakeGeneralPortraitTexture(t, g_windowWidth, g_windowHeight, true);
    }
    if (GLuint customTex = AvatarLoader::getOrLoadCustomAvatarTexture(t)) {
        return customTex;
    }
    const int sz = 64;
    if (g_windowWidth < sz || g_windowHeight < sz) return 0;

    glEnable(GL_SCISSOR_TEST);
    glScissor(0, g_windowHeight - sz, sz, sz);
    glClearColor(0.08f, 0.13f, 0.21f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_SCISSOR_TEST);

    g_tomeOfLore.renderUnitTypeAvatar(g_windowWidth, g_windowHeight, t, 0, 0, sz, sz, 28.0f);

    uint8_t px[sz * sz * 4];
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, g_windowHeight - sz, sz, sz, GL_RGBA, GL_UNSIGNED_BYTE, px);

    GLuint texId = 0;
    glGenTextures(1, &texId);
    glBindTexture(GL_TEXTURE_2D, texId);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, sz, sz, 0, GL_RGBA, GL_UNSIGNED_BYTE, px);
    glBindTexture(GL_TEXTURE_2D, 0);
    return texId;
}

inline void EnsureVisibleCardAvatarsBaked() {
    int bakedNow = 0;
    for (const auto& c : g_game.deck) {
        if (!g_upgrades.isSupportUnlocked(c.type)) continue;
        int key = static_cast<int>(c.type);
        if (g_cardAvatarTextures.find(key) == g_cardAvatarTextures.end()) {
            GLuint tex = BakeSingleCardAvatarTexture(c.type);
            if (tex != 0) {
                g_cardAvatarTextures[key] = tex;
                if (++bakedNow >= 1) break;
            }
        }
    }
}

struct DeckCardStageMeta {
    int sectionKey = 1; // 1..12 = Act 1..12, 999 = Shop (ALWAYS AT END)
    int sortKey = 0;
    std::string sectionTitle;
    std::string shortBadge;
    Color4 sectionCol;
};

struct DeckDisplayRow {
    int sectionKey = 1;
    std::string sectionTitle;
    std::string shortSectionTag;
    Color4 sectionCol;
    std::vector<int> cardIndices;
};

inline bool IsDeckShopTroop(UnitType t) {
    if (IsShopEcoUnit(t)) return true;
    if (t == UnitType::GoldCaravan || t == UnitType::TreasuryMint ||
        t == UnitType::ArcaneAirship || t == UnitType::HeroChronoTraveler) {
        return true;
    }
    const ExtraTroopSpec* esp = GetExtraTroopSpec(t);
    return (esp && esp->shopCoinPrice > 0);
}

inline DeckCardStageMeta GetDeckCardStageMeta(const CardData& c) {
    DeckCardStageMeta m{};
    if (IsDeckShopTroop(c.type)) {
        m.sectionKey = 999;
        m.sectionTitle = "CITADEL SHOP EXCLUSIVE TROOPS [END OF ROSTER]";
        m.sectionCol = Color4(0.98f, 0.58f, 0.92f);
        m.shortBadge = "SHOP";
        int coinPrice = 500;
        if (const ExtraTroopSpec* esp = GetExtraTroopSpec(c.type); esp && esp->shopCoinPrice > 0) coinPrice = esp->shopCoinPrice;
        else if (IsShopEcoUnit(c.type)) coinPrice = 1000 + static_cast<int>(c.type);
        else if (c.type == UnitType::ArcaneAirship) coinPrice = 150;
        else if (c.type == UnitType::GoldCaravan) coinPrice = 180;
        else if (c.type == UnitType::TreasuryMint) coinPrice = 300;
        else if (c.type == UnitType::HeroChronoTraveler) coinPrice = 999999;
        m.sortKey = 3000000 + std::min(999999, coinPrice);
        return m;
    }

    int st = 1;
    if (IsSubMaidenUnit(c.type)) {
        int mIdx = static_cast<int>(c.type) - static_cast<int>(UnitType::SubMaiden01);
        st = GetSubStageHostStageNum(mIdx);
        m.shortBadge = FormatStageCode(st) + "S";
        m.sortKey = st * 100 + 50;
    } else if (const UltimateTroopSpec* usp = GetUltimateTroopSpec(c.type)) {
        st = usp->unlockStage;
        m.shortBadge = "U-" + FormatStageCode(st);
        m.sortKey = st * 100 + 80;
    } else if (c.type == UnitType::HeroEmpressXuanYu) {
        st = 80; m.shortBadge = "4-20"; m.sortKey = st * 100 + 90;
    } else if (c.type == UnitType::HeroSirGalahad) {
        st = 81; m.shortBadge = "5-1";  m.sortKey = st * 100 + 90;
    } else if (c.type == UnitType::HeroLadyZephyr) {
        st = 82; m.shortBadge = "5-2";  m.sortKey = st * 100 + 90;
    } else if (c.type == UnitType::HeroCaptainLyra) {
        st = 83; m.shortBadge = "5-3";  m.sortKey = st * 100 + 90;
    } else if (c.type == UnitType::HeroGrimIronbeard) {
        st = 84; m.shortBadge = "5-4";  m.sortKey = st * 100 + 90;
    } else if (c.type == UnitType::HeroLordDave) {
        st = 85; m.shortBadge = "5-5";  m.sortKey = st * 100 + 90;
    } else if (c.type == UnitType::HeroYume) {
        st = 86; m.shortBadge = "5-6";  m.sortKey = st * 100 + 90;
    } else if (IsOffBannerGeneral(c.type)) {
        st = 90; m.shortBadge = "5*";   m.sortKey = st * 100 + 92;
    } else if (c.type == UnitType::ColossusCyclops) {
        st = 81; m.shortBadge = "5-1+"; m.sortKey = st * 100 + 95;
    } else {
        st = (c.type == UnitType::Knight) ? 1 : std::max(1, c.unlockStage - 1);
        m.shortBadge = FormatStageCode(st);
        m.sortKey = st * 100;
    }

    int actNum = std::clamp(GetStageAct(st), 1, 12);
    m.sectionKey = actNum;
    m.sectionTitle = "ACT " + std::to_string(actNum) + "  ·  STAGES " + std::to_string(actNum) + "-1 - " + std::to_string(actNum) + "-20";
    if (actNum == 1)      m.sectionCol = Color4(0.96f, 0.78f, 0.28f);
    else if (actNum <= 3) m.sectionCol = Color4(0.45f, 0.88f, 1.00f);
    else if (actNum == 4) m.sectionCol = Color4(0.35f, 0.96f, 0.72f);
    else if (actNum == 5) m.sectionCol = Color4(1.00f, 0.36f, 0.48f);
    else if (actNum <= 7) m.sectionCol = Color4(0.98f, 0.68f, 0.28f);
    else                  m.sectionCol = Color4(0.84f, 0.48f, 1.00f);
    return m;
}

inline const std::vector<int>& BuildFilteredDeckIndices() {
    static std::vector<int> s_cachedFiltered;
    static int s_lastCat = -999;
    static size_t s_lastDeckSize = 0;
    static uint64_t s_lastUnlockHash = 0;
    uint64_t unlockHash = 14695981039346656037ULL ^ (g_upgrades.battleLoadoutCustom ? 0xABCDEFULL : 0ULL);
    for (int w = 0; w < (UpgradeManager::UNIT_SLOT_CAP / 64); w++) {
        unlockHash ^= g_upgrades.battleLoadoutMask[w];
        unlockHash *= 1099511628211ULL;
    }
    for (size_t i = 0; i < g_game.deck.size(); i++) {
        unlockHash ^= (uint64_t)(g_upgrades.isUnitInBattleLoadout(g_game.deck[i].type) ? (i + 1) : 0);
        unlockHash *= 1099511628211ULL;
    }
    int curCat = static_cast<int>(g_deckCategory);
    if (curCat == s_lastCat && g_game.deck.size() == s_lastDeckSize && unlockHash == s_lastUnlockHash) {
        return s_cachedFiltered;
    }
    s_lastCat = curCat;
    s_lastDeckSize = g_game.deck.size();
    s_lastUnlockHash = unlockHash;
    s_cachedFiltered.clear();
    int loadoutCount = 0;
    for (size_t i = 0; i < g_game.deck.size(); i++) {
        if (g_upgrades.isUnitInBattleLoadout(g_game.deck[i].type)) loadoutCount++;
    }
    for (size_t i = 0; i < g_game.deck.size(); i++) {
        const auto& c = g_game.deck[i];
        bool ok = (loadoutCount > 0) ? g_upgrades.isUnitInBattleLoadout(c.type) : g_upgrades.isSupportUnlocked(c.type);
        if (g_game.stage11TutorialMode == 2 && c.type == UnitType::Knight) ok = true;
        if (!ok) continue;
        if (g_deckCategory == CardCategory::All) {
            s_cachedFiltered.push_back((int)i);
        } else if (g_deckCategory == CardCategory::Shop) {
            if (IsDeckShopTroop(c.type)) s_cachedFiltered.push_back((int)i);
        } else if (g_deckCategory == CardCategory::Hero) {
            if (c.category == CardCategory::Hero || IsGeneralUnitType(c.type)) s_cachedFiltered.push_back((int)i);
        } else if (c.category == g_deckCategory) {
            s_cachedFiltered.push_back((int)i);
        }
    }
    std::stable_sort(s_cachedFiltered.begin(), s_cachedFiltered.end(), [&](int a, int b) {
        DeckCardStageMeta ma = GetDeckCardStageMeta(g_game.deck[a]);
        DeckCardStageMeta mb = GetDeckCardStageMeta(g_game.deck[b]);
        if (ma.sectionKey != mb.sectionKey) return ma.sectionKey < mb.sectionKey;
        if (ma.sortKey != mb.sortKey) return ma.sortKey < mb.sortKey;
        return a < b;
    });
    return s_cachedFiltered;
}

inline const std::vector<DeckDisplayRow>& BuildDeckDisplayRows(int cols) {
    static std::vector<DeckDisplayRow> s_cachedRows;
    static int s_lastCols = -1;
    static int s_lastCat = -999;
    static size_t s_lastFilteredSize = 0;
    static uint64_t s_lastFilteredHash = 0;

    const std::vector<int>& filtered = BuildFilteredDeckIndices();
    uint64_t fHash = 14695981039346656037ULL;
    for (int idx : filtered) {
        fHash ^= (uint64_t)(idx + 17);
        fHash *= 1099511628211ULL;
    }
    int curCat = static_cast<int>(g_deckCategory);
    int safeCols = std::max(1, cols);
    if (s_lastCols == safeCols && s_lastCat == curCat &&
        s_lastFilteredSize == filtered.size() && s_lastFilteredHash == fHash) {
        return s_cachedRows;
    }
    s_lastCols = safeCols;
    s_lastCat = curCat;
    s_lastFilteredSize = filtered.size();
    s_lastFilteredHash = fHash;
    s_cachedRows.clear();

    for (int cardIdx : filtered) {
        DeckCardStageMeta meta = GetDeckCardStageMeta(g_game.deck[cardIdx]);
        if (s_cachedRows.empty() ||
            s_cachedRows.back().sectionKey != meta.sectionKey ||
            (int)s_cachedRows.back().cardIndices.size() >= safeCols) {
            DeckDisplayRow row;
            row.sectionKey = meta.sectionKey;
            row.sectionTitle = meta.sectionTitle;
            row.shortSectionTag = (meta.sectionKey == 999) ? "SHOP" : ("ACT " + std::to_string(meta.sectionKey));
            row.sectionCol = meta.sectionCol;
            s_cachedRows.push_back(std::move(row));
        }
        s_cachedRows.back().cardIndices.push_back(cardIdx);
    }
    return s_cachedRows;
}

inline bool IsCardUsableNow(const CardData& card) {
    if (!g_upgrades.isSupportUnlocked(card.type)) return false;
    if (card.type == UnitType::ColossusCyclops && !g_game.isEndlessMode && g_game.currentStage < 81) return false;
    return true;
}

inline int ResolveSquadAdjustCardIdx() {
    auto isEligible = [&](int idx) {
        if (idx < 0 || idx >= (int)g_game.deck.size()) return false;
        UnitType t = g_game.deck[idx].type;
        return g_upgrades.isSupportUnlocked(t) && !IsGeneralUnitType(t) && !IsWuVillageUnit(t) && t != UnitType::ColossusCyclops;
    };
    if (isEligible(g_game.selectedCardIndex)) return g_game.selectedCardIndex;
    if (isEligible(g_adjustCardIdx)) return g_adjustCardIdx;
    for (int i = 0; i < (int)g_game.deck.size(); i++) {
        if (isEligible(i)) return i;
    }
    return -1;
}

inline void DrawUnitCardVectorIcon(UnitType t, float cx, float cy, float r, const Color4& catCol, bool owned) {
    Color4 fg = owned ? catCol : Color4(0.48f, 0.50f, 0.56f, 0.85f);
    Color4 hi = owned ? Color4(0.96f, 0.96f, 1.0f, 0.95f) : Color4(0.55f, 0.55f, 0.60f, 0.7f);
    Color4 gold = owned ? Color4(0.98f, 0.80f, 0.25f, 0.95f) : Color4(0.55f, 0.50f, 0.35f, 0.7f);
    Color4 cyCol = owned ? Color4(0.35f, 0.92f, 1.0f, 0.95f) : fg;
    auto drawCircle = [](float x, float y, float rad, int segs) {
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for (int i = 0; i <= segs; i++) {
            float a = (float)i * 6.28318f / (float)segs;
            glVertex2f(x + std::cos(a) * rad, y + std::sin(a) * rad);
        }
        glEnd();
    };
    auto drawDiamond = [](float x, float y, float w, float h) {
        glBegin(GL_QUADS);
        glVertex2f(x, y - h); glVertex2f(x + w, y);
        glVertex2f(x, y + h); glVertex2f(x - w, y);
        glEnd();
    };
    auto drawCross = [](float x, float y, float arm, float thick) {
        UIRenderer::drawRect(x - arm, y - thick * 0.5f, arm * 2.0f, thick, Color4(0, 0, 0, 0));
    };
    (void)drawCross;

    glLineWidth(2.0f);
    switch (t) {
        case UnitType::Knight: // Broadsword diagonally crossed with small heater shield
            glColor4f(hi.r, hi.g, hi.b, hi.a);
            glBegin(GL_LINES);
            glVertex2f(cx - r * 0.65f, cy + r * 0.65f); glVertex2f(cx + r * 0.70f, cy - r * 0.70f);
            glVertex2f(cx - r * 0.55f, cy + r * 0.15f); glVertex2f(cx - r * 0.15f, cy + r * 0.55f);
            glEnd();
            glColor4f(fg.r, fg.g, fg.b, fg.a);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx + r * 0.05f, cy - r * 0.15f); glVertex2f(cx + r * 0.65f, cy + r * 0.05f); glVertex2f(cx + r * 0.30f, cy + r * 0.68f);
            glEnd();
            break;
        case UnitType::AscendedKnight:
        case UnitType::UltimateHeavyBulwark:
        case UnitType::UltimateFrostArchon:
        case UnitType::UltimateCavalryMarshal:
        case UnitType::UltimatePaladinExarch:
        case UnitType::UltimateTempestSovereign:
        case UnitType::UltimateValkyrieSeraph:
        case UnitType::UltimateRunicColossus:
        case UnitType::UltimateDragonEmperor:
        case UnitType::UltimateSeraphArchangel: {
            const UltimateTroopSpec* usp = GetUltimateTroopSpec(t);
            Color4 aura = usp ? usp->auraCol : gold;
            glColor4f(aura.r, aura.g, aura.b, fg.a);
            drawCircle(cx, cy, r * 0.66f, 14);
            UIRenderer::drawRect(cx - r * 0.10f, cy - r * 0.72f, r * 0.20f, r * 1.44f, Color4(1.0f, 0.96f, 0.75f, 0.98f));
            UIRenderer::drawRect(cx - r * 0.48f, cy + r * 0.15f, r * 0.96f, r * 0.22f, aura);
            break;
        }
        case UnitType::HeavyKnight: // Full Pavise Tower Shield + steel boss
            UIRenderer::drawRect(cx - r * 0.55f, cy - r * 0.72f, r * 1.10f, r * 1.38f, Color4(fg.r * 0.45f, fg.g * 0.45f, fg.b * 0.50f, 0.95f), true, hi);
            UIRenderer::drawRect(cx - r * 0.12f, cy - r * 0.45f, r * 0.24f, r * 0.90f, gold);
            UIRenderer::drawRect(cx - r * 0.35f, cy - r * 0.12f, r * 0.70f, r * 0.24f, gold);
            break;
        case UnitType::Miner: // Pickaxe + Gold Nugget
            glColor4f(0.68f, 0.45f, 0.22f, fg.a);
            glBegin(GL_LINES);
            glVertex2f(cx - r * 0.55f, cy + r * 0.68f); glVertex2f(cx + r * 0.45f, cy - r * 0.48f);
            glEnd();
            glColor4f(hi.r, hi.g, hi.b, hi.a);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx - r * 0.12f, cy - r * 0.72f); glVertex2f(cx + r * 0.72f, cy - r * 0.15f); glVertex2f(cx + r * 0.32f, cy - r * 0.52f);
            glEnd();
            glColor4f(gold.r, gold.g, gold.b, gold.a);
            drawDiamond(cx - r * 0.36f, cy - r * 0.20f, r * 0.32f, r * 0.26f);
            break;
        case UnitType::GoldCaravan: // Armored Gold Wagon Silhouette
            UIRenderer::drawRect(cx - r * 0.65f, cy - r * 0.38f, r * 1.30f, r * 0.65f, Color4(0.55f, 0.36f, 0.18f, 0.95f), true, gold);
            drawDiamond(cx, cy - r * 0.38f, r * 0.40f, r * 0.28f);
            glColor4f(gold.r, gold.g, gold.b, fg.a);
            drawCircle(cx - r * 0.38f, cy + r * 0.48f, r * 0.24f, 10);
            drawCircle(cx + r * 0.38f, cy + r * 0.48f, r * 0.24f, 10);
            break;
        case UnitType::ArcaneAirship: // Enchanted Sky Harvest Balloon Silhouette
            glColor4f(0.24f, 0.54f, 0.96f, fg.a);
            drawCircle(cx, cy - r * 0.26f, r * 0.48f, 12);
            glColor4f(gold.r, gold.g, gold.b, gold.a);
            drawDiamond(cx, cy - r * 0.26f, r * 0.24f, r * 0.46f);
            UIRenderer::drawRect(cx - r * 0.32f, cy + r * 0.32f, r * 0.64f, r * 0.28f, Color4(0.45f, 0.28f, 0.14f, 0.95f), true, gold);
            break;
        case UnitType::TreasuryMint: // Crowned Gold Ingot + Ledger
            UIRenderer::drawRect(cx - r * 0.48f, cy - r * 0.46f, r * 0.96f, r * 0.92f, Color4(0.45f, 0.18f, 0.58f, 0.95f), true, gold);
            glColor4f(gold.r, gold.g, gold.b, fg.a);
            drawCircle(cx, cy, r * 0.32f, 12);
            break;
        case UnitType::Cannonball: // Wheeled Cannon barrel + fuse spark
            UIRenderer::drawRect(cx - r * 0.70f, cy - r * 0.26f, r * 1.28f, r * 0.42f, Color4(0.35f, 0.38f, 0.44f, 0.95f), true, hi);
            glColor4f(0.58f, 0.38f, 0.18f, fg.a);
            drawCircle(cx - r * 0.22f, cy + r * 0.38f, r * 0.34f, 10);
            glColor4f(1.0f, 0.55f, 0.12f, fg.a);
            drawDiamond(cx + r * 0.68f, cy - r * 0.15f, r * 0.22f, r * 0.22f);
            break;
        case UnitType::ExplosiveBarrel: // Red-banded Gunpowder Keg + flame spark
            UIRenderer::drawRect(cx - r * 0.46f, cy - r * 0.58f, r * 0.92f, r * 1.25f, Color4(0.68f, 0.16f, 0.12f, 0.95f), true, gold);
            UIRenderer::drawRect(cx - r * 0.48f, cy - r * 0.25f, r * 0.96f, r * 0.18f, Color4(0.22f, 0.22f, 0.25f, 0.95f));
            UIRenderer::drawRect(cx - r * 0.48f, cy + r * 0.22f, r * 0.96f, r * 0.18f, Color4(0.22f, 0.22f, 0.25f, 0.95f));
            glColor4f(1.0f, 0.85f, 0.15f, fg.a);
            drawDiamond(cx, cy - r * 0.76f, r * 0.20f, r * 0.22f);
            break;
        case UnitType::ColossusCyclops: // 20m One-Eyed Armored Titan Silhouette
            glColor4f(0.62f, 0.44f, 0.26f, fg.a);
            drawCircle(cx, cy, r * 0.62f, 12);
            glColor4f(1.0f, 0.25f, 0.12f, fg.a);
            drawCircle(cx, cy - r * 0.10f, r * 0.26f, 10);
            glColor4f(1.0f, 0.88f, 0.28f, fg.a);
            drawCircle(cx, cy - r * 0.10f, r * 0.11f, 8);
            break;
        case UnitType::IceMage: // 6-point Frost Snowflake Crystal
            glColor4f(cyCol.r, cyCol.g, cyCol.b, cyCol.a);
            glBegin(GL_LINES);
            for (int k = 0; k < 3; k++) {
                float a = (float)k * 1.0472f;
                float dx = std::cos(a) * r * 0.75f, dy = std::sin(a) * r * 0.75f;
                glVertex2f(cx - dx, cy - dy); glVertex2f(cx + dx, cy + dy);
            }
            glEnd();
            drawDiamond(cx, cy, r * 0.32f, r * 0.32f);
            break;
        case UnitType::Assassin: // Twin Crossed Shadow Daggers
            glColor4f(0.82f, 0.52f, 1.0f, fg.a);
            glBegin(GL_LINES);
            glVertex2f(cx - r * 0.65f, cy + r * 0.65f); glVertex2f(cx + r * 0.65f, cy - r * 0.65f);
            glVertex2f(cx + r * 0.65f, cy + r * 0.65f); glVertex2f(cx - r * 0.65f, cy - r * 0.65f);
            glEnd();
            glColor4f(hi.r, hi.g, hi.b, hi.a);
            drawDiamond(cx, cy, r * 0.18f, r * 0.18f);
            break;
        case UnitType::MountedKnight: // Charger Lance + Shield Pennant
            glColor4f(hi.r, hi.g, hi.b, hi.a);
            glBegin(GL_LINES);
            glVertex2f(cx - r * 0.72f, cy + r * 0.35f); glVertex2f(cx + r * 0.78f, cy - r * 0.35f);
            glEnd();
            glColor4f(gold.r, gold.g, gold.b, gold.a);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx + r * 0.15f, cy - r * 0.55f); glVertex2f(cx + r * 0.68f, cy - r * 0.32f); glVertex2f(cx + r * 0.15f, cy - r * 0.08f);
            glEnd();
            glColor4f(fg.r, fg.g, fg.b, fg.a);
            UIRenderer::drawRect(cx - r * 0.45f, cy + r * 0.15f, r * 0.65f, r * 0.45f, fg);
            break;
        case UnitType::Paladin: // Sunlit Halo + Winged Broadsword
            glColor4f(gold.r, gold.g, gold.b, gold.a);
            UIRenderer::drawRect(cx - r * 0.10f, cy - r * 0.68f, r * 0.20f, r * 1.36f, gold);
            UIRenderer::drawRect(cx - r * 0.46f, cy - r * 0.28f, r * 0.92f, r * 0.20f, gold);
            glColor4f(hi.r, hi.g, hi.b, hi.a);
            glBegin(GL_LINE_LOOP);
            for (int i = 0; i < 10; i++) {
                float a = (float)i * 6.28318f / 10.0f;
                glVertex2f(cx + std::cos(a) * r * 0.52f, cy - r * 0.42f + std::sin(a) * r * 0.22f);
            }
            glEnd();
            break;
        case UnitType::Pyromancer: // Triple Rising Flame Tongue
            glColor4f(1.0f, 0.42f, 0.10f, fg.a);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx - r * 0.58f, cy + r * 0.62f); glVertex2f(cx + r * 0.58f, cy + r * 0.62f); glVertex2f(cx, cy - r * 0.78f);
            glEnd();
            glColor4f(1.0f, 0.88f, 0.22f, fg.a);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx - r * 0.30f, cy + r * 0.56f); glVertex2f(cx + r * 0.30f, cy + r * 0.56f); glVertex2f(cx, cy - r * 0.32f);
            glEnd();
            break;
        case UnitType::StandardBearer: // Tall Royal Battle Flag
            UIRenderer::drawRect(cx - r * 0.46f, cy - r * 0.75f, r * 0.14f, r * 1.50f, hi);
            UIRenderer::drawRect(cx - r * 0.32f, cy - r * 0.70f, r * 0.92f, r * 0.68f, Color4(0.88f, 0.20f, 0.22f, 0.95f), true, gold);
            glColor4f(gold.r, gold.g, gold.b, gold.a);
            drawDiamond(cx + r * 0.14f, cy - r * 0.36f, r * 0.18f, r * 0.18f);
            break;
        case UnitType::SkyRider: // Swept Griffin Feather Wings
            glColor4f(cyCol.r, cyCol.g, cyCol.b, cyCol.a);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx, cy + r * 0.10f); glVertex2f(cx - r * 0.82f, cy - r * 0.55f); glVertex2f(cx - r * 0.32f, cy + r * 0.45f);
            glVertex2f(cx, cy + r * 0.10f); glVertex2f(cx + r * 0.82f, cy - r * 0.55f); glVertex2f(cx + r * 0.32f, cy + r * 0.45f);
            glEnd();
            glColor4f(gold.r, gold.g, gold.b, gold.a);
            drawDiamond(cx, cy, r * 0.22f, r * 0.36f);
            break;
        case UnitType::Crossbowman: // Heavy Crossbow Prod + Quarrel
            glColor4f(0.62f, 0.42f, 0.20f, fg.a);
            UIRenderer::drawRect(cx - r * 0.10f, cy - r * 0.62f, r * 0.20f, r * 1.32f, Color4(0.62f, 0.42f, 0.20f, fg.a));
            glColor4f(hi.r, hi.g, hi.b, hi.a);
            glBegin(GL_LINE_STRIP);
            glVertex2f(cx - r * 0.68f, cy + r * 0.05f); glVertex2f(cx, cy - r * 0.42f); glVertex2f(cx + r * 0.68f, cy + r * 0.05f);
            glEnd();
            glColor4f(cyCol.r, cyCol.g, cyCol.b, cyCol.a);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx - r * 0.16f, cy - r * 0.52f); glVertex2f(cx + r * 0.16f, cy - r * 0.52f); glVertex2f(cx, cy - r * 0.82f);
            glEnd();
            break;
        case UnitType::Halberdier: // Long Polearm Axe-Blade + Spike
            UIRenderer::drawRect(cx - r * 0.16f, cy - r * 0.65f, r * 0.14f, r * 1.40f, hi);
            glColor4f(fg.r, fg.g, fg.b, fg.a);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx - r * 0.02f, cy - r * 0.50f); glVertex2f(cx + r * 0.62f, cy - r * 0.22f); glVertex2f(cx - r * 0.02f, cy + r * 0.08f);
            glEnd();
            glColor4f(gold.r, gold.g, gold.b, gold.a);
            drawDiamond(cx - r * 0.09f, cy - r * 0.72f, r * 0.12f, r * 0.18f);
            break;
        case UnitType::TempestMage: // Jagged Chain Lightning Bolt
            glColor4f(0.35f, 0.90f, 1.0f, fg.a);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx + r * 0.22f, cy - r * 0.76f); glVertex2f(cx - r * 0.48f, cy + r * 0.06f); glVertex2f(cx + r * 0.12f, cy + r * 0.06f);
            glVertex2f(cx - r * 0.12f, cy - r * 0.06f); glVertex2f(cx + r * 0.48f, cy - r * 0.06f); glVertex2f(cx - r * 0.24f, cy + r * 0.78f);
            glEnd();
            break;
        case UnitType::Shieldbreaker: // Massive Two-Handed Warhammer
            UIRenderer::drawRect(cx - r * 0.10f, cy - r * 0.25f, r * 0.20f, r * 0.98f, Color4(0.65f, 0.42f, 0.18f, fg.a));
            UIRenderer::drawRect(cx - r * 0.62f, cy - r * 0.68f, r * 1.24f, r * 0.48f, fg, true, hi);
            break;
        case UnitType::SunCleric: // Radiant 8-Ray Golden Sun Disc
            glColor4f(gold.r, gold.g, gold.b, gold.a);
            drawCircle(cx, cy, r * 0.36f, 12);
            glBegin(GL_LINES);
            for (int k = 0; k < 8; k++) {
                float a = (float)k * 0.7854f;
                glVertex2f(cx + std::cos(a) * r * 0.46f, cy + std::sin(a) * r * 0.46f);
                glVertex2f(cx + std::cos(a) * r * 0.78f, cy + std::sin(a) * r * 0.78f);
            }
            glEnd();
            break;
        case UnitType::Ballista: // Dual-Arm Siege Torsion Frame + Heavy Bolt
            glColor4f(0.65f, 0.44f, 0.20f, fg.a);
            glBegin(GL_LINE_STRIP);
            glVertex2f(cx - r * 0.68f, cy - r * 0.20f); glVertex2f(cx, cy + r * 0.45f); glVertex2f(cx + r * 0.68f, cy - r * 0.20f);
            glEnd();
            UIRenderer::drawRect(cx - r * 0.09f, cy - r * 0.68f, r * 0.18f, r * 1.36f, hi);
            glColor4f(gold.r, gold.g, gold.b, gold.a);
            drawDiamond(cx, cy - r * 0.72f, r * 0.18f, r * 0.18f);
            break;
        case UnitType::SentinelWarden: // Spiked Ironwood Octagonal Bastion Shield
            UIRenderer::drawRect(cx - r * 0.56f, cy - r * 0.56f, r * 1.12f, r * 1.12f, Color4(0.24f, 0.48f, 0.26f, 0.95f), true, gold);
            glColor4f(hi.r, hi.g, hi.b, hi.a);
            drawDiamond(cx, cy, r * 0.34f, r * 0.34f);
            break;
        case UnitType::Valkyrie: // Celestial Spear + Double Angelic Pinions
            glColor4f(gold.r, gold.g, gold.b, gold.a);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx - r * 0.10f, cy); glVertex2f(cx - r * 0.80f, cy - r * 0.62f); glVertex2f(cx - r * 0.48f, cy + r * 0.32f);
            glVertex2f(cx + r * 0.10f, cy); glVertex2f(cx + r * 0.80f, cy - r * 0.62f); glVertex2f(cx + r * 0.48f, cy + r * 0.32f);
            glEnd();
            UIRenderer::drawRect(cx - r * 0.08f, cy - r * 0.75f, r * 0.16f, r * 1.48f, hi);
            break;
        case UnitType::HeroEmpressXuanYu: // Jade Daoist Crown Orb + Phoenix Ribbons
            glColor4f(0.25f, 0.92f, 0.88f, fg.a);
            drawCircle(cx, cy, r * 0.46f, 14);
            glColor4f(gold.r, gold.g, gold.b, gold.a);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx - r * 0.52f, cy - r * 0.48f); glVertex2f(cx - r * 0.12f, cy - r * 0.82f); glVertex2f(cx, cy - r * 0.48f);
            glVertex2f(cx, cy - r * 0.48f); glVertex2f(cx + r * 0.12f, cy - r * 0.82f); glVertex2f(cx + r * 0.52f, cy - r * 0.48f);
            glEnd();
            break;
        case UnitType::HeroSirGalahad: // Golden Lion Great-Sword + Crest
            UIRenderer::drawRect(cx - r * 0.12f, cy - r * 0.74f, r * 0.24f, r * 1.46f, gold, true, hi);
            UIRenderer::drawRect(cx - r * 0.52f, cy + r * 0.18f, r * 1.04f, r * 0.22f, gold);
            break;
        case UnitType::HeroLadyZephyr: // Blizzard Arch-Staff + Ice Star
            UIRenderer::drawRect(cx - r * 0.08f, cy - r * 0.35f, r * 0.16f, r * 1.10f, Color4(0.55f, 0.82f, 1.0f, fg.a));
            glColor4f(cyCol.r, cyCol.g, cyCol.b, cyCol.a);
            drawDiamond(cx, cy - r * 0.42f, r * 0.36f, r * 0.36f);
            break;
        case UnitType::HeroCaptainLyra: // Twin Skybreaker Star-Lances
            glColor4f(0.95f, 0.72f, 0.25f, fg.a);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx, cy - r * 0.80f); glVertex2f(cx - r * 0.58f, cy + r * 0.48f); glVertex2f(cx + r * 0.58f, cy + r * 0.48f);
            glEnd();
            glColor4f(cyCol.r, cyCol.g, cyCol.b, cyCol.a);
            drawDiamond(cx, cy + r * 0.05f, r * 0.26f, r * 0.26f);
            break;
        case UnitType::HeroGrimIronbeard: // Twin Forgemaster Battle-Axe
            UIRenderer::drawRect(cx - r * 0.09f, cy - r * 0.68f, r * 0.18f, r * 1.40f, hi);
            glColor4f(1.0f, 0.52f, 0.18f, fg.a);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx - r * 0.09f, cy - r * 0.35f); glVertex2f(cx - r * 0.72f, cy - r * 0.65f); glVertex2f(cx - r * 0.72f, cy + r * 0.05f);
            glVertex2f(cx + r * 0.09f, cy - r * 0.35f); glVertex2f(cx + r * 0.72f, cy - r * 0.65f); glVertex2f(cx + r * 0.72f, cy + r * 0.05f);
            glEnd();
            break;
        case UnitType::HeroLordDave: // Royal Monarch Crown + Excalibur Star
            glColor4f(gold.r, gold.g, gold.b, gold.a);
            UIRenderer::drawRect(cx - r * 0.56f, cy + r * 0.22f, r * 1.12f, r * 0.34f, gold, true, hi);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx - r * 0.56f, cy + r * 0.22f); glVertex2f(cx - r * 0.48f, cy - r * 0.48f); glVertex2f(cx - r * 0.18f, cy + r * 0.22f);
            glVertex2f(cx - r * 0.20f, cy + r * 0.22f); glVertex2f(cx, cy - r * 0.68f);           glVertex2f(cx + r * 0.20f, cy + r * 0.22f);
            glVertex2f(cx + r * 0.18f, cy + r * 0.22f); glVertex2f(cx + r * 0.48f, cy - r * 0.48f); glVertex2f(cx + r * 0.56f, cy + r * 0.22f);
            glEnd();
            break;
        case UnitType::HeroChronoTraveler: // Space-Time Chrono Compass Halo + Void Star
            glColor4f(0.32f, 0.94f, 1.0f, fg.a);
            drawCircle(cx, cy, r * 0.64f, 18);
            glColor4f(0.08f, 0.12f, 0.22f, 0.92f);
            drawCircle(cx, cy, r * 0.44f, 14);
            glColor4f(0.84f, 0.48f, 1.0f, fg.a);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx, cy - r * 0.60f); glVertex2f(cx - r * 0.28f, cy + r * 0.12f); glVertex2f(cx + r * 0.28f, cy + r * 0.12f);
            glVertex2f(cx, cy + r * 0.60f); glVertex2f(cx - r * 0.28f, cy - r * 0.12f); glVertex2f(cx + r * 0.28f, cy - r * 0.12f);
            glEnd();
            break;
        case UnitType::Priest: // Emerald Healing Cross + Halo
            UIRenderer::drawRect(cx - r * 0.18f, cy - r * 0.62f, r * 0.36f, r * 1.24f, Color4(0.28f, 0.96f, 0.55f, fg.a));
            UIRenderer::drawRect(cx - r * 0.62f, cy - r * 0.18f, r * 1.24f, r * 0.36f, Color4(0.28f, 0.96f, 0.55f, fg.a));
            break;
        case UnitType::BattleMedic: // Medical Kit Satchel with Crimson/White Cross
            UIRenderer::drawRect(cx - r * 0.60f, cy - r * 0.44f, r * 1.20f, r * 0.96f, Color4(0.92f, 0.94f, 0.98f, 0.95f), true, fg);
            UIRenderer::drawRect(cx - r * 0.14f, cy - r * 0.28f, r * 0.28f, r * 0.64f, Color4(0.92f, 0.20f, 0.25f, 0.98f));
            UIRenderer::drawRect(cx - r * 0.32f, cy - r * 0.10f, r * 0.64f, r * 0.28f, Color4(0.92f, 0.20f, 0.25f, 0.98f));
            break;
        case UnitType::ShieldSmith: // Forge Anvil + Rune Shield Spark
            UIRenderer::drawRect(cx - r * 0.62f, cy - r * 0.18f, r * 1.24f, r * 0.38f, Color4(0.45f, 0.62f, 0.85f, 0.95f), true, hi);
            UIRenderer::drawRect(cx - r * 0.36f, cy + r * 0.20f, r * 0.72f, r * 0.38f, Color4(0.32f, 0.45f, 0.65f, 0.95f));
            glColor4f(gold.r, gold.g, gold.b, gold.a);
            drawDiamond(cx, cy - r * 0.48f, r * 0.22f, r * 0.22f);
            break;
        case UnitType::WarDrummer: // War Drum Cylinder + Crossed Drumsticks
            glColor4f(0.82f, 0.45f, 0.15f, fg.a);
            drawCircle(cx, cy + r * 0.08f, r * 0.50f, 12);
            glColor4f(gold.r, gold.g, gold.b, gold.a);
            glBegin(GL_LINES);
            glVertex2f(cx - r * 0.64f, cy - r * 0.68f); glVertex2f(cx + r * 0.15f, cy + r * 0.15f);
            glVertex2f(cx + r * 0.64f, cy - r * 0.68f); glVertex2f(cx - r * 0.15f, cy + r * 0.15f);
            glEnd();
            break;
        case UnitType::AegisKnight: // Sanctuary Energy Dome Arc
            glColor4f(cyCol.r, cyCol.g, cyCol.b, cyCol.a);
            glBegin(GL_LINE_STRIP);
            for (int i = 0; i <= 10; i++) {
                float a = 3.14159f + (float)i * 3.14159f / 10.0f;
                glVertex2f(cx + std::cos(a) * r * 0.68f, cy + r * 0.35f + std::sin(a) * r * 0.82f);
            }
            glEnd();
            UIRenderer::drawRect(cx - r * 0.45f, cy + r * 0.32f, r * 0.90f, r * 0.22f, gold);
            break;
        case UnitType::Alchemist: // Alchemical Potion Flask (Acid & Elixir)
            UIRenderer::drawRect(cx - r * 0.16f, cy - r * 0.68f, r * 0.32f, r * 0.34f, hi);
            glColor4f(0.35f, 0.96f, 0.42f, fg.a);
            drawCircle(cx, cy + r * 0.14f, r * 0.48f, 12);
            break;
        case UnitType::Bannerman: // Winged Boot / Swift Pennant
            glColor4f(0.45f, 0.95f, 0.72f, fg.a);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx - r * 0.65f, cy); glVertex2f(cx + r * 0.65f, cy - r * 0.48f); glVertex2f(cx + r * 0.25f, cy + r * 0.56f);
            glEnd();
            break;
        case UnitType::Chaplain: // Exorcist Holy Tome & Cross
            UIRenderer::drawRect(cx - r * 0.50f, cy - r * 0.56f, r * 1.00f, r * 1.12f, Color4(0.32f, 0.24f, 0.52f, 0.95f), true, gold);
            UIRenderer::drawRect(cx - r * 0.08f, cy - r * 0.36f, r * 0.16f, r * 0.72f, gold);
            UIRenderer::drawRect(cx - r * 0.26f, cy - r * 0.14f, r * 0.52f, r * 0.16f, gold);
            break;
        case UnitType::SupplyQuartermaster: // Gold Supply Crate
            UIRenderer::drawRect(cx - r * 0.56f, cy - r * 0.48f, r * 1.12f, r * 0.96f, Color4(0.60f, 0.42f, 0.18f, 0.95f), true, gold);
            UIRenderer::drawRect(cx - r * 0.26f, cy - r * 0.22f, r * 0.52f, r * 0.44f, gold);
            break;
        case UnitType::SupportThrower: // Radiant Holy Water Grenade Orb
            glColor4f(0.42f, 0.92f, 1.0f, fg.a);
            drawCircle(cx, cy + r * 0.12f, r * 0.45f, 12);
            glColor4f(gold.r, gold.g, gold.b, gold.a);
            UIRenderer::drawRect(cx - r * 0.14f, cy - r * 0.64f, r * 0.28f, r * 0.28f, gold);
            drawDiamond(cx + r * 0.36f, cy - r * 0.52f, r * 0.18f, r * 0.18f);
            break;
        default:
            if (const ExtraTroopSpec* ex = GetExtraTroopSpec(t)) {
                Color4 ar = owned ? ex->armorCol : Color4(0.45f, 0.48f, 0.54f, 0.85f);
                Color4 tr = owned ? ex->trimCol  : gold;
                Color4 cl = owned ? ex->cloakCol : fg;
                if (ex->isFlying) {
                    glColor4f(cl.r, cl.g, cl.b, 0.92f);
                    glBegin(GL_TRIANGLES);
                    glVertex2f(cx - r * 0.10f, cy); glVertex2f(cx - r * 0.86f, cy - r * 0.56f); glVertex2f(cx - r * 0.55f, cy + r * 0.22f);
                    glVertex2f(cx + r * 0.10f, cy); glVertex2f(cx + r * 0.86f, cy - r * 0.56f); glVertex2f(cx + r * 0.55f, cy + r * 0.22f);
                    glEnd();
                }
                switch (ex->weaponStyle) {
                    case 1: // Spear / Halberd / Pike
                        UIRenderer::drawRect(cx - r * 0.34f, cy - r * 0.28f, r * 0.44f, r * 0.56f, ar, true, tr);
                        glColor4f(tr.r, tr.g, tr.b, 0.96f);
                        glLineWidth(2.6f);
                        glBegin(GL_LINES);
                        glVertex2f(cx - r * 0.48f, cy + r * 0.66f); glVertex2f(cx + r * 0.52f, cy - r * 0.52f);
                        glEnd();
                        glColor4f(hi.r, hi.g, hi.b, hi.a);
                        glBegin(GL_TRIANGLES);
                        glVertex2f(cx + r * 0.72f, cy - r * 0.74f); glVertex2f(cx + r * 0.34f, cy - r * 0.54f); glVertex2f(cx + r * 0.56f, cy - r * 0.32f);
                        glEnd();
                        break;
                    case 2: // Bow / Crossbow / Musketeer
                        glColor4f(cl.r, cl.g, cl.b, 0.92f);
                        drawCircle(cx - r * 0.22f, cy, r * 0.28f, 10);
                        glColor4f(tr.r, tr.g, tr.b, 0.95f);
                        glLineWidth(2.8f);
                        glBegin(GL_LINE_STRIP);
                        glVertex2f(cx - r * 0.18f, cy - r * 0.72f);
                        glVertex2f(cx + r * 0.34f, cy - r * 0.26f);
                        glVertex2f(cx + r * 0.34f, cy + r * 0.26f);
                        glVertex2f(cx - r * 0.18f, cy + r * 0.72f);
                        glEnd();
                        glLineWidth(1.8f);
                        glBegin(GL_LINES);
                        glVertex2f(cx - r * 0.52f, cy); glVertex2f(cx + r * 0.68f, cy);
                        glEnd();
                        break;
                    case 3: // Arcane Staff / Spell Orb
                        glColor4f(tr.r, tr.g, tr.b, 0.96f);
                        glLineWidth(2.8f);
                        glBegin(GL_LINES);
                        glVertex2f(cx - r * 0.44f, cy + r * 0.68f); glVertex2f(cx + r * 0.24f, cy - r * 0.28f);
                        glEnd();
                        glColor4f(cl.r, cl.g, cl.b, 0.95f);
                        drawCircle(cx + r * 0.32f, cy - r * 0.38f, r * 0.34f, 14);
                        glColor4f(hi.r, hi.g, hi.b, hi.a);
                        drawCircle(cx + r * 0.32f, cy - r * 0.38f, r * 0.15f, 10);
                        break;
                    case 4: // Heavy Battleaxe / Warhammer
                        UIRenderer::drawRect(cx - r * 0.38f, cy - r * 0.10f, r * 0.28f, r * 0.42f, ar, true, tr);
                        glColor4f(tr.r, tr.g, tr.b, 0.95f);
                        glLineWidth(3.0f);
                        glBegin(GL_LINES);
                        glVertex2f(cx - r * 0.45f, cy + r * 0.68f); glVertex2f(cx + r * 0.42f, cy - r * 0.42f);
                        glEnd();
                        UIRenderer::drawRect(cx + r * 0.04f, cy - r * 0.66f, r * 0.58f, r * 0.40f, ar, true, tr);
                        break;
                    case 5: // Bastion Pavise / Fortress Tower Shield
                        UIRenderer::drawRect(cx - r * 0.54f, cy - r * 0.62f, r * 1.08f, r * 1.18f, ar, true, tr);
                        glColor4f(tr.r, tr.g, tr.b, 0.95f);
                        drawDiamond(cx, cy - r * 0.04f, r * 0.28f, r * 0.36f);
                        break;
                    case 6: // Siege Bombard / Mortar Cannon
                        UIRenderer::drawRect(cx - r * 0.60f, cy + r * 0.06f, r * 1.06f, r * 0.48f, ar, true, tr);
                        glColor4f(tr.r, tr.g, tr.b, 0.96f);
                        drawCircle(cx - r * 0.28f, cy + r * 0.44f, r * 0.28f, 12);
                        glColor4f(cl.r, cl.g, cl.b, 0.95f);
                        drawCircle(cx + r * 0.54f, cy - r * 0.28f, r * 0.24f, 10);
                        break;
                    default: // Sword / Knightly Blade
                        UIRenderer::drawRect(cx - r * 0.46f, cy - r * 0.26f, r * 0.48f, r * 0.54f, ar, true, tr);
                        glColor4f(hi.r, hi.g, hi.b, hi.a);
                        glLineWidth(3.0f);
                        glBegin(GL_LINES);
                        glVertex2f(cx - r * 0.32f, cy + r * 0.52f); glVertex2f(cx + r * 0.58f, cy - r * 0.60f);
                        glEnd();
                        glColor4f(tr.r, tr.g, tr.b, 0.96f);
                        glLineWidth(2.4f);
                        glBegin(GL_LINES);
                        glVertex2f(cx - r * 0.46f, cy + r * 0.24f); glVertex2f(cx + r * 0.02f, cy + r * 0.58f);
                        glEnd();
                        break;
                }
            } else {
                drawDiamond(cx, cy, r * 0.5f, r * 0.5f);
            }
            break;
    }
    glLineWidth(1.0f);
}

static std::string g_stageRewardBannerTitle;
static std::string g_stageRewardBannerDesc;
static Color4 g_stageRewardBannerCol(0.35f, 1.0f, 0.55f);
static std::string g_stageMasteryBannerText;
static Color4 g_stageMasteryBannerCol(0.96f, 0.77f, 0.24f);
static std::string g_stageMatDropBannerText;
static uint64_t g_lastClearHeroExpShown = 0;
static uint64_t g_lastClearHeroCryShown = 0;
struct StageVisualLootCard {
    int iconId;
    std::string qtyTag;
    std::string shortLbl;
    Color4 color;
};
static std::vector<StageVisualLootCard> g_stageVisualDrops;

struct FarmClearSummary {
    int64_t stageCoins = 0;
    int64_t totalDeposit = 0;
    uint64_t heroExpDrop = 0;
    uint64_t heroStoneDrop = 0;
    uint64_t totalDust = 0;
    uint64_t mintedBooks[5] = {};
    int addedGear = 0;
    int totalMats = 0;
};

static FarmClearSummary ExecuteFarmDomainClearRewards(FarmDomainType dom, int tier, int rMult, GameDifficulty diff, bool depositCoins, int64_t existingTotalDeposit, int raidBossIdx = 0) {
    FarmClearSummary out;
    tier = std::clamp(tier, 1, 10);
    bool isBossDom = (dom == FarmDomainType::Boss);
    rMult = isBossDom ? std::clamp(rMult, 1, 7) : std::clamp(rMult, 1, 10);
    raidBossIdx = std::clamp(raidBossIdx, 0, RAID_BOSS_COUNT - 1);
    const RaidBossSpec& rbs = GetRaidBossSpec(raidBossIdx);
    int effTier = isBossDom ? std::clamp(1 + (raidBossIdx * 9) / 11, 1, 10) : tier;
    double raidLootFactor = isBossDom ? (0.65 + rbs.rewardMult * 0.25) : 1.0;
    const DifficultyConfig& clearDc = GetDifficultyConfig(diff);

    out.stageCoins = (int64_t)std::llround((double)CalculateFarmDomainCoins(dom, effTier, clearDc.crRewardMult, rMult) * raidLootFactor);
    if (depositCoins) {
        int64_t bankDividends = g_upgrades.calculateBankInterest(g_upgrades.treasury);
        out.totalDeposit = std::min<int64_t>(MAX_STAGE_COINS_X1 * (int64_t)rMult, out.stageCoins + bankDividends);
        g_upgrades.addCoins(out.totalDeposit);
    } else {
        out.totalDeposit = existingTotalDeposit;
    }

    double expMult = std::pow(2.55, (double)(effTier - 1));
    double dustMult = std::pow(1.65, (double)(effTier - 1));
    double bExp  = (dom == FarmDomainType::Exp) ? 1000.0 : (isBossDom ? 500.0 : 200.0);
    double bDust = isBossDom ? 95.0 : ((dom == FarmDomainType::Forge) ? 45.0 : 12.0);
    int bStn     = isBossDom ? 14 : ((dom == FarmDomainType::Exp) ? 10 : ((dom == FarmDomainType::Forge) ? 8 : 3));

    out.heroExpDrop = (uint64_t)std::llround(bExp * expMult * (double)clearDc.crRewardMult * (double)rMult * raidLootFactor);
    out.heroStoneDrop = (uint64_t)std::llround((double)(bStn * effTier * rMult) * (double)clearDc.crRewardMult * raidLootFactor);
    uint64_t extraDomainDust = (uint64_t)std::llround(bDust * dustMult * (double)clearDc.crRewardMult * (double)rMult * raidLootFactor);

    g_upgrades.awardExpAsBooks(out.heroExpDrop, out.mintedBooks);
    int fGenFed = 0, fGenLv = 0;
    g_upgrades.awardCampaignExpToGenerals(std::max<uint64_t>(100ULL, out.heroExpDrop / 2), fGenFed, fGenLv);
    g_upgrades.heroEnhCrystals += out.heroStoneDrop;
    g_upgrades.forgeDust += extraDomainDust;
    g_lastClearHeroExpShown = out.heroExpDrop;
    g_lastClearHeroCryShown = out.heroStoneDrop;

    // Roll N batches of Campaign/Domain materials (Raid rolls DOUBLE batches + Mythic Boss Relics!)
    int virtualStage = std::clamp(effTier * 24, 1, TOTAL_CAMPAIGN_STAGES);
    int matBatches = rMult * (isBossDom ? 2 : 1);
    CampaignDropSummary totalDrop{};
    auto mergeMat = [&](int mid, int q) {
        for (auto& p : totalDrop.materials) {
            if (p.first == mid) { p.second += q; return; }
        }
        totalDrop.materials.push_back({ mid, q });
    };
    for (int b = 0; b < matBatches; b++) {
        CampaignDropSummary one = RollCampaignMaterialDrops(virtualStage, g_upgrades.materialBag, g_upgrades.forgeDust, static_cast<int>(dom));
        totalDrop.bonusForgeDust += one.bonusForgeDust;
        for (const auto& mp : one.materials) mergeMat(mp.first, mp.second);
    }
    if (isBossDom) {
        static const int kBossBonus[10] = {
            Mat_BrkSolarHeart, Mat_BrkAstralCrown, Mat_DivineGrimoire, Mat_Hypertune, Mat_ExpCore,
            Mat_DragonSeal, 51, 79, 106, 107
        };
        int relQty = 2 + (raidBossIdx / 4);
        for (int br = 0; br < rMult; br++) {
            int bonusA = kBossBonus[(raidBossIdx + br) % 10];
            int bonusB = kBossBonus[(raidBossIdx * 3 + br + 2) % 10];
            g_upgrades.materialBag[bonusA] += (uint64_t)relQty; mergeMat(bonusA, relQty);
            g_upgrades.materialBag[bonusB] += (uint64_t)relQty; mergeMat(bonusB, relQty);
            if (raidBossIdx >= 3) {
                g_upgrades.materialBag[Mat_ChronoCore] += (uint64_t)relQty;
                mergeMat(Mat_ChronoCore, relQty);
            }
        }
    }
    out.totalDust = extraDomainDust + totalDrop.bonusForgeDust;
    for (const auto& mp : totalDrop.materials) out.totalMats += mp.second;

    int gearPerRun = isBossDom ? (3 + raidBossIdx / 2) : ((dom == FarmDomainType::Forge) ? (2 + effTier / 3) : (effTier >= 4 ? 1 : 0));
    int gearDropCnt = std::min(60, gearPerRun * rMult);
    int chestTier = isBossDom ? std::clamp(1 + raidBossIdx / 2, 1, 6) : std::clamp((effTier - 1) / 2, 0, 4);
    for (int gi = 0; gi < gearDropCnt; gi++) {
        if (g_upgrades.gearInventory.size() < UpgradeManager::MAX_GEAR_INVENTORY) {
            g_upgrades.gearInventory.push_back(RollSingleGachaGear(chestTier, g_upgrades.gearNextUid++));
            out.addedGear++;
        }
    }

    g_stageMatDropBannerText = "x" + std::to_string(rMult) + " LOOT: +" + std::to_string(out.totalDust) + " Dust";
    static const char* kBkShort[5] = { "W-BK", "G-BK", "B-BK", "P-BK", "AuBK" };
    static const char* kBkFull[5]  = { "White Book(1K)", "Green Book(12.5K)", "Blue Book(50K)", "Purple Book(200K)", "Gold Book(1M)" };
    static const Color4 kBkCol[5]  = { Color4(0.88f,0.91f,0.96f), Color4(0.32f,0.92f,0.52f), Color4(0.34f,0.76f,1.00f), Color4(0.80f,0.44f,1.00f), Color4(1.00f,0.82f,0.26f) };
    if (out.addedGear > 0) g_stageMatDropBannerText += " | +" + std::to_string(out.addedGear) + " Gacha Gear";
    for (int b = 4; b >= 0; b--) {
        if (out.mintedBooks[b] > 0) g_stageMatDropBannerText += " | +" + std::to_string(out.mintedBooks[b]) + " " + std::string(kBkFull[b]);
    }
    for (const auto& mp : totalDrop.materials) {
        g_stageMatDropBannerText += " | +" + std::to_string(mp.second) + " " + std::string(GetCraftMatName(mp.first));
    }
    g_stageVisualDrops.clear();
    g_stageVisualDrops.push_back({ -1, "+" + formatCurrency(out.totalDeposit), "COINS", Color4(1.0f, 0.86f, 0.24f) });
    g_stageVisualDrops.push_back({ -2, "+" + std::to_string(out.heroExpDrop), "GEN EXP", Color4(0.32f, 0.96f, 0.85f) });
    g_stageVisualDrops.push_back({ -3, "x" + std::to_string(out.heroStoneDrop), "STONES", Color4(0.42f, 0.85f, 1.0f) });
    g_stageVisualDrops.push_back({ -4, "x" + std::to_string(out.totalDust), "DUST", Color4(0.98f, 0.62f, 0.20f) });
    for (int b = 4; b >= 0; b--) {
        if (out.mintedBooks[b] > 0) {
            g_stageVisualDrops.push_back({ -10 - b, "x" + std::to_string(out.mintedBooks[b]), kBkShort[b], kBkCol[b] });
        }
    }
    if (out.addedGear > 0) g_stageVisualDrops.push_back({ -5, "x" + std::to_string(out.addedGear), "ARMOR", Color4(0.84f, 0.46f, 1.0f) });
    for (const auto& mp : totalDrop.materials) {
        g_stageVisualDrops.push_back({ mp.first, "x" + std::to_string(mp.second), GetCraftMatShort(mp.first), GetCraftMatColor(mp.first) });
    }
    if (isBossDom) {
        g_stageRewardBannerTitle = "RAID CLEARED: " + std::string(rbs.name) + " [" + rbs.rankRoman + "] x" + std::to_string(rMult);
        g_stageRewardBannerDesc = "Difficulty: " + std::string(rbs.diffLabel) + " (Loot x" + std::to_string(rbs.rewardMult).substr(0, 4) + ") | WK " +
                                  std::to_string(g_upgrades.getRaidWeeklyRemaining()) + "/7 | MO " + std::to_string(g_upgrades.getRaidMonthlyRemaining()) + "/30";
        g_stageRewardBannerCol = rbs.glowCol;
        g_upgrades.recordRaidBossClear(raidBossIdx, rMult);
    } else {
        g_stageRewardBannerTitle = "RESOURCE STAGE: " + std::string(GetFarmDomainName(dom)) + " [TIER " + GetRomanNumeral(tier) + "] x" + std::to_string(rMult) + " CLEARED!";
        g_stageRewardBannerDesc = "Enemy HP Tier Scale: x" + std::to_string((long long)std::llround(std::min(1e9, GetFarmEnemyHpScale(tier)))) +
                                  " (Nerfed 2.5x) | +" + formatCurrency(out.stageCoins) + "C & x" + std::to_string(rMult) + " Rewards Added!";
        g_stageRewardBannerCol = Color4(1.0f, 0.86f, 0.28f);
        g_upgrades.recordFarmClear(rMult);
    }
    return out;
}

inline void ClampCameraTarget() {
    float aspect = (g_windowHeight > 0) ? ((float)g_windowWidth / (float)g_windowHeight) : 1.7778f;
    float eyeDist = std::hypot(BATTLE_CAM_BASE_Y, BATTLE_CAM_BASE_Z) / std::max(0.50f, g_cameraZoom);
    float tanHalfFov = std::tan(BATTLE_CAM_FOV * 0.5f * 0.01745329f);
    float halfSpanX = eyeDist * tanHalfFov * aspect;
    float halfSpanZ = eyeDist * tanHalfFov * 1.15f;

    float defaultX = GetDefaultCamTargetX();
    float eastEdge = g_game.getFieldMaxX() + 40.0f;
    float westEdge = GameManager::CITY_MIN_X - 40.0f;
    float minX = std::min(defaultX, westEdge + halfSpanX * 0.55f);
    float maxX = std::max(defaultX, eastEdge - halfSpanX * 0.65f);

    float zLimit = g_game.getFieldMaxZ() + 40.0f;
    float minZ = std::min(0.0f, -zLimit + halfSpanZ * 0.45f);
    float maxZ = std::max(0.0f,  zLimit - halfSpanZ * 0.45f);

    g_cameraTargetX = std::clamp(g_cameraTargetX, minX, maxX);
    g_cameraTargetZ = std::clamp(g_cameraTargetZ, minZ, maxZ);
}

inline void ResetBattlefieldCamera() {
    g_cameraZoom = 1.0f;
    g_cameraTargetX = GetDefaultCamTargetX();
    g_cameraTargetZ = GetDefaultCamTargetZ();
    g_isMButtonDragging = false;
    g_isRButtonDragging = false;
    g_isRButtonDown = false;
}

// Forward Declarations
LRESULT CALLBACK WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
void InitOpenGL(HWND hWnd);
void CleanupOpenGL();
void RenderScene();

static bool g_sniperMouseLockedActive = false;

inline void SyncSniperMouseLock() {
    bool shouldLock = (g_hWnd != NULL) &&
                      (g_currentScreen == GameScreen::MinigameSniperDrill) &&
                      g_sniperDrillMinigame.isAimMouseLocked() &&
                      (GetForegroundWindow() == g_hWnd) &&
                      !IsIconic(g_hWnd);
    if (shouldLock) {
        RECT cr{};
        GetClientRect(g_hWnd, &cr);
        POINT tl = { cr.left, cr.top };
        POINT br = { cr.right, cr.bottom };
        ClientToScreen(g_hWnd, &tl);
        ClientToScreen(g_hWnd, &br);
        RECT clipRect = { tl.x, tl.y, br.x, br.y };
        ClipCursor(&clipRect);
        if (!g_sniperMouseLockedActive) {
            ShowCursor(FALSE);
            g_sniperMouseLockedActive = true;
            POINT ctr = { (cr.left + cr.right) / 2, (cr.top + cr.bottom) / 2 };
            ClientToScreen(g_hWnd, &ctr);
            SetCursorPos(ctr.x, ctr.y);
        }
    } else {
        if (g_sniperMouseLockedActive) {
            ClipCursor(NULL);
            ShowCursor(TRUE);
            g_sniperMouseLockedActive = false;
        }
    }
}

void SetScreen(GameScreen screen) {
    GameScreen prev = g_currentScreen;
    if (screen != g_currentScreen) {
        g_game.audio.stopAllSfx();
    }
    if (screen != GameScreen::MinigameSniperDrill) {
        g_sniperDrillMinigame.releaseMouseLock();
    }
    g_currentScreen = screen;
    SyncSniperMouseLock();
    if (screen == GameScreen::Battlefield) {
        if (prev != GameScreen::TomeOfLore && prev != GameScreen::VladNeneCutscene) {
            ResetBattlefieldCamera();
            g_battlePauseMenuOpen = false;
        }
        g_game.audio.playBgmBattle();
    } else if (screen == GameScreen::VladNeneCutscene) {
        g_battlePauseMenuOpen = false;
        g_game.audio.playBgmBattle();
    } else if (screen == GameScreen::Stage11IntroCutscene) {
        g_battlePauseMenuOpen = false;
        g_game.audio.playBgmMenu();
    } else if (screen == GameScreen::TomeOfLore) {
        if (prev == GameScreen::Battlefield) {
            g_game.audio.playBgmBattle();
        } else {
            g_game.audio.playBgmMenu();
        }
    } else if (screen == GameScreen::MinigameBarrelRoll || screen == GameScreen::MinigameSniperDrill || screen == GameScreen::MinigameArcade) {
        g_game.audio.playBgmBattle();
    } else if (screen == GameScreen::LoadingScreen) {
        g_battlePauseMenuOpen = false;
    } else {
        g_battlePauseMenuOpen = false;
        g_menuSnapshotCacheDirty = true;
        g_game.audio.playBgmMenu();
    }
}

inline void LaunchMainCampaignStage(int stageIdx0Based, int runMult) {
    int clampedIdx = std::clamp(stageIdx0Based, 0, TOTAL_CAMPAIGN_STAGES - 1);
    g_deckScrollRow = 0;
    g_mainMenu.selectedStage = clampedIdx;
    g_campaignMap.selectedStage = clampedIdx;
    g_campaignMap.currentAct = clampedIdx / STAGES_PER_ACT + 1;
    g_game.activeCampaignRunMult = std::clamp(runMult, 1, 40);
    GameDifficulty diff = g_upgrades.selectedDifficulty;
    int stgNum = clampedIdx + 1;
    if (g_upgrades.shouldPlayStage11OpeningCutscene(stgNum, diff)) {
        g_stage11CutsceneReplayFromArchive = false;
        SetScreen(GameScreen::Stage11IntroCutscene);
        g_stage11Cutscene.start(&g_game.audio);
    } else if (g_upgrades.shouldPlayPreBattleStory(stgNum, false, -1, diff)) {
        g_storyReplayFromArchive = false;
        g_storyDialogue.startDialogue(stgNum, false, false, -1, false);
        SetScreen(GameScreen::StoryDialogue);
    } else {
        GameManager::clearBattleSnapshot();
        g_game.startStage(clampedIdx, &g_upgrades, g_game.activeCampaignRunMult);
        SetScreen(GameScreen::Battlefield);
    }
}

inline void LaunchCampaignSubStage(int subIdx, int runMult) {
    int sIdx = std::clamp(subIdx, 0, 19);
    int hostStg = GetSubStageHostStageNum(sIdx);
    g_deckScrollRow = 0;
    g_campaignMap.selectedSubStageIdx = sIdx;
    g_game.activeCampaignRunMult = std::clamp(runMult, 1, 40);
    GameDifficulty diff = g_upgrades.selectedDifficulty;
    if (g_upgrades.shouldPlayPreBattleStory(hostStg, true, sIdx, diff)) {
        g_storyReplayFromArchive = false;
        g_storyDialogue.startDialogue(hostStg, false, true, sIdx, false);
        SetScreen(GameScreen::StoryDialogue);
    } else {
        GameManager::clearBattleSnapshot();
        g_game.startSubStage(sIdx, &g_upgrades, g_game.activeCampaignRunMult);
        g_game.isStageIntro = false;
        SetScreen(GameScreen::Battlefield);
    }
}

inline void PlayStoryArchivePendingAudio() {
    if (g_storyArchive.consumeClickSfx()) {
        g_game.audio.playUiClick();
    }
    int vid = g_storyArchive.consumeVoiceId();
    if (vid == 1)      g_game.audio.playXuanYuVoiceIntro();
    else if (vid == 2) g_game.audio.playVladVoiceIntro();
    else if (vid == 3) g_game.audio.playVladVoicePhase2();
    else if (vid == 4) g_game.audio.playChronoVoiceCarrot();
    else if (vid == 5) g_game.audio.playChronoVoiceGiggle();
    else if (vid == 6) g_game.audio.playChronoVoiceJuggle();
    else if (vid == 7) g_game.audio.playChronoVoiceBalance();
    else if (vid == 8) g_game.audio.playChronoVoicePortal();
}

inline void DispatchStoryArchiveAction(StoryArchiveView::Action act) {
    if (act == StoryArchiveView::Action::BackToMainMenu) {
        g_game.audio.playCard();
        SetScreen(GameScreen::MainMenu);
    } else if (act == StoryArchiveView::Action::ReplayPart0Dialogue) {
        g_game.audio.playCard();
        g_storyReplayFromArchive = true;
        g_storyDialogue.startDialogue(g_storyArchive.targetStage, g_storyArchive.targetPostBattle,
                                      g_storyArchive.targetSubStageIdx >= 0, g_storyArchive.targetSubStageIdx, true);
        SetScreen(GameScreen::StoryDialogue);
    } else if (act == StoryArchiveView::Action::ReplayPart1Dialogue) {
        g_game.audio.playCard();
        g_storyReplayFromArchive = true;
        g_storyDialogue.startPart1Dialogue(g_storyArchive.targetPart1Idx, g_storyArchive.targetPart1PureStory, true);
        SetScreen(GameScreen::StoryDialogue);
    } else if (act == StoryArchiveView::Action::ReplayStage11Cutscene) {
        g_game.audio.playCard();
        g_stage11CutsceneReplayFromArchive = true;
        SetScreen(GameScreen::Stage11IntroCutscene);
        g_stage11Cutscene.start(&g_game.audio);
    } else if (act == StoryArchiveView::Action::ReplayVladCutscene) {
        g_game.audio.playCard();
        g_cutsceneReplayFromArchive = true;
        SetScreen(GameScreen::VladNeneCutscene);
        g_vladNeneCutscene.start(&g_game.audio);
    }
}

inline void FinishStage11IntroCutscene() {
    if (g_stage11CutsceneReplayFromArchive) {
        g_stage11CutsceneReplayFromArchive = false;
        g_storyArchive.openForSession(&g_upgrades);
        SetScreen(GameScreen::StoryArchive);
        return;
    }
    g_upgrades.seenStage11IntroCutscene = true;
    g_upgrades.saveGame();
    if (g_upgrades.shouldPlayPreBattleStory(1, false, -1, g_upgrades.selectedDifficulty)) {
        g_storyReplayFromArchive = false;
        g_storyDialogue.startDialogue(1, false, false, -1, false);
        SetScreen(GameScreen::StoryDialogue);
    } else {
        GameManager::clearBattleSnapshot();
        g_game.startStage(0, &g_upgrades, g_game.activeCampaignRunMult);
        SetScreen(GameScreen::Battlefield);
    }
}

inline void FinishVladNeneCutscene() {
    if (g_cutsceneReplayFromArchive) {
        g_cutsceneReplayFromArchive = false;
        g_storyArchive.openForSession(&g_upgrades);
        SetScreen(GameScreen::StoryArchive);
    } else {
        SetScreen(GameScreen::Battlefield);
    }
}

inline void FinishStoryDialogue() {
    if (g_storyReplayFromArchive || g_storyDialogue.isArchiveReplay) {
        g_storyReplayFromArchive = false;
        g_storyDialogue.isArchiveReplay = false;
        g_storyArchive.openForSession(&g_upgrades);
        SetScreen(GameScreen::StoryArchive);
        return;
    }
    if (g_storyDialogue.isPostBattle) {
        if (g_game.activeDifficulty == GameDifficulty::Normal) {
            g_upgrades.markStorySeen(g_storyDialogue.currentStage, true, g_storyDialogue.isSubStageDialogue, g_storyDialogue.subStageIdx);
            g_upgrades.saveGame();
        }
        SetScreen(GameScreen::StageClear);
        return;
    }
    if (g_storyDialogue.part1StageIdx >= 0) {
        if (g_storyDialogue.isPart1StoryNode) {
            int idx = std::clamp(g_storyDialogue.part1StageIdx, 0, PART1_STAGE_COUNT - 1);
            const Part1StageSpec& psp = GetPart1StageSpec(idx);
            g_game.isEndlessMode = false;
            g_game.isSubStageMode = false;
            g_game.isFarmDomainMode = false;
            g_game.isPart1Mode = true;
            g_game.activePart1StageIdx = idx;
            g_game.isThirdPersonBattleMode = false;
            g_game.isOpenWorldMode = false;
            g_game.isPart1StoryClear = true;
            g_game.activeCampaignRunMult = 1;
            g_game.currentStage = TOTAL_CAMPAIGN_STAGES + 1 + idx;
            g_game.stageRewardAmount = psp.coinReward;
            g_game.rewardClaimed = false;
            g_game.isStageWon = true;
            g_game.isStageLost = false;
            SetScreen(GameScreen::StageClear);
        } else {
            GameManager::clearBattleSnapshot();
            g_tpCamInitialized = false;
            g_tpLastHeroPtr = nullptr;
            g_game.startPart1CombatStage(g_storyDialogue.part1StageIdx, &g_upgrades);
            SetScreen(GameScreen::Battlefield);
        }
        return;
    }
    if (g_upgrades.selectedDifficulty == GameDifficulty::Normal) {
        g_upgrades.markStorySeen(g_storyDialogue.currentStage, false, g_storyDialogue.isSubStageDialogue, g_storyDialogue.subStageIdx);
        g_upgrades.saveGame();
    }
    GameManager::clearBattleSnapshot();
    if (g_storyDialogue.isSubStageDialogue && g_storyDialogue.subStageIdx >= 0) {
        g_game.startSubStage(g_storyDialogue.subStageIdx, &g_upgrades, g_game.activeCampaignRunMult);
        g_game.isStageIntro = false;
    } else {
        int stgIdx = std::clamp(g_storyDialogue.currentStage - 1, 0, TOTAL_CAMPAIGN_STAGES - 1);
        g_mainMenu.selectedStage = stgIdx;
        g_game.startStage(stgIdx, &g_upgrades, g_game.activeCampaignRunMult);
    }
    SetScreen(GameScreen::Battlefield);
}

inline void OpenBattlePauseMenu() {
    g_battlePauseMenuOpen = true;
    g_game.isPaused = true;
    g_game.isGeneralCommandMenuOpen = false;
    g_game.selectedCardIndex = -1;
    g_game.audio.stopAllSfx();
    g_game.audio.playCard();
    if (!g_game.isStageWon && !g_game.isStageLost && !g_game.isStageIntro) {
        g_game.saveBattleSnapshot();
    }
    g_upgrades.saveGame();
    g_autoSaveToastTimer = 2.0f;
}

inline void CloseBattlePauseMenu() {
    g_battlePauseMenuOpen = false;
    g_game.isPaused = false;
    g_game.audio.playCard();
}

inline void SaveBattleAndGoTo(GameScreen dest) {
    if (!g_coop.isInRoom() && !g_game.isStageWon && !g_game.isStageLost && !g_game.isStageIntro) {
        g_game.saveBattleSnapshot();
    }
    if (g_coop.isInRoom()) {
        g_coop.closeRoom();
    }
    g_upgrades.saveGame();
    g_battlePauseMenuOpen = false;
    g_game.isPaused = false;
    g_autoSaveToastTimer = 2.4f;
    g_game.audio.playCard();
    SetScreen(dest);
}

inline void ActivateLoggedInAccount() {
    const AccountRecord* rec = g_accounts.getActiveAccount();
    if (!rec) return;
    g_upgrades.setAccountSaveFilename(rec->saveFile);
    GameManager::setBattleSaveFilename(rec->battleSaveFile);
    g_upgrades.loadGame();
    g_campaignMap.selectedDifficulty = g_upgrades.selectedDifficulty;
    g_campaignMap.maxUnlockedStage = g_upgrades.getDifficultyProgressStage(g_campaignMap.selectedDifficulty);
    g_campaignMap.selectedStage = std::clamp(g_campaignMap.maxUnlockedStage, 0, TOTAL_CAMPAIGN_STAGES - 1);
    g_campaignMap.currentAct = g_campaignMap.selectedStage / STAGES_PER_ACT + 1;
    g_mainMenu.selectedStage = g_campaignMap.selectedStage;
    g_mainMenu.selectedDifficulty = g_upgrades.selectedDifficulty;
    g_mainMenu.coopInputName = rec->username;
    g_menuSnapshotCacheDirty = true;
    SetScreen(GameScreen::MainMenu);
}

inline void LogoutCurrentAccount() {
    g_asyncSaver.shutdown();
    if (g_accounts.isLoggedIn()) {
        g_upgrades.saveGame();
        g_upgrades.saveSettingsConfig();
    }
    g_accounts.logout();
    g_upgrades.resetToFreshProfile();
    g_upgrades.setAccountSaveFilename("medieval_save.dat");
    GameManager::setBattleSaveFilename("medieval_battle_autosave.dat");
    g_mainMenu.hasResumeBattle = false;
    g_cachedResumeLabel.clear();
    g_menuSnapshotCacheDirty = true;
    SetScreen(GameScreen::AccountAuth);
}

void SetDisplayMode(HWND hWnd, int modeIdx);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    WNDCLASSEXW wc = { 0 };
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.hIcon = (HICON)LoadImageW(hInstance, MAKEINTRESOURCEW(1), IMAGE_ICON, 32, 32, LR_DEFAULTCOLOR);
    if (!wc.hIcon) wc.hIcon = LoadIconW(NULL, MAKEINTRESOURCEW(32512));
    wc.hIconSm = (HICON)LoadImageW(hInstance, MAKEINTRESOURCEW(1), IMAGE_ICON, 16, 16, LR_DEFAULTCOLOR);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.lpszClassName = L"MedievalTowerDefense3D";

    if (!RegisterClassExW(&wc)) {
        MessageBoxW(NULL, L"Failed to register window class.", L"Error", MB_ICONERROR);
        return 1;
    }

    // Prioritize Fullscreen on Startup
    g_windowWidth = GetSystemMetrics(SM_CXSCREEN);
    g_windowHeight = GetSystemMetrics(SM_CYSCREEN);

    g_hWnd = CreateWindowExW(
        WS_EX_APPWINDOW,
        wc.lpszClassName,
        L"Human vs Undead (HvU)",
        WS_POPUP | WS_VISIBLE,
        0, 0,
        g_windowWidth, g_windowHeight,
        NULL, NULL, hInstance, NULL
    );

    if (!g_hWnd) {
        MessageBoxW(NULL, L"Failed to create game window.", L"Error", MB_ICONERROR);
        return 1;
    }

    InitOpenGL(g_hWnd);
    // Enter progressive startup Loading Screen immediately instead of freezing on a black window
    g_loadingStage = 0;
    g_loadingProgress = 0.04f;
    g_loadingVisualProgress = 0.0f;
    g_loadingTimer = 0.0f;
    g_loadingStatusText = "LOADING ROYAL ARCHIVES & SETTINGS...";
    SetScreen(GameScreen::LoadingScreen);

    // High performance timing (1ms OS timer precision for smooth 30 FPS & 60 FPS pacing)
    timeBeginPeriod(1);
    LARGE_INTEGER freq, lastTime, currentTime;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&lastTime);

    MSG msg;
    while (g_running) {
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                g_running = false;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        if (!g_running) break;

        QueryPerformanceCounter(&currentTime);
        float dt = (float)(currentTime.QuadPart - lastTime.QuadPart) / (float)freq.QuadPart;
        lastTime = currentTime;

        // Allow larger frame dt ceiling so high speed multipliers remain true real-time without slow-motion throttling
        if (dt > 0.16f) dt = 0.16f;
        g_globalTime += dt;
        if (g_currentScreen != GameScreen::LoadingScreen) {
            g_upgrades.totalPlayTimeSec += static_cast<double>(dt);
            g_coop.pollNetwork(dt);
            if (g_coop.pendingMatchStart) {
                g_coop.pendingMatchStart = false;
                GameManager::clearBattleSnapshot();
                g_deckScrollRow = 0;
                g_upgrades.selectedDifficulty = (GameDifficulty)std::clamp((int)g_coop.startedMatchInfo.difficulty, 0, 4);
                if (g_coop.startedMatchInfo.isEndless) {
                    g_game.startEndlessMode(&g_upgrades);
                } else {
                    g_game.startStage(std::clamp(g_coop.startedMatchInfo.stageIdx, 0, TOTAL_CAMPAIGN_STAGES - 1), &g_upgrades);
                }
                g_game.isStageIntro = false;
                SetScreen(GameScreen::Battlefield);
            }
        }

        // Non-blocking Live Autosave (only after startup loading completes AND user is logged in!)
        g_autoSaveTimer += dt;
        g_autoSaveToastCooldown += dt;
        if (g_autoSaveToastTimer > 0.0f) g_autoSaveToastTimer = std::max(0.0f, g_autoSaveToastTimer - dt);
        if (g_currentScreen != GameScreen::LoadingScreen && g_currentScreen != GameScreen::AccountAuth &&
            g_accounts.isLoggedIn() && !g_upgrades.saveWriteLocked && g_autoSaveTimer >= 5.0f) {
            g_autoSaveTimer = 0.0f;
            static std::vector<uint8_t> s_saveScratch;
            static std::vector<uint8_t> s_battleScratch;
            g_upgrades.buildSaveBytes(s_saveScratch);
            std::string mainSavePath = g_upgrades.getSaveFilePath();
            std::string battleSavePath = GameManager::resolveBattleSavePath(nullptr);
            bool saveBattleNow = (g_currentScreen == GameScreen::Battlefield &&
                                  !g_game.isStageWon && !g_game.isStageLost && !g_game.isStageIntro);
            if (saveBattleNow && g_game.buildBattleSnapshotBytes(s_battleScratch)) {
                g_asyncSaver.submit(s_saveScratch, &s_battleScratch, mainSavePath, battleSavePath);
            } else {
                g_asyncSaver.submit(s_saveScratch, nullptr, mainSavePath, battleSavePath);
            }
            if (g_autoSaveToastCooldown >= 15.0f) {
                g_autoSaveToastCooldown = 0.0f;
                g_autoSaveToastTimer = 2.2f;
            }
        }

        // Update Game Loop
        if (g_currentScreen == GameScreen::Battlefield) {
            if (g_battlePauseMenuOpen) {
                g_game.isPaused = true;
            } else if (g_game.isStageIntro) {
                // Tactical Post-Dialogue Camera Pan: Castle -> East Undead Scout View -> Return to Castle
                float t = g_game.stageIntroTimer;
                float startX = -220.0f;
                float eastX = g_game.getEnemySpawnX() - 280.0f;
                float defX = GetDefaultCamTargetX();
                auto smoothstep01 = [](float u) {
                    u = std::clamp(u, 0.0f, 1.0f);
                    return u * u * (3.0f - 2.0f * u);
                };
                if (t < 1.00f) {
                    g_cameraTargetX = startX + (eastX - startX) * smoothstep01(t / 1.00f);
                } else if (t < 1.85f) {
                    g_cameraTargetX = eastX;
                } else if (t < 2.75f) {
                    g_cameraTargetX = eastX + (defX - eastX) * smoothstep01((t - 1.85f) / 0.90f);
                } else {
                    g_cameraTargetX = defX;
                }
                g_cameraTargetZ = 0.0f;
                g_cameraZoom = 1.0f;
            } else if (GetForegroundWindow() == g_hWnd && !g_isBoxSelecting && !g_battlePauseMenuOpen) {
                bool genActive = g_game.hasActiveGeneral();
                bool keyW = (GetAsyncKeyState('W') & 0x8000) != 0;
                bool keyA = (GetAsyncKeyState('A') & 0x8000) != 0;
                bool keyS = (GetAsyncKeyState('S') & 0x8000) != 0;
                bool keyD = (GetAsyncKeyState('D') & 0x8000) != 0;
                bool keyShift = (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;

                if (genActive && !g_game.isPaused) {
                    bool wasdMoving = (keyW || keyA || keyS || keyD);
                    g_game.setActiveGeneralCardFlight(keyShift, wasdMoving);
                    if (wasdMoving) {
                        float heroCtrlDt = dt * std::min(GetEffectiveSimSpeedMultiplier(g_game.gameSpeed), 3.0f);
                        if (g_game.isThirdPersonBattleMode) {
                            g_game.controlActiveGeneralThirdPerson(keyW, keyA, keyS, keyD, g_tpCamYaw, heroCtrlDt, keyShift);
                        } else {
                            g_game.controlActiveGeneralWASD(keyW, keyA, keyS, keyD, heroCtrlDt, keyShift);
                        }
                    }
                }

                // IME-safe edge-triggered skill & swap hotkeys
                if (g_game.isOpenWorldMode) {
                    static bool s_prevOwSkill[3] = { false, false, false };
                    const int owSkillVks[3] = { 'Q', 'E', 'R' };
                    for (int sk = 0; sk < 3; ++sk) {
                        bool down = (GetAsyncKeyState(owSkillVks[sk]) & 0x8000) != 0;
                        if (genActive && !g_game.isPaused && down && !s_prevOwSkill[sk]) {
                            g_game.activateGeneralSkill(sk);
                        }
                        s_prevOwSkill[sk] = down;
                    }
                    static bool s_prevOwSwap[5] = { false, false, false, false, false };
                    for (int sw = 0; sw < 5; ++sw) {
                        bool down = ((GetAsyncKeyState('1' + sw) & 0x8000) != 0) ||
                                    ((GetAsyncKeyState(VK_NUMPAD1 + sw) & 0x8000) != 0);
                        if (!g_game.isPaused && down && !s_prevOwSwap[sw]) {
                            if (sw < g_game.openWorldSlotCount) {
                                if (Unit* switched = g_game.swapActiveGeneralToSlot(sw)) {
                                    g_game.audio.playChip();
                                    g_game.addFloatingText("SWAP [" + std::to_string(sw + 1) + "] -> " + switched->name,
                                                           switched->pos + Vec3(0, 38, 0), Color4(0.38f, 0.96f, 0.92f));
                                } else {
                                    g_game.audio.playChip();
                                    Unit* ag = g_game.getActiveGeneral();
                                    if (ag) {
                                        g_game.addFloatingText("SLOT [" + std::to_string(sw + 1) + "] KO!",
                                                               ag->pos + Vec3(0, 34, 0), Color4(1.0f, 0.42f, 0.36f));
                                    }
                                }
                            }
                        }
                        s_prevOwSwap[sw] = down;
                    }
                } else {
                    static bool s_prevSkillKey[3] = { false, false, false };
                    for (int sk = 0; sk < 3; ++sk) {
                        bool down = ((GetAsyncKeyState('1' + sk) & 0x8000) != 0) ||
                                    ((GetAsyncKeyState(VK_NUMPAD1 + sk) & 0x8000) != 0);
                        if (genActive && !g_game.isPaused && down && !s_prevSkillKey[sk]) {
                            g_game.activateGeneralSkill(sk);
                        }
                        s_prevSkillKey[sk] = down;
                    }
                }

                if (g_game.isThirdPersonBattleMode) {
                    if (GetAsyncKeyState(VK_LEFT) & 0x8000)  { g_tpCamDesiredYaw -= 2.1f * dt; g_tpCamYaw -= 2.1f * dt; }
                    if (GetAsyncKeyState(VK_RIGHT) & 0x8000) { g_tpCamDesiredYaw += 2.1f * dt; g_tpCamYaw += 2.1f * dt; }
                    if (GetAsyncKeyState(VK_UP) & 0x8000)    { g_tpCamPitch = std::clamp(g_tpCamPitch - 1.1f * dt, 0.06f, 0.62f); }
                    if (GetAsyncKeyState(VK_DOWN) & 0x8000)  { g_tpCamPitch = std::clamp(g_tpCamPitch + 1.1f * dt, 0.06f, 0.62f); }
                } else {
                // 1. Keyboard Camera Pan (Arrows always; WASD when no General is active)
                float keyPanSpeed = 920.0f / std::sqrt(std::max(0.50f, g_cameraZoom));
                bool moved = false;
                if ((!genActive && keyA) || (GetAsyncKeyState(VK_LEFT) & 0x8000)) {
                    g_cameraTargetX -= keyPanSpeed * dt;
                    moved = true;
                }
                if ((!genActive && keyD) || (GetAsyncKeyState(VK_RIGHT) & 0x8000)) {
                    g_cameraTargetX += keyPanSpeed * dt;
                    moved = true;
                }
                if ((!genActive && keyW) || (GetAsyncKeyState(VK_UP) & 0x8000)) {
                    g_cameraTargetZ -= keyPanSpeed * dt;
                    moved = true;
                }
                if ((!genActive && keyS) || (GetAsyncKeyState(VK_DOWN) & 0x8000)) {
                    g_cameraTargetZ += keyPanSpeed * dt;
                    moved = true;
                }

                // 2. Edge Scrolling (Screen borders like Age of Empires)
                POINT pt;
                if (GetCursorPos(&pt) && ScreenToClient(g_hWnd, &pt)) {
                    if (pt.x >= 0 && pt.x <= g_windowWidth && pt.y >= 0 && pt.y <= g_windowHeight) {
                        float edgeMargin = 22.0f;
                        float edgePanSpeed = 840.0f / std::sqrt(std::max(0.50f, g_cameraZoom));
                        if (pt.x <= edgeMargin) {
                            g_cameraTargetX -= edgePanSpeed * dt;
                            moved = true;
                        } else if (pt.x >= (float)g_windowWidth - edgeMargin) {
                            g_cameraTargetX += edgePanSpeed * dt;
                            moved = true;
                        }
                        if (pt.y <= edgeMargin) {
                            g_cameraTargetZ -= edgePanSpeed * dt;
                            moved = true;
                        } else if (pt.y >= (float)g_windowHeight - edgeMargin) {
                            g_cameraTargetZ += edgePanSpeed * dt;
                            moved = true;
                        }
                    }
                }

                if (moved) {
                    ClampCameraTarget();
                }
                }
            }
            if (g_game.isThirdPersonBattleMode && g_game.hasActiveGeneral()) {
                UpdateThirdPersonCamera(dt, false);
            }

            // Hold-LMB Rapid Batch Deployment Loop (works both when holding steady on map AND sweeping across lanes!)
            if (g_isDragDeployingCard) {
                if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) == 0 || g_battlePauseMenuOpen) {
                    FinishBatchCardDeployment();
                } else if (!g_game.isStageIntro && g_game.selectedCardIndex >= 0 && g_game.selectedCardIndex < (int)g_game.deck.size()) {
                    g_dragDeployIntervalCd -= dt * std::min(GetEffectiveSimSpeedMultiplier(g_game.gameSpeed), 4.0f);
                    if (g_dragDeployIntervalCd <= 0.0f) {
                        DeckGridLayout holdDeckL = ComputeDeckGridLayout(g_windowWidth, g_windowHeight);
                        if (g_mouseY > 50 && (float)g_mouseY < holdDeckL.catBarY) {
                            Vec3 probeGround = ScreenToGround(g_mouseX, g_mouseY);
                            float distW = std::hypot(probeGround.x - g_dragDeployLastX, probeGround.z - g_dragDeployLastZ);
                            Vec3 placedGround;
                            if (TryDeploySelectedCardAt(g_mouseX, g_mouseY, true, &placedGround, distW < 10.0f)) {
                                g_dragDeployCount++;
                                g_dragDeployIntervalCd = 0.105f; // Dedicated rapid-summon interval cooldown
                                g_dragDeployLastX = placedGround.x;
                                g_dragDeployLastZ = placedGround.z;
                            } else {
                                g_dragDeployIntervalCd = 0.045f;
                            }
                        }
                    }
                }
            }

            // Fixed-step sub-stepping at high game speeds (up to 10.0x) with Host/Guest Co-op sync
            if (g_coop.isHost()) {
                for (const auto& dr : g_coop.pendingGuestDeploys) {
                    UnitType reqType = static_cast<UnitType>(dr.unitTypeId);
                    int baseC = GetUnitBaseGoldCost(reqType);
                    for (const auto& c : g_game.deck) {
                        if (c.type == reqType) { baseC = c.cost; break; }
                    }
                    int effCost = g_upgrades.getEffectiveCost(reqType, baseC);
                    if (g_game.gold >= effCost) {
                        g_game.gold -= effCost;
                        if (reqType == UnitType::Cannonball) {
                            g_game.queueSiegeLaunch(true, dr.x, dr.z, &g_upgrades);
                        } else if (reqType == UnitType::ExplosiveBarrel) {
                            g_game.queueSiegeLaunch(false, dr.x, dr.z, &g_upgrades);
                        } else {
                            g_game.spawnDefender(reqType, dr.x, dr.z, &g_upgrades);
                        }
                        g_game.addFloatingText("P" + std::to_string((int)dr.senderSlot + 1) + " DEPLOYED!", Vec3(dr.x, 18.0f, dr.z), Color4(0.45f, 0.96f, 1.0f));
                    }
                }
                g_coop.pendingGuestDeploys.clear();
            }

            if (g_coop.isGuest()) {
                // Guest receives authoritative shared gold, Castle HP, Wave & Host-controlled Game Speed
                if (g_coop.hasNewStateSync) {
                    g_coop.hasNewStateSync = false;
                    g_game.gold = g_coop.latestStateSync.sharedGold;
                    g_game.castleHp = g_coop.latestStateSync.castleHp;
                    g_game.castleMaxHp = g_coop.latestStateSync.castleMaxHp;
                    g_game.gameSpeed = g_coop.latestStateSync.gameSpeed;
                    g_game.isPaused = (g_coop.latestStateSync.isPaused != 0);
                    g_game.currentWave = g_coop.latestStateSync.currentWave;
                    g_game.totalWaves = g_coop.latestStateSync.totalWaves;
                    if (g_coop.latestStateSync.isWon) g_game.isStageWon = true;
                    if (g_coop.latestStateSync.isLost) g_game.isStageLost = true;
                }
                // Advance only card cooldowns cleanly locally for responsive HUD
                for (auto& c : g_game.deck) {
                    if (!g_game.isPaused && c.currentCd > 0.0f) {
                        c.currentCd = std::max(0.0f, c.currentCd - dt * std::max(0.5f, g_game.gameSpeed));
                    }
                }
            } else {
                g_game.update(dt, &g_upgrades);
                if (g_game.pendingNenePossessionPersist) {
                    g_game.pendingNenePossessionPersist = false;
                    if (!g_game.isEndlessMode && !g_upgrades.isNenePossessed) {
                        g_upgrades.isNenePossessed = true;
                        g_upgrades.saveGame();
                    }
                }
                if (g_game.pendingVladNene520Cutscene) {
                    g_game.pendingVladNene520Cutscene = false;
                    if (g_upgrades.shouldPlayVlad520Cutscene(g_game.activeDifficulty)) {
                        g_upgrades.seenVladCutscene = true;
                        g_upgrades.saveGame();
                        g_cutsceneReplayFromArchive = false;
                        SetScreen(GameScreen::VladNeneCutscene);
                        g_vladNeneCutscene.start(&g_game.audio);
                    }
                }
            }

            if (g_coop.isHost()) {
                g_coopSyncTimer += dt;
                if (g_coopSyncTimer >= 0.055f) {
                    g_coopSyncTimer = 0.0f;
                    CoopStateSync st{};
                    st.sharedGold = g_game.gold;
                    st.castleHp = g_game.castleHp;
                    st.castleMaxHp = g_game.castleMaxHp;
                    st.gameSpeed = g_game.gameSpeed;
                    st.currentWave = g_game.currentWave;
                    st.totalWaves = g_game.totalWaves;
                    st.endlessDay = g_game.endlessDay;
                    st.isPaused = g_game.isPaused ? 1 : 0;
                    st.isWon = g_game.isStageWon ? 1 : 0;
                    st.isLost = g_game.isStageLost ? 1 : 0;
                    st.stageIdx = g_game.currentStage;
                    st.isEndless = g_game.isEndlessMode ? 1 : 0;

                    std::vector<CoopNetUnit> netUnits;
                    netUnits.reserve(std::min((size_t)120, g_game.defenders.size() + g_game.zombies.size()));
                    for (const auto& d : g_game.defenders) {
                        if (d->isDead) continue;
                        if (netUnits.size() >= 65) break;
                        netUnits.push_back({ (uint16_t)d->type, 1, 0, d->pos.x, d->pos.y, d->pos.z, d->currentHp / std::max(1.0f, d->maxHp) });
                    }
                    for (const auto& z : g_game.zombies) {
                        if (z->isDead) continue;
                        if (netUnits.size() >= 120) break;
                        netUnits.push_back({ (uint16_t)z->type, 0, 0, z->pos.x, z->pos.y, z->pos.z, z->currentHp / std::max(1.0f, z->maxHp) });
                    }
                    g_coop.hostBroadcastMatchState(st, netUnits);
                }
            }

            if (g_game.isStageWon && g_currentScreen == GameScreen::Battlefield) {
                g_asyncSaver.clearPendingBattle();
                GameManager::clearBattleSnapshot();
                g_game.audio.playFanfare();
                if (g_upgrades.shouldPlayPostBattleStory(g_game.currentStage, g_game.isSubStageMode, g_game.activeSubStageIdx, g_game.activeDifficulty)) {
                    g_storyReplayFromArchive = false;
                    g_storyDialogue.startDialogue(g_game.currentStage, true, g_game.isSubStageMode, g_game.activeSubStageIdx, false);
                    SetScreen(GameScreen::StoryDialogue);
                } else {
                    SetScreen(GameScreen::StageClear);
                }
            } else if (g_game.isStageLost && g_currentScreen == GameScreen::Battlefield) {
                g_asyncSaver.clearPendingBattle();
                GameManager::clearBattleSnapshot();
                if (g_game.isFarmDomainMode && !g_game.farmStaminaRefunded) {
                    int refundAmt = (g_game.activeFarmStaminaSpent > 0)
                        ? g_game.activeFarmStaminaSpent
                        : (GetFarmStaminaCost(g_game.activeFarmDomain) * std::clamp(g_game.activeFarmRunMult, 1, 10));
                    g_game.farmStaminaRefunded = true;
                    g_game.lastRefundedFarmStamina = refundAmt;
                    g_upgrades.refundFarmStamina(refundAmt);
                    if (g_game.activeFarmDomain == FarmDomainType::Boss && !g_game.farmRaidQuotaRefunded) {
                        g_game.farmRaidQuotaRefunded = true;
                        g_upgrades.refundRaidAttempts(std::clamp(g_game.activeFarmRunMult, 1, 7));
                        g_mainMenu.farmModalMsg = "RAID FAILED - REFUNDED +" + std::to_string(refundAmt) + " STAMINA & RAID ATTEMPT!";
                    } else {
                        g_mainMenu.farmModalMsg = "RESOURCE STAGE FAILED - REFUNDED +" + std::to_string(refundAmt) + " STAMINA!";
                    }
                } else {
                    g_upgrades.saveGame();
                }
                SetScreen(GameScreen::GameOver);
            }
        } else if (g_currentScreen == GameScreen::LoadingScreen) {
            g_loadingTimer += dt;
            g_loadingVisualProgress += (g_loadingProgress - g_loadingVisualProgress) * std::min(1.0f, dt * 16.0f);
            if (g_loadingTimer >= 0.016f) {
                g_loadingTimer = 0.0f;
                if (g_loadingStage == 0) {
                    g_accounts.loadAccounts();
                    g_upgrades.loadSettingsConfig();
                    if (const AccountRecord* activeRec = g_accounts.getActiveAccount()) {
                        g_upgrades.setAccountSaveFilename(activeRec->saveFile);
                        GameManager::setBattleSaveFilename(activeRec->battleSaveFile);
                        g_upgrades.loadGame();
                    } else {
                        g_upgrades.resetToFreshProfile();
                    }
                    if (g_upgrades.cfgDisplayModeIdx != 0) {
                        SetDisplayMode(g_hWnd, g_upgrades.cfgDisplayModeIdx);
                    }
                    g_mainMenu.masterVol = g_upgrades.cfgMasterVol;
                    g_mainMenu.bgmVol = g_upgrades.cfgBgmVol;
                    g_mainMenu.sfxVol = g_upgrades.cfgSfxVol;
                    g_mainMenu.displayModeIdx = g_upgrades.cfgDisplayModeIdx;
                    g_mainMenu.fpsCapMode = g_upgrades.cfgFpsCapMode;
                    g_loadingStage = 1;
                    g_loadingProgress = 0.16f;
                    g_loadingStatusText = "INITIALIZING AUDIO MIXER & TACTILE UI SFX...";
                } else if (g_loadingStage == 1) {
                    g_game.init(false);
                    g_game.audio.setVolumes(g_upgrades.cfgMasterVol, g_upgrades.cfgBgmVol, g_upgrades.cfgSfxVol);
                    if (g_upgrades.cfgMuted != g_game.audio.getIsMuted()) {
                        g_game.audio.toggleMute();
                    }
                    g_game.audio.playBgmMenu();
                    UIRenderer::s_onUiHoverFn = [](uint32_t) { g_game.audio.playHover(); };
                    UIRenderer::s_onUiClickFn = []() { g_game.audio.playUiClick(); };
                    g_loadingStage = 2;
                    g_loadingProgress = 0.34f;
                    g_loadingStatusText = "COMPILING 3D DISPLAY LISTS & FRUSTUM ENGINE...";
                } else if (g_loadingStage == 2) {
                    static int s_vrmPreloadCursor = 0;
                    if (s_vrmPreloadCursor == 0) {
                        GlbCharacterRegistry::instance().ensureGlCompiled();
                        Renderer3D::drawBox(1.0f, 1.0f, 1.0f, Color4(1, 1, 1));
                        Renderer3D::drawCylinder(1.0f, 1.0f, 1.0f, 10, Color4(1, 1, 1));
                        Renderer3D::drawCone(1.0f, 1.0f, 10, Color4(1, 1, 1));
                        Renderer3D::drawDome(1.0f, 3, 10, Color4(1, 1, 1));
                        Renderer3D::drawOctahedron(1.0f, Color4(1, 1, 1));
                        Renderer3D::drawSphere(1.0f, 3, 10, Color4(1, 1, 1));
                    }
                    bool vrmsDone = GlbCharacterRegistry::instance().prewarmNextVrmSlot(s_vrmPreloadCursor);
                    g_loadingProgress = 0.24f + 0.28f * ((float)s_vrmPreloadCursor / (float)VrmSlot::Count);
                    if (vrmsDone) {
                        g_loadingStage = 3;
                        g_loadingProgress = 0.52f;
                        g_loadingStatusText = "BUILDING 3D CITADEL & BATTLEFIELD GEOMETRY...";
                    } else {
                        g_loadingStatusText = "PRELOADING HERO 3D MODELS (" + std::to_string(s_vrmPreloadCursor) + "/" + std::to_string((int)VrmSlot::Count) + ")...";
                    }
                } else if (g_loadingStage == 3) {
                    ModelDrawer::drawBattlefield(false);
                    g_loadingStage = 4;
                    g_loadingProgress = 0.70f;
                    g_loadingStatusText = "INDEXING 479-UNIT CODEX & TIER LIST SPECTRUM...";
                } else if (g_loadingStage == 4) {
                    g_tomeOfLore.init();
                    g_loadingStage = 5;
                    g_loadingProgress = 0.84f;
                    g_loadingStatusText = "SYNCHRONIZING CAMPAIGN & WI-FI CO-OP...";
                } else if (g_loadingStage == 5) {
                    g_campaignMap.selectedDifficulty = g_upgrades.selectedDifficulty;
                    g_campaignMap.maxUnlockedStage = g_upgrades.getDifficultyProgressStage(g_campaignMap.selectedDifficulty);
                    g_campaignMap.selectedStage = std::clamp(g_campaignMap.maxUnlockedStage, 0, TOTAL_CAMPAIGN_STAGES - 1);
                    g_campaignMap.currentAct = g_campaignMap.selectedStage / STAGES_PER_ACT + 1;
                    g_mainMenu.selectedStage = g_campaignMap.selectedStage;
                    g_mainMenu.selectedDifficulty = g_upgrades.selectedDifficulty;
                    if (const AccountRecord* activeRec = g_accounts.getActiveAccount()) {
                        g_mainMenu.coopInputName = activeRec->username;
                    }
                    g_coop.ensureWsa();
                    g_loadingStage = 6;
                    g_loadingProgress = 0.90f;
                    g_loadingStatusText = "COMPOSING JAPANESE ORCHESTRAL OST IN BACKGROUND...";
                } else if (g_loadingStage == 6) {
                    int aStg = g_game.audio.getAsyncInitStage();
                    g_loadingProgress = std::max(g_loadingProgress, 0.88f + 0.03f * (float)aStg);
                    if (aStg >= 3) {
                        g_loadingStage = 7;
                        g_loadingProgress = 1.0f;
                        g_loadingStatusText = "READY FOR ROYAL COMMAND!";
                    }
                } else if (g_loadingStage >= 7 && g_loadingVisualProgress >= 0.97f) {
                    g_loadingVisualProgress = 1.0f;
                    if (g_accounts.isLoggedIn()) {
                        ActivateLoggedInAccount();
                    } else {
                        SetScreen(GameScreen::AccountAuth);
                    }
                }
            }
        } else if (g_currentScreen == GameScreen::StoryDialogue) {
            g_storyDialogue.update(dt);
        } else if (g_currentScreen == GameScreen::VladNeneCutscene) {
            g_vladNeneCutscene.update(dt, &g_game.audio);
            if (g_vladNeneCutscene.finished) {
                FinishVladNeneCutscene();
            }
        } else if (g_currentScreen == GameScreen::Stage11IntroCutscene) {
            g_stage11Cutscene.update(dt, &g_game.audio);
            if (g_stage11Cutscene.finished) {
                FinishStage11IntroCutscene();
            }
        } else if (g_currentScreen == GameScreen::SkinShop || g_currentScreen == GameScreen::UpgradeMenu) {
            g_skinShop.update(dt);
        } else if (g_currentScreen == GameScreen::Casino) {
            g_casino.update(dt, g_upgrades, g_game.audio, &g_coop);
        } else if (g_currentScreen == GameScreen::MinigameMenu) {
            g_minigameSelect.update(dt);
        } else if (g_currentScreen == GameScreen::MinigameBarrelRoll) {
            g_barrelRollMinigame.update(dt, &g_game.audio, &g_upgrades);
        } else if (g_currentScreen == GameScreen::MinigameSniperDrill) {
            g_sniperDrillMinigame.update(dt, &g_game.audio, &g_upgrades);
            SyncSniperMouseLock();
        } else if (g_currentScreen == GameScreen::MinigameArcade) {
            g_arcadeMinigame.update(dt, &g_game.audio);
        }

        if (!IsIconic(g_hWnd)) {
            RenderScene();
            SwapBuffers(g_hDC);
            // Smooth Fixed-Deadline Frame Pacing Limiter (0 = 24 FPS, 1 = 30 FPS, 2 = 60 FPS, 3 = UNLOCKED)
            double targetFrameSec = (g_upgrades.cfgFpsCapMode == 0) ? (1.0 / 24.0)
                                  : ((g_upgrades.cfgFpsCapMode == 1) ? (1.0 / 30.0)
                                  : ((g_upgrades.cfgFpsCapMode == 2) ? (1.0 / 60.0) : 0.0));
            static LARGE_INTEGER s_nextFrameTarget = { 0 };
            static double s_lastTargetFrameSec = -1.0;
            if (targetFrameSec > 0.0) {
                LARGE_INTEGER nowCount;
                QueryPerformanceCounter(&nowCount);
                LONGLONG stepTicks = (LONGLONG)std::llround(targetFrameSec * (double)freq.QuadPart);
                if (s_nextFrameTarget.QuadPart == 0 || s_lastTargetFrameSec != targetFrameSec ||
                    nowCount.QuadPart > s_nextFrameTarget.QuadPart + stepTicks) {
                    s_nextFrameTarget.QuadPart = currentTime.QuadPart + stepTicks;
                } else {
                    s_nextFrameTarget.QuadPart += stepTicks;
                }
                s_lastTargetFrameSec = targetFrameSec;
                double remainSec = (double)(s_nextFrameTarget.QuadPart - nowCount.QuadPart) / (double)freq.QuadPart;
                while (remainSec > 0.0025) {
                    Sleep(1);
                    QueryPerformanceCounter(&nowCount);
                    remainSec = (double)(s_nextFrameTarget.QuadPart - nowCount.QuadPart) / (double)freq.QuadPart;
                }
                while (remainSec > 0.0004) {
                    Sleep(0);
                    QueryPerformanceCounter(&nowCount);
                    remainSec = (double)(s_nextFrameTarget.QuadPart - nowCount.QuadPart) / (double)freq.QuadPart;
                }
                while (remainSec > 0.0) {
                    YieldProcessor();
                    QueryPerformanceCounter(&nowCount);
                    remainSec = (double)(s_nextFrameTarget.QuadPart - nowCount.QuadPart) / (double)freq.QuadPart;
                }
            } else {
                s_nextFrameTarget.QuadPart = 0;
                s_lastTargetFrameSec = 0.0;
            }
        } else {
            Sleep(16);
        }
    }

    timeEndPeriod(1);
    g_asyncSaver.shutdown();
    if (g_accounts.isLoggedIn()) {
        if (g_currentScreen == GameScreen::Battlefield && !g_game.isStageWon && !g_game.isStageLost && !g_game.isStageIntro) {
            g_game.saveBattleSnapshot();
        }
        g_upgrades.saveGame();
        g_upgrades.saveSettingsConfig();
    }
    CleanupOpenGL();
    return (int)msg.wParam;
}

void InitOpenGL(HWND hWnd) {
    g_hDC = GetDC(hWnd);

    PIXELFORMATDESCRIPTOR pfd = { 0 };
    pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 32;
    pfd.cDepthBits = 24;
    pfd.iLayerType = PFD_MAIN_PLANE;

    int format = ChoosePixelFormat(g_hDC, &pfd);
    SetPixelFormat(g_hDC, format, &pfd);

    g_hRC = wglCreateContext(g_hDC);
    wglMakeCurrent(g_hDC, g_hRC);

    // Disable driver VSync stall so QPC frame pacing stays rock-steady without 60->30Hz judder
    typedef BOOL (WINAPI *PFNWGLSWAPINTERVALEXTPROC)(int);
    PFNWGLSWAPINTERVALEXTPROC wglSwapInterval = (PFNWGLSWAPINTERVALEXTPROC)wglGetProcAddress("wglSwapIntervalEXT");
    if (wglSwapInterval) wglSwapInterval(0);

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Initialize TrueType anti-aliased font rendering
    UIRenderer::initFonts(g_hDC);
}

void CleanupOpenGL() {
    CleanupCardAvatarTextures();
    UIRenderer::cleanupFonts();
    if (g_hRC) {
        wglMakeCurrent(NULL, NULL);
        wglDeleteContext(g_hRC);
        g_hRC = NULL;
    }
    if (g_hDC && g_hWnd) {
        ReleaseDC(g_hWnd, g_hDC);
        g_hDC = NULL;
    }
}

static GLdouble g_3dModelMatrix[16] = { 0 };
static GLdouble g_3dProjMatrix[16] = { 0 };
static GLint g_3dViewport[4] = { 0 };
static bool g_has3dMatrices = false;

// Convert 2D screen coordinates to ground plane (Y = 0) in 3D using mathematically exact camera projection
static Vec3 ScreenToGround(int screenX, int screenY) {
    int winW = (g_windowWidth > 0) ? g_windowWidth : 1280;
    int winH = (g_windowHeight > 0) ? g_windowHeight : 720;
    float nx = ((float)screenX / (float)winW) * 2.0f - 1.0f;
    float ny = 1.0f - ((float)screenY / (float)winH) * 2.0f;
    float aspect = (float)winW / (float)winH;
    float tanHalfFov = std::tan(BATTLE_CAM_FOV * 0.5f / 180.0f * 3.14159265f);

    Vec3 forward = Vec3(0.0f, -BATTLE_CAM_BASE_Y, -BATTLE_CAM_BASE_Z).normalized();
    Vec3 right(1.0f, 0.0f, 0.0f);
    Vec3 up = Vec3(0.0f, -forward.z, forward.y).normalized();

    Vec3 rayDir = (forward + right * (nx * tanHalfFov * aspect) + up * (ny * tanHalfFov)).normalized();
    if (std::abs(rayDir.y) > 0.001f) {
        float eyeY = GetBattleCamEyeY();
        float eyeZ = GetBattleCamEyeZ();
        float t = -eyeY / rayDir.y;
        float gx = g_cameraTargetX + rayDir.x * t;
        float gz = eyeZ + rayDir.z * t;
        return Vec3(gx, 0.0f, gz);
    }

    return Vec3(g_cameraTargetX, 0.0f, g_cameraTargetZ);
}

inline bool IsSingleDeployCardType(UnitType t) {
    return (t == UnitType::Cannonball || t == UnitType::ExplosiveBarrel || t == UnitType::ColossusCyclops
            || IsGeneralUnitType(t) || IsWuVillageUnit(t));
}

static void FinishBatchCardDeployment() {
    if (!g_isDragDeployingCard) return;
    if (g_dragDeployCount > 0 && g_game.selectedCardIndex >= 0 && g_game.selectedCardIndex < (int)g_game.deck.size()) {
        auto& card = g_game.deck[g_game.selectedCardIndex];
        if (g_dragDeployCount >= 2) {
            // Separate Batch Cooldown specifically for rapid multi-deployments
            float batchCd = std::clamp(3.2f + (float)g_dragDeployCount * 0.45f, card.cooldown * 0.80f, card.cooldown * 1.45f);
            card.currentCd = batchCd;
            card.batchCdTotal = batchCd;
            card.isBatchCooldown = true;
        } else {
            card.currentCd = card.cooldown;
            card.batchCdTotal = card.cooldown;
            card.isBatchCooldown = false;
        }
    }
    if (g_dragDeployCount > 0 || !g_dragDeployStartedInDeck) {
        g_game.selectedCardIndex = -1;
    }
    g_isDragDeployingCard = false;
    g_dragDeployStartedInDeck = false;
    g_dragDeployCount = 0;
    g_dragDeployIntervalCd = 0.0f;
    g_dragDeployLastX = 1e9f;
    g_dragDeployLastZ = 1e9f;
    ReleaseCapture();
}

struct Stage11TutorialSpotlight {
    float hx, hy, hw, hh;
    bool  requiresRmb;
    int   targetCardIdx;
    float fallbackWorldX;
    float fallbackWorldZ;
    const char* pointerTag;
};

inline Stage11TutorialSpotlight ComputeStage11TutorialSpotlight(int winW, int winH, int step) {
    Stage11TutorialSpotlight sp{};
    float rw = (float)std::max(640, winW);
    float rh = (float)std::max(480, winH);
    DeckGridLayout deckL = ComputeDeckGridLayout((int)rw, (int)rh);
    int s = std::clamp(step, 0, 4);

    // Locate Knight card index cleanly inside row 0 (All tab)
    int knightIdx = 0;
    for (int i = 0; i < (int)g_game.deck.size(); i++) {
        if (g_game.deck[i].type == UnitType::Knight) {
            knightIdx = i;
            break;
        }
    }
    sp.targetCardIdx  = knightIdx;
    sp.fallbackWorldX = CASTLE_WALL_X + 100.0f;
    sp.fallbackWorldZ = 0.0f;

    auto projectWorld = [&](const Vec3& wp, float& outX, float& outY) -> bool {
        if (!g_has3dMatrices || g_3dViewport[3] <= 0) return false;
        GLdouble sx = 0.0, sy = 0.0, sz = 0.0;
        if (gluProject((GLdouble)wp.x, (GLdouble)wp.y, (GLdouble)wp.z,
                       g_3dModelMatrix, g_3dProjMatrix, g_3dViewport,
                       &sx, &sy, &sz) == GL_TRUE && sz >= 0.0 && sz <= 1.0) {
            outX = (float)sx;
            outY = (float)(g_3dViewport[3] - sy);
            return true;
        }
        return false;
    };

    const Unit* firstDef = nullptr;
    for (const auto& d : g_game.defenders) {
        if (d && !d->isDead && d->type != UnitType::ExplosiveBarrel) {
            firstDef = d.get();
            break;
        }
    }

    if (s == 0) {
        // STEP 1/5: Click Knight Card on bottom deck
        const auto& deckRows = BuildDeckDisplayRows(deckL.cols);
        float cx = deckL.startX;
        float cy = deckL.deckBarY + 4.0f + 20.0f;
        if (!deckRows.empty()) {
            const auto& row0 = deckRows[0].cardIndices;
            for (size_t col = 0; col < row0.size(); col++) {
                if (g_game.deck[row0[col]].type == UnitType::Knight) {
                    sp.targetCardIdx = row0[col];
                    cx = deckL.startX + (float)col * (deckL.cardW + deckL.colGap);
                    break;
                }
            }
        }
        sp.hx = std::max(4.0f, cx - 4.0f);
        sp.hy = std::max(4.0f, cy - 4.0f);
        sp.hw = deckL.cardW + 8.0f;
        sp.hh = deckL.cardH + 8.0f;
        sp.requiresRmb = false;
        sp.pointerTag = "CLICK TO SELECT KNIGHT CARD!";
    } else if (s == 1) {
        // STEP 2/5: Click inside green grass deploy zone to deploy Knight
        float minX = 1e9f, minY = 1e9f, maxX = -1e9f, maxY = -1e9f;
        bool okProj = true;
        const float xs[2] = { CASTLE_WALL_X + 35.0f, CASTLE_WALL_X + 185.0f };
        const float zs[2] = { -68.0f, 68.0f };
        for (int xi = 0; xi < 2; xi++) {
            for (int zi = 0; zi < 2; zi++) {
                float px = 0.0f, py = 0.0f;
                if (projectWorld(Vec3(xs[xi], 0.0f, zs[zi]), px, py)) {
                    minX = std::min(minX, px); maxX = std::max(maxX, px);
                    minY = std::min(minY, py); maxY = std::max(maxY, py);
                } else {
                    okProj = false;
                }
            }
        }
        if (okProj && maxX > minX + 40.0f && maxY > minY + 30.0f) {
            sp.hx = std::clamp(minX, 60.0f, rw - 240.0f);
            sp.hy = std::clamp(minY, 58.0f, deckL.catBarY - 120.0f);
            sp.hw = std::clamp(maxX - sp.hx, 160.0f, rw - sp.hx - 60.0f);
            sp.hh = std::clamp(maxY - sp.hy, 100.0f, deckL.catBarY - sp.hy - 12.0f);
        } else {
            sp.hx = rw * 0.34f;
            sp.hy = rh * 0.34f;
            sp.hw = rw * 0.28f;
            sp.hh = std::min(rh * 0.24f, deckL.catBarY - sp.hy - 14.0f);
        }
        sp.requiresRmb = false;
        sp.pointerTag = "CLICK GREEN GRASS TO DEPLOY!";
    } else if (s == 2) {
        // STEP 3/5: Left-click deployed Knight on battlefield to select
        float px = rw * 0.45f, py = rh * 0.42f;
        if (firstDef) {
            projectWorld(firstDef->pos + Vec3(0.0f, 8.0f, 0.0f), px, py);
        } else {
            projectWorld(Vec3(sp.fallbackWorldX, 8.0f, 0.0f), px, py);
        }
        sp.hw = 112.0f;
        sp.hh = 112.0f;
        sp.hx = std::clamp(px - sp.hw * 0.5f, 40.0f, rw - sp.hw - 40.0f);
        sp.hy = std::clamp(py - sp.hh * 0.5f, 54.0f, deckL.catBarY - sp.hh - 10.0f);
        sp.requiresRmb = false;
        sp.pointerTag = "LEFT-CLICK TO SELECT KNIGHT!";
    } else if (s == 3) {
        // STEP 4/5: Right-click target ground spot to issue Move command
        Vec3 basePos = firstDef ? firstDef->pos : Vec3(sp.fallbackWorldX, 0.0f, 0.0f);
        sp.fallbackWorldX = basePos.x + 85.0f;
        sp.fallbackWorldZ = basePos.z;
        float px = rw * 0.58f, py = rh * 0.42f;
        projectWorld(Vec3(sp.fallbackWorldX, 0.0f, sp.fallbackWorldZ), px, py);
        sp.hw = 148.0f;
        sp.hh = 112.0f;
        sp.hx = std::clamp(px - sp.hw * 0.5f, 40.0f, rw - sp.hw - 40.0f);
        sp.hy = std::clamp(py - sp.hh * 0.5f, 54.0f, deckL.catBarY - sp.hh - 10.0f);
        sp.requiresRmb = true;
        sp.pointerTag = "RIGHT-CLICK TO MOVE UNIT!";
    } else {
        // STEP 5/5: Click [AUTO] HUD button to complete Stage 1-1 forced guide & begin combat
        BattleHudLayout hudL = ComputeBattleHudLayout((int)rw);
        sp.hx = std::max(0.0f, hudL.autoX - 4.0f);
        sp.hy = 4.0f;
        sp.hw = hudL.autoW + 8.0f;
        sp.hh = 42.0f;
        sp.requiresRmb = false;
        sp.pointerTag = "CLICK [AUTO] TO START BATTLE!";
    }
    sp.hx = std::clamp(sp.hx, 0.0f, rw);
    sp.hy = std::clamp(sp.hy, 0.0f, rh);
    sp.hw = std::clamp(sp.hw, 16.0f, rw - sp.hx);
    sp.hh = std::clamp(sp.hh, 16.0f, rh - sp.hy);
    return sp;
}

inline void DrawSpotlightDim50(int winW, int winH, float hx, float hy, float hw, float hh, float pulseT) {
    float rw = (float)std::max(1, winW);
    float rh = (float)std::max(1, winH);
    float cx = std::clamp(hx, 0.0f, rw);
    float cy = std::clamp(hy, 0.0f, rh);
    float ceX = std::clamp(hx + hw, cx, rw);
    float ceY = std::clamp(hy + hh, cy, rh);
    float cw = ceX - cx;
    float ch = ceY - cy;

    // 50% dark mask everywhere EXCEPT the exact required spotlight region
    const Color4 dim50(0.0f, 0.0f, 0.0f, 0.50f);
    if (cy > 0.0f)            UIRenderer::drawRect(0.0f, 0.0f, rw, cy, dim50);
    if (rh - ceY > 0.0f)      UIRenderer::drawRect(0.0f, ceY, rw, rh - ceY, dim50);
    if (cx > 0.0f && ch > 0)  UIRenderer::drawRect(0.0f, cy, cx, ch, dim50);
    if (rw - ceX > 0 && ch>0) UIRenderer::drawRect(ceX, cy, rw - ceX, ch, dim50);

    // Bright pulsing gold/cyan highlight frame strictly OUTSIDE the cutout interior
    float p = 0.55f + 0.45f * std::sin(pulseT * 5.2f);
    Color4 ringCol(0.98f, 0.80f + 0.16f * p, 0.22f + 0.25f * p, 0.96f);
    float t = 3.0f;
    UIRenderer::drawRect(cx - t, cy - t, cw + 2.0f * t, t, ringCol);
    UIRenderer::drawRect(cx - t, ceY,    cw + 2.0f * t, t, ringCol);
    UIRenderer::drawRect(cx - t, cy,     t, ch, ringCol);
    UIRenderer::drawRect(ceX,    cy,     t, ch, ringCol);
}

static bool TryDeploySelectedCardAt(int mx, int my, bool isDragStroke, Vec3* outGround, bool addStationaryScatter) {
    if (g_game.isStageIntro || g_game.selectedCardIndex < 0 || g_game.selectedCardIndex >= (int)g_game.deck.size()) {
        return false;
    }
    auto& card = g_game.deck[g_game.selectedCardIndex];
    Vec3 ground = ScreenToGround(mx, my);
    if (addStationaryScatter) {
        ground.x += (float)(rand() % 15 - 7);
        ground.z += (float)(rand() % 15 - 7);
    }
    if (outGround) *outGround = ground;

    bool allowEnemyZone = (card.type == UnitType::Cannonball || card.type == UnitType::ExplosiveBarrel || card.type == UnitType::ColossusCyclops);
    bool validPlacement = g_game.isPlayableDeployPos(ground.x, ground.z, allowEnemyZone);
    int effCost = g_upgrades.getEffectiveCost(card.type, card.cost);
    if (!validPlacement || !IsCardUsableNow(card) || g_game.gold < effCost) {
        return false;
    }
    if (!isDragStroke && card.currentCd > 0.0f) {
        return false;
    }
    if (IsGeneralUnitType(card.type) && g_game.countLivingDefendersOfType(card.type) >= 1) {
        if (!isDragStroke) {
            g_game.addFloatingText("THIS GENERAL IS ALREADY ACTIVE! (DEPLOY OTHER GENERALS!)", ground + Vec3(0, 20, 0), Color4(1.0f, 0.45f, 0.3f));
        }
        return false;
    }
    if (IsWuVillageUnit(card.type) && g_game.countLivingDefendersOfType(card.type) >= 1) {
        if (!isDragStroke) {
            g_game.addFloatingText("WU VILLAGE LEGEND: MAX 1 ACTIVE ON FIELD!", ground + Vec3(0, 20, 0), Color4(1.0f, 0.72f, 0.28f));
        }
        return false;
    }
    bool exemptFieldCap = (card.type == UnitType::Cannonball || card.type == UnitType::ExplosiveBarrel || GetUltimateTroopSpec(card.type) != nullptr);
    if (!exemptFieldCap && g_game.countLivingDefenders() >= GameManager::MAX_FIELD_DEFENDERS) {
        if (!isDragStroke) {
            g_game.addFloatingText("FIELD TROOP LIMIT (" + std::to_string(GameManager::MAX_FIELD_DEFENDERS) + "/" +
                                   std::to_string(GameManager::MAX_FIELD_DEFENDERS) + ") REACHED!",
                                   ground + Vec3(0, 22, 0), Color4(1.0f, 0.36f, 0.28f));
        }
        return false;
    }
    if (const UltimateTroopSpec* usp = GetUltimateTroopSpec(card.type)) {
        int uQty = g_upgrades.getUnitDeployCount(card.type);
        int reqSac = usp->sacrificeCount * uQty;
        if (!g_game.canSummonUltimate(card.type, uQty)) {
            int sacNow = g_game.countSacrificeableForUltimate(card.type);
            g_game.selectedCardIndex = -1;
            g_game.addFloatingText("SACRIFICE BLOCKED: NEED " + std::to_string(reqSac) + "x " + usp->sacBaseName + " (" + std::to_string(sacNow) + "/" + std::to_string(reqSac) + ")!",
                                   ground + Vec3(0, 24, 0), Color4(1.0f, 0.32f, 0.28f));
            return false;
        }
    }

    if (g_coop.isGuest()) {
        g_coop.sendDeployRequest(card.type, ground.x, ground.z);
        g_game.audio.playCard();
        g_game.addFloatingText("ALLY DEPLOY REQUESTED!", ground + Vec3(0, 18, 0), Color4(0.45f, 0.96f, 1.0f));
        if (IsSingleDeployCardType(card.type)) {
            card.currentCd = card.cooldown;
            card.isBatchCooldown = false;
            g_game.selectedCardIndex = -1;
        }
        if (outGround) *outGround = ground;
        return true;
    }

    g_game.gold -= effCost;

    if (card.type == UnitType::Cannonball) {
        g_game.queueSiegeLaunch(true, ground.x, ground.z, &g_upgrades);
    } else if (card.type == UnitType::ExplosiveBarrel) {
        g_game.queueSiegeLaunch(false, ground.x, ground.z, &g_upgrades);
    } else {
        if (g_game.isOverWater(ground.x, ground.z, 8.0f)) {
            const UltimateTroopSpec* uFly = GetUltimateTroopSpec(card.type);
            bool cardIsFlying = (card.type == UnitType::SkyRider || card.type == UnitType::Valkyrie || card.type == UnitType::ArcaneAirship || (uFly && uFly->isFlying));
            if (const ExtraTroopSpec* esp = GetExtraTroopSpec(card.type)) cardIsFlying = esp->isFlying;
            if (!cardIsFlying) {
                g_game.snapToDryLand(ground, 8.0f, 1.0f);
            }
        }
        g_game.spawnDefender(card.type, ground.x, ground.z, &g_upgrades);
    }

    // Capitalist Extortion Check: if any single deploy takes >= 100,000 G, >100 Rebel Citizens revolt out of Citadel!
    if (effCost >= 100000) {
        g_game.spawnCitadelTaxRebellion(effCost);
    }

    if (IsSingleDeployCardType(card.type)) {
        card.currentCd = card.cooldown;
        card.isBatchCooldown = false;
        g_game.selectedCardIndex = -1;
    }
    if (outGround) *outGround = ground;
    return true;
}


static bool g_isFullscreen = true;
static RECT g_prevWindowRect = { 100, 100, 1380, 820 };

void SetDisplayMode(HWND hWnd, int modeIdx) {
    DWORD dwStyle = GetWindowLong(hWnd, GWL_STYLE);
    int sw = GetSystemMetrics(SM_CXSCREEN);
    int sh = GetSystemMetrics(SM_CYSCREEN);

    if (modeIdx <= 0) {
        // Switch to Borderless Fullscreen
        GetWindowRect(hWnd, &g_prevWindowRect);
        SetWindowLong(hWnd, GWL_STYLE, (dwStyle & ~WS_OVERLAPPEDWINDOW) | WS_POPUP);
        SetWindowPos(hWnd, HWND_TOP, 0, 0, sw, sh, SWP_FRAMECHANGED | SWP_SHOWWINDOW);
        g_isFullscreen = true;
        g_mainMenu.displayModeIdx = 0;
        return;
    }

    static const int PRESET_W[5] = { 0, 1920, 1600, 1280, 1024 };
    static const int PRESET_H[5] = { 0, 1080, 900, 720, 600 };
    int idx = std::clamp(modeIdx, 1, 4);
    int winW = std::min(PRESET_W[idx], std::max(800, sw - 24));
    int winH = std::min(PRESET_H[idx], std::max(540, sh - 64));

    SetWindowLong(hWnd, GWL_STYLE, (dwStyle & ~WS_POPUP) | WS_OVERLAPPEDWINDOW);
    int wx = std::max(0, (sw - winW) / 2);
    int wy = std::max(0, (sh - winH) / 2);
    RECT wr = { wx, wy, wx + winW, wy + winH };
    AdjustWindowRect(&wr, WS_OVERLAPPEDWINDOW, FALSE);
    SetWindowPos(hWnd, HWND_NOTOPMOST, wr.left, wr.top, wr.right - wr.left, wr.bottom - wr.top, SWP_FRAMECHANGED | SWP_SHOWWINDOW);
    g_isFullscreen = false;
    g_mainMenu.displayModeIdx = idx;
}

void ToggleFullscreen(HWND hWnd) {
    SetDisplayMode(hWnd, g_isFullscreen ? 3 : 0);
    g_upgrades.cfgDisplayModeIdx = g_mainMenu.displayModeIdx;
    g_upgrades.saveSettingsConfig();
}

static bool g_mouseInsideClient = false;

static void SyncAndPersistSettings() {
    g_upgrades.cfgMasterVol = g_mainMenu.masterVol;
    g_upgrades.cfgBgmVol = g_mainMenu.bgmVol;
    g_upgrades.cfgSfxVol = g_mainMenu.sfxVol;
    g_upgrades.cfgMuted = g_game.audio.getIsMuted();
    g_upgrades.cfgDisplayModeIdx = g_mainMenu.displayModeIdx;
    g_upgrades.cfgFpsCapMode = g_mainMenu.fpsCapMode;
    g_upgrades.saveSettingsConfig();
    g_upgrades.saveGame();
}

LRESULT CALLBACK WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_SETCURSOR: {
            if (LOWORD(lParam) == HTCLIENT) {
                SetCursor(NULL);
                return TRUE;
            }
            return DefWindowProcW(hWnd, uMsg, wParam, lParam);
        }

        case WM_MOUSELEAVE: {
            g_mouseInsideClient = false;
            return 0;
        }

        case WM_SIZE: {
            g_windowWidth = LOWORD(lParam);
            g_windowHeight = HIWORD(lParam);
            return 0;
        }

        case WM_LBUTTONDOWN: {
            int mx = LOWORD(lParam);
            int my = HIWORD(lParam);

            if (g_currentScreen != GameScreen::LoadingScreen && g_currentScreen != GameScreen::Battlefield) {
                UIRenderer::notifyClick();
            }

            if (g_currentScreen == GameScreen::AccountAuth) {
                bool reqExit = false;
                if (g_accounts.handleClick(mx, my, g_windowWidth, g_windowHeight, reqExit)) {
                    g_game.audio.playGold();
                    ActivateLoggedInAccount();
                } else if (reqExit) {
                    PostQuitMessage(0);
                }
                return 0;
            }

            if (g_currentScreen == GameScreen::MainMenu) {
                auto action = g_mainMenu.handleMouseClick(mx, my, g_windowWidth, g_windowHeight, &g_upgrades);
                if (g_mainMenu.isDraggingScrollbar || g_mainMenu.activeVolSlider >= 0) {
                    SetCapture(hWnd);
                }
                if (g_mainMenu.consumeAudioSettingsChanged()) {
                    g_game.audio.setVolumes(g_mainMenu.masterVol, g_mainMenu.bgmVol, g_mainMenu.sfxVol);
                    SyncAndPersistSettings();
                }
                if (action == MainMenuView::MenuAction::OpenCampaignMap || action == MainMenuView::MenuAction::StartCampaign) {
                    // Open Interactive Realm Campaign Map to choose stage & difficulty
                    g_campaignMap.selectedDifficulty = g_upgrades.selectedDifficulty;
                    g_campaignMap.maxUnlockedStage = g_upgrades.getDifficultyProgressStage(g_campaignMap.selectedDifficulty);
                    g_campaignMap.selectedStage = std::clamp(g_mainMenu.selectedStage, 0, g_campaignMap.maxUnlockedStage);
                    g_campaignMap.currentAct = g_campaignMap.selectedStage / STAGES_PER_ACT + 1;
                    g_campaignMap.showEndlessModal = false;
                    SyncCampaignMapPartState();
                    SetScreen(GameScreen::CampaignMap);
                } else if (action == MainMenuView::MenuAction::DifficultyChanged) {
                    g_upgrades.selectedDifficulty = g_mainMenu.selectedDifficulty;
                    g_upgrades.saveSettingsConfig();
                    g_upgrades.saveGame();
                    g_campaignMap.selectedDifficulty = g_mainMenu.selectedDifficulty;
                    g_upgrades.saveGame();
                } else if (action == MainMenuView::MenuAction::StartEndlessMode) {
                    GameManager::clearBattleSnapshot();
                    g_deckScrollRow = 0;
                    g_game.startEndlessMode(&g_upgrades);
                    SetScreen(GameScreen::Battlefield);
                } else if (action == MainMenuView::MenuAction::StartFarmDomain) {
                    if (!g_upgrades.isFarmUnlocked()) {
                        g_mainMenu.showFarmModal = false;
                        g_mainMenu.mainMenuToast = "RESOURCE STAGE & RAID UNLOCK IN ACT 2 (REACH STAGE 2-1)!";
                        g_mainMenu.mainMenuToastAt = -1.0f;
                        return 0;
                    }
                    GameManager::clearBattleSnapshot();
                    g_deckScrollRow = 0;
                    g_cameraZoom = 1.0f;
                    g_cameraTargetX = GetDefaultCamTargetX();
                    g_cameraTargetZ = 0.0f;
                    g_game.startFarmDomain(g_mainMenu.selectedFarmDomain, g_mainMenu.selectedFarmTier, &g_upgrades,
                                           g_mainMenu.selectedFarmMult, g_mainMenu.selectedRaidBossIdx);
                    SetScreen(GameScreen::Battlefield);
                } else if (action == MainMenuView::MenuAction::ResumeSavedBattle) {
                    g_deckScrollRow = 0;
                    if (g_game.loadBattleSnapshot(&g_upgrades)) {
                        if (!g_game.isEndlessMode) {
                            g_mainMenu.selectedStage = std::clamp(g_game.currentStage - 1, 0, TOTAL_CAMPAIGN_STAGES - 1);
                            g_campaignMap.selectedStage = g_mainMenu.selectedStage;
                        }
                        g_cameraZoom = 1.0f;
                        g_cameraTargetX = GetDefaultCamTargetX();
                        g_cameraTargetZ = GetDefaultCamTargetZ();
                        SetScreen(GameScreen::Battlefield);
                    }
                } else if (action == MainMenuView::MenuAction::OpenMinigames) {
                    if (!g_upgrades.isMinigameUnlocked()) {
                        g_game.audio.playChip();
                        return 0;
                    }
                    g_minigameReturnScreen = GameScreen::MainMenu;
                    g_minigameSelect.returnToCampaign = false;
                    SetScreen(GameScreen::MinigameMenu);
                } else if (action == MainMenuView::MenuAction::OpenUpgrades) {
                    // Open Unified Royal Citadel Shop (Exchange + Skins)
                    g_skinShop.gachaModalOpen = false;
                    g_skinShop.skinGachaModalOpen = false;
                    SetScreen(GameScreen::UpgradeMenu);
                } else if (action == MainMenuView::MenuAction::OpenSkinShop) {
                    g_skinShop.standaloneGearMode = false;
                    g_skinShop.showFullStatsModal = false;
                    g_skinShop.showMilestoneTab = false;
                    g_skinShop.showShopTroopsTab = false;
                    g_skinShop.showGachaTab = false;
                    g_skinShop.showEquipTab = false;
                    g_skinShop.gachaModalOpen = false;
                    g_skinShop.skinGachaModalOpen = false;
                    g_skinShop.cosmeticSubFilter = -1;
                    g_upgradeMenu.mainTab = 6;
                    SetScreen(GameScreen::UpgradeMenu);
                } else if (action == MainMenuView::MenuAction::OpenEquipGear ||
                           action == MainMenuView::MenuAction::OpenHeroBuild ||
                           action == MainMenuView::MenuAction::OpenGearVault) {
                    if (action == MainMenuView::MenuAction::OpenHeroBuild && !g_upgrades.isGeneralsMenuUnlocked()) {
                        g_game.audio.playChip();
                        return 0;
                    }
                    g_skinShop.standaloneGearMode = true;
                    g_skinShop.armoryFocusMode = (action == MainMenuView::MenuAction::OpenGearVault) ? 2
                                               : ((action == MainMenuView::MenuAction::OpenHeroBuild) ? 1 : 0);
                    g_skinShop.gearViewSubTab = (g_skinShop.armoryFocusMode == 2) ? 3
                                              : ((g_skinShop.armoryFocusMode == 1) ? 2 : 0);
                    g_skinShop.showFullStatsModal = false;
                    g_skinShop.showEquipTab = true;
                    g_skinShop.showGachaTab = false;
                    g_skinShop.showMilestoneTab = false;
                    g_skinShop.showShopTroopsTab = false;
                    g_skinShop.gachaModalOpen = false;
                    g_skinShop.skinGachaModalOpen = false;
                    g_skinShop.equipUnitScroll = 0;
                    g_skinShop.equipSelectedUnitIdx = 0;
                    g_skinShop.equipBagScroll = 0;
                    g_skinShop.heroBuildSelectedIdx = 0;
                    SetScreen(GameScreen::SkinShop);
                } else if (action == MainMenuView::MenuAction::OpenRecruit) {
                    g_skinShop.standaloneGearMode = true;
                    g_skinShop.armoryFocusMode = 3;
                    g_skinShop.showEquipTab = true;
                    g_skinShop.showFullStatsModal = false;
                    g_skinShop.showGachaTab = false;
                    g_skinShop.showMilestoneTab = false;
                    g_skinShop.showShopTroopsTab = false;
                    g_skinShop.gachaModalOpen = false;
                    g_skinShop.skinGachaModalOpen = false;
                    g_skinShop.recruitResultModalOpen = false;
                    SetScreen(GameScreen::SkinShop);
                } else if (action == MainMenuView::MenuAction::OpenCoopLobby) {
                    SetScreen(GameScreen::CoopLobby);
                } else if (action == MainMenuView::MenuAction::OpenCasino) {
                    g_casino.onEnter(g_upgrades);
                    SetScreen(GameScreen::Casino);
                } else if (action == MainMenuView::MenuAction::OpenTome) {
                    if (!g_upgrades.isCodexUnlocked()) {
                        g_game.audio.playChip();
                        return 0;
                    }
                    g_tomeReturnScreen = GameScreen::MainMenu;
                    g_tomeOfLore.openCodexHome();
                    SetScreen(GameScreen::TomeOfLore);
                } else if (action == MainMenuView::MenuAction::OpenTierList) {
                    if (!g_upgrades.isTierListUnlocked()) {
                        g_game.audio.playChip();
                        return 0;
                    }
                    g_tomeReturnScreen = GameScreen::MainMenu;
                    g_tomeOfLore.standaloneTierMode = true;
                    g_tomeOfLore.inChapterMenu = false;
                    g_tomeOfLore.currentTab = 7;
                    g_tomeOfLore.currentSubFilter = 0;
                    g_tomeOfLore.currentTierFilter = -1;
                    g_tomeOfLore.tierRoleFilter = -1;
                    g_tomeOfLore.tierPhaseMode = 0;
                    g_tomeOfLore.tierScrollY = 0.0f;
                    g_tomeOfLore.selectedIndex = 0;
                    SetScreen(GameScreen::TomeOfLore);
                } else if (action == MainMenuView::MenuAction::ToggleAudio) {
                    g_game.audio.toggleMute();
                    SyncAndPersistSettings();
                } else if (action == MainMenuView::MenuAction::OpenSettings) {
                    g_mainMenu.masterVol = g_game.audio.getMasterVolume();
                    g_mainMenu.bgmVol = g_game.audio.getBgmVolume();
                    g_mainMenu.sfxVol = g_game.audio.getSfxVolume();
                    g_mainMenu.displayModeIdx = g_isFullscreen ? 0 : g_upgrades.cfgDisplayModeIdx;
                    g_mainMenu.fpsCapMode = g_upgrades.cfgFpsCapMode;
                } else if (action == MainMenuView::MenuAction::ApplyDisplayMode) {
                    SetDisplayMode(hWnd, g_mainMenu.displayModeIdx);
                    SyncAndPersistSettings();
                } else if (action == MainMenuView::MenuAction::ApplyFpsMode) {
                    SyncAndPersistSettings();
                } else if (action == MainMenuView::MenuAction::OpenStoryArchive) {
                    g_game.audio.playCard();
                    g_storyArchive.openForSession(&g_upgrades);
                    SetScreen(GameScreen::StoryArchive);
                } else if (action == MainMenuView::MenuAction::LogoutAccount) {
                    g_game.audio.playCard();
                    LogoutCurrentAccount();
                } else if (action == MainMenuView::MenuAction::ExitGame) {
                    SyncAndPersistSettings();
                    PostQuitMessage(0);
                }
            } else if (g_currentScreen == GameScreen::CoopLobby) {
                if (MainMenuView::isCoopBackHit(mx, my, g_windowWidth, g_windowHeight)) {
                    if (g_coop.isInRoom()) g_coop.closeRoom();
                    SetScreen(GameScreen::MainMenu);
                    return 0;
                }
                auto cAct = g_mainMenu.handleCoopClick(mx, my, g_windowWidth, g_windowHeight, g_coop);
                if (cAct == MainMenuView::MenuAction::CoopStartMatch && g_coop.isHost()) {
                    GameManager::clearBattleSnapshot();
                    g_deckScrollRow = 0;
                    g_upgrades.selectedDifficulty = (GameDifficulty)std::clamp(g_coop.hostDifficulty, 0, 4);
                    g_coop.hostStartMatch(g_game.gameSpeed);
                    if (g_coop.hostEndlessMode) {
                        g_game.startEndlessMode(&g_upgrades);
                    } else {
                        g_game.startStage(std::clamp(g_coop.hostSelectedStage, 0, TOTAL_CAMPAIGN_STAGES - 1), &g_upgrades);
                    }
                    g_game.isStageIntro = false;
                    SetScreen(GameScreen::Battlefield);
                }
            } else if (g_currentScreen == GameScreen::CampaignMap) {
                auto action = g_campaignMap.handleClick(mx, my, g_windowWidth, g_windowHeight);
                if (g_campaignMap.isDraggingAny()) {
                    SetCapture(hWnd);
                }
                if (action == CampaignMapView::Action::DeployBattle) {
                    g_upgrades.selectedDifficulty = g_campaignMap.selectedDifficulty;
                    LaunchMainCampaignStage(g_campaignMap.selectedStage, g_campaignMap.campaignRunMult);
                } else if (action == CampaignMapView::Action::DeploySubStage) {
                    g_upgrades.selectedDifficulty = g_campaignMap.selectedDifficulty;
                    LaunchCampaignSubStage(g_campaignMap.selectedSubStageIdx, g_campaignMap.campaignRunMult);
                } else if (action == CampaignMapView::Action::DeployPart1Story || action == CampaignMapView::Action::DeployPart1Combat) {
                    LaunchPart1StageNode(g_campaignMap.selectedPart1Stage);
                } else if (action == CampaignMapView::Action::StartEndlessMode) {
                    GameManager::clearBattleSnapshot();
                    g_deckScrollRow = 0;
                    g_game.startEndlessMode(&g_upgrades);
                    SetScreen(GameScreen::Battlefield);
                } else if (action == CampaignMapView::Action::OpenMinigames) {
                    if (!g_upgrades.isMinigameUnlocked()) {
                        g_game.audio.playChip();
                        return 0;
                    }
                    g_minigameReturnScreen = GameScreen::CampaignMap;
                    g_minigameSelect.returnToCampaign = true;
                    g_minigameSelect.selectedMilestoneSlot = std::clamp((g_campaignMap.selectedStage + 1) / 5 - 1, 0, 47);
                    SetScreen(GameScreen::MinigameMenu);
                } else if (action == CampaignMapView::Action::DifficultyChanged) {
                    g_upgrades.selectedDifficulty = g_campaignMap.selectedDifficulty;
                    g_mainMenu.selectedDifficulty = g_campaignMap.selectedDifficulty;
                    g_campaignMap.maxUnlockedStage = g_upgrades.getDifficultyProgressStage(g_campaignMap.selectedDifficulty);
                    if (!g_campaignMap.showEndlessModal) {
                        // Keep player on their selected stage if unlocked on this difficulty (or clamp to frontier)
                        g_campaignMap.selectedStage = std::clamp(g_campaignMap.selectedStage, 0, g_campaignMap.maxUnlockedStage);
                        g_campaignMap.currentAct = g_campaignMap.selectedStage / STAGES_PER_ACT + 1;
                        g_mainMenu.selectedStage = g_campaignMap.selectedStage;
                    }
                    g_upgrades.saveGame();
                } else if (action == CampaignMapView::Action::BackToMenu) {
                    SetScreen(GameScreen::MainMenu);
                }
            } else if (g_currentScreen == GameScreen::MinigameMenu) {
                auto action = g_minigameSelect.handleClick(mx, my, g_windowWidth, g_windowHeight);
                if (action == MinigameSelectView::Action::BackToCampaign) {
                    if (g_minigameReturnScreen == GameScreen::CampaignMap) {
                        g_campaignMap.maxUnlockedStage = g_upgrades.getDifficultyProgressStage(g_campaignMap.selectedDifficulty);
                    }
                    SetScreen(g_minigameReturnScreen);
                } else if (action == MinigameSelectView::Action::PlayBarrelRoll) {
                    g_barrelRollMinigame.init(&g_upgrades);
                    SetScreen(GameScreen::MinigameBarrelRoll);
                } else if (action == MinigameSelectView::Action::PlaySniperDrill) {
                    g_sniperDrillMinigame.init(&g_upgrades);
                    SetScreen(GameScreen::MinigameSniperDrill);
                } else if (action == MinigameSelectView::Action::PlayArcade) {
                    g_arcadeMinigame.init(g_minigameSelect.selectedArcadeGame, &g_upgrades);
                    SetScreen(GameScreen::MinigameArcade);
                }
            } else if (g_currentScreen == GameScreen::MinigameBarrelRoll) {
                if (g_barrelRollMinigame.handleClick(mx, my, g_windowWidth, g_windowHeight, &g_game.audio)) {
                    SetScreen(GameScreen::MinigameMenu);
                }
            } else if (g_currentScreen == GameScreen::MinigameSniperDrill) {
                if (g_sniperDrillMinigame.handleClick(mx, my, g_windowWidth, g_windowHeight, &g_game.audio)) {
                    SetScreen(GameScreen::MinigameMenu);
                }
            } else if (g_currentScreen == GameScreen::MinigameArcade) {
                if (g_arcadeMinigame.handleClick(mx, my, g_windowWidth, g_windowHeight, &g_game.audio)) {
                    SetScreen(GameScreen::MinigameMenu);
                }
            } else if (g_currentScreen == GameScreen::StoryDialogue) {
                if (g_storyDialogue.handleClick(mx, my, g_windowWidth, g_windowHeight)) {
                    FinishStoryDialogue();
                }
            } else if (g_currentScreen == GameScreen::StoryArchive) {
                auto act = g_storyArchive.handleMouseDown(mx, my, g_windowWidth, g_windowHeight, g_upgrades);
                if (g_storyArchive.isDraggingAny()) {
                    SetCapture(hWnd);
                }
                PlayStoryArchivePendingAudio();
                DispatchStoryArchiveAction(act);
            } else if (g_currentScreen == GameScreen::VladNeneCutscene) {
                if (g_vladNeneCutscene.handleClick(mx, my, g_windowWidth, g_windowHeight)) {
                    FinishVladNeneCutscene();
                }
            } else if (g_currentScreen == GameScreen::Stage11IntroCutscene) {
                if (g_stage11Cutscene.handleClick(mx, my, g_windowWidth, g_windowHeight)) {
                    FinishStage11IntroCutscene();
                }
            } else if (g_currentScreen == GameScreen::UpgradeMenu) {
                auto action = g_upgradeMenu.handleClick(mx, my, g_windowWidth, g_windowHeight, g_upgrades, g_skinShop, &g_game.audio);
                if (g_skinShop.isDraggingPreview) {
                    SetCapture(hWnd);
                }
                if (action == UpgradeMenuView::MenuAction::BackToMainMenu) {
                    SetScreen(GameScreen::MainMenu);
                }
            } else if (g_currentScreen == GameScreen::SkinShop) {
                auto action = g_skinShop.handleClick(mx, my, g_windowWidth, g_windowHeight, g_upgrades, &g_game.audio);
                if (g_skinShop.isDraggingPreview) {
                    SetCapture(hWnd);
                }
                if (g_skins.isFlyingUnitUnlocked()) {
                    g_upgrades.isSkyRiderUnlocked = true;
                }
                g_upgrades.saveGame();
                if (action == SkinShopView::MenuAction::BackToMainMenu) {
                    SetScreen(GameScreen::MainMenu);
                }
            } else if (g_currentScreen == GameScreen::Casino) {
                auto action = g_casino.handleClick(mx, my, g_windowWidth, g_windowHeight, g_upgrades, g_game.audio, &g_coop, g_mainMenu.coopInputName);
                g_upgrades.saveGame();
                if (action == CasinoView::MenuAction::BackToMainMenu) {
                    if (g_coop.isInRoom()) g_coop.closeRoom();
                    SetScreen(GameScreen::MainMenu);
                }
            } else if (g_currentScreen == GameScreen::TomeOfLore) {
                // Check close button (top-right) or standalone top-left "< MAIN MENU" button
                bool hitClose = (mx >= g_windowWidth - 280 && my <= 60) ||
                                (g_tomeOfLore.standaloneTierMode && mx >= 10 && mx <= 170 && my <= 52);
                if (hitClose) {
                    g_game.audio.playCard();
                    g_tomeOfLore.standaloneTierMode = false;
                    if (g_tomeReturnScreen == GameScreen::Battlefield && !g_battlePauseMenuOpen) {
                        g_game.isPaused = false;
                    }
                    SetScreen(g_tomeReturnScreen);
                } else {
                    g_tomeOfLore.handleMouseDown(mx, my, g_windowWidth, g_windowHeight, &g_upgrades);
                    if (g_tomeOfLore.consumeFlipSfx()) g_game.audio.playCard();
                }
            } else if (g_currentScreen == GameScreen::Battlefield) {
                if (g_battlePauseMenuOpen) {
                    BattlePauseMenuLayout pm = ComputeBattlePauseMenuLayout(g_windowWidth, g_windowHeight);
                    if (mx >= pm.btnX && mx <= pm.btnX + pm.btnW) {
                        float y0 = pm.btnStartY;
                        float y1 = y0 + (pm.btnH + pm.btnGap);
                        float y2 = y1 + (pm.btnH + pm.btnGap);
                        float y3 = y2 + (pm.btnH + pm.btnGap);
                        if (my >= y0 && my <= y0 + pm.btnH) {
                            g_tomeReturnScreen = GameScreen::Battlefield;
                            g_tomeOfLore.openCodexHome();
                            g_game.audio.playCard();
                            SetScreen(GameScreen::TomeOfLore);
                        } else if (my >= y1 && my <= y1 + pm.btnH) {
                            g_game.audio.toggleMute();
                        } else if (my >= y2 && my <= y2 + pm.btnH) {
                            g_campaignMap.selectedStage = g_mainMenu.selectedStage;
                            SaveBattleAndGoTo(GameScreen::CampaignMap);
                        } else if (my >= y3 && my <= y3 + pm.btnH) {
                            SaveBattleAndGoTo(GameScreen::MainMenu);
                        } else if (my >= pm.resumeY && my <= pm.resumeY + pm.resumeH) {
                            CloseBattlePauseMenu();
                        }
                    }
                    return 0;
                }
                if (g_game.stage11TutorialMode == 1) {
                    Stage11TutorialLayout tl = ComputeStage11TutorialLayout(g_windowWidth, g_windowHeight);
                    if (mx >= tl.newBtnX && mx <= tl.newBtnX + tl.newBtnW && my >= tl.newBtnY && my <= tl.newBtnY + tl.newBtnH) {
                        g_game.stage11TutorialMode = 2;
                        g_game.stage11TutorialStep = 0;
                        g_game.isPaused = true; // Pause combat simulation while forced 5-step guide teaches mechanics
                        g_game.isStageIntro = false;
                        g_game.selectedCardIndex = -1;
                        g_game.isAutoBattle = false;
                        g_deckCategory = CardCategory::All;
                        g_deckScrollRow = 0;
                        ResetBattlefieldCamera();
                        if (g_game.gold < 120) g_game.gold = 120;
                        g_game.audio.playWarHorn();
                        return 0;
                    }
                    if (mx >= tl.vetBtnX && mx <= tl.vetBtnX + tl.vetBtnW && my >= tl.vetBtnY && my <= tl.vetBtnY + tl.vetBtnH) {
                        g_game.stage11TutorialMode = 0;
                        g_game.stage11TutorialStep = 0;
                        g_game.isPaused = false;
                        g_game.audio.playChip();
                        return 0;
                    }
                    return 0;
                }
                if (g_game.stage11TutorialMode == 2) {
                    Stage11TutorialSpotlight sp = ComputeStage11TutorialSpotlight(g_windowWidth, g_windowHeight, g_game.stage11TutorialStep);
                    bool inSpot = ((float)mx >= sp.hx && (float)mx <= sp.hx + sp.hw &&
                                   (float)my >= sp.hy && (float)my <= sp.hy + sp.hh);
                    if (sp.requiresRmb || !inSpot) {
                        g_game.audio.playChip();
                        Vec3 tipPos = ScreenToGround(mx, my);
                        g_game.addFloatingText("PLEASE CLICK THE HIGHLIGHTED TUTORIAL AREA!", tipPos + Vec3(0.0f, 18.0f, 0.0f), Color4(1.0f, 0.85f, 0.30f));
                        return 0;
                    }
                    int s = std::clamp(g_game.stage11TutorialStep, 0, 4);
                    if (s == 0) {
                        g_game.selectedCardIndex = sp.targetCardIdx;
                        g_isDragDeployingCard = false;
                        g_game.audio.playCard();
                        g_game.stage11TutorialStep = 1;
                    } else if (s == 1) {
                        g_game.selectedCardIndex = sp.targetCardIdx;
                        if (g_game.gold < 50) g_game.gold = 50;
                        bool ok = TryDeploySelectedCardAt(mx, my, false);
                        if (!ok) {
                            g_game.gold = std::max(0, g_game.gold - 50);
                            g_game.spawnDefender(UnitType::Knight, sp.fallbackWorldX, sp.fallbackWorldZ, &g_upgrades);
                            g_game.audio.playCard();
                        }
                        g_isDragDeployingCard = false;
                        g_game.selectedCardIndex = -1;
                        g_game.stage11TutorialStep = 2;
                    } else if (s == 2) {
                        for (auto& def : g_game.defenders) {
                            if (def) def->isSelected = false;
                        }
                        for (auto& def : g_game.defenders) {
                            if (def && !def->isDead && def->type != UnitType::ExplosiveBarrel) {
                                def->isSelected = true;
                                break;
                            }
                        }
                        g_game.audio.playSwordSlash();
                        g_game.stage11TutorialStep = 3;
                    } else if (s == 4) {
                        g_game.isAutoBattle = !g_game.isAutoBattle;
                        if (g_game.isAutoBattle) g_game.clearManualPositionPins(false);
                        g_game.stage11TutorialMode = 0;
                        g_game.stage11TutorialStep = 0;
                        g_game.isPaused = false;
                        g_game.audio.playWarHorn();
                        g_game.addFloatingText("STAGE 1-1 TUTORIAL COMPLETE! TO BATTLE!", Vec3(g_cameraTargetX, 26.0f, g_cameraTargetZ), Color4(0.35f, 1.0f, 0.58f));
                    }
                    return 0;
                }
                // 1. Check HUD buttons & Game Speed Slider (0.5x to 10.0x)
                if (my <= 48) {
                    UIRenderer::notifyClick();
                    BattleHudLayout hudL = ComputeBattleHudLayout(g_windowWidth);
                    SpeedSliderLayout spdL = hudL.speed;
                    // Smart Auto-Battle Commander toggle button [Q]
                    if (mx >= hudL.autoX && mx <= hudL.autoX + hudL.autoW) {
                        if (g_coop.isGuest()) {
                            g_game.addFloatingText("ONLY CO-OP HOST CAN TOGGLE AUTO!", Vec3(g_cameraTargetX, 24.0f, g_cameraTargetZ), Color4(1.0f, 0.52f, 0.32f));
                            return 0;
                        }
                        g_game.isAutoBattle = !g_game.isAutoBattle;
                        if (g_game.isAutoBattle) g_game.clearManualPositionPins(false);
                        g_game.audio.playCard();
                        g_game.addFloatingText(g_game.isAutoBattle ? "AUTO COMMANDER: ON [SMART AI]" : "AUTO COMMANDER: OFF",
                                               Vec3(g_cameraTargetX, 28.0f, g_cameraTargetZ),
                                               g_game.isAutoBattle ? Color4(0.32f, 1.0f, 0.55f) : Color4(0.85f, 0.85f, 0.90f));
                        return 0;
                    }
                    // Reset View / Center Camera button [C]
                    if (mx >= hudL.resetX && mx <= hudL.resetX + hudL.resetW) {
                        ResetBattlefieldCamera();
                        return 0;
                    }
                    // Zoom badge toggle / recenter
                    if (mx >= hudL.zoomX && mx <= hudL.zoomX + hudL.zoomW) {
                        if (g_cameraZoom > 1.0f || g_cameraTargetX != GetDefaultCamTargetX() || g_cameraTargetZ != GetDefaultCamTargetZ()) {
                            ResetBattlefieldCamera();
                        } else {
                            g_cameraZoom = 2.5f;
                        }
                        return 0;
                    }
                    // Codex button (Full-Screen Wide Tactical Almanac, pauses match & returns cleanly)
                    if (mx >= hudL.codexX && mx <= hudL.codexX + hudL.codexW) {
                        if (!g_coop.isGuest()) g_game.isPaused = true;
                        g_game.audio.stopAllSfx();
                        g_tomeReturnScreen = GameScreen::Battlefield;
                        g_tomeOfLore.openCodexHome();
                        g_game.audio.playCard();
                        SetScreen(GameScreen::TomeOfLore);
                        return 0;
                    }
                    // Game Speed Slider (0.5x to 10.0x — Host authority only in Co-op!)
                    if (mx >= spdL.boxX && mx <= spdL.boxX + spdL.boxW) {
                        if (g_coop.isGuest()) {
                            g_game.addFloatingText("ONLY CO-OP HOST CONTROLS GAME SPEED!", Vec3(g_cameraTargetX, 24.0f, g_cameraTargetZ), Color4(1.0f, 0.52f, 0.32f));
                            return 0;
                        }
                        g_isDraggingSpeedSlider = true;
                        SetCapture(hWnd);
                        SetGameSpeedFromSliderMouse(mx, g_windowWidth);
                        return 0;
                    }
                    // Pause button (Host authority only in Co-op!)
                    if (mx >= hudL.pauseX && mx <= hudL.pauseX + hudL.pauseW) {
                        if (g_coop.isGuest()) {
                            g_game.addFloatingText("ONLY CO-OP HOST CAN PAUSE!", Vec3(g_cameraTargetX, 24.0f, g_cameraTargetZ), Color4(1.0f, 0.52f, 0.32f));
                            return 0;
                        }
                        g_game.isPaused = !g_game.isPaused;
                        if (g_game.isPaused) g_game.audio.stopAllSfx();
                        return 0;
                    }
                    // Audio button
                    if (mx >= hudL.soundX && mx <= hudL.soundX + hudL.soundW) {
                        g_game.audio.toggleMute();
                        return 0;
                    }
                    // Menu button (Opens Tactical Pause / Confirm Menu with Auto-Save)
                    if (mx >= hudL.menuX && mx <= hudL.menuX + hudL.menuW) {
                        OpenBattlePauseMenu();
                        return 0;
                    }
                }

                if (g_game.isOpenWorldMode) {
                    OpenWorldHudLayout owL = ComputeOpenWorldHudLayout(g_windowWidth, g_windowHeight);
                    // Right-Side [1..5] Party Swap Cards
                    for (int si = 0; si < g_game.openWorldSlotCount && si < 5; si++) {
                        float py = owL.partyY0 + (float)si * (owL.partyH + owL.partyGap);
                        if (mx >= owL.partyX && mx <= owL.partyX + owL.partyW && my >= py && my <= py + owL.partyH) {
                            if (Unit* switched = g_game.swapActiveGeneralToSlot(si)) {
                                g_game.audio.playChip();
                                g_game.addFloatingText("SWAP [" + std::to_string(si + 1) + "] -> " + switched->name,
                                                       switched->pos + Vec3(0, 38, 0), Color4(0.38f, 0.96f, 0.92f));
                            }
                            return 0;
                        }
                    }
                    // Bottom-Center [Q/E/R] Skill Bar & AUTO GEN Toggle
                    if (mx >= owL.barX && mx <= owL.barX + owL.barW && my >= owL.barY && my <= owL.barY + owL.barH) {
                        if (mx >= owL.autoX && mx <= owL.autoX + owL.autoW && my >= owL.autoY && my <= owL.autoY + owL.autoH) {
                            g_game.isAutoGeneralControl = !g_game.isAutoGeneralControl;
                            if (g_game.isAutoGeneralControl) g_game.clearManualPositionPins(true);
                            g_game.audio.playChip();
                            return 0;
                        }
                        for (int s = 0; s < 3; s++) {
                            if (mx >= owL.skillX[s] && mx <= owL.skillX[s] + owL.skillW && my >= owL.skillY && my <= owL.skillY + owL.skillH) {
                                g_game.activateGeneralSkill(s);
                                return 0;
                            }
                        }
                        return 0;
                    }
                    if (!g_game.isPaused) {
                        g_game.triggerOpenWorldBasicAttack();
                    }
                    return 0;
                }

                // 2. Check General Switcher Pills, General Command HUD Panel (Skills 1/2/3 & Army Orders) & Bottom 2-Row Card Deck
                DeckGridLayout deckL = ComputeDeckGridLayout(g_windowWidth, g_windowHeight);
                if (Unit* activeGen = g_game.getActiveGeneral()) {
                    int selCount = 0;
                    for (const auto& def : g_game.defenders) {
                        if (def->isSelected && !def->isDead && def->type != UnitType::ExplosiveBarrel) selCount++;
                    }
                    GeneralCommandLayout genL = ComputeGeneralCommandPanel(g_windowWidth, deckL, selCount, g_game.isGeneralCommandMenuOpen);
                    auto livingGens = g_game.getLivingGenerals();
                    if (livingGens.size() > 1) {
                        float gap = 6.0f;
                        float pw = std::min(118.0f, (genL.w - (float)(livingGens.size() - 1) * gap) / (float)livingGens.size());
                        float ph = 20.0f;
                        float totW = (float)livingGens.size() * pw + (float)(livingGens.size() - 1) * gap;
                        float startX = genL.x + (genL.w - totW) * 0.5f;
                        float py = genL.y - 24.0f;
                        if (my >= py && my <= py + ph) {
                            for (size_t gi = 0; gi < livingGens.size(); gi++) {
                                float px = startX + (float)gi * (pw + gap);
                                if (mx >= px && mx <= px + pw) {
                                    for (auto& d : g_game.defenders) {
                                        if (d && d->isGeneralUnit()) d->isSelected = false;
                                    }
                                    livingGens[gi]->isSelected = true;
                                    g_game.preferredActiveGeneralType = livingGens[gi]->type;
                                    g_game.isGeneralCommandMenuOpen = true;
                                    g_game.audio.playChip();
                                    return 0;
                                }
                            }
                        }
                    }
                    if (mx >= genL.x && mx <= genL.x + genL.w && my >= genL.y && my <= genL.y + genL.h) {
                        if (mx >= genL.autoGenX && mx <= genL.autoGenX + genL.autoGenW && my >= genL.autoGenY && my <= genL.autoGenY + genL.autoGenH) {
                            g_game.isAutoGeneralControl = !g_game.isAutoGeneralControl;
                            if (g_game.isAutoGeneralControl) g_game.clearManualPositionPins(true);
                            g_game.audio.playChip();
                            g_game.addFloatingText(
                                g_game.isAutoGeneralControl ? "AUTO GENERAL: ON [AI MOVE & SKILLS]" : "AUTO GENERAL: OFF [MANUAL WASD]",
                                activeGen->pos + Vec3(0, 40, 0),
                                g_game.isAutoGeneralControl ? Color4(0.35f, 1.0f, 0.58f) : Color4(0.85f, 0.90f, 0.96f));
                            return 0;
                        }
                        if (!g_game.isGeneralCommandMenuOpen) {
                            g_game.isGeneralCommandMenuOpen = true;
                            activeGen->isSelected = true;
                            g_game.audio.playWarHorn();
                        } else {
                            if (mx >= genL.closeX && mx <= genL.closeX + genL.closeW && my >= genL.closeY && my <= genL.closeY + genL.closeH) {
                                g_game.isGeneralCommandMenuOpen = false;
                            } else if (mx >= genL.rallyX && mx <= genL.rallyX + genL.rallyW && my >= genL.rallyY && my <= genL.rallyY + genL.rallyH) {
                                g_game.issueGeneralArmyOrder(false);
                            } else if (mx >= genL.chargeX && mx <= genL.chargeX + genL.chargeW && my >= genL.chargeY && my <= genL.chargeY + genL.chargeH) {
                                g_game.issueGeneralArmyOrder(true);
                            } else if (my >= genL.skillY && my <= genL.skillY + genL.skillH) {
                                for (int s = 0; s < 3; s++) {
                                    if (mx >= genL.skillX[s] && mx <= genL.skillX[s] + genL.skillW) {
                                        g_game.activateGeneralSkill(s);
                                        break;
                                    }
                                }
                            }
                        }
                        return 0;
                    }
                }

                if (my >= (int)deckL.catBarY) {
                    // Check Category Filter Tabs (8 Tabs incl. ULTIMATE & SHOP) + Right-Side Live Squad Qty [-] xN [+] Stepper
                    if (my <= (int)deckL.deckBarY) {
                        float totalCatW = 8 * 68.0f + 7 * 4.0f;
                        float catStartX = ((float)g_windowWidth - totalCatW) * 0.5f;
                        for (int c = 0; c < 8; c++) {
                            float tx = catStartX + (float)c * 72.0f;
                            if (mx >= tx && mx <= tx + 68.0f) {
                                g_deckCategory = (CardCategory)c;
                                g_deckScrollRow = 0;
                                return 0;
                            }
                        }
                        int adjIdx = ResolveSquadAdjustCardIdx();
                        if (adjIdx >= 0) {
                            float sqX = catStartX + totalCatW + 14.0f;
                            float minusX = sqX + 94.0f;
                            float plusX  = sqX + 150.0f;
                            if (mx >= minusX && mx <= minusX + 24.0f) {
                                if (g_upgrades.adjustUnitDeployCount(g_game.deck[adjIdx].type, -1)) {
                                    g_game.audio.playChip();
                                }
                                return 0;
                            }
                            if (mx >= plusX && mx <= plusX + 24.0f) {
                                if (g_upgrades.adjustUnitDeployCount(g_game.deck[adjIdx].type, +1)) {
                                    g_game.audio.playChip();
                                    int newCost = g_upgrades.getEffectiveCost(g_game.deck[adjIdx].type, g_game.deck[adjIdx].cost);
                                    if (g_game.selectedCardIndex == adjIdx && g_game.gold < newCost) {
                                        g_game.selectedCardIndex = -1;
                                    }
                                }
                                return 0;
                            }
                        }
                        return 0;
                    }

                    const auto& deckRows = BuildDeckDisplayRows(deckL.cols);
                    int totalRows = std::max(1, (int)deckRows.size());
                    int maxScrollRow = std::max(0, totalRows - 1);
                    g_deckScrollRow = std::clamp(g_deckScrollRow, 0, maxScrollRow);

                    // Scroll Up [▲] / Scroll Down [▼] buttons on right side of deck
                    if (mx >= deckL.ctrlX && mx <= deckL.ctrlX + deckL.scrollCtrlW) {
                        if (my >= deckL.deckBarY + 12.0f && my <= deckL.deckBarY + 80.0f) {
                            if (g_deckScrollRow > 0) g_deckScrollRow--;
                        } else if (my >= deckL.deckBarY + 146.0f && my <= deckL.deckBarY + 214.0f) {
                            if (g_deckScrollRow < maxScrollRow) g_deckScrollRow++;
                        }
                        return 0;
                    }

                    // Check Tall 1-Row Vertical Card Grid Slots
                    for (int r = 0; r < 1; r++) {
                        int dataRow = g_deckScrollRow + r;
                        if (dataRow >= (int)deckRows.size()) break;
                        const auto& dRow = deckRows[dataRow];
                        float rowBaseY = deckL.deckBarY + 4.0f;
                        float cardY = rowBaseY + 20.0f;
                        if (my < cardY || my > cardY + deckL.cardH) continue;
                        for (size_t col = 0; col < dRow.cardIndices.size(); col++) {
                            float cardX = deckL.startX + (float)col * (deckL.cardW + deckL.colGap);
                            if (mx >= cardX && mx <= cardX + deckL.cardW) {
                                int cardIdx = dRow.cardIndices[col];
                                auto& c = g_game.deck[cardIdx];
                                if (!IsCardUsableNow(c)) {
                                    g_game.audio.playSwordSlash();
                                    g_game.addFloatingText(g_upgrades.getSupportRequirement(c.type), Vec3(CASTLE_WALL_X + 110.0f, 48.0f, 0.0f), Color4(1.0f, 0.3f, 0.3f));
                                    return 0;
                                }
                                if (!IsGeneralUnitType(c.type) && c.type != UnitType::ColossusCyclops) {
                                    g_adjustCardIdx = cardIdx;
                                }
                                if (g_game.isStageIntro) {
                                    return 0;
                                }
                                if (const UltimateTroopSpec* usp = GetUltimateTroopSpec(c.type)) {
                                    int uQty = g_upgrades.getUnitDeployCount(c.type);
                                    int reqSac = usp->sacrificeCount * uQty;
                                    if (!g_game.canSummonUltimate(c.type, uQty)) {
                                        int sacNow = g_game.countSacrificeableForUltimate(c.type);
                                        g_game.audio.playSwordSlash();
                                        g_game.addFloatingText("NEED " + std::to_string(reqSac) + "x " + usp->sacBaseName + " TO SACRIFICE (x" + std::to_string(uQty) + ")! (" + std::to_string(sacNow) + "/" + std::to_string(reqSac) + ")",
                                                               Vec3(CASTLE_WALL_X + 120.0f, 52.0f, 0.0f), Color4(1.0f, 0.32f, 0.28f));
                                        return 0;
                                    }
                                }
                                int effCost = g_upgrades.getEffectiveCost(c.type, c.cost);
                                if (c.currentCd <= 0 && g_game.gold >= effCost) {
                                    g_game.selectedCardIndex = cardIdx;
                                    if (!IsSingleDeployCardType(c.type)) {
                                        g_isDragDeployingCard = true;
                                        g_dragDeployStartedInDeck = true;
                                        g_dragDeployCount = 0;
                                        g_dragDeployIntervalCd = 0.0f;
                                        g_dragDeployLastX = 1e9f;
                                        g_dragDeployLastZ = 1e9f;
                                        SetCapture(hWnd);
                                    }
                                }
                                return 0;
                            }
                        }
                    }

                    // Absorb any click in the bottom dock area
                    return 0;
                }

                // 3. Deploy selected unit card onto dirt battlefield if card is active (hold LMB still OR drag for rapid batch deploy)
                if (!g_game.isStageIntro && g_game.selectedCardIndex >= 0 && g_game.selectedCardIndex < (int)g_game.deck.size()) {
                    UnitType selType = g_game.deck[g_game.selectedCardIndex].type;
                    Vec3 ground;
                    bool deployed = TryDeploySelectedCardAt(mx, my, false, &ground);
                    if (!IsSingleDeployCardType(selType) && g_game.selectedCardIndex >= 0
                        && g_game.deck[g_game.selectedCardIndex].currentCd <= 0.0f) {
                        g_isDragDeployingCard = true;
                        g_dragDeployStartedInDeck = false;
                        g_dragDeployCount = deployed ? 1 : 0;
                        g_dragDeployIntervalCd = 0.105f; // Dedicated rapid-summon tick cooldown
                        g_dragDeployLastX = deployed ? ground.x : 1e9f;
                        g_dragDeployLastZ = deployed ? ground.z : 1e9f;
                        SetCapture(hWnd);
                    }
                    return 0;
                }

                // 4. Age of Empires: Start Marquee Drag Box Selection
                g_isBoxSelecting = true;
                g_dragStartX = mx;
                g_dragStartY = my;
                g_dragCurrentX = mx;
                g_dragCurrentY = my;
                return 0;
            } else if (g_currentScreen == GameScreen::StageClear) {
                StageClearLayout scl = ComputeStageClearLayout(g_windowWidth, g_windowHeight);
                auto syncProgressToNext = [&]() {
                    if (g_game.isPart1Mode) {
                        g_upgrades.recordPart1StageClear(g_game.activePart1StageIdx);
                    } else if (!g_game.isSubStageMode && !g_game.isEndlessMode && !g_game.isFarmDomainMode) {
                        g_upgrades.advanceStageProgress(g_game.currentStage, g_game.activeDifficulty);
            SyncCampaignMapPartState();
                        int diffFrontier = g_upgrades.getDifficultyProgressStage(g_campaignMap.selectedDifficulty);
                        int nextStageIdx = std::min(diffFrontier, std::min(TOTAL_CAMPAIGN_STAGES - 1, g_game.currentStage));
                        g_campaignMap.maxUnlockedStage = diffFrontier;
                        g_campaignMap.currentAct = nextStageIdx / STAGES_PER_ACT + 1;
                        g_campaignMap.selectedStage = nextStageIdx;
                        g_mainMenu.selectedStage = nextStageIdx;
                    }
                    SyncCampaignMapPartState();
                    g_upgrades.saveGame();
                };
                if ((float)my >= scl.btnY && (float)my <= scl.btnY + scl.btnH) {
                    if ((float)mx >= scl.menuBtnX && (float)mx <= scl.menuBtnX + scl.btnW) {
                        // Left Button: Return to Main Menu
                        UIRenderer::notifyClick();
                        syncProgressToNext();
                        SetScreen(GameScreen::MainMenu);
                    } else if ((float)mx >= scl.campaignBtnX && (float)mx <= scl.campaignBtnX + scl.btnW) {
                        // Center Button: Return to Campaign Map
                        UIRenderer::notifyClick();
                        syncProgressToNext();
                        SetScreen(GameScreen::CampaignMap);
                    } else if ((float)mx >= scl.nextBtnX && (float)mx <= scl.nextBtnX + scl.btnW) {
                        // Right Button (->): Immediately launch Next Stage / Next Sub-Stage / Replay!
                        UIRenderer::notifyClick();
                        syncProgressToNext();
                        g_deckScrollRow = 0;
                        g_cameraTargetX = GetDefaultCamTargetX();
                        g_cameraTargetZ = 0.0f;
                        g_cameraZoom = 1.0f;
                        if (g_coop.isInRoom()) {
                            SetScreen(GameScreen::CampaignMap);
                        } else if (scl.hasNextPart1Stage) {
                            LaunchPart1StageNode(scl.nextPart1StageIdx);
                        } else if (g_game.isPart1Mode) {
                            LaunchPart1StageNode(std::clamp(g_game.activePart1StageIdx, 0, PART1_STAGE_COUNT - 1));
                        } else if (g_game.isFarmDomainMode) {
                            int rMult = (g_game.activeFarmDomain == FarmDomainType::Boss)
                                ? std::clamp(g_game.activeFarmRunMult, 1, 7)
                                : std::clamp(g_game.activeFarmRunMult, 1, 10);
                            int needStam = GetFarmStaminaCost(g_game.activeFarmDomain) * rMult;
                            if (g_game.activeFarmDomain == FarmDomainType::Boss) {
                                std::string raidReason;
                                if (!g_upgrades.canStartRaid(rMult, &raidReason)) {
                                    g_mainMenu.showFarmModal = true;
                                    g_mainMenu.farmHubMode = 1;
                                    g_mainMenu.farmModalMsgOk = false;
                                    g_mainMenu.farmModalMsg = raidReason;
                                    SetScreen(GameScreen::MainMenu);
                                } else if (g_upgrades.farmStamina + g_upgrades.farmReserveStamina < needStam ||
                                           !g_upgrades.consumeFarmStamina(needStam)) {
                                    g_mainMenu.showFarmModal = true;
                                    g_mainMenu.farmHubMode = 1;
                                    g_mainMenu.farmModalMsgOk = false;
                                    g_mainMenu.farmModalMsg = "NEED " + std::to_string(needStam) + " FARM STAMINA! EXTRACT RESERVE OR LOWER MULT!";
                                    SetScreen(GameScreen::MainMenu);
                                } else if (!g_upgrades.consumeRaidAttempts(rMult)) {
                                    g_upgrades.refundFarmStamina(needStam);
                                    g_mainMenu.showFarmModal = true;
                                    g_mainMenu.farmHubMode = 1;
                                    g_mainMenu.farmModalMsgOk = false;
                                    g_mainMenu.farmModalMsg = "RAID QUOTA EXHAUSTED!";
                                    SetScreen(GameScreen::MainMenu);
                                } else {
                                    GameManager::clearBattleSnapshot();
                                    int nextBoss = scl.hasNextFarmTier ? scl.nextFarmTier : g_game.activeRaidBossIdx;
                                    g_mainMenu.selectedRaidBossIdx = nextBoss;
                                    g_game.startFarmDomain(g_game.activeFarmDomain, g_game.activeFarmTier, &g_upgrades, rMult, nextBoss);
                                    SetScreen(GameScreen::Battlefield);
                                }
                            } else if (!g_upgrades.consumeFarmStamina(needStam)) {
                                g_mainMenu.showFarmModal = true;
                                g_mainMenu.farmHubMode = 0;
                                g_mainMenu.farmModalMsgOk = false;
                                g_mainMenu.farmModalMsg = "NEED " + std::to_string(needStam) + " FARM STAMINA! EXTRACT RESERVE OR LOWER MULT!";
                                SetScreen(GameScreen::MainMenu);
                            } else {
                                GameManager::clearBattleSnapshot();
                                int nextT = scl.hasNextFarmTier ? scl.nextFarmTier : g_game.activeFarmTier;
                                g_mainMenu.selectedFarmTier = nextT;
                                g_game.startFarmDomain(g_game.activeFarmDomain, nextT, &g_upgrades, rMult, g_game.activeRaidBossIdx);
                                SetScreen(GameScreen::Battlefield);
                            }
                        } else if (scl.hasNextMainStage) {
                            LaunchMainCampaignStage(scl.nextMainStageIdx, g_game.activeCampaignRunMult);
                        } else if (scl.hasNextSubStage) {
                            LaunchCampaignSubStage(scl.nextSubStageIdx, g_game.activeCampaignRunMult);
                        } else if (g_game.isEndlessMode) {
                            GameManager::clearBattleSnapshot();
                            g_game.startEndlessMode(&g_upgrades);
                            SetScreen(GameScreen::Battlefield);
                        } else if (g_game.isSubStageMode) {
                            LaunchCampaignSubStage(g_game.activeSubStageIdx, g_game.activeCampaignRunMult);
                        } else {
                            LaunchMainCampaignStage(g_game.currentStage - 1, g_game.activeCampaignRunMult);
                        }
                    }
                }
            } else if (g_currentScreen == GameScreen::GameOver) {
                if (g_game.isFarmDomainMode) {
                    g_mainMenu.showFarmModal = true;
                    SetScreen(GameScreen::MainMenu);
                } else {
                    g_campaignMap.selectedStage = g_mainMenu.selectedStage;
                    SetScreen(GameScreen::CampaignMap);
                }
            }
            return 0;
        }

        case WM_MOUSEMOVE: {
            if (!g_mouseInsideClient) {
                g_mouseInsideClient = true;
                TRACKMOUSEEVENT tme = { sizeof(TRACKMOUSEEVENT), TME_LEAVE, hWnd, 0 };
                TrackMouseEvent(&tme);
            }
            int mx = LOWORD(lParam);
            int my = HIWORD(lParam);
            g_mouseX = mx;
            g_mouseY = my;

            if (g_currentScreen == GameScreen::AccountAuth) {
                g_accounts.handleMouseMove(mx, my);
                return 0;
            }

            if (g_currentScreen == GameScreen::Battlefield) {
                if (g_isDraggingSpeedSlider) {
                    SetGameSpeedFromSliderMouse(mx, g_windowWidth);
                    return 0;
                }
                if (g_isDragDeployingCard && (wParam & MK_LBUTTON) && g_game.selectedCardIndex >= 0 && !g_battlePauseMenuOpen) {
                    DeckGridLayout dragDeckL = ComputeDeckGridLayout(g_windowWidth, g_windowHeight);
                    if (my > 50 && (float)my < dragDeckL.catBarY) {
                        Vec3 ground = ScreenToGround(mx, my);
                        float distW = std::hypot(ground.x - g_dragDeployLastX, ground.z - g_dragDeployLastZ);
                        if (distW >= 24.0f && g_dragDeployIntervalCd <= 0.045f) {
                            Vec3 placedGround;
                            if (TryDeploySelectedCardAt(mx, my, true, &placedGround)) {
                                g_dragDeployCount++;
                                g_dragDeployIntervalCd = 0.095f;
                                g_dragDeployLastX = placedGround.x;
                                g_dragDeployLastZ = placedGround.z;
                            }
                        }
                    }
                    return 0;
                }
                // Middle Mouse Button Drag Panning (Age of Empires RTS Camera Drag)
                if (g_isMButtonDragging) {
                    Vec3 pPrev = ScreenToGround(g_dragCamLastX, g_dragCamLastY);
                    Vec3 pCur = ScreenToGround(mx, my);
                    g_cameraTargetX -= (pCur.x - pPrev.x);
                    g_cameraTargetZ -= (pCur.z - pPrev.z);
                    ClampCameraTarget();
                    g_dragCamLastX = mx;
                    g_dragCamLastY = my;
                    return 0;
                }

                // Right Mouse Button Drag (3rd-Person: Orbit camera around Hero; Tactical: AoE Panning)
                if (g_isRButtonDown) {
                    float dist = std::hypot((float)(mx - g_rButtonDownX), (float)(my - g_rButtonDownY));
                    if (dist > 6.0f) {
                        g_isRButtonDragging = true;
                    }
                    if (g_isRButtonDragging) {
                        if (g_game.isThirdPersonBattleMode) {
                            float dx = (float)(mx - g_dragCamLastX);
                            float dy = (float)(my - g_dragCamLastY);
                            g_tpCamYaw += dx * 0.0055f;
                            g_tpCamDesiredYaw = g_tpCamYaw;
                            g_tpCamPitch = std::clamp(g_tpCamPitch + dy * 0.0045f, 0.06f, 0.62f);
                        } else {
                            Vec3 pPrev = ScreenToGround(g_dragCamLastX, g_dragCamLastY);
                            Vec3 pCur = ScreenToGround(mx, my);
                            g_cameraTargetX -= (pCur.x - pPrev.x);
                            g_cameraTargetZ -= (pCur.z - pPrev.z);
                            ClampCameraTarget();
                        }
                        g_dragCamLastX = mx;
                        g_dragCamLastY = my;
                        return 0;
                    }
                }
            }

            if (g_isBoxSelecting) {
                g_dragCurrentX = mx;
                g_dragCurrentY = my;
            }
            if (g_currentScreen == GameScreen::TomeOfLore) {
                g_tomeOfLore.handleMouseMove(mx, my);
                uint32_t hk = (my <= 56) ? (uint32_t)(300 + mx / 140) : ((my <= 135) ? (uint32_t)(320 + mx / 110) : 0);
                UIRenderer::notifyHover(hk);
            } else if (g_currentScreen == GameScreen::UpgradeMenu) {
                g_upgradeMenu.handleMouseMove(mx, my);
                if (g_upgradeMenu.mainTab == 6) {
                    g_skinShop.handleMouseMove(mx, my);
                }
                uint32_t hk = (my <= 105) ? (uint32_t)(400 + mx / 180) : ((my > 130 && mx < g_windowWidth - 80) ? (uint32_t)(420 + (my / 86) * 4 + (mx / 360)) : 0);
                UIRenderer::notifyHover(hk);
            } else if (g_currentScreen == GameScreen::SkinShop) {
                g_skinShop.handleMouseMove(mx, my);
                uint32_t hk = (my <= 105) ? (uint32_t)(500 + mx / 170) : ((mx <= 230 && my > 120) ? (uint32_t)(540 + (my - 120) / 34) : 0);
                UIRenderer::notifyHover(hk);
            } else if (g_currentScreen == GameScreen::MainMenu) {
                g_mainMenu.handleMouseMove(mx, my, g_windowWidth, g_windowHeight, &g_upgrades);
                if (g_mainMenu.consumeAudioSettingsChanged()) {
                    g_game.audio.setVolumes(g_mainMenu.masterVol, g_mainMenu.bgmVol, g_mainMenu.sfxVol);
                    SyncAndPersistSettings();
                }
            } else if (g_currentScreen == GameScreen::StoryArchive) {
                g_storyArchive.handleMouseMove(mx, my, g_windowWidth, g_windowHeight, g_upgrades);
            } else if (g_currentScreen == GameScreen::CoopLobby) {
                g_mainMenu.handleCoopHover(mx, my, g_windowWidth, g_windowHeight);
            } else if (g_currentScreen == GameScreen::CampaignMap) {
                int smx = (int)(short)LOWORD(lParam);
                int smy = (int)(short)HIWORD(lParam);
                g_campaignMap.handleMouseMove(smx, smy, g_windowWidth, g_windowHeight);
                uint32_t hk = (g_campaignMap.hoveredNode >= 0) ? (uint32_t)(2000 + g_campaignMap.hoveredNode)
                              : (g_campaignMap.hoveredPart >= 0) ? (uint32_t)(2150 + g_campaignMap.hoveredPart)
                              : (g_campaignMap.hoveredAct > 0) ? (uint32_t)(2200 + g_campaignMap.hoveredAct)
                              : (g_campaignMap.hoveredActArrow != 0) ? (uint32_t)(2250 + (g_campaignMap.hoveredActArrow > 0 ? 1 : 0))
                              : ((smx >= g_windowWidth - 380 && smy >= g_windowHeight - 240) ? (uint32_t)(2500 + (smy - (g_windowHeight - 240)) / 48) : 0);
                UIRenderer::notifyHover(hk);
            } else if (g_currentScreen == GameScreen::Casino || g_currentScreen == GameScreen::MinigameMenu) {
                if (g_currentScreen == GameScreen::MinigameMenu) {
                    g_minigameSelect.handleMouseMove(mx, my, g_windowWidth, g_windowHeight);
                }
                uint32_t hk = (my <= 80 || my >= g_windowHeight - 130) ? (uint32_t)(2700 + (my / 60) * 10 + (mx / 160)) : 0;
                UIRenderer::notifyHover(hk);
            } else if (g_currentScreen == GameScreen::Battlefield) {
                uint32_t hk = 0;
                if (g_battlePauseMenuOpen) {
                    BattlePauseMenuLayout pm = ComputeBattlePauseMenuLayout(g_windowWidth, g_windowHeight);
                    if (mx >= pm.btnX && mx <= pm.btnX + pm.btnW && my >= pm.btnStartY && my <= pm.resumeY + pm.resumeH) {
                        hk = 3000 + (uint32_t)((my - pm.btnStartY) / 48.0f);
                    }
                } else if (my <= 48) {
                    if (mx >= g_windowWidth - 715) hk = 3100 + (uint32_t)((g_windowWidth - mx) / 72);
                } else {
                    DeckGridLayout dl = ComputeDeckGridLayout(g_windowWidth, g_windowHeight);
                    if ((float)my >= dl.catBarY && (float)my <= dl.catBarY + dl.catBarH) {
                        hk = 3200 + (uint32_t)(mx / 85);
                    } else if ((float)my >= dl.deckBarY && mx >= (int)dl.startX) {
                        int col = (int)(((float)mx - dl.startX) / (dl.cardW + dl.colGap));
                        int row = (int)(((float)my - dl.deckBarY) / (dl.cardH + dl.rowGap));
                        if (col >= 0 && col < dl.cols && row >= 0 && row < 2) {
                            hk = 3300 + (uint32_t)(row * 32 + col);
                        }
                    }
                }
                UIRenderer::notifyHover(hk);
            } else if (g_currentScreen == GameScreen::MinigameSniperDrill) {
                if (g_sniperDrillMinigame.isAimMouseLocked() && g_sniperMouseLockedActive) {
                    int cx = g_windowWidth / 2;
                    int cy = g_windowHeight / 2;
                    int dx = mx - cx;
                    int dy = my - cy;
                    if (dx != 0 || dy != 0) {
                        g_sniperDrillMinigame.handleLockedMouseDelta(dx, dy);
                        POINT ctr = { cx, cy };
                        ClientToScreen(hWnd, &ctr);
                        SetCursorPos(ctr.x, ctr.y);
                    }
                    g_sniperDrillMinigame.handleMouseMove(cx, cy);
                } else {
                    g_sniperDrillMinigame.handleMouseMove(mx, my);
                }
            } else if (g_currentScreen == GameScreen::MinigameArcade) {
                g_arcadeMinigame.handleMouseMove(mx, my, g_windowWidth, g_windowHeight);
            }
            return 0;
        }

        case WM_MBUTTONDOWN: {
            int mx = LOWORD(lParam);
            int my = HIWORD(lParam);
            if (g_currentScreen == GameScreen::Battlefield) {
                if (g_game.stage11TutorialMode == 1 || g_game.stage11TutorialMode == 2) return 0;
                g_isMButtonDragging = true;
                g_dragCamLastX = mx;
                g_dragCamLastY = my;
                SetCapture(hWnd);
                return 0;
            }
            return 0;
        }

        case WM_MBUTTONUP: {
            if (g_isMButtonDragging) {
                g_isMButtonDragging = false;
                ReleaseCapture();
                return 0;
            }
            return 0;
        }

        case WM_LBUTTONUP: {
            int mx = LOWORD(lParam);
            int my = HIWORD(lParam);
            if (g_campaignMap.isDraggingAny()) {
                int smx = (int)(short)LOWORD(lParam);
                int smy = (int)(short)HIWORD(lParam);
                g_campaignMap.handleMouseUp(smx, smy, g_windowWidth, g_windowHeight);
                ReleaseCapture();
                return 0;
            }
            if (g_isDraggingSpeedSlider) {
                g_isDraggingSpeedSlider = false;
                ReleaseCapture();
                return 0;
            }
            if (g_isDragDeployingCard) {
                FinishBatchCardDeployment();
                return 0;
            }
            if (g_currentScreen == GameScreen::Battlefield && g_isBoxSelecting) {
                if (g_game.stage11TutorialMode == 1 || g_game.stage11TutorialMode == 2) {
                    g_isBoxSelecting = false;
                    return 0;
                }
                g_isBoxSelecting = false;
                int minX = std::min(g_dragStartX, mx);
                int maxX = std::max(g_dragStartX, mx);
                int minY = std::min(g_dragStartY, my);
                int maxY = std::max(g_dragStartY, my);

                int boxW = maxX - minX;
                int boxH = maxY - minY;

                if (boxW < 8 && boxH < 8) {
                    // Single click selection: find closest defender within screen reach (Generals open 3-skill HUD)
                    Unit* closestDef = nullptr;
                    float bestDist = 34.0f;
                    const float singleHeights[2] = { 8.0f, 15.0f };
                    for (auto& def : g_game.defenders) {
                        if (def->isDead || def->type == UnitType::ExplosiveBarrel || !g_has3dMatrices) continue;
                        for (float hy : singleHeights) {
                            GLdouble sx, sy, sz;
                            if (gluProject(def->pos.x, def->pos.y + hy, def->pos.z,
                                           g_3dModelMatrix, g_3dProjMatrix, g_3dViewport,
                                           &sx, &sy, &sz) == GL_TRUE) {
                                if (sz >= 0.0 && sz <= 1.0) {
                                    float screenX = (float)sx;
                                    float screenY = (float)(g_3dViewport[3] - sy);
                                    float d = std::hypot(screenX - (float)mx, screenY - (float)my);
                                    float reach = def->isGeneralUnit() ? 44.0f : 32.0f;
                                    if (d < std::min(bestDist, reach)) {
                                        bestDist = d;
                                        closestDef = def.get();
                                    }
                                }
                            }
                        }
                    }
                    for (auto& def : g_game.defenders) {
                        def->isSelected = false;
                    }
                    if (closestDef) {
                        closestDef->isSelected = true;
                        if (closestDef->isGeneralUnit()) {
                            g_game.isGeneralCommandMenuOpen = true;
                            g_game.audio.playWarHorn();
                        } else {
                            g_game.audio.playSwordSlash();
                        }
                    }
                } else {
                    // Marquee Box Selection: check multiple body heights (feet, torso, head) with 4px tolerance
                    int selCount = 0;
                    const float probeHeights[3] = { 2.0f, 9.0f, 15.0f };
                    for (auto& def : g_game.defenders) {
                        def->isSelected = false;
                        if (def->isDead || def->type == UnitType::ExplosiveBarrel || !g_has3dMatrices) continue;
                        for (float hy : probeHeights) {
                            GLdouble sx, sy, sz;
                            if (gluProject(def->pos.x, def->pos.y + hy, def->pos.z,
                                           g_3dModelMatrix, g_3dProjMatrix, g_3dViewport,
                                           &sx, &sy, &sz) == GL_TRUE && sz >= 0.0 && sz <= 1.0) {
                                float screenX = (float)sx;
                                float screenY = (float)(g_3dViewport[3] - sy);
                                if (screenX >= (minX - 4) && screenX <= (maxX + 4) &&
                                    screenY >= (minY - 4) && screenY <= (maxY + 4)) {
                                    def->isSelected = true;
                                    selCount++;
                                    break;
                                }
                            }
                        }
                    }
                    if (selCount > 0) {
                        g_game.audio.playSwordSlash();
                    }
                }
                return 0;
            } else if (g_currentScreen == GameScreen::TomeOfLore) {
                g_tomeOfLore.handleMouseUp();
            } else if (g_currentScreen == GameScreen::UpgradeMenu) {
                if (g_skinShop.isDraggingPreview) {
                    g_skinShop.handleMouseUp();
                    ReleaseCapture();
                }
            } else if (g_currentScreen == GameScreen::SkinShop) {
                if (g_skinShop.isDraggingPreview) {
                    g_skinShop.handleMouseUp();
                    ReleaseCapture();
                }
            } else if (g_currentScreen == GameScreen::MainMenu) {
                bool wasSliding = (g_mainMenu.activeVolSlider >= 0);
                bool wasCapturing = (g_mainMenu.isDraggingScrollbar || g_mainMenu.activeVolSlider >= 0);
                g_mainMenu.handleMouseUp(&g_upgrades);
                if (wasCapturing) ReleaseCapture();
                if (wasSliding) SyncAndPersistSettings();
            } else if (g_currentScreen == GameScreen::StoryArchive) {
                bool wasDrag = g_storyArchive.isDraggingAny();
                g_storyArchive.handleMouseUp(g_windowWidth, g_windowHeight, g_upgrades);
                if (wasDrag) ReleaseCapture();
                PlayStoryArchivePendingAudio();
            }
            return 0;
        }

        case WM_MOUSEWHEEL: {
            short delta = GET_WHEEL_DELTA_WPARAM(wParam);
            if (g_currentScreen == GameScreen::Battlefield) {
                if (g_battlePauseMenuOpen || g_game.stage11TutorialMode == 1 || g_game.stage11TutorialMode == 2) return 0;
                POINT pt;
                GetCursorPos(&pt);
                ScreenToClient(hWnd, &pt);
                DeckGridLayout deckL = ComputeDeckGridLayout(g_windowWidth, g_windowHeight);
                if (pt.y >= (LONG)deckL.catBarY) {
                    // Scroll Bottom Vertical-Card Deck with mouse wheel
                    const auto& deckRows = BuildDeckDisplayRows(deckL.cols);
                    int totalRows = std::max(1, (int)deckRows.size());
                    int maxScrollRow = std::max(0, totalRows - 1);
                    if (delta > 0) g_deckScrollRow--;
                    else g_deckScrollRow++;
                    g_deckScrollRow = std::clamp(g_deckScrollRow, 0, maxScrollRow);
                    return 0;
                }
                if (g_game.isThirdPersonBattleMode) {
                    g_tpCamDist = std::clamp(g_tpCamDist - (delta > 0 ? 4.5f : -4.5f), 28.0f, 95.0f);
                } else {
                    // Tactical zoom via mouse wheel over 3D battlefield: min 0.50x (2x map & rear city overview), max 7.5x close-up
                    float oldZoom = g_cameraZoom;
                    float zoomStep = (delta > 0) ? (oldZoom < 1.0f ? 0.15f : 0.55f) : (oldZoom <= 1.0f ? -0.15f : -0.55f);
                    float newZoom = std::clamp(oldZoom + zoomStep, 0.50f, 7.5f);
                    if (newZoom != oldZoom) {
                        Vec3 groundBefore = ScreenToGround(pt.x, pt.y);
                        g_cameraZoom = newZoom;
                        Vec3 groundAfter = ScreenToGround(pt.x, pt.y);
                        g_cameraTargetX += (groundBefore.x - groundAfter.x);
                        g_cameraTargetZ += (groundBefore.z - groundAfter.z);
                        ClampCameraTarget();
                    }
                }
            } else if (g_currentScreen == GameScreen::UpgradeMenu) {
                g_upgradeMenu.handleMouseWheel(delta, &g_skinShop);
            } else if (g_currentScreen == GameScreen::SkinShop) {
                POINT pt{};
                GetCursorPos(&pt);
                ScreenToClient(hWnd, &pt);
                g_skinShop.handleMouseWheel(delta, (int)pt.x, g_windowWidth, g_windowHeight);
            } else if (g_currentScreen == GameScreen::MainMenu) {
                g_mainMenu.handleMouseWheel(delta, &g_upgrades, g_windowWidth, g_windowHeight);
            } else if (g_currentScreen == GameScreen::StoryArchive) {
                g_storyArchive.handleMouseWheel(delta, g_windowWidth, g_windowHeight, g_upgrades);
            } else if (g_currentScreen == GameScreen::TomeOfLore) {
                g_tomeOfLore.handleMouseWheel(delta, g_windowWidth, g_windowHeight, &g_upgrades);
            } else if (g_currentScreen == GameScreen::MinigameSniperDrill) {
                g_sniperDrillMinigame.handleMouseWheel(delta, g_windowWidth, g_windowHeight);
            } else if (g_currentScreen == GameScreen::CampaignMap) {
                POINT pt{};
                GetCursorPos(&pt);
                ScreenToClient(hWnd, &pt);
                g_campaignMap.handleMouseWheel(delta, (int)pt.x, (int)pt.y, g_windowWidth, g_windowHeight);
            }
            return 0;
        }

#ifndef WM_MOUSEHWHEEL
#define WM_MOUSEHWHEEL 0x020E
#endif
        case WM_MOUSEHWHEEL: {
            if (g_currentScreen == GameScreen::CampaignMap) {
                short delta = GET_WHEEL_DELTA_WPARAM(wParam);
                g_campaignMap.handleHorizontalWheel(delta, g_windowWidth, g_windowHeight);
            }
            return 0;
        }

        case WM_RBUTTONDOWN: {
            int mx = LOWORD(lParam);
            int my = HIWORD(lParam);
            if (g_currentScreen == GameScreen::MinigameSniperDrill) {
                g_sniperDrillMinigame.handleRightDown(&g_game.audio);
                SyncSniperMouseLock();
                return 0;
            }
            if (g_currentScreen == GameScreen::MinigameArcade) {
                g_arcadeMinigame.handleRightClick(mx, my, g_windowWidth, g_windowHeight, &g_game.audio);
                return 0;
            }
            if (g_currentScreen == GameScreen::Battlefield) {
                if (g_battlePauseMenuOpen) return 0;
                if (g_game.stage11TutorialMode == 1 || g_game.stage11TutorialMode == 2) {
                    if (g_game.stage11TutorialMode == 2 && g_game.stage11TutorialStep == 3) {
                        Stage11TutorialSpotlight sp = ComputeStage11TutorialSpotlight(g_windowWidth, g_windowHeight, 3);
                        bool inSpot = ((float)mx >= sp.hx && (float)mx <= sp.hx + sp.hw &&
                                       (float)my >= sp.hy && (float)my <= sp.hy + sp.hh);
                        if (inSpot) {
                            bool anySel = false;
                            for (auto& def : g_game.defenders) {
                                if (def && !def->isDead && def->type != UnitType::ExplosiveBarrel && def->isSelected) {
                                    anySel = true;
                                    break;
                                }
                            }
                            if (!anySel) {
                                for (auto& def : g_game.defenders) {
                                    if (def && !def->isDead && def->type != UnitType::ExplosiveBarrel) {
                                        def->isSelected = true;
                                        break;
                                    }
                                }
                            }
                            Vec3 ground = ScreenToGround(mx, my);
                            g_game.issueMoveCommand(ground.x, ground.z, nullptr);
                            g_game.audio.playCard();
                            g_game.stage11TutorialStep = 4;
                        } else {
                            g_game.audio.playChip();
                        }
                    }
                    return 0;
                }
                if (g_isDragDeployingCard) {
                    FinishBatchCardDeployment();
                    return 0;
                }
                if (g_game.selectedCardIndex >= 0) {
                    g_game.selectedCardIndex = -1; // Cancel active card
                    return 0;
                }
                g_isRButtonDown = true;
                g_rButtonDownX = mx;
                g_rButtonDownY = my;
                g_dragCamLastX = mx;
                g_dragCamLastY = my;
                g_isRButtonDragging = false;
                SetCapture(hWnd);
                return 0;
            }
            return 0;
        }

        case WM_RBUTTONUP: {
            int mx = LOWORD(lParam);
            int my = HIWORD(lParam);
            if (g_currentScreen == GameScreen::MinigameSniperDrill) {
                g_sniperDrillMinigame.handleRightUp(&g_game.audio);
                SyncSniperMouseLock();
                return 0;
            }
            if (g_currentScreen == GameScreen::Battlefield && g_isRButtonDown) {
                ReleaseCapture();
                g_isRButtonDown = false;
                if (!g_isRButtonDragging && !g_game.isOpenWorldMode) {
                    // Age of Empires: Right-Click on ground/foe to Issue Tactical Move / Attack Command
                    int selCount = 0;
                    for (auto& def : g_game.defenders) {
                        if (def->isSelected && !def->isDead && def->type != UnitType::ExplosiveBarrel) selCount++;
                    }
                    // When Chrono Traveler Nene is on the battlefield and nothing else is selected,
                    // Right-Clicking anywhere directly sends her dashing there in Playing Cards form!
                    if (selCount == 0) {
                        if (Unit* heroGen = g_game.getActiveGeneral()) {
                            heroGen->isSelected = true;
                            selCount = 1;
                        }
                    }

                    if (selCount > 0) {
                        Vec3 ground = ScreenToGround(mx, my);
                        // Check if clicked near an enemy zombie
                        Unit* clickedZombie = nullptr;
                        float bestDist = 32.0f;
                        for (auto& z : g_game.zombies) {
                            if (z->isDead) continue;
                            float d = Vec3::distance(ground, z->pos);
                            if (d < bestDist) {
                                bestDist = d;
                                clickedZombie = z.get();
                            }
                        }
                        g_game.issueMoveCommand(ground.x, ground.z, clickedZombie);
                    }
                }
                g_isRButtonDragging = false;
                return 0;
            }
            return 0;
        }

        case WM_CHAR: {
            if (g_currentScreen == GameScreen::AccountAuth) {
                g_accounts.handleChar((wchar_t)wParam);
                return 0;
            }
            if (g_currentScreen == GameScreen::CoopLobby) {
                g_mainMenu.handleCoopChar((wchar_t)wParam);
                return 0;
            }
            if (g_currentScreen == GameScreen::Casino) {
                g_casino.handleCardRoomChar((wchar_t)wParam);
                return 0;
            }
            return 0;
        }

        case WM_KEYDOWN: {
            // F11 or Alt+Enter toggles Fullscreen / Centered Windowed
            if (wParam == VK_F11 || (wParam == VK_RETURN && (GetKeyState(VK_MENU) & 0x8000))) {
                ToggleFullscreen(hWnd);
                return 0;
            }

            if (g_currentScreen == GameScreen::AccountAuth) {
                bool reqExit = false;
                if (g_accounts.handleKeyDown(wParam, reqExit)) {
                    g_game.audio.playGold();
                    ActivateLoggedInAccount();
                } else if (reqExit) {
                    PostQuitMessage(0);
                }
                return 0;
            }

            if (g_currentScreen == GameScreen::Casino && g_casino.handleCardRoomKeyDown((int)wParam, &g_coop, g_mainMenu.coopInputName)) {
                return 0;
            }

            // 'M' toggles audio mute (unless typing room name/code or account credentials)
            if (wParam == 'M' && g_currentScreen != GameScreen::CoopLobby && g_currentScreen != GameScreen::AccountAuth &&
                !(g_currentScreen == GameScreen::Casino && g_casino.cardRoomCodeFocused)) {
                g_game.audio.toggleMute();
                return 0;
            }

            // Spacebar pauses/resumes battlefield simulation (Host authority in Co-op; locked during Stage 1-1 mandatory guide)
            if (wParam == VK_SPACE && g_currentScreen == GameScreen::Battlefield && !g_battlePauseMenuOpen && g_game.stage11TutorialMode == 0) {
                if (g_coop.isGuest()) {
                    g_game.addFloatingText("ONLY CO-OP HOST CAN PAUSE!", Vec3(g_cameraTargetX, 24.0f, g_cameraTargetZ), Color4(1.0f, 0.52f, 0.32f));
                    return 0;
                }
                g_game.isPaused = !g_game.isPaused;
                if (g_game.isPaused) g_game.audio.stopAllSfx();
                return 0;
            }

            // 'Q' toggles Smart Auto-Battle Commander (disabled in Open-World where Q = Skill 1)
            if (wParam == 'Q' && g_currentScreen == GameScreen::Battlefield && !g_battlePauseMenuOpen && g_game.stage11TutorialMode == 0 && !g_game.isOpenWorldMode) {
                if (g_coop.isGuest()) {
                    g_game.addFloatingText("ONLY CO-OP HOST CAN TOGGLE AUTO!", Vec3(g_cameraTargetX, 24.0f, g_cameraTargetZ), Color4(1.0f, 0.52f, 0.32f));
                } else {
                    g_game.isAutoBattle = !g_game.isAutoBattle;
                    if (g_game.isAutoBattle) g_game.clearManualPositionPins(false);
                    g_game.audio.playCard();
                    g_game.addFloatingText(g_game.isAutoBattle ? "AUTO COMMANDER: ON [SMART AI]" : "AUTO COMMANDER: OFF",
                                           Vec3(g_cameraTargetX, 28.0f, g_cameraTargetZ),
                                           g_game.isAutoBattle ? Color4(0.32f, 1.0f, 0.55f) : Color4(0.85f, 0.85f, 0.90f));
                }
                return 0;
            }

            // 'C' or 'R' (when not Open-World) or Home recenters tactical camera (or aligns 3rd-person camera behind hero)
            if ((wParam == 'C' || wParam == VK_HOME || (wParam == 'R' && !g_game.isOpenWorldMode)) &&
                g_currentScreen == GameScreen::Battlefield && !g_battlePauseMenuOpen && g_game.stage11TutorialMode == 0) {
                if (g_game.isThirdPersonBattleMode) {
                    if (Unit* curH = g_game.getActiveGeneral()) {
                        g_tpCamDesiredYaw = -curH->rotationY * 0.0174532925f;
                        g_tpCamPitch = 0.24f;
                        g_tpCamDist = 56.0f;
                    }
                } else {
                    ResetBattlefieldCamera();
                }
                return 0;
            }

            // TAB cycles active controlled General & smoothly switches 3rd-person camera to that character!
            if (wParam == VK_TAB && g_currentScreen == GameScreen::Battlefield && !g_battlePauseMenuOpen && g_game.stage11TutorialMode == 0) {
                if (g_game.isOpenWorldMode && g_game.openWorldSlotCount > 0) {
                    Unit* cur = g_game.getActiveGeneral();
                    int curSlot = 0;
                    for (int si = 0; si < g_game.openWorldSlotCount; si++) {
                        if (g_game.getOpenWorldSlotUnit(si) == cur) { curSlot = si; break; }
                    }
                    for (int off = 1; off <= g_game.openWorldSlotCount; off++) {
                        int nxt = (curSlot + off) % g_game.openWorldSlotCount;
                        if (Unit* switched = g_game.swapActiveGeneralToSlot(nxt)) {
                            g_game.audio.playChip();
                            g_game.addFloatingText("SWAP [" + std::to_string(nxt + 1) + "] -> " + switched->name,
                                                   switched->pos + Vec3(0, 38, 0), Color4(0.38f, 0.96f, 0.92f));
                            break;
                        }
                    }
                } else if (Unit* switched = g_game.cycleActiveGeneral(+1)) {
                    g_game.audio.playChip();
                    g_game.addFloatingText("CONTROL -> " + switched->name, switched->pos + Vec3(0, 38, 0), Color4(0.38f, 0.96f, 0.92f));
                }
                return 0;
            }

            // F1..F5 selects General slot 1..5 directly and switches camera in 3rd-person mode
            if (wParam >= VK_F1 && wParam <= VK_F5 && g_currentScreen == GameScreen::Battlefield && !g_battlePauseMenuOpen && g_game.stage11TutorialMode == 0) {
                int sl = (int)(wParam - VK_F1);
                if (Unit* switched = (g_game.isOpenWorldMode ? g_game.swapActiveGeneralToSlot(sl) : g_game.selectActiveGeneralBySlot(sl))) {
                    g_game.audio.playChip();
                    g_game.addFloatingText("CONTROL -> " + switched->name, switched->pos + Vec3(0, 38, 0), Color4(0.38f, 0.96f, 0.92f));
                }
                return 0;
            }

            // Suppress OS beep for Open-World Q/E/R/1..5 or classic 1/2/3 hotkeys
            if (g_currentScreen == GameScreen::Battlefield && !g_battlePauseMenuOpen && g_game.stage11TutorialMode == 0 &&
                ((g_game.isOpenWorldMode && (wParam == 'Q' || wParam == 'E' || wParam == 'R' ||
                                             (wParam >= '1' && wParam <= '5') ||
                                             (wParam >= VK_NUMPAD1 && wParam <= VK_NUMPAD5))) ||
                 (!g_game.isOpenWorldMode && g_game.hasActiveGeneral() &&
                  (wParam == '1' || wParam == '2' || wParam == '3' ||
                   wParam == VK_NUMPAD1 || wParam == VK_NUMPAD2 || wParam == VK_NUMPAD3)))) {
                return 0;
            }

            if (g_currentScreen == GameScreen::StoryDialogue) {
                if (g_storyDialogue.handleKeyDown((int)wParam)) {
                    FinishStoryDialogue();
                }
                return 0;
            }

            if (g_currentScreen == GameScreen::StoryArchive) {
                auto act = g_storyArchive.handleKeyDown((int)wParam, g_upgrades);
                PlayStoryArchivePendingAudio();
                DispatchStoryArchiveAction(act);
                return 0;
            }

            if (g_currentScreen == GameScreen::Stage11IntroCutscene) {
                if (g_stage11Cutscene.handleKeyDown((int)wParam)) {
                    FinishStage11IntroCutscene();
                }
                return 0;
            }

            if (g_currentScreen == GameScreen::VladNeneCutscene) {
                if (g_vladNeneCutscene.handleKeyDown((int)wParam)) {
                    FinishVladNeneCutscene();
                }
                return 0;
            }

            if (g_currentScreen == GameScreen::MinigameBarrelRoll) {
                if (wParam == VK_ESCAPE) {
                    SetScreen(GameScreen::MinigameMenu);
                    return 0;
                }
                g_barrelRollMinigame.handleKeyDown((int)wParam, &g_game.audio);
                return 0;
            }

            if (g_currentScreen == GameScreen::MinigameSniperDrill) {
                if (wParam == VK_ESCAPE) {
                    // ESC immediately unlocks cursor and returns to Minigames Hub!
                    g_sniperDrillMinigame.releaseMouseLock();
                    SyncSniperMouseLock();
                    SetScreen(GameScreen::MinigameMenu);
                    return 0;
                }
                g_sniperDrillMinigame.handleKeyDown((int)wParam, &g_game.audio);
                SyncSniperMouseLock();
                return 0;
            }

            if (g_currentScreen == GameScreen::MinigameArcade) {
                if (wParam == VK_ESCAPE) {
                    SetScreen(GameScreen::MinigameMenu);
                    return 0;
                }
                g_arcadeMinigame.handleKeyDown((int)wParam, &g_game.audio);
                return 0;
            }

            if (g_currentScreen == GameScreen::MinigameMenu) {
                if (wParam == VK_ESCAPE) {
                    if (g_minigameReturnScreen == GameScreen::CampaignMap) {
                        g_campaignMap.maxUnlockedStage = g_upgrades.getDifficultyProgressStage(g_campaignMap.selectedDifficulty);
                    }
                    SetScreen(g_minigameReturnScreen);
                    return 0;
                }
            }

            if (wParam == VK_ESCAPE) {
                if (g_currentScreen == GameScreen::MainMenu) {
                    if (g_mainMenu.showMailModal) {
                        g_mainMenu.showMailModal = false;
                        return 0;
                    }
                    if (g_mainMenu.showCheckInModal) {
                        g_mainMenu.showCheckInModal = false;
                        return 0;
                    }
                    if (g_mainMenu.showDailyModal) {
                        g_mainMenu.showDailyModal = false;
                        return 0;
                    }
                    if (g_mainMenu.showAchieveModal) {
                        g_mainMenu.showAchieveModal = false;
                        return 0;
                    }
                    if (g_mainMenu.showMainQuestModal) {
                        g_mainMenu.showMainQuestModal = false;
                        return 0;
                    }
                    if (g_mainMenu.showLevelRewardModal) {
                        g_mainMenu.showLevelRewardModal = false;
                        return 0;
                    }
                    if (g_mainMenu.showEndlessDiffModal) {
                        g_mainMenu.showEndlessDiffModal = false;
                        return 0;
                    }
                    if (g_mainMenu.showSettings) {
                        g_mainMenu.showSettings = false;
                        SyncAndPersistSettings();
                        return 0;
                    }
                    if (g_mainMenu.showChangelog) {
                        g_mainMenu.showChangelog = false;
                        return 0;
                    }
                } else if (g_currentScreen == GameScreen::TomeOfLore) {
                    g_game.audio.playCard();
                    if (!g_tomeOfLore.standaloneTierMode && !g_tomeOfLore.inChapterMenu) {
                        g_tomeOfLore.inChapterMenu = true;
                        return 0;
                    }
                    g_tomeOfLore.standaloneTierMode = false;
                    if (g_tomeReturnScreen == GameScreen::Battlefield && !g_battlePauseMenuOpen) {
                        g_game.isPaused = false;
                    }
                    SetScreen(g_tomeReturnScreen);
                    return 0;
                } else if (g_currentScreen == GameScreen::Battlefield) {
                    if (g_battlePauseMenuOpen) {
                        CloseBattlePauseMenu();
                    } else if (g_game.isGeneralCommandMenuOpen) {
                        g_game.isGeneralCommandMenuOpen = false;
                    } else {
                        OpenBattlePauseMenu();
                    }
                    return 0;
                } else if (g_currentScreen == GameScreen::CoopLobby) {
                    if (g_coop.isInRoom()) g_coop.closeRoom();
                    SetScreen(GameScreen::MainMenu);
                    return 0;
                } else if (g_currentScreen == GameScreen::CampaignMap || g_currentScreen == GameScreen::UpgradeMenu || g_currentScreen == GameScreen::SkinShop) {
                    g_upgrades.saveGame();
                    SetScreen(GameScreen::MainMenu);
                    return 0;
                } else if (g_currentScreen == GameScreen::Casino) {
                    if (!g_casino.isTutorialLocked()) {
                        g_upgrades.saveGame();
                        SetScreen(GameScreen::MainMenu);
                    }
                    return 0;
                }
            }
            return 0;
        }

        case WM_KILLFOCUS: {
            g_sniperDrillMinigame.releaseMouseLock();
            SyncSniperMouseLock();
            return 0;
        }

        case WM_DESTROY: {
            g_game.audio.stopAllSfx();
            g_game.audio.stopBgm();
            PostQuitMessage(0);
            return 0;
        }
    }
    return DefWindowProc(hWnd, uMsg, wParam, lParam);
}

void RenderScene() {
    if (g_currentScreen == GameScreen::Battlefield) {
        EnsureVisibleCardAvatarsBaked();
    }
    glClearColor(0.07f, 0.09f, 0.12f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Dynamic torch flickers
    float flickerNorth = 1.0f + 0.2f * std::sin(g_globalTime * 12.0f);
    float flickerSouth = 1.0f + 0.2f * std::cos(g_globalTime * 15.0f);

    if (g_currentScreen == GameScreen::LoadingScreen) {
        Renderer3D::setup2DProjection(g_windowWidth, g_windowHeight);
        float w = (float)g_windowWidth, h = (float)g_windowHeight;
        float s = std::clamp(std::min(w / 1280.0f, h / 720.0f), 0.75f, 1.35f);
        UIRenderer::drawRect(0, 0, w, h, Color4(0.03f, 0.04f, 0.08f, 1.0f));
        // Subtle cathedral radial glow panels
        UIRenderer::drawRect(w * 0.14f, h * 0.16f, w * 0.72f, h * 0.68f, Color4(0.05f, 0.08f, 0.14f, 0.96f), true, Color4(0.96f, 0.77f, 0.24f, 0.65f));
        UIRenderer::drawStringCentered("HUMAN VS UNDEAD", w * 0.5f, h * 0.25f, 36.0f * s, Color4(0.98f, 0.82f, 0.28f));
        UIRenderer::drawStringCentered("CITADEL DEFENSE ENGINE // BETA 0.0.22", w * 0.5f, h * 0.34f, 13.5f * s, Color4(0.65f, 0.86f, 1.0f));

        // Animated Emblem Diamond Spinner
        float cx = w * 0.5f, cy = h * 0.49f, rad = 34.0f * s;
        float ang = g_globalTime * 2.4f;
        UIRenderer::drawRect(cx - rad, cy - rad, rad * 2.0f, rad * 2.0f, Color4(0.08f, 0.13f, 0.22f, 0.92f), true, Color4(0.42f, 0.90f, 1.0f));
        for (int k = 0; k < 8; k++) {
            float a = ang + k * 0.7854f;
            float ox = cx + std::cos(a) * (rad * 0.65f);
            float oy = cy + std::sin(a) * (rad * 0.65f);
            float dot = (4.0f + (k % 2) * 2.0f) * s;
            UIRenderer::drawRect(ox - dot * 0.5f, oy - dot * 0.5f, dot, dot, (k % 2 == 0) ? Color4(1.0f, 0.82f, 0.28f) : Color4(0.42f, 0.96f, 1.0f));
        }

        float pct = std::clamp(g_loadingVisualProgress, 0.0f, 1.0f);
        float barW = std::min(680.0f * s, w * 0.62f), barH = 26.0f * s;
        float barX = (w - barW) * 0.5f, barY = h * 0.64f;
        UIRenderer::drawRect(barX, barY, barW, barH, Color4(0.06f, 0.08f, 0.13f, 0.98f), true, Color4(0.96f, 0.77f, 0.24f, 0.85f));
        if (pct > 0.01f) {
            UIRenderer::drawRect(barX + 3.0f, barY + 3.0f, (barW - 6.0f) * pct, barH - 6.0f, Color4(0.28f, 0.84f, 0.48f, 0.98f));
            UIRenderer::drawRect(barX + 3.0f, barY + 3.0f, (barW - 6.0f) * pct, 5.0f * s, Color4(0.62f, 1.0f, 0.74f, 0.85f));
        }
        char pctStr[32];
        snprintf(pctStr, sizeof(pctStr), "%d%%", (int)std::round(pct * 100.0f));
        UIRenderer::drawStringCentered(std::string(pctStr), w * 0.5f, barY + 6.0f * s, 12.0f * s, Color4(1, 1, 1));
        UIRenderer::drawStringCentered(g_loadingStatusText, w * 0.5f, barY + 42.0f * s, 11.5f * s, Color4(0.84f, 0.92f, 1.0f));
        UIRenderer::drawStringCentered("JAPANESE ORCHESTRAL OST | 10-PLAYER CO-OP ROOMS | X10 SPEED ENGINE", w * 0.5f, h * 0.79f, 9.8f * s, Color4(0.55f, 0.68f, 0.84f));
    } else if (g_currentScreen == GameScreen::CoopLobby) {
        g_mainMenu.renderCoopLobby(g_windowWidth, g_windowHeight, g_coop, g_globalTime);
    } else if (g_currentScreen == GameScreen::AccountAuth) {
        Renderer3D::setup3DProjection(g_windowWidth, g_windowHeight, 44.0f);
        g_cameraOrbitAngle += 0.003f;
        float camX = -200.0f + std::sin(g_cameraOrbitAngle) * 35.0f;
        float camZ = 220.0f + std::cos(g_cameraOrbitAngle) * 35.0f;
        gluLookAt(camX, 110, camZ, -240, 40, 0, 0, 1, 0);
        Renderer3D::setupLighting(Vec3(CASTLE_WALL_X + 24, 48, -132), Vec3(CASTLE_WALL_X + 24, 48, 132), flickerNorth, flickerSouth);
        ModelDrawer::drawBattlefield();
        ModelDrawer::drawCastleWall(g_globalTime);
        g_accounts.render(g_windowWidth, g_windowHeight, g_globalTime);
    } else if (g_currentScreen == GameScreen::MainMenu) {
        if (!g_mainMenu.showLoadoutModal && !g_mainMenu.showSettings &&
            !g_mainMenu.showDailyModal && !g_mainMenu.showAchieveModal &&
            !g_mainMenu.showMainQuestModal && !g_mainMenu.showLevelRewardModal) {
            // --- 1. MAIN MENU: 3D ALDRIC'S CASTLE BACKGROUND ---
            Renderer3D::setup3DProjection(g_windowWidth, g_windowHeight, 44.0f);

            // Orbital camera moving gently around the castle
            g_cameraOrbitAngle += 0.003f;
            float camX = -200.0f + std::sin(g_cameraOrbitAngle) * 35.0f;
            float camZ = 220.0f + std::cos(g_cameraOrbitAngle) * 35.0f;

            gluLookAt(camX, 110, camZ, -240, 40, 0, 0, 1, 0);

            Renderer3D::setupLighting(Vec3(CASTLE_WALL_X + 24, 48, -132), Vec3(CASTLE_WALL_X + 24, 48, 132), flickerNorth, flickerSouth);

            ModelDrawer::drawBattlefield();
            ModelDrawer::drawCastleWall(g_globalTime);
        }

        // 2D Main Menu UI Overlay with Timed Auto-Save Status & Cached Resume Battle Check (no per-frame disk I/O!)
        if (g_menuSnapshotCacheDirty) {
            g_menuSnapshotCacheDirty = false;
            g_cachedResumeLabel.clear();
            bool rEnd = false;
            int rStage = 1, rWaveDay = 1, rGold = 0;
            int64_t rTs = 0;
            if (GameManager::peekBattleSnapshot(rEnd, rStage, rWaveDay, rGold, rTs)) {
                g_cachedResumeLabel = rEnd
                    ? ("RESUME SAVED BATTLE: ENDLESS DAY " + std::to_string(rWaveDay))
                    : ("RESUME SAVED BATTLE: " + FormatStageCode(rStage) + " (W" + std::to_string(rWaveDay) + ")");
            }
        }
        const std::string& resumeLbl = g_cachedResumeLabel;
        g_mainMenu.render(g_windowWidth, g_windowHeight, g_game.audio.getIsMuted(),
                          g_upgrades.formatPlayTime(), g_upgrades.formatLastSavedAgo(), resumeLbl,
                          g_globalTime, g_upgrades.treasury,
                          g_upgrades.getDifficultyProgressStage(g_mainMenu.selectedDifficulty) + 1,
                          &g_upgrades, g_accounts.activeUsername);

    } else if (g_currentScreen == GameScreen::CampaignMap) {
        // --- 1B. REALM CAMPAIGN MAP ---
        g_campaignMap.update(0.016f);
        static int s_stageMasteryMasks[TOTAL_CAMPAIGN_STAGES];
        for (int s = 1; s <= TOTAL_CAMPAIGN_STAGES; s++) {
            s_stageMasteryMasks[s - 1] = g_upgrades.getStageMasteryBuffBitMask(s);
        }
        g_campaignMap.render(g_windowWidth, g_windowHeight, g_upgrades.treasury, s_stageMasteryMasks, g_upgrades.getTotalMasteryBuffsEarned(), g_upgrades.subStageClearedMask);

    } else if (g_currentScreen == GameScreen::MinigameMenu) {
        // --- 1C. ROYAL MINIGAMES HUB ---
        g_minigameSelect.render(g_windowWidth, g_windowHeight);

    } else if (g_currentScreen == GameScreen::MinigameBarrelRoll) {
        // --- 1D. MINIGAME: ROLLING POWDER KEGS ---
        g_barrelRollMinigame.render(g_windowWidth, g_windowHeight);

    } else if (g_currentScreen == GameScreen::MinigameSniperDrill) {
        // --- 1E. MINIGAME: BONE SNIPER DRILL ---
        g_sniperDrillMinigame.render(g_windowWidth, g_windowHeight);

    } else if (g_currentScreen == GameScreen::MinigameArcade) {
        // --- 1F. ROYAL MINIGAMES ARCADE (14 ORIGINAL GAMES) ---
        g_arcadeMinigame.render(g_windowWidth, g_windowHeight);

    } else if (g_currentScreen == GameScreen::StoryDialogue) {
        // --- 2. PRE-BATTLE STORY DIALOGUE (2 TO 4 2D CHARACTERS) ---
        g_storyDialogue.render(g_windowWidth, g_windowHeight, g_globalTime);

    } else if (g_currentScreen == GameScreen::StoryArchive) {
        g_storyArchive.render(g_windowWidth, g_windowHeight, g_globalTime, g_upgrades);
        PlayStoryArchivePendingAudio();

    } else if (g_currentScreen == GameScreen::VladNeneCutscene) {
        g_vladNeneCutscene.render(g_windowWidth, g_windowHeight, g_globalTime);

    } else if (g_currentScreen == GameScreen::Stage11IntroCutscene) {
        g_stage11Cutscene.render(g_windowWidth, g_windowHeight, g_globalTime);

    } else if (g_currentScreen == GameScreen::UpgradeMenu) {
        // --- 3. ROYAL CITADEL EXCHANGE & GEAR CHESTS ---
        g_upgradeMenu.render(g_windowWidth, g_windowHeight, g_upgrades, g_skinShop);

    } else if (g_currentScreen == GameScreen::SkinShop) {
        // --- 3B. COSMETIC SKIN BOUTIQUE ---
        g_skinShop.render(g_windowWidth, g_windowHeight, g_upgrades.treasury, g_upgrades);

    } else if (g_currentScreen == GameScreen::Casino) {
        // --- 3C. ROYAL HIGH-ROLLER CASINO ---
        g_casino.render(g_windowWidth, g_windowHeight, g_upgrades.treasury, g_upgrades, &g_coop);

    } else if (g_currentScreen == GameScreen::TomeOfLore) {
        // --- 4. TOME OF LORE & BESTIARY ---
        g_tomeOfLore.render(g_windowWidth, g_windowHeight, g_globalTime, g_upgrades);
        int cv = g_tomeOfLore.consumeCodexVoice();
        if (cv == 1)      g_game.audio.playChronoVoiceCarrot();
        else if (cv == 2) g_game.audio.playChronoVoiceGiggle();
        else if (cv == 3) g_game.audio.playChronoVoiceJuggle();
        else if (cv == 4) g_game.audio.playChronoVoiceBalance();
        else if (cv == 5) g_game.audio.playChronoVoicePortal();

    } else if (g_currentScreen == GameScreen::Battlefield) {
        // --- 5. BATTLEFIELD: HIGH TACTICAL ISOMETRIC PERSPECTIVE ---
        LightingEnvironmentState stageLight = ComputeStageLighting(g_game.activeEnv, g_game.stageTimer, g_game.getStageProgress());
        glClearColor(stageLight.skyHorizon.r, stageLight.skyHorizon.g, stageLight.skyHorizon.b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        Renderer3D::setup3DProjection(g_windowWidth, g_windowHeight, BATTLE_CAM_FOV);
        Renderer3D::enableStageFog(stageLight);

        // Elevated Tactical Camera: High altitude viewpoint granting crisp overview without exposing eastern void
        // Dynamic camera zoom controlled by mouse wheel (1.0x to 10.0x, never shrinks below 1.0x initial view)
        // Age of Empires Dynamic Pan Target: shifts smoothly via MMB/RMB drag, screen edge scroll, or WASD
        float eyeY = GetBattleCamEyeY();
        float eyeZ = GetBattleCamEyeZ();
        float camEyeX = g_cameraTargetX, camEyeY = eyeY, camEyeZ = eyeZ;
        float camLookX = g_cameraTargetX, camLookY = 0.0f, camLookZ = g_cameraTargetZ;

        bool activeTpCam = (g_game.isThirdPersonBattleMode && g_game.hasActiveGeneral());
        if (activeTpCam) {
            if (!g_tpCamInitialized) UpdateThirdPersonCamera(0.016f, true);
            camEyeX  = g_tpCamCurEye.x;
            camEyeY  = g_tpCamCurEye.y;
            camEyeZ  = g_tpCamCurEye.z;
            camLookX = g_tpCamCurLook.x;
            camLookY = g_tpCamCurLook.y;
            camLookZ = g_tpCamCurLook.z;
        } else if (g_game.heroSpawnCamTimer > 0.0f && g_game.heroSpawnCamDuration > 0.1f) {
            float tN = std::clamp(1.0f - (g_game.heroSpawnCamTimer / g_game.heroSpawnCamDuration), 0.0f, 1.0f);
            float easeIn  = std::clamp(tN / 0.16f, 0.0f, 1.0f);
            float easeOut = std::clamp((1.0f - tN) / 0.20f, 0.0f, 1.0f);
            auto sm = [](float u) { return u * u * (3.0f - 2.0f * u); };
            float b = std::min(sm(easeIn), sm(easeOut));

            Unit* fg = g_game.getActiveGeneral();
            Vec3 gp = fg ? fg->pos : g_game.heroSpawnCamTarget;
            float heroLookX = gp.x;
            float heroLookY = 9.0f;
            float heroLookZ = gp.z;
            float heroEyeX  = gp.x + 28.0f;
            float heroEyeY  = 15.5f;
            float heroEyeZ  = gp.z + 24.0f;

            camEyeX  += (heroEyeX  - camEyeX)  * b;
            camEyeY  += (heroEyeY  - camEyeY)  * b;
            camEyeZ  += (heroEyeZ  - camEyeZ)  * b;
            camLookX += (heroLookX - camLookX) * b;
            camLookY += (heroLookY - camLookY) * b;
            camLookZ += (heroLookZ - camLookZ) * b;
        }
        if (g_game.cameraShakeTimer > 0.0f && !g_game.isPaused) {
            float sh = g_game.cameraShakeIntensity * std::clamp(g_game.cameraShakeTimer * 2.5f, 0.0f, 1.0f);
            float sx = std::sin(g_globalTime * 55.0f) * sh;
            float sz = std::cos(g_globalTime * 48.0f) * sh;
            camEyeX += sx; camEyeZ += sz;
            camLookX += sx * 0.5f; camLookZ += sz * 0.5f;
        }
        gluLookAt(camEyeX, camEyeY, camEyeZ, camLookX, camLookY, camLookZ, 0, 1, 0);

        // Save current 3D matrices for mathematically exact mouse raycasting & gluProject
        glGetDoublev(GL_MODELVIEW_MATRIX, g_3dModelMatrix);
        glGetDoublev(GL_PROJECTION_MATRIX, g_3dProjMatrix);
        glGetIntegerv(GL_VIEWPORT, g_3dViewport);
        g_has3dMatrices = true;

        Renderer3D::drawStageSkyBackdrop(g_game.activeEnv, stageLight, camEyeX, camEyeZ, g_globalTime);
        Renderer3D::setupStageLighting(stageLight, Vec3(CASTLE_WALL_X + 24, 48, -132), Vec3(CASTLE_WALL_X + 24, 48, 132), flickerNorth, flickerSouth);

        // Generous Camera View-Box Culling bounds set early for City, Castle Wall, Ramparts, Mines & Units
        float aspectVis = (float)g_windowWidth / (float)std::max(1, g_windowHeight);
        float visHalfZ = activeTpCam ? 650.0f : (std::max(eyeY, camEyeY + 260.0f) * 0.78f + 190.0f);
        float visHalfX = activeTpCam ? 950.0f : (visHalfZ * aspectVis + 220.0f);
        float cullCtrX = activeTpCam ? (camLookX + 120.0f) : camLookX;
        float cullCtrZ = activeTpCam ? 0.0f : camLookZ;
        auto isUnitInView = [&](const Vec3& p) -> bool {
            return std::abs(p.x - cullCtrX) <= visHalfX &&
                   std::abs(p.z - cullCtrZ) <= visHalfZ;
        };
        Renderer3D::setViewCullBounds(true, cullCtrX, cullCtrZ, visHalfX, visHalfZ);

        // Draw Environment & Thriving City / Wu Village behind wall (or Open-World Arena for non-battlefield Part 1+)
        if (g_game.isOpenWorldMode) {
            ModelDrawer::drawOpenWorldArena(g_globalTime, g_game.activePart1StageIdx);
        } else {
            bool isWuVillage = (!g_game.isEndlessMode && !g_game.isFarmDomainMode &&
                                ((g_game.currentStage >= 101 && g_game.currentStage <= 140) || g_game.isSubStageMode));
            ModelDrawer::drawBattlefield(g_game.activeEnv);
            ModelDrawer::drawCityBehindWall(g_globalTime, isWuVillage);
            ModelDrawer::drawCastleWall(g_globalTime, g_game.isWallLoaderActive, g_game.isWallLoaderCarryingBarrel, g_game.wallLoaderAnimTimer, g_game.isAct2(), isWuVillage);
            ModelDrawer::drawRampartArchers(g_game.wallArcherLevel, g_globalTime, g_game.isCastleBreakthrough, g_game.isAct2());
            ModelDrawer::drawCastleGoldGearLift(g_globalTime, g_game.isAct2());
        }

        // Draw Age of Empires RTS Unit Selection Rings on Ground
        for (auto& def : g_game.defenders) {
            if (def->isSelected && !def->isDead && def->type != UnitType::ExplosiveBarrel && isUnitInView(def->pos)) {
                float selR = (def->type == UnitType::ColossusCyclops) ? 26.0f : ((def->type == UnitType::MountedKnight) ? 14.0f : 10.0f);
                Renderer3D::drawSelectionRing(def->pos.x, def->pos.z, selR, g_globalTime);
            }
        }

        // Draw RTS Waypoint Command Markers
        for (const auto& cm : g_game.commandMarkers) {
            if (isUnitInView(cm.pos)) {
                Renderer3D::drawCommandMarker(cm.pos, cm.life, cm.maxLife, cm.isAttack);
            }
        }

        // Draw 3D Ore Mines on the field (Stage 1-2+)
        for (const auto& mine : g_game.oreMines) {
            if (!isUnitInView(mine.pos)) continue;
            glPushMatrix();
            glTranslatef(mine.pos.x, mine.pos.y, mine.pos.z);
            ModelDrawer::drawOreMine(g_globalTime);
            glPopMatrix();
        }

        // Draw 3D Military Outpost Tents (Endless Mode)
        for (const auto& tent : g_game.outpostTents) {
            if (!tent.isDestroyed && isUnitInView(tent.pos)) {
                glPushMatrix();
                glTranslatef(tent.pos.x, tent.pos.y, tent.pos.z);
                ModelDrawer::drawMilitaryTent(tent.bannerWave, tent.hp / tent.maxHp);
                // Draw Tent Overhead Health Bar
                float pct = std::clamp(tent.hp / tent.maxHp, 0.0f, 1.0f);
                glTranslatef(0, 24.0f, 0);
                Renderer3D::drawBox(20.0f, 2.0f, 0.4f, Color4(0.1f, 0.1f, 0.1f));
                glPushMatrix();
                glTranslatef(-(20.0f * (1.0f - pct)) * 0.5f, 0, 0.1f);
                Renderer3D::drawBox(20.0f * pct, 2.0f, 0.4f, Color4(0.3f, 0.85f, 1.0f));
                glPopMatrix();
                glPopMatrix();
            }
        }

        // Draw 3D Gacha Bunny Gift Boxes summoned by Chrono Sovereign E
        for (const auto& gbox : g_game.bunnyGiftBoxes) {
            if (isUnitInView(gbox.pos)) {
                glPushMatrix();
                glTranslatef(gbox.pos.x, gbox.pos.y, gbox.pos.z);
                ModelDrawer::drawBunnyGiftBox3D(g_globalTime + gbox.age, gbox.fuseTimer, gbox.rarity);
                glPopMatrix();
            }
        }

        // Draw Visible Units (Guest uses Host-synced proxy roster when in Co-op match)
        size_t totalActiveFieldUnits = g_coop.isGuest() ? g_coop.latestUnits.size() : (g_game.defenders.size() + g_game.zombies.size());
        Renderer3D::s_crowdLodMode = (totalActiveFieldUnits >= 22 && visHalfX > 220.0f) || totalActiveFieldUnits >= 44;
        if (g_coop.isGuest() && !g_coop.latestUnits.empty()) {
            static std::vector<std::unique_ptr<Unit>> s_coopProxyUnits;
            if (g_coop.hasNewUnitBatch) {
                g_coop.hasNewUnitBatch = false;
                s_coopProxyUnits.clear();
                s_coopProxyUnits.reserve(g_coop.latestUnits.size());
                for (const auto& nu : g_coop.latestUnits) {
                    if (nu.isDead) continue;
                    auto u = std::make_unique<Unit>(static_cast<UnitType>(nu.unitTypeId), Vec3(nu.x, nu.y, nu.z), nu.isDefender != 0, &g_upgrades);
                    u->currentHp = std::max(1.0f, u->maxHp * nu.hpRatio);
                    s_coopProxyUnits.push_back(std::move(u));
                }
            }
            for (auto& pu : s_coopProxyUnits) {
                if (isUnitInView(pu->pos)) pu->draw();
            }
        } else {
            // Draw Visible Defenders
            for (auto& def : g_game.defenders) {
                if (isUnitInView(def->pos)) def->draw();
            }

            // Draw Visible Zombies & Tactical Intro Scouting Preview Undead
            for (auto& z : g_game.zombies) {
                if (isUnitInView(z->pos)) z->draw();
            }
            for (auto& pz : g_game.introPreviewZombies) {
                if (isUnitInView(pz->pos)) pz->draw();
            }
        }
        Renderer3D::s_crowdLodMode = false;

        // Draw Ground Hazard Pools (Acid Blight & Glacial Frost)
        for (const auto& hz : g_game.toxicZones) {
            float pulse = 0.72f + 0.18f * std::sin(g_globalTime * 4.5f + hz.pos.x);
            Color4 hzCol = hz.isFrost ? Color4(0.28f, 0.85f, 1.0f) : Color4(0.32f, 0.92f, 0.22f);
            Renderer3D::drawGroundTelegraphCircle(hz.pos.x, hz.pos.z, hz.radius, pulse, hzCol);
        }

        // Draw Telegraphed Ground Meteor / Glacial Strike Warnings & Barrel 35m Blast Shockwaves
        for (const auto& mw : g_game.meteorWarnings) {
            float fillPct = (mw.duration > 0.01f) ? (mw.timer / mw.duration) : 1.0f;
            Renderer3D::drawGroundTelegraphCircle(mw.pos.x, mw.pos.z, mw.radius, fillPct, mw.color);
        }
        for (const auto& sw : g_game.barrelShockwaves) {
            float pct = std::clamp(sw.life / std::max(0.05f, sw.maxLife), 0.0f, 1.0f);
            float expandR = sw.maxRadius * (0.25f + 0.75f * pct);
            float fade = 1.0f - pct;
            Renderer3D::drawGroundTelegraphCircle(sw.pos.x, sw.pos.z, expandR, fade * 0.6f, Color4(sw.color.r, sw.color.g, sw.color.b, fade));
            Renderer3D::drawGroundTelegraphCircle(sw.pos.x, sw.pos.z, sw.maxRadius, fade * 0.25f, Color4(sw.color.r * 0.85f, sw.color.g * 0.80f, std::min(1.0f, sw.color.b * 1.1f), fade * 0.75f));
        }

        // Draw Boss Phase Nova Telegraph Circle
        if (g_game.isBossInPhaseTransition && g_game.bossUnitPtr && !g_game.bossUnitPtr->isDead) {
            float fillPct = 1.0f - std::clamp(g_game.bossTransitionTimer / std::max(0.1f, g_game.bossTransitionDuration), 0.0f, 1.0f);
            Color4 novaCol = (g_game.bossUnitPtr->bossVariant == 1) ? Color4(0.35f, 0.9f, 1.0f) : Color4(0.95f, 0.18f, 0.25f);
            Renderer3D::drawGroundTelegraphCircle(g_game.bossUnitPtr->pos.x, g_game.bossUnitPtr->pos.z, GameManager::BOSS_NOVA_RADIUS, fillPct, novaCol);
        }

        // Draw Empress Xuan Yu & Endless Calamity Mini-Boss Skill Telegraphs
        for (const auto& z : g_game.zombies) {
            if (z->isDead) continue;
            if (z->type == UnitType::ZombieQueen && g_game.queenWaveTimer >= 8.2f) {
                float pct = std::clamp((g_game.queenWaveTimer - 8.2f) / 1.8f, 0.0f, 1.0f);
                Renderer3D::drawGroundTelegraphLane(z->pos.x - 165.0f, z->pos.z, 165.0f, 26.0f, pct, Color4(0.95f, 0.2f, 0.45f));
            }
            if (!z->isBossWindup) continue;
            float fillPct = 1.0f - std::clamp(z->bossWindupTimer / std::max(0.1f, z->bossWindupDuration), 0.0f, 1.0f);
            if (z->type == UnitType::MiniBossAbyssalButcher) {
                float xStart = std::min(z->pos.x, z->bossChargeTarget.x);
                float len = std::max(90.0f, std::abs(z->pos.x - z->bossChargeTarget.x));
                Renderer3D::drawGroundTelegraphLane(xStart, z->pos.z, len, 22.0f, fillPct, Color4(1.0f, 0.35f, 0.12f));
            } else if (z->type == UnitType::MiniBossNetherColossus) {
                Renderer3D::drawGroundTelegraphCircle(z->pos.x, z->pos.z, 110.0f, fillPct, Color4(0.75f, 0.25f, 1.0f));
            } else if (z->type == UnitType::MiniBossBlightBehemoth) {
                Renderer3D::drawGroundTelegraphCircle(z->pos.x, z->pos.z, 75.0f, fillPct, Color4(0.35f, 0.95f, 0.2f));
            } else if (z->type == UnitType::MiniBossGraveTitan || z->type == UnitType::MiniBossDreadRevenant) {
                Renderer3D::drawGroundTelegraphCircle(z->pos.x, z->pos.z, 72.0f, fillPct, Color4(1.0f, 0.45f, 0.15f));
            }
        }

        // Draw Artillery Shells
        for (auto& shot : g_game.artilleryShots) {
            if (!shot.isDetonated) {
                float t = shot.progress;
                float curX = shot.startPos.x + (shot.targetPos.x - shot.startPos.x) * t;
                float curZ = shot.startPos.z + (shot.targetPos.z - shot.startPos.z) * t;
                float curY = (1.0f - t) * shot.startPos.y + 4.0f * (shot.peakY - shot.startPos.y) * t * (1.0f - t);

                glPushMatrix();
                glTranslatef(curX, curY, curZ);
                Renderer3D::drawBox(5, 5, 5, Color4(0.2f, 0.2f, 0.25f));
                glPopMatrix();
            }
        }

        // Draw Thrown Explosive Barrels (Tumbling Ballistic Flight)
        for (const auto& b : g_game.thrownBarrels) {
            if (!b.isLanded) {
                float t = b.progress;
                float curX = b.startPos.x + (b.targetPos.x - b.startPos.x) * t;
                float curZ = b.startPos.z + (b.targetPos.z - b.startPos.z) * t;
                float curY = (1.0f - t) * b.startPos.y + 4.0f * (b.peakY - b.startPos.y) * t * (1.0f - t);

                glPushMatrix();
                glTranslatef(curX, curY, curZ);
                glRotatef(b.pitchAngle, 1, 0, 0);
                glRotatef(b.rollAngle, 0, 0, 1);
                // 3D Oak Barrel
                Renderer3D::drawCylinder(6.0f, 6.4f, 13.0f, 14, Color4(0.48f, 0.30f, 0.16f));
                // Metal Hoops
                glPushMatrix();
                glTranslatef(0, 4.0f, 0);
                Renderer3D::drawCylinder(6.5f, 6.5f, 1.8f, 14, Color4(0.25f, 0.25f, 0.30f));
                glTranslatef(0, -8.0f, 0);
                Renderer3D::drawCylinder(6.5f, 6.5f, 1.8f, 14, Color4(0.25f, 0.25f, 0.30f));
                glPopMatrix();
                // Burning fuse on top
                glPushMatrix();
                glTranslatef(0, 7.5f, 0);
                Renderer3D::drawBox(1.0f, 2.5f, 1.0f, Color4(0.35f, 0.25f, 0.15f));
                glTranslatef(0, 1.8f, 0);
                Renderer3D::drawBox(1.5f, 1.5f, 1.5f, Color4(1.0f, 0.7f, 0.15f));
                glPopMatrix();
                glPopMatrix();
            }
        }

        // Draw High-Velocity Rampart Projectiles (Bow Arrow -> Heavy Crossbow Bolt -> Arcane Rifle Plasma Bolt!)
        for (const auto& a : g_game.rampartArrows) {
            if (!a.isHit) {
                float t = a.progress;
                float curX = a.startPos.x + (a.targetPos.x - a.startPos.x) * t;
                float curY = a.startPos.y + (a.targetPos.y - a.startPos.y) * t;
                float curZ = a.startPos.z + (a.targetPos.z - a.startPos.z) * t;
                if (!Renderer3D::isPointInViewXZ(curX, curZ, 30.0f)) continue;

                glPushMatrix();
                glTranslatef(curX, curY, curZ);
                Vec3 dir = (a.targetPos - a.startPos).normalized();
                float pitch = -std::asin(std::clamp(dir.y, -1.0f, 1.0f)) * 57.29578f;
                float yaw = -std::atan2(dir.z, dir.x) * 57.29578f;
                glRotatef(yaw, 0, 1, 0);
                glRotatef(pitch, 0, 0, 1);

                if (a.weaponTier == 3) {
                    // TIER IV: Arcane Magic SR Heavy Sniper Rail-Bolt + Plasma Trail Halo
                    Renderer3D::setEmissive(Color4(0.92f, 0.35f, 1.0f), 1.15f);
                    Renderer3D::drawBox(22.0f, 1.6f, 1.6f, Color4(0.95f, 0.45f, 1.0f));
                    Renderer3D::drawBox(14.0f, 2.4f, 2.4f, Color4(0.35f, 0.96f, 1.0f, 0.55f));
                    glTranslatef(9.0f, 0, 0);
                    Renderer3D::drawOctahedron(2.2f, Color4(1.0f, 0.88f, 0.35f));
                    Renderer3D::clearEmissive();
                } else if (a.weaponTier == 2) {
                    // TIER III: Arcane Magic AR Rapid Assault Tracer Bolt
                    Renderer3D::setEmissive(Color4(0.30f, 0.94f, 1.0f), 0.95f);
                    Renderer3D::drawBox(14.0f, 1.15f, 1.15f, Color4(0.35f, 0.96f, 1.0f));
                    glTranslatef(6.0f, 0, 0);
                    Renderer3D::drawOctahedron(1.5f, Color4(0.82f, 0.45f, 1.0f));
                    Renderer3D::clearEmissive();
                } else if (a.weaponTier == 1) {
                    // Steel Heavy Crossbow Bolt
                    Renderer3D::drawBox(8.5f, 0.9f, 0.9f, Color4(0.70f, 0.78f, 0.86f));
                    glTranslatef(4.5f, 0, 0);
                    Renderer3D::drawBox(2.4f, 1.6f, 1.6f, Color4(0.35f, 0.95f, 0.65f));
                    glTranslatef(-10.0f, 0, 0);
                    Renderer3D::drawBox(2.0f, 2.4f, 2.4f, Color4(0.25f, 0.85f, 0.55f));
                } else {
                    // Standard Wooden Shaft Arrow
                    Renderer3D::drawBox(10.0f, 0.7f, 0.7f, Color4(0.55f, 0.38f, 0.20f));
                    glTranslatef(5.2f, 0, 0);
                    Renderer3D::drawBox(2.2f, 1.4f, 1.4f, Color4(0.85f, 0.88f, 0.92f));
                    glTranslatef(-11.5f, 0, 0);
                    Renderer3D::drawBox(2.5f, 2.2f, 2.2f, Color4(0.95f, 0.95f, 0.92f));
                }
                glPopMatrix();
            }
        }

        // Draw Active Physical Projectiles (Arrows, Magic Bolts, Bombs, Rocks with real-life physics & ballistics)
        for (const auto& proj : g_game.activeProjectiles) {
            if (proj.isFinished) continue;

            float t = std::clamp(proj.progress, 0.0f, 1.0f);
            float curX = proj.startPos.x + (proj.targetPos.x - proj.startPos.x) * t;
            float curZ = proj.startPos.z + (proj.targetPos.z - proj.startPos.z) * t;
            if (!Renderer3D::isPointInViewXZ(curX, curZ, 30.0f)) continue;
            float curY = 0.0f;

            float vx = (proj.targetPos.x - proj.startPos.x) / proj.duration;
            float vz = (proj.targetPos.z - proj.startPos.z) / proj.duration;
            float vy = 0.0f;

            if (proj.kind == ProjectileKind::Arrow) {
                float dist = Vec3::distance(proj.startPos, proj.targetPos);
                float arcH = 12.0f + dist * 0.07f;
                curY = (1.0f - t) * proj.startPos.y + t * proj.targetPos.y + 4.0f * arcH * t * (1.0f - t);
                vy = (proj.targetPos.y - proj.startPos.y) / proj.duration + 4.0f * arcH * (1.0f - 2.0f * t) / proj.duration;
            } else if (proj.kind == ProjectileKind::MagicBolt) {
                float wave = std::sin(t * 6.28318f) * 2.2f;
                curY = (1.0f - t) * proj.startPos.y + t * proj.targetPos.y + wave;
                vy = (proj.targetPos.y - proj.startPos.y) / proj.duration + std::cos(t * 6.28318f) * 6.28318f * 2.2f / proj.duration;
            } else {
                curY = (1.0f - t) * proj.startPos.y + 4.0f * (proj.peakY - proj.startPos.y) * t * (1.0f - t);
                vy = (proj.targetPos.y - proj.startPos.y) / proj.duration + 4.0f * (proj.peakY - proj.startPos.y) * (1.0f - 2.0f * t) / proj.duration;
            }

            glPushMatrix();
            glTranslatef(curX, curY, curZ);

            if (proj.kind == ProjectileKind::Arrow) {
                // Ballistic tangent pitch alignment
                float vHoriz = std::hypot(vx, vz);
                float pitch = -std::atan2(vy, std::max(1e-3f, vHoriz)) * 57.29578f;
                float yaw = -std::atan2(vz, vx) * 57.29578f;
                glRotatef(yaw, 0, 1, 0);
                glRotatef(pitch, 0, 0, 1);

                // Wooden shaft
                Renderer3D::drawBox(9.5f, 0.7f, 0.7f, Color4(0.55f, 0.38f, 0.20f));
                // Arrowhead
                glPushMatrix();
                glTranslatef(5.0f, 0, 0);
                Renderer3D::drawBox(2.2f, 1.4f, 1.4f, proj.color);
                glPopMatrix();
                // Goose feather fletchings
                glPushMatrix();
                glTranslatef(-4.8f, 0, 0);
                Renderer3D::drawBox(2.2f, 2.0f, 2.0f, Color4(0.92f, 0.92f, 0.90f));
                glPopMatrix();
            } else if (proj.kind == ProjectileKind::MagicBolt) {
                if (proj.attackerType == UnitType::HeroChronoTraveler) {
                    // Razor-sharp spinning Playing Card volley thrown by Nene!
                    float vHoriz = std::hypot(vx, vz);
                    float pitch = -std::atan2(vy, std::max(1e-3f, vHoriz)) * 57.29578f;
                    float yaw = -std::atan2(vz, vx) * 57.29578f;
                    glRotatef(yaw, 0, 1, 0);
                    glRotatef(pitch, 0, 0, 1);
                    glRotatef(g_globalTime * 1140.0f + proj.startPos.z * 23.0f, 0, 1, 0);
                    int suitIdx = std::abs((int)std::round(proj.targetPos.z * 0.5f + proj.damage)) % 4;
                    ModelDrawer::drawSinglePlayingCard(3.8f, 2.55f, suitIdx, 1.0f);
                } else {
                    // Pulsing arcane energy projectile
                    float pulse = 0.8f + 0.3f * std::sin(g_globalTime * 18.0f);
                    glRotatef(g_globalTime * 240.0f, 1, 1, 0);
                    Renderer3D::drawBox(3.5f * pulse, 3.5f * pulse, 3.5f * pulse, proj.color);
                    Renderer3D::drawBox(5.0f, 1.5f, 1.5f, Color4(1.0f, 1.0f, 1.0f, 0.85f));
                }
            } else if (proj.kind == ProjectileKind::Bomb) {
                // Tumbling explosive powder bomb
                glRotatef(g_globalTime * 360.0f, 1, 0.5f, 0.2f);
                Renderer3D::drawSphere(3.8f, 8, 8, Color4(0.18f, 0.18f, 0.22f));
                glPushMatrix();
                glTranslatef(0, 4.2f, 0);
                Renderer3D::drawBox(1.2f, 1.8f, 1.2f, Color4(1.0f, 0.6f, 0.1f));
                glPopMatrix();
            } else if (proj.kind == ProjectileKind::Rock) {
                // Tumbling rough artillery granite boulder
                glRotatef(g_globalTime * 280.0f, 0.7f, 1.0f, 0.4f);
                Renderer3D::drawBox(4.8f, 4.2f, 4.5f, Color4(0.45f, 0.45f, 0.48f));
                Renderer3D::drawBox(3.5f, 5.0f, 3.8f, Color4(0.35f, 0.35f, 0.38f));
            }

            glPopMatrix();
        }

        // Draw Particles (Frustum-culled & Batched into single GL_QUADS draw call for high FPS in massive hordes)
        if (!g_game.particles.empty()) {
            glDisable(GL_LIGHTING);
            glBegin(GL_QUADS);
            for (const auto& p : g_game.particles) {
                if (!isUnitInView(p.pos)) continue;
                float r = p.size * 0.65f;
                glColor4f(p.color.r, p.color.g, p.color.b, p.color.a);
                glVertex3f(p.pos.x - r, p.pos.y - r, p.pos.z);
                glVertex3f(p.pos.x + r, p.pos.y - r, p.pos.z);
                glVertex3f(p.pos.x + r, p.pos.y + r, p.pos.z);
                glVertex3f(p.pos.x - r, p.pos.y + r, p.pos.z);

                glVertex3f(p.pos.x, p.pos.y - r, p.pos.z - r);
                glVertex3f(p.pos.x, p.pos.y - r, p.pos.z + r);
                glVertex3f(p.pos.x, p.pos.y + r, p.pos.z + r);
                glVertex3f(p.pos.x, p.pos.y + r, p.pos.z - r);
            }
            glEnd();
            glEnable(GL_LIGHTING);
        }

        // Draw Upgraded General Skill 3D VFX, Lightning Arcs & Stage Weather Particles
        for (const auto& vfx : g_game.generalSkillVfx) {
            if (isUnitInView(vfx.targetPos) || isUnitInView(vfx.origin)) {
                Renderer3D::drawGeneralSkillVfx(vfx, g_globalTime);
            }
        }
        for (const auto& arc : g_game.lightningArcVfx) {
            if (isUnitInView(arc.from) || isUnitInView(arc.to)) {
                Renderer3D::drawLightningArc3D(arc.from, arc.to, arc.life / std::max(0.05f, arc.maxLife), arc.color, g_globalTime);
            }
        }
        Renderer3D::drawWeatherEffects3D(g_game.activeEnv.weather, camLookX, camLookZ, g_globalTime, stageLight);

        // Draw 3D Deployment Hologram Indicator under mouse cursor if a card is selected
        if (g_game.selectedCardIndex >= 0 && g_game.selectedCardIndex < (int)g_game.deck.size()) {
            auto& card = g_game.deck[g_game.selectedCardIndex];
            Vec3 groundPos = ScreenToGround(g_mouseX, g_mouseY);

            bool allowEnemyZone = (card.type == UnitType::Cannonball || card.type == UnitType::ExplosiveBarrel || card.type == UnitType::ColossusCyclops);
            bool valid = g_game.isPlayableDeployPos(groundPos.x, groundPos.z, allowEnemyZone);

            Color4 ringCol = valid ? Color4(0.3f, 1.0f, 0.4f, 0.85f) : Color4(1.0f, 0.25f, 0.25f, 0.85f);

            glPushMatrix();
            glTranslatef(groundPos.x, 0.5f, groundPos.z);

            // Glowing target ring (plus AoE danger/shockwave perimeter for Powder Keg & Single-Use 20m Cyclops)
            Renderer3D::drawCylinder(8.0f, 7.2f, 1.2f, 16, ringCol);
            if ((card.type == UnitType::ExplosiveBarrel || card.type == UnitType::ColossusCyclops) && valid) {
                float warnPulse = 0.18f + 0.08f * std::sin(g_globalTime * 6.0f);
                float aoeR = (card.type == UnitType::ColossusCyclops) ? 220.0f : BARREL_EXPLOSION_RADIUS;
                Renderer3D::drawGroundTelegraphCircle(groundPos.x, groundPos.z, aoeR, warnPulse, Color4(1.0f, 0.36f, 0.12f, 0.92f));
            }

            // Inner pulse disc
            float pulse = 0.5f + 0.3f * std::sin(g_globalTime * 8.0f);
            Renderer3D::drawBox(10.0f, 0.4f, 10.0f, Color4(ringCol.r, ringCol.g, ringCol.b, pulse));

            // Preview hologram of unit
            if (valid) {
                glPushMatrix();
                glRotatef(90.0f, 0, 1, 0);
                switch (card.type) {
                    case UnitType::Knight: ModelDrawer::drawKnight(0, 0); break;
                    case UnitType::AscendedKnight: ModelDrawer::drawAscendedKnight(g_globalTime, 0); break;
                    case UnitType::HeavyKnight: ModelDrawer::drawHeavyKnight(0); break;
                    case UnitType::ColossusCyclops: ModelDrawer::drawCyclops(g_globalTime, 0); break;
                    case UnitType::Miner: ModelDrawer::drawMiner(0); break;
                    case UnitType::GoldCaravan: ModelDrawer::drawGoldCaravan(g_globalTime); break;
                    case UnitType::ArcaneAirship: ModelDrawer::drawArcaneBalloon(g_globalTime, 0.0f, 140, 220, false, true); break;
                    case UnitType::TreasuryMint: ModelDrawer::drawTreasuryMint(g_globalTime); break;
                    case UnitType::ExplosiveBarrel: ModelDrawer::drawBarrel(g_globalTime); break;
                    case UnitType::IceMage: ModelDrawer::drawFrostMage(0); break;
                    case UnitType::Assassin: ModelDrawer::drawAssassin(); break;
                    case UnitType::MountedKnight: ModelDrawer::drawMountedKnight(0); break;
                    case UnitType::Paladin: ModelDrawer::drawPaladin(0); break;
                    case UnitType::Pyromancer: ModelDrawer::drawPyromancer(0); break;
                    case UnitType::StandardBearer: ModelDrawer::drawStandardBearer(0); break;
                    case UnitType::SkyRider: ModelDrawer::drawSkyRider(g_globalTime, 0); break;
                    case UnitType::Priest: ModelDrawer::drawPriest(0, 0); break;
                    case UnitType::BattleMedic: ModelDrawer::drawBattleMedic(0, 0); break;
                    case UnitType::ShieldSmith: ModelDrawer::drawShieldSmith(0, 0); break;
                    case UnitType::WarDrummer: ModelDrawer::drawWarDrummer(0, 0); break;
                    case UnitType::AegisKnight: ModelDrawer::drawAegisKnight(0, 0); break;
                    case UnitType::Alchemist: ModelDrawer::drawAlchemist(0, 0); break;
                    case UnitType::Bannerman: ModelDrawer::drawBannerman(0, 0); break;
                    case UnitType::Chaplain: ModelDrawer::drawChaplain(0, 0); break;
                    case UnitType::SupplyQuartermaster: ModelDrawer::drawSupplyQuartermaster(0, 0); break;
                    case UnitType::SupportThrower: ModelDrawer::drawSupportThrower(0, 0); break;
                    case UnitType::Crossbowman:
                    case UnitType::Halberdier:
                    case UnitType::TempestMage:
                    case UnitType::Shieldbreaker:
                    case UnitType::SunCleric:
                    case UnitType::Ballista:
                    case UnitType::SentinelWarden:
                    case UnitType::Valkyrie:
                        ModelDrawer::drawSpecialistDefender(card.type, g_globalTime, 0, false);
                        break;
                    case UnitType::HeroEmpressXuanYu:
                    case UnitType::HeroSirGalahad:
                    case UnitType::HeroLadyZephyr:
                    case UnitType::HeroCaptainLyra:
                    case UnitType::HeroLordDave:
                    case UnitType::HeroChronoTraveler:
                        ModelDrawer::drawHeroGeneral(card.type, g_globalTime, 0, false);
                        break;
                    default:
                        if (GetUltimateTroopSpec(card.type)) {
                            ModelDrawer::drawUltimateChampion(card.type, g_globalTime, 0);
                        } else if (GetExtraTroopSpec(card.type)) {
                            ModelDrawer::drawSpecialistDefender(card.type, g_globalTime, 0, false);
                        }
                        break;
                }
                glPopMatrix();
            }

            glPopMatrix();
        }


        Renderer3D::setViewCullBounds(false);

        // --- 2D TACTICAL HUD ---
        Renderer3D::setup2DProjection(g_windowWidth, g_windowHeight);

        // Top Bar Background
        UIRenderer::drawRect(0, 0, g_windowWidth, 48, Color4(0.08f, 0.1f, 0.14f, 0.94f), true, Color4(0.96f, 0.77f, 0.24f, 0.6f));

        // Top-Left Bar: Open-World Squad HP vs Classic Castle Wall HP
        float hpBarW = (g_windowWidth >= 1440) ? 175.0f : 120.0f;
        float hpTextX = 120.0f + hpBarW + 10.0f;
        if (g_game.isOpenWorldMode) {
            Unit* agTop = g_game.getActiveGeneral();
            int aliveCnt = (int)g_game.getLivingGenerals().size();
            int totSlots = std::max(1, g_game.openWorldSlotCount);
            UIRenderer::drawString("SQUAD (" + std::to_string(aliveCnt) + "/" + std::to_string(totSlots) + "):", 18, 16, 12, Color4(0.38f, 0.96f, 0.92f));
            float heroPct = (agTop && agTop->maxHp > 0.0f) ? (agTop->currentHp / agTop->maxHp) : 0.0f;
            Color4 hCol = (heroPct < 0.3f) ? Color4(0.9f, 0.2f, 0.2f) : Color4(0.35f, 0.96f, 0.58f);
            UIRenderer::drawMeter(120, 14, hpBarW, 20, heroPct, hCol);
            std::string hpLbl = agTop ? (std::to_string((int)agTop->currentHp) + " / " + std::to_string((int)agTop->maxHp) + " HP") : "KO";
            UIRenderer::drawString(hpLbl, hpTextX, 16, 11, Color4(1, 1, 1));
        } else {
            UIRenderer::drawString("CASTLE WALL:", 18, 16, 12, Color4(0.96f, 0.77f, 0.24f));
            float castlePct = (g_game.castleMaxHp > 0) ? (g_game.castleHp / g_game.castleMaxHp) : 0.0f;
            Color4 barCol = (castlePct < 0.3f) ? Color4(0.9f, 0.2f, 0.2f) : Color4(0.96f, 0.7f, 0.1f);
            UIRenderer::drawMeter(120, 14, hpBarW, 20, castlePct, barCol);
            UIRenderer::drawString(std::to_string((int)g_game.castleHp) + " / " + std::to_string((int)g_game.castleMaxHp) + " HP", hpTextX, 16, 11, Color4(1, 1, 1));
        }

        // Responsive Mid-Section for Treasury Counter, Stage & Difficulty Badge
        BattleHudLayout hudL = ComputeBattleHudLayout(g_windowWidth);
        float hudLeftEnd = hpTextX + 105.0f;
        float hudRightStart = hudL.hudRightStart;
        float midAvailable = hudRightStart - hudLeftEnd;

        float goldX = hudLeftEnd + 8.0f;
        float stageX = hudLeftEnd + 145.0f;
        float midFont = (midAvailable >= 360.0f) ? 12.0f : 10.2f;
        if (midAvailable > 400.0f) {
            goldX = hudLeftEnd + (midAvailable * 0.10f);
            stageX = hudLeftEnd + (midAvailable * 0.54f);
        } else if (midAvailable > 220.0f) {
            goldX = hudLeftEnd + 6.0f;
            stageX = hudLeftEnd + (midAvailable * 0.48f);
        }

        // In-Match Gold Counter & Live 300-Troop Cap Indicator
        std::string goldPrefix = g_coop.isInRoom() ? "SHARED GOLD: " : "GOLD: ";
        int liveTroops = g_coop.isGuest() ? (int)g_coop.latestUnits.size() : g_game.countLivingDefenders();
        UIRenderer::drawString(goldPrefix + formatCurrency(g_game.gold) + " G (+" + std::to_string(g_game.getPassiveGoldAmount()) + "/5s)  |  TROOPS: " +
                               std::to_string(liveTroops) + "/" + std::to_string(GameManager::MAX_FIELD_DEFENDERS),
                               goldX, 16, midFont,
                               (liveTroops >= GameManager::MAX_FIELD_DEFENDERS) ? Color4(1.0f, 0.38f, 0.32f) : Color4(1.0f, 0.85f, 0.2f));
        if (g_coop.isInRoom()) {
            UIRenderer::drawRect(18.0f, 54.0f, 315.0f, 22.0f, Color4(0.06f, 0.14f, 0.22f, 0.92f), true, Color4(0.35f, 0.90f, 1.0f));
            UIRenderer::drawString("CO-OP " + std::to_string(g_coop.countPlayers()) + "/10 | CODE: " + g_coop.roomCode + (g_coop.isHost() ? " [HOST]" : " [ALLY]"),
                                   26.0f, 59.0f, 9.2f, Color4(0.48f, 0.96f, 1.0f));
        }

        // Per-Stage Unique Environment, Weather, Day/Night & Live Tactical Minimap HUD
        {
            const StageEnvironmentProfile& env = g_game.activeEnv;
            WeatherCombatMods wMods = g_game.getActiveWeatherMods();
            float envX = 14.0f;
            float envY = g_coop.isInRoom() ? 82.0f : (g_game.isOpenWorldMode ? 90.0f : 56.0f);
            float envW = 264.0f;
            float envH = g_game.isOpenWorldMode ? 48.0f : 114.0f;

            UIRenderer::drawRect(envX, envY, envW, envH, Color4(0.05f, 0.08f, 0.12f, 0.88f), true, env.hudFrameColor);
            // Header: Biome + Map Size + Sun/Moon Clock
            UIRenderer::drawRect(envX + 1.0f, envY + 1.0f, envW - 2.0f, 19.0f,
                                 Color4(env.hudFrameColor.r * 0.18f, env.hudFrameColor.g * 0.18f, env.hudFrameColor.b * 0.18f, 0.94f));
            int mapWUnits = (int)std::lround(env.fieldMaxX - CASTLE_WALL_X);
            int mapHUnits = (int)std::lround(env.fieldHalfZ * 2.0f);
            std::string bioTitle = std::string(env.biomeName) + " " + std::to_string(mapWUnits) + "x" + std::to_string(mapHUnits);
            if (bioTitle.size() > 24) bioTitle = bioTitle.substr(0, 24);
            UIRenderer::drawString(bioTitle, envX + 6.0f, envY + 5.0f, 7.8f, env.hudFrameColor);

            int hrInt = (int)std::floor(stageLight.currentHour) % 24;
            int mnInt = (int)std::floor((stageLight.currentHour - std::floor(stageLight.currentHour)) * 60.0f);
            char clkBuf[24];
            snprintf(clkBuf, sizeof(clkBuf), "%s %02d:%02d", stageLight.isNight ? "NIGHT" : "DAY", hrInt, mnInt);
            UIRenderer::drawString(clkBuf, envX + envW - 68.0f, envY + 5.0f, 7.6f, stageLight.sunMoonColor);

            // Middle Weather & Modifiers Strip
            UIRenderer::drawRect(envX + 4.0f, envY + 22.0f, envW - 8.0f, 24.0f,
                                 Color4(0.08f, 0.11f, 0.16f, 0.92f), true, Color4(wMods.badgeColor.r, wMods.badgeColor.g, wMods.badgeColor.b, 0.72f));
            std::string wLine1 = std::string(wMods.shortName) + " | " + env.layoutName + " (" + env.timeLabel + ")";
            if (wLine1.size() > 36) wLine1 = wLine1.substr(0, 36);
            UIRenderer::drawString(wLine1, envX + 8.0f, envY + 25.0f, 7.4f, wMods.badgeColor);
            UIRenderer::drawString(wMods.effectSummary, envX + 8.0f, envY + 35.5f, 7.0f, Color4(0.92f, 0.96f, 1.0f));

            // Bottom Live Tactical Minimap scaled to Stage Dimensions
            if (!g_game.isOpenWorldMode) {
                float mmBoxX = envX + 4.0f;
                float mmBoxY = envY + 49.0f;
                float mmBoxW = envW - 8.0f;
                float mmBoxH = 60.0f;
                float worldSpanX = std::max(400.0f, env.fieldMaxX - CASTLE_WALL_X);
                float worldSpanZ = std::max(200.0f, env.fieldHalfZ * 2.0f);
                float mmScale = std::min((mmBoxW - 8.0f) / worldSpanX, (mmBoxH - 6.0f) / worldSpanZ);
                float mmW = worldSpanX * mmScale;
                float mmH = worldSpanZ * mmScale;
                float mmX = mmBoxX + (mmBoxW - mmW) * 0.5f;
                float mmY = mmBoxY + (mmBoxH - mmH) * 0.5f;

                UIRenderer::drawRect(mmBoxX, mmBoxY, mmBoxW, mmBoxH, Color4(0.03f, 0.05f, 0.08f, 0.94f), true, Color4(0.28f, 0.36f, 0.48f, 0.65f));
                UIRenderer::drawRect(mmX, mmY, mmW, mmH,
                                     Color4(env.groundPrimary.r * 0.75f, env.groundPrimary.g * 0.75f, env.groundPrimary.b * 0.75f, 0.95f),
                                     true, Color4(env.hudFrameColor.r, env.hudFrameColor.g, env.hudFrameColor.b, 0.65f));

                auto toMmX = [&](float wx) { return mmX + std::clamp((wx - CASTLE_WALL_X) / worldSpanX, 0.0f, 1.0f) * mmW; };
                auto toMmY = [&](float wz) { return mmY + std::clamp((wz + env.fieldHalfZ) / worldSpanZ, 0.0f, 1.0f) * mmH; };

                // Moat strip + Castle Wall bar
                float moatX0 = toMmX(GameManager::MOAT_WEST_X);
                float moatX1 = toMmX(GameManager::MOAT_EAST_X);
                UIRenderer::drawRect(moatX0, mmY + 1.0f, std::max(2.0f, moatX1 - moatX0), mmH - 2.0f, env.moatWaterColor);
                UIRenderer::drawRect(mmX, mmY, 3.0f, mmH, Color4(0.75f, 0.85f, 0.95f));

                // Road layout indicator lines
                glColor4f(env.roadColor.r + 0.16f, env.roadColor.g + 0.16f, env.roadColor.b + 0.16f, 0.85f);
                glLineWidth(2.0f);
                if (env.isDualGate || env.layout == MapLayoutKind::TwinFlankRoads) {
                    float lz = env.isDualGate ? 165.0f : std::min(135.0f, env.fieldHalfZ * 0.34f);
                    for (float s : { -1.0f, 1.0f }) {
                        float ry = toMmY(s * lz);
                        glBegin(GL_LINES); glVertex2f(mmX + 2.0f, ry); glVertex2f(mmX + mmW - 2.0f, ry); glEnd();
                    }
                } else {
                    glBegin(GL_LINE_STRIP);
                    for (int k = 0; k <= 12; k++) {
                        float t = (float)k / 12.0f;
                        float wx = CASTLE_WALL_X + t * worldSpanX;
                        float wz = (env.layout == MapLayoutKind::SinuousWindingRoad || env.layout == MapLayoutKind::SplitRiverBasin)
                                 ? (std::sin((wx + 190.0f) * 0.0055f + (float)(env.stageNum % 31) * 0.43f) * env.roadCurvature)
                                 : 0.0f;
                        glVertex2f(toMmX(wx), toMmY(wz));
                    }
                    glEnd();
                }
                if (env.layout == MapLayoutKind::CrossroadsBastion) {
                    float cx = toMmX(CASTLE_WALL_X + worldSpanX * 0.42f);
                    glBegin(GL_LINES); glVertex2f(cx, mmY + 2.0f); glVertex2f(cx, mmY + mmH - 2.0f); glEnd();
                }
                glLineWidth(1.0f);

                // Ore Mines (Gold), Defenders (Cyan/Green), Generals (Gold), Enemies (Red)
                for (const auto& m : g_game.oreMines) {
                    UIRenderer::drawRect(toMmX(m.pos.x) - 1.5f, toMmY(m.pos.z) - 1.5f, 3.0f, 3.0f, Color4(1.0f, 0.85f, 0.22f));
                }
                for (const auto& def : g_game.defenders) {
                    if (!def || def->isDead || def->isDespawned) continue;
                    bool isGen = def->isGeneralUnit();
                    float sz = isGen ? 4.0f : 2.2f;
                    UIRenderer::drawRect(toMmX(def->pos.x) - sz * 0.5f, toMmY(def->pos.z) - sz * 0.5f, sz, sz,
                                         isGen ? Color4(1.0f, 0.92f, 0.25f) : Color4(0.32f, 0.94f, 1.0f));
                }
                for (const auto& z : g_game.zombies) {
                    if (!z || z->isDead || z->isDespawned) continue;
                    bool isB = z->isBoss() || z->isMiniBoss();
                    float sz = isB ? 4.5f : 2.2f;
                    UIRenderer::drawRect(toMmX(z->pos.x) - sz * 0.5f, toMmY(z->pos.z) - sz * 0.5f, sz, sz,
                                         isB ? Color4(1.0f, 0.22f, 0.65f) : Color4(1.0f, 0.28f, 0.24f));
                }
                // Camera Center Reticle
                float camMmX = toMmX(g_cameraTargetX);
                float camMmY = toMmY(g_cameraTargetZ);
                UIRenderer::drawRect(camMmX - 6.0f, camMmY - 4.0f, 12.0f, 8.0f, Color4(0, 0, 0, 0), true, Color4(1.0f, 1.0f, 1.0f, 0.72f));
            }
        }

        // Current Stage & Difficulty Tier Badge
        const DifficultyConfig& dc = GetDifficultyConfig(g_game.activeDifficulty);
        const char* diffTag = (midAvailable >= 360.0f) ? dc.name : dc.shortName;
        std::string stageDisp = (g_game.isFarmDomainMode
            ? (std::string(GetFarmDomainName(g_game.activeFarmDomain)) + " " + GetRomanNumeral(g_game.activeFarmTier))
            : (g_game.isEndlessMode
                ? ("ENDLESS D" + std::to_string(g_game.endlessDay))
                : ("STAGE " + FormatStageCode(g_game.currentStage)))) + " [" + std::string(diffTag) + "]";
        UIRenderer::drawString(stageDisp, stageX, 16, midFont, (g_game.activeDifficulty != GameDifficulty::Normal) ? dc.color : (g_game.isEndlessMode ? Color4(1.0f, 0.85f, 0.35f) : Color4(0.85f, 0.9f, 1.0f)));

        // Smart Auto-Battle Commander Toggle Button [Q] (or Open-World Mode badge)
        if (g_game.isOpenWorldMode) {
            UIRenderer::drawRect(hudL.autoX, 8.0f, hudL.autoW, 32.0f, Color4(0.08f, 0.20f, 0.28f, 0.94f), true, Color4(0.38f, 0.96f, 0.92f));
            UIRenderer::drawStringCentered("OPEN WORLD", hudL.autoX + hudL.autoW * 0.5f, 11.0f, 8.8f, Color4(0.45f, 1.0f, 0.92f));
            UIRenderer::drawStringCentered("Q/E/R | 1-5", hudL.autoX + hudL.autoW * 0.5f, 25.0f, 7.6f, Color4(0.84f, 0.96f, 1.0f));
        } else {
            bool autoActive = g_game.isAutoBattle && !g_coop.isGuest();
            float autoPulse = autoActive ? (0.82f + 0.18f * std::sin(g_globalTime * 6.0f)) : 1.0f;
            Color4 autoBg = g_coop.isGuest() ? Color4(0.12f, 0.14f, 0.18f, 0.72f)
                          : (autoActive ? Color4(0.08f, 0.36f * autoPulse, 0.22f, 0.96f) : Color4(0.14f, 0.17f, 0.24f, 0.88f));
            Color4 autoBd = g_coop.isGuest() ? Color4(0.35f, 0.40f, 0.48f, 0.6f)
                          : (autoActive ? Color4(0.32f, 1.0f, 0.58f, 0.98f) : Color4(0.45f, 0.55f, 0.68f, 0.82f));
            Color4 autoTx = g_coop.isGuest() ? Color4(0.55f, 0.60f, 0.68f)
                          : (autoActive ? Color4(0.48f, 1.0f, 0.68f) : Color4(0.82f, 0.86f, 0.92f));
            UIRenderer::drawRect(hudL.autoX, 8.0f, hudL.autoW, 32.0f, autoBg, true, autoBd);
            std::string autoLbl = g_coop.isGuest() ? "AUTO: --" : (autoActive ? "AUTO: ON" : "AUTO: OFF");
            UIRenderer::drawString(autoLbl, hudL.autoX + 8.0f, 12.0f, 9.6f, autoTx);
            UIRenderer::drawString("AI [Q]", hudL.autoX + 26.0f, 26.0f, 8.2f, autoActive ? Color4(0.85f, 1.0f, 0.88f) : Color4(0.56f, 0.64f, 0.76f));
        }

        // Tactical Camera Navigation Controls on Right (Age of Empires)
        bool isCamOffset = (g_cameraZoom > 1.01f || std::abs(g_cameraTargetX - GetDefaultCamTargetX()) > 1.0f || std::abs(g_cameraTargetZ - GetDefaultCamTargetZ()) > 1.0f);
        Color4 resetBg = isCamOffset ? Color4(0.18f, 0.28f, 0.38f, 0.92f) : Color4(0.12f, 0.15f, 0.20f, 0.75f);
        Color4 resetBorder = isCamOffset ? Color4(0.40f, 0.85f, 1.0f, 0.95f) : Color4(0.35f, 0.45f, 0.55f, 0.6f);
        UIRenderer::drawRect(hudL.resetX, 8, hudL.resetW, 32, resetBg, true, resetBorder);
        UIRenderer::drawString("RESET [C]", hudL.resetX + 8.0f, 17, 9.6f, isCamOffset ? Color4(0.45f, 0.95f, 1.0f) : Color4(0.7f, 0.75f, 0.8f));

        // Dynamic In-Battle Mouse Wheel Zoom Badge (1.0x to 10.0x)
        char zoomBuf[32];
        snprintf(zoomBuf, sizeof(zoomBuf), "ZOOM:%.1fX", g_cameraZoom);
        UIRenderer::drawRect(hudL.zoomX, 8, hudL.zoomW, 32, Color4(0.12f, 0.18f, 0.28f, 0.88f), true, Color4(0.35f, 0.75f, 1.0f));
        UIRenderer::drawString(zoomBuf, hudL.zoomX + 6.0f, 17, 9.4f, Color4(0.4f, 0.88f, 1.0f));

        UIRenderer::drawRect(hudL.codexX, 8, hudL.codexW, 32, Color4(0.96f, 0.77f, 0.24f, 0.3f), true, Color4(0.96f, 0.77f, 0.24f));
        UIRenderer::drawString("CODEX", hudL.codexX + 10.0f, 17, 9.8f, Color4(0.96f, 0.77f, 0.24f));

        // Game Speed Slider (0.5x to 10.0x; Host-controlled in Co-op)
        {
            const SpeedSliderLayout& spdL = hudL.speed;
            float spd = std::clamp(g_game.gameSpeed, 0.5f, 10.0f);
            float spdNorm = (spd - 0.5f) / 9.5f;
            Color4 spdBorder = (spd > 6.0f) ? Color4(1.0f, 0.32f, 0.26f)
                             : (spd > 3.0f) ? Color4(1.0f, 0.55f, 0.25f)
                             : (spd > 1.05f) ? Color4(0.96f, 0.77f, 0.24f)
                             : (spd < 0.95f) ? Color4(0.38f, 0.82f, 1.0f)
                                             : Color4(0.38f, 0.92f, 0.52f);
            UIRenderer::drawRect(spdL.boxX, spdL.boxY, spdL.boxW, spdL.boxH, Color4(0.12f, 0.15f, 0.22f, 0.92f), true, spdBorder);

            char spdBuf[32];
            snprintf(spdBuf, sizeof(spdBuf), g_coop.isGuest() ? "HOST:%.1fX" : "SPD:%.1fX", spd);
            UIRenderer::drawString("0.5", spdL.boxX + 5.0f, spdL.boxY + 4.0f, 8.0f, Color4(0.62f, 0.70f, 0.82f));
            UIRenderer::drawString(spdBuf, spdL.boxX + 44.0f, spdL.boxY + 3.0f, 9.4f, spdBorder);
            UIRenderer::drawString("10X", spdL.boxX + spdL.boxW - 25.0f, spdL.boxY + 4.0f, 8.0f, Color4(0.62f, 0.70f, 0.82f));

            // Slider track + active fill + draggable thumb
            UIRenderer::drawRect(spdL.trackX, spdL.trackY, spdL.trackW, spdL.trackH, Color4(0.05f, 0.07f, 0.10f, 0.98f), true, Color4(0.35f, 0.42f, 0.54f));
            UIRenderer::drawRect(spdL.trackX, spdL.trackY, std::max(2.0f, spdL.trackW * spdNorm), spdL.trackH, spdBorder);
            // Reference notch at 1.0x
            float oneX = spdL.trackX + spdL.trackW * ((1.0f - 0.5f) / 9.5f);
            UIRenderer::drawRect(oneX - 1.0f, spdL.trackY - 2.0f, 2.0f, spdL.trackH + 4.0f, Color4(0.85f, 0.90f, 0.98f, 0.75f));
            // Thumb knob
            float thumbX = spdL.trackX + spdL.trackW * spdNorm;
            UIRenderer::drawRect(thumbX - 5.0f, spdL.trackY - 4.0f, 10.0f, spdL.trackH + 8.0f, Color4(0.98f, 0.98f, 1.0f), true, spdBorder);
        }

        std::string pauseText = g_game.isPaused ? "RESUME" : "PAUSE";
        UIRenderer::drawRect(hudL.pauseX, 8, hudL.pauseW, 32, Color4(0.2f, 0.24f, 0.3f, 0.8f), true, Color4(0.4f, 0.5f, 0.6f));
        UIRenderer::drawString(pauseText, hudL.pauseX + 9.0f, 17, 10.2f, Color4(1, 1, 1));

        std::string audioText = g_game.audio.getIsMuted() ? "UNMUTE" : "SOUND";
        UIRenderer::drawRect(hudL.soundX, 8, hudL.soundW, 32, Color4(0.2f, 0.24f, 0.3f, 0.8f), true, Color4(0.4f, 0.5f, 0.6f));
        UIRenderer::drawString(audioText, hudL.soundX + 8.0f, 17, 10.2f, Color4(1, 1, 1));

        UIRenderer::drawRect(hudL.menuX, 8, hudL.menuW, 32, Color4(0.35f, 0.15f, 0.15f, 0.8f), true, Color4(0.7f, 0.3f, 0.3f));
        UIRenderer::drawString("MENU", hudL.menuX + 16.0f, 17, 10.5f, Color4(1, 1, 1));

        // --- BATTLE PROGRESS BAR OR GRAND ACT BOSS HEALTH BAR ---
        if (g_game.isActBossStage() && g_game.bossUnitPtr && !g_game.bossUnitPtr->isDead) {
            int bVar = g_game.bossUnitPtr->bossVariant; // 0=Malakor, 1=Vaelgor, 2=Empress Xuan Yu, 3=Lord Vladrik, 4=Supreme Vampire Emperor
            bool isLichBoss = (bVar == 1);
            bool isEmpressBoss = (bVar == 2);
            bool isVampireBoss = (bVar >= 3);
            float bossBarW = std::clamp((float)g_windowWidth * 0.48f, 440.0f, 640.0f);
            float bossBarX = ((float)g_windowWidth - bossBarW) * 0.5f;
            float bossBarY = 52.0f;
            float bossBarH = 26.0f;

            // Ornate Gothic Boss Bar Frame
            Color4 frameBorder = isVampireBoss ? Color4(0.95f, 0.18f, 0.32f, 0.96f)
                : (isEmpressBoss ? Color4(1.0f, 0.78f, 0.22f, 0.96f)
                : (isLichBoss ? Color4(0.35f, 0.85f, 1.0f, 0.95f) : Color4(0.96f, 0.77f, 0.24f, 0.95f)));
            UIRenderer::drawRect(bossBarX - 4, bossBarY - 18, bossBarW + 8, bossBarH + 26, Color4(0.06f, 0.05f, 0.08f, 0.96f), true, frameBorder);

            // Boss Title & Subtitle
            std::string bossBannerTitle = (bVar == 4)
                ? "[STAGE 12-20 SUPREME BOSS] EMPEROR VLADRIK OMEGA (150X 5-20 HP)"
                : (isVampireBoss
                    ? ("[ACT " + std::to_string(GetStageAct(g_game.currentStage)) + " BOSS] " + g_game.bossUnitPtr->name)
                    : (isEmpressBoss
                        ? "[ACT IV BOSS] DAOIST EMPRESS XUAN YU - CELESTIAL SOVEREIGN"
                        : (isLichBoss
                            ? "[ACT II BOSS] PRIMORDIAL LICH LORD VAELGOR - FROST SOVEREIGN"
                            : "[ACT I BOSS] OVERLORD MALAKOR - ABYSSAL ARCH-LICH")));
            Color4 titleCol = isVampireBoss ? Color4(1.0f, 0.32f, 0.42f)
                : (isEmpressBoss ? Color4(1.0f, 0.84f, 0.32f)
                : (isLichBoss ? Color4(0.42f, 0.90f, 1.0f) : Color4(1.0f, 0.35f, 0.35f)));
            UIRenderer::drawString(bossBannerTitle, bossBarX + 8.0f, bossBarY - 14.0f, 11.0f, titleCol);

            // 5 Phase Gem Indicators on Top Right
            for (int p = 1; p <= 5; ++p) {
                float gemX = bossBarX + bossBarW - 130.0f + (float)(p - 1) * 25.0f;
                bool isCleared = (p < g_game.bossPhase);
                bool isCurrent = (p == g_game.bossPhase);
                Color4 curGem = isVampireBoss ? Color4(0.95f, 0.12f, 0.25f, 1.0f)
                    : (isEmpressBoss ? Color4(1.0f, 0.65f, 0.15f, 1.0f)
                    : (isLichBoss ? Color4(0.25f, 0.85f, 1.0f, 1.0f) : Color4(1.0f, 0.25f, 0.25f, 1.0f)));
                Color4 futGem = isLichBoss ? Color4(0.45f, 0.65f, 0.85f, 0.9f) : Color4(0.96f, 0.77f, 0.24f, 0.9f);
                Color4 gemCol = isCurrent ? curGem : (isCleared ? Color4(0.4f, 0.4f, 0.45f, 0.6f) : futGem);
                UIRenderer::drawRect(gemX, bossBarY - 14.0f, 20.0f, 12.0f, gemCol, true, Color4(0.1f, 0.1f, 0.1f));
                UIRenderer::drawString("P" + std::to_string(p), gemX + 4.0f, bossBarY - 13.0f, 9.0f, Color4(1, 1, 1));
            }

            // Boss HP Ratio
            float bossHpRatio = (g_game.bossUnitPtr->maxHp > 0) ? (g_game.bossUnitPtr->currentHp / g_game.bossUnitPtr->maxHp) : 0.0f;
            Color4 bossFillCol = isVampireBoss
                ? ((g_game.bossPhase >= 5) ? Color4(0.95f, 0.12f, 0.28f) :
                   (g_game.bossPhase >= 3) ? Color4(0.75f, 0.12f, 0.22f) : Color4(0.55f, 0.10f, 0.18f))
                : (isEmpressBoss
                    ? ((g_game.bossPhase >= 5) ? Color4(1.0f, 0.22f, 0.35f) :
                       (g_game.bossPhase >= 3) ? Color4(0.98f, 0.58f, 0.18f) : Color4(0.95f, 0.78f, 0.22f))
                    : (isLichBoss
                        ? ((g_game.bossPhase >= 5) ? Color4(0.45f, 0.95f, 1.0f) :
                           (g_game.bossPhase >= 4) ? Color4(0.25f, 0.72f, 0.98f) :
                           (g_game.bossPhase >= 3) ? Color4(0.22f, 0.52f, 0.95f) : Color4(0.18f, 0.36f, 0.82f))
                        : ((g_game.bossPhase >= 5) ? Color4(0.95f, 0.15f, 0.2f) :
                           (g_game.bossPhase >= 4) ? Color4(0.98f, 0.45f, 0.15f) :
                           (g_game.bossPhase >= 3) ? Color4(0.85f, 0.25f, 0.85f) :
                           (g_game.bossPhase >= 2) ? Color4(0.6f, 0.25f, 0.95f) : Color4(0.25f, 0.6f, 0.95f))));

            UIRenderer::drawMeter(bossBarX, bossBarY, bossBarW, bossBarH, bossHpRatio, bossFillCol);

            // 5 Phase Segment Divider Ticks across the bar (every 20%)
            for (int d = 1; d < 5; ++d) {
                float divX = bossBarX + bossBarW * (float)d * 0.2f;
                UIRenderer::drawRect(divX - 1.0f, bossBarY, 2.0f, bossBarH, Color4(0.05f, 0.05f, 0.05f, 0.9f));
            }

            // Text inside bar: HP Numbers and Current Phase / Invulnerability / Regen
            std::string bossHpText;
            if (g_game.isBossInPhaseTransition) {
                std::string blastLabel = isVampireBoss ? "BLOOD ECLIPSE CHARGING ("
                    : (isEmpressBoss ? "TAIJI SUPERNOVA CHARGING ("
                    : (isLichBoss ? "GLACIAL NOVA CHARGING (" : "VOID NOVA CHARGING ("));
                bossHpText = "[IMMUNE: " + blastLabel + std::to_string((int)std::ceil(g_game.bossTransitionTimer)) + "s) - EVADE 60U RING!]";
            } else {
                bossHpText = "PHASE " + std::to_string(g_game.bossPhase) + "/5  |  "
                    + formatCurrency((int)g_game.bossUnitPtr->currentHp) + " / " + formatCurrency((int)g_game.bossUnitPtr->maxHp)
                    + " HP (" + std::to_string((int)(bossHpRatio * 100.0f)) + "%)";
                if (g_game.bossPhase >= 4) {
                    bossHpText += " [REGEN 1%/25s]";
                }
            }
            float bTxtW = (float)bossHpText.length() * 6.5f;
            float bTxtX = bossBarX + (bossBarW - bTxtW) * 0.5f;
            Color4 txtCol = g_game.isBossInPhaseTransition ? Color4(1.0f, 0.3f, 0.3f) : Color4(1.0f, 1.0f, 1.0f);
            UIRenderer::drawString(bossHpText, std::max(bossBarX + 8.0f, bTxtX), bossBarY + 7.0f, 11.5f, txtCol);
        } else if (g_game.isEndlessMode) {
            // --- ENDLESS SURVIVAL DAY & 20S DAWN SETUP BREAK BAR ---
            float progBarW = std::clamp((float)g_windowWidth * 0.36f, 340.0f, 480.0f);
            float progBarX = ((float)g_windowWidth - progBarW) * 0.5f;
            float progBarY = 52.0f;
            float progBarH = 24.0f;

            Color4 borderCol = g_game.isEndlessDayBreak ? Color4(0.35f, 0.95f, 0.55f, 0.95f) : Color4(0.95f, 0.35f, 0.28f, 0.95f);
            UIRenderer::drawRect(progBarX - 2.0f, progBarY - 2.0f, progBarW + 4.0f, progBarH + 4.0f, Color4(0.06f, 0.08f, 0.12f, 0.96f), true, borderCol);

            float stageProg = g_game.getStageProgress();
            Color4 fillCol = g_game.isEndlessDayBreak ? Color4(0.18f, 0.78f, 0.45f, 0.92f) : Color4(0.75f, 0.20f, 0.22f, 0.90f);
            UIRenderer::drawMeter(progBarX, progBarY, progBarW, progBarH, stageProg, fillCol);

            std::string statusText = g_game.getStageStatusText();
            float txtW = (float)statusText.length() * 6.2f;
            float txtX = progBarX + (progBarW - txtW) * 0.5f;
            Color4 txtCol = g_game.isEndlessDayBreak ? Color4(0.85f, 1.0f, 0.88f) : Color4(1.0f, 0.95f, 0.92f);
            UIRenderer::drawString(statusText, std::max(progBarX + 8.0f, txtX), progBarY + 6.0f, 10.5f, txtCol);

            // Show active Endless Mini-Boss Bar if spawned
            const Unit* activeMini = nullptr;
            for (const auto& z : g_game.zombies) {
                if (z->isDead) continue;
                if (z->type == UnitType::ZombieQueen ||
                    z->type == UnitType::MiniBossGraveTitan ||
                    z->type == UnitType::MiniBossAbyssalButcher ||
                    z->type == UnitType::MiniBossDreadRevenant ||
                    z->type == UnitType::MiniBossBlightBehemoth ||
                    z->type == UnitType::MiniBossNetherColossus) {
                    activeMini = z.get();
                    break;
                }
            }
            if (activeMini) {
                float mbW = 360.0f;
                float mbX = ((float)g_windowWidth - mbW) * 0.5f;
                float mbY = 82.0f;
                const char* mbName = "CALAMITY MINI-BOSS";
                if (activeMini->type == UnitType::MiniBossGraveTitan) mbName = "[MINI-BOSS] GRAVE TITAN";
                else if (activeMini->type == UnitType::MiniBossAbyssalButcher) mbName = "[MINI-BOSS] ABYSSAL BUTCHER";
                else if (activeMini->type == UnitType::MiniBossDreadRevenant) mbName = "[MINI-BOSS] DREAD REVENANT";
                else if (activeMini->type == UnitType::MiniBossBlightBehemoth) mbName = "[MINI-BOSS] BLIGHT BEHEMOTH";
                else if (activeMini->type == UnitType::MiniBossNetherColossus) mbName = "[MINI-BOSS] NETHER COLOSSUS";
                UIRenderer::drawRect(mbX - 3, mbY - 2, mbW + 6, 22.0f, Color4(0.08f, 0.05f, 0.09f, 0.94f), true, Color4(0.95f, 0.35f, 0.25f));
                float mbPct = (activeMini->maxHp > 0) ? (activeMini->currentHp / activeMini->maxHp) : 0.0f;
                UIRenderer::drawMeter(mbX, mbY, mbW, 18.0f, mbPct, Color4(0.85f, 0.22f, 0.28f));
                std::string mbLbl = std::string(mbName) + " (" + formatCurrency((int)activeMini->currentHp) + " HP)";
                UIRenderer::drawString(mbLbl, mbX + 8.0f, mbY + 4.0f, 9.5f, Color4(1.0f, 1.0f, 1.0f));
            }
        } else {
            // --- Campaign WAVE PROGRESS METER ---
            float progBarW = std::clamp((float)g_windowWidth * 0.28f, 280.0f, 380.0f);
            float progBarX = ((float)g_windowWidth - progBarW) * 0.5f;
            float progBarY = 52.0f;
            float progBarH = 22.0f;

            // 1. Castle Bastion Icon (Left safe zone: Aldric's Wall)
            UIRenderer::drawRect(progBarX - 34.0f, progBarY - 2.0f, 28.0f, 26.0f, Color4(0.12f, 0.22f, 0.35f, 0.95f), true, Color4(0.4f, 0.85f, 1.0f));
            UIRenderer::drawString("[CAS]", progBarX - 31.0f, progBarY + 5.0f, 8.5f, Color4(0.45f, 0.90f, 1.0f));

            // 2. Graveyard Marker Icon (Right spawn zone: Undead Crypt)
            UIRenderer::drawRect(progBarX + progBarW + 6.0f, progBarY - 2.0f, 28.0f, 26.0f, Color4(0.24f, 0.12f, 0.14f, 0.95f), true, Color4(0.95f, 0.3f, 0.3f));
            UIRenderer::drawString("[GRV]", progBarX + progBarW + 9.0f, progBarY + 5.0f, 8.5f, Color4(1.0f, 0.4f, 0.4f));

            // 3. Progress Bar Outer Frame & Background
            UIRenderer::drawRect(progBarX - 2.0f, progBarY - 2.0f, progBarW + 4.0f, progBarH + 4.0f, Color4(0.06f, 0.08f, 0.12f, 0.96f), true, Color4(0.96f, 0.77f, 0.24f, 0.88f));

            // 4. Tactical Right-to-Left Green Wave Fill (Waves push from graveyard towards castle)
            float stageProg = g_game.getStageProgress();
            float fillW = progBarW * stageProg;
            float fillX = progBarX + progBarW - fillW;
            Color4 fillCol = g_game.isWaveBreak ? Color4(0.2f, 0.9f, 0.45f, 0.92f) : Color4(0.18f, 0.65f, 0.30f, 0.90f);
            UIRenderer::drawMeter(fillX, progBarY, fillW, progBarH, 1.0f, fillCol);

            // 5. Flagpoles & Red Flags at Wave Milestones
            auto flagWaves = g_game.getFlagWaves();
            for (int fw : flagWaves) {
                float fwFrac = (float)fw / (float)std::max(1, g_game.totalWaves);
                float flagX = progBarX + progBarW * (1.0f - fwFrac);

                // Pole
                UIRenderer::drawRect(flagX - 1.0f, progBarY - 14.0f, 2.0f, progBarH + 14.0f, Color4(0.85f, 0.85f, 0.85f, 0.95f));

                // Red Flag: Crisp waving triangular war-banner on pole (Gold outline when reached)
                bool isFlagActive = (stageProg >= fwFrac - 0.04f);
                float flagW = isFlagActive ? (13.0f + 2.2f * std::sin(g_globalTime * 10.0f)) : 10.5f;
                float flagY = isFlagActive ? (progBarY - 15.0f) : (progBarY - 8.0f);
                float flagH = isFlagActive ? 11.0f : 8.0f;
                glColor4f(isFlagActive ? 0.96f : 0.68f, isFlagActive ? 0.14f : 0.16f, isFlagActive ? 0.14f : 0.18f, 0.96f);
                glBegin(GL_TRIANGLES);
                glVertex2f(flagX + 1.0f, flagY);
                glVertex2f(flagX + 1.0f + flagW, flagY + flagH * 0.45f);
                glVertex2f(flagX + 1.0f, flagY + flagH);
                glEnd();
                glColor4f(0.98f, 0.82f, 0.25f, isFlagActive ? 0.95f : 0.55f);
                glLineWidth(1.5f);
                glBegin(GL_LINE_STRIP);
                glVertex2f(flagX + 1.0f, flagY);
                glVertex2f(flagX + 1.0f + flagW, flagY + flagH * 0.45f);
                glVertex2f(flagX + 1.0f, flagY + flagH);
                glEnd();
            }

            // 6. Crisp Stylized Tactical Zombie Head Icon (Advances smoothly right-to-left)
            auto drawCircle2D = [](float cx, float cy, float rx, float ry, int segs, const Color4& col) {
                glColor4f(col.r, col.g, col.b, col.a);
                glBegin(GL_TRIANGLE_FAN);
                glVertex2f(cx, cy);
                for (int s = 0; s <= segs; s++) {
                    float a = (float)s / (float)segs * 6.283185f;
                    glVertex2f(cx + std::cos(a) * rx, cy + std::sin(a) * ry);
                }
                glEnd();
            };

            float tokenCx = progBarX + progBarW * (1.0f - stageProg);
            float tokenCy = progBarY + progBarH * 0.5f + std::sin(g_globalTime * 5.5f) * 1.1f;

            // Crimson tattered collar & neck stump
            drawCircle2D(tokenCx, tokenCy + 11.5f, 7.5f, 4.0f, 12, Color4(0.16f, 0.12f, 0.12f, 0.98f));
            drawCircle2D(tokenCx, tokenCy + 11.5f, 5.5f, 2.8f, 10, Color4(0.72f, 0.16f, 0.18f, 0.98f));

            // Dark silhouette border around cranium & jaw
            drawCircle2D(tokenCx, tokenCy + 2.5f, 10.5f, 9.0f, 16, Color4(0.06f, 0.08f, 0.07f, 0.98f));
            drawCircle2D(tokenCx, tokenCy - 2.5f, 11.8f, 10.8f, 18, Color4(0.06f, 0.08f, 0.07f, 0.98f));

            // Necrotic sage-olive skull & sunken cheek shading
            drawCircle2D(tokenCx, tokenCy + 2.5f, 9.0f, 7.6f, 16, Color4(0.32f, 0.52f, 0.34f, 1.0f));
            drawCircle2D(tokenCx, tokenCy - 2.5f, 10.3f, 9.3f, 18, Color4(0.42f, 0.66f, 0.42f, 1.0f));
            drawCircle2D(tokenCx - 2.2f, tokenCy - 6.0f, 5.5f, 3.6f, 12, Color4(0.54f, 0.78f, 0.50f, 0.65f)); // Cranium highlight

            // Messy ragged dark hair tufts on crown
            glColor4f(0.12f, 0.13f, 0.15f, 1.0f);
            glBegin(GL_TRIANGLES);
            glVertex2f(tokenCx - 7.5f, tokenCy - 10.0f); glVertex2f(tokenCx - 4.0f, tokenCy - 15.0f); glVertex2f(tokenCx - 1.5f, tokenCy - 10.5f);
            glVertex2f(tokenCx - 2.0f, tokenCy - 11.0f); glVertex2f(tokenCx + 1.5f, tokenCy - 16.0f); glVertex2f(tokenCx + 4.0f, tokenCy - 10.5f);
            glVertex2f(tokenCx + 3.0f, tokenCy - 10.0f); glVertex2f(tokenCx + 7.5f, tokenCy - 13.8f); glVertex2f(tokenCx + 7.5f, tokenCy - 8.5f);
            glEnd();

            // Sunken dark eye sockets + glowing crimson-gold undead eyes
            drawCircle2D(tokenCx - 4.2f, tokenCy - 1.5f, 3.3f, 3.0f, 12, Color4(0.09f, 0.08f, 0.09f, 1.0f));
            drawCircle2D(tokenCx + 3.8f, tokenCy - 1.8f, 3.7f, 3.4f, 12, Color4(0.09f, 0.08f, 0.09f, 1.0f));
            float eyePulse = 0.85f + 0.15f * std::sin(g_globalTime * 7.0f);
            drawCircle2D(tokenCx - 4.2f, tokenCy - 1.5f, 1.9f, 1.8f, 10, Color4(1.0f, 0.22f * eyePulse, 0.16f, 1.0f));
            drawCircle2D(tokenCx + 3.8f, tokenCy - 1.8f, 2.2f, 2.1f, 10, Color4(1.0f, 0.85f * eyePulse, 0.20f, 1.0f));
            drawCircle2D(tokenCx - 4.7f, tokenCy - 2.1f, 0.65f, 0.65f, 6, Color4(1.0f, 1.0f, 1.0f, 0.95f));
            drawCircle2D(tokenCx + 3.2f, tokenCy - 2.5f, 0.75f, 0.75f, 6, Color4(1.0f, 1.0f, 1.0f, 0.95f));

            // Furrowed angry brow lines
            glColor4f(0.14f, 0.24f, 0.14f, 0.95f);
            glLineWidth(1.6f);
            glBegin(GL_LINES);
            glVertex2f(tokenCx - 7.5f, tokenCy - 5.2f); glVertex2f(tokenCx - 1.5f, tokenCy - 3.6f);
            glVertex2f(tokenCx + 7.5f, tokenCy - 5.4f); glVertex2f(tokenCx + 1.2f, tokenCy - 3.6f);
            glEnd();

            // Grinning dark mouth cavity with staggered bone teeth
            drawCircle2D(tokenCx, tokenCy + 5.6f, 6.2f, 2.8f, 12, Color4(0.10f, 0.06f, 0.07f, 1.0f));
            UIRenderer::drawRect(tokenCx - 4.6f, tokenCy + 3.5f, 2.1f, 2.5f, Color4(0.92f, 0.90f, 0.78f, 1.0f));
            UIRenderer::drawRect(tokenCx - 1.6f, tokenCy + 3.4f, 2.3f, 2.8f, Color4(0.95f, 0.92f, 0.80f, 1.0f));
            UIRenderer::drawRect(tokenCx + 1.6f, tokenCy + 3.6f, 2.2f, 2.4f, Color4(0.90f, 0.88f, 0.74f, 1.0f));
            UIRenderer::drawRect(tokenCx - 3.0f, tokenCy + 6.2f, 2.0f, 2.0f, Color4(0.86f, 0.84f, 0.70f, 1.0f));
            UIRenderer::drawRect(tokenCx + 0.5f, tokenCy + 6.0f, 2.1f, 2.1f, Color4(0.88f, 0.86f, 0.72f, 1.0f));

            // 7. Number-free Tactical Stage Status Text (Only shown cleanly during Prep or Huge Wave Warning)
            if (g_game.isStagePrepPhase || g_game.isPreFlagWarning) {
                std::string statusText = g_game.isStagePrepPhase ? "PREPARE DEFENSES!" : "A HUGE WAVE IS APPROACHING!";
                float txtW = (float)statusText.length() * 6.5f;
                float txtX = progBarX + (progBarW - txtW) * 0.5f;
                Color4 txtCol = g_game.isStagePrepPhase ? Color4(0.35f, 0.92f, 1.0f) : Color4(1.0f, 0.25f, 0.22f);
                UIRenderer::drawString(statusText, std::max(progBarX + 6.0f, txtX), progBarY + 5.0f, 10.0f, txtCol);
            }

            // Compact Active Mini-Boss / Empress Banner below Wave Meter
            const Unit* activeMini = nullptr;
            for (const auto& z : g_game.zombies) {
                if (z->isDead) continue;
                if (z->type == UnitType::ZombieQueen ||
                    z->type == UnitType::MiniBossGraveTitan ||
                    z->type == UnitType::MiniBossAbyssalButcher ||
                    z->type == UnitType::MiniBossDreadRevenant ||
                    z->type == UnitType::MiniBossBlightBehemoth ||
                    z->type == UnitType::MiniBossNetherColossus) {
                    activeMini = z.get();
                    break;
                }
            }
            if (activeMini) {
                float mbW = 360.0f;
                float mbX = ((float)g_windowWidth - mbW) * 0.5f;
                float mbY = 82.0f;
                const char* mbName = "CALAMITY MINI-BOSS";
                if (activeMini->type == UnitType::ZombieQueen) mbName = "EMPRESS XUAN YU - CRIMSON MATRIARCH";
                else if (activeMini->type == UnitType::MiniBossGraveTitan) mbName = "[MINI-BOSS] GRAVE TITAN";
                else if (activeMini->type == UnitType::MiniBossAbyssalButcher) mbName = "[MINI-BOSS] ABYSSAL BUTCHER";
                else if (activeMini->type == UnitType::MiniBossDreadRevenant) mbName = "[MINI-BOSS] DREAD REVENANT";
                else if (activeMini->type == UnitType::MiniBossBlightBehemoth) mbName = "[MINI-BOSS] BLIGHT BEHEMOTH";
                else if (activeMini->type == UnitType::MiniBossNetherColossus) mbName = "[MINI-BOSS] NETHER COLOSSUS";

                Color4 mbBorder = activeMini->isBossWindup ? Color4(1.0f, 0.45f, 0.15f) : Color4(0.85f, 0.28f, 0.45f);
                UIRenderer::drawRect(mbX - 3, mbY - 2, mbW + 6, 22.0f, Color4(0.08f, 0.05f, 0.09f, 0.94f), true, mbBorder);
                float mbPct = (activeMini->maxHp > 0) ? (activeMini->currentHp / activeMini->maxHp) : 0.0f;
                UIRenderer::drawMeter(mbX, mbY, mbW, 18.0f, mbPct, activeMini->isBossWindup ? Color4(0.98f, 0.45f, 0.12f) : Color4(0.82f, 0.18f, 0.35f));
                std::string mbLbl = std::string(mbName) + (activeMini->isBossWindup ? " [CASTING!]" : (" (" + formatCurrency((int)activeMini->currentHp) + " HP)"));
                UIRenderer::drawString(mbLbl, mbX + 8.0f, mbY + 4.0f, 9.5f, Color4(1.0f, 1.0f, 1.0f));
            }
        }

        // Tactical 3-Beat Pre-Match Banner ("READY..." -> "SET..." -> "DEFEND!")
        if (g_game.isStageIntro && g_game.stageIntroTimer >= 2.75f) {
            const char* beatLabel = "READY...";
            Color4 beatCol = Color4(0.96f, 0.85f, 0.25f);
            float subT = g_game.stageIntroTimer - 2.75f;
            if (g_game.stageIntroTimer >= 3.95f) {
                beatLabel = "DEFEND!";
                beatCol = Color4(1.0f, 0.28f, 0.22f);
                subT = g_game.stageIntroTimer - 3.95f;
            } else if (g_game.stageIntroTimer >= 3.35f) {
                beatLabel = "SET...";
                beatCol = Color4(0.35f, 0.95f, 1.0f);
                subT = g_game.stageIntroTimer - 3.35f;
            }
            float pop = 1.0f + 0.14f * std::exp(-subT * 7.0f);
            float bw = 340.0f * pop;
            float bh = 74.0f * pop;
            float bx = ((float)g_windowWidth - bw) * 0.5f;
            float by = (float)g_windowHeight * 0.36f - bh * 0.5f;
            UIRenderer::drawRect(bx, by, bw, bh, Color4(0.06f, 0.08f, 0.13f, 0.92f), true, beatCol);
            UIRenderer::drawStringCentered(beatLabel, (float)g_windowWidth * 0.5f, by + bh * 0.30f, 32.0f * pop, beatCol);
        }

        // --- BOTTOM DECK DOCK (HIDDEN IN OPEN-WORLD MODE) ---
        DeckGridLayout deckL = ComputeDeckGridLayout(g_windowWidth, g_windowHeight);
        int selCount = 0;
        if (!g_game.isOpenWorldMode) {
        // Selected Ultimate Champion Detailed Ritual & Combat Banner above Dock
        if (g_game.selectedCardIndex >= 0 && g_game.selectedCardIndex < (int)g_game.deck.size()) {
            if (const UltimateTroopSpec* usp = GetUltimateTroopSpec(g_game.deck[g_game.selectedCardIndex].type)) {
                int uQty = g_upgrades.getUnitDeployCount(usp->type);
                int reqSac = usp->sacrificeCount * uQty;
                int effGold = g_upgrades.getEffectiveCost(usp->type, usp->goldCost);
                int sacNow = g_game.countSacrificeableForUltimate(usp->type);
                bool sacOk = (sacNow >= reqSac);
                UIRenderer::drawRect(14.0f, deckL.catBarY - 30.0f, (float)g_windowWidth - 28.0f, 24.0f,
                                     Color4(0.14f, 0.09f, 0.04f, 0.95f), true, Color4(0.98f, 0.80f, 0.24f));
                std::string banner = std::string(usp->fullTitle) + " (x" + std::to_string(uQty) + "): " + formatCurrency(effGold) + "G + SAC "
                    + std::to_string(reqSac) + "x " + usp->sacBaseName + " (" + std::to_string(sacNow) + "/" + std::to_string(reqSac)
                    + ")  |  " + usp->statScaleNote + "  |  AOE + ALLY HEAL (10-15S)";
                UIRenderer::drawString(banner, 24.0f, deckL.catBarY - 24.0f, 9.2f,
                                       sacOk ? Color4(1.0f, 0.92f, 0.35f) : Color4(1.0f, 0.45f, 0.35f));
            }
        }

        // Bottom dock dark backdrop & top border
        UIRenderer::drawRect(0, deckL.catBarY - 2.0f, (float)g_windowWidth, deckL.deckBarH + deckL.catBarH + 2.0f, Color4(0.06f, 0.08f, 0.12f, 0.96f), true, Color4(0.24f, 0.30f, 0.42f, 0.5f));

        // 1. Category Filter Tabs (8 Tabs: ALL, MELEE, RANGED, SUPPORT, SIEGE, HEROES, ULTIMATE, SHOP)
        const char* catTabLabels[8] = { "ALL", "MELEE", "RANGED", "SUPPORT", "SIEGE", "HEROES", "ULTIMATE", "SHOP" };
        const Color4 catColors[8] = {
            Color4(0.96f, 0.77f, 0.24f),
            Color4(0.95f, 0.35f, 0.30f),
            Color4(0.35f, 0.85f, 1.0f),
            Color4(0.30f, 0.95f, 0.50f),
            Color4(1.0f, 0.60f, 0.20f),
            Color4(0.40f, 0.95f, 1.0f),
            Color4(1.00f, 0.82f, 0.22f),
            Color4(0.98f, 0.58f, 0.92f)
        };

        float totalCatW = 8 * 68.0f + 7 * 4.0f;
        float catStartX = ((float)g_windowWidth - totalCatW) * 0.5f;

        for (int c = 0; c < 8; c++) {
            float tx = catStartX + (float)c * 72.0f;
            bool isTabSel = (g_deckCategory == (CardCategory)c);
            Color4 bg = isTabSel ? Color4(catColors[c].r * 0.35f, catColors[c].g * 0.35f, catColors[c].b * 0.35f, 0.95f) : Color4(0.10f, 0.13f, 0.18f, 0.90f);
            Color4 border = isTabSel ? catColors[c] : Color4(0.30f, 0.35f, 0.45f, 0.6f);
            UIRenderer::drawRect(tx, deckL.catBarY, 68.0f, deckL.catBarH, bg, true, border);
            Color4 txtCol = isTabSel ? Color4(1, 1, 1) : Color4(0.75f, 0.80f, 0.88f);
            UIRenderer::drawStringCentered(catTabLabels[c], tx + 34.0f, deckL.catBarY + 6.0f, 9.0f, isTabSel ? catColors[c] : txtCol);
        }

        // Live Battle Squad Quantity Adjuster: [-] xN [+] (updates Gold cost immediately)
        int adjIdx = ResolveSquadAdjustCardIdx();
        if (adjIdx >= 0 && (catStartX + totalCatW + 258.0f) <= (float)g_windowWidth - 8.0f) {
            const auto& ac = g_game.deck[adjIdx];
            int qty = g_upgrades.getUnitDeployCount(ac.type);
            int totalCost = g_upgrades.getEffectiveCost(ac.type, ac.cost);
            float sqX = catStartX + totalCatW + 14.0f;
            float sqY = deckL.catBarY;
            UIRenderer::drawRect(sqX, sqY, 244.0f, deckL.catBarH, Color4(0.08f, 0.12f, 0.19f, 0.96f), true, Color4(0.96f, 0.77f, 0.24f, 0.75f));
            UIRenderer::drawString(ac.shortName, sqX + 8.0f, sqY + 6.0f, 9.2f, Color4(0.92f, 0.96f, 1.0f));

            float minusX = sqX + 94.0f;
            float plusX  = sqX + 150.0f;
            UIRenderer::drawRect(minusX, sqY + 2.0f, 24.0f, deckL.catBarH - 4.0f, (qty > 1) ? Color4(0.30f, 0.14f, 0.16f, 0.95f) : Color4(0.12f, 0.14f, 0.18f, 0.6f), true, Color4(0.95f, 0.4f, 0.4f, 0.85f));
            UIRenderer::drawString("-", minusX + 9.0f, sqY + 3.0f, 12.0f, Color4(1, 1, 1));
            UIRenderer::drawString("x" + std::to_string(qty), sqX + (qty >= 10 ? 120.0f : 123.0f), sqY + 5.0f, 10.5f, Color4(0.35f, 1.0f, 0.55f));
            UIRenderer::drawRect(plusX, sqY + 2.0f, 24.0f, deckL.catBarH - 4.0f, (qty < 15) ? Color4(0.14f, 0.30f, 0.18f, 0.95f) : Color4(0.12f, 0.14f, 0.18f, 0.6f), true, Color4(0.35f, 0.95f, 0.5f, 0.85f));
            UIRenderer::drawString("+", plusX + 7.0f, sqY + 3.0f, 12.0f, Color4(1, 1, 1));
            UIRenderer::drawString(std::to_string(totalCost) + "G", sqX + 182.0f, sqY + 6.0f, 10.0f, Color4(1.0f, 0.86f, 0.25f));
        }

        // 2. Stage-Grouped Deck Row (Tall Vertical Portrait Cards, Loadout Filtered)
        const auto& deckRows = BuildDeckDisplayRows(deckL.cols);
        int totalRows = std::max(1, (int)deckRows.size());
        int maxScrollRow = std::max(0, totalRows - 1);
        g_deckScrollRow = std::clamp(g_deckScrollRow, 0, maxScrollRow);

        // 3. Vertical Mouse-Wheel + Arrow Scroll Controls on Right Side of Deck
        bool canUp = (g_deckScrollRow > 0);
        bool canDn = (g_deckScrollRow < maxScrollRow);
        UIRenderer::drawRect(deckL.ctrlX, deckL.deckBarY + 12.0f, deckL.scrollCtrlW, 66.0f,
                             canUp ? Color4(0.14f, 0.18f, 0.25f, 0.95f) : Color4(0.08f, 0.10f, 0.14f, 0.65f),
                             true, canUp ? Color4(0.96f, 0.77f, 0.24f, 0.85f) : Color4(0.25f, 0.28f, 0.35f, 0.4f));
        UIRenderer::drawStringCentered("^ PREV", deckL.ctrlX + deckL.scrollCtrlW * 0.5f, deckL.deckBarY + 38.0f, 10.5f,
                                       canUp ? Color4(0.96f, 0.77f, 0.24f) : Color4(0.4f, 0.45f, 0.5f));

        std::string rowLbl = "P " + std::to_string(g_deckScrollRow + 1) + "/" + std::to_string(totalRows);
        std::string secTag = deckRows.empty() ? "EMPTY" : deckRows[std::clamp(g_deckScrollRow, 0, (int)deckRows.size() - 1)].shortSectionTag;
        Color4 secTagCol = deckRows.empty() ? Color4(0.6f, 0.7f, 0.8f) : deckRows[std::clamp(g_deckScrollRow, 0, (int)deckRows.size() - 1)].sectionCol;
        UIRenderer::drawStringCentered(secTag, deckL.ctrlX + deckL.scrollCtrlW * 0.5f, deckL.deckBarY + 90.0f, 9.6f, secTagCol);
        UIRenderer::drawStringCentered(rowLbl, deckL.ctrlX + deckL.scrollCtrlW * 0.5f, deckL.deckBarY + 108.0f, 9.2f, Color4(0.85f, 0.90f, 0.96f));
        UIRenderer::drawStringCentered("WHEEL", deckL.ctrlX + deckL.scrollCtrlW * 0.5f, deckL.deckBarY + 125.0f, 8.2f, Color4(0.55f, 0.78f, 0.95f));

        UIRenderer::drawRect(deckL.ctrlX, deckL.deckBarY + 146.0f, deckL.scrollCtrlW, 66.0f,
                             canDn ? Color4(0.14f, 0.18f, 0.25f, 0.95f) : Color4(0.08f, 0.10f, 0.14f, 0.65f),
                             true, canDn ? Color4(0.96f, 0.77f, 0.24f, 0.85f) : Color4(0.25f, 0.28f, 0.35f, 0.4f));
        UIRenderer::drawStringCentered("v NEXT", deckL.ctrlX + deckL.scrollCtrlW * 0.5f, deckL.deckBarY + 172.0f, 10.5f,
                                       canDn ? Color4(0.96f, 0.77f, 0.24f) : Color4(0.4f, 0.45f, 0.5f));

        // 4. Render 1 Tall Row of Large Vertical-Rectangle Portrait Unit & General Cards
        for (int r = 0; r < 1; r++) {
            int dataRow = g_deckScrollRow + r;
            if (dataRow >= (int)deckRows.size()) break;
            const auto& dRow = deckRows[dataRow];
            float rowBaseY = deckL.deckBarY + 4.0f;
            float hdrY = rowBaseY;
            float cardY = rowBaseY + 20.0f;

            // Stage/Act Group Section Header Bar spanning cleanly across the row
            UIRenderer::drawRect(deckL.startX, hdrY, deckL.gridW, 16.0f,
                                 Color4(dRow.sectionCol.r * 0.14f, dRow.sectionCol.g * 0.14f, dRow.sectionCol.b * 0.14f, 0.92f),
                                 true, Color4(dRow.sectionCol.r, dRow.sectionCol.g, dRow.sectionCol.b, 0.55f));
            UIRenderer::drawString(dRow.sectionTitle, deckL.startX + 8.0f, hdrY + 2.5f, 8.6f, dRow.sectionCol);

            for (size_t col = 0; col < dRow.cardIndices.size(); col++) {
                int cardIdx = dRow.cardIndices[col];
                auto& card = g_game.deck[cardIdx];
                DeckCardStageMeta cMeta = GetDeckCardStageMeta(card);

                float cardX = deckL.startX + (float)col * (deckL.cardW + deckL.colGap);
                int dQty = g_upgrades.getUnitDeployCount(card.type);
                bool owned = IsCardUsableNow(card);
                int effCost = g_upgrades.getEffectiveCost(card.type, card.cost);
                bool costReduced = (effCost < card.cost * dQty);
                const UltimateTroopSpec* uCardSpec = GetUltimateTroopSpec(card.type);
                int sacNow = uCardSpec ? g_game.countSacrificeableForUltimate(card.type) : 0;
                int sacReq = uCardSpec ? (uCardSpec->sacrificeCount * dQty) : 0;
                bool sacReady = (!uCardSpec || sacNow >= sacReq);
                bool affordable = (g_game.gold >= effCost && sacReady);
                bool isSel = (cardIdx == g_game.selectedCardIndex);

                Color4 bg = isSel
                    ? Color4(0.22f, 0.34f, 0.20f, 0.98f)
                    : (owned ? (affordable ? Color4(0.14f, 0.17f, 0.23f, 0.96f) : Color4(0.09f, 0.10f, 0.14f, 0.94f))
                             : Color4(0.07f, 0.08f, 0.11f, 0.92f));
                Color4 border = isSel ? Color4(0.40f, 1.0f, 0.48f, 1.0f)
                                      : (!owned ? Color4(0.85f, 0.25f, 0.25f, 0.78f)
                                                : (affordable ? Color4(0.96f, 0.80f, 0.28f, 0.92f) : Color4(0.32f, 0.36f, 0.44f, 0.65f)));

                // Tall Vertical-Rectangle Card Frame (118 x 188)
                UIRenderer::drawRect(cardX, cardY, deckL.cardW, deckL.cardH, bg, true, border);
                UIRenderer::drawRect(cardX + 2.0f, cardY + 2.0f, deckL.cardW - 4.0f, deckL.cardH - 4.0f,
                                     Color4(0, 0, 0, 0), true,
                                     isSel ? Color4(0.68f, 1.0f, 0.72f, 0.9f) : Color4(border.r, border.g, border.b, 0.30f));

                Color4 catStripCol = IsGeneralUnitType(card.type) ? GetGeneralElementInfo(card.type).color
                                     : ((card.category == CardCategory::Melee) ? Color4(0.95f, 0.35f, 0.30f) :
                                     ((card.category == CardCategory::Ranged) ? Color4(0.35f, 0.85f, 1.0f) :
                                     ((card.category == CardCategory::Support) ? Color4(0.30f, 0.95f, 0.50f) :
                                     Color4(1.0f, 0.60f, 0.20f))));
                UIRenderer::drawRect(cardX + 3.0f, cardY + 3.0f, deckL.cardW - 6.0f, 5.0f, catStripCol);

                // Header Badge Row: Element/Stage tag (top-left) + Tier Rank Pill (top-right)
                std::string topTag = IsGeneralUnitType(card.type) ? std::string(GetGeneralElementInfo(card.type).shortTag) : cMeta.shortBadge;
                UIRenderer::drawString(topTag, cardX + 7.0f, cardY + 10.5f, 7.6f, IsGeneralUnitType(card.type) ? catStripCol : cMeta.sectionCol);
                {
                    TierRank dTier = GetUnitTierRank(card.type);
                    const char* dLbl = GetTierRankLabel(dTier);
                    Color4 dFg = GetTierRankColor(dTier);
                    Color4 dBg = GetTierRankBgColor(dTier);
                    float tpW = (std::strlen(dLbl) >= 3) ? 28.0f : ((std::strlen(dLbl) == 2) ? 22.0f : 17.0f);
                    float tpX = cardX + deckL.cardW - tpW - 6.0f;
                    float tpY = cardY + 10.0f;
                    UIRenderer::drawRect(tpX, tpY, tpW, 13.0f, dBg, true, dFg);
                    UIRenderer::drawStringCentered(dLbl, tpX + tpW * 0.5f, tpY + 2.0f, 7.6f, dFg);
                }

                // Large Centered Vertical-Card Portrait Avatar (92 x 92)
                float avS = 92.0f;
                float avX = cardX + (deckL.cardW - avS) * 0.5f;
                float avY = cardY + 25.0f;
                UIRenderer::drawRect(avX, avY, avS, avS, Color4(0.05f, 0.08f, 0.13f, 0.98f), true,
                                     Color4(catStripCol.r, catStripCol.g, catStripCol.b, 0.95f));
                auto avIt = g_cardAvatarTextures.find(static_cast<int>(card.type));
                if (avIt != g_cardAvatarTextures.end() && avIt->second != 0) {
                    glEnable(GL_TEXTURE_2D);
                    glBindTexture(GL_TEXTURE_2D, avIt->second);
                    glColor4f(1.0f, 1.0f, 1.0f, owned ? 1.0f : 0.45f);
                    glBegin(GL_QUADS);
                    glTexCoord2f(0.0f, 1.0f); glVertex2f(avX + 1.0f, avY + 1.0f);
                    glTexCoord2f(1.0f, 1.0f); glVertex2f(avX + avS - 1.0f, avY + 1.0f);
                    glTexCoord2f(1.0f, 0.0f); glVertex2f(avX + avS - 1.0f, avY + avS - 1.0f);
                    glTexCoord2f(0.0f, 0.0f); glVertex2f(avX + 1.0f, avY + avS - 1.0f);
                    glEnd();
                    glBindTexture(GL_TEXTURE_2D, 0);
                    glDisable(GL_TEXTURE_2D);
                } else {
                    DrawUnitCardVectorIcon(card.type, avX + avS * 0.5f, avY + avS * 0.5f, 34.0f, catStripCol, owned);
                }
                static const Color4 kPipCols[4] = {
                    Color4(1.0f, 0.62f, 0.15f), Color4(0.35f, 0.92f, 1.0f),
                    Color4(0.98f, 0.28f, 0.34f), Color4(0.86f, 0.34f, 1.0f)
                };
                if (!IsWuVillageUnit(card.type)) {
                    for (int b = 0; b < 4; b++) {
                        if (g_upgrades.hasUnitBuff(card.type, b)) {
                            UIRenderer::drawRect(avX + avS - 27.0f + (float)b * 6.5f, avY + avS - 8.0f, 5.0f, 6.0f, kPipCols[b]);
                        }
                    }
                }

                // Centered Unit Name (+ Squad Size) & Clear Gold Plaque below Portrait
                std::string cardTitle = card.shortName + (dQty > 1 ? (" x" + std::to_string(dQty)) : "");
                if (cardTitle.size() > 13) cardTitle = cardTitle.substr(0, 12);
                UIRenderer::drawStringCentered(cardTitle, cardX + deckL.cardW * 0.5f, cardY + 121.0f, 9.2f, owned ? Color4(0.98f, 0.98f, 1.0f) : Color4(0.60f, 0.62f, 0.68f));

                Color4 costCol = (!owned) ? Color4(0.6f, 0.6f, 0.6f)
                                          : (effCost >= 100000 ? Color4(1.0f, 0.28f, 0.28f)
                                                               : (costReduced ? Color4(0.42f, 0.98f, 1.0f)
                                                                              : (affordable ? Color4(1.0f, 0.90f, 0.26f) : Color4(0.94f, 0.38f, 0.36f))));
                UIRenderer::drawRect(cardX + 8.0f, cardY + 139.0f, deckL.cardW - 16.0f, 22.0f,
                                     Color4(0.06f, 0.07f, 0.11f, 0.94f), true, Color4(costCol.r, costCol.g, costCol.b, 0.72f));
                UIRenderer::drawStringCentered(std::to_string(effCost) + "G", cardX + deckL.cardW * 0.5f, cardY + 144.0f, 10.8f, costCol);

                // Cooldown / READY / LOCKED Footer strip
                if (!owned) {
                    std::string badge = (card.type == UnitType::ColossusCyclops && !g_game.isEndlessMode && g_game.currentStage < 81)
                        ? "[5-1+]" : g_upgrades.getSupportBadge(card.type);
                    UIRenderer::drawRect(cardX + 2.0f, cardY + deckL.cardH - 21.0f, deckL.cardW - 4.0f, 19.0f, Color4(0.35f, 0.08f, 0.10f, 0.95f));
                    UIRenderer::drawStringCentered(badge, cardX + deckL.cardW * 0.5f, cardY + deckL.cardH - 17.5f, 8.8f, Color4(1.0f, 0.45f, 0.45f));
                } else if (card.currentCd > 0) {
                    float refCd = (card.isBatchCooldown && card.batchCdTotal > 0.1f) ? card.batchCdTotal : std::max(0.1f, card.cooldown);
                    float cdPct = std::clamp(card.currentCd / refCd, 0.0f, 1.0f);
                    UIRenderer::drawRect(cardX, cardY + deckL.cardH * (1.0f - cdPct), deckL.cardW, deckL.cardH * cdPct,
                                         card.isBatchCooldown ? Color4(0.06f, 0.12f, 0.22f, 0.88f) : Color4(0.04f, 0.05f, 0.08f, 0.85f));
                    std::string cdTxt = (card.isBatchCooldown ? "BATCH " : "") + std::to_string((int)std::ceil(card.currentCd)) + "S";
                    UIRenderer::drawStringCentered(cdTxt, cardX + deckL.cardW * 0.5f, cardY + deckL.cardH - 17.5f,
                                                   card.isBatchCooldown ? 8.2f : 10.2f,
                                                   card.isBatchCooldown ? Color4(0.45f, 0.92f, 1.0f) : Color4(1, 1, 1));
                } else if (uCardSpec) {
                    std::string sacLbl = "SAC " + std::to_string(sacNow) + "/" + std::to_string(sacReq);
                    Color4 sacCol = (affordable) ? Color4(1.0f, 0.90f, 0.25f) : Color4(1.0f, 0.42f, 0.35f);
                    UIRenderer::drawStringCentered(sacLbl, cardX + deckL.cardW * 0.5f, cardY + deckL.cardH - 17.5f, 8.6f, sacCol);
                } else {
                    UIRenderer::drawStringCentered("READY", cardX + deckL.cardW * 0.5f, cardY + deckL.cardH - 17.5f, 9.2f, affordable ? Color4(0.3f, 1.0f, 0.45f) : Color4(0.6f, 0.65f, 0.7f));
                }
            }
        }
        if (deckRows.empty()) {
            UIRenderer::drawStringCentered("NO PURCHASED / UNLOCKED UNITS IN THIS TAB",
                                           (float)g_windowWidth * 0.5f - 28.0f, deckL.deckBarY + 62.0f, 11.5f,
                                           Color4(0.65f, 0.75f, 0.88f));
        }

        // Draw AoE RTS Marquee Selection Rectangle
        if (g_isBoxSelecting) {
            int minX = std::min(g_dragStartX, g_dragCurrentX);
            int maxX = std::max(g_dragStartX, g_dragCurrentX);
            int minY = std::min(g_dragStartY, g_dragCurrentY);
            int maxY = std::max(g_dragStartY, g_dragCurrentY);
            int bw = maxX - minX;
            int bh = maxY - minY;
            if (bw > 2 && bh > 2) {
                UIRenderer::drawRect((float)minX, (float)minY, (float)bw, (float)bh,
                                     Color4(0.12f, 0.85f, 0.35f, 0.16f), true,
                                     Color4(0.25f, 1.0f, 0.45f, 0.95f));
            }
        }

        // RTS Selected Units Status Badge (Positioned above Bottom Deck)
        for (auto& def : g_game.defenders) {
            if (def->isSelected && !def->isDead && def->type != UnitType::ExplosiveBarrel) selCount++;
        }
        if (selCount > 0) {
            float badgeW = 440.0f;
            float badgeH = 32.0f;
            float badgeX = ((float)g_windowWidth - badgeW) * 0.5f;
            float badgeY = deckL.catBarY - 38.0f;
            UIRenderer::drawRect(badgeX, badgeY, badgeW, badgeH, Color4(0.08f, 0.12f, 0.18f, 0.94f), true, Color4(0.3f, 1.0f, 0.45f, 0.9f));
            std::string selText = "SELECTED: " + std::to_string(selCount) + " UNITS | RIGHT-CLICK TO MOVE / ATTACK (AOE)";
            UIRenderer::drawString(selText, badgeX + 16.0f, badgeY + 9.0f, 11.0f, Color4(0.35f, 1.0f, 0.5f));
        }
        } // end !g_game.isOpenWorldMode

        // Age of Empires Camera Drag Compass Indicator
        if (g_isMButtonDragging || g_isRButtonDragging) {
            float cx = (float)g_mouseX;
            float cy = (float)g_mouseY;
            UIRenderer::drawRect(cx - 16, cy - 16, 32, 32, Color4(0.06f, 0.10f, 0.16f, 0.88f), true, Color4(0.35f, 0.85f, 1.0f, 0.95f));
            UIRenderer::drawRect(cx - 1, cy - 12, 2, 24, Color4(0.4f, 0.9f, 1.0f, 0.95f));
            UIRenderer::drawRect(cx - 12, cy - 1, 24, 2, Color4(0.4f, 0.9f, 1.0f, 0.95f));
            UIRenderer::drawRect(cx - 3, cy - 3, 6, 6, Color4(1.0f, 0.85f, 0.25f, 1.0f));
        }

        // Active General WASD Control & Action HUD (Open-World Q/E/R + 1-5 Swap vs Classic 1-3)
        Unit* activeGen = g_game.getActiveGeneral();
        if (activeGen && g_game.isThirdPersonBattleMode) {
            const Part1StageSpec& psp = GetPart1StageSpec(std::max(0, g_game.activePart1StageIdx));
            float tpW = std::min(640.0f, (float)g_windowWidth - 40.0f);
            float tpX = ((float)g_windowWidth - tpW) * 0.5f;
            float tpY = 64.0f;
            UIRenderer::drawRect(tpX, tpY, tpW, 24.0f, Color4(0.05f, 0.14f, 0.19f, 0.90f), true, Color4(0.36f, 0.96f, 0.90f, 0.92f));
            std::string tpBanner = g_game.isOpenWorldMode
                ? ("OPEN WORLD [" + std::string(psp.code) + "] " + activeGen->name + " | WASD | RMB CAM | Q/E/R: SKILLS | 1-5: SWAP | LMB ATK")
                : ("3RD-PERSON [" + std::string(psp.code) + "] HERO: " + activeGen->name + " | WASD | RMB CAM | TAB: SWITCH HERO | 1-3");
            UIRenderer::drawStringCentered(tpBanner, tpX + tpW * 0.5f, tpY + 6.5f, 8.4f, Color4(0.55f, 1.0f, 0.92f));
        }
        if (g_game.isOpenWorldMode && activeGen) {
            OpenWorldHudLayout owL = ComputeOpenWorldHudLayout(g_windowWidth, g_windowHeight);
            // 1. Right-Side [1..5] Party Roster Swap Panel
            for (int si = 0; si < g_game.openWorldSlotCount && si < 5; si++) {
                Unit* su = g_game.getOpenWorldSlotUnit(si);
                float py = owL.partyY0 + (float)si * (owL.partyH + owL.partyGap);
                bool isAct = (su != nullptr && su == activeGen);
                bool isKo  = (su == nullptr);
                bool hovP  = (g_mouseX >= owL.partyX && g_mouseX <= owL.partyX + owL.partyW && g_mouseY >= py && g_mouseY <= py + owL.partyH);
                Color4 pBg = isAct ? Color4(0.12f, 0.34f, 0.42f, 0.96f)
                           : (isKo ? Color4(0.16f, 0.08f, 0.10f, 0.88f)
                                   : (hovP ? Color4(0.14f, 0.22f, 0.32f, 0.95f) : Color4(0.06f, 0.10f, 0.16f, 0.92f)));
                Color4 pBd = isAct ? Color4(0.45f, 1.0f, 0.88f) : (isKo ? Color4(0.65f, 0.26f, 0.28f) : Color4(0.32f, 0.50f, 0.70f));
                UIRenderer::drawRect(owL.partyX, py, owL.partyW, owL.partyH, pBg, true, pBd);
                UIRenderer::drawRect(owL.partyX + 6.0f, py + 7.0f, 22.0f, 22.0f,
                                     isAct ? Color4(0.20f, 0.54f, 0.56f, 0.98f) : Color4(0.10f, 0.16f, 0.24f, 0.95f),
                                     true, pBd);
                UIRenderer::drawStringCentered(std::to_string(si + 1), owL.partyX + 17.0f, py + 11.0f, 9.6f,
                                               isAct ? Color4(1.0f, 0.95f, 0.45f) : Color4(0.88f, 0.96f, 1.0f));
                std::string sName = su ? su->name : (!g_game.openWorldSlotNames[si].empty() ? g_game.openWorldSlotNames[si] : ("HERO " + std::to_string(si + 1)));
                if (sName.size() > 16) sName = sName.substr(0, 15) + ".";
                UIRenderer::drawString(sName, owL.partyX + 34.0f, py + 7.0f, 8.4f,
                                       isKo ? Color4(0.75f, 0.42f, 0.42f) : (isAct ? Color4(1.0f, 0.96f, 0.65f) : Color4(0.92f, 0.96f, 1.0f)));
                float hpPct = (su && su->maxHp > 0.0f) ? (su->currentHp / su->maxHp) : 0.0f;
                UIRenderer::drawMeter(owL.partyX + 34.0f, py + 24.0f, owL.partyW - 44.0f, 11.0f, hpPct,
                                      isKo ? Color4(0.45f, 0.16f, 0.16f) : (isAct ? Color4(0.35f, 1.0f, 0.62f) : Color4(0.32f, 0.78f, 1.0f)));
                if (isKo) {
                    UIRenderer::drawStringCentered("KO", owL.partyX + 34.0f + (owL.partyW - 44.0f) * 0.5f, py + 25.0f, 7.4f, Color4(1.0f, 0.55f, 0.55f));
                }
            }

            // 2. Bottom-Center [Q] [E] [R] 3-Skill Action Bar + AUTO GEN
            UIRenderer::drawRect(owL.barX, owL.barY, owL.barW, owL.barH, Color4(0.05f, 0.08f, 0.13f, 0.95f), true, Color4(0.38f, 0.92f, 1.0f, 0.92f));
            GameManager::GeneralSkillInfo skills[3];
            GameManager::getGeneralSkills(activeGen->type, skills);
            const char* keyCaps[3] = { "Q", "E", "R" };
            for (int s = 0; s < 3; s++) {
                float sx = owL.skillX[s], sy = owL.skillY, sw = owL.skillW, sh = owL.skillH;
                float cd = activeGen->generalSkillCd[s];
                float maxCd = std::max(1.0f, activeGen->generalSkillMaxCd[s]);
                bool ready = (cd <= 0.0f);
                bool hovS = (g_mouseX >= sx && g_mouseX <= sx + sw && g_mouseY >= sy && g_mouseY <= sy + sh);
                Color4 bgCol = ready ? (hovS ? Color4(0.14f, 0.24f, 0.34f, 0.98f) : Color4(0.09f, 0.15f, 0.22f, 0.95f)) : Color4(0.08f, 0.09f, 0.12f, 0.92f);
                Color4 brdCol = ready ? skills[s].color : Color4(0.40f, 0.42f, 0.48f, 0.8f);
                UIRenderer::drawRect(sx, sy, sw, sh, bgCol, true, brdCol);
                if (!ready) {
                    float ratio = std::clamp(cd / maxCd, 0.0f, 1.0f);
                    UIRenderer::drawRect(sx + 1.0f, sy + 1.0f, (sw - 2.0f) * ratio, sh - 2.0f, Color4(0.28f, 0.08f, 0.08f, 0.48f));
                }
                UIRenderer::drawRect(sx + 6.0f, sy + 6.0f, 20.0f, 16.0f, Color4(0.14f, 0.22f, 0.32f, 0.98f), true, brdCol);
                UIRenderer::drawStringCentered(keyCaps[s], sx + 16.0f, sy + 8.5f, 8.6f, ready ? Color4(1.0f, 0.94f, 0.45f) : Color4(0.65f, 0.68f, 0.74f));
                std::string skTitle = skills[s].name;
                if (skTitle.size() > 17) skTitle = skTitle.substr(0, 16) + ".";
                UIRenderer::drawString(skTitle, sx + 30.0f, sy + 8.0f, 8.4f, ready ? skills[s].color : Color4(0.65f, 0.65f, 0.70f));
                std::string skSub = skills[s].shortDesc;
                if (skSub.size() > 24) skSub = skSub.substr(0, 23) + ".";
                UIRenderer::drawString(skSub, sx + 8.0f, sy + 26.0f, 7.2f, ready ? Color4(0.84f, 0.90f, 0.96f) : Color4(0.55f, 0.55f, 0.60f));
                UIRenderer::drawString(ready ? "READY" : ("CD: " + std::to_string((int)std::ceil(cd)) + "s"),
                                       sx + 8.0f, sy + 40.0f, 7.6f, ready ? Color4(0.35f, 1.0f, 0.55f) : Color4(1.0f, 0.48f, 0.42f));
            }
            bool autoGenOn = g_game.isAutoGeneralControl;
            bool hovAuto = (g_mouseX >= owL.autoX && g_mouseX <= owL.autoX + owL.autoW && g_mouseY >= owL.autoY && g_mouseY <= owL.autoY + owL.autoH);
            UIRenderer::drawRect(owL.autoX, owL.autoY, owL.autoW, owL.autoH,
                                 autoGenOn ? (hovAuto ? Color4(0.18f, 0.54f, 0.28f, 0.98f) : Color4(0.12f, 0.40f, 0.22f, 0.96f))
                                           : (hovAuto ? Color4(0.18f, 0.28f, 0.42f, 0.98f) : Color4(0.12f, 0.18f, 0.28f, 0.95f)),
                                 true, autoGenOn ? Color4(0.45f, 1.0f, 0.58f) : Color4(0.42f, 0.78f, 1.0f));
            UIRenderer::drawStringCentered(autoGenOn ? "AUTO GEN" : "MANUAL", owL.autoX + owL.autoW * 0.5f, owL.autoY + 14.0f, 8.6f, Color4(0.92f, 0.98f, 1.0f));
            UIRenderer::drawStringCentered(autoGenOn ? "[ON]" : "[WASD]", owL.autoX + owL.autoW * 0.5f, owL.autoY + 32.0f, 8.0f,
                                           autoGenOn ? Color4(0.48f, 1.0f, 0.62f) : Color4(0.55f, 0.88f, 1.0f));
        } else if (activeGen) {
            GeneralCommandLayout genL = ComputeGeneralCommandPanel(g_windowWidth, deckL, selCount, g_game.isGeneralCommandMenuOpen);
            auto livingGens = g_game.getLivingGenerals();
            if (livingGens.size() > 1) {
                float gap = 6.0f;
                float pw = std::min(118.0f, (genL.w - (float)(livingGens.size() - 1) * gap) / (float)livingGens.size());
                float ph = 20.0f;
                float totW = (float)livingGens.size() * pw + (float)(livingGens.size() - 1) * gap;
                float startX = genL.x + (genL.w - totW) * 0.5f;
                float py = genL.y - 24.0f;
                for (size_t gi = 0; gi < livingGens.size(); gi++) {
                    Unit* lg = livingGens[gi];
                    float px = startX + (float)gi * (pw + gap);
                    bool isAct = (lg == activeGen);
                    bool hovP = (g_mouseX >= px && g_mouseX <= px + pw && g_mouseY >= py && g_mouseY <= py + ph);
                    UIRenderer::drawRect(px, py, pw, ph,
                                         isAct ? Color4(0.14f, 0.36f, 0.44f, 0.96f)
                                               : (hovP ? Color4(0.12f, 0.20f, 0.30f, 0.94f) : Color4(0.06f, 0.10f, 0.16f, 0.92f)),
                                         true, isAct ? Color4(0.45f, 1.0f, 0.85f) : Color4(0.32f, 0.48f, 0.68f));
                    std::string pLbl = std::to_string((int)gi + 1) + ":" + lg->name.substr(0, 10);
                    UIRenderer::drawStringCentered(pLbl, px + pw * 0.5f, py + 5.0f, 7.6f,
                                                   isAct ? Color4(1.0f, 0.95f, 0.45f) : Color4(0.84f, 0.92f, 1.0f));
                }
            }
            bool autoGenOn = g_game.isAutoGeneralControl;
            bool hovAutoGen = (g_mouseX >= genL.autoGenX && g_mouseX <= genL.autoGenX + genL.autoGenW &&
                               g_mouseY >= genL.autoGenY && g_mouseY <= genL.autoGenY + genL.autoGenH);
            if (!g_game.isGeneralCommandMenuOpen) {
                bool hovered = (g_mouseX >= genL.x && g_mouseX <= genL.x + genL.w && g_mouseY >= genL.y && g_mouseY <= genL.y + genL.h);
                UIRenderer::drawRect(genL.x, genL.y, genL.w, genL.h,
                                     hovered ? Color4(0.10f, 0.22f, 0.30f, 0.96f) : Color4(0.06f, 0.14f, 0.20f, 0.94f),
                                     true, Color4(0.35f, 0.95f, 1.0f, 0.92f));
                std::string genBanner = "[SKILLS & ORDERS] " + activeGen->name +
                                        " (" + std::to_string((int)activeGen->currentHp) + "/" + std::to_string((int)activeGen->maxHp) +
                                        " HP) | WASD | [1-3]";
                float textCenterX = genL.x + (genL.autoGenX - genL.x) * 0.5f;
                UIRenderer::drawStringCentered(genBanner, textCenterX, genL.y + 8.0f, 9.4f, Color4(0.45f, 0.96f, 1.0f));
            } else {
                UIRenderer::drawRect(genL.x, genL.y, genL.w, genL.h, Color4(0.05f, 0.09f, 0.14f, 0.96f), true, Color4(0.38f, 0.92f, 1.0f, 0.95f));
                std::string hdr = "[GENERAL COMMAND] " + activeGen->name + " (" +
                                  std::to_string((int)activeGen->currentHp) + "/" + std::to_string((int)activeGen->maxHp) +
                                  " HP) | AURA: +25% DMG";
                UIRenderer::drawString(hdr, genL.x + 12.0f, genL.y + 9.0f, 9.2f, Color4(0.55f, 0.95f, 1.0f));

                bool hovRally = (g_mouseX >= genL.rallyX && g_mouseX <= genL.rallyX + genL.rallyW && g_mouseY >= genL.rallyY && g_mouseY <= genL.rallyY + genL.rallyH);
                bool hovCharge = (g_mouseX >= genL.chargeX && g_mouseX <= genL.chargeX + genL.chargeW && g_mouseY >= genL.chargeY && g_mouseY <= genL.chargeY + genL.chargeH);
                bool hovClose = (g_mouseX >= genL.closeX && g_mouseX <= genL.closeX + genL.closeW && g_mouseY >= genL.closeY && g_mouseY <= genL.closeY + genL.closeH);

                UIRenderer::drawRect(genL.rallyX, genL.rallyY, genL.rallyW, genL.rallyH,
                                     hovRally ? Color4(0.22f, 0.36f, 0.16f, 0.96f) : Color4(0.14f, 0.24f, 0.12f, 0.92f),
                                     true, Color4(0.45f, 0.96f, 0.45f, 0.9f));
                UIRenderer::drawStringCentered("RALLY ARMY", genL.rallyX + genL.rallyW * 0.5f, genL.rallyY + 5.0f, 8.2f, Color4(0.65f, 1.0f, 0.65f));

                UIRenderer::drawRect(genL.chargeX, genL.chargeY, genL.chargeW, genL.chargeH,
                                     hovCharge ? Color4(0.45f, 0.22f, 0.12f, 0.96f) : Color4(0.32f, 0.14f, 0.08f, 0.92f),
                                     true, Color4(1.0f, 0.72f, 0.25f, 0.9f));
                UIRenderer::drawStringCentered("CHARGE EAST", genL.chargeX + genL.chargeW * 0.5f, genL.chargeY + 5.0f, 8.2f, Color4(1.0f, 0.85f, 0.35f));

                UIRenderer::drawRect(genL.closeX, genL.closeY, genL.closeW, genL.closeH,
                                     hovClose ? Color4(0.55f, 0.16f, 0.18f, 0.96f) : Color4(0.30f, 0.12f, 0.14f, 0.92f),
                                     true, Color4(1.0f, 0.45f, 0.45f, 0.9f));
                UIRenderer::drawStringCentered("X", genL.closeX + genL.closeW * 0.5f, genL.closeY + 5.0f, 9.2f, Color4(1.0f, 0.7f, 0.7f));

                GameManager::GeneralSkillInfo skills[3];
                GameManager::getGeneralSkills(activeGen->type, skills);
                for (int s = 0; s < 3; s++) {
                    float sx = genL.skillX[s];
                    float sy = genL.skillY;
                    float sw = genL.skillW;
                    float sh = genL.skillH;
                    float cd = activeGen->generalSkillCd[s];
                    float maxCd = std::max(1.0f, activeGen->generalSkillMaxCd[s]);
                    bool ready = (cd <= 0.0f);
                    bool hovS = (g_mouseX >= sx && g_mouseX <= sx + sw && g_mouseY >= sy && g_mouseY <= sy + sh);

                    Color4 bgCol = ready ? (hovS ? Color4(0.14f, 0.24f, 0.34f, 0.98f) : Color4(0.09f, 0.15f, 0.22f, 0.95f))
                                         : Color4(0.08f, 0.09f, 0.12f, 0.92f);
                    Color4 brdCol = ready ? skills[s].color : Color4(0.40f, 0.42f, 0.48f, 0.8f);
                    UIRenderer::drawRect(sx, sy, sw, sh, bgCol, true, brdCol);

                    if (!ready) {
                        float ratio = std::clamp(cd / maxCd, 0.0f, 1.0f);
                        UIRenderer::drawRect(sx + 1.0f, sy + 1.0f, (sw - 2.0f) * ratio, sh - 2.0f, Color4(0.25f, 0.08f, 0.08f, 0.45f));
                    }

                    std::string title = "[" + std::to_string(s + 1) + "] " + std::string(skills[s].name);
                    UIRenderer::drawString(title, sx + 8.0f, sy + 6.0f, 9.2f, ready ? skills[s].color : Color4(0.65f, 0.65f, 0.70f));
                    UIRenderer::drawString(skills[s].shortDesc, sx + 8.0f, sy + 20.0f, 8.0f, ready ? Color4(0.86f, 0.90f, 0.95f) : Color4(0.55f, 0.55f, 0.60f));
                    std::string st = ready ? "READY (CLICK OR PRESS " + std::to_string(s + 1) + ")"
                                           : "CD: " + std::to_string((int)std::ceil(cd)) + "s";
                    UIRenderer::drawString(st, sx + 8.0f, sy + 33.0f, 7.8f, ready ? Color4(0.35f, 1.0f, 0.55f) : Color4(1.0f, 0.48f, 0.42f));
                }
            }
            // Dedicated Auto-Control Toggle for deployed Generals (always accessible whether collapsed or expanded)
            UIRenderer::drawRect(genL.autoGenX, genL.autoGenY, genL.autoGenW, genL.autoGenH,
                                 autoGenOn ? (hovAutoGen ? Color4(0.18f, 0.54f, 0.28f, 0.98f) : Color4(0.12f, 0.40f, 0.22f, 0.96f))
                                           : (hovAutoGen ? Color4(0.18f, 0.28f, 0.42f, 0.98f) : Color4(0.12f, 0.18f, 0.28f, 0.95f)),
                                 true, autoGenOn ? Color4(0.45f, 1.0f, 0.58f) : Color4(0.42f, 0.78f, 1.0f));
            UIRenderer::drawStringCentered(autoGenOn ? "AUTO GEN: ON" : "AUTO GEN: OFF",
                                           genL.autoGenX + genL.autoGenW * 0.5f, genL.autoGenY + 5.0f, 8.0f,
                                           autoGenOn ? Color4(0.88f, 1.0f, 0.88f) : Color4(0.84f, 0.92f, 1.0f));
        }

        // Tactical AoE Navigation Guide Banner when zoomed or panned
        if (isCamOffset && selCount == 0 && !activeGen) {
            float guideW = 540.0f;
            float guideH = 26.0f;
            float guideX = ((float)g_windowWidth - guideW) * 0.5f;
            float guideY = deckL.catBarY - 32.0f;
            UIRenderer::drawRect(guideX, guideY, guideW, guideH, Color4(0.08f, 0.12f, 0.18f, 0.88f), true, Color4(0.35f, 0.75f, 1.0f, 0.75f));
            UIRenderer::drawString("AOE PAN: DRAG MMB / RMB | EDGE SCROLL | ARROWS / WASD | [C] RECENTER", guideX + 18.0f, guideY + 7.0f, 10.0f, Color4(0.45f, 0.90f, 1.0f));
        }

        // Floating texts (Damage / Gold / Alerts) projected dynamically from 3D world space near hit targets
        for (auto& ft : g_game.floatingTexts) {
            if (g_has3dMatrices && g_3dViewport[3] > 0) {
                GLdouble winX, winY, winZ;
                if (gluProject((GLdouble)ft.worldPos.x, (GLdouble)ft.worldPos.y, (GLdouble)ft.worldPos.z,
                               g_3dModelMatrix, g_3dProjMatrix, g_3dViewport,
                               &winX, &winY, &winZ) == GL_TRUE) {
                    if (winZ >= 0.0 && winZ <= 1.0) { // Within view frustum in front of camera
                        float screenX = (float)winX;
                        float screenY = (float)(g_3dViewport[3] - winY);
                        float alpha = std::clamp(1.0f - (ft.life / ft.maxLife), 0.0f, 1.0f);
                        Color4 col = ft.color;
                        col.a *= alpha;
                        UIRenderer::drawString(ft.text, screenX - 14.0f, screenY - 5.0f, 12.5f, col);
                    }
                }
            } else {
                // Fallback 2D screen estimation
                float sx = (ft.worldPos.x + 90.0f) * 1.4f + g_windowWidth * 0.5f;
                float sy = (220.0f - ft.worldPos.y) * 1.8f;
                UIRenderer::drawString(ft.text, sx, sy, 12, ft.color);
            }
        }

        // --- STAGE 1-1 NEW PLAYER CHOICE MODAL & GUIDED TUTORIAL ---
        if (!g_battlePauseMenuOpen && g_game.stage11TutorialMode == 1) {
            Renderer3D::setup2DProjection(g_windowWidth, g_windowHeight);
            UIRenderer::drawRect(0.0f, 0.0f, (float)g_windowWidth, (float)g_windowHeight, Color4(0.02f, 0.03f, 0.06f, 0.74f));
            Stage11TutorialLayout tl = ComputeStage11TutorialLayout(g_windowWidth, g_windowHeight);
            UIRenderer::drawRect(tl.modalX - 5.0f, tl.modalY - 5.0f, tl.modalW + 10.0f, tl.modalH + 10.0f, Color4(0.06f, 0.08f, 0.13f, 0.96f), true, Color4(0.96f, 0.77f, 0.24f));
            UIRenderer::drawRect(tl.modalX, tl.modalY, tl.modalW, tl.modalH, Color4(0.08f, 0.12f, 0.18f, 0.98f), true, Color4(0.40f, 0.86f, 1.0f));
            UIRenderer::drawStringCentered("WELCOME TO STAGE 1-1  |  BATTLEFIELD GUIDE", tl.modalX + tl.modalW * 0.5f, tl.modalY + 22.0f, 14.5f, Color4(1.0f, 0.90f, 0.34f));
            UIRenderer::drawStringCentered("Choose the mode that best fits your experience:", tl.modalX + tl.modalW * 0.5f, tl.modalY + 58.0f, 10.4f, Color4(0.86f, 0.94f, 1.0f));
            UIRenderer::drawStringCentered("(Select New Player Tutorial or Experienced Commander)", tl.modalX + tl.modalW * 0.5f, tl.modalY + 80.0f, 9.0f, Color4(0.65f, 0.80f, 0.94f));

            bool hovNew = (g_mouseX >= tl.newBtnX && g_mouseX <= tl.newBtnX + tl.newBtnW && g_mouseY >= tl.newBtnY && g_mouseY <= tl.newBtnY + tl.newBtnH);
            bool hovVet = (g_mouseX >= tl.vetBtnX && g_mouseX <= tl.vetBtnX + tl.vetBtnW && g_mouseY >= tl.vetBtnY && g_mouseY <= tl.vetBtnY + tl.vetBtnH);
            UIRenderer::drawRect(tl.newBtnX, tl.newBtnY, tl.newBtnW, tl.newBtnH,
                                 hovNew ? Color4(0.16f, 0.48f, 0.28f, 0.98f) : Color4(0.12f, 0.36f, 0.22f, 0.96f),
                                 true, Color4(0.45f, 1.0f, 0.62f));
            UIRenderer::drawStringCentered("1. NEW PLAYER", tl.newBtnX + tl.newBtnW * 0.5f, tl.newBtnY + 18.0f, 10.2f, Color4(1.0f, 0.96f, 0.58f));
            UIRenderer::drawStringCentered("Start guided 5-step combat tutorial", tl.newBtnX + tl.newBtnW * 0.5f, tl.newBtnY + 42.0f, 8.6f, Color4(0.86f, 1.0f, 0.90f));

            UIRenderer::drawRect(tl.vetBtnX, tl.vetBtnY, tl.vetBtnW, tl.vetBtnH,
                                 hovVet ? Color4(0.18f, 0.34f, 0.52f, 0.98f) : Color4(0.12f, 0.22f, 0.36f, 0.96f),
                                 true, Color4(0.45f, 0.88f, 1.0f));
            UIRenderer::drawStringCentered("2. VETERAN COMMANDER", tl.vetBtnX + tl.vetBtnW * 0.5f, tl.vetBtnY + 18.0f, 10.2f, Color4(0.92f, 0.98f, 1.0f));
            UIRenderer::drawStringCentered("Jump straight into Stage 1-1 battle", tl.vetBtnX + tl.vetBtnW * 0.5f, tl.vetBtnY + 42.0f, 8.6f, Color4(0.76f, 0.90f, 1.0f));
        } else if (!g_battlePauseMenuOpen && g_game.stage11TutorialMode == 2) {
            Renderer3D::setup2DProjection(g_windowWidth, g_windowHeight);
            Stage11TutorialLayout tl = ComputeStage11TutorialLayout(g_windowWidth, g_windowHeight);
            int stepIdx = std::clamp(g_game.stage11TutorialStep, 0, 4);
            Stage11TutorialSpotlight sp = ComputeStage11TutorialSpotlight(g_windowWidth, g_windowHeight, stepIdx);

            // Darken entire screen 50% except the mandatory spotlight target region
            DrawSpotlightDim50(g_windowWidth, g_windowHeight, sp.hx, sp.hy, sp.hw, sp.hh, g_globalTime);

            // Floating pointer label anchored right above (or below if spotlight is near top bar)
            float tagW = 248.0f;
            float tagH = 24.0f;
            float tagX = std::clamp(sp.hx + sp.hw * 0.5f - tagW * 0.5f, 10.0f, (float)g_windowWidth - tagW - 10.0f);
            float tagY = (sp.hy >= 40.0f) ? (sp.hy - tagH - 8.0f) : (sp.hy + sp.hh + 8.0f);
            UIRenderer::drawRect(tagX, tagY, tagW, tagH, Color4(0.10f, 0.14f, 0.22f, 0.96f), true, Color4(1.0f, 0.86f, 0.26f));
            UIRenderer::drawStringCentered(sp.pointerTag, tagX + tagW * 0.5f, tagY + 5.0f, 8.6f, Color4(1.0f, 0.95f, 0.52f));

            static const char* kTutTitles[5] = {
                "STEP 1/5: SELECT THE KNIGHT CARD (REQUIRED)",
                "STEP 2/5: DEPLOY KNIGHT TO THE FIELD (REQUIRED)",
                "STEP 3/5: SELECT YOUR DEPLOYED UNIT (REQUIRED)",
                "STEP 4/5: ISSUE A MOVE ORDER (REQUIRED)",
                "STEP 5/5: ENABLE [AUTO] & BEGIN BATTLE! (REQUIRED)"
            };
            static const char* kTutBody[5] = {
                "LEFT-CLICK the highlighted KNIGHT card in the bottom deck bar.",
                "LEFT-CLICK inside the highlighted green grass zone to deploy your Knight.",
                "LEFT-CLICK directly on your Knight standing on the battlefield.",
                "RIGHT-CLICK the highlighted ground ahead to command your Knight to advance.",
                "LEFT-CLICK the glowing [AUTO] button at the top bar to start the battle!"
            };
            // Place instruction card clear of the spotlight box
            DeckGridLayout dlTut = ComputeDeckGridLayout(g_windowWidth, g_windowHeight);
            float cardY = 58.0f;
            if (sp.hy < cardY + tl.cardH + 14.0f && (sp.hy + sp.hh + 42.0f + tl.cardH) < dlTut.catBarY) {
                cardY = sp.hy + sp.hh + 40.0f;
            } else if (sp.hy >= dlTut.deckBarY - 20.0f) {
                cardY = 58.0f;
            }
            UIRenderer::drawRect(tl.cardX, cardY, tl.cardW, tl.cardH, Color4(0.06f, 0.11f, 0.18f, 0.96f), true, Color4(0.45f, 1.0f, 0.65f));
            UIRenderer::drawString(kTutTitles[stepIdx], tl.cardX + 14.0f, cardY + 12.0f, 10.6f, Color4(1.0f, 0.92f, 0.36f));
            UIRenderer::drawString(kTutBody[stepIdx], tl.cardX + 14.0f, cardY + 38.0f, 8.6f, Color4(0.90f, 0.96f, 1.0f));
            UIRenderer::drawString("Mandatory Stage 1-1 Tutorial  |  Other areas are dimmed and locked", tl.cardX + 14.0f, cardY + 62.0f, 7.6f, Color4(0.55f, 0.92f, 1.0f));

            float badgeW = 112.0f, badgeH = 26.0f;
            float badgeX = tl.cardX + tl.cardW - badgeW - 10.0f;
            float badgeY = cardY + 10.0f;
            UIRenderer::drawRect(badgeX, badgeY, badgeW, badgeH, Color4(0.24f, 0.18f, 0.06f, 0.96f), true, Color4(0.98f, 0.80f, 0.24f));
            UIRenderer::drawStringCentered("STEP " + std::to_string(stepIdx + 1) + " / 5", badgeX + badgeW * 0.5f, badgeY + 6.0f, 8.2f, Color4(1.0f, 0.92f, 0.42f));
        }

        // --- UPGRADED ROYAL CITADEL PAUSE MENU ---
        if (g_battlePauseMenuOpen) {
            Renderer3D::setup2DProjection(g_windowWidth, g_windowHeight);
            UIRenderer::drawRect(0.0f, 0.0f, (float)g_windowWidth, (float)g_windowHeight, Color4(0.02f, 0.03f, 0.05f, 0.78f));

            POINT curPt{};
            GetCursorPos(&curPt);
            ScreenToClient(g_hWnd, &curPt);
            BattlePauseMenuLayout pm = ComputeBattlePauseMenuLayout(g_windowWidth, g_windowHeight);

            // Multi-layered Obsidian & Gold Heraldic Frame + Corner Brass Rivets
            UIRenderer::drawRect(pm.pX - 8.0f, pm.pY - 8.0f, pm.pW + 16.0f, pm.pH + 16.0f, Color4(0.08f, 0.06f, 0.04f, 0.96f), true, Color4(0.98f, 0.80f, 0.24f, 0.95f));
            UIRenderer::drawRect(pm.pX, pm.pY, pm.pW, pm.pH, Color4(0.08f, 0.11f, 0.16f, 0.98f), true, Color4(0.38f, 0.54f, 0.76f, 0.90f));
            UIRenderer::drawRect(pm.pX + 8.0f, pm.pY + 8.0f, pm.pW - 16.0f, pm.pH - 16.0f, Color4(0.06f, 0.08f, 0.12f, 0.96f), true, Color4(0.96f, 0.77f, 0.24f, 0.35f));

            // 4 Corner Brass Rivets
            for (float rx : { pm.pX + 4.0f, pm.pX + pm.pW - 12.0f }) {
                for (float ry : { pm.pY + 4.0f, pm.pY + pm.pH - 12.0f }) {
                    UIRenderer::drawRect(rx, ry, 8.0f, 8.0f, Color4(0.96f, 0.77f, 0.24f), true, Color4(1.0f, 0.95f, 0.68f));
                }
            }

            // Header Banner with App Crest Logo & Telemetry Badges
            float hdrX = pm.pX + 20.0f, hdrY = pm.pY + 16.0f, hdrW = pm.pW - 40.0f, hdrH = 74.0f;
            UIRenderer::drawRect(hdrX, hdrY, hdrW, hdrH, Color4(0.11f, 0.15f, 0.22f, 0.98f), true, Color4(0.96f, 0.77f, 0.24f, 0.92f));
            UIRenderer::drawRect(hdrX, hdrY + hdrH - 3.0f, hdrW, 3.0f, Color4(0.96f, 0.77f, 0.24f, 0.75f));
            UIRenderer::drawAppLogo(hdrX + 12.0f, hdrY + 13.0f, 46.0f);
            UIRenderer::drawString("BATTLE PAUSED  -  ROYAL COMMAND", hdrX + 70.0f, hdrY + 14.0f, 17.5f, Color4(1.0f, 0.92f, 0.42f));

            std::string matchSub = (g_game.isFarmDomainMode
                ? (std::string(GetFarmDomainName(g_game.activeFarmDomain)) + " [" + GetRomanNumeral(g_game.activeFarmTier) + "] | WAVE " + std::to_string(std::max(1, g_game.currentWave)) + "/" + std::to_string(std::max(1, g_game.totalWaves)))
                : (g_game.isEndlessMode
                    ? ("ENDLESS DAY " + std::to_string(g_game.endlessDay))
                    : ("STAGE " + FormatStageCode(g_game.currentStage) + " | WAVE " + std::to_string(std::max(1, g_game.currentWave)) + "/" + std::to_string(std::max(1, g_game.totalWaves)))))
                + "  |  GOLD: " + formatCurrency(g_game.gold) + "G  |  AUTOSAVE ACTIVE";
            UIRenderer::drawString(matchSub, hdrX + 70.0f, hdrY + 42.0f, 10.2f, Color4(0.48f, 0.98f, 0.65f));

            struct PauseMenuBtn {
                std::string label;
                Color4 bg;
                Color4 hoverBg;
                Color4 border;
                Color4 text;
            };
            PauseMenuBtn btns[4] = {
                { "VIEW ALMANAC (CODEX & TIER LIST)", Color4(0.24f, 0.17f, 0.08f, 0.96f), Color4(0.38f, 0.26f, 0.11f, 0.98f), Color4(0.96f, 0.77f, 0.24f), Color4(1.0f, 0.94f, 0.68f) },
                { g_game.audio.getIsMuted() ? "SOUND & MUSIC: MUTED (CLICK TO UNMUTE)" : "SOUND & MUSIC: ON (CLICK TO MUTE)",
                  Color4(0.11f, 0.19f, 0.28f, 0.96f), Color4(0.16f, 0.28f, 0.42f, 0.98f), Color4(0.45f, 0.85f, 1.00f), Color4(0.86f, 0.96f, 1.0f) },
                { "SAVE BATTLE & OPEN CAMPAIGN MAP", Color4(0.18f, 0.16f, 0.26f, 0.96f), Color4(0.26f, 0.22f, 0.38f, 0.98f), Color4(0.72f, 0.56f, 1.00f), Color4(0.92f, 0.88f, 1.0f) },
                { "SAVE BATTLE & EXIT TO MAIN MENU", Color4(0.28f, 0.10f, 0.12f, 0.96f), Color4(0.42f, 0.14f, 0.16f, 0.98f), Color4(0.98f, 0.40f, 0.38f), Color4(1.0f, 0.86f, 0.82f) }
            };
            for (int i = 0; i < 4; i++) {
                float by = pm.btnStartY + (float)i * (pm.btnH + pm.btnGap);
                bool hov = (curPt.x >= pm.btnX && curPt.x <= pm.btnX + pm.btnW && curPt.y >= by && curPt.y <= by + pm.btnH);
                // Drop shadow + Royal plaque fill
                UIRenderer::drawRect(pm.btnX + 3.0f, by + 3.0f, pm.btnW, pm.btnH, Color4(0.02f, 0.02f, 0.03f, 0.65f));
                UIRenderer::drawRect(pm.btnX, by, pm.btnW, pm.btnH, hov ? btns[i].hoverBg : btns[i].bg, true,
                                     hov ? Color4(1.0f, 0.95f, 0.68f) : btns[i].border);
                UIRenderer::drawRect(pm.btnX + 3.0f, by + 3.0f, 6.0f, pm.btnH - 6.0f, btns[i].border);
                // Left Icon Medallion with Crisp Vector Emblem
                float icX = pm.btnX + 20.0f, icY = by + 9.0f, icS = pm.btnH - 18.0f;
                float icCX = icX + icS * 0.5f, icCY = icY + icS * 0.5f;
                UIRenderer::drawRect(icX, icY, icS, icS, Color4(0.05f, 0.07f, 0.11f, 0.95f), true, btns[i].border);
                if (i == 0) { // Almanac Open Book
                    UIRenderer::drawRect(icCX - 8.0f, icCY - 5.5f, 7.0f, 11.0f, btns[i].border);
                    UIRenderer::drawRect(icCX + 1.0f, icCY - 5.5f, 7.0f, 11.0f, btns[i].border);
                } else if (i == 1) { // Speaker Cone + Sound Waves
                    UIRenderer::drawRect(icCX - 7.0f, icCY - 3.5f, 5.0f, 7.0f, btns[i].border);
                    UIRenderer::drawRect(icCX - 2.0f, icCY - 6.0f, 4.0f, 12.0f, btns[i].border);
                    if (!g_game.audio.getIsMuted()) {
                        UIRenderer::drawRect(icCX + 4.5f, icCY - 4.0f, 2.2f, 8.0f, btns[i].border);
                    }
                } else if (i == 2) { // Campaign Scroll Map
                    UIRenderer::drawRect(icCX - 7.0f, icCY - 5.5f, 14.0f, 11.0f, Color4(btns[i].border.r, btns[i].border.g, btns[i].border.b, 0.35f), true, btns[i].border);
                    UIRenderer::drawRect(icCX - 2.0f, icCY - 2.0f, 4.0f, 4.0f, Color4(1.0f, 0.92f, 0.36f));
                } else { // Citadel Portal Exit
                    UIRenderer::drawRect(icCX - 6.0f, icCY - 6.0f, 12.0f, 12.0f, Color4(0.12f, 0.06f, 0.08f), true, btns[i].border);
                    UIRenderer::drawRect(icCX - 1.5f, icCY - 3.5f, 5.5f, 7.0f, btns[i].border);
                }
                UIRenderer::drawString(btns[i].label, icX + icS + 14.0f, by + 14.0f, 12.0f, hov ? Color4(1, 1, 1) : btns[i].text);
                static const char* kHintTag[4] = { "LORE", "SFX", "MAP", "EXIT" };
                UIRenderer::drawRect(pm.btnX + pm.btnW - 62.0f, by + 12.0f, 48.0f, 20.0f, Color4(0.05f, 0.07f, 0.11f, 0.85f), true, Color4(btns[i].border.r, btns[i].border.g, btns[i].border.b, 0.55f));
                UIRenderer::drawStringCentered(kHintTag[i], pm.btnX + pm.btnW - 38.0f, by + 16.0f, 7.6f, btns[i].border);
            }

            bool hovRes = (curPt.x >= pm.btnX && curPt.x <= pm.btnX + pm.btnW && curPt.y >= pm.resumeY && curPt.y <= pm.resumeY + pm.resumeH);
            UIRenderer::drawRect(pm.btnX, pm.resumeY, pm.btnW, pm.resumeH,
                                 hovRes ? Color4(0.20f, 0.58f, 0.24f, 0.98f) : Color4(0.14f, 0.44f, 0.18f, 0.98f),
                                 true, Color4(0.55f, 1.0f, 0.46f, 1.0f));
            UIRenderer::drawRect(pm.btnX + 3.0f, pm.resumeY + 3.0f, pm.btnW - 6.0f, pm.resumeH - 6.0f, Color4(0, 0, 0, 0), true, Color4(0.35f, 0.78f, 0.32f, 0.85f));
            glDisable(GL_TEXTURE_2D);
            glColor4f(0.88f, 1.0f, 0.84f, 1.0f);
            glBegin(GL_TRIANGLES);
            glVertex2f(pm.btnX + 32.0f, pm.resumeY + 14.0f);
            glVertex2f(pm.btnX + 32.0f, pm.resumeY + pm.resumeH - 14.0f);
            glVertex2f(pm.btnX + 52.0f, pm.resumeY + pm.resumeH * 0.5f);
            glEnd();
            UIRenderer::drawStringCentered("BACK TO GAME [ESC]", pm.btnX + pm.btnW * 0.5f + 10.0f, pm.resumeY + 17.0f, 15.0f, Color4(1.0f, 0.98f, 0.78f));
        }

    } else if (g_currentScreen == GameScreen::StageClear) {
        // --- 6. VICTORY OVERLAY WITH FIXED PER-MATCH CONTRACT & MANAGED BANK DIVIDENDS ---
        int campMult = (!g_game.isFarmDomainMode && !g_game.isEndlessMode) ? std::clamp(g_game.activeCampaignRunMult, 1, 40) : 1;
        int multCap = g_game.isFarmDomainMode ? std::clamp(g_game.activeFarmRunMult, 1, 10) : campMult;
        int64_t maxAllowedDeposit = MAX_STAGE_COINS_X1 * static_cast<int64_t>(multCap);
        int64_t stageStipend = std::max<int64_t>(0LL, static_cast<int64_t>(g_game.stageRewardAmount) * static_cast<int64_t>(campMult));
        stageStipend = std::min<int64_t>(maxAllowedDeposit, stageStipend);
        int fieldSpoils = 0; // Fixed match payout: 0 bonus from kills or leftover AFK gold
        int64_t bankDividends = g_upgrades.calculateBankInterest(g_upgrades.treasury);
        int64_t totalDeposit = std::min<int64_t>(maxAllowedDeposit, stageStipend + bankDividends);

        if (!g_game.rewardClaimed) {
            if (!g_game.isPart1Mode) g_upgrades.addCoins(totalDeposit);
            else                     g_upgrades.addCoins(bankDividends);
            if (g_game.isFarmDomainMode) {
                ExecuteFarmDomainClearRewards(
                    g_game.activeFarmDomain,
                    g_game.activeFarmTier,
                    g_game.activeFarmRunMult,
                    g_game.activeDifficulty,
                    false,
                    totalDeposit,
                    g_game.activeRaidBossIdx);
                g_stageMasteryBannerText.clear();
            } else {
            int expRefStage = g_game.isPart1Mode
                ? TOTAL_CAMPAIGN_STAGES
                : (g_game.isSubStageMode
                    ? GetSubStageHostStageNum(g_game.activeSubStageIdx)
                    : (g_game.isEndlessMode ? std::clamp(g_game.endlessDay * 20, 1, TOTAL_CAMPAIGN_STAGES) : g_game.currentStage));
            uint64_t heroExpDrop = GetStageClearHeroExp(expRefStage) * (uint64_t)campMult;
            uint64_t heroStoneDrop = GetStageClearHeroCrystals(expRefStage) * (uint64_t)campMult;
            g_upgrades.heroEnhCrystals += heroStoneDrop;
            int genFed = 0, genLvUps = 0;
            g_upgrades.awardCampaignExpToGenerals(heroExpDrop, genFed, genLvUps);
            uint64_t stageDroppedBooks[5] = {};
            g_upgrades.awardStageClearExpBooks(expRefStage, GetDifficultyConfig(g_game.activeDifficulty).crRewardMult, campMult, stageDroppedBooks);
            g_lastClearHeroExpShown = heroExpDrop;
            g_lastClearHeroCryShown = heroStoneDrop;
            CampaignDropSummary dropSum{};
            auto mergeCampMat = [&](int mid, int q) {
                for (auto& p : dropSum.materials) {
                    if (p.first == mid) { p.second += q; return; }
                }
                dropSum.materials.push_back({ mid, q });
            };
            for (int cBatch = 0; cBatch < campMult; cBatch++) {
                CampaignDropSummary oneDrop = RollCampaignMaterialDrops(expRefStage, g_upgrades.materialBag, g_upgrades.forgeDust);
                dropSum.bonusForgeDust += oneDrop.bonusForgeDust;
                for (const auto& mp : oneDrop.materials) mergeCampMat(mp.first, mp.second);
            }
            static const char* kBkShort[5] = { "W-BK", "G-BK", "B-BK", "P-BK", "AuBK" };
            static const char* kBkFull[5]  = { "White Book(1K)", "Green Book(12.5K)", "Blue Book(50K)", "Purple Book(200K)", "Gold Book(1M)" };
            static const Color4 kBkCol[5]  = { Color4(0.88f,0.91f,0.96f), Color4(0.32f,0.92f,0.52f), Color4(0.34f,0.76f,1.00f), Color4(0.80f,0.44f,1.00f), Color4(1.00f,0.82f,0.26f) };
            g_stageMatDropBannerText = (campMult > 1 ? ("x" + std::to_string(campMult) + " DROPS: +") : "DROPS: +") + std::to_string(dropSum.bonusForgeDust) + " Dust";
            {
                bool isBossClear = (!g_game.isSubStageMode && !g_game.isEndlessMode &&
                                    (g_game.isActBossStage() || (g_game.currentStage % 10) == 0 || g_game.isBossDefeated));
                g_upgrades.recordCampaignClear(isBossClear, campMult);
            }
            for (int b = 4; b >= 0; b--) {
                if (stageDroppedBooks[b] > 0) g_stageMatDropBannerText += " | +" + std::to_string(stageDroppedBooks[b]) + " " + std::string(kBkFull[b]);
            }
            for (const auto& mp : dropSum.materials) {
                g_stageMatDropBannerText += " | +" + std::to_string(mp.second) + " " + std::string(GetCraftMatName(mp.first));
            }
            g_stageVisualDrops.clear();
            g_stageVisualDrops.push_back({ -1, "+" + formatCurrency(totalDeposit), "COINS", Color4(1.0f, 0.86f, 0.24f) });
            g_stageVisualDrops.push_back({ -2, "+" + std::to_string(heroExpDrop) + (genLvUps > 0 ? (" (+" + std::to_string(genLvUps) + "LV)") : ""), "GEN EXP", Color4(0.32f, 0.96f, 0.85f) });
            g_stageVisualDrops.push_back({ -3, "x" + std::to_string(heroStoneDrop), "STONES", Color4(0.42f, 0.85f, 1.0f) });
            g_stageVisualDrops.push_back({ -4, "x" + std::to_string(dropSum.bonusForgeDust), "DUST", Color4(0.98f, 0.62f, 0.20f) });
            for (int b = 4; b >= 0; b--) {
                if (stageDroppedBooks[b] > 0) {
                    g_stageVisualDrops.push_back({ -10 - b, "x" + std::to_string(stageDroppedBooks[b]), kBkShort[b], kBkCol[b] });
                }
            }
            for (const auto& mp : dropSum.materials) {
                g_stageVisualDrops.push_back({ mp.first, "x" + std::to_string(mp.second), GetCraftMatShort(mp.first), GetCraftMatColor(mp.first) });
            }
            if (g_game.isPart1Mode && g_game.activePart1StageIdx >= 0) {
                int p1Idx = std::clamp(g_game.activePart1StageIdx, 0, PART1_STAGE_COUNT - 1);
                bool firstP1 = !g_upgrades.isPart1StageCleared(p1Idx);
                g_upgrades.recordPart1StageClear(p1Idx);
                SyncCampaignMapPartState();
                const Part1StageSpec& psp = GetPart1StageSpec(p1Idx);
                g_stageRewardBannerTitle = firstP1
                    ? (std::string("PART 1 ") + psp.code + " CLEARED! +" + std::to_string(psp.stoneReward) + " ASTRAL STONES!")
                    : (std::string("PART 1 ") + psp.code + " COMPLETED!");
                g_stageRewardBannerDesc = std::string(psp.name) + " (" +
                    (psp.kind == CampaignNodeKind::StoryNode ? "Story Chapter" : "3rd-Person Combat") + ") | +" + formatCurrency(psp.coinReward) + " Coins!";
                g_stageRewardBannerCol = Color4(0.38f, 0.96f, 0.90f);
                g_stageMasteryBannerText = (p1Idx == PART1_STAGE_COUNT - 1)
                    ? "PART 1 ACT 1 FINALE COMPLETE! PART 1 ACT 2+ & PARTS 2-11 COMING SOON..."
                    : ("UNLOCKED PART 1 STAGE " + std::string(GetPart1StageSpec(p1Idx + 1).code) + "!");
                g_stageMasteryBannerCol = Color4(1.0f, 0.86f, 0.30f);
            } else if (g_game.isSubStageMode && g_game.activeSubStageIdx >= 0) {
                bool firstSubClear = !g_upgrades.isSubStageCleared(g_game.activeSubStageIdx);
                g_upgrades.markSubStageCleared(g_game.activeSubStageIdx);
                UnitType mType = static_cast<UnitType>(static_cast<int>(UnitType::SubMaiden01) + g_game.activeSubStageIdx);
                const ExtraTroopSpec* mSpec = GetExtraTroopSpec(mType);
                std::string mName = mSpec ? std::string(mSpec->unitName) : "Support Maiden";
                g_stageRewardBannerTitle = firstSubClear
                    ? "WU VILLAGE SUB-STAGE CLEARED - NEW SUPPORT/ECO MAIDEN UNLOCKED!"
                    : "WU VILLAGE SUB-STAGE CLEARED - VILLAGE TREASURY HARVEST!";
                g_stageRewardBannerDesc = mName + " (" + CampaignMapView::getSubStageCode(g_game.activeSubStageIdx) + ") + " + formatCurrency(stageStipend) + " Village Coins!";
                g_stageRewardBannerCol = Color4(0.45f, 1.0f, 0.72f);
                g_stageMasteryBannerText.clear();
            } else {
            g_upgrades.advanceStageProgress(g_game.currentStage, g_game.activeDifficulty);
            SyncCampaignMapPartState();
            StageRewardInfo sRew = GetStageRewardInfo(g_game.currentStage);
            if (sRew.kind == StageRewardKind::ShopItem) {
                int msIdx = (sRew.milestoneIndex >= 0) ? sRew.milestoneIndex : std::max(0, (g_game.currentStage / 5) - 1);
                std::string shopItemName, shopItemRarity;
                int rebateGold = 0;
                bool freshUnlock = MedievalTD::g_skins.unlockMilestoneShopItem(msIdx, shopItemName, shopItemRarity, rebateGold);
                if (rebateGold > 0) {
                    int64_t room = std::max<int64_t>(0LL, maxAllowedDeposit - totalDeposit);
                    int64_t addRebate = std::min<int64_t>(room, static_cast<int64_t>(rebateGold));
                    if (addRebate > 0) g_upgrades.addCoins(addRebate);
                }
                g_stageRewardBannerTitle = "MILESTONE SHOP & CODEX ENTRY UNLOCKED (X-5/10/15/20):";
                g_stageRewardBannerDesc = shopItemName + " [" + shopItemRarity + "]"
                    + (freshUnlock ? " - Added to Shop & Codex (Equipped)!" : (" - Stocked in Shop & Codex! (Already Owned -> +" + std::to_string(rebateGold) + " COINS)"));
                if (g_game.currentStage == 5) {
                    g_stageRewardBannerDesc += " + [GOLD CARAVAN UNLOCKED!]";
                } else if ((g_game.currentStage % 10) == 0) {
                    for (const auto& usp : GetUltimateTroopSpecs()) {
                        if (usp.unlockStage == g_game.currentStage) {
                            g_stageRewardBannerDesc += std::string(" + [ULTIMATE VAULT UNLOCKED: ") + usp.fullTitle + " - BUY FOR " + formatCurrency(usp.coinUnlockCost) + " COINS]";
                            break;
                        }
                    }
                    if (g_game.currentStage == 10) {
                        g_stageRewardBannerDesc += " + [ROYAL MINT STEWARD UNLOCKED!]";
                    } else if (g_game.currentStage == 80) {
                        g_upgrades.unlockGeneral(UnitType::HeroEmpressXuanYu);
                        g_stageRewardBannerDesc += " + [GENERAL RECRUITED (4-20): ALLIED EMPRESS XUAN YU (W/A/S/D)!]";
                    }
                }
                g_stageRewardBannerCol = Color4(0.96f, 0.77f, 0.24f);
            } else if (sRew.kind == StageRewardKind::General) {
                g_upgrades.unlockGeneral(sRew.unitType);
                g_stageRewardBannerTitle = "ACT V GENERAL RECRUITED [W/A/S/D FIELD CONTROL]:";
                g_stageRewardBannerDesc = sRew.title + " - " + sRew.roleDesc;
                g_stageRewardBannerCol = Color4(0.35f, 0.92f, 1.0f);
            } else if (sRew.kind == StageRewardKind::Troop) {
                g_stageRewardBannerTitle = "NEW TROOP UNIT UNLOCKED FOR DEPLOYMENT:";
                g_stageRewardBannerDesc = sRew.title + " - " + sRew.roleDesc;
                g_stageRewardBannerCol = Color4(0.35f, 1.0f, 0.55f);
            } else {
                g_stageRewardBannerTitle = "VANGUARD CITADEL CITATION SECURED:";
                g_stageRewardBannerDesc = sRew.title + " - " + sRew.roleDesc;
                g_stageRewardBannerCol = Color4(0.65f, 0.88f, 1.0f);
            }

            if (!g_game.isSubStageMode && !g_game.isEndlessMode) {
                if (genFed > 0) {
                    std::string lvTxt = (genLvUps > 0) ? (" -> AUTO +" + std::to_string(genLvUps) + " LV!") : " -> GENERALS EXP!";
                    g_stageRewardBannerDesc += " | GENERALS +" + std::to_string(heroExpDrop) + " EXP" + lvTxt;
                }
            }

            UnitType masteredUnit = UnitType::Knight;
            g_stageMasteryBannerText.clear();
            if (g_upgrades.grantStageClearMastery(g_game.currentStage, g_game.activeDifficulty, masteredUnit)) {
                const DifficultyConfig& mastDc = GetDifficultyConfig(g_game.activeDifficulty);
                std::string unitName = "UNIT";
                for (const auto& dcCard : g_game.deck) {
                    if (dcCard.type == masteredUnit) {
                        unitName = dcCard.name;
                        break;
                    }
                }
                if (g_game.currentStage == 1) unitName += " & KNIGHT";
                static const char* kBuffDesc[5] = {
                    "", "+10% ATTACK DAMAGE", "-15% DEPLOYMENT COST", "+25% MAX HEALTH", "+45% ATTACK SPEED"
                };
                int dIdx = std::clamp(static_cast<int>(g_game.activeDifficulty), 0, 4);
                g_stageMasteryBannerText = "[" + std::string(mastDc.name) + " MASTERY] " + unitName + " permanently gained " + std::string(kBuffDesc[dIdx]) + "!";
                if (g_upgrades.hasAllFourMasteryBuffs(masteredUnit)) {
                    g_stageMasteryBannerText += " [4/4 OMNI-MASTERY CROWN UNLOCKED!]";
                }
                g_stageMasteryBannerCol = mastDc.color;
            }
            } // end main vs sub-stage reward branch
            if (!g_game.isSubStageMode && !g_game.isFarmDomainMode && g_game.currentStage == 100 && g_upgrades.isNenePossessed) {
                g_stageRewardBannerTitle = "BITTER VICTORY — NENE STOLEN BY VLADRIK (STAGE 5-20)!";
                g_stageRewardBannerDesc += " + [ALERT: NENE POSSESSED & VANISHED FROM SHOP — RESCUE HER AT STAGE 12-20!]";
                g_stageRewardBannerCol = Color4(1.0f, 0.30f, 0.56f);
            }
            if (!g_game.isSubStageMode && !g_game.isFarmDomainMode && g_game.currentStage == 240 && g_upgrades.isNenePossessed) {
                g_upgrades.isNenePossessed = false;
                g_upgrades.unlockGeneral(UnitType::HeroChronoTraveler);
                g_upgrades.setTroopPurchased(UnitType::HeroChronoTraveler);
                g_stageRewardBannerTitle = "RABBIT-KIN NENE RESCUED FROM EMPEROR VLADRIK (STAGE 12-20)!";
                g_stageRewardBannerDesc += " + [RESCUED AT 12-20: RABBIT-KIN NENE RETURNED TO ROSTER & SHOP!]";
                g_stageRewardBannerCol = Color4(1.0f, 0.55f, 0.85f);
            }
            } // end Farm vs Campaign/Sub-stage branch
            g_game.rewardClaimed = true;
            g_upgrades.saveGame();
            g_game.audio.playGold();
        }

        Renderer3D::setup2DProjection(g_windowWidth, g_windowHeight);
        StageClearLayout scl = ComputeStageClearLayout(g_windowWidth, g_windowHeight);
        float pW = scl.pW, pH = scl.pH;
        float pX = scl.pX, pY = scl.pY;

        std::string stageDisp = "STAGE " + FormatStageCode(g_game.currentStage);

        UIRenderer::drawRect(pX, pY, pW, pH, Color4(0.08f, 0.12f, 0.18f, 0.96f), true, Color4(0.96f, 0.77f, 0.24f, 1.0f));
        if (g_game.isPart1Mode && g_game.activePart1StageIdx >= 0) {
            const Part1StageSpec& psp = GetPart1StageSpec(g_game.activePart1StageIdx);
            std::string p1Hdr = g_game.isPart1StoryClear
                ? ("PART 1 STORY CHAPTER COMPLETE! (" + std::string(psp.code) + ")")
                : ("PART 1 VICTORY! STAGE " + std::string(psp.code) + " (" + std::string(psp.name) + ")");
            UIRenderer::drawString(p1Hdr, pX + 55, pY + 22, 18.5f, Color4(0.38f, 0.96f, 0.90f));
            UIRenderer::drawString(psp.kind == CampaignNodeKind::StoryNode
                ? "Chronicle chapter recorded! Continue onward to the next 3rd-Person Battle."
                : "Your 3rd-Person Vanguard crushed every Rift wave on the field!",
                pX + 65, pY + 52, 11.2f, Color4(0.85f, 0.94f, 1.0f));
        } else if (g_game.isFarmDomainMode) {
            std::string farmTitle = "FARM CLEAR! " + std::string(GetFarmDomainName(g_game.activeFarmDomain)) + " [TIER " + GetRomanNumeral(g_game.activeFarmTier) + "]";
            UIRenderer::drawString(farmTitle, pX + 75, pY + 22, 20.5f, Color4(1.0f, 0.88f, 0.30f));
            UIRenderer::drawString("Resource Trial Conquered! Advance Roman Tier or Repeat Farm.", pX + 95, pY + 52, 11.5f, Color4(0.55f, 0.95f, 1.0f));
        } else if (g_game.currentStage == TOTAL_CAMPAIGN_STAGES) {
            UIRenderer::drawString("ULTIMATE CAMPAIGN VICTORY! SUPREME EMPEROR VANQUISHED", pX + 26, pY + 22, 17.5f, Color4(1.0f, 0.35f, 0.45f));
            UIRenderer::drawString("All 12 Acts (240 Stages) & the 48,000,000 HP Vampire Emperor are Conquered!", pX + 42, pY + 52, 11.2f, Color4(0.95f, 0.88f, 0.95f));
        } else if (g_game.currentStage == 80) {
            UIRenderer::drawString("ACT IV CONQUERED! EMPRESS XUAN YU LIBERATED", pX + 55, pY + 22, 19.0f, Color4(1.0f, 0.85f, 0.2f));
            UIRenderer::drawString("Act V Unsealed: The Vampire Dominion (Stages 5-1 to 5-20) awaits!", pX + 68, pY + 52, 11.5f, Color4(1.0f, 0.65f, 0.75f));
        } else if ((g_game.currentStage % 20) == 0 && g_game.currentStage < TOTAL_CAMPAIGN_STAGES) {
            int clearedAct = GetStageAct(g_game.currentStage);
            UIRenderer::drawString("ACT " + std::to_string(clearedAct) + " CONQUERED! ACT " + std::to_string(clearedAct + 1) + " UNLOCKED", pX + 95, pY + 22, 20.0f, Color4(1.0f, 0.85f, 0.2f));
            UIRenderer::drawString("All 20 fortifications secured! Advance deeper toward Stage 12-20!", pX + 75, pY + 52, 11.5f, Color4(0.9f, 0.85f, 1.0f));
        } else {
            std::string vicTitle = "VICTORY! " + stageDisp + (campMult > 1 ? (" x" + std::to_string(campMult)) : "") + " SECURED";
            UIRenderer::drawString(vicTitle, pX + 125, pY + 22, 22, Color4(0.96f, 0.77f, 0.24f));
            UIRenderer::drawString("Aldric's Castle Wall stood firm against the enemy onslaught!", pX + 110, pY + 52, 11.5f, Color4(0.85f, 0.90f, 0.98f));
        }

        // Silver Coin Vault Ledger Box
        UIRenderer::drawRect(pX + 35, pY + 74, pW - 70, 140, Color4(0.13f, 0.17f, 0.24f, 0.95f), true, Color4(0.3f, 1.0f, 0.45f));
        UIRenderer::drawString("CITADEL COIN LEDGER - DIVIDENDS & VAULT DEPOSITS:", pX + 50, pY + 84, 11.4f, Color4(0.96f, 0.77f, 0.24f));

        // Itemized breakdown: Stipend, Mined Spoils, Bank Interest
        const DifficultyConfig& clearDc = GetDifficultyConfig(g_game.activeDifficulty);
        std::string runTag = (campMult > 1) ? (" x" + std::to_string(campMult) + " RUNS") : "";
        UIRenderer::drawString("War Victory Contract (" + std::string(clearDc.name) + " x" + std::to_string(clearDc.crRewardMult).substr(0, 4) + runTag + "): +" + formatCurrency(stageStipend) + " COINS", pX + 50, pY + 105, 11.4f, clearDc.color);
        UIRenderer::drawString("Citadel Bank Dividend (1.5% Yield): +" + formatCurrency(bankDividends) + " COINS   |   SPOILS: +" + formatCurrency(fieldSpoils), pX + 50, pY + 124, 11.0f, Color4(0.4f, 0.85f, 1.0f));
        UIRenderer::drawRect(pX + 50, pY + 144, pW - 100, 1.5f, Color4(0.96f, 0.77f, 0.24f, 0.4f));

        uint64_t showHeroExp = g_lastClearHeroExpShown;
        uint64_t showHeroCry = g_lastClearHeroCryShown;
        UIRenderer::drawString("Coin Balance: " + formatCurrency(g_upgrades.treasury) + " COINS", pX + 50, pY + 154, 12.6f, Color4(1.0f, 0.92f, 0.35f));
        UIRenderer::drawString("+" + std::to_string(showHeroExp) + " HERO EXP  |  +" + std::to_string(showHeroCry) + " STONES  |  STAMINA: " + std::to_string(g_upgrades.farmStamina) + "/" + std::to_string(g_upgrades.getMaxFarmStamina()),
                               pX + 50, pY + 178, 10.6f, Color4(0.45f, 1.0f, 0.72f));

        // Visual Gacha Loot Card Showcase Strip (GACHA / CITADEL / FORGE Style!)
        float lootBoxY = pY + 220.0f, lootBoxH = 84.0f;
        UIRenderer::drawRect(pX + 35, lootBoxY, pW - 70, lootBoxH, Color4(0.06f, 0.09f, 0.15f, 0.96f), true, Color4(0.42f, 0.88f, 1.0f));
        UIRenderer::drawString("DROPPED LOOT & ITEMS:", pX + 46, lootBoxY + 5.0f, 8.0f, Color4(0.98f, 0.88f, 0.38f));
        {
            float cardSz = 56.0f, cGap = 6.0f;
            int maxCards = std::max(1, (int)((pW - 92.0f) / (cardSz + cGap)));
            int showCnt = std::min(maxCards, (int)g_stageVisualDrops.size());
            float rowStartX = pX + (pW - ((float)showCnt * cardSz + (float)std::max(0, showCnt - 1) * cGap)) * 0.5f;
            for (int ci = 0; ci < showCnt; ci++) {
                const auto& lc = g_stageVisualDrops[ci];
                DrawGachaDropSquareCard(lc.iconId, rowStartX + (float)ci * (cardSz + cGap), lootBoxY + 21.0f, cardSz, lc.qtyTag, lc.shortLbl, lc.color);
            }
        }

        UIRenderer::drawRect(pX + 35, pY + 312, pW - 70, g_stageMasteryBannerText.empty() ? 56.0f : 68.0f, Color4(0.08f, 0.14f, 0.22f, 0.96f), true, g_stageRewardBannerCol);
        UIRenderer::drawString(g_stageRewardBannerTitle, pX + 48, pY + 318, 10.8f, g_stageRewardBannerCol);
        UIRenderer::drawString(g_stageRewardBannerDesc, pX + 48, pY + 337, 10.4f, Color4(1, 1, 1));
        if (!g_stageMasteryBannerText.empty()) {
            UIRenderer::drawString(g_stageMasteryBannerText, pX + 48, pY + 358, 10.0f, g_stageMasteryBannerCol);
        }

        // Stage Clear Navigation Buttons:
        // Left = Return to Main Menu | Center = Return to Campaign Map | Right = Next Stage (-> pointing right)
        {
            float mx = (float)g_mouseX, my = (float)g_mouseY;
            bool inRow = (my >= scl.btnY && my <= scl.btnY + scl.btnH);
            bool hovMenu     = inRow && (mx >= scl.menuBtnX     && mx <= scl.menuBtnX     + scl.btnW);
            bool hovCampaign = inRow && (mx >= scl.campaignBtnX && mx <= scl.campaignBtnX + scl.btnW);
            bool hovNext     = inRow && (mx >= scl.nextBtnX     && mx <= scl.nextBtnX     + scl.btnW);

            // 1. LEFT: Return to Main Menu (with Left Arrow icon)
            Color4 menuBg = hovMenu ? Color4(0.38f, 0.16f, 0.20f, 0.98f) : Color4(0.24f, 0.11f, 0.15f, 0.95f);
            Color4 menuBd = hovMenu ? Color4(1.00f, 0.48f, 0.52f, 1.00f) : Color4(0.75f, 0.34f, 0.38f, 0.92f);
            UIRenderer::drawRect(scl.menuBtnX, scl.btnY, scl.btnW, scl.btnH, menuBg, true, menuBd);
            {
                float cy = scl.btnY + scl.btnH * 0.5f;
                float ax = scl.menuBtnX + 16.0f;
                glDisable(GL_TEXTURE_2D);
                glColor4f(1.0f, 0.76f, 0.76f, 1.0f);
                glBegin(GL_TRIANGLES);
                glVertex2f(ax, cy);
                glVertex2f(ax + 10.0f, cy - 6.0f);
                glVertex2f(ax + 10.0f, cy + 6.0f);
                glEnd();
                UIRenderer::drawRect(ax + 9.0f, cy - 2.0f, 10.0f, 4.0f, Color4(1.0f, 0.76f, 0.76f));
            }
            UIRenderer::drawString("MAIN MENU", scl.menuBtnX + 46.0f, scl.btnY + 15.0f, 12.2f, Color4(1.0f, 0.92f, 0.92f));

            // 2. CENTER: Return to Campaign Map
            Color4 campBg = hovCampaign ? Color4(0.18f, 0.28f, 0.46f, 0.98f) : Color4(0.12f, 0.19f, 0.32f, 0.95f);
            Color4 campBd = hovCampaign ? Color4(0.45f, 0.85f, 1.00f, 1.00f) : Color4(0.32f, 0.62f, 0.88f, 0.92f);
            UIRenderer::drawRect(scl.campaignBtnX, scl.btnY, scl.btnW, scl.btnH, campBg, true, campBd);
            UIRenderer::drawString("CAMPAIGN MAP", scl.campaignBtnX + 36.0f, scl.btnY + 15.0f, 12.2f, Color4(0.88f, 0.96f, 1.0f));

            // 3. RIGHT: Next Stage / Next Act / Replay (Prominent Right-Pointing Arrow)
            std::string nextLbl = "REPLAY STAGE";
            bool isActJump = false;
            if (g_game.isFarmDomainMode) {
                if (g_game.activeFarmDomain == FarmDomainType::Boss) {
                    nextLbl = scl.hasNextFarmTier
                        ? ("NEXT: RAID " + std::string(GetRaidBossSpec(scl.nextFarmTier).rankRoman))
                        : ("REPLAY RAID " + std::string(GetRaidBossSpec(g_game.activeRaidBossIdx).rankRoman));
                } else {
                    nextLbl = scl.hasNextFarmTier
                        ? ("NEXT: TIER " + std::string(GetRomanNumeral(scl.nextFarmTier)))
                        : ("REPLAY TIER " + std::string(GetRomanNumeral(g_game.activeFarmTier)));
                }
            } else if (scl.hasNextPart1Stage) {
                isActJump = (scl.nextPart1StageIdx == 0);
                const Part1StageSpec& nsp = GetPart1StageSpec(scl.nextPart1StageIdx);
                nextLbl = (scl.nextPart1StageIdx == 0)
                    ? "PART 1 (1-1)"
                    : ("NEXT: P1 " + std::string(nsp.code));
            } else if (g_game.isPart1Mode) {
                nextLbl = "REPLAY P1 " + std::string(GetPart1StageSpec(std::max(0, g_game.activePart1StageIdx)).code);
            } else if (scl.hasNextMainStage) {
                int next1Based = scl.nextMainStageIdx + 1;
                if ((g_game.currentStage % 20) == 0) {
                    isActJump = true;
                    nextLbl = "ACT " + std::to_string(GetStageAct(next1Based)) + " (" + FormatStageCode(next1Based) + ")";
                } else {
                    nextLbl = "NEXT: " + FormatStageCode(next1Based);
                }
            } else if (scl.hasNextSubStage) {
                nextLbl = "NEXT: " + CampaignMapView::getSubStageCode(scl.nextSubStageIdx);
            }
            Color4 nextBg = isActJump
                ? (hovNext ? Color4(0.48f, 0.16f, 0.56f, 0.98f) : Color4(0.34f, 0.11f, 0.42f, 0.96f))
                : (hovNext ? Color4(0.14f, 0.48f, 0.26f, 0.98f) : Color4(0.09f, 0.35f, 0.19f, 0.96f));
            Color4 nextBd = isActJump
                ? Color4(1.0f, 0.86f, 0.25f, 1.0f)
                : (hovNext ? Color4(0.42f, 1.0f, 0.58f, 1.0f) : Color4(0.28f, 0.92f, 0.46f, 0.95f));
            UIRenderer::drawRect(scl.nextBtnX, scl.btnY, scl.btnW, scl.btnH, nextBg, true, nextBd);
            UIRenderer::drawString(nextLbl, scl.nextBtnX + 20.0f, scl.btnY + 15.0f, 12.4f, isActJump ? Color4(1.0f, 0.95f, 0.35f) : Color4(0.86f, 1.0f, 0.90f));
            {
                // Right-pointing arrow icon (->) anchored on the right edge of the button
                float cy = scl.btnY + scl.btnH * 0.5f;
                float tipX = scl.nextBtnX + scl.btnW - 16.0f;
                Color4 arrCol = isActJump ? Color4(1.0f, 0.92f, 0.28f) : Color4(0.42f, 1.0f, 0.58f);
                UIRenderer::drawRect(tipX - 22.0f, cy - 2.2f, 12.0f, 4.4f, arrCol);
                glDisable(GL_TEXTURE_2D);
                glColor4f(arrCol.r, arrCol.g, arrCol.b, 1.0f);
                glBegin(GL_TRIANGLES);
                glVertex2f(tipX, cy);
                glVertex2f(tipX - 11.0f, cy - 7.0f);
                glVertex2f(tipX - 11.0f, cy + 7.0f);
                glEnd();
            }
        }

    } else if (g_currentScreen == GameScreen::GameOver) {
        // --- 7. GAME OVER OVERLAY ---
        Renderer3D::setup2DProjection(g_windowWidth, g_windowHeight);
        float pW = 540.0f, pH = (g_game.isFarmDomainMode && g_game.farmStaminaRefunded) ? 268.0f : 240.0f;
        float pX = g_windowWidth * 0.5f - pW * 0.5f;
        float pY = g_windowHeight * 0.5f - pH * 0.5f;

        UIRenderer::drawRect(pX, pY, pW, pH, Color4(0.18f, 0.08f, 0.08f, 0.96f), true, Color4(0.9f, 0.2f, 0.2f));
        UIRenderer::drawString("THE CASTLE HAS FALLEN!", pX + 135, pY + 35, 20, Color4(0.95f, 0.2f, 0.2f));
        UIRenderer::drawString("The undead hordes have breached Aldric's Fortress.", pX + 105, pY + 85, 12, Color4(1, 1, 1));
        if (g_game.isFarmDomainMode && g_game.farmStaminaRefunded) {
            UIRenderer::drawRect(pX + 34, pY + 114, pW - 68, 34, Color4(0.08f, 0.24f, 0.14f, 0.95f), true, Color4(0.32f, 0.96f, 0.54f));
            UIRenderer::drawString("STAMINA REFUNDED: +" + std::to_string(g_game.lastRefundedFarmStamina) + "  (NOW: " + std::to_string(g_upgrades.farmStamina) + "/" + std::to_string(g_upgrades.getMaxFarmStamina()) + " | RES: " + std::to_string(g_upgrades.farmReserveStamina) + ")",
                                   pX + 52, pY + 125, 11.2f, Color4(0.45f, 1.0f, 0.62f));
            UIRenderer::drawString("Upgrade your forces in the Shop and try again!", pX + 68, pY + 165, 11, Color4(0.96f, 0.77f, 0.24f));
            UIRenderer::drawString("CLICK ANYWHERE TO RETURN TO RESOURCE STAGE / RAID", pX + 86, pY + 212, 12, Color4(1, 0.85f, 0.2f));
        } else {
            UIRenderer::drawString("Upgrade your forces in the Royal Armory and try again!", pX + 95, pY + 115, 11, Color4(0.96f, 0.77f, 0.24f));
            UIRenderer::drawString("CLICK ANYWHERE TO RETURN TO MAIN MENU", pX + 115, pY + 175, 12, Color4(1, 0.85f, 0.2f));
        }
    }

    // Non-intrusive Subtle Timed Auto-Save Confirmation Badge
    if (g_autoSaveToastTimer > 0.0f) {
        Renderer3D::setup2DProjection(g_windowWidth, g_windowHeight);
        float a = std::clamp(g_autoSaveToastTimer / 0.6f, 0.0f, 1.0f);
        float tw = 240.0f, th = 26.0f;
        float tx = (float)g_windowWidth - tw - 16.0f;
        float ty = (g_currentScreen == GameScreen::Battlefield) ? 54.0f : ((float)g_windowHeight - 40.0f);
        UIRenderer::drawRect(tx, ty, tw, th, Color4(0.06f, 0.18f, 0.12f, 0.90f * a), true, Color4(0.35f, 0.95f, 0.55f, 0.92f * a));
        UIRenderer::drawString("AUTO-SAVED [" + g_upgrades.formatPlayTime() + "]", tx + 14.0f, ty + 6.0f, 10.5f, Color4(0.45f, 1.0f, 0.62f, a));
    }

    // Custom Multi-Mode In-Game Medieval Tactical Cursor Overlay
    bool hideCustomForSniperLock = (g_currentScreen == GameScreen::MinigameSniperDrill && g_sniperMouseLockedActive);
    if (g_mouseInsideClient && !hideCustomForSniperLock && g_mouseX >= 0 && g_mouseY >= 0) {
        Renderer3D::setup2DProjection(g_windowWidth, g_windowHeight);
        glDisable(GL_TEXTURE_2D);
        glDisable(GL_SCISSOR_TEST);
        float cx = (float)g_mouseX;
        float cy = (float)g_mouseY;
        bool pressed = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
        float sc = pressed ? 0.86f : 1.0f;

        bool isMinigameAim = (g_currentScreen == GameScreen::MinigameBarrelRoll || g_currentScreen == GameScreen::MinigameSniperDrill);
        bool isBattleDeploy = (g_currentScreen == GameScreen::Battlefield && g_game.selectedCardIndex >= 0 && !g_battlePauseMenuOpen);

        if (isMinigameAim) {
            // Crimson Tactical Crosshair Reticle
            float r = 11.0f * sc;
            glColor4f(1.0f, 0.28f, 0.30f, 0.95f);
            glLineWidth(2.0f);
            glBegin(GL_LINE_LOOP);
            for (int i = 0; i < 24; i++) {
                float a = 6.28318f * (float)i / 24.0f;
                glVertex2f(cx + std::cos(a) * r, cy + std::sin(a) * r);
            }
            glEnd();
            glBegin(GL_LINES);
            glVertex2f(cx - r * 1.45f, cy); glVertex2f(cx - r * 0.45f, cy);
            glVertex2f(cx + r * 0.45f, cy); glVertex2f(cx + r * 1.45f, cy);
            glVertex2f(cx, cy - r * 1.45f); glVertex2f(cx, cy - r * 0.45f);
            glVertex2f(cx, cy + r * 0.45f); glVertex2f(cx, cy + r * 1.45f);
            glEnd();
            glColor4f(1.0f, 0.90f, 0.32f, 1.0f);
            UIRenderer::drawRect(cx - 1.5f, cy - 1.5f, 3.0f, 3.0f, Color4(1.0f, 0.90f, 0.32f));
        } else {
            // Medieval Heraldic Gauntlet-Spearhead Pointer (Gold in UI, Emerald Sword in Battle Deploy)
            Color4 outerRim = isBattleDeploy ? Color4(0.32f, 1.0f, 0.56f, 0.98f) : Color4(1.0f, 0.84f, 0.28f, 0.98f);
            Color4 bladeFill = isBattleDeploy ? Color4(0.08f, 0.36f, 0.22f, 0.96f) : Color4(0.10f, 0.14f, 0.24f, 0.96f);
            Color4 tipGlow = isBattleDeploy ? Color4(0.65f, 1.0f, 0.82f, 0.95f) : Color4(0.45f, 0.94f, 1.0f, 0.95f);

            if (isBattleDeploy) {
                float pRad = (13.0f + 2.5f * std::sin(g_globalTime * 6.0f)) * sc;
                glColor4f(0.32f, 1.0f, 0.56f, 0.45f);
                glLineWidth(1.6f);
                glBegin(GL_LINE_LOOP);
                for (int i = 0; i < 20; i++) {
                    float a = 6.28318f * (float)i / 20.0f;
                    glVertex2f(cx + std::cos(a) * pRad, cy + std::sin(a) * pRad);
                }
                glEnd();
            }

            // Drop shadow
            glColor4f(0.0f, 0.0f, 0.0f, 0.55f);
            glBegin(GL_POLYGON);
            glVertex2f(cx + 2.0f, cy + 2.0f);
            glVertex2f(cx + 2.0f + 16.0f * sc, cy + 2.0f + 11.5f * sc);
            glVertex2f(cx + 2.0f + 9.2f * sc,  cy + 2.0f + 12.2f * sc);
            glVertex2f(cx + 2.0f + 13.0f * sc, cy + 2.0f + 20.5f * sc);
            glVertex2f(cx + 2.0f + 8.5f * sc,  cy + 2.0f + 22.0f * sc);
            glVertex2f(cx + 2.0f + 5.0f * sc,  cy + 2.0f + 14.0f * sc);
            glVertex2f(cx + 2.0f + 0.5f * sc,  cy + 2.0f + 18.0f * sc);
            glEnd();

            // Main obsidian spearhead body
            glColor4f(bladeFill.r, bladeFill.g, bladeFill.b, bladeFill.a);
            glBegin(GL_POLYGON);
            glVertex2f(cx, cy);
            glVertex2f(cx + 16.0f * sc, cy + 11.5f * sc);
            glVertex2f(cx + 9.2f * sc,  cy + 12.2f * sc);
            glVertex2f(cx + 13.0f * sc, cy + 20.5f * sc);
            glVertex2f(cx + 8.5f * sc,  cy + 22.0f * sc);
            glVertex2f(cx + 5.0f * sc,  cy + 14.0f * sc);
            glVertex2f(cx + 0.5f * sc,  cy + 18.0f * sc);
            glEnd();

            // Metallic gold/emerald outer rim
            glColor4f(outerRim.r, outerRim.g, outerRim.b, outerRim.a);
            glLineWidth(2.0f);
            glBegin(GL_LINE_LOOP);
            glVertex2f(cx, cy);
            glVertex2f(cx + 16.0f * sc, cy + 11.5f * sc);
            glVertex2f(cx + 9.2f * sc,  cy + 12.2f * sc);
            glVertex2f(cx + 13.0f * sc, cy + 20.5f * sc);
            glVertex2f(cx + 8.5f * sc,  cy + 22.0f * sc);
            glVertex2f(cx + 5.0f * sc,  cy + 14.0f * sc);
            glVertex2f(cx + 0.5f * sc,  cy + 18.0f * sc);
            glEnd();

            // Inner glowing runic ridge & bright pinpoint tip
            glColor4f(tipGlow.r, tipGlow.g, tipGlow.b, tipGlow.a);
            glLineWidth(1.5f);
            glBegin(GL_LINES);
            glVertex2f(cx + 2.0f * sc, cy + 2.0f * sc);
            glVertex2f(cx + 8.2f * sc, cy + 13.5f * sc);
            glEnd();
            UIRenderer::drawRect(cx - 1.2f, cy - 1.2f, 2.8f, 2.8f, Color4(1.0f, 0.98f, 0.85f));
        }
        glLineWidth(1.0f);
    }
}
