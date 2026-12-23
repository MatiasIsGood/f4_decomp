// src/f4staging/f4blk_140260000_6_f5_mnipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <math.h>
#include <string.h>
#include <new>

// @f4 0x140266340
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140266340 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

// Adds one piece of debris to the cell's debris node: the cell's node is made (and attached under the cell's
// 3D) on first use, the debris model is cloned and placed at the given position and orientation, and the clone
// is handed to the debris node as a rigid body.

class NiCloningProcess;
class NiNode;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arOther.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
protected:
    T* Acquire(T* apObject) { if (apObject) apObject->IncRefCount(); return apObject; }
    void Release(T* apObject) { if (apObject) apObject->DecRefCount(); }
    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    // Q14: the scene-graph objects' heap form, aligned blocks from the memory manager
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0x10, true); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, true); }

    NiObject* Clone(NiCloningProcess& arCloning);
};

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), pCuller(0), uiFlags(0) {}
    float fTime;
    void* pCamera;
    void* pCuller;
    unsigned int uiFlags;
};

class NiAVObject : public NiObject
{
public:
    void Update(NiUpdateData& arData);

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t m_uFlags;
    uint64_t unk110;
    uint64_t unk118;
};

template <class TElement>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    TElement* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int auiChildren);

    NiAVObject* GetAt(unsigned int i) const { return m_kChildren.m_pBase[i]; }
    NiAVObject* GetAtChecked(unsigned int i) const
    {
        return i < m_kChildren.m_usSize ? GetAt(i) : 0;
    }

    NiTObjectArray<NiAVObject*> m_kChildren;
};

class NiQuaternion
{
public:
    void ToRotation(NiMatrix3& arRot) const;
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

namespace BSResource
{
enum ErrorCode
{
    RC_OK = 0
};
}

namespace BSModelDB
{
namespace DBTraits
{
struct ArgsType
{
    ArgsType() : uiLODFadeMult(1), bFaceGenModel(true), bLoadTextures(false), bAllowPostProcess(true),
        bPostProcess(true), bAllowLODModel(false), bAddToCache(true) {}
    uint64_t uiLODFadeMult;
    bool bFaceGenModel : 1;
    bool bLoadTextures : 1;
    bool bAllowPostProcess : 1;
    bool bPostProcess : 1;
    bool bAllowLODModel : 1;
    bool bAddToCache : 1;
};
}

BSResource::ErrorCode Demand(const char* apName, NiPointer<NiNode>& arspModel, const DBTraits::ArgsType& arArgs);
}

extern const char DAT_1436d8ca8[];
extern const char DAT_1436d8cac[];
extern unsigned int DAT_145c08ea0;
extern char DAT_1438488fc;
extern bool DAT_1436de290;
extern bool DAT_1436de2a8;

void FUN_140195230(void* apTable);
void FUN_1401952f0(void* apTable);

struct NiObjectCloneMapBase
{
    NiObjectCloneMapBase() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(DAT_1436d8ca8), pEntries(0) {}
    ~NiObjectCloneMapBase() { FUN_140195230(this); }
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const void* pSentinel;
    uint64_t uiAllocatorPad;
    void* pEntries;
};

struct NiObjectProcessMapBase
{
    NiObjectProcessMapBase() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(DAT_1436d8cac), pEntries(0) {}
    ~NiObjectProcessMapBase() { FUN_1401952f0(this); }
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const void* pSentinel;
    uint64_t uiAllocatorPad;
    void* pEntries;
};

struct NiObjectCloneMap
{
    uint64_t unk00;
    NiObjectCloneMapBase kTable;
};

struct NiObjectProcessMap
{
    uint64_t unk00;
    NiObjectProcessMapBase kTable;
};

class NiCloningProcess
{
public:
    // Q14: the scale is set from its last component back, which orders the stores as in the game
    NiCloningProcess() : m_eCopyType(DAT_145c08ea0), m_cAppendChar(DAT_1438488fc)
    {
        m_kScale.z = 1.0f;
        m_kScale.y = 1.0f;
        m_kScale.x = 1.0f;
    }

    NiObjectCloneMap m_kCloneMap;
    NiObjectProcessMap m_kProcessMap;
    unsigned int m_eCopyType;
    char m_cAppendChar;
    NiPoint3 m_kScale;
};

class TESObjectCELL
{
public:
    NiNode* Get3D() const;
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

class TaskQueueInterface
{
public:
    void QueueNodeAttach(NiAVObject* __restrict apObject, NiNode* __restrict apParent, bool abFlag1, bool abFlag2);
};

namespace BSPrecomputedVisibility
{
class MultiCellVisibilityData
{
public:
    void RegisterDynamicObject(NiAVObject* apObject);
};
}

extern TaskQueueInterface* DAT_145ac64f0;
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;

class FlexExtAsset;

namespace NVFlex
{
class Simulation;

class DebrisNode : public NiNode
{
public:
    DebrisNode();
    void AttachRigidBody(NiAVObject* apObject);

    uint64_t unk140;
    uint64_t unk148;
};

struct DebrisTemplate
{
    char* path;
    FlexExtAsset* asset;
    float scale;
    float frequency;
    float normalVelocity;
    float randomVelocity;
    float lifetime;
};

struct NoOpPreviousValueFunctor
{
};

struct DebrisNodeEntry
{
    TESObjectCELL* key;
    NiPointer<DebrisNode> value;
    DebrisNodeEntry* pNext;
};

class DebrisNodeTable
{
public:
    // Q14: the scatter table's inline lookup, insert loop and kernel entry points
    static unsigned int Hash(TESObjectCELL* apKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)apKey, 0);
        return uiCRC;
    }

    DebrisNodeEntry* GetEntryAt(unsigned int auiHash) const { return pEntries ? &pEntries[auiHash & (uiCapacity - 1)] : 0; }

    bool Find(TESObjectCELL* apKey, const DebrisNodeEntry*& arpFound) const
    {
        const unsigned int uiHash = Hash(apKey);
        arpFound = 0;
        const DebrisNodeEntry* pEntry = GetEntryAt(uiHash);
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->key == apKey)
                {
                    arpFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pSentinel);
        }
        return arpFound != 0;
    }

    __forceinline bool GetAt(TESObjectCELL* apKey, NiPointer<DebrisNode>& arValue) const
    {
        const DebrisNodeEntry* pEntry;
        const bool bFound = Find(apKey, pEntry);
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    bool FUN_140266da0(DebrisNodeEntry* apEntries, unsigned int auiHash, TESObjectCELL* const& arKey,
        const NiPointer<DebrisNode>& arValue, NoOpPreviousValueFunctor& arFunctor);
    void FUN_1402678c0();
    DebrisNodeEntry* GetNewEntry(DebrisNodeEntry* apIdeal);
    void FUN_140267a00(DebrisNodeEntry* apEntries, unsigned int auiHash, DebrisNodeEntry* apSource);

    void SetAt(TESObjectCELL* const& arKey, const NiPointer<DebrisNode>& arValue)
    {
        const unsigned int uiHash = Hash(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!FUN_140266da0(pEntries, uiHash, arKey, arValue, kFunctor))
            FUN_1402678c0();
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    DebrisNodeEntry* pSentinel;
    uint64_t uiAllocatorPad;
    DebrisNodeEntry* pEntries;
};

// Q14: same-unit body of the table's insert (the kernel's SetAt): it only reads the key and the value it is given
bool DebrisNodeTable::FUN_140266da0(DebrisNodeEntry* apEntries, unsigned int auiHash, TESObjectCELL* const& arKey,
    const NiPointer<DebrisNode>& arValue, NoOpPreviousValueFunctor&)
{
    if (!apEntries)
        return false;
    DebrisNodeEntry* pIdeal = &apEntries[auiHash & (uiCapacity - 1)];
    if (!pIdeal->pNext)
    {
        DebrisNodeEntry* pEnd = pSentinel;
        pIdeal->key = arKey;
        new (&pIdeal->value) NiPointer<DebrisNode>(arValue);
        pIdeal->pNext = pEnd;
        --uiFree;
        return true;
    }
    for (DebrisNodeEntry* pEntry = pIdeal; pEntry != pSentinel; pEntry = pEntry->pNext)
    {
        if (pEntry->key == arKey)
        {
            pEntry->value = arValue;
            return true;
        }
    }
    DebrisNodeEntry* pFree = GetNewEntry(pIdeal);
    if (!pFree)
        return false;
    DebrisNodeEntry* pHome = &apEntries[Hash(pIdeal->key) & (uiCapacity - 1)];
    if (pHome == pIdeal)
    {
        DebrisNodeEntry* pNext = pIdeal->pNext;
        pFree->key = arKey;
        new (&pFree->value) NiPointer<DebrisNode>(arValue);
        pFree->pNext = pNext;
        pIdeal->pNext = pFree;
    }
    else
    {
        DebrisNodeEntry* pPrev = pHome;
        while (pPrev->pNext != pIdeal)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(DebrisNodeEntry), pIdeal, sizeof(DebrisNodeEntry));
        pPrev->pNext = pFree;
        DebrisNodeEntry* pEnd = pSentinel;
        pIdeal->key = arKey;
        new (&pIdeal->value) NiPointer<DebrisNode>(arValue);
        pIdeal->pNext = pEnd;
    }
    return true;
}

// Q14: same-unit body of the table's rehash: doubles the entry block and re-inserts the used entries
void DebrisNodeTable::FUN_1402678c0()
{
    unsigned int uiOldCapacity = uiCapacity;
    DebrisNodeEntry* pOldEntries = pEntries;
    unsigned int uiNewCapacity = uiOldCapacity ? uiOldCapacity * 2 : 8;
    DebrisNodeEntry* pNewEntries = static_cast<DebrisNodeEntry*>(
        MemoryManager::Instance().Allocate(uiNewCapacity * sizeof(DebrisNodeEntry), 0, false));
    uiCapacity = uiNewCapacity;
    uiFree = uiNewCapacity;
    pEntries = pNewEntries;
    uiGood = uiNewCapacity;
    if (pNewEntries)
    {
        for (unsigned int i = 0; i < uiNewCapacity; ++i)
            pNewEntries[i].pNext = 0;
    }
    if (pOldEntries)
    {
        for (DebrisNodeEntry* pEntry = pOldEntries; uiOldCapacity; --uiOldCapacity, ++pEntry)
        {
            if (pEntry->pNext)
                FUN_140267a00(pEntries, Hash(pEntry->key), pEntry);
        }
        MemoryManager::Instance().Deallocate(pOldEntries, false);
    }
}

class DebrisRenderer : public NiRefObject
{
public:
    NiPointer<NiAVObject> AddDebris(TESObjectCELL* cell, const NiPoint3& position, const NiQuaternion& orientation,
        const DebrisTemplate& debris);

    uint64_t unk10;
    DebrisNodeTable m_debrisNodes;
    Simulation* m_sim;
};

// src: PC_PDB_2019 0x140266340
NiPointer<NiAVObject> DebrisRenderer::AddDebris(TESObjectCELL* cell, const NiPoint3& position,
    const NiQuaternion& orientation, const DebrisTemplate& debris)
{
    if (!DAT_1436de290)
        return new NiNode(0);

    NiPointer<DebrisNode> debrisNode;
    if (!m_debrisNodes.GetAt(cell, debrisNode))
    {
        debrisNode = new DebrisNode();
        m_debrisNodes.SetAt(cell, debrisNode);
        if (!DAT_1436de2a8)
        {
            NiNode* pCellNode = cell->Get3D();
            DAT_145ac64f0->QueueNodeAttach(debrisNode, pCellNode ? static_cast<NiNode*>(pCellNode->GetAtChecked(4)) : 0, true, false);
            DAT_1458d0aa8->RegisterDynamicObject(debrisNode);
        }
    }

    NiPointer<NiNode> model;
    BSModelDB::DBTraits::ArgsType argstype;
    if (BSModelDB::Demand(debris.path, model, argstype) != BSResource::RC_OK || !model)
        return 0;

    NiCloningProcess cloneProcess;
    NiAVObject* pClone = static_cast<NiAVObject*>(model->Clone(cloneProcess));
    NiPointer<NiAVObject> spClone = pClone;
    pClone->m_kLocal.m_Translate = position;
    orientation.ToRotation(pClone->m_kLocal.m_Rotate);
    spClone->m_kLocal.m_fScale = fabsf(debris.scale);
    NiUpdateData updateData;
    spClone->Update(updateData);
    debrisNode->AttachRigidBody(spClone);
    return spClone;
}
}
}   // namespace f4m_140266340
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
