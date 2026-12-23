// src/f4staging/f4blk_140570000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14057b8d0
namespace f4m_14057b8d0 {
class BGSKeyword;
class TESObjectREFR;
class TESQuest;
class BGSRefAlias;

template <uint32_t IndexBits, uint32_t GenerationBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(uint32_t auiBits) : iBits(auiBits) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    uint32_t iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
    BSPointerHandle(uint32_t auiBits) : H(auiBits) {}
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct LinkedRefEntry
{
    BGSKeyword* pKeyword;
    uint32_t uiAliasID;
};

struct LinkedRefArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    int32_t FindKeyword(const BGSKeyword* const& arKeyword) const
    {
        int32_t iResult = -1;
        for (uint32_t i = 0; i < size && iResult == -1; ++i)
        {
            if (arKeyword == static_cast<LinkedRefEntry*>(data)[i].pKeyword)
                iResult = static_cast<int32_t>(i);
        }
        return iResult;
    }
};

struct AliasLinkedRefNode
{
    const BGSRefAlias* pKey;
    LinkedRefArray* pValue;
    AliasLinkedRefNode* pNext;
};

struct AliasLinkedRefMap
{
    uint32_t uiReserved00;
    uint32_t uiReserved04;
    uint32_t uiReserved08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    AliasLinkedRefNode* pTerminator;
    uint64_t uiReserved20;
    AliasLinkedRefNode* pEntries;

    static size_t CalcHash(const BGSRefAlias* const& arKey)
    {
        return static_cast<size_t>(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(arKey) >> 3));
    }

    AliasLinkedRefNode* FindEntry(const BGSRefAlias* const& arKey) const
    {
        if (!pEntries)
            return 0;

        AliasLinkedRefNode* pEntry = &pEntries[CalcHash(arKey) & static_cast<size_t>(uiCapacity - 1)];
        AliasLinkedRefNode* pResult = 0;
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->pKey == arKey)
                {
                    pResult = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry != 0 && pEntry != pTerminator);
        }
        return pResult;
    }

    bool GetAt(const BGSRefAlias* const& arKey, LinkedRefArray*& arValue) const
    {
        AliasLinkedRefNode* pEntry = FindEntry(arKey);
        if (pEntry)
        {
            arValue = pEntry->pValue;
            return true;
        }
        return false;
    }
};

class TESQuest
{
public:
    ObjectRefHandle GetAliasedRef(uint32_t auiAliasID) const;
};

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    const char* pAliasName;
    TESQuest* pOwningQuest;
    uint32_t uiAliasID;
    uint32_t uiFlags;
};

class BGSRefAlias : public BGSBaseAlias
{
public:
    uint64_t uiFillTypeAndPad;
    uint64_t uiFillData0;
    uint64_t uiFillData1;
    uint64_t uiFillData2;
    void* pConditions;

    ObjectRefHandle GetLinkedRef(BGSKeyword* apKeyword) const;
};

extern uint32_t DAT_1438cce04;
extern AliasLinkedRefMap DAT_1437142e0;

// src: PC_PDB_2019 0x14057b8d0
ObjectRefHandle BGSRefAlias::GetLinkedRef(BGSKeyword* apKeyword) const
{
    ObjectRefHandle hResult(DAT_1438cce04);
    LinkedRefArray* pLinkedRefs = 0;
    if (DAT_1437142e0.GetAt(this, pLinkedRefs) && pLinkedRefs)
    {
        int32_t iFoundIndex = pLinkedRefs->FindKeyword(apKeyword);
        if (iFoundIndex != -1)
        {
            const LinkedRefEntry* pEntries = static_cast<const LinkedRefEntry*>(pLinkedRefs->data);
            TESQuest* pQuest = pOwningQuest;
            hResult = pQuest->GetAliasedRef(pEntries[static_cast<uint32_t>(iFoundIndex)].uiAliasID);
        }
    }
    return hResult;
}
}   // namespace f4m_14057b8d0
