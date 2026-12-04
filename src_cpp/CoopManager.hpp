#pragma once

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <string>
#include <vector>
#include <array>
#include <cstring>
#include <cstdint>
#include <algorithm>
#include <ctime>

namespace MedievalTD {

enum class CoopRole : uint8_t {
    None = 0,
    Host,
    Guest
};

enum class CoopPktType : uint8_t {
    JoinReq = 1,
    JoinAck = 2,
    RosterSync = 3,
    MatchStart = 4,
    DeployReq = 5,
    StateSync = 6,
    UnitBatch = 7,
    HostSettings = 8,
    CardRoomAction = 9,
    CardRoomSnapshot = 10
};

struct CoopMemberSlot {
    bool occupied = false;
    bool isHost = false;
    char name[24] = {};
    uint32_t deploys = 0;
};

#pragma pack(push, 1)
struct CoopDiscoveryBeacon {
    uint32_t magic = 0x48565542; // "HVUB"
    char roomCode[8];
    char hostName[24];
    uint16_t tcpPort;
    int32_t stageIdx;
    uint8_t isEndless;
    uint8_t difficulty;
    uint8_t playerCount;
    uint8_t maxPlayers;
};
#pragma pack(pop)

struct CoopDiscoveredRoom {
    std::string roomCode;
    std::string hostName;
    std::string hostIp;
    uint16_t tcpPort = 27450;
    int stageIdx = 0;
    bool isEndless = false;
    int difficulty = 0;
    int playerCount = 1;
    int maxPlayers = 10;
    uint64_t lastSeenMs = 0;
};

#pragma pack(push, 1)
struct CoopPktHeader {
    uint32_t magic = 0x48565543; // "HVUC"
    uint8_t type = 0;
    uint16_t payloadBytes = 0;
};

struct CoopJoinReq {
    char roomCode[8];
    char playerName[24];
};

struct CoopJoinAck {
    uint8_t accepted;
    uint8_t assignedSlot;
    char message[48];
};

struct CoopRosterSync {
    char roomCode[8];
    uint16_t port;
    int32_t hostStageIdx;
    uint8_t hostIsEndless;
    uint8_t hostDifficulty;
    uint8_t playerCount;
    uint8_t occupiedMask[10];
    char names[10][24];
    uint32_t deploys[10];
};

struct CoopMatchStart {
    int32_t stageIdx;
    uint8_t isEndless;
    uint8_t difficulty;
    float gameSpeed;
};

struct CoopDeployReq {
    uint16_t unitTypeId;
    float x;
    float z;
    uint8_t senderSlot;
};

struct CoopStateSync {
    int32_t sharedGold;
    float castleHp;
    float castleMaxHp;
    float gameSpeed;
    int32_t currentWave;
    int32_t totalWaves;
    int32_t endlessDay;
    uint8_t isPaused;
    uint8_t isWon;
    uint8_t isLost;
    int32_t stageIdx;
    uint8_t isEndless;
};

struct CoopNetUnit {
    uint16_t unitTypeId;
    uint8_t isDefender;
    uint8_t isDead;
    float x;
    float y;
    float z;
    float hpRatio;
};

struct CardRoomActionPkt {
    uint8_t senderSlot;
    uint8_t actionType; // 0 = DeclareSet, 1 = DiscardCard, 2 = StealDrop, 3 = PassSteal
    int32_t arg;
};

struct CardRoomSnapshotPkt {
    uint8_t matchActive;
    uint8_t phase;          // 0=Betting, 1=Playing, 2=StealWindow, 3=RoundOver, 4=Dealing
    uint8_t seatCount;      // 2..8
    uint8_t deckCountUsed;  // 1 (52 cards) or 2 (104 cards for 5+ players)
    uint8_t currentTurn;
    uint8_t stealFromSeat;
    uint8_t bonusRank;
    uint8_t bonusSuit;
    uint16_t deckRemaining;
    uint8_t hasLastDiscard;
    uint8_t lastDiscardRank;
    uint8_t lastDiscardSuit;
    int32_t betAnte;
    int32_t matchPoints[8];
    uint16_t winCounts[8];
    uint8_t isHumanSeat[8];
    char seatNames[8][24];
    char seatActions[8][24];
    uint8_t handSizes[8];
    uint8_t handRanks[8][12];
    uint8_t handSuits[8][12];
    uint8_t discardCounts[8];
    uint8_t discardRanks[8][8];
    uint8_t discardSuits[8][8];
    char bannerMsg[128];
    char subMsg[128];
    uint8_t matchOutcomeFlag; // 0=ongoing, 1=finished
};
#pragma pack(pop)

class CoopManager {
public:
    static constexpr int MAX_COOP_PLAYERS = 10;
    static constexpr uint16_t BASE_COOP_PORT = 27450;
    static constexpr uint16_t DISCOVERY_UDP_PORT = 27460;

    CoopRole role = CoopRole::None;
    bool wsaInitialized = false;
    SOCKET listenSock = INVALID_SOCKET;
    SOCKET clientSock = INVALID_SOCKET;
    SOCKET discTxSock = INVALID_SOCKET;
    SOCKET discRxSock = INVALID_SOCKET;
    uint16_t activePort = BASE_COOP_PORT;
    uint16_t discoveryPort = DISCOVERY_UDP_PORT;
    bool requireWifiCheck = true;
    bool wifiConnectedCached = false;
    uint64_t lastWifiProbeMs = 0;
    float beaconTxTimer = 0.0f;
    std::vector<CoopDiscoveredRoom> discoveredRooms;
    std::string roomCode = "HVU001";
    std::string localName = "Commander";
    std::string joinCodeInput;
    std::string statusBanner = "Connect to Wi-Fi, Host a Room or Enter Room Code to Join.";

    // Lobby Selection State (Only Host may edit stage / speed!)
    int hostSelectedStage = 0; // 0-based (0 = 1-1)
    bool hostEndlessMode = false;
    int hostDifficulty = 0;
    int localSlotIdx = 0; // 0 = Host, 1..9 = Guest

    std::array<CoopMemberSlot, MAX_COOP_PLAYERS> members{};
    std::array<SOCKET, MAX_COOP_PLAYERS> peerSockets{};
    std::array<std::vector<uint8_t>, MAX_COOP_PLAYERS> hostRxBufs;
    std::vector<uint8_t> guestRxBuf;

    // Pending match events consumed by main.cpp / GameManager
    bool pendingMatchStart = false;
    CoopMatchStart startedMatchInfo{};

    std::vector<CoopDeployReq> pendingGuestDeploys;
    bool hasNewStateSync = false;
    CoopStateSync latestStateSync{};
    bool hasNewUnitBatch = false;
    std::vector<CoopNetUnit> latestUnits;

    // Casino Card Table Room Events
    std::vector<CardRoomActionPkt> pendingCardActions;
    bool hasNewCardSnapshot = false;
    CardRoomSnapshotPkt latestCardSnapshot{};

    float syncTxTimer = 0.0f;

    CoopManager() {
        peerSockets.fill(INVALID_SOCKET);
    }

    ~CoopManager() {
        closeRoom();
        closeDiscovery();
    }

    bool ensureWsa() {
        if (wsaInitialized) return true;
        WSADATA wd{};
        if (WSAStartup(MAKEWORD(2, 2), &wd) == 0) {
            wsaInitialized = true;
            return true;
        }
        return false;
    }

    static bool isValidLanIPv4(uint32_t netOrderIp) {
        uint32_t hostIp = ntohl(netOrderIp);
        if (hostIp == 0) return false;
        uint8_t b0 = (uint8_t)((hostIp >> 24) & 0xFF);
        uint8_t b1 = (uint8_t)((hostIp >> 16) & 0xFF);
        if (b0 == 127) return false;                    // Loopback 127.0.0.0/8
        if (b0 == 169 && b1 == 254) return false;       // Unconfigured APIPA 169.254.0.0/16
        return true;
    }

    std::vector<uint32_t> getLocalBroadcastAddrs() {
        std::vector<uint32_t> bcasts;
        if (!ensureWsa()) return bcasts;
        SOCKET probe = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (probe != INVALID_SOCKET) {
            INTERFACE_INFO ifaces[16]{};
            DWORD bytesRet = 0;
            if (WSAIoctl(probe, SIO_GET_INTERFACE_LIST, nullptr, 0, ifaces, sizeof(ifaces), &bytesRet, nullptr, nullptr) == 0) {
                int count = (int)(bytesRet / sizeof(INTERFACE_INFO));
                for (int i = 0; i < count; ++i) {
                    if ((ifaces[i].iiFlags & IFF_UP) == 0) continue;
                    if ((ifaces[i].iiFlags & IFF_LOOPBACK) != 0) continue;
                    if (ifaces[i].iiAddress.AddressIn.sin_family != AF_INET) continue;
                    uint32_t ip = ifaces[i].iiAddress.AddressIn.sin_addr.s_addr;
                    uint32_t mask = ifaces[i].iiNetmask.AddressIn.sin_addr.s_addr;
                    if (!isValidLanIPv4(ip)) continue;
                    uint32_t bcast = (mask != 0) ? (ip | ~mask) : INADDR_BROADCAST;
                    if (std::find(bcasts.begin(), bcasts.end(), bcast) == bcasts.end()) {
                        bcasts.push_back(bcast);
                    }
                }
            }
            closesocket(probe);
        }
        return bcasts;
    }

    bool hasActiveWifiOrLan() {
        std::vector<uint32_t> bcasts = getLocalBroadcastAddrs();
        if (!bcasts.empty()) return true;
        if (!ensureWsa()) return false;
        char hostBuf[128]{};
        if (gethostname(hostBuf, sizeof(hostBuf)) == 0) {
            addrinfo hints{};
            hints.ai_family = AF_INET;
            addrinfo* res = nullptr;
            if (getaddrinfo(hostBuf, nullptr, &hints, &res) == 0 && res) {
                bool found = false;
                for (addrinfo* p = res; p; p = p->ai_next) {
                    if (p->ai_family == AF_INET) {
                        uint32_t ip = ((sockaddr_in*)p->ai_addr)->sin_addr.s_addr;
                        if (isValidLanIPv4(ip)) { found = true; break; }
                    }
                }
                freeaddrinfo(res);
                if (found) return true;
            }
        }
        return false;
    }

    bool isWifiConnected(bool forceRefresh = false) {
        uint64_t now = GetTickCount64();
        if (forceRefresh || lastWifiProbeMs == 0 || (now - lastWifiProbeMs) >= 850) {
            lastWifiProbeMs = now;
            wifiConnectedCached = hasActiveWifiOrLan();
        }
        return wifiConnectedCached;
    }

    void closeDiscovery() {
        if (discTxSock != INVALID_SOCKET) {
            closesocket(discTxSock);
            discTxSock = INVALID_SOCKET;
        }
        if (discRxSock != INVALID_SOCKET) {
            closesocket(discRxSock);
            discRxSock = INVALID_SOCKET;
        }
        discoveredRooms.clear();
    }

    bool ensureDiscoveryRx() {
        if (discRxSock != INVALID_SOCKET) return true;
        if (!ensureWsa()) return false;
        SOCKET s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (s == INVALID_SOCKET) return false;
        int opt = 1;
        setsockopt(s, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));
        setsockopt(s, SOL_SOCKET, SO_BROADCAST, (const char*)&opt, sizeof(opt));
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = INADDR_ANY;
        addr.sin_port = htons(discoveryPort);
        if (bind(s, (const sockaddr*)&addr, sizeof(addr)) != 0) {
            closesocket(s);
            return false;
        }
        setNonBlocking(s);
        discRxSock = s;
        return true;
    }

    bool ensureDiscoveryTx() {
        if (discTxSock != INVALID_SOCKET) return true;
        if (!ensureWsa()) return false;
        SOCKET s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (s == INVALID_SOCKET) return false;
        int opt = 1;
        setsockopt(s, SOL_SOCKET, SO_BROADCAST, (const char*)&opt, sizeof(opt));
        setNonBlocking(s);
        discTxSock = s;
        return true;
    }

    void broadcastDiscoveryBeacon() {
        if (role != CoopRole::Host) return;
        if (!ensureDiscoveryTx()) return;
        CoopDiscoveryBeacon b{};
        b.magic = 0x48565542;
        std::snprintf(b.roomCode, sizeof(b.roomCode), "%s", roomCode.c_str());
        std::snprintf(b.hostName, sizeof(b.hostName), "%s", localName.c_str());
        b.tcpPort = activePort;
        b.stageIdx = hostSelectedStage;
        b.isEndless = hostEndlessMode ? 1 : 0;
        b.difficulty = (uint8_t)std::clamp(hostDifficulty, 0, 4);
        b.playerCount = (uint8_t)countPlayers();
        b.maxPlayers = (uint8_t)MAX_COOP_PLAYERS;

        std::vector<uint32_t> dests = getLocalBroadcastAddrs();
        dests.push_back(INADDR_BROADCAST);
        dests.push_back(htonl(INADDR_LOOPBACK));
        for (uint32_t destIp : dests) {
            for (uint16_t dp = discoveryPort; dp <= discoveryPort + 3; ++dp) {
                sockaddr_in to{};
                to.sin_family = AF_INET;
                to.sin_port = htons(dp);
                to.sin_addr.s_addr = destIp;
                sendto(discTxSock, (const char*)&b, sizeof(b), 0, (const sockaddr*)&to, sizeof(to));
            }
        }
    }

    void pollDiscovery() {
        if (!ensureDiscoveryRx()) return;
        uint64_t now = GetTickCount64();
        for (int iter = 0; iter < 32; ++iter) {
            CoopDiscoveryBeacon b{};
            sockaddr_in from{};
            int fromLen = sizeof(from);
            int n = recvfrom(discRxSock, (char*)&b, sizeof(b), 0, (sockaddr*)&from, &fromLen);
            if (n < (int)sizeof(b)) break;
            if (b.magic != 0x48565542) continue;
            b.roomCode[7] = '\0';
            b.hostName[23] = '\0';
            std::string code = normalizeCode(b.roomCode);
            if (code.empty()) continue;

            char ipStr[32]{};
            inet_ntop(AF_INET, &from.sin_addr, ipStr, sizeof(ipStr));
            std::string senderIp = ipStr[0] ? ipStr : "127.0.0.1";

            bool updated = false;
            for (auto& r : discoveredRooms) {
                if (r.roomCode == code && r.hostIp == senderIp && r.tcpPort == b.tcpPort) {
                    r.hostName = b.hostName[0] ? b.hostName : "Host";
                    r.stageIdx = b.stageIdx;
                    r.isEndless = (b.isEndless != 0);
                    r.difficulty = b.difficulty;
                    r.playerCount = b.playerCount;
                    r.maxPlayers = b.maxPlayers;
                    r.lastSeenMs = now;
                    updated = true;
                    break;
                }
            }
            if (!updated && discoveredRooms.size() < 24) {
                CoopDiscoveredRoom nr{};
                nr.roomCode = code;
                nr.hostName = b.hostName[0] ? b.hostName : "Host";
                nr.hostIp = senderIp;
                nr.tcpPort = b.tcpPort;
                nr.stageIdx = b.stageIdx;
                nr.isEndless = (b.isEndless != 0);
                nr.difficulty = b.difficulty;
                nr.playerCount = b.playerCount;
                nr.maxPlayers = b.maxPlayers;
                nr.lastSeenMs = now;
                discoveredRooms.push_back(std::move(nr));
            }
        }
        discoveredRooms.erase(
            std::remove_if(discoveredRooms.begin(), discoveredRooms.end(),
                           [now](const CoopDiscoveredRoom& r) { return (now - r.lastSeenMs) > 3200; }),
            discoveredRooms.end());
    }

    static void setNonBlocking(SOCKET s) {
        if (s == INVALID_SOCKET) return;
        u_long mode = 1;
        ioctlsocket(s, FIONBIO, &mode);
    }

    static std::string normalizeCode(const std::string& raw) {
        std::string out;
        for (char c : raw) {
            if (c >= 'a' && c <= 'z') out.push_back(c - 'a' + 'A');
            else if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) out.push_back(c);
            if (out.size() >= 6) break;
        }
        return out;
    }

    static std::string generateRoomCode() {
        static const char kAlpha[] = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
        uint64_t seed = static_cast<uint64_t>(GetTickCount64()) ^ (static_cast<uint64_t>(std::time(nullptr)) * 2654435761ULL);
        std::string code;
        for (int i = 0; i < 6; i++) {
            seed ^= seed << 13;
            seed ^= seed >> 7;
            seed ^= seed << 17;
            code.push_back(kAlpha[seed % (sizeof(kAlpha) - 1)]);
        }
        return code;
    }

    int countPlayers() const {
        int c = 0;
        for (const auto& m : members) {
            if (m.occupied) c++;
        }
        return c;
    }

    bool isInRoom() const { return role != CoopRole::None; }
    bool isHost() const { return role == CoopRole::Host; }
    bool isGuest() const { return role == CoopRole::Guest; }

    void closeRoom() {
        if (listenSock != INVALID_SOCKET) {
            closesocket(listenSock);
            listenSock = INVALID_SOCKET;
        }
        if (clientSock != INVALID_SOCKET) {
            closesocket(clientSock);
            clientSock = INVALID_SOCKET;
        }
        for (int i = 0; i < MAX_COOP_PLAYERS; i++) {
            if (peerSockets[i] != INVALID_SOCKET) {
                closesocket(peerSockets[i]);
                peerSockets[i] = INVALID_SOCKET;
            }
            hostRxBufs[i].clear();
            members[i] = CoopMemberSlot{};
        }
        guestRxBuf.clear();
        pendingGuestDeploys.clear();
        pendingMatchStart = false;
        hasNewStateSync = false;
        hasNewUnitBatch = false;
        pendingCardActions.clear();
        hasNewCardSnapshot = false;
        role = CoopRole::None;
        localSlotIdx = 0;
    }

    bool hostRoom(const std::string& hostPlayerName, int startStage, int diffIdx, const std::string& customCode = "") {
        closeRoom();
        if (!ensureWsa()) {
            statusBanner = "ERROR: Network initialization failed!";
            return false;
        }
        if (requireWifiCheck && !isWifiConnected(true)) {
            statusBanner = "WI-FI CONNECTION REQUIRED FOR CO-OP! PLEASE CONNECT TO WI-FI.";
            return false;
        }
        // Host transmits beacons and does not need to hold a discovery listener socket
        if (discRxSock != INVALID_SOCKET) {
            closesocket(discRxSock);
            discRxSock = INVALID_SOCKET;
        }
        SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (s == INVALID_SOCKET) {
            statusBanner = "ERROR: Cannot allocate TCP socket!";
            return false;
        }
        int opt = 1;
        setsockopt(s, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));

        bool bound = false;
        for (uint16_t p = BASE_COOP_PORT; p < BASE_COOP_PORT + 10; p++) {
            sockaddr_in addr{};
            addr.sin_family = AF_INET;
            addr.sin_addr.s_addr = INADDR_ANY;
            addr.sin_port = htons(p);
            if (bind(s, (const sockaddr*)&addr, sizeof(addr)) == 0) {
                activePort = p;
                bound = true;
                break;
            }
        }
        if (!bound || listen(s, 12) != 0) {
            closesocket(s);
            statusBanner = "ERROR: Port bind failed (ports 27450-27459 busy)!";
            return false;
        }

        setNonBlocking(s);
        listenSock = s;
        role = CoopRole::Host;
        localSlotIdx = 0;
        roomCode = normalizeCode(customCode);
        if (roomCode.empty()) roomCode = generateRoomCode();
        localName = hostPlayerName.empty() ? "Host Commander" : hostPlayerName.substr(0, 22);
        hostSelectedStage = std::clamp(startStage, 0, TOTAL_CAMPAIGN_STAGES - 1);
        hostDifficulty = std::clamp(diffIdx, 0, 4);

        members[0].occupied = true;
        members[0].isHost = true;
        std::snprintf(members[0].name, sizeof(members[0].name), "%s", localName.c_str());
        members[0].deploys = 0;

        beaconTxTimer = 0.0f;
        broadcastDiscoveryBeacon();
        statusBanner = "HOSTING ROOM [" + roomCode + "] ON WI-FI (1/10 Players)";
        return true;
    }

    bool joinRoomByCode(const std::string& enteredCode, const std::string& guestName) {
        std::string normCode = normalizeCode(enteredCode);
        if (normCode.empty()) {
            statusBanner = "ENTER 6-CHAR ROOM CODE FIRST!";
            return false;
        }
        if (!ensureWsa()) {
            statusBanner = "ERROR: Network initialization failed!";
            return false;
        }
        if (requireWifiCheck && !isWifiConnected(true)) {
            statusBanner = "WI-FI CONNECTION REQUIRED FOR CO-OP! PLEASE CONNECT TO WI-FI.";
            return false;
        }

        // Poll UDP discovery beacons (up to 480ms if room not cached yet)
        pollDiscovery();
        const CoopDiscoveredRoom* matched = nullptr;
        for (const auto& r : discoveredRooms) {
            if (r.roomCode == normCode) { matched = &r; break; }
        }
        if (!matched) {
            DWORD waitStart = GetTickCount();
            while (GetTickCount() - waitStart < 480) {
                Sleep(25);
                pollDiscovery();
                for (const auto& r : discoveredRooms) {
                    if (r.roomCode == normCode) { matched = &r; break; }
                }
                if (matched) break;
            }
        }
        if (matched) {
            return joinRoom(matched->hostIp, matched->tcpPort, normCode, guestName);
        }
        // If another room is active on Wi-Fi, connect to let Host explicitly reject wrong room code
        if (!discoveredRooms.empty()) {
            return joinRoom(discoveredRooms.front().hostIp, discoveredRooms.front().tcpPort, normCode, guestName);
        }
        statusBanner = "NO WI-FI ROOM FOUND FOR CODE [" + normCode + "]! CHECK CODE OR WAIT FOR HOST.";
        return false;
    }

    bool joinRoom(const std::string& ip, uint16_t port, const std::string& enteredCode, const std::string& guestName) {
        closeRoom();
        std::string normCode = normalizeCode(enteredCode);
        if (normCode.empty()) {
            statusBanner = "ENTER ROOM CODE FIRST!";
            return false;
        }
        if (!ensureWsa()) {
            statusBanner = "ERROR: Winsock2 init failed!";
            return false;
        }
        SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (s == INVALID_SOCKET) {
            statusBanner = "ERROR: Socket create failed!";
            return false;
        }

        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port = htons(port);
        if (inet_pton(AF_INET, ip.c_str(), &addr.sin_addr) != 1) {
            closesocket(s);
            statusBanner = "INVALID IP ADDRESS!";
            return false;
        }

        // Brief blocking connect with short send/recv timeout so immediate rejection feels snappy
        DWORD timeoutMs = 1500;
        setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeoutMs, sizeof(timeoutMs));
        setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeoutMs, sizeof(timeoutMs));

        if (connect(s, (const sockaddr*)&addr, sizeof(addr)) != 0) {
            closesocket(s);
            statusBanner = "UNABLE TO REACH CO-OP ROOM ON WI-FI!";
            return false;
        }

        CoopJoinReq req{};
        std::snprintf(req.roomCode, sizeof(req.roomCode), "%s", normCode.c_str());
        std::string gNm = guestName.empty() ? "Co-op Ally" : guestName.substr(0, 22);
        std::snprintf(req.playerName, sizeof(req.playerName), "%s", gNm.c_str());
        sendPacket(s, CoopPktType::JoinReq, &req, sizeof(req));

        // Wait synchronously up to 1.5s for JoinAck
        std::vector<uint8_t> tmpRx;
        bool gotAck = false;
        CoopJoinAck ack{};
        DWORD startTick = GetTickCount();
        while (GetTickCount() - startTick < 1500) {
            char buf[512];
            int n = recv(s, buf, sizeof(buf), 0);
            if (n <= 0) break;
            tmpRx.insert(tmpRx.end(), (uint8_t*)buf, (uint8_t*)buf + n);
            while (tmpRx.size() >= sizeof(CoopPktHeader)) {
                CoopPktHeader hdr{};
                std::memcpy(&hdr, tmpRx.data(), sizeof(hdr));
                if (hdr.magic != 0x48565543) { tmpRx.clear(); break; }
                size_t totalSz = sizeof(hdr) + hdr.payloadBytes;
                if (tmpRx.size() < totalSz) break;
                if (hdr.type == (uint8_t)CoopPktType::JoinAck && hdr.payloadBytes >= sizeof(CoopJoinAck)) {
                    std::memcpy(&ack, tmpRx.data() + sizeof(hdr), sizeof(ack));
                    gotAck = true;
                } else if (hdr.type == (uint8_t)CoopPktType::RosterSync && hdr.payloadBytes >= sizeof(CoopRosterSync)) {
                    CoopRosterSync rs{};
                    std::memcpy(&rs, tmpRx.data() + sizeof(hdr), sizeof(rs));
                    applyRosterSync(rs);
                }
                tmpRx.erase(tmpRx.begin(), tmpRx.begin() + totalSz);
            }
            if (gotAck) break;
        }

        if (!gotAck || !ack.accepted) {
            closesocket(s);
            statusBanner = gotAck ? std::string(ack.message) : "JOIN TIMEOUT / NO RESPONSE FROM HOST!";
            return false;
        }

        setNonBlocking(s);
        clientSock = s;
        role = CoopRole::Guest;
        roomCode = normCode;
        activePort = port;
        localSlotIdx = std::clamp((int)ack.assignedSlot, 1, MAX_COOP_PLAYERS - 1);
        localName = gNm;
        guestRxBuf = std::move(tmpRx);
        statusBanner = "JOINED ROOM [" + roomCode + "] AS PLAYER " + std::to_string(localSlotIdx + 1) + "/10!";
        return true;
    }

    void broadcastRoster() {
        if (role != CoopRole::Host) return;
        CoopRosterSync rs{};
        std::snprintf(rs.roomCode, sizeof(rs.roomCode), "%s", roomCode.c_str());
        rs.port = activePort;
        rs.hostStageIdx = hostSelectedStage;
        rs.hostIsEndless = hostEndlessMode ? 1 : 0;
        rs.hostDifficulty = (uint8_t)std::clamp(hostDifficulty, 0, 4);
        rs.playerCount = (uint8_t)countPlayers();
        for (int i = 0; i < MAX_COOP_PLAYERS; i++) {
            rs.occupiedMask[i] = members[i].occupied ? 1 : 0;
            std::memcpy(rs.names[i], members[i].name, 24);
            rs.deploys[i] = members[i].deploys;
        }
        broadcastToGuests(CoopPktType::RosterSync, &rs, sizeof(rs));
    }

    void hostStartMatch(float curSpeed) {
        if (role != CoopRole::Host) return;
        CoopMatchStart ms{};
        ms.stageIdx = hostSelectedStage;
        ms.isEndless = hostEndlessMode ? 1 : 0;
        ms.difficulty = (uint8_t)std::clamp(hostDifficulty, 0, 4);
        ms.gameSpeed = curSpeed;
        broadcastToGuests(CoopPktType::MatchStart, &ms, sizeof(ms));
    }

    void sendDeployRequest(UnitType ut, float x, float z) {
        if (role != CoopRole::Guest || clientSock == INVALID_SOCKET) return;
        CoopDeployReq req{};
        req.unitTypeId = static_cast<uint16_t>(ut);
        req.x = x;
        req.z = z;
        req.senderSlot = static_cast<uint8_t>(localSlotIdx);
        sendPacket(clientSock, CoopPktType::DeployReq, &req, sizeof(req));
    }

    void hostBroadcastMatchState(const CoopStateSync& st, const std::vector<CoopNetUnit>& units) {
        if (role != CoopRole::Host) return;
        broadcastToGuests(CoopPktType::StateSync, &st, sizeof(st));
        if (!units.empty()) {
            size_t cap = std::min<size_t>(units.size(), 256);
            broadcastToGuests(CoopPktType::UnitBatch, units.data(), (uint16_t)(cap * sizeof(CoopNetUnit)));
        }
    }

    void sendCardAction(uint8_t actionType, int32_t arg) {
        if (role != CoopRole::Guest || clientSock == INVALID_SOCKET) return;
        CardRoomActionPkt pkt{};
        pkt.senderSlot = static_cast<uint8_t>(localSlotIdx);
        pkt.actionType = actionType;
        pkt.arg = arg;
        sendPacket(clientSock, CoopPktType::CardRoomAction, &pkt, sizeof(pkt));
    }

    void hostSendCardSnapshotToSlot(int targetSlot, const CardRoomSnapshotPkt& snap) {
        if (role != CoopRole::Host) return;
        if (targetSlot >= 1 && targetSlot < MAX_COOP_PLAYERS && members[targetSlot].occupied && peerSockets[targetSlot] != INVALID_SOCKET) {
            sendPacket(peerSockets[targetSlot], CoopPktType::CardRoomSnapshot, &snap, sizeof(snap));
        }
    }

    void pollNetwork(float dt) {
        isWifiConnected(false);
        if (role == CoopRole::Host) {
            pollHost(dt);
        } else if (role == CoopRole::Guest) {
            pollGuest(dt);
        } else {
            pollDiscovery();
        }
    }

private:
    static bool sendPacket(SOCKET s, CoopPktType type, const void* payload, uint16_t bytes) {
        if (s == INVALID_SOCKET) return false;
        CoopPktHeader hdr{};
        hdr.magic = 0x48565543;
        hdr.type = static_cast<uint8_t>(type);
        hdr.payloadBytes = bytes;
        std::vector<uint8_t> pkt(sizeof(hdr) + bytes);
        std::memcpy(pkt.data(), &hdr, sizeof(hdr));
        if (bytes > 0 && payload) std::memcpy(pkt.data() + sizeof(hdr), payload, bytes);
        int sent = send(s, (const char*)pkt.data(), (int)pkt.size(), 0);
        return sent == (int)pkt.size();
    }

    void broadcastToGuests(CoopPktType type, const void* payload, uint16_t bytes) {
        for (int i = 1; i < MAX_COOP_PLAYERS; i++) {
            if (members[i].occupied && peerSockets[i] != INVALID_SOCKET) {
                sendPacket(peerSockets[i], type, payload, bytes);
            }
        }
    }

    void applyRosterSync(const CoopRosterSync& rs) {
        roomCode = rs.roomCode;
        activePort = rs.port;
        hostSelectedStage = rs.hostStageIdx;
        hostEndlessMode = (rs.hostIsEndless != 0);
        hostDifficulty = rs.hostDifficulty;
        for (int i = 0; i < MAX_COOP_PLAYERS; i++) {
            members[i].occupied = (rs.occupiedMask[i] != 0);
            members[i].isHost = (i == 0);
            std::memcpy(members[i].name, rs.names[i], 24);
            members[i].name[23] = '\0';
            members[i].deploys = rs.deploys[i];
        }
    }

    void pollHost(float dt) {
        beaconTxTimer += dt;
        if (beaconTxTimer >= 0.40f) {
            beaconTxTimer = 0.0f;
            broadcastDiscoveryBeacon();
        }
        // 1. Accept incoming sockets non-blocking
        while (listenSock != INVALID_SOCKET) {
            SOCKET ns = accept(listenSock, NULL, NULL);
            if (ns == INVALID_SOCKET) break;
            setNonBlocking(ns);
            int emptySlot = -1;
            for (int i = 1; i < MAX_COOP_PLAYERS; i++) {
                if (!members[i].occupied && peerSockets[i] == INVALID_SOCKET) {
                    emptySlot = i;
                    break;
                }
            }
            if (emptySlot < 0) {
                CoopJoinAck ack{};
                ack.accepted = 0;
                std::snprintf(ack.message, sizeof(ack.message), "ROOM FULL (MAX 10/10 PLAYERS)!");
                sendPacket(ns, CoopPktType::JoinAck, &ack, sizeof(ack));
                closesocket(ns);
            } else {
                peerSockets[emptySlot] = ns;
                hostRxBufs[emptySlot].clear();
            }
        }

        // 2. Receive packets from connected / authenticating peers
        bool rosterDirty = false;
        for (int i = 1; i < MAX_COOP_PLAYERS; i++) {
            SOCKET s = peerSockets[i];
            if (s == INVALID_SOCKET) continue;
            char buf[2048];
            int n = recv(s, buf, sizeof(buf), 0);
            if (n > 0) {
                hostRxBufs[i].insert(hostRxBufs[i].end(), (uint8_t*)buf, (uint8_t*)buf + n);
            } else if (n == 0 || (n == SOCKET_ERROR && WSAGetLastError() != WSAEWOULDBLOCK)) {
                closesocket(s);
                peerSockets[i] = INVALID_SOCKET;
                hostRxBufs[i].clear();
                if (members[i].occupied) {
                    members[i] = CoopMemberSlot{};
                    rosterDirty = true;
                }
                continue;
            }

            auto& rx = hostRxBufs[i];
            while (rx.size() >= sizeof(CoopPktHeader)) {
                CoopPktHeader hdr{};
                std::memcpy(&hdr, rx.data(), sizeof(hdr));
                if (hdr.magic != 0x48565543) { rx.clear(); break; }
                size_t totalSz = sizeof(hdr) + hdr.payloadBytes;
                if (rx.size() < totalSz) break;

                const uint8_t* pay = rx.data() + sizeof(hdr);
                if (hdr.type == (uint8_t)CoopPktType::JoinReq && hdr.payloadBytes >= sizeof(CoopJoinReq)) {
                    CoopJoinReq jr{};
                    std::memcpy(&jr, pay, sizeof(jr));
                    jr.roomCode[7] = '\0';
                    jr.playerName[23] = '\0';
                    std::string entered = normalizeCode(jr.roomCode);
                    if (entered != roomCode) {
                        CoopJoinAck ack{};
                        ack.accepted = 0;
                        std::snprintf(ack.message, sizeof(ack.message), "INVALID ROOM CODE!");
                        sendPacket(s, CoopPktType::JoinAck, &ack, sizeof(ack));
                        closesocket(s);
                        peerSockets[i] = INVALID_SOCKET;
                        rx.clear();
                        break;
                    }
                    members[i].occupied = true;
                    members[i].isHost = false;
                    std::snprintf(members[i].name, sizeof(members[i].name), "%s", jr.playerName[0] ? jr.playerName : "Player");
                    members[i].deploys = 0;

                    CoopJoinAck ack{};
                    ack.accepted = 1;
                    ack.assignedSlot = static_cast<uint8_t>(i);
                    std::snprintf(ack.message, sizeof(ack.message), "WELCOME TO CO-OP ROOM!");
                    sendPacket(s, CoopPktType::JoinAck, &ack, sizeof(ack));
                    rosterDirty = true;
                } else if (hdr.type == (uint8_t)CoopPktType::DeployReq && hdr.payloadBytes >= sizeof(CoopDeployReq)) {
                    if (members[i].occupied) {
                        CoopDeployReq dr{};
                        std::memcpy(&dr, pay, sizeof(dr));
                        dr.senderSlot = static_cast<uint8_t>(i);
                        pendingGuestDeploys.push_back(dr);
                        members[i].deploys++;
                    }
                } else if (hdr.type == (uint8_t)CoopPktType::CardRoomAction && hdr.payloadBytes >= sizeof(CardRoomActionPkt)) {
                    if (members[i].occupied) {
                        CardRoomActionPkt ca{};
                        std::memcpy(&ca, pay, sizeof(ca));
                        ca.senderSlot = static_cast<uint8_t>(i);
                        pendingCardActions.push_back(ca);
                    }
                }
                rx.erase(rx.begin(), rx.begin() + totalSz);
            }
        }
        if (rosterDirty) {
            broadcastRoster();
            broadcastDiscoveryBeacon();
            statusBanner = "HOSTING ROOM [" + roomCode + "] ON WI-FI (" + std::to_string(countPlayers()) + "/10 Players)";
        }
    }

    void pollGuest(float dt) {
        (void)dt;
        if (clientSock == INVALID_SOCKET) return;
        char buf[4096];
        for (int tries = 0; tries < 4; tries++) {
            int n = recv(clientSock, buf, sizeof(buf), 0);
            if (n > 0) {
                guestRxBuf.insert(guestRxBuf.end(), (uint8_t*)buf, (uint8_t*)buf + n);
            } else if (n == 0 || (n == SOCKET_ERROR && WSAGetLastError() != WSAEWOULDBLOCK)) {
                closeRoom();
                statusBanner = "DISCONNECTED FROM HOST!";
                return;
            } else {
                break;
            }
        }

        while (guestRxBuf.size() >= sizeof(CoopPktHeader)) {
            CoopPktHeader hdr{};
            std::memcpy(&hdr, guestRxBuf.data(), sizeof(hdr));
            if (hdr.magic != 0x48565543) { guestRxBuf.clear(); break; }
            size_t totalSz = sizeof(hdr) + hdr.payloadBytes;
            if (guestRxBuf.size() < totalSz) break;

            const uint8_t* pay = guestRxBuf.data() + sizeof(hdr);
            if (hdr.type == (uint8_t)CoopPktType::RosterSync && hdr.payloadBytes >= sizeof(CoopRosterSync)) {
                CoopRosterSync rs{};
                std::memcpy(&rs, pay, sizeof(rs));
                applyRosterSync(rs);
                statusBanner = "ROOM [" + roomCode + "] (" + std::to_string(countPlayers()) + "/10 Players)";
            } else if (hdr.type == (uint8_t)CoopPktType::MatchStart && hdr.payloadBytes >= sizeof(CoopMatchStart)) {
                std::memcpy(&startedMatchInfo, pay, sizeof(startedMatchInfo));
                pendingMatchStart = true;
            } else if (hdr.type == (uint8_t)CoopPktType::StateSync && hdr.payloadBytes >= sizeof(CoopStateSync)) {
                std::memcpy(&latestStateSync, pay, sizeof(latestStateSync));
                hasNewStateSync = true;
            } else if (hdr.type == (uint8_t)CoopPktType::UnitBatch && (hdr.payloadBytes % sizeof(CoopNetUnit)) == 0) {
                size_t cnt = hdr.payloadBytes / sizeof(CoopNetUnit);
                latestUnits.resize(cnt);
                if (cnt > 0) std::memcpy(latestUnits.data(), pay, hdr.payloadBytes);
                hasNewUnitBatch = true;
            } else if (hdr.type == (uint8_t)CoopPktType::CardRoomSnapshot && hdr.payloadBytes >= sizeof(CardRoomSnapshotPkt)) {
                std::memcpy(&latestCardSnapshot, pay, sizeof(latestCardSnapshot));
                hasNewCardSnapshot = true;
            }
            guestRxBuf.erase(guestRxBuf.begin(), guestRxBuf.begin() + totalSz);
        }
    }
};

} // namespace MedievalTD
