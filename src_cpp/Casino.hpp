#pragma once

#include "Common.hpp"
#include "UI.hpp"
#include "Models.hpp"
#include "Audio.hpp"
#include "UpgradeManager.hpp"
#include "CoopManager.hpp"
#include <string>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <cmath>

namespace MedievalTD {

enum class CasinoGame {
    Slots,
    Blackjack,
    Roulette,
    Craps,
    Crash,
    LiarPoker
};

// Playing card structure for Blackjack & Liar's Poker
struct PlayingCard {
    int rank; // 0 = Joker (Wild), 1 = Ace, 2-10, 11 = Jack, 12 = Queen, 13 = King
    int suit; // 0 = Spades, 1 = Hearts, 2 = Diamonds, 3 = Clubs
    bool isFaceUp;

    int getValue() const {
        if (rank == 0) return 10;
        if (rank == 1) return 11;
        if (rank >= 10) return 10;
        return rank;
    }

    std::string getRankString() const {
        if (rank == 0) return "JK";
        if (rank == 1) return "A";
        if (rank == 11) return "J";
        if (rank == 12) return "Q";
        if (rank == 13) return "K";
        return std::to_string(rank);
    }

    std::string getSuitString() const {
        switch (suit) {
            case 0: return "S";
            case 1: return "H";
            case 2: return "D";
            default: return "C";
        }
    }

    bool isRed() const {
        return (suit == 1 || suit == 2);
    }
};

class CasinoView {
public:
    enum class MenuAction {
        None,
        BackToMainMenu
    };

    CasinoGame currentGame = CasinoGame::Slots;
    int currentBet = 50;

    // Session Ledger
    int sessionPnL = 0;
    int totalWagered = 0;
    int totalWon = 0;
    int gamesPlayed = 0;
    int gamesWon = 0;
    int biggestWin = 0;

    // --- 1. LAS VEGAS 3-REEL SLOTS STATE ---
    bool isSlotsSpinning = false;
    float slotsSpinTimer = 0.0f;
    float slotsTotalDuration = 1.45f;
    bool reelLocked[3] = { true, true, true };
    float reelScroll[3] = { 0.0f, 0.0f, 0.0f };
    float leverPullAnim = 0.0f;
    int reel[3] = { 0, 0, 0 }; // 0=777Crown, 1=Diamond, 2=Swords, 3=GoldBar, 4=Cherries, 5=Skull
    std::string lastSlotResult = "Select Poker Chips below and pull the Slot Lever!";
    Color4 resultColor = Color4(1.0f, 0.88f, 0.25f);

    // --- 2. LAS VEGAS BLACKJACK STATE ---
    enum class BJState {
        Betting,
        PlayerTurn,
        DealerTurn,
        RoundOver
    };
    BJState bjState = BJState::Betting;
    std::vector<PlayingCard> playerHand;
    std::vector<PlayingCard> dealerHand;
    int bjBet = 50;
    bool bjHasInsurance = false;
    bool bjDidSplitBonus = false;
    std::string bjMessage = "Place chips on the felt circle and click DEAL CARDS!";
    Color4 bjMsgColor = Color4(1.0f, 0.88f, 0.25f);

    // --- 3. EUROPEAN ROULETTE STATE ---
    enum class RouletteBetType {
        Red,
        Black,
        Even,
        Odd,
        Low,       // 1-18
        High,      // 19-36
        Dozen1,    // 1-12
        Dozen2,    // 13-24
        Dozen3,    // 25-36
        Straight   // Single exact number (0..36)
    };
    RouletteBetType rouletteBet = RouletteBetType::Red;
    int rouletteStraightNumber = 7;
    bool isRouletteSpinning = false;
    float rouletteSpinTimer = 0.0f;
    float rouletteSpinDuration = 2.10f;
    float rouletteWheelAngle = 0.0f;
    float rouletteBallAngle = 0.0f;
    float rouletteBallRadius = 86.0f;
    int rouletteTargetPocket = 0;
    int lastRouletteNum = 7;
    std::vector<int> rouletteHistory = { 7, 32, 0, 14, 21, 8 };
    std::string lastRouletteResult = "Click any number (0-36) or outside box on the felt, then SPIN!";
    Color4 rouletteResultColor = Color4(1.0f, 0.88f, 0.25f);

    // --- 4. LAS VEGAS CRAPS STATE (WITH POINT PUCK) ---
    enum class CrapsBetType {
        PassLine,
        Over7,
        Under7,
        Exact7,
        SnakeEyes, // 1+1
        Boxcars    // 6+6
    };
    CrapsBetType crapsBet = CrapsBetType::PassLine;
    bool isDiceRolling = false;
    float diceRollTimer = 0.0f;
    int dice[2] = { 4, 3 };
    float diceSpinAngle[2] = { 0.0f, 0.0f };
    int crapsPoint = 0; // 0 = OFF (Come-out roll), 4/5/6/8/9/10 = ON Point established!
    std::string lastCrapsResult = "Puck OFF (Come-Out): 7 or 11 wins Pass Line, 4-10 sets Point!";
    Color4 crapsResultColor = Color4(1.0f, 0.88f, 0.25f);

    // --- 5. TREBUCHET CRASH STATE ---
    enum class CrashState {
        Waiting,
        Flying,
        CashedOut,
        Crashed
    };
    CrashState crashState = CrashState::Waiting;
    float crashMultiplier = 1.00f;
    float crashPoint = 2.00f;
    float crashElapsed = 0.0f;
    int crashBet = 50;
    int crashCashoutPayout = 0;
    std::vector<float> crashCurve;
    std::vector<float> crashHistory = { 21.40f, 18.85f, 1.04f, 24.10f };
    std::string crashMessage = "Place wager & LAUNCH! Cash out before the counterweight snaps!";
    Color4 crashMsgColor = Color4(1.0f, 0.88f, 0.25f);

    // --- 6. ROYAL CARDS TABLE (2-8 PLAYER REALISTIC 1/52 DECK + MULTIPLAYER ROOMS) ---
    struct RoyalSetWinCheck {
        bool valid = false;
        bool isStraight = false;
        bool sameSuitOrColor = false;
        int bonusCopies = 0;
        float mult = 1.0f;
        std::vector<int> usedIndices; // Indices in player hand (or -1 for steal card)
        std::string title;
    };

    struct FlyingCardAnim {
        float elapsed = 0.0f;
        float duration = 0.16f;
        int fromSeat = -1; // -1 = center deck
        int toSeat = 0;    // -1 = center
        PlayingCard card{};
        bool faceUp = false;
        bool isDiscard = false;
    };

    enum class LiarState {
        Betting,
        Dealing,
        Playing,
        StealWindow,
        RoundOver
    };
    static constexpr int MAX_CARD_SEATS = 8;
    LiarState liarState = LiarState::Betting;
    int liarRound = 1; // Match turn / hand counter
    int liarBet = 50;
    int cardPlayerCount = 4;    // 2..8 players (default 4P)
    int cardDeckCountUsed = 1;  // 1x52 cards for 2..4P, 2x52 (104) cards for 5..8P
    int cardLocalSeat = 0;      // Perspective seat rendered at bottom (Host=0, Guest=assignedSlot)
    int liarCurrentTurn = 0;
    int liarLastActor = -1;
    int liarStealFromSeat = -1;
    int cardStealPendingMask = 0;
    int liarBonusRank = 12; // 1..13 Bonus card rank
    int liarBonusSuit = 1;  // Display suit for Bonus card
    float liarPhaseTimer = 0.0f;
    float cardSyncTimer = 0.0f;
    bool bjDirtyHouse = false;

    int selectedCardIdx = -1;   // 2-click safety: 1st click lifts card, 2nd click discards
    int cardDealTargetPerSeat = 7;
    int cardDealCurrentSeat = 0;
    int cardDealCardsGiven = 0;
    float cardDealTimer = 0.0f;
    std::vector<FlyingCardAnim> flyingCards;

    std::string cardRoomCodeInput;
    bool cardRoomCodeFocused = false;
    bool guestAnteCharged = false;
    bool guestSettledRound = false;

    std::string liarMessage = "Royal Cards Table! Build 3-of-a-Kind or 3-4 Card Straight (Same Suit = 2X)!";
    Color4 liarMsgColor = Color4(1.0f, 0.88f, 0.25f);
    std::string liarOpponentBanter = "Fair 1/52 shuffled deck(s): 2-3P deal more cards; 5-8P use 2 decks! Click 1x to lift, 2x to discard!";
    bool cardSeatIsHuman[MAX_CARD_SEATS] = { true, false, false, false, false, false, false, false };
    std::string cardSeatNames[MAX_CARD_SEATS] = { "YOU", "SLY PETE", "ONE-EYED JACK", "CROOKED VANCE", "DUCHESS VERA", "BARON KNOX", "LADY MARA", "COUNT REX" };
    std::string liarSeatAction[MAX_CARD_SEATS] = { "READY", "READY", "READY", "READY", "READY", "READY", "READY", "READY" };
    int liarMatchPoints[MAX_CARD_SEATS] = { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000 };
    int liarStartPoints[MAX_CARD_SEATS] = { 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000 };
    int cardWinCount[MAX_CARD_SEATS] = { 0, 0, 0, 0, 0, 0, 0, 0 };

    std::vector<PlayingCard> cardDeck;
    std::vector<PlayingCard> cardHands[MAX_CARD_SEATS];
    std::vector<PlayingCard> cardDiscards[MAX_CARD_SEATS];
    PlayingCard cardLastDiscard{};
    bool cardHasLastDiscard = false;
    RoyalSetWinCheck playerSelfWin{};
    RoyalSetWinCheck playerStealWin{};

    // --- CASINO VIP HOSTESS (CasinoNene.vrm): FULL 6-GAME GUIDE + BUST OBSERVER ---
    // Mandatory first-visit guide steps (0..13) covering ALL 6 Casino games:
    //  0: Welcome -> [NEXT >]
    //  1: Pick Wager Chip -> click bottom chip
    //  2: 1/6 SLOTS -> click [PULL LEVER!]
    //  3: Tab -> click [BLACKJACK]
    //  4: 2/6 BLACKJACK -> click [DEAL CARDS]
    //  5: Tab -> click [ROULETTE]
    //  6: 3/6 ROULETTE -> click [SPIN ROULETTE]
    //  7: Tab -> click [CRAPS DICE]
    //  8: 4/6 CRAPS DICE -> click [ROLL DICE!]
    //  9: Tab -> click [TREBUCHET]
    // 10: 5/6 TREBUCHET CRASH -> [LAUNCH] then [CASH OUT]
    // 11: Tab -> click [LIAR'S POKER]
    // 12: 6/6 LIAR'S POKER -> click [START 4P MATCH]
    // 13: Final Lucky-3 Rule -> click [FINISH!] (enters permanent chest-up observer mode)
    bool showGuide = false;
    bool isTutorialForced = false;
    bool tutorialWaitingSlots = false;
    bool tutorialWaitingRoulette = false;
    bool tutorialWaitingCraps = false;
    bool tutorialWaitingCrashCashout = false;
    int  guideStep = 0;
    float guideAnimTime = 0.0f;
    float hostessObsReactTimer = 0.0f;
    int   hostessObsMood = 0; // 0=observing, 1=impressed/win, -1=sympathetic/loss
    int   hostessObsLossVariant = 0; // 0..14 -> 15 distinct sad/sympathetic loss expressions!

    static constexpr int GUIDE_TOTAL_STEPS = 14;
    static constexpr int HOSTESS_LOSS_EXPR_COUNT = 15;

    static void getObserverRect(int screenH, float& outX, float& outY, float& outW, float& outH) {
        outW = 216.0f; // 1.5x larger than original 144x158 chest-up observer frame!
        outH = 237.0f;
        outX = 14.0f;
        outY = std::max(148.0f, (float)screenH - 88.0f - outH);
    }

    void triggerHostessWin() {
        hostessObsMood = 1;
        hostessObsReactTimer = 3.0f;
    }

    void triggerHostessLoss() {
        hostessObsMood = -1;
        hostessObsReactTimer = 3.8f;
        // Cycle cleanly across all 15 distinct sad expressions without repeating the previous one
        hostessObsLossVariant = (hostessObsLossVariant + 1 + (rand() % (HOSTESS_LOSS_EXPR_COUNT - 1))) % HOSTESS_LOSS_EXPR_COUNT;
    }

    bool isTutorialLocked() const {
        return showGuide && isTutorialForced;
    }

    void onEnter(UpgradeManager& upgrades) {
        guideAnimTime = 0.0f;
        tutorialWaitingSlots = false;
        tutorialWaitingRoulette = false;
        tutorialWaitingCraps = false;
        tutorialWaitingCrashCashout = false;
        if (!upgrades.hasSeenCasinoGuide) {
            currentGame = CasinoGame::Slots;
            showGuide = true;
            isTutorialForced = true;
            guideStep = 0;
            if (upgrades.treasury < 100) {
                upgrades.treasury += 200;
                upgrades.saveGame();
            }
            setBet(static_cast<int>(std::min<int64_t>(100LL, std::max<int64_t>(10LL, upgrades.treasury))), upgrades.treasury);
        } else {
            showGuide = false;
            isTutorialForced = false;
        }
    }

    static void dismissGuideAndSave(bool& showFlag, bool& forcedFlag, UpgradeManager& upgrades) {
        showFlag = false;
        forcedFlag = false;
        if (!upgrades.hasSeenCasinoGuide) {
            upgrades.hasSeenCasinoGuide = true;
            upgrades.saveGame();
        }
    }

    CasinoView() {
        std::srand((unsigned int)std::time(nullptr));
    }

    static const int* GetEuroWheelOrder() {
        static const int kOrder[37] = {
            0, 32, 15, 19, 4, 21, 2, 25, 17, 34, 6, 27, 13, 36, 11, 30, 8, 23, 10,
            5, 24, 16, 33, 1, 20, 14, 31, 9, 22, 18, 29, 7, 28, 12, 35, 3, 26
        };
        return kOrder;
    }

    static int FindEuroPocket(int num) {
        const int* ord = GetEuroWheelOrder();
        for (int i = 0; i < 37; ++i) if (ord[i] == num) return i;
        return 0;
    }

    void setBet(int amount, int64_t treasury) {
        if (amount <= 0) amount = 10;
        currentBet = static_cast<int>(std::min<int64_t>({ static_cast<int64_t>(amount), std::max<int64_t>(10LL, treasury), 5000LL }));
    }

    void adjustBet(int delta, int64_t treasury) {
        setBet(currentBet + delta, treasury);
    }

    void update(float dt, UpgradeManager& upgrades, SoundSynthesizer& audio, CoopManager* coop = nullptr) {
        guideAnimTime += dt;
        if (hostessObsReactTimer > 0.0f) hostessObsReactTimer = std::max(0.0f, hostessObsReactTimer - dt);
        if (leverPullAnim > 0.0f) leverPullAnim = std::max(0.0f, leverPullAnim - dt * 2.8f);

        // 1. Staggered Las Vegas 3-Reel Slots Animation
        if (isSlotsSpinning) {
            slotsSpinTimer -= dt;
            float elapsed = slotsTotalDuration - slotsSpinTimer;
            for (int r = 0; r < 3; ++r) {
                float stopAt = 0.55f + (float)r * 0.42f; // Reel 0 @ 0.55s, Reel 1 @ 0.97s, Reel 2 @ 1.39s
                if (elapsed < stopAt) {
                    reelScroll[r] += dt * (18.0f - (float)r * 1.5f);
                    if (reelScroll[r] >= 1.0f) {
                        reelScroll[r] -= 1.0f;
                        reel[r] = (reel[r] + 1) % 6;
                    }
                } else if (!reelLocked[r]) {
                    reelLocked[r] = true;
                    reelScroll[r] = 0.0f;
                    audio.playChip();
                }
            }
            if (slotsSpinTimer <= 0.0f) {
                isSlotsSpinning = false;
                reelLocked[0] = reelLocked[1] = reelLocked[2] = true;
                reelScroll[0] = reelScroll[1] = reelScroll[2] = 0.0f;
                int prevWon = gamesWon;
                finalizeSlots(upgrades, audio);
                if (gamesWon > prevWon) triggerHostessWin();
                else triggerHostessLoss();
                if (tutorialWaitingSlots) {
                    tutorialWaitingSlots = false;
                    if (showGuide && guideStep == 2) {
                        guideStep = 3; // Advance mandatory tutorial to Blackjack Tab!
                    }
                }
            }
        }

        // 2. Smooth Decelerating European Roulette Wheel & Counter-Spinning Ball
        if (isRouletteSpinning) {
            rouletteSpinTimer -= dt;
            float prog = std::clamp(1.0f - rouletteSpinTimer / rouletteSpinDuration, 0.0f, 1.0f);
            float ease = 1.0f - std::pow(1.0f - prog, 3.0f);
            rouletteWheelAngle += dt * (360.0f * (1.0f - prog * 0.72f));
            float targetPocketRad = ((float)rouletteTargetPocket / 37.0f) * 6.2831853f;
            float wheelRad = rouletteWheelAngle * 3.1415926f / 180.0f;
            if (prog < 0.72f) {
                float ballSpeed = 14.0f * (1.0f - prog);
                rouletteBallAngle -= dt * ballSpeed;
                rouletteBallRadius = 92.0f - 18.0f * (prog / 0.72f);
            } else {
                float dropU = (prog - 0.72f) / 0.28f;
                float pocketWorld = wheelRad + targetPocketRad;
                rouletteBallAngle = rouletteBallAngle + (pocketWorld - rouletteBallAngle) * std::min(1.0f, dt * 12.0f + dropU * 0.25f);
                rouletteBallRadius = 74.0f - dropU * 14.0f + std::sin(dropU * 9.42f) * (1.0f - dropU) * 4.0f;
            }
            (void)ease;
            if (rouletteSpinTimer <= 0.0f) {
                isRouletteSpinning = false;
                int prevWon = gamesWon;
                finalizeRoulette(upgrades, audio);
                if (gamesWon > prevWon) triggerHostessWin();
                else triggerHostessLoss();
                if (tutorialWaitingRoulette) {
                    tutorialWaitingRoulette = false;
                    if (showGuide && guideStep == 6) {
                        guideStep = 7; // Advance mandatory tutorial to Craps Tab!
                    }
                }
            }
        }

        // 3. Tumbling Casino Craps Dice Animation
        if (isDiceRolling) {
            diceRollTimer -= dt;
            diceSpinAngle[0] += dt * 780.0f;
            diceSpinAngle[1] -= dt * 690.0f;
            dice[0] = 1 + rand() % 6;
            dice[1] = 1 + rand() % 6;
            if (diceRollTimer <= 0.0f) {
                isDiceRolling = false;
                diceSpinAngle[0] = diceSpinAngle[1] = 0.0f;
                int prevWon = gamesWon;
                finalizeCraps(upgrades, audio);
                if (gamesWon > prevWon) triggerHostessWin();
                else if (crapsResultColor.r > 0.85f && crapsResultColor.g < 0.45f) triggerHostessLoss();
                if (tutorialWaitingCraps) {
                    tutorialWaitingCraps = false;
                    if (showGuide && guideStep == 8) {
                        guideStep = 9; // Advance mandatory tutorial to Trebuchet Tab!
                    }
                }
            }
        }

        // 4. Trebuchet Crash Progression
        if (crashState == CrashState::Flying) {
            crashElapsed += dt;
            crashMultiplier = 1.00f + std::pow(crashElapsed * 0.75f, 1.85f);
            if (crashCurve.empty() || (crashElapsed - (float)crashCurve.size() * 0.05f) >= 0.05f) {
                crashCurve.push_back(crashMultiplier);
            }

            if (crashMultiplier >= crashPoint) {
                crashMultiplier = crashPoint;
                crashState = CrashState::Crashed;
                sessionPnL -= crashBet;
                triggerHostessLoss();
                crashHistory.insert(crashHistory.begin(), crashPoint);
                if (crashHistory.size() > 6) crashHistory.pop_back();
                if (crashPoint <= 1.06f) {
                    crashMessage = "[HOUSE SABOTAGE] ROPE SNAPPED AT " + formatMultiplier(crashPoint) + "X! ENGINE RIGGED!";
                } else {
                    crashMessage = "CRASHED AT " + formatMultiplier(crashPoint) + "X! STONE SHATTERED!";
                }
                crashMsgColor = Color4(1.0f, 0.25f, 0.25f);
                audio.playExplosion();
                if (tutorialWaitingCrashCashout) {
                    tutorialWaitingCrashCashout = false;
                    if (showGuide && guideStep == 10) guideStep = 11;
                }
            }
        }

        // 5. Royal Cards Turn / Dealing / Steal Reaction + Multiplayer Sync Sequencer
        for (size_t fi = 0; fi < flyingCards.size(); ) {
            flyingCards[fi].elapsed += dt;
            if (flyingCards[fi].elapsed >= flyingCards[fi].duration) {
                flyingCards.erase(flyingCards.begin() + (ptrdiff_t)fi);
            } else {
                ++fi;
            }
        }
        if (coop && coop->isGuest()) {
            cardLocalSeat = std::clamp(coop->localSlotIdx, 1, MAX_CARD_SEATS - 1);
            if (coop->hasNewCardSnapshot) {
                coop->hasNewCardSnapshot = false;
                applyNetworkCardSnapshot(coop->latestCardSnapshot, upgrades, audio);
            }
        } else {
            cardLocalSeat = 0;
            if (coop && coop->isHost()) {
                syncCardRosterFromCoop(*coop);
                while (!coop->pendingCardActions.empty()) {
                    CardRoomActionPkt act = coop->pendingCardActions.front();
                    coop->pendingCardActions.erase(coop->pendingCardActions.begin());
                    handleRemoteCardAction(act, upgrades, audio, coop);
                }
                cardSyncTimer += dt;
                if (cardSyncTimer >= 0.10f) {
                    cardSyncTimer = 0.0f;
                    broadcastCardRoomSnapshot(coop);
                }
            }
            if (liarState == LiarState::Dealing) {
                stepRealisticCardDeal(dt, upgrades, audio, coop);
            } else if (liarState == LiarState::Playing &&
                       liarCurrentTurn >= 0 && liarCurrentTurn < cardPlayerCount &&
                       !cardSeatIsHuman[liarCurrentTurn]) {
                liarPhaseTimer -= dt;
                if (liarPhaseTimer <= 0.0f) {
                    runCardAiTurn(upgrades, audio, coop);
                }
            } else if (liarState == LiarState::StealWindow) {
                liarPhaseTimer -= dt;
                if (liarPhaseTimer <= 0.0f) {
                    resolveCardStealTimeout(upgrades, audio, coop);
                }
            }
        }
    }

    static std::string formatMultiplier(float mult) {
        char buf[32];
        snprintf(buf, sizeof(buf), "%.2f", mult);
        return std::string(buf);
    }

    // --- BLACKJACK LOGIC (WITH 3:2 NATURAL, DOUBLE, SPLIT & INSURANCE) ---
    int calcHandValue(const std::vector<PlayingCard>& hand) const {
        int total = 0;
        int aces = 0;
        for (const auto& c : hand) {
            if (!c.isFaceUp) continue;
            total += c.getValue();
            if (c.rank == 1) aces++;
        }
        while (total > 21 && aces > 0) {
            total -= 10;
            aces--;
        }
        return total;
    }

    PlayingCard dealCard(bool faceUp = true) {
        PlayingCard c;
        c.rank = 1 + rand() % 13;
        c.suit = rand() % 4;
        c.isFaceUp = faceUp;
        return c;
    }

    void startBlackjack(UpgradeManager& upgrades, SoundSynthesizer& audio) {
        int64_t& treasury = upgrades.treasury;
        if (treasury < currentBet) {
            bjMessage = "INSUFFICIENT COINS! SELECT LOWER CHIP OR DEPLOY MINERS!";
            bjMsgColor = Color4(1.0f, 0.3f, 0.3f);
            return;
        }

        treasury -= currentBet;
        totalWagered += currentBet;
        bjBet = currentBet;
        bjHasInsurance = false;
        bjDidSplitBonus = false;
        gamesPlayed++;

        playerHand.clear();
        dealerHand.clear();

        bool luckyFirst3 = (upgrades.casinoFirstFivePlays[1] < 3);
        upgrades.casinoFirstFivePlays[1]++;
        bjDirtyHouse = !luckyFirst3;
        if (luckyFirst3) {
            playerHand.push_back({ 1, 0, true });   // Ace of Spades
            dealerHand.push_back({ 7, 1, true });
            playerHand.push_back({ 13, 0, true });  // King of Spades -> Natural 21!
            dealerHand.push_back({ 9, 2, false });  // Face down hole card
        } else {
            playerHand.push_back(dealCard(true));
            dealerHand.push_back({ 1, 0, true });   // Dealer shows Ace -> allows Insurance!
            playerHand.push_back(dealCard(true));
            dealerHand.push_back({ 10, 3, false }); // 10 in the hole -> Dealer Blackjack on Play #4+!
            if (calcHandValue(playerHand) == 21) {
                playerHand[1] = { 9, 1, true };
            }
        }
        upgrades.saveGame();
        audio.playCard();

        int pVal = calcHandValue(playerHand);
        if (luckyFirst3 && pVal == 21) {
            dealerHand[1].isFaceUp = true;
            int payout = static_cast<int>(bjBet * 5.0f);
            treasury += payout;
            sessionPnL += (payout - bjBet);
            totalWon += payout;
            gamesWon++;
            if (payout > biggestWin) biggestWin = payout;
            bjState = BJState::RoundOver;
            bjMessage = "NATURAL BLACKJACK (3:2 LUCKY 5X)! (+" + formatCurrency(payout) + " COINS)";
            bjMsgColor = Color4(0.3f, 1.0f, 0.45f);
            triggerHostessWin();
            audio.playFanfare();
        } else {
            bjState = BJState::PlayerTurn;
            if (dealerHand[0].rank == 1) {
                bjMessage = "Dealer shows ACE! Your Hand: " + std::to_string(pVal) + " — HIT, STAND, DOUBLE, or INSURANCE?";
            } else {
                bjMessage = "Your Hand: " + std::to_string(pVal) + ". Choose HIT, STAND, or DOUBLE DOWN!";
            }
            bjMsgColor = Color4(1.0f, 0.88f, 0.25f);
        }
    }

    void blackjackInsurance(int64_t& treasury, SoundSynthesizer& audio) {
        if (bjState != BJState::PlayerTurn || bjHasInsurance || dealerHand.empty() || dealerHand[0].rank != 1) return;
        int insCost = std::max(5, bjBet / 2);
        if (treasury < insCost) {
            bjMessage = "NEED " + formatCurrency(insCost) + " COINS FOR 2:1 INSURANCE!";
            bjMsgColor = Color4(1.0f, 0.35f, 0.35f);
            return;
        }
        treasury -= insCost;
        totalWagered += insCost;
        bjHasInsurance = true;
        audio.playChip();
        // Peek hole card immediately like real Vegas Casino
        if (dealerHand.size() >= 2 && dealerHand[1].getValue() == 10) {
            dealerHand[1].isFaceUp = true;
            int insPayout = insCost * 3; // Stake back + 2:1 win
            treasury += insPayout;
            totalWon += insPayout;
            bjState = BJState::RoundOver;
            sessionPnL += (insPayout - insCost - bjBet);
            bjMessage = "DEALER HAD BLACKJACK! INSURANCE PAYS 2:1 (+" + formatCurrency(insPayout) + " COINS)!";
            bjMsgColor = Color4(0.38f, 0.95f, 1.0f);
            audio.playFanfare();
        } else {
            bjMessage = "INSURANCE PLACED (" + formatCurrency(insCost) + "C): No Dealer Blackjack — keep playing!";
            bjMsgColor = Color4(1.0f, 0.88f, 0.25f);
        }
    }

    void blackjackSplit(int64_t& treasury, SoundSynthesizer& audio) {
        if (bjState != BJState::PlayerTurn || playerHand.size() != 2 || bjDidSplitBonus) return;
        if (playerHand[0].getValue() != playerHand[1].getValue()) return;
        if (treasury < bjBet) {
            bjMessage = "NEED " + formatCurrency(bjBet) + " COINS TO SPLIT PAIR!";
            bjMsgColor = Color4(1.0f, 0.35f, 0.35f);
            return;
        }
        treasury -= bjBet;
        totalWagered += bjBet;
        bjBet *= 2;
        bjDidSplitBonus = true;
        playerHand[1] = dealCard(true);
        audio.playCard();
        int pVal = calcHandValue(playerHand);
        bjMessage = "PAIR SPLIT (2X STAKE)! Strong Hand: " + std::to_string(pVal) + " — HIT or STAND!";
        bjMsgColor = Color4(0.45f, 0.96f, 1.0f);
    }

    void blackjackHit(int64_t& treasury, SoundSynthesizer& audio) {
        if (bjState != BJState::PlayerTurn) return;
        if (bjDirtyHouse) {
            int curVal = calcHandValue(playerHand);
            if (curVal >= 12) {
                playerHand.push_back({ 10, rand() % 4, true });
            } else {
                playerHand.push_back(dealCard(true));
            }
        } else {
            playerHand.push_back(dealCard(true));
        }
        audio.playCard();

        int pVal = calcHandValue(playerHand);
        if (pVal > 21) {
            dealerHand[1].isFaceUp = true;
            bjState = BJState::RoundOver;
            sessionPnL -= bjBet;
            triggerHostessLoss();
            bjMessage = bjDirtyHouse
                ? ("RIGGED SHOE! BUSTED WITH " + std::to_string(pVal) + "! HOUSE CLAIMS BET!")
                : ("BUST WITH " + std::to_string(pVal) + "! VANCE THE HOUSE DEALER WINS!");
            bjMsgColor = Color4(1.0f, 0.25f, 0.25f);
        } else if (pVal == 21) {
            blackjackStand(treasury, audio);
        } else {
            bjMessage = "Your Hand: " + std::to_string(pVal) + ". HIT again or STAND?";
            bjMsgColor = Color4(1.0f, 0.88f, 0.25f);
        }
    }

    void blackjackDouble(int64_t& treasury, SoundSynthesizer& audio) {
        if (bjState != BJState::PlayerTurn || playerHand.size() != 2) return;
        if (treasury < bjBet) {
            bjMessage = "CANNOT DOUBLE DOWN: INSUFFICIENT COINS!";
            bjMsgColor = Color4(1.0f, 0.3f, 0.3f);
            return;
        }
        treasury -= bjBet;
        totalWagered += bjBet;
        bjBet *= 2;
        if (bjDirtyHouse && calcHandValue(playerHand) >= 12) {
            playerHand.push_back({ 10, rand() % 4, true });
        } else {
            playerHand.push_back(dealCard(true));
        }
        audio.playCard();

        int pVal = calcHandValue(playerHand);
        if (pVal > 21) {
            dealerHand[1].isFaceUp = true;
            bjState = BJState::RoundOver;
            sessionPnL -= bjBet;
            triggerHostessLoss();
            bjMessage = "BUST ON DOUBLE DOWN (" + std::to_string(pVal) + ")! HOUSE WINS!";
            bjMsgColor = Color4(1.0f, 0.25f, 0.25f);
        } else {
            blackjackStand(treasury, audio);
        }
    }

    void blackjackStand(int64_t& treasury, SoundSynthesizer& audio) {
        if (bjState != BJState::PlayerTurn) return;
        bjState = BJState::DealerTurn;
        dealerHand[1].isFaceUp = true;
        audio.playCard();

        if (bjDirtyHouse) {
            dealerHand[0] = { 1, 0, true };
            dealerHand[1] = { 13, 3, true };
            bjState = BJState::RoundOver;
            sessionPnL -= bjBet;
            triggerHostessLoss();
            bjMessage = "[HOUSE CHEAT] VANCE FLIPPED NATURAL 21! CASINO RECOUPS!";
            bjMsgColor = Color4(1.0f, 0.25f, 0.25f);
            audio.playExplosion();
            return;
        }

        int pVal = calcHandValue(playerHand);
        int dVal = calcHandValue(dealerHand);
        while (dVal < 17) {
            dealerHand.push_back(dealCard(true));
            dVal = calcHandValue(dealerHand);
        }

        bjState = BJState::RoundOver;
        if (dVal > 21) {
            int payout = bjBet * 2;
            treasury += payout;
            sessionPnL += bjBet;
            totalWon += payout;
            gamesWon++;
            if (payout > biggestWin) biggestWin = payout;
            bjMessage = "DEALER BUSTS (" + std::to_string(dVal) + ")! YOU WIN! (+" + formatCurrency(payout) + " COINS)";
            bjMsgColor = Color4(0.3f, 1.0f, 0.45f);
            triggerHostessWin();
            audio.playFanfare();
        } else if (pVal > dVal) {
            int payout = bjBet * 2;
            treasury += payout;
            sessionPnL += bjBet;
            totalWon += payout;
            gamesWon++;
            if (payout > biggestWin) biggestWin = payout;
            bjMessage = "YOU WIN! " + std::to_string(pVal) + " BEATS DEALER " + std::to_string(dVal) + "! (+" + formatCurrency(payout) + " COINS)";
            bjMsgColor = Color4(0.3f, 1.0f, 0.45f);
            triggerHostessWin();
            audio.playFanfare();
        } else if (pVal < dVal) {
            sessionPnL -= bjBet;
            triggerHostessLoss();
            bjMessage = "DEALER " + std::to_string(dVal) + " BEATS YOUR " + std::to_string(pVal) + "! HOUSE WINS!";
            bjMsgColor = Color4(1.0f, 0.25f, 0.25f);
        } else {
            treasury += bjBet;
            bjMessage = "PUSH AT " + std::to_string(pVal) + "! BET RETURNED!";
            bjMsgColor = Color4(1.0f, 0.85f, 0.3f);
        }
    }

    // --- SLOTS OUTCOME ---
    void finalizeSlots(UpgradeManager& upgrades, SoundSynthesizer& audio) {
        int64_t& treasury = upgrades.treasury;
        bool luckyFirst3 = (upgrades.casinoFirstFivePlays[0] < 3);
        upgrades.casinoFirstFivePlays[0]++;
        if (luckyFirst3) {
            int luckySym = (upgrades.casinoFirstFivePlays[0] % 2 == 1) ? 0 : 1;
            reel[0] = luckySym;
            reel[1] = luckySym;
            reel[2] = luckySym;
        } else {
            reel[0] = 0;
            reel[1] = 2;
            reel[2] = 5;
        }

        if (reel[0] == 0 && reel[1] == 0 && reel[2] == 0) {
            int payout = currentBet * 25;
            treasury += payout;
            sessionPnL += (payout - currentBet);
            totalWon += payout;
            gamesWon++;
            if (payout > biggestWin) biggestWin = payout;
            lastSlotResult = "777 ROYAL JACKPOT! 25X PAYOUT! (+" + formatCurrency(payout) + " COINS)";
            resultColor = Color4(1.0f, 0.95f, 0.2f);
            audio.playFanfare();
        } else if (reel[0] == 1 && reel[1] == 1 && reel[2] == 1) {
            int payout = currentBet * 12;
            treasury += payout;
            sessionPnL += (payout - currentBet);
            totalWon += payout;
            gamesWon++;
            if (payout > biggestWin) biggestWin = payout;
            lastSlotResult = "TRIPLE DIAMOND MEGA WIN! 12X! (+" + formatCurrency(payout) + " COINS)";
            resultColor = Color4(0.4f, 1.0f, 0.95f);
            audio.playFanfare();
        } else if (reel[0] == 2 && reel[1] == 2 && reel[2] == 2) {
            int payout = currentBet * 8;
            treasury += payout;
            sessionPnL += (payout - currentBet);
            totalWon += payout;
            gamesWon++;
            if (payout > biggestWin) biggestWin = payout;
            lastSlotResult = "TRIPLE SWORDS! 8X STRIKE! (+" + formatCurrency(payout) + " COINS)";
            resultColor = Color4(0.35f, 1.0f, 0.5f);
            audio.playGold();
        } else if (reel[0] == 3 && reel[1] == 3 && reel[2] == 3) {
            int payout = currentBet * 5;
            treasury += payout;
            sessionPnL += (payout - currentBet);
            totalWon += payout;
            gamesWon++;
            if (payout > biggestWin) biggestWin = payout;
            lastSlotResult = "TRIPLE GOLD BULLION! 5X WIN! (+" + formatCurrency(payout) + " COINS)";
            resultColor = Color4(1.0f, 0.85f, 0.3f);
            audio.playGold();
        } else if (reel[0] == reel[1] || reel[1] == reel[2] || reel[0] == reel[2]) {
            int payout = currentBet * 2;
            treasury += payout;
            sessionPnL += (payout - currentBet);
            totalWon += payout;
            gamesWon++;
            lastSlotResult = "MATCHED PAIR! 2X PAYOUT! (+" + formatCurrency(payout) + " COINS)";
            resultColor = Color4(0.5f, 0.85f, 1.0f);
            audio.playGold();
        } else {
            sessionPnL -= currentBet;
            lastSlotResult = "[HOUSE CHEAT - MAGNET BRAKE] REEL LOCKED ON SKULL! HOUSE RECOUPS!";
            resultColor = Color4(0.95f, 0.28f, 0.28f);
            audio.playExplosion();
        }
        upgrades.saveGame();
    }

    // --- ROULETTE OUTCOME ---
    static bool isNumberRed(int num) {
        if (num == 0) return false;
        int reds[] = { 1, 3, 5, 7, 9, 12, 14, 16, 18, 19, 21, 23, 25, 27, 30, 32, 34, 36 };
        for (int r : reds) if (r == num) return true;
        return false;
    }

    void prepareRouletteOutcome(UpgradeManager& upgrades) {
        bool luckyFirst3 = (upgrades.casinoFirstFivePlays[2] < 3);
        if (luckyFirst3) {
            switch (rouletteBet) {
                case RouletteBetType::Red:      lastRouletteNum = 7; break;
                case RouletteBetType::Black:    lastRouletteNum = 8; break;
                case RouletteBetType::Even:     lastRouletteNum = 14; break;
                case RouletteBetType::Odd:      lastRouletteNum = 21; break;
                case RouletteBetType::Low:      lastRouletteNum = 9; break;
                case RouletteBetType::High:     lastRouletteNum = 27; break;
                case RouletteBetType::Dozen1:   lastRouletteNum = 5; break;
                case RouletteBetType::Dozen2:   lastRouletteNum = 18; break;
                case RouletteBetType::Dozen3:   lastRouletteNum = 32; break;
                case RouletteBetType::Straight: lastRouletteNum = rouletteStraightNumber; break;
            }
        } else {
            lastRouletteNum = (rouletteBet == RouletteBetType::Straight && rouletteStraightNumber == 0) ? 1 : 0;
        }
        rouletteTargetPocket = FindEuroPocket(lastRouletteNum);
    }

    void finalizeRoulette(UpgradeManager& upgrades, SoundSynthesizer& audio) {
        int64_t& treasury = upgrades.treasury;
        bool luckyFirst3 = (upgrades.casinoFirstFivePlays[2] < 3);
        upgrades.casinoFirstFivePlays[2]++;
        rouletteHistory.insert(rouletteHistory.begin(), lastRouletteNum);
        if (rouletteHistory.size() > 7) rouletteHistory.pop_back();

        bool win = false;
        int payoutMult = 0;
        bool isRed = isNumberRed(lastRouletteNum);
        bool isBlack = (lastRouletteNum > 0 && !isRed);

        switch (rouletteBet) {
            case RouletteBetType::Red:      if (isRed) { win = true; payoutMult = 2; } break;
            case RouletteBetType::Black:    if (isBlack) { win = true; payoutMult = 2; } break;
            case RouletteBetType::Even:     if (lastRouletteNum > 0 && lastRouletteNum % 2 == 0) { win = true; payoutMult = 2; } break;
            case RouletteBetType::Odd:      if (lastRouletteNum > 0 && lastRouletteNum % 2 != 0) { win = true; payoutMult = 2; } break;
            case RouletteBetType::Low:      if (lastRouletteNum >= 1 && lastRouletteNum <= 18) { win = true; payoutMult = 2; } break;
            case RouletteBetType::High:     if (lastRouletteNum >= 19 && lastRouletteNum <= 36) { win = true; payoutMult = 2; } break;
            case RouletteBetType::Dozen1:   if (lastRouletteNum >= 1 && lastRouletteNum <= 12) { win = true; payoutMult = 3; } break;
            case RouletteBetType::Dozen2:   if (lastRouletteNum >= 13 && lastRouletteNum <= 24) { win = true; payoutMult = 3; } break;
            case RouletteBetType::Dozen3:   if (lastRouletteNum >= 25 && lastRouletteNum <= 36) { win = true; payoutMult = 3; } break;
            case RouletteBetType::Straight: if (lastRouletteNum == rouletteStraightNumber) { win = true; payoutMult = 36; } break;
        }
        if (luckyFirst3 && win && payoutMult < 6) payoutMult = 6;

        std::string numColorStr = (lastRouletteNum == 0) ? "GREEN 0" : (isRed ? "RED " + std::to_string(lastRouletteNum) : "BLACK " + std::to_string(lastRouletteNum));

        if (win) {
            int payout = currentBet * payoutMult;
            treasury += payout;
            sessionPnL += (payout - currentBet);
            totalWon += payout;
            gamesWon++;
            if (payout > biggestWin) biggestWin = payout;
            lastRouletteResult = std::string(luckyFirst3 ? "FIRST-3 BIG WIN! " : "") + "BALL DROPPED IN " + numColorStr + "! WIN " + std::to_string(payoutMult) + "X! (+" + formatCurrency(payout) + "C)";
            rouletteResultColor = Color4(0.35f, 1.0f, 0.45f);
            audio.playFanfare();
        } else {
            sessionPnL -= currentBet;
            lastRouletteResult = "[HOUSE CHEAT - MAGNET WHEEL] BALL DROPPED INTO " + numColorStr + "! HOUSE RECOUPS!";
            rouletteResultColor = Color4(1.0f, 0.28f, 0.28f);
            audio.playExplosion();
        }
        upgrades.saveGame();
    }

    // --- CRAPS OUTCOME (AUTHENTIC COME-OUT & POINT PUCK RULES) ---
    void finalizeCraps(UpgradeManager& upgrades, SoundSynthesizer& audio) {
        int64_t& treasury = upgrades.treasury;
        bool luckyFirst3 = (upgrades.casinoFirstFivePlays[3] < 3);

        if (crapsBet == CrapsBetType::PassLine) {
            if (crapsPoint == 0) {
                // Come-Out Roll
                if (luckyFirst3) {
                    dice[0] = 4; dice[1] = 3; // 7 Natural Come-Out Winner!
                    upgrades.casinoFirstFivePlays[3]++;
                } else {
                    dice[0] = 1; dice[1] = 2; // 3 Craps Out on Play #4+!
                    upgrades.casinoFirstFivePlays[3]++;
                }
            } else {
                // Point ON Phase
                if (luckyFirst3) {
                    int p = crapsPoint;
                    dice[0] = std::min(6, std::max(1, p / 2));
                    dice[1] = p - dice[0];
                    upgrades.casinoFirstFivePlays[3]++;
                } else {
                    dice[0] = 3; dice[1] = 4; // Seven-Out!
                    upgrades.casinoFirstFivePlays[3]++;
                }
            }
        } else {
            upgrades.casinoFirstFivePlays[3]++;
            if (luckyFirst3) {
                switch (crapsBet) {
                    case CrapsBetType::Over7:     dice[0] = 5; dice[1] = 6; break;
                    case CrapsBetType::Under7:    dice[0] = 2; dice[1] = 3; break;
                    case CrapsBetType::Exact7:    dice[0] = 3; dice[1] = 4; break;
                    case CrapsBetType::SnakeEyes: dice[0] = 1; dice[1] = 1; break;
                    case CrapsBetType::Boxcars:   dice[0] = 6; dice[1] = 6; break;
                    default: break;
                }
            } else {
                switch (crapsBet) {
                    case CrapsBetType::Over7:     dice[0] = 1; dice[1] = 3; break;
                    case CrapsBetType::Under7:    dice[0] = 5; dice[1] = 4; break;
                    case CrapsBetType::Exact7:    dice[0] = 2; dice[1] = 3; break;
                    case CrapsBetType::SnakeEyes: dice[0] = 3; dice[1] = 4; break;
                    case CrapsBetType::Boxcars:   dice[0] = 3; dice[1] = 4; break;
                    default: break;
                }
            }
        }

        int sum = dice[0] + dice[1];
        bool win = false;
        float mult = 0.0f;

        if (crapsBet == CrapsBetType::PassLine) {
            if (crapsPoint == 0) {
                if (sum == 7 || sum == 11) {
                    win = true; mult = luckyFirst3 ? 6.0f : 2.0f;
                } else if (sum == 2 || sum == 3 || sum == 12) {
                    win = false;
                } else {
                    crapsPoint = sum; // Point established!
                    treasury += currentBet; // Keep stake active cleanly on Point Puck
                    lastCrapsResult = "POINT ESTABLISHED AT [" + std::to_string(crapsPoint) + "]! PUCK ON! ROLL AGAIN!";
                    crapsResultColor = Color4(0.42f, 0.94f, 1.0f);
                    audio.playChip();
                    upgrades.saveGame();
                    return;
                }
            } else {
                if (sum == crapsPoint) {
                    win = true; mult = luckyFirst3 ? 6.0f : 2.0f;
                    crapsPoint = 0;
                } else if (sum == 7) {
                    win = false;
                    crapsPoint = 0;
                } else {
                    treasury += currentBet;
                    lastCrapsResult = "ROLLED " + std::to_string(sum) + " — POINT STILL [" + std::to_string(crapsPoint) + "]! ROLL AGAIN!";
                    crapsResultColor = Color4(0.98f, 0.85f, 0.30f);
                    audio.playDice();
                    upgrades.saveGame();
                    return;
                }
            }
        } else {
            switch (crapsBet) {
                case CrapsBetType::Over7:     if (sum > 7) { win = true; mult = 2.1f; } break;
                case CrapsBetType::Under7:    if (sum < 7) { win = true; mult = 2.1f; } break;
                case CrapsBetType::Exact7:    if (sum == 7) { win = true; mult = 5.0f; } break;
                case CrapsBetType::SnakeEyes: if (dice[0] == 1 && dice[1] == 1) { win = true; mult = 30.0f; } break;
                case CrapsBetType::Boxcars:   if (dice[0] == 6 && dice[1] == 6) { win = true; mult = 30.0f; } break;
                default: break;
            }
            if (luckyFirst3 && win && mult < 6.0f) mult = 6.0f;
        }

        std::string rollStr = "[" + std::to_string(dice[0]) + "] + [" + std::to_string(dice[1]) + "] = " + std::to_string(sum);
        if (win) {
            int payout = static_cast<int>(currentBet * mult);
            treasury += payout;
            sessionPnL += (payout - currentBet);
            totalWon += payout;
            gamesWon++;
            if (payout > biggestWin) biggestWin = payout;
            lastCrapsResult = std::string(luckyFirst3 ? "FIRST-3 BIG WIN! " : "") + "ROLLED " + rollStr + "! WIN " + formatMultiplier(mult) + "X! (+" + formatCurrency(payout) + "C)";
            crapsResultColor = Color4(0.35f, 1.0f, 0.45f);
            audio.playFanfare();
        } else {
            sessionPnL -= currentBet;
            lastCrapsResult = "[HOUSE CHEAT - LOADED DICE] ROLLED " + rollStr + "! HOUSE RECOUPS!";
            crapsResultColor = Color4(1.0f, 0.28f, 0.28f);
            audio.playExplosion();
        }
        upgrades.saveGame();
    }

    // --- TREBUCHET CRASH LAUNCH & CASHOUT ---
    void launchTrebuchet(UpgradeManager& upgrades, SoundSynthesizer& audio) {
        int64_t& treasury = upgrades.treasury;
        if (treasury < currentBet) {
            crashMessage = "INSUFFICIENT COINS! SELECT LOWER CHIP OR DEPLOY MINERS!";
            crashMsgColor = Color4(1.0f, 0.3f, 0.3f);
            return;
        }

        treasury -= currentBet;
        totalWagered += currentBet;
        crashBet = currentBet;
        gamesPlayed++;

        bool luckyFirst3 = (upgrades.casinoFirstFivePlays[4] < 3);
        upgrades.casinoFirstFivePlays[4]++;
        if (luckyFirst3) {
            crashPoint = 18.0f + (float)(rand() % 18);
        } else {
            crashPoint = 1.01f + (float)(rand() % 5) * 0.01f;
        }
        upgrades.saveGame();

        crashMultiplier = 1.00f;
        crashElapsed = 0.0f;
        crashCurve.clear();
        crashCurve.push_back(1.00f);
        crashState = CrashState::Flying;
        crashMessage = luckyFirst3
            ? "FIRST-3 SUPER FLIGHT (18X+ GUARANTEED)! CLICK 'CASH OUT'!"
            : "PROJECTILE LAUNCHED! (ROPE LOOKS FRAYED...) CLICK 'CASH OUT'!";
        crashMsgColor = Color4(1.0f, 0.88f, 0.25f);
        audio.playSwordSlash();
    }

    void cashOutTrebuchet(int64_t& treasury, SoundSynthesizer& audio) {
        if (crashState != CrashState::Flying) return;
        crashState = CrashState::CashedOut;
        int payout = static_cast<int>(crashBet * crashMultiplier);
        treasury += payout;
        sessionPnL += (payout - crashBet);
        totalWon += payout;
        gamesWon++;
        if (payout > biggestWin) biggestWin = payout;
        crashCashoutPayout = payout;
        crashHistory.insert(crashHistory.begin(), crashMultiplier);
        if (crashHistory.size() > 6) crashHistory.pop_back();

        crashMessage = "CASHED OUT AT " + formatMultiplier(crashMultiplier) + "X! SECURED +" + formatCurrency(payout) + " COINS!";
        crashMsgColor = Color4(0.35f, 1.0f, 0.50f);
        triggerHostessWin();
        audio.playFanfare();
    }

    // --- 6. ROYAL CARDS TABLE (2-8 PLAYER REALISTIC 1/52 DECK + MULTIPLAYER ROOMS) ---
    static std::mt19937_64& getFairCardRng() {
        static std::mt19937_64 rng([]() {
            std::random_device rd;
            uint64_t t = (uint64_t)std::chrono::high_resolution_clock::now().time_since_epoch().count();
            return ((uint64_t)rd() << 32) ^ (uint64_t)rd() ^ t ^ 0x9E3779B97F4A7C15ULL;
        }());
        return rng;
    }

    static int getDeckCountForSeats(int seats) {
        return (std::clamp(seats, 2, MAX_CARD_SEATS) >= 5) ? 2 : 1; // 2-4P: 1x52 cards; 5-8P: 2x52 (104) cards
    }

    static int getCardsPerPlayerForSeats(int seats) {
        switch (std::clamp(seats, 2, MAX_CARD_SEATS)) {
            case 2: return 10; // 20 dealt, 32 left in 1 deck
            case 3: return 8;  // 24 dealt, 28 left in 1 deck
            case 4: return 7;  // 28 dealt, 24 left in 1 deck
            case 5: return 8;  // 40 dealt, 64 left in 2 decks
            case 6: return 7;  // 42 dealt, 62 left in 2 decks
            case 7: return 7;  // 49 dealt, 55 left in 2 decks
            case 8: return 6;  // 48 dealt, 56 left in 2 decks
            default: return 7;
        }
    }

    static const char* getDefaultCardBotName(int seat) {
        switch (seat) {
            case 0: return "YOU";
            case 1: return "SLY PETE";
            case 2: return "ONE-EYED JACK";
            case 3: return "CROOKED VANCE";
            case 4: return "DUCHESS VERA";
            case 5: return "BARON KNOX";
            case 6: return "LADY MARA";
            default: return "COUNT REX";
        }
    }

    const char* getLiarSeatName(int seat) const {
        if (seat >= 0 && seat < MAX_CARD_SEATS && !cardSeatNames[seat].empty()) {
            return cardSeatNames[seat].c_str();
        }
        return getDefaultCardBotName(seat);
    }

    static std::string getRankNameShort(int r) {
        if (r == 1 || r == 14) return "A";
        if (r == 11) return "J";
        if (r == 12) return "Q";
        if (r == 13) return "K";
        return std::to_string(r);
    }

    static void getCardTableRect(int screenW, int screenH, float& tblX, float& tblY, float& tblW, float& tblH, float& tableCx) {
        tableCx = (float)screenW * 0.5f; // Strictly centered horizontally!
        tblW = std::clamp((float)screenW - 472.0f, 808.0f, 1080.0f); // Clear of left 216px observer
        tblX = tableCx - tblW * 0.5f;
        tblY = 144.0f;
        tblH = std::max(280.0f, (float)screenH - 402.0f);
    }

    static std::string sanitizeCardPlayerName(const std::string& rawName) {
        std::string s;
        for (char ch : rawName) {
            if (std::isalnum((unsigned char)ch) || ch == '_' || ch == '-' || ch == ' ') s.push_back(ch);
            if (s.size() >= 18) break;
        }
        return s.empty() ? std::string("Player") : s;
    }

    void syncCardRosterFromCoop(const CoopManager& coop) {
        int activeHumans = 0;
        for (int s = 0; s < MAX_CARD_SEATS; ++s) {
            if (coop.isInRoom() && coop.members[s].occupied) {
                cardSeatIsHuman[s] = true;
                cardSeatNames[s] = (coop.members[s].name[0] != '\0')
                    ? std::string(coop.members[s].name)
                    : (s == 0 ? std::string("HOST") : ("GUEST " + std::to_string(s)));
                activeHumans = std::max(activeHumans, s + 1);
            } else if (!coop.isInRoom() && s == 0) {
                cardSeatIsHuman[0] = true;
                cardSeatNames[0] = "YOU";
            } else {
                cardSeatIsHuman[s] = false;
                cardSeatNames[s] = getDefaultCardBotName(s);
            }
        }
        if (coop.isInRoom() && activeHumans > cardPlayerCount) {
            cardPlayerCount = std::clamp(activeHumans, 2, MAX_CARD_SEATS);
            cardDeckCountUsed = getDeckCountForSeats(cardPlayerCount);
        }
    }

    bool handleCardRoomChar(wchar_t ch) {
        if (currentGame != CasinoGame::LiarPoker || !cardRoomCodeFocused) return false;
        if ((ch >= L'0' && ch <= L'9') || (ch >= L'a' && ch <= L'z') || (ch >= L'A' && ch <= L'Z')) {
            if (cardRoomCodeInput.size() < 8) {
                cardRoomCodeInput.push_back((char)std::toupper((unsigned char)ch));
            }
            return true;
        }
        return false;
    }

    bool handleCardRoomKeyDown(int vk, CoopManager* coop = nullptr, const std::string& playerName = "") {
        if (currentGame != CasinoGame::LiarPoker || !cardRoomCodeFocused) return false;
        if (vk == VK_BACK) {
            if (!cardRoomCodeInput.empty()) cardRoomCodeInput.pop_back();
            return true;
        }
        if (vk == VK_ESCAPE) {
            cardRoomCodeFocused = false;
            return true;
        }
        if (vk == VK_RETURN && coop && !cardRoomCodeInput.empty()) {
            coop->requireWifiCheck = false;
            coop->joinRoomByCode(cardRoomCodeInput, sanitizeCardPlayerName(playerName));
            cardRoomCodeFocused = false;
            liarMessage = coop->statusBanner;
            liarMsgColor = coop->isInRoom() ? Color4(0.45f, 1.0f, 0.58f) : Color4(1.0f, 0.85f, 0.30f);
            return true;
        }
        return false;
    }

    RoyalSetWinCheck evaluateCardSet(const std::vector<PlayingCard>& hand, const PlayingCard* extra) const {
        RoyalSetWinCheck best{};
        struct Entry { PlayingCard c; int handIdx; };
        std::vector<Entry> pool;
        pool.reserve(hand.size() + 1);
        for (int i = 0; i < (int)hand.size(); ++i) pool.push_back({ hand[i], i });
        if (extra) pool.push_back({ *extra, -1 });

        auto considerCandidate = [&](const std::vector<int>& poolPositions, bool isStraight, bool sameSuit, bool sameColor, const std::string& label) {
            if (extra) {
                bool usesExtra = false;
                for (int pp : poolPositions) if (pool[pp].handIdx == -1) usesExtra = true;
                if (!usesExtra) return; // Steal claim MUST incorporate the discarded card!
            }
            int bonus = 0;
            std::vector<int> indices;
            for (int pp : poolPositions) {
                const auto& e = pool[pp];
                if (e.c.rank == liarBonusRank) bonus++;
                indices.push_back(e.handIdx);
            }
            float baseMult = isStraight ? ((int)poolPositions.size() >= 4 ? 2.0f : 1.4f) : 1.2f;
            bool colorBoost = isStraight ? sameSuit : sameColor;
            if (colorBoost) baseMult *= 2.0f;
            baseMult += (float)bonus * 0.5f;

            if (!best.valid || baseMult > best.mult) {
                best.valid = true;
                best.isStraight = isStraight;
                best.sameSuitOrColor = colorBoost;
                best.bonusCopies = bonus;
                best.mult = baseMult;
                best.usedIndices = std::move(indices);
                best.title = label + (colorBoost ? (isStraight ? " [2X FLUSH!]" : " [2X COLOR!]") : "");
            }
        };

        // 1. Check 3-of-a-Kind (Triple of same Rank; Monochrome Red/Black = 2X!)
        for (int r = 1; r <= 13; ++r) {
            std::vector<int> matchPos;
            for (int i = 0; i < (int)pool.size(); ++i) {
                if (pool[i].c.rank == r) matchPos.push_back(i);
            }
            if ((int)matchPos.size() >= 3) {
                for (int redFlag = 0; redFlag <= 2; ++redFlag) {
                    std::vector<int> sub;
                    if (redFlag < 2) {
                        for (int pp : matchPos) if ((pool[pp].c.isRed() ? 1 : 0) == redFlag) sub.push_back(pp);
                    } else {
                        sub = matchPos;
                    }
                    if ((int)sub.size() >= 3) {
                        std::vector<int> chosen;
                        if (extra) {
                            int exPos = -1;
                            for (int pp : sub) if (pool[pp].handIdx == -1) exPos = pp;
                            if (exPos >= 0) {
                                chosen.push_back(exPos);
                                for (int pp : sub) if (pp != exPos && (int)chosen.size() < 3) chosen.push_back(pp);
                            }
                        } else {
                            chosen.assign(sub.begin(), sub.begin() + 3);
                        }
                        if ((int)chosen.size() == 3) {
                            bool sCol = (pool[chosen[0]].c.isRed() == pool[chosen[1]].c.isRed() &&
                                         pool[chosen[1]].c.isRed() == pool[chosen[2]].c.isRed());
                            considerCandidate(chosen, false, false, sCol, "TRIPLE " + getRankNameShort(r));
                        }
                    }
                }
            }
        }

        // 2. Check 3-Card or 4-Card Straight (Q-K-A supported; Same Suit = 2X Flush!)
        for (int len = 4; len >= 3; --len) {
            for (int start = 1; start <= 15 - len; ++start) {
                std::vector<int> perStep[4];
                for (int s = 0; s < len; ++s) {
                    int targetRank = (start + s == 14) ? 1 : (start + s);
                    for (int i = 0; i < (int)pool.size(); ++i) {
                        if (pool[i].c.rank == targetRank) perStep[s].push_back(i);
                    }
                }
                bool allPresent = true;
                for (int s = 0; s < len; ++s) if (perStep[s].empty()) { allPresent = false; break; }
                if (!allPresent) continue;

                for (int targetSuit = 0; targetSuit <= 4; ++targetSuit) {
                    std::vector<int> chosen;
                    bool ok = true;
                    for (int s = 0; s < len; ++s) {
                        int picked = -1;
                        if (targetSuit < 4) {
                            for (int pp : perStep[s]) if (pool[pp].c.suit == targetSuit) { picked = pp; break; }
                        } else {
                            if (extra) {
                                for (int pp : perStep[s]) if (pool[pp].handIdx == -1) { picked = pp; break; }
                            }
                            if (picked < 0) picked = perStep[s][0];
                        }
                        if (picked < 0) { ok = false; break; }
                        chosen.push_back(picked);
                    }
                    if (ok && (int)chosen.size() == len) {
                        bool sameSuit = true;
                        for (int s = 1; s < len; ++s) {
                            if (pool[chosen[s]].c.suit != pool[chosen[0]].c.suit) sameSuit = false;
                        }
                        std::string endLbl = getRankNameShort(start + len - 1);
                        std::string lbl = std::to_string(len) + "-STRAIGHT (" + getRankNameShort(start) + ".." + endLbl + ")";
                        considerCandidate(chosen, true, sameSuit, false, lbl);
                    }
                }
            }
        }
        return best;
    }

    int countReadyMissingCards(const std::vector<PlayingCard>& hand, std::string& outHint) const {
        int ways = 0;
        outHint.clear();
        for (int r = 1; r <= 13; ++r) {
            bool rankWins = false;
            for (int su = 0; su < 4; ++su) {
                PlayingCard test{ r, su, true };
                if (evaluateCardSet(hand, &test).valid) { rankWins = true; break; }
            }
            if (rankWins) {
                ways++;
                if (outHint.empty()) outHint = getRankNameShort(r);
                else if (ways <= 4) outHint += "/" + getRankNameShort(r);
            }
        }
        return ways;
    }

    void drawReplenishHand(int seat) {
        int targetSize = getCardsPerPlayerForSeats(cardPlayerCount);
        while ((int)cardHands[seat].size() < targetSize && !cardDeck.empty()) {
            PlayingCard c = cardDeck.back();
            c.isFaceUp = (seat == cardLocalSeat);
            cardHands[seat].push_back(c);
            cardDeck.pop_back();
        }
    }

    void refreshPlayerWinChecks() {
        int me = std::clamp(cardLocalSeat, 0, cardPlayerCount - 1);
        playerSelfWin = evaluateCardSet(cardHands[me], nullptr);
        playerStealWin = (cardHasLastDiscard && liarStealFromSeat != me)
            ? evaluateCardSet(cardHands[me], &cardLastDiscard)
            : RoyalSetWinCheck{};
    }

    CardRoomSnapshotPkt buildCardRoomSnapshotForSlot(int targetSlot) const {
        CardRoomSnapshotPkt snap{};
        snap.matchActive = (liarState == LiarState::Dealing || liarState == LiarState::Playing || liarState == LiarState::StealWindow) ? 1 : 0;
        switch (liarState) {
            case LiarState::Betting:     snap.phase = 0; break;
            case LiarState::Playing:     snap.phase = 1; break;
            case LiarState::StealWindow: snap.phase = 2; break;
            case LiarState::RoundOver:   snap.phase = 3; break;
            case LiarState::Dealing:     snap.phase = 4; break;
        }
        snap.seatCount = (uint8_t)std::clamp(cardPlayerCount, 2, MAX_CARD_SEATS);
        snap.deckCountUsed = (uint8_t)std::clamp(cardDeckCountUsed, 1, 2);
        snap.currentTurn = (uint8_t)std::clamp(liarCurrentTurn, 0, MAX_CARD_SEATS - 1);
        snap.stealFromSeat = (uint8_t)((liarStealFromSeat >= 0) ? liarStealFromSeat : 255);
        snap.bonusRank = (uint8_t)std::clamp(liarBonusRank, 1, 13);
        snap.bonusSuit = (uint8_t)std::clamp(liarBonusSuit, 0, 3);
        snap.deckRemaining = (uint16_t)cardDeck.size();
        snap.hasLastDiscard = cardHasLastDiscard ? 1 : 0;
        snap.lastDiscardRank = (uint8_t)cardLastDiscard.rank;
        snap.lastDiscardSuit = (uint8_t)cardLastDiscard.suit;
        snap.betAnte = liarBet;
        snap.matchOutcomeFlag = (liarState == LiarState::RoundOver) ? 1 : 0;

        for (int s = 0; s < MAX_CARD_SEATS; ++s) {
            snap.matchPoints[s] = liarMatchPoints[s];
            snap.winCounts[s] = (uint16_t)std::max(0, cardWinCount[s]);
            snap.isHumanSeat[s] = cardSeatIsHuman[s] ? 1 : 0;
            snprintf(snap.seatNames[s], sizeof(snap.seatNames[s]), "%s", cardSeatNames[s].c_str());
            snprintf(snap.seatActions[s], sizeof(snap.seatActions[s]), "%s", liarSeatAction[s].c_str());
            uint8_t hsz = (uint8_t)std::min((size_t)12, cardHands[s].size());
            snap.handSizes[s] = hsz;
            if (s == targetSlot) {
                for (uint8_t k = 0; k < hsz; ++k) {
                    snap.handRanks[s][k] = (uint8_t)cardHands[s][k].rank;
                    snap.handSuits[s][k] = (uint8_t)cardHands[s][k].suit;
                }
            }
            uint8_t dsz = (uint8_t)std::min((size_t)8, cardDiscards[s].size());
            snap.discardCounts[s] = dsz;
            for (uint8_t k = 0; k < dsz; ++k) {
                snap.discardRanks[s][k] = (uint8_t)cardDiscards[s][k].rank;
                snap.discardSuits[s][k] = (uint8_t)cardDiscards[s][k].suit;
            }
        }
        snprintf(snap.bannerMsg, sizeof(snap.bannerMsg), "%s", liarMessage.c_str());
        snprintf(snap.subMsg, sizeof(snap.subMsg), "%s", liarOpponentBanter.c_str());
        return snap;
    }

    void broadcastCardRoomSnapshot(CoopManager* coop) {
        if (!coop || !coop->isHost()) return;
        for (int s = 1; s < CoopManager::MAX_COOP_PLAYERS && s < MAX_CARD_SEATS; ++s) {
            if (coop->members[s].occupied) {
                coop->hostSendCardSnapshotToSlot(s, buildCardRoomSnapshotForSlot(s));
            }
        }
    }

    void applyNetworkCardSnapshot(const CardRoomSnapshotPkt& snap, UpgradeManager& upgrades, SoundSynthesizer& audio) {
        LiarState prevState = liarState;
        int prevHandSizes[MAX_CARD_SEATS] = {};
        for (int s = 0; s < MAX_CARD_SEATS; ++s) prevHandSizes[s] = (int)cardHands[s].size();

        cardPlayerCount = std::clamp((int)snap.seatCount, 2, MAX_CARD_SEATS);
        cardDeckCountUsed = std::clamp((int)snap.deckCountUsed, 1, 2);
        switch (snap.phase) {
            case 1: liarState = LiarState::Playing; break;
            case 2: liarState = LiarState::StealWindow; break;
            case 3: liarState = LiarState::RoundOver; break;
            case 4: liarState = LiarState::Dealing; break;
            default: liarState = LiarState::Betting; break;
        }
        if (liarState == LiarState::StealWindow && prevState != LiarState::StealWindow) {
            liarPhaseTimer = 5.0f;
            audio.playChip();
        }
        liarCurrentTurn = std::clamp((int)snap.currentTurn, 0, cardPlayerCount - 1);
        liarStealFromSeat = (snap.stealFromSeat < cardPlayerCount) ? (int)snap.stealFromSeat : -1;
        liarBonusRank = std::clamp((int)snap.bonusRank, 1, 13);
        liarBonusSuit = std::clamp((int)snap.bonusSuit, 0, 3);
        liarBet = std::max(10, (int)snap.betAnte);
        cardHasLastDiscard = (snap.hasLastDiscard != 0);
        cardLastDiscard = PlayingCard{ std::clamp((int)snap.lastDiscardRank, 1, 13), std::clamp((int)snap.lastDiscardSuit, 0, 3), true };
        cardDeck.assign(snap.deckRemaining, PlayingCard{ 1, 0, false });

        for (int s = 0; s < MAX_CARD_SEATS; ++s) {
            liarMatchPoints[s] = snap.matchPoints[s];
            cardWinCount[s] = snap.winCounts[s];
            cardSeatIsHuman[s] = (snap.isHumanSeat[s] != 0);
            cardSeatNames[s] = snap.seatNames[s];
            liarSeatAction[s] = snap.seatActions[s];
            cardHands[s].clear();
            int hsz = std::min(12, (int)snap.handSizes[s]);
            for (int k = 0; k < hsz; ++k) {
                int r = (snap.handRanks[s][k] >= 1 && snap.handRanks[s][k] <= 13) ? (int)snap.handRanks[s][k] : 1;
                int su = (snap.handSuits[s][k] <= 3) ? (int)snap.handSuits[s][k] : 0;
                cardHands[s].push_back(PlayingCard{ r, su, s == cardLocalSeat });
            }
            if ((liarState == LiarState::Dealing || liarState == LiarState::Playing) && hsz > prevHandSizes[s] && s < cardPlayerCount) {
                PlayingCard fc = (hsz > 0) ? cardHands[s].back() : PlayingCard{ 1, 0, false };
                flyingCards.push_back(FlyingCardAnim{ 0.0f, 0.16f, -1, s, fc, s == cardLocalSeat, false });
                if (liarState == LiarState::Dealing) audio.playCard();
            }
            cardDiscards[s].clear();
            int dsz = std::min(8, (int)snap.discardCounts[s]);
            for (int k = 0; k < dsz; ++k) {
                cardDiscards[s].push_back(PlayingCard{ std::clamp((int)snap.discardRanks[s][k], 1, 13), std::clamp((int)snap.discardSuits[s][k], 0, 3), true });
            }
        }
        liarMessage = snap.bannerMsg;
        liarOpponentBanter = snap.subMsg;

        int me = std::clamp(cardLocalSeat, 0, cardPlayerCount - 1);
        if (liarState != LiarState::Playing || liarCurrentTurn != me || selectedCardIdx >= (int)cardHands[me].size()) {
            selectedCardIdx = -1;
        }
        if (snap.matchActive && !guestAnteCharged) {
            guestAnteCharged = true;
            guestSettledRound = false;
            int64_t deduct = std::min<int64_t>(std::max<int64_t>(0LL, upgrades.treasury), static_cast<int64_t>(liarBet));
            upgrades.treasury -= deduct;
            totalWagered += deduct;
            gamesPlayed++;
            liarStartPoints[me] = std::max(600, liarBet * 2);
            upgrades.saveGame();
        }
        if (snap.matchOutcomeFlag == 1 && !guestSettledRound && prevState != LiarState::RoundOver) {
            guestSettledRound = true;
            guestAnteCharged = false;
            bool rankTop = true;
            for (int s = 0; s < cardPlayerCount; ++s) {
                if (liarMatchPoints[s] > liarMatchPoints[me]) { rankTop = false; break; }
            }
            int delta = liarMatchPoints[me] - liarStartPoints[me];
            if (delta > 0 || (rankTop && cardWinCount[me] > 0)) {
                int bonusWin = rankTop ? (liarBet * 2) : liarBet;
                int totalReturn = liarBet + std::max(0, delta / 10) * 10 + bonusWin;
                upgrades.treasury += totalReturn;
                sessionPnL += (totalReturn - liarBet);
                totalWon += totalReturn;
                gamesWon++;
                if (totalReturn > biggestWin) biggestWin = totalReturn;
                triggerHostessWin();
                audio.playFanfare();
            } else {
                sessionPnL -= liarBet;
                triggerHostessLoss();
                audio.playExplosion();
            }
            upgrades.saveGame();
        }
        if (!snap.matchActive && snap.matchOutcomeFlag == 0) {
            guestAnteCharged = false;
            guestSettledRound = false;
        }
        refreshPlayerWinChecks();
    }

    void finalizeCardMatch(UpgradeManager& upgrades, SoundSynthesizer& audio, const std::string& endReason, CoopManager* coop = nullptr) {
        liarState = LiarState::RoundOver;
        int64_t& treasury = upgrades.treasury;
        int me = 0;
        int delta = liarMatchPoints[me] - liarStartPoints[me];
        bool rankTop = true;
        for (int s = 0; s < cardPlayerCount; ++s) {
            if (liarMatchPoints[s] > liarMatchPoints[me]) { rankTop = false; break; }
        }
        if (delta > 0 || (rankTop && cardWinCount[me] > 0)) {
            int bonusWin = rankTop ? (liarBet * 2) : liarBet;
            int totalReturn = liarBet + std::max(0, delta / 10) * 10 + bonusWin;
            treasury += totalReturn;
            sessionPnL += (totalReturn - liarBet);
            totalWon += totalReturn;
            gamesWon++;
            if (totalReturn > biggestWin) biggestWin = totalReturn;
            triggerHostessWin();
            liarMessage = endReason + " YOU WON THE TABLE! (+" + formatCurrency(totalReturn) + " COINS)";
            liarMsgColor = Color4(0.35f, 1.0f, 0.50f);
            audio.playFanfare();
        } else {
            sessionPnL -= liarBet;
            triggerHostessLoss();
            liarMessage = endReason + " TABLE LOST (" + formatCurrency(liarBet) + " COINS)! Watch Straights & Triples!";
            liarMsgColor = Color4(1.0f, 0.30f, 0.30f);
            audio.playExplosion();
        }

        std::string tally = "Sets Scored:";
        for (int s = 0; s < cardPlayerCount; ++s) {
            tally += " " + std::string(getLiarSeatName(s)) + "(" + std::to_string(cardWinCount[s]) + ")";
        }
        liarOpponentBanter = tally;
        upgrades.saveGame();
        broadcastCardRoomSnapshot(coop);
    }

    void applyCardSetScore(int winnerSeat, int loserSeatOrNeg1, const RoyalSetWinCheck& win,
                           UpgradeManager& upgrades, SoundSynthesizer& audio, CoopManager* coop = nullptr) {
        int unitStake = std::max(50, liarMatchPoints[0] / 8);
        int perPayer = std::max(60, (int)std::lround((float)unitStake * win.mult * 0.45f));
        cardWinCount[winnerSeat]++;
        cardStealPendingMask = 0;

        int totalGained = 0;
        if (loserSeatOrNeg1 >= 0 && loserSeatOrNeg1 != winnerSeat) {
            int amt = std::min(liarMatchPoints[loserSeatOrNeg1], perPayer * 2);
            liarMatchPoints[loserSeatOrNeg1] -= amt;
            liarMatchPoints[winnerSeat] += amt;
            totalGained = amt;
            liarSeatAction[winnerSeat] = "STEAL! +" + std::to_string(amt);
        } else {
            for (int s = 0; s < cardPlayerCount; ++s) {
                if (s == winnerSeat) continue;
                int amt = std::min(liarMatchPoints[s], perPayer);
                liarMatchPoints[s] -= amt;
                totalGained += amt;
            }
            liarMatchPoints[winnerSeat] += totalGained;
            liarSeatAction[winnerSeat] = "SET WIN! +" + std::to_string(totalGained);
        }

        std::vector<int> dropIdx;
        for (int idx : win.usedIndices) if (idx >= 0 && idx < (int)cardHands[winnerSeat].size()) dropIdx.push_back(idx);
        std::sort(dropIdx.rbegin(), dropIdx.rend());
        for (int idx : dropIdx) cardHands[winnerSeat].erase(cardHands[winnerSeat].begin() + idx);
        cardHasLastDiscard = false;
        drawReplenishHand(winnerSeat);

        liarRound++;
        liarMessage = std::string(getLiarSeatName(winnerSeat)) + " CLAIMED WIN! [" + win.title + "] (+" + std::to_string(totalGained) + " PTS!)";
        liarMsgColor = (winnerSeat == 0) ? Color4(0.38f, 1.0f, 0.56f) : Color4(1.0f, 0.68f, 0.30f);
        audio.playFanfare();

        for (int s = 0; s < cardPlayerCount; ++s) {
            if (liarMatchPoints[s] <= 0) {
                finalizeCardMatch(upgrades, audio, std::string(getLiarSeatName(s)) + " BUSTED TO 0 PTS!", coop);
                return;
            }
        }
        if (cardDeck.empty()) {
            finalizeCardMatch(upgrades, audio, "DECK EXHAUSTED!", coop);
            return;
        }

        beginCardTurn((winnerSeat + 1) % cardPlayerCount, upgrades, audio, coop);
    }

    void beginCardTurn(int seat, UpgradeManager& upgrades, SoundSynthesizer& audio, CoopManager* coop = nullptr) {
        if (cardDeck.empty()) {
            finalizeCardMatch(upgrades, audio, "DECK EXHAUSTED!", coop);
            return;
        }
        liarCurrentTurn = seat % cardPlayerCount;
        PlayingCard drawn = cardDeck.back();
        drawn.isFaceUp = (liarCurrentTurn == cardLocalSeat);
        cardHands[liarCurrentTurn].push_back(drawn);
        cardDeck.pop_back();
        flyingCards.push_back(FlyingCardAnim{ 0.0f, 0.16f, -1, liarCurrentTurn, drawn, liarCurrentTurn == cardLocalSeat, false });
        if (liarCurrentTurn == cardLocalSeat) selectedCardIdx = -1;
        liarState = LiarState::Playing;
        liarPhaseTimer = cardSeatIsHuman[liarCurrentTurn] ? 15.0f : 0.65f;
        cardStealPendingMask = 0;
        refreshPlayerWinChecks();
        if (liarCurrentTurn == 0) {
            if (playerSelfWin.valid) {
                liarMessage = "SET READY! [" + playerSelfWin.title + "] — CLICK [CLAIM WIN!] OR 2-CLICK DISCARD!";
                liarMsgColor = Color4(0.45f, 1.0f, 0.58f);
            } else {
                liarMessage = "YOUR TURN (" + std::to_string((int)cardHands[0].size()) + " cards): Click once to lift, click again to discard.";
                liarMsgColor = Color4(0.98f, 0.88f, 0.34f);
            }
        } else if (cardSeatIsHuman[liarCurrentTurn]) {
            liarSeatAction[liarCurrentTurn] = "THINKING...";
            liarMessage = std::string(getLiarSeatName(liarCurrentTurn)) + "'S TURN (Human player deciding...)";
            liarMsgColor = Color4(0.55f, 0.96f, 1.0f);
        } else {
            liarSeatAction[liarCurrentTurn] = "DRAWING...";
        }
        broadcastCardRoomSnapshot(coop);
        (void)audio;
    }

    void stepRealisticCardDeal(float dt, UpgradeManager& upgrades, SoundSynthesizer& audio, CoopManager* coop = nullptr) {
        if (liarState != LiarState::Dealing) return;
        int totalToDeal = cardPlayerCount * cardDealTargetPerSeat;
        cardDealTimer += dt;
        while (cardDealCardsGiven < totalToDeal && !cardDeck.empty() && cardDealTimer >= 0.045f) {
            cardDealTimer -= 0.045f;
            int s = cardDealCurrentSeat % cardPlayerCount;
            PlayingCard c = cardDeck.back();
            c.isFaceUp = (s == cardLocalSeat);
            cardHands[s].push_back(c);
            cardDeck.pop_back();
            liarSeatAction[s] = "DEALING " + std::to_string((int)cardHands[s].size()) + "/" + std::to_string(cardDealTargetPerSeat);
            flyingCards.push_back(FlyingCardAnim{ 0.0f, 0.14f, -1, s, c, s == cardLocalSeat, false });
            if ((cardDealCardsGiven & 1) == 0) audio.playCard();
            cardDealCardsGiven++;
            cardDealCurrentSeat = (cardDealCurrentSeat + 1) % cardPlayerCount;
            liarMessage = "DEALING REAL 1/52 CARDS: " + std::to_string(cardDealCardsGiven) + "/" + std::to_string(totalToDeal) + "...";
            if ((cardDealCardsGiven % cardPlayerCount) == 0) {
                refreshPlayerWinChecks();
                broadcastCardRoomSnapshot(coop);
            }
        }
        if ((cardDealCardsGiven >= totalToDeal || cardDeck.empty()) && cardDealTimer >= 0.14f) {
            for (int s = 0; s < cardPlayerCount; ++s) liarSeatAction[s] = "READY";
            beginCardTurn(0, upgrades, audio, coop);
        }
    }

    void startCardTableMatch(UpgradeManager& upgrades, SoundSynthesizer& audio, CoopManager* coop = nullptr) {
        if (coop && coop->isGuest()) {
            liarMessage = "ONLY ROOM HOST CAN START THE MATCH!";
            liarMsgColor = Color4(1.0f, 0.72f, 0.28f);
            return;
        }
        int64_t& treasury = upgrades.treasury;
        if (treasury < currentBet) {
            liarMessage = "INSUFFICIENT COINS! SELECT LOWER CHIP OR DEPLOY MINERS!";
            liarMsgColor = Color4(1.0f, 0.3f, 0.3f);
            return;
        }

        if (coop && coop->isHost()) syncCardRosterFromCoop(*coop);
        else {
            cardSeatIsHuman[0] = true;
            cardSeatNames[0] = "YOU";
            for (int s = 1; s < MAX_CARD_SEATS; ++s) {
                cardSeatIsHuman[s] = false;
                cardSeatNames[s] = getDefaultCardBotName(s);
            }
        }

        treasury -= currentBet;
        totalWagered += currentBet;
        liarBet = currentBet;
        gamesPlayed++;

        // Pure realistic 1/52 standard deck(s) with high-entropy Fisher-Yates shuffle (zero rigging!)
        cardPlayerCount = std::clamp(cardPlayerCount, 2, MAX_CARD_SEATS);
        cardDeckCountUsed = getDeckCountForSeats(cardPlayerCount);
        cardDeck.clear();
        cardDeck.reserve(cardDeckCountUsed * 52);
        for (int deckCopy = 0; deckCopy < cardDeckCountUsed; ++deckCopy) {
            for (int r = 1; r <= 13; ++r) {
                for (int su = 0; su < 4; ++su) {
                    cardDeck.push_back({ r, su, true });
                }
            }
        }
        std::shuffle(cardDeck.begin(), cardDeck.end(), getFairCardRng());

        std::uniform_int_distribution<int> rankDist(1, 13);
        std::uniform_int_distribution<int> suitDist(0, 3);
        liarBonusRank = rankDist(getFairCardRng());
        liarBonusSuit = suitDist(getFairCardRng());
        liarRound = 1;
        liarLastActor = -1;
        liarStealFromSeat = -1;
        cardStealPendingMask = 0;
        cardHasLastDiscard = false;
        selectedCardIdx = -1;
        flyingCards.clear();

        int startPts = std::max(600, currentBet * 2);
        for (int s = 0; s < MAX_CARD_SEATS; ++s) {
            cardHands[s].clear();
            cardDiscards[s].clear();
            liarMatchPoints[s] = startPts;
            liarStartPoints[s] = startPts;
            cardWinCount[s] = 0;
            liarSeatAction[s] = "WAITING...";
        }

        cardDealTargetPerSeat = getCardsPerPlayerForSeats(cardPlayerCount);
        cardDealCurrentSeat = 0;
        cardDealCardsGiven = 0;
        cardDealTimer = 0.0f;
        liarState = LiarState::Dealing;

        liarMessage = "DEALING " + std::to_string(cardDeckCountUsed) + "x52 SHUFFLED DECK ROUND-ROBIN (0/" +
                      std::to_string(cardPlayerCount * cardDealTargetPerSeat) + ")...";
        liarMsgColor = Color4(0.55f, 0.96f, 1.0f);
        liarOpponentBanter = std::to_string(cardPlayerCount) + "P FAIR TABLE (" + std::to_string(cardDeckCountUsed) +
                               "x52 DECK, " + std::to_string(cardDealTargetPerSeat) + " cards/seat) | BONUS: " +
                               getRankNameShort(liarBonusRank) + " (+0.5X)";
        refreshPlayerWinChecks();
        broadcastCardRoomSnapshot(coop);
        audio.playCard();
    }

    void performSeatDiscard(int seat, int cardIdx, UpgradeManager& upgrades, SoundSynthesizer& audio, CoopManager* coop = nullptr) {
        if (liarState != LiarState::Playing || liarCurrentTurn != seat) return;
        if (seat < 0 || seat >= cardPlayerCount) return;
        if (cardIdx < 0 || cardIdx >= (int)cardHands[seat].size()) return;

        PlayingCard disc = cardHands[seat][cardIdx];
        disc.isFaceUp = true;
        cardHands[seat].erase(cardHands[seat].begin() + cardIdx);
        if (seat == cardLocalSeat) selectedCardIdx = -1;
        cardDiscards[seat].push_back(disc);
        if (cardDiscards[seat].size() > 8) cardDiscards[seat].erase(cardDiscards[seat].begin());
        flyingCards.push_back(FlyingCardAnim{ 0.0f, 0.16f, seat, seat, disc, true, true });
        cardLastDiscard = disc;
        cardHasLastDiscard = true;
        liarLastActor = seat;
        liarSeatAction[seat] = "DROP " + disc.getRankString() + disc.getSuitString();
        audio.playCard();

        // Check all human players (clockwise from actor) for Steal-Drop eligibility first
        int mask = 0;
        for (int step = 1; step < cardPlayerCount; ++step) {
            int other = (seat + step) % cardPlayerCount;
            if (!cardSeatIsHuman[other]) continue;
            if (evaluateCardSet(cardHands[other], &disc).valid) {
                mask |= (1 << other);
            }
        }
        refreshPlayerWinChecks();

        if (mask != 0) {
            cardStealPendingMask = mask;
            liarStealFromSeat = seat;
            liarState = LiarState::StealWindow;
            liarPhaseTimer = 5.0f;
            liarMessage = std::string(getLiarSeatName(seat)) + " DROPPED " + disc.getRankString() + disc.getSuitString() +
                          "! Eligible player may [STEAL DROP!] or [PASS]!";
            liarMsgColor = Color4(0.42f, 1.0f, 0.56f);
            audio.playChip();
            broadcastCardRoomSnapshot(coop);
            return;
        }

        // Check AI seats fairly (zero rigging)
        for (int step = 1; step < cardPlayerCount; ++step) {
            int other = (seat + step) % cardPlayerCount;
            if (cardSeatIsHuman[other]) continue;
            RoyalSetWinCheck botSteal = evaluateCardSet(cardHands[other], &disc);
            if (botSteal.valid) {
                applyCardSetScore(other, seat, botSteal, upgrades, audio, coop);
                return;
            }
        }

        beginCardTurn((seat + 1) % cardPlayerCount, upgrades, audio, coop);
    }

    void resolveCardStealTimeout(UpgradeManager& upgrades, SoundSynthesizer& audio, CoopManager* coop = nullptr) {
        if (liarState != LiarState::StealWindow) return;
        int actor = std::clamp(liarStealFromSeat, 0, cardPlayerCount - 1);
        cardStealPendingMask = 0;

        // If humans passed/timed out, check AI bots fairly before advancing turn
        if (cardHasLastDiscard) {
            for (int step = 1; step < cardPlayerCount; ++step) {
                int other = (actor + step) % cardPlayerCount;
                if (cardSeatIsHuman[other]) continue;
                RoyalSetWinCheck botSteal = evaluateCardSet(cardHands[other], &cardLastDiscard);
                if (botSteal.valid) {
                    applyCardSetScore(other, actor, botSteal, upgrades, audio, coop);
                    return;
                }
            }
        }
        liarStealFromSeat = -1;
        beginCardTurn((actor + 1) % cardPlayerCount, upgrades, audio, coop);
    }

    void handleLocalCardDiscard(int cardIdx, UpgradeManager& upgrades, SoundSynthesizer& audio, CoopManager* coop = nullptr) {
        if (coop && coop->isGuest()) {
            if (liarState == LiarState::Playing && liarCurrentTurn == cardLocalSeat) {
                coop->sendCardAction(1 /*DiscardCard*/, cardIdx);
                audio.playCard();
            }
            return;
        }
        performSeatDiscard(0, cardIdx, upgrades, audio, coop);
    }

    void handleLocalClaimWin(UpgradeManager& upgrades, SoundSynthesizer& audio, CoopManager* coop = nullptr) {
        refreshPlayerWinChecks();
        if (coop && coop->isGuest()) {
            if (liarState == LiarState::Playing && liarCurrentTurn == cardLocalSeat && playerSelfWin.valid) {
                coop->sendCardAction(0 /*DeclareSet*/, 0);
            } else if (liarState == LiarState::StealWindow && playerStealWin.valid && liarStealFromSeat != cardLocalSeat) {
                coop->sendCardAction(2 /*StealDrop*/, 0);
            }
            return;
        }
        if (liarState == LiarState::Playing && liarCurrentTurn == 0 && playerSelfWin.valid) {
            applyCardSetScore(0, -1, playerSelfWin, upgrades, audio, coop);
        } else if (liarState == LiarState::StealWindow && playerStealWin.valid && liarStealFromSeat > 0) {
            applyCardSetScore(0, liarStealFromSeat, playerStealWin, upgrades, audio, coop);
        }
    }

    void handleLocalPassSteal(UpgradeManager& upgrades, SoundSynthesizer& audio, CoopManager* coop = nullptr) {
        if (liarState != LiarState::StealWindow) return;
        if (coop && coop->isGuest()) {
            coop->sendCardAction(3 /*PassSteal*/, 0);
            return;
        }
        cardStealPendingMask &= ~(1 << 0);
        if (cardStealPendingMask == 0) {
            resolveCardStealTimeout(upgrades, audio, coop);
        } else {
            broadcastCardRoomSnapshot(coop);
        }
    }

    void handleRemoteCardAction(const CardRoomActionPkt& act, UpgradeManager& upgrades, SoundSynthesizer& audio, CoopManager* coop) {
        int s = (int)act.senderSlot;
        if (s <= 0 || s >= cardPlayerCount || !cardSeatIsHuman[s]) return;
        if (act.actionType == 1 /*DiscardCard*/) {
            performSeatDiscard(s, act.arg, upgrades, audio, coop);
        } else if (act.actionType == 0 /*DeclareSet*/) {
            if (liarState == LiarState::Playing && liarCurrentTurn == s) {
                RoyalSetWinCheck w = evaluateCardSet(cardHands[s], nullptr);
                if (w.valid) applyCardSetScore(s, -1, w, upgrades, audio, coop);
            }
        } else if (act.actionType == 2 /*StealDrop*/) {
            if (liarState == LiarState::StealWindow && liarStealFromSeat != s && cardHasLastDiscard) {
                RoyalSetWinCheck w = evaluateCardSet(cardHands[s], &cardLastDiscard);
                if (w.valid) applyCardSetScore(s, liarStealFromSeat, w, upgrades, audio, coop);
            }
        } else if (act.actionType == 3 /*PassSteal*/) {
            if (liarState == LiarState::StealWindow) {
                cardStealPendingMask &= ~(1 << s);
                if (cardStealPendingMask == 0) {
                    resolveCardStealTimeout(upgrades, audio, coop);
                } else {
                    broadcastCardRoomSnapshot(coop);
                }
            }
        }
    }

    void runCardAiTurn(UpgradeManager& upgrades, SoundSynthesizer& audio, CoopManager* coop = nullptr) {
        int seat = liarCurrentTurn;
        if (seat < 0 || seat >= cardPlayerCount || cardSeatIsHuman[seat]) return;

        RoyalSetWinCheck aiWin = evaluateCardSet(cardHands[seat], nullptr);
        if (aiWin.valid) {
            applyCardSetScore(seat, -1, aiWin, upgrades, audio, coop);
            return;
        }

        int bestDrop = 0;
        int lowestUtility = 9999;
        for (int i = 0; i < (int)cardHands[seat].size(); ++i) {
            const auto& c = cardHands[seat][i];
            int util = 0;
            for (int j = 0; j < (int)cardHands[seat].size(); ++j) {
                if (i == j) continue;
                if (cardHands[seat][j].rank == c.rank) util += 12;
                int diff = std::abs(cardHands[seat][j].rank - c.rank);
                if (diff == 1 || diff == 2) {
                    util += 5;
                    if (cardHands[seat][j].suit == c.suit) util += 4;
                }
            }
            if (c.rank == liarBonusRank) util += 4;
            if (util < lowestUtility) {
                lowestUtility = util;
                bestDrop = i;
            }
        }

        performSeatDiscard(seat, bestDrop, upgrades, audio, coop);
    }

    static void syncGuideGameForStep(int step, CasinoGame& curGame) {
        if (step <= 2)      curGame = CasinoGame::Slots;
        else if (step <= 4) curGame = CasinoGame::Blackjack;
        else if (step <= 6) curGame = CasinoGame::Roulette;
        else if (step <= 8) curGame = CasinoGame::Craps;
        else if (step <= 10) curGame = CasinoGame::Crash;
        else if (step <= 12) curGame = CasinoGame::LiarPoker;
    }

    // --- CLICK HANDLER (WITH FULL 6-GAME MANDATORY FIRST-VISIT TUTORIAL ENFORCEMENT) ---
    MenuAction handleClick(int mx, int my, int screenW, int screenH, UpgradeManager& upgrades, SoundSynthesizer& audio,
                           CoopManager* coop = nullptr, const std::string& playerName = "") {
        int64_t& treasury = upgrades.treasury;

        // Mandatory interactive tutorial mode: covers ALL 6 games step by step!
        if (isTutorialLocked()) {
            float panelX = 20.0f;
            float panelW = 386.0f;
            float panelH = 326.0f;
            float panelY = std::max(148.0f, (float)screenH - 86.0f - panelH);
            float txtX = panelX + 162.0f;
            float txtW = panelW - 172.0f;
            float btnY = panelY + panelH - 42.0f;
            float nextW = 114.0f;
            float nextX = txtX + txtW - nextW;
            float cx = screenW * 0.5f;
            float tabY = 82.0f, tabW = 112.0f, tabH = 34.0f;

            if (guideStep == 0) {
                if (mx >= nextX && mx <= nextX + nextW && my >= btnY && my <= btnY + 28.0f) {
                    guideStep = 1;
                    audio.playChip();
                }
                return MenuAction::None;
            }
            if (guideStep == 1) {
                float betBarY = screenH - 74.0f;
                int betValues[7] = { 10, 50, 100, 250, 500, 1000, 5000 };
                float bW = 58.0f;
                for (int b = 0; b < 7; b++) {
                    float bx = 56.0f + b * (bW + 8.0f);
                    if (mx >= bx && mx <= bx + bW && my >= betBarY + 4.0f && my <= betBarY + 52.0f) {
                        setBet(betValues[b], treasury);
                        guideStep = 2;
                        audio.playChip();
                        return MenuAction::None;
                    }
                }
                return MenuAction::None;
            }
            if (guideStep == 2) {
                if (tutorialWaitingSlots) return MenuAction::None;
                float spinX = cx - 110.0f, spinY = 468.0f, spinW = 220.0f, spinH = 46.0f;
                float leverX = cx + 230.0f, leverY = 205.0f;
                bool hitSpin = (mx >= spinX && mx <= spinX + spinW && my >= spinY && my <= spinY + spinH);
                bool hitLever = (mx >= leverX - 18.0f && mx <= leverX + 44.0f && my >= leverY - 10.0f && my <= leverY + 150.0f);
                if (!isSlotsSpinning && (hitSpin || hitLever)) {
                    if (treasury < currentBet) treasury += currentBet;
                    treasury -= currentBet;
                    totalWagered += currentBet;
                    gamesPlayed++;
                    isSlotsSpinning = true;
                    slotsSpinTimer = slotsTotalDuration;
                    reelLocked[0] = reelLocked[1] = reelLocked[2] = false;
                    leverPullAnim = 1.0f;
                    tutorialWaitingSlots = true;
                    lastSlotResult = "REELS SPINNING... WATCH EACH REEL LOCK!";
                    resultColor = Color4(1.0f, 0.85f, 0.3f);
                    audio.playDice();
                }
                return MenuAction::None;
            }
            if (guideStep == 3 || guideStep == 5 || guideStep == 7 || guideStep == 9 || guideStep == 11) {
                int targetTab = (guideStep == 3) ? 1 : (guideStep == 5 ? 2 : (guideStep == 7 ? 3 : (guideStep == 9 ? 4 : 5)));
                float tx = 40.0f + (float)targetTab * (tabW + 8.0f);
                if (mx >= tx && mx <= tx + tabW && my >= tabY && my <= tabY + tabH) {
                    currentGame = static_cast<CasinoGame>(targetTab);
                    guideStep++;
                    audio.playChip();
                }
                return MenuAction::None;
            }
            if (guideStep == 4) {
                float dealX = cx - 110.0f, dealW = 220.0f, bjBtnY = 468.0f, btnH = 46.0f;
                if ((bjState == BJState::Betting || bjState == BJState::RoundOver) &&
                    mx >= dealX && mx <= dealX + dealW && my >= bjBtnY && my <= bjBtnY + btnH) {
                    if (treasury < currentBet) treasury += currentBet;
                    startBlackjack(upgrades, audio);
                    guideStep = 5;
                }
                return MenuAction::None;
            }
            if (guideStep == 6) {
                if (tutorialWaitingRoulette) return MenuAction::None;
                float spinX = cx - 110.0f, spinY = 468.0f, spinW = 220.0f;
                if (!isRouletteSpinning && mx >= spinX && mx <= spinX + spinW && my >= spinY && my <= spinY + 46.0f) {
                    if (treasury < currentBet) treasury += currentBet;
                    treasury -= currentBet;
                    totalWagered += currentBet;
                    gamesPlayed++;
                    prepareRouletteOutcome(upgrades);
                    isRouletteSpinning = true;
                    rouletteSpinTimer = rouletteSpinDuration;
                    tutorialWaitingRoulette = true;
                    lastRouletteResult = "IVORY BALL SPINNING AROUND MAHOGANY BOWL...";
                    rouletteResultColor = Color4(1.0f, 0.85f, 0.3f);
                    audio.playDice();
                }
                return MenuAction::None;
            }
            if (guideStep == 8) {
                if (tutorialWaitingCraps) return MenuAction::None;
                float rollX = cx - 110.0f, rollY = 468.0f, rollW = 220.0f;
                if (!isDiceRolling && mx >= rollX && mx <= rollX + rollW && my >= rollY && my <= rollY + 46.0f) {
                    if (treasury < currentBet) treasury += currentBet;
                    treasury -= currentBet;
                    totalWagered += currentBet;
                    gamesPlayed++;
                    isDiceRolling = true;
                    diceRollTimer = 0.72f;
                    tutorialWaitingCraps = true;
                    lastCrapsResult = "DICE BOUNCING OFF DIAMOND WALL RAIL...";
                    crapsResultColor = Color4(1.0f, 0.85f, 0.3f);
                    audio.playDice();
                }
                return MenuAction::None;
            }
            if (guideStep == 10) {
                float btnX = cx - 120.0f, btnY = 468.0f, btnW = 240.0f, btnH = 46.0f;
                if (mx >= btnX && mx <= btnX + btnW && my >= btnY && my <= btnY + btnH) {
                    if (!tutorialWaitingCrashCashout && crashState != CrashState::Flying) {
                        if (treasury < currentBet) treasury += currentBet;
                        launchTrebuchet(upgrades, audio);
                        crashPoint = std::max(20.0f, crashPoint); // Never fail mid-tutorial before Cash Out
                        tutorialWaitingCrashCashout = true;
                    } else if (crashState == CrashState::Flying) {
                        cashOutTrebuchet(treasury, audio);
                        upgrades.saveGame();
                        tutorialWaitingCrashCashout = false;
                        guideStep = 11;
                    }
                }
                return MenuAction::None;
            }
            if (guideStep == 12) {
                float tblX = 0, tblY = 0, tblW = 0, tblH = 0, tableCx = 0;
                getCardTableRect(screenW, screenH, tblX, tblY, tblW, tblH, tableCx);
                float dealX = tableCx - 135.0f, btnY = 472.0f, dealW = 270.0f, btnH = 44.0f;
                if ((liarState == LiarState::Betting || liarState == LiarState::RoundOver) &&
                    mx >= dealX && mx <= dealX + dealW && my >= btnY && my <= btnY + btnH) {
                    if (treasury < currentBet) treasury += currentBet;
                    startCardTableMatch(upgrades, audio, coop);
                    guideStep = 13;
                }
                return MenuAction::None;
            }
            if (guideStep == 13) {
                if (mx >= nextX && mx <= nextX + nextW && my >= btnY && my <= btnY + 28.0f) {
                    dismissGuideAndSave(showGuide, isTutorialForced, upgrades);
                    audio.playFanfare();
                }
                return MenuAction::None;
            }
            return MenuAction::None;
        }

        // Back Button in Top-Left
        if (mx >= 35 && mx <= 195 && my >= 18 && my <= 54) {
            if (showGuide) dismissGuideAndSave(showGuide, isTutorialForced, upgrades);
            audio.playChip();
            return MenuAction::BackToMainMenu;
        }

        // Click on Bust Observer Frame in bottom-left reopens the full 6-game guide!
        if (!showGuide) {
            float obsX = 0.0f, obsY = 0.0f, obsW = 0.0f, obsH = 0.0f;
            getObserverRect(screenH, obsX, obsY, obsW, obsH);
            if (mx >= obsX && mx <= obsX + obsW && my >= obsY && my <= obsY + obsH) {
                showGuide = true;
                isTutorialForced = false;
                guideStep = 0;
                audio.playChip();
                return MenuAction::None;
            }
        }

        // Optional Replayable Hostess Guide Controls (when unlocked)
        if (showGuide) {
            float panelX = 20.0f;
            float panelW = 386.0f;
            float panelH = 326.0f;
            float panelY = std::max(148.0f, (float)screenH - 86.0f - panelH);
            float txtX = panelX + 162.0f;
            float txtW = panelW - 172.0f;
            float btnY = panelY + panelH - 42.0f;
            float btnH = 28.0f;
            float skipX = txtX, skipW = 58.0f;
            float nextW = 94.0f, nextX = txtX + txtW - nextW;
            float backX = nextX - 58.0f;

            if (mx >= skipX && mx <= skipX + skipW && my >= btnY && my <= btnY + btnH) {
                dismissGuideAndSave(showGuide, isTutorialForced, upgrades);
                audio.playChip();
                return MenuAction::None;
            }
            if (guideStep > 0 && mx >= backX && mx <= backX + 54.0f && my >= btnY && my <= btnY + btnH) {
                guideStep--;
                syncGuideGameForStep(guideStep, currentGame);
                audio.playChip();
                return MenuAction::None;
            }
            if (mx >= nextX && mx <= nextX + nextW && my >= btnY && my <= btnY + btnH) {
                if (guideStep < GUIDE_TOTAL_STEPS - 1) {
                    guideStep++;
                    syncGuideGameForStep(guideStep, currentGame);
                } else {
                    dismissGuideAndSave(showGuide, isTutorialForced, upgrades);
                }
                audio.playChip();
                return MenuAction::None;
            }
            if (mx >= panelX && mx <= panelX + panelW && my >= panelY && my <= panelY + panelH) {
                return MenuAction::None;
            }
        }

        // [?] GUIDE Toggle Button next to Game Tabs
        if (mx >= 768 && mx <= 872 && my >= 82 && my <= 116) {
            if (showGuide) {
                dismissGuideAndSave(showGuide, isTutorialForced, upgrades);
            } else {
                showGuide = true;
                isTutorialForced = false;
                guideStep = 0;
            }
            audio.playChip();
            return MenuAction::None;
        }

        // 6 Casino Game Tabs along Top
        float tabY = 82.0f;
        float tabW = 112.0f;
        float tabH = 34.0f;
        for (int t = 0; t < 6; t++) {
            float tx = 40.0f + t * (tabW + 8.0f);
            if (mx >= tx && mx <= tx + tabW && my >= tabY && my <= tabY + tabH) {
                currentGame = static_cast<CasinoGame>(t);
                audio.playChip();
                return MenuAction::None;
            }
        }

        // --- POKER CHIP BETTING PANEL (BOTTOM) ---
        float betBarY = screenH - 74.0f;
        int betValues[7] = { 10, 50, 100, 250, 500, 1000, 5000 };
        float bW = 58.0f;
        for (int b = 0; b < 7; b++) {
            float bx = 56.0f + b * (bW + 8.0f);
            if (mx >= bx && mx <= bx + bW && my >= betBarY + 4.0f && my <= betBarY + 52.0f) {
                setBet(betValues[b], treasury);
                audio.playChip();
                return MenuAction::None;
            }
        }

        // ALL IN Button
        float allInX = 56.0f + 7 * (bW + 8.0f);
        if (mx >= allInX && mx <= allInX + 76.0f && my >= betBarY + 8.0f && my <= betBarY + 46.0f) {
            setBet(treasury, treasury);
            audio.playChip();
            return MenuAction::None;
        }

        // Steppers: [-100], [-10], [+10], [+100], [1/2], [2X]
        float stX = allInX + 88.0f;
        float sW = 44.0f;
        if (mx >= stX && mx <= stX + sW && my >= betBarY + 8.0f && my <= betBarY + 46.0f) {
            adjustBet(-100, treasury); audio.playChip(); return MenuAction::None;
        }
        if (mx >= stX + 50 && mx <= stX + 50 + sW && my >= betBarY + 8.0f && my <= betBarY + 46.0f) {
            adjustBet(-10, treasury); audio.playChip(); return MenuAction::None;
        }
        if (mx >= stX + 100 && mx <= stX + 100 + sW && my >= betBarY + 8.0f && my <= betBarY + 46.0f) {
            adjustBet(+10, treasury); audio.playChip(); return MenuAction::None;
        }
        if (mx >= stX + 150 && mx <= stX + 150 + sW && my >= betBarY + 8.0f && my <= betBarY + 46.0f) {
            adjustBet(+100, treasury); audio.playChip(); return MenuAction::None;
        }
        if (mx >= stX + 200 && mx <= stX + 200 + sW && my >= betBarY + 8.0f && my <= betBarY + 46.0f) {
            setBet(currentBet / 2, treasury); audio.playChip(); return MenuAction::None;
        }
        if (mx >= stX + 250 && mx <= stX + 250 + sW && my >= betBarY + 8.0f && my <= betBarY + 46.0f) {
            setBet(currentBet * 2, treasury); audio.playChip(); return MenuAction::None;
        }

        // --- GAME-SPECIFIC ACTIONS ---

        // 1. SLOTS
        if (currentGame == CasinoGame::Slots) {
            float cx = screenW * 0.5f;
            float spinX = cx - 110.0f, spinY = 468.0f, spinW = 220.0f, spinH = 46.0f;
            float leverX = cx + 230.0f, leverY = 205.0f;
            bool hitSpin = (mx >= spinX && mx <= spinX + spinW && my >= spinY && my <= spinY + spinH);
            bool hitLever = (mx >= leverX - 18.0f && mx <= leverX + 44.0f && my >= leverY - 10.0f && my <= leverY + 150.0f);
            if (!isSlotsSpinning && (hitSpin || hitLever)) {
                if (treasury >= currentBet && currentBet > 0) {
                    treasury -= currentBet;
                    totalWagered += currentBet;
                    gamesPlayed++;
                    isSlotsSpinning = true;
                    slotsSpinTimer = slotsTotalDuration;
                    reelLocked[0] = reelLocked[1] = reelLocked[2] = false;
                    leverPullAnim = 1.0f;
                    lastSlotResult = "REELS SPINNING... WATCH EACH REEL LOCK!";
                    resultColor = Color4(1.0f, 0.85f, 0.3f);
                    audio.playDice();
                } else {
                    lastSlotResult = "INSUFFICIENT FUNDS! SELECT LOWER CHIP OR DEPLOY MINERS!";
                    resultColor = Color4(1.0f, 0.3f, 0.3f);
                }
                return MenuAction::None;
            }
        }

        // 2. BLACKJACK
        else if (currentGame == CasinoGame::Blackjack) {
            float cx = screenW * 0.5f;
            float btnY = 468.0f, btnH = 46.0f;

            if (bjState == BJState::Betting || bjState == BJState::RoundOver) {
                float dealX = cx - 110.0f, dealW = 220.0f;
                if (mx >= dealX && mx <= dealX + dealW && my >= btnY && my <= btnY + btnH) {
                    startBlackjack(upgrades, audio);
                    return MenuAction::None;
                }
            } else if (bjState == BJState::PlayerTurn) {
                float hitX = cx - 220.0f, hitW = 100.0f;
                if (mx >= hitX && mx <= hitX + hitW && my >= btnY && my <= btnY + btnH) {
                    blackjackHit(treasury, audio); return MenuAction::None;
                }
                float standX = cx - 108.0f, standW = 108.0f;
                if (mx >= standX && mx <= standX + standW && my >= btnY && my <= btnY + btnH) {
                    blackjackStand(treasury, audio); return MenuAction::None;
                }
                float dblX = cx + 12.0f, dblW = 108.0f;
                if (mx >= dblX && mx <= dblX + dblW && my >= btnY && my <= btnY + btnH) {
                    blackjackDouble(treasury, audio); return MenuAction::None;
                }
                // Optional SPLIT or INSURANCE 2:1
                bool canSplit = (playerHand.size() == 2 && !bjDidSplitBonus && playerHand[0].getValue() == playerHand[1].getValue());
                bool canIns   = (!bjHasInsurance && !dealerHand.empty() && dealerHand[0].rank == 1);
                float spX = cx + 132.0f, spW = 108.0f;
                if (mx >= spX && mx <= spX + spW && my >= btnY && my <= btnY + btnH) {
                    if (canSplit) { blackjackSplit(treasury, audio); return MenuAction::None; }
                    if (canIns)   { blackjackInsurance(treasury, audio); return MenuAction::None; }
                }
            }
        }

        // 3. EUROPEAN ROULETTE (CLICKABLE FELT GRID 0..36 + OUTSIDE BETS!)
        else if (currentGame == CasinoGame::Roulette) {
            float cx = screenW * 0.5f;
            float gridX = cx - 35.0f;
            float gridY = 165.0f;
            float cellW = 34.0f, cellH = 38.0f;
            // Zero box on left of 3x12 grid
            if (mx >= gridX - 42.0f && mx <= gridX - 4.0f && my >= gridY && my <= gridY + cellH * 3.0f) {
                rouletteBet = RouletteBetType::Straight;
                rouletteStraightNumber = 0;
                audio.playChip();
                return MenuAction::None;
            }
            // 1..36 grid (12 columns x 3 rows: row 0 = 3,6,9.., row 1 = 2,5,8.., row 2 = 1,4,7..)
            for (int col = 0; col < 12; ++col) {
                for (int row = 0; row < 3; ++row) {
                    float bx = gridX + col * cellW;
                    float by = gridY + row * cellH;
                    if (mx >= bx && mx <= bx + cellW && my >= by && my <= by + cellH) {
                        rouletteStraightNumber = col * 3 + (3 - row);
                        rouletteBet = RouletteBetType::Straight;
                        audio.playChip();
                        return MenuAction::None;
                    }
                }
            }
            // Dozens Row (y = gridY + 3*cellH + 6)
            float dozY = gridY + cellH * 3.0f + 8.0f;
            float dozW = (12.0f * cellW - 8.0f) / 3.0f;
            for (int d = 0; d < 3; ++d) {
                float dx = gridX + d * (dozW + 4.0f);
                if (mx >= dx && mx <= dx + dozW && my >= dozY && my <= dozY + 30.0f) {
                    rouletteBet = static_cast<RouletteBetType>(6 + d);
                    audio.playChip();
                    return MenuAction::None;
                }
            }
            // Outside Even-Money Row (1-18, EVEN, RED, BLACK, ODD, 19-36)
            float outY = dozY + 36.0f;
            float outW = (12.0f * cellW - 20.0f) / 6.0f;
            RouletteBetType outMap[6] = {
                RouletteBetType::Low, RouletteBetType::Even, RouletteBetType::Red,
                RouletteBetType::Black, RouletteBetType::Odd, RouletteBetType::High
            };
            for (int b = 0; b < 6; ++b) {
                float ox = gridX + b * (outW + 4.0f);
                if (mx >= ox && mx <= ox + outW && my >= outY && my <= outY + 32.0f) {
                    rouletteBet = outMap[b];
                    audio.playChip();
                    return MenuAction::None;
                }
            }

            // SPIN WHEEL Button
            float spinX = cx - 110.0f, spinY = 468.0f, spinW = 220.0f;
            if (!isRouletteSpinning && mx >= spinX && mx <= spinX + spinW && my >= spinY && my <= spinY + 46.0f) {
                if (treasury >= currentBet && currentBet > 0) {
                    treasury -= currentBet;
                    totalWagered += currentBet;
                    gamesPlayed++;
                    prepareRouletteOutcome(upgrades);
                    isRouletteSpinning = true;
                    rouletteSpinTimer = rouletteSpinDuration;
                    lastRouletteResult = "IVORY BALL SPINNING AROUND MAHOGANY BOWL...";
                    rouletteResultColor = Color4(1.0f, 0.85f, 0.3f);
                    audio.playDice();
                } else {
                    lastRouletteResult = "INSUFFICIENT FUNDS IN TREASURY!";
                    rouletteResultColor = Color4(1.0f, 0.3f, 0.3f);
                }
                return MenuAction::None;
            }
        }

        // 4. CRAPS / DICE
        else if (currentGame == CasinoGame::Craps) {
            float cx = screenW * 0.5f;
            float cRowY = 368.0f, cW = 114.0f, cH = 36.0f;
            for (int b = 0; b < 6; b++) {
                float bx = cx - 360.0f + b * (cW + 7.0f);
                if (mx >= bx && mx <= bx + cW && my >= cRowY && my <= cRowY + cH) {
                    crapsBet = static_cast<CrapsBetType>(b);
                    audio.playChip();
                    return MenuAction::None;
                }
            }
            float rollX = cx - 110.0f, rollY = 468.0f, rollW = 220.0f;
            if (!isDiceRolling && mx >= rollX && mx <= rollX + rollW && my >= rollY && my <= rollY + 46.0f) {
                if (treasury >= currentBet && currentBet > 0) {
                    treasury -= currentBet;
                    totalWagered += currentBet;
                    gamesPlayed++;
                    isDiceRolling = true;
                    diceRollTimer = 0.72f;
                    lastCrapsResult = "DICE BOUNCING OFF DIAMOND WALL RAIL...";
                    crapsResultColor = Color4(1.0f, 0.85f, 0.3f);
                    audio.playDice();
                } else {
                    lastCrapsResult = "INSUFFICIENT FUNDS IN TREASURY!";
                    crapsResultColor = Color4(1.0f, 0.3f, 0.3f);
                }
                return MenuAction::None;
            }
        }

        // 5. TREBUCHET CRASH
        else if (currentGame == CasinoGame::Crash) {
            float btnX = screenW * 0.5f - 120.0f, btnY = 468.0f, btnW = 240.0f, btnH = 46.0f;
            if (crashState == CrashState::Waiting || crashState == CrashState::Crashed || crashState == CrashState::CashedOut) {
                if (mx >= btnX && mx <= btnX + btnW && my >= btnY && my <= btnY + btnH) {
                    launchTrebuchet(upgrades, audio);
                    return MenuAction::None;
                }
            } else if (crashState == CrashState::Flying) {
                if (mx >= btnX && mx <= btnX + btnW && my >= btnY && my <= btnY + btnH) {
                    cashOutTrebuchet(treasury, audio);
                    return MenuAction::None;
                }
            }
        }

        // 6. ROYAL CARDS TABLE CLICKS (ROOM LOBBY + 2..8P SEATS + 2-CLICK DISCARD / WIN / STEAL)
        else if (currentGame == CasinoGame::LiarPoker) {
            float barY = 119.0f, barH = 23.0f;

            // Player Count Selector [2P]..[8P] on right side above table
            if ((liarState == LiarState::Betting || liarState == LiarState::RoundOver) && (!coop || !coop->isGuest())) {
                float selBaseX = (float)screenW - 278.0f;
                for (int k = 0; k < 7; ++k) {
                    float sx = selBaseX + (float)k * 35.0f;
                    if (mx >= sx && mx <= sx + 32.0f && my >= barY && my <= barY + barH) {
                        cardPlayerCount = k + 2;
                        cardDeckCountUsed = getDeckCountForSeats(cardPlayerCount);
                        selectedCardIdx = -1;
                        liarMessage = "TABLE SET TO " + std::to_string(cardPlayerCount) + "P (" +
                                      std::to_string(cardDeckCountUsed) + "x52 DECKS, " +
                                      std::to_string(getCardsPerPlayerForSeats(cardPlayerCount)) + " CARDS/SEAT)";
                        liarMsgColor = Color4(0.55f, 0.96f, 1.0f);
                        audio.playChip();
                        broadcastCardRoomSnapshot(coop);
                        return MenuAction::None;
                    }
                }
            }

            // Multiplayer Room Controls (y = 119..142, x = 438..856)
            if (coop) {
                std::string cleanName = sanitizeCardPlayerName(playerName);
                if (!coop->isInRoom()) {
                    // [HOST ROOM]
                    if (mx >= 438.0f && mx <= 530.0f && my >= barY && my <= barY + barH) {
                        cardRoomCodeFocused = false;
                        coop->requireWifiCheck = false;
                        if (coop->hostRoom(cleanName, 0, 0)) {
                            syncCardRosterFromCoop(*coop);
                            liarMessage = "CARD ROOM OPEN! Share Code [" + coop->roomCode + "] — Up to " +
                                          std::to_string(cardPlayerCount) + "P + Bot Backfill!";
                            liarMsgColor = Color4(0.42f, 1.0f, 0.56f);
                        } else {
                            liarMessage = coop->statusBanner;
                            liarMsgColor = Color4(1.0f, 0.45f, 0.45f);
                        }
                        audio.playChip();
                        return MenuAction::None;
                    }
                    // Room Code Input Box
                    if (mx >= 536.0f && mx <= 618.0f && my >= barY && my <= barY + barH) {
                        cardRoomCodeFocused = true;
                        audio.playUiClick();
                        return MenuAction::None;
                    }
                    // [JOIN]
                    if (mx >= 624.0f && mx <= 672.0f && my >= barY && my <= barY + barH) {
                        cardRoomCodeFocused = false;
                        coop->requireWifiCheck = false;
                        if (coop->joinRoomByCode(cardRoomCodeInput, cleanName)) {
                            liarMessage = "JOINED ROOM [" + cardRoomCodeInput + "]! Waiting for Host to start...";
                            liarMsgColor = Color4(0.45f, 1.0f, 0.58f);
                        } else {
                            liarMessage = coop->statusBanner;
                            liarMsgColor = Color4(1.0f, 0.72f, 0.30f);
                        }
                        audio.playChip();
                        return MenuAction::None;
                    }
                    // Quick-join discovered LAN room
                    if (!coop->discoveredRooms.empty() && mx >= 678.0f && mx <= 856.0f && my >= barY && my <= barY + barH) {
                        cardRoomCodeFocused = false;
                        const auto& dr = coop->discoveredRooms[0];
                        coop->requireWifiCheck = false;
                        if (coop->joinRoom(dr.hostIp, dr.tcpPort, dr.roomCode, cleanName)) {
                            liarMessage = "JOINED LAN ROOM [" + std::string(dr.roomCode) + "]!";
                            liarMsgColor = Color4(0.45f, 1.0f, 0.58f);
                        }
                        audio.playChip();
                        return MenuAction::None;
                    }
                } else {
                    // [LEAVE ROOM]
                    if (mx >= 664.0f && mx <= 732.0f && my >= barY && my <= barY + barH) {
                        coop->closeRoom();
                        cardLocalSeat = 0;
                        selectedCardIdx = -1;
                        guestAnteCharged = false;
                        guestSettledRound = false;
                        syncCardRosterFromCoop(*coop);
                        liarMessage = "LEFT MULTIPLAYER CARD ROOM. Back to Solo + Bots.";
                        liarMsgColor = Color4(0.96f, 0.85f, 0.35f);
                        audio.playUiClick();
                        return MenuAction::None;
                    }
                }
            }
            cardRoomCodeFocused = false;

            float tblX = 0, tblY = 0, tblW = 0, tblH = 0, tableCx = 0;
            getCardTableRect(screenW, screenH, tblX, tblY, tblW, tblH, tableCx);
            float btnY = 472.0f, btnH = 44.0f;
            int mySeat = std::clamp(cardLocalSeat, 0, cardPlayerCount - 1);

            if (liarState == LiarState::Betting || liarState == LiarState::RoundOver) {
                float dealX = tableCx - 135.0f, dealW = 270.0f;
                if (mx >= dealX && mx <= dealX + dealW && my >= btnY && my <= btnY + btnH) {
                    startCardTableMatch(upgrades, audio, coop);
                    return MenuAction::None;
                }
            } else if (liarState == LiarState::StealWindow) {
                if (playerStealWin.valid && liarStealFromSeat != mySeat) {
                    float stX = tableCx - 245.0f, stW = 260.0f;
                    if (mx >= stX && mx <= stX + stW && my >= btnY && my <= btnY + btnH) {
                        handleLocalClaimWin(upgrades, audio, coop);
                        return MenuAction::None;
                    }
                }
                float passX = tableCx + 30.0f, passW = 160.0f;
                if (mx >= passX && mx <= passX + passW && my >= btnY && my <= btnY + btnH) {
                    handleLocalPassSteal(upgrades, audio, coop);
                    audio.playUiClick();
                    return MenuAction::None;
                }
            } else if (liarState == LiarState::Playing && liarCurrentTurn == mySeat && playerSelfWin.valid) {
                float pokX = tableCx - 140.0f, pokW = 280.0f;
                if (mx >= pokX && mx <= pokX + pokW && my >= btnY && my <= btnY + btnH) {
                    selectedCardIdx = -1;
                    handleLocalClaimWin(upgrades, audio, coop);
                    return MenuAction::None;
                }
            }

            // 2-Click Card Selection / Discard on Player's Hand (works in Playing / StealWindow)
            if (liarState == LiarState::Playing || liarState == LiarState::StealWindow) {
                int nCards = (int)cardHands[mySeat].size();
                if (nCards > 0) {
                    float gap = (nCards > 8) ? 5.0f : 8.0f;
                    float cW = std::min(74.0f, (tblW - 84.0f) / std::max(1, nCards) - gap);
                    float cH = 92.0f;
                    float totalW = (float)nCards * cW + (float)std::max(0, nCards - 1) * gap;
                    float startX = tableCx - totalW * 0.5f;
                    float cardY = tblY + tblH - cH - 14.0f;
                    const auto& activeWin = (liarState == LiarState::StealWindow) ? playerStealWin : playerSelfWin;
                    for (int i = 0; i < nCards; ++i) {
                        bool inSet = activeWin.valid &&
                            (std::find(activeWin.usedIndices.begin(), activeWin.usedIndices.end(), i) != activeWin.usedIndices.end());
                        float liftY = (i == selectedCardIdx) ? (cardY - 22.0f) : (inSet ? (cardY - 9.0f) : cardY);
                        float kx = startX + (float)i * (cW + gap);
                        if (mx >= kx && mx <= kx + cW && my >= liftY && my <= cardY + cH) {
                            if (selectedCardIdx != i) {
                                // 1st click: lift card ONLY (do NOT discard!)
                                selectedCardIdx = i;
                                audio.playUiClick();
                                return MenuAction::None;
                            }
                            // 2nd click on same lifted card: discard if it's our turn to play, else lower it
                            selectedCardIdx = -1;
                            if (liarState == LiarState::Playing && liarCurrentTurn == mySeat) {
                                handleLocalCardDiscard(i, upgrades, audio, coop);
                            } else {
                                audio.playUiClick();
                            }
                            return MenuAction::None;
                        }
                    }
                }
                if (liarState == LiarState::Playing && liarCurrentTurn == mySeat && !playerSelfWin.valid &&
                    selectedCardIdx >= 0 && selectedCardIdx < (int)cardHands[mySeat].size() &&
                    mx >= tableCx - 200.0f && mx <= tableCx + 200.0f && my >= btnY && my <= btnY + btnH) {
                    int idx = selectedCardIdx;
                    selectedCardIdx = -1;
                    handleLocalCardDiscard(idx, upgrades, audio, coop);
                    return MenuAction::None;
                }
                selectedCardIdx = -1;
            }
        }

        return MenuAction::None;
    }

    // --- 2D CASINO VECTOR ART HELPERS ---
    static void drawCircleFilled(float cx, float cy, float r, const Color4& col, int segs = 28) {
        glDisable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glBegin(GL_TRIANGLE_FAN);
        glColor4f(col.r, col.g, col.b, col.a);
        glVertex2f(cx, cy);
        for (int i = 0; i <= segs; ++i) {
            float a = (float)i / (float)segs * 6.2831853f;
            glVertex2f(cx + std::cos(a) * r, cy + std::sin(a) * r);
        }
        glEnd();
    }

    static void drawCircleOutline(float cx, float cy, float r, float lw, const Color4& col, int segs = 28) {
        glDisable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glLineWidth(lw);
        glBegin(GL_LINE_LOOP);
        glColor4f(col.r, col.g, col.b, col.a);
        for (int i = 0; i < segs; ++i) {
            float a = (float)i / (float)segs * 6.2831853f;
            glVertex2f(cx + std::cos(a) * r, cy + std::sin(a) * r);
        }
        glEnd();
        glLineWidth(1.0f);
    }

    static void drawPokerChip(float cx, float cy, float r, const Color4& bodyCol, bool selected, const std::string& label) {
        // Drop shadow
        drawCircleFilled(cx + 2.0f, cy + 3.0f, r, Color4(0.01f, 0.02f, 0.02f, 0.60f), 24);
        // Clay disc base
        drawCircleFilled(cx, cy, r, bodyCol, 28);
        // 6 white outer clay edge inlays
        glDisable(GL_TEXTURE_2D);
        glLineWidth(3.2f);
        glBegin(GL_LINES);
        glColor4f(0.96f, 0.96f, 0.94f, 0.90f);
        for (int k = 0; k < 6; ++k) {
            float a = (float)k * 1.0471975f + 0.25f;
            glVertex2f(cx + std::cos(a) * (r * 0.72f), cy + std::sin(a) * (r * 0.72f));
            glVertex2f(cx + std::cos(a) * (r * 0.96f), cy + std::sin(a) * (r * 0.96f));
        }
        glEnd();
        glLineWidth(1.0f);
        // Inner white/gold face disc
        drawCircleFilled(cx, cy, r * 0.62f, Color4(0.95f, 0.93f, 0.86f, 0.95f), 22);
        drawCircleOutline(cx, cy, r * 0.64f, 1.4f, Color4(0.88f, 0.68f, 0.20f), 22);
        if (selected) {
            drawCircleOutline(cx, cy, r + 3.0f, 2.4f, Color4(1.0f, 0.92f, 0.30f), 28);
        } else {
            drawCircleOutline(cx, cy, r, 1.2f, Color4(0.08f, 0.08f, 0.10f, 0.85f), 28);
        }
        UIRenderer::drawStringCentered(label, cx, cy - 5.0f, 9.5f, Color4(0.10f, 0.10f, 0.14f));
    }

    static void drawCardSuitIcon(float cx, float cy, float s, int suit, const Color4& col) {
        glDisable(GL_TEXTURE_2D);
        glColor4f(col.r, col.g, col.b, col.a);
        if (suit == 2) {
            // Diamond
            glBegin(GL_TRIANGLE_FAN);
            glVertex2f(cx, cy - s);
            glVertex2f(cx + s * 0.78f, cy);
            glVertex2f(cx, cy + s);
            glVertex2f(cx - s * 0.78f, cy);
            glEnd();
        } else if (suit == 1) {
            // Heart (two upper lobes + lower point)
            drawCircleFilled(cx - s * 0.36f, cy - s * 0.25f, s * 0.42f, col, 14);
            drawCircleFilled(cx + s * 0.36f, cy - s * 0.25f, s * 0.42f, col, 14);
            glBegin(GL_TRIANGLES);
            glColor4f(col.r, col.g, col.b, col.a);
            glVertex2f(cx - s * 0.76f, cy - s * 0.10f);
            glVertex2f(cx + s * 0.76f, cy - s * 0.10f);
            glVertex2f(cx, cy + s * 0.95f);
            glEnd();
        } else if (suit == 0) {
            // Spade (top point + twin lower lobes + stem)
            drawCircleFilled(cx - s * 0.36f, cy + s * 0.18f, s * 0.38f, col, 14);
            drawCircleFilled(cx + s * 0.36f, cy + s * 0.18f, s * 0.38f, col, 14);
            glBegin(GL_TRIANGLES);
            glColor4f(col.r, col.g, col.b, col.a);
            glVertex2f(cx, cy - s * 0.95f);
            glVertex2f(cx - s * 0.74f, cy + s * 0.15f);
            glVertex2f(cx + s * 0.74f, cy + s * 0.15f);
            glVertex2f(cx, cy + s * 0.20f);
            glVertex2f(cx - s * 0.28f, cy + s * 0.92f);
            glVertex2f(cx + s * 0.28f, cy + s * 0.92f);
            glEnd();
        } else {
            // Club (three lobes + stem)
            drawCircleFilled(cx, cy - s * 0.42f, s * 0.36f, col, 14);
            drawCircleFilled(cx - s * 0.40f, cy + s * 0.12f, s * 0.36f, col, 14);
            drawCircleFilled(cx + s * 0.40f, cy + s * 0.12f, s * 0.36f, col, 14);
            glBegin(GL_TRIANGLES);
            glColor4f(col.r, col.g, col.b, col.a);
            glVertex2f(cx, cy + s * 0.10f);
            glVertex2f(cx - s * 0.26f, cy + s * 0.92f);
            glVertex2f(cx + s * 0.26f, cy + s * 0.92f);
            glEnd();
        }
    }

    static void drawSlotSymbol(float cx, float cy, float sz, int symIdx) {
        if (symIdx == 0) {
            // 777 Royal Gold Crown
            drawCircleFilled(cx, cy, sz * 0.85f, Color4(0.32f, 0.22f, 0.04f, 0.45f), 20);
            glBegin(GL_TRIANGLES);
            glColor4f(1.0f, 0.86f, 0.20f, 1.0f);
            glVertex2f(cx - sz * 0.68f, cy + sz * 0.28f);
            glVertex2f(cx - sz * 0.54f, cy - sz * 0.45f);
            glVertex2f(cx - sz * 0.18f, cy + sz * 0.28f);
            glVertex2f(cx - sz * 0.26f, cy + sz * 0.28f);
            glVertex2f(cx,              cy - sz * 0.62f);
            glVertex2f(cx + sz * 0.26f, cy + sz * 0.28f);
            glVertex2f(cx + sz * 0.18f, cy + sz * 0.28f);
            glVertex2f(cx + sz * 0.54f, cy - sz * 0.45f);
            glVertex2f(cx + sz * 0.68f, cy + sz * 0.28f);
            glEnd();
            UIRenderer::drawRect(cx - sz * 0.68f, cy + sz * 0.26f, sz * 1.36f, sz * 0.22f, Color4(0.95f, 0.74f, 0.16f));
            UIRenderer::drawStringCentered("777", cx, cy + sz * 0.55f, 12.0f, Color4(1.0f, 0.92f, 0.30f));
        } else if (symIdx == 1) {
            // Faceted Diamond Gem
            glBegin(GL_TRIANGLE_FAN);
            glColor4f(0.45f, 0.98f, 1.0f, 1.0f);
            glVertex2f(cx, cy - sz * 0.10f);
            glColor4f(0.18f, 0.74f, 0.96f, 1.0f);
            glVertex2f(cx - sz * 0.42f, cy - sz * 0.52f);
            glVertex2f(cx + sz * 0.42f, cy - sz * 0.52f);
            glVertex2f(cx + sz * 0.68f, cy - sz * 0.12f);
            glVertex2f(cx, cy + sz * 0.65f);
            glVertex2f(cx - sz * 0.68f, cy - sz * 0.12f);
            glVertex2f(cx - sz * 0.42f, cy - sz * 0.52f);
            glEnd();
            UIRenderer::drawStringCentered("GEM", cx, cy + sz * 0.68f, 10.0f, Color4(0.55f, 0.98f, 1.0f));
        } else if (symIdx == 2) {
            // Crossed Swords
            glLineWidth(4.0f);
            glBegin(GL_LINES);
            glColor4f(0.84f, 0.92f, 0.98f, 1.0f);
            glVertex2f(cx - sz * 0.55f, cy + sz * 0.45f); glVertex2f(cx + sz * 0.55f, cy - sz * 0.55f);
            glVertex2f(cx + sz * 0.55f, cy + sz * 0.45f); glVertex2f(cx - sz * 0.55f, cy - sz * 0.55f);
            glColor4f(0.96f, 0.77f, 0.24f, 1.0f);
            glVertex2f(cx - sz * 0.48f, cy + sz * 0.16f); glVertex2f(cx - sz * 0.20f, cy + sz * 0.44f);
            glVertex2f(cx + sz * 0.48f, cy + sz * 0.16f); glVertex2f(cx + sz * 0.20f, cy + sz * 0.44f);
            glEnd();
            glLineWidth(1.0f);
            UIRenderer::drawStringCentered("BLADE", cx, cy + sz * 0.58f, 10.0f, Color4(0.45f, 1.0f, 0.58f));
        } else if (symIdx == 3) {
            // Gold Bullion Bars
            for (int k = 0; k < 2; ++k) {
                float by = cy - sz * 0.38f + (float)k * (sz * 0.38f);
                UIRenderer::drawRect(cx - sz * 0.58f, by, sz * 1.16f, sz * 0.28f, Color4(0.96f, 0.78f, 0.20f), true, Color4(1.0f, 0.94f, 0.55f));
            }
            UIRenderer::drawStringCentered("GOLD", cx, cy + sz * 0.52f, 10.5f, Color4(1.0f, 0.88f, 0.28f));
        } else if (symIdx == 4) {
            // Twin Ruby Cherries
            glLineWidth(2.2f);
            glBegin(GL_LINES);
            glColor4f(0.32f, 0.88f, 0.36f, 1.0f);
            glVertex2f(cx, cy - sz * 0.55f); glVertex2f(cx - sz * 0.28f, cy + sz * 0.10f);
            glVertex2f(cx, cy - sz * 0.55f); glVertex2f(cx + sz * 0.28f, cy + sz * 0.10f);
            glEnd();
            glLineWidth(1.0f);
            drawCircleFilled(cx - sz * 0.30f, cy + sz * 0.16f, sz * 0.25f, Color4(0.94f, 0.18f, 0.24f), 16);
            drawCircleFilled(cx + sz * 0.30f, cy + sz * 0.16f, sz * 0.25f, Color4(0.94f, 0.18f, 0.24f), 16);
            UIRenderer::drawStringCentered("CHERRY", cx, cy + sz * 0.54f, 10.0f, Color4(1.0f, 0.55f, 0.55f));
        } else {
            // Skull
            drawCircleFilled(cx, cy - sz * 0.10f, sz * 0.44f, Color4(0.84f, 0.82f, 0.86f), 18);
            UIRenderer::drawRect(cx - sz * 0.22f, cy + sz * 0.20f, sz * 0.44f, sz * 0.24f, Color4(0.84f, 0.82f, 0.86f));
            drawCircleFilled(cx - sz * 0.16f, cy - sz * 0.12f, sz * 0.10f, Color4(0.95f, 0.18f, 0.18f), 10);
            drawCircleFilled(cx + sz * 0.16f, cy - sz * 0.12f, sz * 0.10f, Color4(0.95f, 0.18f, 0.18f), 10);
            UIRenderer::drawStringCentered("SKULL", cx, cy + sz * 0.55f, 10.0f, Color4(0.95f, 0.35f, 0.35f));
        }
    }

    void drawSpotlightRing(float x, float y, float w, float h, const std::string& hint) const {
        float pulse = 0.65f + 0.35f * std::sin(guideAnimTime * 7.5f);
        float bob = std::sin(guideAnimTime * 6.5f) * 4.0f;
        UIRenderer::drawRect(x - 4.0f, y - 4.0f, w + 8.0f, h + 8.0f, Color4(1.0f, 0.88f, 0.24f, 0.14f * pulse), true, Color4(1.0f, 0.92f, 0.28f, 0.95f));
        UIRenderer::drawRect(x - 7.0f, y - 7.0f, w + 14.0f, h + 14.0f, Color4(0, 0, 0, 0), true, Color4(1.0f, 0.86f, 0.22f, 0.55f * pulse));
        if (!hint.empty()) {
            float bx = x + w * 0.5f - 54.0f;
            float by = (y > 46.0f) ? (y - 30.0f + bob) : (y + h + 10.0f - bob);
            UIRenderer::drawRect(bx, by, 108.0f, 20.0f, Color4(0.96f, 0.78f, 0.16f, 0.98f), true, Color4(1, 1, 1));
            UIRenderer::drawStringCentered(hint, x + w * 0.5f, by + 4.5f, 9.2f, Color4(0.06f, 0.06f, 0.08f));
        }
    }

    // --- RENDERING ---
    void render(int screenW, int screenH, int64_t treasury, const UpgradeManager& upgrades, CoopManager* coop = nullptr) {
        Renderer3D::setup2DProjection(screenW, screenH);

        // 1. Mahogany Wood & Deep Vegas Emerald Baize Table Floor
        UIRenderer::drawRect(0, 0, (float)screenW, (float)screenH, Color4(0.07f, 0.04f, 0.03f, 1.0f)); // Mahogany surround
        UIRenderer::drawRect(16, 72, (float)screenW - 32.0f, (float)screenH - 160.0f, Color4(0.04f, 0.18f, 0.10f, 0.98f), true, Color4(0.88f, 0.68f, 0.22f, 0.85f));
        UIRenderer::drawRect(22, 78, (float)screenW - 44.0f, (float)screenH - 172.0f, Color4(0, 0, 0, 0), true, Color4(0.96f, 0.77f, 0.24f, 0.30f));

        // Subtle overhead Vegas Casino Spotlight Cone on Felt Center
        drawCircleFilled((float)screenW * 0.5f, (float)screenH * 0.45f, 340.0f, Color4(0.10f, 0.36f, 0.20f, 0.22f), 36);
        drawCircleFilled((float)screenW * 0.5f, (float)screenH * 0.45f, 210.0f, Color4(0.14f, 0.44f, 0.24f, 0.18f), 32);

        // 2. Top Navigation Bar
        UIRenderer::drawRect(0, 0, (float)screenW, 70, Color4(0.06f, 0.08f, 0.12f, 0.98f), true, Color4(0.96f, 0.77f, 0.24f, 0.85f));

        // Back to Menu Button (dimmed if mandatory tutorial active)
        UIRenderer::drawRect(35, 18, 160, 36,
                             isTutorialLocked() ? Color4(0.14f, 0.16f, 0.20f, 0.55f) : Color4(0.20f, 0.25f, 0.35f, 0.92f),
                             true, isTutorialLocked() ? Color4(0.45f, 0.42f, 0.32f, 0.4f) : Color4(0.96f, 0.77f, 0.24f, 0.85f));
        UIRenderer::drawString("< MAIN MENU", 52, 28, 13, isTutorialLocked() ? Color4(0.55f, 0.55f, 0.55f) : Color4(0.96f, 0.77f, 0.24f));

        // Title
        UIRenderer::drawString("ROYAL HIGH-ROLLER CASINO & WAGERING DEN", screenW * 0.5f - 240, 16, 20, Color4(0.96f, 0.77f, 0.24f));
        UIRenderer::drawString("AUTHENTIC LAS VEGAS TABLE GAMES & EXCLUSIVE MEDIEVAL BETTING MINIGAMES", screenW * 0.5f - 270, 42, 11, Color4(0.7f, 0.88f, 0.95f));

        // Coin Balance on Top-Right
        UIRenderer::drawRect(screenW - 255, 18, 220, 36, Color4(0.12f, 0.16f, 0.22f, 0.92f), true, Color4(1.0f, 0.85f, 0.2f, 0.85f));
        UIRenderer::drawString("COINS: " + formatCurrency(treasury) + " COINS", screenW - 242, 28, 12.2f, Color4(1.0f, 0.88f, 0.25f));

        // 3. 6 Game Navigation Tabs
        float tabY = 82.0f, tabW = 112.0f, tabH = 34.0f;
        const char* tabNames[6] = { "SLOTS", "BLACKJACK", "ROULETTE", "CRAPS DICE", "TREBUCHET", "ROYAL CARDS" };
        for (int t = 0; t < 6; t++) {
            float tx = 40.0f + t * (tabW + 8.0f);
            bool isSel = (currentGame == static_cast<CasinoGame>(t));
            Color4 bg = isSel ? Color4(0.96f, 0.77f, 0.24f, 0.96f) : Color4(0.10f, 0.14f, 0.20f, 0.88f);
            Color4 border = isSel ? Color4(1.0f, 1.0f, 1.0f) : Color4(0.96f, 0.77f, 0.24f, 0.45f);
            Color4 textCol = isSel ? Color4(0.08f, 0.08f, 0.10f) : Color4(0.85f, 0.90f, 0.95f);

            UIRenderer::drawRect(tx, tabY, tabW, tabH, bg, true, border);
            UIRenderer::drawString(tabNames[t], tx + 8, tabY + 9, 10.5f, textCol);
        }

        // [?] GUIDE Toggle Button
        {
            float gx = 768.0f, gw = 104.0f;
            Color4 gBg = showGuide ? Color4(0.14f, 0.44f, 0.28f, 0.96f) : Color4(0.10f, 0.16f, 0.22f, 0.90f);
            Color4 gBd = showGuide ? Color4(0.98f, 0.84f, 0.30f) : Color4(0.35f, 0.85f, 0.55f, 0.8f);
            UIRenderer::drawRect(gx, tabY, gw, tabH, gBg, true, gBd);
            UIRenderer::drawString("[?] GUIDE", gx + 14.0f, tabY + 9.0f, 10.5f, Color4(0.98f, 0.88f, 0.36f));
        }

        // First-3 Lucky Streak Pill (Games 1..5) OR Pure 1/52 Fair-Play + Room Lobby Bar (Royal Cards)
        int gIdx = std::clamp(static_cast<int>(currentGame), 0, 5);
        if (gIdx == 5) {
            int decksNow = getDeckCountForSeats(cardPlayerCount);
            UIRenderer::drawRect(40.0f, 119.0f, 390.0f, 23.0f, Color4(0.08f, 0.28f, 0.22f, 0.95f), true, Color4(0.38f, 0.96f, 0.72f));
            UIRenderer::drawString("FAIR 1/52: " + std::to_string(decksNow) + "x52 SHUFFLED DECK(S) • ZERO RIGGING",
                                   48.0f, 125.0f, 9.2f, Color4(0.48f, 1.0f, 0.78f));

            // Multiplayer Room Bar (x = 438 .. 856, y = 119..142)
            float barY = 119.0f, barH = 23.0f;
            if (coop && coop->isInRoom()) {
                UIRenderer::drawRect(438.0f, barY, 220.0f, barH, Color4(0.10f, 0.32f, 0.18f, 0.96f), true, Color4(0.45f, 1.0f, 0.58f));
                UIRenderer::drawString("ROOM: " + coop->roomCode + " (" + std::to_string(coop->countPlayers()) + "P HUMAN)",
                                       446.0f, barY + 5.5f, 8.9f, Color4(0.50f, 1.0f, 0.62f));
                UIRenderer::drawRect(664.0f, barY, 68.0f, barH, Color4(0.42f, 0.14f, 0.14f, 0.95f), true, Color4(1.0f, 0.55f, 0.55f));
                UIRenderer::drawStringCentered("LEAVE", 698.0f, barY + 5.5f, 8.8f, Color4(1, 1, 1));
            } else {
                UIRenderer::drawRect(438.0f, barY, 92.0f, barH, Color4(0.16f, 0.36f, 0.62f, 0.95f), true, Color4(0.55f, 0.90f, 1.0f));
                UIRenderer::drawStringCentered("HOST ROOM", 484.0f, barY + 5.5f, 8.7f, Color4(1, 1, 1));

                Color4 boxBd = cardRoomCodeFocused ? Color4(1.0f, 0.90f, 0.25f) : Color4(0.55f, 0.65f, 0.75f);
                UIRenderer::drawRect(536.0f, barY, 82.0f, barH, Color4(0.06f, 0.08f, 0.12f, 0.95f), true, boxBd);
                std::string codeTxt = cardRoomCodeInput.empty() ? (cardRoomCodeFocused ? "|" : "CODE...") : (cardRoomCodeFocused ? (cardRoomCodeInput + "|") : cardRoomCodeInput);
                UIRenderer::drawString(codeTxt, 543.0f, barY + 5.5f, 9.0f, cardRoomCodeInput.empty() ? Color4(0.6f, 0.65f, 0.7f) : Color4(0.98f, 0.90f, 0.35f));

                UIRenderer::drawRect(624.0f, barY, 48.0f, barH, Color4(0.18f, 0.52f, 0.28f, 0.95f), true, Color4(0.45f, 1.0f, 0.58f));
                UIRenderer::drawStringCentered("JOIN", 648.0f, barY + 5.5f, 8.8f, Color4(1, 1, 1));

                if (coop && !coop->discoveredRooms.empty()) {
                    const auto& dr = coop->discoveredRooms[0];
                    UIRenderer::drawRect(678.0f, barY, 178.0f, barH, Color4(0.24f, 0.32f, 0.12f, 0.95f), true, Color4(0.98f, 0.85f, 0.30f));
                    UIRenderer::drawString("LAN: " + std::string(dr.roomCode) + " (" + std::to_string((int)dr.playerCount) + "P)",
                                           685.0f, barY + 5.5f, 8.4f, Color4(0.98f, 0.90f, 0.40f));
                }
            }

            // Seat Count Selector [2P][3P][4P][5P][6P][7P][8P]
            float selBaseX = (float)screenW - 278.0f;
            for (int k = 0; k < 7; ++k) {
                int seats = k + 2;
                float sx = selBaseX + (float)k * 35.0f;
                bool activeS = (cardPlayerCount == seats);
                Color4 sBg = activeS ? Color4(0.96f, 0.77f, 0.24f, 0.96f) : Color4(0.10f, 0.14f, 0.20f, 0.88f);
                Color4 sBd = activeS ? Color4(1.0f, 1.0f, 1.0f) : Color4(0.55f, 0.75f, 0.65f, 0.55f);
                Color4 sTx = activeS ? Color4(0.06f, 0.06f, 0.08f) : Color4(0.85f, 0.92f, 0.95f);
                UIRenderer::drawRect(sx, barY, 32.0f, barH, sBg, true, sBd);
                UIRenderer::drawStringCentered(std::to_string(seats) + "P", sx + 16.0f, barY + 5.5f, 8.8f, sTx);
            }
        } else {
            int luckLeft = std::max(0, 3 - upgrades.casinoFirstFivePlays[gIdx]);
            if (luckLeft > 0) {
                UIRenderer::drawRect(40.0f, 120.0f, 395.0f, 22.0f, Color4(0.12f, 0.34f, 0.18f, 0.95f), true, Color4(0.4f, 1.0f, 0.55f));
                UIRenderer::drawString("FIRST-3 LUCKY STREAK: " + std::to_string(luckLeft) + "/3 GUARANTEED BIG WINS LEFT!", 50.0f, 125.0f, 10.2f, Color4(0.45f, 1.0f, 0.60f));
            } else {
                UIRenderer::drawRect(40.0f, 120.0f, 445.0f, 22.0f, Color4(0.30f, 0.08f, 0.10f, 0.92f), true, Color4(1.0f, 0.35f, 0.35f));
                UIRenderer::drawString("HOUSE RIGGED (PLAY #4+): CASINO PLAYS DIRTY TO RECOUP FUNDS!", 50.0f, 125.0f, 9.6f, Color4(1.0f, 0.45f, 0.45f));
            }
        }

        // Live Financial Stats Box on Right
        float pnlBoxX = screenW - 395.0f;
        UIRenderer::drawRect(pnlBoxX, tabY, 360, tabH, Color4(0.08f, 0.12f, 0.16f, 0.92f), true, Color4(0.3f, 1.0f, 0.45f, 0.55f));
        std::string pnlPrefix = (sessionPnL >= 0) ? "+ " : "- ";
        Color4 pnlCol = (sessionPnL >= 0) ? Color4(0.35f, 1.0f, 0.5f) : Color4(1.0f, 0.3f, 0.3f);
        UIRenderer::drawString("PnL: " + pnlPrefix + formatCurrency(std::abs(sessionPnL)) + "C", pnlBoxX + 12, tabY + 9, 11.2f, pnlCol);
        int winRate = (gamesPlayed > 0) ? (gamesWon * 100 / gamesPlayed) : 0;
        UIRenderer::drawString("Win: " + std::to_string(winRate) + "% | Best: " + formatCurrency(biggestWin) + "C", pnlBoxX + 165, tabY + 9, 10.4f, Color4(0.85f, 0.90f, 0.98f));

        // 4. Render Active Las Vegas Game Table
        switch (currentGame) {
            case CasinoGame::Slots:     renderSlots(screenW, screenH); break;
            case CasinoGame::Blackjack: renderBlackjack(screenW, screenH); break;
            case CasinoGame::Roulette:  renderRoulette(screenW, screenH); break;
            case CasinoGame::Craps:     renderCraps(screenW, screenH); break;
            case CasinoGame::Crash:     renderCrash(screenW, screenH); break;
            case CasinoGame::LiarPoker: renderLiarPoker(screenW, screenH, coop); break;
        }

        // 5. Bottom Poker Chip Rack
        renderBettingBar(screenW, screenH, treasury);

        // 6. Left-Corner 3D Casino Hostess: Full Guide when showGuide, otherwise Chest-Up Observer!
        if (showGuide) {
            renderHostessGuide(screenW, screenH);
            if (isTutorialForced) {
                float cx = (float)screenW * 0.5f;
                if (guideStep == 1) {
                    float betBarY = (float)screenH - 74.0f;
                    float bx = 56.0f + 2.0f * (58.0f + 8.0f);
                    drawSpotlightRing(bx - 2.0f, betBarY + 2.0f, 62.0f, 52.0f, "CLICK CHIP!");
                } else if (guideStep == 2 && !tutorialWaitingSlots) {
                    drawSpotlightRing(cx - 110.0f, 468.0f, 220.0f, 46.0f, "PULL LEVER!");
                } else if (guideStep == 3 || guideStep == 5 || guideStep == 7 || guideStep == 9 || guideStep == 11) {
                    int targetTab = (guideStep == 3) ? 1 : (guideStep == 5 ? 2 : (guideStep == 7 ? 3 : (guideStep == 9 ? 4 : 5)));
                    drawSpotlightRing(40.0f + (float)targetTab * (112.0f + 8.0f), 82.0f, 112.0f, 34.0f, "CLICK TAB!");
                } else if (guideStep == 4) {
                    drawSpotlightRing(cx - 110.0f, 468.0f, 220.0f, 46.0f, "DEAL CARDS!");
                } else if (guideStep == 6 && !tutorialWaitingRoulette) {
                    drawSpotlightRing(cx - 110.0f, 468.0f, 220.0f, 46.0f, "SPIN WHEEL!");
                } else if (guideStep == 8 && !tutorialWaitingCraps) {
                    drawSpotlightRing(cx - 110.0f, 468.0f, 220.0f, 46.0f, "ROLL DICE!");
                } else if (guideStep == 10) {
                    drawSpotlightRing(cx - 120.0f, 468.0f, 240.0f, 46.0f,
                                      tutorialWaitingCrashCashout ? "CASH OUT NOW!" : "LAUNCH!");
                } else if (guideStep == 12) {
                    float tblX = 0, tblY = 0, tblW = 0, tblH = 0, tableCx = 0;
                    getCardTableRect(screenW, screenH, tblX, tblY, tblW, tblH, tableCx);
                    drawSpotlightRing(tableCx - 135.0f, 472.0f, 270.0f, 44.0f, "START MATCH!");
                }
            }
        } else {
            renderHostessObserver(screenW, screenH);
        }
    }

    // --- 1. RENDER AUTHENTIC LAS VEGAS SLOT MACHINE ---
    void renderSlots(int screenW, int screenH) {
        (void)screenH;
        float cx = screenW * 0.5f;

        // Top Neon Marquee Crown
        float frameW = 470.0f, frameH = 228.0f;
        float frameX = cx - frameW * 0.5f, frameY = 162.0f;
        UIRenderer::drawRect(cx - 170.0f, 134.0f, 340.0f, 30.0f, Color4(0.32f, 0.08f, 0.12f, 0.96f), true, Color4(1.0f, 0.85f, 0.25f));
        UIRenderer::drawStringCentered("ROYAL VEGAS 777 JACKPOT", cx, 142.0f, 12.6f, Color4(1.0f, 0.92f, 0.36f));

        // Mahogany & Chrome Cabinet
        UIRenderer::drawRect(frameX, frameY, frameW, frameH, Color4(0.14f, 0.07f, 0.05f, 0.98f), true, Color4(0.96f, 0.77f, 0.24f, 1.0f));
        UIRenderer::drawRect(frameX + 8.0f, frameY + 8.0f, frameW - 16.0f, frameH - 16.0f, Color4(0.06f, 0.08f, 0.12f, 0.95f), true, Color4(0.75f, 0.58f, 0.18f));

        // Flashing Marquee Chase Bulbs along Top & Bottom Cabinet Bezels
        for (int b = 0; b < 14; ++b) {
            float bx = frameX + 20.0f + (float)b * ((frameW - 40.0f) / 13.0f);
            bool lit = (((int)(guideAnimTime * (isSlotsSpinning ? 12.0f : 4.0f)) + b) % 2 == 0);
            Color4 bCol = lit ? Color4(1.0f, 0.92f, 0.35f) : Color4(0.40f, 0.28f, 0.10f);
            drawCircleFilled(bx, frameY + 10.0f, 3.6f, bCol, 10);
            drawCircleFilled(bx, frameY + frameH - 10.0f, 3.6f, bCol, 10);
        }

        // Side Pull Lever Arm on Right of Machine
        float leverX = frameX + frameW + 12.0f, leverBaseY = frameY + 125.0f;
        float knobY = frameY + 32.0f + leverPullAnim * 95.0f;
        UIRenderer::drawRect(leverX - 10.0f, leverBaseY - 12.0f, 14.0f, 36.0f, Color4(0.45f, 0.48f, 0.54f), true, Color4(0.9f, 0.9f, 0.95f));
        glDisable(GL_TEXTURE_2D);
        glLineWidth(5.5f);
        glBegin(GL_LINES);
        glColor4f(0.80f, 0.84f, 0.90f, 1.0f);
        glVertex2f(leverX + 2.0f, leverBaseY);
        glVertex2f(leverX + 18.0f, knobY);
        glEnd();
        glLineWidth(1.0f);
        drawCircleFilled(leverX + 18.0f, knobY, 13.0f, Color4(0.90f, 0.14f, 0.16f), 16);
        drawCircleFilled(leverX + 14.0f, knobY - 4.0f, 4.0f, Color4(1.0f, 0.70f, 0.70f), 10);

        // 3 Ivory Cylindrical Reels with Smooth Scroll & Center Red Payline
        float rW = 122.0f, rH = 160.0f;
        float rTop = frameY + 32.0f;
        for (int r = 0; r < 3; r++) {
            float rx = frameX + 28.0f + r * (rW + 24.0f);
            // Bright curved white-cream drum shading
            UIRenderer::drawRect(rx, rTop, rW, rH, Color4(0.95f, 0.93f, 0.86f, 0.98f), true, Color4(0.75f, 0.58f, 0.18f));
            UIRenderer::drawRect(rx + 2, rTop + 2, rW - 4, 24.0f, Color4(0.10f, 0.10f, 0.12f, 0.25f));
            UIRenderer::drawRect(rx + 2, rTop + rH - 26.0f, rW - 4, 24.0f, Color4(0.10f, 0.10f, 0.12f, 0.25f));

            int symCenter = reel[r];
            float yOff = isSlotsSpinning && !reelLocked[r] ? (reelScroll[r] * 46.0f - 23.0f) : 0.0f;
            // Draw dimmed ghost upper/lower symbols + crisp main symbol
            drawSlotSymbol(rx + rW * 0.5f, rTop + rH * 0.5f + yOff, 32.0f, symCenter);
            if (!isSlotsSpinning || reelLocked[r]) {
                // Dark lock outline around landed symbol
                drawCircleOutline(rx + rW * 0.5f, rTop + rH * 0.5f, 44.0f, 1.5f, Color4(0.88f, 0.68f, 0.18f, 0.45f), 24);
            }
        }

        // Glowing Red Center Payline Marker
        glDisable(GL_TEXTURE_2D);
        glLineWidth(2.4f);
        glBegin(GL_LINES);
        glColor4f(1.0f, 0.22f, 0.22f, 0.82f);
        glVertex2f(frameX + 16.0f, rTop + rH * 0.5f);
        glVertex2f(frameX + frameW - 16.0f, rTop + rH * 0.5f);
        glEnd();
        glLineWidth(1.0f);

        // Result Message Banner
        UIRenderer::drawRect(cx - 310.0f, 405.0f, 620.0f, 40.0f, Color4(0.06f, 0.10f, 0.14f, 0.94f), true, resultColor);
        UIRenderer::drawStringCentered(lastSlotResult, cx, 419.0f, 12.2f, resultColor);

        // Spin Lever Button
        float spinX = cx - 110.0f, spinY = 468.0f, spinW = 220.0f, spinH = 46.0f;
        Color4 spinBg = isSlotsSpinning ? Color4(0.3f, 0.35f, 0.4f) : Color4(0.88f, 0.66f, 0.16f);
        UIRenderer::drawRect(spinX, spinY, spinW, spinH, spinBg, true, Color4(1, 1, 1));
        UIRenderer::drawStringCentered(isSlotsSpinning ? "SPINNING..." : "PULL LEVER!", cx, spinY + 15.0f, 15.0f, Color4(0.08f, 0.08f, 0.10f));

        UIRenderer::drawStringCentered("PAYTABLE: 3x 777 = 25X  |  3x GEM = 12X  |  3x BLADE = 8X  |  3x GOLD = 5X  |  ANY PAIR = 2X", cx, 532.0f, 10.2f, Color4(0.75f, 0.85f, 0.95f));
    }

    // --- 2. RENDER AUTHENTIC LAS VEGAS BLACKJACK TABLE ---
    void renderBlackjack(int screenW, int screenH) {
        (void)screenH;
        float cx = screenW * 0.5f;

        // Semi-Circular Las Vegas Felt Table Arc (strictly below y=134 so header/tabs stay crisp!)
        {
            const float arcTopY = 136.0f, arcRX = 365.0f, arcRY = 315.0f;
            glDisable(GL_TEXTURE_2D);
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glBegin(GL_TRIANGLE_FAN);
            glColor4f(0.06f, 0.25f, 0.13f, 0.96f);
            glVertex2f(cx, arcTopY);
            for (int i = 0; i <= 36; ++i) {
                float a = (float)i / 36.0f * 3.1415926f;
                glVertex2f(cx + std::cos(a) * arcRX, arcTopY + std::sin(a) * arcRY);
            }
            glEnd();
            glLineWidth(3.0f);
            glBegin(GL_LINE_STRIP);
            glColor4f(0.92f, 0.72f, 0.22f, 0.88f);
            for (int i = 0; i <= 36; ++i) {
                float a = (float)i / 36.0f * 3.1415926f;
                glVertex2f(cx + std::cos(a) * arcRX, arcTopY + std::sin(a) * arcRY);
            }
            glVertex2f(cx + arcRX, arcTopY);
            glEnd();
            glLineWidth(1.4f);
            glBegin(GL_LINE_STRIP);
            glColor4f(0.92f, 0.72f, 0.22f, 0.42f);
            for (int i = 0; i <= 32; ++i) {
                float a = (float)i / 32.0f * 3.1415926f;
                glVertex2f(cx + std::cos(a) * (arcRX * 0.78f), arcTopY + std::sin(a) * (arcRY * 0.78f));
            }
            glEnd();
            glLineWidth(1.0f);
        }

        // Dealer Card Shoe (Top-Right Mahogany Shoe)
        UIRenderer::drawRect(cx + 225.0f, 150.0f, 92.0f, 44.0f, Color4(0.28f, 0.14f, 0.08f, 0.98f), true, Color4(0.92f, 0.74f, 0.25f));
        UIRenderer::drawString("CARD SHOE", cx + 236.0f, 166.0f, 9.6f, Color4(0.98f, 0.88f, 0.42f));

        // Printed Felt Rules Banner (authentic Vegas Blackjack table print!)
        UIRenderer::drawStringCentered("BLACKJACK PAYS 3 TO 2   •   DEALER STANDS ON ALL 17s   •   INSURANCE PAYS 2 TO 1", cx, 266.0f, 9.6f, Color4(0.86f, 0.92f, 0.72f, 0.85f));

        // Dealer Area + Live Score Badge
        int dVal = calcHandValue(dealerHand);
        std::string dScoreTxt = dealerHand.empty() ? "" : (" [" + std::to_string(dVal) + "]");
        UIRenderer::drawStringCentered("HOUSE DEALER (VANCE)" + dScoreTxt, cx, 146.0f, 12.2f, Color4(0.96f, 0.77f, 0.24f));
        renderCardHand(dealerHand, cx - std::max(1, (int)dealerHand.size()) * 33.0f, 168.0f);

        // Betting Circle + Stacked Chips in Center Felt
        drawCircleOutline(cx + 220.0f, 336.0f, 30.0f, 2.0f, Color4(0.96f, 0.77f, 0.24f, 0.85f), 24);
        drawPokerChip(cx + 220.0f, 336.0f, 22.0f, Color4(0.20f, 0.45f, 0.85f), false, std::to_string(bjState == BJState::PlayerTurn ? bjBet : currentBet));

        // Player Area + Live Score Badge
        int pVal = calcHandValue(playerHand);
        std::string pScoreTxt = playerHand.empty() ? "" : (" [SCORE: " + std::to_string(pVal) + "]");
        UIRenderer::drawStringCentered("YOUR HAND" + pScoreTxt, cx, 290.0f, 12.5f, Color4(0.35f, 1.0f, 0.55f));
        renderCardHand(playerHand, cx - std::max(1, (int)playerHand.size()) * 33.0f, 312.0f);

        // Result Message Banner
        UIRenderer::drawRect(cx - 325.0f, 412.0f, 650.0f, 38.0f, Color4(0.06f, 0.10f, 0.14f, 0.94f), true, bjMsgColor);
        UIRenderer::drawStringCentered(bjMessage, cx, 424.0f, 11.8f, bjMsgColor);

        // Action Buttons
        float btnY = 468.0f, btnH = 46.0f;
        if (bjState == BJState::Betting || bjState == BJState::RoundOver) {
            float dealX = cx - 110.0f, dealW = 220.0f;
            UIRenderer::drawRect(dealX, btnY, dealW, btnH, Color4(0.88f, 0.66f, 0.16f), true, Color4(1, 1, 1));
            UIRenderer::drawStringCentered("DEAL CARDS", cx, btnY + 15.0f, 15.0f, Color4(0.08f, 0.08f, 0.10f));
        } else if (bjState == BJState::PlayerTurn) {
            float hitX = cx - 220.0f, hitW = 100.0f;
            UIRenderer::drawRect(hitX, btnY, hitW, btnH, Color4(0.18f, 0.68f, 0.34f), true, Color4(1, 1, 1));
            UIRenderer::drawStringCentered("HIT", hitX + hitW * 0.5f, btnY + 15.0f, 14.5f, Color4(1, 1, 1));

            float standX = cx - 108.0f, standW = 108.0f;
            UIRenderer::drawRect(standX, btnY, standW, btnH, Color4(0.82f, 0.28f, 0.24f), true, Color4(1, 1, 1));
            UIRenderer::drawStringCentered("STAND", standX + standW * 0.5f, btnY + 15.0f, 14.5f, Color4(1, 1, 1));

            float dblX = cx + 12.0f, dblW = 108.0f;
            UIRenderer::drawRect(dblX, btnY, dblW, btnH, Color4(0.88f, 0.66f, 0.16f), true, Color4(1, 1, 1));
            UIRenderer::drawStringCentered("DOUBLE", dblX + dblW * 0.5f, btnY + 15.0f, 14.0f, Color4(0.08f, 0.08f, 0.10f));

            bool canSplit = (playerHand.size() == 2 && !bjDidSplitBonus && playerHand[0].getValue() == playerHand[1].getValue());
            bool canIns   = (!bjHasInsurance && !dealerHand.empty() && dealerHand[0].rank == 1);
            if (canSplit || canIns) {
                float spX = cx + 132.0f, spW = 108.0f;
                UIRenderer::drawRect(spX, btnY, spW, btnH, Color4(0.20f, 0.45f, 0.78f), true, Color4(0.5f, 0.95f, 1.0f));
                UIRenderer::drawStringCentered(canSplit ? "SPLIT 2X" : "INSURE 2:1", spX + spW * 0.5f, btnY + 15.0f, 12.2f, Color4(1, 1, 1));
            }
        }
    }

    void renderCardHand(const std::vector<PlayingCard>& hand, float startX, float startY,
                        float cW = 60.0f, float cH = 88.0f, float gap = 10.0f, const bool* selectedFlags = nullptr) {
        for (size_t i = 0; i < hand.size(); i++) {
            float cx = startX + (float)i * (cW + gap);
            bool sel = (selectedFlags && i < 5 && selectedFlags[i]);
            float cy = startY - (sel ? 14.0f : 0.0f);
            const auto& card = hand[i];
            UIRenderer::drawRect(cx + 3.0f, cy + 3.0f, cW, cH, Color4(0.01f, 0.02f, 0.02f, 0.55f));
            if (card.isFaceUp) {
                if (card.rank == 0) {
                    // Royal Gold & Violet Wild JOKER card
                    UIRenderer::drawRect(cx, cy, cW, cH, Color4(0.24f, 0.08f, 0.34f), true,
                                         sel ? Color4(1.0f, 0.92f, 0.25f) : Color4(0.96f, 0.80f, 0.28f));
                    UIRenderer::drawRect(cx + 4.0f, cy + 4.0f, cW - 8.0f, cH - 8.0f, Color4(0.18f, 0.06f, 0.26f), true, Color4(0.96f, 0.80f, 0.28f, 0.6f));
                    UIRenderer::drawString("JK", cx + 6.0f, cy + 6.0f, 11.0f, Color4(1.0f, 0.88f, 0.28f));
                    UIRenderer::drawStringCentered("JOKER", cx + cW * 0.5f, cy + cH * 0.42f, 10.2f, Color4(1.0f, 0.92f, 0.36f));
                    UIRenderer::drawStringCentered("WILD", cx + cW * 0.5f, cy + cH * 0.62f, 8.6f, Color4(0.55f, 0.96f, 1.0f));
                } else {
                    UIRenderer::drawRect(cx, cy, cW, cH, Color4(0.98f, 0.97f, 0.94f), true,
                                         sel ? Color4(1.0f, 0.88f, 0.20f) : Color4(0.22f, 0.22f, 0.26f));
                    Color4 suitCol = card.isRed() ? Color4(0.84f, 0.14f, 0.16f) : Color4(0.10f, 0.11f, 0.15f);
                    UIRenderer::drawString(card.getRankString(), cx + 6.0f, cy + 6.0f, 12.0f, suitCol);
                    drawCardSuitIcon(cx + 11.0f, cy + 25.0f, 4.8f, card.suit, suitCol);
                    drawCardSuitIcon(cx + cW * 0.5f, cy + cH * 0.53f, std::min(13.0f, cW * 0.21f), card.suit, suitCol);
                    UIRenderer::drawString(card.getRankString(), cx + cW - 16.0f, cy + cH - 18.0f, 11.0f, suitCol);
                }
            } else {
                UIRenderer::drawRect(cx, cy, cW, cH, Color4(0.55f, 0.10f, 0.14f), true, Color4(0.96f, 0.80f, 0.28f));
                UIRenderer::drawRect(cx + 4.0f, cy + 4.0f, cW - 8.0f, cH - 8.0f, Color4(0.42f, 0.08f, 0.10f), true, Color4(0.96f, 0.80f, 0.28f, 0.65f));
                drawCardSuitIcon(cx + cW * 0.5f, cy + cH * 0.5f, std::min(11.0f, cW * 0.22f), 2, Color4(0.96f, 0.80f, 0.28f, 0.85f));
            }
            if (sel) {
                UIRenderer::drawRect(cx + 2.0f, cy + cH - 15.0f, cW - 4.0f, 13.0f, Color4(0.96f, 0.78f, 0.16f, 0.96f));
                UIRenderer::drawStringCentered("PICK", cx + cW * 0.5f, cy + cH - 13.0f, 7.6f, Color4(0.06f, 0.06f, 0.08f));
            }
        }
    }

    // --- 3. RENDER AUTHENTIC EUROPEAN ROULETTE WHEEL & BETTING CLOTH ---
    void renderRoulette(int screenW, int screenH) {
        (void)screenH;
        float cx = screenW * 0.5f;

        // Left: Rotating 37-Pocket European Mahogany Roulette Wheel
        float wX = cx - 220.0f, wY = 278.0f;
        drawCircleFilled(wX, wY, 126.0f, Color4(0.34f, 0.16f, 0.08f, 1.0f), 40); // Mahogany outer bowl
        drawCircleOutline(wX, wY, 126.0f, 2.5f, Color4(0.92f, 0.74f, 0.24f), 40);
        drawCircleFilled(wX, wY, 102.0f, Color4(0.08f, 0.07f, 0.06f, 1.0f), 40); // Ball track

        const int* ord = GetEuroWheelOrder();
        float wheelRad = rouletteWheelAngle * 3.1415926f / 180.0f;
        glDisable(GL_TEXTURE_2D);
        for (int p = 0; p < 37; ++p) {
            float a0 = wheelRad + ((float)p - 0.5f) / 37.0f * 6.2831853f;
            float a1 = wheelRad + ((float)p + 0.5f) / 37.0f * 6.2831853f;
            int num = ord[p];
            Color4 pCol = (num == 0) ? Color4(0.10f, 0.72f, 0.28f) : (isNumberRed(num) ? Color4(0.80f, 0.14f, 0.14f) : Color4(0.12f, 0.13f, 0.16f));
            glBegin(GL_TRIANGLES);
            glColor4f(pCol.r, pCol.g, pCol.b, 1.0f);
            glVertex2f(wX + std::cos(a0) * 42.0f, wY + std::sin(a0) * 42.0f);
            glVertex2f(wX + std::cos(a0) * 86.0f, wY + std::sin(a0) * 86.0f);
            glVertex2f(wX + std::cos(a1) * 86.0f, wY + std::sin(a1) * 86.0f);
            glVertex2f(wX + std::cos(a0) * 42.0f, wY + std::sin(a0) * 42.0f);
            glVertex2f(wX + std::cos(a1) * 86.0f, wY + std::sin(a1) * 86.0f);
            glVertex2f(wX + std::cos(a1) * 42.0f, wY + std::sin(a1) * 42.0f);
            glEnd();
        }
        // Brass inner cone & 4-spoke turret
        drawCircleFilled(wX, wY, 42.0f, Color4(0.76f, 0.58f, 0.18f), 24);
        drawCircleFilled(wX, wY, 18.0f, Color4(0.96f, 0.80f, 0.30f), 16);
        glLineWidth(3.0f);
        glBegin(GL_LINES);
        glColor4f(0.98f, 0.86f, 0.40f, 1.0f);
        for (int sp = 0; sp < 4; ++sp) {
            float sa = wheelRad + (float)sp * 1.570796f;
            glVertex2f(wX, wY);
            glVertex2f(wX + std::cos(sa) * 34.0f, wY + std::sin(sa) * 34.0f);
        }
        glEnd();
        glLineWidth(1.0f);

        // Orbiting Ivory Ball
        float ballA = isRouletteSpinning ? rouletteBallAngle : (wheelRad + ((float)FindEuroPocket(lastRouletteNum) / 37.0f) * 6.2831853f);
        float ballR = isRouletteSpinning ? rouletteBallRadius : 62.0f;
        float bx = wX + std::cos(ballA) * ballR;
        float by = wY + std::sin(ballA) * ballR;
        drawCircleFilled(bx, by, 6.2f, Color4(0.98f, 0.98f, 0.94f), 14);
        drawCircleOutline(bx, by, 6.2f, 1.0f, Color4(0.2f, 0.2f, 0.2f), 14);

        // Recent Winning Numbers History Beadboard above Wheel
        UIRenderer::drawString("HISTORY:", wX - 118.0f, 138.0f, 9.6f, Color4(0.96f, 0.77f, 0.24f));
        for (size_t hi = 0; hi < rouletteHistory.size(); ++hi) {
            int hn = rouletteHistory[hi];
            Color4 hCol = (hn == 0) ? Color4(0.12f, 0.72f, 0.28f) : (isNumberRed(hn) ? Color4(0.80f, 0.16f, 0.16f) : Color4(0.14f, 0.15f, 0.18f));
            float hx = wX - 60.0f + (float)hi * 28.0f;
            UIRenderer::drawRect(hx, 134.0f, 24.0f, 20.0f, hCol, true, hi == 0 ? Color4(1.0f, 0.90f, 0.30f) : Color4(0.6f, 0.6f, 0.65f, 0.5f));
            UIRenderer::drawStringCentered(std::to_string(hn), hx + 12.0f, 138.0f, 9.5f, Color4(1, 1, 1));
        }

        // Right: Clickable European Roulette Betting Felt Cloth (0 + 1..36 + Dozens + Outside)
        float gridX = cx - 35.0f, gridY = 165.0f;
        float cellW = 34.0f, cellH = 38.0f;

        bool zeroSel = (rouletteBet == RouletteBetType::Straight && rouletteStraightNumber == 0);
        UIRenderer::drawRect(gridX - 42.0f, gridY, 38.0f, cellH * 3.0f, Color4(0.10f, 0.64f, 0.24f), true, zeroSel ? Color4(1.0f, 0.92f, 0.24f) : Color4(0.92f, 0.78f, 0.30f));
        UIRenderer::drawStringCentered("0", gridX - 23.0f, gridY + cellH * 1.5f - 6.0f, 14.0f, Color4(1, 1, 1));
        if (zeroSel) drawPokerChip(gridX - 23.0f, gridY + cellH * 1.5f, 11.0f, Color4(0.96f, 0.78f, 0.22f), true, "");

        for (int col = 0; col < 12; ++col) {
            for (int row = 0; row < 3; ++row) {
                int num = col * 3 + (3 - row);
                float nx = gridX + col * cellW;
                float ny = gridY + row * cellH;
                bool isSel = (rouletteBet == RouletteBetType::Straight && rouletteStraightNumber == num);
                bool red = isNumberRed(num);
                Color4 bg = red ? Color4(0.74f, 0.14f, 0.14f) : Color4(0.12f, 0.13f, 0.16f);
                UIRenderer::drawRect(nx, ny, cellW, cellH, bg, true, isSel ? Color4(1.0f, 0.92f, 0.24f) : Color4(0.86f, 0.74f, 0.34f, 0.65f));
                UIRenderer::drawStringCentered(std::to_string(num), nx + cellW * 0.5f, ny + cellH * 0.5f - 5.0f, 10.5f, Color4(1, 1, 1));
                if (isSel) drawPokerChip(nx + cellW * 0.5f, ny + cellH * 0.5f, 10.0f, Color4(0.96f, 0.78f, 0.22f), true, "");
            }
        }

        // Dozens
        float dozY = gridY + cellH * 3.0f + 8.0f;
        float dozW = (12.0f * cellW - 8.0f) / 3.0f;
        const char* dozLabels[3] = { "1ST 12 (3X)", "2ND 12 (3X)", "3RD 12 (3X)" };
        for (int d = 0; d < 3; ++d) {
            float dx = gridX + d * (dozW + 4.0f);
            bool sel = (rouletteBet == static_cast<RouletteBetType>(6 + d));
            UIRenderer::drawRect(dx, dozY, dozW, 30.0f, sel ? Color4(0.88f, 0.68f, 0.18f) : Color4(0.08f, 0.26f, 0.14f), true, Color4(0.92f, 0.78f, 0.30f));
            UIRenderer::drawStringCentered(dozLabels[d], dx + dozW * 0.5f, dozY + 9.0f, 10.0f, sel ? Color4(0.06f, 0.06f, 0.08f) : Color4(1, 1, 1));
        }

        // Outside Bets Row
        float outY = dozY + 36.0f;
        float outW = (12.0f * cellW - 20.0f) / 6.0f;
        const char* outLabels[6] = { "1-18", "EVEN", "RED", "BLACK", "ODD", "19-36" };
        RouletteBetType outMap[6] = {
            RouletteBetType::Low, RouletteBetType::Even, RouletteBetType::Red,
            RouletteBetType::Black, RouletteBetType::Odd, RouletteBetType::High
        };
        for (int b = 0; b < 6; ++b) {
            float ox = gridX + b * (outW + 4.0f);
            bool sel = (rouletteBet == outMap[b]);
            Color4 bg = sel ? Color4(0.88f, 0.68f, 0.18f) : (b == 2 ? Color4(0.74f, 0.14f, 0.14f) : (b == 3 ? Color4(0.12f, 0.13f, 0.16f) : Color4(0.08f, 0.26f, 0.14f)));
            UIRenderer::drawRect(ox, outY, outW, 32.0f, bg, true, Color4(0.92f, 0.78f, 0.30f));
            UIRenderer::drawStringCentered(outLabels[b], ox + outW * 0.5f, outY + 10.0f, 10.0f, sel ? Color4(0.06f, 0.06f, 0.08f) : Color4(1, 1, 1));
        }

        // Result Banner + Spin Button
        UIRenderer::drawRect(cx - 325.0f, 412.0f, 650.0f, 38.0f, Color4(0.06f, 0.10f, 0.14f, 0.94f), true, rouletteResultColor);
        UIRenderer::drawStringCentered(lastRouletteResult, cx, 424.0f, 11.4f, rouletteResultColor);

        float spinX = cx - 110.0f, spinY = 468.0f, spinW = 220.0f;
        UIRenderer::drawRect(spinX, spinY, spinW, 46.0f, Color4(0.88f, 0.66f, 0.16f), true, Color4(1, 1, 1));
        UIRenderer::drawStringCentered(isRouletteSpinning ? "SPINNING..." : "SPIN ROULETTE", cx, spinY + 15.0f, 15.0f, Color4(0.08f, 0.08f, 0.10f));
    }

    // --- 4. RENDER AUTHENTIC LAS VEGAS CRAPS TABLE WITH POINT PUCK ---
    void renderCraps(int screenW, int screenH) {
        (void)screenH;
        float cx = screenW * 0.5f;

        // Long Deep-Walled Mahogany & Green Craps Table
        float tblW = 730.0f, tblH = 200.0f, tblX = cx - tblW * 0.5f, tblY = 152.0f;
        UIRenderer::drawRect(tblX, tblY, tblW, tblH, Color4(0.24f, 0.11f, 0.06f, 0.98f), true, Color4(0.92f, 0.74f, 0.24f));
        UIRenderer::drawRect(tblX + 10.0f, tblY + 10.0f, tblW - 20.0f, tblH - 20.0f, Color4(0.05f, 0.23f, 0.12f, 0.98f), true, Color4(0.94f, 0.80f, 0.30f, 0.85f));

        // Top Point Numbers Row (4, 5, 6, 8, 9, 10) + Dealer ON/OFF Puck!
        const int ptNums[6] = { 4, 5, 6, 8, 9, 10 };
        float ptW = 68.0f, ptH = 42.0f;
        for (int i = 0; i < 6; ++i) {
            float px = tblX + 24.0f + (float)i * (ptW + 8.0f);
            float py = tblY + 18.0f;
            bool isPoint = (crapsPoint == ptNums[i]);
            UIRenderer::drawRect(px, py, ptW, ptH, Color4(0.04f, 0.16f, 0.09f), true, isPoint ? Color4(1.0f, 0.92f, 0.25f) : Color4(0.90f, 0.78f, 0.34f, 0.7f));
            UIRenderer::drawStringCentered(std::to_string(ptNums[i]), px + ptW * 0.5f, py + 14.0f, 15.0f, isPoint ? Color4(1.0f, 0.92f, 0.28f) : Color4(0.95f, 0.95f, 0.92f));
            if (isPoint) {
                drawCircleFilled(px + ptW - 14.0f, py + 12.0f, 11.0f, Color4(0.98f, 0.98f, 0.96f), 16);
                UIRenderer::drawStringCentered("ON", px + ptW - 14.0f, py + 8.0f, 7.6f, Color4(0.06f, 0.06f, 0.08f));
            }
        }
        if (crapsPoint == 0) {
            drawCircleFilled(tblX + 52.0f, tblY + 86.0f, 14.0f, Color4(0.12f, 0.12f, 0.15f), 16);
            drawCircleOutline(tblX + 52.0f, tblY + 86.0f, 14.0f, 1.5f, Color4(0.9f, 0.9f, 0.9f), 16);
            UIRenderer::drawStringCentered("OFF", tblX + 52.0f, tblY + 82.0f, 8.2f, Color4(0.96f, 0.96f, 0.96f));
        }

        // Two Translucent Ruby-Red Las Vegas Casino Dice
        float d1X = cx + 120.0f, d2X = cx + 208.0f, dY = tblY + 40.0f;
        renderDie(d1X, dY, dice[0]);
        renderDie(d2X, dY, dice[1]);
        UIRenderer::drawStringCentered("TOTAL: " + std::to_string(dice[0] + dice[1]), cx + 200.0f, tblY + 126.0f, 14.5f, Color4(1.0f, 0.88f, 0.28f));

        // Printed PASS LINE Felt Track along Bottom of Table
        UIRenderer::drawRect(tblX + 24.0f, tblY + 142.0f, 440.0f, 34.0f, Color4(0.06f, 0.28f, 0.14f), true, Color4(0.96f, 0.80f, 0.30f));
        UIRenderer::drawStringCentered("P A S S   L I N E   ( 7 / 1 1  W I N S  •  P O I N T  S Y S T E M )", tblX + 244.0f, tblY + 153.0f, 10.0f, Color4(0.98f, 0.90f, 0.42f));

        // Bet Selection Row
        float cRowY = 368.0f, cW = 114.0f, cH = 36.0f;
        const char* crNames[6] = { "PASS LINE", "OVER 7 (2.1X)", "UNDER 7 (2.1X)", "EXACT 7 (5X)", "SNAKE (30X)", "BOXCARS (30X)" };
        for (int b = 0; b < 6; b++) {
            float bx = cx - 360.0f + b * (cW + 7.0f);
            bool isSel = (crapsBet == static_cast<CrapsBetType>(b));
            Color4 bg = isSel ? Color4(0.96f, 0.77f, 0.24f, 0.95f) : Color4(0.10f, 0.14f, 0.22f);
            Color4 textCol = isSel ? Color4(0.08f, 0.08f, 0.10f) : Color4(0.9f, 0.9f, 0.95f);
            UIRenderer::drawRect(bx, cRowY, cW, cH, bg, true, isSel ? Color4(1, 1, 1) : Color4(0.96f, 0.77f, 0.24f, 0.4f));
            UIRenderer::drawStringCentered(crNames[b], bx + cW * 0.5f, cRowY + 11.0f, 10.2f, textCol);
        }

        // Result Banner
        UIRenderer::drawRect(cx - 325.0f, 414.0f, 650.0f, 36.0f, Color4(0.06f, 0.10f, 0.14f, 0.94f), true, crapsResultColor);
        UIRenderer::drawStringCentered(lastCrapsResult, cx, 425.0f, 11.5f, crapsResultColor);

        // ROLL DICE Button
        float rollX = cx - 110.0f, rollY = 468.0f, rollW = 220.0f;
        UIRenderer::drawRect(rollX, rollY, rollW, 46.0f, Color4(0.88f, 0.66f, 0.16f), true, Color4(1, 1, 1));
        UIRenderer::drawStringCentered(isDiceRolling ? "ROLLING..." : "ROLL DICE!", cx, rollY + 15.0f, 15.0f, Color4(0.08f, 0.08f, 0.10f));
    }

    void renderDie(float dx, float dy, int value) {
        float size = 70.0f;
        // Translucent Vegas Ruby-Red Casino Die + White Ivory Pips!
        UIRenderer::drawRect(dx + 3.0f, dy + 4.0f, size, size, Color4(0.01f, 0.02f, 0.02f, 0.6f));
        UIRenderer::drawRect(dx, dy, size, size, Color4(0.76f, 0.10f, 0.14f, 0.96f), true, Color4(1.0f, 0.58f, 0.58f));
        UIRenderer::drawRect(dx + 4.0f, dy + 4.0f, size - 8.0f, size - 8.0f, Color4(0.84f, 0.14f, 0.18f, 0.90f));

        auto drawDot = [&](float rx, float ry) {
            drawCircleFilled(dx + rx, dy + ry, 5.8f, Color4(0.98f, 0.98f, 0.95f), 12);
        };
        if (value == 1) {
            drawDot(35, 35);
        } else if (value == 2) {
            drawDot(20, 20); drawDot(50, 50);
        } else if (value == 3) {
            drawDot(18, 18); drawDot(35, 35); drawDot(52, 52);
        } else if (value == 4) {
            drawDot(20, 20); drawDot(50, 20); drawDot(20, 50); drawDot(50, 50);
        } else if (value == 5) {
            drawDot(18, 18); drawDot(52, 18); drawDot(35, 35); drawDot(18, 52); drawDot(52, 52);
        } else {
            drawDot(20, 16); drawDot(50, 16); drawDot(20, 35); drawDot(50, 35); drawDot(20, 54); drawDot(50, 54);
        }
    }

    // --- 5. RENDER TREBUCHET CRASH WITH EXPONENTIAL MULTIPLIER CURVE ---
    void renderCrash(int screenW, int screenH) {
        (void)screenH;
        float cx = screenW * 0.5f;

        // Recent Crash History Pills
        UIRenderer::drawString("RECENT:", cx - 280.0f, 136.0f, 9.5f, Color4(0.96f, 0.77f, 0.24f));
        for (size_t hi = 0; hi < crashHistory.size(); ++hi) {
            float hm = crashHistory[hi];
            Color4 hCol = (hm >= 5.0f) ? Color4(0.14f, 0.56f, 0.28f) : ((hm >= 2.0f) ? Color4(0.16f, 0.36f, 0.58f) : Color4(0.62f, 0.16f, 0.18f));
            float hx = cx - 220.0f + (float)hi * 76.0f;
            UIRenderer::drawRect(hx, 132.0f, 68.0f, 20.0f, hCol, true, Color4(0.9f, 0.9f, 0.95f, 0.4f));
            UIRenderer::drawStringCentered(formatMultiplier(hm) + "X", hx + 34.0f, 136.0f, 9.5f, Color4(1, 1, 1));
        }

        float radarY = 158.0f, radarW = 580.0f, radarH = 246.0f;
        float radarX = cx - radarW * 0.5f;
        UIRenderer::drawRect(radarX, radarY, radarW, radarH, Color4(0.04f, 0.08f, 0.12f, 0.96f), true, Color4(0.28f, 0.72f, 0.96f));

        // Y-axis Multiplier Gridlines
        for (int g = 1; g <= 4; ++g) {
            float gy = radarY + radarH - (float)g * (radarH * 0.20f);
            UIRenderer::drawRect(radarX + 12.0f, gy, radarW - 24.0f, 1.0f, Color4(0.25f, 0.42f, 0.58f, 0.35f));
        }

        // Exponential Curve Graph
        if (!crashCurve.empty()) {
            float maxGraphMult = std::max(4.0f, crashMultiplier * 1.15f);
            float gLeft = radarX + 26.0f, gBottom = radarY + radarH - 28.0f;
            float gSpanW = radarW - 80.0f, gSpanH = radarH - 56.0f;
            Color4 curveCol = (crashState == CrashState::Crashed) ? Color4(1.0f, 0.25f, 0.25f) : Color4(0.32f, 1.0f, 0.52f);
            glDisable(GL_TEXTURE_2D);
            glLineWidth(3.2f);
            glBegin(GL_LINE_STRIP);
            glColor4f(curveCol.r, curveCol.g, curveCol.b, 1.0f);
            float endLX = gLeft, endLY = gBottom;
            for (size_t k = 0; k < crashCurve.size(); ++k) {
                float u = (float)k / std::max<size_t>(1, crashCurve.size() - 1);
                float v = std::clamp((crashCurve[k] - 1.0f) / (maxGraphMult - 1.0f), 0.0f, 1.0f);
                endLX = gLeft + u * gSpanW;
                endLY = gBottom - v * gSpanH;
                glVertex2f(endLX, endLY);
            }
            glEnd();
            glLineWidth(1.0f);
            drawCircleFilled(endLX, endLY, 8.0f, (crashState == CrashState::Crashed) ? Color4(1.0f, 0.3f, 0.2f) : Color4(1.0f, 0.88f, 0.24f), 14);
        }

        std::string multText = formatMultiplier(crashMultiplier) + "X";
        Color4 mCol = (crashState == CrashState::Crashed) ? Color4(1.0f, 0.25f, 0.25f)
                    : (crashState == CrashState::CashedOut ? Color4(0.35f, 1.0f, 0.45f) : Color4(1.0f, 0.88f, 0.25f));
        UIRenderer::drawStringCentered(multText, cx, radarY + 78.0f, 40.0f, mCol);

        UIRenderer::drawStringCentered(crashMessage, cx, radarY + radarH - 24.0f, 11.8f, crashMsgColor);

        float btnX = cx - 120.0f, btnY = 468.0f, btnW = 240.0f, btnH = 46.0f;
        if (crashState == CrashState::Flying) {
            UIRenderer::drawRect(btnX, btnY, btnW, btnH, Color4(0.2f, 0.85f, 0.35f), true, Color4(1, 1, 1));
            int potentialPayout = static_cast<int>(crashBet * crashMultiplier);
            UIRenderer::drawStringCentered("CASH OUT (+" + formatCurrency(potentialPayout) + "C)", cx, btnY + 15.0f, 13.0f, Color4(0.05f, 0.1f, 0.05f));
        } else {
            UIRenderer::drawRect(btnX, btnY, btnW, btnH, Color4(0.88f, 0.66f, 0.16f), true, Color4(1, 1, 1));
            UIRenderer::drawStringCentered("LAUNCH TREBUCHET", cx, btnY + 15.0f, 15.0f, Color4(0.08f, 0.08f, 0.10f));
        }
    }

    // --- 6. RENDER CENTERED WIDE 2-8P ROYAL CARDS TABLE WITH CLASSIC 52-CARD PLAYING CARDS ---
    void drawCardTablePlayingCard(const PlayingCard& c, float x, float y, float w, float h,
                                  bool highlightSet = false, bool highlightBonus = false, bool mini = false,
                                  bool compact = false, bool highlightSelected = false) const {
        UIRenderer::drawRect(x + 2.0f, y + 3.0f, w, h, Color4(0.01f, 0.02f, 0.02f, 0.55f));
        Color4 bdCol = highlightSelected ? Color4(0.28f, 0.95f, 1.0f)
                     : (highlightSet ? Color4(0.32f, 1.0f, 0.45f)
                     : (highlightBonus ? Color4(1.0f, 0.82f, 0.16f) : Color4(0.22f, 0.22f, 0.26f)));
        UIRenderer::drawRect(x, y, w, h, highlightSelected ? Color4(1.0f, 0.99f, 0.90f) : Color4(0.98f, 0.97f, 0.94f), true, bdCol);
        if (highlightSelected || highlightSet) {
            Color4 glowCol = highlightSelected ? Color4(0.28f, 0.95f, 1.0f) : Color4(0.32f, 1.0f, 0.45f);
            UIRenderer::drawRect(x - 1.8f, y - 1.8f, w + 3.6f, h + 3.6f, Color4(0, 0, 0, 0), true, glowCol);
        }

        Color4 suitCol = c.isRed() ? Color4(0.84f, 0.14f, 0.16f) : Color4(0.10f, 0.11f, 0.15f);
        if (mini) {
            float fSz = compact ? 6.8f : 8.4f;
            UIRenderer::drawString(c.getRankString(), x + 2.5f, y + 2.0f, fSz, suitCol);
            drawCardSuitIcon(x + w * 0.5f, y + h * 0.65f, std::min(6.4f, w * 0.24f), c.suit, suitCol);
        } else {
            UIRenderer::drawString(c.getRankString(), x + 5.0f, y + 5.0f, 11.4f, suitCol);
            drawCardSuitIcon(x + 10.5f, y + 23.0f, 4.2f, c.suit, suitCol);
            drawCardSuitIcon(x + w * 0.5f, y + h * 0.54f, std::min(13.0f, w * 0.22f), c.suit, suitCol);
            UIRenderer::drawString(c.getRankString(), x + w - 16.0f, y + h - 17.0f, 10.2f, suitCol);
            if (highlightBonus) {
                UIRenderer::drawRect(x + w - 30.0f, y + 2.0f, 28.0f, 11.0f, Color4(0.98f, 0.80f, 0.14f));
                UIRenderer::drawStringCentered("BONUS", x + w - 16.0f, y + 3.5f, 5.8f, Color4(0.06f, 0.06f, 0.08f));
            }
            if (highlightSelected) {
                UIRenderer::drawRect(x + 2.0f, y + h - 14.0f, 34.0f, 12.0f, Color4(0.20f, 0.82f, 0.96f));
                UIRenderer::drawStringCentered("DROP?", x + 19.0f, y + h - 12.5f, 6.4f, Color4(0.04f, 0.08f, 0.10f));
            } else if (highlightSet) {
                UIRenderer::drawRect(x + 2.0f, y + h - 14.0f, 28.0f, 12.0f, Color4(0.22f, 0.84f, 0.36f));
                UIRenderer::drawStringCentered("SET!", x + 16.0f, y + h - 12.5f, 6.6f, Color4(0.04f, 0.08f, 0.04f));
            }
        }
    }

    static void drawCardBackMini(float x, float y, float w, float h) {
        UIRenderer::drawRect(x + 2.0f, y + 2.5f, w, h, Color4(0.01f, 0.02f, 0.02f, 0.55f));
        UIRenderer::drawRect(x, y, w, h, Color4(0.48f, 0.10f, 0.14f), true, Color4(0.96f, 0.82f, 0.32f));
        UIRenderer::drawRect(x + 4.0f, y + 4.0f, w - 8.0f, h - 8.0f, Color4(0.32f, 0.06f, 0.09f), true, Color4(0.96f, 0.80f, 0.28f, 0.65f));
    }

    void renderCardOpponentBox(int seat, float bx, float by, float bw, float bh, bool activeTurn) const {
        Color4 bd = activeTurn ? Color4(1.0f, 0.90f, 0.25f) : Color4(0.38f, 0.62f, 0.52f, 0.85f);
        Color4 bg = activeTurn ? Color4(0.14f, 0.26f, 0.14f, 0.95f) : Color4(0.06f, 0.12f, 0.14f, 0.92f);
        UIRenderer::drawRect(bx, by, bw, bh, bg, true, bd);
        float yStep = (bh < 40.0f) ? 12.0f : 14.0f;
        std::string hdr = std::string(getLiarSeatName(seat)) + (cardSeatIsHuman[seat] ? " [P]" : "");
        if (bw <= 145.0f && hdr.size() > 13) hdr = hdr.substr(0, 12) + ".";
        UIRenderer::drawString(hdr, bx + 6.0f, by + 3.0f, (bh < 40.0f) ? 7.6f : 8.2f,
                               cardSeatIsHuman[seat] ? Color4(0.48f, 1.0f, 0.62f) : Color4(0.98f, 0.88f, 0.34f));
        UIRenderer::drawString("PTS:" + formatCurrency(liarMatchPoints[seat]) + " W:" + std::to_string(cardWinCount[seat]),
                               bx + 6.0f, by + 3.0f + yStep, (bh < 40.0f) ? 6.8f : 7.3f, Color4(0.55f, 0.96f, 1.0f));
        std::string act = liarSeatAction[seat] + " (" + std::to_string((int)cardHands[seat].size()) + "c)";
        if (bw <= 145.0f && act.size() > 16) act = act.substr(0, 15);
        UIRenderer::drawString(act, bx + 6.0f, by + 3.0f + yStep * 2.0f, (bh < 40.0f) ? 6.5f : 6.9f,
                               activeTurn ? Color4(0.45f, 1.0f, 0.58f) : Color4(0.82f, 0.88f, 0.92f));
    }

    void renderCardRiverRow(int seat, float rx, float ry, int maxCols = 5, int compactLevel = 0) const {
        const auto& river = cardDiscards[seat];
        float mw = (compactLevel >= 2) ? 18.0f : (compactLevel == 1 ? 22.0f : 28.0f);
        float mh = (compactLevel >= 2) ? 22.0f : (compactLevel == 1 ? 26.0f : 37.0f);
        float mg = (compactLevel >= 2) ? 2.0f : (compactLevel == 1 ? 3.0f : 4.0f);
        size_t startIdx = (compactLevel >= 2 && (int)river.size() > maxCols) ? (river.size() - (size_t)maxCols) : 0;
        for (size_t i = startIdx; i < river.size(); ++i) {
            int visIdx = (int)(i - startIdx);
            int col = visIdx % maxCols;
            int row = visIdx / maxCols;
            drawCardTablePlayingCard(river[i], rx + (float)col * (mw + mg), ry + (float)row * (mh + mg), mw, mh, false, false, true, compactLevel >= 1);
        }
    }

    static void getCardTablePondRect(int seats, float tblY, float tblW, float tableCx,
                                     float& pondX, float& pondY, float& pondW, float& pondH) {
        if (seats >= 7)      pondW = std::min(356.0f, tblW - 428.0f);
        else if (seats >= 5) pondW = std::min(372.0f, tblW - 408.0f);
        else                 pondW = std::min(400.0f, tblW - 392.0f);
        pondX = tableCx - pondW * 0.5f;
        pondY = (seats >= 5) ? (tblY + 84.0f) : (tblY + 68.0f);
        pondH = (seats >= 5) ? 92.0f : 98.0f;
    }

    static void getCardOpponentLayout(int oppIdx, int totalOpp, float tblX, float tblY, float tblW, float tableCx,
                                      float& bx, float& by, float& bw, float& bh, float& rx, float& ry, int& maxCols, int& compactLevel) {
        compactLevel = (totalOpp >= 5) ? 2 : ((totalOpp == 4) ? 1 : 0);
        bh = (totalOpp >= 5) ? 38.0f : 44.0f;
        maxCols = 5;
        if (totalOpp == 1) {
            bx = tableCx - 102.0f; by = tblY + 12.0f; bw = 204.0f;
            rx = tableCx + 112.0f; ry = tblY + 15.0f; maxCols = 6;
        } else if (totalOpp == 2) {
            if (oppIdx == 0) { bx = tblX + 14.0f;          by = tblY + 14.0f; bw = 180.0f; rx = bx; ry = tblY + 64.0f; }
            else             { bx = tblX + tblW - 194.0f;  by = tblY + 14.0f; bw = 180.0f; rx = bx; ry = tblY + 64.0f; }
        } else if (totalOpp == 3) {
            if (oppIdx == 0)      { bx = tblX + 14.0f;         by = tblY + 18.0f; bw = 174.0f; rx = bx;             ry = tblY + 68.0f; }
            else if (oppIdx == 1) { bx = tableCx - 102.0f;     by = tblY + 12.0f; bw = 204.0f; rx = tableCx + 112.0f; ry = tblY + 15.0f; maxCols = 4; }
            else                  { bx = tblX + tblW - 188.0f; by = tblY + 18.0f; bw = 174.0f; rx = bx;             ry = tblY + 68.0f; }
        } else if (totalOpp == 4) { // 5P: Left + 2 Top + Right
            bh = 42.0f;
            if (oppIdx == 0)      { bx = tblX + 12.0f;         by = tblY + 44.0f; bw = 186.0f; rx = bx; ry = tblY + 90.0f; maxCols = 7; compactLevel = 1; }
            else if (oppIdx == 1) { bx = tableCx - 202.0f;     by = tblY + 10.0f; bw = 192.0f; bh = 38.0f; rx = bx; ry = tblY + 51.0f; maxCols = 8; compactLevel = 2; }
            else if (oppIdx == 2) { bx = tableCx + 10.0f;      by = tblY + 10.0f; bw = 192.0f; bh = 38.0f; rx = bx; ry = tblY + 51.0f; maxCols = 8; compactLevel = 2; }
            else                  { bx = tblX + tblW - 198.0f; by = tblY + 44.0f; bw = 186.0f; rx = bx; ry = tblY + 90.0f; maxCols = 7; compactLevel = 1; }
        } else if (totalOpp == 5) { // 6P: Left Lower + 3 Top + Right Lower
            if (oppIdx == 0)      { bx = tblX + 12.0f;         by = tblY + 84.0f; bw = 186.0f; bh = 42.0f; rx = bx; ry = tblY + 130.0f; maxCols = 7; compactLevel = 1; }
            else if (oppIdx == 1) { bx = tableCx - 252.0f;     by = tblY + 10.0f; bw = 158.0f; rx = bx; ry = tblY + 51.0f; maxCols = 7; compactLevel = 2; }
            else if (oppIdx == 2) { bx = tableCx - 79.0f;      by = tblY + 10.0f; bw = 158.0f; rx = bx; ry = tblY + 51.0f; maxCols = 7; compactLevel = 2; }
            else if (oppIdx == 3) { bx = tableCx + 94.0f;      by = tblY + 10.0f; bw = 158.0f; rx = bx; ry = tblY + 51.0f; maxCols = 7; compactLevel = 2; }
            else                  { bx = tblX + tblW - 198.0f; by = tblY + 84.0f; bw = 186.0f; bh = 42.0f; rx = bx; ry = tblY + 130.0f; maxCols = 7; compactLevel = 1; }
        } else if (totalOpp == 6) { // 7P: 2 Left + 2 Top + 2 Right
            if (oppIdx == 0)      { bx = tblX + 12.0f;         by = tblY + 104.0f; bw = 186.0f; rx = bx; ry = tblY + 144.0f; maxCols = 8; }
            else if (oppIdx == 1) { bx = tblX + 12.0f;         by = tblY + 16.0f;  bw = 186.0f; rx = bx; ry = tblY + 56.0f;  maxCols = 8; }
            else if (oppIdx == 2) { bx = tableCx - 176.0f;     by = tblY + 10.0f;  bw = 168.0f; rx = bx; ry = tblY + 51.0f;  maxCols = 8; }
            else if (oppIdx == 3) { bx = tableCx + 8.0f;       by = tblY + 10.0f;  bw = 168.0f; rx = bx; ry = tblY + 51.0f;  maxCols = 8; }
            else if (oppIdx == 4) { bx = tblX + tblW - 198.0f; by = tblY + 16.0f;  bw = 186.0f; rx = bx; ry = tblY + 56.0f;  maxCols = 8; }
            else                  { bx = tblX + tblW - 198.0f; by = tblY + 104.0f; bw = 186.0f; rx = bx; ry = tblY + 144.0f; maxCols = 8; }
        } else { // 8P: 2 Left + 3 Top + 2 Right
            if (oppIdx == 0)      { bx = tblX + 12.0f;         by = tblY + 104.0f; bw = 182.0f; rx = bx; ry = tblY + 144.0f; maxCols = 8; }
            else if (oppIdx == 1) { bx = tblX + 12.0f;         by = tblY + 16.0f;  bw = 182.0f; rx = bx; ry = tblY + 56.0f;  maxCols = 8; }
            else if (oppIdx == 2) { bx = tableCx - 203.0f;     by = tblY + 10.0f;  bw = 130.0f; rx = bx; ry = tblY + 51.0f;  maxCols = 6; }
            else if (oppIdx == 3) { bx = tableCx - 65.0f;      by = tblY + 10.0f;  bw = 130.0f; rx = bx; ry = tblY + 51.0f;  maxCols = 6; }
            else if (oppIdx == 4) { bx = tableCx + 73.0f;      by = tblY + 10.0f;  bw = 130.0f; rx = bx; ry = tblY + 51.0f;  maxCols = 6; }
            else if (oppIdx == 5) { bx = tblX + tblW - 194.0f; by = tblY + 16.0f;  bw = 182.0f; rx = bx; ry = tblY + 56.0f;  maxCols = 8; }
            else                  { bx = tblX + tblW - 194.0f; by = tblY + 104.0f; bw = 182.0f; rx = bx; ry = tblY + 144.0f; maxCols = 8; }
        }
    }

    static void getCardSeatAnchor(int seat, int mySeat, int totalSeats, float tblX, float tblY, float tblW, float tblH, float tableCx,
                                  float& outX, float& outY) {
        if (seat < 0) {
            float px = 0, py = 0, pw = 0, ph = 0;
            getCardTablePondRect(totalSeats, tblY, tblW, tableCx, px, py, pw, ph);
            outX = px + 38.0f;
            outY = py + ph * 0.5f;
            return;
        }
        if (seat == mySeat) {
            outX = tableCx;
            outY = tblY + tblH - 58.0f;
            return;
        }
        int oppIdx = ((seat - mySeat + totalSeats) % totalSeats) - 1;
        float bx = 0, by = 0, bw = 0, bh = 0, rx = 0, ry = 0;
        int mc = 5, cl = 0;
        getCardOpponentLayout(oppIdx, std::max(1, totalSeats - 1), tblX, tblY, tblW, tableCx, bx, by, bw, bh, rx, ry, mc, cl);
        outX = bx + bw * 0.5f;
        outY = by + bh * 0.5f;
    }

    void renderLiarPoker(int screenW, int screenH, CoopManager* coop = nullptr) {
        float tblX = 0, tblY = 0, tblW = 0, tblH = 0, tableCx = 0;
        getCardTableRect(screenW, screenH, tblX, tblY, tblW, tblH, tableCx);

        // Centered Wide Mahogany & Emerald Royal Cards Table
        UIRenderer::drawRect(tblX, tblY, tblW, tblH, Color4(0.22f, 0.11f, 0.06f, 0.97f), true, Color4(0.96f, 0.77f, 0.24f, 0.92f));
        UIRenderer::drawRect(tblX + 9.0f, tblY + 9.0f, tblW - 18.0f, tblH - 18.0f, Color4(0.05f, 0.22f, 0.12f, 0.97f), true, Color4(0.96f, 0.77f, 0.24f, 0.55f));

        bool playing = (liarState == LiarState::Playing);
        int mySeat = std::clamp(cardLocalSeat, 0, cardPlayerCount - 1);
        int totalOpp = std::max(1, cardPlayerCount - 1);

        // Render all 1..7 Opponents balanced evenly around Top / Left / Right of the table
        for (int k = 1; k < cardPlayerCount; ++k) {
            int seat = (mySeat + k) % cardPlayerCount;
            float bx = 0, by = 0, bw = 170.0f, bh = 42.0f, rx = 0, ry = 0;
            int maxCols = 5, compactLevel = 0;
            getCardOpponentLayout(k - 1, totalOpp, tblX, tblY, tblW, tableCx, bx, by, bw, bh, rx, ry, maxCols, compactLevel);
            renderCardOpponentBox(seat, bx, by, bw, bh, playing && liarCurrentTurn == seat);
            renderCardRiverRow(seat, rx, ry, maxCols, compactLevel);
        }

        // Center Arena: Shuffled 1/52 Deck(s) + Bonus Rank Card + Rules / Steal Card
        float pondW = 0, pondX = 0, pondY = 0, pondH = 0;
        getCardTablePondRect(cardPlayerCount, tblY, tblW, tableCx, pondX, pondY, pondW, pondH);
        UIRenderer::drawRect(pondX, pondY, pondW, pondH, Color4(0.04f, 0.12f, 0.08f, 0.92f), true, Color4(0.96f, 0.77f, 0.24f, 0.55f));

        // Deck Stack
        UIRenderer::drawRect(pondX + 8.0f, pondY + 10.0f, 58.0f, pondH - 20.0f, Color4(0.45f, 0.10f, 0.14f), true, Color4(0.96f, 0.80f, 0.28f));
        UIRenderer::drawStringCentered(std::to_string(cardDeckCountUsed) + "x52", pondX + 37.0f, pondY + 17.0f, 8.0f, Color4(0.98f, 0.88f, 0.42f));
        UIRenderer::drawStringCentered(std::to_string((int)cardDeck.size()), pondX + 37.0f, pondY + 35.0f, 13.8f, Color4(1, 1, 1));
        UIRenderer::drawStringCentered("LEFT", pondX + 37.0f, pondY + 56.0f, 6.8f, Color4(0.85f, 0.90f, 0.95f));

        // Bonus Playing Card
        UIRenderer::drawString("BONUS +0.5X", pondX + 74.0f, pondY + 5.0f, 6.8f, Color4(1.0f, 0.88f, 0.28f));
        PlayingCard bonusC{ liarBonusRank, liarBonusSuit, true };
        drawCardTablePlayingCard(bonusC, pondX + 74.0f, pondY + 16.0f, 52.0f, pondH - 24.0f, false, true, false);

        if (liarState == LiarState::StealWindow && cardHasLastDiscard) {
            UIRenderer::drawString("STEAL DROP!", pondX + 134.0f, pondY + 5.0f, 7.0f, Color4(0.45f, 1.0f, 0.58f));
            drawCardTablePlayingCard(cardLastDiscard, pondX + 134.0f, pondY + 16.0f, 52.0f, pondH - 24.0f, true, false, false);
        }
        float legX = pondX + (liarState == LiarState::StealWindow ? 194.0f : 134.0f);
        UIRenderer::drawString("ROYAL CARDS (" + std::to_string(cardPlayerCount) + "P • " + std::to_string(getCardsPerPlayerForSeats(cardPlayerCount)) + " CARDS):",
                               legX, pondY + 10.0f, 7.0f, Color4(0.98f, 0.88f, 0.36f));
        UIRenderer::drawString("• 3 OF A KIND (K-K-K)", legX, pondY + 27.0f, 6.9f, Color4(0.55f, 0.96f, 1.0f));
        UIRenderer::drawString("• 3-4 STRAIGHT (Q-K-A)", legX, pondY + 42.0f, 6.9f, Color4(0.45f, 1.0f, 0.58f));
        UIRenderer::drawString("• SAME COLOR/SUIT = 2X!", legX, pondY + 57.0f, 6.9f, Color4(1.0f, 0.85f, 0.30f));
        UIRenderer::drawString("• 2-CLICK CARD TO DROP!", legX, pondY + 72.0f, 6.9f, Color4(1.0f, 0.62f, 0.76f));

        // Your Discard River & Ready Status strip
        float myStatsY = tblY + tblH - 134.0f;
        std::string readyHint;
        int readyWays = countReadyMissingCards(cardHands[mySeat], readyHint);
        std::string myHdr = std::string(getLiarSeatName(mySeat)) + " PTS: " + formatCurrency(liarMatchPoints[mySeat]) +
                            "  |  SETS: " + std::to_string(cardWinCount[mySeat]);
        if (playerSelfWin.valid) myHdr += "  [WIN READY: " + playerSelfWin.title + "!]";
        else if (readyWays > 0)  myHdr += "  [1 AWAY -> NEED: " + readyHint + "]";
        UIRenderer::drawString(myHdr, tblX + 18.0f, myStatsY + 4.0f, 8.6f,
                               (playerSelfWin.valid || readyWays > 0) ? Color4(0.45f, 1.0f, 0.58f) : Color4(0.92f, 0.96f, 0.98f));
        renderCardRiverRow(mySeat, tblX + tblW - 266.0f, myStatsY - 12.0f, 8, 0);

        // Player's Playing Card Hand (6..11 Cards) Centered at Bottom — lifted on 1st click, discarded on 2nd click
        int nCards = (int)cardHands[mySeat].size();
        if (nCards > 0) {
            float gap = (nCards > 8) ? 5.0f : 8.0f;
            float cW = std::min(74.0f, (tblW - 84.0f) / std::max(1, nCards) - gap);
            float cH = 92.0f;
            float totalW = (float)nCards * cW + (float)std::max(0, nCards - 1) * gap;
            float startX = tableCx - totalW * 0.5f;
            float cardY = tblY + tblH - cH - 14.0f;
            const auto& activeWin = (liarState == LiarState::StealWindow) ? playerStealWin : playerSelfWin;
            for (int i = 0; i < nCards; ++i) {
                bool isSel = (i == selectedCardIdx);
                bool inSet = activeWin.valid &&
                    (std::find(activeWin.usedIndices.begin(), activeWin.usedIndices.end(), i) != activeWin.usedIndices.end());
                bool isBon = (cardHands[mySeat][i].rank == liarBonusRank);
                float liftY = isSel ? (cardY - 22.0f) : (inSet ? (cardY - 9.0f) : cardY);
                drawCardTablePlayingCard(cardHands[mySeat][i], startX + (float)i * (cW + gap), liftY, cW, cH, inSet, isBon, false, false, isSel);
            }
        }

        // Flying Dealt / Discarded Cards Animation Overlay
        for (const auto& fc : flyingCards) {
            float u = std::clamp(fc.elapsed / std::max(0.01f, fc.duration), 0.0f, 1.0f);
            float ease = 1.0f - (1.0f - u) * (1.0f - u) * (1.0f - u);
            float sx = 0, sy = 0, ex = 0, ey = 0;
            if (fc.isDiscard) {
                getCardSeatAnchor(fc.fromSeat, mySeat, cardPlayerCount, tblX, tblY, tblW, tblH, tableCx, sx, sy);
                ex = pondX + 160.0f;
                ey = pondY + pondH * 0.5f;
            } else {
                getCardSeatAnchor(-1, mySeat, cardPlayerCount, tblX, tblY, tblW, tblH, tableCx, sx, sy);
                getCardSeatAnchor(fc.toSeat, mySeat, cardPlayerCount, tblX, tblY, tblW, tblH, tableCx, ex, ey);
            }
            float px = sx + (ex - sx) * ease - 22.0f;
            float py = sy + (ey - sy) * ease - 29.0f - std::sin(ease * 3.1415926f) * 26.0f;
            if (fc.faceUp) {
                drawCardTablePlayingCard(fc.card, px, py, 44.0f, 58.0f, false, false, false);
            } else {
                drawCardBackMini(px, py, 44.0f, 58.0f);
            }
        }

        // Action Buttons (y = 472) & Message Strip (y = 524) centered beneath table
        float btnY = 472.0f, btnH = 44.0f;
        bool isGuestView = (coop && coop->isGuest());
        if (liarState == LiarState::Betting || liarState == LiarState::RoundOver) {
            if (isGuestView) {
                UIRenderer::drawRect(tableCx - 165.0f, btnY, 330.0f, btnH, Color4(0.14f, 0.22f, 0.26f, 0.94f), true, Color4(0.45f, 0.90f, 1.0f));
                UIRenderer::drawStringCentered("WAITING FOR HOST TO START MATCH...", tableCx, btnY + 14.0f, 11.4f, Color4(0.55f, 0.96f, 1.0f));
            } else {
                float dealX = tableCx - 135.0f, dealW = 270.0f;
                UIRenderer::drawRect(dealX, btnY, dealW, btnH, Color4(0.88f, 0.66f, 0.16f), true, Color4(1, 1, 1));
                UIRenderer::drawStringCentered("START " + std::to_string(cardPlayerCount) + "P ROYAL CARDS", tableCx, btnY + 14.0f, 13.4f, Color4(0.08f, 0.08f, 0.10f));
            }
        } else if (liarState == LiarState::Dealing) {
            UIRenderer::drawRect(tableCx - 180.0f, btnY, 360.0f, btnH, Color4(0.12f, 0.24f, 0.26f, 0.94f), true, Color4(0.45f, 0.96f, 1.0f));
            UIRenderer::drawStringCentered("DEALING REAL 1/52 CARDS TO " + std::to_string(cardPlayerCount) + " SEATS...",
                                           tableCx, btnY + 14.0f, 11.4f, Color4(0.55f, 0.96f, 1.0f));
        } else if (liarState == LiarState::StealWindow) {
            if (playerStealWin.valid && liarStealFromSeat != mySeat) {
                float stX = tableCx - 245.0f, stW = 260.0f;
                float pulse = 0.85f + 0.15f * std::sin(guideAnimTime * 9.0f);
                UIRenderer::drawRect(stX, btnY, stW, btnH, Color4(0.18f * pulse, 0.82f * pulse, 0.34f), true, Color4(1, 1, 1));
                UIRenderer::drawStringCentered("STEAL DROP WIN!", stX + stW * 0.5f, btnY + 14.0f, 13.0f, Color4(0.05f, 0.10f, 0.05f));

                float passX = tableCx + 30.0f, passW = 160.0f;
                UIRenderer::drawRect(passX, btnY, passW, btnH, Color4(0.32f, 0.20f, 0.22f), true, Color4(0.95f, 0.70f, 0.70f));
                UIRenderer::drawStringCentered("PASS (" + std::to_string((int)std::ceil(liarPhaseTimer)) + "s)",
                                               passX + passW * 0.5f, btnY + 14.0f, 12.0f, Color4(1, 1, 1));
            } else {
                UIRenderer::drawRect(tableCx - 165.0f, btnY, 330.0f, btnH, Color4(0.18f, 0.18f, 0.24f, 0.94f), true, Color4(0.96f, 0.77f, 0.24f, 0.7f));
                UIRenderer::drawStringCentered("STEAL WINDOW OPEN...", tableCx, btnY + 14.0f, 12.0f, Color4(0.98f, 0.88f, 0.34f));
            }
        } else if (liarState == LiarState::Playing && liarCurrentTurn == mySeat) {
            if (playerSelfWin.valid) {
                float pokX = tableCx - 140.0f, pokW = 280.0f;
                UIRenderer::drawRect(pokX, btnY, pokW, btnH, Color4(0.18f, 0.80f, 0.36f), true, Color4(1.0f, 0.94f, 0.36f));
                UIRenderer::drawStringCentered("CLAIM WIN! (ALL PAY)", tableCx, btnY + 14.0f, 13.0f, Color4(0.05f, 0.10f, 0.05f));
            } else if (selectedCardIdx >= 0 && selectedCardIdx < (int)cardHands[mySeat].size()) {
                const auto& sc = cardHands[mySeat][selectedCardIdx];
                UIRenderer::drawRect(tableCx - 200.0f, btnY, 400.0f, btnH, Color4(0.14f, 0.42f, 0.56f, 0.96f), true, Color4(0.32f, 0.96f, 1.0f));
                UIRenderer::drawStringCentered("CLICK AGAIN TO DISCARD [" + sc.getRankString() + sc.getSuitString() + "]",
                                               tableCx, btnY + 14.0f, 11.4f, Color4(1.0f, 0.96f, 0.55f));
            } else {
                UIRenderer::drawRect(tableCx - 200.0f, btnY, 400.0f, btnH, Color4(0.10f, 0.18f, 0.24f, 0.94f), true, Color4(0.45f, 0.90f, 1.0f, 0.7f));
                UIRenderer::drawStringCentered("CLICK ONCE TO LIFT • CLICK AGAIN TO DISCARD", tableCx, btnY + 14.0f, 10.6f, Color4(0.98f, 0.90f, 0.36f));
            }
        } else {
            UIRenderer::drawRect(tableCx - 165.0f, btnY, 330.0f, btnH, Color4(0.14f, 0.18f, 0.24f, 0.94f), true, Color4(0.96f, 0.77f, 0.24f, 0.7f));
            UIRenderer::drawStringCentered(std::string(getLiarSeatName(liarCurrentTurn)) + " IS THINKING...",
                                           tableCx, btnY + 14.0f, 12.2f, Color4(0.98f, 0.88f, 0.34f));
        }

        float msgW = std::min(780.0f, tblW);
        float msgX = tableCx - msgW * 0.5f;
        UIRenderer::drawRect(msgX, 524.0f, msgW, 42.0f, Color4(0.06f, 0.10f, 0.14f, 0.96f), true, liarMsgColor);
        UIRenderer::drawString(liarMessage, msgX + 14.0f, 530.0f, 9.8f, liarMsgColor);
        UIRenderer::drawString(liarOpponentBanter, msgX + 14.0f, 548.0f, 8.8f, Color4(0.84f, 0.90f, 0.95f));
    }

    // --- BOTTOM VEGAS CLAY CHIP RACK ---
    void renderBettingBar(int screenW, int screenH, int64_t treasury) {
        float barY = screenH - 74.0f;
        float barH = 54.0f;
        UIRenderer::drawRect(0, barY - 10.0f, (float)screenW, barH + 20.0f, Color4(0.06f, 0.08f, 0.12f, 0.98f), true, Color4(0.96f, 0.77f, 0.24f, 0.6f));
        UIRenderer::drawString("WAGER CHIPS:", 56.0f, barY - 6.0f, 10.0f, Color4(0.75f, 0.85f, 0.95f));

        int betValues[7] = { 10, 50, 100, 250, 500, 1000, 5000 };
        Color4 chipColors[7] = {
            Color4(0.82f, 0.84f, 0.88f), // 10 Ivory
            Color4(0.84f, 0.18f, 0.20f), // 50 Crimson
            Color4(0.18f, 0.44f, 0.86f), // 100 Cobalt
            Color4(0.16f, 0.68f, 0.32f), // 250 Emerald
            Color4(0.18f, 0.18f, 0.24f), // 500 Obsidian
            Color4(0.62f, 0.22f, 0.84f), // 1K Violet
            Color4(0.94f, 0.74f, 0.18f)  // 5K Gold
        };
        float bW = 58.0f;
        for (int b = 0; b < 7; b++) {
            float bx = 56.0f + b * (bW + 8.0f);
            bool isCurrent = (currentBet == betValues[b]);
            std::string label = (betValues[b] >= 1000) ? (std::to_string(betValues[b] / 1000) + "K") : std::to_string(betValues[b]);
            drawPokerChip(bx + bW * 0.5f, barY + 28.0f, 22.0f, chipColors[b], isCurrent, label);
        }

        float allInX = 56.0f + 7 * (bW + 8.0f);
        bool isAllIn = (currentBet == treasury);
        UIRenderer::drawRect(allInX, barY + 12.0f, 76.0f, 32.0f, isAllIn ? Color4(1, 0.85f, 0.2f) : Color4(0.7f, 0.15f, 0.15f), true, Color4(1, 1, 1));
        UIRenderer::drawStringCentered("ALL IN!", allInX + 38.0f, barY + 21.0f, 11.0f, isAllIn ? Color4(0, 0, 0) : Color4(1, 1, 1));

        float stX = allInX + 88.0f;
        float sW = 44.0f;
        const char* stepLabels[6] = { "-100", "-10", "+10", "+100", "1/2", "2X" };
        for (int s = 0; s < 6; s++) {
            float sx = stX + s * 50.0f;
            UIRenderer::drawRect(sx, barY + 12.0f, sW, 32.0f, Color4(0.18f, 0.22f, 0.30f), true, Color4(0.96f, 0.77f, 0.24f, 0.6f));
            UIRenderer::drawStringCentered(stepLabels[s], sx + sW * 0.5f, barY + 21.0f, 10.5f, Color4(0.95f, 0.95f, 0.98f));
        }

        float wagerX = screenW - 255.0f;
        UIRenderer::drawRect(wagerX, barY + 10.0f, 225.0f, 36.0f, Color4(0.10f, 0.14f, 0.20f, 0.95f), true, Color4(1.0f, 0.85f, 0.2f));
        UIRenderer::drawString("BET: " + formatCurrency(currentBet) + " COINS", wagerX + 14, barY + 21.0f, 12.0f, Color4(1.0f, 0.88f, 0.25f));
    }

    // --- LEFT-CORNER 3D CASINO HOSTESS (CasinoNene.vrm) MANDATORY TUTORIAL PANEL ---
    void renderHostessGuide(int screenW, int screenH) {
        float panelX = 20.0f;
        float panelW = 386.0f;
        float panelH = 326.0f;
        float panelY = std::max(148.0f, (float)screenH - 86.0f - panelH);

        UIRenderer::drawRect(panelX + 5.0f, panelY + 5.0f, panelW, panelH, Color4(0.01f, 0.02f, 0.02f, 0.75f));
        UIRenderer::drawRect(panelX, panelY, panelW, panelH, Color4(0.05f, 0.12f, 0.09f, 0.97f), true, Color4(0.96f, 0.77f, 0.24f, 0.95f));
        UIRenderer::drawRect(panelX + 4.0f, panelY + 4.0f, panelW - 8.0f, panelH - 8.0f, Color4(0, 0, 0, 0), true, Color4(0.24f, 0.78f, 0.48f, 0.45f));

        UIRenderer::drawRect(panelX, panelY, panelW, 24.0f, Color4(0.08f, 0.26f, 0.16f, 0.98f), true, Color4(0.96f, 0.77f, 0.24f, 0.85f));
        UIRenderer::drawString("CASINO VIP HOSTESS NENE  |  STEP " + std::to_string(guideStep + 1) + "/" + std::to_string(GUIDE_TOTAL_STEPS),
                               panelX + 10.0f, panelY + 6.0f, 9.4f, Color4(1.0f, 0.90f, 0.36f));

        float vpX = panelX + 8.0f, vpY = panelY + 30.0f, vpW = 146.0f, vpH = panelH - 40.0f;
        UIRenderer::drawRect(vpX, vpY, vpW, vpH, Color4(0.03f, 0.07f, 0.06f, 0.98f), true, Color4(0.96f, 0.77f, 0.24f, 0.65f));

        int scY = std::max(0, (int)std::floor((float)screenH - (vpY + vpH)));
        glEnable(GL_SCISSOR_TEST);
        glScissor(std::max(0, (int)vpX), scY, std::max(1, (int)vpW), std::max(1, (int)vpH));
        glViewport((GLint)vpX, (GLint)scY, (GLsizei)vpW, (GLsizei)vpH);

        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        gluPerspective(34.0f, vpW / std::max(1.0f, vpH), 1.0f, 180.0f);

        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();
        gluLookAt(0.0f, 10.2f, 38.5f, 0.0f, 9.8f, 0.0f, 0.0f, 1.0f, 0.0f);

        glEnable(GL_DEPTH_TEST);
        glClear(GL_DEPTH_BUFFER_BIT);
        glEnable(GL_LIGHTING);
        glEnable(GL_NORMALIZE);
        glEnable(GL_LIGHT0);
        float kPos[]  = { 12.0f, 24.0f, 24.0f, 1.0f };
        float kDiff[] = { 1.0f, 0.98f, 0.94f, 1.0f };
        float kAmb[]  = { 0.44f, 0.46f, 0.48f, 1.0f };
        glLightfv(GL_LIGHT0, GL_POSITION, kPos);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, kDiff);
        glLightfv(GL_LIGHT0, GL_AMBIENT, kAmb);

        glPushMatrix();
        glTranslatef(0.0f, -0.7f, 0.0f);
        Renderer3D::setMetalMaterial(78.0f);
        Renderer3D::drawCylinder(6.8f, 7.2f, 1.2f, 20, Color4(0.06f, 0.24f, 0.14f));
        glTranslatef(0.0f, 0.7f, 0.0f);
        Renderer3D::setGoldMaterial();
        glRotatef(90.0f, 1, 0, 0);
        Renderer3D::drawTorus(6.4f, 0.22f, 6, 22, Color4(0.96f, 0.78f, 0.24f));
        Renderer3D::resetMaterial();
        glPopMatrix();

        if (const VrmTexturedModel* VM = GlbCharacterRegistry::instance().getVrmModel(VrmSlot::CasinoNene)) {
            VrmBoneMat34 M[(int)AnimeBodyPart::Count];
            float breath = std::sin(guideAnimTime * 2.2f);
            float wave = std::sin(guideAnimTime * 4.5f);
            float shR = (guideStep == 0) ? (54.0f + wave * 12.0f) : 34.0f + breath * 4.0f;
            float elbR = (guideStep == 0) ? (62.0f + wave * 10.0f) : 52.0f;
            GlbCharacterRegistry::buildPoseMatrices(
                *VM,
                0.0f, -2.0f,
                std::sin(guideAnimTime * 1.1f) * 6.0f, -3.0f + breath * 2.0f, std::sin(guideAnimTime * 1.4f) * 3.5f,
                -16.0f + breath * 3.0f, -8.0f, 18.0f,
                shR, 10.0f, elbR,
                4.0f, -6.0f, -4.0f, 6.0f,
                M, 1.0f);

            float expr[(int)VrmExpr::Count] = {};
            expr[(int)VrmExpr::Happy] = (guideStep == 5) ? 0.55f : 0.75f;
            float blinkCycle = std::fmod(guideAnimTime, 3.6f);
            if (blinkCycle > 3.42f) expr[(int)VrmExpr::Blink] = std::sin((blinkCycle - 3.42f) / 0.18f * 3.1415926f);

            glPushMatrix();
            glRotatef(-72.0f + std::sin(guideAnimTime * 0.8f) * 6.0f, 0.0f, 1.0f, 0.0f);
            Renderer3D::setMaterial(0.14f, 0.13f, 0.14f, 18.0f);
            GlbCharacterRegistry::instance().drawVrmSlotSkinned(VrmSlot::CasinoNene, M, expr, 0.85f, guideAnimTime);

            auto mulPt = [](const VrmBoneMat34& B, const Vec3& p) -> Vec3 {
                return Vec3(B.m[0]*p.x + B.m[1]*p.y + B.m[2]*p.z + B.m[3],
                            B.m[4]*p.x + B.m[5]*p.y + B.m[6]*p.z + B.m[7],
                            B.m[8]*p.x + B.m[9]*p.y + B.m[10]*p.z + B.m[11]);
            };
            Vec3 handR_W = mulPt(M[(int)AnimeBodyPart::ArmRF], VM->shPivotR + VM->elOffR + Vec3(0.02f, -0.22f, 2.65f));
            glPushMatrix();
            glTranslatef(handR_W.x + 0.45f, handR_W.y + 0.35f, handR_W.z);
            glRotatef(78.0f, 0.0f, 0.0f, 1.0f);
            glRotatef(22.0f, 0.0f, 1.0f, 0.0f);
            ModelDrawer::drawKingOfSpadesCard(3.2f, 2.2f);
            glPopMatrix();
            glPopMatrix();
        }

        glDisable(GL_LIGHTING);
        glDisable(GL_DEPTH_TEST);
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();
        glDisable(GL_SCISSOR_TEST);
        glViewport(0, 0, (GLsizei)screenW, (GLsizei)screenH);
        Renderer3D::setup2DProjection(screenW, screenH);

        float txtX = panelX + 162.0f;
        float txtW = panelW - 172.0f;
        const char* stepTitles[GUIDE_TOTAL_STEPS] = {
            "WELCOME TO VEGAS!",
            "STEP 1: PICK A CHIP",
            "GAME 1/6: SLOTS (777)",
            "STEP 3: OPEN BLACKJACK",
            "GAME 2/6: BLACKJACK",
            "STEP 5: OPEN ROULETTE",
            "GAME 3/6: ROULETTE",
            "STEP 7: OPEN CRAPS",
            "GAME 4/6: CRAPS DICE",
            "STEP 9: OPEN TREBUCHET",
            "GAME 5/6: CRASH FLIGHT",
            "STEP 11: ROYAL CARDS",
            "GAME 6/6: ROYAL CARDS",
            "ALL 6 GAMES MASTERED!"
        };
        const char* stepBodies[GUIDE_TOTAL_STEPS] = {
            "Welcome, High-Roller! I will personally walk you through ALL 6 Casino games step by step! Click [NEXT >] below to begin.",
            "Look at the bottom Poker Chip rack! Click any Clay Chip (like the 100 Chip) to set your wager first.",
            "GAME 1 (SLOTS): Click [PULL LEVER!] or the red arm. Match 3 icons across the middle payline for up to 25X!",
            "Nice spin! Now click the [BLACKJACK] tab at the top bar to visit our Las Vegas 21 table!",
            "GAME 2 (BLACKJACK): Click [DEAL CARDS]. Reach closer to 21 than Vance without busting — HIT, STAND, DOUBLE or SPLIT!",
            "Great hand! Now click the [ROULETTE] tab to spin the 37-pocket European wheel!",
            "GAME 3 (ROULETTE): Pick any number (36X) or RED/BLACK/DOZEN, then click [SPIN ROULETTE] right now!",
            "Smooth spin! Next, click the [CRAPS DICE] tab for authentic Pass Line & Point puck action!",
            "GAME 4 (CRAPS): PASS LINE wins on 7/11 or sets a Point (4..10). Click [ROLL DICE!] to throw!",
            "Nice roll! Next up: click the [TREBUCHET] tab to ride the multiplier curve!",
            "GAME 5 (TREBUCHET CRASH): Click [LAUNCH TREBUCHET], wait as the multiplier climbs, then click [CASH OUT] before it snaps!",
            "Whoa, great cashout! Last table: click [ROYAL CARDS] for our realistic 1/52 multiplayer 2-8P card game!",
            "GAME 6 (ROYAL CARDS): Click [START 4P ROYAL CARDS]! Click a card 1x to lift, 2x to discard! Collect Triples/Straights & click [CLAIM WIN!]!",
            "All 6 tables trained! Royal Cards uses pure 1/52 shuffled decks (1 deck for 2-4P, 2 decks for 5-8P). Click [FINISH!]!"
        };
        if (tutorialWaitingSlots && guideStep == 2) {
            stepBodies[2] = "Reels are spinning! Watch each reel lock in one by one...";
        } else if (tutorialWaitingRoulette && guideStep == 6) {
            stepBodies[6] = "Ivory ball is orbiting the mahogany bowl... waiting for pocket drop!";
        } else if (tutorialWaitingCraps && guideStep == 8) {
            stepBodies[8] = "Ruby-red dice are bouncing down the felt...";
        } else if (tutorialWaitingCrashCashout && guideStep == 10) {
            stepBodies[10] = "Boulder airborne! Multiplier rising! Click [CASH OUT] now to lock your Coins!";
        }

        UIRenderer::drawRect(txtX, panelY + 32.0f, txtW, panelH - 82.0f, Color4(0.04f, 0.09f, 0.07f, 0.92f), true, Color4(0.28f, 0.72f, 0.46f, 0.55f));
        UIRenderer::drawString(stepTitles[guideStep], txtX + 8.0f, panelY + 42.0f, 10.6f, Color4(0.98f, 0.85f, 0.30f));

        std::string raw = stepBodies[guideStep];
        float lineY = panelY + 66.0f;
        size_t pos = 0;
        const size_t maxChars = 25;
        while (pos < raw.size()) {
            size_t len = std::min(maxChars, raw.size() - pos);
            if (pos + len < raw.size()) {
                size_t sp = raw.rfind(' ', pos + len);
                if (sp != std::string::npos && sp > pos) len = sp - pos;
            }
            std::string seg = raw.substr(pos, len);
            UIRenderer::drawString(seg, txtX + 8.0f, lineY, 9.6f, Color4(0.90f, 0.95f, 0.92f));
            lineY += 16.5f;
            pos += len;
            while (pos < raw.size() && raw[pos] == ' ') pos++;
        }

        // Action prompt / buttons
        float btnY = panelY + panelH - 42.0f;
        float btnH = 28.0f;
        if (isTutorialForced) {
            if (guideStep == 0 || guideStep == GUIDE_TOTAL_STEPS - 1) {
                float nextW = 114.0f, nextX = txtX + txtW - nextW;
                UIRenderer::drawRect(nextX, btnY, nextW, btnH, Color4(0.88f, 0.68f, 0.16f, 0.98f), true, Color4(1.0f, 0.95f, 0.72f));
                UIRenderer::drawStringCentered(guideStep == 0 ? "NEXT >" : "FINISH!", nextX + nextW * 0.5f, btnY + 8.0f, 10.0f, Color4(0.06f, 0.08f, 0.08f));
                drawSpotlightRing(nextX, btnY, nextW, btnH, "");
            } else {
                UIRenderer::drawRect(txtX, btnY, txtW, btnH, Color4(0.14f, 0.24f, 0.18f, 0.95f), true, Color4(0.98f, 0.84f, 0.30f));
                UIRenderer::drawStringCentered("FOLLOW HIGHLIGHTED STEP ->", txtX + txtW * 0.5f, btnY + 8.0f, 8.8f, Color4(1.0f, 0.90f, 0.36f));
            }
        } else {
            UIRenderer::drawRect(txtX, btnY, 58.0f, btnH, Color4(0.16f, 0.12f, 0.14f, 0.95f), true, Color4(0.75f, 0.40f, 0.40f));
            UIRenderer::drawStringCentered("CLOSE", txtX + 29.0f, btnY + 8.0f, 9.2f, Color4(0.95f, 0.80f, 0.80f));
            float nextW = 94.0f, nextX = txtX + txtW - nextW;
            if (guideStep > 0) {
                float backX = nextX - 58.0f;
                UIRenderer::drawRect(backX, btnY, 54.0f, btnH, Color4(0.12f, 0.20f, 0.24f, 0.95f), true, Color4(0.55f, 0.82f, 0.95f));
                UIRenderer::drawStringCentered("< BACK", backX + 27.0f, btnY + 8.0f, 9.0f, Color4(0.85f, 0.95f, 1.0f));
            }
            UIRenderer::drawRect(nextX, btnY, nextW, btnH, Color4(0.88f, 0.68f, 0.16f, 0.98f), true, Color4(1.0f, 0.95f, 0.72f));
            UIRenderer::drawStringCentered(guideStep < GUIDE_TOTAL_STEPS - 1 ? "NEXT >" : "GOT IT!", nextX + nextW * 0.5f, btnY + 8.0f, 9.8f, Color4(0.06f, 0.08f, 0.08f));
        }
    }

    struct HostessLossReaction {
        float sad;
        float surprised;
        float angry;
        float relaxed;
        float blink;
        float aa;
        float oh;
        float torsoLean;
        float headYawOff;
        float headPitchOff;
        float headRollOff;
        const char* caption;
    };

    static const HostessLossReaction& getHostessLossReaction(int variant) {
        static const HostessLossReaction kReactions[HOSTESS_LOSS_EXPR_COUNT] = {
            { 0.96f, 0.00f, 0.00f, 0.15f, 0.35f, 0.00f, 0.22f, -6.5f,   0.0f, -15.0f,  -4.0f, "SO HEARTBREAKING... (SIGH)" },
            { 0.80f, 0.58f, 0.00f, 0.00f, 0.00f, 0.00f, 0.58f, -3.0f,   4.0f,   5.0f,  12.0f, "NO WAY! THAT HURT TO SEE!" },
            { 0.78f, 0.00f, 0.00f, 0.00f, 0.88f, 0.00f, 0.00f, -4.0f,  14.0f,  -8.0f,  -6.0f, "I CAN'T EVEN LOOK... OOF!" },
            { 0.85f, 0.00f, 0.30f, 0.00f, 0.00f, 0.36f, 0.00f,  4.5f,  -6.0f,  -5.0f, -11.0f, "UGH, SUCH ROTTEN LUCK!" },
            { 0.92f, 0.00f, 0.00f, 0.38f, 0.45f, 0.00f, 0.10f, -7.0f, -14.0f, -18.0f,   4.0f, "MY HEART ACHES FOR YOU..." },
            { 0.68f, 0.82f, 0.00f, 0.00f, 0.00f, 0.54f, 0.00f, -2.5f,  -4.0f,   4.0f,  10.0f, "THAT WAS BRUTAL!! OUCH!" },
            { 0.94f, 0.00f, 0.00f, 0.00f, 0.22f, 0.00f, 0.42f, -1.5f,  10.0f,  -4.0f, -15.0f, "OH NOO... SO UNLUCKY!" },
            { 0.72f, 0.00f, 0.62f, 0.00f, 0.00f, 0.25f, 0.20f,  5.0f,  -8.0f,  -9.0f,   6.0f, "THE HOUSE PLAYED DIRTY!" },
            { 0.90f, 0.00f, 0.00f, 0.00f, 0.62f, 0.26f, 0.00f, -4.5f,   2.0f, -12.0f,   8.0f, "HOLD ON... DON'T GIVE UP!" },
            { 0.66f, 0.48f, 0.00f, 0.42f, 0.00f, 0.00f, 0.32f, -3.5f, -20.0f,  -6.0f,  11.0f, "HOW DID THAT MISS?!" },
            { 0.98f, 0.25f, 0.00f, 0.00f, 0.18f, 0.00f, 0.68f, -4.0f,   6.0f,  -6.0f,  -9.0f, "MY POOR HIGH-ROLLER...!" },
            { 0.80f, 0.00f, 0.00f, 0.48f, 0.92f, 0.00f, 0.00f, -6.0f,  -3.0f, -16.0f,  -3.0f, "ALAS... FATE WAS CRUEL." },
            { 0.82f, 0.00f, 0.38f, 0.00f, 0.00f, 0.48f, 0.00f,  6.0f, -12.0f,  -3.0f, -13.0f, "WAIT! THIS TABLE'S CURSED!" },
            { 0.74f, 0.74f, 0.00f, 0.00f, 0.28f, 0.00f, 0.44f, -2.0f,   8.0f,   2.0f,  14.0f, "WHAAAT?! UNBELIEVABLE!" },
            { 0.90f, 0.00f, 0.00f, 0.56f, 0.16f, 0.00f, 0.26f, -3.0f,   5.0f, -10.0f,  13.0f, "IT'S OKAY... NEXT HAND!" }
        };
        return kReactions[std::clamp(variant, 0, HOSTESS_LOSS_EXPR_COUNT - 1)];
    }

    // --- PERMANENT CHEST-UP (BUST) CASINO HOSTESS OBSERVER AFTER TUTORIAL FINISHES ---
    void renderHostessObserver(int screenW, int screenH) {
        float obsX = 0.0f, obsY = 0.0f, obsW = 0.0f, obsH = 0.0f;
        getObserverRect(screenH, obsX, obsY, obsW, obsH);

        bool reactingLoss = (hostessObsReactTimer > 0.0f && hostessObsMood < 0);
        bool reactingWin  = (hostessObsReactTimer > 0.0f && hostessObsMood > 0);
        Color4 frameBd = reactingLoss ? Color4(1.0f, 0.42f, 0.46f, 0.96f)
                       : (reactingWin ? Color4(0.38f, 1.0f, 0.58f, 0.96f) : Color4(0.96f, 0.77f, 0.24f, 0.90f));
        Color4 hdrBg   = reactingLoss ? Color4(0.34f, 0.08f, 0.12f, 0.98f) : Color4(0.08f, 0.25f, 0.15f, 0.98f);

        UIRenderer::drawRect(obsX + 5.0f, obsY + 5.0f, obsW, obsH, Color4(0.01f, 0.02f, 0.02f, 0.74f));
        UIRenderer::drawRect(obsX, obsY, obsW, obsH, Color4(0.05f, 0.12f, 0.09f, 0.96f), true, frameBd);
        UIRenderer::drawRect(obsX, obsY, obsW, 22.0f, hdrBg, true, Color4(frameBd.r, frameBd.g, frameBd.b, 0.85f));
        std::string hdrTitle = reactingLoss
            ? ("VIP HOSTESS • SAD #" + std::to_string(hostessObsLossVariant + 1) + "/15")
            : "VIP HOSTESS";
        UIRenderer::drawStringCentered(hdrTitle, obsX + obsW * 0.5f, obsY + 5.0f, 9.0f,
                                       reactingLoss ? Color4(1.0f, 0.72f, 0.76f) : Color4(1.0f, 0.90f, 0.36f));

        float vpX = obsX + 6.0f, vpY = obsY + 25.0f, vpW = obsW - 12.0f, vpH = obsH - 62.0f;
        UIRenderer::drawRect(vpX, vpY, vpW, vpH, Color4(0.03f, 0.07f, 0.06f, 0.98f), true,
                             Color4(frameBd.r, frameBd.g, frameBd.b, 0.55f));

        int scY = std::max(0, (int)std::floor((float)screenH - (vpY + vpH)));
        glEnable(GL_SCISSOR_TEST);
        glScissor(std::max(0, (int)vpX), scY, std::max(1, (int)vpW), std::max(1, (int)vpH));
        glViewport((GLint)vpX, (GLint)scY, (GLsizei)vpW, (GLsizei)vpH);

        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        // Tight Chest-Up (Bust) Perspective Crop: frames strictly from mid-chest up past the bunny ear tips!
        gluPerspective(27.0f, vpW / std::max(1.0f, vpH), 1.0f, 180.0f);

        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();
        gluLookAt(0.0f, 15.95f, 14.8f, 0.0f, 15.85f, 0.0f, 0.0f, 1.0f, 0.0f);

        glEnable(GL_DEPTH_TEST);
        glClear(GL_DEPTH_BUFFER_BIT);
        glEnable(GL_LIGHTING);
        glEnable(GL_NORMALIZE);
        glEnable(GL_LIGHT0);
        float kPos[]  = { 10.0f, 20.0f, 22.0f, 1.0f };
        float kDiff[] = { 1.0f, 0.98f, 0.94f, 1.0f };
        float kAmb[]  = { 0.46f, 0.48f, 0.50f, 1.0f };
        glLightfv(GL_LIGHT0, GL_POSITION, kPos);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, kDiff);
        glLightfv(GL_LIGHT0, GL_AMBIENT, kAmb);

        if (const VrmTexturedModel* VM = GlbCharacterRegistry::instance().getVrmModel(VrmSlot::CasinoNene)) {
            VrmBoneMat34 M[(int)AnimeBodyPart::Count];
            float breath = std::sin(guideAnimTime * 2.1f);
            float tLean  = -1.5f;
            float lookYaw = -12.0f + std::sin(guideAnimTime * 0.95f) * 8.0f;
            float headPitch = -2.0f + breath * 1.8f;
            float headRoll  = std::sin(guideAnimTime * 1.25f) * 3.0f;
            float shL = -10.0f + breath * 2.0f;
            float shR =  14.0f + breath * 2.0f;

            float expr[(int)VrmExpr::Count] = {};
            if (reactingWin) {
                expr[(int)VrmExpr::Happy] = 0.88f;
                headPitch = 3.0f + std::sin(guideAnimTime * 6.0f) * 4.0f;
            } else if (reactingLoss) {
                const HostessLossReaction& lr = getHostessLossReaction(hostessObsLossVariant);
                float sway = std::sin(guideAnimTime * ((hostessObsLossVariant == 2 || hostessObsLossVariant == 13) ? 8.5f : 3.2f));
                tLean    = lr.torsoLean;
                lookYaw  = -10.0f + lr.headYawOff + ((hostessObsLossVariant == 2 || hostessObsLossVariant == 13) ? sway * 11.0f : sway * 2.5f);
                headPitch = lr.headPitchOff + breath * 2.2f;
                headRoll  = lr.headRollOff + ((hostessObsLossVariant == 8) ? sway * 6.0f : 0.0f);
                shL -= 5.0f;
                shR -= 4.0f;
                expr[(int)VrmExpr::Sad]       = lr.sad;
                expr[(int)VrmExpr::Surprised] = lr.surprised;
                expr[(int)VrmExpr::Angry]     = lr.angry;
                expr[(int)VrmExpr::Relaxed]   = lr.relaxed;
                expr[(int)VrmExpr::Blink]     = lr.blink;
                expr[(int)VrmExpr::Aa]        = lr.aa;
                expr[(int)VrmExpr::Oh]        = lr.oh;
            } else {
                expr[(int)VrmExpr::Happy] = 0.42f;
            }

            float blinkCycle = std::fmod(guideAnimTime, 3.8f);
            if (blinkCycle > 3.62f) {
                expr[(int)VrmExpr::Blink] = std::max(expr[(int)VrmExpr::Blink],
                    std::sin((blinkCycle - 3.62f) / 0.18f * 3.1415926f));
            }

            GlbCharacterRegistry::buildPoseMatrices(
                *VM,
                0.0f, tLean,
                lookYaw, headPitch, headRoll,
                shL, -8.0f, 22.0f,
                shR,  8.0f, 26.0f,
                2.0f, -4.0f, -2.0f, 4.0f,
                M, 1.0f);

            glPushMatrix();
            glRotatef(-62.0f + std::sin(guideAnimTime * 0.7f) * 5.0f, 0.0f, 1.0f, 0.0f);
            Renderer3D::setMaterial(0.14f, 0.13f, 0.14f, 18.0f);
            GlbCharacterRegistry::instance().drawVrmSlotSkinned(VrmSlot::CasinoNene, M, expr, 0.85f, guideAnimTime);
            glPopMatrix();
        }

        glDisable(GL_LIGHTING);
        glDisable(GL_DEPTH_TEST);
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();
        glDisable(GL_SCISSOR_TEST);
        glViewport(0, 0, (GLsizei)screenW, (GLsizei)screenH);
        Renderer3D::setup2DProjection(screenW, screenH);

        // Bottom caption strip beneath her bust portrait (prominently displays sad line when player loses!)
        float capX = obsX + 6.0f, capY = obsY + obsH - 34.0f, capW = obsW - 12.0f, capH = 29.0f;
        if (reactingLoss) {
            const HostessLossReaction& lr = getHostessLossReaction(hostessObsLossVariant);
            UIRenderer::drawRect(capX, capY, capW, capH, Color4(0.30f, 0.07f, 0.10f, 0.96f), true, Color4(1.0f, 0.44f, 0.46f));
            UIRenderer::drawStringCentered(lr.caption, obsX + obsW * 0.5f, capY + 4.0f, 8.2f, Color4(1.0f, 0.80f, 0.82f));
            UIRenderer::drawStringCentered("(BET LOST — STAY STRONG!)", obsX + obsW * 0.5f, capY + 17.0f, 6.8f, Color4(0.98f, 0.62f, 0.62f));
        } else if (reactingWin) {
            UIRenderer::drawRect(capX, capY, capW, capH, Color4(0.08f, 0.28f, 0.14f, 0.95f), true, Color4(0.45f, 1.0f, 0.58f));
            UIRenderer::drawStringCentered("NICE WIN! KEEP GOING!", obsX + obsW * 0.5f, capY + 9.0f, 8.8f, Color4(0.48f, 1.0f, 0.62f));
        } else {
            UIRenderer::drawRect(capX, capY, capW, capH, Color4(0.04f, 0.09f, 0.08f, 0.90f), true, Color4(0.96f, 0.77f, 0.24f, 0.40f));
            UIRenderer::drawStringCentered("WATCHING YOUR GAME...", obsX + obsW * 0.5f, capY + 9.0f, 8.4f, Color4(0.75f, 0.92f, 0.82f));
        }
    }
};

} // namespace MedievalTD
