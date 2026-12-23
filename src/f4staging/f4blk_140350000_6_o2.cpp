// src/f4staging/f4blk_140350000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <new>
#include <string.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140356420
namespace f4m_140356420 {
struct RecordTable_140356420 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_140356420 {
    uint64_t unk00;     
    uint64_t unk08;     
};

int FUN_140354300(void* context, TableEntry_140356420* entry);

int FUN_140356420(RecordTable_140356420* table, void* context)
{
    uint32_t count = 0;
    TableEntry_140356420* entries = 0;
    uint32_t index = 0;
    int result;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 2; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 1)
                {
                    count = *(uint32_t*)trailer >> 4;
                    entries = (TableEntry_140356420*)(payload + offset);
                    count &= 0xfffff;
                    goto scanLoop;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }

    entries = 0;
    count = 0;

scanLoop:
    result = 1;
    do
    {
        if (index >= count)
            break;
        result = FUN_140354300(context, &entries[index]);
        ++index;
    } while (result == 1);

    return result;
}
}   // namespace f4m_140356420

// @f4 0x1403564d0
namespace f4m_1403564d0 {
namespace BSContainer {
    enum ForEachResult {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

class TESLeveledList {
public:
    bool HasObject(unsigned int auiFormID);
};

class TESLevItem : public TESForm {
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    TESLeveledList kLeveledList;
};

namespace BGSMod {
    namespace Property {
        struct Mod {
            TESForm* pForm;
            unsigned int uiData;
            unsigned int uiPad;

            TESForm* QForm() const { return pForm; }
        };
    }

    class Container {
    public:
        uint8_t* pBuffer;
        unsigned int uiBufferSize;

        uint8_t* GetHeaders() const {
            return pBuffer ? (pBuffer + uiBufferSize) : 0;
        }

        template <class T>
        unsigned int GetBuffer(unsigned char aucID, T*& arArray) const {
            uint8_t* pEntry = GetHeaders();
            if (pEntry) {
                unsigned int uiOffset = 0;
                for (unsigned int i = 0; i < 2; ++i) {
                    uint8_t ucType = pEntry[3];
                    if (ucType == aucID) {
                        arArray = reinterpret_cast<T*>(pBuffer + uiOffset);
                        return (*reinterpret_cast<unsigned int*>(pEntry) >> 4) & 0xFFFFF;
                    }
                    if (ucType == 0xFF) {
                        break;
                    }
                    uiOffset += *reinterpret_cast<unsigned int*>(pEntry) & 0xFFFFFF;
                    pEntry += 4;
                }
            }
            arArray = 0;
            return 0;
        }

        template <class Functor>
        BSContainer::ForEachResult ForEachPropertyMod(const Functor& arFunctor);
    };
}

struct WeaponModHasFormFunctor {
    bool& bFound;
    unsigned int& uiFormID;

    BSContainer::ForEachResult operator()(const BGSMod::Property::Mod& arMod) const {
        TESForm* pForm = ((arMod.uiData & 0xE000) == 0x8000) ? arMod.QForm() : 0;
        bFound = pForm &&
            (pForm->GetFormID() == uiFormID ||
             (pForm->cFormType == 0x38 && static_cast<TESLevItem*>(pForm)->kLeveledList.HasObject(uiFormID)));
        return bFound ? BSContainer::FER_STOP : BSContainer::FER_CONTINUE;
    }
};

// src: PC_PDB_2019 0x1403564d0
template <>
BSContainer::ForEachResult BGSMod::Container::ForEachPropertyMod<WeaponModHasFormFunctor>(
    const WeaponModHasFormFunctor& arFunctor) {
    BGSMod::Property::Mod* pMods;
    unsigned int uiModCount = GetBuffer<BGSMod::Property::Mod>(1, pMods);
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    unsigned int i = 0;
    while (eResult == BSContainer::FER_CONTINUE) {
        if (i >= uiModCount) {
            break;
        }
        eResult = arFunctor(pMods[i]);
        ++i;
    }
    return eResult;
}
}   // namespace f4m_1403564d0

// @f4 0x140356700
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSAimModel_DEFINED")
namespace f4m_140356700 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSAimModel_DEFINED
#define F4_FORM_REFERENCE_BGSAimModel_DEFINED
class BGSAimModel : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_140356700(FormReference<BGSAimModel>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSAimModel*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140356700
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSAimModel_DEFINED")

// @f4 0x140356780
namespace f4m_140356780 {
class BGSZoomData : public TESForm
{
};

struct PluginFile;

union ZoomDataReference
{
    uint32_t formId;
    BGSZoomData* data;
};

TESForm* FUN_140152c90(uint32_t formId);
PluginFile* FUN_140153690(TESForm* owner, int32_t masterIndex);
void FUN_1401549f0(uint32_t* formId, PluginFile* file);

bool FUN_140356780(ZoomDataReference* reference, uint32_t* formId, TESForm* owner)
{
    *formId = reference->formId;
    if (*formId && owner)
    {
        FUN_1401549f0(formId, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(*formId);
        BGSZoomData* zoom = dynamic_cast<BGSZoomData*>(form);
        const bool found = zoom != 0 ? true : false;
        reference->data = zoom;
        return found;
    }
    return true;
}
}   // namespace f4m_140356780

// @f4 0x140356800
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESAmmo_DEFINED")
namespace f4m_140356800 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESAmmo_DEFINED
#define F4_FORM_REFERENCE_TESAmmo_DEFINED
class TESAmmo : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_140356800(FormReference<TESAmmo>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<TESAmmo*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140356800
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESAmmo_DEFINED")

// @f4 0x140356880
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESLevItem_DEFINED")
namespace f4m_140356880 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESLevItem_DEFINED
#define F4_FORM_REFERENCE_TESLevItem_DEFINED
class TESLevItem : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_140356880(FormReference<TESLevItem>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<TESLevItem*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140356880
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESLevItem_DEFINED")

// @f4 0x140356900
namespace f4m_140356900 {
struct SubgraphIdentifier;
extern SubgraphIdentifier *FUN_1414a5bd0(SubgraphIdentifier *);
struct SubgraphIdentifier {
  unsigned __int64 identifier;
  SubgraphIdentifier() { FUN_1414a5bd0(this); }
  bool operator<=(const SubgraphIdentifier &other) const { return identifier <= other.identifier; }
  bool operator==(const SubgraphIdentifier &other) const { return identifier == other.identifier; }
};
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier,
                       BSTScrapSet<SubgraphIdentifier>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    SubgraphScrapTree;

template <>
class BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier,
                     BSTScrapSet<SubgraphIdentifier>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef SubgraphIdentifier Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void FUN_14035b330(unsigned, unsigned);
    void FUN_14035a100(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void FUN_140359100(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *FUN_14035a180();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PC_PDB_2019 0x140356900
template <>
bool SubgraphScrapTree::InsertEntry(
    Node *apNode, unsigned &aruiHeightModified, EntryAccum &arAccum, const Key &arKey,
    const Key &arValue, PreviousValueInvokedDetect<NoOpFunctor> &arPreviousValue,
    bool abRequireUnique) {
  const unsigned size = apNode->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (arKey <= apNode->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && apNode->keys[hi].key == arKey) {
    if (!abRequireUnique) {
      arPreviousValue.countAdded = 0;
      return true;
    }
    arPreviousValue.countAdded = 0;
    return false;
  }
  Node *child = apNode->children[hi];
  EntryAccum accum;
  accum.right = 0;
  if (child) {
    bool ok = InsertEntry(child, aruiHeightModified, accum, arKey, arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return ok;
  } else {
    accum.entry.key = arKey;
    aruiHeightModified = 1;
  }
  if (size < Capacity) {
    apNode->FUN_14035b330(hi, size);
    new (apNode->keys + hi) Entry(accum.entry);
    apNode->children[hi + 1] = accum.right;
    apNode->size = size + 1;
    aruiHeightModified = 0;
    return true;
  }
  Node *right = FUN_14035a180();
  if (hi < Half) {
    arAccum.FUN_140359100(apNode, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(apNode->keys + hi + 1, bytes, apNode->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(apNode->children + 2 + hi, bytes, apNode->children + 1 + hi, bytes);
    }
    new (apNode->keys + hi) Entry(accum.entry);
    apNode->children[hi + 1] = accum.right;
    memcpy_s(right->keys, Half * sizeof(Entry), apNode->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             apNode->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      arAccum.FUN_140359100(apNode, Half);
      const unsigned prefix = shift - 1;
      right->FUN_14035a100(0, apNode, Half + 1, prefix);
      new (right->keys + prefix) Entry(accum.entry);
      right->children[prefix + 1] = accum.right;
      dest = shift;
    } else {
      arAccum.entry.key = accum.entry.key;
      arAccum.right = accum.right;
    }
    if (dest < Half)
      right->FUN_14035a100(dest, apNode, Half + dest, Half - dest);
  }
  apNode->size = Half;
  right->size = Half;
  right->children[0] = arAccum.right;
  arAccum.right = right;
  return true;
}
}   // namespace f4m_140356900

// @f4 0x140356c10
namespace f4m_140356c10 {
struct SubgraphIdentifier;
extern SubgraphIdentifier *FUN_1414a5bd0(SubgraphIdentifier *);
struct SubgraphIdentifier {
  unsigned __int64 identifier;
  SubgraphIdentifier() { FUN_1414a5bd0(this); }
};
struct BSTObjectArenaScrapAlloc {
    void* arena;
};
template <class Key> class BSTScrapSet {
public:
    struct Entry { Key key; Entry() {} Entry(const Entry& rhs) : key(rhs.key) {} };
};

extern bool FUN_140356900(void *self, void *apNode, unsigned &aruiHeightModified,
    void *arAccum, SubgraphIdentifier const &arKey, SubgraphIdentifier const &arValue,
    void *arPreviousValue, bool abRequireUnique);
extern void *FUN_141b138a0(BSTObjectArenaScrapAlloc const *self, unsigned auiSize);

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false> SubgraphTree;
template <>
class BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> : public BSTObjectArenaScrapAlloc {
    typedef BSTScrapSet<SubgraphIdentifier>::Entry Entry;
    struct Node {
        Entry keys[6];
        Node *children[7];
        unsigned size;
    };
    struct EntryAccum { Entry entry; Node *right; EntryAccum() : right(0) {} };
    struct NoOpFunctor {};
    template <class Visitor> struct PreviousValueInvokedDetect {
        Visitor &visitor;
        unsigned countAdded;
        PreviousValueInvokedDetect(Visitor& previous) : visitor(previous), countAdded(1) {}
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node *pRoot, *pAvailNodes;
    template <class Visitor>
    bool InsertEntry(Node *&arpNode, const SubgraphIdentifier &arKey, const SubgraphIdentifier &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x140356c10
bool SubgraphTree::InsertEntry(Node *&arpNode, const SubgraphIdentifier &arKey, const SubgraphIdentifier &arValue,
                          NoOpFunctor &arPreviousValue, bool abRequireUnique)
{
    EntryAccum accum;
    Node *oldRoot = arpNode;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<NoOpFunctor> pvhid(arPreviousValue);
    bool inserted = FUN_140356900(this, oldRoot, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(FUN_141b138a0(this, 128));
            uiAllocatedSize += 6;
        }
        root->size = 1;
        root->children[0] = oldRoot;
        root->keys[0] = accum.entry;
        root->children[1] = accum.right;
        arpNode = root;
    }
    uiActiveEntry += pvhid.countAdded;
    return inserted;
}
}   // namespace f4m_140356c10

// @f4 0x140356d10
namespace f4m_140356d10 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* FUN_141b138a0(Pool* pool, uint32_t size);
bool FUN_140356c10(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool FUN_140356d10(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = FUN_141b138a0(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return FUN_140356c10(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_140356d10

// @f4 0x140356db0
namespace f4m_140356db0 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<WeaponFiredEvent>*, BSTEventSink<WeaponFiredEvent>*>: tells whether two items are the same.
struct BSTEventSinkWeaponFiredEventEqualFunctor {
    bool operator()(const BSTEventSinkWeaponFiredEvent* a, const BSTEventSinkWeaponFiredEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140356db0(BSTEventSinkWeaponFiredEventPtrArray& array, BSTEventSinkWeaponFiredEvent*& key, BSTEventSinkWeaponFiredEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWeaponFiredEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140356db0

// @f4 0x140356e10
namespace f4m_140356e10 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140356e10(BSTEventSinkWeaponFiredEventPtrArray& array, BSTEventSinkWeaponFiredEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWeaponFiredEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140356e10

// @f4 0x140356e70
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140356e70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_140356e70(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 16) {
            void*& next = *reinterpret_cast<void**>(entry + 8);
            if (next) {
                destroy(entry, entry + 4);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140356e70
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140356f30
namespace f4m_140356f30 {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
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

extern HashEntry* FUN_1403598e0(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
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
bool FUN_140356f30(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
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
                HashEntry* freeEntry = FUN_1403598e0(table, entries);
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
}   // namespace f4m_140356f30
