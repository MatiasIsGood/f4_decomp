#include "f4_common.h"

// src: PC_PDB_2019 0x140048b90
// Shared/FormComponents/BGSAttachParentArray.cpp

class TESForm;

extern "C"
{
    void FUN_141b0f450(char* apBuffer, unsigned int* apInitState);
    void* FUN_141b0efd0(char* apBuffer, unsigned long long auiSize, unsigned int auiAlign, bool abUnknown);
    void FUN_141b0f2e0(char* apBuffer, void* apData, bool abUnknown);
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

inline void* operator new[](size_t auiSize)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, auiSize, 0, false);
}

inline void operator delete[](void* apData)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, apData, false);
}

class BGSTypedKeywordValue
{
public:
    BGSTypedKeywordValue() : uiIndex(0xFFFF) {}

    unsigned short uiIndex; // 0x00
};

class BGSTypedKeywordValueArray
{
public:
    void Copy(BGSTypedKeywordValueArray const& arCopyFrom, TESForm* apOwner);

    BGSTypedKeywordValue* pArray; // 0x00
    unsigned int uiSize;          // 0x08
};

void BGSTypedKeywordValueArray::Copy(BGSTypedKeywordValueArray const& arCopyFrom, TESForm* apOwner)
{
    delete[] pArray;
    pArray = 0;
    uiSize = 0;

    uiSize = arCopyFrom.uiSize;
    pArray = new BGSTypedKeywordValue[uiSize];
    for (unsigned int i = 0; i < uiSize; ++i)
        pArray[i] = arCopyFrom.pArray[i];
}
