// src/f4staging/f4blk_141c90000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <new>
#include <stdlib.h>
#include <string.h>

// @f4 0x141c91020
namespace f4m_141c91020 {
// Stand-in for the model database entry resource; only the fields this
// function reaches are modelled.
struct ModelDBEntryDB {
    char reserved[0x100];
    char entries;                  // offset 0x100
    char reserved2[0x88600 - 1];
    char table;                    // offset 0x88700
};

extern "C" void FUN_141c8f7d0(void* a, void* b);

void FUN_141c91020(char* self) {
    char* p = self + 0x100;
    FUN_141c8f7d0(p + 0x88600, &p);
}
}   // namespace f4m_141c91020

// @f4 0x141c91050
namespace f4m_141c91050 {
extern unsigned char DAT_145e4fce0[];
extern void* DAT_1458cd0a0;
void* FUN_141c8fcd0(void*);

void FUN_141c91050()
{
    if (DAT_1458cd0a0 == 0)
    {
        DAT_1458cd0a0 = FUN_141c8fcd0(DAT_145e4fce0);
    }
}
}   // namespace f4m_141c91050

// @f4 0x141c91080
namespace f4m_141c91080 {
extern unsigned char DAT_145e4fce0[];
extern void* DAT_1458cd0a0;
void* FUN_141c8fcd0(void*);

void FUN_141c91080()
{
    if (DAT_1458cd0a0 == 0)
    {
        DAT_1458cd0a0 = FUN_141c8fcd0(DAT_145e4fce0);
    }
}
}   // namespace f4m_141c91080

// @f4 0x141c910b0
namespace f4m_141c910b0 {
// BSResource::EntryDB<BSModelDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSModelDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSModelDB_DBTraits();
};

extern BSResource_EntryDBBSModelDB_DBTraits* g_1458cd0a0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BSModelDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBSModelDB_DBTraitsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSModelDB_DBTraitsSDM::KillSDM()
{
    if (g_1458cd0a0) {
        g_1458cd0a0->~BSResource_EntryDBBSModelDB_DBTraits();
        g_1458cd0a0 = nullptr;
    }
}
}   // namespace f4m_141c910b0

// @f4 0x141c910e0
namespace f4m_141c910e0 {
// BSResource::EntryDB<BSModelDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSModelDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSModelDB_DBTraits();
};

extern BSResource_EntryDBBSModelDB_DBTraits* g_1458cd0a0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSModelDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSModelDB::DBTraits>>>>
struct BSResource_EntryDBBSModelDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSModelDB_DBTraitsSDMBase::KillSDM()
{
    if (g_1458cd0a0) {
        g_1458cd0a0->~BSResource_EntryDBBSModelDB_DBTraits();
        g_1458cd0a0 = nullptr;
    }
}
}   // namespace f4m_141c910e0

// @f4 0x141c91380
namespace f4m_141c91380 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

struct Object2
{
    uint8_t pad0[0x20];
    Object5* m20; // +0x20
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1(void*);
    int m8; // +0x8
};


void* FUN_140195840(void*, Object2*);
void* FUN_141b6dca0(Object2*);
Object2* FUN_141c90580(void*, void*, void*, void*);

int FUN_141c91380(Object* arNameID, void* arData, Object3* arResult, void* apArg1)
{
    Object2* result = (Object2*)(FUN_141c90580(&arNameID->m80, arData, arResult, apArg1));
    FUN_140195840(apArg1, result);
    if ((void*)result->m20 != (void*)arResult->m0)
    {
        void* value5 = arResult->m0;
        Object5* value6 = result->m20;
        if (arResult->m0 != 0)
        {
            void* value3 = result->m20;
            void* value4 = arResult->m0;
            _InterlockedIncrement((long*)&arResult->m0->m8);
            value5 = value4;
            value6 = (Object5*)value3;
        }
        result->m20 = (Object5*)value5;
        if (value6 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value6->m8);
            if (count0 == 0)
            {
                value6->vf1(value5);
            }
        }
    }
    FUN_141b6dca0(result);
    return 0;
}
}   // namespace f4m_141c91380

// @f4 0x141c913f0
namespace f4m_141c913f0 {
class NiTexture_141c913f0;

template <class T>
struct BSTAtomicValue_141c913f0
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

struct EntryTexture_141c913f0
{
    enum
    {
        STATE_MASK = 0x70000000
    };

    EntryTexture_141c913f0* FUN_141c913f0();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue_141c913f0<volatile long> uiCtrl;
};

// src: PC_PDB_2019 0x141c913f0
EntryTexture_141c913f0* EntryTexture_141c913f0::FUN_141c913f0()
{
    EntryTexture_141c913f0* pResult = 0;
    unsigned int uiOld = uiCtrl.value;
    unsigned int uiState = uiOld & STATE_MASK;
    while (!pResult && !((uiState + 0xD0000000u) & 0xEFFFFFFFu))
    {
        unsigned int uiPrev = uiCtrl.CompareExchange(uiOld, uiOld + 1);
        if (uiPrev == uiOld)
            pResult = this;
        uiOld = uiPrev;
        uiState = uiOld & STATE_MASK;
    }
    return pResult;
}
}   // namespace f4m_141c913f0

// @f4 0x141c91440
namespace f4m_141c91440 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace BGSCombinedCellGeometryDB {
    class Data;
    struct DBTraits;
}

namespace BSResource {

    inline unsigned int CompareExchange_14036f210(volatile long& arDest, volatile unsigned int auiNew, volatile unsigned int auiOld)
    {
        return _InterlockedCompareExchange(&arDest, auiNew, auiOld);
    }

    template <class T_DBTraits>
    class EntryDB;

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits {
        struct CArgs;
    };

    template <class T, class T_CArgs>
    class Entry {
     public:
        enum {
            STATE_MASK = 0x70000000
        };

        Entry* ReplicateIfAvailableOrBusy_141c91440();

        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        volatile long uiCtrl;
    };

}  // namespace BSResource

// src: PC_PDB_2019 0x141c91440
template <>
BSResource::Entry<BGSCombinedCellGeometryDB::Data*,
                  BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
                                            BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>*
BSResource::Entry<BGSCombinedCellGeometryDB::Data*,
                  BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
                                            BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>::
    ReplicateIfAvailableOrBusy_141c91440()
{
    Entry* pResult = 0;
    unsigned int uiCtrl = this->uiCtrl;
    unsigned int uiState = uiCtrl & STATE_MASK;
    while (uiState == 0x10000000 || uiState == 0x20000000 || uiState == 0x30000000 || uiState == 0x40000000) {
        unsigned int uiPrev = CompareExchange_14036f210(this->uiCtrl, uiCtrl + 1, uiCtrl);
        if (uiPrev == uiCtrl)
            pResult = this;
        uiCtrl = uiPrev;
        uiState = uiCtrl & STATE_MASK;
        if (pResult)
            break;
    }
    return pResult;
}
}   // namespace f4m_141c91440

// @f4 0x141c91490
namespace f4m_141c91490 {
// FUN_141c91490: forwards a request to FUN_1401982f0 on the owner's member, adding a value that FUN_141b6f0e0 builds in
// a local buffer; when the answer is 6, also calls the function the global DAT_1436d8c38 points to. Returns the answer.
// The owner, its member and the buffer are private stand-ins in own words.

struct Buffer
{
    uint8_t unknown000[0x10];
};

class Value;

struct Member
{
    uint8_t unknown000[0x8];
};

struct Owner
{
    uint8_t unknown000[0x100];
    Member member;
};

Value* FUN_141b6f0e0(Buffer* buffer);
uint32_t FUN_1401982f0(Member* member, void* first, Value* value, void* second, bool flag, uint32_t number, void* third);
extern void (*DAT_1436d8c38)();

uint32_t FUN_141c91490(Owner* owner, void* first, void* second, bool flag, uint32_t number, void* third)
{
    Buffer buffer;
    uint32_t result = FUN_1401982f0(&owner->member, first, FUN_141b6f0e0(&buffer), second, flag, number, third);
    if (result == 6)
        DAT_1436d8c38();
    return result;
}
}   // namespace f4m_141c91490

// @f4 0x141c91520
namespace f4m_141c91520 {
struct Object;

struct Local
{
    uint8_t unknown000[0x10];
};

Local* FUN_141b6f0e0(Local* local);

void FUN_1401982f0(Object* object, void* source, Local* local, void* context, bool flag, uint32_t value, uint64_t extra);

void FUN_141c91520(Object* object, void* source, void* context, bool flag, uint32_t value, uint64_t extra)
{
    Local local;
    FUN_1401982f0(object, source, FUN_141b6f0e0(&local), context, flag, value, extra);
}
}   // namespace f4m_141c91520

// @f4 0x141c91590
namespace f4m_141c91590 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class NiNode;
template<class T> class NiPointer;
namespace BSModelDB { struct DBTraits; }
namespace BSResource {
template<class Traits> class EntryDB;
template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template<class Payload, class Args> class Entry;
template<class T, class DB> class RHandleType;
template<class Handle, unsigned Capacity> class Streamer;
typedef EntryDB<BSModelDB::DBTraits> ModelDBType;
typedef EntryDBTraits<BSModelDB::DBTraits, ModelDBType>::CArgs ModelArgs;
typedef RHandleType<Entry<NiPointer<NiNode>, ModelArgs>, ModelDBType> ModelHandle;
typedef Streamer<ModelHandle, 4096> ModelStreamer;


enum { RequestCapacity = 4096, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};

extern StreamRequest DAT_1436cb580;
extern StreamRequest* FUN_141c91a40(StreamRequest*, const StreamRequestKey&);
extern void FUN_14000ecd0(StreamRequest*);
extern void FUN_14000e120(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* FUN_14000e4d0(IncomingQueue*);
extern void FUN_14000ebd0(ModelStreamer*, StreamRequest**);

template<> class Streamer<ModelHandle, 4096> {
public:
    void Reschedule(unsigned aOld, unsigned aNew);
    StreamRequest* pTableA[TableCapacity];
    struct {
        StreamRequest requestPool[RequestCapacity];
        IncomingQueue incoming, freeRequests;
    } Queue;
    unsigned char CArgsA[RequestCapacity][24];
    BSNonReentrantSpinLock SchedProtect;
    __declspec(align(64)) StreamRequest RescheduleSearchRequest;
    unsigned IDGen;
    StreamRequest *pRoot, *pLowest, *pTombstone;
    unsigned TableActive;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&DAT_1436cb580);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(pLowest)) {
            pLowest = item;
        }
        StreamRequest* result;
        FUN_14000e120(&pRoot, item, &result);
    }
    void retire(StreamRequest* item, RequestList& pdead) {
        StreamRequest* const& tombstone = pTombstone;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = pdead.head;
        item->slot = 0;
        --TableActive;
        pdead.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!pTableA[probe] || pTableA[probe] == pTombstone) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &pTableA[slot];
        *item->slot = item;
        ++TableActive;
    }
};

// src: PC_PDB_2019 0x141c91590
void ModelStreamer::Reschedule(unsigned aOld, unsigned aNew) {
    RequestList pdead;
    {
        QueueGuard guard(SchedProtect);
        RescheduleSearchRequest.setPriority(aNew + 1);
        StreamRequest* pending = 0;
        StreamRequestKey keyAtNewPriority(&RescheduleSearchRequest);
        StreamRequest* item = FUN_141c91a40(pRoot, keyAtNewPriority);
        while (item && item->priority() <= aOld) {
            StreamRequest* next = item->successor();
            if (item == pLowest) {
                pLowest = next;
            }
            FUN_14000ecd0(item);
            if (item->active()) {
                item->setPriority(aNew);
                item->right = pending;
                pending = item;
            } else {
                retire(item, pdead);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            insert(node);
            node = next;
        }
        while (StreamRequest* entry = FUN_14000e4d0(&Queue.incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > aNew && priority <= aOld) {
                    entry->setPriority(aNew);
                }
                insert(entry);
                indexRequest(entry);
            } else {
                pdead.push(entry);
            }
        }
        guard.release();
    }
    FUN_14000ebd0(this, &pdead.head);
}

} // namespace BSResource
}   // namespace f4m_141c91590

// @f4 0x141c91980
namespace f4m_141c91980 {
struct TreeNode_141c91980 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_141c91980* next;
};

struct NodePtr_141c91980 {
    TreeNode_141c91980* p;
    NodePtr_141c91980(TreeNode_141c91980* x) : p(x) {}
    NodePtr_141c91980(const NodePtr_141c91980& o) : p(o.p) {}
};

extern TreeNode_141c91980 DAT_1436cb580;
extern "C" void FUN_14000e120(void* tree, TreeNode_141c91980* node, TreeNode_141c91980** outInserted);

struct Owner_141c91980 {
    uint8_t headerBlock[0x88488];
    void* treeRoot;
    TreeNode_141c91980* minNode;
};

static inline bool KeyLess_141c91980(const TreeNode_141c91980* a, const TreeNode_141c91980* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x88488)
void SpliceListToTree_141c91980(Owner_141c91980* owner, TreeNode_141c91980** listHead) {
    TreeNode_141c91980* node = *listHead;
    while (node != 0) {
        TreeNode_141c91980* next = node->next;
        NodePtr_141c91980 curMin = owner->minNode ? NodePtr_141c91980(owner->minNode) : NodePtr_141c91980(&DAT_1436cb580);
        if (KeyLess_141c91980(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_141c91980* inserted;
        FUN_14000e120(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_141c91980

// @f4 0x141c91a40
namespace f4m_141c91a40 {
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

extern TreeKey DAT_1436cb580;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* FUN_141c91a40(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&DAT_1436cb580);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&DAT_1436cb580);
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
}   // namespace f4m_141c91a40

// @f4 0x141c91bc0
namespace f4m_141c91bc0 {
// RTTI names this virtual slot EntryDB of BSResource::UDBTraits<BSModelDB>.
// It is a plain stub: report no entry.
int FUN_141c91bc0()
{
    return 0;
}
}   // namespace f4m_141c91bc0

// @f4 0x141c91bd0
namespace f4m_141c91bd0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

__declspec(noalias) void FUN_141b10830(uint32_t* __restrict, uint64_t, uint32_t);
__int64 FUN_141c92260();
__declspec(noalias) bool FUN_141c92660(__int64, __int64, uint32_t, Setting* const* __restrict, void (* const* __restrict)(const Setting&), __int64);
void FUN_141c92e30(__int64);

void FUN_141c91bd0(Setting* pSetting, void (*apFn)(const Setting&))
{
    Setting* v1006;
    void (*v1005)(const Setting&);
    __int64 v1011;
    unsigned int v1037;
    __int64 v1038;
    __int64 v1043;
    __int64 v1048;
    __int64 v1057;
    __int64 v1071;
    unsigned char v1081;
    __int64 v1100;
    __int64 v1112;
    __int64 v1126;
    unsigned int v1127;
    unsigned int v1128;
    unsigned int v1129;
    __int64 v1130;
    __int64 v1131;
    __int64 v1132;
    __int64 v1133;
    __int64 v1134;
    __int64 v1138;
    __int64 v1139;
    __int64 v1144;
    __int64 t26;
    __int64 t27;
    if (pSetting == 0) return;
    v1005 = apFn;
    v1006 = pSetting;
    if (apFn != 0) {
        {
            uint32_t v_lh3;
            char v_lh2;
            v1011 = (__int64)FUN_141c92260();
            v1043 = (__int64)(v1011 + (__int64)8);
            FUN_141b10830(&v_lh3, (uint64_t)v1006, 0);
            v1037 = v_lh3;
            v1038 = (__int64)(*(__int64*)((char*)(v1043) + 32));
            v1048 = FUN_141c92660(v1043, v1038, v1037, &pSetting, &apFn, (__int64)&v_lh2);
            if ((unsigned char)(v1048) == (unsigned char)0) {
                do {
                    v1057 = (__int64)(v1043);
                    FUN_141c92e30((__int64)(v1057));
                    v1071 = (__int64)(*(__int64*)((char*)(v1043) + 32));
                    v1081 = FUN_141c92660(v1043, v1071, v1037, &pSetting, &apFn, (__int64)&v_lh2);
                } while (v1081 == (unsigned char)0);
            }
        }
        v1005(*v1006);
        return;
    }
    v1100 = (__int64)FUN_141c92260();
    v1112 = (__int64)(v1100);
    FUN_141b10830((uint32_t*)&pSetting, (uint64_t)v1006, 0);
    v1126 = (__int64)(*(__int64*)((char*)(v1112) + 40));
    if (v1126 != (__int64)0) {
        v1127 = (unsigned int)(*(unsigned int*)((char*)(v1112) + 12));
        v1128 = (unsigned int)(*(uint32_t*)&pSetting);
        v1129 = (unsigned int)(v1127 - (unsigned int)1);
        v1130 = (__int64)(v1129 & v1128);
        t26 = (__int64)(v1130 << (int)1);
        v1131 = (__int64)(v1130 + t26);
        t27 = (__int64)(v1131 << (int)3);
        v1132 = (__int64)(v1126 + t27);
        if ((__int64)*(__int64*)((char*)(v1126) + (v1131)*8 + 16) != (__int64)0) {
            v1133 = 0;
            v1134 = 0;
            L141c91ce2:;
            if ((__int64)*(__int64*)((char*)(v1132)) != (__int64)v1006) {
                v1134 = (__int64)(v1132);
                v1132 = (__int64)(*(__int64*)((char*)(v1132) + 16));
                if (v1132 != (__int64)*(__int64*)((char*)(v1112) + 24)) goto L141c91ce2;
                return;
            }
            v1138 = (__int64)(*(__int64*)((char*)(v1132) + 16));
            v1139 = (__int64)(*(__int64*)((char*)(v1112) + 24));
            if (v1138 == v1139) {
                if (v1134 != (__int64)0) {
                    *(__int64*)((char*)(v1134) + 16) = (__int64)(v1139);
                }
                *(__int64*)((char*)(v1132) + 16) = (__int64)(v1133);
                *(int*)((char*)(v1112) + 16) += (int)1;
                return;
            }
            v1144 = (__int64)(v1138);
            *(__int64*)((char*)(v1132) + 16) = (__int64)(v1133);
            memcpy_s((void*)v1132, 24, (const void*)v1144, 24);
            *(__int64*)((char*)(v1138) + 16) = (__int64)(v1133);
            *(int*)((char*)(v1112) + 16) += (int)1;
        }
    }
}
}   // namespace f4m_141c91bd0

// @f4 0x141c91d60
namespace f4m_141c91d60 {
extern "C" int __cdecl atexit(void (__cdecl*)(void));
extern "C" void __cdecl DAT_142bfe350(void);

extern unsigned int DAT_145edb518;
extern volatile uint64_t DAT_145edb4f4;
extern uint32_t DAT_145edb4fc;
extern void* DAT_145edb500;
extern void* __restrict DAT_145edb510;
extern uint8_t DAT_145edb4f0;
extern uint8_t DAT_14384d494;

struct Object3;

struct MatchFunctor
{
    void* fn;
    ~MatchFunctor() throw() {}
};

void FUN_141b10830(uint32_t*, uint64_t, uint32_t);
void FUN_141c923f0(Object3*, void*, uint32_t, void*, void*);

__forceinline void Help_1()
{
    atexit(&DAT_142bfe350);
}

__forceinline void Help_2()
{
    DAT_145edb4f4 = 0;
}

void FUN_141c91d60(Setting* __restrict pSetting, void (__cdecl* apFn)(const Setting&))
{
    int64_t key;
    MatchFunctor functor;
    
    key = (uint64_t)pSetting;

    if ((int32_t)((DAT_145edb518 & 1)) == 0)
    {
        Help_2();
        DAT_145edb518 |= 1;
        DAT_145edb4fc = 0;
        DAT_145edb500 = &DAT_14384d494;
        DAT_145edb510 = 0;
        Help_1();
    }

    
    (&functor.fn)[0] = (void*)apFn;

    
    uint32_t crc;
    FUN_141b10830(&crc, key, 0);
    FUN_141c923f0((Object3*)&DAT_145edb4f0, DAT_145edb510, (int)crc, (void*)&pSetting, (void*)&functor);
}
}   // namespace f4m_141c91d60

// @f4 0x141c91e10
namespace f4m_141c91e10 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 aValue, unsigned int aStart);
}

// Handler invoked when a setting changes.
typedef void (*SettingHandler)(const Setting&);

// Minimal private view of the engine's scatter-table hash map keyed by setting address.
struct SettingHandlerEntry {
    const Setting* pKey;
    SettingHandler pHandler;
    SettingHandlerEntry* pNext;
};

extern char DAT_14384d494;  // end-of-chain sentinel marker

struct SettingHandlerTable {
    unsigned int uiUnknown00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    SettingHandlerEntry* pEOL;
    void* pUnknown18;
    SettingHandlerEntry* pEntries;

    SettingHandlerTable() : uiCapacity(0), uiFree(0), uiLastFree(0),
        pEOL((SettingHandlerEntry*)&DAT_14384d494), pEntries(0) {}
    ~SettingHandlerTable();

    // inlined at its call sites in the game
    __forceinline bool Find(const Setting* const& arKey, SettingHandler& arOut) {
        SettingHandlerEntry* pEntry = FindEntry(arKey);
        bool bFound = pEntry != 0;
        if (bFound) arOut = pEntry->pHandler;
        return bFound;
    }
    __forceinline SettingHandlerEntry* FindEntry(const Setting* apKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)apKey, 0);
        SettingHandlerEntry* pResult = 0;
        if (pEntries) {
            SettingHandlerEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                SettingHandlerEntry* pEnd = pEOL;
                do {
                    if (pEntry->pKey == apKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEnd);
            }
        }
        return pResult;
    }
    SettingHandlerEntry* End() { return 0; }
};

extern unsigned int DAT_145edb518;           // static-init guard bits (runtime-initialized)
extern SettingHandlerTable DAT_145edb4f0;    // the handler table (runtime-initialized)
void FUN_142bfe350();                        // exit-time destructor of the handler table

namespace SettingHandlerMap {
// src: PC_PDB_2019 0x141c91e10
void SettingUpdated(const Setting& arSetting) {
    // The handler table is a function-local static in the game; its guard and object are bound by address here.
    if (!(DAT_145edb518 & 1)) {
        DAT_145edb518 |= 1;
        new (&DAT_145edb4f0) SettingHandlerTable();
        atexit(FUN_142bfe350);
    }
    SettingHandlerTable& kHandlers = DAT_145edb4f0;
    SettingHandler pHandler;
    if (kHandlers.Find(&arSetting, pHandler)) pHandler(arSetting);
}
}
}   // namespace f4m_141c91e10

// @f4 0x141c91ef0
namespace f4m_141c91ef0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c4a690;
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Setting_141c91ef0 {
    void* vtable;
    uint64_t unk08;
    char* name;
};

extern "C" void FUN_141c91ef0(Setting_141c91ef0* self)
{
    char* name = self->name;
    self->vtable = &DAT_142c4a690;
    if (name != nullptr && *name == 'S') {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, name, false);
    }
}
}   // namespace f4m_141c91ef0

// @f4 0x141c91f50
namespace f4m_141c91f50 {
extern unsigned DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b0f450(uint64_t* manager, unsigned* state);
void* FUN_141b0efd0(uint64_t* manager, size_t size, unsigned alignment, bool aligned);
void FUN_141c91e10(const Setting& setting);
void FUN_140021bd0(const char* buffer);

Setting& FUN_141c91f50(Setting* setting, const char* apString)
{
    const char* key = setting->pKey;
    const size_t keySize = key ? strlen(key) + 1 : 0;
    if (apString)
    {
        char* existing = const_cast<char*>(setting->uValue.str);
        if (!existing || strcmp(apString, existing) != 0)
        {
            const size_t valueSize = strlen(apString) + 1;
            if (key[0] != 'S' || !existing || valueSize > strlen(existing) + 1)
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                char* storage = static_cast<char*>(FUN_141b0efd0(&DAT_1438cc980, valueSize + keySize, 0, false));
                if (storage)
                {
                    char* value = storage + keySize;
                    char* destination = value;
                    const char* source = apString;
                    do
                    {
                        *destination = *source;
                        ++source;
                    } while (*destination++ != '\0');
                    setting->uValue.str = value;
                    FUN_141c91e10(*setting);
                    if (keySize)
                    {
                        strcpy_s(storage, keySize, setting->pKey);
                        storage[0] = 'S';
                        if (setting->pKey[0] == 'S')
                            FUN_140021bd0(setting->pKey);
                        setting->pKey = storage;
                    }
                }
            }
            else
            {
                char byte;
                do
                {
                    byte = *apString++;
                    *existing++ = byte;
                } while (byte);
            }
        }
    }
    else
    {
        setting->uValue.str = 0;
    }
    return *setting;
}
}   // namespace f4m_141c91f50
