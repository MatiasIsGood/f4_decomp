// src/f4staging/f4blk_140850000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include <atomic>

// @f4 0x14085a180
namespace f4m_14085a180 {
uint32_t* FUN_141b10470(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t DAT_145a59548;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t DAT_145a59544;  // the cached type id

// src: reasoned name. A combat pathing search policy (virtual slot 9 takes its type id).
class CombatPathingSearchPolicyBase {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void SetTypeId(uint32_t id);  // 09 (reasoned name)
};

// src: STRING "CombatPathingSearchPolicyCharge" (the type name looked up once and cached); reasoned name for the rest. Gives the policy the
// id of its type.
void FUN_14085a180(CombatPathingSearchPolicyBase* policy)
{
    uint32_t id;
    if (!(DAT_145a59548 & 1)) {
        DAT_145a59548 |= 1;
        id = 0;
        FUN_141b10470(&id, "CombatPathingSearchPolicyCharge", 0, 0);
        DAT_145a59544 = id;
    }
    policy->SetTypeId(DAT_145a59544);
}
}   // namespace f4m_14085a180

// @f4 0x14085a1f0
namespace f4m_14085a1f0 {
uint32_t* FUN_141b10470(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t DAT_145a59550;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t DAT_145a5954c;  // the cached type id

// src: reasoned name. A combat pathing search policy (virtual slot 9 takes its type id).
class CombatPathingSearchPolicyBase {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void SetTypeId(uint32_t id);  // 09 (reasoned name)
};

// src: STRING "CombatPathingSearchPolicyWithdraw" (the type name looked up once and cached); reasoned name for the rest. Gives the policy the
// id of its type.
void FUN_14085a1f0(CombatPathingSearchPolicyBase* policy)
{
    uint32_t id;
    if (!(DAT_145a59550 & 1)) {
        DAT_145a59550 |= 1;
        id = 0;
        FUN_141b10470(&id, "CombatPathingSearchPolicyWithdraw", 0, 0);
        DAT_145a5954c = id;
    }
    policy->SetTypeId(DAT_145a5954c);
}
}   // namespace f4m_14085a1f0

// @f4 0x14085a260
namespace f4m_14085a260 {
typedef unsigned __int64 Key;
typedef unsigned __int64 Value;
struct TreeEntry {
  Key key;
  Value value;
  TreeEntry() {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct TreePage {
  TreeEntry records[84];
  TreePage *children[85];
  unsigned count;
};
struct Tree;
struct Promotion {
  TreeEntry entry;
  TreePage *right;
  Promotion() : right(0) {}
};
struct InsertResult {
  TreeEntry *record;
  unsigned added;
};
extern void FUN_14086a780(Promotion *, TreePage *, unsigned);
extern void FUN_140878d50(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *FUN_140878df0(Tree *);
inline void putEntry(TreePage *page, unsigned index, const Promotion &p) {
  new (page->records + index) TreeEntry(p.entry);
  page->children[index + 1] = p.right;
}
extern void FUN_14087e190(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool FUN_14085a260(Tree *tree, TreePage *page, unsigned &split,
                   Promotion &promoted, const Key &key, const Value &value,
                   InsertResult &result, bool unique) {
  unsigned index = 0;
  unsigned count = page->count;
  unsigned first = 0, last = count;
  if (count) {
    do {
      unsigned mid = (first + last) / 2;
      if (key <= page->records[mid].key)
        last = mid;
      else
        first = mid + 1;
    } while (first < last);
    if (last < count && page->records[last].key == key) {
      result.added = 0;
      if (!unique) {
        page->records[last].value = value;
        return true;
      }
      return false;
    }
  }
  Promotion next;
  if (page->children[last]) {
    bool success = FUN_14085a260(tree, page->children[last], split, next, key,
                                 value, result, unique);
    if (!split)
      return success;
  } else {
    next.entry.key = key;
    next.entry.value = value;
    split = 1;
  }
  if (count < 84) {
    FUN_14087e190(page, last, count);
    putEntry(page, last, next);
    page->count = count + 1;
    split = 0;
  } else {
    TreePage *right = FUN_140878df0(tree);
    if (last < 42) {
      FUN_14086a780(&promoted, page, 41);
      FUN_14087e190(page, last, 41);
      putEntry(page, last, next);
      memcpy_s(right->records, 42 * sizeof(TreeEntry), page->records + 42,
               42 * sizeof(TreeEntry));
      memcpy_s(right->children + 1, 42 * sizeof(TreePage *),
               page->children + 43, 42 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 42;
      if (distance) {
        FUN_14086a780(&promoted, page, 42);
        FUN_140878d50(right, 0, page, 43, distance - 1);
        putEntry(right, distance - 1, next);
        index = distance;
      } else
        promoted = next;
      if (index < 42)
        FUN_140878d50(right, index, page, 42 + index, 42 - index);
    }
    page->count = 42;
    right->count = 42;
    right->children[0] = promoted.right;
    promoted.right = right;
  }
  return true;
}
}   // namespace f4m_14085a260

// @f4 0x14085a590
namespace f4m_14085a590 {
struct Block {
    void* word0;
    void* word8;
    char pad10[0x530];
    Block* next;
    void* word548;
    char pad550[0x298];
    int state;
};

struct Pool {
    int total;
    int used;
    void* field_8;
    Block* freeList;
};

struct Result {
    void* first;
    void* second;
    void* third;
};

struct Item {
    void* value;
    int count;
};

bool FUN_14085a260(Pool* pool, Block* base, int* count, Result* result, void* first, void* second, Item* item, bool flag);
Block* FUN_141b13790(Pool* pool, int size);

// Runs a lookup; when it reports new content, takes a block from the free list or allocates one, fills it and stores it in the slot.
bool FUN_14085a590(Pool* pool, Block** slot, void* first, void* second, void* value, bool flag)
{
    Block* base = *slot;
    Result result;
    result.third = 0;
    int count = 0;
    Item item;
    item.value = value;
    item.count = 1;
    bool found = FUN_14085a260(pool, base, &count, &result, first, second, &item, flag);
    if (count != 0) {
        Block* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = FUN_141b13790(pool, 0x800);
            pool->used += 0x54;
        }
        block->state = 1;
        block->next = base;
        block->word0 = result.first;
        block->word8 = result.second;
        block->word548 = result.third;
        *slot = block;
    }
    pool->total += item.count;
    return found;
}
}   // namespace f4m_14085a590

// @f4 0x14085a680
namespace f4m_14085a680 {
// FUN_14085a680: makes sure the pool has a current page (a free page when there is one, else a new 0x800-byte page from
// the pool's allocator, which adds 84 slots to its capacity), then inserts through FUN_14085a590. The pool and its pages
// are private stand-ins in own words (the page layout as FUN_14077f800 copies it).

struct Slot
{
    uint8_t unknown000[0x10];
};

struct Page
{
    Slot slots[84];
    Page* next;
    uint64_t values[84];
    uint32_t count;
    uint8_t unknown7ec[0x14];
};

struct Pool
{
    void FUN_14085a680(void* first, void* second, void* third, bool flag);

    uint8_t unknown000[0x4];
    uint32_t capacity;
    Page* current;
    Page* freePages;
};

Page* FUN_141b13790(Pool* pool, uint32_t size);   // allocates a page
void FUN_14085a590(Pool* pool, Page** current, void* first, void* second, void* third, bool flag);

void Pool::FUN_14085a680(void* first, void* second, void* third, bool flag)
{
    if (!current)
    {
        Page* page = freePages;
        if (page)
        {
            freePages = page->next;
        }
        else
        {
            page = FUN_141b13790(this, sizeof(Page));
            capacity += 84;
        }
        page->count = 0;
        current = page;
        page->next = 0;
    }
    FUN_14085a590(this, &current, first, second, third, flag);
}
}   // namespace f4m_14085a680

// @f4 0x14085a730
namespace f4m_14085a730 {
struct Element_14085a730 {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t pad0a;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t pad14;
};

struct Container_14085a730 {
    Element_14085a730* data;
    uint32_t unk08;
    uint32_t pad0c;
    uint32_t count;
};

extern "C" bool FUN_14085a730(Container_14085a730* self, const Element_14085a730* key)
{
    uint32_t count = self->count;
    int32_t found = -1;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (found != -1) {
                break;
            }
            Element_14085a730* elem = reinterpret_cast<Element_14085a730*>(
                reinterpret_cast<uint8_t*>(self->data) + offset);
            if (elem->unk00 == key->unk00 &&
                elem->unk08 == key->unk08 &&
                elem->unk10 == key->unk10) {
                found = static_cast<int32_t>(i);
            }
            ++i;
            offset += 0x18;
        } while (i < count);
    }
    return found != -1;
}
}   // namespace f4m_14085a730

// @f4 0x14085a7a0
namespace f4m_14085a7a0 {
struct Element_14085a730 {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t pad0a;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t pad14;
};

struct Container_14085a730 {
    Element_14085a730* data;
    uint32_t unk08;
    uint32_t pad0c;
    uint32_t count;
};

extern "C" bool FUN_14085a7a0(Container_14085a730* self, const Element_14085a730* key)
{
    uint32_t count = self->count;
    int32_t found = -1;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (found != -1) {
                break;
            }
            Element_14085a730* elem = reinterpret_cast<Element_14085a730*>(
                reinterpret_cast<uint8_t*>(self->data) + offset);
            if (elem->unk00 == key->unk00 &&
                elem->unk08 == key->unk08 &&
                elem->unk10 == key->unk10) {
                found = static_cast<int32_t>(i);
            }
            ++i;
            offset += 0x18;
        } while (i < count);
    }
    return found != -1;
}
}   // namespace f4m_14085a7a0

// @f4 0x14085a810
namespace f4m_14085a810 {
typedef void (*VisitFn)(void* key, void* val);

void FUN_14085a810(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0x3018);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0x3018) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace f4m_14085a810

// @f4 0x14085a8a0
namespace f4m_14085a8a0 {
extern "C" void FUN_141b0f450(void *pool, int *state);
extern "C" void FUN_141b0f2e0(void *pool, void *block, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void FUN_14085a8a0(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::FUN_14085a8a0(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace f4m_14085a8a0

// @f4 0x14085a960
namespace f4m_14085a960 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* FUN_14108b190(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void FUN_14085a960(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = FUN_14108b190(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_14085a960

// @f4 0x14085a9a0
namespace f4m_14085a9a0 {
// src: PDB 1.10.155
struct NiRefObject
{
  virtual void dtr_NiRefObject(); // vtable slot 0
  virtual void DeleteThis();     // vtable slot 1
  volatile long m_uiRefCount;    // offset 8
};

// src: PDB 1.10.155
struct CombatChargingSearchData : NiRefObject
{
};

// src: PDB 1.10.155
struct NiPointer_CombatChargingSearchData
{
  CombatChargingSearchData* m_pObject;
};

struct BGSLoadGameBuffer;

CombatChargingSearchData* FUN_14108b190(BGSLoadGameBuffer* apLoadGameBuffer);

// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load<CombatChargingSearchData>  // src: PDB 1.10.155
void FUN_14085a9a0(BGSLoadGameBuffer* apLoadGameBuffer,
                   NiPointer_CombatChargingSearchData* arspCombatObject)
{
  CombatChargingSearchData* v3 = FUN_14108b190(apLoadGameBuffer);
  CombatChargingSearchData* m_pObject = arspCombatObject->m_pObject;

  if (m_pObject != v3)
  {
    if (v3 != nullptr)
      _InterlockedIncrement(&v3->m_uiRefCount);
    arspCombatObject->m_pObject = v3;
    if (m_pObject != nullptr && _InterlockedDecrement(&m_pObject->m_uiRefCount) == 0)
      m_pObject->DeleteThis();
  }
}
}   // namespace f4m_14085a9a0

// @f4 0x14085a9e0
namespace f4m_14085a9e0 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* FUN_14108b190(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void FUN_14085a9e0(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = FUN_14108b190(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_14085a9e0

// @f4 0x14085aa20
namespace f4m_14085aa20 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* FUN_14108b190(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void FUN_14085aa20(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = FUN_14108b190(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_14085aa20

// @f4 0x14085aa60
namespace f4m_14085aa60 {
struct LoadStream;

struct SharedRecord
{
    virtual ~SharedRecord();
    virtual void DeleteThis();

    volatile long referenceCount;
};

SharedRecord* FUN_14108b190(LoadStream* stream);

void FUN_14085aa60(LoadStream* stream, SharedRecord*& record)
{
    SharedRecord* replacement = FUN_14108b190(stream);
    SharedRecord* previous = record;
    if (previous != replacement)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->referenceCount);
        record = replacement;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0)
            previous->DeleteThis();
    }
}
}   // namespace f4m_14085aa60

// @f4 0x14085aaa0
namespace f4m_14085aaa0 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* FUN_14108b190(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void FUN_14085aaa0(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = FUN_14108b190(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_14085aaa0

// @f4 0x14085aae0
namespace f4m_14085aae0 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* FUN_14108b190(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void FUN_14085aae0(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = FUN_14108b190(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_14085aae0

// @f4 0x14085ab20
namespace f4m_14085ab20 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* FUN_14108b190(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void FUN_14085ab20(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = FUN_14108b190(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_14085ab20

// @f4 0x14085ab60
namespace f4m_14085ab60 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* FUN_14108b190(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void FUN_14085ab60(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = FUN_14108b190(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_14085ab60

// @f4 0x14085aba0
namespace f4m_14085aba0 {
// An intrusive reference-counted object whose disposal is chosen by the vtable.
struct RefCounted
{
    virtual void retain() = 0;
    virtual void dispose() = 0;

    volatile long refCount;
};

RefCounted* FUN_14108b720(void* arg, RefCounted** slot);

extern "C" long _InterlockedIncrement(volatile long* Addend);
extern "C" long _InterlockedDecrement(volatile long* Addend);

// Replaces the reference-counted pointer held in *slot, disposing the old value when its last reference goes away.
void FUN_14085aba0(void* arg, RefCounted** slot)
{
    RefCounted* newPtr = FUN_14108b720(arg, slot);
    RefCounted* oldPtr = *slot;
    if (oldPtr != newPtr)
    {
        if (newPtr)
            _InterlockedIncrement(&newPtr->refCount);
        *slot = newPtr;
        if (oldPtr)
        {
            if (_InterlockedDecrement(&oldPtr->refCount) == 0)
                oldPtr->dispose();
        }
    }
}
}   // namespace f4m_14085aba0

// @f4 0x14085ac10
namespace f4m_14085ac10 {
class CombatPtr {
public:
    const void* pPointer;
    unsigned int uiOffset;
};

class CombatDelegateBase {
public:
    bool operator==(const CombatPtr& other) const {
        return Object.pPointer == other.pPointer && Object.uiOffset == other.uiOffset;
    }

    CombatPtr Object;       // inferred name
    void (*pCallback)();    // inferred callback type and name
};

template<class T, class Value>
struct ArrayEqualFunctor {
    bool operator()(const T& item, const Value& value) const { return item == value; }
};

template<unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    template<class T> T* GetData() {
        return static_cast<T*>((uiCapacity >> 31) ? static_cast<void*>(&kData) : kData.pHeapBuffer);
    }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];   // stores the array elements while they fit locally
    } kData;
};

template<class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* entry) : pEntry(entry) {}
    bool operator!=(const BSTArrayIterator& rhs) const { return pEntry != rhs.pEntry; }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }

    T* pEntry;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return size == 0 ? 0 : GetData<T>(); }
    BSTArrayIterator<T> end() { return size == 0 ? 0 : GetData<T>() + size; }

    BSTArrayIterator<T> IteratorAt(unsigned int index) {
        return size == 0 ? 0 : GetData<T>() + index;
    }

    unsigned int IndexOf(BSTArrayIterator<T> item) {
        return static_cast<unsigned int>(item.pEntry - GetData<T>());
    }

    void Remove(unsigned int index, unsigned int count) {
        if (count == size) {
            if (GetData<T>())
                size = 0;
        } else {
            unsigned int trailingCount = size - index - count;
            MoveItems(GetData<T>(), index, index + count, trailingCount, sizeof(T));
            size -= count;
        }
    }

};

// src: PC_PDB_2019 0x14085ac10
template<class T, class Functor, class Allocator, class Value>
unsigned int RemoveAllEqual(BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor)
{
    unsigned int originalSize = arArray.size;
    for (BSTArrayIterator<T> item = arArray.begin(); item != arArray.end();) {
        if (arFunctor(*item, arValue)) {
            unsigned int index = arArray.IndexOf(item);
            arArray.Remove(index, 1);
            item = arArray.IteratorAt(index);
        } else
            ++item;
    }
    return originalSize - arArray.size;
}

template unsigned int RemoveAllEqual<CombatDelegateBase, ArrayEqualFunctor<CombatDelegateBase, CombatPtr>,
    BSTSmallArrayHeapAllocator<48>, CombatPtr>(BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48> >&,
    const CombatPtr&, const ArrayEqualFunctor<CombatDelegateBase, CombatPtr>&);
}   // namespace f4m_14085ac10

// @f4 0x14085adb0
namespace f4m_14085adb0 {
struct Element
{
    uint8_t unknown000[0x28];
};

struct Object
{
    Element* elements;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void FUN_141b11260(Element* first, Element* second, Element* result, uint32_t size);

void FUN_14085adb0(Object* object)
{
    uint32_t count = object->count;
    if (count > 1)
    {
        Element result;
        for (uint32_t low = 0, high = count - 1; low < high; ++low, --high)
        {
            FUN_141b11260(&object->elements[low], &object->elements[high], &result, sizeof(Element));
        }
    }
}
}   // namespace f4m_14085adb0

// @f4 0x14085ae10
namespace f4m_14085ae10 {
struct BTreeEntry
{
    unsigned __int64 First;
    unsigned __int64 Second;
};

struct BTreeNode_14085ae10
{
    BTreeEntry Entries[84];
    BTreeNode_14085ae10* pNodes[85];
    unsigned int uiUsedEntries;

    bool Search(const unsigned __int64& arKey, unsigned __int64** out);
};

// src: PC_PDB_2019 0x14085ae10
bool BTreeNode_14085ae10::Search(const unsigned __int64& arKey, unsigned __int64** out)
{
    const unsigned __int64* key = &arKey;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    BTreeNode_14085ae10* node = this;
    unsigned int count;
    unsigned int low;
    unsigned int high;
    unsigned int middle;
    unsigned __int64 searchKey;

    do
    {
        count = node->uiUsedEntries;
        low = 0;
        high = count;
        if (count != 0)
        {
            searchKey = *key;
            do
            {
                middle = (low + high) >> 1;
                if (searchKey <= node->Entries[middle].First)
                    high = middle;
                else
                    low = middle + 1;
            } while (low < high);

            if (high < count && node->Entries[high].First == searchKey)
            {
                **out = node->Entries[high].Second;
                return true;
            }
        }
        node = node->pNodes[high];
    } while (node != nullptr);

    return false;
}
}   // namespace f4m_14085ae10

// @f4 0x14085aeb0
namespace f4m_14085aeb0 {
bool FUN_1424a4370();
int64_t FUN_141b158f0();

struct Unk140787050_14085aeb0
{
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    void* unk110;
    int64_t unk118;
    int64_t unk120;
    int64_t unk128;
    int64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    bool unk160;
};

void FUN_14086baf0(Unk140787050_14085aeb0* self);
bool FUN_14086bb70(Unk140787050_14085aeb0* self);
void FUN_140859f80(Unk140787050_14085aeb0* self, void* item, void* arg1, void* arg2);

bool FUN_14085aeb0(Unk140787050_14085aeb0* self, void* arg1, void* arg2, bool force)
{
    self->unk160 = FUN_1424a4370();
    FUN_14086baf0(self);
    bool result;
    void* item;
    do {
        if (!self->unk118 || (self->unk130 && FUN_141b158f0() - self->unk128 > self->unk130))
            goto timeout;
    } while (!FUN_14086bb70(self));
    item = self->unk110;
    if (item) {
        result = true;
        goto process;
    }
timeout:
    if (force) {
        item = self->unk110;
        result = false;
    } else {
        return false;
    }
process:
    if (item && !self->unk118)
        FUN_140859f80(self, item, arg1, arg2);
    return result;
}
}   // namespace f4m_14085aeb0

// @f4 0x14085af90
namespace f4m_14085af90 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_140872970(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_14085af90(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_140872970(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14085af90
