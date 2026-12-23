#include "f4_common.h"
#include "Setting.h"

// src: PC_PDB_2019 0x1401416e0
// Shared/FormComponents/BGSKeywordForm.cpp

class BGSKeyword;

class BaseFormComponent
{
public:
    void* pVftable; // 0x00
};

class IKeywordFormBase
{
public:
    void* pVftable; // 0x08
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    void AddKeyword(BGSKeyword* apKeyword);

    BGSKeyword** pKeywordsA;    // 0x10
    unsigned int uiNumKeywords; // 0x18
};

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

class MemoryContext
{
public:
    MemoryContext(unsigned int auiContext) : m_uiPrevious(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~MemoryContext() { DAT_146a8c9c0 = m_uiPrevious; }

private:
    unsigned int m_uiPrevious;
};

void BGSKeywordForm::AddKeyword(BGSKeyword* apKeyword)
{
    MemoryContext context(98);

    if (!apKeyword)
        return;

    bool bFound = false;
    for (unsigned int i = 0; i < uiNumKeywords && !bFound; ++i)
        bFound = pKeywordsA[i] == apKeyword;

    if (bFound)
        return;

    BGSKeyword** pNewKeywords = new BGSKeyword*[uiNumKeywords + 1];
    for (unsigned int i = 0; i < uiNumKeywords; ++i)
        pNewKeywords[i] = pKeywordsA[i];
    pNewKeywords[uiNumKeywords] = apKeyword;

    delete[] pKeywordsA;
    ++uiNumKeywords;
    pKeywordsA = pNewKeywords;
}
