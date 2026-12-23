// src/f4staging/f4blk_140ed0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSFixedString.h"

// @f4 0x140ede020
namespace f4m_140ede020 {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

// src: reasoned
struct Extra_140ede020
{
    bool NeedsUpdate() const { return (flags >> 7) & 1; }

    uint8_t  unk00[0x70];
    uint32_t flags; // 0x70
};

// src: reasoned
struct Reference_140ede020
{
    Extra_140ede020* FUN_140da4320();
    void             FUN_140df76a0();

    uint8_t           unk00[0x20];
    BSHandleRefObject handleRef; // 0x20
};

bool FUN_140023870(const uint32_t* handle, Reference_140ede020** reference); // looks a handle up

// src: reasoned
struct Visitor_140ede020
{
    int32_t FUN_140ede020(const uint32_t* handle);
};

// Updates the handle's reference when its flag 0x80 is set. Always continues.
int32_t Visitor_140ede020::FUN_140ede020(const uint32_t* handle)
{
    Reference_140ede020* found = NULL;
    FUN_140023870(handle, &found);
    Reference_140ede020* reference = found;
    if (reference)
    {
        Extra_140ede020* extra = reference->FUN_140da4320();
        if (extra && extra->NeedsUpdate())
        {
            reference->FUN_140df76a0();
        }
        BSHandleRefObject* counted = &reference->handleRef;
        if (((_InterlockedExchangeAdd(&counted->refCount, -1) - 1) & 0x3FF) == 0)
        {
            counted->DeleteThis();
        }
    }
    return 1;
}
}   // namespace f4m_140ede020

// @f4 0x140ede090
namespace f4m_140ede090 {
class HandleManager;
class TESObjectCELL;
class CombatTarget;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 30-byte block: a 16-byte rotation, a 16-byte position
    // and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESForm* pObjectReference;              // e0
    uint64_t unke8;                         // e8  the last 8 bytes of the block
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>)
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    void* spExtraList;                      // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>

    // src: reasoned name (bit 30 of the actor's flags, the one this file's guard search tests)
    bool IsGuard() const { return (m_uFlags >> 30) & 1; }
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (CombatMember, the element of CombatGroup::MemberArray)
// src: reasoned layout (0x18 bytes by the stride of the array, the member's actor handle first)
class CombatMember
{
public:
    // src: reasoned name (the handle of the member actor, handed out as a copy)
    BSPointerHandle<Actor> GetActorHandle() const { return hActor; }

    BSPointerHandle<Actor> hActor;          // 00
    uint32_t unk04;                         // 04
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (CombatGroup; the members before and after MemberArray are not used here)
class CombatGroup
{
public:
    uint32_t uiGroupID;                     // 00
    uint32_t uiGroupNum;                    // 04
    BSTArray<CombatTarget> TargetArray;     // 08
    BSTArray<CombatMember> MemberArray;     // 20
};

namespace
{
    // src: PC_PDB_2019 (a for-each callback over combat groups in Game/AI/PlayerCharacter.cpp)
    struct CombatingAGuardFunctor
    {
        bool bCombatingAGuard;              // 00

        BSContainer::ForEachResult operator()(CombatGroup* apGroup);
    };

    // src: PC_PDB_2019 0x140ede090
    BSContainer::ForEachResult CombatingAGuardFunctor::operator()(CombatGroup* apGroup)
    {
        // Go on with the next group unless a guard is found in this one.
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        // Look at every member of the group; stop at the first one that is a guard.
        for (uint32_t i = 0; i < apGroup->MemberArray.GetSize(); ++i) {
            // Q14: the member is bound to a reference first; looking the handle up straight from the indexed
            // element compiles to different code (the pointer is zeroed after the handle is read, not before).
            const CombatMember& member = apGroup->MemberArray[i];
            // Look up the member's actor; the reference is dropped at the end of the pass.
            // Q14: the handle is handed over as a copy from the getter; passing the member itself compiles to
            // different code (a pointer to the element is passed instead of a copy on the stack).
            BSScopedHandleRef<Actor> spactor(LookupActorByHandle(member.GetActorHandle()));
            if (spactor && spactor->IsGuard()) {
                // Note the guard, end the loop and stop the walk over the groups.
                // Q14: the loop is ended by moving the index to the end; a break, or returning kStop here,
                // compiles to different code (longer, with its own exit).
                bCombatingAGuard = true;
                i = apGroup->MemberArray.GetSize();
                eResult = BSContainer::kStop;
            }
        }
        return eResult;
    }
}
}   // namespace f4m_140ede090

// @f4 0x140ede1d0
namespace f4m_140ede1d0 {
// `anonymous namespace'::ResetGraphJigglerModifiersFunctor::operator()
// src: PC_PDB_2019 0x140ede1d0
extern void* DAT_142d45088;
struct hkbAnimationGraph { char beforeModifiers[0x1c8]; char jigglerModifiers; };
struct WSJigglerFunctor { void* vptr; };
extern bool FUN_14172aff0(void* self, void* modifiers, void* functor);
struct ResetGraphJigglerModifiersFunctor { int FUN_140ede1d0(hkbAnimationGraph& graph); };
struct Holder { void* value; };
int ResetGraphJigglerModifiersFunctor::FUN_140ede1d0(hkbAnimationGraph& graph)
{
    Holder h;
    h.value = this;
    WSJigglerFunctor f;
    f.vptr = &DAT_142d45088;
    FUN_14172aff0(h.value, &graph.jigglerModifiers, &f);
    return 1;
}
}   // namespace f4m_140ede1d0

// @f4 0x140ede200
namespace f4m_140ede200 {
// `anonymous namespace'::ResetJigglerWSModifiersFunctor, virtual slot 2.
// Clears a pending modifier flag when the workspace is in the expected state.
struct JigglerWSModifiers {
    char unk00[0x43];
    char unk43;
    char unk44[0x68 - 0x44];
    char unk68;
    char unk69[0x94 - 0x69];
    char unk94;
};

bool ResetJigglerWSModifiersFunctor_Invoke(void* a1, void* a2, JigglerWSModifiers* ws)  // src: RTTI virtual slot 2
{
    if (ws->unk43 == 0x60 && ws->unk68 == 0)
        ws->unk94 = true;
    return true;
}
}   // namespace f4m_140ede200

// @f4 0x140ede220
namespace f4m_140ede220 {
uint64_t FUN_1417263c0(uint64_t, uint32_t);

uint32_t FUN_140ede220(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x220);
    if (value1 == 0) {
        return 0;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1);
    FUN_1417263c0(value1, static_cast<uint32_t>(value2));
    return 0;
}
}   // namespace f4m_140ede220

// @f4 0x140ede250
namespace f4m_140ede250 {
void FUN_140c53d50(void*);

bool FUN_140ede250(void*, void* object)
{
    if (object != 0) {
        FUN_140c53d50(object);
    }
    return true;
}
}   // namespace f4m_140ede250

// @f4 0x140ede270
namespace f4m_140ede270 {
uint64_t FUN_1401a33e0(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1401a61d0(uint64_t);
uint64_t FUN_14042c5c0(uint64_t, uint64_t);
uint64_t FUN_1401a3530(uint64_t);

extern uint32_t DAT_145aa4390;
extern uint64_t DAT_145aa4388;
extern uint64_t DAT_1458d4980;

uint32_t FUN_140ede270(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
        uint32_t value3;
        uint32_t value4;
    };
    LocalHelperState1 localState1;
    uint32_t localState2;
    uint32_t localState3;
    const uint32_t value1 = DAT_145aa4390;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    localState3 = value1;
    FUN_1401a33e0(reinterpret_cast<uintptr_t>(&localState2), reinterpret_cast<uintptr_t>(&localState3), value2);
    const uint64_t value5 = DAT_145aa4388;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value5 + 0x14);
    const uint64_t callResult2 = FUN_1401a61d0(arg2);
    const uint32_t value8 = localState2;
    localState1.value2 = value8;
    const uint64_t value10 = DAT_1458d4980;
    localState1.value1 = value6;
    localState1.value3 = static_cast<uint32_t>(callResult2);
    localState1.value4 = 0;
    FUN_14042c5c0((value10 + 8), reinterpret_cast<uintptr_t>(&localState1));
    FUN_1401a3530(reinterpret_cast<uintptr_t>(&localState2));
    return 1;
}
}   // namespace f4m_140ede270

// @f4 0x140ede440
namespace f4m_140ede440 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2d850[];
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140ede440(void** self, uint32_t flags) {
    self[0] = DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ede440

// @f4 0x140ede4b0
namespace f4m_140ede4b0 {
extern "C" void FUN_140f63ee0(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142d2d850;
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct BSAnimationGraphChannel_140de70b0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern "C" void* FUN_140ede4b0(BSAnimationGraphChannel_140de70b0* self, uint32_t flags)
{
    FUN_140f63ee0(reinterpret_cast<uint8_t*>(self) + 0x20);
    self->vtable = &DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140ede4b0

// @f4 0x140ede520
namespace f4m_140ede520 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2d850[];
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140ede520(void** self, uint32_t flags) {
    self[0] = DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ede520

// @f4 0x140ede590
namespace f4m_140ede590 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2d850[];
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140ede590(void** self, uint32_t flags) {
    self[0] = DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ede590

// @f4 0x140ede600
namespace f4m_140ede600 {
class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// The vtable of BSAnimationGraphChannel, the base this object is left as.
extern const void* DAT_142d2d850;

// The member at +0x20 (torn down by its own routine).
struct ChannelMember20
{
	void* m_unk00;
};

void FUN_140f63de0(ChannelMember20* a_member);

// An animation graph channel: BSAnimationGraphChannel (vtable, a field at +8, its name at +0x10) and a member at
// +0x20 of the derived channel.
struct AnimationGraphChannelLayout
{
	const void* m_vtable;
	void* m_unk08;
	BSFixedString m_name;
	void* m_unk18;
	ChannelMember20 m_member20;

	AnimationGraphChannelLayout* FUN_140ede600(unsigned int a_flags);
};

// The channel's deleting destructor, written out because the target must carry the FUN_ name: tears down the
// derived member, then the BSAnimationGraphChannel part (its name), and with bit 0 of the flags the object goes back
// to the game's memory manager, set up first if needed.
AnimationGraphChannelLayout* AnimationGraphChannelLayout::FUN_140ede600(unsigned int a_flags)
{
	FUN_140f63de0(&m_member20);
	m_vtable = &DAT_142d2d850;
	m_name.~BSFixedString();
	if (a_flags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(this, false);
	}
	return this;
}
}   // namespace f4m_140ede600

// @f4 0x140ede670
namespace f4m_140ede670 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2d850[];
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140ede670(void** self, uint32_t flags) {
    self[0] = DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ede670

// @f4 0x140ede6e0
namespace f4m_140ede6e0 {
// DECLS (from DECLS.txt)
extern const unsigned char DAT_142d2d850[]; // BSAnimationGraphChannel::vftable
extern unsigned char DAT_1438cc980[];       // MemoryManager heap state
extern unsigned DAT_1438cce00;              // memory-system init fence

 // src: PDB 1.10.155

// BSTAnimationGraphDataChannel<Actor,float,PlayerDirectionSmoothedChannel>
// Layout: base vtable (+0x00), padding (+0x08), BSFixedString ChannelName (+0x10).
class BSTAnimationGraphDataChannel {
public:
  void* vfptr;
  void* unk8;               // 0x08
  BSFixedString ChannelName; // src: PDB 1.10.155
};

// Callees
extern "C" void FUN_141b41e60(BSFixedString* s);                         // BSFixedString::~BSFixedString
extern "C" void FUN_141b0f450(unsigned char* heap, unsigned* fence);     // MemoryManager::UpdateInitState
extern "C" void FUN_141b0f2e0(unsigned char* heap, void* mem, unsigned zero); // MemoryManager::Deallocate

void* __fastcall FUN_140ede6e0(BSTAnimationGraphDataChannel* aThis, unsigned int aFlags)
{
  BSFixedString* p_ChannelName = &aThis->ChannelName;
  aThis->vfptr = (void*)DAT_142d2d850;
  FUN_141b41e60(p_ChannelName);
  if ((aFlags & 1u) != 0u) {
    if (DAT_1438cce00 != 2u)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, aThis, 0u);
  }
  return aThis;
}
}   // namespace f4m_140ede6e0

// @f4 0x140ede750
namespace f4m_140ede750 {
extern "C" void FUN_140f63810(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142d2d850;
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct BSAnimationGraphChannel_140de70b0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern "C" void* FUN_140ede750(BSAnimationGraphChannel_140de70b0* self, uint32_t flags)
{
    FUN_140f63810(reinterpret_cast<uint8_t*>(self) + 0x20);
    self->vtable = &DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140ede750

// @f4 0x140ede7c0
namespace f4m_140ede7c0 {
extern "C" void FUN_140f639a0(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142d2d850;
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct BSAnimationGraphChannel_140de70b0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern "C" void* FUN_140ede7c0(BSAnimationGraphChannel_140de70b0* self, uint32_t flags)
{
    FUN_140f639a0(reinterpret_cast<uint8_t*>(self) + 0x20);
    self->vtable = &DAT_142d2d850;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140ede7c0

// @f4 0x140ede830
namespace f4m_140ede830 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PlayerAutoAimActorEvent;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VPlayerAutoAimActorEvent@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent>>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ede830

// @f4 0x140ede880
namespace f4m_140ede880 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PlayerCommandTypeEvent;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VPlayerCommandTypeEvent@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ede880

// @f4 0x140ede8d0
namespace f4m_140ede8d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class OtherEventEnabledEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VOtherEventEnabledEvent@@@@)
template <>
class BSTEventSink<OtherEventEnabledEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<OtherEventEnabledEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<OtherEventEnabledEvent>* object, unsigned int flags)
{
    object->BSTEventSink<OtherEventEnabledEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ede8d0

// @f4 0x140ede920
namespace f4m_140ede920 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_140ede920(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140ede920

// @f4 0x140ede970
namespace f4m_140ede970 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140ede970(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ede970

// @f4 0x140ede9c0
namespace f4m_140ede9c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* FUN_140ede9c0(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apObject, 0);
    }
    return apObject;
}
}   // namespace f4m_140ede9c0

// @f4 0x140edea10
namespace f4m_140edea10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140edea10(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140edea10

// @f4 0x140edea60
namespace f4m_140edea60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140edea60(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140edea60

// @f4 0x140edeab0
namespace f4m_140edeab0 {
class MemoryManager;

struct SharedScriptStorage140edeab0 {
    volatile long referenceCount;
};

struct SharedScriptStorageOwner140edeab0 {
    void* unknown00;
    SharedScriptStorage140edeab0* storage;
    void* value;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_1401e7e60(SharedScriptStorage140edeab0* storage);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// src: reasoned name from dropping shared script storage and optionally freeing its owner.
SharedScriptStorageOwner140edeab0* DestroySharedScriptStorageOwner_140edeab0(SharedScriptStorageOwner140edeab0* owner, uint32_t flags)
{
    SharedScriptStorage140edeab0* storage = owner->storage;
    owner->value = nullptr;
    if (storage && _InterlockedDecrement(&storage->referenceCount) == 0) {
        FUN_1401e7e60(storage);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, storage, false);
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, owner, false);
    }
    return owner;
}
}   // namespace f4m_140edeab0

// @f4 0x140edeb60
namespace f4m_140edeb60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140edeb60(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140edeb60

// @f4 0x140edebd0
namespace f4m_140edebd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PlayerAutoAimActorEvent;

template <class T> class BSTValueEventSource;

void FUN_140edc520(BSTValueEventSource<PlayerAutoAimActorEvent>* object);  // BSTValueEventSource<PlayerAutoAimActorEvent>'s destructor

// src: RTTI (slot 0 of BSTValueEventSource<PlayerAutoAimActorEvent>'s vtable, .?AV?$BSTValueEventSource@VPlayerAutoAimActorEvent@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTValueEventSource<PlayerAutoAimActorEvent>* object, unsigned int flags)
{
    FUN_140edc520(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140edebd0

// @f4 0x140edec30
namespace f4m_140edec30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PlayerCommandTypeEvent;

template <class T> class BSTValueEventSource;

void FUN_140edc5b0(BSTValueEventSource<PlayerCommandTypeEvent>* object);  // BSTValueEventSource<PlayerCommandTypeEvent>'s destructor

// src: RTTI (slot 0 of BSTValueEventSource<PlayerCommandTypeEvent>'s vtable, .?AV?$BSTValueEventSource@VPlayerCommandTypeEvent@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTValueEventSource<PlayerCommandTypeEvent>* object, unsigned int flags)
{
    FUN_140edc5b0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140edec30

// @f4 0x140edec90
namespace f4m_140edec90 {
void FUN_140ef2c50(void* map);
void FUN_141b3d920(void* storage);
extern const void* const DAT_142d43848[];
extern const void* const DAT_142d43808[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapUnsignedIntUnsignedChar; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapUnsignedIntUnsignedChar(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d43848;
    FUN_140ef2c50(object);
    *static_cast<const void* const**>(object) = DAT_142d43808;
    FUN_140ef2c50(object);
    FUN_141b3d920(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140edec90

// @f4 0x140eded10
namespace f4m_140eded10 {
void FUN_140ef2c50(void* map);
void FUN_141b3d920(void* storage);
extern const void* const DAT_142d43808[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBaseDFALLNiTMapItemUnsignedIntUnsignedCharUnsignedIntUnsignedChar; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBaseDFALLNiTMapItemUnsignedIntUnsignedCharUnsignedIntUnsignedChar(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d43808;
    FUN_140ef2c50(object);
    FUN_141b3d920(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140eded10

// @f4 0x140eded80
namespace f4m_140eded80 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_140eded80 {
    hkRefPtr_140eded80& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_140eded80& hkRefPtr_140eded80::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace f4m_140eded80

// @f4 0x140ededf0
namespace f4m_140ededf0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}

        void* ScalarDeletingDestructor(unsigned int flags);
    };
}

// src: RTTI (slot 0 of BShkbUtils::GraphInspectionFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* BShkbUtils::GraphInspectionFunctor::ScalarDeletingDestructor(unsigned int flags)
{
    this->BShkbUtils::GraphInspectionFunctor::~GraphInspectionFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140ededf0

// @f4 0x140edee40
namespace f4m_140edee40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct IMovementPlayerControlsFilter;

void FUN_1424ef0d0(IMovementPlayerControlsFilter* object);  // IMovementPlayerControlsFilter's destructor

// src: RTTI (slot 0 of IMovementPlayerControlsFilter's vtable, .?AUIMovementPlayerControlsFilter@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IMovementPlayerControlsFilter* object, unsigned int flags)
{
    FUN_1424ef0d0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140edee40

// @f4 0x140edeea0
namespace f4m_140edeea0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PlayerCharacter;

void FUN_140e986d0(PlayerCharacter* object);  // PlayerCharacter's destructor

// src: RTTI (slot 0 of PlayerCharacter's vtable, .?AVPlayerCharacter@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerCharacter* object, unsigned int flags)
{
    FUN_140e986d0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, true);
    }
    return object;
}
}   // namespace f4m_140edeea0

// @f4 0x140edef00
namespace f4m_140edef00 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_140edef00(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140edef00

// @f4 0x140edef80
namespace f4m_140edef80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}
    };
}

// src: RTTI (.?AVResetJigglerWSModifiersFunctor@?A0x29092335@@; in an anonymous namespace in the original)
class ResetJigglerWSModifiersFunctor : public BShkbUtils::GraphInspectionFunctor {
public:
    virtual ~ResetJigglerWSModifiersFunctor() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of ResetJigglerWSModifiersFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ResetJigglerWSModifiersFunctor::ScalarDeletingDestructor(unsigned int flags)
{
    this->ResetJigglerWSModifiersFunctor::~ResetJigglerWSModifiersFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140edef80

// @f4 0x140edefd0
namespace f4m_140edefd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140780030(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140edefd0(void* apArg1, int apArg2)
{
    FUN_140780030(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140edefd0
