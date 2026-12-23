// src/f4staging/f4blk_140cf0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140cfc870
namespace f4m_140cfc870 {

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_pad_0000[8];
};

struct hknpBodyId
{
    unsigned int m_value;
};

struct hkContainerHeapAllocator
{
};

template <class T, class Alloc>
class hkArray
{
public:
    unsigned char m_pad_0000[16];
};

class hknpBodyManager
{
public:
    hkArray<hknpBodyId, hkContainerHeapAllocator> const& getActiveBodies();

    unsigned char m_pad_0000[16];
};

class hknpWorld
{
public:
    hkArray<hknpBodyId, hkContainerHeapAllocator> const& getActiveBodies() const;

    unsigned char m_pad_0000[0x010];                        // +0x000
    mutable hknpBodyManager m_bodyManager;                  // +0x010
    unsigned char m_pad_0020[0x690 - 0x020];                // +0x020
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690
};

namespace
{
class WriteAccess
{
public:
    WriteAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireWriteAccess(); }
    ~WriteAccess() { m_rCheck.releaseWriteAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

// src: PC_PDB_2019 0x140cfc870
hkArray<hknpBodyId, hkContainerHeapAllocator> const& hknpWorld::getActiveBodies() const
{
    WriteAccess kAccess(m_threadSafetyCheck);

    return m_bodyManager.getActiveBodies();
}
}   // namespace f4m_140cfc870

// @f4 0x140cfcd00
namespace f4m_140cfcd00 {
struct BSTScatterTableDefaultKVStorage
{
};

template <class T>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class K, class V, class KVStorage>
struct BSTScatterTableEntry
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class K, class V, class KVStorage, class HashPolicy, class Allocator, int Size>
struct BSTScatterTableTraits
{
};

template <class Traits>
class BSTScatterTableBase
{
protected:
    ~BSTScatterTableBase();

public:
    unsigned char m_data[40];               // +0x00
};

template <class Traits>
class BSTScatterTable : public BSTScatterTableBase<Traits>
{
};

template <class Traits>
class BSTHashMap
{
public:
    unsigned __int64 m_uiPad;               // +0x00
    BSTScatterTable<Traits> m_table;        // +0x08
};

class BGSCellNumericIDArrayMap;

template <class T, class Allocator>
class BSTArray;

typedef BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> >,
    8> UIntUIntTraits;

typedef BSTScatterTableTraits<unsigned int, BGSCellNumericIDArrayMap*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCellNumericIDArrayMap*, BSTScatterTableDefaultKVStorage> >,
    8> UIntCellTraits;

typedef BSTScatterTableTraits<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<unsigned int, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage> >,
    8> UIntArrayTraits;

class BGSCellNumericIDArrayMap
{
public:
    void Clear();                           // 0x140cfc910
    ~BGSCellNumericIDArrayMap() { Clear(); }

    unsigned __int64 m_uiPad;               // +0x00
    BSTScatterTable<UIntArrayTraits> m_table; // +0x08
};

class BGSSaveLoadReferencesMap
{
public:
    void Clear();                           // 0x140cfcd50
    ~BGSSaveLoadReferencesMap();

    BSTHashMap<UIntUIntTraits> MovedReferencesMap;              // +0x00
    BGSCellNumericIDArrayMap InteriorReferencesMap;             // +0x30
    BSTHashMap<UIntCellTraits> WorldspaceReferencesMap;         // +0x60
    BSSpinLock Lock;                                            // +0x90
};

// src: PC_PDB_2019 0x140cfcd00
BGSSaveLoadReferencesMap::~BGSSaveLoadReferencesMap()
{
    Clear();
}
}   // namespace f4m_140cfcd00
