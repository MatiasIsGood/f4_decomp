// src/f4staging/f4blk_1403d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x1403de000
namespace f4m_1403de000 {
struct HashMap_1403de000
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1403d1760(HashMap_1403de000* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1403dc250(HashMap_1403de000* map);

void FUN_1403de000(HashMap_1403de000* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1403d1760(map, map->entries, keyHash, key, value, &result))
        FUN_1403dc250(map);
}
}   // namespace f4m_1403de000

// @f4 0x1403de090
namespace f4m_1403de090 {
struct HashMap_1403de090
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1403d18d0(HashMap_1403de090* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1403dc320(HashMap_1403de090* map);

void FUN_1403de090(HashMap_1403de090* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1403d18d0(map, map->entries, keyHash, key, value, &result))
        FUN_1403dc320(map);
}
}   // namespace f4m_1403de090

// @f4 0x1403de120
namespace f4m_1403de120 {
struct HashMap_1403de120
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1403d1a40(HashMap_1403de120* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1403dc3f0(HashMap_1403de120* map);

void FUN_1403de120(HashMap_1403de120* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1403d1a40(map, map->entries, keyHash, key, value, &result))
        FUN_1403dc3f0(map);
}
}   // namespace f4m_1403de120

// @f4 0x1403de370
namespace f4m_1403de370 {
// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};


// src: PC_PDB_2019 (class name).  The reference count's low 10 bits count references.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    struct Adopt {
    };

    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    void DecRefCount() { kHandleRef.DecRefCount(); }

    uint64_t uiData08;
    uint64_t uiData10;
    uint64_t uiData18;
    BSHandleRefObject kHandleRef;
};

// BSTArrayHeapAllocator::Allocate and ::Reallocate (bound in the shared symbol map; not declared in BSTArray.h yet)
bool FUN_141b10ff0(BSTArrayHeapAllocator* apAllocator, unsigned int auiCount, unsigned int auiItemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* apAllocator, unsigned int auiMinCount, unsigned int auiFrontCount,
                   unsigned int auiShiftCount, unsigned int auiBackCount, unsigned int auiItemSize);

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i) {
            new (pItem) T();
            ++pItem;
        }
    }
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 0x1403de370
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0) {
        if (this->data) {
            T* pItem = static_cast<T*>(this->data);
            const unsigned int uiCount = size;
            for (unsigned int i = 0; i < uiCount; ++i) {
                pItem->~T();
                ++pItem;
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        bResult = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            bResult = FUN_141b10ff0(this, aiNewSize, sizeof(T));
        } else {
            bResult = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (bResult) {
            ConstructItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructItems(size, aiNewSize - size);
    }
    if (bResult) {
        size = aiNewSize;
    }
    return bResult;
}

template bool BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>::SetSize(unsigned int);
}   // namespace f4m_1403de370

// @f4 0x1403de6c0
namespace f4m_1403de6c0 {
// src: reasoned (16-byte entry)
struct Entry_1403de6c0
{
    uint64_t q[2];
};

// src: reasoned (two parallel fixed arrays)
struct Lists_1403de6c0
{
    void FUN_1403de6c0(uint32_t index, uint32_t end);

    Entry_1403de6c0 entries[10];   // 0x00
    uint64_t        unkA0;
    void*           values[10];    // 0xA8
};

// Opens a gap at the index: moves the entries and values in [index, end) up by one.
void Lists_1403de6c0::FUN_1403de6c0(uint32_t index, uint32_t end)
{
    uint32_t count = end - index;
    if (count)
    {
        memmove_s(entries + index + 1, count * sizeof(Entry_1403de6c0), entries + index, count * sizeof(Entry_1403de6c0));
        memmove_s(values + index + 1, count * sizeof(void*), values + index, count * sizeof(void*));
    }
}
}   // namespace f4m_1403de6c0

// @f4 0x1403de9e0
namespace f4m_1403de9e0 {
// A callback that fills one slot from the packed index and a flag.
// src: reasoned name
typedef float (*SlotCallback)(int32_t index, bool flag);

// The callback the slots are filled from.  src: reasoned name
extern "C" SlotCallback DAT_146721ac0;

// The five computed slot values.  src: reasoned name
extern "C" float DAT_146721b98[5];

// The timing state updated after the slots.  src: reasoned names
extern "C" float DAT_146721ba8;
extern "C" float DAT_146721b9c;
extern "C" float DAT_146721bac;
extern "C" int32_t DAT_146721bb0;
extern "C" float DAT_146721cfc;

// Fills the five slots and advances the timing counters.
// src: reasoned name
void FUN_1403de9e0(bool flag)
{
    for (int32_t i = 0; i < 5; ++i) {
        float value;
        if (DAT_146721ac0 != NULL)
            value = DAT_146721ac0(i, flag);
        else
            value = 0.0f;
        DAT_146721b98[i] = value;
    }

    DAT_146721bac += DAT_146721b9c;
    DAT_146721bb0 = (int32_t)(int64_t)DAT_146721ba8;
    DAT_146721cfc += DAT_146721b9c;
}
}   // namespace f4m_1403de9e0

// @f4 0x1403dea80
namespace f4m_1403dea80 {
// The thread yield used while spinning.  src: reasoned name (Win32 import)
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Spins until the lock is free, then issues a full barrier.  src: reasoned name
void FUN_1403dea80(volatile BSSpinLock* self)
{
    uint32_t spinCount = 0;

    while (self->lockCount != 0)
    {
        if (spinCount < 10000)
        {
            ++spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }

    _mm_mfence();
}
}   // namespace f4m_1403dea80

// @f4 0x1403debe0
namespace f4m_1403debe0 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair FUN_1403debe0();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::FUN_1403debe0() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_1403debe0

// @f4 0x1403dec50
namespace f4m_1403dec50 {
struct StreamBlock
{
    uint8_t data[3072];
    StreamBlock* next;
};

struct StreamIterator
{
    const uint8_t* position;
    const StreamBlock* block;
};

struct BlockStream
{
    StreamBlock* firstBlock;
    StreamBlock* readBlock;
    StreamBlock* writeBlock;
    StreamBlock* lastBlock;
    const uint8_t* begin;
    const uint8_t* end;
    const uint8_t* current;

    StreamIterator FUN_1403dec50() const;
};

StreamIterator BlockStream::FUN_1403dec50() const
{
    StreamIterator endIterator;
    StreamIterator currentIterator;
    const StreamIterator* selected;
    if (current == end)
    {
        const uint8_t* position = end;
        if (lastBlock && position >= lastBlock->data + sizeof(lastBlock->data) && lastBlock->next)
            position = lastBlock->next->data;

        endIterator.position = position;
        endIterator.block = 0;
        selected = &endIterator;
    }
    else
    {
        currentIterator.block = readBlock;
        currentIterator.position = readBlock ? current : 0;
        selected = &currentIterator;
    }
    return *selected;
}
}   // namespace f4m_1403dec50

// @f4 0x1403decc0
namespace f4m_1403decc0 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair FUN_1403decc0();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::FUN_1403decc0() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_1403decc0

// @f4 0x1403ded30
namespace f4m_1403ded30 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_1403ded30(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1403ded30

// @f4 0x1403deda0
namespace f4m_1403deda0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_1403deda0(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1403deda0

// @f4 0x1403dee10
namespace f4m_1403dee10 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_1403dee10(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1403dee10

// @f4 0x1403dee80
namespace f4m_1403dee80 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_1403dee80(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1403dee80

// @f4 0x1403deef0
namespace f4m_1403deef0 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair FUN_1403deef0();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::FUN_1403deef0() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_1403deef0

// @f4 0x1403def60
namespace f4m_1403def60 {
// A bound callback: a function taking a pointer, and the target it is called on (base plus a byte offset).
struct BoundCallback1403def60 {
    void* unk00;
    void* unk08;
    char* base;
    void (*function)(void* target);
    int32_t offset;
};

// Calls the bound function on its target.
void FUN_1403def60(BoundCallback1403def60* callback)
{
    callback->function(callback->base + callback->offset);
}
}   // namespace f4m_1403def60

// @f4 0x1403def70
namespace f4m_1403def70 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_1403def70(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_1403def70

// @f4 0x1403defa0
namespace f4m_1403defa0 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    Element* elements;
    uint8_t unknown010[0x8];
    uint32_t count;
};

Element** FUN_1403defa0(Object* object, Element** result)
{
    if (object->count == 0)
    {
        *result = nullptr;
        return result;
    }
    *result = &object->elements[object->count];
    return result;
}
}   // namespace f4m_1403defa0

// @f4 0x1403defd0
namespace f4m_1403defd0 {
// Private stand-ins (Q5 debt): the table root pointer lives at +0x00 and its
// element index at +0x10; the addressed cell (not its value) is written out.
struct RootObj {
    unsigned long long base;       // 0x00 — qword array pointer
    unsigned long long f08;        // 0x08
    unsigned int index;            // 0x10
};

unsigned long long* FUN_1403defd0(RootObj* src, unsigned long long* dst)
{
    if (src->index == 0) {
        *dst = 0;
        return dst;
    }
    unsigned long long* cells = reinterpret_cast<unsigned long long*>(src->base);
    *dst = reinterpret_cast<unsigned long long>(cells + src->index);
    return dst;
}
}   // namespace f4m_1403defd0
