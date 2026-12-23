// src/f4staging/f4blk_140000000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x140004050
namespace f4m_140004050 {
// Handle whose state lives in the top three bits of its word at +0x0c.
struct PendingHandleWord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t state0c;
};

// Result of the lookup: two pointers and a word.
struct LookupFound
{
    void*    pointer00;
    void*    pointer08;
    uint64_t unk10;
};

// Scoped text held while the handle is looked up.
struct LookupText
{
    void* data;
};

// Scratch space of one lookup: the found handle followed by its text.
struct LookupScratch
{
    LookupFound found;
    LookupText  text;
};

// Reference slot released by the shared release routine; it is declared and
// defined in this unit.
struct RefSlot;

typedef void RefReleaseFn(RefSlot* slot);
extern RefReleaseFn FUN_141b41e60;

// Shape of the shared text constructor.
typedef void TextInitFn(LookupText* text, const char* source);
extern TextInitFn FUN_141b41ca0;

void* FUN_140004ec0(uint8_t* arena, PendingHandleWord* object, LookupFound* found);
void FUN_140004930(uint8_t* arena, PendingHandleWord* object, LookupFound* found, bool flag);

// Moves the handle out of its pending state; non-zero when it ends up free.
uint32_t FUN_140004050(uint8_t* arena, PendingHandleWord** slot)
{
    PendingHandleWord* object = *slot;
    uint32_t result = 0;

    uint32_t state = object->state0c & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        uint8_t* handleArena = arena + 0x100;

        LookupScratch scratch;
        FUN_141b41ca0((LookupText*)&scratch.text, (const char*)slot);

        if (FUN_140004ec0(handleArena + 0x100, object, &scratch.found) != nullptr)
            FUN_140004930(handleArena, object, &scratch.found, false);

        FUN_141b41e60((RefSlot*)&scratch.text);

        state = object->state0c & 0x70000000;
        if (state != 0x30000000 && state != 0x40000000)
            result = 1;
    }

    return result;
}
}   // namespace f4m_140004050

// @f4 0x1400040f0
namespace f4m_1400040f0 {
// Handle whose state lives in the top three bits of its word at +0x0c.
struct HandleStateWord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t state0c;
};

void FUN_1400041b0(void* arena, HandleStateWord* object);

// Moves the handle out of its pending state; non-zero when it ends up free.
uint32_t FUN_1400040f0(uint8_t* arena, HandleStateWord** slot)
{
    HandleStateWord* object = *slot;
    uint32_t result = 0;

    uint32_t state = object->state0c & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(arena + 0x100, object);

        state = object->state0c & 0x70000000;
        if (state != 0x30000000 && state != 0x40000000)
            result = 1;
    }

    return result;
}
}   // namespace f4m_1400040f0

// @f4 0x1400041b0
namespace f4m_1400041b0 {
extern "C" {
void* FUN_1414a5c70();
void FUN_141b41d70(uint64_t* state, void* context);
void FUN_141b41ca0(uint64_t* state);
void* FUN_140004fe0(void* table, const void* key, void** result);
void FUN_140004ab0(void* self, const void* key, void** result, uint32_t flags);
void FUN_141b41e60(uint64_t* state);
}

void FUN_1400041b0(void* self, const void* key)
{
    struct {
        void* result;
        uint64_t contextState;
        uint64_t state;
    } locals;

    locals.result = 0;
    FUN_141b41d70(&locals.contextState, FUN_1414a5c70());
    FUN_141b41ca0(&locals.state);

    if (FUN_140004fe0(static_cast<uint8_t*>(self) + 0x100, key, &locals.result)) {
        FUN_140004ab0(self, key, &locals.result, 0);
    }

    FUN_141b41e60(&locals.state);
    FUN_141b41e60(&locals.contextState);
}
}   // namespace f4m_1400041b0

// @f4 0x140004270
namespace f4m_140004270 {
struct HashEntry {
    uint64_t key;
    void* value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_0;
    uint32_t bucketCount;
    uint64_t field_8;
    HashEntry* end;
};

// Walks the bucket chain selected by the hash and returns the entry whose key matches.
HashEntry* FUN_140004270(HashTable* table, HashEntry* buckets, uint32_t hash, uint64_t* key)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            HashEntry* node = entry;
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end);
        }
    }
    return found;
}
}   // namespace f4m_140004270

// @f4 0x1400042d0
namespace f4m_1400042d0 {
extern "C" void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);

struct HashEntry140 {
    uint64_t key;
    uint64_t value;
    HashEntry140* next;
};

struct HashTable140 {
    uint32_t size;
    uint32_t capacity;
    uint64_t reserved;
    HashEntry140* sentinel;
    uint8_t storage[0x180];
    HashEntry140* buckets;
};

bool FUN_140(HashTable140* table, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry140* buckets = table->buckets;
    HashEntry140* match = 0;
    if (buckets) {
        HashEntry140* entry = buckets + ((table->capacity - 1) & hash);
        if (entry && entry->next) {
            const uint64_t searchKey = *key;
            do {
                if (entry->key == searchKey) {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    const bool found = match != 0;
    if (found)
        *value = match->value;
    return found;
}
}   // namespace f4m_1400042d0

// @f4 0x140004370
namespace f4m_140004370 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_140004370 { uint64_t key; void* value; Entry_140004370* next; };

struct Table_140004370 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140004370* sentinel;
    uint8_t pad18[0x180];
    Entry_140004370* entries;

    __forceinline Entry_140004370* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_140004370* result = 0;
        if (entries) {
            Entry_140004370* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140004370 {
    uint8_t pad0[0x8];
    Table_140004370 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140004370(Owner_140004370* table, const uint64_t& key)
{
    void* value = 0;
    Entry_140004370* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140004370

// @f4 0x140004470
namespace f4m_140004470 {
// Hashes one 64-bit value and stores the result through the first pointer.
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t FUN_140004470(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140004470

// @f4 0x1400044c0
namespace f4m_1400044c0 {
namespace BSStaticTriShapeDB { struct CpuBuffer; struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BSStaticTriShapeDB::CpuBuffer*,
            BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >,
    16384> Traits_1400044c0;

extern "C" const Traits_1400044c0::StreamRequest DAT_1436cb0c0;

template <>
inline Traits_1400044c0::StreamRequestKey Traits_1400044c0::RBTNodeAccess::GetKey(const Traits_1400044c0::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&DAT_1436cb0c0);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1400044c0
template <>
void BSTIntrusiveRBTree<
    Traits_1400044c0::StreamRequest,
    Traits_1400044c0::StreamRequestKey,
    Traits_1400044c0::RBTNodeAccess>::Insert(
    Traits_1400044c0::StreamRequest*& arpTreeRoot,
    Traits_1400044c0::StreamRequest* apInsertNode,
    Traits_1400044c0::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_1400044c0::StreamRequest* pparent;
    Traits_1400044c0::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_1400044c0::StreamRequestKey& insertKey = Traits_1400044c0::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_1400044c0::StreamRequestKey& curKey = Traits_1400044c0::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits_1400044c0::StreamRequest* cur = apInsertNode;
        Traits_1400044c0::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_1400044c0::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_1400044c0::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_1400044c0::StreamRequest* grandParent = Traits_1400044c0::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_1400044c0

// @f4 0x1400046b0
namespace f4m_1400046b0 {
class BSAnimationDBData;
namespace BShkbHkxDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BSAnimationDBData*,
            BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BShkbHkxDB::DBTraits> >,
    1024> Traits_1400046b0;

extern "C" const Traits_1400046b0::StreamRequest DAT_1436cb080;

template <>
inline Traits_1400046b0::StreamRequestKey Traits_1400046b0::RBTNodeAccess::GetKey(const Traits_1400046b0::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&DAT_1436cb080);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1400046b0
template <>
void BSTIntrusiveRBTree<
    Traits_1400046b0::StreamRequest,
    Traits_1400046b0::StreamRequestKey,
    Traits_1400046b0::RBTNodeAccess>::Insert(
    Traits_1400046b0::StreamRequest*& arpTreeRoot,
    Traits_1400046b0::StreamRequest* apInsertNode,
    Traits_1400046b0::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_1400046b0::StreamRequest* pparent;
    Traits_1400046b0::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_1400046b0::StreamRequestKey& insertKey = Traits_1400046b0::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_1400046b0::StreamRequestKey& curKey = Traits_1400046b0::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits_1400046b0::StreamRequest* cur = apInsertNode;
        Traits_1400046b0::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_1400046b0::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_1400046b0::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_1400046b0::StreamRequest* grandParent = Traits_1400046b0::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_1400046b0

// @f4 0x1400048a0
namespace f4m_1400048a0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, int* lockState);

// Hands out the allocator instance, taking its lock first unless it is already set up.
void* FUN_1400048a0()
{
    void* allocator = &DAT_1438cc980;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return allocator;
}
}   // namespace f4m_1400048a0

// @f4 0x140004c30
namespace f4m_140004c30 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct ResourceLock {
    volatile long lockWord;

    void FUN_140004c30();
};

void ResourceLock::FUN_140004c30()
{
    uint32_t attempts = 0;
    while (_InterlockedCompareExchange(&lockWord, 1, 0) != 0) {
        unsigned long milliseconds;
        if (attempts < 10000) {
            ++attempts;
            milliseconds = 0;
        } else {
            milliseconds = 1;
        }
        Sleep(milliseconds);
    }
    _mm_mfence();
}
}   // namespace f4m_140004c30

// @f4 0x140004c90
namespace f4m_140004c90 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Spins until the lock's owning-thread word is claimed, backing off through Sleep:
// yields while spinning, sleeps a millisecond once the spin budget is spent.
void FUN_140004c90(BSSpinLock* lock)
{
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)&lock->owningThread, 1, 0) != 0) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
}
}   // namespace f4m_140004c90

// @f4 0x140004d30
namespace f4m_140004d30 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue_140004d30 {
    void* slots[32768];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_140004d30(RingQueue_140004d30* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7fff);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7fff] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_140004d30

// @f4 0x140004df0
namespace f4m_140004df0 {
struct RingQueueCursor140004df0 {
    __declspec(align(128)) volatile long sequence;
};

struct PointerRingQueue140004df0 {
    static const uint32_t capacity = 2048;
    void* slots[capacity];
    RingQueueCursor140004df0 readClaimed;
    RingQueueCursor140004df0 readCompleted;
    RingQueueCursor140004df0 writeCompleted;
};

// src: reasoned name from claiming a readable ring slot and advancing the completed reads.
void* PopPointerRingQueue_140004df0(PointerRingQueue140004df0* queue)
{
    const uint32_t slotMask = PointerRingQueue140004df0::capacity - 1;
    long claimed = queue->readClaimed.sequence;
    while (claimed != queue->writeCompleted.sequence) {
        const long next = static_cast<long>(static_cast<uint32_t>(claimed) + 1);
        if (_InterlockedCompareExchange(&queue->readClaimed.sequence, next, claimed) == claimed) {
            const uint32_t index = static_cast<uint32_t>(claimed) & slotMask;
            void*& slot = queue->slots[index];
            void* item = slot;
            slot = nullptr;

            long completed = queue->readCompleted.sequence;
            while (!queue->slots[static_cast<uint32_t>(queue->readCompleted.sequence) & slotMask]) {
                if (queue->readCompleted.sequence == queue->readClaimed.sequence) {
                    break;
                }
                const long nextCompleted = static_cast<long>(static_cast<uint32_t>(completed) + 1);
                if (_InterlockedCompareExchange(&queue->readCompleted.sequence, nextCompleted, completed) != completed) {
                    break;
                }
                completed = queue->readCompleted.sequence;
            }
            return item;
        }
        claimed = queue->readClaimed.sequence;
    }

    return nullptr;
}
}   // namespace f4m_140004df0

// @f4 0x140004eb0
namespace f4m_140004eb0 {
// Empty function. // src: reasoned name

void __stdcall NoOp()
{
}
}   // namespace f4m_140004eb0

// @f4 0x140004ec0
namespace f4m_140004ec0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// One entry of the store: a tree node whose slot points back into the store's
// bucket array, and whose next pointer links the release list.
struct StoreEntry
{
    uint8_t unk00[0x10]; // 00
    StoreEntry* unk10;   // 10
    StoreEntry* next;    // 18
    uint8_t unk20[0x10]; // 20
    void** slot;         // 30
    uint64_t key;        // 38
};

// The store: open-addressed buckets, the lock and the bookkeeping behind it.
struct Store
{
    uint8_t unk00000[0x240400]; // 000000
    BSSpinLock lock;            // 240400
    uint8_t unk240408[0x88];    // 240408
    StoreEntry* reserved;       // 240490
    StoreEntry* empty;          // 240498
    uint32_t liveCount;         // 2404A0
};

void FUN_140003b90(Store* store, StoreEntry** released);
StoreEntry* FUN_140006f70(Store* store, uint64_t handle);
uint64_t FUN_140003780(Store* store, StoreEntry* entry, void* out);
StoreEntry* FUN_140001690(StoreEntry* entry);
void FUN_1400064a0(StoreEntry* entry);
void FUN_140006210(Store* store, StoreEntry** released);

// Flushes the pending entries into the buckets, then retires the one entry that
// belongs to the given handle and hands it, with everything the flush could not
// place, to the release pass.
uint64_t FUN_140004ec0(Store* store, uint64_t handle, void* out)
{
    uint64_t key = 0;
    StoreEntry* released = 0;
    FUN_140003b90(store, &released);

    BSSpinLock* lock = &store->lock;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(reinterpret_cast<long*>(&lock->owningThread), 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    StoreEntry* entry = FUN_140006f70(store, handle);
    if (entry)
    {
        key = FUN_140003780(store, entry, out);
        if (entry == store->reserved)
            store->reserved = FUN_140001690(entry);
        FUN_1400064a0(entry);
        *entry->slot = (&store->empty)[0];
        StoreEntry* previous = released;
        entry->slot = 0;
        --store->liveCount;
        released = entry;
        entry->next = previous;
    }

    if (lock)
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&lock->owningThread), 0);
    }

    FUN_140006210(store, &released);
    return key;
}
}   // namespace f4m_140004ec0

// @f4 0x140004fe0
namespace f4m_140004fe0 {
// Sleep is the Win32 one, reached through the import table.
extern "C" __declspec(dllimport) void Sleep(unsigned long milliseconds);

// One entry of the pool's hash index.
struct PoolNode {
    char pad00[0x10];
    PoolNode* left;        // 0x10
    PoolNode* right;       // 0x18
    char pad20[0x10];
    PoolNode** bucket;     // 0x30
    uint64_t key;          // 0x38
};

// The 24-byte payload stored for each entry.
struct PoolValue {
    uint64_t words[3];
};

extern "C" void FUN_140003d00(void* owner, PoolNode** removed);
extern "C" PoolNode* FUN_140006ff0(void* owner, uint64_t key);
extern "C" uint64_t FUN_140003800(void* owner, PoolNode* node, PoolValue* value);
extern "C" PoolNode* FUN_140001700(PoolNode* node);
extern "C" void FUN_140006640(PoolNode* node);
extern "C" void FUN_140006310(void* owner, PoolNode** removed);

// A fixed-size, keyed pool: a spin-locked open-addressed index over a pool of entries that are also threaded
// through an ordered tree.  src: reasoned name
class PoolMap {
public:
    uint64_t Remove(uint64_t key, PoolValue* value);

private:
    char pad00000[0x22400];
    BSSpinLock lock;       // 0x22400
    char pad22408[0x88];
    PoolNode* root;        // 0x22490
    PoolNode* sentinel;    // 0x22498
    uint32_t count;        // 0x224a0
};

uint64_t PoolMap::Remove(uint64_t key, PoolValue* value)
{
    uint64_t result = 0;
    PoolNode* removed = NULL;
    FUN_140003d00(this, &removed);

    BSSpinLock* lock = &this->lock;
    uint32_t spin = 0;
    if (_InterlockedCompareExchange((long*)&lock->owningThread, 1, 0) != 0) {
        do {
            if (spin < 10000) {
                ++spin;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } while (_InterlockedCompareExchange((long*)&lock->owningThread, 1, 0) != 0);
    }
    _mm_mfence();

    PoolNode* node = FUN_140006ff0(this, key);
    if (node) {
        result = FUN_140003800(this, node, value);
        if (node == root)
            root = FUN_140001700(node);
        FUN_140006640(node);

        // The index leaves a tombstone behind, the entry goes back through the pending list.
        PoolNode*& tombstone = sentinel;
        *node->bucket = tombstone;
        PoolNode* old = removed;
        node->bucket = NULL;
        --count;
        removed = node;
        node->right = old;
    }

    // Release the guard; a null lock is a no-op.
    if (lock) {
        _mm_mfence();
        _InterlockedExchange((long*)&lock->owningThread, 0);
    }

    FUN_140006310(this, &removed);
    return result;
}
}   // namespace f4m_140004fe0
