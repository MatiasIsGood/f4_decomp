// src/f4staging/f4blk_140760000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140761080
namespace f4m_140761080 {
struct ScatterEntry_140761080 {
    uint64_t key;
    ScatterEntry_140761080* next;

    ScatterEntry_140761080(const uint64_t& newKey, ScatterEntry_140761080* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140761080;
extern ScatterEntry_140761080* FUN_140764630(ScatterTable_140761080* table, ScatterEntry_140761080* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140761080 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140761080* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry_140761080* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable_140761080::InsertEntry(ScatterEntry_140761080* entries, uint32_t hash, const uint64_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_140761080* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140761080(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140761080* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140761080* freeEntry = FUN_140764630(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_140761080* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140761080(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140761080), entry, sizeof(ScatterEntry_140761080));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140761080(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140761080

// @f4 0x1407611b0
namespace f4m_1407611b0 {
struct NiRefObj_1407611b0 {
    virtual ~NiRefObj_1407611b0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_1407611b0 {
    NiRefObj_1407611b0* ptr;

    __forceinline NiPtr_1407611b0& operator=(const NiPtr_1407611b0& other) {
        NiRefObj_1407611b0* old = ptr;
        NiRefObj_1407611b0* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr_1407611b0(const NiPtr_1407611b0& other) : ptr(other.ptr) {
        NiRefObj_1407611b0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_1407611b0 {
    uint64_t key;
    NiPtr_1407611b0 value;
    ScatterEntry_1407611b0* next;

    ScatterEntry_1407611b0(const uint64_t& newKey, const NiPtr_1407611b0& newValue, ScatterEntry_1407611b0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1407611b0;
extern ScatterEntry_1407611b0* FUN_140764680(ScatterTable_1407611b0* table, ScatterEntry_1407611b0* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1407611b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1407611b0* sentinel;

    bool SetAt(ScatterEntry_1407611b0* entries, uint32_t hash, const uint64_t* key, const NiPtr_1407611b0* value);
};

// src: PC_PDB_2019 0x1407611b0
bool ScatterTable_1407611b0::SetAt(ScatterEntry_1407611b0* entries, uint32_t hash, const uint64_t* key, const NiPtr_1407611b0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1407611b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1407611b0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1407611b0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1407611b0* freeEntry = FUN_140764680(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_1407611b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1407611b0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1407611b0), entry, sizeof(ScatterEntry_1407611b0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1407611b0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1407611b0

// @f4 0x140761380
namespace f4m_140761380 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140760d40(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140764f70(Object* object);

// Retries an operation until it succeeds.
void FUN_140761380(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140760d40(object, object->field_20, value, id, arg, extra))
        FUN_140764f70(object);
}
}   // namespace f4m_140761380

// @f4 0x140761410
namespace f4m_140761410 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140760eb0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140765080(Object* object);

// Retries an operation until it succeeds.
void FUN_140761410(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140760eb0(object, object->field_20, value, id, arg, extra))
        FUN_140765080(object);
}
}   // namespace f4m_140761410

// @f4 0x1407614a0
namespace f4m_1407614a0 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool FUN_140761080(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void FUN_140765190(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    FUN_141b10830(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void FUN_1407614a0(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!FUN_140761080(table, table->entries, hash, key, arg1, arg2)) {
        FUN_140765190(table);
    }
}
}   // namespace f4m_1407614a0

// @f4 0x140761530
namespace f4m_140761530 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool FUN_1407611b0(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void FUN_1407652a0(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    FUN_141b10830(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void FUN_140761530(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!FUN_1407611b0(table, table->entries, hash, key, arg1, arg2)) {
        FUN_1407652a0(table);
    }
}
}   // namespace f4m_140761530

// @f4 0x1407615c0
namespace f4m_1407615c0 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_14075d910(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_1407615c0(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_14075d910(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_1407615c0(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1407615c0

// @f4 0x1407616a0
namespace f4m_1407616a0 {
// FUN_1407616a0: subscribes a member function of an NavMeshObstacleManager to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Thread/hkThreadLocalData.h (Win32)
template <typename T>
class hkThreadLocalData
{
public:
    __forceinline T getData() const { return (T)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *DAT_145b02960.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* FUN_1407616a0(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

struct hknpEventHandlerInput;
struct hknpEvent;

// src: RTTI (class name)
class __multiple_inheritance NavMeshObstacleManager;

typedef hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> hknpEventSignal;
typedef void (NavMeshObstacleManager::*CollisionHandler)(const hknpEventHandlerInput&, const hknpEvent&);

template hknpEventSignal::Slot* hknpEventSignal::FUN_1407616a0<NavMeshObstacleManager, CollisionHandler>(NavMeshObstacleManager* object, CollisionHandler method, const char* name);
}   // namespace f4m_1407616a0

// @f4 0x140761730
namespace f4m_140761730 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

class __multiple_inheritance NavMeshObstacleManager;
class hknpWorld;
struct hknpBodyId {
    uint32_t serialAndIndex;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

extern unsigned long DAT_145b02960; // hkMemoryRouter thread-local index

class hkSlot;

// The list head keeps two flag bits in the low bits of the first slot's address.
struct hkSignal {
    hkSlot* getSlots() const { return reinterpret_cast<hkSlot*>(m_slots & ~static_cast<uintptr_t>(3)); }
    void setSlots(hkSlot* slot) { m_slots = reinterpret_cast<uintptr_t>(slot) | static_cast<uint32_t>(m_slots & 3); }
    uintptr_t m_slots;
};

// A subscription in a signal's slot list.
class hkSlot
{
public:
    hkSlot(hkSignal* signal, void* object) : m_next(signal->getSlots())
    {
        void*& connectedObject = m_object;
        connectedObject = object;
        signal->setSlots(this);
    }
    virtual ~hkSlot();
    static void* operator new(size_t size)
    {
        char* router = static_cast<char*>(TlsGetValue(DAT_145b02960));
        hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(router + 0x58);
        return heap->blockAlloc(static_cast<int>(size));
    }
    hkSlot* m_next;
    void* m_object;
};

template <class P0, class P1>
class hkSignal2 : public hkSignal
{
public:
    template <class Object, class Method>
    class MemberSlot : public hkSlot
    {
    public:
        MemberSlot(hkSignal2* signal, Object* object, Method method) : hkSlot(signal, object), m_method(method) {}
        virtual ~MemberSlot();
        Method m_method;
    };
};

typedef void (NavMeshObstacleManager::*NavMeshBodyHandler)(hknpWorld*, hknpBodyId);
typedef hkSignal2<hknpWorld*, hknpBodyId> hknpBodySignal;

hkSlot* FUN_140761730(hknpBodySignal* signal, NavMeshObstacleManager* object, NavMeshBodyHandler method)
{
    return new hknpBodySignal::MemberSlot<NavMeshObstacleManager, NavMeshBodyHandler>(signal, object, method);
}
}   // namespace f4m_140761730

// @f4 0x1407617c0
namespace f4m_1407617c0 {
void FUN_1416a52e0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_1407617c0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_1416a52e0(auiArg0, auiArg1, auiArg2, auiArg3, 0x10);
	return auiArg1;
}
}   // namespace f4m_1407617c0

// @f4 0x1407617e0
namespace f4m_1407617e0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1407617e0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1407617e0* FUN_1407617e0();
};

extern void FUN_141b10d00(void*);

Cls1407617e0* Cls1407617e0::FUN_1407617e0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1407617e0

// @f4 0x140761810
namespace f4m_140761810 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140761810 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140761810* FUN_140761810();
};

extern void FUN_141b10d00(void*);

Cls140761810* Cls140761810::FUN_140761810()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140761810

// @f4 0x140761840
namespace f4m_140761840 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140761840(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140761840

// @f4 0x140761860
namespace f4m_140761860 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140761860 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140761860* FUN_140761860();
};

extern void FUN_141b10d00(void*);

Cls140761860* Cls140761860::FUN_140761860()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140761860

// @f4 0x140761890
namespace f4m_140761890 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140761890(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140761890

// @f4 0x1407618b0
namespace f4m_1407618b0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1407618b0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1407618b0* FUN_1407618b0();
};

extern void FUN_141b10d00(void*);

Cls1407618b0* Cls1407618b0::FUN_1407618b0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1407618b0

// @f4 0x1407618e0
namespace f4m_1407618e0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1407618e0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1407618e0

// @f4 0x140761fc0
namespace f4m_140761fc0 {
struct ObstacleTaskData;  // ObstacleTaskData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<ObstacleTaskData*, BSTArrayHeapAllocator>
struct ObstacleTaskDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140761fc0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ObstacleTaskDataPtrArray::FUN_140761fc0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140761fc0
