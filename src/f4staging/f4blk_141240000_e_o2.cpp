// src/f4staging/f4blk_141240000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include <cstdint>

// @f4 0x14124e5e0
namespace f4m_14124e5e0 {
extern "C" void* FUN_141d8ce70(void* self);
extern "C" void FUN_141d80640(void* self, void* out);
extern "C" uint32_t FUN_1408245b0();
extern "C" void FUN_140d5a510(void* a, void* b, uint32_t c, uint32_t d);
extern "C" void* DAT_145ac64f0;

extern "C" int FUN_14124e5e0(void* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* rsi = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(self);
    uint32_t edi = 0;
    uint32_t ebx = 0xFFFFFFFFU;
    if (rsi != nullptr) {
        void* rax = FUN_141d8ce70(rsi);
        if (rax != nullptr) {
            uint32_t out;
            FUN_141d80640(rax, &out);
            ebx = out;
            edi = ebx & 0x7f;
            ebx >>= 0x10;
        }
        uint32_t eax = FUN_1408245b0();
        FUN_140d5a510(DAT_145ac64f0, rsi, edi, eax);
    }
    return static_cast<int>(ebx);
}
}   // namespace f4m_14124e5e0

// @f4 0x14124e660
namespace f4m_14124e660 {
extern "C" void* FUN_141d8ce70(void* self);
extern "C" void* FUN_141d80640(void* self, void* out);
extern "C" void FUN_140d5a510(void* a, void* b, uint32_t c, uint32_t d);
extern "C" void* DAT_145ac64f0;

struct Cls_14124e660 {
    void** vtable;
};

extern "C" void FUN_14124e660(Cls_14124e660* self, uint32_t flags)
{
    void* rax = reinterpret_cast<void*(*)(Cls_14124e660*)>(self->vtable[0x8c])(self);
    void* rdi = rax;
    uint32_t ebx = 0;
    void* r = FUN_141d8ce70(rax);
    if (r != nullptr) {
        void* out;
        uint32_t* p = static_cast<uint32_t*>(FUN_141d80640(r, &out));
        ebx = *p & 0x7f;
    }
    FUN_140d5a510(DAT_145ac64f0, rdi, ebx, flags);
}
}   // namespace f4m_14124e660

// @f4 0x14124e6d0
namespace f4m_14124e6d0 {
// Owner of a target reference whose handle is cached when the target changes.
struct TargetTrackingState {
    uint8_t unk00[0x28];
    void* target;
    uint8_t unk30[0x64 - 0x30];
    uint32_t targetHandle;
    uint8_t unk68[0xe8 - 0x68];
    void* lastTarget;
};

extern void* DAT_1459da218;
extern void* DAT_145aa4388;

bool FUN_140f42a90(void* manager);
bool FUN_140024370(void* ref);
uint32_t* FUN_140e0f130(void* ref, uint32_t* handle);
void FUN_14124e860(TargetTrackingState* state, int reason);

// src: reasoned name; refreshes the cached handle when the target changed, then requests an update.
void TargetTrackingState_Refresh(TargetTrackingState* state)
{
    if (state->target && state->target == state->lastTarget) {
        return;
    }
    if (!FUN_140f42a90(DAT_1459da218)) {
        return;
    }
    if (FUN_140024370(DAT_145aa4388)) {
        uint32_t handle;
        state->targetHandle = *FUN_140e0f130(DAT_145aa4388, &handle);
    }
    FUN_14124e860(state, 1);
}
}   // namespace f4m_14124e6d0

// @f4 0x14124e740
namespace f4m_14124e740 {
extern "C" bool FUN_140024370(void* self);
extern "C" void* FUN_140e0f130(void* self, void* out);
extern "C" void* FUN_14124e930(void* self);
extern "C" void FUN_14082e930(void* self, void* arg);
extern "C" void* DAT_145aa4388;
extern "C" int DAT_145aa4390;

struct Cls_14124e740 {
    uint8_t unk00[0x28];
    void* unk28;
    uint8_t unk30[0x34];
    int unk64;
    uint8_t unk68[0x80];
    void* unk_e8;
};

extern "C" void FUN_14124e740(Cls_14124e740* self)
{
    void* rax = self->unk28;
    if (rax != nullptr && rax == self->unk_e8) {
        if (FUN_140024370(DAT_145aa4388)) {
            void* out;
            void* p = FUN_140e0f130(DAT_145aa4388, &out);
            if (self->unk64 == *reinterpret_cast<int*>(p)) {
                self->unk64 = DAT_145aa4390;
            }
        }
    } else {
        return;
    }
    void* r = FUN_14124e930(self);
    FUN_14082e930(self, r);
}
}   // namespace f4m_14124e740

// @f4 0x14124e7b0
namespace f4m_14124e7b0 {
struct Object_14124e7b0
{
    void* FUN_14124e7b0(uint32_t index) const;

    uint8_t unk00[0xE0];
    void* items[1]; // 0xE0
};

// Returns the item at the index.
void* Object_14124e7b0::FUN_14124e7b0(uint32_t index) const
{
    return items[index];
}
}   // namespace f4m_14124e7b0

// @f4 0x14124e7d0
namespace f4m_14124e7d0 {
struct Object_14124e7d0
{
    void* FUN_14124e7d0(uint32_t index) const;

    uint8_t unk00[0xE0];
    void* items[1]; // 0xE0
};

// Returns the item at the index.
void* Object_14124e7d0::FUN_14124e7d0(uint32_t index) const
{
    return items[index];
}
}   // namespace f4m_14124e7d0

// @f4 0x14124e7f0
namespace f4m_14124e7f0 {
// FUN_14124e7f0: true when the current target is set and equals the target stored in the given
// slot.

struct TargetSlots
{
    bool FUN_14124e7f0(unsigned int a_slot) const;

    unsigned char pad00[0x28];
    void* current;
    unsigned char pad30[0xe0 - 0x30];
    void* slots[1];
};

bool TargetSlots::FUN_14124e7f0(unsigned int a_slot) const
{
    return current && current == slots[a_slot];
}
}   // namespace f4m_14124e7f0

// @f4 0x14124e820
namespace f4m_14124e820 {
struct Object_14124e820
{
    void* FUN_14124e820(uint32_t index) const;

    uint8_t unk00[0xE0];
    void* items[1]; // 0xE0
};

// Returns the item at the index.
void* Object_14124e820::FUN_14124e820(uint32_t index) const
{
    return items[index];
}
}   // namespace f4m_14124e820

// @f4 0x14124e840
namespace f4m_14124e840 {
struct Object_14124e840
{
    void* FUN_14124e840(uint32_t index) const;

    uint8_t unk00[0xE0];
    void* items[1]; // 0xE0
};

// Returns the item at the index.
void* Object_14124e840::FUN_14124e840(uint32_t index) const
{
    return items[index];
}
}   // namespace f4m_14124e840

// @f4 0x14124e860
namespace f4m_14124e860 {
uint64_t FUN_14124fd50(uint64_t, uint64_t);
uint64_t FUN_14082e930(uint64_t, uint64_t);
uint64_t FUN_14124ee90(uint64_t, uint64_t);

uint64_t FUN_14124e860(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8) + 0xe0);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value2 == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x110);
        if (!(value2 != value3)) {
            const uint64_t callResult1 = FUN_14124ee90((arg1 + 0x68), value1);
            return value1;
        }
        const uint64_t callResult1 = FUN_14124fd50((arg1 + 0x68), arg1 + 0x28);
        const uint64_t callResult2 = FUN_14082e930(arg1, value1);
        return value1;
    }
    const uint64_t callResult1 = FUN_14124fd50((arg1 + 0x68), arg1 + 0x28);
    const uint64_t callResult2 = FUN_14082e930(arg1, value1);
    return value1;
}
}   // namespace f4m_14124e860

// @f4 0x14124e8d0
namespace f4m_14124e8d0 {
class Counted_14124e8d0
{
public:
    virtual ~Counted_14124e8d0();
    uint32_t pad08;
    uint32_t pad0c;
    volatile long refCount;         // 0x10
};

struct Table_14124e8d0
{
    char pad00[0x78];
    Counted_14124e8d0* items[1];    // 0x78 (from the table at 0x68)

    void FUN_14124fd50(Counted_14124e8d0** current);
};

struct Owner_14124e8d0
{
    char pad00[0x28];
    Counted_14124e8d0* current;     // 0x28
    char pad30[0x68 - 0x30];
    Table_14124e8d0 table;          // 0x68

    Counted_14124e8d0* FUN_14124e8d0(uint32_t index);
};

Counted_14124e8d0* Owner_14124e8d0::FUN_14124e8d0(uint32_t index)
{
    Counted_14124e8d0* item = table.items[index];
    Counted_14124e8d0** slot = &current;
    table.FUN_14124fd50(slot);
    Counted_14124e8d0* old = *slot;
    if (item != old)
    {
        if (item)
            _InterlockedIncrement(&item->refCount);
        *slot = item;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return item;
}
}   // namespace f4m_14124e8d0

// @f4 0x14124e930
namespace f4m_14124e930 {
class Actor;
class NiNode;
class TESCameraState;
struct IdleInputEvent;
struct UserEventEnabledEvent;
struct OtherEventEnabledEvent;

// src: modding community
class TESCamera
{
public:
    virtual ~TESCamera();

private:
    float rotationX;
    float rotationY;
    NiPoint3 translation;
    float zoom;
    NiNode* cameraRoot;
    TESCameraState* currentState;
    bool enabled;
};

// src: RTTI; input time is a reasoned name
class BSInputEventReceiver
{
public:
    virtual ~BSInputEventReceiver();

private:
    uint32_t inputTime;
};

// src: modding community
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

private:
    bool inputEventHandlingEnabled;
};

// src: RTTI; reference count is inferred from intrusive release
struct BSIntrusiveRefCounted
{
    long refCount;
};

// src: PC_PDB_2019 layout
class TESCameraState : public BSInputEventUser, public BSIntrusiveRefCounted
{
private:
    TESCamera& rCamera;
    unsigned int uiID;
};

// src: PC_PDB_2019 type name
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* object)
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};

// src: PC_PDB_2019 type name; pointer access and destruction are inferred
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        RefCountPolicy::Release(pointer);
    }

    T* get() const { return pointer; }

private:
    T* pointer;
};

// src: RTTI; capacity and local storage are inferred from buffer selection
template <size_t ByteCount>
class BSTSmallArrayHeapAllocator
{
public:
    void* data()
    {
        return local ? storage.buffer : storage.heap;
    }

private:
    uint32_t capacity : 31;
    uint32_t local : 1;

    union
    {
        uintptr_t buffer[ByteCount / sizeof(uintptr_t)];
        void* heap;
    } storage;
};

// src: PC_PDB_2019 type name; array operations are inferred from the stack pop
template <class T, size_t InlineCount>
class BSTSmallArray : private BSTSmallArrayHeapAllocator<InlineCount * sizeof(T)>,
                      private BSTArrayBase
{
public:
    bool empty() const { return size == 0; }

    T& back() { return static_cast<T*>(this->data())[size - 1]; }

    void pop_back()
    {
        DestructItems(size - 1, 1);
        --size;
    }

private:
    // src: PC_PDB_2019 member name
    void DestructItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data()) + index;
        for (uint32_t i = 0; i < count; ++i)
            items[i].~T();
    }
};

// src: PC_PDB_2019 base types
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Storage>
class BSTSingletonSDM {};

// src: PC_PDB_2019 member type; handle value is inferred from its representation
template <unsigned IndexBits, unsigned AgeBits>
struct BSUntypedPointerHandle
{
    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle
{
    Handle handle;
};

// src: PC_PDB_2019 layout through CameraStatesA
class PlayerCamera : public TESCamera,
                     public BSInputEventReceiver,
                     public BSTEventSink<IdleInputEvent>,
                     public BSTEventSink<UserEventEnabledEvent>,
                     public BSTEventSink<OtherEventEnabledEvent>,
                     public BSTSingletonSDM<PlayerCamera, BSTSingletonSDMOpStaticBuffer>
{
private:
    TESCameraState* PopState();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;
    BSTSmallArray<BSTSmartPointer<TESCameraState>, 13> TempReturnStatesA;
    BSTSmartPointer<TESCameraState> CameraStatesA[13];
};

// src: PC_PDB_2019 0x14124e930
TESCameraState* PlayerCamera::PopState()
{
    if (!TempReturnStatesA.empty())
    {
        TESCameraState* state = TempReturnStatesA.back().get();
        TempReturnStatesA.pop_back();
        return state;
    }

    return CameraStatesA[0].get();
}
}   // namespace f4m_14124e930

// @f4 0x14124e9d0
namespace f4m_14124e9d0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14124e9d0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_14124e9d0

// @f4 0x14124ea00
namespace f4m_14124ea00 {
void FUN_1400115b0(void *object);

int FUN_14124ea00(void *object) {
  FUN_1400115b0(*reinterpret_cast<void **>(object));
  return 1;
}
}   // namespace f4m_14124ea00

// @f4 0x14124eac0
namespace f4m_14124eac0 {
// Table visitor: hands each non-null value and its key to the table at offset 0x200 of the global manager, and
// never stops the walk early.

struct ManagedTable14124eac0
{
	void FUN_140006a20(void* a_value, uint32_t a_key);
};

struct Manager14124eac0
{
	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	ManagedTable14124eac0 table;  // 200
};

extern Manager14124eac0* DAT_1438ccfd0;

bool FUN_14124eac0(const uint32_t& a_key, void* const& a_value)
{
	if (a_value)
		DAT_1438ccfd0->table.FUN_140006a20(a_value, a_key);
	return false;
}
}   // namespace f4m_14124eac0

// @f4 0x14124eb40
namespace f4m_14124eb40 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14124eb40(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14124eb40

// @f4 0x14124ebd0
namespace f4m_14124ebd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14124ebd0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14124ebd0

// @f4 0x14124ec20
namespace f4m_14124ec20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14124ec20(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14124ec20

// @f4 0x14124eca0
namespace f4m_14124eca0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14124eca0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14124eca0

// @f4 0x14124ecc0
namespace f4m_14124ecc0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_14124ecc0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14124ecc0

// @f4 0x14124ed70
namespace f4m_14124ed70 {
struct EntryFilter14124ed70 { const uint8_t* acceptedType; void** receiver; };
void FUN_140011500(void* receiver, const void* const* entry);

int FUN_14124ed70(const EntryFilter14124ed70* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_140011500(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_14124ed70

// @f4 0x14124edb0
namespace f4m_14124edb0 {
void FUN_1400115b0(void* apArg1);

int FUN_14124edb0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_14124edb0

// @f4 0x14124edf0
namespace f4m_14124edf0 {
struct Form_14124edf0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_14124edf0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_14124edf0** form);

struct Functor_14124edf0
{
    const uint8_t* formType;
    Collector_14124edf0** collector;

    uint32_t operator()(Form_14124edf0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_14124edf0(Functor_14124edf0* self, Form_14124edf0** form)
{
    return (*self)(form);
}
}   // namespace f4m_14124edf0

// @f4 0x14124ee90
namespace f4m_14124ee90 {
extern void* DAT_142d19218;
extern uint32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);

struct Functor_14124ee90 {
    void* m_o0;
    void* m_o8;
};

uint32_t FUN_14124ee90(void* pThis, void* a2) {
    Functor_14124ee90 functor;
    functor.m_o0 = &DAT_142d19218;
    functor.m_o8 = pThis;
    uint32_t cap = *(uint32_t*)pThis & 0x7FFFFFFFU;
    uint32_t idx = FUN_141b10d80((char*)pThis + 0x70, &functor, cap, 8);
    if (idx != 0xFFFFFFFFU) {
        void** arr = (*(uint32_t*)pThis & 0x80000000U) ? (void**)((char*)pThis + 8) : *(void***)((char*)pThis + 8);
        void** slot = &arr[idx];
        if (slot) {
            *slot = a2;
            if (a2) {
                _InterlockedIncrement((long*)((char*)a2 + 0x10));
            }
        }
    }
    return idx;
}
}   // namespace f4m_14124ee90

// @f4 0x14124efb0
namespace f4m_14124efb0 {
uint32_t FUN_14124efb0(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_14124efb0
