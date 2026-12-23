// src/f4staging/f4blk_142700000_f_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>

// @f4 0x14270f8b0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14270f8b0 {
// src: PC_PDB_2019 0x14270f8b0
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    bool operator!=(const BSFixedString& arOther) const { return pData != arOther.pData; }

    void* pData;
};

// src: PC_PDB_2019 (class name)
class ScrapHeap {
public:
    void Deallocate(void* apMemory);
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

extern BSFixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];
void FUN_142b57d10();

struct BSTObjectArenaScrapAlloc {};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena {
public:
    void* unk00;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->QBuffer()) {
            Allocator::Deallocate();
            size = 0;
        }
    }
    template <class U, class A, unsigned int N>
    bool AppendTo(BSTObjectArena<U, A, N>& arArena) const;
};

struct BSTSmartPointerIntrusiveRefCount {};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }
    uint32_t uiRefCount;
};

template <class T, class RefMgr>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* p = pObject;
        if (p && p->DecRef() == 0) delete p;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& o) {
        T* pOld = pObject;
        if (pOld != o.pObject) {
            pObject = o.pObject;
            if (pObject) pObject->IncRef();
            if (pOld && pOld->DecRef() == 0) delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }
    T* pObject;
};

template <class K, class V>
class BSTScrapHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };
    bool GetAt(const K& akKey, V& arValue) const {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)akKey.pData, 0);
        Entry* pFound = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound) arValue = pFound->value;
        return bFound;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    Entry* pSentinel;
    ScrapHeap* pHeap;
    Entry* pEntries;
};

namespace BSScript {
namespace Internal {
class ReadableTypeTable {
public:
    class SaveTypeInfo : public BSIntrusiveRefCounted {
    public:
        static void operator delete(void* p) {
            void** pBlock = (void**)p - 1;
            ((ScrapHeap*)*pBlock)->Deallocate(pBlock);
        }
        BSFixedString sParentType;
        BSTArray<unsigned int, BSScrapArrayAllocator> kIndices;
    };

private:
    bool BuildTypeIndexArrayRecursive(const BSFixedString& asType, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>& arIndexArray) const;

    BSTScrapHashMap<BSFixedString, BSTSmartPointer<SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> >* pSaveTypeInfo;
};

// src: PC_PDB_2019 0x14270f8b0
bool ReadableTypeTable::BuildTypeIndexArrayRecursive(const BSFixedString& asType, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>& arIndexArray) const
{
    BSTSmartPointer<SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> spInfo;
    if (!pSaveTypeInfo || !pSaveTypeInfo->GetAt(asType, spInfo) || !spInfo)
        return false;
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    const BSFixedString& sParent = spInfo->sParentType;
    if (sParent != DAT_1458d4170 && !BuildTypeIndexArrayRecursive(sParent, arIndexArray))
        return false;
    if (!spInfo->kIndices.AppendTo(arIndexArray))
        return false;
    return true;
}
}
}
}   // namespace f4m_14270f8b0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
