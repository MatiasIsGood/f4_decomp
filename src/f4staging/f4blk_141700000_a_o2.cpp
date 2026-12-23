// src/f4staging/f4blk_141700000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <string.h>
#include <new>
#include "havok_base.h"

// @f4 0x14170a090
namespace f4m_14170a090 {
// src: PC_PDB_2019 0x14170a090 (graph layout and parameter types)
class hkbVariableBindingSet;
class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
};

// src: RTTI and the node type checks
class hkbNode : public hkbBindable
{
public:
    enum NodeType
    {
        NODE_TYPE_BEHAVIOR_REFERENCE = 2,
        NODE_TYPE_CLIP = 4,
        NODE_TYPE_STATE_MACHINE = 8
    };

    uint64_t m_userData;
    hkStringPtr m_name;
    uint16_t m_id;
    uint8_t m_cloneState;
    uint8_t m_type;
    uint32_t unknown44;
};

class hkbGenerator : public hkbNode
{
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
};

class hkbBehaviorGraph : public hkbGenerator
{
};

// src: RTTI and PC_PDB_2019 0x1418a9dc0
class hkbBehaviorReferenceGenerator : public hkbGenerator
{
public:
    void setBehavior(hkbBehaviorGraph* behavior);

    hkStringPtr m_behaviorName;
    hkRefPtr<hkbBehaviorGraph> m_behavior;
};

// src: PC_PDB_2019 0x14170a090 (loaded behavior array element)
struct LoadedBehavior
{
    hkRefPtr<hkbBehaviorGraph> behavior;
};

// src: PC_PDB_2019 0x14170a090 (small array specialization)
template <unsigned int Size>
class BSTSmallArrayHeapAllocator
{
protected:
    uint32_t capacityAndFlags;
    union
    {
        void* heapData;
        unsigned char inlineData[Size];
    };

    const void* GetData() const
    {
        return capacityAndFlags >> 31 ? inlineData : heapData;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }

    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->GetData())[index];
    }
};

template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    template <class U>
    uint32_t Add(U value);

    template <class U>
    uint32_t Find(const U& value) const
    {
        uint32_t result = UINT32_MAX;
        for (uint32_t index = 0; index < size && result == UINT32_MAX; ++index)
        {
            if (value == static_cast<const T*>(data)[index])
                result = index;
        }
        return result;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 0x141635740 and 0x1416351a0 (traverser member types)
struct BSTObjectArenaScrapAlloc;

template <class T>
class BSTScrapSet
{
public:
    struct Entry;
};

template <class T, class Allocator, unsigned int BlockSize>
class BSTObjectArena
{
    void* scrapHeap;
    void* firstBlock;
    void* lastBlock;
    void* freeList;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
};

template <class Key, class Value, class Entry, class Allocator, unsigned int BlockSize, unsigned int Flags>
class BSTBTreePolicy
{
    void* root;
    void* scrapHeap;
    void* firstBlock;
    void* lastBlock;
    uint64_t unknown20;
    uint64_t unknown28;
};

namespace BShkbUtils
{
// src: PC_PDB_2019 0x141705c30
class GraphTraverser
{
public:
    GraphTraverser(int flags, hkbNode* root);
    hkbNode* Next();

    BSTObjectArena<hkbNode*, BSTObjectArenaScrapAlloc, 32> pendingNodes;
    BSTBTreePolicy<hkbNode*, hkbNode*, BSTScrapSet<hkbNode*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> visitedNodes;
};
}

// src: PC_PDB_2019 0x141b457e0 (static path string) and the length and character accesses
template <unsigned int Size>
class BSStaticStringT
{
public:
    BSStaticStringT() : text(nullptr), length(0), capacity(0) {}

    unsigned int GetLength() const
    {
        return length == UINT16_MAX ? static_cast<unsigned int>(strlen(text)) : length;
    }

    void SetAt(size_t index, char value)
    {
        if (text && index < GetLength())
            text[index] = value;
    }

    const char* GetCString() const { return text ? text : ""; }

private:
    char buffer[Size];
    char* text;
    uint16_t length;
    uint16_t capacity;
};

typedef BSStaticStringT<260> StaticPath;
void FUN_1416351a0(void* policy);
void FUN_141635740(void* arena);
namespace FilePathUtilities
{
bool SplitPath(const char* input, StaticPath& path, StaticPath& filename);
}

// src: reasoned name for the length covering both names
static inline int MaxNameLength(int left, int right)
{
    return left > right ? left : right;
}

// src: PC_PDB_2019 0x14170a090
void FUN_14170a090(
    hkbBehaviorGraph& arRoot, const BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>& arLoadedSubBehaviorA, bool abSetIDs,
    unsigned char ucNodeIDPrefix, BSScrapArray<hkRefPtr<hkbBehaviorGraph>>& arLinkedBehaviorA, unsigned short& usrCount,
    bool abAssignClipGeneratorsAsQuerySingletonC)
{
    BShkbUtils::GraphTraverser traverser(0xc, &arRoot);

    hkbNode* node;
    while ((node = traverser.Next()) != nullptr)
    {
        if (abSetIDs && node->m_type == hkbNode::NODE_TYPE_STATE_MACHINE)
        {
            node->m_id = static_cast<unsigned short>(ucNodeIDPrefix * 0x200 + usrCount);
            ++usrCount;
        }

        if (abAssignClipGeneratorsAsQuerySingletonC && node->m_type == hkbNode::NODE_TYPE_CLIP)
            node->m_userData = 4;

        if (node->m_type == hkbNode::NODE_TYPE_BEHAVIOR_REFERENCE)
        {
            hkbBehaviorReferenceGenerator& reference = static_cast<hkbBehaviorReferenceGenerator&>(*node);
            for (uint32_t index = 0; index < arLoadedSubBehaviorA.GetSize(); ++index)
            {
                if (reference.m_behavior)
                    break;

                StaticPath path;
                StaticPath filename;
                if (FilePathUtilities::SplitPath(reference.m_behaviorName, path, filename) && filename.GetLength())
                {
                    filename.SetAt(static_cast<size_t>(filename.GetLength()) - 1, 'b');
                    if (!arLoadedSubBehaviorA[index].behavior)
                        continue;

                    if (_strnicmp(filename.GetCString(), arLoadedSubBehaviorA[index].behavior->m_name,
                                  MaxNameLength(static_cast<int>(filename.GetLength()),
                                                arLoadedSubBehaviorA[index].behavior->m_name.getLength())) == 0)
                    {
                        reference.m_userData = 1;
                        reference.setBehavior(arLoadedSubBehaviorA[index].behavior);
                        if (arLinkedBehaviorA.Find(arLoadedSubBehaviorA[index].behavior) == UINT32_MAX)
                        {
                            arLinkedBehaviorA.Add(arLoadedSubBehaviorA[index].behavior.val());
                            FUN_14170a090(*arLoadedSubBehaviorA[index].behavior.val(), arLoadedSubBehaviorA, abSetIDs,
                                          ucNodeIDPrefix, arLinkedBehaviorA, usrCount,
                                          abAssignClipGeneratorsAsQuerySingletonC);
                        }
                    }
                }
            }
        }
    }
    FUN_1416351a0(&traverser.visitedNodes);
    FUN_141635740(&traverser.pendingNodes);
}
}   // namespace f4m_14170a090

// @f4 0x14170a450
namespace f4m_14170a450 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_1417091c0(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_1417092d0(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_14170a450(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_1417091c0(list, key, 0, last);
            if (found != 0) {
                FUN_1417092d0(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_1417092d0(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_14170a450

// @f4 0x14170a4d0
namespace f4m_14170a4d0 {
struct BSBoneLODSetting;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

template <class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& lhs, const T& rhs) const;
};

template <class T, class Functor, class Allocator>
uint32_t ArrayPartitionRecursive(
    BSTArray<T, Allocator>& arArray,
    const Functor& compare,
    uint32_t lo,
    uint32_t hi);

template <class T, class Functor, class Allocator>
void ArrayQuickSortRecursive(
    BSTArray<T, Allocator>& arArray,
    const Functor& compare,
    uint32_t lo,
    uint32_t hi);

template <class T, class Allocator>
void QuickSort(BSTArray<T, Allocator>& arArray);

// src: PC_PDB_2019 0x14170a4d0
template <>
void QuickSort<BSBoneLODSetting, BSTArrayHeapAllocator>(
    BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>& arArray) {
    const ArrayQuickSortFunctor<BSBoneLODSetting> compare = {};
    const uint32_t count = arArray.size;
    if (count > 1) {
        const uint32_t hi = count - 1;
        if (0 < hi) {
            const uint32_t pivot = ArrayPartitionRecursive(arArray, compare, 0, hi);
            if (pivot > 0) {
                ArrayQuickSortRecursive(arArray, compare, 0, pivot - 1);
            }
            if (pivot < arArray.size - 1) {
                ArrayQuickSortRecursive(arArray, compare, pivot + 1, hi);
            }
        }
    }
}
}   // namespace f4m_14170a4d0

// @f4 0x14170a640
namespace f4m_14170a640 {
struct ScatterEntry_14170a640 {
    uint16_t key;
    uint64_t value;
    ScatterEntry_14170a640* next;

    void Set(const uint16_t& newKey, const uint64_t& newValue, ScatterEntry_14170a640* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_14170a640;
extern ScatterEntry_14170a640* FUN_14170dfa0(ScatterTable_14170a640* table, ScatterEntry_14170a640* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable_14170a640 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14170a640* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_14170a640* entries, uint32_t hash, const uint16_t* key, const uint64_t* value);
};

bool ScatterTable_14170a640::InsertEntry(ScatterEntry_14170a640* entries, uint32_t hash, const uint16_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14170a640* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14170a640* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_14170a640* freeEntry = FUN_14170dfa0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_14170a640* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14170a640), entry, sizeof(ScatterEntry_14170a640));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14170a640

// @f4 0x14170a7b0
namespace f4m_14170a7b0 {
struct FixedStr_14170a7b0 {
    void* pData;
};

extern "C" {
void FUN_141b41d70(FixedStr_14170a7b0* dst, const FixedStr_14170a7b0* src);
}

struct ScatterEntry_14170a7b0;
extern "C" void FUN_14170db70(ScatterEntry_14170a7b0* dst, ScatterEntry_14170a7b0* next, const FixedStr_14170a7b0* key, const uint32_t* value);

struct ScatterEntry_14170a7b0 {
    FixedStr_14170a7b0 key;
    uint32_t value;
    ScatterEntry_14170a7b0* next;

    ScatterEntry_14170a7b0(ScatterEntry_14170a7b0* nextEntry, const FixedStr_14170a7b0& newKey, const uint32_t& newValue) {
        FUN_141b41d70(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_14170a7b0;
extern ScatterEntry_14170a7b0* FUN_14170e000(ScatterTable_14170a7b0* table, ScatterEntry_14170a7b0* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_14170a7b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14170a7b0* sentinel;
    bool SetAt(ScatterEntry_14170a7b0* entries, uint32_t hash, const FixedStr_14170a7b0* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x14170a7b0
bool ScatterTable_14170a7b0::SetAt(ScatterEntry_14170a7b0* entries, uint32_t hash, const FixedStr_14170a7b0* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14170a7b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14170a7b0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14170a7b0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14170a7b0* freeEntry = FUN_14170e000(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_14170a7b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_14170db70(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14170a7b0), entry, sizeof(ScatterEntry_14170a7b0));
                        home->next = freeEntry;
                        FUN_14170db70(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14170a7b0

// @f4 0x14170a920
namespace f4m_14170a920 {
struct FixedStr_14170a920 { void* pData; };

extern "C" {
void FUN_141b41d70(FixedStr_14170a920* dst, const FixedStr_14170a920* src);
void FUN_141b41ed0(FixedStr_14170a920* dst, const FixedStr_14170a920* src);
}

struct ScatterEntry_14170a920;
extern "C" void FUN_14170dbb0(ScatterEntry_14170a920* dst, ScatterEntry_14170a920* next, const FixedStr_14170a920* key, const FixedStr_14170a920* value);

struct ScatterEntry_14170a920 {
    FixedStr_14170a920 key;
    FixedStr_14170a920 value;
    ScatterEntry_14170a920* next;
    __forceinline ScatterEntry_14170a920(ScatterEntry_14170a920* nextEntry, const FixedStr_14170a920& newKey, const FixedStr_14170a920& newValue) {
        FUN_141b41d70(&key, &newKey);
        FUN_141b41d70(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable_14170a920;
extern ScatterEntry_14170a920* FUN_14170e060(ScatterTable_14170a920* table, ScatterEntry_14170a920* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_14170a920 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14170a920* sentinel;
    bool SetAt(ScatterEntry_14170a920* entries, uint32_t hash, const FixedStr_14170a920* key, const FixedStr_14170a920* value);
};

// src: PC_PDB_2019 0x14170a920
bool ScatterTable_14170a920::SetAt(ScatterEntry_14170a920* entries, uint32_t hash, const FixedStr_14170a920* key, const FixedStr_14170a920* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14170a920* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14170a920(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14170a920* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    FUN_141b41ed0(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14170a920* freeEntry = FUN_14170e060(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_14170a920* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_14170dbb0(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14170a920), entry, sizeof(ScatterEntry_14170a920));
                        home->next = freeEntry;
                        FUN_14170dbb0(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14170a920

// @f4 0x14170aa90
namespace f4m_14170aa90 {
void FUN_141709b20(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void FUN_14170aa90(void* first, void* second, void* third, void* fourth)
{
    FUN_141709b20(first, second, third, fourth, 1);
}
}   // namespace f4m_14170aa90

// @f4 0x14170aab0
namespace f4m_14170aab0 {
struct Arg;
void FUN_141709b20(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_14170aab0(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_141709b20(a, b, c, d, false);
}
}   // namespace f4m_14170aab0

// @f4 0x14170aad0
namespace f4m_14170aad0 {
extern "C" void FUN_141b107a0(void* out, uint32_t value, uint32_t zero);
extern "C" bool FUN_14170a640(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void FUN_14170e580(void* self);

extern "C" void FUN_14170aad0(void* self, void* a, void* b, void* c)
{
    uint32_t local;
    FUN_141b107a0(&local, *reinterpret_cast<uint16_t*>(a), 0);
    uint32_t r14d = local;
    while (!FUN_14170a640(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20), r14d, a, b, c)) {
        FUN_14170e580(self);
    }
}
}   // namespace f4m_14170aad0

// @f4 0x14170ab60
namespace f4m_14170ab60 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14170e690(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14170a7b0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14170ab60(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14170a7b0(table, table->entries, keyHash, key, value, extra)) {
        FUN_14170e690(table);
    }
}
}   // namespace f4m_14170ab60

// @f4 0x14170abf0
namespace f4m_14170abf0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14170e7a0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14170a920(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14170abf0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14170a920(table, table->entries, keyHash, key, value, extra)) {
        FUN_14170e7a0(table);
    }
}
}   // namespace f4m_14170abf0

// @f4 0x14170acb0
namespace f4m_14170acb0 {
class hkbEventPayload : public hkReferencedObject {};
class hkbEventProperty {
public:
  int m_id;
  hkbEventPayload *m_payload;
  __forceinline void setPayload(hkbEventPayload *p) {
    if (p)
      p->addReference();
    if (m_payload)
      m_payload->removeReference();
    m_payload = p;
  }
  __forceinline hkbEventProperty(const hkbEventProperty &o) throw() : m_id(o.m_id), m_payload(0) { setPayload(o.m_payload); }
};
struct hkbAnimationBindingWithTriggers {
  struct Trigger {
    float m_localTime;
    hkbEventProperty m_event;
    __forceinline Trigger(const Trigger &o) throw() : m_localTime(o.m_localTime), m_event(o.m_event) {}
  };
};

// src: PC_PDB_2019 0x14170acb0
void FUN_14170acb0(hkbAnimationBindingWithTriggers::Trigger *t, int n, const hkbAnimationBindingWithTriggers::Trigger &tcopy) {
  hkArrayUtil::constructWithCopy(t, n, tcopy, hkTrait::TypeIsClass());
}
}   // namespace f4m_14170acb0

// @f4 0x14170add0
namespace f4m_14170add0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141506f20(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[2]; };

Elem* FUN_14170add0(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)FUN_141506f20(&r->m_stack, bytes);
}
}   // namespace f4m_14170add0

// @f4 0x14170ae20
namespace f4m_14170ae20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The TLS slot holding this thread's scrap heap.  src: reasoned name
extern unsigned long DAT_145b02960;

// A per-thread bump allocator: blocks grow up from base; top is the next free byte.  src: reasoned name
struct ScrapHeap {
    char pad0[0x10];
    int limit;
    char pad14[0x4];
    char* top;
    char pad20[0x8];
    char* base;
};

void FUN_141507190(ScrapHeap* heap, void* block, int size);

// An entry of 0x10 bytes.  src: reasoned name
struct Entry10 {
    char data[0x10];
};

// Frees a block of count entries: pops it off the scrap heap when it is the last block, else hands it back.
void FUN_14170ae20(Entry10* block, int count)
{
    int size = (count * (int)sizeof(Entry10) + 0x7f) & ~0x7f;
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(DAT_145b02960);
    int aligned = (size + 0xf) & ~0xf;
    if (size <= heap->limit && (char*)block + aligned == heap->top && heap->base != (char*)block)
        heap->top = (char*)block;
    else
        FUN_141507190(heap, block, aligned);
}
}   // namespace f4m_14170ae20

// @f4 0x14170aeb0
namespace f4m_14170aeb0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<hkRefPtr<hkbBehaviorGraph>>: a BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator>.
class HkRefPtrHkbBehaviorGraphScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    HkRefPtrHkbBehaviorGraphScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
HkRefPtrHkbBehaviorGraphScrapArray* HkRefPtrHkbBehaviorGraphScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 8  /* sizeof(hkRefPtr<hkbBehaviorGraph>) */);
    return this;
}
}   // namespace f4m_14170aeb0

// @f4 0x14170af20
namespace f4m_14170af20 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator>
class HkRefPtrHkbBehaviorGraphScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    HkRefPtrHkbBehaviorGraphScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
HkRefPtrHkbBehaviorGraphScrapBSTArray* HkRefPtrHkbBehaviorGraphScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 8  /* sizeof(hkRefPtr<hkbBehaviorGraph>) */);
    return this;
}
}   // namespace f4m_14170af20

// @f4 0x14170afb0
namespace f4m_14170afb0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_14170afb0(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_14170afb0
