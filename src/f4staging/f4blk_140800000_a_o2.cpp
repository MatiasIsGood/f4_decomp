// src/f4staging/f4blk_140800000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14080a010
namespace f4m_14080a010 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_14080a010(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14080a010

// @f4 0x14080a060
namespace f4m_14080a060 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x27];
    unsigned char m40; // +0x40
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d05718[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_1459d7600;
void* FUN_140809610(void*, int);
void* FUN_1408096e0(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_14080a060(Object* apArg1, int apArg2)
{
    FUN_140809610(&apArg1->m40, apArg2);
    FUN_1408096e0(&apArg1->m18);
    DAT_1459d7600 = 0;
    apArg1->m0 = DAT_142d05718;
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
}   // namespace f4m_14080a060

// @f4 0x14080a0e0
namespace f4m_14080a0e0 {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(uint8_t* heap, uint32_t* state);
void FUN_141b0f2e0(uint8_t* heap, void* block, bool flag);

class BSIFootIkRaycastInterfaceDB {
public:
    virtual ~BSIFootIkRaycastInterfaceDB() {}

    static void operator delete(void* block) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

void* FUN_14080a0e0(BSIFootIkRaycastInterfaceDB* self, uint8_t flags) {
    self->BSIFootIkRaycastInterfaceDB::~BSIFootIkRaycastInterfaceDB();
    if (flags & 1) {
        BSIFootIkRaycastInterfaceDB::operator delete(self);
    }
    return self;
}
}   // namespace f4m_14080a0e0

// @f4 0x14080a130
namespace f4m_14080a130 {
extern const void* const DAT_142d056f8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI CachedRaycastData; REASONED destroys the object and conditionally releases its storage.
void* DeleteCachedRaycastData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d056f8;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_14080a130

// @f4 0x14080a170
namespace f4m_14080a170 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142d056f8[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_14080a170(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142d056f8);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_14080a170

// @f4 0x14080a1b0
namespace f4m_14080a1b0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142d056f8[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_14080a1b0(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142d056f8);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_14080a1b0

// @f4 0x14080a1f0
namespace f4m_14080a1f0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_14080a1f0(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x90));
  }
  return argument1;
}
}   // namespace f4m_14080a1f0

// @f4 0x14080a230
namespace f4m_14080a230 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0efd0(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141b0f450(uint64_t, uint64_t);

void FUN_14080a230(uint64_t argument1,uint32_t argument2)
{
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
  }
  FUN_141b0efd0((uint64_t)(DAT_1438cc980), (uint64_t)((uint64_t)argument2 * 0x18), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace f4m_14080a230

// @f4 0x14080a280
namespace f4m_14080a280 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_141b111f0(uint64_t);

void FUN_14080a280(int64_t *argument1,char argument2)
{
  uint64_t *value1;
  uint64_t value2;

  value1 = (uint64_t *)*argument1;
  if (value1 != (uint64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(0));
        value1 = value1 + 5;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b111f0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_14080a280

// @f4 0x14080a2f0
namespace f4m_14080a2f0 {
extern uint8_t DAT_142d057c0[];
extern uint32_t DAT_1438cce04;

void FUN_14080a2f0(int64_t *argument1,uint64_t argument2,uint32_t argument3)
{
  uint64_t *value1;
  uint64_t value2;

  value1 = (uint64_t *)(*argument1 + (argument2 & 0xffffffff) * 0x28);
  if (argument3 != 0) {
    value2 = (uint64_t)argument3;
    do {
      if (value1 != (uint64_t *)0x0) {
        *value1 = reinterpret_cast<uint64_t>(DAT_142d057c0);
        *(uint32_t *)(value1 + 1) = DAT_1438cce04;
        value1[2] = 0;
        *(uint32_t *)(value1 + 3) = 0;
        *(uint32_t *)((int64_t)value1 + 0x1c) = 0x101;
        *(uint8_t *)(value1 + 4) = 0;
      }
      value1 = value1 + 5;
      value2 = value2 - 1;
    } while (value2 != 0);
  }
  return;
}
}   // namespace f4m_14080a2f0

// @f4 0x14080a340
namespace f4m_14080a340 {
void FUN_14080a340(uint64_t *argument1,uint64_t argument2,uint64_t *argument3,uint32_t *argument4)
{
  if (argument1 != (uint64_t *)0x0) {
    *argument1 = *argument3;
    *(uint32_t *)(argument1 + 1) = *argument4;
    *(uint32_t *)((int64_t)argument1 + 0xc) = argument4[1];
    argument1[2] = argument2;
  }
  return;
}
}   // namespace f4m_14080a340

// @f4 0x14080a360
namespace f4m_14080a360 {
extern unsigned char DAT_145a58830[];
void FUN_1408076e0(void*);

void FUN_14080a360()
{
    FUN_1408076e0(DAT_145a58830);
}
}   // namespace f4m_14080a360

// @f4 0x14080a370
namespace f4m_14080a370 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_14080a370(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_14080a370

// @f4 0x14080a3d0
namespace f4m_14080a3d0 {
struct Element_14080a3d0
{
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Owner_14080a3d0
{
    Element_14080a3d0* elements;
};

void FUN_14080a3d0(Owner_14080a3d0* owner, uint32_t index, uint32_t count)
{
    Element_14080a3d0* element = &owner->elements[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        element->unk00(0);
        ++element;
    }
}
}   // namespace f4m_14080a3d0

// @f4 0x14080a410
namespace f4m_14080a410 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_140808c80(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_140808c80(this, entries, hash, key, value);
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
bool FUN_14080a410(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_14080a410

// @f4 0x14080a470
namespace f4m_14080a470 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_14080a470(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_14080a470

// @f4 0x14080a4d0
namespace f4m_14080a4d0 {
extern void FUN_140808c80(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141b10830(uint64_t, uint64_t, uint64_t);

void FUN_14080a4d0(int64_t argument1,uint64_t *argument2,uint64_t argument3)
{
  uint32_t buffer8 [2];

  FUN_141b10830((uint64_t)(buffer8), (uint64_t)(*argument2), (uint64_t)(0));
  FUN_140808c80((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint64_t)(buffer8[0]), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_14080a4d0

// @f4 0x14080a540
namespace f4m_14080a540 {
// Takes a free entry from a scatter table: walks the free index down through the entry array until it reaches
// an entry with no chain link, and counts it as used. Returns null when no entry is free.

typedef unsigned int uint32_t;

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x10];
        Entry* next;
    };

    Entry* FUN_14080a540(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::FUN_14080a540(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14080a540

// @f4 0x14080a5b0
namespace f4m_14080a5b0 {
// Hashes one 64-bit value and stores the result through the first pointer.
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t FUN_14080a5b0(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_14080a5b0

// @f4 0x14080a620
namespace f4m_14080a620 {
extern unsigned char DAT_145a58830[];
extern void* DAT_1459d7600;
void* FUN_1408076e0(void*);

void FUN_14080a620()
{
    if (DAT_1459d7600 == 0)
    {
        DAT_1459d7600 = FUN_1408076e0(DAT_145a58830);
    }
}
}   // namespace f4m_14080a620

// @f4 0x14080a650
namespace f4m_14080a650 {
extern unsigned char DAT_145a58830[];
extern void* DAT_1459d7600;
void* FUN_1408076e0(void*);

void FUN_14080a650()
{
    if (DAT_1459d7600 == 0)
    {
        DAT_1459d7600 = FUN_1408076e0(DAT_145a58830);
    }
}
}   // namespace f4m_14080a650

// @f4 0x14080a6a0
namespace f4m_14080a6a0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};

extern Object* DAT_1459d7600;

void FUN_14080a6a0()
{
    if (DAT_1459d7600 != 0)
    {
        DAT_1459d7600->vf0(0);
        DAT_1459d7600 = 0;
    }
}
}   // namespace f4m_14080a6a0

// @f4 0x14080a6d0
namespace f4m_14080a6d0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};

extern Object* DAT_1459d7600;

void FUN_14080a6d0()
{
    if (DAT_1459d7600 != 0)
    {
        DAT_1459d7600->vf0(0);
        DAT_1459d7600 = 0;
    }
}
}   // namespace f4m_14080a6d0

// @f4 0x14080a700
namespace f4m_14080a700 {
class hkbCharacter;

struct CharacterMapKernel
{
    static void FUN_14080a700(const hkbCharacter* const& __formal, const void* __formal2);
};

void CharacterMapKernel::FUN_14080a700(const hkbCharacter* const&, const void*)
{
}
}   // namespace f4m_14080a700

// @f4 0x14080a710
namespace f4m_14080a710 {
extern unsigned char DAT_145a58830[];

void* FUN_14080a710()
{
    return DAT_145a58830;
}
}   // namespace f4m_14080a710

// @f4 0x14080a720
namespace f4m_14080a720 {
struct Object;

struct Object
{
    uint8_t pad0[0x3c9];
    unsigned char m3c9; // +0x3c9
};


int FUN_14080a720(Object* apArg1)
{
    return apArg1->m3c9;
}
}   // namespace f4m_14080a720

// @f4 0x14080a730
namespace f4m_14080a730 {
struct UnkObject_14080a730 {
    uint8_t unk000[0x1a0];
    uint32_t flags;      
};

bool FUN_14080a730(UnkObject_14080a730* obj)
{
    return (obj->flags >> 17) & 1;
}
}   // namespace f4m_14080a730

// @f4 0x14080a740
namespace f4m_14080a740 {
struct Obj_14080a740
{
    char pad[29];
    unsigned char f;
};

unsigned char FUN_14080a740(Obj_14080a740* p)
{
    return p->f;
}
}   // namespace f4m_14080a740

// @f4 0x14080a750
namespace f4m_14080a750 {
// src: PC_PDB_2019 0x14080a750
class CachedRaycastData {
public:
    bool QGraphCastResults() const;
};

bool CachedRaycastData::QGraphCastResults() const
{
    return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + 0x1f);
}
}   // namespace f4m_14080a750

// @f4 0x14080a760
namespace f4m_14080a760 {
// src: PC_PDB_2019 0x14080a760  BSTScatterTableEntry::QKey
struct hkbCharacter;

struct BSTScatterTableEntry
{
    virtual const hkbCharacter* const& QKey() const;
};

const hkbCharacter* const& BSTScatterTableEntry::QKey() const
{
    return *(const hkbCharacter* const*)this;
}
}   // namespace f4m_14080a760

// @f4 0x14080a770
namespace f4m_14080a770 {
// src: PC_PDB_2019 0x14080a770  BSTScatterTableEntry::QKey
struct hkbCharacter;

struct BSTScatterTableEntry
{
    virtual hkbCharacter* const& QKey() const;
};

hkbCharacter* const& BSTScatterTableEntry::QKey() const
{
    return *(hkbCharacter* const*)this;
}
}   // namespace f4m_14080a770

// @f4 0x14080a780
namespace f4m_14080a780 {
class TESObjectREFR;
class bhkWorld;

// Handle to an object in the handle table: 21 index bits, 5 age bits.
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class HANDLE>
class BSPointerHandle : public HANDLE
{
};

class hkbSpatialQueryInterface
{
public:
    virtual ~hkbSpatialQueryInterface();
};

class CachedRaycastData : public hkbSpatialQueryInterface
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QRefr() const;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefr;
    bhkWorld*    pWorld;
    unsigned int uiGroup;
    bool         bUseWorldRaycast;
    bool         bFree;
    bool         bGraphSynced;
    bool         bGraphCastResults;
    bool         bGraphFootIKEnable;
};

// src: PC_PDB_2019 0x14080a780
// Returns the handle of the reference the raycast data belongs to.
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CachedRaycastData::QRefr() const
{
    return hRefr;
}
}   // namespace f4m_14080a780

// @f4 0x14080a790
namespace f4m_14080a790 {
extern unsigned char DAT_14374b534[];

void* FUN_14080a790()
{
    return DAT_14374b534;
}
}   // namespace f4m_14080a790

// @f4 0x14080a7a0
namespace f4m_14080a7a0 {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* FUN_14080a7a0(Object* object)
{
    return &object->unk08;
}
}   // namespace f4m_14080a7a0

// @f4 0x14080a7b0
namespace f4m_14080a7b0 {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* FUN_14080a7b0(Object* object)
{
    return &object->unk08;
}
}   // namespace f4m_14080a7b0

// @f4 0x14080a7c0
namespace f4m_14080a7c0 {
// Grows a heap-allocated scatter table to twice its size and moves every used entry into the new block.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

// src: PC_PDB_2019
class hkbCharacter;

// src: PC_PDB_2019
class TESObjectREFR;

// src: PC_PDB_2019
template <uint32_t IndexBits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

// src: PC_PDB_2019
template <class T, class Handle>
class BSPointerHandle {
public:
    Handle handle;
};

// src: PC_PDB_2019
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};
// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};



// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(Key key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
        return crc;
    }
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// Keeps the entry block on the engine heap.  src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* Allocate(uint32_t count)
    {
        return static_cast<Entry*>(MemoryManager::Instance().Allocate(count * sizeof(Entry), 0, false));
    }
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = MinSize };
};

// The table bookkeeping and the algorithms on a block of entries.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019
    bool SetAt(Entry* entries, uint32_t hash, Entry* source);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
};

// A scatter table with its entry block.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicyType HashPolicy;

    typename Traits::AllocatorType allocator;

private:
    // src: PC_PDB_2019
    void Rehash();
};

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    uint32_t oldCapacity = this->capacity;
    Entry* oldEntries = allocator.entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : Traits::MinimumSize;
    Entry* newEntries = allocator.Allocate(newCapacity);
    this->capacity = newCapacity;
    this->free = newCapacity;
    allocator.entries = newEntries;
    this->lastFree = newCapacity;
    if (newEntries) {
        for (uint32_t i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }
    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count) {
            --count;
            if (entry->next) {
                this->SetAt(allocator.entries, HashPolicy()(entry->key), entry);
            }
            ++entry;
        }
        allocator.Deallocate(oldEntries);
    }
}

typedef BSTScatterTableEntry<const hkbCharacter*, BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<const hkbCharacter*, BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const hkbCharacter*>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

// src: PC_PDB_2019 0x14080a7c0
template void BSTScatterTableBase<TableTraits>::Rehash();
}   // namespace f4m_14080a7c0

// @f4 0x14080a8d0
namespace f4m_14080a8d0 {
// addr: 0x14080a8d0
// src: PC_PDB_2019 0x14080a8d0
// src: public symbol name, PC_PDB_2019 0x14080a8d0

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);

struct ScatterTable_14080a8d0 {
    char unknown000[0x20];
    void* entries;
};

struct ExtractValueFunctor_14080a8d0 {
    void* value;
};

bool FUN_140808710(ScatterTable_14080a8d0* table, void* entries, uint32_t hash, void** key, ExtractValueFunctor_14080a8d0* functor);

struct HashMap_14080a8d0 {
    void** vtable;
    ScatterTable_14080a8d0 table;
};

// Removes the entry for the given key from the map.
void FUN_14080a8d0(HashMap_14080a8d0* map, void** key, void* value)
{
    ScatterTable_14080a8d0* table = &map->table;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    ExtractValueFunctor_14080a8d0 functor;
    functor.value = value;
    FUN_140808710(table, table->entries, hash, key, &functor);
}
}   // namespace f4m_14080a8d0

// @f4 0x14080a930
namespace f4m_14080a930 {
void FUN_140808710(void* object, void* source, void* count, void* context, void*& value);

void FUN_14080a930(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    FUN_140808710(object, source, count, context, copy);
}
}   // namespace f4m_14080a930

// @f4 0x14080a960
namespace f4m_14080a960 {
extern void FUN_140808710(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141b10830(uint64_t, uint64_t, uint64_t);

void FUN_14080a960(int64_t argument1,uint64_t *argument2,uint64_t argument3)
{
  uint32_t buffer8 [2];
  uint64_t home18;

  FUN_141b10830((uint64_t)(buffer8), (uint64_t)(*argument2), (uint64_t)(0));
  home18 = argument3;
  FUN_140808710((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint64_t)(buffer8[0]), (uint64_t)(argument2), (uint64_t)(&home18));
  return;
}
}   // namespace f4m_14080a960

// @f4 0x14080aa10
namespace f4m_14080aa10 {
struct ScatterEntry_14080aa10 {
    uint64_t key;
    uint8_t val[8];
    ScatterEntry_14080aa10* next;
};

struct ScatterTable_14080aa10;
extern ScatterEntry_14080aa10* FUN_14080a540(ScatterTable_14080aa10* table, ScatterEntry_14080aa10* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_14080aa10 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14080aa10* sentinel;

    bool SetAt(ScatterEntry_14080aa10* entries, uint32_t hash, ScatterEntry_14080aa10* srcEntry);
};

// src: PC_PDB_2019 0x14080aa10
bool ScatterTable_14080aa10::SetAt(ScatterEntry_14080aa10* entries, uint32_t hash, ScatterEntry_14080aa10* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry_14080aa10* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry_14080aa10), srcEntry, sizeof(ScatterEntry_14080aa10));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14080aa10* freeEntry = FUN_14080a540(this, entries);
            uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
            ScatterEntry_14080aa10* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry_14080aa10), srcEntry, sizeof(ScatterEntry_14080aa10));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry_14080aa10), entry, sizeof(ScatterEntry_14080aa10));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry_14080aa10), srcEntry, sizeof(ScatterEntry_14080aa10));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_14080aa10

// @f4 0x14080ab60
namespace f4m_14080ab60 {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// BSTScatterTable<uint64_t, uint64_t, ...> (src: the symbol map's name of the grow function); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool FUN_140808dc0(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void FUN_14080a7c0();  // grows the table
    void FUN_14080ab60(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::FUN_14080ab60(const uint64_t& key, const uint64_t& value)
{
    uint32_t hash = HashKey(key);
    bool flag;
    while (!FUN_140808dc0(entries, hash, key, value, flag))
        FUN_14080a7c0();
}
}   // namespace f4m_14080ab60

// @f4 0x14080ac10
namespace f4m_14080ac10 {
// src: PC_PDB_2019 0x14080ac10

// The element type of the cached raycast array. This unit only needs its stride (0x28 bytes) and its
// virtual destructor: the array destroys items through the vtable.
class CachedRaycastData
{
public:
    virtual ~CachedRaycastData();

private:
    uint8_t m_body[0x20];
};

// The engine's dynamic array: the heap block of BSTArrayHeapAllocator, the element count of BSTArrayBase.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

private:
    void ConstructDefaultItems(uint32_t aiStart, uint32_t aiCount);
    void DestructItems(uint32_t aiStart, uint32_t aiCount);
};

bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t aiCount, uint32_t aiItemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t aiMinCount, uint32_t aiFrontCount,
                   uint32_t aiShiftCount, uint32_t aiBackCount, uint32_t aiItemSize);

// src: PC_PDB_2019 0x14080ac10
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool bOK = true;
    if (aiNewSize == 0)
    {
        if (data)
        {
            if (size)
            {
                T* pItem = static_cast<T*>(data);
                size_t uiCount = size;
                do
                {
                    pItem->~T();
                    ++pItem;
                } while (--uiCount);
            }
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bOK = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                bOK = FUN_141b10ff0(this, aiNewSize, sizeof(T));
            else
                bOK = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(T));
            if (bOK)
                ConstructDefaultItems(size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            DestructItems(aiNewSize, size - aiNewSize);
        }
        else
        {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (bOK)
        size = aiNewSize;
    return bOK;
}

template bool BSTArray<CachedRaycastData, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize);
}   // namespace f4m_14080ac10

// @f4 0x14080ad50
namespace f4m_14080ad50 {
// src: PC_PDB_2019 0x14080ad50
// Shared/Animation/BGSFootIkRaycastInterfaceDB.cpp: the foot IK ray collector keeps the closest hit, but
// skips bodies flagged 0x10 in the world's body array.

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    uint32_t m_serialAndIndex;
    uint32_t value() const { return m_serialAndIndex; }
};

// src: Havok (thread safety check of a world, read access bracket)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess() throw();
    void releaseReadAccess() throw();
};

// src: Havok (scoped read access on a thread safety check)
class hknpReadAccessScope
{
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

// src: PC_PDB_2019 (hknpBody, reduced)
struct hknpBody
{
    char m_pad[0x40];
    uint32_t m_flags;               // 0x40
    char m_pad2[0x4c];
};

// src: Havok (hkArray, reduced)
template <typename T>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 (hknpWorld, reduced)
class hknpWorld
{
public:
    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    char m_pad[0x20];
    hkArray<hknpBody> m_bodies;                         // 0x020
    char m_pad2[0x660];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 (bhkWorld, reduced)
class bhkWorld
{
public:
    char m_pad[0x60];
    hknpWorld* m_pWorld;            // 0x60
};

// src: PC_PDB_2019 (hknpCollisionResult::BodyInfo)
struct hknpCollisionResultBodyInfo
{
    hknpBodyId m_bodyId;
    char m_pad[0x14];
};

// src: PC_PDB_2019 (hknpCollisionResult, reduced)
struct hknpCollisionResult
{
    char m_pad[0x28];
    hknpCollisionResultBodyInfo m_queryBodyInfo;    // 0x28
    hknpCollisionResultBodyInfo m_hitBodyInfo;      // 0x40
};

// src: PC_PDB_2019 (hknpClosestHitCollector, reduced)
class hknpClosestHitCollector
{
public:
    virtual ~hknpClosestHitCollector();
    virtual void reset();
    virtual void hasHit();
    virtual void addHit(const hknpCollisionResult& arHit);

    char m_pad[0x88];
};

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::hknpBSFootIKCollector)
    class hknpBSFootIKCollector : public hknpClosestHitCollector
    {
    public:
        virtual void addHit(const hknpCollisionResult& arHit);

        bhkWorld* pWorld;           // 0x90
    };

    void hknpBSFootIKCollector::addHit(const hknpCollisionResult& arHit)
    {
        const hknpBody& body = pWorld->m_pWorld->getBody(arHit.m_hitBodyInfo.m_bodyId);
        if ((body.m_flags & 0x10) == 0)
        {
            hknpClosestHitCollector::addHit(arHit);
        }
    }
}
}   // namespace f4m_14080ad50

// @f4 0x14080ae20
namespace f4m_14080ae20 {
// Does nothing (an empty override or callback).
void FUN_14080ae20()
{
}
}   // namespace f4m_14080ae20

// @f4 0x14080ae30
namespace f4m_14080ae30 {
// Does nothing (an empty override or callback).
void FUN_14080ae30()
{
}
}   // namespace f4m_14080ae30

// @f4 0x14080ae40
namespace f4m_14080ae40 {
// Does nothing (an empty override or callback).
void FUN_14080ae40()
{
}
}   // namespace f4m_14080ae40

// @f4 0x14080ae50
namespace f4m_14080ae50 {
extern "C" void* DAT_142d05860;
extern "C" void* DAT_145a58618;

struct BGSGamebryoSequenceGeneratorHolderSingleton_14080ae50 {
    void* vtable;
    uint64_t unk08;
};

extern "C" BGSGamebryoSequenceGeneratorHolderSingleton_14080ae50* FUN_14080ae50(BGSGamebryoSequenceGeneratorHolderSingleton_14080ae50* self)
{
    uint8_t* inner = reinterpret_cast<uint8_t*>(self) + 8;
    if (inner != nullptr) {
        DAT_145a58618 = inner - 8;
    } else {
        DAT_145a58618 = nullptr;
    }
    self->vtable = &DAT_142d05860;
    return self;
}
}   // namespace f4m_14080ae50

// @f4 0x14080aea0
namespace f4m_14080aea0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_145a58618;
extern void* DAT_142d05838[];

void FUN_14080aea0(Object* apThis)
{
	apThis->pVtable = DAT_142d05838;
	DAT_145a58618 = 0;
}
}   // namespace f4m_14080aea0

// @f4 0x14080aec0
namespace f4m_14080aec0 {
extern "C" unsigned DAT_1467347b4;                     // _tls_index
extern "C" __declspec(thread) int DAT_146a8c9c0;       // per-thread traversal tag
extern "C" const unsigned char DAT_145b04750[];        // BSAnimationConstants::IgnorePrefixSC

class NiAVObject;                                      // src: PC_PDB_2019 0x14080aec0
class BShkbAnimationGraph;                             // src: PC_PDB_2019 0x14080aec0
class BGSGamebryoSequenceTrigger;                      // src: PC_PDB_2019 0x14080aec0
struct hkContainerHeapAllocator;                       // src: PC_PDB_2019 0x14080aec0
template<typename T, typename A> class hkArray;

// hkbBehaviorGraph, as far as this function reads it.  src: PC_PDB_2019 0x14080aec0
class hkbBehaviorGraph
{
public:
    char pad_00[0x30];                                 // +0x00 hkbGenerator part
    BShkbAnimationGraph* m_userData;                   // +0x30
};

// BGSGamebryoSequenceGenerator, as far as this function reads it.  src: PC_PDB_2019 0x14080aec0
class BGSGamebryoSequenceGenerator
{
public:
    char pad_00[0x88];                                 // +0x00 hkbGenerator part and settings
    char* m_pSequence;                                 // +0x88
};

typedef hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator> SequenceTriggerArray;

class BGSGamebryoSequenceGeneratorHolderSingleton
{
public:
    virtual bool ActivateSequenceImpl(const hkbBehaviorGraph& arRootGraph,
                                      BGSGamebryoSequenceGenerator& arGamebryoSequenceGenerator,
                                      float& arfSequenceLength,
                                      SequenceTriggerArray& arEventA);
};

// What the scenegraph traversal calls for each node.  src: PC_PDB_2019 0x14080aec0
struct SequenceVisitor
{
    BGSGamebryoSequenceGenerator* arGamebryoSequenceGenerator;               // +0x00
    BShkbAnimationGraph** panimGraph;                                       // +0x08
    float* arfSequenceLength;                                               // +0x10
    const BGSGamebryoSequenceGeneratorHolderSingleton* __this;              // +0x18
    SequenceTriggerArray* arEventA;                                         // +0x20
    bool* breturnVal;                                                       // +0x28
};

// Saves and restores the thread-local traversal tag.
struct TagGuard
{
    int saved;
    TagGuard() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x74; }
    ~TagGuard() { DAT_146a8c9c0 = saved; }
};

extern "C" BShkbAnimationGraph* FUN_141622180(BShkbAnimationGraph* animGraph);   // BShkbAnimationGraph::GetTargetImpl  // src: PC_PDB_2019 0x14080aec0
extern "C" const char* FUN_141b41fe0(const void* strFixed);                      // BSFixedString::QString  // src: PC_PDB_2019 0x14080aec0
extern "C" unsigned int FUN_141b42170(const void* strFixed);                     // BSFixedString::QLength  // src: PC_PDB_2019 0x14080aec0
extern "C" void FUN_14080b770(NiAVObject* target, const SequenceVisitor* visitor);   // BSVisit::TraverseScenegraphAVObjects<lambda>  // src: PC_PDB_2019 0x14080aec0

// BGSGamebryoSequenceGeneratorHolderSingleton::ActivateSequenceImpl  // src: PC_PDB_2019 0x14080aec0
bool BGSGamebryoSequenceGeneratorHolderSingleton::ActivateSequenceImpl(const hkbBehaviorGraph& arRootGraph,
                                                                       BGSGamebryoSequenceGenerator& arGamebryoSequenceGenerator,
                                                                       float& arfSequenceLength,
                                                                       SequenceTriggerArray& arEventA)
{
    bool breturnVal = false;
    TagGuard guard;

    BShkbAnimationGraph* pUserData = arRootGraph.m_userData;
    BShkbAnimationGraph* panimGraph = pUserData;
    if (pUserData != nullptr)
        pUserData = FUN_141622180(pUserData);

    SequenceVisitor visitor;
    visitor.arGamebryoSequenceGenerator = &arGamebryoSequenceGenerator;
    visitor.panimGraph = &panimGraph;
    visitor.arfSequenceLength = &arfSequenceLength;
    visitor.arEventA = &arEventA;
    visitor.__this = this;
    visitor.breturnVal = &breturnVal;

    FUN_14080b770((NiAVObject*)pUserData, &visitor);

    bool result = breturnVal;
    if (!breturnVal)
    {
        // The sequence name has to carry the ignore prefix the animation system expects.
        const char* pPrefix = FUN_141b41fe0(DAT_145b04750);
        unsigned int prefixLength = FUN_141b42170(DAT_145b04750);
        _strnicmp(arGamebryoSequenceGenerator.m_pSequence, pPrefix, prefixLength);
        result = breturnVal;
    }

    return result;
}
}   // namespace f4m_14080aec0

// @f4 0x14080afb0
namespace f4m_14080afb0 {
// src: modding community (NiRefObject: reference count at 0x08)
struct NiAVObject_14080afb0
{
    virtual void unk00();
    virtual void DeleteThis(); // slot 1
    virtual void unk02(); virtual void unk03(); virtual void unk04(); virtual void unk05(); virtual void unk06();
    virtual void unk07(); virtual void unk08(); virtual void unk09(); virtual void unk0A(); virtual void unk0B();
    virtual void unk0C(); virtual void unk0D(); virtual void unk0E(); virtual void unk0F(); virtual void unk10();
    virtual void unk11(); virtual void unk12(); virtual void unk13(); virtual void unk14(); virtual void unk15();
    virtual void unk16(); virtual void unk17(); virtual void unk18(); virtual void unk19(); virtual void unk1A();
    virtual void unk1B(); virtual void unk1C(); virtual void unk1D(); virtual void unk1E(); virtual void unk1F();
    virtual void unk20(); virtual void unk21(); virtual void unk22(); virtual void unk23(); virtual void unk24();
    virtual void unk25(); virtual void unk26(); virtual void unk27();
    virtual void Update(float time, void* data); // slot 40

    volatile long refCount; // 0x08
};

struct Holder_14080afb0
{
    uint8_t               unk00[0x30];
    NiAVObject_14080afb0* object; // 0x30
};

struct Visitor_14080afb0
{
    bool FUN_14080afb0(Holder_14080afb0* holder);
};

// Updates the holder's object and drops the reference it carried; false when there is none.
bool Visitor_14080afb0::FUN_14080afb0(Holder_14080afb0* holder)
{
    NiAVObject_14080afb0* object = holder->object;
    if (object)
    {
        object->Update(0.0f, NULL);
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            object->DeleteThis();
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14080afb0
