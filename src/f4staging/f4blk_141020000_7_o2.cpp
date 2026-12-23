// src/f4staging/f4blk_141020000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1410271a0
namespace f4m_1410271a0 {
// A weak reference to an Actor, resolved through the handle manager. // src: PDB 1.10.155
struct CombatHandle
{
    unsigned int value;
};

// The smart pointer filled in by the handle manager. // src: PDB 1.10.155
struct ActorSmartPointer
{
    void* m_pObject;
    void* pObject;
};

// BSHandleRefObject subobject of Actor. // src: PDB 1.10.155
struct BSHandleRefObject
{
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount; // +8
};

// Actor with its handle reference-count object. // src: PDB 1.10.155
struct ActorObject
{
    char pad[0x20];
    BSHandleRefObject handleRefObject; // +0x20
};

// CombatTarget: only the leading handle is used here. // src: PDB 1.10.155
struct CombatTarget
{
    unsigned int handle;
    char pad[0xcc];
};

struct CombatTargetArray // BSTArray<CombatTarget,BSTArrayHeapAllocator> // src: PDB 1.10.155
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct CombatGroup // src: PDB 1.10.155
{
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    CombatTargetArray TargetArray;
};

extern "C" {
// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer // src: PDB 1.10.155
void FUN_140023740(CombatHandle* handle, ActorSmartPointer* outPointer);

// CombatGroup::CanAddTarget // src: PDB 1.10.155
bool FUN_1410260c0(CombatGroup* group, ActorObject* actor);
}

// CombatGroup::CanMergeGroups // src: PDB 1.10.155
bool FUN_1410271a0(CombatGroup* group1, CombatGroup* group2)
{
    bool canMerge = true;
    unsigned int i = 0;

    if (group2->TargetArray.base.size > 0)
    {
        do
        {
            if (!canMerge)
                break;
            CombatTarget* target = (CombatTarget*)group2->TargetArray.allocator.data + i;
            CombatHandle handle;
            handle.value = target->handle;
            ActorSmartPointer smartPointer;
            smartPointer.m_pObject = nullptr;
            FUN_140023740(&handle, &smartPointer);
            ActorObject* actor = (ActorObject*)smartPointer.m_pObject;
            smartPointer.pObject = actor;
            if (actor != nullptr)
            {
                if (!FUN_1410260c0(group1, actor))
                    canMerge = false;
                BSHandleRefObject* refObject = &actor->handleRefObject;
                if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3ff) == 0)
                    refObject->DeleteThis();
            }
        } while (++i < group2->TargetArray.base.size);
        if (!canMerge)
            return canMerge;
    }

    i = 0;
    if (group1->TargetArray.base.size > 0)
    {
        do
        {
            if (!canMerge)
                break;
            CombatTarget* target = (CombatTarget*)group1->TargetArray.allocator.data + i;
            CombatHandle handle;
            handle.value = target->handle;
            ActorSmartPointer smartPointer;
            smartPointer.m_pObject = nullptr;
            FUN_140023740(&handle, &smartPointer);
            ActorObject* actor = (ActorObject*)smartPointer.m_pObject;
            smartPointer.pObject = actor;
            if (actor != nullptr)
            {
                if (!FUN_1410260c0(group2, actor))
                    canMerge = false;
                BSHandleRefObject* refObject = &actor->handleRefObject;
                if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3ff) == 0)
                    refObject->DeleteThis();
            }
        } while (++i < group1->TargetArray.base.size);
    }
    return canMerge;
}
}   // namespace f4m_1410271a0
