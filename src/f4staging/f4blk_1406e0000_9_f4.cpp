// src/f4staging/f4blk_1406e0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include <string.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1406e9810
namespace f4m_1406e9810 {
class PlayerCharacter;
extern Actor* DAT_1459d6fd0;
extern PlayerCharacter* DAT_145aa4388;
extern float DAT_145ac7a08;
extern const float DAT_14371b480;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
class ActorKnowledge : public NiRefObject {
public:
    ActorHandle hOwner, hTarget;
};
class DetectionLevels {
public:
    short sVisualLevel, sSoundLevel;
};
class DetectionState : public NiRefObject {
public:
    NiPoint3 Last360LOSLocation, LastVisibleLocation, LastDetectedLocation, DetectedEventLocation;
    AITimeStamp fLast360LOSTimeStamp, fLastDetectedTimeStamp, fDetectionRunTimeStamp;
    DetectionLevels DetectionLevel;
    unsigned nDetectionType : 2;
    unsigned bLOS : 1;
    unsigned b360LOS : 1;
    short GetHighest() const {
        return DetectionLevel.sVisualLevel > DetectionLevel.sSoundLevel
            ? DetectionLevel.sVisualLevel : DetectionLevel.sSoundLevel;
    }
    bool Get360LOS() const { return b360LOS != 0; }
};
template<class T> class NiPointer {
public:
    T* m_pObject;
};
template<> class NiPointer<Actor> {
public:
    Actor* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->BSHandleRefObject::DecRefCount();
    }
    NiPointer& operator=(Actor* actor) {
        Actor* previous = m_pObject;
        if (previous != actor) {
            if (actor) actor->BSHandleRefObject::IncRefCount();
            m_pObject = actor;
            if (previous) previous->BSHandleRefObject::DecRefCount();
        }
        return *this;
    }
    void Reset() {
        if (m_pObject) {
            NiPointer previous;
            previous.m_pObject = m_pObject;
            m_pObject = 0;
        }
    }
};
struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// The handle resolver takes the handle by const reference and writes the smart pointer.
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle& handle, NiPointer<Actor>& smartPointerOut) {
    const unsigned bits = handle.iBits;
    if (bits) {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        smartPointerOut = static_cast<Actor*>(entry.spPointer.m_pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (smartPointerOut.m_pObject->m_uiRefCount >> 11) != index)
            smartPointerOut = 0;
    } else {
        smartPointerOut.Reset();
    }
    return smartPointerOut.m_pObject != 0;
}
// These calls pass the receiver in the first argument register.
extern bool FUN_140d89d90(const Actor*);
extern bool FUN_1403af7b0(TESObjectCELL*, TESObjectREFR*);
extern DetectionState* FUN_140f5d620(ActorKnowledge*, int);
extern bool FUN_140e99520(PlayerCharacter*);
extern bool FUN_140d906e0(Actor*, Actor*, char);

struct ActorMethods {
    void (*referenceOperations[192])();
    bool (*IsDead)(const Actor*, bool);
};
// The primary virtual table supplies IsDead in slot 192.
static inline bool IsDead(const Actor* actor) {
    return (*reinterpret_cast<const ActorMethods* const*>(actor))->IsDead(actor, false);
}
static inline bool HasHighActorFlag(const Actor* actor) {
    unsigned flags;
    memcpy(&flags, actor->m_uFlags, sizeof(flags));
    return ((flags >> 31) & 1) != 0;
}
static inline float Elapsed(AITimeStamp stamp) {
    return DAT_145ac7a08 - stamp.fTimeStamp;
}
namespace BSContainer { enum ForEachResult { Stop, Continue }; }
namespace LockUtils {
class FindActorToWarn {
    Actor* pActor;
    Actor* pActorToWarn;
    bool bNeedToRepeat;
public:
    BSContainer::ForEachResult operator()(unsigned, const NiPointer<ActorKnowledge>&);
};

// src: PC_PDB_2019 0x1406e9810
BSContainer::ForEachResult FindActorToWarn::operator()(unsigned, const NiPointer<ActorKnowledge>& arspKnowledge) {
    BSContainer::ForEachResult result = BSContainer::Continue;
    const ActorHandle handle = arspKnowledge.m_pObject->hTarget;
    NiPointer<Actor> sptargActor;
    FUN_140023870(handle, sptargActor);
    Actor* target = sptargActor.m_pObject;
    if (target && target != pActor) {
        TESObjectCELL* cell = pActor->pParentCell;
        if (cell && !IsDead(target) && target->nLifeState != 1 &&
            !FUN_140d89d90(target) && !HasHighActorFlag(target) &&
            target->nLifeState != 3 && target->pParentCell == cell &&
            !FUN_1403af7b0(cell, target)) {
            DetectionState* state = FUN_140f5d620(arspKnowledge.m_pObject, 3);
            if (state) {
                if ((state->GetHighest() > 0 || state->Get360LOS() ||
                     (target == DAT_1459d6fd0 && FUN_140e99520(DAT_145aa4388)) ||
                     !(Elapsed(state->fLastDetectedTimeStamp) >= DAT_14371b480)) &&
                    FUN_140d906e0(pActor, target, 1)) {
                    pActorToWarn = target;
                    result = BSContainer::Stop;
                }
            } else {
                bNeedToRepeat = true;
                result = BSContainer::Stop;
            }
        }
    }
    return result;
}
}
}   // namespace f4m_1406e9810

// @f4 0x1406e9de0
namespace f4m_1406e9de0 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);

struct UnkArray_1406e9de0
{
    UnkArray_1406e9de0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList_1406e9de0
{
    UnkList_1406e9de0() { unk18 = false; }

    UnkArray_1406e9de0 unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    UnkList_1406e9de0 unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureLock : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureLock();
};

BGSProcedureBase* FUN_1406e9de0()
{
    return new BGSProcedureLock();
}
}   // namespace f4m_1406e9de0

// @f4 0x1406e9e80
namespace f4m_1406e9e80 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);

struct UnkArray_1406e9e80
{
    UnkArray_1406e9e80()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList_1406e9e80
{
    UnkList_1406e9e80() { unk18 = false; }

    UnkArray_1406e9e80 unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    UnkList_1406e9e80 unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureUnlock : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureUnlock();
};

BGSProcedureBase* FUN_1406e9e80()
{
    return new BGSProcedureUnlock();
}
}   // namespace f4m_1406e9e80
