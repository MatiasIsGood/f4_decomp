// src/f4staging/f4blk_1407d0000_7_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "BSTArray.h"
#include "BSTArray_inst.h"

// @f4 0x1407d7f90
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1407d7f90 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class TESWaterForm;
class TESObjectREFR;
class bhkNPCollisionObject;
namespace BSCurrent {
    class ActionArray;
}

// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The memory contexts allocations are filed under. Only the one this function uses is listed; its enumerator name
// is reasoned.
enum MEM_CONTEXT
{
    MEM_CONTEXT_WATER = 0x22
};

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
// src: shared symbol map ??0AutoMemContext@@QEAA@W4MEM_CONTEXT@@_NPEBDH@Z (the constructor, which the game inlines
// here). Its last three parameters leave no code in this build, so their defaults are reasoned.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool = false, const char* = 0, int = 0) : uiPreviousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// A handle to an object in the handle table (the shared header has no members yet).
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    unsigned int iBits;   // 0x0
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// A reference in the world (only the member used here; the shared header does not declare it yet).
class TESObjectREFR
{
public:
    ObjectRefHandle GetHandle();
};

struct hknpBodyIdBaseDiscriminant;

// The handle of a physics body (0x7FFFFFFF is the invalid id).
struct hknpBodyId : public hkHandle<hkUint32, 0x7FFFFFFF, hknpBodyIdBaseDiscriminant>
{
};

// One physics body (0x90 bytes); only the members used here.
struct hknpBody
{
    enum FlagsEnum
    {
        IS_STATIC = 1 << 0
    };

    unsigned char                    m_transform[0x40];       // 0x00
    hkFlags<FlagsEnum, hkUint8>      m_flags;                 // 0x40
    unsigned char                    unk41[3];
    hkUint32                         m_collisionFilterInfo;   // 0x44: the collision layer in its low 7 bits
    unsigned char                    unk48[0x48];
};

// The thread-safety check of a physics world.
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// Holds read access to a physics world for its scope.
class hknpReadAccessScope
{
public:
    explicit hknpReadAccessScope(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
    ~hknpReadAccessScope() { rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& rCheck;
};

// The engine's physics world (layout from the 2019 PC symbols; only the members used here).
class hknpBSWorld
{
public:
    const hknpBody& getBody(hknpBodyId aBodyId)
    {
        hknpReadAccessScope readAccess(m_threadSafetyCheck);
        return m_bodies[aBodyId.value()];
    }

    unsigned char         unk000[0x20];
    hkArray<hknpBody>     m_bodies;              // 0x20
    unsigned char         unk030[0x660];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

// The collision layers (values from the game's layer table; the names follow the editor's layer list).
enum COL_LAYER
{
    COL_LAYER_CLUTTER = 4,
    COL_LAYER_WEAPON = 5,
    COL_LAYER_PROJECTILE = 6,
    COL_LAYER_BIPED = 8,
    COL_LAYER_PROPS = 10,
    COL_LAYER_TRIGGER = 12,
    COL_LAYER_TERRAIN = 13,
    COL_LAYER_TRAP = 14,
    COL_LAYER_CLUTTER_LARGE = 29,
    COL_LAYER_CHARCONTROLLER = 30,
    COL_LAYER_DEADBIP = 32,
    COL_LAYER_BIPED_NO_CC = 33,
    COL_LAYER_CAMERASPHERE = 36
};

namespace TESHavokUtilities
{
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

class TESWaterSystem
{
public:
    void SetCurrentWaterType(TESWaterForm* apWaterType);
};

class ImageSpaceManager;
// ImageSpaceManager::SetUnderwaterBaseData (not named in the map).
void FUN_1427daa90(ImageSpaceManager* apManager, const void* apBaseData);

// A water form (only the member used here).
class TESWaterForm
{
public:
    unsigned char unk000[0x208];
    unsigned char* pImageSpace;   // 0x208: TESImageSpace (its base data starts at +0x20)
};

// The water system.
extern TESWaterSystem* DAT_1458d0ab0;
// The image space manager.
extern ImageSpaceManager* DAT_1467220e8;
// The player.
extern TESObjectREFR* DAT_145aa4388;

class BSIntrusiveRefCounted
{
public:
    volatile unsigned int uiRefCount;   // 0x0
};

// Index of the first item the predicate accepts, from auiStart, or -1.
template <class T, class F, class A, class K>
inline unsigned int Find(const BSTArray<T, A>& arArray, const K& arKey, unsigned int auiStart, F* apFunc)
{
    F* pFunc = apFunc;
    unsigned int uiIndex = 0xFFFFFFFF;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = auiStart; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (pFunc(static_cast<const T*>(arArray.data)[i], arKey))
            uiIndex = i;
    }
    return uiIndex;
}

// Adds an item at the end of the array (the array's inline Add).
template <class T, class A>
inline unsigned int AddToArray(BSTArray<T, A>& arArray, const T& arItem)
{
    BSTArrayAllocatorFunctor<A> allocator(&arArray);
    const unsigned int uiIndex = arArray.AddUninitialized(allocator, arArray.capacity, sizeof(T));
    if (uiIndex != 0xFFFFFFFF)
        new (&static_cast<T*>(arArray.data)[uiIndex]) T(arItem);
    return uiIndex;
}

class BGSWaterCollisionManager
{
public:
    // A reference with bodies in a water volume (0x20 bytes).
    class RefInWater
    {
    public:
        RefInWater(ObjectRefHandle& arRef, hknpBodyId aBodyId, bool abCamera);
        bool AddIfNew(hknpBodyId aBodyId, bool abCamera);

        BSTArray<hknpBodyId, BSTArrayHeapAllocator> BodyA;   // 0x00: the reference's bodies in the water
        ObjectRefHandle                             hRef;    // 0x18
    };

    // One water volume and the references in it (layout from the 2019 PC symbols).
    class BGSWaterUpdateI : public BSIntrusiveRefCounted
    {
    public:
        virtual ~BGSWaterUpdateI();
        // Slots 1 to 5 are not used here.
        virtual void VirtualSlot1();
        virtual void VirtualSlot2();
        virtual void VirtualSlot3();
        virtual void VirtualSlot4();
        virtual void VirtualSlot5();
        virtual bool AffectsCamera();   // slot 6: whether the camera entering this water goes underwater (name reasoned)

    protected:
        bool Add(hknpBodyId aBodyId, hknpBSWorld* apPhysicsWorld);

        unsigned int                                  uiFlags;      // 0x0C
        BSTArray<RefInWater*, BSTArrayHeapAllocator>  ObjectA;      // 0x10
        BGSWaterUpdateI*                              pNext;        // 0x28
        TESWaterForm*                                 pWaterType;   // 0x30
        BSCurrent::ActionArray*                       pCurrents;    // 0x38
        bhkNPCollisionObject*                         spColObj;     // 0x40: NiPointer<bhkNPCollisionObject>
        unsigned char                                 RemovePostUpdate[0x30];   // 0x48: BSTSet<hknpBodyId>
    };
};

// BGSWaterCollisionManager::FindByHandle: tells whether the entry is for the reference. Add's code shows that its body
// is known where Add is compiled (the handle stays in a register across the calls), so it is carried here under its
// address.
bool FUN_1407d9320(const BGSWaterCollisionManager::RefInWater* apRefInWater, ObjectRefHandle ahRef)
{
    return apRefInWater->hRef.iBits == ahRef.iBits;
}

// src: PC_PDB_2019 0x1407d7f90
bool BGSWaterCollisionManager::BGSWaterUpdateI::Add(hknpBodyId aBodyId, hknpBSWorld* apPhysicsWorld)
{
    AutoMemContext memContext(MEM_CONTEXT_WATER);
    bool bResult = false;
    if (aBodyId.isValid())
    {
        const hknpBody& rBody = apPhysicsWorld->getBody(aBodyId);
        bool bCamera = false;
        bool bTrackBody = false;
        TESObjectREFR* pRef = 0;
        switch (static_cast<COL_LAYER>(rBody.m_collisionFilterInfo & 0x7F))
        {
        case COL_LAYER_CLUTTER:
        case COL_LAYER_WEAPON:
        case COL_LAYER_PROJECTILE:
        case COL_LAYER_BIPED:
        case COL_LAYER_PROPS:
        case COL_LAYER_TRIGGER:
        case COL_LAYER_TERRAIN:
        case COL_LAYER_TRAP:
        case COL_LAYER_CLUTTER_LARGE:
        case COL_LAYER_DEADBIP:
        case COL_LAYER_BIPED_NO_CC:
            bTrackBody = rBody.m_flags.noneIsSet(hknpBody::IS_STATIC);
            break;
        case COL_LAYER_CHARCONTROLLER:
            bTrackBody = true;
            break;
        case COL_LAYER_CAMERASPHERE:
            if (AffectsCamera())
            {
                TESWaterForm* pWater = pWaterType;
                pRef = DAT_145aa4388;
                bCamera = true;
                DAT_1458d0ab0->SetCurrentWaterType(pWater);
                if (pWater->pImageSpace)
                    FUN_1427daa90(DAT_1467220e8, pWater->pImageSpace + 0x20);
                bTrackBody = true;
            }
            break;
        }
        if (bTrackBody)
        {
            if (!pRef)
                pRef = TESHavokUtilities::FindBodyIdRef(*apPhysicsWorld, aBodyId);
            if (pRef)
            {
                ObjectRefHandle htarget = pRef->GetHandle();
                const unsigned int uiIndex = Find(ObjectA, htarget, 0, &FUN_1407d9320);
                if (uiIndex != 0xFFFFFFFF)
                {
                    bResult = static_cast<RefInWater**>(ObjectA.QBuffer())[uiIndex]->AddIfNew(aBodyId, bCamera);
                }
                else
                {
                    RefInWater* pRefInWater = new RefInWater(htarget, aBodyId, bCamera);
                    AddToArray(ObjectA, pRefInWater);
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1407d7f90
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
