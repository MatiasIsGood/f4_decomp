// src/f4staging/f4blk_140640000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14064e530
namespace f4m_14064e530 {
struct Block64 {
    uint64_t q0, q1, q2, q3, q4, q5, q6, q7;
};

struct Block512 {
    Block64 b0, b1, b2, b3, b4, b5, b6, b7;
};

struct ClimateWeatherList {
    uint64_t unk00;
};

struct TESClimate {
    Block64 unk00;
    uint64_t unk40;
    uint64_t unk48;
    ClimateWeatherList weatherList;
};

struct TESWeather {
    Block512 unk000;
    Block512 unk200;
    Block512 unk400;
    Block512 unk600;
    Block512 unk800;
    Block64 unkA00;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint32_t unkA68;
    uint8_t unkA6C;
    uint8_t unkA6D;
    uint8_t unkA6E;
    uint8_t transDelta;
    uint32_t unkA70;
    uint8_t unkA74;
    uint8_t unkA75;
    uint8_t unkA76;
    uint8_t weatherFlags;
};

struct TESRegion {
    uint64_t unk00;
};

struct TESRegionListNode {
    TESRegion* region;
    TESRegionListNode* next;
};

struct TESRegionList {
    uint64_t vtbl;
    TESRegionListNode head;
};

struct PauseStateHolder {
    Block512 unk000;
    Block64 unk200;
    Block64 unk240;
    Block64 unk280;
    Block64 unk2C0;
    Block64 unk300;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint32_t bit0 : 1;
    uint32_t bit1 : 1;

    bool IsBit1() const {
        return bit1 != 0;
    }
};

struct RegionQueryHolder {
    Block64 unk00;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

struct DefaultRegionHolder {
    Block64 unk00;
    uint64_t unk40;
    TESRegion* defaultRegion;
};

struct DataHandlerHolder {
    Block512 unk000;
    Block512 unk200;
    Block512 unk400;
    Block512 unk600;
    Block512 unk800;
    Block512 unkA00;
    Block512 unkC00;
    Block64 unkE00;
    Block64 unkE40;
    Block64 unkE80;
    Block64 unkEC0;
    Block64 unkF00;
    uint64_t unkF40;
    uint64_t unkF48;
    TESRegionList* regionList;
};

struct Sky;

extern PauseStateHolder* DAT_145a73360;
extern RegionQueryHolder* DAT_145aa4288;
extern DefaultRegionHolder* DAT_1458d3300;
extern DataHandlerHolder* DAT_1458cf080;
extern float DAT_143718db0;
extern float DAT_143718dc8;
extern float DAT_143718de0;
extern bool DAT_143718f48;
extern bool DAT_1459db920;

extern TESWeather* FUN_140152c90(uint32_t formID);
extern void FUN_14028b790(TESRegion* region, TESWeather* weather);
extern TESWeather* FUN_14028b810(TESRegion* region);
extern bool FUN_14028b850(TESRegion* region, TESWeather* weather);
extern TESRegion* FUN_1403b5240(void* holder);
extern TESWeather* FUN_14048f660(ClimateWeatherList* list);
extern bool FUN_14048f7a0(ClimateWeatherList* list, TESWeather* weather);
extern void FUN_140646600(void* clouds);
extern void FUN_140648f80();
extern void FUN_140649a70(void* precipitation);
extern void FUN_140651d00(Sky* sky);
extern void FUN_140655ec0(Sky* sky);
extern float FUN_140656270(Sky* sky);
extern float FUN_140656300(Sky* sky);
extern float FUN_141b12ec0();

struct Sky {
    Block64 unk000;
    TESClimate* currentClimate;
    TESWeather* currentWeather;
    TESWeather* lastWeather;
    TESWeather* defaultWeather;
    TESWeather* overrideWeather;
    TESRegion* currentRegion;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    void* clouds;
    uint64_t unk090;
    uint64_t unk098;
    void* precipitation;
    Block512 unk0A8;
    Block64 unk2A8;
    Block64 unk2E8;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    float currentGameHour;
    float lastWeatherUpdate;
    float currentWeatherPct;
    uint32_t unk364;
    uint32_t unk368;
    uint32_t mode;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    float weatherPctSave;
    union {
        uint32_t flags;
        struct {
            uint32_t flag0 : 1;
            uint32_t flag1_2 : 2;
            uint32_t flag3 : 1;
            uint32_t flag4 : 1;
            uint32_t flag5_20 : 16;
            uint32_t flag21 : 1;
            uint32_t flag22 : 1;
            uint32_t flag23 : 1;
            uint32_t flag24 : 1;
        };
    };

    void FUN_14064e530();
};

void Sky::FUN_14064e530() {
    if (!currentClimate) {
        return;
    }

    if (overrideWeather) {
        float elapsed = currentGameHour + (currentGameHour < lastWeatherUpdate ? 24.0f : 0.0f) - lastWeatherUpdate;
        if (elapsed > FUN_140656270(this)) {
            flag21 = 1;
            overrideWeather = nullptr;
        }
    }

    bool shouldUpdate = (overrideWeather == nullptr);
    bool forceRegionUpdate = false;
    if (currentWeather && DAT_145a73360->IsBit1()) {
        shouldUpdate = false;
        forceRegionUpdate = true;
    }

    TESWeather* nextWeather = nullptr;
    if (shouldUpdate) {
        TESRegion* region = nullptr;
        if (DAT_145aa4288->unk58) {
            region = FUN_1403b5240(DAT_145aa4288->unk58);
        }
        if (!region) {
            region = DAT_1458d3300->defaultRegion;
        }

        bool hasCurrentWeather = !region || FUN_14028b850(region, currentWeather);

        TESRegion* oldRegion = currentRegion;
        if (oldRegion != region || !hasCurrentWeather || flag21) {
            if (region) {
                nextWeather = FUN_14028b810(region);
                if (currentWeather != nextWeather && hasCurrentWeather) {
                    if (FUN_141b12ec0() > FUN_140656300(this) / FUN_140656270(this)) {
                        nextWeather = currentWeather;
                    }
                }
            } else if (oldRegion) {
                if (currentWeather != defaultWeather && FUN_14048f7a0(&currentClimate->weatherList, currentWeather)) {
                    if (FUN_141b12ec0() > FUN_140656300(this) / FUN_140656270(this)) {
                        defaultWeather = currentWeather;
                    }
                }
                if (!defaultWeather) {
                    defaultWeather = FUN_14048f660(&currentClimate->weatherList);
                }
                if (!defaultWeather) {
                    defaultWeather = FUN_140152c90(0x15e);
                }
                nextWeather = defaultWeather;
            }
            currentRegion = region;
        } else if (FUN_140656300(this) > FUN_140656270(this)) {
            if (oldRegion) {
                nextWeather = FUN_14028b810(oldRegion);
            } else {
                defaultWeather = FUN_14048f660(&currentClimate->weatherList);
                if (!defaultWeather) {
                    defaultWeather = FUN_140152c90(0x15e);
                }
                nextWeather = defaultWeather;
            }
        } else if (!oldRegion) {
            if (!defaultWeather) {
                defaultWeather = FUN_14048f660(&currentClimate->weatherList);
            }
            if (!defaultWeather) {
                defaultWeather = FUN_140152c90(0x15e);
            }
            nextWeather = defaultWeather;
        }
    } else {
        nextWeather = overrideWeather;
    }

    if (!currentWeather && !nextWeather) {
        if (!defaultWeather) {
            defaultWeather = FUN_14048f660(&currentClimate->weatherList);
        }
        if (!defaultWeather) {
            defaultWeather = FUN_140152c90(0x15e);
        }
        nextWeather = defaultWeather;
    }

    bool notifyRegions = forceRegionUpdate;
    if (nextWeather && (!lastWeather || flag4) && nextWeather != currentWeather) {
        if (!(flags & 0x1000010u) && mode != 1 && mode != 2) {
            lastWeather = currentWeather;
        } else {
            lastWeather = nullptr;
            if (precipitation) {
                FUN_140649a70(precipitation);
            }
            if (clouds) {
                FUN_140646600(clouds);
            }
        }
        currentWeather = nextWeather;
        if (!DAT_145a73360->IsBit1()) {
            lastWeatherUpdate = currentGameHour;
        }
        flag0 = 1;
        flag22 = 0;
        notifyRegions = true;
    } else {
        flag0 = 0;
    }

    if (notifyRegions) {
        TESRegionList* list = DAT_1458cf080->regionList;
        if (list) {
            for (TESRegionListNode* node = &list->head; node && node->region; node = node->next) {
                FUN_14028b790(node->region, currentWeather);
            }
        }
    }

    if (!currentWeather) {
        currentWeatherPct = 0.0f;
    } else if (!lastWeather) {
        currentWeatherPct = 1.0f;
    } else {
        float elapsed = currentGameHour + (currentGameHour < lastWeatherUpdate ? 24.0f : 0.0f) - lastWeatherUpdate;
        float transDuration = (static_cast<float>(currentWeather->transDelta) / 255.0f) * (DAT_143718db0 - DAT_143718dc8) + DAT_143718dc8;
        currentWeatherPct = elapsed / transDuration;
    }

    if (flags & 8u) {
        currentWeatherPct = (currentWeatherPct - weatherPctSave) * (DAT_143718de0 + 1.0f) + weatherPctSave;
    }

    if (currentWeatherPct > 1.0f) {
        flags &= ~8u;
        lastWeather = nullptr;
        currentWeatherPct = 1.0f;
        weatherPctSave = 0.0f;
    }

    FUN_140655ec0(this);

    if (currentWeather && lastWeather) {
        flags |= 0x400000u;
    } else {
        flags &= ~0x400000u;
    }

    bool rainOcclusion = DAT_143718f48 && currentWeather && (currentWeather->weatherFlags & 0x40u);
    if (rainOcclusion != DAT_1459db920) {
        FUN_140648f80();
    }

    FUN_140651d00(this);
    flags &= ~0x1200010u;
}
}   // namespace f4m_14064e530
