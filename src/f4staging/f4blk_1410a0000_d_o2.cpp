// src/f4staging/f4blk_1410a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x1410ad040
namespace f4m_1410ad040 {
// The pool the combat threats are allocated from, and its init state (2 = ready).  src: reasoned name
struct ThreatPool {
    char unknown000[1];
};
extern ThreatPool DAT_1438cc980;
extern uint32_t DAT_1438cce00;
// The count of live reference-counted objects.  src: reasoned name
extern long DAT_145c08e70;

void FUN_141b0f450(ThreatPool* pool, uint32_t* state);
void* FUN_141b0efd0(ThreatPool* pool, uint64_t size, uint32_t alignment, bool zero);

// src: RTTI; layout: modding community
class NiRefObject {
public:
    NiRefObject() : m_refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    uint32_t m_refCount;
};

// Two floats that start at the lowest value.  src: reasoned name
struct LowestPair {
    float first;
    float second;
    LowestPair() : first(-3.402823466e+38f), second(-3.402823466e+38f) {}
};

// The common part of a combat threat.  src: RTTI
class CombatThreat : public NiRefObject {
public:
    CombatThreat()
        : unknown014(0), unknown050(0), unknown058(0)
    {
    }
    virtual ~CombatThreat();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    uint32_t unknown010;
    uint32_t unknown014;
    char unknown018[0x30];
    LowestPair unknown048;
    void* unknown050;
    uint32_t unknown058;
    char unknown05c[0xc];
    LowestPair unknown068;
};


// Allocates a new explosion threat from the pool.
// src: RTTI
class CombatThreatExplosion : public CombatThreat {
public:
    CombatThreatExplosion() {}
    virtual ~CombatThreatExplosion();
};

CombatThreatExplosion* FUN_1410ad040()
{
    return new CombatThreatExplosion();
}
}   // namespace f4m_1410ad040

// @f4 0x1410ad0d0
namespace f4m_1410ad0d0 {
// The pool the combat threats are allocated from, and its init state (2 = ready).  src: reasoned name
struct ThreatPool {
    char unknown000[1];
};
extern ThreatPool DAT_1438cc980;
extern uint32_t DAT_1438cce00;
// The count of live reference-counted objects.  src: reasoned name
extern long DAT_145c08e70;

void FUN_141b0f450(ThreatPool* pool, uint32_t* state);
void* FUN_141b0efd0(ThreatPool* pool, uint64_t size, uint32_t alignment, bool zero);

// src: RTTI; layout: modding community
class NiRefObject {
public:
    NiRefObject() : m_refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    uint32_t m_refCount;
};

// Two floats that start at the lowest value.  src: reasoned name
struct LowestPair {
    float first;
    float second;
    LowestPair() : first(-3.402823466e+38f), second(-3.402823466e+38f) {}
};

// The common part of a combat threat.  src: RTTI
class CombatThreat : public NiRefObject {
public:
    CombatThreat()
        : unknown014(0), unknown050(0), unknown058(0)
    {
    }
    virtual ~CombatThreat();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    uint32_t unknown010;
    uint32_t unknown014;
    char unknown018[0x30];
    LowestPair unknown048;
    void* unknown050;
    uint32_t unknown058;
    char unknown05c[0xc];
    LowestPair unknown068;
};


// Allocates a new CombatThreatLOF threat from the pool.
// src: RTTI
class CombatThreatLOF : public CombatThreat {
public:
    CombatThreatLOF() {}
    virtual ~CombatThreatLOF();
};

CombatThreatLOF* FUN_1410ad0d0()
{
    return new CombatThreatLOF();
}
}   // namespace f4m_1410ad0d0

// @f4 0x1410ad160
namespace f4m_1410ad160 {
// The pool the combat threats are allocated from, and its init state (2 = ready).  src: reasoned name
struct ThreatPool {
    char unknown000[1];
};
extern ThreatPool DAT_1438cc980;
extern uint32_t DAT_1438cce00;
// The count of live reference-counted objects.  src: reasoned name
extern long DAT_145c08e70;

void FUN_141b0f450(ThreatPool* pool, uint32_t* state);
void* FUN_141b0efd0(ThreatPool* pool, uint64_t size, uint32_t alignment, bool zero);

// src: RTTI; layout: modding community
class NiRefObject {
public:
    NiRefObject() : m_refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    uint32_t m_refCount;
};

// Two floats that start at the lowest value.  src: reasoned name
struct LowestPair {
    float first;
    float second;
    LowestPair() : first(-3.402823466e+38f), second(-3.402823466e+38f) {}
};

// The common part of a combat threat.  src: RTTI
class CombatThreat : public NiRefObject {
public:
    CombatThreat()
        : unknown014(0), unknown050(0), unknown058(0)
    {
    }
    virtual ~CombatThreat();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    uint32_t unknown010;
    uint32_t unknown014;
    char unknown018[0x30];
    LowestPair unknown048;
    void* unknown050;
    uint32_t unknown058;
    char unknown05c[0xc];
    LowestPair unknown068;
};


// Allocates a new CombatThreatMelee threat from the pool.
// src: RTTI
class CombatThreatMelee : public CombatThreat {
public:
    CombatThreatMelee() {}
    virtual ~CombatThreatMelee();
};

CombatThreatMelee* FUN_1410ad160()
{
    return new CombatThreatMelee();
}
}   // namespace f4m_1410ad160

// @f4 0x1410ad1f0
namespace f4m_1410ad1f0 {
// The pool the combat threats are allocated from, and its init state (2 = ready).  src: reasoned name
struct ThreatPool {
    char unknown000[1];
};
extern ThreatPool DAT_1438cc980;
extern uint32_t DAT_1438cce00;
// The count of live reference-counted objects.  src: reasoned name
extern long DAT_145c08e70;

void FUN_141b0f450(ThreatPool* pool, uint32_t* state);
void* FUN_141b0efd0(ThreatPool* pool, uint64_t size, uint32_t alignment, bool zero);

// src: RTTI; layout: modding community
class NiRefObject {
public:
    NiRefObject() : m_refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    uint32_t m_refCount;
};

// Two floats that start at the lowest value.  src: reasoned name
struct LowestPair {
    float first;
    float second;
    LowestPair() : first(-3.402823466e+38f), second(-3.402823466e+38f) {}
};

// The common part of a combat threat.  src: RTTI
class CombatThreat : public NiRefObject {
public:
    CombatThreat()
        : unknown014(0), unknown050(0), unknown058(0)
    {
    }
    virtual ~CombatThreat();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    uint32_t unknown010;
    uint32_t unknown014;
    char unknown018[0x30];
    LowestPair unknown048;
    void* unknown050;
    uint32_t unknown058;
    char unknown05c[0xc];
    LowestPair unknown068;
};


// Allocates a new CombatThreatProjectile threat from the pool.
// src: RTTI
class CombatThreatProjectile : public CombatThreat {
public:
    CombatThreatProjectile() {}
    virtual ~CombatThreatProjectile();
};

CombatThreatProjectile* FUN_1410ad1f0()
{
    return new CombatThreatProjectile();
}
}   // namespace f4m_1410ad1f0

// @f4 0x1410ad280
namespace f4m_1410ad280 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1410ad280(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1410ad280

// @f4 0x1410ad2c0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410ad2c0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1410ad2c0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1410ad2c0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ad2e0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410ad2e0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1410ad2e0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1410ad2e0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ad300
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410ad300 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1410ad300(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1410ad300
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ad320
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410ad320 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1410ad320(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1410ad320
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ad340
namespace f4m_1410ad340 {
// An intrusively reference-counted object.  src: reasoned name
class RefCounted
{
public:
    virtual void Unknown00();   // +0x00
    virtual void DeleteThis();  // +0x08

    long m_iRefCount;   // +0x08
};

// The owner.  src: reasoned name
struct Self
{
    char pad000[8];
    RefCounted* m_p8;   // 0x08
    void* m_p10;        // 0x10
};

// The iterator handed back.  src: reasoned name
struct Iter
{
    void* m_p0;   // 0x00
    void* m_p8;   // 0x08
};

// The iterated container.  src: reasoned name
struct Obj2
{
    char pad000[0x0c];
    int m_iC;            // 0x0c
    char pad010[0x18];
    void* m_p28;         // 0x28
};

// Releases the held object.
// src: reasoned name
void FUN_1410ad340(Self* self)
{
    self->m_p10 = NULL;
    RefCounted* p = self->m_p8;
    if (p != NULL && _InterlockedDecrement(&p->m_iRefCount) == 0)
        p->DeleteThis();
}

// Hands back the current iterator position.
// src: reasoned name
Iter* GetIter(Obj2* self, Iter* out)
{
    if (self->m_p28 != NULL)
    {
        Iter* p = (Iter*)((char*)self->m_p28 + self->m_iC * 0x18);
        out->m_p0 = p;
        out->m_p8 = p;
    }
    else
    {
        out->m_p0 = NULL;
        out->m_p8 = NULL;
    }
    return out;
}
}   // namespace f4m_1410ad340

// @f4 0x1410ad360
namespace f4m_1410ad360 {
struct Item
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0xc];
    uint32_t index;
    uint8_t unknown010[0x18];
    Item* unknown028;
};

struct OutputRange
{
    void* begin;
    void* end;
};

OutputRange* FUN_1410ad360(Object* object, OutputRange* result)
{
    if (object->unknown028 != nullptr)
    {
        Item* item = &object->unknown028[object->index];
        result->begin = item;
        result->end = item;
        return result;
    }
    result->begin = nullptr;
    result->end = nullptr;
    return result;
}
}   // namespace f4m_1410ad360

// @f4 0x1410ad390
namespace f4m_1410ad390 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* FUN_1410ad390(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_1410ad390

// @f4 0x1410ad3c0
namespace f4m_1410ad3c0 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* FUN_1410ad3c0(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_1410ad3c0

// @f4 0x1410ad3f0
namespace f4m_1410ad3f0 {
// FUN_1410ad3f0: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1410ad3f0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1410ab3c0(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_1410ad3f0
{
	void*           vtbl;   // 00
	Table_1410ad3f0 table;  // 08

	void FUN_1410ad3f0(const uint32_t& a_key, void* a_value);
};
void Owner_1410ad3f0::FUN_1410ad3f0(const uint32_t& a_key, void* a_value)
{
	Table_1410ad3f0* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	t->FUN_1410ab3c0(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1410ad3f0

// @f4 0x1410ad450
namespace f4m_1410ad450 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1410ad450(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1410ad450(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1410ad450

// @f4 0x1410ad4b0
namespace f4m_1410ad4b0 {
struct MapEntries;

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// Hash map keyed by 32-bit values.
struct HashMap32
{
    uint8_t pad00[0x20];
    MapEntries* entries;  // 0x20

    bool FUN_1410ad4b0(const uint32_t& key, void* value);
};

bool FUN_1410ab3c0(HashMap32* map, MapEntries* entries, uint32_t hash, const uint32_t& key, void* value);

// Hashes the key and runs the table operation with it.
bool HashMap32::FUN_1410ad4b0(const uint32_t& key, void* value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return FUN_1410ab3c0(this, entries, hash, key, value);
}
}   // namespace f4m_1410ad4b0

// @f4 0x1410ad500
namespace f4m_1410ad500 {
extern uint32_t DAT_145ad87a4, DAT_145ad87a0;
extern const char DAT_142d65570[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatThreatExplosion; caches the registered type ID.
uint32_t FUN_1410ad500() {
    if (!(DAT_145ad87a4 & 1)) {
        DAT_145ad87a4 |= 1;
        return DAT_145ad87a0 = FUN_14108a550(DAT_142d65570);
    }
    return DAT_145ad87a0;
}
}   // namespace f4m_1410ad500

// @f4 0x1410ad540
namespace f4m_1410ad540 {
extern uint32_t DAT_145ad87b4, DAT_145ad87b0;
extern const char DAT_142d65670[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatThreatLOF; caches the registered type ID.
uint32_t FUN_1410ad540() {
    if (!(DAT_145ad87b4 & 1)) {
        DAT_145ad87b4 |= 1;
        return DAT_145ad87b0 = FUN_14108a550(DAT_142d65670);
    }
    return DAT_145ad87b0;
}
}   // namespace f4m_1410ad540

// @f4 0x1410ad580
namespace f4m_1410ad580 {
extern uint32_t DAT_145ad87bc, DAT_145ad87b8;
extern const char DAT_142d656e0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatThreatMelee; caches the registered type ID.
uint32_t FUN_1410ad580() {
    if (!(DAT_145ad87bc & 1)) {
        DAT_145ad87bc |= 1;
        return DAT_145ad87b8 = FUN_14108a550(DAT_142d656e0);
    }
    return DAT_145ad87b8;
}
}   // namespace f4m_1410ad580

// @f4 0x1410ad5c0
namespace f4m_1410ad5c0 {
extern uint32_t DAT_145ad87ac, DAT_145ad87a8;
extern const char DAT_142d655f0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatThreatProjectile; caches the registered type ID.
uint32_t FUN_1410ad5c0() {
    if (!(DAT_145ad87ac & 1)) {
        DAT_145ad87ac |= 1;
        return DAT_145ad87a8 = FUN_14108a550(DAT_142d655f0);
    }
    return DAT_145ad87a8;
}
}   // namespace f4m_1410ad5c0

// @f4 0x1410ad600
namespace f4m_1410ad600 {
// BSTScatterTableEntry<uint, NiPointer<CombatThreat>>: one slot of the hash table.
struct UintNiPointerCombatThreatEntry {
    uint32_t key;
    void* value;
    UintNiPointerCombatThreatEntry* next;
};

// BSTScatterTableKernel for keys uint and values NiPointer<CombatThreat>: the counts of a hash table.
struct UintNiPointerCombatThreatEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintNiPointerCombatThreatEntry* GetNewEntry(UintNiPointerCombatThreatEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintNiPointerCombatThreatEntry* UintNiPointerCombatThreatEntryKernel::GetNewEntry(UintNiPointerCombatThreatEntry* entries)
{
    UintNiPointerCombatThreatEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1410ad600

// @f4 0x1410ad660
namespace f4m_1410ad660 {
extern uint32_t DAT_145ad87a4, DAT_145ad87a0;
extern const char DAT_142d65570[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatThreatExplosion; caches the registered type ID.
uint32_t FUN_1410ad660() {
    if (!(DAT_145ad87a4 & 1)) {
        DAT_145ad87a4 |= 1;
        return DAT_145ad87a0 = FUN_14108a550(DAT_142d65570);
    }
    return DAT_145ad87a0;
}
}   // namespace f4m_1410ad660

// @f4 0x1410ad6a0
namespace f4m_1410ad6a0 {
extern uint32_t DAT_145ad87b4, DAT_145ad87b0;
extern const char DAT_142d65670[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatThreatLOF; caches the registered type ID.
uint32_t FUN_1410ad6a0() {
    if (!(DAT_145ad87b4 & 1)) {
        DAT_145ad87b4 |= 1;
        return DAT_145ad87b0 = FUN_14108a550(DAT_142d65670);
    }
    return DAT_145ad87b0;
}
}   // namespace f4m_1410ad6a0

// @f4 0x1410ad6e0
namespace f4m_1410ad6e0 {
extern uint32_t DAT_145ad87bc, DAT_145ad87b8;
extern const char DAT_142d656e0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatThreatMelee; caches the registered type ID.
uint32_t FUN_1410ad6e0() {
    if (!(DAT_145ad87bc & 1)) {
        DAT_145ad87bc |= 1;
        return DAT_145ad87b8 = FUN_14108a550(DAT_142d656e0);
    }
    return DAT_145ad87b8;
}
}   // namespace f4m_1410ad6e0

// @f4 0x1410ad720
namespace f4m_1410ad720 {
extern uint32_t DAT_145ad87ac, DAT_145ad87a8;
extern const char DAT_142d655f0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatThreatProjectile; caches the registered type ID.
uint32_t FUN_1410ad720() {
    if (!(DAT_145ad87ac & 1)) {
        DAT_145ad87ac |= 1;
        return DAT_145ad87a8 = FUN_14108a550(DAT_142d655f0);
    }
    return DAT_145ad87a8;
}
}   // namespace f4m_1410ad720

// @f4 0x1410ad8b0
namespace f4m_1410ad8b0 {
struct ScrapHeap;

// CombatThreat // src: PDB 1.10.155
struct CombatThreat
{
    void* vtable;
    volatile long m_uiRefCount;
};

// NiPointer // src: PDB 1.10.155
template <class T>
struct NiPointer
{
    T* m_pObject;
};

struct ScrapArrayAllocatorFunctor
{
    const void* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase
{
    bool Insert(uint32_t aiIndex, const T& aValue);
};

extern "C" const unsigned char DAT_142c49db8[];
extern "C" bool FUN_141b10e10(BSTArrayBase* pBase, BSTArrayBase::IAllocatorFunctor* pFunctor,
                              void* pBuffer, uint32_t uiAllocSize, uint32_t uiIndex, uint32_t uiItemSize);

// BSTArray<NiPointer<CombatThreat>,BSScrapArrayAllocator>::Insert // src: PC_PDB_2019 0x1410ad8b0
template <>
bool BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>::Insert(
    uint32_t aiIndex, const NiPointer<CombatThreat>& aValue)
{
    uint32_t uiIndex = aiIndex;
    uint32_t uiAllocSize = this->capacity;
    void* pBuffer = this->data;
    ScrapArrayAllocatorFunctor arFunctor;
    arFunctor.vtable = DAT_142c49db8;
    arFunctor.allocator = static_cast<BSScrapArrayAllocator*>(this);

    bool result = FUN_141b10e10(static_cast<BSTArrayBase*>(this),
                                reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor),
                                pBuffer, uiAllocSize, uiIndex, 8);
    if (result)
    {
        NiPointer<CombatThreat>* pDestination = reinterpret_cast<NiPointer<CombatThreat>*>(this->data) + uiIndex;
        if (pDestination != nullptr)
        {
            pDestination->m_pObject = aValue.m_pObject;
            CombatThreat* pObject = aValue.m_pObject;
            if (pObject != nullptr)
                _InterlockedIncrement(&pObject->m_uiRefCount);
            pDestination->m_pObject = pObject;
        }
    }
    return result;
}
}   // namespace f4m_1410ad8b0

// @f4 0x1410ad930
namespace f4m_1410ad930 {
uint32_t FUN_141b10e10(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char DAT_142c49db8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1410ad930(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c49db8;
    uint32_t result3 = FUN_141b10e10((arg0 + 0x18), &out1, value2, value1, arg1, 0x8);
    return result3;
}
}   // namespace f4m_1410ad930

// @f4 0x1410ad970
namespace f4m_1410ad970 {
// Does nothing (an empty override or callback).
void FUN_1410ad970()
{
}
}   // namespace f4m_1410ad970

// @f4 0x1410ad980
namespace f4m_1410ad980 {
struct Self1410ad980 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; int f030;
    float value;
};

// src: reasoned - float accessor at offset 0x34
float FUN_1410ad980(Self1410ad980* self)
{
    return self->value;
}
}   // namespace f4m_1410ad980

// @f4 0x1410ad990
namespace f4m_1410ad990 {
struct UnkObject_1410ad990 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t unk50;
};

// True when any bit of the mask is set in the word at 0x50.
bool FUN_1410ad990(UnkObject_1410ad990* obj, uint32_t mask)
{
    return (obj->unk50 & mask) != 0;
}
}   // namespace f4m_1410ad990

// @f4 0x1410ad9a0
namespace f4m_1410ad9a0 {
void* FUN_1410ad9a0(void* value)
{
    return value;
}
}   // namespace f4m_1410ad9a0

// @f4 0x1410ad9b0
namespace f4m_1410ad9b0 {
void* FUN_1410ad9b0(void* value)
{
    return value;
}
}   // namespace f4m_1410ad9b0

// @f4 0x1410ad9c0
namespace f4m_1410ad9c0 {
struct Self1410ad9c0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028;
    float value;
};

// src: reasoned - float accessor at offset 0x30
float FUN_1410ad9c0(Self1410ad9c0* self)
{
    return self->value;
}
}   // namespace f4m_1410ad9c0

// @f4 0x1410ad9d0
namespace f4m_1410ad9d0 {
// Stand-in for the object whose float field at 0x30 this getter returns.
struct FloatAt30 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    float unk30;
};

float FUN_1410ad9d0(FloatAt30* self)
{
    return self->unk30;
}
}   // namespace f4m_1410ad9d0

// @f4 0x1410ad9e0
namespace f4m_1410ad9e0 {
extern char DAT_1437cc8d8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1410ad9e0() const;
};

const void* BGSProcedureRangeExecState::FUN_1410ad9e0() const
{
    return &DAT_1437cc8d8;
}
}   // namespace f4m_1410ad9e0

// @f4 0x1410ad9f0
namespace f4m_1410ad9f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint32_t unk58;
    uint8_t unk5C;
};

void* FUN_1410ad9f0(UnkObject* self) {
    return &self->unk5C;
}
}   // namespace f4m_1410ad9f0

// @f4 0x1410ada00
namespace f4m_1410ada00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_1410ada00(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_1410ada00

// @f4 0x1410ada10
namespace f4m_1410ada10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1410ada10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1410ada10

// @f4 0x1410ada20
namespace f4m_1410ada20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1410ada20(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1410ada20

// @f4 0x1410ada30
namespace f4m_1410ada30 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_1410adde0(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_1410ada30();
};

void BSTScatterTable::FUN_1410ada30() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_1410adde0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1410ada30

// @f4 0x1410adb40
namespace f4m_1410adb40 {
void FUN_1410adbf0(void*, void*);

void* FUN_1410adb40(void* apArg1, void* apArg2)
{
    FUN_1410adbf0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_1410adb40

// @f4 0x1410adb60
namespace f4m_1410adb60 {
// FUN_1410adb60: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_1410adb60
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1410aa3a0(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_1410adb60
{
	void*           vtbl;   // 00
	Table_1410adb60 table;  // 08

	void FUN_1410adb60(const uint32_t& a_key, void* a_value);
};
void Owner_1410adb60::FUN_1410adb60(const uint32_t& a_key, void* a_value)
{
	Table_1410adb60* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_1410aa3a0(t->entries, hash, a_key, value);
}
}   // namespace f4m_1410adb60

// @f4 0x1410adbc0
namespace f4m_1410adbc0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_1410aa3a0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_1410adbc0(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_1410aa3a0(a, b, c, d, &value);
}
}   // namespace f4m_1410adbc0

// @f4 0x1410adbf0
namespace f4m_1410adbf0 {
void FUN_141b107a0(uint32_t& result, uint32_t key, uint32_t start);

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

struct ScatterEntry
{
    uint32_t key;               // 00
    NiRefObject* value;         // 08
    ScatterEntry* next;         // 10

    ScatterEntry& FUN_1410ac5d0(const ScatterEntry& other);
};

struct ScatterIterator
{
    ScatterIterator(ScatterEntry* e, ScatterEntry* last) : entry(e), end(last) {}

    ScatterEntry* entry;
    ScatterEntry* end;
};

struct ScatterTable
{
    uint32_t unk00;             // 00
    uint32_t capacity;          // 04
    uint32_t free;              // 08
    uint32_t good;              // 0C
    ScatterEntry* sentinel;     // 10
    uint64_t unk18;             // 18
    ScatterEntry* entries;      // 20

    ScatterIterator FUN_1410adbf0(const ScatterIterator& where);
};

ScatterIterator ScatterTable::FUN_1410adbf0(const ScatterIterator& where)
{
    ScatterEntry* entry = where.entry;
    if (entry)
    {
        ScatterEntry* next = entry->next;
        if (next)
        {
            ScatterEntry* removed;
            if (next == sentinel)
            {
                uint32_t hash;
                FUN_141b107a0(hash, entry->key, 0);
                ScatterEntry* previous = &entries[hash & (capacity - 1)];
                if (previous != entry)
                {
                    while (previous->next != entry)
                        previous = previous->next;
                    previous->next = sentinel;
                }
                removed = entry;
                ++entry;
            }
            else
            {
                entry->FUN_1410ac5d0(*next);
                removed = next;
                if (removed < entry)
                    ++entry;
            }
            NiRefObject* value = removed->value;
            removed->next = 0;
            if (value && _InterlockedDecrement(&value->refCount) == 0)
                value->DeleteThis();
            ++free;
        }
        bool found = false;
        while (!found && entry < where.end)
        {
            if (entry->next)
                found = true;
            else
                ++entry;
        }
    }
    return ScatterIterator(entry, where.end);
}
}   // namespace f4m_1410adbf0

// @f4 0x1410adcf0
namespace f4m_1410adcf0 {
struct Table { uint64_t a,b,c,d; void* entries; };
void FUN_141b107a0(uint32_t*, uint32_t, uint32_t);
void FUN_1410aa3a0(Table*, void*, uint32_t, uint32_t*, void**);
void FUN_1410adcf0(Table* table, uint32_t* key, void* value) {
 uint32_t hash; FUN_141b107a0(&hash, *key, 0);
 void* copy = value; FUN_1410aa3a0(table, table->entries, hash, key, &copy);
}
}   // namespace f4m_1410adcf0

// @f4 0x1410adde0
namespace f4m_1410adde0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1410ad600(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1410adde0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1410ad600(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1410adde0

// @f4 0x1410adf30
namespace f4m_1410adf30 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1410adf30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1410ab570(HashMap_1410adf30* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1410ada30(HashMap_1410adf30* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1410adf30(HashMap_1410adf30* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1410ab570(map, map->entries, hash, key, value, &existed))
    {
        FUN_1410ada30(map);
    }
}
}   // namespace f4m_1410adf30
