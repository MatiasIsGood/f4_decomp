// src/f4staging/f4blk_142700000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include <memory>

// @f4 0x14270e0b0
namespace f4m_14270e0b0 {
void DestroyAllocatedStringPairs(void* pairsField, void* pairs);
void FUN_14137e5a0(void* object);
void FUN_141b0f450(MemoryManager* manager, int* initState);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

// An owner of a heap-allocated object and a table of allocated string pairs.
struct StringPairOwner
{
    void* object;
    void* pairs;
};

// Releases the string pairs, then destroys and frees the owned object.
void FUN_14270e0b0(StringPairOwner* owner)
{
    if (owner->pairs)
    {
        DestroyAllocatedStringPairs(&owner->pairs, owner->pairs);
        owner->pairs = 0;
    }
    void* object = owner->object;
    if (object)
    {
        FUN_14137e5a0(object);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(object, false);
        owner->object = 0;
    }
}
}   // namespace f4m_14270e0b0

// @f4 0x14270e130
namespace f4m_14270e130 {
class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString&);
};

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void StorageSlot1();
    virtual void StorageSlot2();
    virtual void StorageSlot3();
    virtual int Read(uint32_t size, void* buffer) const;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern void FUN_142b57d10();
extern void FUN_141b41d40(BSFixedString*, const char*);
extern "C" int atexit(void (*callback)());

namespace BSScript {
namespace Internal {
class ReadableStringTable {
public:
    bool ReadString(const BSStorage& aInput, BSFixedString& arString) const;

private:
    struct StringEntry {
        const BSFixedString& GetString() const;
        uint64_t storage[2];
    };

    struct EntryArray {
        void* allocator;
        StringEntry* data;
        uint64_t capacity;
        uint32_t size;
    };

    enum StringIndexSize { Index16, Index32 };
    void* spScrapPages;
    EntryArray* spEntries;
    StringIndexSize IndexSize;
};

// src: PC_PDB_2019 0x14270e130
bool ReadableStringTable::ReadString(const BSStorage& aInput, BSFixedString& arString) const
{
    uint32_t index = 0;
    bool success = true;
    switch (IndexSize) {
    case Index16: {
        uint16_t value;
        const int status = aInput.Read(sizeof(value), &value);
        uint16_t shortIndex = static_cast<uint16_t>(index);
        if (status == 0)
            shortIndex = value;
        index = shortIndex;
        success = status == 0;
        break;
    }
    case Index32: {
        uint32_t value;
        const int status = aInput.Read(index + sizeof(value), &value);
        if (status == 0)
            index = value;
        success = status == 0;
        break;
    }
    }

    if (success && spEntries && index < spEntries->size) {
        arString = spEntries->data[index].GetString();
    } else {
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
            atexit(FUN_142b57d10);
        }
        arString = DAT_1458d4170;
    }
    return success;
}
}
}
}   // namespace f4m_14270e130

// @f4 0x14270e220
namespace f4m_14270e220 {
// Stream with a vtable; reads report zero on success.
// src: RTTI
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual uint64_t unk00() const;
    virtual uint64_t unk08() const;
    virtual int unk10(uint64_t offset, int origin) const;
    virtual int unk18(uint64_t numBytes, void* buffer) const;
};

namespace BSScript {
namespace Internal {

enum StringIndexSize_14270e220
{
    SIS_SMALL = 0,
    SIS_LARGE = 1
};

class ReadableStringTable_14270e220
{
public:
    bool SkipString(const BSStorage& aInput) const;

    void* spScrapPages;
    void* spEntries;
    StringIndexSize_14270e220 IndexSize;
};

// src: PC_PDB_2019 0x14270e220
bool ReadableStringTable_14270e220::SkipString(const BSStorage& aInput) const
{
    uint16_t smallIndex;
    uint32_t largeIndex;
    bool result = true;
    switch (IndexSize) {
    case SIS_SMALL:
        result = aInput.unk18(sizeof(smallIndex), &smallIndex) == 0;
        break;
    case SIS_LARGE:
        result = aInput.unk18(sizeof(largeIndex), &largeIndex) == 0;
        break;
    }
    return result;
}

}
}
}   // namespace f4m_14270e220

// @f4 0x14270e280
namespace f4m_14270e280 {
// src: PC_PDB_2019 0x14270e280
// Reads either a 16-bit or 32-bit unsigned integer from aInput according to IndexSize.

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual int32_t ReadBytes(uint32_t size, void* buffer) const;

    template <class T>
    int32_t Read(T& outVal) const
    {
        T temp;
        int32_t err = ReadBytes(sizeof(T), &temp);
        if (err == 0)
            outVal = temp;
        return err;
    }
};

namespace BSScript
{
    namespace Internal
    {
        enum StringIndexSize
        {
            kIndexSize16 = 0,
            kIndexSize32 = 1
        };

        class ReadableStringTable
        {
        public:
            uint64_t spScrapPages;
            uint64_t spEntries;
            StringIndexSize IndexSize;

        private:
            bool ReadSizedInt(const BSStorage& aInput, unsigned int& arValue) const;
        };

        bool ReadableStringTable::ReadSizedInt(const BSStorage& aInput, unsigned int& arValue) const
        {
            bool ok = true;
            switch (IndexSize)
            {
            case kIndexSize16:
            {
                uint16_t shortVal = 0;
                ok = (aInput.Read(shortVal) == 0);
                arValue = shortVal;
                break;
            }
            case kIndexSize32:
                ok = (aInput.Read(arValue) == 0);
                break;
            }
            return ok;
        }
    }
}
}   // namespace f4m_14270e280

// @f4 0x14270e310
namespace f4m_14270e310 {
extern "C" {
    void FUN_141b41ca0(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
};

TargetObject* FUN_14270e310(TargetObject* self) {
    self->unk_field_0 = 0;
    FUN_141b41ca0(&self->unk_field_1);
    return self;
}
}   // namespace f4m_14270e310

// @f4 0x14270e340
namespace f4m_14270e340 {
uint64_t FUN_141b42170(uint64_t);
uint64_t FUN_141b41d40(uint64_t, uint64_t);
void FUN_141b41fc0(uint64_t, uint64_t);
void FUN_141b41e60(uint64_t);

uint64_t * FUN_14270e340(uint64_t *argument1)

{
  int value1;
  uint64_t value2;
  uint8_t auStackX_8 [8];
  
  if (((char *)*argument1 != (char *)0x0) && (*(char *)*argument1 != '\0')) {
    value1 = (int)(FUN_141b42170((uint64_t)(argument1 + 1)));
    if (value1 == 0) {
      value2 = FUN_141b41d40((uint64_t)(auStackX_8),(uint64_t)(*argument1));
      FUN_141b41fc0((uint64_t)(argument1 + 1),(uint64_t)(value2));
      FUN_141b41e60((uint64_t)(auStackX_8));
    }
    return argument1 + 1;
  }
  return argument1 + 1;
}
}   // namespace f4m_14270e340

// @f4 0x14270e3b0
namespace f4m_14270e3b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* FUN_141b41d40(void*, void*);
void FUN_141b41ed0(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_14270e3b0(Object* apArg1, void* apArg2)
{
    apArg1->m0 = apArg2;
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b41ed0(&apArg1->m8, DAT_1458d4170);
}
}   // namespace f4m_14270e3b0

// @f4 0x14270e570
namespace f4m_14270e570 {
extern "C" MemoryManager DAT_1438cc980;

// The memory manager's one-time construction flag.  src: reasoned name
extern "C" uint32_t DAT_1438cce00;

// Builds the memory manager on first use.  src: traced callee
extern "C" void FUN_141b0f450(void* manager, void* once);

// Initialises the lazily created block.  src: traced callee
extern "C" void FUN_141b13830(void* block);

// Stores the new block in the slot, releasing the old one.  src: traced callee
extern "C" void FUN_142717f90(void** slot, void* value);

// The lazily created block.  src: reasoned name
struct LazyBlock {
    void* heap;        // 0x00
    void* field08;     // 0x08
    void* field10;     // 0x10
    void* field18;     // 0x18
    void* field20;     // 0x20
    void* field28;     // 0x28
    void* field30;     // 0x30
    uint32_t field38;  // 0x38
    uint32_t pad3c;    // 0x3c
};

// Returns the slot's block, creating it on first use.  src: reasoned name
void* LazySlot_Get(void** self)
{
    if (*self == NULL) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        LazyBlock* block = (LazyBlock*)DAT_1438cc980.Allocate(0x40, 0, false);
        if (block != NULL) {
            FUN_141b13830(block);

            block->field18 = NULL;
            block->field20 = NULL;
            block->field28 = NULL;
            block->field08 = NULL;
            block->field10 = &block->field08;
            block->field30 = NULL;
            block->field38 = 0;
        } else {
            block = NULL;
        }

        FUN_142717f90(self, block);
    }

    return *self;
}
}   // namespace f4m_14270e570

// @f4 0x14270e6f0
namespace f4m_14270e6f0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
};

Object* FUN_14270e6f0(Object* object, uint32_t value)
{
    memset(object, 0, 0x10);
    object->unknown010 = value;
    return object;
}
}   // namespace f4m_14270e6f0

// @f4 0x14270e840
namespace f4m_14270e840 {
// FUN_14270e840: releases the two owned objects: the first is torn down and returned to the
// small-block pool; the second is torn down and its block (whose header just before it names
// the owning allocator) is freed.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);
void FUN_141b14580(void* a_allocator, void* a_block);

struct PooledPart
{
    void FUN_1400390c0();
};

struct AllocatedPartBody
{
    void FUN_142708740();
};

struct AllocatedPart
{
    void* unk00;
    AllocatedPartBody body;
};

struct AllocatedPartHeader
{
    void* allocator;
    AllocatedPart part;
};

struct PartOwner
{
    void FUN_14270e840();

    PooledPart* pooled;
    AllocatedPart* allocated;
};

void PartOwner::FUN_14270e840()
{
    PooledPart* first = pooled;
    if (first) {
        first->FUN_1400390c0();
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, first, 0);
        pooled = 0;
    }
    AllocatedPart* second = allocated;
    if (second) {
        second->body.FUN_142708740();
        AllocatedPartHeader* header = reinterpret_cast<AllocatedPartHeader*>(reinterpret_cast<char*>(second) - 8);
        FUN_141b14580(header->allocator, header);
        allocated = 0;
    }
}
}   // namespace f4m_14270e840

// @f4 0x14270e8d0
namespace f4m_14270e8d0 {
class BSStorage;

namespace BSScript {
namespace Internal {

struct ScrapHeap;

// Scrap-heap allocator the arena pages come from.
struct BSTObjectArenaScrapAllocBase
{
    ScrapHeap* pScrapHeap;  // 00
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase
{
};

// Page-based arena of interned strings, 32 per page.
class BSTObjectArena
{
public:
    struct Page
    {
        BSFixedString buffer[32];  // 000
        Page* pNext;               // 100

        char* Begin() { return reinterpret_cast<char*>(buffer); }
        char* End() { return reinterpret_cast<char*>(&pNext); }
    };

    struct Iterator
    {
        BSFixedString* pCurrPos;  // 00
        Page* pCurrPage;          // 08

        Iterator() : pCurrPos(nullptr), pCurrPage(nullptr) {}
        Iterator(BSFixedString* a_pos, Page* a_page) : pCurrPos(a_pos), pCurrPage(a_page) {}

        bool operator!=(const Iterator& a_rhs) const { return pCurrPos != a_rhs.pCurrPos; }

        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= reinterpret_cast<BSFixedString*>(pCurrPage->End())) {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage != nullptr)
                    pCurrPos = reinterpret_cast<BSFixedString*>(pCurrPage->Begin());
            }
            return *this;
        }
    };

    // A position that left the current page is moved onto the next page.
    static char* NormalizePos(Page* pPage, char* pPos)
    {
        if (pPage != nullptr && pPos >= pPage->End()) {
            Page* pNext = pPage->pNext;
            if (pNext != nullptr)
                pPos = pNext->Begin();
        }
        return pPos;
    }

    // An empty arena has nothing to walk, so it yields the end position.
    Iterator Begin()
    {
        return pCurrHeadPos == pCurrAddPos
                   ? Iterator(reinterpret_cast<BSFixedString*>(NormalizePos(pCurr, pCurrAddPos)), nullptr)
                   : Iterator(pHead != nullptr ? reinterpret_cast<BSFixedString*>(pCurrHeadPos) : nullptr, pHead);
    }

    Iterator End()
    {
        return Iterator(reinterpret_cast<BSFixedString*>(NormalizePos(pCurr, pCurrAddPos)), nullptr);
    }

    ScrapHeap* scrapHeap;  // 00
    Page* pHead;           // 08
    Page** ppTail;         // 10
    Page* pCurr;           // 18
    Page* pAvail;          // 20
    char* pCurrAddPos;     // 28
    char* pCurrHeadPos;    // 30
    unsigned int Size;     // 38
};

// String table of the script VM that can be written to a save.
class WritableStringTable
{
public:
    bool Write(BSStorage& arOutput) const;

    BSTObjectArena* spStringTable;  // 00
    void* spStrReferenceMap;        // 08
    int IndexSize;                  // 10
};

}  // namespace Internal
}  // namespace BSScript

bool FUN_14270ec50(const BSScript::Internal::WritableStringTable* self, unsigned int index, BSStorage& arOutput);
int FUN_140479de0(BSStorage& arOutput, const char* str, bool isBinary);
const char* FUN_141b41fe0(const BSFixedString* str);

// src: PC_PDB_2019 0x14270e8d0
bool BSScript::Internal::WritableStringTable::Write(BSStorage& arOutput) const
{
    bool result = FUN_14270ec50(this, spStringTable->Size, arOutput);

    BSTObjectArena& arena = *spStringTable;
    for (BSTObjectArena::Iterator it = arena.Begin(), itEnd = arena.End(); it != itEnd && result; ++it) {
        result = FUN_140479de0(arOutput, FUN_141b41fe0(it.pCurrPos), true) == 0;
    }
    return result;
}
}   // namespace f4m_14270e8d0

// @f4 0x14270e9e0
namespace f4m_14270e9e0 {
struct BSFixedString { const char* pData; };
class BSStorage;

struct StringEntry {
    const char* key;
    unsigned int value;
    StringEntry* next;
};

struct StringRefMap {
    char pad0[0xc];
    unsigned int mask;
    char pad1[0x8];
    StringEntry* sentinel;
    char pad2[0x8];
    StringEntry* buckets;

    bool GetAt(const BSFixedString& k, unsigned int hash, unsigned int& out) const
    {
        StringEntry* found = 0;
        if (buckets) {
            StringEntry* e = &buckets[hash & (mask - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k.pData) { found = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        bool result = found != 0;
        if (result) {
            out = found->value;
        }
        return result;
    }
};

namespace BSScript { namespace Internal {
class WritableStringTable {
public:
    void* spStringTable;
    StringRefMap* spStrReferenceMap;
    unsigned int IndexSize;
    bool WriteString(BSStorage& arOutput, const BSFixedString& aString) const;

private:
    bool WriteSizedInt(unsigned int value, BSStorage& arOutput) const;
};
}}

void FUN_141b10830(unsigned int& out, unsigned long long data, unsigned int seed);

// src: PC_PDB_2019 0x14270e9e0
bool BSScript::Internal::WritableStringTable::WriteString(BSStorage& arOutput, const BSFixedString& aString) const
{
    StringRefMap* map = spStrReferenceMap;
    unsigned int index = 0;
    unsigned int hash;
    FUN_141b10830(hash, *(unsigned long long*)&aString, 0);
    bool ok = map->GetAt(aString, hash, index);
    if (ok) {
        ok = WriteSizedInt(index, arOutput);
    }
    return ok;
}
}   // namespace f4m_14270e9e0

// @f4 0x14270ea90
namespace f4m_14270ea90 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

extern "C" void FUN_141b0f450(char* pool, unsigned int* state);
extern "C" void* FUN_141b0efd0(char* pool, size_t size, unsigned int alignment, bool aligned);
extern "C" void FUN_141b13830(void* arena);
extern "C" void FUN_142717f20(void* owner, void* ptr);

struct BSTObjectArenaScrapAlloc
{
    void* heap;
};

struct BSTObjectArenaScrapAllocBase
{
    void* heap;
};

template <class T, class A, int N>
class BSTObjectArena : public BSTObjectArenaScrapAllocBase
{
public:
    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

namespace std {
template <class T> struct default_delete
{
    void operator()(T* p) const;
};
template <class T, class D> class unique_ptr
{
public:
    T* ptr;
    void reset(T* p);
};
}

namespace BSScript { namespace Internal {

class WritableStringTable
{
public:
    typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> Arena;

    std::unique_ptr<Arena, std::default_delete<Arena> > spStringTable;
    void* spStrReferenceMap;
    const void* IndexSize;

    Arena& GetStringTable();
};

// src: PC_PDB_2019 0x14270ea90
BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& WritableStringTable::GetStringTable()
{
    if (!spStringTable.ptr)
    {
        if (DAT_1438cce00 != 2u)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

        Arena* arena = static_cast<Arena*>(FUN_141b0efd0(DAT_1438cc980, 0x40u, 0u, false));
        if (arena)
        {
            FUN_141b13830(arena);
            arena->pCurr = 0;
            arena->pAvail = 0;
            arena->pCurrAddPos = 0;
            arena->pHead = 0;
            arena->ppTail = &arena->pHead;
            arena->pCurrHeadPos = 0;
            arena->Size = 0;
        }
        else
        {
            arena = 0;
        }
        FUN_142717f20(this, arena);
    }
    return *spStringTable.ptr;
}

} }
}   // namespace f4m_14270ea90

// @f4 0x14270eb40
namespace f4m_14270eb40 {
// src: PC_PDB_2019 0x14270eb40
// BSScript/BSScriptUtilities.cpp

extern char DAT_1438cc980[];          // the memory manager's storage (cbuffer)
extern unsigned int DAT_1438cce00;    // its initialisation fence (uiinitFence)

// src: PC_PDB_2019
class ScrapHeap
{
public:
    void* Allocate(size_t auiSize, size_t auiAlignment) throw();
    void Deallocate(void* apMemory) throw();
};

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    ScrapHeap* GetThreadScrapHeap() throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// src: PC_PDB_2019
class BSFixedString;
struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> class BSTScatterTableScrapAllocator;
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N> struct BSTScatterTableTraits;

template <class Key, class Value> class BSTScrapHashMap;

// src: PC_PDB_2019 (reduced: the layout of the scrap-heap table)
template <class Traits>
class BSTScatterTableBase
{
protected:
    ~BSTScatterTableBase() throw();

    uint32_t uiPad08;
    uint32_t uiCapacity;    // 0c
    uint32_t uiFree;        // 10
    uint32_t uiGood;        // 14
    void* pSentinel;        // 18
    ScrapHeap* pHeap;       // 20
    void* pEntries;         // 28

    template <class Key, class Value> friend class BSTScrapHashMap;
};

// src: PC_PDB_2019
template <class Key, class Value>
class BSTScrapHashMap
{
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;

    BSTScrapHashMap() throw();

    // scrap-heap blocks remember their heap in the 8 bytes before the object
    static __forceinline void* operator new(size_t auiSize) throw()
    {
        ScrapHeap* pHeap = MemoryManager::GetSingleton().GetThreadScrapHeap();
        ScrapHeap** ppBlock = (ScrapHeap**)pHeap->Allocate(auiSize + sizeof(ScrapHeap*), 8);
        if (ppBlock)
        {
            *ppBlock = pHeap;
            ++ppBlock;
        }
        return ppBlock;
    }

    static void operator delete(void* apMemory)
    {
        ScrapHeap** ppBlock = (ScrapHeap**)apMemory - 1;
        (*ppBlock)->Deallocate(ppBlock);
    }

    uint64_t uiPad00;
    Table table;            // 08
};

namespace BSScript
{
    namespace Internal
    {
        template <class T, class Alloc, unsigned int N> class BSTObjectArena;

        // src: PC_PDB_2019
        class WritableStringTable
        {
        public:
            BSTScrapHashMap<BSFixedString, unsigned int>& GetReferenceMap();

            void* spStringTable;   // 00 std::unique_ptr<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> >
            std::unique_ptr<BSTScrapHashMap<BSFixedString, unsigned int> > spStrReferenceMap;   // 08
        };

        BSTScrapHashMap<BSFixedString, unsigned int>& WritableStringTable::GetReferenceMap()
        {
            if (!spStrReferenceMap)
                spStrReferenceMap.reset(new BSTScrapHashMap<BSFixedString, unsigned int>());
            return *spStrReferenceMap;
        }
    }
}
}   // namespace f4m_14270eb40

// @f4 0x14270ec50
namespace f4m_14270ec50 {
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0,
    };

    // The buffer a streaming storage writes into (its write position at 0x10; name assumed).
    struct StreamBuffer
    {
        char cData00[0x10];
        char* pPos;   // 0x10
    };
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: its BSIntrusiveRefCounted base at 0x08, the stream buffer at 0x10)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual BSStorageDefs::ErrorCode WriteBytes(unsigned __int64 auiNumBytes, const void* apBuffer);   // slot 5 (name assumed)

    // Writes one value: straight into the stream buffer when streaming, else through the storage.
    template <class T>
    BSStorageDefs::ErrorCode WriteValue(const T& arValue)
    {
        BSStorageDefs::ErrorCode eError;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eError = PrepareStreamBuffer(sizeof(T));
            if (eError == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pPos) = arValue;
                pBuffer->pPos += sizeof(T);
            }
        }
        else
        {
            eError = WriteBytes(sizeof(T), &arValue);
        }
        return eError;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    unsigned int uiRefCount;                       // 0x08 (BSIntrusiveRefCounted)
    BSStorageDefs::StreamBuffer* upStreamBuffer;   // 0x10
    bool UseStreamBuffer;                          // 0x18
};

namespace BSScript
{
    namespace Internal
    {
        // How many bytes a string index takes (value names assumed).
        enum StringIndexSize
        {
            INDEX_SIZE_16 = 0,
            INDEX_SIZE_32 = 1,
        };

        // src: PC_PDB_2019 (WritableStringTable, 24 bytes: the index size at 0x10)
        class WritableStringTable
        {
        public:
        private:
            bool WriteSizedInt(unsigned int aValue, BSStorage& arOutput) const;

        public:
            void* spStringTable;               // 0x00
            void* spStrReferenceMap;           // 0x08
            const StringIndexSize IndexSize;   // 0x10
        };

        // Writes a string index in the table's index size.
        // src: PC_PDB_2019 0x14270ec50
        bool WritableStringTable::WriteSizedInt(unsigned int aValue, BSStorage& arOutput) const
        {
            bool bResult = true;
            switch (IndexSize)
            {
            case INDEX_SIZE_16:
            {
                const unsigned short usValue = static_cast<unsigned short>(aValue);
                bResult = arOutput.WriteValue(usValue) == BSStorageDefs::kSuccess;
                break;
            }
            case INDEX_SIZE_32:
            {
                const unsigned int uiValue = aValue;
                bResult = arOutput.WriteValue(uiValue) == BSStorageDefs::kSuccess;
                break;
            }
            }
            return bResult;
        }
    }
}
}   // namespace f4m_14270ec50

// @f4 0x14270ed40
namespace f4m_14270ed40 {
void* FUN_14270ed40(void** self) { *self = NULL; return self; }
}   // namespace f4m_14270ed40

// @f4 0x14270ed60
namespace f4m_14270ed60 {
struct Object_14270ed60 {
    char pad00[8];
    char list[8];  // 08
};
void FUN_1427170b0(void* item);
void FUN_142712a80(void* list, void (*visit)(void* item), bool flag);
void FUN_141b14580(void* heap, void* block);

// Deletes the held object: visits its list with FUN_1427170b0, frees its block (header 8 bytes before it), clears the holder.
void FUN_14270ed60(Object_14270ed60** holder)
{
    Object_14270ed60* object = *holder;
    if (object) {
        FUN_142712a80(object->list, FUN_1427170b0, true);
        char* block = reinterpret_cast<char*>(object) - 8;
        FUN_141b14580(*reinterpret_cast<void**>(block), block);
        *holder = 0;
    }
}
}   // namespace f4m_14270ed60

// @f4 0x14270edb0
namespace f4m_14270edb0 {
__int64 FUN_14270f340(__int64);
unsigned char FUN_14270f3e0(__int64, __int64, __int64, __int64, int);
unsigned char FUN_14270f660(__int64, __int64, __int64, __int64, int);
void FUN_1427175d0(__int64, int);

unsigned char FUN_14270edb0(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    __int64 v1008;
    
    unsigned int v1010;
    
    
    unsigned int v1013;
    __int64 v1014;
    
    
    unsigned int v1017;
    unsigned int v1022;
    __int64 v1031;
    int v_lh1;
    __int64 v1032;
    unsigned int v1033;
    
    unsigned int v1039;
    unsigned char v1048;
    
    __int64 v1054;
    unsigned int v1063;
    __int64 v1064;
    __int64 v1078;
    
    __int64 v1084;
    __int64 v1093;
    
    __int64 v1095;
    
    
    
    
    
    
    unsigned char v1126;
    v1008 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
    
    v1010 = (unsigned int)((unsigned int)0);
    
    
    v1013 = (unsigned int)(v1010 + (unsigned int)4);
    v1014 = (__int64)((__int64)&v_lh1);
    
    
    v1017 = (unsigned int)(v1010);
    v1022 = (int)((int (*)(__int64, int, __int64))(*(__int64*)((char*)(v1008) + 32)))((__int64)(a1), (int)((int)(v1013)), (__int64)(v1014));
    if (v1022 == (unsigned int)0) {
        v1031 = (__int64)(*(__int64*)((char*)(a1)));
        v1010 = (unsigned int)(v_lh1);
        v1032 = (__int64)((__int64)&v_lh1);
        v1033 = (unsigned int)((int)4);
        
        v1039 = (int)((int (*)(__int64, int, __int64))(*(__int64*)((char*)(v1031) + 32)))((__int64)(a1), (int)((int)(v1033)), (__int64)(v1032));
        if (v1039 == (unsigned int)0) {
            v1017 = (unsigned int)(v_lh1);
            v1048 = (unsigned char)((unsigned char)1);
            goto L14270ee12;
        }
    }
    v1048 = (unsigned char)((unsigned char)0);
    L14270ee12:;
    
    v1054 = (__int64)FUN_14270f340((__int64)(a0));
    v1063 = (unsigned int)(v1017 + v1010);
    v1064 = (__int64)(v1054 + (__int64)8);
    FUN_1427175d0((__int64)(v1064), (int)((int)(v1063)));
    v1078 = (__int64)(*(__int64*)((char*)(a2)));
    
    v1084 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1078) + 168)))((__int64)(a2));
    v1093 = (__int64)(v1084);
    if (v1048 != (unsigned char)0) {
        
        v1095 = (__int64)(v1084);
        
        
        v1084 = (unsigned char)FUN_14270f3e0((__int64)(a0), (__int64)(a1), (__int64)(v1095), (__int64)(a3), (int)((int)(v1010)));
        if ((unsigned char)(v1084) != (unsigned char)0) {
            
            
            
            
            v1084 = (unsigned char)FUN_14270f660((__int64)(a0), (__int64)(a1), (__int64)(v1093), (__int64)(a3), (int)((int)(v1017)));
            if ((unsigned char)(v1084) != (unsigned char)0) {
                v1126 = (unsigned char)((unsigned char)1);
                goto L14270ee72;
            }
        }
    }
    v1126 = (unsigned char)((unsigned char)0);
    L14270ee72:;
    return (unsigned char)(v1126);
}
}   // namespace f4m_14270edb0

// @f4 0x14270ee90
namespace f4m_14270ee90 {
struct Object_14270ee90 {
    char pad00[8];
    char list[8];  // 08
};
void FUN_1427170b0(void* item);
void FUN_142712a80(void* list, void (*visit)(void* item), bool flag);
void FUN_141b14580(void* heap, void* block);

// Deletes the held object: visits its list with FUN_1427170b0, frees its block (header 8 bytes before it), clears the holder.
void FUN_14270ee90(Object_14270ee90** holder)
{
    Object_14270ee90* object = *holder;
    if (object) {
        FUN_142712a80(object->list, FUN_1427170b0, true);
        char* block = reinterpret_cast<char*>(object) - 8;
        FUN_141b14580(*reinterpret_cast<void**>(block), block);
        *holder = 0;
    }
}
}   // namespace f4m_14270ee90
