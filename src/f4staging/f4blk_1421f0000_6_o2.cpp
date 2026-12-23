// src/f4staging/f4blk_1421f0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x1421f6000
namespace f4m_1421f6000 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_1421e33b0(void*, int);

void* FUN_1421f6000(void* apArg1, int apArg2)
{
    FUN_1421e33b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f6000

// @f4 0x1421f6040
namespace f4m_1421f6040 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
};

void FUN_140003110(void*);

void* FUN_1421f6040(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        apArg1->m0->vf2(apArg1->m8);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f6040

// @f4 0x1421f6080
namespace f4m_1421f6080 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eca058[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1421f6080(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eca058;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421f6080

// @f4 0x1421f60b0
namespace f4m_1421f60b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eca150[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1421f60b0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eca150;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421f60b0

// @f4 0x1421f60e0
namespace f4m_1421f60e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object2*);
};


extern Object3* DAT_146577eb0;
void FUN_140003110(void*);
void FUN_1421f29f0(void*, int);

void* FUN_1421f60e0(Object* apArg1, int apArg2)
{
    FUN_1421f29f0(&apArg1->m18, apArg2);
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m0) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        DAT_146577eb0->vf12(sub);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f60e0

// @f4 0x1421f6130
namespace f4m_1421f6130 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void V10() = 0;
    virtual void V11() = 0;
    virtual void Free(void* apMem) = 0;
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace GFx {

struct TempBindData {
    struct Entry {
        int64_t NextInChain;
        uint64_t First;
        uint64_t Second;
    };

    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
        Entry Entries[1];
    };

    TableType* pTable;

    void ClearTable() {
        if (pTable) {
            uint64_t n = pTable->SizeMask;
            for (uint64_t i = 0; i <= n; ++i) {
                if (pTable->Entries[i].NextInChain != -2) {
                    pTable->Entries[i].NextInChain = -2;
                }
            }
            DAT_146577eb0->Free(pTable);
            pTable = 0;
        }
    }

    void* FUN_1421f6130(unsigned int auiFlags);
};

void* TempBindData::FUN_1421f6130(unsigned int auiFlags) {
    ClearTable();
    if (auiFlags & 1) {
        DAT_146577eb0->Free(this);
    }
    return this;
}

}
}
}   // namespace f4m_1421f6130

// @f4 0x1421f61b0
namespace f4m_1421f61b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eafc20[];

void* FUN_1421f61b0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eafc20;
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421f61b0

// @f4 0x1421f61f0
namespace f4m_1421f61f0 {
// src: PC_PDB_2019 0x1421f61f0

// Inserts one (key, value) reference into the set's bucket storage.
extern "C" void FUN_1421eee00(void* pthis, void* powner, void const* pNodeRef, unsigned __int64 hash);

namespace Scaleform
{
    namespace GFx
    {
        class ResourceId
        {
        public:
            // Hash value of a resource identifier.
            class HashOp
            {
            public:
                unsigned __int64 operator()(const ResourceId& key) const
                {
                    return (unsigned __int64)key.Id ^ ((unsigned __int64)key.Id >> 8);
                }
            };

            unsigned long Id;
        };

        class ResourceHandle
        {
        public:
            unsigned long HType;
            unsigned int  BindIndex;
        };
    }

    template <class T, int STAT>
    struct AllocatorLH
    {
    };

    template <class K, class V, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        // Non-owning pair of pointers to the key and the value of one node.
        struct NodeRef
        {
            NodeRef(const K* key, const V* value) : pKey(key), pValue(value) {}

            const K* pKey;
            const V* pValue;
        };
    };

    template <class Node, class NodeHashF>
    class HashsetNodeEntry
    {
    };

    template <class Node, class NodeHashF, class NodeAltHashF, class Allocator, class Entry>
    class HashSet
    {
    };

    template <class K, class V, class HashF, class Alloc, class Node, class Entry, class Set>
    class Hash
    {
    public:
        void Add(const K& key, const V& value)
        {
            typename Node::NodeRef e(&key, &value);
            FUN_1421eee00(this, this, &e, HashF()(key));
        }

    private:
        Set mHash;
    };

    typedef GFx::ResourceId     ResourceKey;
    typedef GFx::ResourceHandle ResourceValue;
    typedef AllocatorLH<ResourceKey, 2> ResourceAlloc;
    typedef HashNode<ResourceKey, ResourceValue, ResourceKey::HashOp> ResourceNode;
    typedef HashsetNodeEntry<ResourceNode, ResourceNode::NodeHashF> ResourceEntry;
    typedef HashSet<ResourceNode, ResourceNode::NodeHashF, ResourceNode::NodeAltHashF, ResourceAlloc, ResourceEntry> ResourceSet;
    typedef Hash<ResourceKey, ResourceValue, ResourceKey::HashOp, ResourceAlloc, ResourceNode, ResourceEntry, ResourceSet> ResourceHash;

    template void ResourceHash::Add(ResourceKey const&, ResourceValue const&);
}
}   // namespace f4m_1421f61f0

// @f4 0x1421f6220
namespace f4m_1421f6220 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
};

struct Object2
{
    unsigned __int64 m0;
    uint8_t pad8[0x4u];
    unsigned char mc;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

void* FUN_142124630(void*, unsigned __int64, int32_t) throw();
void* FUN_1421ef180(void*, void*, void*, void*);

void FUN_1421f6220(void* apArg1, Object* __restrict apArg2, void* apArg3)
{
    void* __restrict value = apArg2->m0;
    StackObj20 tmp;
    tmp.m0 = apArg2;
    (&tmp.m8)[0] = apArg3;
    Object2* sub = (Object2*)(0xfffffffffffffffc & ((unsigned __int64)value));
    FUN_1421ef180(apArg1, apArg1, &tmp, (FUN_142124630(&sub->mc, sub->m0 & 0x7fffffffffffffff, 0x1505)));
}
}   // namespace f4m_1421f6220

// @f4 0x1421f6280
namespace f4m_1421f6280 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
};

struct Object2
{
    unsigned __int64 m0;
    uint8_t pad8[0x4u];
    unsigned char mc;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

void* FUN_142124630(void*, unsigned __int64, int32_t) throw();
void* FUN_1421ef310(void*, void*, void*, void*);

void FUN_1421f6280(void* apArg1, Object* __restrict apArg2, void* apArg3)
{
    void* __restrict value = apArg2->m0;
    StackObj20 tmp;
    tmp.m0 = apArg2;
    (&tmp.m8)[0] = apArg3;
    Object2* sub = (Object2*)(0xfffffffffffffffc & ((unsigned __int64)value));
    FUN_1421ef310(apArg1, apArg1, &tmp, (FUN_142124630(&sub->mc, sub->m0 & 0x7fffffffffffffff, 0x1505)));
}
}   // namespace f4m_1421f6280

// @f4 0x1421f62e0
namespace f4m_1421f62e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
};

struct Object2
{
    unsigned __int64 m0;
    uint8_t pad8[0x4u];
    unsigned char mc;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

void* FUN_142124630(void*, unsigned __int64, int32_t) throw();
void* FUN_1421ef4a0(void*, void*, void*, void*);

void FUN_1421f62e0(void* apArg1, Object* __restrict apArg2, void* apArg3)
{
    void* __restrict value = apArg2->m0;
    StackObj20 tmp;
    tmp.m0 = apArg2;
    (&tmp.m8)[0] = apArg3;
    Object2* sub = (Object2*)(0xfffffffffffffffc & ((unsigned __int64)value));
    FUN_1421ef4a0(apArg1, apArg1, &tmp, (FUN_142124630(&sub->mc, sub->m0 & 0x7fffffffffffffff, 0x1505)));
}
}   // namespace f4m_1421f62e0

// @f4 0x1421f6340
namespace f4m_1421f6340 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* criticalSection);

namespace Scaleform {

class String
{
public:
    void* pData;
};

// Windows CRITICAL_SECTION wrapper.
class Lock
{
public:
    uint8_t criticalSection[40];

    void DoLock() { EnterCriticalSection(criticalSection); }
    void Unlock() { LeaveCriticalSection(criticalSection); }

    // Holds a lock for a scope that is released explicitly.
    class Locker
    {
    public:
        Lock* pLock;
        Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
        void Release() { pLock->Unlock(); }
    };
};

// Case-insensitive string to frame index map.
class FrameLabelHash
{
public:
    void* pTable;

    void FUN_1421fdfc0(const String& key, const unsigned int& value);
};

namespace GFx {

class LogState;

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        virtual void AddFrameName(const String& name, LogState* plog);

        uint8_t baseData[0xe0];          // 0x08 LoadTaskDataBase and header fields
        unsigned int LoadingFrame;       // 0xe8
        uint8_t loadData[0xa4];          // 0xec resources, exports, bindings
        Lock FrameLabelsLock;            // 0x190
        uint8_t importData[0x38];        // 0x1b8 imports and font data
        FrameLabelHash FrameLabels;      // 0x1f0
    };
};

// src: PC_PDB_2019 0x1421f6340
void MovieDataDef::LoadTaskData::AddFrameName(const String& name, LogState* plog)
{
    (void)plog;
    Lock::Locker lock(&FrameLabelsLock);
    FrameLabels.FUN_1421fdfc0(name, LoadingFrame);
    lock.Release();
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421f6340

// @f4 0x1421f63a0
namespace f4m_1421f63a0 {
namespace Scaleform {
class HashSetBase_1421eee00;
struct NodeRef_1421eee00;
}
uint8_t * FUN_1421f63a0(uint8_t *self,uint8_t *a1,uint32_t *a3);
namespace Scaleform {
class HashSetBase_1421eee00 {
public:
    void add(void *, Scaleform::NodeRef_1421eee00 const &, unsigned __int64);
};
}

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);

uint8_t * FUN_1421f63a0(uint8_t *self,uint8_t *a1,uint32_t *a3)
{
    uint32_t v1;
    struct { uint8_t *v; } w_v2;
    struct { uint32_t *f0; uint8_t *f1; } m_s18;

    v1 = *(uint32_t *)(self + 0x140);
    *(uint32_t *)a1 = 1;
    *(uint32_t *)(a1 + 8) = v1;
    *(int *)(self + 0x140) = *(int *)(self + 0x140) + 1;
    w_v2.v = (uint8_t *)0x0;
    if (*(int *)(self + 0xe4) < 2) {
        w_v2.v = self;
        EnterCriticalSection((uint8_t *)(self + 0x148));
    }
    m_s18.f0 = a3;
    m_s18.f1 = a1;
    ((Scaleform::HashSetBase_1421eee00 *)((uint8_t *)(self + 0x178)))->add((void *)((uint8_t *)(self + 0x178)), *(Scaleform::NodeRef_1421eee00 const *)((uint8_t *)&m_s18.f0), (uint64_t)(*a3 >> 8 ^ *a3));
    if (w_v2.v != (uint8_t *)0x0) {
        LeaveCriticalSection((uint8_t *)(w_v2.v + 0x148));
    }
    return a1;
}
}   // namespace f4m_1421f63a0

// @f4 0x1421f6450
namespace f4m_1421f6450 {
void FUN_14210ebf0(void*, void*);

void FUN_1421f6450(void* apArg1, void* apArg2)
{
    FUN_14210ebf0(apArg2, apArg2);
}
}   // namespace f4m_1421f6450

// @f4 0x1421f6460
namespace f4m_1421f6460 {
void FUN_14210ebf0(void*, void*);

void FUN_1421f6460(void* apArg1, void* apArg2)
{
    FUN_14210ebf0(apArg2, apArg2);
}
}   // namespace f4m_1421f6460

// @f4 0x1421f6470
namespace f4m_1421f6470 {
struct Resource;

struct ResourceId
{
    uint32_t mId;
};

struct LoadTaskData
{
    uint8_t pad0[0xe4];
    int32_t LoadState;
    uint8_t pade8[0x60];
    uint8_t ResourceLock;
    uint8_t pad149[0x2f];
    uint8_t Resources;
};

struct NodeRef
{
    ResourceId* m0;
    void* m8;
};

struct ResourceHandleNode
{
    int32_t m0;
    uint8_t pad4[0x4];
    void* m8;
};

extern "C" void (__stdcall *DAT_142c17538)(void*);
extern "C" void (__stdcall *DAT_142c17530)(void*);

void* FUN_1421281b0(void*);
void* FUN_142128e20(void*);
void* FUN_1421eee00(void*, void*, void*, uint64_t);

void FUN_1421f6470(LoadTaskData* loadTaskData, ResourceId* rid, Resource* pres)
{
    ResourceHandleNode resourceHandle;
    NodeRef nodeRef;
    LoadTaskData* lockedData = 0;

    if (loadTaskData->LoadState < 2)
    {
        lockedData = loadTaskData;
        DAT_142c17538(&loadTaskData->ResourceLock);
    }

    resourceHandle.m0 = 0;
    resourceHandle.m8 = pres;

    if (pres != 0)
    {
        FUN_1421281b0(pres);
    }

    nodeRef.m8 = &resourceHandle;
    uint32_t hash = rid->mId;
    nodeRef.m0 = rid;

    FUN_1421eee00(&loadTaskData->Resources, &loadTaskData->Resources, &nodeRef, (((uint64_t)hash) >> 8) ^ ((uint64_t)hash));

    if (resourceHandle.m0 == 0 && resourceHandle.m8 != 0)
    {
        FUN_142128e20(resourceHandle.m8);
    }

    if (lockedData != 0)
    {
        DAT_142c17530(&lockedData->ResourceLock);
    }
}
}   // namespace f4m_1421f6470

// @f4 0x1421f6530
namespace f4m_1421f6530 {
extern "C" {
    void FUN_1421281b0(void* resource);
    void FUN_142128e20(void* resource);
    void FUN_1421fd5f0(void* arrayBase, const void* oldData, uint64_t newSize);
}

namespace Scaleform {
namespace GFx {

struct MovieDefImpl {
    char reserved[64];
};

struct MoviePtr {
    MovieDefImpl* object;

    MoviePtr(MovieDefImpl* p) : object(p) {
        if (object) FUN_1421281b0(object);
    }
    MoviePtr(const MoviePtr& other) {
        if (other.object) FUN_1421281b0(other.object);
        object = other.object;
    }
    ~MoviePtr() {
        if (object) FUN_142128e20(object);
    }
};

struct ImportArray {
    MoviePtr* data;
    uint64_t size;

    void PushBack(const MoviePtr& value) {
        FUN_1421fd5f0(this, &data, size + 1);
        MoviePtr* slot = &data[size - 1];
        if (slot) new (slot) MoviePtr(value);
    }
};

struct BindTaskData {
    char prefix[192];
    ImportArray ResourceImports;
    char suffix[256 - 192 - sizeof(ImportArray)];
};

} // namespace GFx
} // namespace Scaleform

void FUN_1421f6530(Scaleform::GFx::BindTaskData* self, Scaleform::GFx::MovieDefImpl* pdefImpl) {
    self->ResourceImports.PushBack(pdefImpl);
}
}   // namespace f4m_1421f6530

// @f4 0x1421f6800
namespace f4m_1421f6800 {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);

uint64_t * FUN_1421f6800(int64_t argument1,int64_t argument2)
{
  uint64_t *value1;

  value1 = (uint64_t *)
           ((Callback3R)(*(uint64_t *)(**(int64_t **)(argument1 + 0x18) + 0x50)))((uint64_t)(*(int64_t **)(argument1 + 0x18)), (uint64_t)(argument2 + 8), (uint64_t)(0));
  if (value1 == (uint64_t *)0x0) {
    return (uint64_t *)0x0;
  }
  *value1 = *(uint64_t *)(argument1 + 0x10);
  *(uint64_t **)(argument1 + 0x10) = value1;
  return value1 + 1;
}
}   // namespace f4m_1421f6800

// @f4 0x1421f6b10
namespace f4m_1421f6b10 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x97];
    int me8; // +0xe8
};

void FUN_1421f4aa0(void*);
void FUN_1421fe790(void*, int, int);

void FUN_1421f6b10(Object* apArg1)
{
    FUN_1421f4aa0(&apArg1->m50);
    FUN_1421fe790(apArg1, apArg1->me8, 1);
}
}   // namespace f4m_1421f6b10
