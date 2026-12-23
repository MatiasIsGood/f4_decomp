// src/f4staging/f4blk_141d80000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <atomic>
#include <xmmintrin.h>

// @f4 0x141d810a0
namespace f4m_141d810a0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalQwordAt20Offset18(const uint64_t* const* fields) {
    const uint64_t* values = fields[4];
    if (values && values[3]) {
        return true;
    }
    return false;
}
}   // namespace f4m_141d810a0

// @f4 0x141d810c0
namespace f4m_141d810c0 {
extern "C" void* FUN_141d83de0(void* object);
extern "C" int32_t* FUN_141d83d10(void* object, int32_t* value, uint32_t index);
extern "C" void FUN_1414b2d30(void* object, int32_t value, void* argument);

// The object holding the lookup table.  src: reasoned name
struct LookupHolder
{
    uint8_t m_auGap00[0x20];
    void* m_pField20;    // 0x20
    uint32_t m_uField28; // 0x28
};

// src: reasoned name — looks the value up and applies it.
bool FUN_141d810c0(LookupHolder* self, void* argument)
{
    if (FUN_141d83de0(self->m_pField20))
    {
        int32_t value;
        int32_t* result;
        if (self->m_pField20)
        {
            result = FUN_141d83d10(self->m_pField20, &value, self->m_uField28);
        }
        else
        {
            value = 0x7fffffff;
            result = &value;
        }

        int32_t applied = *result;
        FUN_1414b2d30(FUN_141d83de0(self->m_pField20), applied, argument);
        return true;
    }

    return false;
}
}   // namespace f4m_141d810c0

// @f4 0x141d81150
namespace f4m_141d81150 {
struct Empty
{
};

struct Object
{
    void FUN_141d81150(void* unused);
    void FUN_141d82750(const Empty& val);
};

void Object::FUN_141d81150(void* unused)
{
    FUN_141d82750(Empty());
}
}   // namespace f4m_141d81150

// @f4 0x141d817b0
namespace f4m_141d817b0 {
struct Owner {
    uint8_t pad[1];
};

struct Object {
    void* unused0;
    void* unused1;
    void* unused2;
    void* unused3;
    void* table;
    uint32_t key;
};

uint32_t* FUN_141d83d10(void* table, uint32_t* out, uint32_t key);
void* FUN_141d83d90(void* table);
void FUN_141d6d400(void* target, uint32_t value, uint32_t flags);

bool FUN_141d817b0(Object* self, uint16_t flags)
{
    uint32_t tmp;
    uint32_t* result;
    if (self->table) {
        result = FUN_141d83d10(self->table, &tmp, self->key);
    } else {
        tmp = 0x7fffffff;
        result = &tmp;
    }
    uint32_t value = *result;
    if (value != 0x7fffffff) {
        void* target = FUN_141d83d90(self->table);
        FUN_141d6d400(target, value, flags);
        return true;
    }
    return false;
}
}   // namespace f4m_141d817b0

// @f4 0x141d81840
namespace f4m_141d81840 {
class NiAVObject;
class NiObject : public NiRefObject {};
class NiCollisionObject : public NiObject {
    NiAVObject* m_pkSceneObject;
};
template <class T, class Owner>
class NiTFlags {
    T m_value;
};
class bhkNPCollisionObjectBase : public NiCollisionObject {
    NiTFlags<uint16_t, bhkNPCollisionObjectBase> flags;
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

class hknpPhysicsSystemData;
class hknpPhysicsSystem;
class bhkPhysicsSystem : public NiObject {
public:
    bool HasInstance() const { return instance != 0; }
    bool ReleaseInstance();

private:
    hknpPhysicsSystemData* systemData;
    hknpPhysicsSystem* instance;
};

struct ClearBodyCollisionObject {};
extern "C" void FUN_141d82270(bhkPhysicsSystem& system, const ClearBodyCollisionObject& clear);

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
    void ReleaseSystemInstance();

private:
    NiPointer<bhkPhysicsSystem> system;
};

// src: local symbol registry
void bhkNPCollisionObject::ReleaseSystemInstance()
{
    if (system && system->HasInstance()) {
        {
            const ClearBodyCollisionObject clear;
            FUN_141d82270(*system, clear);
        }
        system->ReleaseInstance();
    }
}
}   // namespace f4m_141d81840

// @f4 0x141d81880
namespace f4m_141d81880 {
// src: RTTI - bhkNPCollisionObject vtable slot 44 (LockMotionImpl)
// Tail-call the base implementation with motion type 2.
struct BhkNpcSelf {
    void FUN_141d7ebe0(int motionType);
};

void FUN_141d81880(BhkNpcSelf* self)
{
    self->FUN_141d7ebe0(2);
}
}   // namespace f4m_141d81880

// @f4 0x141d81890
namespace f4m_141d81890 {
// src: Gamebryo object hierarchy and scene object accessors.
class NiObject : public NiRefObject
{
};

class NiExtraData : public NiObject
{
public:
    virtual ~NiExtraData() throw(); // Q14: This cleanup does not propagate exceptions.

private:
    BSFixedString m_kName;
};

class NiAVObject;

class NiCollisionObject : public NiObject
{
public:
    void SetSceneObject(NiAVObject* object) { m_pkSceneObject = object; }

private:
    NiAVObject* m_pkSceneObject;
};

// src: PC_PDB_2019 scatter table specialization; field names follow their roles.
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

struct BSTSetKeyValuePolicy
{
    template <class Key, class Value>
    struct Storage
    {
        Key key;
    };
};

template <class Key, class Value, class KeyValuePolicy>
struct BSTScatterTableEntry : KeyValuePolicy::template Storage<Key, Value>
{
    BSTScatterTableEntry* next;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class KeyValuePolicy, class HashPolicy, class Allocator, unsigned Alignment>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef BSTScatterTableEntry<Key, Value, KeyValuePolicy> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : private Traits, private Traits::HashPolicyType
{
protected:
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    typename Traits::EntryType* chainEnd;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, private Traits::AllocatorType
{
    typedef typename Traits::EntryType Entry;
    Entry* entries;

public:
    class iterator
    {
        Entry* current;
        Entry* limit;

        friend class BSTScatterTableBase<Traits>;

        explicit iterator(Entry* end) : current(end), limit(end) {}

    public:
        iterator() : current(0), limit(0) {}

        iterator& operator++()
        {
            do
            {
                ++current;
            } while (current < limit && !current->next);
            return *this;
        }

        bool operator!=(const iterator& other) const { return current != other.current; }
        const typename Traits::KeyType& operator*() const { return current->key; }
    };

private:
    static bool IsEmptySlot(const Entry* entry, const Entry* limit)
    {
        return entry < limit ? entry->next == 0 : false;
    }

    static Entry* FindOccupied(Entry* entry, const Entry* limit)
    {
        while (IsEmptySlot(entry, limit))
            ++entry;
        return entry;
    }

public:
    iterator begin() const
    {
        iterator first;
        if (entries)
        {
            first.limit = entries + this->capacity;
            first.current = FindOccupied(entries, first.limit);
        }
        return first;
    }

    iterator end() const
    {
        Entry* last = entries ? entries + this->capacity : 0;
        return iterator(last);
    }

protected:
    ~BSTScatterTableBase() throw(); // Q14: This cleanup does not propagate exceptions.
};

template <class Key, template <class> class HashPolicy>
struct BSTSetTraits
{
    typedef BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> Entry;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>,
                                  BSTScatterTableHeapAllocator<Entry>, 8> TableTraits;
};

template <class Traits>
class BSTSetBase : private Traits, public BSTScatterTableBase<typename Traits::TableTraits>
{
};

template <class Key, template <class> class HashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<Key, HashPolicy> >
{
};

// src: PC_PDB_2019 0x141d81890
class bhkNPCollisionObjectUnlinked : public NiCollisionObject
{
public:
    class LinkExtraData : public NiExtraData
    {
        BSTSet<NiPointer<bhkNPCollisionObjectUnlinked>, BSTScatterTableDefaultHashPolicy> LinkedCollisionObjSet;

    public:
        virtual ~LinkExtraData();
    };
};

static_assert(sizeof(bhkNPCollisionObjectUnlinked::LinkExtraData) == 72, "LinkExtraData layout");

// src: PC_PDB_2019 0x141d81890
bhkNPCollisionObjectUnlinked::LinkExtraData::~LinkExtraData()
{
    auto linkedObject = LinkedCollisionObjSet.begin();
    const auto end = LinkedCollisionObjSet.end();
    for (; linkedObject != end; ++linkedObject)
        (*linkedObject)->SetSceneObject(0);
}
}   // namespace f4m_141d81890

// @f4 0x141d81930
namespace f4m_141d81930 {
// src: RTTI (NiRefObject: intrusively reference-counted Gamebryo base)
class NiRefObject
{
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    volatile long m_uiRefCount;  // 08
};

// src: RTTI (NiObject)
class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
};

// Gamebryo smart pointer: holds a reference on the object.  src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* m_pObject;
};

class NiAVObject;

// src: PC_PDB_2019 (NiCollisionObject::NiCollisionObject is protected)
class NiCollisionObject : public NiObject
{
protected:
    NiCollisionObject();

public:
    virtual ~NiCollisionObject();

    NiAVObject* m_pkSceneObject;  // 10
};

// src: PC_PDB_2019 (bhkPhysicsSystem layout)
class bhkPhysicsSystem : public NiObject
{
public:
    void* spSystemData;      // 10 hkRefPtr<hknpPhysicsSystemData>
    void* spSystemInstance;  // 18 hkRefPtr<hknpPhysicsSystem>
    bool ActivateOnAdd;      // 20
};

// A 16-bit flag set.
struct Flags16
{
    Flags16() : value(0) {}

    void Set(uint16_t flag) { value |= flag; }
    void Clear(uint16_t flag) { value &= ~flag; }

    uint16_t value;
};

// src: RTTI (bhkNPCollisionObjectBase)
class bhkNPCollisionObjectBase : public NiCollisionObject
{
public:
    enum
    {
        kFlag_Linked = 0x40,
        kFlag_Unlinked = 0x80
    };

    bhkNPCollisionObjectBase() {}
    virtual ~bhkNPCollisionObjectBase();

    Flags16 usFlags;  // 18
};

// src: RTTI (bhkNPCollisionObject vtable)
class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    bhkNPCollisionObject(bhkPhysicsSystem* apSystem, uint32_t auiSystemBodyIdx, bool abLinked) :
        spSystem(apSystem),
        uiSystemBodyIdx(auiSystemBodyIdx)
    {
        if (abLinked)
        {
            usFlags.Set(kFlag_Linked);
            usFlags.Clear(kFlag_Unlinked);
        }
        else
        {
            usFlags.Clear(kFlag_Linked);
            usFlags.Set(kFlag_Unlinked);
        }
    }
    virtual ~bhkNPCollisionObject();

    NiPointer<bhkPhysicsSystem> spSystem;  // 20
    uint32_t uiSystemBodyIdx;             // 28
};

// src: PC_PDB_2019 0x141d81930
class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject
{
public:
    bhkNPCollisionObjectUnlinked(unsigned int auiSystemBodyIdx, bhkPhysicsSystem& arSystem);
    virtual ~bhkNPCollisionObjectUnlinked();
};

bhkNPCollisionObjectUnlinked::bhkNPCollisionObjectUnlinked(unsigned int auiSystemBodyIdx, bhkPhysicsSystem& arSystem) :
    bhkNPCollisionObject(&arSystem, auiSystemBodyIdx, false)
{
}
}   // namespace f4m_141d81930

// @f4 0x141d819b0
namespace f4m_141d819b0 {
extern void FUN_141b41d40(BSFixedString*, const char*);
extern void FUN_141b41e60(BSFixedString*);
extern const char DAT_142e3e630[];
class NiExtraData : public NiRefObject {
public:
    BSFixedString name;
    unsigned char extraState[8];
};
class NiObjectNET {
public:
    NiExtraData* GetExtraData(const BSFixedString& key) const;
    bool AddExtraData(const BSFixedString& key, NiExtraData* extra);
    bool RemoveExtraData(const BSFixedString& key);
};
class NiAVObject : public NiObjectNET {};
class bhkNPCollisionObject : public NiRefObject {
protected:
    NiAVObject* m_pkSceneObject;
};
class bhkNPCollisionObjectUnlinked;
struct Entry {
    bhkNPCollisionObjectUnlinked* object;
    Entry* next;
    Entry(bhkNPCollisionObjectUnlinked* value, Entry* successor);
};
struct CollisionSet {
    unsigned flags, capacity, freeCount, freeOffset;
    Entry* sentinel;
    unsigned long long allocatorState;
    Entry* entries;
    Entry* GetNewEntry(Entry* table, unsigned mask) {
        unsigned count = freeCount;
        if (!count) return 0;
        Entry* entry = 0;
        do {
            freeOffset = (freeOffset - 1) & mask;
            Entry* probe = &table[freeOffset];
            if (!probe->next) entry = probe;
        } while (!entry);
        freeCount = count - 1;
        return entry;
    }
};
class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject {
public:
    class LinkExtraData : public NiExtraData {
    public:
        LinkExtraData() throw(); // Q14: construction has no exception cleanup here.
        CollisionSet links;
    };
    virtual void SetSceneGraphObject(NiAVObject* pkSceneObject);
};
inline Entry::Entry(bhkNPCollisionObjectUnlinked* value, Entry* successor) : object(value) {
    if (object)
        object->IncRefCount();
    object = value;
    next = successor;
}
extern bool FUN_141d820e0(CollisionSet*, Entry*, unsigned, bhkNPCollisionObjectUnlinked* const&, void*);
extern void FUN_141d832c0(CollisionSet*);
namespace BSCRC32 { void GenerateCRC(unsigned&, unsigned __int64, unsigned); }

// src: PC_PDB_2019 0x141d819b0
void bhkNPCollisionObjectUnlinked::SetSceneGraphObject(NiAVObject* pkSceneObject) {
    if (m_pkSceneObject == pkSceneObject)
        return;
    BSFixedString key;
    FUN_141b41d40(&key, DAT_142e3e630);
    if (m_pkSceneObject) {
        LinkExtraData* old = static_cast<LinkExtraData*>(m_pkSceneObject->GetExtraData(key));
        if (old) {
            bhkNPCollisionObjectUnlinked* object = this;
            IncRefCount();
            CollisionSet& previous = old->links;
            unsigned hash;
            BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(this), 0);
            struct AlwaysMatchFunctor {} match;
            FUN_141d820e0(&previous, previous.entries, hash, object, &match);
            DecRefCount();
            if (previous.capacity - previous.freeCount == 0)
                m_pkSceneObject->RemoveExtraData(key);
        }
    }
    m_pkSceneObject = pkSceneObject;
    if (pkSceneObject) {
        LinkExtraData* extra = static_cast<LinkExtraData*>(pkSceneObject->GetExtraData(key));
        if (!extra) {
            extra = new (MemoryManager::Instance().Allocate(sizeof(LinkExtraData), 0, false)) LinkExtraData;
            m_pkSceneObject->AddExtraData(key, extra);
        }
        IncRefCount();
        unsigned crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(this), 0);
        const unsigned hash = crc;
        CollisionSet& set = extra->links;
        for (;;) {
            Entry* table = set.entries;
            if (table) {
                const unsigned mask = set.capacity - 1;
                Entry* slot = table + (hash & mask);
                if (!slot->next) {
                    Entry* next = set.sentinel;
                    new (slot) Entry(this, next);
                    --set.freeCount;
                    break;
                }
                Entry* current = slot;
                do {
                    if (current->object == this)
                        goto inserted;
                    current = current->next;
                } while (current != set.sentinel);
                Entry* freeEntry = set.GetNewEntry(table, set.capacity - 1);
                if (freeEntry) {
                    unsigned occupiedHash;
                    BSCRC32::GenerateCRC(occupiedHash, reinterpret_cast<unsigned __int64>(slot->object), 0);
                    Entry* parent = table + (occupiedHash & (set.capacity - 1));
                    if (slot == parent) {
                        Entry* next = slot->next;
                        new (freeEntry) Entry(this, next);
                        slot->next = freeEntry;
                    } else {
                        while (parent->next != slot)
                            parent = parent->next;
                        memcpy_s(freeEntry, sizeof(Entry), slot, sizeof(Entry));
                        parent->next = freeEntry;
                        Entry* next = set.sentinel;
                        new (slot) Entry(this, next);
                    }
                    break;
                }
            }
            FUN_141d832c0(&set);
        }
inserted:
        DecRefCount();
    }
    FUN_141b41e60(&key);
}
}   // namespace f4m_141d819b0

// @f4 0x141d81c90
namespace f4m_141d81c90 {
extern "C" void FUN_142971eb0(void* object);  // NiCollisionObject::NiCollisionObject
extern "C" {
extern const unsigned char DAT_142e3e468[];   // bhkNPCollisionProxyObject vftable
}

struct hkVector4 {
    __m128 quad;
};

struct NiTransform {
    hkVector4 rotate[3];
    hkVector4 translate;
};

struct RefTarget {
    const void* vftable;
    volatile long refCount;
};

struct ProxyObject {
    const void* vftable;
    char pad08[0x10];
    unsigned short flags;
    char pad1A[6];
    RefTarget* collision;
    NiTransform transform;
};

// bhkNPCollisionProxyObject::bhkNPCollisionProxyObject  // src: PC_PDB_2019 0x141d81c90
ProxyObject* FUN_141d81c90(ProxyObject* self, RefTarget* colObject, NiTransform* offset)
{
    FUN_142971eb0(self);
    self->flags = 0;
    self->vftable = DAT_142e3e468;
    // Keep the reference assignment after the vftable store.
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->collision = colObject;
    if (colObject != nullptr)
        _InterlockedIncrement(&colObject->refCount);

    // Three rotation rows, the unit scale, then the translation (including its
    // trailing scale word, which the source copies from the offset transform).
    const float* src = (const float*)offset;
    float* dst = (float*)&self->transform;
    _mm_store_ps(dst + 0, _mm_load_ps(src + 0));
    _mm_store_ps(dst + 4, _mm_load_ps(src + 4));
    _mm_store_ps(dst + 8, _mm_load_ps(src + 8));
    ((float*)&self->transform.translate)[3] = 1.0f;
    _mm_store_ps(dst + 12, _mm_load_ps(src + 12));
    return self;
}
}   // namespace f4m_141d81c90

// @f4 0x141d81eb0
namespace f4m_141d81eb0 {
class hknpBSWorld;
struct PhysicsEntity;
struct CollisionFilter;

extern __declspec(thread) bool DAT_146a8d539; // set while this thread may skip world locking

void FUN_141d6d890(const hknpBSWorld* world);
void FUN_141d6d8b0(const hknpBSWorld* world);
void FUN_141d6d8f0(const hknpBSWorld* world);

// Holds the entity's world locked for writing while it is in use.
struct WorldLock
{
    const hknpBSWorld* world;
    int32_t mode;

    void Enter(const hknpBSWorld* entityWorld)
    {
        world = entityWorld;
        mode = 1;
        if (!DAT_146a8d539) {
            if (world) FUN_141d6d890(world);
        } else { world = 0; mode = 2; }
    }

    void Leave()
    {
        if (world)
        {
            if (mode == 0)
            {
                FUN_141d6d8f0(world);
            }
            else
            {
                FUN_141d6d8b0(world);
            }
        }
    }
};

class bhkPhysicsSystem { public: const hknpBSWorld* getWorld() const; };
class bhkNPCollisionObject {
public:
    struct Methods { void* baseMethods[44]; void (*lockMotion)(bhkNPCollisionObject*); };
    Methods* methods;
    char objectState[0x18];
    bhkPhysicsSystem* system;
    const hknpBSWorld* world() const { return system ? system->getWorld() : 0; }
};
class bhkNPCollisionProxyObject {
    char proxyState[0x20-sizeof(void*)];
    bhkNPCollisionObject* spCollisionObject;
public:
    virtual void LockMotionImpl();
};
// src: PC_PDB_2019 0x141d81eb0
void bhkNPCollisionProxyObject::LockMotionImpl() {
    WorldLock lock;
    lock.Enter(spCollisionObject->world());
    spCollisionObject->methods->lockMotion(spCollisionObject);
    lock.Leave();
}
}   // namespace f4m_141d81eb0

// @f4 0x141d81f90
namespace f4m_141d81f90 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141d7eb20();

void FUN_141d81f90(void)
{
    FUN_141d7eb20();
    return;
}
}   // namespace f4m_141d81f90

// @f4 0x141d81ff0
namespace f4m_141d81ff0 {
struct PhysicsWorld;
struct WorldLink
{
    uint8_t referenceState[0x18];
    PhysicsWorld* world;
};

struct BodyHandle
{
    uint8_t handleState[0x20];
    WorldLink* worldLink;
    uint32_t bodyId;
};

struct PhysicsBody
{
    uint8_t simulationState[0x88];
    uint64_t userData;
};

struct BodyVisitor;
const PhysicsBody* FUN_141d7f660(const BodyHandle* handle);
PhysicsBody* FUN_141d7f710(BodyHandle* handle);

uint32_t FUN_141d81ff0(BodyVisitor* visitor, BodyHandle* handle)
{
    if (handle->worldLink && handle->worldLink->world && FUN_141d7f660(handle))
        FUN_141d7f710(handle)->userData = 0;
    return 1;
}
}   // namespace f4m_141d81ff0
