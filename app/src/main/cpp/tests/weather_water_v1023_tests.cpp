// v1023 WTHR/CLMT/water decode and climate transition tests.

#include "weather_water_v1023_tests.h"

#include "../assets/esm_reader.h"
#include "../engine/sky_weather_system.h"

#include <chrono>
#include <cmath>
#include <cstring>
#include <vector>

namespace {

constexpr uint32_t kFormSynthWeatherA = 0x00000010;
constexpr uint32_t kFormSynthWeatherB = 0x00000011;
constexpr uint32_t kFormSynthClimate = 0x00000020;
constexpr uint32_t kFormSynthEmptyClimate = 0x00000021;

constexpr uint32_t kFormClear = 0x00000100;
constexpr uint32_t kFormCloudy = 0x00000101;
constexpr uint32_t kFormRain = 0x00000102;
constexpr uint32_t kFormDefaultWeather = 0x0000015E;
constexpr uint32_t kFormTransitionClimate = 0x00000200;
constexpr uint32_t kFormEmptyClimate = 0x00000201;

void putU32(std::vector<uint8_t>& v, uint32_t x) {
    v.push_back(static_cast<uint8_t>(x & 0xFF));
    v.push_back(static_cast<uint8_t>((x >> 8) & 0xFF));
    v.push_back(static_cast<uint8_t>((x >> 16) & 0xFF));
    v.push_back(static_cast<uint8_t>((x >> 24) & 0xFF));
}

void putF32(std::vector<uint8_t>& v, float f) {
    uint32_t bits = 0;
    std::memcpy(&bits, &f, sizeof(bits));
    putU32(v, bits);
}

void putSub(std::vector<uint8_t>& v, const char* tag, const std::vector<uint8_t>& payload) {
    v.insert(v.end(), tag, tag + 4);
    v.push_back(static_cast<uint8_t>(payload.size() & 0xFF));
    v.push_back(static_cast<uint8_t>((payload.size() >> 8) & 0xFF));
    v.insert(v.end(), payload.begin(), payload.end());
}

void putRecord(std::vector<uint8_t>& v, const char* type, uint32_t formID,
               const std::vector<uint8_t>& payload) {
    v.insert(v.end(), type, type + 4);
    putU32(v, static_cast<uint32_t>(payload.size()));
    putU32(v, 0);
    putU32(v, formID);
    putU32(v, 0);
    v.insert(v.end(), payload.begin(), payload.end());
}

std::vector<uint8_t> edid(const char* name) {
    std::vector<uint8_t> p(name, name + std::strlen(name));
    p.push_back(0);
    return p;
}

std::vector<uint8_t> zstr(const char* name) {
    return edid(name);
}

void appendPut(std::vector<uint8_t>& dst, const std::vector<uint8_t>& src) {
    dst.insert(dst.end(), src.begin(), src.end());
}

std::vector<uint8_t> buildSyntheticEsm() {
    std::vector<uint8_t> body;

    // WTHR A: MODL/MODB/DNAM/CNAM/FNAM/HNAM/DATA(15)/SNAM.
    {
        std::vector<uint8_t> payload;
        putSub(payload, "EDID", edid("SynthClear"));
        putSub(payload, "CNAM", zstr("Sky\\CloudsClearLower.dds"));
        putSub(payload, "DNAM", zstr("Sky\\CloudsClearUpper.dds"));
        putSub(payload, "MODL", zstr("Sky\\RainLight.NIF"));
        std::vector<uint8_t> modb;
        putF32(modb, 2.5f);
        putSub(payload, "MODB", modb);
        std::vector<uint8_t> fnam;
        putF32(fnam, 100.0f);
        putF32(fnam, 200.0f);
        putF32(fnam, 300.0f);
        putF32(fnam, 400.0f);
        putSub(payload, "FNAM", fnam);
        std::vector<uint8_t> data = {25, 42, 19, 173, 167, 128, 203, 52,
                                     205, 50, 188, 4, 236, 240, 253};
        putSub(payload, "DATA", data);
        std::vector<uint8_t> snam;
        putU32(snam, 0x00067748);
        putU32(snam, 2);
        putSub(payload, "SNAM", snam);
        putRecord(body, "WTHR", kFormSynthWeatherA, payload);
    }

    // WTHR B: legacy 12-byte DATA -> lightningColor filled with 0xFF, no MODL.
    {
        std::vector<uint8_t> payload;
        putSub(payload, "EDID", edid("SynthOld"));
        std::vector<uint8_t> data(12, 0);
        data[0] = 8;
        data[3] = 230;
        putSub(payload, "DATA", data);
        putRecord(body, "WTHR", kFormSynthWeatherB, payload);
    }

    // CLMT: WLST 2 entries + FNAM/GNAM/MODL/MODB(unused)/TNAM.
    {
        std::vector<uint8_t> payload;
        putSub(payload, "EDID", edid("SynthClimate"));
        std::vector<uint8_t> wlst;
        putU32(wlst, kFormTransitionClimate + 1);
        putU32(wlst, 25);
        putU32(wlst, kFormTransitionClimate + 2);
        putU32(wlst, 75);
        putSub(payload, "WLST", wlst);
        putSub(payload, "FNAM", zstr("Sky\\Sun.dds"));
        putSub(payload, "GNAM", zstr("Sky\\SunGlare.dds"));
        putSub(payload, "MODL", zstr("Sky\\Stars.nif"));
        std::vector<uint8_t> modb;
        putF32(modb, 9.5f);  // CRMT MODB is ignored by the loader
        putSub(payload, "MODB", modb);
        std::vector<uint8_t> tnam = {1, 2, 3, 4, 174, 0xC3};
        putSub(payload, "TNAM", tnam);
        putRecord(body, "CLMT", kFormSynthClimate, payload);
    }

    // CLMT with no WLST/FNAM/GNAM/MODL.
    {
        std::vector<uint8_t> payload;
        putSub(payload, "EDID", edid("SynthEmptyClimate"));
        std::vector<uint8_t> tnam = {0, 0, 0, 0, 0, 0};
        putSub(payload, "TNAM", tnam);
        putRecord(body, "CLMT", kFormSynthEmptyClimate, payload);
    }

    std::vector<uint8_t> records;
    appendPut(records, body);

    // Preserve grouping: each record type is wrapped in its own top-level GRUP.
    std::vector<uint8_t> out;
    putRecord(out, "TES4", 0, {});
    auto addGroup = [&](const char* label, size_t start, size_t end) {
        const uint32_t size = static_cast<uint32_t>(20 + (end - start));
        out.insert(out.end(), {'G', 'R', 'U', 'P'});
        putU32(out, size);
        out.insert(out.end(), label, label + 4);
        putU32(out, 0);
        out.push_back(0);
        out.push_back(0);
        out.push_back(0);
        out.push_back(0);
        out.insert(out.end(), records.begin() + start, records.begin() + end);
    };
    // Find record boundaries manually: body contains WTHR pair then CLMT pair.
    size_t wthrEnd = 0;
    {
        size_t pos = 0;
        int seen = 0;
        while (pos + 20 <= records.size() && seen < 2) {
            const uint32_t sz = static_cast<uint32_t>(records[pos + 4]) |
                                (static_cast<uint32_t>(records[pos + 5]) << 8) |
                                (static_cast<uint32_t>(records[pos + 6]) << 16) |
                                (static_cast<uint32_t>(records[pos + 7]) << 24);
            pos += 20 + sz;
            seen++;
        }
        wthrEnd = pos;
    }
    addGroup("WTHR", 0, wthrEnd);
    addGroup("CLMT", wthrEnd, records.size());
    return out;
}

oblivion::WeatherData makeWeather(uint32_t formID, const char* editorID,
                                  uint8_t transDelta, uint32_t upperDay) {
    oblivion::WeatherData w;
    w.formID = formID;
    w.editorID = editorID;
    w.transDelta = transDelta;
    for (int s = 0; s < 4; ++s) {
        w.nam0[oblivion::NAM0_FIELD_SKY_UPPER].slot[s] = upperDay;
        w.nam0[oblivion::NAM0_FIELD_FOG].slot[s] = upperDay;
        w.nam0[oblivion::NAM0_FIELD_CLOUDS_UPPER].slot[s] = upperDay;
    }
    return w;
}

oblivion::ClimateData makeTransitionClimate() {
    oblivion::ClimateData c;
    c.formID = kFormTransitionClimate;
    c.editorID = "SynthTransitionClimate";
    c.volatility = 255;  // threshold 1.0 hour
    c.sunTexturePath = "Sky\\Sun.dds";
    c.glareTexturePath = "Sky\\SunGlare.dds";
    c.starsModelPath = "Sky\\Stars.nif";
    oblivion::ClimateData::WeatherEntry e1;
    e1.weatherFormID = kFormClear;
    e1.chance = 25;
    oblivion::ClimateData::WeatherEntry e2;
    e2.weatherFormID = kFormCloudy;
    e2.chance = 25;
    oblivion::ClimateData::WeatherEntry e3;
    e3.weatherFormID = kFormRain;
    e3.chance = 50;
    c.weathers = {e1, e2, e3};
    return c;
}

bool near(float a, float b, float eps = 1e-3f) {
    return std::fabs(a - b) < eps;
}

}  // namespace

void WeatherWaterV1023Tests::record(const std::string& name, bool passed,
                                    const std::string& msg, float ms) {
    results.push_back({name, passed, msg, ms});
}

int WeatherWaterV1023Tests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) if (r.passed) n++;
    return n;
}

int WeatherWaterV1023Tests::getFailCount() const {
    int n = 0;
    for (const auto& r : results) if (!r.passed) n++;
    return n;
}

std::string WeatherWaterV1023Tests::getSummary() const {
    std::string out = "WeatherWaterV1023 Test Results\n"
                      "Total: " + std::to_string(results.size()) +
                      " | Pass: " + std::to_string(getPassCount()) +
                      " | Fail: " + std::to_string(getFailCount());
    for (const auto& r : results) {
        if (!r.passed) {
            out += "\nFAILED: " + r.testName;
            if (!r.message.empty()) out += " (" + r.message + ")";
        }
    }
    return out;
}

bool WeatherWaterV1023Tests::runAllTests() {
    results.clear();
    const auto t0 = std::chrono::high_resolution_clock::now();

    // ---- 1. Synthetic ESM decode -------------------------------------------
    {
        const std::vector<uint8_t> esm = buildSyntheticEsm();
        oblivion::ESMFile file;
        const bool parsed = file.parseFromMemory("synthetic_v1023.esm", esm.data(), esm.size());
        record("Synthetic ESM parses", parsed, parsed ? "ok" : "parse failed");

        const oblivion::WeatherData* wa = nullptr;
        const oblivion::WeatherData* wb = nullptr;
        for (const auto& w : file.getWeathers()) {
            if (w.formID == kFormSynthWeatherA) wa = &w;
            if (w.formID == kFormSynthWeatherB) wb = &w;
        }
        record("WTHR MODL/MODB/DNAM/CNAM/FNAM decode",
               wa && wa->precipitationModelPath == "Sky\\RainLight.NIF" &&
               near(wa->precipitationBoundRadius, 2.5f) &&
               wa->cloudTextureUpper == "Sky\\CloudsClearUpper.dds" &&
               wa->cloudTextureLower == "Sky\\CloudsClearLower.dds" &&
               near(wa->fogDayNear, 100.0f) && near(wa->fogNightFar, 400.0f) &&
               wa->transDelta == 173 && wa->lightningColor[0] == 236 &&
               wa->lightningColor[2] == 253 && wa->sounds.size() == 1 &&
               wa->sounds[0].formID == 0x00067748 && wa->sounds[0].type == 2,
               wa ? wa->precipitationModelPath : "missing");
        record("WTHR 12B DATA lightningColor=0xFF / empty MODL",
               wb && wb->precipitationModelPath.empty() &&
               near(wb->precipitationBoundRadius, 0.0f) &&
               wb->windSpeed == 8 && wb->transDelta == 230 &&
               wb->lightningColor[0] == 0xFF &&
               wb->lightningColor[1] == 0xFF &&
               wb->lightningColor[2] == 0xFF,
               wb ? std::to_string(wb->lightningColor[0]) : "missing");

        const oblivion::ClimateData* ca = nullptr;
        const oblivion::ClimateData* cb = nullptr;
        for (const auto& c : file.getClimates()) {
            if (c.formID == kFormSynthClimate) ca = &c;
            if (c.formID == kFormSynthEmptyClimate) cb = &c;
        }
        record("CLMT FNAM/GNAM/MODL/WLST/TNAM decode",
               ca && ca->sunTexturePath == "Sky\\Sun.dds" &&
               ca->glareTexturePath == "Sky\\SunGlare.dds" &&
               ca->starsModelPath == "Sky\\Stars.nif" &&
               ca->weathers.size() == 2 &&
               ca->weathers[0].weatherFormID == kFormTransitionClimate + 1 &&
               ca->weathers[0].chance == 25 &&
               ca->weathers[1].weatherFormID == kFormTransitionClimate + 2 &&
               ca->weathers[1].chance == 75 &&
               ca->volatility == 174 && ca->moons == 0xC3,
               ca ? ca->starsModelPath : "missing");
        record("CLMT empty FNAM/GNAM/MODL",
               cb && cb->weathers.empty() && cb->sunTexturePath.empty() &&
               cb->glareTexturePath.empty() && cb->starsModelPath.empty(),
               cb ? std::to_string(cb->weathers.size()) : "missing");
    }

    // ---- 2. Weighted selection (0x4EECE0) ----------------------------------
    {
        oblivion::ClimateData c;
        const int32_t chances[7] = {25, 25, 25, 10, 5, 5, 5};
        for (int i = 0; i < 7; ++i) {
            oblivion::ClimateData::WeatherEntry e;
            e.weatherFormID = 0x300 + static_cast<uint32_t>(i);
            e.chance = chances[i];
            c.weathers.push_back(e);
        }
        const uint32_t expected[13] = {
            0x300, 0x300, 0x301, 0x301, 0x302, 0x303,
            0x304, 0x305, 0x306, 0x300, 0x301, 0x302, 0x301};
        const uint32_t rolls[13] = {0, 24, 25, 49, 50, 75, 85, 90, 95, 100, 127, 52, 37};
        bool ok = true;
        std::string mismatch;
        for (int i = 0; i < 13; ++i) {
            const uint32_t got = engine::SkyWeatherSystem::pickWeatherFormID(c, rolls[i]);
            if (got != expected[i]) {
                ok = false;
                mismatch = "roll " + std::to_string(rolls[i]) + " -> " +
                           std::to_string(got) + " want " + std::to_string(expected[i]);
                break;
            }
        }
        record("WLST weighted pick boundaries (25/25/25/10/5/5/5)", ok,
               ok ? "13 boundary rolls match" : mismatch);

        oblivion::ClimateData empty;
        record("WLST empty/zero sum returns 0",
               engine::SkyWeatherSystem::pickWeatherFormID(empty, 0) == 0 &&
               engine::SkyWeatherSystem::pickWeatherFormID(empty, 123) == 0);
    }

    // ---- 3. Volatility threshold and progress formula ----------------------
    {
        record("Threshold volatility 0=23h 255=1h 128~11.96h 174~7.99h",
               near(engine::SkyWeatherSystem::selectionIntervalHours(0), 23.0f) &&
               near(engine::SkyWeatherSystem::selectionIntervalHours(255), 1.0f) &&
               near(engine::SkyWeatherSystem::selectionIntervalHours(128),
                    1.0f + 127.0f * 22.0f / 255.0f) &&
               near(engine::SkyWeatherSystem::selectionIntervalHours(174),
                    1.0f + 81.0f * 22.0f / 255.0f));
        record("Progress transDelta 0/173/255",
               near(engine::SkyWeatherSystem::transitionProgressHours(0.005f, 0), 0.5f) &&
               near(engine::SkyWeatherSystem::transitionProgressHours(0.495f, 255), 0.5f) &&
               near(engine::SkyWeatherSystem::transitionProgressHours(
                        0.5f * (0.01f + 173.0f / 255.0f * 0.98f), 173), 0.5f, 1e-2f));
        record("Accel progress (4+1)*(p-f4)+f4",
               near(engine::SkyWeatherSystem::applyAcceleration(0.25f, 0.0f), 1.25f) &&
               near(engine::SkyWeatherSystem::applyAcceleration(0.25f, 0.10f), 0.85f));
    }

    // ---- 4. Climate transition integration ---------------------------------
    {
        auto& sys = engine::SkyWeatherSystem::instance();
        sys.init();
        sys.setTimeScale(0.0f);
        sys.setGameTime(10.0f);

        std::vector<oblivion::WeatherData> weathers = {
            // Upper sky packed 0x00BBGGRR: clear blue, cloudy grey, rain dark.
            makeWeather(kFormClear, "SynthClear", 255, 0x00C04020),
            makeWeather(kFormCloudy, "SynthCloudy", 255, 0x00808080),
            makeWeather(kFormRain, "SynthRain", 255, 0x00404040),
            makeWeather(kFormDefaultWeather, "DefaultWeather", 255, 0x00505050),
        };
        std::vector<oblivion::ClimateData> climates = {
            makeTransitionClimate(),
        };
        {
            oblivion::ClimateData empty;
            empty.formID = kFormEmptyClimate;
            empty.editorID = "SynthEmptyClimate";
            empty.volatility = 255;
            climates.push_back(empty);
        }
        weathers[0].precipitationModelPath = "Sky\\RainLight.NIF";
        weathers[0].precipitationBoundRadius = 2.5f;
        sys.loadFromESM(weathers);
        sys.loadClimatesFromESM(climates);

        sys.setRollSource(0);
        const bool applied = sys.setClimate(kFormTransitionClimate);
        const float clearZenith = sys.getCurrentWeather().sky.zenith[2];
        record("setClimate applies initial weighted pick",
               applied && sys.isClimateActive() &&
               sys.getCurrentClimateFormID() == kFormTransitionClimate &&
               sys.getWeatherFormID() == kFormClear &&
               sys.getPreviousWeatherFormID() == 0 &&
               near(sys.getWeatherTransitionProgress(), 1.0f) &&
               sys.getCurrentWeatherType() == engine::WeatherType::CLEAR &&
               clearZenith > 0.70f,
               "weather=0x" + std::to_string(sys.getWeatherFormID()) +
                   " zenith=" + std::to_string(clearZenith));

        // Fixed roll 30 would pick Cloudy (slot [25..49]) if a reroll happened.
        sys.setRollSource(30);
        sys.setGameTime(10.5f);  // delta 0.5 <= threshold 1.0
        sys.update(0.0f);
        const bool heldBeforeThreshold =
            sys.getWeatherFormID() == kFormClear &&
            sys.getCandidateWeatherFormID() == kFormClear;
        record("Volatility threshold holds candidate before 1h",
               heldBeforeThreshold,
               "weather=0x" + std::to_string(sys.getWeatherFormID()) +
                   " candidate=0x" + std::to_string(sys.getCandidateWeatherFormID()));

        // Past the threshold: reroll picks Cloudy and starts the transition.
        sys.setGameTime(11.01f);
        sys.update(0.0f);
        const bool started =
            sys.getWeatherFormID() == kFormCloudy &&
            sys.getPreviousWeatherFormID() == kFormClear &&
            near(sys.getWeatherTransitionProgress(), 0.0f, 1e-3f);
        record("Reroll after threshold starts Clear->Cloudy",
               started,
               "weather=0x" + std::to_string(sys.getWeatherFormID()) +
                   " prev=0x" + std::to_string(sys.getPreviousWeatherFormID()) +
                   " p=" + std::to_string(sys.getWeatherTransitionProgress()));

        // Half of the 0.99h transition (transDelta 255).
        sys.setGameTime(11.505f);
        sys.update(0.0f);
        const float midProgress = sys.getWeatherTransitionProgress();
        const float midZenith = sys.getCurrentWeather().sky.zenith[2];
        const bool midOk = near(midProgress, 0.5f, 0.02f) &&
                           sys.getPreviousWeatherFormID() == kFormClear &&
                           midZenith < clearZenith - 0.05f &&
                           midZenith > (0x80 / 255.0f) + 0.05f;
        record("Transition progress half at 0.495h and blends sky",
               midOk,
               "p=" + std::to_string(midProgress) +
                   " zenith=" + std::to_string(midZenith));

        // Complete past 0.99h.
        sys.setGameTime(12.01f);
        sys.update(0.0f);
        const float endZenith = sys.getCurrentWeather().sky.zenith[2];
        const bool done =
            near(sys.getWeatherTransitionProgress(), 1.0f) &&
            sys.getPreviousWeatherFormID() == 0 &&
            sys.getWeatherFormID() == kFormCloudy &&
            sys.getCurrentWeatherType() == engine::WeatherType::CLOUDY &&
            endZenith < 0.60f;
        record("Transition completes past 0.99h and switches preset",
               done,
               "p=" + std::to_string(sys.getWeatherTransitionProgress()) +
                   " prev=0x" + std::to_string(sys.getPreviousWeatherFormID()) +
                   " zenith=" + std::to_string(endZenith));

        // Midnight wrap: last change 23.0 -> clock 0.5 is a 1.5h elapsed delta.
        sys.setGameTime(23.0f);
        sys.setRollSource(0);
        sys.setClimate(kFormTransitionClimate);
        sys.setRollSource(30);
        sys.setGameTime(0.5f);
        sys.update(0.0f);
        record("Midnight wrap counts 23.0->0.5 as 1.5h",
               sys.getWeatherFormID() == kFormCloudy &&
               sys.getPreviousWeatherFormID() == kFormClear &&
               near(sys.getWeatherTransitionProgress(), 0.0f, 1e-3f),
               "weather=0x" + std::to_string(sys.getWeatherFormID()) +
                   " prev=0x" + std::to_string(sys.getPreviousWeatherFormID()));

        // Empty climate -> DefaultWeather 0x0000015E.
        sys.setGameTime(10.0f);
        sys.setRollSource(0);
        const bool emptyApplied = sys.setClimate(kFormEmptyClimate);
        record("Empty climate resolves DefaultWeather 0x15E",
               emptyApplied && sys.getWeatherFormID() == kFormDefaultWeather &&
               sys.getPreviousWeatherFormID() == 0 &&
               near(sys.getWeatherTransitionProgress(), 1.0f),
               "weather=0x" + std::to_string(sys.getWeatherFormID()));

        // Forced override starts a transition, then completes.
        sys.setRollSource(0);
        sys.setClimate(kFormTransitionClimate);
        sys.setGameTime(10.0f);
        sys.setForcedWeather(kFormRain);
        sys.update(0.0f);
        const bool forcedStarted =
            sys.getWeatherFormID() == kFormRain &&
            sys.getPreviousWeatherFormID() == kFormClear;
        sys.setGameTime(11.0f);
        sys.update(0.0f);
        const bool forcedDone =
            sys.getWeatherFormID() == kFormRain &&
            sys.getPreviousWeatherFormID() == 0 &&
            near(sys.getWeatherTransitionProgress(), 1.0f);
        record("Forced override starts and completes transition",
               forcedStarted && forcedDone,
               "started=" + std::to_string(forcedStarted) +
                   " done=" + std::to_string(forcedDone));

        // Asset getters resolve MODL/MODB/GNAM/FNAM for the active state.
        sys.setForcedWeather(0);
        sys.setGameTime(10.0f);
        sys.setRollSource(0);
        sys.setClimate(kFormTransitionClimate);
        record("Active asset getters (WTHR MODL/MODB, CLMT FNAM/GNAM/MODL)",
               sys.getCurrentPrecipitationModelPath() == "Sky\\RainLight.NIF" &&
               near(sys.getCurrentPrecipitationBoundRadius(), 2.5f) &&
               sys.getActiveSunTexturePath() == "Sky\\Sun.dds" &&
               sys.getActiveGlareTexturePath() == "Sky\\SunGlare.dds" &&
               sys.getActiveStarsModelPath() == "Sky\\Stars.nif",
               "model=" + sys.getCurrentPrecipitationModelPath() +
                   " glare=" + sys.getActiveGlareTexturePath());
        sys.shutdown();
    }

    const auto t1 = std::chrono::high_resolution_clock::now();
    const float totalMs =
        std::chrono::duration<float, std::milli>(t1 - t0).count();
    if (!results.empty()) results.back().durationMs = totalMs;
    return getFailCount() == 0;
}
