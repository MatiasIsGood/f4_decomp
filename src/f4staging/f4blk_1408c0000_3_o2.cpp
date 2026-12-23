// src/f4staging/f4blk_1408c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1408c3140
namespace f4m_1408c3140 {
extern "C" {
    void FUN_1409b3be0(void* param);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
    uint64_t unk_field_3;
};

TargetObject* FUN_1408c3140(TargetObject* self, void* unk_arg1, void* unk_arg2) {
    FUN_1409b3be0(self);
    ((TargetObject*)self)->unk_field_2 = unk_arg2;
    return self;
}
}   // namespace f4m_1408c3140

// @f4 0x1408c3410
namespace f4m_1408c3410 {
extern "C" {
void FUN_1408c3da0(void* entry, void* val);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_1408c3410(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                FUN_1408c3da0(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_1408c3410

// @f4 0x1408c3670
namespace f4m_1408c3670 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1408c3670(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1408c3670

// @f4 0x1408c36c0
namespace f4m_1408c36c0 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPositionTracker, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPositionTracker_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1408c36c0

// @f4 0x1408c3710
namespace f4m_1408c3710 {
class CombatObjectBase;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

template <class Object>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* FUN_1408c3710(uint8_t flags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (flags & 1)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, this, false);
        }
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace f4m_1408c3710

// @f4 0x1408c3760
namespace f4m_1408c3760 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPositionTracker, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPositionTracker_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1408c3760

// @f4 0x1408c37b0
namespace f4m_1408c37b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* FUN_1408c37b0(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apObject, 0);
    }
    return apObject;
}
}   // namespace f4m_1408c37b0

// @f4 0x1408c3800
namespace f4m_1408c3800 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1408c1e20(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408c3800(void* apArg1, int apArg2)
{
    FUN_1408c1e20(apArg1, apArg2);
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
}   // namespace f4m_1408c3800

// @f4 0x1408c3860
namespace f4m_1408c3860 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1408c3860(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 32;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1408c3860

// @f4 0x1408c3990
namespace f4m_1408c3990 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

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

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile DAT_145c08e70;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// Tracks where a combat target was.  src: RTTI (vtable name); layout src: reasoned
class CombatPositionTracker : public CombatObjectBase {
public:
    CombatPositionTracker()
    {
    }
    ~CombatPositionTracker();

    Counter count;
};

// Allocates and constructs a new CombatPositionTracker.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatPositionTracker, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x18, 0, false);  // sizeof(CombatPositionTracker)
    return memory ? new (memory) CombatPositionTracker : 0;
}
}   // namespace f4m_1408c3990

// @f4 0x1408c3a00
namespace f4m_1408c3a00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1408c3a00(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1408c3a00

// @f4 0x1408c3a40
namespace f4m_1408c3a40 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_1408c3a40(DeletableObject* object) const;
};

void ObjectDeleter::FUN_1408c3a40(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1408c3a40

// @f4 0x1408c3a60
namespace f4m_1408c3a60 {
void FUN_1408c3a60(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0x18) = 0;
}
}   // namespace f4m_1408c3a60

// @f4 0x1408c3a70
namespace f4m_1408c3a70 {
// src: modding community (BSTScatterTable entry, 0x20 bytes).
struct ScatterEntry20 {
    char bytes[0x20];
};

// src: reasoned name. A BSTScatterTable iterator: the current entry and the end of the entries.
struct ScatterIterator20 {
    ScatterIterator20(ScatterEntry20* entry, ScatterEntry20* end) : entry(entry), end(end) {}

    ScatterEntry20* entry;  // 00
    ScatterEntry20* end;    // 08
};

// src: modding community (BSTScatterTable with 0x20-byte entries).
struct ScatterTable20E28 {
    char unk00[0xc];
    uint32_t capacity;          // c
    char unk10[0x18];
    ScatterEntry20* entries;   // 28
};

class ScatterTable20Ends_1408c3a70 : public ScatterTable20E28 {
public:
    ScatterIterator20 FUN_1408c3a70();
};

// src: reasoned name (BSTScatterTable::end, one instance of the template; the class exists only to make it a
// member). The past-the-end iterator, or a null one when no entries are allocated.
ScatterIterator20 ScatterTable20Ends_1408c3a70::FUN_1408c3a70()
{
    if (entries) {
        ScatterEntry20* end = entries + capacity;
        return ScatterIterator20(end, end);
    }
    return ScatterIterator20(0, 0);
}
}   // namespace f4m_1408c3a70

// @f4 0x1408c3aa0
namespace f4m_1408c3aa0 {
// src: modding community (BSTScatterTable entry, 0x20 bytes).
struct ScatterEntry20 {
    char bytes[0x20];
};

// src: reasoned name. A BSTScatterTable iterator: the current entry and the end of the entries.
struct ScatterIterator20 {
    ScatterIterator20(ScatterEntry20* entry, ScatterEntry20* end) : entry(entry), end(end) {}

    ScatterEntry20* entry;  // 00
    ScatterEntry20* end;    // 08
};

// src: modding community (BSTScatterTable with 0x20-byte entries).
struct ScatterTable20E20 {
    char unk00[0x4];
    uint32_t capacity;          // 4
    char unk8[0x18];
    ScatterEntry20* entries;   // 20
};

class ScatterTable20Ends_1408c3aa0 : public ScatterTable20E20 {
public:
    ScatterIterator20 FUN_1408c3aa0();
};

// src: reasoned name (BSTScatterTable::end, one instance of the template; the class exists only to make it a
// member). The past-the-end iterator, or a null one when no entries are allocated.
ScatterIterator20 ScatterTable20Ends_1408c3aa0::FUN_1408c3aa0()
{
    if (entries) {
        ScatterEntry20* end = entries + capacity;
        return ScatterIterator20(end, end);
    }
    return ScatterIterator20(0, 0);
}
}   // namespace f4m_1408c3aa0

// @f4 0x1408c3ad0
namespace f4m_1408c3ad0 {
struct Vec2_1408c3ad0 {
    uint32_t x;
    uint32_t y;
};

struct Vec4_1408c3ad0 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint32_t w;
};

struct Src_1408c3ad0 {
    Vec2_1408c3ad0 a;
    Vec4_1408c3ad0 b;
};

extern "C" void FUN_1408c3ad0(void* unused, Src_1408c3ad0** srcPtr, Vec2_1408c3ad0* outA, Vec4_1408c3ad0* outB)
{
    Src_1408c3ad0* src = *srcPtr;
    if (src == nullptr) {
        return;
    }
    if (src != reinterpret_cast<Src_1408c3ad0*>(outA)) {
        outA->x = src->a.x;
        outA->y = src->a.y;
    }
    Src_1408c3ad0* src2 = *srcPtr;
    outB->x = src2->b.x;
    outB->y = src2->b.y;
    outB->z = src2->b.z;
    outB->w = src2->b.w;
}
}   // namespace f4m_1408c3ad0

// @f4 0x1408c3b10
namespace f4m_1408c3b10 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_1408c2a00(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_1408c2a00(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_1408c3b10(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1408c3b10

// @f4 0x1408c3c00
namespace f4m_1408c3c00 {
// FUN_1408c3c00: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1408c3c00
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1408c2a00(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void FUN_1408c3c00(void* const& a_key, void* a_value);
};

void Table_1408c3c00::FUN_1408c3c00(void* const& a_key, void* a_value)
{
	Table_1408c3c00* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	t->FUN_1408c2a00(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1408c3c00

// @f4 0x1408c3c60
namespace f4m_1408c3c60 {
extern uint32_t DAT_145a5cf34;
extern const char DAT_142d0f7a8[];
extern uint32_t DAT_145a5cf30;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1408c3c60()
{
    if ((DAT_145a5cf34 & 1) == 0) {
        DAT_145a5cf34 |= 1;
        DAT_145a5cf30 = FUN_14108a550(DAT_142d0f7a8);
    }
    return DAT_145a5cf30;
}
}   // namespace f4m_1408c3c60

// @f4 0x1408c3ca0
namespace f4m_1408c3ca0 {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* FUN_1408c3ca0(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace f4m_1408c3ca0

// @f4 0x1408c3cf0
namespace f4m_1408c3cf0 {
// FUN_1408c3cf0: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1408c3cf0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1408c3cf0(const Entry_1408c3cf0* a_it, const Entry_1408c3cf0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1408c3cf0* FUN_1408c3cf0(Entry_1408c3cf0* a_begin, Entry_1408c3cf0* a_end)
{
    while (IsEmpty_1408c3cf0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1408c3cf0

// @f4 0x1408c3d10
namespace f4m_1408c3d10 {
// Hashes one 64-bit value and stores the result through the first pointer.
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t FUN_1408c3d10(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1408c3d10

// @f4 0x1408c3da0
namespace f4m_1408c3da0 {
// Does nothing (an empty override or callback).
void FUN_1408c3da0()
{
}
}   // namespace f4m_1408c3da0

// @f4 0x1408c3db0
namespace f4m_1408c3db0 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_1408c3db0(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace f4m_1408c3db0

// @f4 0x1408c3dc0
namespace f4m_1408c3dc0 {
// A four-byte value returned through memory.
struct Value_1408c3dc0
{
    Value_1408c3dc0(const Value_1408c3dc0& other) : value(other.value) {}

    uint32_t value;
};

struct Object_1408c3dc0
{
    Value_1408c3dc0 FUN_1408c3dc0() const;

    Value_1408c3dc0 value; // 0x00
};

// Returns a copy of the value.
Value_1408c3dc0 Object_1408c3dc0::FUN_1408c3dc0() const
{
    return value;
}
}   // namespace f4m_1408c3dc0

// @f4 0x1408c3dd0
namespace f4m_1408c3dd0 {
// src: reasoned name. An owner with an embedded member at +0x720.
struct MemberOwner720 {
    char unk00[0x720];
    char member[1];  // 720
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_1408c3dd0(MemberOwner720* owner)
{
    return owner->member;
}
}   // namespace f4m_1408c3dd0

// @f4 0x1408c3de0
namespace f4m_1408c3de0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1408c3e40(void*);

void FUN_1408c3de0(Object* apArg1)
{
    FUN_1408c3e40(&apArg1->m8);
}
}   // namespace f4m_1408c3de0

// @f4 0x1408c3df0
namespace f4m_1408c3df0 {
unsigned char FUN_1408c3df0(__int64 obj, __int64 value, int value2, __int64 obj2)
{
    __int64 value3;
    __int64 ptr;
    unsigned int value4;
    value3 = 0;
    if (value != 0) {
        ptr = (((__int64)((unsigned int)*(int*)((char*)obj + 4) - 1) & (unsigned int)value2) << 5) + value;
        if (ptr != 0) {
            if (*(__int64*)((char*)ptr + 0x18) != value3) {
                value4 = *(int*)obj2;
                again:
                if (*(int*)ptr == (int)value4) {
                    if (*(int*)((char*)ptr + 4) == (int)(unsigned int)*(int*)((char*)obj2 + 4)) goto done;
                }
                ptr = *(__int64*)((char*)ptr + 0x18);
                if (ptr == 0) goto done2;
                if (ptr == *(__int64*)((char*)obj + 0x10)) goto done2;
                goto again;
                done:
                value3 = ptr;
            }
        }
    }
    done2:
    return value3 != 0;
}
}   // namespace f4m_1408c3df0

// @f4 0x1408c3e40
namespace f4m_1408c3e40 {
struct Key {
    uint32_t a;
    uint32_t b;
};

struct Entry {
    uint32_t a;
    uint32_t b;
    uint64_t pad8;
    uint64_t pad10;
    Entry* next;
};

struct HashMap {
    uint32_t unk0;
    uint32_t mask;
    uint64_t pad8;
    Entry* sentinel;
    uint64_t pad18;
    uint8_t* table;
};

void FUN_141b10830(uint32_t* out, uint64_t key, int flag);

char FUN_1408c3e40(HashMap* map, Key* key)
{
    uint32_t hash[2];
    FUN_141b10830(hash, *(uint64_t*)key, 0);
    Entry* found;
    found = nullptr;
    if (map->table)
    {
        Entry* e = (Entry*)(map->table + (((uint64_t)hash[0] & (uint64_t)(map->mask - 1)) << 5));
        if (e && e->next)
        {
            while (true)
            {
                if (e->a == key->a && e->b == key->b)
                {
                    found = e;
                    break;
                }
                e = e->next;
                if (!e)
                    break;
                if (e == map->sentinel)
                    break;
            }
        }
    }
    return found != nullptr;
}
}   // namespace f4m_1408c3e40

// @f4 0x1408c3f30
namespace f4m_1408c3f30 {
struct Record_1408c3f30 { unsigned char unknown[0x1b0]; float first; float unknown2[2]; float second; };

float FUN_1408c3f30(const Record_1408c3f30* self)
{
    return self->first - self->second;
}
}   // namespace f4m_1408c3f30

// @f4 0x1408c3fa0
namespace f4m_1408c3fa0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10830(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_1408c3fa0
{
    unsigned __int64 key;
    void* value;
    void* value2;
    Entry_FUN_1408c3fa0* next;
};

struct Table_FUN_1408c3fa0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1408c3fa0* entries;
};

void FUN_1408c4190(Table_FUN_1408c3fa0* table, Entry_FUN_1408c3fa0* entries, unsigned int hash, Entry_FUN_1408c3fa0* source);

void FUN_1408c3fa0(Table_FUN_1408c3fa0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1408c3fa0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1408c3fa0* entries = (Entry_FUN_1408c3fa0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1408c3fa0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_1408c3fa0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10830(&hash, e->key, 0);
                FUN_1408c4190(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1408c3fa0
