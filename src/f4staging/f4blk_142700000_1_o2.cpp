// src/f4staging/f4blk_142700000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <intrin.h>
#include <stddef.h>

// @f4 0x1427010b0
namespace f4m_1427010b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1427010b0(void* apArg1, int apArg2)
{
    FUN_141b41e60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427010b0

// @f4 0x142701110
namespace f4m_142701110 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1426fe570(void*, int);
void FUN_141b41e60(void*);

void* FUN_142701110(void* apArg1, int apArg2)
{
    FUN_1426fe570((char*)apArg1 + 8, apArg2);
    FUN_141b41e60(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142701110

// @f4 0x142701180
namespace f4m_142701180 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1426fe570(void*, int);
void FUN_141b41e60(void*);

void* FUN_142701180(void* apArg1, int apArg2)
{
    FUN_1426fe570((char*)apArg1 + 8, apArg2);
    FUN_141b41e60(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142701180

// @f4 0x1427012b0
namespace f4m_1427012b0 {
struct BSScript_BoundScript_PropertySetting;  // BSScript::BoundScript::PropertySetting
class ScrapHeap;

// BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>
struct BSScript_BoundScript_PropertySettingArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_BoundScript_PropertySettingArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSScript::BoundScript::PropertySetting) */);
}
}   // namespace f4m_1427012b0

// @f4 0x1427012f0
namespace f4m_1427012f0 {
class BSFixedString
{
public:
    ~BSFixedString();
    uint8_t unknown000[8];
};

struct Entry
{
    BSFixedString name;
    uint64_t value;
};

struct Source
{
    BSFixedString names[6];
    uint64_t values[1];
};

void FUN_1427012f0(Entry* entry, Source* source, uint32_t index)
{
    entry->name.~BSFixedString();
    const size_t size = sizeof(BSFixedString);
    memcpy_s(&entry->name, size, &source->names[index], size);
    entry->value = source->values[index + 1];
}
}   // namespace f4m_1427012f0

// @f4 0x142701380
namespace f4m_142701380 {
// src: Bethesda's BSFixedString (destructor is an import)
class BSFixedString
{
public:
    ~BSFixedString();
    void* data;
};

struct FUN_142701380_Value
{
    void FUN_1426fe570(); // destructor
    uint8_t data[0x18];
};

// A named value (32 bytes).
struct FUN_142701380_Entry
{
    BSFixedString       name;  // 0x00
    FUN_142701380_Value value; // 0x08
};

// Reasoned: a BSTArray of named values.
struct FUN_142701380_Array
{
    void FUN_141b114b0(); // frees the storage
    void FUN_142701380(bool freeMemory);

    uint64_t             unk00;
    FUN_142701380_Entry* data;     // 0x08
    uint32_t             capacity; // 0x10
    uint32_t             unk14;
    uint32_t             size;     // 0x18
};

// Destroys the entries; frees the storage too when asked.
void FUN_142701380_Array::FUN_142701380(bool freeMemory)
{
    FUN_142701380_Entry* entry = data;
    if (entry)
    {
        if (size)
        {
            uint64_t remaining = size;
            do
            {
                entry->value.FUN_1426fe570();
                entry->name.~BSFixedString();
                ++entry;
            } while (--remaining);
        }
        if (freeMemory)
            FUN_141b114b0();
        size = 0;
    }
}
}   // namespace f4m_142701380

// @f4 0x142701420
namespace f4m_142701420 {
class BSFixedString;

// A scrap-set entry container.  src: PC_PDB_2019
template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        char m_pad000[0x20];
    };
};

// A scrap-arena allocator base.  src: PC_PDB_2019
struct BSTObjectArenaScrapAlloc
{
public:
    void Deallocate(void* apMemory) const;
    char m_pad000[8];
};

// The B-tree policy of a scrap set.  src: PC_PDB_2019
template <class Key, class Value, class Entry, class Alloc, int N, int M>
class BSTBTreePolicy : public Alloc
{
public:
    struct Node
    {
        char m_pad000[0x30];
        Node* m_pNext;   // 0x30
    };

    struct NoOpFunctor
    {
    };

    uint32_t uiActiveEntry;      // 0x08
    uint32_t uiAllocatedSize;    // 0x0c
    Node* pRoot;                 // 0x10
    Node* pAvailNodes;           // 0x18

    template <class F>
    void ClearNode(Node** appNode, F& aFunctor, bool abFreeMemory);

    void ClearImpl(bool abFreeMemory);
};

typedef BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry,
                       BSTObjectArenaScrapAlloc, 128, 0> Policy;

extern "C" void FUN_1426ffef0(void* apThis, void** appNode, void* apFunctor, bool abFreeMemory);
extern "C" void FUN_141b138c0(const void* apThis, void* apMemory);

// src: PC_PDB_2019 0x142701420
template <class Key, class Value, class Entry, class Alloc, int N, int M>
void BSTBTreePolicy<Key, Value, Entry, Alloc, N, M>::ClearImpl(bool abFreeMemory)
{
    NoOpFunctor kFunctor;
    FUN_1426ffef0(this, (void**)&pRoot, &kFunctor, abFreeMemory);

    if (abFreeMemory)
    {
        Node* pNode = pAvailNodes;
        while (pNode != NULL)
        {
            Node* pCur = pNode;
            pNode = pCur->m_pNext;
            FUN_141b138c0(this, pCur);
        }
    }
    uiActiveEntry = 0;
}

template void Policy::ClearImpl(bool abFreeMemory);
}   // namespace f4m_142701420

// @f4 0x142701490
namespace f4m_142701490 {
void FUN_141b138c0(void);

void FUN_142701490(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        FUN_141b138c0();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_142701490

// @f4 0x1427014d0
namespace f4m_1427014d0 {
class BSFixedString { const void* entry; };

namespace BSScript {
    class BoundScript {
    public:
        struct PropertySetting {
            BSFixedString name;
            struct Value {
                unsigned short type;
                unsigned char payload[22];
            } value;
        };
    };
}

class ScrapHeap;
extern void FUN_1426fe570(BSScript::BoundScript::PropertySetting::Value* value);
extern void FUN_141b41e60(BSFixedString* string);

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>
    : public BSScrapArrayAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1427014d0
void BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSScript::BoundScript::PropertySetting Element;
    Element* first = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        FUN_1426fe570(&first[i].value);
        FUN_141b41e60(&first[i].name);
    }
}
}   // namespace f4m_1427014d0

// @f4 0x142701550
namespace f4m_142701550 {
uint64_t FUN_141b41ed0(uint64_t, uint64_t);
uint64_t FUN_1426fe570(uint64_t);
uint64_t FUN_1426fd360(uint64_t, uint64_t);

void FUN_142701550(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return;
    }
    FUN_141b41ed0(arg3, value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    if ((value3 + 8) == arg4) {
        return;
    }
    FUN_1426fe570(arg4);
    if (arg4 == 0) {
        return;
    }
    FUN_1426fd360(arg4, (value3 + 8));
    return;
}
}   // namespace f4m_142701550

// @f4 0x1427015a0
namespace f4m_1427015a0 {
uint64_t FUN_141b41ed0(uint64_t, uint64_t);
uint64_t FUN_1426fe570(uint64_t);
uint64_t FUN_1426fd360(uint64_t, uint64_t);

void FUN_1427015a0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return;
    }
    FUN_141b41ed0(arg3, value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    if ((value3 + 8) == arg4) {
        return;
    }
    FUN_1426fe570(arg4);
    if (arg4 == 0) {
        return;
    }
    FUN_1426fd360(arg4, (value3 + 8));
    return;
}
}   // namespace f4m_1427015a0

// @f4 0x1427015f0
namespace f4m_1427015f0 {
// FUN_1427015f0: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 32-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1427015f0 {
    void FUN_1427015f0(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_1427015f0::FUN_1427015f0(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 32);
}
}   // namespace f4m_1427015f0

// @f4 0x142701630
namespace f4m_142701630 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void FUN_142701630(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_142701630

// @f4 0x1427016b0
namespace f4m_1427016b0 {
extern void* FUN_141b138a0(void* pool, uint32_t size);

void* FUN_1427016b0(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(FUN_141b138a0(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_1427016b0

// @f4 0x142701790
namespace f4m_142701790 {
struct Heap;
struct Entry
{
    uint64_t key;
    uint64_t value;
    uint64_t hash;
    uint64_t state;
    Entry* next;
};

struct HashTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t available;
    uint32_t freeHint;
    Entry* sentinel;
    Heap* heap;
    Entry* entries;
};

void* FUN_141b13f70(Heap* heap, size_t bytes, uint32_t alignment);

void FUN_142701790(HashTable* table, uint32_t requestedCapacity)
{
    if (requestedCapacity == 0)
        return;
    if (table->entries == 0 && table->capacity == 0)
    {
        uint32_t capacity = 1;
        uint32_t steps = 31;
        while (capacity < requestedCapacity && steps--)
            capacity *= 2;

        table->entries = static_cast<Entry*>(FUN_141b13f70(table->heap, sizeof(Entry) * capacity, 16));
        if (table->entries)
        {
            table->capacity = capacity;
            table->available = capacity;
            table->freeHint = capacity;
            Entry* entry = table->entries;
            for (; capacity != 0; --capacity, ++entry)
                entry->next = 0;
        }
    }
}
}   // namespace f4m_142701790

// @f4 0x142701850
namespace f4m_142701850 {
// FUN_142701850: inserts a key and its value into a block-based map: when the map has no root block yet, one is taken
// from the spare chain or allocated (FUN_141b138a0, 0x80 bytes, counting 6 more units), emptied and made the root;
// then FUN_142700560 inserts from the root. The map and its blocks are private stand-ins in own words.

struct MapBlock
{
    uint8_t unknown000[0x30];
    MapBlock* next;
    uint8_t unknown038[0x30];
    uint32_t count;
    uint8_t unknown06c[0x14];
};

struct InsertResult;

struct BlockMap
{
    void FUN_142701850(void* key, void* value);
    MapBlock* FUN_141b138a0(uint32_t size);   // allocates a block
    void FUN_142700560(MapBlock** root, void* key, void* value, InsertResult** result, bool replace);

    uint8_t unknown000[0xc];
    int32_t units;
    MapBlock* root;
    MapBlock* spare;
};

void BlockMap::FUN_142701850(void* key, void* value)
{
    if (!root)
    {
        MapBlock* block = spare;
        if (block)
        {
            spare = block->next;
        }
        else
        {
            block = FUN_141b138a0(sizeof(MapBlock));
            units += 6;
        }
        block->count = 0;
        root = block;
        block->next = 0;
    }
    InsertResult* result;
    FUN_142700560(&root, key, value, &result, false);
}
}   // namespace f4m_142701850

// @f4 0x1427018e0
namespace f4m_1427018e0 {
void FUN_141b41d70(uint64_t, uint64_t);

void FUN_1427018e0(int64_t argument1,uint32_t argument2,int64_t argument3)

{
  int64_t value1;
  
  value1 = argument1 + (uint64_t)argument2 * 8;
  if (value1 != 0) {
    FUN_141b41d70((uint64_t)(value1),(uint64_t)(argument3));
  }
  *(uint64_t *)(argument1 + 0x30 + (uint64_t)(argument2 + 1) * 8) = *(uint64_t *)(argument3 + 8);
  return;
}
}   // namespace f4m_1427018e0

// @f4 0x142701960
namespace f4m_142701960 {
// Shifts the slots above index up by one in both 64-bit arrays.
void FUN_142701960(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_142701960

// @f4 0x142701ac0
namespace f4m_142701ac0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142d92328[];
}

void FUN_142701ac0(void* self)
{
    *(void**)self = DAT_142d92328;
}
}   // namespace f4m_142701ac0

// @f4 0x142701ae0
namespace f4m_142701ae0 {
namespace BSScript {
class IStackCallbackFunctor;

// src: RTTI and the Fallout 4 modding community scripting interface
bool CanSave(const IStackCallbackFunctor*)
{
    return false;
}
}
}   // namespace f4m_142701ae0

// @f4 0x142701af0
namespace f4m_142701af0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142d92368[];
}

void FUN_142701af0(void* self)
{
    *(void**)self = DAT_142d92368;
}
}   // namespace f4m_142701af0

// @f4 0x142701b10
namespace f4m_142701b10 {
void FUN_142bd23c0();

namespace BSScript
{
class Variable;
extern Variable DAT_145a69250;
extern unsigned int DAT_145a69260;

class IFunction;
class ObjectTypeInfo;
struct IMemoryPagePolicy;
class IProfilePolicy;
class Stack;

// src: reasoned names for the tagged script type
class TypeInfo
{
public:
    TypeInfo() : complexType(nullptr) { SetNone(); }

    void ClearComplexType() { complexType = nullptr; }
    void SetNone() { rawType = None; }

private:
    enum RawType { None };

    union {
        void* complexType;
        RawType rawType;
    };
};

// src: PC_PDB_2019 0x140c04000
class Variable
{
public:
    Variable() : type(), data(0) {}
    ~Variable();

    static const Variable& QNoneValue()
    {
        unsigned int initialized = DAT_145a69260;
        if ((initialized & 1) == 0) {
            initialized |= 1;
            DAT_145a69250.type.ClearComplexType();
            void (*destroyNone)() = FUN_142bd23c0;
            DAT_145a69250.type.SetNone();
            DAT_145a69250.data = 0;
            DAT_145a69260 = initialized;
            atexit(destroyNone);
        }
        return DAT_145a69250;
    }

    Variable& operator=(const Variable& other)
    {
        Assign(other);
        return *this;
    }

private:
    void Assign(const Variable& other) throw();

    TypeInfo type;
    uint64_t data;
};

// src: PC_PDB_2019 0x142701b10
class StackFrame
{
    friend class Stack;

    StackFrame(Stack& arkParent, unsigned int auiSize);

    Stack& rkParent;
    StackFrame* pPreviousFrame;
    IFunction* pOwningFunction;
    ObjectTypeInfo* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

// src: PC_PDB_2019 0x14271d880
class MemoryPage
{
public:
    bool Contains(const StackFrame* frame) const
    {
        const char* address = reinterpret_cast<const char*>(frame);
        return address >= data && address < data + size;
    }

    unsigned int size;
    char data[1];
};

// src: PC_PDB_2019 0x142704000
class Stack
{
public:
    unsigned int GetPageForFrame(const StackFrame* frame) const
    {
        const unsigned int pageCount = kPages.size;
        bool found = false;
        unsigned int pageIndex = 0;
        while (pageIndex < pageCount && !found) {
            if (kPages[pageIndex].page->Contains(frame)) {
                found = true;
            } else {
                found = false;
                ++pageIndex;
            }
        }
        return pageIndex;
    }

private:
    friend class StackFrame;

    // src: reasoned names for the page and unused bytes at its end
    struct MemoryPageData
    {
        MemoryPage* page;
        unsigned int unusedBytes;
    };

    // src: reasoned names for small-array storage
    struct PageAllocator
    {
        unsigned int capacity : 31;
        unsigned int usesInlineStorage : 1;
        union {
            MemoryPageData* heap;
            MemoryPageData local[3];
        };

        const MemoryPageData& operator[](unsigned int index) const
        {
            return GetData()[index];
        }

        const MemoryPageData* GetData() const
        {
            if (usesInlineStorage) {
                return local;
            }
            return heap;
        }
    };

    struct PageArray : PageAllocator, BSTArrayBase
    {};

    unsigned int refCount;
    IMemoryPagePolicy& rkPolicy;
    IProfilePolicy* pProfilePolicy;
    PageArray kPages;
};

// src: PC_PDB_2019 0x142701b10
StackFrame::StackFrame(Stack& arkParent, unsigned int auiSize)
    : rkParent(arkParent),
      pPreviousFrame(nullptr),
      pOwningFunction(nullptr),
      pOwningObjectType(nullptr),
      uiIP(0),
      kSelf(),
      uiSize(auiSize),
      bInstructionsValid(true)
{
    unsigned int pageIndex = arkParent.GetPageForFrame(this);
    unsigned int index = 0;
    if (auiSize != 0) {
        do {
            const Variable& none = Variable::QNoneValue();
            Stack& parent = rkParent;
            unsigned int variablePage = pageIndex;
            if (variablePage >= parent.kPages.size ||
                !parent.kPages[variablePage].page->Contains(this)) {
                variablePage = parent.GetPageForFrame(this);
            }

            const char* pageMemory = parent.kPages[variablePage].page->data;
            const char* variables = reinterpret_cast<const char*>(this + 1);
            unsigned int variableOffset = index * static_cast<unsigned int>(sizeof(Variable));
            unsigned int offset = variableOffset + static_cast<unsigned int>(variables - pageMemory);
            while (offset + sizeof(Variable) > parent.kPages[variablePage].page->size) {
                const unsigned int pageSize = parent.kPages[variablePage].page->size;
                offset += parent.kPages[variablePage].unusedBytes - pageSize;
                ++variablePage;
            }
            *reinterpret_cast<Variable*>(parent.kPages[variablePage].page->data + offset) = none;
            ++index;
        } while (index < uiSize);
    }
}
}
}   // namespace f4m_142701b10

// @f4 0x142701d60
namespace f4m_142701d60 {
struct ScriptFrame;
struct ScriptBinding {
  virtual ~ScriptBinding();
  long references;
};

struct ScriptName;
struct ScriptTypeInfo;
struct FrameFunction : ScriptBinding {
  virtual const ScriptName &GetName() const = 0;
  virtual const ScriptName &GetObjectTypeName() const = 0;
  virtual const ScriptName &GetStateName() const = 0;
  virtual ScriptTypeInfo GetReturnType() const = 0;
  virtual unsigned GetParamCount() const = 0;
  virtual void GetParam(unsigned index, ScriptName &name,
                        ScriptTypeInfo &type) const = 0;
  virtual unsigned GetStackFrameSize() const = 0;
  virtual bool GetIsNative() const = 0;
  virtual bool GetIsStatic() const = 0;
  virtual bool GetIsEmpty() const = 0;
  virtual unsigned GetFunctionType() const = 0;
  virtual unsigned GetUserFlags() const = 0;
  virtual const ScriptName &GetDocString() const = 0;
  virtual void InsertLocals(ScriptFrame &frame) const = 0;
};

template <class T> struct ScriptPtr {
  T *object;
  void assign(T *next) {
    T *old = object;
    if (next != old) {
      if (next)
        _InterlockedIncrement(&next->references);
      object = next;
      if (old && !_InterlockedDecrement(&old->references))
        delete old;
    }
  }
};

struct ScriptValue {
  unsigned long long type, data;
};
extern void FUN_1426f0fb0(ScriptValue &dst, const ScriptValue &src);

struct StackPage {
  unsigned size;
  char *begin() { return reinterpret_cast<char *>(this + 1); }
  bool contains(char *address) {
    return address >= begin() && address < begin() + size;
  }
};
struct PageEntry {
  StackPage *page;
  unsigned availableBytes;
};
struct ScriptStack {
  long references;
  void *memoryPagePolicy;
  void *profilePolicy;
  struct PageList {
    unsigned capacity;
    union {
      PageEntry *heap;
      PageEntry local[3];
    } pages;
    unsigned count;
    PageEntry &page(unsigned i) {
      return (capacity >> 31 ? pages.local : pages.heap)[i];
    }
  } list;
  PageEntry &page(unsigned i) { return list.page(i); }
  unsigned find(char *address) {
    unsigned i = 0;
    bool found = false;
    while (i < list.count && !found) {
      found = page(i).page->contains(address);
      if (!found)
        ++i;
    }
    return i;
  }
};
struct ScriptFrame {
  ScriptStack *stack;
  ScriptFrame *previous;
  ScriptPtr<FrameFunction> function;
  ScriptPtr<ScriptBinding> owner;
  unsigned instructionPointer;
  ScriptValue self;
  unsigned variableCount;
  bool instructionsValid;
};
struct FrameArgs {
  void *allocator;
  ScriptValue *values;
  unsigned long long capacity;
  unsigned count;
};

bool FUN_142701d60(ScriptFrame &frame, const ScriptPtr<FrameFunction> &fn,
                   const ScriptPtr<ScriptBinding> &owner,
                   const ScriptValue &self, const FrameArgs &args) {
  frame.function.assign(fn.object);
  frame.owner.assign(owner.object);
  FUN_1426f0fb0(frame.self, self);
  bool success = true;
  unsigned hint = frame.stack->find(reinterpret_cast<char *>(&frame));
  for (unsigned i = 0; success && i < args.count; ++i) {
    success = i < frame.variableCount;
    if (success) {
      ScriptStack *stack = frame.stack;
      char *address = reinterpret_cast<char *>(&frame);
      unsigned page = hint;
      if (!(page < stack->list.count &&
            stack->page(page).page->contains(address)))
        page = stack->find(address);
      unsigned offset =
          static_cast<unsigned>(
              address - reinterpret_cast<char *>(stack->page(page).page)) +
          (sizeof(ScriptFrame) - sizeof(StackPage)) +
          i * static_cast<unsigned>(sizeof(ScriptValue));
      while (offset + sizeof(ScriptValue) > stack->page(page).page->size) {
        unsigned size = stack->page(page).page->size;
        unsigned available = stack->page(page).availableBytes;
        offset += available - size;
        ++page;
      }
      ScriptValue &dst = *reinterpret_cast<ScriptValue *>(
          stack->page(page).page->begin() + offset);
      FUN_1426f0fb0(dst, args.values[i]);
    }
  }
  if (success)
    fn.object->InsertLocals(frame);
  return success;
}
}   // namespace f4m_142701d60
