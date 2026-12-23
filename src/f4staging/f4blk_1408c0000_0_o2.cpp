// src/f4staging/f4blk_1408c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x1408c0760
namespace f4m_1408c0760 {
// src: PC_PDB_2019 0x1408c0760

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSize) throw();
}

extern SettingT<GameSettingCollection> fCombatPositionRadiusBuffer;

template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->m_handle = other.m_handle; }
};

class Actor {
public:
    BSPointerHandle<Actor> GetActorHandle() throw();
    float GetRadius() const throw();
};

class BSReadWriteLock {
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    uint32_t uiThreadID;
    uint32_t uiLockCount;
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class CombatPosition {
public:
    NiPoint3 Location;
    float fRadius;
};

struct BSTScatterTableDefaultKVStorage {
    template <class K, class V>
    struct Storage {
        K key;
        V value;
    };
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const K& arKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class K, class V, class StoragePolicy>
struct BSTScatterTableEntry : public StoragePolicy::template Storage<K, V> {
    BSTScatterTableEntry* pNext;
};

template <class K, class V, class StoragePolicy, class HashPolicy, class Allocator, unsigned int T_SIZE>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, StoragePolicy> entry_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {
        void operator()(const mapped_type&) {}
    };

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;

    template <class Functor>
    bool SetAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor) throw();
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    uint64_t padAlloc;
    entry_type* pTable;

    template <class Functor>
    bool SetAtImpl(const key_type& arKey, const mapped_type& arValue, Functor& arFunctor) {
        unsigned int uiHash = hash_policy::Hash(arKey);
        while (!this->SetAt(pTable, uiHash, arKey, arValue, arFunctor)) {
            Rehash();
        }
        return true;
    }

    bool SetAtImpl(const key_type& arKey, const mapped_type& arValue) {
        NoOpPreviousValueFunctor functor;
        return SetAtImpl(arKey, arValue, functor);
    }

private:
    void Rehash() throw();
};

template <class K, class V>
struct BSTDefaultScatterTable {
    typedef BSTScatterTableBase<
        BSTScatterTableTraits<
            K,
            V,
            BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<K>,
            BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >,
            8> >
        TableType;
};

template <class K, class V, template <class, class> class TablePolicy>
struct BSTHashMapTraits {
    typedef typename TablePolicy<K, V>::TableType table_type;
};

template <class Traits>
class BSTHashMapBase {
public:
    uint64_t pad00;
    typename Traits::table_type Table;
};

template <class K, class V, template <class, class> class TablePolicy = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, TablePolicy> > {
public:
    bool SetAt(const K& arKey, const V& arValue) {
        return this->Table.SetAtImpl(arKey, arValue);
    }
};

template <class T, class Op>
class BSTSingletonSDM {
    uint8_t pad00;
};

class BSTSingletonSDMOpStaticBuffer {};

class CombatPositionMap : public BSTSingletonSDM<CombatPositionMap, BSTSingletonSDMOpStaticBuffer> {
public:
    enum POSITION {
        POS_0 = 0,
        POS_1 = 1,
        POS_COUNT = 2
    };

    class Key {
    public:
        BSPointerHandle<Actor> hActor;
        POSITION ePosition;
    };

    void ReservePosition(Actor* apActor, NiPoint3 const& arLocation, CombatPositionMap::POSITION aePosition);

    BSTHashMap<CombatPositionMap::Key, CombatPosition, BSTDefaultScatterTable> Map;
    BSReadWriteLock Lock;
};

void CombatPositionMap::ReservePosition(Actor* apActor, NiPoint3 const& arLocation, CombatPositionMap::POSITION aePosition)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(Lock);
    BSPointerHandle<Actor> hactor = apActor->GetActorHandle();
    float radius = apActor->GetRadius();

    CombatPosition pos;
    pos.Location = arLocation;
    pos.fRadius = fCombatPositionRadiusBuffer.uValue.f + radius;

    Key key;
    key.hActor = hactor;
    key.ePosition = aePosition;

    Map.SetAt(key, pos);
}
}   // namespace f4m_1408c0760

// @f4 0x1408c0890
namespace f4m_1408c0890 {
// src: reasoned name. What the lookup fills in.
struct LookupScratch {
    void* value;  // 00
};

void* FUN_140d89690(void* key, LookupScratch* scratch);           // looks the key up
void* FUN_1408c08d0(void* owner, void* found, uint32_t flags);    // handles what was found

// src: reasoned name. Looks the key up and hands the result to the owner with the flags.
void* FUN_1408c0890(void* owner, void* key, uint32_t flags)
{
    LookupScratch scratch;
    return FUN_1408c08d0(owner, FUN_140d89690(key, &scratch), flags);
}
}   // namespace f4m_1408c0890
