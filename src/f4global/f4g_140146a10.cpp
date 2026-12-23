#include "f4_common.h"

// src: PC_PDB_2019 0x140146a10
// Shared/FormComponents/BGSPerkRankArray.cpp

class BGSPerk;

class BaseFormComponent
{
public:
    virtual void v00();
    virtual void v02();
    virtual void v04();
    virtual void v06();
    virtual void v08();
};

struct PerkRankData
{
    BGSPerk* pPerk;   // 0x00
    uint8_t rank;     // 0x08

    PerkRankData() : pPerk(0), rank(1) {}
};

class BGSPerkRankArray : public BaseFormComponent
{
protected:
    void ClearPerks(bool abUnk);

private:
    void AllocatePerkRankArray(unsigned int auiCount);

public:
    PerkRankData* pPerksA;     // 0x08
    unsigned int uiPerkCount;  // 0x10
};

extern "C"
{
    void FUN_141b0f450(char* cbuffer, unsigned int* fence);
    void* FUN_141b0efd0(char* cbuffer, unsigned long long size, unsigned int align, bool unk);
    extern uint32_t DAT_1438cce00;
    extern char DAT_1438cc980[];
}

inline void* operator new[](size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
}

void BGSPerkRankArray::AllocatePerkRankArray(unsigned int auiCount)
{
    if (pPerksA)
        ClearPerks(false);

    pPerksA = new PerkRankData[auiCount];
    uiPerkCount = auiCount;
}
