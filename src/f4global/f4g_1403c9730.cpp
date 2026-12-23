#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSExtraData.h"
#include "BSReadWriteLock.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"

class hknpBSWorld;
class NiAVObject;
class TESWorldSpace;
class bhkWorld {
public:
    char worldState[0x60];
    hknpBSWorld* spWorldNP;
};

extern bhkWorld** DAT_1458d0a90;
extern TESObjectREFR* DAT_1459d6fd0;
extern __declspec(thread) bool DAT_146a8d539;
extern void FUN_141d6d890(const hknpBSWorld*);
extern void FUN_141d6d8f0(const hknpBSWorld*);
extern void FUN_141d6d8b0(const hknpBSWorld*);

class ExtraRefrPath : public BSExtraData {
public:
    bool ComputeNextPosition(const NiPoint3&, float, NiPoint3&, NiPoint3&, bool&);
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char) const;
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
    bool RemoveExtra(unsigned char);
    bhkWorld* GetbhkWorld() const;

};

class TESObjectCELL : public TESForm {
public:
    char nameAndGrassLocks[0x20];
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    char cellData[0x78];
    TESWorldSpace* pWorldSpace;

    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }
    bool IsPersistent() const { return ((iFormFlags >> 13) & 1) != 0; }
    bhkWorld* GetHavokWorld() const {
        return IsInterior() ? spExtraList.pPtr->GetbhkWorld() : *DAT_1458d0a90;
    }
};

class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromWorldCoord(const NiPoint3&) const;
};

struct ReadGuard {
    BSReadWriteLock* lock;
    ReadGuard(BSReadWriteLock* p) : lock(p) { lock->LockForRead(); }
    ~ReadGuard() { if (lock) lock->UnlockRead(); }
};

struct ClearVelocity {};
extern int FUN_1403d20c0(NiAVObject*, const ClearVelocity&);

struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld* world;
    Mode mode;

    WorldLock(bhkWorld* owner) : mode(Write) {
        if (!DAT_146a8d539) {
            world = owner ? owner->spWorldNP : 0;
            if (world)
                FUN_141d6d890(world);
        } else {
            world = 0;
            mode = None;
        }
    }

    ~WorldLock() {
        if (world) {
            if (mode == Read)
                FUN_141d6d8f0(world);
            else
                FUN_141d6d8b0(world);
        }
    }
};

// These two virtuals follow the form methods in the primary reference table.
struct ReferenceDispatch {
    void* formMethods[80];
    void (*Update3DPosition)(TESObjectREFR*, bool);
    void* referenceMethods[59];
    NiAVObject* (*Get3D)(const TESObjectREFR*);
};

static inline const ReferenceDispatch* Methods(TESObjectREFR* ref) {
    return *reinterpret_cast<const ReferenceDispatch* const*>(ref);
}

struct MovingReference {
    TESObjectREFR* m_pObject;
    MovingReference() : m_pObject(0) {}
    MovingReference(const MovingReference& other) {
        TESObjectREFR* ref = other.m_pObject;
        if (ref)
            ref->IncRefCount();
        m_pObject = ref;
    }
    ~MovingReference() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    TESObjectREFR* operator->() const { return m_pObject; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
template<class T> class NiPointer;
typedef BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator> MovedRefs;

// The resolver writes the single pointer that the event and array calls retain.
extern bool FUN_14000ac90(const RefHandle&, MovingReference&);
extern void FUN_14040c060(TESObjectREFR*, const NiPoint3&);
extern void FUN_14040bd70(TESObjectREFR*, const NiPoint3&);
// The event takes the address of the same reference and a 32-bit event kind.
extern void FUN_140437a20(const MovingReference&, int);
// Add takes an owning copy of the resolved pointer by value.
extern unsigned FUN_1403cd2f0(MovedRefs*, MovingReference);

struct lambda_ecfda5c3102a05b11775d84485693087 {
    TESObjectCELL* cell;
    const float* time;
    MovedRefs* moved;

    // The visitor returns the full 32-bit continuation code.
    int operator()(const RefHandle& href, bool& abRemove) const;
};

// src: PC_PDB_2019 0x1403c9730
int lambda_ecfda5c3102a05b11775d84485693087::operator()(const RefHandle& href, bool& abRemove) const {
    MovingReference spref;
    FUN_14000ac90(href, spref);
    if (spref.m_pObject && spref->pParentCell == cell) {
        ExtraDataList* extras = spref->spExtraList.pPtr;
        ExtraRefrPath* path;
        {
            ReadGuard guard(&extras->ExtraRWLock);
            path = static_cast<ExtraRefrPath*>(extras->ExtraData.GetExtraData(0xa1));
        }
        bool done = false;
        if (path) {
            NiPoint3 newRefPos;
            newRefPos = NiPoint3(spref->data.Location);
            NiPoint3 prevRefEuler(spref->data.Angle);
            NiPoint3 newRefEuler(prevRefEuler);
            bool balmostDoneMoving = false;
            done = path->ComputeNextPosition(prevRefEuler, *time, newRefPos, newRefEuler, balmostDoneMoving);
            FUN_14040c060(spref.m_pObject, newRefPos);
            if (spref.m_pObject != DAT_1459d6fd0)
                FUN_14040bd70(spref.m_pObject, newRefEuler);
            if (balmostDoneMoving)
                FUN_140437a20(spref, 2);
            if (done) {
                spref->spExtraList.pPtr->RemoveExtra(0xa1);
                abRemove = true;
                Methods(spref.m_pObject)->Update3DPosition(spref.m_pObject, false);
                FUN_140437a20(spref, 1);
                WorldLock lock(cell->GetHavokWorld());
                FUN_1403d20c0(Methods(spref.m_pObject)->Get3D(spref.m_pObject), ClearVelocity());
            }
        }
        Methods(spref.m_pObject)->Update3DPosition(spref.m_pObject, done);
        if (!cell->IsInterior() && cell->pWorldSpace && !cell->IsPersistent() &&
            cell->GetWorldSpace()->GetCellFromWorldCoord(spref->data.Location) != cell)
            FUN_1403cd2f0(moved, spref);
    } else {
        abRemove = true;
    }
    return 1;
}
