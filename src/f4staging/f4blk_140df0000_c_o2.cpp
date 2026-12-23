// src/f4staging/f4blk_140df0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140dfc260
namespace f4m_140dfc260 {
struct Ret {
    char m_pad_0x0[0x78];
    void* m_value;
};

extern "C" void* FUN_14006b1f0();
void* FUN_140dfc260() { return *(void**)((char*)FUN_14006b1f0() + 0x78); }
}   // namespace f4m_140dfc260

// @f4 0x140dfc290
namespace f4m_140dfc290 {
struct ActorValueInfo;

// ActorValue  // src: PDB 1.10.155
struct ActorValue
{
    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* pAGGRESSION;
    ActorValueInfo* pAGILITY;
    ActorValueInfo* pAIM_STABILITY;
    ActorValueInfo* pALCHEMY;
    ActorValueInfo* pANIMATION_MULT;
    ActorValueInfo* pARMOR_PERKS;
    ActorValueInfo* pASSISTANCE;
    ActorValueInfo* pATTACK_DAMAGE_MULT;
    ActorValueInfo* pBLINDNESS;
    ActorValueInfo* pBLOCK;
    ActorValueInfo* pBLOODY_MESS;
    ActorValueInfo* pBOW_SPEED_BONUS;
    ActorValueInfo* pBOW_STAGGER_BONUS;
    ActorValueInfo* pBRAIN_CONDITION;
    ActorValueInfo* pCARRY_WEIGHT;
    ActorValueInfo* pCHARISMA;
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
};

ActorValue* FUN_14006b1f0();  // BSTSingletonImplicit<ActorValue>::QInstance

// ActorValue::QCOMBAT_HEALTH_REGEN_MULT  // src: PDB 1.10.155
const ActorValueInfo* FUN_140dfc290()
{
    return FUN_14006b1f0()->pCOMBAT_HEALTH_REGEN_MULT;
}
}   // namespace f4m_140dfc290

// @f4 0x140dfc2b0
namespace f4m_140dfc2b0 {
struct ActorValueInfo140dfc2b0;
// The actor value singletons.
struct ActorValues140dfc2b0 {
    char pad000[0x2d8];
    ActorValueInfo140dfc2b0* value2d8;  // 2D8
};
ActorValues140dfc2b0* FUN_14006b1f0();

// The actor value at slot 0x2d8 of the actor value list.
ActorValueInfo140dfc2b0* FUN_140dfc2b0()
{
    return FUN_14006b1f0()->value2d8;
}
}   // namespace f4m_140dfc2b0

// @f4 0x140dfc310
namespace f4m_140dfc310 {
extern const uint64_t* FUN_14006b1f0();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot1D8() {
    return FUN_14006b1f0()[59];
}
}   // namespace f4m_140dfc310

// @f4 0x140dfc330
namespace f4m_140dfc330 {
extern const uint64_t* FUN_14006b1f0();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot2D0() {
    return FUN_14006b1f0()[90];
}
}   // namespace f4m_140dfc330

// @f4 0x140dfc350
namespace f4m_140dfc350 {
struct ActorValueInfo;

// ActorValue  // src: PDB 1.10.155
struct ActorValue
{
    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* pAGGRESSION;
    ActorValueInfo* pAGILITY;
    ActorValueInfo* pAIM_STABILITY;
    ActorValueInfo* pALCHEMY;
    ActorValueInfo* pANIMATION_MULT;
    ActorValueInfo* pARMOR_PERKS;
    ActorValueInfo* pASSISTANCE;
    ActorValueInfo* pATTACK_DAMAGE_MULT;
    ActorValueInfo* pBLINDNESS;
    ActorValueInfo* pBLOCK;
    ActorValueInfo* pBLOODY_MESS;
    ActorValueInfo* pBOW_SPEED_BONUS;
    ActorValueInfo* pBOW_STAGGER_BONUS;
    ActorValueInfo* pBRAIN_CONDITION;
    ActorValueInfo* pCARRY_WEIGHT;
    ActorValueInfo* pCHARISMA;
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
    ActorValueInfo* pCONFIDENCE;
    ActorValueInfo* pCRITICAL_CHANCE;
    ActorValueInfo* pDAMAGE_RESISTANCE;
    ActorValueInfo* pDEAFNESS;
    ActorValueInfo* pENCHANTING;
    ActorValueInfo* pENDURANCE;
    ActorValueInfo* pENDURANCE_CONDITION;
    ActorValueInfo* pEXPERIENCE;
    ActorValueInfo* pHEALTH;
    ActorValueInfo* pHEAL_RATE_MULT;
};

ActorValue* FUN_14006b1f0();  // BSTSingletonImplicit<ActorValue>::QInstance

// ActorValue::QHEAL_RATE_MULT  // src: PDB 1.10.155
const ActorValueInfo* FUN_140dfc350()
{
    return FUN_14006b1f0()->pHEAL_RATE_MULT;
}
}   // namespace f4m_140dfc350

// @f4 0x140dfc380
namespace f4m_140dfc380 {
extern const uint64_t* FUN_14006b1f0();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot2C0() {
    return FUN_14006b1f0()[88];
}
}   // namespace f4m_140dfc380

// @f4 0x140dfc3a0
namespace f4m_140dfc3a0 {
extern const uint64_t* FUN_14006b1f0();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot1C8() {
    return FUN_14006b1f0()[57];
}
}   // namespace f4m_140dfc3a0

// @f4 0x140dfc3c0
namespace f4m_140dfc3c0 {
extern const uint64_t* FUN_14006b1f0();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot2C8() {
    return FUN_14006b1f0()[89];
}
}   // namespace f4m_140dfc3c0

// @f4 0x140dfc3e0
namespace f4m_140dfc3e0 {
extern const uint64_t* FUN_14006b1f0();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot2B8() {
    return FUN_14006b1f0()[87];
}
}   // namespace f4m_140dfc3e0

// @f4 0x140dfc410
namespace f4m_140dfc410 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_140dfc410(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140dfc410

// @f4 0x140dfc5c0
namespace f4m_140dfc5c0 {
void FUN_140dfc5c0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140dfc5c0

// @f4 0x140dfc6a0
namespace f4m_140dfc6a0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140dfc5c0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140dfc6a0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140dfc6a0(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140dfc5c0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140dfc6a0

// @f4 0x140dfc920
namespace f4m_140dfc920 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140dfc920(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140dfc920

// @f4 0x140dfc970
namespace f4m_140dfc970 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140dfc970(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140dfc970

// @f4 0x140dfc9c0
namespace f4m_140dfc9c0 {
struct Object;
struct Owner;
Owner* FUN_140e07b30(Object* object);
void FUN_140e0e060(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140dfc9c0(Object* object)
{
    FUN_140e0e060(FUN_140e07b30(object), object);
}
}   // namespace f4m_140dfc9c0

// @f4 0x140dfc9f0
namespace f4m_140dfc9f0 {
// Returns a manager singleton.
void* FUN_140e07b30();
void FUN_140e0e4a0(void* manager, void* item);

// Hand `item` to the singleton returned by FUN_140e07b30.
void FUN_140dfc9f0(void* item)
{
    FUN_140e0e4a0(FUN_140e07b30(), item);
}
}   // namespace f4m_140dfc9f0

// @f4 0x140dfca20
namespace f4m_140dfca20 {
void* FUN_140e07b30();
void FUN_140e0d840(void* apThis, void** apValue);

void FUN_140dfca20(void* apValue)
{
	void* pValue = apValue;
	FUN_140e0d840(FUN_140e07b30(), &pValue);
}
}   // namespace f4m_140dfca20

// @f4 0x140dfca50
namespace f4m_140dfca50 {
struct Object;
struct Owner;
Owner* FUN_140e07bd0(Object* object);
void FUN_140e0e210(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140dfca50(Object* object)
{
    FUN_140e0e210(FUN_140e07bd0(object), object);
}
}   // namespace f4m_140dfca50

// @f4 0x140dfca80
namespace f4m_140dfca80 {
struct Object;
struct Owner;
Owner* FUN_140e07bd0(Object* object);
void FUN_140e0e640(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140dfca80(Object* object)
{
    FUN_140e0e640(FUN_140e07bd0(object), object);
}
}   // namespace f4m_140dfca80

// @f4 0x140dfcab0
namespace f4m_140dfcab0 {
struct Object_140dfcab0
{
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460();
    virtual void unk468();
    virtual void unk470();
    virtual void unk478();
    virtual void unk480();
    virtual void unk488();
    virtual void unk490();
    virtual void unk498();
    virtual void unk4a0();
    virtual void unk4a8();
    virtual void unk4b0();
    virtual void unk4b8();
    virtual void unk4c0();
    virtual void unk4c8();
    virtual void unk4d0();
    virtual void unk4d8();
    virtual void unk4e0();
    virtual void unk4e8();
    virtual void unk4f0();
    virtual void unk4f8();
    virtual void unk500();
    virtual void unk508();
    virtual void unk510();
    virtual void unk518();
    virtual void unk520();
    virtual void unk528();
    virtual void unk530();
    virtual void unk538();
    virtual void unk540();
    virtual void unk548();
    virtual void unk550();
    virtual void unk558();
    virtual void unk560();
    virtual void unk568();
    virtual void unk570();
    virtual void unk578();
    virtual void unk580();
    virtual void unk588();
    virtual void unk590();
    virtual void unk598();
    virtual void unk5a0();
    virtual void unk5a8();
    virtual void unk5b0();
    virtual void unk5b8();
    virtual void unk5c0();
    virtual void unk5c8();
    virtual void unk5d0();
    virtual void unk5d8();
    virtual void unk5e0();
    virtual void unk5e8();
    virtual void unk5f0();
    virtual void unk5f8();
    virtual bool unk600(bool flag);
    virtual void unk608();
    virtual void unk610();
    virtual void unk618();
    virtual void unk620();
    virtual void unk628();
    virtual void unk630();
    virtual void unk638();
    virtual void unk640();
    virtual void unk648();
    virtual void unk650();
    virtual void unk658();
    virtual void unk660();
    virtual void unk668();
    virtual void unk670();
    virtual void unk678();
    virtual void unk680();
    virtual void unk688();
    virtual void unk690();
    virtual void unk698();
    virtual void unk6a0();
    virtual void unk6a8();
    virtual void unk6b0();
    virtual void unk6b8();
    virtual void unk6c0();
    virtual void unk6c8();
    virtual void unk6d0();
    virtual void unk6d8();
    virtual void unk6e0();
    virtual void unk6e8();
    virtual void unk6f0();
    virtual void unk6f8();
    virtual void unk700();
    virtual void unk708();
    virtual void unk710();
    virtual void unk718();
    virtual void unk720();
    virtual void unk728();
    virtual void unk730();
    virtual void unk738();
    virtual void unk740();
    virtual void unk748();
    virtual void unk750();
    virtual void unk758();
    virtual void unk760();
    virtual void unk768();
    virtual void unk770();
    virtual void unk778();
    virtual void unk780();
    virtual void unk788();
    virtual void unk790();
    virtual void unk798();
    virtual void unk7a0();
    virtual void unk7a8();
    virtual void unk7b0();
    virtual void unk7b8();
    virtual void unk7c0();
    virtual void unk7c8();
    virtual void unk7d0();
    virtual void unk7d8();
    virtual void unk7e0();
    virtual void unk7e8();
    virtual bool unk7f0();
};

bool FUN_140d71fa0(Object_140dfcab0* self, bool flag);
void FUN_140d7a370(Object_140dfcab0* self);

void FUN_140dfcab0(Object_140dfcab0* self, uint8_t enable)
{
    uint32_t flags = *(uint32_t*)((uint8_t*)self + 0x43c);
    uint8_t wasSet = (uint8_t)((flags >> 5) & 1);

    if (enable)
        flags |= 0x20;
    else
        flags &= 0xFFFFFFDF;
    *(uint32_t*)((uint8_t*)self + 0x43c) = flags;

    if (wasSet && !enable)
    {
        if (!self->unk7f0())
        {
            if (FUN_140d71fa0(self, true))
            {
                if (!self->unk600(false))
                {
                    FUN_140d7a370(self);
                }
            }
        }
    }
}
}   // namespace f4m_140dfcab0

// @f4 0x140dfcb30
namespace f4m_140dfcb30 {
class TESCombatStyle;
class ExtraDataList
{
public:
    TESCombatStyle* GetCombatStyle() const;
};

class Actor;
namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& akActor);
    TESCombatStyle* GetCombatStyle();
}

class TESActorBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual TESCombatStyle* GetCombatStyle() const;
};

class CombatProcessData
{
public:
    char pad[0x68];
    TESCombatStyle* pCombatStyle;   // 0x68
};

class AIProcessMiddle
{
public:
    char pad[0x20];
    CombatProcessData* pData;       // 0x20
};

class Actor
{
public:
    TESCombatStyle* GetCombatStyle() const;
    TESActorBase* GetActorBase() const;

    virtual void v0();
    char pad8[0xf8];
    ExtraDataList* spExtraList;      // 0x100
    char pad108[0x1f8];
    AIProcessMiddle* pCurrentProcess;   // 0x300
};

// src: PC_PDB_2019 0x140dfcb30
TESCombatStyle* Actor::GetCombatStyle() const
{
    TESCombatStyle* pStyle = spExtraList->GetCombatStyle();
    if (pStyle)
        return pStyle;
    if (PowerArmor::QActorInPowerArmor(*this))
    {
        pStyle = PowerArmor::GetCombatStyle();
        if (pStyle)
            return pStyle;
    }
    if (pCurrentProcess && pCurrentProcess->pData)
    {
        pStyle = pCurrentProcess->pData->pCombatStyle;
        if (pStyle)
            return pStyle;
    }
    return GetActorBase()->GetCombatStyle();
}
}   // namespace f4m_140dfcb30

// @f4 0x140dfcbb0
namespace f4m_140dfcbb0 {
void FUN_1400973b0(char*);
void FUN_14089ea60(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140dfcbb0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x100));
    FUN_1400973b0(value1);
    char* value3 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*, uint32_t)>(arg0))[13](arg0, 0x80000000);
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x328));
    if (value5 != 0) {
        FUN_14089ea60(value5);
    }
}
}   // namespace f4m_140dfcbb0

// @f4 0x140dfcd80
namespace f4m_140dfcd80 {
class BGSEquipIndex {
public:
  unsigned int uiIndex;
};

class BSFixedString {
  const char *data;
public:
  BSFixedString(const char *) throw();
  ~BSFixedString() throw();
  unsigned int QLength() const throw();
  const char *QString() const throw();
};

class NiObject {
public:
  NiObject *Clone() throw();
  virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
  virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
  virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
  virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
  virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
  virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
  virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
  virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
  virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
  virtual void v44();
};

class NiAVObject : public NiObject {
public:
  virtual void SetAppCulled(bool abAppCulled);
  virtual NiAVObject *GetObjectByName(const BSFixedString &arName);
};

class NiNode : public NiAVObject {};

class TaskQueueInterface {
public:
  void QueueNodeAttach(NiAVObject *__restrict apChildNode, NiNode *__restrict apNewParetNode,
                       bool abFirstAvailable, bool abUpdateProperties) throw();
};
extern TaskQueueInterface *DAT_145ac64f0;

class TESBoundObject {};
class TESAmmo : public TESBoundObject {
public:
  unsigned char pad00[0x80];
  BSFixedString ShortDesc;
  unsigned char pad88[0x16c - 0x88];
  unsigned char cFlags;
  bool GetPlayable() const { return ((cFlags >> 1) & 1) == 0; }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pObject;
};
class BipedAnim;
class Actor;

class AIProcess {
public:
  NiNode *GetQuiverBone(const BSTSmartPointer<BipedAnim> &aspBiped) throw();
  NiNode *GetWeaponBone(const Actor &arActor, const BSTSmartPointer<BipedAnim> &aspBiped,
                        BGSEquipIndex aEquipIndex) throw();
};

extern TESAmmo *FUN_140db4ea0(Actor *self, BGSEquipIndex aEquipIndex) throw();

class TESObjectREFR {
public:
  virtual void v00();
  unsigned int GetInventoryObjectCount(const TESBoundObject *apObject) const throw();
};

class PlayerCharacter {
public:
  static bool IsGodMode() throw();
};
extern Actor *DAT_1459d6fd0;
extern int DAT_1436e2c58;
extern BSFixedString DAT_1458d4f68;
extern BSFixedString DAT_1458d4f10;

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
protected:
  static void UpdateInitState(char *, unsigned *) throw();
  void Deallocate(void *, bool) throw();
public:
  static __forceinline void Free(void *apMem) {
    if (DAT_1438cce00 != 2)
      UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    reinterpret_cast<MemoryManager *>(DAT_1438cc980)->Deallocate(apMem, false);
  }
};

class BSString {
public:
  char *pString;
  unsigned short sLen, sMaxLen;
  BSString() : pString(0), sLen(0), sMaxLen(0) {}
};
extern int FormatBSString(BSString *, const char *, ...) throw();

class Actor : public TESObjectREFR {
public:
  unsigned char pad08[0x300 - 8];
  AIProcess *pCurrentProcess;
  virtual void AttachArrow(const BSTSmartPointer<BipedAnim> &aspBiped, BGSEquipIndex aEquipIndex) throw();
};

// src: PC_PDB_2019 0x140dfcd80
void Actor::AttachArrow(const BSTSmartPointer<BipedAnim> &aspBiped, BGSEquipIndex aEquipIndex) {
  NiNode *pQuiverBone = pCurrentProcess->GetQuiverBone(aspBiped);
  NiNode *pWeaponBone = pCurrentProcess->GetWeaponBone(*this, aspBiped, aEquipIndex);
  TESAmmo *pAmmo = FUN_140db4ea0(this, aEquipIndex);
  if (pQuiverBone && pWeaponBone && pAmmo && pAmmo->GetPlayable() && pAmmo->ShortDesc.QLength()) {
    NiAVObject *pArrow = pQuiverBone->GetObjectByName(DAT_1458d4f68);
    if (pArrow) {
      DAT_145ac64f0->QueueNodeAttach(static_cast<NiAVObject *>(pArrow->Clone()), pWeaponBone, true, false);
      if (this == DAT_1459d6fd0 && !PlayerCharacter::IsGodMode() && (pAmmo->cFlags & 4)) {
        unsigned int uiCount = GetInventoryObjectCount(pAmmo);
        if (uiCount != 1) {
          if ((int)uiCount > DAT_1436e2c58)
            return;
          BSString arrowName;
          FormatBSString(&arrowName, "%s%d", DAT_1458d4f10.QString(), uiCount - 1);
          char *pText = arrowName.pString;
          pArrow = pQuiverBone->GetObjectByName(BSFixedString(pText ? pText : ""));
          if (pText)
            MemoryManager::Free(pText);
        }
        if (pArrow)
          pArrow->SetAppCulled(true);
      }
    }
  }
}
}   // namespace f4m_140dfcd80

// @f4 0x140dfcf70
namespace f4m_140dfcf70 {
class BGSEquipIndex {
public:
  unsigned int uiIndex;
};

class BSFixedString {
  const char *data;
public:
  BSFixedString(const char *) throw();
  ~BSFixedString() throw();
  unsigned int QLength() const throw();
  const char *QString() const throw();
};

class NiObject {
public:
  NiObject *Clone() throw();
  virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
  virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
  virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
  virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
  virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
  virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
  virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
  virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
  virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
  virtual void v44();
};

class NiAVObject : public NiObject {
public:
  virtual void SetAppCulled(bool abAppCulled);
  virtual NiAVObject *GetObjectByName(const BSFixedString &arName);
};

class NiNode : public NiAVObject {
public:
  unsigned char pad008[0x134 - 8];
  unsigned short usChildCount;
  unsigned short GetChildCount() const { return usChildCount; }
};

class TaskQueueInterface {
public:
  void QueueNodeAttach(NiAVObject *__restrict apChildNode, NiNode *__restrict apNewParetNode,
                       bool abFirstAvailable, bool abUpdateProperties) throw();
  void QueueNodeRemoveAllChildren(NiNode *__restrict apNode) throw();
};
extern TaskQueueInterface *DAT_145ac64f0;

class TESBoundObject {};
class TESAmmo : public TESBoundObject {
public:
  unsigned char pad00[0x80];
  BSFixedString ShortDesc;
  unsigned char pad88[0x16c - 0x88];
  unsigned char cFlags;
  bool GetPlayable() const { return ((cFlags >> 1) & 1) == 0; }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pObject;
};
class BipedAnim;
class Actor;

class AIProcess {
public:
  NiNode *GetQuiverBone(const BSTSmartPointer<BipedAnim> &aspBiped) throw();
  NiNode *GetWeaponBone(const Actor &arActor, const BSTSmartPointer<BipedAnim> &aspBiped,
                        BGSEquipIndex aEquipIndex) throw();
};

extern TESAmmo *FUN_140db4ea0(Actor *self, BGSEquipIndex aEquipIndex) throw();

class TESObjectREFR {
public:
  virtual void v00();
  unsigned int GetInventoryObjectCount(const TESBoundObject *apObject) const throw();
};

class PlayerCharacter {
public:
  static bool IsGodMode() throw();
};
extern Actor *DAT_1459d6fd0;
extern int DAT_1436e2c58;
extern BSFixedString DAT_1458d4f68;
extern BSFixedString DAT_1458d4f10;

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
protected:
  static void UpdateInitState(char *, unsigned *) throw();
  void Deallocate(void *, bool) throw();
public:
  static __forceinline void Free(void *apMem) {
    if (DAT_1438cce00 != 2)
      UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    reinterpret_cast<MemoryManager *>(DAT_1438cc980)->Deallocate(apMem, false);
  }
};

class BSString {
public:
  char *pString;
  unsigned short sLen, sMaxLen;
  BSString() : pString(0), sLen(0), sMaxLen(0) {}
};
extern int FormatBSString(BSString *, const char *, ...) throw();

class Actor : public TESObjectREFR {
public:
  unsigned char pad08[0x300 - 8];
  AIProcess *pCurrentProcess;
  virtual void DetachArrow(const BSTSmartPointer<BipedAnim> &aspBiped, BGSEquipIndex aEquipIndex) throw();
};

// src: PC_PDB_2019 0x140dfcf70
void Actor::DetachArrow(const BSTSmartPointer<BipedAnim> &aspBiped, BGSEquipIndex aEquipIndex) {
  NiNode *pQuiverBone = pCurrentProcess->GetQuiverBone(aspBiped);
  TESAmmo *pAmmo = FUN_140db4ea0(this, aEquipIndex);
  if (pQuiverBone && pAmmo) {
    NiAVObject *pArrow = pQuiverBone->GetObjectByName(DAT_1458d4f68);
    if (pArrow && this == DAT_1459d6fd0 && !PlayerCharacter::IsGodMode() && (pAmmo->cFlags & 4)) {
      unsigned int uiCount = GetInventoryObjectCount(pAmmo);
      if (uiCount != 1) {
        if ((int)uiCount > DAT_1436e2c58)
          goto weapon;
        BSString arrowName;
        FormatBSString(&arrowName, "%s%d", DAT_1458d4f10.QString(), uiCount - 1);
        char *pText = arrowName.pString;
        pArrow = pQuiverBone->GetObjectByName(BSFixedString(pText ? pText : ""));
        if (pText)
          MemoryManager::Free(pText);
      }
      if (pArrow)
        pArrow->SetAppCulled(false);
    }
  }
weapon:
  NiNode *pWeaponBone = pCurrentProcess->GetWeaponBone(*this, aspBiped, aEquipIndex);
  if (pWeaponBone && pWeaponBone->GetChildCount())
    DAT_145ac64f0->QueueNodeRemoveAllChildren(pWeaponBone);
}
}   // namespace f4m_140dfcf70
