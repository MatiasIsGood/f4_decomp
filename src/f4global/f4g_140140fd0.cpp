#include "f4_common.h"

// src: PC_PDB_2019 0x140140fd0
// Shared/FormComponents/BGSKeywordForm.cpp

class BGSKeyword;

class BaseFormComponent
{
public:
    virtual void v00();
    virtual void v02();
    virtual void v04();
    virtual void v06();
    virtual void v08();
};

class IKeywordFormBase
{
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const void* apInstanceData) const = 0;
    virtual void AddKeyword(BGSKeyword* apKeyword) = 0;
    virtual void RemoveKeyword(BGSKeyword* apKeyword) = 0;
    virtual void RemoveAllKeywords() = 0;
    virtual void CollectAllKeywords(void* apKeywords, const void* apInstanceData) const = 0;
    virtual const BGSKeyword* GetKeywordAt(unsigned int auiIndex) const = 0;
    virtual unsigned int GetKeywordCount() const = 0;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);

    void ClearAllKeywords();

    BGSKeyword** pKeywordsA;    // 0x10
    unsigned int uiNumKeywords; // 0x18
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

void BGSKeywordForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    BGSKeywordForm* pCopy = dynamic_cast<BGSKeywordForm*>(apCopyFC);
    if (!pCopy)
        return;

    ClearAllKeywords();

    uiNumKeywords = pCopy->uiNumKeywords;
    if (uiNumKeywords == 0)
        return;

    pKeywordsA = new BGSKeyword*[uiNumKeywords];

    for (unsigned int i = 0; i < uiNumKeywords; ++i)
        pKeywordsA[i] = pCopy->pKeywordsA[i];
}
