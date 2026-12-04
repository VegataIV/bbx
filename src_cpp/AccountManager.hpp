#pragma once

#include "Common.hpp"
#include "UI.hpp"
#include "Renderer3D.hpp"
#include <ctime>
#include <cctype>
#include <cstring>

namespace MedievalTD {

struct AccountRecord {
    std::string username;
    std::string saveFile;
    std::string battleSaveFile;
    uint64_t salt = 0;
    uint64_t hashHi = 0;
    uint64_t hashLo = 0;
    int64_t createdAt = 0;
    int64_t lastLoginAt = 0;
};

class AccountManager {
public:
    static constexpr uint32_t ACCOUNTS_MAGIC = 0x48565541u; // "HVUA"
    static constexpr uint32_t ACCOUNTS_VER = 1u;

    std::vector<AccountRecord> accounts;
    std::string activeUsername;
    int activeIndex = -1;
    bool authenticated = false;

    // Interactive Auth Screen UI state
    bool registerMode = false;
    int focusField = 0; // 0 = Username, 1 = Password, 2 = Confirm Password
    bool showPassword = false;
    std::string inputUsername;
    std::string inputPassword;
    std::string inputConfirm;
    std::string statusMsg;
    bool statusIsError = false;
    int hoverMouseX = -1;
    int hoverMouseY = -1;

    struct AuthRect {
        float x, y, w, h;
        bool contains(int mx, int my) const {
            return mx >= x && mx <= x + w && my >= y && my <= y + h;
        }
    };

    struct AuthLayout {
        float cardX, cardY, cardW, cardH;
        AuthRect tabLogin;
        AuthRect tabRegister;
        AuthRect fieldUser;
        AuthRect fieldPass;
        AuthRect fieldConfirm;
        AuthRect btnShowPass;
        AuthRect btnSubmit;
        AuthRect btnExit;
        float savedListY;
    };

    bool isLoggedIn() const {
        return authenticated && activeIndex >= 0 && activeIndex < (int)accounts.size();
    }

    const AccountRecord* getActiveAccount() const {
        if (!isLoggedIn()) return nullptr;
        return &accounts[activeIndex];
    }

    static std::string toLowerAscii(const std::string& s) {
        std::string out = s;
        for (char& c : out) {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
        return out;
    }

    static std::string sanitizeForFilename(const std::string& s) {
        std::string out;
        out.reserve(s.size());
        for (unsigned char c : s) {
            if (std::isalnum(c)) out.push_back(static_cast<char>(std::tolower(c)));
            else if (c == '_' || c == '-') out.push_back(static_cast<char>(c));
            else out.push_back('_');
        }
        if (out.empty()) out = "player";
        return out;
    }

    static uint64_t splitMix64(uint64_t x) {
        x += 0x9E3779B97F4A7C15ULL;
        x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ULL;
        x = (x ^ (x >> 27)) * 0x94D049BB133111EBULL;
        return x ^ (x >> 31);
    }

    static void hashPassword(const std::string& pass, uint64_t salt, uint64_t& outHi, uint64_t& outLo) {
        uint64_t h1 = 0xCBF29CE484222325ULL ^ salt;
        uint64_t h2 = 0x9E3779B97F4A7C15ULL ^ (salt * 0x100000001B3ULL);
        for (size_t i = 0; i < pass.size(); i++) {
            uint64_t c = static_cast<unsigned char>(pass[i]);
            h1 ^= (c + i * 131u);
            h1 *= 0x100000001B3ULL;
            h2 = splitMix64(h2 ^ (c * 0x517CC1B727220A95ULL) ^ h1);
        }
        for (int round = 0; round < 4096; round++) {
            h1 = splitMix64(h1 ^ (h2 + static_cast<uint64_t>(round) * 0x9E3779B97F4A7C15ULL));
            h2 = splitMix64(h2 ^ (h1 >> 7) ^ salt);
        }
        outHi = h1;
        outLo = h2;
    }

    static uint64_t generateSalt() {
        LARGE_INTEGER qpc{};
        QueryPerformanceCounter(&qpc);
        uint64_t t = static_cast<uint64_t>(std::time(nullptr));
        uint64_t tc = static_cast<uint64_t>(GetTickCount64());
        uint64_t pid = static_cast<uint64_t>(GetCurrentProcessId());
        return splitMix64(t ^ (tc << 17) ^ static_cast<uint64_t>(qpc.QuadPart) ^ (pid << 41));
    }

    int findAccountByUsername(const std::string& username) const {
        std::string target = toLowerAscii(username);
        if (target.empty()) return -1;
        for (int i = 0; i < (int)accounts.size(); i++) {
            if (toLowerAscii(accounts[i].username) == target) return i;
        }
        return -1;
    }

    static void writeStr(std::vector<uint8_t>& out, const std::string& s) {
        uint16_t len = static_cast<uint16_t>(std::min<size_t>(s.size(), 1024));
        AppendPodBytes(out, &len);
        if (len > 0) AppendPodBytes(out, s.data(), len);
    }

    static bool readStr(FILE* f, std::string& out) {
        uint16_t len = 0;
        if (fread(&len, sizeof(uint16_t), 1, f) != 1 || len > 1024) return false;
        out.assign(len, '\0');
        if (len > 0 && fread(&out[0], 1, len, f) != len) return false;
        return true;
    }

    static bool fileExistsA(const std::string& fullPath) {
        FILE* f = fopen(fullPath.c_str(), "rb");
        if (!f) return false;
        fclose(f);
        return true;
    }

    static void copyFileIfMissing(const std::string& srcPath, const std::string& dstPath) {
        if (fileExistsA(dstPath)) return;
        FILE* fs = fopen(srcPath.c_str(), "rb");
        if (!fs) return;
        fseek(fs, 0, SEEK_END);
        long sz = ftell(fs);
        fseek(fs, 0, SEEK_SET);
        if (sz > 0 && sz < 32 * 1024 * 1024) {
            std::vector<uint8_t> bytes(static_cast<size_t>(sz));
            if (fread(bytes.data(), 1, bytes.size(), fs) == bytes.size()) {
                AtomicWriteFileBytes(dstPath.c_str(), bytes.data(), bytes.size());
            }
        }
        fclose(fs);
    }

    void saveAccounts() const {
        std::vector<uint8_t> buf;
        buf.reserve(512);
        uint32_t magic = ACCOUNTS_MAGIC;
        uint32_t ver = ACCOUNTS_VER;
        AppendPodBytes(buf, &magic);
        AppendPodBytes(buf, &ver);
        writeStr(buf, authenticated ? activeUsername : std::string());
        uint32_t cnt = static_cast<uint32_t>(accounts.size());
        AppendPodBytes(buf, &cnt);
        for (const auto& rec : accounts) {
            writeStr(buf, rec.username);
            writeStr(buf, rec.saveFile);
            writeStr(buf, rec.battleSaveFile);
            AppendPodBytes(buf, &rec.salt);
            AppendPodBytes(buf, &rec.hashHi);
            AppendPodBytes(buf, &rec.hashLo);
            AppendPodBytes(buf, &rec.createdAt);
            AppendPodBytes(buf, &rec.lastLoginAt);
        }
        std::string path = GetExeFilePath("medieval_accounts.dat");
        AtomicWriteFileBytes(path.c_str(), buf.data(), buf.size());
    }

    void loadAccounts() {
        accounts.clear();
        activeUsername.clear();
        activeIndex = -1;
        authenticated = false;
        statusMsg.clear();
        statusIsError = false;

        std::string path = GetExeFilePath("medieval_accounts.dat");
        FILE* f = fopen(path.c_str(), "rb");
        if (!f) {
            registerMode = true;
            focusField = 0;
            statusMsg = "NO ACCOUNT REGISTERED YET - CREATE YOUR ROYAL ACCOUNT TO PLAY.";
            statusIsError = false;
            return;
        }

        uint32_t magic = 0, ver = 0;
        if (fread(&magic, sizeof(uint32_t), 1, f) != 1 || magic != ACCOUNTS_MAGIC ||
            fread(&ver, sizeof(uint32_t), 1, f) != 1 || ver < 1) {
            fclose(f);
            registerMode = true;
            return;
        }

        std::string savedActive;
        uint32_t cnt = 0;
        if (!readStr(f, savedActive) || fread(&cnt, sizeof(uint32_t), 1, f) != 1 || cnt > 256) {
            fclose(f);
            registerMode = true;
            return;
        }

        for (uint32_t i = 0; i < cnt; i++) {
            AccountRecord rec{};
            if (!readStr(f, rec.username) || !readStr(f, rec.saveFile) || !readStr(f, rec.battleSaveFile)) break;
            if (fread(&rec.salt, sizeof(uint64_t), 1, f) != 1) break;
            if (fread(&rec.hashHi, sizeof(uint64_t), 1, f) != 1) break;
            if (fread(&rec.hashLo, sizeof(uint64_t), 1, f) != 1) break;
            if (fread(&rec.createdAt, sizeof(int64_t), 1, f) != 1) break;
            if (fread(&rec.lastLoginAt, sizeof(int64_t), 1, f) != 1) break;
            if (!rec.username.empty()) accounts.push_back(rec);
        }
        fclose(f);

        if (!savedActive.empty()) {
            int idx = findAccountByUsername(savedActive);
            if (idx >= 0) {
                activeIndex = idx;
                activeUsername = accounts[idx].username;
                authenticated = true;
                registerMode = false;
                return;
            }
        }

        if (accounts.empty()) {
            registerMode = true;
            focusField = 0;
            statusMsg = "NO ACCOUNT REGISTERED YET - CREATE YOUR ROYAL ACCOUNT TO PLAY.";
            statusIsError = false;
        } else {
            registerMode = false;
            inputUsername = accounts[0].username;
            inputPassword.clear();
            inputConfirm.clear();
            focusField = 1;
            statusMsg = "ENTER YOUR PASSWORD TO LOG IN OR REGISTER A NEW ACCOUNT.";
            statusIsError = false;
        }
    }

    bool registerAccount(const std::string& rawUser, const std::string& pass, const std::string& confirm) {
        std::string user = rawUser;
        while (!user.empty() && user.front() == ' ') user.erase(user.begin());
        while (!user.empty() && user.back() == ' ') user.pop_back();

        if (user.size() < 3 || user.size() > 20) {
            statusMsg = "USERNAME MUST BE 3 TO 20 CHARACTERS LONG.";
            statusIsError = true;
            focusField = 0;
            return false;
        }
        for (unsigned char c : user) {
            if (!std::isalnum(c) && c != '_' && c != '-' && c != '.') {
                statusMsg = "USERNAME ALLOWS LETTERS, NUMBERS, '_', '-', '.' ONLY.";
                statusIsError = true;
                focusField = 0;
                return false;
            }
        }
        if (findAccountByUsername(user) >= 0) {
            statusMsg = "ACCOUNT ALREADY EXISTS! SWITCH TO [LOG IN] TO SIGN IN.";
            statusIsError = true;
            focusField = 0;
            return false;
        }
        if (pass.size() < 4 || pass.size() > 32) {
            statusMsg = "PASSWORD MUST BE 4 TO 32 CHARACTERS LONG.";
            statusIsError = true;
            focusField = 1;
            return false;
        }
        if (pass != confirm) {
            statusMsg = "CONFIRM PASSWORD DOES NOT MATCH.";
            statusIsError = true;
            focusField = 2;
            return false;
        }

        std::string safeTag = sanitizeForFilename(user);

        AccountRecord rec{};
        rec.username = user;
        rec.saveFile = "medieval_save_acc_" + safeTag + ".dat";
        rec.battleSaveFile = "medieval_battle_acc_" + safeTag + ".dat";
        rec.salt = generateSalt();
        hashPassword(pass, rec.salt, rec.hashHi, rec.hashLo);
        rec.createdAt = static_cast<int64_t>(std::time(nullptr));
        rec.lastLoginAt = rec.createdAt;
        // Freshly registered accounts always start with a clean fresh save profile (zero inherited shop unlocks)

        accounts.push_back(rec);
        activeIndex = (int)accounts.size() - 1;
        activeUsername = rec.username;
        authenticated = true;
        saveAccounts();

        inputPassword.clear();
        inputConfirm.clear();
        statusMsg = "ACCOUNT REGISTERED & LOGGED IN!";
        statusIsError = false;
        return true;
    }

    bool loginAccount(const std::string& rawUser, const std::string& pass) {
        std::string user = rawUser;
        while (!user.empty() && user.front() == ' ') user.erase(user.begin());
        while (!user.empty() && user.back() == ' ') user.pop_back();

        if (accounts.empty()) {
            registerMode = true;
            focusField = 0;
            statusMsg = "NO REGISTERED ACCOUNT FOUND - PLEASE REGISTER FIRST.";
            statusIsError = true;
            return false;
        }
        int idx = findAccountByUsername(user);
        if (idx < 0) {
            statusMsg = "ACCOUNT NOT FOUND. CHECK USERNAME OR REGISTER A NEW ACCOUNT.";
            statusIsError = true;
            focusField = 0;
            return false;
        }
        uint64_t hHi = 0, hLo = 0;
        hashPassword(pass, accounts[idx].salt, hHi, hLo);
        if (hHi != accounts[idx].hashHi || hLo != accounts[idx].hashLo) {
            statusMsg = "INCORRECT PASSWORD FOR '" + accounts[idx].username + "'.";
            statusIsError = true;
            inputPassword.clear();
            focusField = 1;
            return false;
        }

        accounts[idx].lastLoginAt = static_cast<int64_t>(std::time(nullptr));
        activeIndex = idx;
        activeUsername = accounts[idx].username;
        authenticated = true;
        saveAccounts();

        inputPassword.clear();
        inputConfirm.clear();
        statusMsg.clear();
        statusIsError = false;
        return true;
    }

    void logout() {
        // Clears active login flag ONLY — accounts & per-account save files remain untouched on disk!
        authenticated = false;
        activeIndex = -1;
        if (!activeUsername.empty()) {
            inputUsername = activeUsername;
        } else if (!accounts.empty()) {
            inputUsername = accounts[0].username;
        }
        activeUsername.clear();
        inputPassword.clear();
        inputConfirm.clear();
        registerMode = accounts.empty();
        focusField = registerMode ? 0 : 1;
        statusMsg = "LOGGED OUT. YOUR ACCOUNT & SAVED PROGRESS REMAIN STORED SAFELY.";
        statusIsError = false;
        saveAccounts();
    }

    static AuthLayout computeLayout(int screenW, int screenH, float scale) {
        AuthLayout L{};
        L.cardW = std::min(560.0f * scale, (float)screenW - 40.0f);
        L.cardH = std::min(560.0f * scale, (float)screenH - 36.0f);
        L.cardX = ((float)screenW - L.cardW) * 0.5f;
        L.cardY = ((float)screenH - L.cardH) * 0.5f;

        float pad = 28.0f * scale;
        float innerW = L.cardW - pad * 2.0f;
        float tabW = (innerW - 10.0f * scale) * 0.5f;
        float tabY = L.cardY + 96.0f * scale;
        float tabH = 38.0f * scale;
        L.tabLogin    = { L.cardX + pad, tabY, tabW, tabH };
        L.tabRegister = { L.cardX + pad + tabW + 10.0f * scale, tabY, tabW, tabH };

        float fH = 38.0f * scale;
        float fY = tabY + tabH + 28.0f * scale;
        L.fieldUser    = { L.cardX + pad, fY, innerW, fH };
        L.fieldPass    = { L.cardX + pad, fY + 62.0f * scale, innerW - 92.0f * scale, fH };
        L.btnShowPass  = { L.fieldPass.x + L.fieldPass.w + 8.0f * scale, L.fieldPass.y, 84.0f * scale, fH };
        L.fieldConfirm = { L.cardX + pad, fY + 124.0f * scale, innerW, fH };

        float submitY = L.cardY + L.cardH - 122.0f * scale;
        float submitW = innerW - 134.0f * scale;
        L.btnSubmit = { L.cardX + pad, submitY, submitW, 44.0f * scale };
        L.btnExit   = { L.cardX + pad + submitW + 10.0f * scale, submitY, 124.0f * scale, 44.0f * scale };
        L.savedListY = L.cardY + L.cardH - 64.0f * scale;
        return L;
    }

    void handleMouseMove(int mx, int my) {
        hoverMouseX = mx;
        hoverMouseY = my;
    }

    void handleChar(wchar_t ch) {
        if (ch < 33 || ch > 126) return;
        char c = static_cast<char>(ch);
        if (focusField == 0) {
            if (inputUsername.size() < 20 && (std::isalnum((unsigned char)c) || c == '_' || c == '-' || c == '.')) {
                inputUsername.push_back(c);
            }
        } else if (focusField == 1) {
            if (inputPassword.size() < 32) {
                inputPassword.push_back(c);
            }
        } else if (focusField == 2 && registerMode) {
            if (inputConfirm.size() < 32) {
                inputConfirm.push_back(c);
            }
        }
    }

    // Returns true if user authenticated on this key press
    bool handleKeyDown(WPARAM vk, bool& outRequestExit) {
        outRequestExit = false;
        if (vk == VK_BACK) {
            if (focusField == 0 && !inputUsername.empty()) inputUsername.pop_back();
            else if (focusField == 1 && !inputPassword.empty()) inputPassword.pop_back();
            else if (focusField == 2 && registerMode && !inputConfirm.empty()) inputConfirm.pop_back();
            return false;
        }
        if (vk == VK_TAB) {
            int maxFields = registerMode ? 3 : 2;
            focusField = (focusField + 1) % maxFields;
            return false;
        }
        if (vk == VK_RETURN) {
            if (registerMode) return registerAccount(inputUsername, inputPassword, inputConfirm);
            return loginAccount(inputUsername, inputPassword);
        }
        return false;
    }

    // Returns true if user authenticated via click
    bool handleClick(int mx, int my, int screenW, int screenH, bool& outRequestExit) {
        outRequestExit = false;
        float scale = std::clamp(std::min(screenW / 1280.0f, screenH / 720.0f), 0.75f, 1.35f);
        AuthLayout L = computeLayout(screenW, screenH, scale);

        if (L.tabLogin.contains(mx, my)) {
            if (accounts.empty()) {
                statusMsg = "NO ACCOUNT SAVED YET - REGISTER A NEW ACCOUNT FIRST.";
                statusIsError = true;
                registerMode = true;
                focusField = 0;
            } else {
                registerMode = false;
                focusField = inputUsername.empty() ? 0 : 1;
                statusMsg.clear();
                statusIsError = false;
            }
            return false;
        }
        if (L.tabRegister.contains(mx, my)) {
            registerMode = true;
            focusField = 0;
            statusMsg.clear();
            statusIsError = false;
            return false;
        }
        if (L.fieldUser.contains(mx, my)) {
            focusField = 0;
            return false;
        }
        if (L.fieldPass.contains(mx, my)) {
            focusField = 1;
            return false;
        }
        if (registerMode && L.fieldConfirm.contains(mx, my)) {
            focusField = 2;
            return false;
        }
        if (L.btnShowPass.contains(mx, my)) {
            showPassword = !showPassword;
            return false;
        }
        if (L.btnExit.contains(mx, my)) {
            outRequestExit = true;
            return false;
        }
        if (L.btnSubmit.contains(mx, my)) {
            if (registerMode) return registerAccount(inputUsername, inputPassword, inputConfirm);
            return loginAccount(inputUsername, inputPassword);
        }

        // Quick-pick saved account chip (fills username only; password remains mandatory)
        if (!accounts.empty()) {
            float pad = 28.0f * scale;
            float cx = L.cardX + pad;
            float maxRight = L.cardX + L.cardW - pad;
            float chipY = L.savedListY + 18.0f * scale;
            float chipH = 24.0f * scale;
            int shown = std::min((int)accounts.size(), 5);
            for (int i = 0; i < shown; i++) {
                std::string lbl = accounts[i].username;
                float chipW = std::max(72.0f * scale, UIRenderer::getStringWidth(lbl, 8.8f * scale) + 18.0f * scale);
                if (cx + chipW > maxRight) break;
                if (mx >= cx && mx <= cx + chipW && my >= chipY && my <= chipY + chipH) {
                    registerMode = false;
                    inputUsername = accounts[i].username;
                    inputPassword.clear();
                    focusField = 1;
                    statusMsg = "SELECTED '" + accounts[i].username + "' - ENTER PASSWORD TO LOG IN.";
                    statusIsError = false;
                    return false;
                }
                cx += chipW + 8.0f * scale;
            }
        }
        return false;
    }

    void render(int screenW, int screenH, float animTime) {
        Renderer3D::setup2DProjection(screenW, screenH);
        float scale = std::clamp(std::min(screenW / 1280.0f, screenH / 720.0f), 0.75f, 1.35f);
        AuthLayout L = computeLayout(screenW, screenH, scale);

        // Dark backdrop vignette keeping 3D castle subtly visible behind card
        UIRenderer::drawRect(0, 0, (float)screenW, (float)screenH, Color4(0.02f, 0.03f, 0.06f, 0.72f));

        // Obsidian Royal Panel
        UIRenderer::drawRect(L.cardX + 6.0f, L.cardY + 6.0f, L.cardW, L.cardH, Color4(0.0f, 0.0f, 0.0f, 0.55f));
        UIRenderer::drawRect(L.cardX, L.cardY, L.cardW, L.cardH, Color4(0.05f, 0.07f, 0.13f, 0.97f), true, Color4(0.96f, 0.77f, 0.24f, 0.92f));
        UIRenderer::drawRect(L.cardX + 4.0f, L.cardY + 4.0f, L.cardW - 8.0f, L.cardH - 8.0f, Color4(0, 0, 0, 0), true, Color4(0.45f, 0.36f, 0.16f, 0.55f));

        float cx = L.cardX + L.cardW * 0.5f;
        UIRenderer::drawAppLogo(L.cardX + 26.0f * scale, L.cardY + 18.0f * scale, 48.0f * scale);
        UIRenderer::drawString("ROYAL CITADEL ACCOUNT GATE", L.cardX + 86.0f * scale, L.cardY + 20.0f * scale, 16.5f * scale, Color4(0.98f, 0.84f, 0.30f));
        UIRenderer::drawString("HUMAN VS UNDEAD  //  PERSISTENT ACCOUNT & PROGRESS VAULT", L.cardX + 86.0f * scale, L.cardY + 46.0f * scale, 9.2f * scale, Color4(0.62f, 0.80f, 0.98f));
        UIRenderer::drawRect(L.cardX + 24.0f * scale, L.cardY + 78.0f * scale, L.cardW - 48.0f * scale, 1.5f, Color4(0.96f, 0.77f, 0.24f, 0.45f));

        // Tabs: LOG IN / CREATE ACCOUNT
        auto drawTab = [&](const AuthRect& rc, const std::string& label, bool active) {
            bool hov = rc.contains(hoverMouseX, hoverMouseY);
            Color4 bg = active ? Color4(0.24f, 0.18f, 0.06f, 0.98f)
                               : (hov ? Color4(0.12f, 0.17f, 0.28f, 0.95f) : Color4(0.08f, 0.11f, 0.18f, 0.92f));
            Color4 bd = active ? Color4(0.98f, 0.82f, 0.28f) : Color4(0.32f, 0.42f, 0.58f, 0.75f);
            UIRenderer::drawRect(rc.x, rc.y, rc.w, rc.h, bg, true, bd);
            UIRenderer::drawStringCentered(label, rc.x + rc.w * 0.5f, rc.y + 11.5f * scale, 11.0f * scale,
                                           active ? Color4(1.0f, 0.92f, 0.45f) : Color4(0.76f, 0.82f, 0.92f));
        };
        drawTab(L.tabLogin,    "LOG IN (EXISTING)", !registerMode);
        drawTab(L.tabRegister, "REGISTER NEW ACCOUNT", registerMode);

        // Input fields helper
        bool blink = (std::fmod(animTime, 1.0f) < 0.55f);
        auto drawInput = [&](const AuthRect& rc, const std::string& caption, const std::string& val, bool isPassword, bool focused) {
            UIRenderer::drawString(caption, rc.x, rc.y - 17.0f * scale, 9.2f * scale,
                                   focused ? Color4(0.98f, 0.86f, 0.36f) : Color4(0.70f, 0.78f, 0.90f));
            UIRenderer::drawRect(rc.x, rc.y, rc.w, rc.h,
                                 focused ? Color4(0.08f, 0.13f, 0.22f, 0.98f) : Color4(0.04f, 0.07f, 0.13f, 0.96f),
                                 true, focused ? Color4(0.45f, 0.92f, 1.0f) : Color4(0.35f, 0.44f, 0.58f, 0.85f));
            std::string shown = (isPassword && !showPassword) ? std::string(val.size(), '*') : val;
            if (focused && blink) shown.push_back('|');
            if (shown.empty() && !focused) {
                UIRenderer::drawString(isPassword ? "(enter password...)" : "(3-20 chars: A-Z, 0-9, _ - .)",
                                       rc.x + 12.0f * scale, rc.y + 11.0f * scale, 10.0f * scale, Color4(0.42f, 0.48f, 0.58f));
            } else {
                UIRenderer::drawString(shown, rc.x + 12.0f * scale, rc.y + 10.5f * scale, 11.2f * scale, Color4(0.96f, 0.98f, 1.0f));
            }
        };

        drawInput(L.fieldUser, "USERNAME (SAVED PERMANENTLY):", inputUsername, false, focusField == 0);
        drawInput(L.fieldPass, "PASSWORD (MIN 4 CHARS):", inputPassword, true, focusField == 1);

        // Show/Hide Password Pill
        bool hovShow = L.btnShowPass.contains(hoverMouseX, hoverMouseY);
        UIRenderer::drawRect(L.btnShowPass.x, L.btnShowPass.y, L.btnShowPass.w, L.btnShowPass.h,
                             hovShow ? Color4(0.16f, 0.24f, 0.36f) : Color4(0.09f, 0.14f, 0.22f),
                             true, Color4(0.50f, 0.72f, 0.95f));
        UIRenderer::drawStringCentered(showPassword ? "HIDE PASS" : "SHOW PASS",
                                       L.btnShowPass.x + L.btnShowPass.w * 0.5f, L.btnShowPass.y + 12.0f * scale,
                                       8.6f * scale, Color4(0.84f, 0.94f, 1.0f));

        if (registerMode) {
            drawInput(L.fieldConfirm, "CONFIRM PASSWORD:", inputConfirm, true, focusField == 2);
        } else {
            UIRenderer::drawRect(L.fieldConfirm.x, L.fieldConfirm.y, L.fieldConfirm.w, L.fieldConfirm.h,
                                 Color4(0.05f, 0.09f, 0.14f, 0.78f), true, Color4(0.24f, 0.42f, 0.36f, 0.65f));
            UIRenderer::drawString("PERSISTENT LOGIN: LOGGING IN KEEPS YOU SIGNED IN UNTIL YOU LOG OUT.",
                                   L.fieldConfirm.x + 12.0f * scale, L.fieldConfirm.y + 12.0f * scale,
                                   8.6f * scale, Color4(0.56f, 0.92f, 0.68f));
        }

        // Status Feedback Strip
        float stY = L.fieldConfirm.y + L.fieldConfirm.h + 14.0f * scale;
        if (!statusMsg.empty()) {
            Color4 stBg = statusIsError ? Color4(0.26f, 0.07f, 0.09f, 0.92f) : Color4(0.07f, 0.20f, 0.14f, 0.92f);
            Color4 stBd = statusIsError ? Color4(0.98f, 0.38f, 0.38f) : Color4(0.38f, 0.95f, 0.58f);
            UIRenderer::drawRect(L.fieldUser.x, stY, L.fieldUser.w, 30.0f * scale, stBg, true, stBd);
            UIRenderer::drawStringCentered(statusMsg, cx, stY + 8.5f * scale, 8.8f * scale,
                                           statusIsError ? Color4(1.0f, 0.82f, 0.82f) : Color4(0.82f, 1.0f, 0.88f));
        }

        // Primary Submit & Exit Buttons
        bool hovSub = L.btnSubmit.contains(hoverMouseX, hoverMouseY);
        Color4 subBg = registerMode
            ? (hovSub ? Color4(0.20f, 0.62f, 0.34f) : Color4(0.14f, 0.48f, 0.26f))
            : (hovSub ? Color4(0.98f, 0.82f, 0.28f) : Color4(0.84f, 0.66f, 0.18f));
        Color4 subTx = registerMode ? Color4(1.0f, 0.98f, 0.88f) : Color4(0.08f, 0.06f, 0.02f);
        UIRenderer::drawRect(L.btnSubmit.x, L.btnSubmit.y, L.btnSubmit.w, L.btnSubmit.h, subBg, true, Color4(1.0f, 0.92f, 0.55f));
        UIRenderer::drawStringCentered(registerMode ? "CREATE ACCOUNT & ENTER GAME [ENTER]" : "LOG IN & PLAY [ENTER]",
                                       L.btnSubmit.x + L.btnSubmit.w * 0.5f, L.btnSubmit.y + 14.0f * scale,
                                       11.2f * scale, subTx);

        bool hovEx = L.btnExit.contains(hoverMouseX, hoverMouseY);
        UIRenderer::drawRect(L.btnExit.x, L.btnExit.y, L.btnExit.w, L.btnExit.h,
                             hovEx ? Color4(0.36f, 0.12f, 0.14f) : Color4(0.20f, 0.08f, 0.10f),
                             true, Color4(0.92f, 0.38f, 0.38f));
        UIRenderer::drawStringCentered("EXIT GAME", L.btnExit.x + L.btnExit.w * 0.5f, L.btnExit.y + 14.0f * scale,
                                       10.2f * scale, Color4(1.0f, 0.84f, 0.84f));

        // Saved Accounts Quick-Pick Strip (accounts are preserved on disk forever)
        if (!accounts.empty()) {
            UIRenderer::drawString("SAVED ACCOUNTS ON THIS PC (CLICK TO SELECT):",
                                   L.fieldUser.x, L.savedListY, 8.4f * scale, Color4(0.70f, 0.78f, 0.90f));
            float chipX = L.fieldUser.x;
            float maxRight = L.cardX + L.cardW - 28.0f * scale;
            float chipY = L.savedListY + 18.0f * scale;
            float chipH = 24.0f * scale;
            int shown = std::min((int)accounts.size(), 5);
            for (int i = 0; i < shown; i++) {
                std::string lbl = accounts[i].username;
                float chipW = std::max(72.0f * scale, UIRenderer::getStringWidth(lbl, 8.8f * scale) + 18.0f * scale);
                if (chipX + chipW > maxRight) break;
                bool sel = (toLowerAscii(inputUsername) == toLowerAscii(lbl));
                UIRenderer::drawRect(chipX, chipY, chipW, chipH,
                                     sel ? Color4(0.24f, 0.32f, 0.48f) : Color4(0.10f, 0.14f, 0.22f),
                                     true, sel ? Color4(0.96f, 0.77f, 0.24f) : Color4(0.38f, 0.48f, 0.64f));
                UIRenderer::drawStringCentered(lbl, chipX + chipW * 0.5f, chipY + 5.5f * scale, 8.8f * scale,
                                               sel ? Color4(1.0f, 0.92f, 0.42f) : Color4(0.86f, 0.92f, 0.98f));
                chipX += chipW + 8.0f * scale;
            }
        } else {
            UIRenderer::drawStringCentered("TAB: NEXT FIELD  |  ENTER: SUBMIT  |  ACCOUNTS STAY SAVED AFTER LOGOUT",
                                           cx, L.savedListY + 14.0f * scale, 8.4f * scale, Color4(0.58f, 0.68f, 0.82f));
        }
    }
};

} // namespace MedievalTD
