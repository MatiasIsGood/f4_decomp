// src/f4staging/f4blk_140690000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <windows.h>
#include "NiPoint3.h"

// @f4 0x1406990c0
namespace f4m_1406990c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406990c0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406990c0

// @f4 0x140699110
namespace f4m_140699110 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140699110(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140699110

// @f4 0x140699180
namespace f4m_140699180 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_140699180(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140699180

// @f4 0x1406991e0
namespace f4m_1406991e0 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_1406991e0(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_1406991e0

// @f4 0x140699220
namespace f4m_140699220 {
// Maps 0 to 0, 5-6 to 2, 7 and 9 to 4, the other values up to 11 to 1, and anything above 11 to 12.
// src: reasoned name
// What the values stand for is not known yet.
int MapCategoryToGroup(int value)
{
    if ((unsigned int)value <= 11) {
        switch (value) {
        case 0:
            return 0;
        case 5:
        case 6:
            return 2;
        case 7:
        case 9:
            return 4;
        default:
            return 1;
        }
    }
    return 12;
}
}   // namespace f4m_140699220

// @f4 0x140699260
namespace f4m_140699260 {
struct FUN_140699260_Entry
{
    uint64_t unk00;
    float    value; // 0x08
};

extern FUN_140699260_Entry* DAT_1437344c0[12];

// Reasoned: the value of one of the 12 table entries, 0 when out of range.
float FUN_140699260(int32_t index)
{
    if ((uint32_t)index <= 11)
        return DAT_1437344c0[index]->value;
    return 0.0f;
}
}   // namespace f4m_140699260

// @f4 0x140699290
namespace f4m_140699290 {
struct Entry {
    uint8_t pad0[0x8];
    float scale;
};

extern Entry* DAT_1437344c0[];

void FUN_140699380(int32_t index, float scale, uint32_t a, uint32_t b);

void FUN_140699290(int32_t index, uint8_t a, uint8_t b)
{
    float scale = 0.0f;
    if ((uint32_t)index <= 0xb)
    {
        scale = DAT_1437344c0[index]->scale;
    }
    FUN_140699380(index, scale, a, b);
}
}   // namespace f4m_140699290

// @f4 0x1406992c0
namespace f4m_1406992c0 {
// The reference-counted instance data at +0x08.  src: PDB 1.10.155
struct InstanceData
{
    virtual void dtr_TBO_InstanceData(__int64 flags) = 0; // +0x00
    uint32_t     refCount; // +0x08
    uint8_t      pad00c[0xe8];
    float        actionPoints; // +0xf4
};

// The object at +0x00.  src: reasoned name
struct WeaponInstance
{
    uint8_t pad000[0x28c];
    float   actionPoints; // +0x28c
    uint8_t pad290[0x3f];
    int8_t  action; // +0x2cf
};

// The weapon with its two nodes.  src: reasoned name
struct Weapon
{
    WeaponInstance* object;       // +0x00
    InstanceData*   instanceData; // +0x08
};

extern "C" float DAT_143734560;

extern "C" float FUN_140699380(int mode, float value, int vats, int special);

// Returns the action points for the selected weapon action and releases the instance data.  src: PDB 1.10.155
float GetWeaponAttackActionPoints(Weapon* self, uint8_t vats, uint8_t special)
{
    WeaponInstance* object = self->object;

    float value;
    if (object != nullptr)
    {
        InstanceData* data = self->instanceData;
        if (data != nullptr)
            value = data->actionPoints;
        else
            value = object->actionPoints;
    }
    else
        value = DAT_143734560;

    int32_t kind = self->object != nullptr ? self->object->action : 0;
    int32_t mode = 12;

    if ((uint32_t)kind <= 11)
    {
        if (kind != 0)
        {
            if (kind <= 4 || (kind > 6 && ((kind - 7) & ~2) != 0))
                mode = 1;
            else if (kind <= 6)
                mode = 2;
            else
                mode = 4;
        }
        else
            mode = 0;
    }

    float result = FUN_140699380(mode, value, vats, special);

    InstanceData* data = self->instanceData;
    if (data != nullptr)
    {
        if (_InterlockedDecrement((long*)&data->refCount) == 0)
            data->dtr_TBO_InstanceData(1);
    }

    return result;
}
}   // namespace f4m_1406992c0

// @f4 0x140699520
namespace f4m_140699520 {
bool FUN_140699520(unsigned int value)
{
    return value <= 0x4u;
}
}   // namespace f4m_140699520

// @f4 0x140699530
namespace f4m_140699530 {
bool FUN_140699530(unsigned int value)
{
    return value <= 0x2u;
}
}   // namespace f4m_140699530

// @f4 0x140699540
namespace f4m_140699540 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140699540(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140699540

// @f4 0x140699550
namespace f4m_140699550 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140699550(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140699550

// @f4 0x1406995d0
namespace f4m_1406995d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406995d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406995d0

// @f4 0x140699660
namespace f4m_140699660 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140699660(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140699660

// @f4 0x140699680
namespace f4m_140699680 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140699680(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140699680

// @f4 0x1406996d0
namespace f4m_1406996d0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1406996d0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406996d0

// @f4 0x140699720
namespace f4m_140699720 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140699720(ManagedObject* const& object)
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
}   // namespace f4m_140699720

// @f4 0x140699820
namespace f4m_140699820 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140699820(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140699820

// @f4 0x140699870
namespace f4m_140699870 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140699870(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140699870

// @f4 0x1406998c0
namespace f4m_1406998c0 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern uint32_t DAT_145a01360;
extern uint32_t DAT_145a01384;
extern uint32_t DAT_145a01390;
extern BSTArrayHeapAllocator DAT_145a01388;
extern BSTArrayBase DAT_145a01398;

struct Effect_1406998c0
{
    uint32_t unk00;
    float x;
    float y;
    float z;
    uint32_t index;
    uint32_t unk14;
};

Effect_1406998c0* FUN_1406998c0(Effect_1406998c0* effect)
{
    effect->unk00 = 0;
    effect->x = DAT_145c08da0;
    effect->y = DAT_145c08da4;
    (&effect->z)[0] = DAT_145c08da8;
    effect->unk14 = 0;

    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)&DAT_145a01384, 1, 0) != 0) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();

    effect->index = DAT_145a01360++;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_145a01388);
    uint32_t slotIndex = DAT_145a01398.AddUninitialized(functor, DAT_145a01390, 8);
    if (slotIndex != (uint32_t)-1) {
        Effect_1406998c0** elements = (Effect_1406998c0**)DAT_145a01388.data;
        Effect_1406998c0** slot = &elements[slotIndex];
        if (slot != 0) {
            *slot = effect;
        }
    }
    _mm_mfence();
    _InterlockedExchange((long*)&DAT_145a01384, 0);
    return effect;
}
}   // namespace f4m_1406998c0

// @f4 0x1406999d0
namespace f4m_1406999d0 {
struct TrackedProcedure
{
    void* dispatch;
    void* registration;
    int32_t registrationIndex;
};

struct ProcedureSettings
{
    uint8_t settingsHeader[0x360];
    uint32_t flags;

    bool ExcludeUnregistered() const
    {
        return (flags >> 1) & 1;
    }
};

extern ProcedureSettings* DAT_145a73360;
extern volatile long DAT_145a01384;
extern TrackedProcedure** DAT_145a01388;
extern uint32_t DAT_145a01398;

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
void FUN_141b10d10(uint32_t* count, void* entries, uint32_t destination,
                   uint32_t source, uint32_t moveCount, uint32_t elementSize);

void FUN_1406999d0(TrackedProcedure* procedure)
{
    if (DAT_145a73360->ExcludeUnregistered() && procedure->registrationIndex == -1)
        return;

    uint32_t retries = 0;
    while (_InterlockedCompareExchange(&DAT_145a01384, 1, 0))
    {
        if (retries < 10000)
        {
            ++retries;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    uint32_t found = uint32_t(-1);
    const uint32_t count = DAT_145a01398;
    uint32_t index = 0;
    if (count)
    {
        TrackedProcedure** entries = DAT_145a01388;
        TrackedProcedure** cursor = entries;
        do
        {
            if (found != uint32_t(-1))
                break;
            if (*cursor == procedure)
                found = index;
            ++cursor;
            ++index;
        } while (index < count);

        if (found != uint32_t(-1))
        {
            const uint32_t available = count - found - 1;
            const uint32_t moveCount = available < 1 ? available : 1;
            FUN_141b10d10(&DAT_145a01398, entries, found, count - moveCount,
                          moveCount, sizeof(*entries));
            --DAT_145a01398;
        }
    }

    _mm_mfence();
    _InterlockedExchange(&DAT_145a01384, 0);
}
}   // namespace f4m_1406999d0

// @f4 0x140699ae0
namespace f4m_140699ae0 {
union Bits_140699ae0 {
    uint32_t integer;   
    float number;       
};

struct Result_140699ae0 {
    uint32_t state;             
    Bits_140699ae0 first;       
    Bits_140699ae0 second;      
    Bits_140699ae0 third;       
    uint32_t token;             
    uint32_t count;             
};

struct Source_140699ae0 {
    uint8_t unk00[0xd0];        
    uint32_t first;             
    uint32_t second;            
    uint32_t third;             
};

extern uint32_t DAT_145a01384;
extern BSTArrayHeapAllocator DAT_145a01388;
extern uint32_t DAT_145a01390;
extern BSTArrayBase DAT_145a01398;
extern uint32_t DAT_145a01360;
extern uint32_t DAT_1438cce04;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

uint32_t* FUN_140d89690(Source_140699ae0* source, uint32_t* out);

Result_140699ae0* FUN_140699ae0(Result_140699ae0* output, Source_140699ae0* source)
{
    uint32_t zero = 0;
    output->state = zero;
    uint32_t scratch;

    if (source != 0) {
        output->first.integer = source->first;
        output->second.integer = source->second;
        output->third.integer = source->third;
        output->state = *FUN_140d89690(source, &scratch);
    } else {
        output->first.number = DAT_145c08da0;
        output->second.number = DAT_145c08da4;
        output->third.number = DAT_145c08da8;
        output->state = DAT_1438cce04;
    }

    output->count = zero;

    uint32_t spins = zero;
    while (_InterlockedCompareExchange(reinterpret_cast<long*>(&DAT_145a01384), 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();

    uint32_t token = DAT_145a01360;
    output->token = token;
    uint32_t capacity = DAT_145a01390;
    ++DAT_145a01360;

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_145a01388);
    uint32_t index = DAT_145a01398.AddUninitialized(functor, capacity, 8);

    if (index != 0xFFFFFFFF) {
        void** items = static_cast<void**>(DAT_145a01388.data);
        void** slot = &items[index];
        if (slot != 0)
            *slot = output;
    }

    _mm_mfence();
    _InterlockedExchange(reinterpret_cast<long*>(&DAT_145a01384), zero);
    return output;
}
}   // namespace f4m_140699ae0

// @f4 0x140699c30
namespace f4m_140699c30 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
protected:
    volatile uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    uint32_t HandleIndex() const { return refCount >> 11; }
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t value;
    uint32_t Index() const { return value & ((1u << IndexBits) - 1); }
    bool SameAge(const BSUntypedPointerHandle& other) const
    {
        return ((value ^ other.value) & (((1u << AgeBits) - 1) << IndexBits)) == 0;
    }
};

typedef BSUntypedPointerHandle<21, 5> UntypedHandle;

class Actor;
template <class T, class Handle> class BSPointerHandle : public Handle {};

struct HandleEntry
{
    enum { kInUse = 1u << 26 };
    UntypedHandle handle;
    BSHandleRefObject* object;
};

extern "C" HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool IsValid(const BSPointerHandle<T, UntypedHandle>& handle)
    {
        bool valid = false;
        const uint32_t index = handle.Index();
        const HandleEntry& entry = DAT_1438cd030[index];
        if ((entry.handle.value & HandleEntry::kInUse) && entry.handle.SameAge(handle))
            valid = entry.object->HandleIndex() == index;
        return valid;
    }
};

class ActorCause
{
public:
    bool IsValid();
private:
    BSPointerHandle<Actor, UntypedHandle> actorHandle;
};

// src: PC_PDB_2019 0x140699c30
bool ActorCause::IsValid()
{
    return BSPointerHandleManagerInterface<Actor, HandleManager>::IsValid(actorHandle);
}
}   // namespace f4m_140699c30

// @f4 0x140699c80
namespace f4m_140699c80 {
struct Object;

struct Object
{
	unsigned int u0;
	float f4;
	float f8;
	float fc;
};

extern unsigned int DAT_1438cce04;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void FUN_140699c80(Object* apThis)
{
	unsigned int v0 = DAT_1438cce04;
	apThis->u0 = v0;
	apThis->f4 = DAT_145c08da0;
	apThis->f8 = DAT_145c08da4;
	float v1 = DAT_145c08da8;
	apThis->fc = v1;
}
}   // namespace f4m_140699c80

// @f4 0x140699cc0
namespace f4m_140699cc0 {
extern "C" void FUN_1406999d0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140699cc0 {
    uint8_t unk00[0x14];
    volatile long refCount;
};

extern "C" void FUN_140699cc0(Cls_140699cc0* self)
{
    if (_InterlockedDecrement(&self->refCount) == 0 && self != nullptr) {
        FUN_1406999d0(self);
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
}
}   // namespace f4m_140699cc0

// @f4 0x140699e20
namespace f4m_140699e20 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, 4 bytes: 21 index bits, 5 age bits)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}

    uint32_t iBits;
};

// src: PC_PDB_2019
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// src: PC_PDB_2019 (only the member this function calls)
class Actor {
public:
    ActorHandle GetActorHandle();
};

// The object a handle entry points to; the upper bits of its reference count hold its handle index.
// Field name is a guess (BSHandleRefObject).
struct HandleRefObject {
    void* vtable;
    uint32_t uiRefCount;
};

// One slot of the handle manager's table (bit 26 = in use, bits 21-25 = age). Field names are guesses.
struct HandleEntry {
    uint32_t uiBits;
    HandleRefObject* pObject;
};

// src: PC_PDB_2019 (class ActorCause, 24 bytes)
class ActorCause {
public:
    static void ClearActor(Actor* apActor);

    ActorHandle hActor;
    NiPoint3 kOrigin;
    int iActorCauseID;
    int iRefCount;
};

// src: PC_PDB_2019 (BSTArrayIterator<T>, the array's iterator, returned by value)
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator=(const BSTArrayIterator& aRhs) { if (this != &aRhs) pEntry = aRhs.pEntry; return *this; }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }

    T* pEntry;
};

// The engine's array template (only what this function uses).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // Guess (not the original form, see the give-up note): begin() written so the iterator stays in memory.
    BSTArrayIterator<T> begin() { BSTArrayIterator<T> kIter(0); kIter = BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(data)); return kIter; }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

// src: PC_PDB_2019 (BSNonReentrantSpinLock, 4 bytes)
struct BSNonReentrantSpinLock {
    void Lock() {
        uint32_t uiSpins = 0;
        while (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            if (uiSpins < 10000) {
                ++uiSpins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }

    volatile long lLock;
};

extern BSNonReentrantSpinLock DAT_145a01384;   // ActorCause kCauseLock
extern BSTArray<ActorCause*, BSTArrayHeapAllocator> DAT_145a01388;     // ActorCause kCauseList
extern HandleEntry DAT_1438cd030[];            // handle manager entries
extern ActorHandle DAT_1438cce04;              // the invalid handle
extern NiPoint3 DAT_145c08da0;                 // NiPoint3 zero

// The handle manager's inline check that a handle still names a live object (name is a guess; the bool it
// returns shows as sete/test in the target).
static inline bool IsHandleValid(const ActorHandle& ahHandle)
{
    const uint32_t uiIndex = ahHandle.iBits & 0x1fffff;
    const HandleEntry& kEntry = DAT_1438cd030[uiIndex];
    if ((kEntry.uiBits & (1 << 26)) == 0 || ((ahHandle.iBits ^ kEntry.uiBits) & 0x3e00000) != 0)
        return false;
    return (kEntry.pObject->uiRefCount >> 11) == uiIndex;
}

// src: PC_PDB_2019 0x140699e20
void ActorCause::ClearActor(Actor* apActor)
{
    ActorHandle ahActor = apActor->GetActorHandle();
    DAT_145a01384.Lock();
    for (ActorCause* pCause : DAT_145a01388) {
        if (IsHandleValid(pCause->hActor) && pCause->hActor.iBits == ahActor.iBits) {
            pCause->hActor = DAT_1438cce04;
            pCause->kOrigin.x = DAT_145c08da0.x;
            pCause->kOrigin.y = DAT_145c08da0.y;
            pCause->kOrigin.z = DAT_145c08da0.z;
        }
    }
    DAT_145a01384.Unlock();
}
}   // namespace f4m_140699e20

// @f4 0x140699f60
namespace f4m_140699f60 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    NiPoint3& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019
class ActorCause
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    ActorHandle hActor;         // 00
    NiPoint3 kOrigin;           // 04
    int32_t iActorCauseID;      // 10
    int32_t iRefCount;          // 14
};

// src: PC_PDB_2019 0x140699f60
void ActorCause::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(kOrigin);
    apSaveGameBuffer->Write(iActorCauseID);
    HandlePointer<Actor> spactor = LookupHandle(hActor);
    apSaveGameBuffer->SaveFormID(spactor.m_pointer, 0);
    if (spactor.m_pointer)
        spactor.m_pointer->DecRefHandle();
}
}   // namespace f4m_140699f60
