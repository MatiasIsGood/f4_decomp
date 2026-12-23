// src/f4staging/f4blk_140770000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSFixedString.h"
#include <intrin.h>
#include <stdlib.h>

// @f4 0x140777050
namespace f4m_140777050 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cff8d0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140777050(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cff8d0;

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
}   // namespace f4m_140777050

// @f4 0x1407770a0
namespace f4m_1407770a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cff8d0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1407770a0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cff8d0;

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
}   // namespace f4m_1407770a0

// @f4 0x1407770f0
namespace f4m_1407770f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cff8d0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1407770f0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cff8d0;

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
}   // namespace f4m_1407770f0

// @f4 0x140777140
namespace f4m_140777140 {
class HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(HeapManager* manager, int* state);
void FUN_141b0f2e0(HeapManager* manager, void* block, bool aligned);

// A small heap object whose teardown only clears the pointer at +0x10.
struct HeapObject {
    void* unk00;
    void* unk08;
    void* unk10;

    HeapObject* FUN_140777140(uint32_t flags);
};

// Scalar deleting destructor: clears the held pointer, then frees the block when bit 0 of flags is set.
HeapObject* HeapObject::FUN_140777140(uint32_t flags)
{
    unk10 = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140777140

// @f4 0x140777190
namespace f4m_140777190 {
class BSPathingCell;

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

// src: RTTI (IBSTCreator<BSPathingCell> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BSPathingCell>* IBSTCreator_BSPathingCell_ScalarDeletingDestructor(IBSTCreator<BSPathingCell>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingCell>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140777190

// @f4 0x1407771e0
namespace f4m_1407771e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cff7d8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1407771e0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cff7d8;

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
}   // namespace f4m_1407771e0

// @f4 0x140777230
namespace f4m_140777230 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cff7d8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140777230(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cff7d8;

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
}   // namespace f4m_140777230

// @f4 0x1407772b0
namespace f4m_1407772b0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

class BSPathingCell {
public:
    BSPathingCell() : refCount(0) {}
    virtual ~BSPathingCell();
    long refCount;
};

struct PathingCellInfo {
    PathingCellInfo() : cellID(0), worldspaceID(0) {}
    unsigned cellID;
    unsigned worldspaceID;
};

class PathingCell : public BSPathingCell {
public:
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    PathingCell() {}
    virtual ~PathingCell();
    PathingCellInfo Info;
};

template <class Derived, class Base>
class BSTDerivedCreator {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x1407772b0
BSPathingCell* BSTDerivedCreator<PathingCell, BSPathingCell>::Create() const
{
    return new PathingCell;
}
}   // namespace f4m_1407772b0

// @f4 0x140777320
#pragma push_macro("BSPathingCell_DESTRUCTOR_DECLARED")
namespace f4m_140777320 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingCell_DESTRUCTOR_DECLARED
#define BSPathingCell_DESTRUCTOR_DECLARED
class BSPathingCell {
public:
    virtual ~BSPathingCell();
};
#endif

void FUN_140777320(void*, BSPathingCell* product)
{
    delete product;
}
}   // namespace f4m_140777320
#pragma pop_macro("BSPathingCell_DESTRUCTOR_DECLARED")

// @f4 0x140777340
namespace f4m_140777340 {
void FUN_140777340(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_140777340

// @f4 0x140777350
namespace f4m_140777350 {
extern int DAT_145a060e8;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140777350()
{
    if (DAT_145a060e8 == 0)
    {
        FUN_141b10470(&DAT_145a060e8, "PathingStreamMasterFileRead", 0, 0);
    }
    return DAT_145a060e8;
}
}   // namespace f4m_140777350

// @f4 0x140777390
namespace f4m_140777390 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_140777390(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140777390

// @f4 0x140777440
namespace f4m_140777440 {
// Does nothing (an empty override or callback).
void FUN_140777440()
{
}
}   // namespace f4m_140777440

// @f4 0x140777450
namespace f4m_140777450 {
// src: PC_PDB_2019 0x140777450
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingCell>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSPathingCell;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_143744ae0;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_143744ae0), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSPathingCell>, 64, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145a060fc;
extern uint32_t DAT_145a06728;
extern FactoryInstance DAT_145a06100;
void FUN_142bbe050();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145a060fc;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145a060fc, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145a060fc;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145a06728 & 1))
    {
        DAT_145a06728 |= 1;
        new (&DAT_145a06100) FactoryInstance;
        atexit(FUN_142bbe050);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145a060fc = 2;
    }
    return DAT_145a06100;
}
}   // namespace f4m_140777450

// @f4 0x1407775b0
namespace f4m_1407775b0 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool FUN_1407775b0(Arg* first, Arg* second);
};

void FUN_140777800(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::FUN_1407775b0(Arg* first, Arg* second)
{
    FUN_140777800(&member, first, &second);
    return true;
}
}   // namespace f4m_1407775b0

// @f4 0x1407775d0
namespace f4m_1407775d0 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void FUN_1407776b0(void* table, void* entries, uint32_t hash, void* entry);

void FUN_1407775d0(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x618);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x40;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x618) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                FUN_1407776b0(self, *reinterpret_cast<void**>(base + 0x618), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_1407775d0

// @f4 0x1407776b0
namespace f4m_1407776b0 {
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

extern ScatterEntry* FUN_140777390(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1407776b0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_140777390(table, entries);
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
}   // namespace f4m_1407776b0

// @f4 0x140777800
namespace f4m_140777800 {
void FUN_141b107a0(uint32_t* a_hash, uint32_t a_value, uint32_t a_seed);
bool FUN_140776a60(char* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, void* a_value, bool* a_inserted);
void FUN_1407775d0(char* a_map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void FUN_140777800(char* a_map, const uint32_t* a_key, void* a_value)
{
	uint32_t hashOut;
	FUN_141b107a0(&hashOut, *a_key, 0);
	const uint32_t hash = hashOut;
	bool inserted;
	while (!FUN_140776a60(a_map, *reinterpret_cast<void**>(a_map + 0x618), hash, a_key, a_value, &inserted)) {
		FUN_1407775d0(a_map);
	}
}
}   // namespace f4m_140777800

// @f4 0x1407779a0
namespace f4m_1407779a0 {
struct Member18
{
	char data[0x30];
};

struct Member48
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
	Member48 k48;
};
extern void* DAT_142cffa28[];
void FUN_1424891c0(void* apThis);
extern void* DAT_142cff988[];

void FUN_1407779a0(Object* apThis)
{
	apThis->pVtable = DAT_142cffa28;
	FUN_1424891c0(&apThis->k48);
	FUN_1424891c0(&apThis->k18);
	apThis->pVtable = DAT_142cff988;
}
}   // namespace f4m_1407779a0

// @f4 0x140777a40
namespace f4m_140777a40 {
void FUN_141b10470(uint32_t* result, const char* name, uint32_t seed, uint32_t hash);

uint32_t FUN_140777a40()
{
    uint32_t hash;
    FUN_141b10470(&hash, "PathingDoor", 0, 0);
    return hash;
}
}   // namespace f4m_140777a40

// @f4 0x140777a70
namespace f4m_140777a70 {
namespace BSCRC32 {
// src: modding community (Buffout 4 PDB)
enum ForceCaseMode {
};

// BSCRC32::GenerateCRC(uint&,char*,ForceCaseMode,uint)  src: modding community (Buffout 4 PDB)
void FUN_141b10470(uint32_t& crc, const char* text, ForceCaseMode mode, uint32_t seed);
}

// A door the pathing knows about.  src: modding community (Buffout 4 PDB)
class PathingDoor {
public:
    uint32_t GetType();
};

// The type id: the CRC of the class name.  src: modding community (Buffout 4 PDB, name); body src: reasoned
uint32_t PathingDoor::GetType()
{
    uint32_t type;
    BSCRC32::FUN_141b10470(type, "PathingDoor", static_cast<BSCRC32::ForceCaseMode>(0), 0);
    return type;
}
}   // namespace f4m_140777a70

// @f4 0x140777aa0
namespace f4m_140777aa0 {
// An object with a 32-bit field at 0x10; the words below it are not read here.
struct Word10Holder
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t word10;   // 0x10
};

// Reads the object's 32-bit field at 0x10.
uint32_t FUN_140777aa0(Word10Holder* target)
{
    return target->word10;
}
}   // namespace f4m_140777aa0

// @f4 0x140777ab0
namespace f4m_140777ab0 {
// src: reasoned (a save stream with a 32-bit writer in slot 11)
class Stream_140777ab0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void WriteUInt32(uint32_t value); // slot 11
};

// src: RTTI
class PathingDoor
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Save(Stream_140777ab0* stream); // slot 3

    uint64_t unk08;
    uint32_t doorId; // 0x10
};

// Virtual slot 3: writes the door id.
void PathingDoor::Save(Stream_140777ab0* stream)
{
    stream->WriteUInt32(doorId);
}
}   // namespace f4m_140777ab0

// @f4 0x140777ad0
namespace f4m_140777ad0 {
extern uint32_t DAT_1438cce04;

struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x3];
    uint32_t unknown014;
    uint8_t unknown018[0x2a];
    uint8_t unknown042;
    uint8_t unknown043[0x2f];
    uint8_t unknown072;
};

struct Source
{
    virtual void unknown000() {}
    virtual void unknown008() {}
    virtual void unknown010() {}
    virtual void unknown018() {}
    virtual void unknown020() {}
    virtual void unknown028() {}
    virtual void unknown030() {}
    virtual void unknown038() {}
    virtual void unknown040() {}
    virtual void unknown048() {}
    virtual void unknown050() {}
    virtual void unknown058() {}
    virtual void unknown060(uint8_t* data) {}
};

void FUN_140777ad0(Object* object, Source* source)
{
    source->unknown060(&object->unknown010);
    object->unknown042 |= 2;
    object->unknown072 |= 2;
    object->unknown014 = DAT_1438cce04;
}
}   // namespace f4m_140777ad0

// @f4 0x140777b10
namespace f4m_140777b10 {
struct FUN_140777b10_Data;

class FUN_140777b10_Visitor
{
public:
    virtual void Unk00();
    virtual void Visit(FUN_140777b10_Data* data); // 0x08
};

// Reasoned: hands this object's data (at 0x10) to a visitor.
struct FUN_140777b10_Owner
{
    void FUN_140777b10(FUN_140777b10_Visitor* visitor);

    uint8_t unk00[0x10];
    uint8_t data[8]; // 0x10
};

void FUN_140777b10_Owner::FUN_140777b10(FUN_140777b10_Visitor* visitor)
{
    visitor->Visit(reinterpret_cast<FUN_140777b10_Data*>(data));
}
}   // namespace f4m_140777b10
