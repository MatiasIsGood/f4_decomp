// src/f4staging/f4blk_140750000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x140750930
namespace f4m_140750930 {
struct BSNavmeshInfo
{
    uint64_t unk00[9];
    class BSCompressedNavmeshBounds* pBounds;

    // Reasoned name: the exclusion predicate is constant in this build.
    bool SkipsBoundsCheck() const { return false; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

template <class K, class V>
struct BSTHashMap
{
    struct Entry
    {
        K key;
        V value;
        Entry* pNext;
    };

    struct iterator
    {
        Entry* pCur;
        Entry* pEnd;

        iterator() : pCur(0), pEnd(0) {}

        bool operator!=(const iterator& other) const { return pCur != other.pCur; }

        iterator operator++(int)
        {
            iterator prior = *this;
            ++*this;
            return prior;
        }
        iterator& operator++()
        {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
    };

    uint64_t unk00;
    uint32_t uiUnk08;
    uint32_t uiCapacity;
    uint64_t unk10[3];
    Entry* pEntries;

    void GetAt(const iterator& it, K& key, V& value) const
    {
        if (it.pCur) {
            key = it.pCur->key;
            value = it.pCur->value;
        }
    }
    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pCur = pEntries;
            it.pEnd = pEntries + uiCapacity;
            // Q14: the conditional keeps the end check at the head of the scan.
            while (it.pCur < it.pEnd ? !it.pCur->pNext : false)
                ++it.pCur;
        }
        return it;
    }

    iterator end() const
    {
        iterator it;
        it.pCur = pEntries ? pEntries + uiCapacity : 0;
        it.pEnd = it.pCur;
        return it;
    }
};

class NavMeshInfoMap
{
public:
    bool CheckAllNavmeshBoundingBoxes();

    uint64_t unk00[25];
    BSTHashMap<uint64_t, BSTArray<BSNavmeshInfo*>*> CKNavMeshInfoMap;
};

// src: PC_PDB_2019 0x140750930
bool NavMeshInfoMap::CheckAllNavmeshBoundingBoxes()
{
    bool bAllValid = true;
    for (BSTHashMap<uint64_t, BSTArray<BSNavmeshInfo*>*>::iterator it = CKNavMeshInfoMap.begin();
         it != CKNavMeshInfoMap.end();)
    {
        BSTArray<BSNavmeshInfo*>* pArray = 0;
        uint64_t key;
        CKNavMeshInfoMap.GetAt(it, key, pArray);
        it++;
        uint32_t uiCount = pArray->size;
        if (uiCount > 1)
        {
            uint32_t uiWithBounds = 0;
            bool bSkip = false;
            for (uint32_t i = 0; !bSkip && i < uiCount; ++i)
            {
                BSNavmeshInfo* pInfo = (*pArray)[i];
                bSkip = bSkip || pInfo->SkipsBoundsCheck();
                if (pInfo->pBounds != 0)
                {
                    ++uiWithBounds;
                }
            }
            if (!bSkip && uiWithBounds < uiCount - 1)
            {
                bAllValid = false;
            }
        }
    }
    return bAllValid;
}
}   // namespace f4m_140750930

// @f4 0x140750a30
namespace f4m_140750a30 {
class DispatchInterface140750a30_1c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char DAT_142cfee30[];

uint64_t FUN_140750a30(uint64_t arg1)
{
    uint64_t outputValue1;
    outputValue1 = reinterpret_cast<uintptr_t>(DAT_142cfee30);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140750a30_1c*>((arg1 + 0x20))->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_140750a30

// @f4 0x140750a60
namespace f4m_140750a60 {
struct TESWorldSpace;
struct NavMeshInfoArray;

// src: PDB 1.10.155
struct TESObjectCELL {
    char pad00[0x40];
    unsigned short sCellFlags;
    char pad42[0xC8 - 0x42];
    TESWorldSpace* pWorldSpace;
};

extern "C" {
void FUN_1403b1080(TESObjectCELL* apCell, int* apX, int* apY);  // TESObjectCELL::GetDataXandY
NavMeshInfoArray* FUN_140750b00(void* apMap, TESWorldSpace* apWorldSpace, unsigned int auiKey);  // NavMeshInfoMap::FindNavMeshInfoForCellKey
NavMeshInfoArray* FUN_140750bd0(void* apMap, TESObjectCELL* apCell);  // NavMeshInfoMap::FindNavMeshInfoForInteriorCell
}

// NavMeshInfoMap::FindNavMeshInfoForCell  // src: PDB 1.10.155
extern "C" NavMeshInfoArray* FUN_140750a60(void* apMap, TESObjectCELL* apCell)
{
    NavMeshInfoArray* pResult = nullptr;
    TESWorldSpace* pWorldSpace = nullptr;
    if (apCell != nullptr)
    {
        if ((apCell->sCellFlags & 1) != 0)
            pResult = FUN_140750bd0(apMap, apCell);
        else
        {
            int ix;
            int iy;
            FUN_1403b1080(apCell, &ix, &iy);
            unsigned int key = (unsigned int)(((short)ix << 16) | (unsigned short)iy);
            if ((apCell->sCellFlags & 1) == 0)
                pWorldSpace = apCell->pWorldSpace;
            pResult = FUN_140750b00(apMap, pWorldSpace, key);
        }
    }
    return pResult;
}
}   // namespace f4m_140750a60

// @f4 0x140750b00
namespace f4m_140750b00 {
// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arResult, unsigned __int64 aulData, unsigned int auiSeed) throw();
}

template <class T, class Allocator> class BSTArray;
class BSNavmeshInfo;
class TESWorldSpace;
typedef BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> NavmeshInfoArray;

// src: PC_PDB_2019 (class BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();

    unsigned int uiWriterThread;  // 00
    long iLock;                   // 04
};

// src: PC_PDB_2019 (BSAutoReadLock: read-locks a non-null lock for its scope)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock)
    {
        pLock->LockForRead();
    }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<unsigned __int64, BSTArray<BSNavmeshInfo*>*>)
struct CellKeyNavmeshEntry
{
    unsigned __int64 key;          // 00
    NavmeshInfoArray* value;       // 08
    CellKeyNavmeshEntry* pNext;    // 10
};

// src: PC_PDB_2019 (BSTHashMap<unsigned __int64, BSTArray<BSNavmeshInfo*>*>, reduced)
struct CellKeyNavmeshMap
{
    __forceinline CellKeyNavmeshEntry* find(unsigned __int64 aulKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulKey, 0);
        CellKeyNavmeshEntry* pResult = 0;
        if (pEntries)
        {
            CellKeyNavmeshEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aulKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    __forceinline bool GetAt(unsigned __int64 aulKey, NavmeshInfoArray*& arValue) const
    {
        CellKeyNavmeshEntry* pEntry = find(aulKey);
        if (pEntry) {
            arValue = pEntry->value;
            return true;
        }
        return false;
    }

    char unk00[0x0c];
    unsigned int uiCapacity;           // 0c
    unsigned int uiFree;               // 10
    unsigned int uiLastFree;           // 14
    CellKeyNavmeshEntry* pSentinel;    // 18
    void* pAllocatorData;              // 20
    CellKeyNavmeshEntry* pEntries;     // 28
};

class TESWorldSpace
{
public:
    char unk00[0x14];
    unsigned int formID;  // 14
};

// src: PC_PDB_2019 (class NavMeshInfoMap, 264 bytes)
class NavMeshInfoMap
{
public:
    const NavmeshInfoArray* FindNavMeshInfoForCellKey(TESWorldSpace* apWorldSpace, int aiCellKey);

    char unk00[0xc8];
    CellKeyNavmeshMap CKNavMeshInfoMap;  // c8
    BSReadWriteLock MapLock;             // f8
};

// src: PC_PDB_2019 0x140750b00
const NavmeshInfoArray* NavMeshInfoMap::FindNavMeshInfoForCellKey(TESWorldSpace* apWorldSpace, int aiCellKey)
{
    BSAutoReadLock locker(&MapLock);
    NavmeshInfoArray* pResult = 0;
    if (apWorldSpace) {
        unsigned __int64 ulKey = ((unsigned __int64)apWorldSpace->formID << 32) | (unsigned int)aiCellKey;
        CKNavMeshInfoMap.GetAt(ulKey, pResult);
    }
    return pResult;
}
}   // namespace f4m_140750b00

// @f4 0x140750bd0
namespace f4m_140750bd0 {
class BSNavmeshInfo;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray;

class TESObjectCELL {
public:
    uint64_t vtable;
    uint64_t formFlags;
    uint32_t formTypePad;
    uint32_t formID;
};

class BSReadWriteLock {
public:
    uint32_t uiWriterThread;
    volatile uint32_t uiLock;

    void LockForRead();
    void UnlockRead();
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

struct NavMeshInteriorCellEntry {
    uint64_t key;
    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>* value;
    NavMeshInteriorCellEntry* next;
};

struct NavMeshInteriorCellMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint64_t unk10;
    NavMeshInteriorCellEntry* pSentinel;
    uint64_t unk20;
    NavMeshInteriorCellEntry* pEntries;

    NavMeshInteriorCellEntry* FindBucket(uint64_t key, unsigned int hash) const {
        if (!pEntries) {
            return 0;
        }
        NavMeshInteriorCellEntry* entry = &pEntries[(uiSize - 1) & hash];
        if (!entry || !entry->next) {
            return 0;
        }
        NavMeshInteriorCellEntry* found = 0;
        do {
            if (entry->key == key) {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != pSentinel);
        return found;
    }
};

class NavMeshInfoMap {
public:
    uint64_t unk00[25];
    NavMeshInteriorCellMap CKNavMeshInfoMap;
    BSReadWriteLock MapLock;

    // src: PC_PDB_2019 0x140750bd0
    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> const* FindNavMeshInfoForInteriorCell(TESObjectCELL* apCell);
};

struct BSAutoReadLock {
    BSReadWriteLock* pLock;

    void Enter(BSReadWriteLock& arLock) {
        pLock = &arLock;
        pLock->LockForRead();
    }

    void Leave() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
};

// src: PC_PDB_2019 0x140750bd0
BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> const* NavMeshInfoMap::FindNavMeshInfoForInteriorCell(TESObjectCELL* apCell)
{
    BSAutoReadLock autoLock;
    autoLock.Enter(MapLock);

    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> const* result = 0;
    if (apCell) {
        uint64_t key = apCell->formID;
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        NavMeshInteriorCellEntry* found = CKNavMeshInfoMap.FindBucket(key, hash);
        if (found) {
            result = found->value;
        }
    }

    autoLock.Leave();
    return result;
}
}   // namespace f4m_140750bd0
