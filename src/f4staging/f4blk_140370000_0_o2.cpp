// src/f4staging/f4blk_140370000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140370030
namespace f4m_140370030 {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest_1400f31f0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest_1400f31f0 DAT_1436d42c0;

// key wrapper built from a request pointer
struct StreamRequestKey_1400f31f0
{
    StreamRequest_1400f31f0* pReq;

    StreamRequestKey_1400f31f0(StreamRequest_1400f31f0* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey_1400f31f0& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void FUN_14036b170(StreamRequest_1400f31f0*& aprRoot, StreamRequest_1400f31f0* apNode, StreamRequest_1400f31f0*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer_1400f31f0
{
    uint8_t pad00000[0x708];
    StreamRequest_1400f31f0* pRoot;
    StreamRequest_1400f31f0* pFirst;

    static const StreamRequestKey_1400f31f0& GetKey(StreamRequest_1400f31f0* apReq)
    {
        const StreamRequestKey_1400f31f0& kKey = apReq ? StreamRequestKey_1400f31f0(apReq) : StreamRequestKey_1400f31f0(&DAT_1436d42c0);
        const StreamRequestKey_1400f31f0* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void FUN_140370030(StreamRequest_1400f31f0* apReq);
};

void Streamer_1400f31f0::FUN_140370030(StreamRequest_1400f31f0* apReq)
{
    StreamRequest_1400f31f0* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    FUN_14036b170(pRoot, apReq, pcurr);
}
}   // namespace f4m_140370030

// @f4 0x1403700c0
namespace f4m_1403700c0 {
struct TreeNode_1403700c0 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_1403700c0* next;
};

struct NodePtr_1403700c0 {
    TreeNode_1403700c0* p;
    NodePtr_1403700c0(TreeNode_1403700c0* x) : p(x) {}
    NodePtr_1403700c0(const NodePtr_1403700c0& o) : p(o.p) {}
};

extern TreeNode_1403700c0 DAT_1436d42c0;
extern "C" void FUN_14036b170(void* tree, TreeNode_1403700c0* node, TreeNode_1403700c0** outInserted);

struct Owner_1403700c0 {
    uint8_t headerBlock[0x708];
    void* treeRoot;
    TreeNode_1403700c0* minNode;
};

static inline bool KeyLess_1403700c0(const TreeNode_1403700c0* a, const TreeNode_1403700c0* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x708)
void SpliceListToTree_1403700c0(Owner_1403700c0* owner, TreeNode_1403700c0** listHead) {
    TreeNode_1403700c0* node = *listHead;
    while (node != 0) {
        TreeNode_1403700c0* next = node->next;
        NodePtr_1403700c0 curMin = owner->minNode ? NodePtr_1403700c0(owner->minNode) : NodePtr_1403700c0(&DAT_1436d42c0);
        if (KeyLess_1403700c0(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_1403700c0* inserted;
        FUN_14036b170(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_1403700c0

// @f4 0x140370180
namespace f4m_140370180 {
struct TreeNode_140370180 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_140370180* next;
};

struct NodePtr_140370180 {
    TreeNode_140370180* p;
    NodePtr_140370180(TreeNode_140370180* x) : p(x) {}
    NodePtr_140370180(const NodePtr_140370180& o) : p(o.p) {}
};

extern TreeNode_140370180 DAT_1436d4280;
extern "C" void FUN_1400ef170(void* tree, TreeNode_140370180* node, TreeNode_140370180** outInserted);

struct Owner_140370180 {
    uint8_t headerBlock[0x90488];
    void* treeRoot;
    TreeNode_140370180* minNode;
};

static inline bool KeyLess_140370180(const TreeNode_140370180* a, const TreeNode_140370180* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x90488)
void SpliceListToTree_140370180(Owner_140370180* owner, TreeNode_140370180** listHead) {
    TreeNode_140370180* node = *listHead;
    while (node != 0) {
        TreeNode_140370180* next = node->next;
        NodePtr_140370180 curMin = owner->minNode ? NodePtr_140370180(owner->minNode) : NodePtr_140370180(&DAT_1436d4280);
        if (KeyLess_140370180(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_140370180* inserted;
        FUN_1400ef170(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_140370180

// @f4 0x140370240
namespace f4m_140370240 {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey DAT_1436d42c0;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* FUN_140370240(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&DAT_1436d42c0);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&DAT_1436d42c0);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = node;
            best = ref;
        }
        if (key < *ref.key)
            node = node->left;
        else if (key > *ref.key)
            node = node->right;
    }
    return result;
}
}   // namespace f4m_140370240

// @f4 0x140370370
namespace f4m_140370370 {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey DAT_1436d4280;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* FUN_140370370(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&DAT_1436d4280);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&DAT_1436d4280);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = node;
            best = ref;
        }
        if (key < *ref.key)
            node = node->left;
        else if (key > *ref.key)
            node = node->right;
    }
    return result;
}
}   // namespace f4m_140370370

// @f4 0x1403704a0
namespace f4m_1403704a0 {
struct SortKey
{
    uint64_t primary;
    uint64_t secondary;

    bool GreaterThan(const SortKey& other) const
    {
        const bool greaterSecondary = secondary > other.secondary;
        const bool equalPrimary = primary == other.primary;
        const bool greaterPrimary = primary > other.primary;
        return (greaterSecondary & equalPrimary) | greaterPrimary;
    }

    bool Equals(const SortKey& other) const
    {
        const bool equalSecondary = secondary == other.secondary;
        const bool equalPrimary = primary == other.primary;
        return equalSecondary & equalPrimary;
    }
};

struct SortedKeyTable
{
    SortKey entries[255];
    uint32_t parentPage;
    uint32_t previousPage;
    uint32_t nextPage;
    uint32_t countAndFlags;

    uint32_t LowerBound(const SortKey& key, uint32_t count) const;
    bool FUN_1403704a0(const SortKey& key, uint32_t& position) const;
};

inline uint32_t SortedKeyTable::LowerBound(const SortKey& key, uint32_t count) const
{
    uint32_t lower = 0;
    uint32_t upper = count;
    if (lower < upper)
    {
        do
        {
            const uint32_t middle = (lower + upper) / 2;
            if (!key.GreaterThan(entries[middle]))
                upper = middle;
            else
                lower = middle + 1;
        } while (lower < upper);
    }

    return upper;
}

bool SortedKeyTable::FUN_1403704a0(const SortKey& key, uint32_t& position) const
{
    const uint32_t count = countAndFlags & 0x7fffffffu;
    const uint32_t upper = LowerBound(key, count);
    position = upper;
    if (upper < count && entries[upper].Equals(key))
        return true;
    return false;
}
}   // namespace f4m_1403704a0

// @f4 0x140370560
namespace f4m_140370560 {
namespace BGSCombinedCellGeometryDB
{
    struct Data;
    struct DBTraits;
}

namespace BSResource
{
    // A lookup key: two words compared as one 64-bit value plus a third word compared on its own.
    struct ID
    {
        uint32_t id;
        uint32_t group;
        uint32_t variant;

        uint64_t GroupAndId() const
        {
            return (static_cast<uint64_t>(group) << 32) | id;
        }

        bool operator==(const ID& other) const
        {
            return (GroupAndId() == other.GroupAndId()) & (variant == other.variant);
        }
    };

    struct DAP;

    template <class TDB>
    struct EntryDB;

    template <class TTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class TData, class TArgs>
    struct Entry : public ID
    {
    };

    template <class TData, class TArgs, class TPolicy, int N>
    struct EntryCacheTraits
    {
    };

    template <class TTraits>
    struct REntryCache;

    typedef EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::DBTraits> > CellGeometryDBTraits;
    typedef Entry<BGSCombinedCellGeometryDB::Data*, CellGeometryDBTraits::CArgs> CellGeometryEntry;

    // An open-addressed table of entries: the bucket array, its power-of-two capacity and an entry count.
    // An empty bucket holds null; a removed entry is left behind as the tombstone the caller passes in.
    template <>
    struct REntryCache<EntryCacheTraits<BGSCombinedCellGeometryDB::Data*, CellGeometryDBTraits::CArgs, DAP, 64> >
    {
        uint64_t entryCount;
        CellGeometryEntry** buckets;
        uint32_t capacity;

    private:
        CellGeometryEntry** Search(const ID& arID, CellGeometryEntry* const apTombstone) const;
    };
}

typedef BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data*, BSResource::CellGeometryDBTraits::CArgs, BSResource::DAP, 64> > CellGeometryCache;

// src: PC_PDB_2019 0x140370560
// Probes the table for the ID and returns the bucket that holds it, or, when there is none, the bucket where the
// key should be inserted: the first empty or tombstone bucket met on the way. The probe sequence advances as
// index * 5 + 1 masked to the capacity, and at most capacity buckets are visited.
BSResource::CellGeometryEntry** CellGeometryCache::Search(const BSResource::ID& arID, BSResource::CellGeometryEntry* const apTombstone) const
{
    uint32_t remaining = capacity;
    const uint32_t hash = arID.id;
    const uint32_t mask = remaining - 1;
    BSResource::CellGeometryEntry** result = 0;
    uint32_t index = hash & mask;
    do
    {
        BSResource::CellGeometryEntry* entry = buckets[index];
        if (!entry)
        {
            if (!result)
                result = &buckets[index];
            remaining = 1;
        }
        else if (entry == apTombstone)
        {
            if (!result)
                result = &buckets[index];
            index = (index * 5 + 1) & mask;
        }
        else if (*entry == arID)
        {
            result = &buckets[index];
            remaining = 1;
        }
        else
        {
            index = (index * 5 + 1) & mask;
        }
    } while (--remaining);
    return result;
}
}   // namespace f4m_140370560

// @f4 0x140370620
namespace f4m_140370620 {
struct HashKey_140370620
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_140370620** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_140370620* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_140370620** FUN_140370620(HashTable* table, const HashKey_140370620* key, HashKey_140370620* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_140370620** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_140370620** slot = &table->entries[index];
        HashKey_140370620* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == removed) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(key);
            bool sameExtra = entry->extra == key->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace f4m_140370620

// @f4 0x140370730
namespace f4m_140370730 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_14036acd0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140370730(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_14036acd0(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140370730

// @f4 0x140370880
namespace f4m_140370880 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* FUN_14036ad30(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_140370880(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14036ad30(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140370880

// @f4 0x140370a10
namespace f4m_140370a10 {
struct TreeNode_140370a10 {
    uint64_t keys[6];
    TreeNode_140370a10* children[7];
    uint32_t keyCount;
};

struct TreeSplit_140370a10 {
    uint64_t key;
    TreeNode_140370a10* right;
    TreeSplit_140370a10() : right(0) {}
};

struct TreePosition_140370a10 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_140370a10(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_140370a10;
void* FUN_141b138a0(Tree_140370a10* tree, uint32_t blockSize);
bool FUN_1403608a0(Tree_140370a10* tree, TreeNode_140370a10* node, uint32_t& splitNeeded,
                   TreeSplit_140370a10& split, const uint64_t& key, const uint64_t& value,
                   TreePosition_140370a10& position, bool replace);

struct Tree_140370a10 {
    uint64_t unk00;
    uint32_t count;
    uint32_t capacity;
    TreeNode_140370a10* root;
    TreeNode_140370a10* freeList;

    TreeNode_140370a10* AllocNode() {
        TreeNode_140370a10* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_140370a10*)FUN_141b138a0(this, 0x80);
            capacity += 6;
        }
        return node;
    }
};

bool FUN_140370a10(Tree_140370a10* tree, const uint64_t& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_140370a10* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_140370a10* oldRoot = tree->root;
    TreeSplit_140370a10 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_140370a10 position(&found);
    bool inserted = FUN_1403608a0(tree, oldRoot, splitNeeded, split, key, value, position, true);
    if (splitNeeded) {
        TreeNode_140370a10* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_140370a10

// @f4 0x140370b30
namespace f4m_140370b30 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140370b30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140361a20(HashMap_140370b30* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_14036e290(HashMap_140370b30* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140370b30(HashMap_140370b30* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140361a20(map, map->entries, hash, key, value, &existed))
    {
        FUN_14036e290(map);
    }
}
}   // namespace f4m_140370b30

// @f4 0x140370bc0
namespace f4m_140370bc0 {
struct HashMap_140370bc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140361bf0(HashMap_140370bc0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14036e3a0(HashMap_140370bc0* map);

void FUN_140370bc0(HashMap_140370bc0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140361bf0(map, map->entries, keyHash, key, value, &result))
        FUN_14036e3a0(map);
}
}   // namespace f4m_140370bc0

// @f4 0x140370f30
namespace f4m_140370f30 {
struct Entry;
struct EntryMetadata;

struct EntrySlots
{
    Entry* entries[7];
    EntryMetadata* metadata[7];
};

void FUN_140370f30(EntrySlots* slots, uint32_t first, uint32_t end)
{
    const uint32_t count = end - first;
    if (count)
    {
        const size_t bytes = static_cast<size_t>(count) * sizeof(slots->entries[0]);
        Entry** entries = slots->entries + first;
        memmove_s(entries + 1, bytes, entries, bytes);
        const size_t firstSlot = first;
        memmove_s(&slots->metadata[firstSlot + 1], bytes, &slots->metadata[firstSlot], bytes);
    }
}
}   // namespace f4m_140370f30

// @f4 0x140370fd0
namespace f4m_140370fd0 {
namespace BGSCombinedCellGeometryDB {
struct CDXInfoKey {
    uint8_t data[16];
};
}

namespace BSBTreeFile {

template <class Key, unsigned int Capacity>
struct PageBasics {
    struct InteriorNode {
        BGSCombinedCellGeometryDB::CDXInfoKey KeyA[170];
        uint8_t pad0AA0[8];
        uint64_t uiPageIndexA[171];
    };

    static void ShiftRight(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd);
};

template <class Key, unsigned int Capacity>
// src: PC_PDB_2019 0x140370fd0
void PageBasics<Key, Capacity>::ShiftRight(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd)
{
    unsigned int count = auiEnd - auiStart;
    if (count) {
        unsigned int keyBytes = count << 4;
        unsigned int indexBytes = count << 3;
        memmove_s(apNode->KeyA + auiStart + 1, keyBytes, apNode->KeyA + auiStart, keyBytes);
        memmove_s(apNode->uiPageIndexA + auiStart + 1, indexBytes, apNode->uiPageIndexA + auiStart, indexBytes);
    }
}

template struct PageBasics<BGSCombinedCellGeometryDB::CDXInfoKey, 4096>;

}
}   // namespace f4m_140370fd0
