// src/f4staging/f4blk_1416a0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x1416aca50
namespace f4m_1416aca50 {
// src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 0x141b10930
    void LockForRead();
    void UnlockRead();
    // src: PC_PDB_2019 0x141b109b0
    void LockForWrite();
    // src: PC_PDB_2019 0x141b10c00
    void UnlockWrite();

    uint32_t unk00;
    uint32_t unk04;
};

// src: PC_PDB_2019 (class name)
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// src: PC_PDB_2019 (class name)
template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 aData, unsigned int auiStart);
}

// src: PC_PDB_2019 (class name)
struct SubgraphIdentifier {
    uint64_t ulIdentifier;  // +0x0
};

class IAnimationStanceData;

// src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
};

// src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    operator T*() const { return pPtr; }

    T* pPtr;  // +0x0
};

struct BSTScatterTableDefaultKVStorage {
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const K& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey.ulIdentifier, 0);
        return uiCRC;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
};

template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits {
    typedef K KeyType;
    typedef V ValueType;
    typedef Hash HashPolicy;
    typedef BSTScatterTableEntry<K, V, Storage> EntryType;
};

template <class Traits>
struct BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase {
    friend struct BSTScatterTableKernel<Traits>;

public:
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::EntryType EntryType;

protected:
    bool QContainsKeyImpl(const KeyType& aKey) const;
    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue);

private:
    void Rehash();

public:
    uint64_t unk00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    uint32_t unk14;
    EntryType* pEOL;
    EntryType* pTable;
};

template <class Traits>
struct BSTScatterTableKernel : public BSTScatterTableBase<Traits> {
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::EntryType EntryType;

    struct NoOpPreviousValueFunctor {
    };

    template <class F>
    bool SetAt(EntryType* apTable, unsigned int auiHash, const KeyType& aKey, const ValueType& aValue, F& arFunctor);

    void Insert(const KeyType& aKey, const ValueType& aValue)
    {
        unsigned int uiHash = typename Traits::HashPolicy()(aKey);
        NoOpPreviousValueFunctor functor;
        while (!SetAt(this->pTable, uiHash, aKey, aValue, functor)) {
            this->Rehash();
        }
    }

    bool QContainsKey(const KeyType& aKey) const { return this->QContainsKeyImpl(aKey); }
    bool SetAtValue(const KeyType& aKey, const ValueType& aValue) { return this->SetAtImpl(aKey, aValue); }
};

struct BSTDefaultScatterTable {
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Table>
class BSTHashMap {
public:
    typedef BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8>
        Traits;

    uint64_t unk00;
    BSTScatterTableKernel<Traits> kTable;
};

struct BSTSingletonSDMOpStaticBuffer {
};

template <class T, class Op>
class BSTSingletonSDM {
public:
    char unk00;
};

// src: PC_PDB_2019 (class name)
class AnimationStanceDataHelperSingleton
    : public BSTSingletonSDM<AnimationStanceDataHelperSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    bool AddStanceDataForSubgraph(const SubgraphIdentifier& arIdentifierC,
                                  const BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>& aspStanceData);

    BSTHashMap<SubgraphIdentifier, BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>
        StanceDataMap;              // +0x8
    BSReadWriteLock InternalsLock;  // +0x38
};

// src: PC_PDB_2019 0x1416aca50
bool AnimationStanceDataHelperSingleton::AddStanceDataForSubgraph(
    const SubgraphIdentifier& arIdentifierC,
    const BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>& aspStanceData)
{
    bool bHasEntry;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(InternalsLock);
        bHasEntry = StanceDataMap.kTable.QContainsKey(arIdentifierC);
    }
    if (!bHasEntry) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(InternalsLock);
        if (!StanceDataMap.kTable.QContainsKey(arIdentifierC)) {
            StanceDataMap.kTable.Insert(arIdentifierC, BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>());
        }
    }
    if (aspStanceData) {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(InternalsLock);
        StanceDataMap.kTable.SetAtValue(arIdentifierC, aspStanceData);
        return true;
    }
    return false;
}
}   // namespace f4m_1416aca50
