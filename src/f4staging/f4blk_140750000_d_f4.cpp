// src/f4staging/f4blk_140750000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x14075de00
namespace f4m_14075de00 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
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
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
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

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue,
};
}

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRef();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                object->IncRef();
            pPtr = object;
            if (previous)
                previous->DecRef();
        }
        return *this;
    }

    T* pPtr;
};

class NiAVObject;
class BGSKeyword;
class TBO_InstanceData;

struct hknpBodyId {
    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }

    unsigned int m_serialAndIndex;
};

class hknpBody {
public:
    bool IsAddedToWorld() const { return unk6C + 1 != 0; }

    uint64_t unk00[13];
    unsigned int unk68;
    unsigned int unk6C;
};

class bhkNPCollisionObject {
public:
    hknpBodyId GetBodyId() const;
    const hknpBody* GetBody() const;
};

class BSNavmeshObstacleData {
public:
    BSNavmeshObstacleData();
    virtual ~BSNavmeshObstacleData();

    uint64_t unk08;
    bhkNPCollisionObject* pCollisionObject;
    uint64_t unk18[33];
    uint16_t unk120;
    bool bAlwaysCut;
    uint8_t unk123;
    uint32_t unk124;
    uint64_t unk128[4];
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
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

    uint64_t unk20[6];
    IKeywordFormBase keywords;
};

extern "C" bool FUN_140153cc0(const TESForm* apForm);
struct CollisionVisitor;
extern "C" void FUN_1407615c0(NiAVObject* apRoot, const CollisionVisitor& arFunctor);

extern "C" BGSKeyword* FUN_1401e29d0();
extern "C" BGSKeyword* FUN_14019bf50();

class ObstacleRefData {
public:
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    virtual ~ObstacleRefData();
    virtual void DeleteThis();

    volatile long refCount;
};

struct AddObstaclesFunctor;

class NavMeshObstacleManager {
    friend struct AddObstaclesFunctor;

public:
    virtual ~NavMeshObstacleManager();

private:
    void UpdateObstaclesForReference(unsigned int auiFormID, TESObjectREFR* apRef);
    void ReallyAddObstaclesForReference(TESObjectREFR* apRef);

    BSTHashMap<unsigned int, BSTSmartPointer<ObstacleRefData>, BSTDefaultScatterTable> RefMap;
};

struct CollisionVisitor {
    CollisionVisitor(BSNavmeshObstacleData& arData) : tempData(arData) {}

    BSNavmeshObstacleData& tempData;
};

struct AddObstaclesFunctor {
    BSContainer::ForEachResult FUN_14075de00(TESObjectREFR* const& pref, bool& abRemove) const;

    NavMeshObstacleManager* pManager;
};

// src: PC_PDB_2019 0x14075de00
BSContainer::ForEachResult AddObstaclesFunctor::FUN_14075de00(TESObjectREFR* const& pref, bool& abRemove) const
{
    BSTSmartPointer<ObstacleRefData> spData;
    unsigned int uiformID = pref->iFormID;
    if (pManager->RefMap.GetAt(uiformID, spData)) {
        pManager->UpdateObstaclesForReference(pref->iFormID, pref);
        abRemove = true;
    } else if (pref->Get3D()) {
        BSNavmeshObstacleData tempData;
        if (pref->keywords.HasKeyword(FUN_1401e29d0(), 0)
            || (!pref->IsDynamic(false) && pref->keywords.HasKeyword(FUN_14019bf50(), 0)))
            tempData.bAlwaysCut = true;
        else {
            tempData.bAlwaysCut = false;
            tempData.bAlwaysCut = FUN_140153cc0(pref) && !pref->IsDynamic(false);
        }
        NiAVObject* p3D = pref->Get3D();
        FUN_1407615c0(p3D, CollisionVisitor(tempData));
        bool bAdd = false;
        if (!tempData.pCollisionObject) {
            if (tempData.bAlwaysCut)
                goto add;
        } else {
            if (tempData.pCollisionObject->GetBodyId().isValid())
                bAdd = tempData.pCollisionObject->GetBody()->IsAddedToWorld();
            if (bAdd || tempData.bAlwaysCut) {
add:
                pManager->ReallyAddObstaclesForReference(pref);
                abRemove = true;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_14075de00
