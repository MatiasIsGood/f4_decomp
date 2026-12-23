// src/f4staging/f4blk_1418b0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1418b1000
namespace f4m_1418b1000 {
// The iStateTaggingFunctor vtable.  src: RTTI (??_7iStateTaggingFunctor...)
extern "C" char DAT_142dce638[];

// The tagging functor.  src: PC_PDB_2019
struct iStateTaggingFunctor
{
    void* m_pVtable;   // 0x00
};

// The tagging parameters.  src: PC_PDB_2019
struct TaggingConfiguration
{
    float m_f0;            // 0x00
    unsigned char m_b4;    // 0x04
    unsigned char m_b5;    // 0x05
    unsigned char m_b6;    // 0x06
    unsigned char m_b7;    // 0x07
    unsigned char m_b8;    // 0x08
    unsigned char m_b9;    // 0x09
    unsigned char m_bA;    // 0x0a
    unsigned char m_bB;    // 0x0b
    unsigned char m_bC;    // 0x0c
};

// Runs the graph inspection.  src: PC_PDB_2019
extern "C" bool FUN_14172aff0(TaggingConfiguration* a1, void* a2, iStateTaggingFunctor* a3);

// Tags the state machines for the character.
// src: PC_PDB_2019
bool FUN_1418b1000(void* arCharacterToLink)
{
    TaggingConfiguration taggingConfiguration;
    taggingConfiguration.m_f0 = 0.0f;
    taggingConfiguration.m_b4 = 0;
    taggingConfiguration.m_b5 = 1;
    taggingConfiguration.m_b6 = 1;
    taggingConfiguration.m_b7 = 1;
    taggingConfiguration.m_b8 = 0;
    taggingConfiguration.m_b9 = 1;
    taggingConfiguration.m_bB = 0;
    taggingConfiguration.m_bC = 0;
    taggingConfiguration.m_bA = 1;

    iStateTaggingFunctor taggingFunctor;
    taggingFunctor.m_pVtable = DAT_142dce638;

    return FUN_14172aff0(&taggingConfiguration, arCharacterToLink, &taggingFunctor);
}
}   // namespace f4m_1418b1000

// @f4 0x1418b1070
namespace f4m_1418b1070 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1418b1070(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1418b1070

// @f4 0x1418b1100
namespace f4m_1418b1100 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1418b1100 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1418b1100 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1418b1100* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1418b1100* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1418b1100(void* context, Entry1418b1100** item)
{
    EntryManager1418b1100* manager = DAT_1438ccfd0;
    Entry1418b1100* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1418b1100

// @f4 0x1418b1150
namespace f4m_1418b1150 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1418b1150(ManagedObject* const& object)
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
}   // namespace f4m_1418b1150

// @f4 0x1418b11d0
namespace f4m_1418b11d0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void FUN_1418b11d0(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_1418b11d0

// @f4 0x1418b1240
namespace f4m_1418b1240 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_1418b1240(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1418b1240

// @f4 0x1418b1280
namespace f4m_1418b1280 {
void FUN_1418b1280(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg3 + 0x43);
    if (value1 != 0x15) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg3 + 0x90);
    if (value2 == 0) {
        return;
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x43);
    if (value3 != 4) {
        return;
    }
    *reinterpret_cast<uint64_t*>(value2 + 0x30) = 8;
    return;
}
}   // namespace f4m_1418b1280

// @f4 0x1418b12b0
namespace f4m_1418b12b0 {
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

// src: RTTI (.?AVSearchAllStateMachineChildrenFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class SearchAllStateMachineChildrenFunctor : public BShkbUtils::GraphInspectionFunctor {
    public:
        virtual ~SearchAllStateMachineChildrenFunctor() {}
    };
}

// src: RTTI (.?AViStateTaggingFunctor@?A0x027b6e5d@@; in an anonymous namespace in the original)
class iStateTaggingFunctor : public BShkbUtils::SearchAllStateMachineChildrenFunctor {
public:
    virtual ~iStateTaggingFunctor() {}
};

// src: RTTI (slot 0 of iStateTaggingFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(iStateTaggingFunctor* object, unsigned int flags)
{
    object->iStateTaggingFunctor::~iStateTaggingFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1418b12b0

// @f4 0x1418b1490
namespace f4m_1418b1490 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_1418b1490(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1418b1490

// @f4 0x1418b1510
namespace f4m_1418b1510 {
struct Object
{
    void* unknown000;
    uint32_t unknown008;
    uint32_t unknown00c;
    uint8_t unknown010;
};

void FUN_1417c88c0(uint8_t* field, uint8_t value, uint32_t count);
void FUN_1418b1890(Object* object, void* source, uint32_t count);

Object* FUN_1418b1510(Object* object, void* source, uint32_t count)
{
    object->unknown00c = 0x80000000;
    object->unknown000 = nullptr;
    object->unknown008 = 0;
    FUN_1417c88c0(&object->unknown010, object->unknown008, count);
    FUN_1418b1890(object, source, count);
    return object;
}
}   // namespace f4m_1418b1510

// @f4 0x1418b1570
namespace f4m_1418b1570 {
struct Object
{
    void* unknown000;
    uint32_t unknown008;
    uint32_t unknown00c;
    uint8_t unknown010;
};

void FUN_1417c88c0(uint8_t* field, uint8_t value, uint32_t count);
void FUN_1418b1960(Object* object, void* source, uint32_t count);

Object* FUN_1418b1570(Object* object, void* source, uint32_t count)
{
    object->unknown00c = 0x80000000;
    object->unknown000 = nullptr;
    object->unknown008 = 0;
    FUN_1417c88c0(&object->unknown010, object->unknown008, count);
    FUN_1418b1960(object, source, count);
    return object;
}
}   // namespace f4m_1418b1570

// @f4 0x1418b1890
namespace f4m_1418b1890 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkStringPtr_1418b1890
{
    const char* p;
};

void FUN_1414b0120(hkStringPtr_1418b1890* self, const char* s) throw();
void FUN_1414b0180(hkStringPtr_1418b1890* self, const hkStringPtr_1418b1890* o) throw();
void FUN_1414b01c0(hkStringPtr_1418b1890* self) throw();

struct Index_1418b1890
{
    void FUN_1417c8ee0(uint64_t value, int64_t index);
    char data[8];
};

struct hkArrayBase_1418b1890
{
    hkStringPtr_1418b1890* m_data;      // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
    Index_1418b1890 index;              // 0x10

    void FUN_1418b1890(const char** names, int count);
};

void FUN_1414d7200(hkMemoryAllocator* alloc, void* array, int elemSize);

void hkArrayBase_1418b1890::FUN_1418b1890(const char** names, int count)
{
    for (int i = 0; i < count; ++i)
    {
        int64_t old = m_size;
        hkStringPtr_1418b1890 tmp;
        FUN_1414b0120(&tmp, names[i]);
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            FUN_1414d7200(&DAT_14382a4d0, this, 8);
        hkStringPtr_1418b1890* slot = &m_data[m_size];
        if (slot)
            FUN_1414b0180(slot, &tmp);
        ++m_size;
        FUN_1414b01c0(&tmp);
        index.FUN_1417c8ee0((uint64_t)m_data[old].p & ~1ULL, old);
    }
}
}   // namespace f4m_1418b1890

// @f4 0x1418b1960
namespace f4m_1418b1960 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkStringPtr_1418b1960
{
    const char* p;
};

void FUN_1414b0120(hkStringPtr_1418b1960* self, const char* s) throw();
void FUN_1414b0180(hkStringPtr_1418b1960* self, const hkStringPtr_1418b1960* o) throw();
void FUN_1414b01c0(hkStringPtr_1418b1960* self) throw();

struct Index_1418b1960
{
    void FUN_1417c8ee0(uint64_t value, int64_t index);
    char data[8];
};

struct hkArrayBase_1418b1960
{
    hkStringPtr_1418b1960* m_data;      // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
    Index_1418b1960 index;              // 0x10

    void FUN_1418b1960(const hkStringPtr_1418b1960* names, int count);
};

void FUN_1414d7200(hkMemoryAllocator* alloc, void* array, int elemSize);

void hkArrayBase_1418b1960::FUN_1418b1960(const hkStringPtr_1418b1960* names, int count)
{
    for (int i = 0; i < count; ++i)
    {
        int64_t old = m_size;
        hkStringPtr_1418b1960 tmp;
        FUN_1414b0120(&tmp, (const char*)((uint64_t)names[i].p & ~1ULL));
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            FUN_1414d7200(&DAT_14382a4d0, this, 8);
        hkStringPtr_1418b1960* slot = &m_data[m_size];
        if (slot)
            FUN_1414b0180(slot, &tmp);
        ++m_size;
        FUN_1414b01c0(&tmp);
        index.FUN_1417c8ee0((uint64_t)m_data[old].p & ~1ULL, old);
    }
}
}   // namespace f4m_1418b1960

// @f4 0x1418b1a30
namespace f4m_1418b1a30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

struct ScrapHeap_1418b1a30
{
    char pad00[0x10];
    int limit;                  // 0x10
    char* cursor;               // 0x18
    char* end;                  // 0x20
};

void* FUN_141506f20(ScrapHeap_1418b1a30* heap, int size);

void* FUN_1418b1a30(uint32_t count)
{
    ScrapHeap_1418b1a30* heap = (ScrapHeap_1418b1a30*)TlsGetValue(DAT_145b02960);
    int bytes = (count * 8 + 0x7f) & ~0x7f;
    char* cursor = heap->cursor;
    char* newCursor = cursor + bytes;
    if (bytes <= heap->limit && newCursor <= heap->end)
    {
        heap->cursor = newCursor;
        return cursor;
    }
    return FUN_141506f20(heap, bytes);
}
}   // namespace f4m_1418b1a30

// @f4 0x1418b1a80
namespace f4m_1418b1a80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;


// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<char*>(char** elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(char*)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_1418b1a80

// @f4 0x1418b1b00
namespace f4m_1418b1b00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return FUN_141506f20(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<char*>::hkLocalBuffer(int numElements, const char* what)
{
    m_p = hkAllocateStackInline<char*>(numElements);
    m_size = numElements;
}
}   // namespace f4m_1418b1b00

// @f4 0x1418b1b70
namespace f4m_1418b1b70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return FUN_141506f20(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<char*>::~hkLocalBuffer()
{
    hkDeallocateStackInline(m_p, m_size);
}
}   // namespace f4m_1418b1b70

// @f4 0x1418b1c10
namespace f4m_1418b1c10 {
struct Object;
struct Local8;
struct Type2_0;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	Type2_0* p0;
	int u8;
	unsigned int uc;
	Member10_Object k10;
};

struct Local8
{
	char pad00[0x8];
};

struct Type2_0
{
	unsigned __int64 a0[1];
};

extern char DAT_14382a4d0[];
void FUN_1414b0120(void*);
void FUN_1414d7200(void*, Object*, unsigned int);
void FUN_1414b0180(Type2_0*, void*);
void FUN_1414b01c0(void*);
void FUN_1417c8ee0(void*, unsigned __int64, unsigned __int64);

unsigned int FUN_1418b1c10(Object* apThis)
{
	Local8 kLocal8;
	int v0 = apThis->u8;
	FUN_1414b0120(&kLocal8);
	if (apThis->u8 == (apThis->uc & 0x3fffffff))
	{
	FUN_1414d7200(DAT_14382a4d0, apThis, 8);
	}
	Type2_0* v1 = &apThis->p0[apThis->u8];
	if (v1)
	{
	FUN_1414b0180(v1, &kLocal8);
	}
	++apThis->u8;
	FUN_1414b01c0(&kLocal8);
	FUN_1417c8ee0(&apThis->k10, apThis->p0->a0[v0] & 0xfffffffffffffffe, v0);
	return (unsigned int)v0;
}
}   // namespace f4m_1418b1c10

// @f4 0x1418b1cc0
namespace f4m_1418b1cc0 {
class Allocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* block, uint32_t size);
};

extern Allocator DAT_14382a4d0;
inline Allocator& GetAllocator() { return DAT_14382a4d0; }

struct ScrapArray {
    void* data;
    uint32_t size;
    int32_t capacity;
    ScrapArray() : data(0), size(0), capacity(0x80000000) {}
    uint32_t Count() const { return capacity & 0x3fffffff; }
};

struct Entry { uint64_t a; uint64_t b; };
struct Item {
    uint8_t pad[0x1ab];
    uint8_t skip;
};

struct Inner {
    uint8_t pad[0xb0];
    void* table;
};

struct Manager {
    uint8_t pad[0x40];
    Inner* inner;
};

struct Owner {
    uint8_t pad[0x78];
    Manager* manager;
};

void FUN_1418b27c0(Manager* m, void* a);
void FUN_1418b1f80(Item* item, void* a, void* b, void* c, void* d);
void FUN_1418b35a0(void* table, Item* item, ScrapArray* out);

void FUN_1418b1cc0(Owner* self, Item* item, void* a, void* b, void* c, void* d)
{
    if (!item) return;
    Manager* m = self->manager;
    if (item->skip) return;
    FUN_1418b27c0(m, d);
    FUN_1418b1f80(item, a, b, c, d);
    Inner* inner = m->inner;
    ScrapArray out;
    FUN_1418b35a0(inner->table, item, &out);
    int32_t cap = out.capacity;
    out.size = 0;
    if (cap >= 0)
        GetAllocator().Free(out.data, ((uint32_t)cap & 0x3fffffff) * sizeof(Entry));
}
}   // namespace f4m_1418b1cc0

// @f4 0x1418b1db0
namespace f4m_1418b1db0 {
struct Object;

struct Object
{
	char pad00[0x80];
	unsigned __int64 u80;
};

void FUN_1418b1cc0(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_1418b1db0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	FUN_1418b1cc0(apThis, apThis->u80, auiArg1, auiArg2, auiArg3, auiArg4);
}
}   // namespace f4m_1418b1db0

// @f4 0x1418b1de0
namespace f4m_1418b1de0 {
// src: reasoned layout: a flag at +0x1ab
struct Item_1418b1de0 {
    char unk000[0x1ab];
    bool active;  // 1ab
};

void FUN_1418b28e0(Item_1418b1de0* item);

// src: reasoned; FUN_1418b28e0 on the item when it is set and active. Name unknown.
void FUN_1418b1de0(void* unused, Item_1418b1de0* item)
{
    if (item && item->active) {
        FUN_1418b28e0(item);
    }
}
}   // namespace f4m_1418b1de0

// @f4 0x1418b1e00
namespace f4m_1418b1e00 {
// src: reasoned layout: an item pointer at +0x80
struct Owner_1418b1e00 {
    char unk00[0x80];
    void* item;  // 80
};

void FUN_1418b1de0(void* unused, void* item);

// src: reasoned; FUN_1418b1de0 on the owner and its +0x80 item. Name unknown.
void FUN_1418b1e00(Owner_1418b1e00* owner)
{
    FUN_1418b1de0(owner, owner->item);
}
}   // namespace f4m_1418b1e00
