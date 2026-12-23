// src/f4staging/f4blk_1422e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422e00c0
namespace f4m_1422e00c0 {
// src: PC_PDB_2019 0x1422e00c0

extern "C" void* const DAT_146577eb0;

namespace Scaleform {
namespace GFx {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

struct FontHandle {
    char base[0x10];
    void* pFontManager;
};

struct NodePtr {
    FontHandle* pNode;
    bool SearchedForNonDeviceFont;
    char pad[7];
};

struct HashsetCachedEntry {
    SPInt NextInChain;
    UPInt HashValue;
    NodePtr Value;

    bool IsEmpty() const { return NextInChain == -2; }
};

struct TableType {
    UPInt EntryCount;
    UPInt SizeMask;
    HashsetCachedEntry Entries[1];
};

struct AllocNode {
    void** vtbl;
};

class HashSetLH {
public:
    TableType* pTable;

    HashsetCachedEntry& E(UPInt i) { return pTable->Entries[i]; }
    const HashsetCachedEntry& E(UPInt i) const { return pTable->Entries[i]; }

    struct ConstIterator {
        const HashSetLH* pHash;
        SPInt Index;

        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const HashSetLH* h, SPInt index) : pHash(h), Index(index) {}

        const NodePtr& operator*() const { return pHash->E((UPInt)Index).Value; }
        const NodePtr* operator->() const { return &operator*(); }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                ++Index;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E((UPInt)Index).IsEmpty())
                    ++Index;
            }
        }

        bool IsEnd() const
        {
            return pHash == 0 || pHash->pTable == 0 ||
                   Index > (SPInt)pHash->pTable->SizeMask;
        }
        bool operator==(const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd()) return true;
            return pHash == it.pHash && Index == it.Index;
        }
        bool operator!=(const ConstIterator& it) const { return !(*this == it); }
    };

    struct Iterator : public ConstIterator {
        Iterator() : ConstIterator(0, 0) {}
        Iterator(const HashSetLH* h, SPInt index) : ConstIterator(h, index) {}
        NodePtr& operator*() const
        {
            return const_cast<HashSetLH*>(ConstIterator::pHash)->E((UPInt)ConstIterator::Index).Value;
        }
        NodePtr* operator->() const { return &operator*(); }
    };

    Iterator Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);
        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            ++i0;
        return Iterator(this, (SPInt)i0);
    }
    Iterator End() { return Iterator(0, 0); }

    void Clear()
    {
        if (pTable)
        {
            for (UPInt i = 0, n = pTable->SizeMask; i <= n; ++i)
            {
                HashsetCachedEntry* e = &E(i);
                if (!e->IsEmpty())
                    e->NextInChain = -2;
            }
            AllocNode* heap = (AllocNode*)DAT_146577eb0;
            void** vt = heap->vtbl;
            ((void(__fastcall*)(AllocNode*, void*))vt[12])(heap, pTable);
            pTable = 0;
        }
    }
};

class FontManager {
    char basePad[8];
    HashSetLH CreatedFonts;
public:
    virtual void CleanCache();
};

void FontManager::CleanCache()
{
    for (HashSetLH::Iterator it = CreatedFonts.Begin(); it != CreatedFonts.End(); ++it)
    {
        FontHandle* phandle = it->pNode;
        phandle->pFontManager = 0;
    }
    CreatedFonts.Clear();
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422e00c0

// @f4 0x1422e0290
namespace f4m_1422e0290 {
// src: PC_PDB_2019 0x1422e0290 (Scaleform/GFx/GFx_FontManager.cpp)

namespace Scaleform {
class MemoryHeap;
}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual bool ArenaIsEmpty();
    virtual MemoryHeap* CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(UPInt size, const void* info);
    virtual void* Alloc(UPInt size, UPInt align, const void* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
};

// src: Scaleform SDK (Memory)
class Memory
{
public:
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

// src: Scaleform SDK (AllocatorLH)
template <class T, int SID>
class AllocatorLH
{
public:
    static void Free(void* p) { Memory::Free(p); }
};

// src: Scaleform SDK (HashsetCachedEntry)
template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

// src: Scaleform SDK (HashSetBase)
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void Clear()
    {
        if (pTable) {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++) {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Clear();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
    }

    TableType* pTable;
};

namespace GFx {

class FontManager
{
public:
    struct Node;

    // src: PC_PDB_2019 (FontManager::NodePtr)
    struct NodePtr
    {
        Node* pNode;
        UPInt unk08;   // second word (the hash entry stride is 0x20)
    };

    struct NodePtrHashOp
    {
    };
};

}

template class HashSetBase<GFx::FontManager::NodePtr, GFx::FontManager::NodePtrHashOp, GFx::FontManager::NodePtrHashOp,
                           AllocatorLH<GFx::FontManager::NodePtr, 2>,
                           HashsetCachedEntry<GFx::FontManager::NodePtr, GFx::FontManager::NodePtrHashOp> >;

}
}   // namespace f4m_1422e0290

// @f4 0x1422e0700
namespace f4m_1422e0700 {
namespace Scaleform {

namespace GFx {
struct MovieDataDef;
}

template <typename T>
struct Ptr {
    T* pObject; // src: PC_PDB_2019 0x1422e0700
};

template <typename T>
struct ConstructorMov {
    static void DestructArray(T* p, unsigned __int64 count); // src: PC_PDB_2019 0x1422e0700
};

} // namespace Scaleform

void FUN_142128e20(void* resource);

void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>>::DestructArray(
    Scaleform::Ptr<Scaleform::GFx::MovieDataDef>* p,
    unsigned __int64 count)
{
    Scaleform::Ptr<Scaleform::GFx::MovieDataDef>* current = p + count - 1;

    if (count == 0)
        return;

    do
    {
        Scaleform::GFx::MovieDataDef* object = current->pObject;
        if (object != nullptr)
            FUN_142128e20(object);
        --current;
        --count;
    } while (count != 0);
}
}   // namespace f4m_1422e0700
