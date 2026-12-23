// src/f4staging/f4blk_1409b0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1409b4050
namespace f4m_1409b4050 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class CombatSharedObject
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

class CombatMovementRequest : public CombatSharedObject
{
public:
    int32_t Flags;              // 0x10

    uint32_t GetPriority() const { return (Flags >> 29) & 7; }
};

class CombatMovementRequestEvent
{
public:
    CombatMovementRequestEvent(CombatMovementRequest* apRequest) throw();
    ~CombatMovementRequestEvent() throw()
    {
        CombatMovementRequest* held = spRequest;
        if (held && AtomicDecrement(&held->refCount) == 0)
            held->DeleteThis();
    }

    CombatMovementRequest* spRequest;
};

struct CombatInfo_1409b4050 { char pad00[0x48]; uint32_t flags; };

class CombatController
{
public:
    char pad00[0x58];
    CombatInfo_1409b4050* pInfo;    // 0x58

    bool FUN_1409b4ac0(const CombatMovementRequestEvent& arEvent) throw();
};

class Actor
{
public:
    char pad00[0x328];
    CombatController* pCombatController;   // 0x328
};

extern uint32_t DAT_145a5c828;

namespace CombatSharedPath
{
    bool SendMovementRequest(Actor& arPartner, CombatMovementRequest* apMovementRequest);
}

// src: PC_PDB_2019 0x1409b4050
bool CombatSharedPath::SendMovementRequest(Actor& arPartner, CombatMovementRequest* apMovementRequest)
{
    CombatController* pController = arPartner.pCombatController;
    return !((DAT_145a5c828 & pController->pInfo->flags) > 0)
        && pController->FUN_1409b4ac0(CombatMovementRequestEvent(apMovementRequest))
        && apMovementRequest->GetPriority() != 3;
}
}   // namespace f4m_1409b4050

// @f4 0x1409b4250
namespace f4m_1409b4250 {
class Actor;
class NiPoint3;
class BSPathingLocation {
public:
    BSPathingLocation(const NiPoint3&, const BSPathingLocation&);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation&);
    char locationData[0x2b];
    unsigned char flags;
    int locationState;
};
struct PathRequest {
    char requestInfo[0x58];
    BSPathingLocation goal;
    char searchOptions[0xc8];
    float searchDistance;

    void SetGoal(const BSPathingLocation& location) {
        unsigned char savedFlags = goal.flags;
        goal = location;
        goal.flags = savedFlags;
    }
};
struct AvoidNode { float geometry[8];
    AvoidNode(const AvoidNode&); };
class CombatPath {
public:
    virtual void destroy();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void finalize();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual PathRequest* request();
    void FUN_1411da540(const AvoidNode& node);
};
CombatPath* FUN_1411f8180(Actor*, Actor*, float, int64_t);
AvoidNode FUN_1411f9070(const Actor&, float);
extern float DAT_1437218d8;
class CombatSharedPath {
public:
    static CombatPath* CreatePartnerFollowPath(Actor&, Actor&, const NiPoint3&, float);
};

// src: PC_PDB_2019 0x1409b4250
CombatPath* CombatSharedPath::CreatePartnerFollowPath(Actor& actor, Actor& partner,
    const NiPoint3& destination, float searchDistance) {
    CombatPath* path = FUN_1411f8180(&partner, &actor, DAT_1437218d8, 0x16);
    path->FUN_1411da540(FUN_1411f9070(partner, FLT_MAX));
    path->request()->searchDistance = searchDistance;
    path->request()->SetGoal(BSPathingLocation(destination, path->request()->goal));
    path->finalize();
    return path;
}
}   // namespace f4m_1409b4250

// @f4 0x1409b49c0
namespace f4m_1409b49c0 {
// FUN_1409b49c0: under the object's spin lock, looks up the entry for the key in DAT_145a5c878 and, when there is
// one, returns what FUN_1408a5250 says for its value and the argument; false otherwise. The shared BSSpinLock (scoped
// lock and unlock after CommonLibF4's BSAutoLock); BSTScatterTable after CommonLibF4; the object, the table and the
// value are private stand-ins.

void FUN_1400244d0(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        FUN_1400244d0(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);  // CalculateCRC32_32 (src: F4SE 0.6.23 GameUtilities.cpp)

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

class Value;

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint8_t unknown004[4];
        Value* value;
        Entry* next;
    };

    bool GetAt(const uint32_t& key, Value*& value)
    {
        uint32_t hash = HashKey(key);
        Entry* found = 0;
        if (entries)
        {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != 0;
        if (result)
            value = found->value;
        return result;
    }

    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    Entry* sentinel;
    uint8_t unknown018[8];
    Entry* entries;
};

class Argument;

extern uint32_t DAT_145a5c878;

bool FUN_1408a5250(Value* value, Argument* argument);

struct LockedTable
{
    bool FUN_1409b49c0(Argument* argument);

    uint8_t unknown000[8];
    ScatterTable table;
    BSSpinLock lock;
};

bool LockedTable::FUN_1409b49c0(Argument* argument)
{
    AutoLock guard(lock);
    bool result = false;
    uint32_t key = DAT_145a5c878;
    Value* value;
    if (table.GetAt(key, value))
        result = FUN_1408a5250(value, argument);
    return result;
}
}   // namespace f4m_1409b49c0

// @f4 0x1409b4ac0
namespace f4m_1409b4ac0 {
struct Callback;
struct CallbackTable;

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11be0(void* allocator);
void FUN_1408a4200(void* list, void* array);
bool FUN_1409b49c0(CallbackTable* table, Callback* callback);

extern uint32_t DAT_145a5c878;

// Holds a spin lock for the life of the object.
struct ScopedLock {
    ScopedLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, NULL); }

    ~ScopedLock()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            if (lockCount - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// One registered callback: two words of context and the function to call.
struct Callback {
    void* field_00;
    void* field_08;
    void (*function)(Callback* callback, void* argument);
};

// An array of callbacks with room for 16 in place before it uses the heap.
struct CallbackArray {
    struct Allocator {
        Allocator() : capacity(0), local(1) {}

        uint32_t capacity : 31;
        uint32_t local : 1;
        union {
            Callback* heap;
            Callback buffer[16];
        };
    };

    CallbackArray() { FUN_141b10d00(&base); }

    ~CallbackArray()
    {
        if (data()) {
            FUN_141b11be0(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    Callback* data() { return allocator.local ? allocator.buffer : allocator.heap; }

    Allocator allocator;
    BSTArrayBase base;
};

// One bucket entry of the key-to-list table.
struct TableEntry {
    uint32_t key;
    void* value;
    TableEntry* next;
};

// The result of a lookup: the entry and whether there was one.
struct TableLookup {
    TableEntry* entry;
    bool found;
};

struct CallbackTable {
    uint8_t field_00[0xc];
    uint32_t capacity;
    uint8_t field_10[0x8];
    TableEntry* sentinel;
    uint8_t field_20[0x8];
    TableEntry* entries;
    BSSpinLock lock;
    uint32_t enabledMask;
    uint32_t stamp;

    TableEntry* entryFor(uint32_t key, uint32_t hash)
    {
        TableEntry* result = NULL;
        if (entries) {
            TableEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    TableLookup find(uint32_t key, uint32_t hash)
    {
        TableLookup result;
        result.entry = entryFor(key, hash);
        result.found = result.entry != NULL;
        return result;
    }
};

// Calls every callback registered under the current key, under the table's lock.
bool FUN_1409b4ac0(CallbackTable* table, void* argument)
{
    bool called = false;
    if ((table->enabledMask & (1 << DAT_145a5c878)) > 0) {
        ScopedLock guard(&table->lock);

        uint32_t key = DAT_145a5c878;
        uint32_t stamp = table->stamp;
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);

        TableLookup found = table->find(key, hash);
        if (found.found) {
            void* list = found.entry->value;
            CallbackArray callbacks;
            FUN_1408a4200(list, &callbacks);

            for (uint32_t i = 0; i < callbacks.base.size; ++i) {
                Callback* callback = &callbacks.data()[i];
                if (table->stamp == stamp || FUN_1409b49c0(table, callback)) {
                    callback->function(callback, argument);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace f4m_1409b4ac0
