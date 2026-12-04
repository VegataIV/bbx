#pragma once

#include <windows.h>
#include <mmsystem.h>
#include <vector>
#include <array>
#include <cmath>
#include <cstdint>
#include <string>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <thread>
#include <atomic>
#include <chrono>

namespace MedievalTD {

class SoundSynthesizer {
private:
    static constexpr int SFX_SAMPLE_RATE = 44100;
    static constexpr int BGM_SAMPLE_RATE = 22050;
    static constexpr int MIX_BUFFERS = 4;
    static constexpr int MIX_FRAMES = 512; // ~11.6 ms per buffer at 44.1 kHz
    static constexpr size_t MAX_ACTIVE_VOICES = 6;

    enum class SfxId : size_t {
        WarHorn = 0,
        SwordSlash,
        Explosion,
        Gold,
        Magic,
        Pickaxe,
        Chip,
        Card,
        Dice,
        Fanfare,
        ReadyBeat0,
        ReadyBeat1,
        ReadyBeat2,
        Hover,
        UiClick,
        VoiceFall,
        VoiceCarrot,
        VoiceGiggle,
        VoiceJuggle,
        VoiceBalance,
        VoicePortal,
        VoiceSkill1,
        VoiceSkill2,
        VoiceSkill3,
        VoiceXuanYuIntro,
        VoiceVladIntro,
        VoiceVladPhase2,
        Count
    };

    struct SfxVoice {
        SfxId id = SfxId::SwordSlash;
        int priority = 1;
        const std::vector<int16_t>* pcm = nullptr;
        size_t pos = 0;
        float gain = 1.0f;
        bool fadingOut = false;
        int fadeRemaining = 0;
        int fadeTotal = 160;
    };

    std::array<std::vector<int16_t>, (size_t)SfxId::Count> sfxBanks;
    std::array<long long, (size_t)SfxId::Count> lastTriggerMs{};
    std::vector<SfxVoice> activeVoices;

    std::mutex sfxMutex;
    std::atomic<bool> isMuted{ false };
    std::atomic<bool> mixerRunning{ false };
    std::atomic<bool> mixerReady{ false };
    std::atomic<float> masterVolume{ 0.85f };
    std::atomic<float> bgmVolume{ 0.78f };
    std::atomic<float> sfxVolume{ 0.85f };

    HWAVEOUT hWaveOut = NULL;
    HANDLE hWaveEvent = NULL;
    std::array<WAVEHDR, MIX_BUFFERS> waveHeaders{};
    std::array<std::vector<int16_t>, MIX_BUFFERS> waveBuffers;
    std::thread mixerThread;
    std::thread initThread;
    std::atomic<int> initProgressStage{ 0 };

    struct BgmTrack {
        uint32_t sampleRate = BGM_SAMPLE_RATE;
        uint32_t totalSamples = 0;
        uint16_t blockAlign = 512;
        uint16_t samplesPerBlock = 1017;
        bool isAdpcm = false;
        std::vector<uint8_t> adpcmData;
        std::vector<int16_t> pcmData;

        bool loaded() const { return totalSamples > 0 && (isAdpcm ? !adpcmData.empty() : !pcmData.empty()); }
    };

    BgmTrack menuBgm;
    BgmTrack battleBgm;
    int currentBgmMode = 0; // 0 = None, 1 = Menu, 2 = Battle
    bool bgmPaused = false;
    double bgmSampleCursor = 0.0;
    float bgmFadeEnv = 0.0f;
    uint32_t cachedBlockTrackId = 0; // 1 = menu, 2 = battle
    uint32_t cachedBlockIdx = 0xFFFFFFFFu;
    std::vector<int16_t> cachedBlockPcm;

    static constexpr int16_t IMA_STEP[89] = {
        7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,88,97,
        107,118,130,143,157,173,190,209,230,253,279,307,337,371,408,449,494,544,598,658,724,
        796,876,963,1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,
        4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,
        16818,18500,20350,22385,24623,27086,29794,32767
    };
    static constexpr int8_t IMA_IDX[16] = {
        -1,-1,-1,-1, 2,4,6,8, -1,-1,-1,-1, 2,4,6,8
    };

    static inline int16_t decodeImaNibble(uint8_t nib, int32_t& pred, int32_t& idx) {
        int step = IMA_STEP[idx];
        int diff = step >> 3;
        if (nib & 1) diff += step >> 2;
        if (nib & 2) diff += step >> 1;
        if (nib & 4) diff += step;
        if (nib & 8) diff = -diff;
        pred = std::clamp(pred + diff, -32768, 32767);
        idx = std::clamp(idx + (int)IMA_IDX[nib & 0x0F], 0, 88);
        return (int16_t)pred;
    }

    static inline uint8_t encodeImaNibble(int16_t sample, int32_t& pred, int32_t& idx) {
        int step = IMA_STEP[idx];
        int diff = (int)sample - pred;
        uint8_t nib = 0;
        if (diff < 0) {
            nib = 8;
            diff = -diff;
        }
        int delta = step >> 3;
        if (diff >= step)       { nib |= 4; diff -= step;       delta += step; }
        if (diff >= (step >> 1)){ nib |= 2; diff -= (step >> 1);delta += (step >> 1); }
        if (diff >= (step >> 2)){ nib |= 1;                     delta += (step >> 2); }
        pred = std::clamp(pred + ((nib & 8) ? -delta : delta), -32768, 32767);
        idx = std::clamp(idx + (int)IMA_IDX[nib & 0x0F], 0, 88);
        return nib;
    }

    static inline long long nowSteadyMs() {
        return std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count();
    }

    static inline float smoothWindow(float t, float dur, float attackSec, float releaseSec) {
        float w = 1.0f;
        if (attackSec > 0.0f && t < attackSec) {
            float u = std::clamp(t / attackSec, 0.0f, 1.0f);
            w *= u * u * (3.0f - 2.0f * u);
        }
        float rem = dur - t;
        if (releaseSec > 0.0f && rem < releaseSec) {
            float u = std::clamp(rem / releaseSec, 0.0f, 1.0f);
            w *= u * u * (3.0f - 2.0f * u);
        }
        return w;
    }

    // 4096-point L1-cached sine & harmonic tables (lazy heap-allocated so 0 KB static .data on disk)
    static void ensureWaveTables(const float*& outSin, const float*& outBow) {
        static std::vector<float> s_sinTab;
        static std::vector<float> s_bowTab;
        if (s_sinTab.empty()) {
            s_sinTab.resize(4096);
            s_bowTab.resize(4096);
            for (int i = 0; i < 4096; ++i) {
                float a = (float)i * (6.28318530718f / 4096.0f);
                float s1 = std::sin(a);
                s_sinTab[i] = s1;
                s_bowTab[i] = s1 + 0.45f * std::sin(2.0f * a) + 0.22f * std::sin(3.0f * a) + 0.10f * std::sin(4.0f * a);
            }
        }
        outSin = s_sinTab.data();
        outBow = s_bowTab.data();
    }

    static inline float fastSin(float rad) {
        const float* sTab = nullptr;
        const float* bTab = nullptr;
        ensureWaveTables(sTab, bTab);
        return sTab[(int)(rad * 651.8986469f) & 4095];
    }

    static inline float fastBowWave(float rad) {
        const float* sTab = nullptr;
        const float* bTab = nullptr;
        ensureWaveTables(sTab, bTab);
        return bTab[(int)(rad * 651.8986469f) & 4095];
    }

    static void storeNormalizedI16(const std::vector<float>& src, std::vector<int16_t>& dst, float targetPeak = 0.88f) {
        if (src.empty()) {
            dst.clear();
            return;
        }
        double sum = 0.0;
        for (float s : src) sum += s;
        float dc = (float)(sum / (double)src.size());
        float peak = 0.0001f;
        for (float s : src) {
            peak = std::max(peak, std::abs(s - dc));
        }
        float scale = (targetPeak / peak) * 32767.0f;
        dst.resize(src.size());
        for (size_t i = 0; i < src.size(); ++i) {
            int q = (int)std::round((src[i] - dc) * scale);
            dst[i] = (int16_t)std::clamp(q, -32767, 32767);
        }
        dst.shrink_to_fit();
    }

    static inline void pushU16(std::vector<uint8_t>& dst, uint16_t v) {
        dst.push_back((uint8_t)(v & 0xFF));
        dst.push_back((uint8_t)((v >> 8) & 0xFF));
    }
    static inline void pushU32(std::vector<uint8_t>& dst, uint32_t v) {
        dst.push_back((uint8_t)(v & 0xFF));
        dst.push_back((uint8_t)((v >> 8) & 0xFF));
        dst.push_back((uint8_t)((v >> 16) & 0xFF));
        dst.push_back((uint8_t)((v >> 24) & 0xFF));
    }
    static inline uint16_t readU16(const uint8_t* p) {
        return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
    }
    static inline uint32_t readU32(const uint8_t* p) {
        return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
    }

    // Encodes normalized mono 16-bit PCM into compact 4-bit IMA ADPCM WAV (~4x smaller than PCM16)
    static bool saveAdpcmWav(const std::string& path, const std::vector<int16_t>& pcm, uint32_t sampleRate = BGM_SAMPLE_RATE) {
        if (pcm.empty()) return false;
        constexpr uint16_t BLOCK_ALIGN = 512;
        constexpr uint16_t SAMPLES_PER_BLOCK = (BLOCK_ALIGN - 4) * 2 + 1; // 1017
        uint32_t totalSamples = (uint32_t)pcm.size();
        uint32_t numBlocks = (totalSamples + SAMPLES_PER_BLOCK - 1) / SAMPLES_PER_BLOCK;
        uint32_t dataSize = numBlocks * BLOCK_ALIGN;
        uint32_t avgBytesPerSec = (sampleRate * BLOCK_ALIGN + SAMPLES_PER_BLOCK / 2) / SAMPLES_PER_BLOCK;

        std::vector<uint8_t> wav;
        wav.reserve(64 + dataSize);
        wav.push_back('R'); wav.push_back('I'); wav.push_back('F'); wav.push_back('F');
        pushU32(wav, 4 + 28 + 12 + 8 + dataSize);
        wav.push_back('W'); wav.push_back('A'); wav.push_back('V'); wav.push_back('E');

        wav.push_back('f'); wav.push_back('m'); wav.push_back('t'); wav.push_back(' ');
        pushU32(wav, 20);
        pushU16(wav, 0x0011); // WAVE_FORMAT_IMA_ADPCM
        pushU16(wav, 1);      // Mono
        pushU32(wav, sampleRate);
        pushU32(wav, avgBytesPerSec);
        pushU16(wav, BLOCK_ALIGN);
        pushU16(wav, 4);      // Bits per sample
        pushU16(wav, 2);      // cbSize
        pushU16(wav, SAMPLES_PER_BLOCK);

        wav.push_back('f'); wav.push_back('a'); wav.push_back('c'); wav.push_back('t');
        pushU32(wav, 4);
        pushU32(wav, totalSamples);

        wav.push_back('d'); wav.push_back('a'); wav.push_back('t'); wav.push_back('a');
        pushU32(wav, dataSize);

        int32_t stepIdx = 0;
        for (uint32_t b = 0; b < numBlocks; ++b) {
            uint32_t base = b * SAMPLES_PER_BLOCK;
            int16_t s0 = pcm[std::min(base, totalSamples - 1)];
            int32_t pred = (int32_t)s0;
            pushU16(wav, (uint16_t)s0);
            wav.push_back((uint8_t)std::clamp(stepIdx, 0, 88));
            wav.push_back(0);

            for (uint16_t j = 1; j < SAMPLES_PER_BLOCK; j += 2) {
                uint32_t idx1 = base + j;
                uint32_t idx2 = idx1 + 1;
                int16_t v1 = (idx1 < totalSamples) ? pcm[idx1] : pcm[idx1 % totalSamples];
                int16_t v2 = (idx2 < totalSamples) ? pcm[idx2] : pcm[idx2 % totalSamples];
                uint8_t lo = encodeImaNibble(v1, pred, stepIdx);
                uint8_t hi = encodeImaNibble(v2, pred, stepIdx);
                wav.push_back((uint8_t)((lo & 0x0F) | ((hi & 0x0F) << 4)));
            }
        }

        FILE* f = fopen(path.c_str(), "wb");
        if (!f) return false;
        size_t written = fwrite(wav.data(), 1, wav.size(), f);
        fclose(f);
        return written == wav.size();
    }

    static bool loadWavTrack(const std::string& path, BgmTrack& out) {
        out = BgmTrack{};
        FILE* f = fopen(path.c_str(), "rb");
        if (!f) return false;
        fseek(f, 0, SEEK_END);
        long fSize = ftell(f);
        fseek(f, 0, SEEK_SET);
        if (fSize < 44 || fSize > 64 * 1024 * 1024L) {
            fclose(f);
            return false;
        }
        std::vector<uint8_t> raw((size_t)fSize);
        if (fread(raw.data(), 1, raw.size(), f) != raw.size()) {
            fclose(f);
            return false;
        }
        fclose(f);

        if (raw[0] != 'R' || raw[1] != 'I' || raw[2] != 'F' || raw[3] != 'F' ||
            raw[8] != 'W' || raw[9] != 'A' || raw[10] != 'V' || raw[11] != 'E') {
            return false;
        }

        uint16_t fmtTag = 0, channels = 0, bits = 0, blockAlign = 0, spb = 0;
        uint32_t sampleRate = BGM_SAMPLE_RATE, factSamples = 0;
        size_t dataOffset = 0, dataSize = 0;
        size_t pos = 12;
        while (pos + 8 <= raw.size()) {
            const uint8_t* ch = &raw[pos];
            uint32_t chSize = readU32(ch + 4);
            size_t body = pos + 8;
            if (body + chSize > raw.size()) chSize = (uint32_t)(raw.size() - body);
            if (ch[0] == 'f' && ch[1] == 'm' && ch[2] == 't' && ch[3] == ' ' && chSize >= 16) {
                fmtTag = readU16(&raw[body]);
                channels = readU16(&raw[body + 2]);
                sampleRate = readU32(&raw[body + 4]);
                blockAlign = readU16(&raw[body + 12]);
                bits = readU16(&raw[body + 14]);
                if (chSize >= 20) spb = readU16(&raw[body + 18]);
            } else if (ch[0] == 'f' && ch[1] == 'a' && ch[2] == 'c' && ch[3] == 't' && chSize >= 4) {
                factSamples = readU32(&raw[body]);
            } else if (ch[0] == 'd' && ch[1] == 'a' && ch[2] == 't' && ch[3] == 'a') {
                dataOffset = body;
                dataSize = chSize;
            }
            pos = body + chSize + (chSize & 1u);
        }

        if (channels != 1 || dataSize == 0 || sampleRate == 0) return false;
        out.sampleRate = sampleRate;
        if (fmtTag == 0x0011 && bits == 4 && blockAlign >= 8) {
            out.isAdpcm = true;
            out.blockAlign = blockAlign;
            out.samplesPerBlock = (spb > 0) ? spb : (uint16_t)((blockAlign - 4) * 2 + 1);
            uint32_t numBlocks = (uint32_t)(dataSize / blockAlign);
            uint32_t maxSamples = numBlocks * out.samplesPerBlock;
            out.totalSamples = (factSamples > 0 && factSamples <= maxSamples) ? factSamples : maxSamples;
            out.adpcmData.assign(raw.begin() + dataOffset, raw.begin() + dataOffset + (size_t)numBlocks * blockAlign);
            out.adpcmData.shrink_to_fit();
            return out.loaded();
        }
        if (fmtTag == 1 && bits == 16) {
            out.isAdpcm = false;
            out.totalSamples = (uint32_t)(dataSize / 2);
            out.pcmData.resize(out.totalSamples);
            for (uint32_t i = 0; i < out.totalSamples; ++i) {
                out.pcmData[i] = (int16_t)readU16(&raw[dataOffset + (size_t)i * 2]);
            }
            out.pcmData.shrink_to_fit();
            return out.loaded();
        }
        return false;
    }

    int16_t getBgmSample(uint32_t trackId, const BgmTrack& track, uint32_t sampleIdx) {
        if (!track.loaded()) return 0;
        if (sampleIdx >= track.totalSamples) sampleIdx %= track.totalSamples;
        if (!track.isAdpcm) return track.pcmData[sampleIdx];

        uint32_t spb = std::max<uint32_t>(1, track.samplesPerBlock);
        uint32_t bIdx = sampleIdx / spb;
        uint32_t inBlock = sampleIdx % spb;
        if (cachedBlockTrackId != trackId || cachedBlockIdx != bIdx) {
            uint32_t offset = bIdx * track.blockAlign;
            if (offset + track.blockAlign > track.adpcmData.size()) return 0;
            const uint8_t* blk = &track.adpcmData[offset];
            int32_t pred = (int16_t)readU16(blk);
            int32_t stepIdx = std::clamp((int)blk[2], 0, 88);
            cachedBlockPcm.resize(spb);
            cachedBlockPcm[0] = (int16_t)pred;
            uint32_t outPos = 1;
            for (uint32_t p = 4; p < track.blockAlign && outPos < spb; ++p) {
                uint8_t byteVal = blk[p];
                cachedBlockPcm[outPos++] = decodeImaNibble(byteVal & 0x0F, pred, stepIdx);
                if (outPos < spb) {
                    cachedBlockPcm[outPos++] = decodeImaNibble((byteVal >> 4) & 0x0F, pred, stepIdx);
                }
            }
            cachedBlockTrackId = trackId;
            cachedBlockIdx = bIdx;
        }
        return cachedBlockPcm[inBlock];
    }

    void mixAudioBlock(int16_t* out, int frames) {
        bool muted = isMuted.load(std::memory_order_relaxed);
        float master = masterVolume.load(std::memory_order_relaxed);
        float sfxGain = muted ? 0.0f : (master * sfxVolume.load(std::memory_order_relaxed));
        float bgmGain = muted ? 0.0f : (master * bgmVolume.load(std::memory_order_relaxed));

        std::array<float, MIX_FRAMES> accum{};
        std::array<float, MIX_FRAMES> bgmAccum{};
        int activePeakVoices = 0;

        {
            std::lock_guard<std::mutex> lock(sfxMutex);

            // 1. Stream active compressed BGM with seamless loop & linear interpolation
            const BgmTrack* activeTrack = nullptr;
            uint32_t trackId = 0;
            if (!bgmPaused && bgmGain > 0.001f) {
                if (currentBgmMode == 1 && menuBgm.loaded()) { activeTrack = &menuBgm; trackId = 1; }
                else if (currentBgmMode == 2 && battleBgm.loaded()) { activeTrack = &battleBgm; trackId = 2; }
            }
            if (activeTrack) {
                constexpr float INV_I16 = 1.0f / 32767.0f;
                double step = (double)activeTrack->sampleRate / (double)SFX_SAMPLE_RATE;
                double total = (double)activeTrack->totalSamples;
                for (int i = 0; i < frames; ++i) {
                    uint32_t i0 = (uint32_t)bgmSampleCursor;
                    float frac = (float)(bgmSampleCursor - (double)i0);
                    int16_t s0 = getBgmSample(trackId, *activeTrack, i0);
                    int16_t s1 = getBgmSample(trackId, *activeTrack, i0 + 1);
                    float interp = ((float)s0 + ((float)s1 - (float)s0) * frac) * INV_I16;
                    if (bgmFadeEnv < 1.0f) bgmFadeEnv = std::min(1.0f, bgmFadeEnv + 0.00018f);
                    bgmAccum[i] = interp * bgmFadeEnv * bgmGain * 0.62f;
                    bgmSampleCursor += step;
                    if (bgmSampleCursor >= total) bgmSampleCursor -= total;
                }
            }

            // 2. Mix active SFX voices
            if (sfxGain <= 0.001f || activeVoices.empty()) {
                for (auto it = activeVoices.begin(); it != activeVoices.end();) {
                    if (it->fadingOut || sfxGain <= 0.001f) it = activeVoices.erase(it);
                    else ++it;
                }
            } else {
                activePeakVoices = (int)activeVoices.size();
                for (auto it = activeVoices.begin(); it != activeVoices.end();) {
                    SfxVoice& v = *it;
                    if (!v.pcm || v.pcm->empty() || v.pos >= v.pcm->size()) {
                        it = activeVoices.erase(it);
                        continue;
                    }

                    const std::vector<int16_t>& src = *v.pcm;
                    constexpr float INV_I16 = 1.0f / 32767.0f;
                    bool done = false;
                    for (int i = 0; i < frames; i++) {
                        if (v.pos >= src.size()) {
                            done = true;
                            break;
                        }
                        float sample = ((float)src[v.pos++] * INV_I16) * v.gain;
                        if (v.fadingOut) {
                            if (v.fadeRemaining <= 0) {
                                done = true;
                                break;
                            }
                            float fadeMul = (float)v.fadeRemaining / (float)std::max(1, v.fadeTotal);
                            sample *= fadeMul;
                            v.fadeRemaining--;
                            if (v.fadeRemaining <= 0) {
                                done = true;
                                break;
                            }
                        }
                        accum[i] += sample;
                    }

                    if (done || v.pos >= src.size()) {
                        it = activeVoices.erase(it);
                    } else {
                        ++it;
                    }
                }
            }
        }

        // Clean headroom limiting: keep BGM crisp while soft-limiting layered SFX
        float polyScale = 1.0f / std::sqrt((float)std::max(1, activePeakVoices));
        float totalSfxGain = sfxGain * polyScale * 1.15f;
        for (int i = 0; i < frames; i++) {
            float sfxOut = (activePeakVoices > 0 && totalSfxGain > 0.001f) ? (std::tanh(accum[i] * totalSfxGain) * 0.85f) : 0.0f;
            float mixed = std::tanh(bgmAccum[i] + sfxOut);
            out[i] = (int16_t)std::clamp((int)std::round(mixed * 32000.0f), -32767, 32767);
        }
    }

    void mixerLoop() {
        while (mixerRunning.load(std::memory_order_acquire)) {
            if (hWaveEvent) {
                WaitForSingleObject(hWaveEvent, 15);
            } else {
                Sleep(8);
            }
            if (!mixerRunning.load(std::memory_order_acquire)) break;

            for (int b = 0; b < MIX_BUFFERS; b++) {
                WAVEHDR& hdr = waveHeaders[b];
                if (hdr.dwFlags & WHDR_INQUEUE) continue;
                mixAudioBlock(waveBuffers[b].data(), MIX_FRAMES);
                waveOutWrite(hWaveOut, &hdr, sizeof(WAVEHDR));
            }
        }
    }

    bool initWaveOutMixer() {
        hWaveEvent = CreateEventA(NULL, FALSE, FALSE, NULL);
        if (!hWaveEvent) return false;

        WAVEFORMATEX wfx{};
        wfx.wFormatTag = WAVE_FORMAT_PCM;
        wfx.nChannels = 1;
        wfx.nSamplesPerSec = SFX_SAMPLE_RATE;
        wfx.wBitsPerSample = 16;
        wfx.nBlockAlign = 2;
        wfx.nAvgBytesPerSec = SFX_SAMPLE_RATE * 2;
        wfx.cbSize = 0;

        MMRESULT res = waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, (DWORD_PTR)hWaveEvent, 0, CALLBACK_EVENT);
        if (res != MMSYSERR_NOERROR || !hWaveOut) {
            CloseHandle(hWaveEvent);
            hWaveEvent = NULL;
            hWaveOut = NULL;
            return false;
        }

        for (int b = 0; b < MIX_BUFFERS; b++) {
            waveBuffers[b].assign(MIX_FRAMES, 0);
            WAVEHDR& hdr = waveHeaders[b];
            ZeroMemory(&hdr, sizeof(WAVEHDR));
            hdr.lpData = (LPSTR)waveBuffers[b].data();
            hdr.dwBufferLength = (DWORD)(MIX_FRAMES * sizeof(int16_t));
            waveOutPrepareHeader(hWaveOut, &hdr, sizeof(WAVEHDR));
            waveOutWrite(hWaveOut, &hdr, sizeof(WAVEHDR));
        }

        mixerReady.store(true, std::memory_order_release);
        mixerRunning.store(true, std::memory_order_release);
        mixerThread = std::thread(&SoundSynthesizer::mixerLoop, this);
        return true;
    }

    void shutdownWaveOutMixer() {
        mixerRunning.store(false, std::memory_order_release);
        if (hWaveEvent) SetEvent(hWaveEvent);
        if (mixerThread.joinable()) mixerThread.join();
        mixerReady.store(false, std::memory_order_release);

        if (hWaveOut) {
            waveOutReset(hWaveOut);
            for (int b = 0; b < MIX_BUFFERS; b++) {
                if (waveHeaders[b].dwFlags & WHDR_PREPARED) {
                    waveOutUnprepareHeader(hWaveOut, &waveHeaders[b], sizeof(WAVEHDR));
                }
            }
            waveOutClose(hWaveOut);
            hWaveOut = NULL;
        }
        if (hWaveEvent) {
            CloseHandle(hWaveEvent);
            hWaveEvent = NULL;
        }
    }

    void triggerSfx(SfxId id, long long cooldownMs, int maxSameVoices, int priority, float voiceGain = 1.0f) {
        if (isMuted.load(std::memory_order_relaxed) || !mixerReady.load(std::memory_order_relaxed)) return;
        const size_t idx = (size_t)id;
        if (sfxBanks[idx].empty()) return;

        long long now = nowSteadyMs();
        std::lock_guard<std::mutex> lock(sfxMutex);

        if (lastTriggerMs[idx] != 0 && (now - lastTriggerMs[idx]) < cooldownMs) {
            return;
        }

        // Prevent stacking identical sound types on top of each other
        int sameCount = 0;
        int oldestSameIdx = -1;
        for (int i = 0; i < (int)activeVoices.size(); i++) {
            if (activeVoices[i].id == id && !activeVoices[i].fadingOut) {
                sameCount++;
                if (oldestSameIdx < 0) oldestSameIdx = i;
            }
        }
        if (sameCount >= maxSameVoices && oldestSameIdx >= 0) {
            activeVoices[oldestSameIdx].fadingOut = true;
            activeVoices[oldestSameIdx].fadeTotal = 160;
            activeVoices[oldestSameIdx].fadeRemaining = 160;
        }

        // Enforce polyphony budget cleanly by fading out lowest-priority / oldest voice
        int liveVoices = 0;
        int victimIdx = -1;
        int lowestPri = 999;
        for (int i = 0; i < (int)activeVoices.size(); i++) {
            if (!activeVoices[i].fadingOut) {
                liveVoices++;
                if (activeVoices[i].priority < lowestPri) {
                    lowestPri = activeVoices[i].priority;
                    victimIdx = i;
                }
            }
        }
        if (liveVoices >= (int)MAX_ACTIVE_VOICES && victimIdx >= 0) {
            activeVoices[victimIdx].fadingOut = true;
            activeVoices[victimIdx].fadeTotal = 160;
            activeVoices[victimIdx].fadeRemaining = 160;
        }

        // Hard safety cap if multiple voices are currently fading out
        if (activeVoices.size() >= MAX_ACTIVE_VOICES * 2) {
            activeVoices.erase(activeVoices.begin());
        }

        SfxVoice v;
        v.id = id;
        v.priority = priority;
        v.pcm = &sfxBanks[idx];
        v.pos = 0;
        v.gain = voiceGain;
        activeVoices.push_back(v);
        lastTriggerMs[idx] = now;
    }

    void applyBgmVolumes() {
        // BGM volume & mute state are read atomically by mixAudioBlock()
    }

    static inline float midiToFreq(int midi) {
        return 440.0f * std::pow(2.0f, (midi - 69) / 12.0f);
    }

    void ensureMedievalSoundtracks(const std::string& dir, int trackMask = 3) {
        (void)dir;
        bool needMenu = ((trackMask & 1) != 0) && !menuBgm.loaded();
        bool needBattle = ((trackMask & 2) != 0) && !battleBgm.loaded();
        if (!needMenu && !needBattle) return;

        const float PI = 3.14159265358979323846f;
        const int sRate = BGM_SAMPLE_RATE;

        uint32_t rng = 0x5A17C0DEu;
        auto nextRand = [&]() -> float {
            rng ^= rng << 13;
            rng ^= rng >> 17;
            rng ^= rng << 5;
            return ((float)(rng & 0xFFFF) / 32767.5f) - 1.0f;
        };

        struct NoteEv { float beat; float durBeats; int midi; float vel; };

        auto wrapAdd = [](std::vector<float>& buf, int idx, float v) {
            size_t n = buf.size();
            if (n == 0) return;
            int m = idx % (int)n;
            if (m < 0) m += (int)n;
            buf[(size_t)m] += v;
        };

        // Karplus-Strong + woody body resonance plucked lute / harp
        auto renderPluck = [&](std::vector<float>& buf, float beatSec, float beat, int midi, float vel, float ringSec) {
            float freq = midiToFreq(midi);
            float periodF = (float)sRate / std::max(40.0f, freq);
            int delayLen = std::max(8, (int)std::round(periodF));
            std::vector<float> ks((size_t)delayLen, 0.0f);
            float lpSeed = 0.0f;
            float bright = std::clamp(0.28f + 0.45f * vel, 0.15f, 0.85f);
            for (int i = 0; i < delayLen; i++) {
                float w = nextRand();
                lpSeed += bright * (w - lpSeed);
                ks[(size_t)i] = lpSeed;
            }
            // Remove DC from delay line
            float mean = 0.0f;
            for (float x : ks) mean += x;
            mean /= (float)delayLen;
            for (float& x : ks) x -= mean;

            float damp = std::clamp(0.9945f - 0.0012f * (freq / 440.0f), 0.985f, 0.9965f);
            int sIdx = (int)((beat + nextRand() * 0.004f) * beatSec * sRate);
            int len = (int)(ringSec * sRate);
            int kp = 0;
            float prev = 0.0f, bodyLp = 0.0f;
            for (int i = 0; i < len; i++) {
                float cur = ks[(size_t)kp];
                float avg = 0.5f * (cur + prev) * damp;
                prev = cur;
                ks[(size_t)kp] = avg;
                kp = (kp + 1) % delayLen;
                bodyLp += 0.22f * (avg - bodyLp);
                float env = std::min(1.0f, (float)i / (0.006f * sRate));
                wrapAdd(buf, sIdx + i, (avg * 0.72f + bodyLp * 0.42f) * env * vel * 0.34f);
            }
        };

        // Expressive Celtic wooden flute with breath puff, pitch scoop & natural delayed vibrato
        auto renderFlute = [&](std::vector<float>& buf, float beatSec, float beat, float durBeats, int midi, float vel, bool scoop) {
            float freq = midiToFreq(midi);
            float dur = durBeats * beatSec;
            int sIdx = (int)(beat * beatSec * sRate);
            int len = (int)(dur * sRate);
            float phase = 0.0f, airLp = 0.0f, prevAir = 0.0f;
            float puffDecay = 0.30f;
            const float puffMul = std::exp(-48.0f / (float)sRate);
            const float invSR = 1.0f / (float)sRate;
            for (int i = 0; i < len; i++) {
                float t = (float)i * invSR;
                float env = smoothWindow(t, dur, 0.038f, std::min(0.09f, dur * 0.30f));
                float scoopMul = (scoop && t < 0.055f) ? (1.0f - 0.018f * (1.0f - t / 0.055f)) : 1.0f;
                float vibDepth = std::clamp((t - 0.11f) / 0.22f, 0.0f, 1.0f) * 0.0095f;
                float vib = fastSin(2.0f * PI * 5.35f * t) * vibDepth;
                float instF = freq * scoopMul * (1.0f + vib);
                phase += 2.0f * PI * instF * invSR;

                float air = nextRand();
                airLp += 0.42f * (air - airLp);
                float bpAir = airLp - prevAir * 0.65f;
                prevAir = airLp;
                float puff = puffDecay + 0.045f;
                puffDecay *= puffMul;

                float tone = 0.76f * fastSin(phase)
                           + 0.22f * fastSin(2.0f * phase)
                           + 0.08f * fastSin(3.0f * phase)
                           + bpAir * puff;
                wrapAdd(buf, sIdx + i, tone * env * vel * 0.19f);
            }
        };

        // Warm 1990s/2000s 3-voice detuned chamber strings / cello pad
        auto renderStrings = [&](std::vector<float>& buf, float beatSec, float beat, float durBeats, int midi, float vel, float gainScale) {
            float freq = midiToFreq(midi);
            float dur = durBeats * beatSec;
            int sIdx = (int)(beat * beatSec * sRate);
            int len = (int)((dur + 0.14f) * sRate);
            float ph1 = 0.0f, ph2 = 0.0f, ph3 = 0.0f, lp = 0.0f;
            const float invSR = 1.0f / (float)sRate;
            const float dPh1 = 2.0f * PI * (freq * 0.9960f) * invSR;
            const float dPh2 = 2.0f * PI * freq * invSR;
            const float dPh3 = 2.0f * PI * (freq * 1.0042f) * invSR;
            const float cutoff = (freq < 220.0f) ? 0.16f : 0.24f;
            const float att = std::min(0.11f, dur * 0.35f);
            const float totalDur = dur + 0.14f;
            const float outMul = vel * gainScale;
            for (int i = 0; i < len; i++) {
                float t = (float)i * invSR;
                float env = smoothWindow(t, totalDur, att, 0.14f);
                ph1 += dPh1;
                ph2 += dPh2;
                ph3 += dPh3;
                float raw = (fastBowWave(ph1) + fastBowWave(ph2) + fastBowWave(ph3)) * 0.33f;
                lp += cutoff * (raw - lp);
                wrapAdd(buf, sIdx + i, lp * env * outMul);
            }
        };

        // 1980s-2000s Heroic FM-Bloom Brass Horn
        auto renderBrass = [&](std::vector<float>& buf, float beatSec, float beat, float durBeats, int midi, float vel) {
            float freq = midiToFreq(midi);
            float dur = durBeats * beatSec;
            int sIdx = (int)(beat * beatSec * sRate);
            int len = (int)((dur + 0.08f) * sRate);
            float phC = 0.0f;
            const float invSR = 1.0f / (float)sRate;
            float eFast = 1.0f, eSlow = 1.0f;
            const float dFast = std::exp(-36.0f * invSR);
            const float dSlow = std::exp(-3.2f * invSR);
            for (int i = 0; i < len; i++) {
                float t = (float)i * invSR;
                float env = smoothWindow(t, dur + 0.08f, 0.032f, 0.085f);
                float lipScoop = (t < 0.03f) ? (0.985f + 0.015f * (t / 0.03f)) : 1.0f;
                float vib = (t > 0.14f) ? (1.0f + 0.006f * fastSin(2.0f * PI * 5.6f * t)) : 1.0f;
                float instF = freq * lipScoop * vib;
                phC += 2.0f * PI * instF * invSR;
                float fmIdx = 1.25f + 1.55f * (1.0f - eFast) * eSlow;
                eFast *= dFast;
                eSlow *= dSlow;
                float sig = fastSin(phC + fmIdx * fastSin(phC)) + 0.32f * fastSin(2.0f * phC);
                wrapAdd(buf, sIdx + i, sig * env * vel * 0.15f);
            }
        };

        // Sparkle Celesta / Bell accent
        auto renderChime = [&](std::vector<float>& buf, float beatSec, float beat, int midi, float vel) {
            float freq = midiToFreq(midi);
            int sIdx = (int)(beat * beatSec * sRate);
            int len = (int)(1.05f * sRate);
            const float invSR = 1.0f / (float)sRate;
            float e1 = 1.0f, e2 = 1.0f, e3 = 1.0f;
            const float d1 = std::exp(-4.5f * invSR);
            const float d2 = std::exp(-3.0f * invSR);
            const float d3 = std::exp(-7.5f * invSR);
            const float w1 = 2.0f * PI * freq;
            for (int i = 0; i < len; i++) {
                float t = (float)i * invSR;
                float env = std::min(1.0f, t * 400.0f) * e1;
                float ph = w1 * t;
                float s = 0.65f * fastSin(ph)
                        + 0.25f * fastSin(2.0f * ph) * e2
                        + 0.12f * fastSin(3.01f * ph) * e3;
                e1 *= d1; e2 *= d2; e3 *= d3;
                wrapAdd(buf, sIdx + i, s * env * vel * 0.11f);
            }
        };

        // Deep War Timpani / Frame Drum
        auto renderTimpani = [&](std::vector<float>& buf, float beatSec, float beat, int midi, float vel, float decay) {
            float baseF = midiToFreq(midi);
            int sIdx = (int)(beat * beatSec * sRate);
            int len = (int)(0.58f * sRate);
            float phase = 0.0f;
            const float invSR = 1.0f / (float)sRate;
            float ePitch = 0.55f, eEnv = 1.0f, eHarm = 0.22f;
            const float dPitch = std::exp(-38.0f * invSR);
            const float dEnv = std::exp(-decay * invSR);
            const float dHarm = std::exp(-18.0f * invSR);
            for (int i = 0; i < len; i++) {
                float t = (float)i * invSR;
                float f = baseF * (1.0f + ePitch);
                ePitch *= dPitch;
                phase += 2.0f * PI * f * invSR;
                float env = std::min(1.0f, t * 280.0f) * eEnv;
                eEnv *= dEnv;
                float hit = fastSin(phase) + eHarm * fastSin(1.58f * phase);
                eHarm *= dHarm;
                wrapAdd(buf, sIdx + i, hit * env * vel * 0.34f);
            }
        };

        // Crisp Military Snare Drum (drum body + wire noise)
        auto renderSnare = [&](std::vector<float>& buf, float beatSec, float beat, float vel) {
            int sIdx = (int)(beat * beatSec * sRate);
            int len = (int)(0.19f * sRate);
            float phase = 0.0f, lp = 0.0f, prev = 0.0f;
            const float invSR = 1.0f / (float)sRate;
            float eBody = 0.45f, eWire = 0.85f;
            const float dBody = std::exp(-32.0f * invSR);
            const float dWire = std::exp(-21.0f * invSR);
            for (int i = 0; i < len; i++) {
                float t = (float)i * invSR;
                phase += 2.0f * PI * (185.0f - 55.0f * std::min(1.0f, t * 35.0f)) * invSR;
                float body = fastSin(phase) * eBody;
                eBody *= dBody;
                float w = nextRand();
                lp += 0.52f * (w - lp);
                float bp = lp - prev * 0.72f;
                prev = lp;
                float wire = bp * eWire;
                eWire *= dWire;
                float env = std::min(1.0f, t * 500.0f);
                wrapAdd(buf, sIdx + i, (body + wire) * env * vel * 0.20f);
            }
        };

        // Light Tambourine / Shaker off-beat shimmer
        auto renderShaker = [&](std::vector<float>& buf, float beatSec, float beat, float vel) {
            int sIdx = (int)(beat * beatSec * sRate);
            int len = (int)(0.075f * sRate);
            float prev = 0.0f;
            for (int i = 0; i < len; i++) {
                float t = (float)i / sRate;
                float w = nextRand();
                float hp = w - prev * 0.85f;
                prev = w;
                float env = std::min(1.0f, t * 400.0f) * std::exp(-t * 48.0f);
                wrapAdd(buf, sIdx + i, hp * env * vel * 0.07f);
            }
        };

        // Circular Concert Hall Reverb (4 damped combs + 2 allpass, loop-seamless!)
        auto applyCircularReverb = [&](std::vector<float>& buf, float wetAmt) {
            if (buf.empty()) return;
            const int combLens[4] = { 653, 811, 907, 967 };
            const float combGains[4] = { 0.76f, 0.74f, 0.72f, 0.70f };
            const int apLens[2] = { 113, 37 };
            std::vector<float> comb[4], combLp(4, 0.0f), ap[2];
            for (int c = 0; c < 4; c++) comb[c].assign((size_t)combLens[c], 0.0f);
            for (int a = 0; a < 2; a++) ap[a].assign((size_t)apLens[a], 0.0f);
            int cIdx[4]{}, apIdx[2]{};

            int n = (int)buf.size();
            int preWarm = std::min(n, (int)(1.5f * sRate));
            std::vector<float> wet((size_t)n, 0.0f);
            for (int step = -preWarm; step < n; step++) {
                size_t srcPos = (size_t)((step < 0) ? (n + step) : step);
                float in = buf[srcPos];
                float cSum = 0.0f;
                for (int c = 0; c < 4; c++) {
                    float y = comb[c][(size_t)cIdx[c]];
                    combLp[c] += 0.38f * (y - combLp[c]);
                    comb[c][(size_t)cIdx[c]] = in + combLp[c] * combGains[c];
                    cIdx[c] = (cIdx[c] + 1) % combLens[c];
                    cSum += y;
                }
                float v = cSum * 0.25f;
                for (int a = 0; a < 2; a++) {
                    float z = ap[a][(size_t)apIdx[a]];
                    float y = -0.5f * v + z;
                    ap[a][(size_t)apIdx[a]] = v + 0.5f * z;
                    apIdx[a] = (apIdx[a] + 1) % apLens[a];
                    v = y;
                }
                if (step >= 0) wet[(size_t)step] = v;
            }
            float dry = 1.0f - wetAmt * 0.45f;
            for (int i = 0; i < n; i++) {
                buf[(size_t)i] = buf[(size_t)i] * dry + wet[(size_t)i] * wetAmt;
            }
        };

        auto finalizeInMemoryTrack = [&](BgmTrack& out, std::vector<float>& buf) {
            applyCircularReverb(buf, 0.20f);
            float maxA = 0.001f;
            for (float s : buf) maxA = std::max(maxA, std::abs(s));
            float norm = 0.90f / maxA;
            BgmTrack built{};
            built.sampleRate = (uint32_t)sRate;
            built.isAdpcm = false;
            built.totalSamples = (uint32_t)buf.size();
            built.pcmData.resize(buf.size());
            int edge = std::min((int)buf.size() / 8, (int)(0.003f * sRate));
            for (size_t i = 0; i < buf.size(); i++) {
                float w = 1.0f;
                if ((int)i < edge) w = (float)i / (float)edge;
                else if ((int)(buf.size() - 1 - i) < edge) w = (float)(buf.size() - 1 - i) / (float)edge;
                built.pcmData[i] = (int16_t)std::clamp((int)std::round(buf[i] * norm * w * 32000.0f), -32767, 32767);
            }
            std::lock_guard<std::mutex> lock(sfxMutex);
            out = std::move(built);
            cachedBlockIdx = 0xFFFFFFFFu;
        };

        // =========================================================================
        // TRACK 1: MENU THEME — "Cherry Blossoms Over Aethelgard" (92 BPM, 48 Bars / ~125s)
        // Japanese Studio Orchestral Ballad (Hisaishi / Mitsuda style: 4 distinct movements, ZERO short loop)
        // =========================================================================
        if (needMenu) {
            const float bpm = 92.0f;
            const float beatSec = 60.0f / bpm;
            const int totalBars = 48;
            std::vector<float> buf((size_t)std::round(totalBars * 4.0f * beatSec * sRate), 0.0f);

            struct ChordVoicing { int bass; int chord[4]; int arp[8]; };
            // 48-bar evolving progression: Intro/A (Fmaj7-G-Em7-Am7-Dm7-G7-Cmaj7) -> B (+lift) -> C (+3 semitone modulation!) -> D (gentle reprise)
            const ChordVoicing baseMov[16] = {
                // bars 0-3: Fmaj7 -> G6 -> Em7 -> Am9
                { 41, {53,57,60,64}, {53,60,64,69, 64,60,57,60} },
                { 43, {55,59,62,64}, {55,59,62,67, 64,62,59,55} },
                { 40, {52,55,59,62}, {52,59,62,67, 62,59,55,59} },
                { 45, {52,57,60,64}, {57,60,64,69, 71,69,64,60} },
                // bars 4-7: Dm7 -> Gsus4/G -> Cmaj7 -> C7/E
                { 38, {50,57,60,65}, {50,57,60,65, 69,65,60,57} },
                { 43, {55,60,62,65}, {55,60,62,67, 65,62,59,55} },
                { 36, {48,55,59,64}, {48,55,59,64, 67,64,59,55} },
                { 40, {48,55,58,64}, {52,55,60,64, 67,64,60,55} },
                // bars 8-11: Fmaj7 -> Fm6 (Nostalgic Japanese modal borrow!) -> Em7 -> A7sus4
                { 41, {53,57,60,64}, {53,60,64,69, 67,64,60,57} },
                { 41, {53,56,60,62}, {53,56,60,65, 68,65,60,56} },
                { 40, {52,55,59,64}, {52,59,64,67, 64,59,55,52} },
                { 45, {52,57,62,64}, {57,62,64,69, 67,64,61,57} },
                // bars 12-15: Dm9 -> Em7 -> Fmaj7 -> G9sus4 (Seamless cadence back/forward)
                { 38, {50,57,60,64}, {50,57,62,64, 69,64,62,57} },
                { 40, {52,55,59,62}, {52,59,62,67, 62,59,55,52} },
                { 41, {53,57,60,64}, {53,60,64,69, 64,60,57,53} },
                { 43, {55,57,60,62}, {55,60,62,67, 62,60,57,55} }
            };

            for (int bar = 0; bar < totalBars; bar++) {
                float b = (float)bar * 4.0f;
                int sect = bar / 16; // 0 = Peaceful A, 1 = Orchestral B, 2 = Soaring Modulated Bridge & Coda
                int mIdx = bar % 16;
                int shift = (sect == 2 && bar < 44) ? 3 : 0; // Key lift +3 semitones in Bridge!
                const auto& cv = baseMov[mIdx];

                // Koto / Piano Rolled Arpeggios (delicate & varied per section)
                renderPluck(buf, beatSec, b, cv.bass + shift, (sect == 1 ? 0.90f : 0.78f), 2.4f);
                for (int s = 0; s < 8; s++) {
                    if (sect == 0 && (s == 3 || s == 7) && (bar % 2 == 0)) continue; // Breathing space in Intro!
                    float accent = (s == 0) ? 0.72f : ((s == 4) ? 0.64f : 0.48f);
                    renderPluck(buf, beatSec, b + s * 0.5f, cv.arp[s] + shift, accent, 1.45f);
                }

                // Lush Symphonic Strings enter gently in Bar 4 & blossom across B/C
                if (bar >= 4 && bar < 46) {
                    float strVel = (sect == 0) ? 0.44f : ((sect == 1) ? 0.72f : 0.66f);
                    renderStrings(buf, beatSec, b, 3.90f, cv.bass + 12 + shift, strVel * 0.85f, 0.08f);
                    renderStrings(buf, beatSec, b, 3.90f, cv.chord[1] + shift, strVel * 0.60f, 0.06f);
                    if (sect >= 1) {
                        renderStrings(buf, beatSec, b, 3.90f, cv.chord[3] + shift, strVel * 0.50f, 0.05f);
                    }
                }

                // Delicate Wind Chimes / Taiko Pulse in Middle & Bridge sections
                if (bar >= 16 && bar < 44 && (bar % 2 == 0)) {
                    renderTimpani(buf, beatSec, b, cv.bass + shift, (sect == 2 ? 0.56f : 0.42f), 8.0f);
                    renderChime(buf, beatSec, b + 2.0f, cv.chord[3] + 12 + shift, 0.46f);
                }
            }

            // 48-Bar Expressive Japanese Shakuhachi / Flute Melody (non-repeating evolving themes)
            const int pentaScale[7] = { 60, 62, 64, 67, 69, 72, 74 }; // C Major / A Minor Yoshinaga Pentatonic
            uint32_t mRng = 0x91827364u;
            int prevIdx = 4;
            for (int phrase = 0; phrase < 24; phrase++) { // 24 two-bar singing phrases = 48 bars
                float pBeat = (float)phrase * 8.0f;
                int sect = phrase / 8; // 0..2
                int shift = (sect == 2 && phrase < 22) ? 3 : 0;
                // Distinct expressive rhythm patterns per phrase index so melody stays fresh!
                static const float kRhy[4][6] = {
                    { 0.0f, 1.5f, 2.0f, 3.5f, 4.0f, 6.0f },
                    { 0.0f, 1.0f, 2.0f, 4.0f, 5.5f, 6.5f },
                    { 0.5f, 1.5f, 2.5f, 4.0f, 5.0f, 7.0f },
                    { 0.0f, 2.0f, 3.0f, 4.5f, 6.0f, 7.0f }
                };
                int pat = (phrase + sect) % 4;
                if (phrase == 23) { // Gentle peaceful Coda resolving home
                    renderFlute(buf, beatSec, pBeat + 0.0f, 1.9f, 64, 0.76f, true);
                    renderFlute(buf, beatSec, pBeat + 2.0f, 1.9f, 62, 0.70f, false);
                    renderFlute(buf, beatSec, pBeat + 4.0f, 3.8f, 60, 0.78f, true);
                    continue;
                }
                for (int n = 0; n < 6; n++) {
                    mRng = mRng * 1664525u + 1013904223u;
                    int step = (int)((mRng >> 24) % 5) - 2; // Stepwise lyrical Japanese contour
                    prevIdx = std::clamp(prevIdx + step, 0, 6);
                    int midi = pentaScale[prevIdx] + shift + ((sect == 2 && n >= 3) ? 12 : 0);
                    float nextB = (n < 5) ? kRhy[pat][n + 1] : 8.0f;
                    float dur = std::max(0.45f, (nextB - kRhy[pat][n]) * 0.92f);
                    float vel = 0.72f + 0.16f * ((n == 0 || n == 4) ? 1.0f : 0.4f);
                    if (phrase == 0 && n < 2) continue; // Quiet 2-beat Koto opening before Flute enters
                    renderFlute(buf, beatSec, pBeat + kRhy[pat][n], dur, midi, vel, dur >= 1.35f);
                }
            }

            finalizeInMemoryTrack(menuBgm, buf);
        }

        // =========================================================================
        // TRACK 2: BATTLE THEME — "Ronin Siege at Crimson Dawn" (126 BPM, 48 Bars / ~91s)
        // Japanese Taiko + Shamisen + Hirajoshi Flute + Symphonic Strings (Evolving 4 Movements)
        // =========================================================================
        if (needBattle) {
            const float bpm = 126.0f;
            const float beatSec = 60.0f / bpm;
            const int totalBars = 48;
            std::vector<float> buf((size_t)std::round(totalBars * 4.0f * beatSec * sRate), 0.0f);

            // Japanese Hirajoshi / D-Minor Heroic Battle Chords (16-bar cycle x3 movements)
            const int roots[16]  = { 38, 38, 39, 41,  43, 41, 39, 37,  38, 41, 43, 46,  45, 43, 39, 38 };
            const int fifths[16] = { 45, 45, 46, 48,  50, 48, 46, 44,  45, 48, 50, 53,  52, 50, 46, 45 };
            const int thirds[16] = { 53, 53, 55, 57,  58, 57, 55, 52,  53, 57, 58, 62,  61, 58, 55, 53 };

            for (int bar = 0; bar < totalBars; bar++) {
                float b = (float)bar * 4.0f;
                int sect = bar / 16; // 0 = Tactical Charge, 1 = Taiko + Brass Climax, 2 = Quiet Shamisen Breakdown + Final Surge
                int m = bar % 16;
                int shift = (sect == 1 && bar >= 24) ? 2 : 0; // Dramatic Key Modulation (+2 semitones) in Movement 2 climax!
                bool isQuietBreak = (sect == 2 && m < 6);

                // Fast Shamisen / Spiccato Drive
                for (int beat = 0; beat < 4; beat++) {
                    float bt = b + (float)beat;
                    int bn = (beat == 2) ? fifths[m] : roots[m];
                    if (!isQuietBreak) renderStrings(buf, beatSec, bt, 0.38f, bn + shift, 0.80f, 0.08f);
                    renderPluck(buf, beatSec, bt, bn + 12 + shift, 0.78f, 0.42f);
                    renderPluck(buf, beatSec, bt + 0.50f, thirds[m] + shift, 0.62f, 0.32f);
                    if (sect >= 1) renderPluck(buf, beatSec, bt + 0.75f, bn + 24 + shift, 0.58f, 0.28f);
                }

                // Orchestral Strings Chord Wall
                if (!isQuietBreak) {
                    renderStrings(buf, beatSec, b, 3.8f, roots[m] + 12 + shift, sect == 1 ? 0.76f : 0.56f, 0.055f);
                    renderStrings(buf, beatSec, b, 3.8f, thirds[m] + shift, sect == 1 ? 0.64f : 0.46f, 0.045f);
                }

                // Heavy Taiko Drums & Snare Rolls
                renderTimpani(buf, beatSec, b, roots[m] + shift, isQuietBreak ? 0.68f : 0.96f, 5.8f);
                if (!isQuietBreak) {
                    renderTimpani(buf, beatSec, b + 1.5f, roots[m] + shift, 0.76f, 7.0f);
                    renderTimpani(buf, beatSec, b + 2.0f, fifths[m] - 12 + shift, 0.84f, 6.4f);
                    renderSnare(buf, beatSec, b + 1.0f, 0.82f);
                    renderSnare(buf, beatSec, b + 3.0f, 0.88f);
                }
                if ((bar % 8) == 7) {
                    for (int k = 0; k < 4; k++) renderSnare(buf, beatSec, b + 3.0f + k * 0.25f, 0.52f + 0.12f * k);
                }
                for (int s = 0; s < 8; s++) {
                    if (isQuietBreak && (s % 2 == 1)) continue;
                    renderShaker(buf, beatSec, b + s * 0.5f, (s % 2 == 1) ? 0.58f : 0.26f);
                }
            }

            // 48-Bar Japanese Hirajoshi Battle Lead (Flute + Brass Antiphony!)
            const int hiraScale[7] = { 62, 64, 65, 69, 70, 74, 76 }; // D-E-F-A-Bb-D-E Hirajoshi mode
            uint32_t bRng = 0x51A0F00Du;
            int prevN = 0;
            for (int phrase = 0; phrase < 24; phrase++) {
                float pBeat = (float)phrase * 8.0f;
                int sect = phrase / 8;
                int shift = (sect == 1 && phrase >= 12) ? 2 : 0;
                bool useFlute = (sect == 2 && phrase < 19) || (phrase % 4 == 0);
                static const float kBatRhy[4][7] = {
                    { 0.0f, 1.0f, 1.5f, 2.0f, 3.0f, 4.0f, 6.0f },
                    { 0.0f, 0.5f, 1.5f, 2.5f, 4.0f, 5.0f, 6.5f },
                    { 0.0f, 1.0f, 2.0f, 3.5f, 4.5f, 6.0f, 7.0f },
                    { 0.0f, 0.75f, 1.5f, 2.5f, 4.0f, 5.5f, 6.5f }
                };
                int pat = (phrase * 3 + sect) % 4;
                for (int n = 0; n < 7; n++) {
                    bRng = bRng * 1664525u + 1013904223u;
                    int step = (int)((bRng >> 24) % 5) - 2;
                    prevN = std::clamp(prevN + step, 0, 6);
                    int midi = hiraScale[prevN] + shift;
                    float nextB = (n < 6) ? kBatRhy[pat][n + 1] : 8.0f;
                    float dur = std::max(0.32f, (nextB - kBatRhy[pat][n]) * 0.88f);
                    float vel = 0.82f + 0.14f * ((n == 0 || n == 5) ? 1.0f : 0.3f);
                    if (useFlute) renderFlute(buf, beatSec, pBeat + kBatRhy[pat][n], dur, midi, vel, dur >= 1.1f);
                    else          renderBrass(buf, beatSec, pBeat + kBatRhy[pat][n], dur, midi, vel);
                    if (sect >= 1 && dur >= 0.85f) {
                        renderStrings(buf, beatSec, pBeat + kBatRhy[pat][n], dur, midi - 12, vel * 0.65f, 0.08f);
                    }
                }
            }

            finalizeInMemoryTrack(battleBgm, buf);
        }
    }

    void synthesizeSfxBanks() {
        const float PI = 3.14159265358979323846f;
        const float sr = (float)SFX_SAMPLE_RATE;

        uint32_t rngState = 0x13579BDFu;
        auto nextWhite = [&]() -> float {
            rngState ^= rngState << 13;
            rngState ^= rngState >> 17;
            rngState ^= rngState << 5;
            return ((float)(rngState & 0xFFFF) / 32767.5f) - 1.0f;
        };

        std::vector<float> b;

        // 1. War Horn Bugle (F3, C4, F4 warm brass swell)
        {
            const float dur = 1.30f;
            int n = (int)(sr * dur);
            b.assign(n, 0.0f);
            float ph1 = 0.0f, ph2 = 0.0f, ph3 = 0.0f;
            for (int i = 0; i < n; i++) {
                float t = (float)i / sr;
                float env = smoothWindow(t, dur, 0.045f, 0.30f) * std::exp(-t * 0.75f);
                float pitchSwell = (t < 0.09f) ? (0.96f + 0.04f * (t / 0.09f)) : 1.0f;
                float vib = (t > 0.25f) ? 1.0f + 0.004f * std::sin(2.0f * PI * 4.8f * t) : 1.0f;
                float mul = pitchSwell * vib;
                ph1 += 2.0f * PI * (174.61f * mul) / sr;
                ph2 += 2.0f * PI * (261.63f * mul) / sr;
                ph3 += 2.0f * PI * (349.23f * mul) / sr;
                float val = 0.50f * std::sin(ph1) + 0.14f * std::sin(2.0f * ph1)
                          + 0.32f * std::sin(ph2) + 0.22f * std::sin(ph3);
                b[i] = val * env;
            }
            storeNormalizedI16(b, sfxBanks[(size_t)SfxId::WarHorn], 0.85f);
        }

        // 2. Sword Slash & Steel Ring (clean continuous phase sweep + shaped air noise)
        {
            const float dur = 0.21f;
            int n = (int)(sr * dur);
            b.assign(n, 0.0f);
            float phase = 0.0f, ringPh = 0.0f;
            float lp = 0.0f, prevLp = 0.0f;
            for (int i = 0; i < n; i++) {
                float t = (float)i / sr;
                float env = smoothWindow(t, dur, 0.004f, 0.06f) * std::exp(-t * 17.0f);
                float freq = 1550.0f * std::exp(-t * 7.0f) + 320.0f;
                phase += 2.0f * PI * freq / sr;
                ringPh += 2.0f * PI * 2180.0f / sr;
                float w = nextWhite();
                lp += 0.35f * (w - lp);
                float bpNoise = lp - prevLp;
                prevLp = lp;
                float tone = 0.45f * std::sin(phase) + 0.25f * std::sin(ringPh) * std::exp(-t * 24.0f);
                b[i] = (bpNoise * 0.95f + tone) * env;
            }
            storeNormalizedI16(b, sfxBanks[(size_t)SfxId::SwordSlash], 0.80f);
        }

        // 3. Cannon & Barrel Explosion (smooth sub drop + warm low-pass boom)
        {
            const float dur = 0.54f;
            int n = (int)(sr * dur);
            b.assign(n, 0.0f);
            float phase = 0.0f;
            float lp1 = 0.0f, lp2 = 0.0f;
            for (int i = 0; i < n; i++) {
                float t = (float)i / sr;
                float env = smoothWindow(t, dur, 0.005f, 0.14f) * std::exp(-t * 6.5f);
                float bassFreq = 40.0f + 95.0f * std::exp(-t * 18.0f);
                phase += 2.0f * PI * bassFreq / sr;
                float w = nextWhite();
                lp1 += 0.09f * (w - lp1);
                lp2 += 0.06f * (lp1 - lp2);
                b[i] = (std::sin(phase) * 0.72f + lp2 * 1.45f) * env;
            }
            storeNormalizedI16(b, sfxBanks[(size_t)SfxId::Explosion], 0.90f);
        }

        // 4. Gold Coin Double Chime (independent overlapping note envelopes - zero click)
        {
            const float dur = 0.32f;
            int n = (int)(sr * dur);
            b.assign(n, 0.0f);
            for (int i = 0; i < n; i++) {
                float t = (float)i / sr;
                float e1 = smoothWindow(t, 0.18f, 0.004f, 0.05f) * std::exp(-t * 13.0f);
                float n1 = (t < 0.18f) ? (std::sin(2.0f * PI * 1318.51f * t) + 0.25f * std::sin(2.0f * PI * 2637.02f * t)) * e1 : 0.0f;
                float t2 = t - 0.065f;
                float n2 = 0.0f;
                if (t2 > 0.0f) {
                    float e2 = smoothWindow(t2, dur - 0.065f, 0.004f, 0.08f) * std::exp(-t2 * 10.5f);
                    n2 = (std::sin(2.0f * PI * 1760.0f * t2) + 0.25f * std::sin(2.0f * PI * 3520.0f * t2)) * e2;
                }
                b[i] = (n1 * 0.75f + n2) * smoothWindow(t, dur, 0.004f, 0.05f);
            }
            storeNormalizedI16(b, sfxBanks[(size_t)SfxId::Gold], 0.75f);
        }

        // 5. Magic Spell Cast (crystalline harmonic shimmer with phase accumulation)
        {
            const float dur = 0.36f;
            int n = (int)(sr * dur);
            b.assign(n, 0.0f);
            float ph1 = 0.0f, ph2 = 0.0f;
            for (int i = 0; i < n; i++) {
                float t = (float)i / sr;
                float env = smoothWindow(t, dur, 0.012f, 0.11f) * std::exp(-t * 6.5f);
                float f1 = 740.0f + 160.0f * std::sin(2.0f * PI * 6.5f * t);
                float f2 = f1 * 1.498f;
                ph1 += 2.0f * PI * f1 / sr;
                ph2 += 2.0f * PI * f2 / sr;
                b[i] = (0.65f * std::sin(ph1) + 0.35f * std::sin(ph2)) * env;
            }
            storeNormalizedI16(b, sfxBanks[(size_t)SfxId::Magic], 0.75f);
        }

        // 6. Mining Pickaxe Clink (crisp anvil ring + muted rock impact)
        {
            const float dur = 0.23f;
            int n = (int)(sr * dur);
            b.assign(n, 0.0f);
            float lp = 0.0f;
            for (int i = 0; i < n; i++) {
                float t = (float)i / sr;
                float ringEnv = smoothWindow(t, dur, 0.002f, 0.07f) * std::exp(-t * 18.0f);
                float tapEnv = smoothWindow(t, 0.05f, 0.002f, 0.02f) * std::exp(-t * 55.0f);
                float ping = std::sin(2.0f * PI * 2420.0f * t) * 0.65f
                           + std::sin(2.0f * PI * 3630.0f * t) * 0.25f;
                lp += 0.18f * (nextWhite() - lp);
                b[i] = ping * ringEnv + (t < 0.05f ? lp * tapEnv * 0.55f : 0.0f);
            }
            storeNormalizedI16(b, sfxBanks[(size_t)SfxId::Pickaxe], 0.72f);
        }

        // 7. Casino Poker Chip Clink
        {
            const float dur = 0.11f;
            int n = (int)(sr * dur);
            b.assign(n, 0.0f);
            for (int i = 0; i < n; i++) {
                float t = (float)i / sr;
                float env = smoothWindow(t, dur, 0.002f, 0.03f) * std::exp(-t * 32.0f);
                float tone = std::sin(2.0f * PI * 2950.0f * t) * 0.62f
                           + std::sin(2.0f * PI * 4425.0f * t) * 0.38f;
                b[i] = tone * env;
            }
            storeNormalizedI16(b, sfxBanks[(size_t)SfxId::Chip], 0.72f);
        }

        // 8. Card Deal / Flip Swish (soft filtered air brush)
        {
            const float dur = 0.12f;
            int n = (int)(sr * dur);
            b.assign(n, 0.0f);
            float lp = 0.0f, prev = 0.0f;
            for (int i = 0; i < n; i++) {
                float t = (float)i / sr;
                float env = smoothWindow(t, dur, 0.015f, 0.04f) * std::sin(PI * t / dur);
                lp += 0.28f * (nextWhite() - lp);
                float hp = lp - prev * 0.65f;
                prev = lp;
                b[i] = hp * env;
            }
            storeNormalizedI16(b, sfxBanks[(size_t)SfxId::Card], 0.65f);
        }

        // 9. Dice Rattle & Roll (3 clean woody taps)
        {
            const float dur = 0.25f;
            int n = (int)(sr * dur);
            b.assign(n, 0.0f);
            const float hits[3] = { 0.015f, 0.105f, 0.180f };
            const float freqs[3] = { 460.0f, 540.0f, 495.0f };
            for (int i = 0; i < n; i++) {
                float t = (float)i / sr;
                float s = 0.0f;
                for (int k = 0; k < 3; k++) {
                    float dt = t - hits[k];
                    if (dt > 0.0f && dt < 0.075f) {
                        float env = smoothWindow(dt, 0.075f, 0.002f, 0.025f) * std::exp(-dt * 42.0f);
                        s += (std::sin(2.0f * PI * freqs[k] * dt) + 0.35f * std::sin(4.0f * PI * freqs[k] * dt)) * env;
                    }
                }
                b[i] = s * smoothWindow(t, dur, 0.003f, 0.025f);
            }
            storeNormalizedI16(b, sfxBanks[(size_t)SfxId::Dice], 0.78f);
        }

        // 10. Victory / Casino Win Fanfare Arpeggio (smooth overlapping C-major notes)
        {
            const float dur = 0.72f;
            int n = (int)(sr * dur);
            b.assign(n, 0.0f);
            const float notes[4] = { 523.25f, 659.25f, 783.99f, 1046.50f };
            const float starts[4] = { 0.00f, 0.12f, 0.24f, 0.36f };
            const float noteDurs[4] = { 0.28f, 0.28f, 0.30f, 0.36f };
            for (int i = 0; i < n; i++) {
                float t = (float)i / sr;
                float sum = 0.0f;
                for (int k = 0; k < 4; k++) {
                    float dt = t - starts[k];
                    if (dt > 0.0f && dt < noteDurs[k]) {
                        float env = smoothWindow(dt, noteDurs[k], 0.006f, 0.09f) * std::exp(-dt * 5.2f);
                        float tone = 0.68f * std::sin(2.0f * PI * notes[k] * dt)
                                   + 0.24f * std::sin(4.0f * PI * notes[k] * dt)
                                   + 0.08f * std::sin(6.0f * PI * notes[k] * dt);
                        sum += tone * env;
                    }
                }
                b[i] = sum * smoothWindow(t, dur, 0.005f, 0.08f);
            }
            storeNormalizedI16(b, sfxBanks[(size_t)SfxId::Fanfare], 0.85f);
        }

        // 11-13. Tactical 3-Beat Pre-Match Chimes ("READY... SET... DEFEND!")
        const float beatFreqs[3] = { 440.0f, 554.37f, 659.25f };
        const SfxId beatIds[3] = { SfxId::ReadyBeat0, SfxId::ReadyBeat1, SfxId::ReadyBeat2 };
        for (int s = 0; s < 3; s++) {
            float dur = (s == 2) ? 0.55f : 0.28f;
            int n = (int)(sr * dur);
            b.assign(n, 0.0f);
            float fBase = beatFreqs[s];
            for (int i = 0; i < n; i++) {
                float t = (float)i / sr;
                float env = smoothWindow(t, dur, 0.006f, 0.10f) * std::exp(-t * (s == 2 ? 4.2f : 7.5f));
                float tone = 0.65f * std::sin(2.0f * PI * fBase * t)
                           + 0.25f * std::sin(2.0f * PI * (fBase * 1.5f) * t);
                if (s == 2) {
                    tone += 0.35f * std::sin(2.0f * PI * (fBase * 2.0f) * t);
                }
                b[i] = tone * env;
            }
            storeNormalizedI16(b, sfxBanks[(size_t)beatIds[s]], 0.88f);
        }

        // 14. UI Button Hover Tick (Soft 32ms Japanese Marimba / Crystal Tap)
        {
            const float dur = 0.036f;
            int n = (int)(sr * dur);
            b.assign(n, 0.0f);
            for (int i = 0; i < n; i++) {
                float t = (float)i / sr;
                float env = smoothWindow(t, dur, 0.002f, 0.018f) * std::exp(-t * 95.0f);
                float tone = 0.65f * std::sin(2.0f * PI * 987.77f * t) + 0.35f * std::sin(2.0f * PI * 1479.98f * t);
                b[i] = tone * env;
            }
            storeNormalizedI16(b, sfxBanks[(size_t)SfxId::Hover], 0.38f);
        }

        // 15. UI Button Click Confirm (Crisp 55ms Crystal-Wood Tactile Chime)
        {
            const float dur = 0.062f;
            int n = (int)(sr * dur);
            b.assign(n, 0.0f);
            for (int i = 0; i < n; i++) {
                float t = (float)i / sr;
                float env = smoothWindow(t, dur, 0.002f, 0.025f) * std::exp(-t * 58.0f);
                float tone = 0.55f * std::sin(2.0f * PI * 783.99f * t)
                           + 0.35f * std::sin(2.0f * PI * 1174.66f * t)
                           + 0.20f * std::sin(2.0f * PI * 1567.98f * t);
                b[i] = tone * env;
            }
            storeNormalizedI16(b, sfxBanks[(size_t)SfxId::UiClick], 0.58f);
        }

        // 16-21. Procedural Non-Human Character Voice Synth (Formant Filter Bank + Chrono Chime)
        // 100% mathematically generated synthetic Vocaloid/automaton soprano (zero human/actor samples).
        {
            struct SynthSyl {
                float start;
                float dur;
                float f0Start;
                float f0End;
                float f1, f2, f3;
                float chimeFreq;
                float amp;
            };
            auto synthFormantPhrase = [&](const SynthSyl* syls, int nSyl, float totalDur, SfxId id, float normPeak) {
                int n = (int)(sr * totalDur);
                b.assign(n, 0.0f);
                for (int s = 0; s < nSyl; ++s) {
                    const SynthSyl& sy = syls[s];
                    int i0 = std::max(0, (int)(sy.start * sr));
                    int i1 = std::min(n, (int)((sy.start + sy.dur) * sr));
                    float phase = 0.0f;
                    // Three 2-pole resonant bandpass formant states
                    float y1_1 = 0.0f, y2_1 = 0.0f;
                    float y1_2 = 0.0f, y2_2 = 0.0f;
                    float y1_3 = 0.0f, y2_3 = 0.0f;
                    auto bpCoefs = [&](float fHz, float bwHz, float& a1, float& a2, float& gain) {
                        float r = std::exp(-PI * bwHz / sr);
                        float w = 2.0f * PI * std::min(fHz, sr * 0.42f) / sr;
                        a1 = -2.0f * r * std::cos(w);
                        a2 = r * r;
                        gain = 1.0f - r;
                    };
                    float a11, a21, g1, a12, a22, g2, a13, a23, g3;
                    bpCoefs(sy.f1, 78.0f,  a11, a21, g1);
                    bpCoefs(sy.f2, 110.0f, a12, a22, g2);
                    bpCoefs(sy.f3, 160.0f, a13, a23, g3);
                    for (int i = i0; i < i1; ++i) {
                        float dt = (float)(i - i0) / sr;
                        float u = dt / std::max(0.01f, sy.dur);
                        float vib = 1.0f + 0.016f * std::sin(2.0f * PI * 6.4f * dt);
                        float f0 = (sy.f0Start + (sy.f0End - sy.f0Start) * (u * u * (3.0f - 2.0f * u))) * vib;
                        phase += f0 / sr;
                        if (phase >= 1.0f) phase -= 1.0f;
                        // Rich synthetic glottal pulse (bandlimited harmonic impulse + gentle air hiss)
                        float p2 = 2.0f * PI * phase;
                        float glot = 0.0f;
                        for (int h = 1; h <= 9; ++h) {
                            glot += std::sin(p2 * (float)h) / std::pow((float)h, 0.72f);
                        }
                        if (dt < 0.028f) {
                            glot += nextWhite() * 0.72f * (1.0f - dt / 0.028f);
                        }
                        float out1 = g1 * glot - a11 * y1_1 - a21 * y2_1; y2_1 = y1_1; y1_1 = out1;
                        float out2 = g2 * glot - a12 * y1_2 - a22 * y2_2; y2_2 = y1_2; y1_2 = out2;
                        float out3 = g3 * glot - a13 * y1_3 - a23 * y2_3; y2_3 = y1_3; y1_3 = out3;
                        float vocal = out1 * 1.15f + out2 * 0.78f + out3 * 0.34f;
                        // Signature non-human crystal-automaton bell overtone
                        float chime = (sy.chimeFreq > 1.0f)
                            ? (0.12f * std::sin(2.0f * PI * sy.chimeFreq * dt) * std::exp(-dt * 12.0f))
                            : 0.0f;
                        float env = smoothWindow(dt, sy.dur, 0.014f, 0.042f);
                        b[i] += (vocal * 0.88f + chime) * env * sy.amp;
                    }
                }
                storeNormalizedI16(b, sfxBanks[(size_t)id], normPeak);
            };

            // Fall / trip exclamation: "Kyaa-hwa!" (surprised pitch drop)
            const SynthSyl fallPhrase[] = {
                { 0.00f, 0.24f, 540.0f, 415.0f, 760.0f, 1980.0f, 3050.0f, 1320.0f, 0.95f },
                { 0.22f, 0.26f, 495.0f, 345.0f, 790.0f, 1340.0f, 2850.0f,  980.0f, 0.85f }
            };
            synthFormantPhrase(fallPhrase, 2, 0.52f, SfxId::VoiceFall, 0.84f);

            // Carrot munching + happy chirp: "Mogu-mogu~ pyon!"
            const SynthSyl carrotPhrase[] = {
                { 0.00f, 0.14f, 440.0f, 490.0f, 540.0f,  980.0f, 2650.0f, 1180.0f, 0.80f },
                { 0.16f, 0.15f, 465.0f, 520.0f, 560.0f, 1020.0f, 2700.0f, 1320.0f, 0.85f },
                { 0.34f, 0.18f, 510.0f, 595.0f, 740.0f, 1460.0f, 2950.0f, 1568.0f, 0.90f }
            };
            synthFormantPhrase(carrotPhrase, 3, 0.54f, SfxId::VoiceCarrot, 0.78f);

            // Bunny-Jester playful giggle: "E-he-he!"
            const SynthSyl gigglePhrase[] = {
                { 0.00f, 0.12f, 470.0f, 535.0f, 520.0f, 2120.0f, 2980.0f, 1396.0f, 0.82f },
                { 0.13f, 0.12f, 505.0f, 565.0f, 540.0f, 2180.0f, 3020.0f, 1568.0f, 0.88f },
                { 0.26f, 0.17f, 530.0f, 615.0f, 720.0f, 1520.0f, 2920.0f, 1760.0f, 0.92f }
            };
            synthFormantPhrase(gigglePhrase, 3, 0.45f, SfxId::VoiceGiggle, 0.78f);

            // Skill [1] Chrono Rift: "Chro-no Rift!"
            const SynthSyl sk1Phrase[] = {
                { 0.00f, 0.16f, 430.0f, 480.0f, 560.0f, 1040.0f, 2680.0f, 1175.0f, 0.90f },
                { 0.15f, 0.15f, 490.0f, 545.0f, 580.0f, 1120.0f, 2760.0f, 1480.0f, 0.92f },
                { 0.29f, 0.22f, 560.0f, 590.0f, 390.0f, 2340.0f, 3150.0f, 1760.0f, 0.96f }
            };
            synthFormantPhrase(sk1Phrase, 3, 0.53f, SfxId::VoiceSkill1, 0.86f);

            // Skill [2] Time Stop: "Ti-me Sto-ppu!"
            const SynthSyl sk2Phrase[] = {
                { 0.00f, 0.18f, 470.0f, 525.0f, 720.0f, 1560.0f, 2950.0f, 1318.0f, 0.90f },
                { 0.17f, 0.16f, 525.0f, 495.0f, 540.0f, 2080.0f, 3000.0f, 1568.0f, 0.88f },
                { 0.34f, 0.25f, 540.0f, 615.0f, 400.0f,  980.0f, 2620.0f, 1975.0f, 0.98f }
            };
            synthFormantPhrase(sk2Phrase, 3, 0.61f, SfxId::VoiceSkill2, 0.86f);

            // Skill [3] Paradox Horizon: "Pa-ra-do-xxu!"
            const SynthSyl sk3Phrase[] = {
                { 0.00f, 0.14f, 445.0f, 500.0f, 780.0f, 1380.0f, 2860.0f, 1318.0f, 0.92f },
                { 0.13f, 0.14f, 505.0f, 550.0f, 760.0f, 1420.0f, 2900.0f, 1568.0f, 0.94f },
                { 0.26f, 0.16f, 555.0f, 600.0f, 560.0f, 1020.0f, 2700.0f, 1760.0f, 0.96f },
                { 0.41f, 0.25f, 610.0f, 675.0f, 385.0f, 1080.0f, 2840.0f, 2093.0f, 1.00f }
            };
            synthFormantPhrase(sk3Phrase, 4, 0.68f, SfxId::VoiceSkill3, 0.88f);
        }

        // Load real studio-quality Japanese neural voice WAVs over procedural fallback
        {
            auto loadVoiceWav = [&](const char* path, SfxId id) {
                BgmTrack tr;
                if (!loadWavTrack(path, tr) || tr.pcmData.empty()) return false;
                auto& dst = sfxBanks[(size_t)id];
                if (tr.sampleRate == (uint32_t)SFX_SAMPLE_RATE) {
                    dst = std::move(tr.pcmData);
                } else {
                    double ratio = (double)tr.sampleRate / (double)SFX_SAMPLE_RATE;
                    size_t outN = (size_t)std::max(1.0, (double)tr.pcmData.size() / ratio);
                    dst.resize(outN);
                    for (size_t i = 0; i < outN; ++i) {
                        double sp = (double)i * ratio;
                        size_t i0 = std::min((size_t)sp, tr.pcmData.size() - 1);
                        size_t i1 = std::min(i0 + 1, tr.pcmData.size() - 1);
                        double frac = sp - (double)i0;
                        double v = (double)tr.pcmData[i0] * (1.0 - frac) + (double)tr.pcmData[i1] * frac;
                        dst[i] = (int16_t)std::clamp((int)std::lround(v), -32767, 32767);
                    }
                }
                return !dst.empty();
            };
            loadVoiceWav("assets/voices/nene_fall.wav",    SfxId::VoiceFall);
            loadVoiceWav("assets/voices/nene_carrot.wav",  SfxId::VoiceCarrot);
            loadVoiceWav("assets/voices/nene_giggle.wav",  SfxId::VoiceGiggle);
            loadVoiceWav("assets/voices/nene_juggle.wav",  SfxId::VoiceJuggle);
            loadVoiceWav("assets/voices/nene_balance.wav", SfxId::VoiceBalance);
            loadVoiceWav("assets/voices/nene_portal.wav",  SfxId::VoicePortal);
            loadVoiceWav("assets/voices/nene_skill1.wav",  SfxId::VoiceSkill1);
            loadVoiceWav("assets/voices/nene_skill2.wav",  SfxId::VoiceSkill2);
            loadVoiceWav("assets/voices/nene_skill3.wav",  SfxId::VoiceSkill3);
            loadVoiceWav("assets/voices/xuanyu_intro.wav", SfxId::VoiceXuanYuIntro);
            loadVoiceWav("assets/voices/vlad_intro.wav",   SfxId::VoiceVladIntro);
            loadVoiceWav("assets/voices/vlad_phase2.wav",  SfxId::VoiceVladPhase2);
        }
    }

public:
    ~SoundSynthesizer() {
        if (initThread.joinable()) initThread.join();
        stopAllSfx();
        shutdownWaveOutMixer();
    }

    void init(bool buildBgmImmediately = true) {
        if (buildBgmImmediately) {
            if (initThread.joinable()) initThread.join();
            synthesizeSfxBanks();
            ensureMedievalSoundtracks("", 3);
            initWaveOutMixer();
            initProgressStage.store(4, std::memory_order_release);
        } else {
            initAsync();
        }
    }

    void initAsync() {
        if (initThread.joinable()) initThread.join();
        initProgressStage.store(0, std::memory_order_release);
        initThread = std::thread([this]() {
            synthesizeSfxBanks();
            initProgressStage.store(1, std::memory_order_release);
            initWaveOutMixer();
            initProgressStage.store(2, std::memory_order_release);
            ensureMedievalSoundtracks("", 1);
            initProgressStage.store(3, std::memory_order_release);
            ensureMedievalSoundtracks("", 2);
            initProgressStage.store(4, std::memory_order_release);
        });
    }

    int getAsyncInitStage() const {
        return initProgressStage.load(std::memory_order_acquire);
    }

    void initBgmTrack(int trackMask = 3) {
        ensureMedievalSoundtracks("", trackMask);
    }

    // Smoothly halts all active SFX voices (fade < 4ms, zero pops) on stage/screen exits & pauses
    void stopAllSfx() {
        std::lock_guard<std::mutex> lock(sfxMutex);
        for (auto& v : activeVoices) {
            if (!v.fadingOut) {
                v.fadingOut = true;
                v.fadeTotal = 160;
                v.fadeRemaining = 160;
            }
        }
        lastTriggerMs.fill(0);
    }

    void playBgmMenu() {
        std::lock_guard<std::mutex> lock(sfxMutex);
        bgmPaused = isMuted.load(std::memory_order_relaxed);
        if (currentBgmMode == 1) return;
        currentBgmMode = 1;
        bgmSampleCursor = 0.0;
        bgmFadeEnv = 0.0f;
        cachedBlockIdx = 0xFFFFFFFFu;
    }

    void playBgmBattle() {
        std::lock_guard<std::mutex> lock(sfxMutex);
        bgmPaused = isMuted.load(std::memory_order_relaxed);
        if (currentBgmMode == 2) return;
        currentBgmMode = 2;
        bgmSampleCursor = 0.0;
        bgmFadeEnv = 0.0f;
        cachedBlockIdx = 0xFFFFFFFFu;
    }

    void stopBgm() {
        std::lock_guard<std::mutex> lock(sfxMutex);
        bgmPaused = true;
        bgmFadeEnv = 0.0f;
    }

    void toggleMute() {
        bool muted = !isMuted.load(std::memory_order_relaxed);
        isMuted.store(muted, std::memory_order_relaxed);
        if (muted) {
            stopAllSfx();
            stopBgm();
        } else {
            std::lock_guard<std::mutex> lock(sfxMutex);
            bgmPaused = false;
            bgmFadeEnv = 0.0f;
        }
    }

    void setVolumes(float master, float bgm, float sfx) {
        masterVolume.store(std::clamp(master, 0.0f, 1.0f), std::memory_order_relaxed);
        bgmVolume.store(std::clamp(bgm, 0.0f, 1.0f), std::memory_order_relaxed);
        sfxVolume.store(std::clamp(sfx, 0.0f, 1.0f), std::memory_order_relaxed);
        applyBgmVolumes();
    }

    float getMasterVolume() const { return masterVolume.load(std::memory_order_relaxed); }
    float getBgmVolume() const { return bgmVolume.load(std::memory_order_relaxed); }
    float getSfxVolume() const { return sfxVolume.load(std::memory_order_relaxed); }
    bool getIsMuted() const { return isMuted.load(std::memory_order_relaxed); }

    void playWarHorn()    { triggerSfx(SfxId::WarHorn,    750, 1, 4, 0.90f); }
    void playSwordSlash() { triggerSfx(SfxId::SwordSlash,  95, 2, 1, 0.72f); }
    void playExplosion()  { triggerSfx(SfxId::Explosion,  150, 2, 3, 0.88f); }
    void playGold()       { triggerSfx(SfxId::Gold,       135, 2, 2, 0.70f); }
    void playMagic()      { triggerSfx(SfxId::Magic,      115, 2, 2, 0.72f); }
    void playPickaxe()    { triggerSfx(SfxId::Pickaxe,    115, 2, 1, 0.65f); }
    void playChip()       { triggerSfx(SfxId::Chip,        50, 2, 2, 0.75f); }
    void playCard()       { triggerSfx(SfxId::Card,        55, 2, 2, 0.75f); }
    void playDice()       { triggerSfx(SfxId::Dice,       100, 1, 3, 0.82f); }
    void playFanfare()    { triggerSfx(SfxId::Fanfare,    450, 1, 5, 0.92f); }
    void playHover()      { triggerSfx(SfxId::Hover,       42, 1, 1, 0.36f); }
    void playUiClick()    { triggerSfx(SfxId::UiClick,     45, 2, 2, 0.60f); }
    void playReadyBeat(int step) {
        if (step <= 0)      triggerSfx(SfxId::ReadyBeat0, 120, 1, 5, 0.90f);
        else if (step == 1) triggerSfx(SfxId::ReadyBeat1, 120, 1, 5, 0.92f);
        else                triggerSfx(SfxId::ReadyBeat2, 120, 1, 5, 0.95f);
    }
    void playChronoVoiceFall()    { triggerSfx(SfxId::VoiceFall,        650, 1, 5, 0.96f); }
    void playChronoVoiceCarrot()  { triggerSfx(SfxId::VoiceCarrot,      900, 1, 4, 0.92f); }
    void playChronoVoiceGiggle()  { triggerSfx(SfxId::VoiceGiggle,      900, 1, 4, 0.92f); }
    void playChronoVoiceJuggle()  { triggerSfx(SfxId::VoiceJuggle,      900, 1, 4, 0.92f); }
    void playChronoVoiceBalance() { triggerSfx(SfxId::VoiceBalance,     900, 1, 4, 0.92f); }
    void playChronoVoicePortal()  { triggerSfx(SfxId::VoicePortal,      900, 1, 4, 0.92f); }
    void playXuanYuVoiceIntro()   { triggerSfx(SfxId::VoiceXuanYuIntro, 900, 1, 5, 0.95f); }
    void playVladVoiceIntro()     { triggerSfx(SfxId::VoiceVladIntro,   900, 1, 5, 0.95f); }
    void playVladVoicePhase2()    { triggerSfx(SfxId::VoiceVladPhase2,  900, 1, 5, 0.98f); }
    void playChronoVoiceSkill(int slot) {
        if (slot == 0)      triggerSfx(SfxId::VoiceSkill1, 350, 1, 5, 0.96f);
        else if (slot == 1) triggerSfx(SfxId::VoiceSkill2, 350, 1, 5, 0.96f);
        else                triggerSfx(SfxId::VoiceSkill3, 350, 1, 5, 0.98f);
    }
};

} // namespace MedievalTD
