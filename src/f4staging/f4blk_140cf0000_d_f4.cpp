// src/f4staging/f4blk_140cf0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <cstdint>
#include "BSTArray.h"

// @f4 0x140cfd030
namespace f4m_140cfd030 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& a_crc, uint32_t a_data, uint32_t a_seed);
}

class TESWorldSpace {
public:
    static int32_t GetKeyForWorldCoord(const NiPoint3& a_coord);
};

class BGSCellNumericIDArrayMap {
public:
    void RemoveReference(uint32_t a_key, uint32_t a_refId);
};

struct CellMapEntry {
    uint32_t key;
    uint32_t pad04;
    BGSCellNumericIDArrayMap* value;
    CellMapEntry* next;
};

struct CellMapTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t m_size;
    uint64_t unk10;
    CellMapEntry* m_sentinel;
    uint64_t unk20;
    CellMapEntry* m_entries;

    bool Find(uint32_t a_key, BGSCellNumericIDArrayMap*& a_out) const {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, a_key, 0);
        CellMapEntry* entries = m_entries;
        CellMapEntry* found = 0;
        if (entries) {
            CellMapEntry* entry = &entries[hash & (m_size - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == a_key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok) {
            a_out = found->value;
        }
        return ok;
    }
};

class Target_140cfd030 {
public:
    uint64_t unk00[12];
    CellMapTable m_table;
    BSSpinLock m_lock;

    void Remove(uint32_t a_key, uint32_t a_refId, const NiPoint3& a_coord);
};

void Target_140cfd030::Remove(uint32_t a_key, uint32_t a_refId, const NiPoint3& a_coord) {
    LockGuard guard(&m_lock);
    BGSCellNumericIDArrayMap* map;
    if (m_table.Find(a_key, map)) {
        map->RemoveReference(TESWorldSpace::GetKeyForWorldCoord(a_coord), a_refId);
    }
}
}   // namespace f4m_140cfd030

// @f4 0x140cfd120
namespace f4m_140cfd120 {
void FUN_141b10fc0(BSTArrayBase* apBase);
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);

class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint32_t auiData, uint32_t auiSeed);
}

// The allocator part of a BSTArray, released by its out-of-line destructor.
struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    ~BSTArrayHeapAllocatorPart() { FUN_141b11250(this); }
};

// The count part of a BSTArray, released by its out-of-line destructor.
struct BSTArrayBasePart : BSTArrayBase {
    ~BSTArrayBasePart() { FUN_141b10fc0(this); }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocatorPart, BSTArrayBasePart {
    ~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* pNext;    // 10
};

template <class Key, class Value>
class BSTScatterTableKernel {
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const Key& aKey) const
    {
        const Entry* result = 0;
        if (apTable) {
            const Entry* entry = &apTable[aHashValue & (uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    bool RemoveAt(Entry* apTable, unsigned int aHashValue, const Key& aKey, Value& arValue)
    {
        if (!apTable)
            return false;
        Entry* entry = &apTable[aHashValue & (uiSize - 1)];
        if (!entry->pNext)
            return false;
        Entry* prev = 0;
        do {
            if (entry->key == aKey) {
                Entry* next = entry->pNext;
                arValue = entry->value;
                if (next == pTerminator) {
                    if (prev)
                        prev->pNext = pTerminator;
                    entry->pNext = 0;
                } else {
                    entry->pNext = 0;
                    memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                    next->pNext = 0;
                }
                ++uiFree;
                return true;
            }
            prev = entry;
            entry = entry->pNext;
        } while (entry != pTerminator);
        return false;
    }

    uint32_t unk00;        // 00
    uint32_t uiSize;       // 04
    uint32_t uiFree;       // 08
    uint32_t uiLastFree;   // 0C
    Entry* pTerminator;    // 10
    uint64_t unk18;        // 18
    Entry* pTable;         // 20
};

// The value-level operations of a scatter table.
template <class Key, class Value>
class BSTScatterTable : public BSTScatterTableKernel<Key, Value> {
public:
    typedef BSTScatterTableKernel<Key, Value> Kernel;

    static unsigned int CalculateHash(const Key& aKey)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, aKey, 0);
        return hash;
    }
    static void CalculateHashOut(unsigned int& arHash, const Key& aKey)
    {
        BSCRC32::GenerateCRC(arHash, aKey, 0);
    }
    __forceinline bool GetAt(const Key& aKey, Value& arValue) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, aKey, 0);
        const typename Kernel::Entry* entry = Kernel::GetAt(this->pTable, hash, aKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    __forceinline bool RemoveAt(const Key& aKey, Value& arValue)
    {
        unsigned int hash = CalculateHash(aKey);
        return Kernel::RemoveAt(this->pTable, hash, aKey, arValue);
    }
};

struct BSTHashMapHeader {
    uint64_t unk00;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapHeader, public BSTScatterTable<Key, Value> {
};

class BGSCellNumericIDArrayMap : public BSTHashMap<uint32_t, BSTArray<uint32_t>*> {
};

class TESForm {
public:
    void* vtable;          // 00
    void* pSourceFiles;    // 08
    uint32_t iFormFlags;   // 10
    uint32_t iFormID;      // 14
    char pad18[0x18];      // 18
};

class TESWorldSpace : public TESForm {
};

class TESObjectCELL : public TESForm {
public:
    int GetDataX() const;
    int GetDataY() const;

    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    bool IsCellFlag13() const { return (iFormFlags >> 13) & 1; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }

    char pad30[0x10];               // 30
    uint16_t sCellFlags;            // 40
    char pad42[0x86];               // 42
    TESWorldSpace* pWorldSpace;     // c8
};

class BGSReconstructFormsInAllFilesMap;

class BGSSaveLoadReferencesMap {
public:
    void LoadReferencesForCell(TESObjectCELL* apCell, BGSReconstructFormsInAllFilesMap* apReconstructForms);
    void LoadChangedReference(uint32_t auiFormID, BGSReconstructFormsInAllFilesMap* apReconstructForms);

    static uint32_t MakeCellID(int aiX, int aiY) { return (uint32_t)(aiX << 16) | (uint16_t)aiY; }

    BSTHashMap<uint32_t, uint32_t> MovedReferencesMap;                           // 00
    BGSCellNumericIDArrayMap InteriorReferencesMap;                             // 30
    BSTHashMap<uint32_t, BGSCellNumericIDArrayMap*> WorldspaceReferencesMap;    // 60
    uint64_t Lock;                                                              // 90
};

// src: PC_PDB_2019 0x140cfd120
void BGSSaveLoadReferencesMap::LoadReferencesForCell(TESObjectCELL* apCell, BGSReconstructFormsInAllFilesMap* apReconstructForms)
{
    BGSCellNumericIDArrayMap* pMap = 0;
    uint32_t uiID;
    if (apCell->IsInterior() || apCell->IsCellFlag13()) {
        uiID = apCell->iFormID;
        pMap = &InteriorReferencesMap;
    } else {
        uiID = MakeCellID((int16_t)apCell->GetDataX(), (int16_t)apCell->GetDataY());
        uint32_t uiWorldSpaceID = apCell->GetWorldSpace()->iFormID;
        WorldspaceReferencesMap.GetAt(uiWorldSpaceID, pMap);
    }
    if (pMap) {
        BSTArray<uint32_t>* pArray = 0;
        if (pMap->RemoveAt(uiID, pArray) && pArray) {
            for (uint32_t i = 0; i < pArray->size; ++i)
                LoadChangedReference((*pArray)[i], apReconstructForms);
            delete pArray;
        }
    }
}
}   // namespace f4m_140cfd120
