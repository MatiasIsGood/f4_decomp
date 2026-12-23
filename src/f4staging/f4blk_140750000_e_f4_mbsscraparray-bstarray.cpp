// src/f4staging/f4blk_140750000_e_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <xmmintrin.h>
#include <new>
#include "BSTArray.h"
#include "NiRefObject.h"

// @f4 0x14075e0a0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14075e0a0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (apObject)
            apObject->IncRefCount();
    }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        Assign(other.m_pObject);
    }
    void Assign(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        m_pObject = apObject;
    }
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object)
            object->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& other)
    {
        if (m_pObject != other.m_pObject) {
            T* old = m_pObject;
            T* object = other.m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* old = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    bool operator==(const NiPointer& other) const { return m_pObject == other.m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) : item(apItem) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator& other) const { return item != other.item; }
        iterator& operator++()
        {
            ++item;
            return *this;
        }

        T* item;
    };

    BSTArray() {}
    ~BSTArray()
    {
        if (this->data) {
            DestroyItems(static_cast<T*>(this->data), size);
            this->Deallocate();
            size = 0;
        }
    }
    static void DestroyItems(T* items, uint32_t count)
    {
        for (uint32_t i = 0; i < count; ++i)
            items[i].~T();
    }
    void clear()
    {
        if (this->data) {
            T* items = static_cast<T*>(this->data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
    T* begin() { if (!size) return 0; return static_cast<T*>(this->data); }
    T* end() { if (!size) return 0; return static_cast<T*>(this->data) + size; }
    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - count;
        uint32_t moved = tail < count ? tail : count;
        for (uint32_t i = 0; i < count; ++i)
            static_cast<T*>(this->data)[index + i].~T();
        MoveItems(this->data, index, size - moved, moved, sizeof(T));
        size -= count;
    }
    void Free()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        new (&entry.first) K(key);
        new (&entry.second) V(value);
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    ~BSTScatterTableEntry() { next = 0; }
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<T*> {
    static bool Equal(T* const& left, T* const& right) { return left == right; }
    static unsigned int Hash(T* const& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        return hash;
    }
};


template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    template <class F>
    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor)
{
    bool removed = false;
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (!entry->IsEmpty()) {
            Entry* previous = 0;
            do {
                if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                    if (functor(entry->GetValue())) {
                        Entry* next = entry->GetNext();
                        removed = true;
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            entry->~Entry();
                        } else {
                            entry->~Entry();
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                    }
                    break;
                }
                previous = entry;
                entry = entry->GetNext();
            } while (entry != sentinel);
        }
    }
    return removed;
}

// @f4-second-body 0x140760eb0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    bool RemoveAt(const K& key) { return table.RemoveAt(key); }
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSNavmeshInfo;

class __declspec(align(16)) NiPoint3A {
public:
    NiPoint3A operator-(const NiPoint3A& other) const
    {
        NiPoint3A result;
        result.m128 = _mm_sub_ps(m128, other.m128);
        return result;
    }

    union {
        __m128 m128;
        struct {
            float x;
            float y;
            float z;
            float w;
        };
    };
};

class BSNavmesh : public NiRefObject {
public:
    BSNavmeshInfo* FUN_1424acdf0();
};

class TESChildCell {
public:
    virtual ~TESChildCell();
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if (!_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)))
            delete this;
    }
};

template <class T, class Allocator, class U>
uint32_t Find(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t found = 0xffffffff;
    uint32_t count = array.size;
    for (uint32_t i = 0; i < count && found == 0xffffffff; ++i) {
        if (array[i] == item)
            found = i;
    }
    return found;
}

template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& array, const T& item)
{
    uint32_t index = Find(array, item);
    if (index == 0xffffffff)
        index = array.Add(item);
    return index;
}

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (this->data) {
            this->DestroyItems(static_cast<T*>(this->data), this->size);
            this->size = 0;
        }
    }
};

template <class T, class Allocator, class U>
bool RemoveFirstEqualFast(BSTArray<T, Allocator>& array, const U& item)
{
    uint32_t index = Find(array, item);
    if (index != 0xffffffff)
        array.RemoveFast(index, 1);
    return index != 0xffffffff;
}

class hknpBodyIdBaseDiscriminant;

struct hknpBodyId {
    bool isValid() const { return m_value != 0x7fffffff; }

    unsigned int m_value;
};

class hknpBody {
public:
        bool IsFlag3() const { return bFlag3 != 0; }

    uint64_t unk00[8];
    unsigned int unk40_0 : 3;
    unsigned int bFlag3 : 1;
};

class bhkNPCollisionObject {
public:
    hknpBodyId GetBodyId() const;
    const hknpBody* GetBody() const;
};

class BSNavmeshObstacleData : public NiRefObject {
public:
    const bhkNPCollisionObject* GetCollisionObject() const { return pCollisionObject; }

    const bhkNPCollisionObject* pCollisionObject;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    NiPoint3A kMin;
    NiPoint3A kMax;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    unsigned int uiFormID;
    float fScale;
    bool bLarge;
    uint8_t unk121;
    bool bActive;
    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> NavmeshInfoA;
};

enum OBSTACLE_TASK_TYPE {
};

class ObstacleTaskData {
public:
    bool AddOperation(const NiPointer<BSNavmeshObstacleData>& aspObstacle, OBSTACLE_TASK_TYPE aeType);
};

void* AllocateDefaultAlignedBytes(size_t size);

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    BSNavmeshReferenceObstacleArray();
    static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    unsigned int uiFormID;
    float fScale;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstacleA;
};

class NiAVObject;

class TESObjectCELL {
public:
    uint8_t GetCellState() const { return cCellState; }

    uint8_t unk00[0x44];
    uint8_t cCellState;
};

class TESObjectREFR : public TESForm {
public:
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08A();
    virtual void Unk08B();
    virtual NiAVObject* Get3D() const;
    virtual void Unk08D();
    virtual void Unk08E();
    virtual void Unk08F();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09A();
    virtual void Unk09B();
    virtual void Unk09C();
    virtual void Unk09D();
    virtual void Unk09E();
    virtual void Unk09F();
    virtual void Unk0A0();
    virtual void Unk0A1();
    virtual void Unk0A2();
    virtual void Unk0A3();
    virtual void Unk0A4();
    virtual void Unk0A5();
    virtual void Unk0A6();
    virtual void Unk0A7();
    virtual void Unk0A8();
    virtual void Unk0A9();
    virtual void Unk0AA();
    virtual void Unk0AB();
    virtual void Unk0AC();
    virtual void Unk0AD();
    virtual void Unk0AE();
    virtual void Unk0AF();
    virtual void Unk0B0();
    virtual void Unk0B1();
    virtual void Unk0B2();
    virtual void Unk0B3();
    virtual void Unk0B4();
    virtual void Unk0B5();
    virtual void Unk0B6();
    virtual void Unk0B7();
    virtual void Unk0B8();
    virtual void Unk0B9();
    virtual void Unk0BA();
    virtual void Unk0BB();
    virtual void Unk0BC();
    virtual void Unk0BD();
    virtual void Unk0BE();
    virtual void Unk0BF();
    virtual bool IsDynamic(bool abCheck);

    float GetScale() const;
    unsigned int GetFormID() const { return iFormID; }
    TESObjectCELL* GetParentCell() const { return pParentCell; }

    uint64_t unk020[0x13];
    TESObjectCELL* pParentCell;
};

extern float DAT_1437442f8;
extern float DAT_143744310;

bool FUN_14075d6b0(const NiPointer<BSNavmeshObstacleData>& aspObstacle, BSScrapArray<NiPointer<NavMesh> >& arNavmeshes);

class NavMeshObstacleManager {
public:
    static bool AddObstaclesForReference(TESObjectREFR* apRef, NiPointer<BSNavmeshReferenceObstacleArray>& arspOUTObstacleArray);
    template <class Allocator>
    static void GatherObstaclesForReference(const TESObjectREFR* const apRef, bool abFlag, BSTArray<NiPointer<BSNavmeshObstacleData>, Allocator>& arObstacleA);

private:
    void UpdateObstaclesForReference(unsigned int aiRefID, TESObjectREFR* apRef);
    void RemoveActivationListener(const bhkNPCollisionObject* apColObj);
    void AddObstacleToUpdateList(const bhkNPCollisionObject* apColObj);
    void AddActivationListener(const bhkNPCollisionObject* apColObj);
    ObstacleTaskData* GetTaskForNavMesh(BSNavmeshInfo* apNavmeshInfo);
    friend struct ClosedDoorFunctor;

public:

    bool unk00;
    bool bUpdateAllObstacles;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> FormIDMap;
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> QueuedRefsToAddA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedRefsToRemoveA;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstaclesUpdateA;
    BSTArray<const bhkNPCollisionObject*, BSTArrayHeapAllocator> ObstaclesToAddToUpdateA;
    BSTArray<const bhkNPCollisionObject*, BSTArrayHeapAllocator> ObstaclesToRemoveFromUpdateA;
    BSTHashMap<const bhkNPCollisionObject*, NiPointer<BSNavmeshObstacleData>, BSTDefaultScatterTable> ColObjToObstacleMap;
    uint64_t RemoveSignalSet[6];
    uint64_t LostCollisionObjectSet[6];
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> QueuedClosedDoorA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedOpenDoorA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedRemovedDoorA;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> OpenDoorMap;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> ClosedDoorMap;
};

extern NavMeshObstacleManager* DAT_1458d0af8;

// @f4-second-body 0x140758910
inline bool NavMeshObstacleManager::AddObstaclesForReference(TESObjectREFR* apRef, NiPointer<BSNavmeshReferenceObstacleArray>& arspOUTObstacleArray)
{
    arspOUTObstacleArray->ObstacleA.clear();
    if (!apRef || !apRef->Get3D())
        return false;
    unsigned int uiFormID = apRef->iFormID;
    float fScale = apRef->GetScale();
    arspOUTObstacleArray->uiFormID = uiFormID;
    arspOUTObstacleArray->fScale = fScale;
    GatherObstaclesForReference<BSTArrayHeapAllocator>(apRef, false, arspOUTObstacleArray->ObstacleA);
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>& obstacles = arspOUTObstacleArray->ObstacleA;
    for (NiPointer<BSNavmeshObstacleData>* it = obstacles.begin(), *itEnd = obstacles.end(); it != itEnd; ++it) {
        (*it)->uiFormID = uiFormID;
        (*it)->fScale = fScale;
        if ((*it)->bActive)
            DAT_1458d0af8->AddObstacleToUpdateList((*it)->pCollisionObject);
    }
    return true;
}

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

struct ClosedDoorFunctor {
    BSContainer::ForEachResult FUN_14075e0a0(TESObjectREFR* const& pdoor, bool& abRemove);

    NavMeshObstacleManager* pManager;
};

// src: PC_PDB_2019 0x14075e0a0
BSContainer::ForEachResult ClosedDoorFunctor::FUN_14075e0a0(TESObjectREFR* const& pdoor, bool& abRemove)
{
    if (pdoor && pdoor->Get3D() && pdoor->GetParentCell() && pdoor->GetParentCell()->GetCellState() == 8) {
        NiPointer<BSNavmeshReferenceObstacleArray> spArray(new BSNavmeshReferenceObstacleArray);
        if (NavMeshObstacleManager::AddObstaclesForReference(pdoor, spArray)) {
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator obstIt = spArray->ObstacleA.ibegin();
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator obstEnd = spArray->ObstacleA.iend();
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator& obstIter = obstIt;   // Q14: the walk goes through a reference
            for (; obstIter != obstEnd; ++obstIter) {
                NiPointer<BSNavmeshObstacleData> obst = *obstIter;
                BSScrapArray<NiPointer<NavMesh> > navmeshes;
                FUN_14075d6b0(obst, navmeshes);
                BSTArray<NiPointer<NavMesh>, BSScrapArrayAllocator>::iterator it = navmeshes.ibegin();
                BSTArray<NiPointer<NavMesh>, BSScrapArrayAllocator>::iterator itEnd = navmeshes.iend();
                BSTArray<NiPointer<NavMesh>, BSScrapArrayAllocator>::iterator& iter = it;   // Q14: the walk goes through a reference
                for (; iter != itEnd; ++iter) {
                    pManager->GetTaskForNavMesh((*iter)->FUN_1424acdf0())->AddOperation(obst, static_cast<OBSTACLE_TASK_TYPE>(0x30));
                    AddUnique(obst->NavmeshInfoA, (*iter)->FUN_1424acdf0());
                }
            }
            pManager->OpenDoorMap.RemoveAt(pdoor->GetFormID());
            pManager->ClosedDoorMap.SetAt(pdoor->GetFormID(), spArray);
        }
        abRemove = true;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_14075e0a0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
