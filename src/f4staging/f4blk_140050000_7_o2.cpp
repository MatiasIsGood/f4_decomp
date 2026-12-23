// src/f4staging/f4blk_140050000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include <type_traits>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1400571a0
namespace f4m_1400571a0 {
struct ReadWriteLock
{
    uint32_t writer;
    uint32_t state;
};

struct ExtraDataList;
struct ExtraValueList;
struct ExtraValue;

struct AlignedExtraValue
{
    void** dispatch;
    ExtraValue* next;
    uint64_t valueType;
    uint64_t valueFlags;
    __m128 value;
};

struct LockedExtraData
{
    void** dispatch;

    ExtraDataList& GetList()
    {
        return *reinterpret_cast<ExtraDataList*>(reinterpret_cast<char*>(this) + sizeof(dispatch));
    }

    ReadWriteLock& GetLock()
    {
        const size_t lockOffset = 0x20;
        return *reinterpret_cast<ReadWriteLock*>(reinterpret_cast<char*>(this) + lockOffset);
    }
};

void FUN_141b10930(ReadWriteLock* lock);
void FUN_141b10bf0(ReadWriteLock* lock);
ExtraValueList* FUN_140080680(ExtraDataList* extras, uint8_t type);
AlignedExtraValue* FUN_140044b40(ExtraValueList* values, uint32_t type);

struct ReadLockScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock* target)
    {
        lock = target;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

struct ObjectReference
{
    LockedExtraData* GetExtraData() const
    {
        const size_t extraDataOffset = 0x100;
        return *reinterpret_cast<LockedExtraData* const*>(reinterpret_cast<const char*>(this) + extraDataOffset);
    }

    bool FUN_1400571a0(__m128& result) const;
};

bool ObjectReference::FUN_1400571a0(__m128& result) const
{
    LockedExtraData* extras = GetExtraData();
    ReadLockScope scope;
    scope.Enter(&extras->GetLock());
    ExtraValueList* values = FUN_140080680(&extras->GetList(), 0x16);
    scope.Leave();

    if (values)
    {
        AlignedExtraValue* entry = FUN_140044b40(values, 2);
        if (entry)
        {
            result = entry->value;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1400571a0

// @f4 0x140057230
namespace f4m_140057230 {
class BSExtraData;
class TESObjectCELL;
class BGSInventoryList;
struct LOADED_REF_DATA;

// src: PC_PDB_2019, read-lock methods and policy.
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// src: PC_PDB_2019, extra-data lookup.
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t type) const throw();

private:
    BSExtraData* head;
    BSExtraData** tail;
    const void* presenceBits;
};

// src: reasoned names from the reference count, list lookup, and read lock.
class ExtraDataList
{
public:
    uint32_t refCount;
    BaseExtraList extraData;
    BSReadWriteLock lock;
};

// src: PC_PDB_2019, reference layout with opaque subobjects.
class TESObjectREFR
{
    std::aligned_storage<32, 8>::type form;
    std::aligned_storage<16, 8>::type handle;
    std::aligned_storage<8, 8>::type activeGraphEventSink;
    std::aligned_storage<8, 8>::type animationGraphEventSink;
    std::aligned_storage<8, 8>::type inventoryListEventSink;
    std::aligned_storage<8, 8>::type animationGraphManagerHolder;
    std::aligned_storage<8, 8>::type keywordForm;
    std::aligned_storage<8, 8>::type actorValueOwner;
    std::aligned_storage<88, 8>::type actorValueEventSource;
    TESObjectCELL* pParentCell;
    std::aligned_storage<48, 8>::type data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;

public:
    ExtraDataList* spExtraList;
};

// src: RTTI and reasoned names from the action chain and surface-velocity update.
class InitActionI
{
public:
    virtual ~InitActionI();

private:
    InitActionI* next;
};

class ExtraInitActions
{
public:
    InitActionI* Find(unsigned int type) const throw();
};

class hknpLinearSurfaceVelocity : public hkReferencedObject
{
    std::aligned_storage<32, 8>::type surfaceVelocitySettings;

public:
    hkVector4f linearVelocity;
};

namespace BGSConveyorBelt
{
    class ConveyorBelt : public InitActionI
    {
    public:
        hknpLinearSurfaceVelocity* surfaceVelocity;
        const void* nodeName;
        hkVector4f linearVelocityLS;
        bool startsEnabled;
        bool reversed;
    };

    enum
    {
        kExtraInitActions = 0x16,
        kConveyorBeltAction = 2
    };

    bool SetLinVelLocalSpace(TESObjectREFR& arReference, const hkVector4f& arLinearVelocityLS);
}

// src: PC_PDB_2019 0x140057230
bool BGSConveyorBelt::SetLinVelLocalSpace(
    TESObjectREFR& arReference, const hkVector4f& arLinearVelocityLS)
{
    ExtraDataList* extraList = arReference.spExtraList;
    ExtraInitActions* actions;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(extraList->lock);
        actions = reinterpret_cast<ExtraInitActions*>(extraList->extraData.GetExtraData(kExtraInitActions));
    }

    if (actions)
    {
        InitActionI* action = actions->Find(kConveyorBeltAction);
        if (!action)
            return false;

        ConveyorBelt& belt = static_cast<ConveyorBelt&>(*action);
        const hkVector4f linearVelocityLS = arLinearVelocityLS;
        belt.linearVelocityLS = linearVelocityLS;
        if (hknpLinearSurfaceVelocity* surfaceVelocity = belt.surfaceVelocity)
        {
            const hkVector4f& direction = belt.reversed
                ? hkVector4f::getConstant<HK_QUADREAL_MINUS1>()
                : hkVector4f::getConstant<HK_QUADREAL_1>();
            surfaceVelocity->linearVelocity.setMul(direction, linearVelocityLS);
        }
        return true;
    }

    return false;
}
}   // namespace f4m_140057230

// @f4 0x1400572f0
namespace f4m_1400572f0 {
struct BSReadWriteLock
{
    void FUN_141b10930();
    void FUN_141b10bf0();
};

struct ReadLockScope
{
    BSReadWriteLock* lock;
};

struct ExtraOwner;

struct ExtraEntry
{
    void FUN_140059550(ExtraOwner* owner, bool flag);
};

struct ExtraData
{
    ExtraEntry* FUN_140044b40(uint32_t index);
};

struct ExtraList
{
    ExtraData* FUN_140080680(uint8_t type);
};

struct ExtraContainer
{
    uint64_t unk00;
    ExtraList list;
    uint64_t unk10;
    uint64_t unk18;
    BSReadWriteLock lock;
};

struct ExtraOwner
{
    ExtraContainer* GetContainer() const { return *reinterpret_cast<ExtraContainer* const*>(reinterpret_cast<const uint8_t*>(this) + 0x100); }

    bool FUN_1400572f0(bool flag);
};

bool ExtraOwner::FUN_1400572f0(bool flag)
{
    ExtraContainer* container = GetContainer();
    ReadLockScope scope = { &container->lock };
    scope.lock->FUN_141b10930();
    ExtraData* data = container->list.FUN_140080680(0x16);
    if (scope.lock)
        scope.lock->FUN_141b10bf0();
    if (data)
    {
        ExtraEntry* entry = data->FUN_140044b40(2);
        if (entry)
        {
            entry->FUN_140059550(this, flag);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1400572f0

// @f4 0x140057400
namespace f4m_140057400 {
// BGSConveyorBelt::SetReverse  // src: PDB 1.10.155

struct ReadLock
{
    uint32_t writerThread;
    uint32_t state;
};

struct ExtraDataRecord;

struct ExtraDataList
{
    ExtraDataRecord* first;
    void* lastLink;
    const uint8_t* presence;
};

struct LockedExtraData
{
    uint64_t reserved00;
    ExtraDataList list;
    ReadLock lock;
};

struct ObjectReference
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint64_t reserved40;
    uint64_t reserved48;
    uint64_t reserved50;
    uint64_t reserved58;
    uint64_t reserved60;
    uint64_t reserved68;
    uint64_t reserved70;
    uint64_t reserved78;
    uint64_t reserved80;
    uint64_t reserved88;
    uint64_t reserved90;
    uint64_t reserved98;
    uint64_t reserveda0;
    uint64_t reserveda8;
    uint64_t reservedb0;
    uint64_t reservedb8;
    uint64_t reservedc0;
    uint64_t reservedc8;
    uint64_t reservedd0;
    uint64_t reservedd8;
    uint64_t reservede0;
    uint64_t reservede8;
    uint64_t reservedf0;
    uint64_t reservedf8;
    LockedExtraData* extraData;
};

extern __m128 DAT_143828460;
extern __m128 DAT_143828480;

void FUN_141b10930(ReadLock* lock);
void FUN_141b10bf0(ReadLock* lock);
ExtraDataRecord* FUN_140080680(ExtraDataList* list, uint8_t type);
__m128* FUN_140044b40(ExtraDataRecord* extra, uint32_t propertyType);

struct ReadGuard
{
    ReadLock* lock;

    void Enter(ReadLock& readLock)
    {
        lock = &readLock;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock != nullptr)
            FUN_141b10bf0(lock);
    }
};

bool FUN_140057400(ObjectReference* reference, bool enabled)
{
    LockedExtraData* extraData = reference->extraData;
    ReadGuard guard;
    guard.Enter(extraData->lock);
    ExtraDataRecord* extra = FUN_140080680(&extraData->list, 0x16);
    guard.Leave();

    if (extra != nullptr)
    {
        __m128* action = FUN_140044b40(extra, 2);
        __m128* colorSource = action;
        if (action == nullptr)
            return false;

        if (action[3].m128_u8[1] != (uint8_t)enabled)
        {
            __m128* state = (__m128*)action[1].m128_u64[0];
            action[3].m128_i8[1] = enabled;
            if (state != nullptr)
            {
                const __m128* scale;
                if (enabled)
                    scale = &DAT_143828460;
                else
                    scale = &DAT_143828480;
                state[3] = _mm_mul_ps(colorSource[2], *scale);
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140057400

// @f4 0x1400574d0
namespace f4m_1400574d0 {
bool FUN_1400574d0(void** a, void* b)
{
    void** vt = *(void***)b;
    ((bool (*)(void*, void*))vt[1])(b, *a);
    return true;
}
}   // namespace f4m_1400574d0

// @f4 0x140057500
namespace f4m_140057500 {
struct Visitor
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Visit(void* object);
};

struct ObjectHolder
{
    void* object;
};

// Hands the held object to the visitor; always reports success.
bool FUN_140057500(ObjectHolder* holder, Visitor* visitor)
{
    visitor->Visit(holder->object);
    return true;
}
}   // namespace f4m_140057500

// @f4 0x140057530
namespace f4m_140057530 {
bool FUN_140057530(void** a, void* b)
{
    void** vt = *(void***)b;
    ((bool (*)(void*, void*))vt[5])(b, *a);
    return true;
}
}   // namespace f4m_140057530

// @f4 0x1400577d0
namespace f4m_1400577d0 {
class Shared_1400577d0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((desired & 0xffff) == 0)
                Destroy();
        }
    }
};

struct Holder_1400577d0
{
    char pad[0x10];
    Shared_1400577d0* ref;
};

struct Ctx_1400577d0
{
    Holder_1400577d0* holder;
    int* status;
};

struct Arg_1400577d0;
void* FUN_141d7f880(Arg_1400577d0* arg);
void FUN_140059620(Holder_1400577d0* holder, void* obj, Arg_1400577d0* arg, int flag);

int FUN_1400577d0(Ctx_1400577d0* ctx, Arg_1400577d0* arg)
{
    void* obj = FUN_141d7f880(arg);
    if (obj)
    {
        FUN_140059620(ctx->holder, obj, arg, 0);
        Holder_1400577d0* h = ctx->holder;
        Shared_1400577d0* r = h->ref;
        if (r)
            r->Release();
        h->ref = 0;
        *ctx->status = 0;
        return 0;
    }
    *ctx->status = 3;
    return 0;
}
}   // namespace f4m_1400577d0

// @f4 0x140057890
namespace f4m_140057890 {
uint64_t FUN_141d7f880(uint64_t);
uint64_t FUN_140059620(uint64_t, uint64_t, uint64_t, uint32_t);

uint32_t FUN_140057890(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_141d7f880(arg2);
    if (callResult1 == 0) {
        return 0;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_140059620(value2, callResult1, arg2, 0);
    return 0;
}
}   // namespace f4m_140057890

// @f4 0x140057a30
namespace f4m_140057a30 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140057a30(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140057a30

// @f4 0x140057ab0
namespace f4m_140057ab0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140057ab0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140057ab0

// @f4 0x140057b40
namespace f4m_140057b40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140057b40(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140057b40

// @f4 0x140057b90
namespace f4m_140057b90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140057b90(ManagedObject* const& object)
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
}   // namespace f4m_140057b90

// @f4 0x140057c10
namespace f4m_140057c10 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140057c10(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140057c10

// @f4 0x140057c30
namespace f4m_140057c30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140057c30(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140057c30

// @f4 0x140057c60
namespace f4m_140057c60 {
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

extern HashEntry* FUN_140058c40(HashTable* table, HashEntry* entries);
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
bool FUN_140057c60(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = FUN_140058c40(table, entries);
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
}   // namespace f4m_140057c60

// @f4 0x140057dd0
namespace f4m_140057dd0 {
extern "C" void FUN_141b107a0(int* out, uint32_t key, int zero);
extern "C" bool FUN_140057c60(void* self, void* array, int value, void* a4, void* a5, void* a6);
extern "C" void FUN_140059030(void* self);

struct Owner {
    char pad00[8];
    uint32_t field08;
    char pad0c[0x18c];
    void* array;
};

bool FUN_140057dd0(Owner* self, uint32_t* name, void* a3, void* a4)
{
    int value;
    FUN_141b107a0(&value, *name, 0);
    int parsed = value;
    bool found = FUN_140057c60(self, self->array, parsed, name, a3, a4);
    while (!found) {
        FUN_140059030(self);
        found = FUN_140057c60(self, self->array, parsed, name, a3, a4);
    }
    return found;
}
}   // namespace f4m_140057dd0

// @f4 0x140057e70
namespace f4m_140057e70 {
class hknpBSWorld;
class hknpSurfaceVelocity;
struct NiAVObject;
struct NiNode;

class bhkNPCollisionObject
{
};

struct NiCollisionObject
{
    virtual void Unknown00() = 0;
    virtual void Unknown01() = 0;
    virtual void Unknown02() = 0;
    virtual void Unknown03() = 0;
    virtual void Unknown04() = 0;
    virtual void Unknown05() = 0;
    virtual void Unknown06() = 0;
    virtual void Unknown07() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown09() = 0;
    virtual void Unknown0A() = 0;
    virtual void Unknown0B() = 0;
    virtual void Unknown0C() = 0;
    virtual void Unknown0D() = 0;
    virtual void Unknown0E() = 0;
    virtual void Unknown0F() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown11() = 0;
    virtual void Unknown12() = 0;
    virtual void Unknown13() = 0;
    virtual void Unknown14() = 0;
    virtual void Unknown15() = 0;
    virtual void Unknown16() = 0;
    virtual void Unknown17() = 0;
    virtual void Unknown18() = 0;
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject() = 0;
};

struct NiAVObject
{
    virtual void Unknown00() = 0;
    virtual void Unknown01() = 0;
    virtual void Unknown02() = 0;
    virtual void Unknown03() = 0;
    virtual NiNode* IsNode_2() = 0;

    char pad08[0xF8];
    NiCollisionObject* m_spCollisionObject; // 0x100
    char pad108[0x18];
};

struct NiNode : NiAVObject
{
    char pad120[8];
    NiAVObject** m_pChildren;       // 0x128
    unsigned short m_usCapacity;    // 0x130
    unsigned short m_usSize;        // 0x132
};

namespace BGSConveyorBelt
{
    class ConveyorBelt
    {
    public:
        void SetSurfaceVelocity(hknpBSWorld& world, const bhkNPCollisionObject& object, hknpSurfaceVelocity* velocity);
    };
}

struct TraverseVisitor
{
    BGSConveyorBelt::ConveyorBelt* m_pBelt;

    void operator()(hknpBSWorld& world, const bhkNPCollisionObject& object, hknpSurfaceVelocity* velocity) const
    {
        m_pBelt->SetSurfaceVelocity(world, object, velocity);
    }
};

extern "C" hknpBSWorld* FUN_141d7f880(bhkNPCollisionObject* object);

enum BSVisitControl
{
    VisitContinue = 0,
    VisitStop = 1
};

BSVisitControl FUN_140057e70(NiAVObject* apAVObject, const TraverseVisitor& visitor)
{
    unsigned int visited = 0;
    BSVisitControl control = VisitContinue;
    if (apAVObject == nullptr)
        goto done;

    NiCollisionObject* collision = apAVObject->m_spCollisionObject;
    if (collision != nullptr && collision->IsbhkNPCollisionObject() != nullptr)
    {
        bhkNPCollisionObject* npObject = reinterpret_cast<bhkNPCollisionObject*>(collision);
        hknpBSWorld* world = FUN_141d7f880(npObject);
        if (world != nullptr)
            visitor(*world, *npObject, nullptr);
    }

    NiNode* node = apAVObject->IsNode_2();
    if (node == nullptr)
        goto done;

    unsigned int childCount = node->m_usSize;
    if (childCount == 0)
        goto done;

    unsigned __int64 childIndex = 0;
loop_top:
    if (control == VisitStop)
        goto done;
    NiAVObject* child = node->m_pChildren[childIndex];
    control = FUN_140057e70(child, visitor);
    ++visited;
    ++childIndex;
    if (visited < childCount)
        goto loop_top;

done:
    return control;
}
}   // namespace f4m_140057e70

// @f4 0x140057f50
namespace f4m_140057f50 {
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

int FUN_1400578f0(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_140057f50(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_1400578f0(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_140057f50(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140057f50
