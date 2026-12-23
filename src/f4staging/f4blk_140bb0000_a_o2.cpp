// src/f4staging/f4blk_140bb0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <ctype.h>
#include "BSTArray.h"

// @f4 0x140bba170
namespace f4m_140bba170 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x108];
    unsigned char m108; // +0x108
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

Object2* FUN_14082f700(void*, void*);
void FUN_141ac8040(void*);
void FUN_141ac8110(void*);
void* FUN_141ac9a70();
void FUN_141aca5d0(void*, void*, void*, float, int, __int64);

void FUN_140bba170(Object* __restrict apArg1, void* apArg2)
{
    Object2* result = (Object2*)(FUN_14082f700(apArg2, apArg2));
    FUN_141ac8110(&apArg1->m108);
    if (result != 0)
    {
        FUN_141aca5d0((FUN_141ac9a70()), &apArg1->m108, &result->m20, 0.0f, 0x10u, 0);
        FUN_141ac8040(&apArg1->m108);
    }
}
}   // namespace f4m_140bba170

// @f4 0x140bba600
namespace f4m_140bba600 {
struct BSResourceNiBinaryStream {
    struct Functions {
        void (*destroy)(BSResourceNiBinaryStream*);
        bool (*valid)(BSResourceNiBinaryStream*);
    } *functions;
    size_t streamPosition;
    void* stream;
    void* buffer;
    size_t position;
    unsigned lastError;
    bool valid() { return functions->valid(this); }
    void FUN_141b93740(const char* path, bool writeable, void* location, bool flag);
    int FUN_141b93c40(char* dst, unsigned size, int delimiter);
    void FUN_141b93a00();
};
extern char DAT_145a68840[512];
extern const char* DAT_1437822e8;
static char* findNameKey(char* line, char* key) {
    int lineLength = int(strlen(line));
    int keyLength = int(strlen(key));

    for (int start = 0; start < lineLength - keyLength + 1; ++start) {
        int j;
        for (j = 0; j < keyLength; ++j)
            if (tolower(line[start + j]) != tolower(key[j]))
                break;
        if (j == keyLength)
            return line + start;
    }
    return 0;
}
// The configuration option is named "validNameChars".
extern const char DAT_142d25248[15];
void FUN_140bba600() {
    char key[sizeof(DAT_142d25248)];
    memcpy(key, DAT_142d25248, sizeof(key));
    if (!DAT_145a68840[0] && *DAT_1437822e8) {
        BSResourceNiBinaryStream stream;
        stream.FUN_141b93740(DAT_1437822e8, 0, 0, false);
        if (stream.valid()) {
            char line[1024];
            bool found = false;
            while (!found && stream.FUN_141b93c40(line, sizeof(line), '\n')) {
                char* keyAt = findNameKey(line, key);
                if (!keyAt) continue;
                keyAt += sizeof(key) - 1;
                if (strlen(keyAt) < sizeof(DAT_145a68840)) {
                    strcpy_s(DAT_145a68840, sizeof(DAT_145a68840), keyAt);
                    found = true;
                }
            }
        }
        stream.FUN_141b93a00();
    }
}
}   // namespace f4m_140bba600

// @f4 0x140bba850
namespace f4m_140bba850 {
extern void* DAT_1458d0ac8;

void* FUN_14204c3f0();
void FUN_14204cb90(void*, void*, int);

void FUN_140bba850()
{
    void* value = DAT_1458d0ac8;
    FUN_14204cb90(value, FUN_14204c3f0(), 1);
}
}   // namespace f4m_140bba850

// @f4 0x140bba890
namespace f4m_140bba890 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bba890(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bba890

// @f4 0x140bba910
namespace f4m_140bba910 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bba910(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bba910

// @f4 0x140bba9a0
namespace f4m_140bba9a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140bba9a0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140bba9a0

// @f4 0x140bba9c0
namespace f4m_140bba9c0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140bba9c0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140bba9c0

// @f4 0x140bbaa10
namespace f4m_140bbaa10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bbaa10(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140bbaa10

// @f4 0x140bbaa60
namespace f4m_140bbaa60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bbaa60(ManagedObject* const& object)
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
}   // namespace f4m_140bbaa60

// @f4 0x140bbaaf0
namespace f4m_140bbaaf0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140bbaaf0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140bbaaf0

// @f4 0x140bbab40
namespace f4m_140bbab40 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140bbab40(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140bbab40

// @f4 0x140bbab90
namespace f4m_140bbab90 {
struct BSTEventSinkSPECIALMenuEvent_NameChangedEvent;  // BSTEventSink<SPECIALMenuEvent::NameChangedEvent>

// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<SPECIALMenuEvent::NameChangedEvent>*, BSTEventSink<SPECIALMenuEvent::NameChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkSPECIALMenuEvent_NameChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkSPECIALMenuEvent_NameChangedEvent* a, const BSTEventSinkSPECIALMenuEvent_NameChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray& array, BSTEventSinkSPECIALMenuEvent_NameChangedEvent*& key, BSTEventSinkSPECIALMenuEvent_NameChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkSPECIALMenuEvent_NameChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140bbab90

// @f4 0x140bbabf0
namespace f4m_140bbabf0 {
struct BSTEventSinkSPECIALMenuEvent_NameChangedEvent;  // BSTEventSink<SPECIALMenuEvent::NameChangedEvent>

// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray& array, BSTEventSinkSPECIALMenuEvent_NameChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkSPECIALMenuEvent_NameChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140bbabf0

// @f4 0x140bbac50
namespace f4m_140bbac50 {
struct Object {
    virtual void* Destroy(unsigned int flags);
};

Object* FUN_1420f1890(void* memory, void* source, void* argument);
void* FUN_141b0efd0(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void FUN_140bbac50(Object** slot, char* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* created;
    if (memory) {
        if (source)
            source += 8;
        created = FUN_1420f1890(memory, source, argument);
    } else {
        created = 0;
    }
    void* self = &slot;
    if (slot != self) {
        if (created != *slot) {
            if (*slot)
                (*slot)->Destroy(1);
            *slot = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace f4m_140bbac50

// @f4 0x140bbad20
namespace f4m_140bbad20 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140bbad20(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140bbad20

// @f4 0x140bbad60
namespace f4m_140bbad60 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140BBAD60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140BBAD60();
};

// Starts unlocked with empty lists.
LockedLists140BBAD60::LockedLists140BBAD60() : flag(false)
{
}
}   // namespace f4m_140bbad60

// @f4 0x140bbadd0
namespace f4m_140bbadd0 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_140bbb180(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the SPECIALMenu creator with the UI, creating the UI on first use.  src: STRING "SPECIALMenu"
Registration* FUN_140bbadd0(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "SPECIALMenu", FUN_140bbb180, argument);
    return registration;
}
}   // namespace f4m_140bbadd0

// @f4 0x140bbae60
namespace f4m_140bbae60 {
struct BSTEventSinkSPECIALMenuEvent_NameChangedEvent;  // BSTEventSink<SPECIALMenuEvent::NameChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140bbae60();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray::FUN_140bbae60()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140bbae60

// @f4 0x140bbaec0
namespace f4m_140bbaec0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140bbaec0(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140bbaec0

// @f4 0x140bbafc0
namespace f4m_140bbafc0 {
// Scaleform GFx::Value layout: object interface, type tag, object data.
struct GFxValue {
    void* objectInterface;
    unsigned int type;
    void* data;

    bool IsDisplayObject() const { return (type & 0x8f) == 0xa; }
};

struct ConfirmResetPointsCallback {
    char base[0x10];
    GFxValue* root;
};

// GFx::Value::ObjectInterface::Invoke(data, result, name, args, count, isDisplayObject)
extern void FUN_1420b1d20(void* objectInterface, void* data, void* result,
                          const char* name, void* args, size_t count,
                          bool isDisplayObject);

static void Invoke(GFxValue* value, const char* name)
{
    FUN_1420b1d20(value->objectInterface, value->data, NULL, name, NULL, 0,
                  value->IsDisplayObject());
}

void FUN_140bbafc0(ConfirmResetPointsCallback* callback, bool button)
{
    if (!button)
        Invoke(callback->root, "ResetPoints");
    else
        Invoke(callback->root, "CancelReset");
}
}   // namespace f4m_140bbafc0
