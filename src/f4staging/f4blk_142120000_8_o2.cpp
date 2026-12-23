// src/f4staging/f4blk_142120000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x142128010
namespace f4m_142128010 {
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
void FUN_14210eae0(void*, int);

void* FUN_142128010(void* apArg1, int apArg2)
{
    FUN_14210eae0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142128010

// @f4 0x142128050
namespace f4m_142128050 {
struct Object_1421275e0;
struct Owner_1421275e0;

struct Allocator_142128050
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Free(void* block);
};

extern Object_1421275e0* DAT_146577eb0;

struct Object_142128050
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};
void FUN_14210eae0(Owner_1421275e0*);

Object_142128050* FUN_142128050(Object_142128050* object, int flags)
{
    uint32_t* refCount = (uint32_t*)(object->unk20 & ~(uint64_t)3);
    if (_InterlockedDecrement((long*)(refCount + 2)) == 0)
        (*reinterpret_cast<Allocator_142128050**>(&DAT_146577eb0))->Free(refCount);

    FUN_14210eae0(reinterpret_cast<Owner_1421275e0*>(object));

    if (flags & 1)
        (*reinterpret_cast<Allocator_142128050**>(&DAT_146577eb0))->Free(object);

    return object;
}
}   // namespace f4m_142128050

// @f4 0x1421280b0
namespace f4m_1421280b0 {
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
void FUN_142127620(void*, int);

void* FUN_1421280b0(void* apArg1, int apArg2)
{
    FUN_142127620(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421280b0

// @f4 0x1421280f0
namespace f4m_1421280f0 {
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
void FUN_14210ead0(void*, int);

void* FUN_1421280f0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421280f0

// @f4 0x142128130
namespace f4m_142128130 {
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
void FUN_1421276c0(void*, int);

void* FUN_142128130(void* apArg1, int apArg2)
{
    FUN_1421276c0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142128130

// @f4 0x142128170
namespace f4m_142128170 {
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
void FUN_1421277b0(void*, int);

void* FUN_142128170(void* apArg1, int apArg2)
{
    FUN_1421277b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142128170

// @f4 0x1421281b0
namespace f4m_1421281b0 {
struct RefCounted_1421281b0 {
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

int FUN_1421281b0(RefCounted_1421281b0* object)
{
    return _InterlockedIncrement(&object->refCount) - 1;
}
}   // namespace f4m_1421281b0

// @f4 0x1421281c0
namespace f4m_1421281c0 {
// src: PC_PDB_2019 0x1421281c0

namespace Scaleform
{
template <class Item>
class AtomicInt
{
public:
    volatile Item Value;
};

namespace GFx
{
class ResourceLibBase;

// A GFx resource: the reference count and the library that owns it.
class Resource
{
public:
    virtual void V0();
    virtual void V1();

    AtomicInt<long> RefCount;   // +0x08
    ResourceLibBase* pLib;      // +0x10

    bool AddRef_NotZero();
};
}
}

bool Scaleform::GFx::Resource::AddRef_NotZero()
{
    for (;;)
    {
        long oldValue = RefCount.Value;
        if (oldValue == 0)
            return false;
        if (_InterlockedCompareExchange(&RefCount.Value, oldValue + 1, oldValue) == oldValue)
            return true;
    }
}
}   // namespace f4m_1421281c0

// @f4 0x1421281f0
namespace f4m_1421281f0 {
// src: reasoned
struct Entry { int64_t NextInChain; int64_t data; };
struct Table { int64_t EntryCount; int64_t SizeMask; };
struct Iterator { void* pHash; int64_t Index; };
struct HashSet { Table* pTable; Iterator FUN_1421281f0(); };
Iterator HashSet::FUN_1421281f0()
{
    Iterator it;
    HashSet* self = this;
    int64_t i = 0;
    Table* t = self->pTable;
    if (!t) {
        it.pHash = 0;
        it.Index = i;
        return it;
    }
    int64_t mask = t->SizeMask;
    Entry* e = reinterpret_cast<Entry*>(t + 1);
    do {
        if (e->NextInChain != -2)
            break;
        i++;
        e++;
    } while ((uint64_t)i <= (uint64_t)mask);
    it.pHash = self;
    it.Index = i;
    return it;
}
}   // namespace f4m_1421281f0

// @f4 0x142128230
namespace f4m_142128230 {
// src: reasoned
struct Entry { int64_t NextInChain; int64_t data[3]; };
struct Table { int64_t EntryCount; int64_t SizeMask; };
struct Iterator { void* pHash; int64_t Index; };
struct HashSet { Table* pTable; Iterator FUN_142128230(); };
Iterator HashSet::FUN_142128230()
{
    Iterator it;
    HashSet* self = this;
    int64_t i = 0;
    Table* t = self->pTable;
    if (!t) {
        it.pHash = 0;
        it.Index = i;
        return it;
    }
    int64_t mask = t->SizeMask;
    Entry* e = reinterpret_cast<Entry*>(t + 1);
    do {
        if (e->NextInChain != -2)
            break;
        i++;
        e++;
    } while ((uint64_t)i <= (uint64_t)mask);
    it.pHash = self;
    it.Index = i;
    return it;
}
}   // namespace f4m_142128230

// @f4 0x142128270
namespace f4m_142128270 {
struct WL { CRITICAL_SECTION* p; };

struct Pending_142128270 { uint32_t state; uint32_t unk04; void* object; };
struct SharedObject_142128270 { uint64_t unk00; long refCount; };
struct Entry_142128270 { uint32_t state; uint32_t unk04; SharedObject_142128270* object; uint64_t unk10; uint64_t unk18; };
struct Table_142128270 { uint64_t unk00; uint64_t mask; uint64_t unk10; uint64_t unk18; Entry_142128270 entries[1]; };
struct QueryObject_142128270 { virtual uint64_t unk00()=0; virtual uint64_t unk08()=0; virtual uint64_t unk10()=0; virtual uint64_t unk18()=0; virtual uint64_t computeHash(void* value)=0; };
struct Key_142128270 { QueryObject_142128270* object; void* value; };
struct Result_142128270 { uint32_t code; uint32_t unk04; void* object; };
struct Allocator_142128270 { virtual void unk00()=0; virtual void unk08()=0; virtual void unk10()=0; virtual void unk18()=0; virtual void unk20()=0; virtual void unk28()=0; virtual void unk30()=0; virtual void unk38()=0; virtual void unk40()=0; virtual void unk48()=0; virtual void* allocate(uint32_t size, uint32_t flags)=0; };
struct Cache_142128270 { uint64_t unk00; uint64_t unk08; uint64_t unk10; CRITICAL_SECTION section; Table_142128270* table; };
struct WorkItem_142128270 { void* unk00; };

extern Allocator_142128270* DAT_146577eb0;
int64_t FUN_142126cc0(Table_142128270** table, Key_142128270* key, uint64_t mask);
void FUN_1421267c0(Table_142128270** table, Key_142128270* key);
SharedObject_142128270* FUN_1421271d0(void* memory, Cache_142128270* cache, Key_142128270* key);
void* FUN_142127d50(WorkItem_142128270* work, Pending_142128270* pending);
void FUN_142126a30(Table_142128270** table, Table_142128270** tableAgain, Pending_142128270* pending, void* item);
void FUN_14210ebf0(SharedObject_142128270* object);

int FUN_142128270(Cache_142128270* cache, Result_142128270* out, Key_142128270* key)
{
    WL _sec = { &cache->section };
    EnterCriticalSection(_sec.p);
    Table_142128270** _res = &cache->table;
    int status;
    if (*_res != 0)
    {
        uint64_t hash = (uint64_t)(uintptr_t)key->object;
        if (hash != 0) hash = ((QueryObject_142128270*)(uintptr_t)hash)->computeHash(key->value);
        int64_t index = FUN_142126cc0(_res, key, hash & (*_res)->mask);
        if (index >= 0)
        {
            Entry_142128270* entry = &(*_res)->entries[index];
            if (entry != 0)
            {
                if (entry->state == 0)
                {
                    SharedObject_142128270* object = entry->object;
                    long refs = object->refCount;
                    while (refs != 0)
                    {
                        if (_InterlockedCompareExchange(&object->refCount, refs + 1, refs) == refs)
                        {
                            out->object = entry->object;
                            status = 1;
                            out->code = status;
                            goto finish;
                        }
                        refs = object->refCount;
                    }
                    FUN_1421267c0(_res, key);
                }
                else
                {
                    SharedObject_142128270* object = entry->object;
                    out->code = 2;
                    out->object = object;
                    FUN_14210ebf0(object);
                    status = out->code;
                    goto finish;
                }
            }
        }
    }

    void* memory = DAT_146577eb0->allocate(0x98, 0);
    if (memory != 0)
    {
        SharedObject_142128270* created = FUN_1421271d0(memory, cache, key);
        if (created != 0)
        {
            Pending_142128270 pending;
            WorkItem_142128270 work;
            status = 1;
            pending.state = status;
            pending.object = created;
            void* item = FUN_142127d50(&work, &pending);
            FUN_142126a30(_res, _res, &pending, item);
            status = 3;
            out->object = created;
            out->code = status;
            goto finish;
        }
    }
    status = 4;

finish:
    LeaveCriticalSection(_sec.p);
    return status;
}
}   // namespace f4m_142128270

// @f4 0x1421284e0
namespace f4m_1421284e0 {
struct Entry
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Entry entries[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_1421284e0(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->entries[i].unknown000 != -2)
                object->buffer->entries[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421284e0

// @f4 0x142128540
namespace f4m_142128540 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* DAT_146577eb0;

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            DAT_146577eb0->Free(address);
    }
};

namespace GFx
{
namespace ResourceWeakLib
{
struct ResourceNode
{
    struct HashOp;

    void* m_links[2];
};
}
}

template <class Node, class Hash>
class HashsetCachedEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef Scaleform::GFx::ResourceWeakLib::ResourceNode ResourceNode;
typedef ResourceNode::HashOp ResourceHashOp;
typedef HashsetCachedEntry<ResourceNode, ResourceHashOp> ResourceEntry;

// src: PC_PDB_2019 0x142128540
template <>
void HashSetBase<ResourceNode, ResourceHashOp, ResourceHashOp,
                 AllocatorGH<ResourceNode, 2>, ResourceEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<ResourceNode, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_142128540

// @f4 0x142128600
namespace f4m_142128600 {
namespace Scaleform {

namespace GFx {

    class Resource;

    class ResourceWeakLib {
    public:
        virtual ~ResourceWeakLib();
        virtual void RemoveResource(Resource* pres);
    };

    class Resource {
    public:
        virtual ~Resource();

        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0) {
                if (pLib) {
                    pLib->RemoveResource(this);
                    pLib = 0;
                }
                delete this;
            }
        }

        long RefCount;
        ResourceWeakLib* pLib;
    };

}  // namespace GFx

template <class C>
class Ptr {
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov {
    static void Destruct(T* p);
};

// src: PC_PDB_2019 0x142128600
template <>
void ConstructorMov<Ptr<GFx::Resource> >::Destruct(Ptr<GFx::Resource>* p)
{
    p->~Ptr();
}

}  // namespace Scaleform
}   // namespace f4m_142128600

// @f4 0x142128650
namespace f4m_142128650 {
// src: PC_PDB_2019 0x142128650
// Scaleform ConstructorMov<Ptr<GFx::Resource>>::DestructArray: drops count resource references, last first; a resource
// whose count reaches zero is removed from its library and deleted.

namespace Scaleform
{
namespace GFx
{
class Resource;

class ResourceLib
{
public:
    virtual void v00();
    virtual void RemoveResource(Resource* pres);
};

class Resource
{
public:
    virtual ~Resource();

    void Release()
    {
        if (_InterlockedDecrement(&RefCount) == 0)
        {
            if (pLib)
            {
                pLib->RemoveResource(this);
                pLib = 0;
            }
            delete this;
        }
    }

    volatile long RefCount;
    ResourceLib* pLib;
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
    static void Destruct(T* p);
};

template <>
void ConstructorMov<Ptr<GFx::Resource>>::DestructArray(Ptr<GFx::Resource>* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~Ptr();
}
}
}   // namespace f4m_142128650

// @f4 0x142128860
namespace f4m_142128860 {
struct UnkObject_142128860 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

uint64_t FUN_142128860(UnkObject_142128860* obj)
{
    return (obj->unk38 & ~(uint64_t)3) + 0xc;
}
}   // namespace f4m_142128860

// @f4 0x142128870
namespace f4m_142128870 {
extern uint64_t FUN_142124600(uint64_t, uint64_t, uint64_t);

uint64_t FUN_142128870(int64_t argument1)
{
  uint64_t value1;
  uint64_t *value2;

  value2 = (uint64_t *)(*(uint64_t *)(argument1 + 0x20) & 0xfffffffffffffffc);
  value1 = FUN_142124600((uint64_t)((int64_t)value2 + 0xc), (uint64_t)(*value2 & 0x7fffffffffffffff), (uint64_t)(0x1505));
  return value1 ^ (int64_t)*(int *)(argument1 + 0x10);
}
}   // namespace f4m_142128870

// @f4 0x142128bd0
namespace f4m_142128bd0 {
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
namespace Scaleform {
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
class Mutex
{
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker
    {
    public:
        Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
        Mutex* pMutex;
    };
    CRITICAL_SECTION cs;
};
class Lock : public Mutex
{
};
template <class C, int SID> struct AllocatorGH {};
template <class C, class HashF>
class HashsetEntry
{
public:
    SPInt NextInChain;
    C Value;
};
// src: Scaleform GFx SDK (Kernel/SF_Hash.h)
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    template <class K> C* Get(const K& key)
    {
        TableType* table = pTable;
        SPInt index = findIndex(key);
        if (index >= 0)
            return &((Entry*)(table + 1))[index].Value;
        return 0;
    }
private:
    // findIndexCore only reads the table and the key
    template <class K> __declspec(noalias) SPInt findIndexCore(const K& key, UPInt hashValue) const throw();
    template <class K> SPInt findIndex(const K& key) const
    {
        if (!pTable)
            return -1;
        UPInt hashValue = HashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }
    Entry& E(UPInt index) const { return ((Entry*)(pTable + 1))[index]; }
    TableType* pTable;
};
namespace GFx {
class ResourceLibBase;
class Resource;
// src: Scaleform GFx SDK (GFx/GFx_Resource.h)
class ResourceLib
{
public:
    struct ResourcePtrHashFunc
    {
        UPInt operator()(const Resource* ptr) const { return (((UPInt)ptr) >> 6) ^ (UPInt)ptr; }
    };
    typedef HashSetBase<Resource*, ResourcePtrHashFunc, ResourcePtrHashFunc, AllocatorGH<Resource*, 2>,
                        HashsetEntry<Resource*, ResourcePtrHashFunc> > PinSetType;
    void* vtable;
    volatile long RefCount;
    void* pWeakLib;
    PinSetType PinSet;   // 18
};
// src: PC_PDB_2019 0x142128bd0 (Scaleform/GFx/GFx_Resource.cpp)
class ResourceWeakLib
{
public:
    bool IsPinned(Resource* pres);
    void* vtable;
    volatile long RefCount;
    ResourceLib* pStrongLib;   // 10
    Lock ResourceLock;         // 18
};
// src: PC_PDB_2019 0x142128bd0
bool ResourceWeakLib::IsPinned(Resource* pres)
{
    Lock::Locker lock(&ResourceLock);
    if (pStrongLib && pStrongLib->PinSet.Get(pres))
        return true;
    return false;
}
}
}
}   // namespace f4m_142128bd0

// @f4 0x142128c60
namespace f4m_142128c60 {
// src: PC_PDB_2019 0x142128c60
namespace Scaleform
{
namespace GFx
{

class ResourceWeakLib;

// Owner lock guarding a slot's state; the critical section sits at +0x18 of the weak library.
class SlotLock
{
public:
    class Locker
    {
    public:
        explicit Locker(SlotLock* pLock) : m_pLock(pLock)
        {
            EnterCriticalSection(&m_pLock->m_CriticalSection);
        }
        ~Locker()
        {
            LeaveCriticalSection(&m_pLock->m_CriticalSection);
        }

    private:
        SlotLock* m_pLock;
    };

    CRITICAL_SECTION m_CriticalSection;      // 0x00
};

class ResourceWeakLib
{
public:
    uint8_t unk00[0x18];
    SlotLock OwnerLock;                      // 0x18
};

class ResourceLib
{
public:
    class ResourceSlot
    {
    public:
        enum ResolveState
        {
            Resolved_Unresolved = 0,
            Resolved_Resolving,
            Resolved_Resolved
        };

        bool IsResolved() const;

        uint8_t unk00[0x10];
        ResourceWeakLib* pLib;               // 0x10
        volatile ResolveState State;         // 0x18
    };
};

} // namespace GFx
} // namespace Scaleform

bool Scaleform::GFx::ResourceLib::ResourceSlot::IsResolved() const
{
    SlotLock::Locker locker(&pLib->OwnerLock);
    return State != Resolved_Unresolved;
}
}   // namespace f4m_142128c60

// @f4 0x142128d60
namespace f4m_142128d60 {
extern void FUN_142129020(uint64_t, uint64_t, uint64_t);

void FUN_142128d60(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t *value2;

  FUN_142129020((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value2 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value2 != (int64_t *)0x0) {
    if (*argument2 != 0) {
      value1 = (int *)(*argument2 + 8);
_InterlockedExchangeAdd((long *)(value1), 1);
    }
    *value2 = *argument2;
  }
  return;
}
}   // namespace f4m_142128d60

// @f4 0x142128dc0
namespace f4m_142128dc0 {
extern void FUN_142129020(uint64_t, uint64_t, uint64_t);

void FUN_142128dc0(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t *value2;

  FUN_142129020((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value2 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value2 != (int64_t *)0x0) {
    if (*argument2 != 0) {
      value1 = (int *)(*argument2 + 8);
_InterlockedExchangeAdd((long *)(value1), 1);
    }
    *value2 = *argument2;
  }
  return;
}
}   // namespace f4m_142128dc0

// @f4 0x142128e20
namespace f4m_142128e20 {
struct RefCounted_142128e20
{
    virtual void unk00(int flags);
    virtual void unk08(RefCounted_142128e20* self);

    long refCount;                          
    uint32_t unk0c;                         
    RefCounted_142128e20* linked;           
};

void FUN_142128e20(RefCounted_142128e20* object)
{
    if (_InterlockedDecrement(&object->refCount) == 0)
    {
        RefCounted_142128e20* linked = object->linked;
        if (linked)
        {
            linked->unk08(object);
            object->linked = 0;
        }
        object->unk00(1);
    }
}
}   // namespace f4m_142128e20

// @f4 0x142128f80
namespace f4m_142128f80 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class Resource;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142128f80
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::Resource>, AllocatorGH<Scaleform::Ptr<Scaleform::GFx::Resource>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Ptr<Scaleform::GFx::Resource>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::Resource>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::Resource>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::Resource>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::Resource>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142128f80
