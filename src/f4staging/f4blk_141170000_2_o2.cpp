// src/f4staging/f4blk_141170000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>

// @f4 0x141172140
namespace f4m_141172140 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
// "CombatPathBuilderStandard"
extern const char DAT_142d090b8[];
extern uint32_t DAT_145a59518;
extern uint32_t DAT_145a59514;
extern uint32_t DAT_145a59520;
extern uint32_t DAT_145a5951c;

// Path object flags at +0x144.  src: reasoned layout (bit tests)
struct CombatPath141172140 {
    uint8_t unk000[0x144];
    union {
        uint32_t flags;
        uint8_t lowFlags;
    };

    inline bool IsBuilt() const { return ((flags >> 1) & 1) != 0; }
    inline bool IsOpen() const { return (lowFlags & 1) != 0; }
};

__forceinline uint32_t GetStandardBuilderTypeId141172140()
{
    if (!(DAT_145a59518 & 1)) {
        DAT_145a59518 |= 1;
        uint32_t hash;
        FUN_141b10470(&hash, DAT_142d090b8, 0, 0);
        DAT_145a59514 = hash;
    }
    return DAT_145a59514;
}

__forceinline uint32_t GetOpenBuilderTypeId141172140()
{
    if (!(DAT_145a59520 & 1)) {
        DAT_145a59520 |= 1;
        uint32_t hash;
        FUN_141b10470(&hash, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = hash;
    }
    return DAT_145a5951c;
}

// src: reasoned name (name hash of the path builder type the path uses: standard when both flag bits are set, else open)
uint32_t CombatPath_GetPathBuilderTypeId_141172140(CombatPath141172140* path)
{
    bool built = path->IsBuilt();
    if (built && path->IsOpen())
        return GetStandardBuilderTypeId141172140();
    if (built && !path->IsOpen())
        return GetOpenBuilderTypeId141172140();
    return GetOpenBuilderTypeId141172140();
}
}   // namespace f4m_141172140

// @f4 0x1411721f0
namespace f4m_1411721f0 {
class CombatPathingGoalPolicyReturnToCombatArea;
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

extern unsigned int DAT_145a5951c;
extern unsigned int DAT_145a59520;

class CombatPathBuilderOpen {
public:
    static unsigned int GetClassType() {
        if (!(DAT_145a59520 & 1)) {
            DAT_145a59520 |= 1;
            unsigned int crc;
            BSCRC32::GenerateCRC(crc, "CombatPathBuilderOpen", BSCRC32::kPreserveCase, 0);
            return DAT_145a5951c = crc;
        }
        return DAT_145a5951c;
    }
};

namespace CombatPathBuilderUtilities {
template <class Request> unsigned int GetBuilderType(Request* request);

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>
    ReturnToCombatAreaRequest;

// src: PC_PDB_2019 0x1411721f0
template <>
unsigned int GetBuilderType<const ReturnToCombatAreaRequest>(const ReturnToCombatAreaRequest* request) {
    // The open builder is used for either value of the standard-goal flag.
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(request) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return CombatPathBuilderOpen::GetClassType();
    return CombatPathBuilderOpen::GetClassType();
}
}
}   // namespace f4m_1411721f0

// @f4 0x141172250
namespace f4m_141172250 {
extern "C" uint32_t DAT_145a5951c;  // the resolved id
extern "C" uint32_t DAT_145a59520;  // bit 0: the id has been resolved
extern "C" char DAT_142d090d8[];    // "CombatPathBuilderOpen"
extern "C" void FUN_141b10470(uint32_t* id, const char* name, int32_t mode, int32_t flags);

// Resolves the CombatPathBuilderOpen name to its id once and returns it.
// src: string "CombatPathBuilderOpen"
uint32_t CombatPathBuilderOpenID()
{
    if ((DAT_145a59520 & 1) == 0) {
        DAT_145a59520 |= 1;
        uint32_t id;
        FUN_141b10470(&id, DAT_142d090d8, 0, 0);
        DAT_145a5951c = id;
    }
    return DAT_145a5951c;
}
}   // namespace f4m_141172250

// @f4 0x1411722a0
namespace f4m_1411722a0 {
extern unsigned int DAT_145a59520;
extern unsigned int DAT_145a5951c;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathBuilderOpen", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathBuilderOpen_1411722a0()
{
    if (!(DAT_145a59520 & 1))
    {
        DAT_145a59520 |= 1;
        unsigned int crc;
        FUN_141b10470(&crc, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = crc;
    }
    return DAT_145a5951c;
}
}   // namespace f4m_1411722a0

// @f4 0x1411722f0
namespace f4m_1411722f0 {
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

extern uint32_t DAT_145ad9ba4;
extern uint32_t DAT_145ad9ba0;
void FUN_141b10470(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicyFindValidLocation": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicyFindValidLocationType(CombatPathingTypeSink* sink)
{
    uint32_t typeID;
    if (!(DAT_145ad9ba4 & 1)) {
        DAT_145ad9ba4 |= 1;
        typeID = 0;
        FUN_141b10470(&typeID, "CombatPathingGoalPolicyFindValidLocation", nullptr, nullptr);
        DAT_145ad9ba0 = typeID;
    }
    sink->WriteTypeID(DAT_145ad9ba0);
}
}   // namespace f4m_1411722f0

// @f4 0x141172360
namespace f4m_141172360 {
struct PathingGoal;
struct PathRequest
{
    virtual void Destroy();
    virtual void Start();
    virtual void Finish();
    virtual void Cancel();
    virtual void Reset();
    virtual void Save();
    virtual void Load();
    virtual void Update();
    virtual PathingGoal* FindGoal(uint32_t policyId);

    PathingGoal* FUN_141172360();
};

extern uint32_t DAT_145ad9b9c;
extern uint32_t DAT_145ad9b98;

void FUN_141b10470(uint32_t* hash, const char* text, uint32_t seed, uint32_t flags);

inline uint32_t ReturnToCombatAreaId()
{
    if (!(DAT_145ad9b9c & 1))
    {
        DAT_145ad9b9c |= 1;
        uint32_t policyId = 0;
        FUN_141b10470(&policyId, "CombatPathingGoalPolicyReturnToCombatArea", 0, 0);
        DAT_145ad9b98 = policyId;
        return policyId;
    }
    return DAT_145ad9b98;
}

PathingGoal* PathRequest::FUN_141172360()
{
    return FindGoal(ReturnToCombatAreaId());
}
}   // namespace f4m_141172360

// @f4 0x1411724f0
namespace f4m_1411724f0 {
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry_1411724f0
{
    uint32_t key;               // 0x00
    uint32_t value;             // 0x04
    HashEntry_1411724f0* next;  // 0x08
};

// The table: bucket array at 0x20.
struct HashTable_1411724f0
{
    int unk00;
    uint32_t count;      // 0x04
    uint32_t limit;      // 0x08
    uint32_t unk0C;      // 0x0C
    void* end;           // 0x10
    int unk18;
    HashEntry_1411724f0* buckets;   // 0x20
};

typedef void (*ReleaseEntryFn_1411724f0)(uint32_t* key, uint32_t* value);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(uint64_t*,int*);
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);

// Releases every node of the table with the given callback and optionally frees its bucket array.
void FUN_1411724f0(HashTable_1411724f0* table, ReleaseEntryFn_1411724f0 release, bool freeBuckets)
{
    HashEntry_1411724f0* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                uint32_t key = entry->key;
                release(&key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (freeBuckets)
        {
            HashEntry_1411724f0* block = table->buckets;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)block, 0);
            table->count = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->limit = table->count;
    table->unk0C = table->count;
}
}   // namespace f4m_1411724f0

// @f4 0x1411725c0
namespace f4m_1411725c0 {
typedef uint32_t ScatterKey_1411725c0;
typedef uint32_t ScatterVal_1411725c0;

struct ScatterEntry_1411725c0 {
    ScatterKey_1411725c0 key;
    ScatterVal_1411725c0 val;
    ScatterEntry_1411725c0* next;
    ScatterEntry_1411725c0(ScatterKey_1411725c0 k, const ScatterVal_1411725c0& v, ScatterEntry_1411725c0* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
    ScatterEntry_1411725c0* FUN_14117d560(void* table, ScatterEntry_1411725c0* entries);
    void FUN_141b107a0(uint32_t* outHash, ScatterKey_1411725c0 key, uint32_t seed);
}

struct ScatterTable_1411725c0 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry_1411725c0* sentinel;

    bool SetAt(ScatterEntry_1411725c0* entries, uint32_t hash, const ScatterKey_1411725c0& key, const ScatterVal_1411725c0& val, void* functor);
};

// Inserts or updates a key-value entry in the scatter table, resolving bucket collisions.
// src: PC_PDB_2019 0x1411725c0
bool ScatterTable_1411725c0::SetAt(ScatterEntry_1411725c0* entries, uint32_t hash, const ScatterKey_1411725c0& key, const ScatterVal_1411725c0& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry_1411725c0* slot = &entries[(capacity - 1) & hash];
        ScatterKey_1411725c0 k = key;
        if (!slot->next) {
            new (slot) ScatterEntry_1411725c0(k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry_1411725c0* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry_1411725c0* spare = FUN_14117d560(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    FUN_141b107a0(&homeHash, slot->key, 0);
                    ScatterEntry_1411725c0* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry_1411725c0(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry_1411725c0* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry_1411725c0), slot, sizeof(ScatterEntry_1411725c0));
                        prev->next = spare;
                        new (slot) ScatterEntry_1411725c0(key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1411725c0

// @f4 0x141172730
namespace f4m_141172730 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1411725c0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_141181e00(Object* object);

// Retries an operation until it succeeds.
void FUN_141172730(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1411725c0(object, object->field_20, value, id, arg, extra))
        FUN_141181e00(object);
}
}   // namespace f4m_141172730

// @f4 0x1411727e0
namespace f4m_1411727e0 {
extern char DAT_142d724a0;
extern char DAT_142d724e0;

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

uint32_t FUN_14117cb20();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1411727e0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_14117cb20();
    owner = object;
    key = id;
    object->vtable = &DAT_142d724a0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d724e0;
    return object;
}
}   // namespace f4m_1411727e0

// @f4 0x1411728a0
namespace f4m_1411728a0 {
extern char DAT_142d72000;
extern char DAT_142d72040;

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

uint32_t FUN_14117cbb0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1411728a0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_14117cbb0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d72000;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d72040;
    return object;
}
}   // namespace f4m_1411728a0

// @f4 0x141172960
namespace f4m_141172960 {
extern char DAT_142d72420;
extern char DAT_142d72460;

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

uint32_t FUN_14117cc40();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141172960(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_14117cc40();
    owner = object;
    key = id;
    object->vtable = &DAT_142d72420;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d72460;
    return object;
}
}   // namespace f4m_141172960

// @f4 0x141172a20
namespace f4m_141172a20 {
extern char DAT_142d71f80;
extern char DAT_142d71fc0;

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

uint32_t FUN_14117ccd0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141172a20(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_14117ccd0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d71f80;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d71fc0;
    return object;
}
}   // namespace f4m_141172a20

// @f4 0x141172ae0
namespace f4m_141172ae0 {
extern char DAT_142d723a0;
extern char DAT_142d723e0;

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

uint32_t FUN_14117cd60();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141172ae0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_14117cd60();
    owner = object;
    key = id;
    object->vtable = &DAT_142d723a0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d723e0;
    return object;
}
}   // namespace f4m_141172ae0

// @f4 0x141172ba0
namespace f4m_141172ba0 {
extern char DAT_142d71f00;
extern char DAT_142d71f40;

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

uint32_t FUN_14117ce10();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141172ba0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_14117ce10();
    owner = object;
    key = id;
    object->vtable = &DAT_142d71f00;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d71f40;
    return object;
}
}   // namespace f4m_141172ba0

// @f4 0x141172c60
namespace f4m_141172c60 {
extern char DAT_142d72320;
extern char DAT_142d72360;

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

uint32_t FUN_14117cec0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141172c60(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_14117cec0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d72320;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d72360;
    return object;
}
}   // namespace f4m_141172c60

// @f4 0x141172d20
namespace f4m_141172d20 {
extern char DAT_142d71e80;
extern char DAT_142d71ec0;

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

uint32_t FUN_14117cf70();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141172d20(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_14117cf70();
    owner = object;
    key = id;
    object->vtable = &DAT_142d71e80;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d71ec0;
    return object;
}
}   // namespace f4m_141172d20

// @f4 0x141172de0
namespace f4m_141172de0 {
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

extern char DAT_142d72658;
extern char DAT_142d72698;
extern unsigned int DAT_145ad9b90;
extern unsigned int DAT_145ad9b94;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141172de0(Registrant* object)
{
    if ((DAT_145ad9b94 & 1) == 0) {
        DAT_145ad9b94 |= 1;
        DAT_145ad9b90 = FUN_14108a550("CombatDisableActionController");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad9b90;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d72658;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d72698;
    return object;
}
}   // namespace f4m_141172de0

// @f4 0x141172ed0
namespace f4m_141172ed0 {
extern int FUN_14117d020();
extern void FUN_141173950(void* subobject, int value);
extern void FUN_1411737d0(void* subobject, int value);
extern void FUN_141172ff0(void* subobject);

extern char DAT_142d72580;
extern char DAT_142d725a0;
extern char DAT_142d725b8;
extern char DAT_142d725d8;
extern char DAT_142d725f8;
extern char DAT_142d72618;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* FUN_141172ed0(MultiBaseObject* object)
{
    FUN_141173950(&object->vtable0, FUN_14117d020());
    FUN_1411737d0(&object->vtable1, FUN_14117d020());
    FUN_141172ff0(&object->vtable2);
    object->vtable0 = &DAT_142d72580;
    object->vtable1 = &DAT_142d725a0;
    object->vtable2 = &DAT_142d725b8;
    object->vtable3 = &DAT_142d725d8;
    object->vtable4 = &DAT_142d725f8;
    object->vtable5 = &DAT_142d72618;
    return object;
}
}   // namespace f4m_141172ed0

// @f4 0x141172f60
namespace f4m_141172f60 {
extern int FUN_14117d130();
extern void FUN_141173a10(void* subobject, int value);
extern void FUN_141173890(void* subobject, int value);
extern void FUN_141173070(void* subobject);

extern char DAT_142d720e0;
extern char DAT_142d72100;
extern char DAT_142d72118;
extern char DAT_142d72138;
extern char DAT_142d72158;
extern char DAT_142d72178;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* FUN_141172f60(MultiBaseObject* object)
{
    FUN_141173a10(&object->vtable0, FUN_14117d130());
    FUN_141173890(&object->vtable1, FUN_14117d130());
    FUN_141173070(&object->vtable2);
    object->vtable0 = &DAT_142d720e0;
    object->vtable1 = &DAT_142d72100;
    object->vtable2 = &DAT_142d72118;
    object->vtable3 = &DAT_142d72138;
    object->vtable4 = &DAT_142d72158;
    object->vtable5 = &DAT_142d72178;
    return object;
}
}   // namespace f4m_141172f60

// @f4 0x141172ff0
namespace f4m_141172ff0 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d72500;
extern char DAT_142d72520;
extern char DAT_142d72540;
extern char DAT_142d72560;

void FUN_141172c60(Part* part);
void FUN_141172ae0(Part* part);
void FUN_141172960(Part* part);
void FUN_1411727e0(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* FUN_141172ff0(Request* object)
{
    FUN_141172c60(&object->part_00);
    FUN_141172ae0(&object->part_08);
    FUN_141172960(&object->part_10);
    FUN_1411727e0(&object->part_18);
    object->part_00.vtable = &DAT_142d72500;
    object->part_08.vtable = &DAT_142d72520;
    object->part_10.vtable = &DAT_142d72540;
    object->part_18.vtable = &DAT_142d72560;
    return object;
}
}   // namespace f4m_141172ff0
