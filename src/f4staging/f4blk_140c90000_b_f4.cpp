// src/f4staging/f4blk_140c90000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x140c9bed0
namespace f4m_140c9bed0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

template <class K, class V>
struct BSTScatterTableEntry {
    bool IsOccupied() const { return pNext != 0; }

    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    bool GetValue(const K& akKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->IsOccupied()) {
                do {
                    if (pEntry->key == akKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = pResult != 0;
        if (bFound)
            arValue = pResult->value;
        return bFound;
    }

    uint64_t uiPad00;
    uint32_t uiPad08;
    uint32_t uiCapacity;   // +0x0C
    uint32_t uiFree;       // +0x10
    uint32_t uiGood;       // +0x14
    Entry* pSentinel;      // +0x18
    uint64_t uiPad20;
    Entry* pEntries;       // +0x28
};

namespace TESAudio {
namespace DuckingMgmt {
class InstancedIni {
public:
    virtual void Unknown00(const Setting& arSetting) = 0;  // the only slot; pure in this class

    static void HandleINIChange(const Setting& arSetting);
};
}
}

extern BSTHashMap<const Setting*, TESAudio::DuckingMgmt::InstancedIni*> DAT_143788160;  // instance for each setting
extern BSSpinLock DAT_145a6b400;  // guards DAT_143788160

// src: PC_PDB_2019 0x140c9bed0
void TESAudio::DuckingMgmt::InstancedIni::HandleINIChange(const Setting& arSetting)
{
    BSAutoLock<BSSpinLock> kAutoLock(DAT_145a6b400);
    InstancedIni* pIni = 0;
    if (DAT_143788160.GetValue(&arSetting, pIni) && pIni)
        pIni->Unknown00(arSetting);
}
}   // namespace f4m_140c9bed0
