// src/f4staging/f4blk_141c90000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141c9b010
namespace f4m_141c9b010 {
extern "C" void FUN_141c9b6d0(char*, int, unsigned char);
void FUN_141c9b010(char* self, int a) { FUN_141c9b6d0(self + 0x100, a, 1); }
}   // namespace f4m_141c9b010

// @f4 0x141c9b020
namespace f4m_141c9b020 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void FUN_141c9c270(void*);

void FUN_141c9b020(Object* apArg1)
{
    FUN_141c9c270(&apArg1->m200);
}
}   // namespace f4m_141c9b020

// @f4 0x141c9b030
namespace f4m_141c9b030 {
void FUN_141c99050(void* apThis, int* apValue);

void FUN_141c9b030(void* apThis, void* apUnused, int aiValue)
{
	int iValue = aiValue;
	FUN_141c99050(apThis, &iValue);
}
}   // namespace f4m_141c9b030

// @f4 0x141c9b100
namespace f4m_141c9b100 {
void FUN_141c98d80(void* arg, void* local);

void FUN_141c9b100(void* base)
{
    char* p = (char*)base;
    p += 0x100;
    void* local = p;
    p += 0x22600;
    FUN_141c98d80(p, &local);
}
}   // namespace f4m_141c9b100

// @f4 0x141c9b130
namespace f4m_141c9b130 {
struct Resource;
struct ResourceRequest;
struct ResourceRegistry;

struct FixedString
{
    const char* entry;
};

struct LookupResult
{
    void* entry;
    bool pending;
    FixedString name;
};

struct DeferredQueue
{
    uint32_t lock;
    Resource* head;
    Resource** tail;
};

struct ReleaseRing
{
    DeferredQueue queues[64];
    volatile uint32_t currentQueue;
};

struct ResourcePool
{
    ResourceRegistry* Registry()
    {
        return reinterpret_cast<ResourceRegistry*>(reinterpret_cast<char*>(this) + 0x100);
    }

    ReleaseRing& DeferredReleases()
    {
        return *reinterpret_cast<ReleaseRing*>(reinterpret_cast<char*>(this) + 0x22600);
    }

    void FUN_141c9b130(Resource* resource, ResourceRequest* request);
};

void FUN_141b41ca0(FixedString* text);
void FUN_141b41e60(FixedString* text);
void* FUN_1400f0230(ResourceRegistry* registry, Resource* resource, LookupResult* result);
void FUN_1400ef830(ResourcePool* pool, Resource* resource, LookupResult* result, bool immediate);
uint32_t FUN_141b6e480(Resource* resource, ResourceRequest* request);
void FUN_1400f06c0(DeferredQueue* queue, Resource* resource);

// BSResource::EntryDBBase<...>::ForceLoadEntry  // src: PDB 1.10.155
void ResourcePool::FUN_141c9b130(Resource* resource, ResourceRequest* request)
{
    LookupResult result;
    result.entry = 0;
    result.pending = true;
    FUN_141b41ca0(&result.name);

    if (FUN_1400f0230(Registry(), resource, &result))
    {
        FUN_1400ef830(this, resource, &result, false);
    }
    else if (FUN_141b6e480(resource, request) == 1)
    {
        ReleaseRing& ring = DeferredReleases();
        unsigned int bucket = ring.currentQueue + 63;
        bucket &= 0x3F;
        FUN_1400f06c0(&ring.queues[bucket], resource);
    }

    FUN_141b41e60(&result.name);
}
}   // namespace f4m_141c9b130

// @f4 0x141c9b1e0
namespace f4m_141c9b1e0 {
void FUN_141c97610(void*, void*, void*);

void FUN_141c9b1e0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141c97610(apArg2, apArg3, apArg3);
}
}   // namespace f4m_141c9b1e0

// @f4 0x141c9b1f0
namespace f4m_141c9b1f0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
};
int FUN_141c9b1f0(const UnknownRecord* record)
{
    return record->unk34;
}
}   // namespace f4m_141c9b1f0

// @f4 0x141c9b200
namespace f4m_141c9b200 {
extern unsigned char DAT_145edb760[];
extern void* DAT_1458d0800;
void* FUN_141c99400(void*);

void FUN_141c9b200()
{
    if (DAT_1458d0800 == 0)
    {
        DAT_1458d0800 = FUN_141c99400(DAT_145edb760);
    }
}
}   // namespace f4m_141c9b200

// @f4 0x141c9b230
namespace f4m_141c9b230 {
extern unsigned char DAT_145edb760[];
extern void* DAT_1458d0800;
void* FUN_141c99400(void*);

void FUN_141c9b230()
{
    if (DAT_1458d0800 == 0)
    {
        DAT_1458d0800 = FUN_141c99400(DAT_145edb760);
    }
}
}   // namespace f4m_141c9b230

// @f4 0x141c9b270
namespace f4m_141c9b270 {
// BSResource::EntryDB<BSTextureDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSTextureDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSTextureDB_DBTraits();
};

extern BSResource_EntryDBBSTextureDB_DBTraits* g_1458d0800;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BSTextureDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBSTextureDB_DBTraitsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSTextureDB_DBTraitsSDM::KillSDM()
{
    if (g_1458d0800) {
        g_1458d0800->~BSResource_EntryDBBSTextureDB_DBTraits();
        g_1458d0800 = nullptr;
    }
}
}   // namespace f4m_141c9b270

// @f4 0x141c9b2a0
namespace f4m_141c9b2a0 {
// BSResource::EntryDB<BSTextureDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSTextureDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSTextureDB_DBTraits();
};

extern BSResource_EntryDBBSTextureDB_DBTraits* g_1458d0800;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSTextureDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSTextureDB::DBTraits>>>>
struct BSResource_EntryDBBSTextureDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSTextureDB_DBTraitsSDMBase::KillSDM()
{
    if (g_1458d0800) {
        g_1458d0800->~BSResource_EntryDBBSTextureDB_DBTraits();
        g_1458d0800 = nullptr;
    }
}
}   // namespace f4m_141c9b2a0

// @f4 0x141c9b2e0
namespace f4m_141c9b2e0 {
// Does nothing (an empty override or callback).
void FUN_141c9b2e0()
{
}
}   // namespace f4m_141c9b2e0

// @f4 0x141c9b2f0
namespace f4m_141c9b2f0 {
extern "C" bool FUN_141c95c70(void* self, uint32_t a);
extern "C" bool FUN_141b6e600(void* self, uint8_t a, uint32_t b, void* c);
extern "C" void FUN_141c9b130(void* self, void* b, void* c);

extern "C" void FUN_141c9b2f0(void* self, void* rdx, uint8_t r8b, uint32_t r9d, void* stackArg)
{
    bool al = FUN_141c95c70(rdx, r9d);
    if (!al) {
        al = FUN_141b6e600(rdx, r8b, r9d, stackArg);
        if (!al) {
            FUN_141c9b130(self, rdx, stackArg);
        }
    }
}
}   // namespace f4m_141c9b2f0

// @f4 0x141c9b360
namespace f4m_141c9b360 {
extern "C" uint32_t FUN_141c9b3c0(void* self);
extern "C" void* FUN_141b71700(void** outHandle);
extern "C" bool FUN_141b72000(void* self, void* ptr);
extern "C" void FUN_141b715e0(void* handle);

extern "C" uint32_t FUN_141c9b360(void* self, void* ptr)
{
    uint32_t result = FUN_141c9b3c0(reinterpret_cast<uint8_t*>(self) + 0x80);
    if (result == 0x60000000U) {
        void* handle;
        void* objPtr = FUN_141b71700(&handle);
        bool ok = FUN_141b72000(*reinterpret_cast<void**>(objPtr), ptr);
        FUN_141b715e0(handle);
        if (ok) {
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_141c9b360

// @f4 0x141c9b3c0
namespace f4m_141c9b3c0 {
struct _141c9b3c0_VolInt {
    volatile long v;
    _141c9b3c0_VolInt() {}
    explicit _141c9b3c0_VolInt(long x) : v(x) {}
};

static __forceinline long _141c9b3c0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _141c9b3c0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_141c9b470(_141c9b3c0_Lock* self, void* arg);
}


struct _141c9b3c0_Lock {
    _141c9b3c0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _141c9b3c0_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _141c9b3c0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_141c9b3c0(void* arg);
};


void _141c9b3c0_Lock::WithReadLock_141c9b3c0(void* arg) {
    LockRead();
    FUN_141c9b470(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_141c9b3c0

// @f4 0x141c9b470
namespace f4m_141c9b470 {
class NiTexture;

template <class T>
class NiPointer
{
public:
    T* ptr;
};

namespace BSTextureDB
{
    struct DBTraits
    {
    };
}

namespace BSResource
{
    enum ResourceState
    {
        kStateMissing = 0x60000000
    };

    struct FileID
    {
        uint32_t uiFile;
        uint32_t uiExt;

        uint64_t AsUInt64() const
        {
            return (static_cast<uint64_t>(uiExt) << 32) | uiFile;
        }
    };

    struct ID : FileID
    {
        uint32_t uiDir;
    };

    struct DAP
    {
    };

    template <class Traits>
    class EntryDB
    {
    };

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class Data, class Args>
    class Entry
    {
    public:
        ID id;
        uint32_t state;
    };

    template <class Data, class Args, class Allocator, unsigned int Size>
    struct EntryCacheTraits
    {
        typedef Entry<Data, Args> EntryType;
    };

    template <class Traits>
    class REntryCache
    {
    public:
        typedef typename Traits::EntryType EntryType;

    private:
        ResourceState PollStateImpl(const ID& arID) const;
    };
}

typedef BSResource::EntryCacheTraits<
    NiPointer<NiTexture>,
    BSResource::EntryDBTraits<
        BSTextureDB::DBTraits,
        BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,
    BSResource::DAP,
    64> TextureCacheTraits;

typedef BSResource::Entry<
    NiPointer<NiTexture>,
    BSResource::EntryDBTraits<
        BSTextureDB::DBTraits,
        BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureCacheEntry;

extern TextureCacheEntry DAT_1436f10c8;

TextureCacheEntry** FUN_140cbad60(const void* cache, const BSResource::ID& arID, const TextureCacheEntry* tombstone);
BSResource::ResourceState FUN_141c9b470(const void* cache, const BSResource::ID& arID);

// src: PC_PDB_2019 0x141c9b470
BSResource::ResourceState BSResource::REntryCache<TextureCacheTraits>::PollStateImpl(const BSResource::ID& arID) const
{
    return FUN_141c9b470(this, arID);
}

BSResource::ResourceState FUN_141c9b470(const void* cache, const BSResource::ID& arID)
{
    const TextureCacheEntry* tombstone = &DAT_1436f10c8;
    TextureCacheEntry** slot = FUN_140cbad60(cache, arID, tombstone);
    if (slot)
    {
        TextureCacheEntry* entry = *slot;
        if (entry && entry != tombstone)
        {
            uint32_t arDir = arID.uiDir;
            bool fileMatch = (static_cast<uint64_t>(entry->id.uiExt) << 32 | entry->id.uiFile) ==
                             (static_cast<uint64_t>(arID.uiExt) << 32 | arID.uiFile);
            bool dirMatch = entry->id.uiDir == arDir;
            if (fileMatch & dirMatch)
            {
                return static_cast<BSResource::ResourceState>(entry->state & 0x70000000);
            }
        }
    }
    return BSResource::kStateMissing;
}
}   // namespace f4m_141c9b470

// @f4 0x141c9b7c0
namespace f4m_141c9b7c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

struct PoolNode
{
    uint64_t key;
    void* unk08;
    PoolNode* right;
    PoolNode* left;
    void* unk20;
    uintptr_t parentAndColor;
    void** owner;
    void* value;
};

struct PoolEntry
{
    uint32_t id;
    uint8_t b4;
    uint8_t b5;
    uint8_t b6;
    uint8_t b7;
    uint8_t b8;
    uint8_t pad9[7];
    void* name;
};

struct Pool
{
    uint8_t pad0000[0x4000];
    PoolNode nodes[0x610];
    PoolEntry entries[0x400];
    long lock;
    uint8_t pad22404[0x8c];
    PoolNode* cursor;
    void* ownerReset[1];
    int32_t count;
};

bool FUN_1400edff0(Pool* pool, PoolNode** freeList);
void FUN_1400f2120(Pool* pool, PoolNode** freeList);
PoolNode* FUN_141c9b9e0(Pool* pool, PoolNode** freeList);
void FUN_1400f2640(PoolNode* node);
void FUN_141b41ed0(void** dst, void** src);

void* FUN_141c9b7c0(Pool* pool, uint32_t limit, PoolEntry* out)
{
    void* result = 0;
    PoolNode* freeList = 0;
    FUN_1400edff0(pool, &freeList);
    do {
        long* lock = &pool->lock;
        uint32_t spins = 0;
        if (_InterlockedCompareExchange(lock, 1, 0) != 0) {
            do {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
            } while (_InterlockedCompareExchange(lock, 1, 0) != 0);
        }
        _mm_mfence();
        PoolNode* node = FUN_141c9b9e0(pool, &freeList);
        if (node && (uint32_t)(node->key >> 32) <= limit) {
            result = node->value;
            uint32_t index = (uint32_t)(node - pool->nodes);
            PoolEntry* entry = &pool->entries[index];
            out->id = entry->id;
            out->b4 = entry->b4;
            out->b5 = entry->b5;
            out->b6 = entry->b6;
            out->b7 = entry->b7;
            out->b8 = entry->b8;
            FUN_141b41ed0(&out->name, &entry->name);
            node->value = 0;
            if (node == pool->cursor) {
                PoolNode* child = node;
                PoolNode* prev = 0;
                PoolNode* n = node->left;
                if (n) {
                    prev = n;
                    for (PoolNode* r = n->right; r; r = r->right)
                        prev = r;
                } else {
                    for (PoolNode* p = (PoolNode*)(node->parentAndColor & ~(uintptr_t)1); p && !prev; ) {
                        if (p->right == child) {
                            prev = p;
                        } else {
                            child = p;
                            p = (PoolNode*)(p->parentAndColor & ~(uintptr_t)1);
                        }
                    }
                }
                pool->cursor = prev;
            }
            FUN_1400f2640(node);
            *node->owner = pool->ownerReset[0];
            PoolNode* old = freeList;
            node->owner = 0;
            --pool->count;
            freeList = node;
            node->left = old;
        }
        if (lock) {
            _mm_mfence();
            _InterlockedExchange(lock, 0);
        }
    } while (!result && FUN_1400edff0(pool, &freeList));
    FUN_1400f2120(pool, &freeList);
    return result;
}
}   // namespace f4m_141c9b7c0

// @f4 0x141c9b9e0
namespace f4m_141c9b9e0 {
struct TrackedTreeObj_141c9b9e0 {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode_141c9b9e0 {
    uint64_t fields0[2];
    TaggedRBNode_141c9b9e0* left;
    TaggedRBNode_141c9b9e0* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj_141c9b9e0* obj;

    TaggedRBNode_141c9b9e0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141c9b9e0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner_141c9b9e0 {
    uint8_t headerData[0x22490];
    TaggedRBNode_141c9b9e0* minNode;
    void* sentinel;
    uint32_t count;
};

extern void FUN_1400f2640(TaggedRBNode_141c9b9e0* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode_141c9b9e0* PruneExpiredTreeNodes_141c9b9e0(RBTreeOwner_141c9b9e0* owner, TaggedRBNode_141c9b9e0** freeList) {
    TaggedRBNode_141c9b9e0* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj_141c9b9e0* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode_141c9b9e0* child = cur;
        TaggedRBNode_141c9b9e0* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode_141c9b9e0* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->minNode) {
            owner->minNode = next;
        }
        FUN_1400f2640(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *freeList;
        *freeList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_141c9b9e0

// @f4 0x141c9bc00
namespace f4m_141c9bc00 {
namespace BSResource {

struct Entry_141c9bc00 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct BSFixedString_141c9bc00 {
    const char* pData;
};

struct CArgs_141c9bc00 {
    uint32_t f0;
    uint8_t b4;
    uint8_t b5;
    uint8_t b6;
    uint8_t b7;
    uint8_t b8;
    BSFixedString_141c9bc00 str;
};

} // namespace BSResource

extern "C" {
BSResource::BSFixedString_141c9bc00* FUN_141b41d40(BSResource::BSFixedString_141c9bc00* dst, const char* src);
BSResource::BSFixedString_141c9bc00* FUN_141b41d70(BSResource::BSFixedString_141c9bc00* dst, const BSResource::BSFixedString_141c9bc00* src);
void FUN_141b41e60(BSResource::BSFixedString_141c9bc00* str);
bool FUN_141c9c0c0(void* streamer, BSResource::Entry_141c9bc00* entry, uint32_t prio, const BSResource::CArgs_141c9bc00* args);
bool FUN_141c9b6d0(void* db, uint32_t prio, bool flag);
void FUN_1400ef830(void* db, BSResource::Entry_141c9bc00* entry, const BSResource::CArgs_141c9bc00* args, uint32_t flag);
}

namespace BSResource {

struct EntryDBBase_141c9bc00 {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry_141c9bc00* apEntry, uint32_t auiPriority, const CArgs_141c9bc00& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x141c9bc00
uint32_t EntryDBBase_141c9bc00::QueueToStreamer(const char* apPath, Entry_141c9bc00* apEntry, uint32_t auiPriority, const CArgs_141c9bc00& arArgs) {
    BSFixedString_141c9bc00 tmp;
    BSFixedString_141c9bc00* pTmp = FUN_141b41d40(&tmp, apPath);

    CArgs_141c9bc00 local;
    local.f0 = arArgs.f0;
    local.b4 = arArgs.b4;
    local.b5 = arArgs.b5;
    local.b6 = arArgs.b6;
    local.b7 = arArgs.b7;
    local.b8 = arArgs.b8;
    FUN_141b41d70(&local.str, pTmp);
    FUN_141b41e60(&tmp);

    uint32_t minPrio = auiPriority ? (auiPriority - 1) : 0;
    uint32_t res = 6;
    while (!FUN_141c9c0c0(kStreamer, apEntry, auiPriority, &local)) {
        if (!FUN_141c9b6d0(this, minPrio, true)) {
            FUN_1400ef830(this, apEntry, &local, 0);
            res = ((apEntry->uiState & 0x70000000u) != 0x30000000u) ? 1u : 0u;
            break;
        }
    }

    FUN_141b41e60(&local.str);
    return res;
}

} // namespace BSResource
}   // namespace f4m_141c9bc00

// @f4 0x141c9bd30
namespace f4m_141c9bd30 {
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


void* FUN_140125320(void*, Object2*);
void* FUN_141b6dca0(Object2*);
Object2* FUN_141c9a100(void*, void*, void*, void*);

int FUN_141c9bd30(Object* arNameID, void* arData, Object3* arResult, void* apArg1)
{
    Object2* result = (Object2*)(FUN_141c9a100(&arNameID->m80, arData, arResult, apArg1));
    FUN_140125320(apArg1, result);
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
}   // namespace f4m_141c9bd30

// @f4 0x141c9bda0
namespace f4m_141c9bda0 {
class NiTexture_141c9bda0;

template <class T>
struct BSTAtomicValue_141c9bda0
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

struct EntryTexture_141c9bda0
{
    enum
    {
        STATE_MASK = 0x70000000
    };

    EntryTexture_141c9bda0* ReplicateIfAvailable();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue_141c9bda0<volatile long> uiCtrl;
};

// src: PC_PDB_2019 0x141c9bda0
EntryTexture_141c9bda0* EntryTexture_141c9bda0::ReplicateIfAvailable()
{
    EntryTexture_141c9bda0* pResult = 0;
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
}   // namespace f4m_141c9bda0

// @f4 0x141c9bdf0
namespace f4m_141c9bdf0 {
namespace BSTextureDB { struct DBTraits; }
class NiTexture;
template<class T> class NiPointer;

namespace BSResource {

    inline unsigned int CompareExchange(volatile long& arDest, volatile unsigned int auiNew, volatile unsigned int auiOld)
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

        Entry* ReplicateIfAvailableOrBusy();

        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        volatile long uiCtrl;
    };

}  // namespace BSResource

// src: PC_PDB_2019 0x141c9bdf0
template <>
BSResource::Entry<NiPointer<NiTexture>,
                  BSResource::EntryDBTraits<BSTextureDB::DBTraits,
                                            BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>*
BSResource::Entry<NiPointer<NiTexture>,
                  BSResource::EntryDBTraits<BSTextureDB::DBTraits,
                                            BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>::
    ReplicateIfAvailableOrBusy()
{
    Entry* pResult = 0;
    unsigned int uiCtrl = this->uiCtrl;
    unsigned int uiState = uiCtrl & STATE_MASK;
    while (uiState == 0x10000000 || uiState == 0x20000000 || uiState == 0x30000000 || uiState == 0x40000000) {
        unsigned int uiPrev = CompareExchange(this->uiCtrl, uiCtrl + 1, uiCtrl);
        if (uiPrev == uiCtrl)
            pResult = this;
        uiCtrl = uiPrev;
        uiState = uiCtrl & STATE_MASK;
        if (pResult)
            break;
    }
    return pResult;
}
}   // namespace f4m_141c9bdf0

// @f4 0x141c9be40
namespace f4m_141c9be40 {
struct ResourceManager;
struct ResourceLoader;
struct ResourceName;
struct ResourceHandle;
struct LoadContext;

enum LoadResult
{
    LoadRequiresNotification = 6
};

extern void (*DAT_1436d8c38)();

LoadResult FUN_141c9bf20(ResourceLoader* loader, void* owner, const ResourceName* name,
                        ResourceHandle* result, bool create, uint32_t flags, LoadContext* context);

LoadResult FUN_141c9be40(ResourceManager* manager, const ResourceName* name, ResourceHandle* result,
                        bool create, uint32_t flags, LoadContext* context)
{
    ResourceLoader* loader = reinterpret_cast<ResourceLoader*>(reinterpret_cast<char*>(manager) + 0x100);
    LoadResult status = FUN_141c9bf20(loader, 0, name, result, create, flags, context);
    if (status == LoadRequiresNotification)
        DAT_1436d8c38();
    return status;
}
}   // namespace f4m_141c9be40

// @f4 0x141c9be90
namespace f4m_141c9be90 {
struct Token_141c9be90 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Owner_141c9be90 {
    uint8_t unk00[0x100];
    uint8_t inner[8];
};

extern void (*DAT_1436d8c38)();

Token_141c9be90* FUN_141b6f0e0(Token_141c9be90* output);
int FUN_141c9bf20(void* inner, void* first, Token_141c9be90* token, void* second, uint8_t flag, uint32_t count, uint64_t value);

int FUN_141c9be90(Owner_141c9be90* owner, void* first, void* second, uint8_t flag, uint32_t count, uint64_t value)
{
    Token_141c9be90 token;
    int result = FUN_141c9bf20(owner->inner, first, FUN_141b6f0e0(&token), second, flag, count, value);
    if (result == 6)
        DAT_1436d8c38();
    return result;
}
}   // namespace f4m_141c9be90

// @f4 0x141c9bf20
namespace f4m_141c9bf20 {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* FUN_140cb2a20(void* table, void* key, void* callback);
void* FUN_141c987d0(void* table, void* key, void*** ref);
void FUN_140125320(void* slot, int value);
void* FUN_140cb7e50(void* table, void* key);
int FUN_141c9c1e0(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void FUN_141b71700(void** handle);
void FUN_141b715e0(void* handle);
bool FUN_141b72000(void* handle, void* key);
void FUN_140cb9e00();

// Finds or creates an entry for a key, then hands it on.
int FUN_141c9bf20(Container* container, void* arg, void* key, void** slot, bool flag, int number, void* extra)
{
    void* item;
    if (flag) {
        item = FUN_140cb2a20(container->sub_80, key, &FUN_140cb9e00);
    } else {
        item = FUN_140cb7e50(container->sub_80, key);
        if (!item) {
            void* handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle, key)) {
                void** handleRef = &handle;
                item = FUN_141c987d0(container->sub_80, key, &handleRef);
            }
            FUN_141b715e0(handle);
        }
    }
    if (!item)
        return 1;
    if (*slot == item)
        FUN_140125320(slot, 0);
    return FUN_141c9c1e0(container, arg, item, slot, number, extra);
}
}   // namespace f4m_141c9bf20
