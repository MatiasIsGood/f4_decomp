// src/f4staging/f4blk_140bd0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <new>

// @f4 0x140bd2030
namespace f4m_140bd2030 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140bd2030(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140bd2030

// @f4 0x140bd2090
namespace f4m_140bd2090 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_140bd2090(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140bd2090

// @f4 0x140bd2100
namespace f4m_140bd2100 {
extern void* DAT_143731b58;
extern void* DAT_143731b70;

void FUN_1401b2e60(void*, void*);
uint8_t FUN_1401b3030(void*, void*);

bool FUN_140bd2100(void* object)
{
    if (FUN_1401b3030(object, DAT_143731b70) != 0) {
        FUN_1401b2e60(object, DAT_143731b58);
        return true;
    }
    return false;
}
}   // namespace f4m_140bd2100

// @f4 0x140bd2140
namespace f4m_140bd2140 {
struct BGSTerminal;  // BGSTerminal

// BSTArray<BGSTerminal*, BSTArrayHeapAllocator>
struct BGSTerminalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSTerminalPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140bd2140

// @f4 0x140bd2170
namespace f4m_140bd2170 {
struct TerminalMenu_ListItem;  // TerminalMenu::ListItem

// BSTArray<TerminalMenu::ListItem, BSTArrayHeapAllocator>
struct TerminalMenu_ListItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TerminalMenu_ListItemArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140bd2170

// @f4 0x140bd21a0
namespace f4m_140bd21a0 {
extern "C" void FUN_141b427e0(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_140bd21a0(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_141b427e0(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140bd21a0

// @f4 0x140bd2210
namespace f4m_140bd2210 {
extern "C" void FUN_141b427e0(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_140bd2210(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_141b427e0(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140bd2210

// @f4 0x140bd2280
namespace f4m_140bd2280 {
void FUN_141b427e0(uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_140bd2280(int64_t *argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  uint64_t value3;
  int64_t *value4;
  
  if (*argument1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value4 = (int64_t *)(*argument1 + 8);
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *value4;
        if (value1 != 0) {
          if (*(uint32_t *)(value4 + 2) != 0) {
            value3 = (uint64_t)*(uint32_t *)(value4 + 2);
            do {
              FUN_141b427e0((uint64_t)(value1));
              value1 = value1 + 8;
              value3 = value3 - 1;
            } while (value3 != 0);
          }
          FUN_141b111f0((uint64_t)(value4));
          *(uint32_t *)(value4 + 2) = 0;
        }
        FUN_141b10fc0((uint64_t)(value4 + 2));
        FUN_141b11250((uint64_t)(value4));
        value4 = value4 + 4;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b111f0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_140bd2280

// @f4 0x140bd2340
namespace f4m_140bd2340 {
extern "C" void FUN_141b427e0(void* item);
extern "C" void FUN_141b138c0(void* q, void* page);

struct Item_140bd2340 {
    uint64_t val;

    ~Item_140bd2340() {
        FUN_141b427e0(this);
    }
};

struct Page_140bd2340 {
    Item_140bd2340 items[32];
    Page_140bd2340* next;
};

struct ChunkQueue_140bd2340 {
    uint64_t unk00;
    Page_140bd2340* head;
    Page_140bd2340** tailNext;
    Page_140bd2340* tail;
    Page_140bd2340* freeList;
    Item_140bd2340* headPtr;
    Item_140bd2340* curItem;
    uint32_t count;

    void PopFrontPage(Page_140bd2340* cur, Page_140bd2340* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_140bd2340::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_140bd2340();
        Page_140bd2340* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_140bd2340* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_140bd2340

// @f4 0x140bd2490
namespace f4m_140bd2490 {
extern "C" void FUN_141b427e0(void* self);
extern "C" void FUN_140bd3040(void* self, uint8_t flag);

struct FUN_140bd2490_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" void FUN_140bd2490(FUN_140bd2490_Struct* self, uint8_t flag)
{
    FUN_141b427e0((void*)self->unk30);
    uint64_t limit = self->unk08 + 0x100;
    self->unk30 += 8;
    if (self->unk30 >= limit) {
        FUN_140bd3040(self, flag);
    }
    --self->unk38;
}
}   // namespace f4m_140bd2490

// @f4 0x140bd2540
#pragma push_macro("TerminalRunResultsCallback_140bd2540")
namespace f4m_140bd2540 {
// addr: 0x140bd2540
// src: Fallout REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::Create (PC_PDB_2019 0x140bd2540)

#define TerminalRunResultsCallback_140bd2540 TerminalRunResultsCallback

extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSIntrusiveRefCounted_140bd2540 {
public:
    BSIntrusiveRefCounted_140bd2540() : m_uiRefCount(0) // starts unreferenced
    {
    }
    uint32_t m_uiRefCount;
};

class IEventCallback_140bd2540 : public BSIntrusiveRefCounted_140bd2540 {
public:
    virtual ~IEventCallback_140bd2540();
};

class BSTSmartPointer_140bd2540 {
public:
    BSTSmartPointer_140bd2540(IEventCallback_140bd2540* p) : pPtr(p) // takes a reference
    {
        if (pPtr)
            _InterlockedIncrement((long*)&pPtr->m_uiRefCount);
    }
    ~BSTSmartPointer_140bd2540()
    {
        if (pPtr && _InterlockedDecrement((long*)&pPtr->m_uiRefCount) == 0)
            delete pPtr;
    }
    BSTSmartPointer_140bd2540& operator=(IEventCallback_140bd2540* p)
    {
        BSTSmartPointer_140bd2540 temp(p);
        if (pPtr != temp.pPtr)
        {
            IEventCallback_140bd2540* old = pPtr;
            pPtr = temp.pPtr;
            temp.pPtr = old;
        }
        return *this;
    }
    IEventCallback_140bd2540* pPtr;
};

class TerminalRunResultsCallback_140bd2540 : public IEventCallback_140bd2540 {
public:
    TerminalRunResultsCallback_140bd2540() : field10(0xFFFFFFFF), field18(0) // no handle, no data
    {
    }
    virtual ~TerminalRunResultsCallback_140bd2540();

    static void* operator new(size_t size) // from the game heap
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void*) // never reached here
    {
    }

    uint32_t field10;
    void* field18;
};

void FUN_140bd2540(void* self, BSTSmartPointer_140bd2540& apNewObj)
{
    apNewObj = new TerminalRunResultsCallback_140bd2540();
}
}   // namespace f4m_140bd2540
#pragma pop_macro("TerminalRunResultsCallback_140bd2540")

// @f4 0x140bd26f0
namespace f4m_140bd26f0 {
class TESBoundObject {};
class BGSTerminal : public TESBoundObject {};

struct OBJ_REFR
{
    char pad00[0x20];
    TESBoundObject* pObjectReference;
};

class TESObjectREFR
{
public:
    char pad00[0xc0];
    OBJ_REFR data;
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class BGSNote
{
public:
    BGSTerminal* GetNoteTerminal() const;
};

class PlayerCharacter
{
public:
    char pad00[0xa40];
    BGSNote* playingHolotape;
};

extern NiPointer<TESObjectREFR> DAT_145a68e40;
extern BGSTerminal* DAT_145a68d48;
extern PlayerCharacter* DAT_145aa4388;
extern BGSTerminal* DAT_145a68c38;

namespace TerminalMenuUtils
{
    inline BGSTerminal* GetTopLevel()
    {
        BGSTerminal* top = nullptr;
        if (DAT_145a68e40)
            top = static_cast<BGSTerminal*>(DAT_145a68e40->data.pObjectReference);
        else if (DAT_145a68d48)
            top = DAT_145a68d48;
        else if (DAT_145aa4388->playingHolotape)
            top = DAT_145aa4388->playingHolotape->GetNoteTerminal();
        return top;
    }

    // src: PC_PDB_2019 0x140bd26f0
    bool CurrentlyAtTopLevel()
    {
        return DAT_145a68c38 == GetTopLevel();
    }
}
}   // namespace f4m_140bd26f0

// @f4 0x140bd2770
namespace f4m_140bd2770 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140bd2770(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140bd2770

// @f4 0x140bd27f0
namespace f4m_140bd27f0 {
void FUN_141b427e0(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void FUN_140bd27f0(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_141b427e0(entry);
        ++entry;
    }
}
}   // namespace f4m_140bd27f0

// @f4 0x140bd2830
namespace f4m_140bd2830 {
class BSFixedStringCS;
extern void FUN_141b427e0(BSFixedStringCS* string);

class BSFixedStringCS {
    const char* text;
public:
    ~BSFixedStringCS() { FUN_141b427e0(this); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x140bd2830
void BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    BSFixedStringCS* first = static_cast<BSFixedStringCS*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~BSFixedStringCS();
}
}   // namespace f4m_140bd2830

// @f4 0x140bd2870
namespace f4m_140bd2870 {
class BSFixedStringCS;
extern void FUN_141b427e0(BSFixedStringCS*);
extern void FUN_141b10fc0(BSTArrayBase*);
extern void FUN_141b11250(BSTArrayHeapAllocator*);

class BSFixedStringCS {
    const char* data;
public:
    ~BSFixedStringCS() { FUN_141b427e0(this); }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

class HackingGame {
public:
    class WordBucket {
        unsigned __int64 uiID;
        BSTArray<BSFixedStringCS, BSTArrayHeapAllocator> DataA;
    };
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x140bd2870
void BSTArray<T, Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    T* item = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~T();
}

template void BSTArray<HackingGame::WordBucket, BSTArrayHeapAllocator>::DestructItems(unsigned, unsigned);
}   // namespace f4m_140bd2870

// @f4 0x140bd2970
namespace f4m_140bd2970 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140bd2970(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140bd2970(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140bd2970

// @f4 0x140bd29d0
namespace f4m_140bd29d0 {
extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool FUN_140bd29d0(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_140bd29d0

// @f4 0x140bd2a80
namespace f4m_140bd2a80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140bd2a80(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140bd2a80

// @f4 0x140bd2a90
namespace f4m_140bd2a90 {
void FUN_1420a5240(void*, void*, void*);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls FUN_1420a5240).
void FUN_140bd2a90(void* p0, void* p1)
{
    FUN_1420a5240(*static_cast<void**>(p0), *reinterpret_cast<void**>(static_cast<char*>(p0) + 0x10), p1);
}
}   // namespace f4m_140bd2a90

// @f4 0x140bd2aa0
namespace f4m_140bd2aa0 {
struct Object140bd2aa0 {
    char pad00[0x10];
    void* child;       // 10
    char pad18[0x0a];
    uint8_t flags;     // 22
    uint64_t FUN_140bd2aa0();
};

uint64_t FUN_1401b2e10(void* child);

uint64_t Object140bd2aa0::FUN_140bd2aa0()
{
    if (flags & 8) {
        void* c = child;
        if (c)
            return FUN_1401b2e10(c);
    }
    return 0;
}
}   // namespace f4m_140bd2aa0

// @f4 0x140bd2ac0
namespace f4m_140bd2ac0 {
uint64_t FUN_140bd2ac0(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    return value2 + (static_cast<uint64_t>((value1 - 1)) * 8);
}
}   // namespace f4m_140bd2ac0

// @f4 0x140bd2ad0
namespace f4m_140bd2ad0 {
extern uint8_t DAT_145a68d46;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140bd2ad0()
{
    uint8_t value1 = DAT_145a68d46;
    uint32_t value2 = value1 >> 2;
    uint32_t value3 = value2 & 1;
    return value3;
}
}   // namespace f4m_140bd2ad0

// @f4 0x140bd2ae0
namespace f4m_140bd2ae0 {
// BSTScatterTableEntry<void*, uint>: one slot of the hash table.
struct VoidUintEntry {
    void* key;
    uint32_t value;
    VoidUintEntry* next;
};

// BSTScatterTableKernel for keys void* and values uint: the counts of a hash table.
struct VoidUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    VoidUintEntry* GetNewEntry(VoidUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
VoidUintEntry* VoidUintEntryKernel::GetNewEntry(VoidUintEntry* entries)
{
    VoidUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140bd2ae0

// @f4 0x140bd2b40
namespace f4m_140bd2b40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void* FUN_140bd2b40(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_140bd2b40

// @f4 0x140bd2b50
namespace f4m_140bd2b50 {
// src: reasoned — constant 0xc0
int FUN_140bd2b50()
{
    return 0xc0;
}
}   // namespace f4m_140bd2b50

// @f4 0x140bd2b60
namespace f4m_140bd2b60 {
// Returns the fixed size 0x180.
int FUN_140bd2b60()
{
    return 0x180;
}
}   // namespace f4m_140bd2b60

// @f4 0x140bd2b70
namespace f4m_140bd2b70 {
extern uint8_t DAT_145a68d46;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140bd2b70()
{
    uint8_t value1 = DAT_145a68d46;
    uint32_t value2 = value1 >> 1;
    uint32_t value3 = value2 & 1;
    return value3;
}
}   // namespace f4m_140bd2b70

// @f4 0x140bd2b80
namespace f4m_140bd2b80 {
// Stand-in for the object whose first pointer field at 0x00 is read.
struct UnkObject_140bd2b80 {
    void* unk00;
};

void* FUN_140bd2b80(UnkObject_140bd2b80* self)
{
    return self->unk00;
}
}   // namespace f4m_140bd2b80

// @f4 0x140bd2b90
namespace f4m_140bd2b90 {
extern uint8_t DAT_145a68d46;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140bd2b90()
{
    uint8_t value1 = DAT_145a68d46;
    uint32_t value2 = value1 >> 3;
    uint32_t value3 = value2 & 1;
    return value3;
}
}   // namespace f4m_140bd2b90

// @f4 0x140bd2ba0
namespace f4m_140bd2ba0 {
struct Flags_140bd2ba0
{
    uint8_t enabled : 1; // bit 0
};

extern Flags_140bd2ba0 DAT_145a68d46;

// Returns the global enabled bit.
uint32_t FUN_140bd2ba0()
{
    return DAT_145a68d46.enabled;
}
}   // namespace f4m_140bd2ba0

// @f4 0x140bd2bb0
namespace f4m_140bd2bb0 {
extern char DAT_145a68d88;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140bd2bb0() const;
};

const void* BGSProcedureRangeExecState::FUN_140bd2bb0() const
{
    return &DAT_145a68d88;
}
}   // namespace f4m_140bd2bb0

// @f4 0x140bd2bc0
namespace f4m_140bd2bc0 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_140bd2bc0(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140bd2bc0

// @f4 0x140bd2cf0
namespace f4m_140bd2cf0 {
void FUN_140434350(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140bd2cf0(char* arg0)
{
    *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = 0xFFFFFFFF;
    *reinterpret_cast<char**>((arg0 + 0x18)) = 0;
    FUN_140434350(arg0);
}
}   // namespace f4m_140bd2cf0

// @f4 0x140bd2d10
namespace f4m_140bd2d10 {
// Does nothing (an empty override or callback).
void FUN_140bd2d10()
{
}
}   // namespace f4m_140bd2d10

// @f4 0x140bd2d20
namespace f4m_140bd2d20 {
struct FUN_140bd2d20_Object {
    uint8_t base[0x100];
    uint8_t member[1];
};

// Returns the address of the embedded member at offset 0x100.
void* FUN_140bd2d20(FUN_140bd2d20_Object* object)
{
    return object->member;
}
}   // namespace f4m_140bd2d20

// @f4 0x140bd2d30
namespace f4m_140bd2d30 {
void* FUN_140bd2d30(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_140bd2d30

// @f4 0x140bd2d40
namespace f4m_140bd2d40 {
// src: reasoned name
struct Slot {
    char unknown000[0x10];
    uint32_t count;
    uint32_t unknown014;
    void* data;

    bool FUN_140bd2d40();
};

// True when there is data and fewer than 8 entries.
bool Slot::FUN_140bd2d40()
{
    return data != 0 && count < 8;
}
}   // namespace f4m_140bd2d40

// @f4 0x140bd2d60
namespace f4m_140bd2d60 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140bd2d60(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140bd2d60

// @f4 0x140bd2d70
namespace f4m_140bd2d70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_140bd2d70(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_140bd2d70

// @f4 0x140bd2d80
namespace f4m_140bd2d80 {
class NiAVObject {
public:
    bool FUN_140bd2d80();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::FUN_140bd2d80()
{
    return flags == 0;
}
}   // namespace f4m_140bd2d80

// @f4 0x140bd2d90
namespace f4m_140bd2d90 {
extern uint64_t DAT_145b5b6d8; // the current stamp

// Reasoned: whether the stamp at 0x18 is set and not after the current one.
struct FUN_140bd2d90_Object
{
    bool FUN_140bd2d90() const;

    uint8_t  unk00[0x18];
    uint64_t stamp; // 0x18
};

bool FUN_140bd2d90_Object::FUN_140bd2d90() const
{
    if (stamp && DAT_145b5b6d8 >= stamp)
        return true;
    return false;
}
}   // namespace f4m_140bd2d90

// @f4 0x140bd2db0
namespace f4m_140bd2db0 {
// Returns the pointer the object keeps in its first field.
void *FUN_140bd2db0(void **object)
{
    return *object;
}
}   // namespace f4m_140bd2db0

// @f4 0x140bd2dc0
namespace f4m_140bd2dc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1d0];
    unsigned char m8; // +0x8
};

void FUN_1401b2e10(void*);

void FUN_140bd2dc0(Object* apArg1)
{
    FUN_1401b2e10(&apArg1->m8);
}
}   // namespace f4m_140bd2dc0

// @f4 0x140bd2dd0
namespace f4m_140bd2dd0 {
// mov eax, dword ptr [rip -> DAT_14374ab64]. // src: reasoned name

extern "C" { extern int DAT_14374ab64; }

int FUN_140bd2dd0(void)
{
    return DAT_14374ab64;
}
}   // namespace f4m_140bd2dd0

// @f4 0x140bd2de0
namespace f4m_140bd2de0 {
// src: reasoned name: returns its pointer argument unchanged.
void *ReturnInputPointer(void *value) { return value; }
}   // namespace f4m_140bd2de0

// @f4 0x140bd2df0
namespace f4m_140bd2df0 {
// src: reasoned name: passes a pointer through unchanged.
void *PassThroughPointer(void *value) { return value; }
}   // namespace f4m_140bd2df0

// @f4 0x140bd2e00
namespace f4m_140bd2e00 {
// src: reasoned name: returns the supplied pointer value.
void *ReturnPointerValue(void *value) { return value; }
}   // namespace f4m_140bd2e00

// @f4 0x140bd2e10
namespace f4m_140bd2e10 {
// src: reasoned name: echoes the input pointer.
void *EchoPointer(void *value) { return value; }
}   // namespace f4m_140bd2e10

// @f4 0x140bd2e20
namespace f4m_140bd2e20 {
struct NamedString {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    const char* text;
    uint16_t length;
};

// FUN_140bd2e20: the cached length of a string, measured when it is not cached (0xffff).  src: reasoned name (placeholder kept)
size_t FUN_140bd2e20(NamedString* self)
{
    if (self->length == 0xffff)
        return (uint32_t)strlen(self->text);
    return self->length;
}
}   // namespace f4m_140bd2e20

// @f4 0x140bd2e50
namespace f4m_140bd2e50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
    uint16_t unk22;
};

unsigned int FUN_140bd2e50(UnkObject* self) {
    return self->unk22;
}
}   // namespace f4m_140bd2e50

// @f4 0x140bd2e60
namespace f4m_140bd2e60 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
};

unsigned int FUN_140bd2e60(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_140bd2e60

// @f4 0x140bd2e70
namespace f4m_140bd2e70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140bd2e70(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140bd2e70

// @f4 0x140bd2e80
namespace f4m_140bd2e80 {
// Stand-in for the object whose 32-bit field at 0x38 is read.
struct UnkObject_140bd2e80 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
};

uint32_t FUN_140bd2e80(UnkObject_140bd2e80* self)
{
    return self->unk38;
}
}   // namespace f4m_140bd2e80

// @f4 0x140bd2e90
namespace f4m_140bd2e90 {
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140bd2e90(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    char* value2 = value1 != 0 ? value1 : DAT_142c4bb83;
    return value2;
}
}   // namespace f4m_140bd2e90

// @f4 0x140bd2eb0
namespace f4m_140bd2eb0 {
extern char DAT_1437829e4;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140bd2eb0() const;
};

const void* BGSProcedureRangeExecState::FUN_140bd2eb0() const
{
    return &DAT_1437829e4;
}
}   // namespace f4m_140bd2eb0

// @f4 0x140bd2ec0
namespace f4m_140bd2ec0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140bd2ec0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140bd2ec0

// @f4 0x140bd2ed0
namespace f4m_140bd2ed0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140bd2ed0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140bd2ed0

// @f4 0x140bd2ee0
namespace f4m_140bd2ee0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1d8];
    unsigned char m8; // +0x8
};

void FUN_1401b2e10(void*);

void FUN_140bd2ee0(Object* apArg1)
{
    FUN_1401b2e10(&apArg1->m8);
}
}   // namespace f4m_140bd2ee0

// @f4 0x140bd2ef0
namespace f4m_140bd2ef0 {
struct Object_140bd2ef0
{
    uint64_t* FUN_140bd2ef0(uint32_t index) const;

    uint8_t unk00[0x8];
    uint64_t* items; // 0x08
};

// The address of the item at the index.
uint64_t* Object_140bd2ef0::FUN_140bd2ef0(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_140bd2ef0

// @f4 0x140bd2f00
namespace f4m_140bd2f00 {
struct UnkObject_140bd2f00
{
    __int64 unk00;
    __int64 unk08;
    __int64 unk10;
    int unk18;
};

int FUN_140bd2f00(UnkObject_140bd2f00* self)
{
    return self->unk18;
}
}   // namespace f4m_140bd2f00

// @f4 0x140bd2f10
namespace f4m_140bd2f10 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_140bd3360(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140bd2f10();
};

void BSTScatterTable::FUN_140bd2f10() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_140bd3360(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140bd2f10
