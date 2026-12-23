// src/f4staging/f4blk_140670000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1406772e0
namespace f4m_1406772e0 {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* FUN_141b138a0(SlotQueue* queue, unsigned long long size);

void** FUN_1406772e0(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(FUN_141b138a0(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1406772e0

// @f4 0x140677370
namespace f4m_140677370 {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* FUN_141b138a0(SlotQueue* queue, unsigned long long size);

void** FUN_140677370(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(FUN_141b138a0(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_140677370

// @f4 0x140677400
namespace f4m_140677400 {
// addr: 0x140677400
// src: public symbol name, PC_PDB_2019 0x140677400
// BSResource::Streamer<FaceGen coord data handle, 512>::ScheduleRequest(apReq)

struct StreamRequest_140677400
{
    unsigned __int64 KeyHigh;
    unsigned __int64 KeyLow;
    StreamRequest_140677400* pLeft;
    StreamRequest_140677400* pRight;
    StreamRequest_140677400** ppRoot;
    unsigned __int64 ParentAndBlack;
};

extern StreamRequest_140677400 DAT_1436d4240;

// Tree insert; the third argument receives the node the walk ended on.
void FUN_140673f70(StreamRequest_140677400*& arRoot, StreamRequest_140677400* apNode, StreamRequest_140677400*& arCurr);

// Key view of a request; a null request reads as the shared empty request.
struct StreamRequestKey_140677400
{
    const StreamRequest_140677400* pReq;

    StreamRequestKey_140677400() : pReq(&DAT_1436d4240) {}
    StreamRequestKey_140677400(const StreamRequest_140677400* apReq) : pReq(apReq) {}

    static const StreamRequest_140677400* Get(const StreamRequest_140677400* apReq)
    {
        StreamRequestKey_140677400 key = apReq ? StreamRequestKey_140677400(apReq) : StreamRequestKey_140677400();
        return key.pReq;
    }

    static bool KeyLess_140677400(const StreamRequest_140677400* apLhs, const StreamRequest_140677400* apRhs);
};

inline bool StreamRequestKey_140677400::KeyLess_140677400(const StreamRequest_140677400* apLhs, const StreamRequest_140677400* apRhs)
{
    return ((apLhs->KeyLow < apRhs->KeyLow) & (apLhs->KeyHigh == apRhs->KeyHigh)) | (apLhs->KeyHigh < apRhs->KeyHigh);
}

struct Streamer_140677400
{
    char pad0[0x10488];
    StreamRequest_140677400* pRoot;     // 0x10488
    StreamRequest_140677400* pLowest;   // 0x10490
};

void FUN_140677400(Streamer_140677400* apThis, StreamRequest_140677400* apReq)
{
    StreamRequest_140677400* pcurr;
    if (StreamRequestKey_140677400::KeyLess_140677400(StreamRequestKey_140677400::Get(apReq), StreamRequestKey_140677400::Get(apThis->pLowest)))
        apThis->pLowest = apReq;
    FUN_140673f70(apThis->pRoot, apReq, pcurr);
}
}   // namespace f4m_140677400

// @f4 0x140677490
namespace f4m_140677490 {
struct TreeNode_140677490 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_140677490* next;
};

struct NodePtr_140677490 {
    TreeNode_140677490* p;
    NodePtr_140677490(TreeNode_140677490* x) : p(x) {}
    NodePtr_140677490(const NodePtr_140677490& o) : p(o.p) {}
};

extern TreeNode_140677490 DAT_1436d4240;
extern "C" void FUN_140673f70(void* tree, TreeNode_140677490* node, TreeNode_140677490** outInserted);

struct Owner_140677490 {
    uint8_t headerBlock[0x10488];
    void* treeRoot;
    TreeNode_140677490* minNode;
};

static inline bool KeyLess_140677490(const TreeNode_140677490* a, const TreeNode_140677490* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x10488)
void SpliceListToTree_140677490(Owner_140677490* owner, TreeNode_140677490** listHead) {
    TreeNode_140677490* node = *listHead;
    while (node != 0) {
        TreeNode_140677490* next = node->next;
        NodePtr_140677490 curMin = owner->minNode ? NodePtr_140677490(owner->minNode) : NodePtr_140677490(&DAT_1436d4240);
        if (KeyLess_140677490(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_140677490* inserted;
        FUN_140673f70(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_140677490

// @f4 0x140677550
namespace f4m_140677550 {
struct TreeNode_140677550 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_140677550* next;
};

struct NodePtr_140677550 {
    TreeNode_140677550* p;
    NodePtr_140677550(TreeNode_140677550* x) : p(x) {}
    NodePtr_140677550(const NodePtr_140677550& o) : p(o.p) {}
};

extern TreeNode_140677550 DAT_1436d4200;
extern "C" void FUN_1400ef360(void* tree, TreeNode_140677550* node, TreeNode_140677550** outInserted);

struct Owner_140677550 {
    uint8_t headerBlock[0x11488];
    void* treeRoot;
    TreeNode_140677550* minNode;
};

static inline bool KeyLess_140677550(const TreeNode_140677550* a, const TreeNode_140677550* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x11488)
void SpliceListToTree_140677550(Owner_140677550* owner, TreeNode_140677550** listHead) {
    TreeNode_140677550* node = *listHead;
    while (node != 0) {
        TreeNode_140677550* next = node->next;
        NodePtr_140677550 curMin = owner->minNode ? NodePtr_140677550(owner->minNode) : NodePtr_140677550(&DAT_1436d4200);
        if (KeyLess_140677550(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_140677550* inserted;
        FUN_1400ef360(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_140677550

// @f4 0x140677610
namespace f4m_140677610 {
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

extern TreeKey DAT_1436d4240;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* FUN_140677610(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&DAT_1436d4240);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&DAT_1436d4240);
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
}   // namespace f4m_140677610

// @f4 0x140677740
namespace f4m_140677740 {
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

extern TreeKey DAT_1436d4200;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* FUN_140677740(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&DAT_1436d4200);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&DAT_1436d4200);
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
}   // namespace f4m_140677740

// @f4 0x140677870
namespace f4m_140677870 {
struct HashKey_140677870
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_140677870** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_140677870* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_140677870** FUN_140677870(HashTable* table, const HashKey_140677870* key, HashKey_140677870* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_140677870** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_140677870** slot = &table->entries[index];
        HashKey_140677870* entry = *slot;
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
}   // namespace f4m_140677870

// @f4 0x140677930
namespace f4m_140677930 {
struct HashKey_140677930
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_140677930** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_140677930* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_140677930** FUN_140677930(HashTable* table, const HashKey_140677930* key, HashKey_140677930* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_140677930** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_140677930** slot = &table->entries[index];
        HashKey_140677930* entry = *slot;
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
}   // namespace f4m_140677930

// @f4 0x140677b40
namespace f4m_140677b40 {
struct HashEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t key;
};

struct HashTable2048 {
    HashEntry* buckets[0x400];

    HashEntry* FUN_140677b40(uint64_t key);
};

HashEntry* HashTable2048::FUN_140677b40(uint64_t key) {
    const uint8_t* raw = reinterpret_cast<const uint8_t*>(this);
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(raw + 0x104a0);
    uint32_t idx = static_cast<uint32_t>((key >> 4) & 0x3ff);
    HashEntry* result = 0;
    for (uint32_t probes = 0x400; remaining != 0 && probes != 0; --probes) {
        HashEntry* entry = buckets[idx];
        if (!entry) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<HashEntry* const*>(raw + 0x10498)) {
            if (entry->key == key) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }
        idx = (idx * 5 + 1) & 0x3ff;
    }
    return result;
}
}   // namespace f4m_140677b40

// @f4 0x140677c50
namespace f4m_140677c50 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal_140677c50 {
    volatile long raw;
};

bool FUN_140677c50(LockVal_140677c50* lockVal, uint32_t* spinCount) {
    LockVal_140677c50 desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal_140677c50 expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*spinCount < 10000) {
            ++(*spinCount);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace f4m_140677c50

// @f4 0x140677cf0
namespace f4m_140677cf0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal_140677cf0 {
    volatile long raw;
};

bool FUN_140677cf0(LockVal_140677cf0* lockVal, uint32_t* spinCount) {
    LockVal_140677cf0 desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal_140677cf0 expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*spinCount < 10000) {
            ++(*spinCount);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace f4m_140677cf0

// @f4 0x140677db0
namespace f4m_140677db0 {
// A large manager with a cached object pointer.  src: reasoned name
struct Manager {
    uint8_t m_pad00[0x10490];
    void* m_cached;  // +0x10490
};

// Resolves the replacement object for the cached slot.  src: traced callee
extern "C" void* FUN_14066e160(void* object);
// Forwards the object to the manager's worker.  src: traced callee
extern "C" void FUN_140675b30(void* object);

// Refreshes the cached object when it matches, then processes the object.
// src: reasoned name
void SetCurrent(Manager* self, void* object)
{
    if (object == self->m_cached)
        self->m_cached = FUN_14066e160(object);

    FUN_140675b30(object);
}
}   // namespace f4m_140677db0

// @f4 0x140677e70
namespace f4m_140677e70 {
int FUN_140677e70(void* self)
{
    return 0;
}
}   // namespace f4m_140677e70

// @f4 0x140677e80
namespace f4m_140677e80 {
// Returns zero.
int FUN_140677e80() { return 0; }
}   // namespace f4m_140677e80

// @f4 0x140677e90
namespace f4m_140677e90 {
// A record whose dword at +0x0C carries a 3-bit state tag in bits 28-30.
struct Rec_140677e90 {
    int unk00;
    int unk04;
    int unk08;
    unsigned int state0c;
};

// The owning object; its database sub-object starts at +0x100.
struct Owner_140677e90 {
    int unk00;
};

bool FUN_141b6e600(Rec_140677e90* rec, bool flag, int arg4, Owner_140677e90* self);
void FUN_140673ba0(void* database, Rec_140677e90* rec, Owner_140677e90* self);

// Settles the record behind the pointer, lets the database take it over when
// the settling call did not, and returns 0 when the record is left in one of
// the two transient states; a null record returns 1.
int FUN_140677e90(Owner_140677e90* self, Rec_140677e90** pp, bool flag, int arg4)
{
    Rec_140677e90* rec = *pp;
    int ok = 1;
    if (rec != 0) {
        if (!FUN_141b6e600(rec, flag, arg4, self))
            FUN_140673ba0((char*)self + 0x100, rec, self);
        unsigned int state = rec->state0c & 0x70000000u;
        if (state == 0x30000000u || state == 0x40000000u)
            ok = 0;
    }
    return ok;
}
}   // namespace f4m_140677e90

// @f4 0x140677f10
namespace f4m_140677f10 {
struct RefOwner;

bool FUN_141b6e600(void* ref, bool flag, uint32_t type, void* owner);
void FUN_140673c50(void* list, void* ref, void* owner);

struct RefHolder
{
    void* ref;
};

struct Owner
{
    char pad[0x100];
    void* list;
};

int FUN_140677f10(Owner* owner, RefHolder* holder, bool flag, uint32_t type)
{
    int result = 1;
    void* ref = holder->ref;
    if (ref)
    {
        if (!FUN_141b6e600(ref, flag, type, owner))
        {
            FUN_140673c50(&owner->list, ref, owner);
        }
        uint32_t v = *(uint32_t*)((uint8_t*)ref + 0xc) & 0x70000000;
        if (v == 0x30000000 || v == 0x40000000)
            result = 0;
    }
    return result;
}
}   // namespace f4m_140677f10

// @f4 0x140677fb0
namespace f4m_140677fb0 {
extern "C" void FUN_1406709f0(void* self);

extern "C" void FUN_140677fb0(void* self, uint8_t* begin, uint8_t* end)
{
    if (begin == end) {
        return;
    }
    do {
        FUN_1406709f0(begin);
        begin += 0x88;
    } while (begin != end);
}
}   // namespace f4m_140677fb0
