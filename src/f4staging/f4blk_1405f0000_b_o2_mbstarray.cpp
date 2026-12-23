// src/f4staging/f4blk_1405f0000_b_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "BSPointerHandle.h"

// @f4 0x1405fbd70
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1405fbd70 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1405fbd70
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& arRhs) : m_pObject(arRhs.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(const NiPointer& arRhs)
    {
        if (m_pObject != arRhs.m_pObject) {
            T* pOldObject = m_pObject;
            if (arRhs.m_pObject) arRhs.m_pObject->IncRefCount();
            m_pObject = arRhs.m_pObject;
            if (pOldObject) pOldObject->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOldObject = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject) pOldObject->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};
class HandleManager {
public:
    struct HandleEntry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };

};

extern HandleManager::HandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
        NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
        NiPointer<T>& spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
    NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        typename Manager::HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) ||
            (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
typedef NiPointer<TESObjectREFR> RefPointer;
struct ConditionCheckParams { TESObjectREFR* pActionRef; };
class TESCondition {
public:
    void* pHead;
    bool IsTrue(ConditionCheckParams&) const;
};
class TESQuestTarget {
public:
    struct REF_DATA {
        unsigned char unknown00[0x50];
        RefHandle hReference;
        unsigned char unknown54[0x14];
        REF_DATA();
        static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    };
    unsigned char cFlags;
    TESCondition objConditions;
    unsigned char unknown10[0x10];
    BSTArray<REF_DATA*, BSTArrayHeapAllocator> TargetA;
};
struct lambda_closure {
    TESQuestTarget* target;
    ConditionCheckParams* apCheckParams;
    bool abForceRepath;
};
typedef TESQuestTarget::REF_DATA Entry;
extern "C" void FUN_1405fbb70(Entry*, bool, bool, bool);
extern "C" void FUN_1405fb4a0(Entry*, bool, bool);

extern "C" int FUN_1405fbd70(const lambda_closure* capture, RefHandle& ahRef)
{
    RefPointer spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (spref.m_pObject)
    {
        unsigned int count = capture->target->TargetA.size;
        unsigned int found = -1;
        for (unsigned int i = 0; i < count && found == -1; ++i)
        {
            if ([ahRef](Entry* e) { return e && e->hReference == ahRef; }(static_cast<Entry**>(capture->target->TargetA.data)[i]))
                found = i;
        }
        if (found != -1)
        {
            FUN_1405fbb70(static_cast<Entry**>(capture->target->TargetA.data)[found],
                capture->abForceRepath, (capture->target->cFlags & 1u) > 0, (capture->target->cFlags & 4u) > 0);
        }
        else
        {
            bool create = true;
            if (capture->apCheckParams)
            {
                capture->apCheckParams->pActionRef = spref.m_pObject;
                create = !capture->target->objConditions.pHead ||
                    capture->target->objConditions.IsTrue(*capture->apCheckParams);
                capture->apCheckParams->pActionRef = 0;
            }
            if (create)
            {
                Entry* entry = new Entry;
                entry->hReference = ahRef;
                FUN_1405fb4a0(entry, (capture->target->cFlags & 1u) > 0, (capture->target->cFlags & 4u) > 0);
                BSTArray<Entry*, BSTArrayHeapAllocator>& array = capture->target->TargetA;
                unsigned int index = array.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array), array.capacity, sizeof(Entry*));
                if (index != -1)
                {
                    Entry** slot = static_cast<Entry**>(array.data) + index;
                    if (slot)
                        *slot = entry;
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_1405fbd70
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
