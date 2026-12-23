// src/f4staging/f4blk_140e90000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"

// @f4 0x140e90030
namespace f4m_140e90030 {
struct HandleObject_140e90030
{
    virtual ~HandleObject_140e90030();
    virtual void DeleteThis();
    long references;
    void release()
    {
        if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Ref_140e90030
{
    char pad00[0x20];
    HandleObject_140e90030 handle;
};


struct Info_140e90030
{
    char pad00[0x20];
    char data20[8];
    uint8_t flags28;            // 0x28
};

struct Request_140e90030
{
    void* target;               // 0x00
    uint32_t kind;              // 0x08
    char pad0c[4];
    const char* name;           // 0x10
};

extern const char DAT_142c4bb83[];

void FUN_140023870(void* handle, Ref_140e90030** out);
Info_140e90030* FUN_14082fd90();
void FUN_142486d40(Request_140e90030* req);

struct Sink_140e90030
{
    virtual void Slot0();
    virtual int FUN_140e90030(void* event);
    Ref_140e90030* actor;       // 0x08
};

int Sink_140e90030::FUN_140e90030(void* event)
{
    Ref_140e90030* ref = 0;
    FUN_140023870(event, &ref);
    Ref_140e90030* a = actor;
    Ref_140e90030* r = ref;
    if (a && a == r)
    {
        Info_140e90030* info = FUN_14082fd90();
        if (info && (info->flags28 & 1))
        {
            Request_140e90030 req;
            req.kind = 0;
            req.target = info->data20;
            req.name = DAT_142c4bb83;
            FUN_142486d40(&req);
        }
    }
    if (r)
        r->handle.release();
    return 0;
}
}   // namespace f4m_140e90030

// @f4 0x140e900d0
namespace f4m_140e900d0 {
extern "C" void FUN_140c2ed60(void* self, void* arg);
extern "C" void FUN_140e90770(void* self, void* arg);

extern "C" void FUN_140e900d0(void* self, void* arg)
{
    if (arg == nullptr) {
        return;
    }
    uint8_t* p = reinterpret_cast<uint8_t*>(arg);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10) = arg;
    FUN_140c2ed60(p + 0x4C8, self);
    FUN_140e90770(p + 0x520, reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace f4m_140e900d0

// @f4 0x140e90120
namespace f4m_140e90120 {
// Description passed with the release request.
extern char DAT_142c4bb83[];

// Arguments of the release callback.
struct ReleaseArgs
{
    void* object;   // +0x00
    int reason;     // +0x08
    void* info;     // +0x10
};

void FUN_142486d40(ReleaseArgs* args);

// Object whose owned pointer is cleared by this function.
struct Owner
{
    char reserved[0x18];
    void* owned;    // +0x18
};

void FUN_140e90120(Owner* owner)
{
    void* target = owner->owned;
    if (target) {
        ReleaseArgs args;
        args.object = (char*)target + 0x20;
        args.reason = 2;
        args.info = DAT_142c4bb83;
        FUN_142486d40(&args);
        owner->owned = 0;
    }
}
}   // namespace f4m_140e90120

// @f4 0x140e90170
namespace f4m_140e90170 {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void FUN_140d09aa0(unsigned __int64, unsigned __int64, unsigned int);

void FUN_140e90170(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140d09aa0(auiArg1, apThis->u18, 0);
}
}   // namespace f4m_140e90170

// @f4 0x140e90190
namespace f4m_140e90190 {
extern "C" void FUN_140d06bc0(void* self, void* out);
extern "C" void* FUN_140152c90(uint32_t handle);
extern "C" void* FUN_142936c62(void* obj, void* type, void* srcType, void* targetType, int flags);
extern "C" void FUN_142486d40(void* self);
extern "C" uint8_t DAT_142c4bb83;
extern "C" uint8_t DAT_1436d1390;
extern "C" uint8_t DAT_1436cb140;

struct Cls_140e90190 {
    uint8_t unk00[0x18];
    void* unk18;
};

struct Ref_140e90190 {
    uint8_t unk00[0x20];
};

extern "C" void FUN_140e90190(Cls_140e90190* self, void* arg)
{
    uint32_t handle = 0;
    FUN_140d06bc0(arg, &handle);
    void* obj = FUN_140152c90(handle);
    void* cast = FUN_142936c62(obj, nullptr, &DAT_1436cb140, &DAT_1436d1390, 0);
    void* rbx = cast;
    void* old = self->unk18;
    if (old != rbx) {
        void* a;
        if (old != nullptr) {
            a = reinterpret_cast<uint8_t*>(old) + 0x20;
        } else {
            a = nullptr;
        }
        uint8_t* rbp = &DAT_142c4bb83;
        uint8_t buf[0x20];
        *reinterpret_cast<void**>(buf) = a;
        *reinterpret_cast<uint32_t*>(buf + 8) = 2;
        *reinterpret_cast<void**>(buf + 0x10) = rbp;
        FUN_142486d40(buf);
        void* b;
        if (rbx != nullptr) {
            b = reinterpret_cast<uint8_t*>(rbx) + 0x20;
        } else {
            b = nullptr;
        }
        *reinterpret_cast<void**>(buf) = b;
        *reinterpret_cast<uint32_t*>(buf + 8) = 0;
        *reinterpret_cast<void**>(buf + 0x10) = rbp;
        FUN_142486d40(buf);
        self->unk18 = rbx;
    }
}
}   // namespace f4m_140e90190

// @f4 0x140e90270
namespace f4m_140e90270 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140e90270(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140e90270

// @f4 0x140e902f0
namespace f4m_140e902f0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e902f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e902f0

// @f4 0x140e90380
namespace f4m_140e90380 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140e90380(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140e90380

// @f4 0x140e903a0
namespace f4m_140e903a0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140e903a0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e903a0

// @f4 0x140e903f0
namespace f4m_140e903f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e903f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e903f0

// @f4 0x140e90440
namespace f4m_140e90440 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e90440(ManagedObject* const& object)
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
}   // namespace f4m_140e90440

// @f4 0x140e90510
namespace f4m_140e90510 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140e90510(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140e90510

// @f4 0x140e90560
namespace f4m_140e90560 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140e90560(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140e90560

// @f4 0x140e905b0
namespace f4m_140e905b0 {
struct BSTEventSinkBGSActorDeathEvent;  // BSTEventSink<BGSActorDeathEvent>

// BSTArray<BSTEventSink<BGSActorDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSActorDeathEvent>*, BSTEventSink<BGSActorDeathEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSActorDeathEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSActorDeathEvent* a, const BSTEventSinkBGSActorDeathEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBGSActorDeathEventPtrArray& array, BSTEventSinkBGSActorDeathEvent*& key, BSTEventSinkBGSActorDeathEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSActorDeathEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140e905b0

// @f4 0x140e90610
namespace f4m_140e90610 {
struct BSTEventSinkBGSActorDeathEvent;  // BSTEventSink<BGSActorDeathEvent>

// BSTArray<BSTEventSink<BGSActorDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBGSActorDeathEventPtrArray& array, BSTEventSinkBGSActorDeathEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSActorDeathEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140e90610

// @f4 0x140e90690
namespace f4m_140e90690 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140e90690(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140e90690

// @f4 0x140e906f0
namespace f4m_140e906f0 {
struct BSTEventSinkBGSActorDeathEvent;  // BSTEventSink<BGSActorDeathEvent>

// BSTArray<BSTEventSink<BGSActorDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSActorDeathEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSActorDeathEvent*));
}
}   // namespace f4m_140e906f0

// @f4 0x140e90740
namespace f4m_140e90740 {
struct BSTEventSinkBGSActorDeathEvent;  // BSTEventSink<BGSActorDeathEvent>

// BSTArray<BSTEventSink<BGSActorDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSActorDeathEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBGSActorDeathEvent*));
}
}   // namespace f4m_140e90740

// @f4 0x140e90770
namespace f4m_140e90770 {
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
void FUN_140e90770(EventSinkLists* source, void* sink)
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
}   // namespace f4m_140e90770

// @f4 0x140e90920
namespace f4m_140e90920 {
void FUN_140e90920(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140e90920

// @f4 0x140e90a80
namespace f4m_140e90a80 {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned short u10;
};

void FUN_141ba6410();

void FUN_140e90a80(void*, Arg1* apArg1)
{
	FUN_141ba6410();
	apArg1->u10 = apArg1->u10 & 0xfff7;
}
}   // namespace f4m_140e90a80

// @f4 0x140e90ab0
namespace f4m_140e90ab0 {
struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned char uiValue;
};
extern void* DAT_142d42bf8[];
void FUN_141ba68d0(Object* apThis);

Object* FUN_140e90ab0(Object* apThis)
{
	FUN_141ba68d0(apThis);
	apThis->pVtable = DAT_142d42bf8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_140e90ab0

// @f4 0x140e90b00
namespace f4m_140e90b00 {
extern "C" void* FUN_141b97e00(void* self, void* type);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint32_t size, uint32_t align, bool a);
extern "C" void FUN_141ba68d0(void* self);
extern "C" void* DAT_145ac7aa0;
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" uint8_t DAT_142d42bf8;

struct Cls_140e90b00 {
    uint8_t unk00[0x10];
    uint16_t flags;
    uint8_t unk12[0x36];
    uint8_t unk48;
};

extern "C" void FUN_140e90b00(Cls_140e90b00* self)
{
    if (self == nullptr) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(self);
    void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(self);
    if (r == nullptr) {
        return;
    }
    void** vtbl2 = *reinterpret_cast<void***>(r);
    void* obj = reinterpret_cast<void*(*)(void*)>(vtbl2[4])(r);
    if (obj == nullptr) {
        return;
    }
    void* found = FUN_141b97e00(obj, &DAT_145ac7aa0);
    if (found != nullptr) {
        *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(found) + 0x10) |= 8;
        *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(found) + 0x48) = 1;
        return;
    }
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x50, 0, false);
    void* nb;
    if (mem != nullptr) {
        FUN_141ba68d0(mem);
        *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(mem) + 0x48) = 0;
        *reinterpret_cast<void**>(mem) = &DAT_142d42bf8;
        nb = mem;
    } else {
        nb = nullptr;
    }
    void** nvtbl = *reinterpret_cast<void***>(nb);
    reinterpret_cast<void(*)(void*, void*)>(nvtbl[0x2b])(nb, obj);
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(nb) + 0x10) |= 8;
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(nb) + 0x48) = 1;
}
}   // namespace f4m_140e90b00

// @f4 0x140e90bf0
namespace f4m_140e90bf0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual __int64 s4();
};

extern unsigned char DAT_142c17530[];
extern unsigned char DAT_142c17538[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern unsigned char DAT_1458d4e98;
extern unsigned char DAT_1458d4ea0[];
extern unsigned char DAT_145ac7a68[];
extern unsigned char DAT_145ac7a70[];
extern unsigned char DAT_145ac7a78[];
extern "C" __int64 FUN_14013ec10(__int64, __int64);
extern "C" __int64 FUN_140408580(__int64);
extern "C" __int64 FUN_141b0efd0(__int64, int, int, int);
__declspec(noalias) void FUN_141b0f450(__int64, __int64);
extern "C" __int64 FUN_141c0f840(__int64);

void FUN_140e90bf0(__int64 a0, int unusedArg2)
{
    unsigned int v1004;
    
    unsigned char v1006;
    __int64 v1008;
    __int64 v1014;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1030;
    
    __int64 v1040;
    
    __int64 v1046;
    __int64 v1055;
    
    __int64 v1061;
    unsigned int v1070;
    __int64 v1071;
    __int64 v1076;
    
    __int64 v1086;
    __int64 v1100;
    __int64 v1101;
    unsigned int v1115;
    __int64 v1116;
    unsigned int v1117;
    unsigned int v1118;
    __int64 v1123;
    __int64 v1133;
    __int64 v1132;
    __int64 v1134;
    __int64 v1135;
    unsigned char t1;
    v1004 = (unsigned int)(*(unsigned char*)((char*)((__int64)(a0)) + 16));
    
    v1006 = (unsigned char)((unsigned char)(v1004) >> (unsigned char)3);
    t1 = (v1006 & (unsigned char)1);
    if ((v1006 & t1) != (unsigned char)0) {
        if ((unsigned char)*(unsigned char*)((char*)((__int64)(a0)) + 72) != (unsigned char)0) {
            *(unsigned char*)((char*)((__int64)(a0)) + 72) = (unsigned char)((unsigned char)0);
            return;
        }
        v1008 = (__int64)((*(__int64*)((char*)((__int64)(a0)) + 56)));
        if (v1008 != (__int64)0) {
            (*(__int64*)((char*)(v1008)));
            v1014 = (__int64)((vc0*)(v1008))->s4();
            v1023 = (__int64)(v1014);
            if (v1014 == (__int64)0) goto L140e90c51;
            if ((unsigned short)*(unsigned short*)((char*)(v1014) + 306) <= (unsigned short)0) goto L140e90c51;
            auto t2 = *(__int64*)((char*)(v1014) + 296);
            v1024 = (__int64)(t2);
            v1025 = (__int64)(*(__int64*)((char*)(v1024)));
            goto L140e90c53;
        }
        v1023 = (unsigned int)((int)0);
        L140e90c51:;
        v1025 = (unsigned int)((unsigned int)0);
        L140e90c53:;
        v1030 = (__int64)FUN_141c0f840((__int64)(v1025));
        
        if (v1030 != (__int64)0) {
            v1040 = (__int64)((__int64)(&DAT_1458d4e98));
            
            v1046 = (__int64)FUN_14013ec10((__int64)(v1030), (__int64)(v1040));
            if (v1046 != (__int64)0) {
                if ((int)*(int*)((char*)(v1046) + 104) != (int)1) {
                    v1055 = (__int64)((__int64)DAT_1458d4ea0);
                    
                    v1061 = (__int64)FUN_14013ec10((__int64)(v1030), (__int64)(v1055));
                    if (v1061 != (__int64)0) {
                        if ((int)*(int*)((signed char*)(v1061) + 104) != (int)1) {
                            v1070 = (unsigned int)((int)65527);
                            v1071 = (__int64)(v1023);
                            *(unsigned short*)((char*)(a0) + 16) &= (unsigned short)(v1070);
                            v1076 = (__int64)FUN_140408580((__int64)(v1071));
                            
                            if (v1076 != (__int64)0) {
                                v1086 = (__int64)((__int64)DAT_145ac7a78);
                                ((void (*)(__int64))((__int64)(*(__int64*)DAT_142c17538)))((__int64)(v1086));
                                if ((__int64)(*(__int64*)DAT_145ac7a68) != (__int64)0) {
                                    if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                                        v1100 = (__int64)((__int64)DAT_1438cce00);
                                        v1101 = ((__int64)DAT_1438cc980);
                                        FUN_141b0f450((__int64)(v1101), (__int64)(v1100));
                                    }
                                    v1115 = (int)((unsigned int)0);
                                    v1116 = (__int64)((__int64)DAT_1438cc980);
                                    v1117 = (unsigned int)((unsigned int)0);
                                    v1118 = (unsigned int)(v1115 + (unsigned int)16);
                                    v1123 = (__int64)FUN_141b0efd0((__int64)(v1116), (int)((int)(v1118)), (int)((int)(v1117)), (int)((int)(v1115)));
                                    v1132 = (__int64)(v1123);
                                    if (v1123 != (__int64)0) {
                                        v1133 = (__int64)((__int64)(*(__int64*)DAT_145ac7a68));
                                        *(__int64*)((char*)(v1123) + 8) = (__int64)((__int64)0);
                                        *(__int64*)((char*)(v1123)) = (__int64)(v1133);
                                    } else {
                                        v1132 = (unsigned int)((unsigned int)0);
                                    }
                                    v1134 = (__int64)((__int64)(*(__int64*)DAT_145ac7a70));
                                    *(__int64*)((char*)(v1132) + 8) = (__int64)(v1134);
                                    *(__int64*)DAT_145ac7a70 = (__int64)(v1132);
                                }
                                *(__int64*)DAT_145ac7a68 = (__int64)(v1076);
                                v1135 = (__int64)((__int64)DAT_145ac7a78);
                                ((void (*)(__int64))((__int64)(*(__int64*)DAT_142c17530)))((__int64)(v1135));
                            }
                        }
                    }
                }
            }
        }
    }
    return;
}
}   // namespace f4m_140e90bf0

// @f4 0x140e90d70
namespace f4m_140e90d70 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();
void FUN_1400aa8e0(BSSimpleList<class TESObjectREFR*>* node) throw();

class TESObjectREFR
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
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void Reenable();
};

extern BSSimpleList<TESObjectREFR*> DAT_145ac7a68;   // DoorsToReenable

class BSDoorHavokController
{
public:
    static void ReenableDoors();
};

// src: PC_PDB_2019 0x140e90d70
void BSDoorHavokController::ReenableDoors()
{
    BSSimpleList<TESObjectREFR*>* node = DAT_145ac7a68.m_pkNext;
    TESObjectREFR* item = DAT_145ac7a68.m_item;
    while (node || item)
    {
        item->Reenable();
        node = DAT_145ac7a68.m_pkNext;
        if (node)
        {
            DAT_145ac7a68.m_pkNext = node->m_pkNext;
            DAT_145ac7a68.m_item = node->m_item;
            node->m_pkNext = 0;
            FUN_1400aa8e0(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(node, false);
        }
        else
        {
            DAT_145ac7a68.m_item = 0;
        }
        item = DAT_145ac7a68.m_item;
        node = DAT_145ac7a68.m_pkNext;
    }
}
}   // namespace f4m_140e90d70

// @f4 0x140e90e20
namespace f4m_140e90e20 {
// src: PC_PDB_2019 0x140e90e20
class TESObjectREFR;extern BSSimpleList<TESObjectREFR*>DAT_145ac7a68;
extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void FUN_141b0f2e0(void*,bool);};extern Heap DAT_1438cc980;void FUN_1400aa8e0(BSSimpleList<TESObjectREFR*>*);
class BSDoorHavokController:public BSSimpleList<TESObjectREFR*>{public:static void ReleaseDoor(TESObjectREFR*);};
void BSDoorHavokController::ReleaseDoor(TESObjectREFR*apSetting){if(apSetting){BSSimpleList<TESObjectREFR*>*next=DAT_145ac7a68.m_pkNext;if(next||DAT_145ac7a68.m_item){BSSimpleList<TESObjectREFR*>*current=&DAT_145ac7a68;BSSimpleList<TESObjectREFR*>*previous=current;while(current){if(current->m_item==apSetting)break;previous=current;current=current->m_pkNext;}if(current){if(current==&DAT_145ac7a68){if(next){DAT_145ac7a68.m_pkNext=next->m_pkNext;DAT_145ac7a68.m_item=next->m_item;next->m_pkNext=0;FUN_1400aa8e0(next);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(next,false);}else DAT_145ac7a68.m_item=0;}else{previous->m_pkNext=current->m_pkNext;current->m_pkNext=0;FUN_1400aa8e0(current);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(current,false);}}}
}}
}   // namespace f4m_140e90e20

// @f4 0x140e90f50
namespace f4m_140e90f50 {
struct T {
    virtual void t0();
    virtual void t1();
    virtual void t2();
    virtual void t3();
    virtual void* r4();
};
struct A {
    void* unk00; void* unk08; void* unk10; void* unk18;
    void* unk20; void* unk28; void* unk30;
    T* unk38;
};
bool FUN_140e90f50(A* self) {
    T* t = self->unk38;
    return t ? t->r4() != nullptr : false;
}
}   // namespace f4m_140e90f50

// @f4 0x140e90f90
namespace f4m_140e90f90 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e90f90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e90f90
