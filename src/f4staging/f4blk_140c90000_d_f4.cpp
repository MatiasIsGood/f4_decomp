// src/f4staging/f4blk_140c90000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x140c9d3b0
namespace f4m_140c9d3b0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct BSTScatterTableDefaultKVStorage;

template <class K, class V, class S>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy;

template <class E>
struct BSTScatterTableHeapAllocator;

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::key_type K;
    typedef typename Traits::mapped_type V;
    typedef typename Traits::entry_type Entry;

    struct NoOpPreviousValueFunctor {
    };

    template <class F>
    bool SetAt(Entry* apEntries, unsigned int auiHash, const K& akKey, const V& akValue, F& arFunctor);

    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    Entry* pSentinel;
    uint64_t uiPad18;
    Entry* pEntries;
};

namespace TESAudio {
namespace DuckingMgmt {
class InstancedIni;
}
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::key_type K;
    typedef typename Traits::mapped_type V;

    static unsigned int CalculateHash(const K& akKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        return uiHash;
    }

private:
    friend class TESAudio::DuckingMgmt::InstancedIni;
    void Rehash();
};

typedef BSTScatterTableTraits<const Setting*, TESAudio::DuckingMgmt::InstancedIni*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const Setting*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const Setting*, TESAudio::DuckingMgmt::InstancedIni*, BSTScatterTableDefaultKVStorage> >, 8>
    IniMapTraits;

class IniMap {
public:
    uint64_t uiPad00;
    BSTScatterTableBase<IniMapTraits> kTable;
};

namespace TESAudio {
namespace DuckingMgmt {
class InstancedIni {
public:
    virtual void Unknown00(const Setting& arSetting) = 0;

protected:
    static void RegisterII(const Setting* apINI, InstancedIni* apInstance);
};
}
}

extern IniMap DAT_143788160;      // instance for each setting
extern BSSpinLock DAT_145a6b400;  // guards DAT_143788160

// src: PC_PDB_2019 0x140c9d3b0
void TESAudio::DuckingMgmt::InstancedIni::RegisterII(const Setting* apINI, InstancedIni* apInstance)
{
    const Setting* pKey = apINI;
    BSAutoLock<BSSpinLock> kAutoLock(DAT_145a6b400);
    unsigned int uiHash = BSTScatterTableBase<IniMapTraits>::CalculateHash(pKey);
    BSTScatterTableKernel<IniMapTraits>::NoOpPreviousValueFunctor kFunctor;
    while (!DAT_143788160.kTable.SetAt(DAT_143788160.kTable.pEntries, uiHash, apINI, apInstance, kFunctor))
        DAT_143788160.kTable.Rehash();
}
}   // namespace f4m_140c9d3b0
