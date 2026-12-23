// src/f4staging/f4blk_140c30000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x140c3f2c0
namespace f4m_140c3f2c0 {
struct BSFixedString_140c3f2c0
{
    void* data;
};

struct PipboyRadioController
{
    float fChaseStation;

    void SetRadioStation(float afStation, bool abTemporary);
};

struct RadioNode_140c3f2c0
{
    void* entries;
};

struct RadioEntry_140c3f2c0
{
    uint8_t pad00[0x40];
    void* graphHolder;
};

struct RadioHolderVtbl_140c3f2c0
{
    uint8_t pad00[0x508];
    RadioNode_140c3f2c0* (*getNode)(void* holder, bool flag);
};

struct RadioHolder_140c3f2c0
{
    RadioHolderVtbl_140c3f2c0** vtbl;
};

extern int DAT_145a69b28;
extern BSFixedString_140c3f2c0 DAT_145a69b20;
extern uint8_t DAT_142bd4090;
extern float DAT_142c48d60;
extern float DAT_143785f90;
extern RadioHolder_140c3f2c0* DAT_145aa4388;

extern "C" void FUN_141b41d40(BSFixedString_140c3f2c0* str, const char* text);
extern "C" void FUN_142936bcc(void* func);
extern "C" float FUN_140cc1a60();
extern "C" float FUN_14082faa0();
extern "C" float FUN_14082fa90();
extern "C" void FUN_140cc19d0(float freq, bool flag);
extern "C" bool FUN_14081d410(void* holder, const BSFixedString_140c3f2c0& name, float value);
extern "C" int FUN_1403f5f30(void* holder);
extern "C" void FUN_1412be2b0(const char* sound);

// src: PC_PDB_2019 0x140c3f2c0
void PipboyRadioController::SetRadioStation(float afStation, bool abTemporary)
{
    if ((DAT_145a69b28 & 1) == 0)
    {
        DAT_145a69b28 |= 1;
        FUN_141b41d40(&DAT_145a69b20, "fRadioTune");
        FUN_142936bcc(&DAT_142bd4090);
    }

    float current = FUN_140cc1a60();
    float maxFreq = FUN_14082faa0();
    float minFreq = FUN_14082fa90();

    float target = afStation;
    if (target > maxFreq)
        target = maxFreq;
    else if (target < minFreq)
        target = minFreq;

    if (current != target)
    {
        float currentPos = (FUN_14082faa0() - current) / (FUN_14082faa0() - FUN_14082fa90());
        float base = DAT_142c48d60;
        currentPos = base - currentPos;

        float weight = (FUN_14082faa0() - target) / (FUN_14082faa0() - FUN_14082fa90());
        weight = base - weight;

        FUN_140cc19d0(target, abTemporary);

        RadioHolder_140c3f2c0* holder = DAT_145aa4388;
        FUN_14081d410((uint8_t*)holder + 0x48, DAT_145a69b20, weight);
        RadioNode_140c3f2c0* node = ((RadioHolderVtbl_140c3f2c0*)DAT_145aa4388->vtbl)->getNode(DAT_145aa4388, true);
        if (node->entries != 0)
        {
            RadioHolder_140c3f2c0* holder2 = DAT_145aa4388;
            RadioNode_140c3f2c0* node2 = ((RadioHolderVtbl_140c3f2c0*)holder2->vtbl)->getNode(holder2, true);
            uint8_t* entriesBase = (uint8_t*)node2->entries;
            int index = FUN_1403f5f30(holder2);
            RadioEntry_140c3f2c0* entry = (RadioEntry_140c3f2c0*)(entriesBase + 0x10 + (int64_t)index * 0x58);
            if (entry != 0 && entry->graphHolder != 0)
                FUN_14081d410(entry->graphHolder, DAT_145a69b20, weight);
        }

        float step = DAT_143785f90;
        if (step != 0.0f)
        {
            float scale = base / step;
            if ((int)(scale * weight) != (int)(scale * currentPos))
                FUN_1412be2b0("UIPipBoyRadioStaticBurst");
        }
    }
}
}   // namespace f4m_140c3f2c0

// @f4 0x140c3f4b0
namespace f4m_140c3f4b0 {
extern float DAT_143785fa8;
extern float DAT_142c48d60;
extern float DAT_142c4b1f0;

namespace RadioManager
{
    float QCurrentPlayerFreq();
}

class PipboyRadioController
{
public:
    void SetRadioStation(float afFrequency, bool abChasing);
    void UpdateStationChase();

    float fChaseStation;    // 0x00
};

// src: PC_PDB_2019 0x140c3f4b0
void PipboyRadioController::UpdateStationChase()
{
    if (fChaseStation != FLT_MAX)
    {
        float cur = RadioManager::QCurrentPlayerFreq();
        float diff = cur - fChaseStation;
        diff = diff < 0.0f ? -diff : diff;
        float threshold = DAT_143785fa8;
        if (diff <= threshold)
        {
            cur = fChaseStation;
            fChaseStation = FLT_MAX;
        }
        else
        {
            float scale = fChaseStation > cur ? DAT_142c48d60 : DAT_142c4b1f0;
            cur += scale * threshold;
        }
        SetRadioStation(cur, fChaseStation != FLT_MAX);
    }
}
}   // namespace f4m_140c3f4b0
