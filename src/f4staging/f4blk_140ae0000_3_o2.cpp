// src/f4staging/f4blk_140ae0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140ae3240
namespace f4m_140ae3240 {
struct Request {
    char prefix[0x3c];
    bool disabled;
};

struct Context {
    char prefix[0x10];
    char data;
};

extern Context* DAT_1458cec18;
extern Context* DAT_145a64bf0;
extern Context DAT_145a64cc0;

Context* FUN_140a6b6f0(Context* object, void* context);
void FUN_140ae42b0(void* state, Request* request);

void FUN_140ae3240(Request* request)
{
    if (!request->disabled) {
        Context* context = DAT_145a64bf0;
        if (!context) {
            context = FUN_140a6b6f0(&DAT_145a64cc0, &DAT_1458cec18->data);
            DAT_145a64bf0 = context;
        }
        FUN_140ae42b0(&context->data, request);
    }
}
}   // namespace f4m_140ae3240

// @f4 0x140ae32b0
namespace f4m_140ae32b0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140ae32b0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140ae32b0

// @f4 0x140ae3330
namespace f4m_140ae3330 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140ae3330(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140ae3330

// @f4 0x140ae33c0
namespace f4m_140ae33c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ae33c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ae33c0

// @f4 0x140ae3410
namespace f4m_140ae3410 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ae3410(ManagedObject* const& object)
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
}   // namespace f4m_140ae3410

// @f4 0x140ae3490
namespace f4m_140ae3490 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140ae3490(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ae3490

// @f4 0x140ae34b0
namespace f4m_140ae34b0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140ae34b0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140ae34b0

// @f4 0x140ae3610
namespace f4m_140ae3610 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_140ae3a40(unsigned __int64);

Object* FUN_140ae3610(Object* apThis)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x50, 0, false);
	if (r1)
	{
	unsigned __int64 r2 = FUN_140ae3a40(r1);
	apThis->u0 = r2;
	return apThis;
	}
	apThis->u0 = 0;
	return apThis;
}
}   // namespace f4m_140ae3610

// @f4 0x140ae3680
namespace f4m_140ae3680 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a61b68;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a61bc0;
Owner* FUN_140a40fb0(Pool* pool, Part* part);
void FUN_140ae3fb0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140ae3680(Item* item)
{
    if (!DAT_145a61b68)
        DAT_145a61b68 = FUN_140a40fb0(&DAT_145a61bc0, &DAT_1458cec18->part);
    FUN_140ae3fb0(&DAT_145a61b68->part, item);
}
}   // namespace f4m_140ae3680

// @f4 0x140ae36d0
namespace f4m_140ae36d0 {
struct Manager140ae36d0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140ae36d0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140ae36d0* DAT_145a64bf0;
extern Source140ae36d0* DAT_1458cec18;
extern char DAT_145a64cc0[];
Manager140ae36d0* FUN_140a6b6f0(void* storage, void* source);
void FUN_140ae42b0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140ae36d0(void* item)
{
    Manager140ae36d0* manager = DAT_145a64bf0;
    if (manager == NULL)
    {
        manager = FUN_140a6b6f0(DAT_145a64cc0, DAT_1458cec18->data);
        DAT_145a64bf0 = manager;
    }
    FUN_140ae42b0(manager->items, item);
}
}   // namespace f4m_140ae36d0

// @f4 0x140ae3720
namespace f4m_140ae3720 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a65370;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a653a0;
Owner* FUN_140a7cbe0(Pool* pool, Part* part);
void FUN_140ae45b0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140ae3720(Item* item)
{
    if (!DAT_145a65370)
        DAT_145a65370 = FUN_140a7cbe0(&DAT_145a653a0, &DAT_1458cec18->part);
    FUN_140ae45b0(&DAT_145a65370->part, item);
}
}   // namespace f4m_140ae3720

// @f4 0x140ae3770
namespace f4m_140ae3770 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a620d8;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a62150;
Owner* FUN_140a4a710(Pool* pool, Part* part);
void FUN_140ae48b0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140ae3770(Item* item)
{
    if (!DAT_145a620d8)
        DAT_145a620d8 = FUN_140a4a710(&DAT_145a62150, &DAT_1458cec18->part);
    FUN_140ae48b0(&DAT_145a620d8->part, item);
}
}   // namespace f4m_140ae3770

// @f4 0x140ae37c0
namespace f4m_140ae37c0 {
struct Manager140ae37c0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140ae37c0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140ae37c0* DAT_145a61330;
extern Source140ae37c0* DAT_1458cec18;
extern char DAT_145a61340[];
Manager140ae37c0* FUN_140a35760(void* storage, void* source);
void FUN_140ae4bb0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140ae37c0(void* item)
{
    Manager140ae37c0* manager = DAT_145a61330;
    if (manager == NULL)
    {
        manager = FUN_140a35760(DAT_145a61340, DAT_1458cec18->data);
        DAT_145a61330 = manager;
    }
    FUN_140ae4bb0(manager->items, item);
}
}   // namespace f4m_140ae37c0

// @f4 0x140ae3810
namespace f4m_140ae3810 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a60590;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a608b0;
Owner* FUN_140a12be0(Pool* pool, Part* part);
void FUN_140ae4eb0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140ae3810(Item* item)
{
    if (!DAT_145a60590)
        DAT_145a60590 = FUN_140a12be0(&DAT_145a608b0, &DAT_1458cec18->part);
    FUN_140ae4eb0(&DAT_145a60590->part, item);
}
}   // namespace f4m_140ae3810

// @f4 0x140ae3860
namespace f4m_140ae3860 {
struct Manager140ae3860 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140ae3860 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140ae3860* DAT_145a60570;
extern Source140ae3860* DAT_1458cec18;
extern char DAT_145a606f0[];
Manager140ae3860* FUN_140a12c90(void* storage, void* source);
void FUN_140ae51b0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140ae3860(void* item)
{
    Manager140ae3860* manager = DAT_145a60570;
    if (manager == NULL)
    {
        manager = FUN_140a12c90(DAT_145a606f0, DAT_1458cec18->data);
        DAT_145a60570 = manager;
    }
    FUN_140ae51b0(manager->items, item);
}
}   // namespace f4m_140ae3860

// @f4 0x140ae3a40
namespace f4m_140ae3a40 {
extern "C" void FUN_1420502b0(void* self);
extern "C" void FUN_141b41d40(void* self, int value);
extern "C" void FUN_141b426a0(void* self);
extern "C" void FUN_141b41ca0(void* self);
extern "C" void* DAT_142d1a078;
extern "C" void* DAT_142d1a098;

struct HUDData_140ae3a40 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint8_t unk24[0x4];
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint8_t unk3c;
    uint8_t unk3d[0x3];
    uint64_t unk40;
    uint32_t unk48;
};

extern "C" HUDData_140ae3a40* FUN_140ae3a40(HUDData_140ae3a40* self)
{
    FUN_1420502b0(self);
    self->vtable = &DAT_142d1a078;
    FUN_141b41d40(&self->unk18, 0);
    self->vtable = &DAT_142d1a098;
    self->unk20 = 1;
    FUN_141b426a0(&self->unk28);
    FUN_141b41ca0(&self->unk30);
    self->unk38 = 0;
    self->unk40 = 0;
    self->unk3c = 0;
    self->unk48 = 0;
    return self;
}
}   // namespace f4m_140ae3a40

// @f4 0x140ae3aa0
namespace f4m_140ae3aa0 {
// The base of every HUD data object.  src: RTTI (UIMessage)
class UIMessage {
public:
    void* m_vtable;   // +0x00
    char m_data[0x10];  // +0x08
};

// HUDDataBase vtable.  src: RTTI
extern "C" void* DAT_142d1a078[];

void FUN_1420502b0(void* self) throw();
void FUN_141b41d40(void* self, const char* text) throw();

// A message that carries a HUD data base.  src: RTTI (HUDDataBase)
class HUDDataBase : public UIMessage {
public:
    HUDDataBase(int32_t type);
private:
    char m_name[0x08];  // +0x18  BSFixedString
    int32_t m_type;     // +0x20
};

HUDDataBase::HUDDataBase(int32_t type)
{
    FUN_1420502b0(this);
    *(void**)this = DAT_142d1a078;
    FUN_141b41d40(m_name, 0);
    m_type = type;
}
}   // namespace f4m_140ae3aa0

// @f4 0x140ae3ae0
namespace f4m_140ae3ae0 {
// HUDPerkVaultBoyData::HUDPerkVaultBoyData — src: PC_PDB_2019 0x140ae3ae0
struct S24 {
    void* SwfName;
    void* pSoundForm;
    bool VATSCritAppliedAnim;
    bool VATSCritFilledAnim;
    bool DialogueSpeechChallengeAnim;
};
void FUN_141b41ca0(S24* object);
S24* FUN_140ae3ae0(S24* object) {
    FUN_141b41ca0(object);
    object->pSoundForm = 0;
    object->VATSCritAppliedAnim = false;
    object->VATSCritFilledAnim = false;
    S24* result = object;
    result->DialogueSpeechChallengeAnim = false;
    return result;
}
}   // namespace f4m_140ae3ae0

// @f4 0x140ae3c50
namespace f4m_140ae3c50 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b427e0(void* self);
extern "C" void FUN_142050260(void* self);
extern "C" void* DAT_142d1a098;
extern "C" void* DAT_142c9c110;

extern "C" void FUN_140ae3c50(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142d1a098;
    FUN_141b41e60(p + 0x30);
    FUN_141b427e0(p + 0x28);
    FUN_141b41e60(p + 0x18);
    *reinterpret_cast<void**>(p) = &DAT_142c9c110;
    FUN_142050260(p);
}
}   // namespace f4m_140ae3c50

// @f4 0x140ae3ca0
namespace f4m_140ae3ca0 {
extern "C" {
    void FUN_141b41e60(void* param);
    void FUN_142050260(void* param);
}

extern "C" {
    const void* DAT_142c9c110[];
}

void FUN_140ae3ca0(void* param) {
    FUN_141b41e60((uint8_t*)param + 0x18);
    *(const void**)param = DAT_142c9c110;
    FUN_142050260(param);
}
}   // namespace f4m_140ae3ca0

// @f4 0x140ae3e90
namespace f4m_140ae3e90 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    unsigned char m30; // +0x30
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c9c110[];
extern unsigned char DAT_142d1a098[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);
void* FUN_141b427e0(void*);
void* FUN_142050260(void*);

void* FUN_140ae3e90(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d1a098;
    FUN_141b41e60(&apArg1->m30);
    FUN_141b427e0(&apArg1->m28);
    FUN_141b41e60(&apArg1->m18);
    apArg1->m0 = DAT_142c9c110;
    FUN_142050260(apArg1);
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
}   // namespace f4m_140ae3e90

// @f4 0x140ae3f20
namespace f4m_140ae3f20 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_142050260(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c9c110;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

extern "C" void* FUN_140ae3f20(void* self, int flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_141b41e60(p + 0x18);
    *reinterpret_cast<void**>(p) = &DAT_142c9c110;
    FUN_142050260(p);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, false);
    }
    return p;
}
}   // namespace f4m_140ae3f20

// @f4 0x140ae3fb0
namespace f4m_140ae3fb0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ae3fb0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140ae3fb0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140ae3fb0;
class Unknown140ae3fb0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ae3fb0 {
public:
    virtual ~UnknownSink140ae3fb0();
    virtual int ProcessEvent(const UnknownEvent140ae3fb0* event, Unknown140ae3fb0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ae3fb0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ae3fb0*> sinks;
    BSTArray<UnknownSink140ae3fb0*> pendingRegisters;
    BSTArray<UnknownSink140ae3fb0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140ae3fb0(const UnknownEvent140ae3fb0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ae3fb0::FUN_140ae3fb0(const UnknownEvent140ae3fb0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140ae3fb0
