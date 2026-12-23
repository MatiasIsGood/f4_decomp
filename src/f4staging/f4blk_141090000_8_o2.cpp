// src/f4staging/f4blk_141090000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141098070
namespace f4m_141098070 {
// src: PC_PDB_2019 0x141098070

namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned int key, unsigned int seed);
}

struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();
};

struct ArcEntry {
    unsigned int key;
    unsigned int pad;
    void* arcs;
    ArcEntry* next;
};

struct CombatTargetMap {
    char pad00[0x14];
    unsigned int count;
    char pad18[0x08];
    ArcEntry* mapEnd;
    char pad28[0x08];
    ArcEntry* table;
    BSReadWriteLock Lock;
};

extern "C" void FUN_141097fc0(void* arcs, void const* functor);

struct WLock { BSReadWriteLock* p; };

struct Result { ArcEntry* e; bool ok; };
static inline void CallArcs(Result const& r, void const* f) {
    if (r.ok) FUN_141097fc0((char*)r.e->arcs + 8, f);
}

extern "C" void FUN_141098070(CombatTargetMap* self, unsigned int id, void const* functor)
{
    WLock lr = { &self->Lock };
    lr.p->LockForRead();
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, id, 0);
    ArcEntry* found = 0;
    ArcEntry* tbl = self->table;
    if (tbl) {
        ArcEntry* e = tbl + ((unsigned __int64)(self->count - 1) & (unsigned __int64)crc);
        if (e && e->next != found) {
            do {
                if (e->key == id) { found = e; break; }
                e = e->next;
                if (!e) break;
                if (e == self->mapEnd) break;
            } while (e);
        }
    }
    Result r = { found, found != 0 };
    CallArcs(r, functor);
    if (lr.p) lr.p->UnlockRead();
}
}   // namespace f4m_141098070

// @f4 0x141098130
namespace f4m_141098130 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_141098130(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_141098130

// @f4 0x1410981a0
namespace f4m_1410981a0 {
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

namespace BSCRC32 {
enum ForceCaseMode { kPreserveCase };
unsigned int GenerateCRC(unsigned int& crc, const char* __restrict text, ForceCaseMode mode, unsigned int seed);
}

extern unsigned int DAT_145a59514;
extern unsigned int DAT_145a59518;

class CombatPathBuilderStandard {
public:
    static unsigned int GetClassType() {
        if (!(DAT_145a59518 & 1)) {
            DAT_145a59518 |= 1;
            unsigned int crc;
            BSCRC32::GenerateCRC(crc, "CombatPathBuilderStandard", BSCRC32::kPreserveCase, 0);
            return DAT_145a59514 = crc;
        }
        return DAT_145a59514;
    }
};

namespace CombatPathBuilderUtilities {
template <class Request> unsigned int GetBuilderType(Request* request);

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> FindTargetRequest;

// src: PC_PDB_2019 0x1410981a0
template <>
unsigned int GetBuilderType<const FindTargetRequest>(const FindTargetRequest* request) {
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(request) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return CombatPathBuilderStandard::GetClassType();
    return CombatPathBuilderStandard::GetClassType();
}
}
}   // namespace f4m_1410981a0

// @f4 0x141098200
namespace f4m_141098200 {
extern int DAT_145a59518;
extern int DAT_145a59514;
void FUN_141b10470(void*, const char*, int, int);

int FUN_141098200()
{
    if ((DAT_145a59518 & 1) == 0)
    {
        DAT_145a59518 = DAT_145a59518 | 1;
        int result;
        FUN_141b10470(&result, "CombatPathBuilderStandard", 0, 0);
        DAT_145a59514 = result;
    }
    return DAT_145a59514;
}
}   // namespace f4m_141098200

// @f4 0x141098250
namespace f4m_141098250 {
class CombatPathingTypeSink
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual bool WriteTypeID(uint32_t typeID);
};

extern uint32_t DAT_145ad866c;
extern uint32_t DAT_145ad8668;
void FUN_141b10470(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicyFindTargetLocation": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicyFindTargetLocationType(CombatPathingTypeSink* sink)
{
    uint32_t typeID;
    if (!(DAT_145ad866c & 1)) {
        DAT_145ad866c |= 1;
        typeID = 0;
        FUN_141b10470(&typeID, "CombatPathingGoalPolicyFindTargetLocation", nullptr, nullptr);
        DAT_145ad8668 = typeID;
    }
    sink->WriteTypeID(DAT_145ad8668);
}
}   // namespace f4m_141098250

// @f4 0x1410982c0
namespace f4m_1410982c0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_1410982c0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1410982c0

// @f4 0x1410984b0
namespace f4m_1410984b0 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 FUN_14108b190();

void FUN_1410984b0(void*, Arg1* apArg1)
{
	unsigned __int64 r0 = FUN_14108b190();
	unsigned __int64 v0 = r0;
	apArg1->u0 = v0;
}
}   // namespace f4m_1410984b0

// @f4 0x1410984d0
namespace f4m_1410984d0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_14109edb0(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_1410984d0(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_14109edb0(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1410984d0

// @f4 0x141098640
namespace f4m_141098640 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1410984d0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1410a1030(Object* object);

// Retries an operation until it succeeds.
void FUN_141098640(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1410984d0(object, object->field_20, value, id, arg, extra))
        FUN_1410a1030(object);
}
}   // namespace f4m_141098640

// @f4 0x1410986d0
namespace f4m_1410986d0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct RefHandle
{
    uint32_t handle;
};

struct RefArray : BSTArrayHeapAllocator, BSTArrayBase
{
    const RefHandle& operator[](uint32_t index) const { return ((const RefHandle*)data)[index]; }
};

static inline int CompareHandle(const RefHandle& a, const RefHandle& b)
{
    if (a.handle > b.handle)
        return 1;
    if (b.handle > a.handle)
        return -1;
    return 0;
}

// src: PC_PDB_2019 0x141260df0
// SortedFind<unsigned int,ArrayQuickSortFunctor<unsigned int>,BSTArrayHeapAllocator,unsigned int> in the 2019 PC symbols; placeholder name kept (template: SortedFind<unsigned int,ArrayQuickSortFunctor<unsigned int>,BSTArrayHeapAllocator,unsigned int>)
unsigned int FUN_1410986d0(const RefArray& arArray, const RefHandle& arValue)
{
    int high = (int)arArray.size;
    unsigned int foundIndex = 0xFFFFFFFFu;
    bool found = false;
    int low = 0;

    if (high == 0)
    {
        foundIndex = (unsigned int)low;
    }
    else
    {
        --high;
        while (low <= high && foundIndex == 0xFFFFFFFFu)
        {
            int mid = low + ((high - low) >> 1);
            int cmp = CompareHandle(arValue, arArray[(unsigned int)mid]);
            if (cmp < 0)
            {
                high = mid - 1;
            }
            else if (cmp > 0)
            {
                low = mid + 1;
            }
            else
            {
                foundIndex = (unsigned int)mid;
                found = true;
            }
        }
        if (foundIndex == 0xFFFFFFFFu)
        {
            foundIndex = (unsigned int)low;
        }
    }

    return found ? foundIndex : 0xFFFFFFFFu;
}
}   // namespace f4m_1410986d0

// @f4 0x141098760
namespace f4m_141098760 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct RefHandle
{
    uint32_t handle;
};

struct RefArray : BSTArrayHeapAllocator, BSTArrayBase
{
    const RefHandle& operator[](uint32_t index) const { return ((const RefHandle*)data)[index]; }
};

static inline int CompareHandle(const RefHandle& a, const RefHandle& b)
{
    if (a.handle > b.handle)
        return 1;
    if (b.handle > a.handle)
        return -1;
    return 0;
}

// src: PC_PDB_2019 0x141260df0
// SortedFind<unsigned int,BSTArrayHeapAllocator> in the 2019 PC symbols; placeholder name kept (template: SortedFind<unsigned int,BSTArrayHeapAllocator>)
unsigned int FUN_141098760(const RefArray& arArray, const RefHandle& arValue)
{
    int high = (int)arArray.size;
    unsigned int foundIndex = 0xFFFFFFFFu;
    bool found = false;
    int low = 0;

    if (high == 0)
    {
        foundIndex = (unsigned int)low;
    }
    else
    {
        --high;
        while (low <= high && foundIndex == 0xFFFFFFFFu)
        {
            int mid = low + ((high - low) >> 1);
            int cmp = CompareHandle(arValue, arArray[(unsigned int)mid]);
            if (cmp < 0)
            {
                high = mid - 1;
            }
            else if (cmp > 0)
            {
                low = mid + 1;
            }
            else
            {
                foundIndex = (unsigned int)mid;
                found = true;
            }
        }
        if (foundIndex == 0xFFFFFFFFu)
        {
            foundIndex = (unsigned int)low;
        }
    }

    return found ? foundIndex : 0xFFFFFFFFu;
}
}   // namespace f4m_141098760

// @f4 0x1410987f0
namespace f4m_1410987f0 {
class SortedArray;

extern int32_t FUN_141097be0(const SortedArray* entries, const uint32_t& entry);
extern void FUN_1410a0030(SortedArray* entries, uint32_t index, const uint32_t& entry);

int32_t FUN_1410987f0(SortedArray* entries, const uint32_t& entry)
{
    const int32_t index = FUN_141097be0(entries, entry);
    if (index != -1)
        FUN_1410a0030(entries, index, entry);
    return index;
}
}   // namespace f4m_1410987f0

// @f4 0x1410988d0
namespace f4m_1410988d0 {
int FUN_141097d00(void* object, void* value);
void FUN_1410a00a0(void* object, int index, void* value);

int FUN_1410988d0(void* object, void* value)
{
    int index = FUN_141097d00(object, value);
    if (index != -1)
        FUN_1410a00a0(object, index, value);
    return index;
}
}   // namespace f4m_1410988d0

// @f4 0x141098920
namespace f4m_141098920 {
extern char DAT_142d64620;
extern char DAT_142d64660;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_14109e810();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141098920(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_14109e810();
    owner = object;
    key = id;
    object->vtable = &DAT_142d64620;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d64660;
    return object;
}
}   // namespace f4m_141098920

// @f4 0x1410989e0
namespace f4m_1410989e0 {
extern char DAT_142d645a0;
extern char DAT_142d645e0;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_14109e8a0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1410989e0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_14109e8a0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d645a0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d645e0;
    return object;
}
}   // namespace f4m_1410989e0

// @f4 0x141098aa0
namespace f4m_141098aa0 {
extern char DAT_142d64520;
extern char DAT_142d64560;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_14109e930();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141098aa0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_14109e930();
    owner = object;
    key = id;
    object->vtable = &DAT_142d64520;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d64560;
    return object;
}
}   // namespace f4m_141098aa0

// @f4 0x141098b60
namespace f4m_141098b60 {
extern char DAT_142d644a0;
extern char DAT_142d644e0;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_14109e9e0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141098b60(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_14109e9e0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d644a0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d644e0;
    return object;
}
}   // namespace f4m_141098b60

// @f4 0x141098c20
namespace f4m_141098c20 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d64288;
extern char DAT_142d642c8;
extern unsigned int DAT_145ad8650;
extern unsigned int DAT_145ad8654;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141098c20(Registrant* object)
{
    if ((DAT_145ad8654 & 1) == 0) {
        DAT_145ad8654 |= 1;
        DAT_145ad8650 = FUN_14108a550("CombatTargetLocation");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad8650;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d64288;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d642c8;
    return object;
}
}   // namespace f4m_141098c20

// @f4 0x141098d10
namespace f4m_141098d10 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d64308;
extern char DAT_142d64348;
extern unsigned int DAT_145ad8658;
extern unsigned int DAT_145ad865c;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141098d10(Registrant* object)
{
    if ((DAT_145ad865c & 1) == 0) {
        DAT_145ad865c |= 1;
        DAT_145ad8658 = FUN_14108a550("CombatTargetLocationSearch");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad8658;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d64308;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d64348;
    return object;
}
}   // namespace f4m_141098d10

// @f4 0x141098e00
namespace f4m_141098e00 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d64388;
extern char DAT_142d643c8;
extern unsigned int DAT_145ad8660;
extern unsigned int DAT_145ad8664;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141098e00(Registrant* object)
{
    if ((DAT_145ad8664 & 1) == 0) {
        DAT_145ad8664 |= 1;
        DAT_145ad8660 = FUN_14108a550("CombatTargetLocationSearchResult");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad8660;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d64388;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d643c8;
    return object;
}
}   // namespace f4m_141098e00

// @f4 0x141098ef0
namespace f4m_141098ef0 {
extern int FUN_14109ea90();
extern void FUN_1410995c0(void* subobject, int value);
extern void FUN_141099500(void* subobject, int value);
extern void FUN_141098f80(void* subobject);

extern char DAT_142d64700;
extern char DAT_142d64720;
extern char DAT_142d64738;
extern char DAT_142d64758;
extern char DAT_142d64778;
extern char DAT_142d64798;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* FUN_141098ef0(MultiBaseObject* object)
{
    FUN_1410995c0(&object->vtable0, FUN_14109ea90());
    FUN_141099500(&object->vtable1, FUN_14109ea90());
    FUN_141098f80(&object->vtable2);
    object->vtable0 = &DAT_142d64700;
    object->vtable1 = &DAT_142d64720;
    object->vtable2 = &DAT_142d64738;
    object->vtable3 = &DAT_142d64758;
    object->vtable4 = &DAT_142d64778;
    object->vtable5 = &DAT_142d64798;
    return object;
}
}   // namespace f4m_141098ef0

// @f4 0x141098f80
namespace f4m_141098f80 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d64680;
extern char DAT_142d646a0;
extern char DAT_142d646c0;
extern char DAT_142d646e0;

void FUN_141098b60(Part* part);
void FUN_141098aa0(Part* part);
void FUN_1410989e0(Part* part);
void FUN_141098920(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* FUN_141098f80(Request* object)
{
    FUN_141098b60(&object->part_00);
    FUN_141098aa0(&object->part_08);
    FUN_1410989e0(&object->part_10);
    FUN_141098920(&object->part_18);
    object->part_00.vtable = &DAT_142d64680;
    object->part_08.vtable = &DAT_142d646a0;
    object->part_10.vtable = &DAT_142d646c0;
    object->part_18.vtable = &DAT_142d646e0;
    return object;
}
}   // namespace f4m_141098f80
