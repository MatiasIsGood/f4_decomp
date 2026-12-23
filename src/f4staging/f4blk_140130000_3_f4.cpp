// src/f4staging/f4blk_140130000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140133170
namespace f4m_140133170 {
extern unsigned DAT_1467347b4;                     // _tls_index  // src: PDB 1.10.155
extern "C" __declspec(thread) int DAT_146a8c9c0;   // thread-local load marker

extern const unsigned char DAT_142c57b18[];
extern const unsigned char DAT_142c57b58[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned __int64 DAT_1458d3350;
extern unsigned DAT_1458d3358;

void FUN_142936d38(__int64, int, __int64);
void FUN_140136df0(void*, unsigned int, void*);
void* FUN_141b0efd0(void*, unsigned int, int, bool);
void FUN_141b0f450(void*, void*);
void* FUN_141b3d6c0(unsigned int);

struct NiTMap
{
    void* vtable;
    unsigned int m_uiHashSize;
    void* m_ppkHashTable;
    unsigned int m_uiCount;
};

struct TESFile
{
    char pad[0x334];
    unsigned int m_Flags;
};

// Saves and replaces the thread-local load marker for the scope.
struct LoadTagScope
{
    int saved;
    LoadTagScope() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x61; }
    ~LoadTagScope() { DAT_146a8c9c0 = saved; }
};

// TESFile::SetTempIDOwnedByFile  // src: PDB 1.10.155
void FUN_140133170(unsigned int aiID, void* apFile)
{
    LoadTagScope scope;

    NiTMap* map = (NiTMap*)DAT_1458d3350;
    if ( map == nullptr )
    {
        if ( DAT_1438cce00 != 2 )
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        map = (NiTMap*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        if ( map != nullptr )
        {
            map->vtable = (void*)DAT_142c57b18;
            map->m_uiHashSize = 1001;
            map->m_uiCount = 0;
            void* table = FUN_141b3d6c0(0x1f48);
            map->m_ppkHashTable = table;
            size_t tableSize = 8LL * map->m_uiHashSize;
            FUN_142936d38((__int64)table, 0, (__int64)tableSize);
            map->vtable = (void*)DAT_142c57b58;
        }
        else
        {
            map = nullptr;
        }
        DAT_1458d3350 = (__int64)map;
    }

    FUN_140136df0(map, aiID, apFile);

    TESFile* file = (TESFile*)apFile;
    unsigned int flags = file->m_Flags;
    if ( (flags & 0x20) == 0 )
    {
        file->m_Flags = flags | 0x20;
        ++DAT_1458d3358;
    }
}
}   // namespace f4m_140133170

// @f4 0x140133420
namespace f4m_140133420 {
class TESFile;

enum MEM_CONTEXT {
    MEM_CONTEXT_TESFILE = 0x61
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

void* NiMalloc(size_t auiSize);
void NiFree(void* apMem);

struct AutoMemContext {
    AutoMemContext(MEM_CONTEXT eNewContext) {
        m_eOldContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = eNewContext;
    }

    ~AutoMemContext() {
        DAT_146a8c9c0 = m_eOldContext;
    }

    MEM_CONTEXT m_eOldContext;
};

struct Block64 {
    uint64_t Q0;
    uint64_t Q1;
    uint64_t Q2;
    uint64_t Q3;
    uint64_t Q4;
    uint64_t Q5;
    uint64_t Q6;
    uint64_t Q7;
};

struct Block512 {
    Block64 B0;
    Block64 B1;
    Block64 B2;
    Block64 B3;
    Block64 B4;
    Block64 B5;
    Block64 B6;
    Block64 B7;
};

template <class T>
class NiTMallocInterface {
public:
    static T* Allocate(unsigned int auiNumElements) {
        return static_cast<T*>(NiMalloc(sizeof(T) * auiNumElements));
    }

    static void Deallocate(T* apArray) {
        NiFree(apArray);
    }
};

template <class T, class TAlloc>
class __declspec(novtable) NiTArray {
public:
    NiTArray(unsigned int auiMaxSize = 0, unsigned int auiGrowBy = 1) {
        m_usMaxSize = static_cast<uint16_t>(auiMaxSize);
        m_usGrowBy = static_cast<uint16_t>(auiGrowBy);
        m_usSize = 0;
        m_usESize = 0;
        if (m_usMaxSize > 0) {
            m_pBase = TAlloc::Allocate(m_usMaxSize);
        } else {
            m_pBase = NULL;
        }
    }

    virtual ~NiTArray() {
        TAlloc::Deallocate(m_pBase);
    }

    void SetSize(unsigned int auiNewSize);

    const T& GetAt(unsigned int auiIndex) const {
        return m_pBase[auiIndex];
    }

    void SetAt(unsigned int auiIndex, const T& arElement) {
        if (auiIndex >= m_usSize) {
            m_usSize = static_cast<uint16_t>(auiIndex + 1);
            if (arElement != 0) {
                ++m_usESize;
            }
        } else {
            if (arElement != 0) {
                if (m_pBase[auiIndex] == 0) {
                    ++m_usESize;
                }
            } else if (m_pBase[auiIndex] != 0) {
                --m_usESize;
            }
        }
        m_pBase[auiIndex] = arElement;
    }

    void SetAtGrow(unsigned int auiIndex, const T& arElement) {
        if (auiIndex >= m_usMaxSize) {
            SetSize(auiIndex + m_usGrowBy);
        }
        SetAt(auiIndex, arElement);
    }

protected:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T, class TAlloc>
void NiTArray<T, TAlloc>::SetSize(unsigned int auiNewSize) {
    if (auiNewSize == m_usMaxSize) {
        return;
    }
    unsigned int i;
    if (auiNewSize < m_usSize) {
        for (i = auiNewSize; i < m_usSize; ++i) {
            if (m_pBase[i] != 0) {
                m_pBase[i] = 0;
                --m_usESize;
            }
        }
        m_usSize = static_cast<uint16_t>(auiNewSize);
    }
    T* pSaveBase = m_pBase;
    m_usMaxSize = static_cast<uint16_t>(auiNewSize);
    if (auiNewSize > 0) {
        m_pBase = TAlloc::Allocate(m_usMaxSize);
        for (i = 0; i < m_usSize; ++i) {
            m_pBase[i] = pSaveBase[i];
        }
        for (i = m_usSize; i < m_usMaxSize; ++i) {
            m_pBase[i] = 0;
        }
    } else {
        m_pBase = NULL;
    }
    TAlloc::Deallocate(pSaveBase);
}

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
public:
    NiTPrimitiveArray(unsigned int auiMaxSize = 0, unsigned int auiGrowBy = 1)
        : NiTArray<T, NiTMallocInterface<T> >(auiMaxSize, auiGrowBy) {}

};

template <class TKEY, class TVAL>
class NiTMapItem {
public:
    NiTMapItem* m_pkNext;
    TKEY m_key;
    TVAL m_val;
};

template <class T>
class DFALL {};

typedef void* NiTMapIterator;

template <class TAllocator, class TKEY, class TVAL>
class NiTMapBase {
public:
    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashIndex(TKEY aKey) const;

    void RemoveAll();
    bool RemoveAt(TKEY aKey);

    NiTMapIterator GetFirstPos() const {
        for (unsigned int i = 0; i < m_uiHashSize; i++) {
            if (m_ppkHashTable[i])
                return m_ppkHashTable[i];
        }
        return 0;
    }

    void GetNext(NiTMapIterator& pos, TKEY& key, TVAL& val) const {
        NiTMapItem<TKEY, TVAL>* pkItem = (NiTMapItem<TKEY, TVAL>*) pos;
        key = pkItem->m_key;
        val = pkItem->m_val;
        if (pkItem->m_pkNext) {
            pos = pkItem->m_pkNext;
            return;
        }
        unsigned int i = KeyToHashIndex(pkItem->m_key);
        for (++i; i < m_uiHashSize; i++) {
            pkItem = m_ppkHashTable[i];
            if (pkItem) {
                pos = pkItem;
                return;
            }
        }
        pos = 0;
    }

    uint32_t m_uiHashSize;
    NiTMapItem<TKEY, TVAL>** m_ppkHashTable;
};

typedef NiTMapBase<DFALL<NiTMapItem<unsigned int, TESFile*> >, unsigned int, TESFile*> OwnedIDMap;

extern "C" {
extern OwnedIDMap* DAT_1458d3350;
extern uint32_t DAT_1458d3358;
}

class TESFile {
public:
    void RemoveFromOwnedIDMap();

    Block512 Chunk0;
    Block64 Chunk1;
    Block64 Chunk2;
    Block64 Chunk3;
    Block64 Chunk4;
    uint64_t Field300;
    uint64_t Field308;
    uint64_t Field310;
    uint64_t Field318;
    uint64_t Field320;
    uint64_t Field328;
    uint32_t Field330;
    uint32_t m_Flags;
};

// src: PC_PDB_2019 0x140133420
void TESFile::RemoveFromOwnedIDMap() {
    AutoMemContext oMemContext(MEM_CONTEXT_TESFILE);

    if ((m_Flags & 0x20u) != 0) {
        m_Flags &= ~0x20u;
        if (--DAT_1458d3358 == 0) {
            DAT_1458d3350->RemoveAll();
            delete DAT_1458d3350;
            DAT_1458d3350 = NULL;
        } else {
            NiTPrimitiveArray<unsigned int> ownedIDs(100, 100);
            uint32_t uiCount = 0;
            NiTMapIterator pPos = DAT_1458d3350->GetFirstPos();
            while (pPos) {
                unsigned int uiKey;
                TESFile* pFile;
                DAT_1458d3350->GetNext(pPos, uiKey, pFile);
                if (pFile == this) {
                    ownedIDs.SetAtGrow(uiCount++, uiKey);
                }
            }

            for (uint32_t i = 0; i < uiCount; ++i) {
                DAT_1458d3350->RemoveAt(ownedIDs.GetAt(i));
            }
        }
    }
}
}   // namespace f4m_140133420
