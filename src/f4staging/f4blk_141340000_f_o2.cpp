// src/f4staging/f4blk_141340000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x14134f5b0
namespace f4m_14134f5b0 {
struct ArrayHeap;
struct ArrayCount;
void FUN_141b10fd0(ArrayHeap* heap) throw();
void FUN_141b10d00(ArrayCount* count) throw();

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { FUN_141b10fd0(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { FUN_141b10d00(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// A value (starts at zero) and an array.  src: reasoned name
struct Tracker14134f5b0 {
    uint32_t value;
    Array array;

    Tracker14134f5b0();
};

Tracker14134f5b0::Tracker14134f5b0()
    : value(0)
{
}
}   // namespace f4m_14134f5b0

// @f4 0x14134f5f0
namespace f4m_14134f5f0 {
// The end marks of the hash maps.  src: reasoned (.data)
extern uint32_t DAT_1436d5504;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace GameScript {
namespace {
// The scripts waiting for a quest stage to start, and their items.  src: modding community (Buffout 4 PDB, name);
// layout src: reasoned
class WaitingOnQuestStageItemScripts {
public:
    WaitingOnQuestStageItemScripts();

    uint32_t count;
    BSTArray scripts;
    BSTHashMap<&DAT_1436d5504> items;
    uint32_t pending;
};
}

// src: modding community (Buffout 4 PDB)
WaitingOnQuestStageItemScripts::WaitingOnQuestStageItemScripts() : count(0), pending(0)
{
}
}
}   // namespace f4m_14134f5f0

// @f4 0x14134f680
namespace f4m_14134f680 {
struct ArrayHeap;
struct ArrayCount;
void FUN_141b10fd0(ArrayHeap* heap) throw();
void FUN_141b10d00(ArrayCount* count) throw();

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { FUN_141b10fd0(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { FUN_141b10d00(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// A value (starts at zero) and an array.  src: reasoned name
struct Tracker14134f680 {
    uint32_t value;
    Array array;

    Tracker14134f680();
};

Tracker14134f680::Tracker14134f680()
    : value(0)
{
}
}   // namespace f4m_14134f680

// @f4 0x14134f6d0
namespace f4m_14134f6d0 {
class Shared {
public:
    virtual void Destroy(uint32_t flags);
    int32_t refCount;
};

struct Slot {
    uint64_t unk00;
    uint64_t unk08;
    Shared* object;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

class SlotArray_FUN_14134f6d0 : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_14134f6d0();
};

void SlotArray_FUN_14134f6d0::FUN_14134f6d0()
{
    if (data) {
        uint32_t count = size;
        if (count) {
            size_t n = count;
            Slot* slot = (Slot*)data;
            do {
                Shared* object = slot->object;
                if (object) {
                    if (_InterlockedDecrement((long*)&object->refCount) == 0)
                        object->Destroy(1);
                }
                ++slot;
                --n;
            } while (n);
        }
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14134f6d0

// @f4 0x14134f750
namespace f4m_14134f750 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedEntry {
    void* key;
    RefCountedObject* value;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

void FUN_14134f750(RefCountedArray* array)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedEntry* entry = static_cast<RefCountedEntry*>(array->allocator.data);
            do {
                RefCountedObject* object = entry->value;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}
}   // namespace f4m_14134f750

// @f4 0x14134f9b0
namespace f4m_14134f9b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_14134f6d0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14134f9b0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_14134f6d0((value1 + 0x8));
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_14134f9b0

// @f4 0x14134fa10
namespace f4m_14134fa10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_1401249a0(char*);
void FUN_14134f750(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14134fa10(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_1401249a0((value1 + 0x28));
            FUN_14134f750((value1 + 0x8));
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_14134fa10

// @f4 0x14134fa70
namespace f4m_14134fa70 {
extern int DAT_1438cce00; extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* state);
void FUN_14134e1b0(void* p, void (*fn)(), bool flag); void FUN_141352550();
struct SharedBlock_14134fa70 { volatile long refCount; uint32_t pad; uint64_t pad2; char data[1]; };
struct SharedHolder_14134fa70 { void* owner; SharedBlock_14134fa70* block; void Release(); };
void SharedHolder_14134fa70::Release() { SharedBlock_14134fa70* b = block; if (b && _InterlockedDecrement(&b->refCount) == 0) { FUN_14134e1b0(b->data, &FUN_141352550, true); if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00); ((MemoryManager*)DAT_1438cc980)->Deallocate(b, false); } }
}   // namespace f4m_14134fa70

// @f4 0x14134fad0
namespace f4m_14134fad0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_14134f6d0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14134fad0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_14134f6d0((value1 + 0x8));
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_14134fad0

// @f4 0x14134fb30
namespace f4m_14134fb30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_14134f6d0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14134fb30(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_14134f6d0((value1 + 0x8));
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_14134fb30

// @f4 0x14134fb90
namespace f4m_14134fb90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_1401249a0(char*);
void FUN_14134f750(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14134fb90(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_1401249a0((value1 + 0x28));
            FUN_14134f750((value1 + 0x8));
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_14134fb90

// @f4 0x14134fc00
namespace f4m_14134fc00 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct ValueList { void* entries; };
struct SharedValues
{
    long references;
    uint32_t flags;
    void* type;
    ValueList values;
};
struct ValueHandle
{
    void* type;
    SharedValues* shared;
    void* value;
};

void FUN_141352550(void* value);
void FUN_14134e1b0(ValueList* values, void (*releaseValue)(void*), bool releaseStorage);

void FUN_14134fc00(ValueHandle* handle)
{
    SharedValues* shared = handle->shared;
    handle->value = 0;
    if (shared && !_InterlockedDecrement(&shared->references))
    {
        FUN_14134e1b0(&shared->values, FUN_141352550, true);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0f2e0(&DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_14134fc00

// @f4 0x14134fc70
namespace f4m_14134fc70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_14134f6d0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14134fc70(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_14134f6d0((value1 + 0x8));
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_14134fc70

// @f4 0x14134fd80
namespace f4m_14134fd80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_14134f6d0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14134fd80(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_14134f6d0((value1 + 0x8));
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_14134fd80

// @f4 0x14134fde0
namespace f4m_14134fde0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_1401249a0(char*);
void FUN_14134f750(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14134fde0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_1401249a0((value1 + 0x28));
            FUN_14134f750((value1 + 0x8));
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_14134fde0

// @f4 0x14134fe40
namespace f4m_14134fe40 {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int DAT_1438cce00;
extern unsigned char DAT_141352550[];
extern MemoryManager DAT_1438cc980;

extern "C" long _InterlockedDecrement(long* addend);

void FUN_14134e1b0(uint8_t* object, unsigned char* info, bool flag);
void FUN_141b0f450(MemoryManager* pool, int* state);
void FUN_141b0f2e0(MemoryManager* pool, void* object, int flags);

void FUN_14134fe40(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    FUN_14134e1b0(&object->unknown010, DAT_141352550, true);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_14134fe40

// @f4 0x14134fea0
namespace f4m_14134fea0 {
// A reference-counted record: the count is followed by the array payload.
struct RefCountedArray {
    volatile long refCount;
    uint32_t reserved;
    char array[8]; // payload managed by the array destructor
};

// Smart-pointer-like wrapper that owns one of these records.
struct ArrayHandle {
    RefCountedArray* record;
};

// Global memory manager and its one-time initialization state.
struct MemoryManager {
    char storage[0x440];
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_14134f6d0(void* array);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, uint32_t aligned);

// Releases the record held by the handle, destroying and freeing it when the
// last reference goes away.
void FUN_14134fea0(ArrayHandle* handle)
{
    RefCountedArray* record = handle->record;
    if (record == nullptr)
        return;

    if (_InterlockedDecrement(&record->refCount) != 0)
        return;

    FUN_14134f6d0(&record->array);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, record, 0);
}
}   // namespace f4m_14134fea0

// @f4 0x14134ffa0
namespace f4m_14134ffa0 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x8 and +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    First first;
    char unknown009[0x1f];
    Second second;

    void FUN_14134ffa0();
};

void FUN_1401249a0(Second* second);
void FUN_14134f750(First* first);

// Tears the members down, last first.
void Owner::FUN_14134ffa0()
{
    FUN_1401249a0(&second);
    FUN_14134f750(&first);
}
}   // namespace f4m_14134ffa0
