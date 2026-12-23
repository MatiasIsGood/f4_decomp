#include "f4_common.h"
// addr: 0x140295fc0
// src: PC_PDB_2019 0x140295fc0
// src: public symbol name, PC_PDB_2019 0x140295fc0

// TESRegionObject
class TESRegionObject_140295fc0
{
public:
    virtual ~TESRegionObject_140295fc0();

    // Copy
    TESRegionObject_140295fc0* FUN_1402951e0(bool abCopyChildren, TESRegionObject_140295fc0* apParent) const;
};

// BSSimpleList<TESRegionObject*>
struct BSSimpleList_140295fc0
{
    TESRegionObject_140295fc0* m_item;
    BSSimpleList_140295fc0* m_pkNext;

    BSSimpleList_140295fc0()
    {
        m_item = 0;
        m_pkNext = 0;
    }
};

extern "C"
{
    void FUN_141b0f450(char* cbuffer, unsigned int* fence);
    void* FUN_141b0efd0(char* cbuffer, unsigned long long size, unsigned int align, bool unk);
    extern uint32_t DAT_1438cce00;
    extern char DAT_1438cc980[];
}

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
}

// TESRegionObjectList
class TESRegionObjectList : public BSSimpleList_140295fc0
{
public:
    TESRegionObjectList(bool abOwns)
        : bOwnsTESRegionObjectMemory(abOwns)
        , iCount(0)
    {
    }

    virtual ~TESRegionObjectList();

    // Copy
    TESRegionObjectList* FUN_140295fc0(TESRegionObjectList* apCopyInto);
    // Add
    bool FUN_140295ad0(TESRegionObject_140295fc0* apObject);

    bool bOwnsTESRegionObjectMemory;  // 0x18
    unsigned int iCount;              // 0x1C
};

TESRegionObjectList* TESRegionObjectList::FUN_140295fc0(TESRegionObjectList* apCopyInto)
{
    BSSimpleList_140295fc0* pNode = this ? static_cast<BSSimpleList_140295fc0*>(this) : 0;
    TESRegionObjectList* pList = apCopyInto;
    if (!pList)
        pList = new TESRegionObjectList(bOwnsTESRegionObjectMemory);
    for (; pNode && pNode->m_item; pNode = pNode->m_pkNext)
    {
        TESRegionObject_140295fc0* pObject = pNode->m_item;
        if (pList->bOwnsTESRegionObjectMemory)
        {
            TESRegionObject_140295fc0* pCopy = pObject->FUN_1402951e0(true, 0);
            if (!pList->FUN_140295ad0(pCopy) && pCopy)
                delete pCopy;
        }
        else
        {
            pList->FUN_140295ad0(pObject);
        }
    }
    return pList;
}
