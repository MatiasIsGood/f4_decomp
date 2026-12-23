// src/f4staging/f4blk_142120000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x142129020
namespace f4m_142129020 {
namespace Scaleform {

template<class T, int N> struct AllocatorGH {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

namespace GFx { class Resource; }

template<class T> class Ptr { public: T* pObject; };

template<class T> struct ConstructorMov
{
    static void DestructArray(T* p, size_t count);
};

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize);
    T* Data;
    uint64_t Size;
    P Policy;
};

// src: PC_PDB_2019 0x142129020
template<>
void ArrayDataBase<Ptr<GFx::Resource>, AllocatorGH<Ptr<GFx::Resource>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
{
    uint64_t oldSize = Size;
    if (newSize < oldSize)
    {
        ConstructorMov<Ptr<GFx::Resource> >::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.Capacity >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}
}   // namespace f4m_142129020

// @f4 0x1421293e0
namespace f4m_1421293e0 {
void FUN_14203e320(void*, int);
extern "C" void FUN_14210ec90(void* slot);

namespace Scaleform
{
namespace GFx
{
struct Resource
{
    uint8_t pad0[0x8];
    long RefCount;

    void AddRef()
    {
        _InterlockedExchangeAdd(&RefCount, 1);
    }
};

struct ResourceSlot
{
    uint8_t pad0[0x8];
    long RefCount;
    uint8_t pad1[0x14];
    Resource* volatile pResource;
    uint8_t pad2[0x18];
    uint8_t Event[0x10];
};

namespace ResourceLib
{
class BindHandle
{
public:
    Resource* FUN_1421293e0();

private:
    int State;
    union
    {
        Resource* volatile pResource;
        ResourceSlot* volatile pSlot;
    };
};

Resource* BindHandle::FUN_1421293e0()
{
    if (State == 1)
    {
        pResource->AddRef();
        return pResource;
    }
    if (State == 4)
        return 0;

    ResourceSlot* slot = pSlot;
    FUN_14203e320(&slot->Event, -1);

    if (slot->pResource)
        slot->pResource->AddRef();

    Resource* resolved = slot->pResource;
    if (resolved)
    {
        State = 1;
        pResource = resolved;
        resolved->AddRef();
        FUN_14210ec90(slot);
        return resolved;
    }

    State = 4;
    return 0;
}
}
}
}
}   // namespace f4m_1421293e0

// @f4 0x142129490
namespace f4m_142129490 {
namespace Scaleform {
class Event { public: bool Wait(unsigned delay); };
namespace GFx {
class Resource {
public:
    virtual ~Resource();
    void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
    volatile long RefCount;   // 08
};
class ResourceLib {
public:
    class ResourceSlot {
    public:
        Resource* WaitForResolve();
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        Resource* volatile pResource;   // 20
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        Event ResolveComplete; // 40
    };
};
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x142129490
Resource* ResourceLib::ResourceSlot::WaitForResolve() {
    ResolveComplete.Wait(0xffffffff);
    if (pResource)
        pResource->AddRef();
    return pResource;
}
}   // namespace f4m_142129490

// @f4 0x1421294d0
namespace f4m_1421294d0 {
struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            DAT_146577eb0->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

namespace GFx {
class Resource {};
class ResourceLib {
public:
    struct ResourcePtrHashFunc {
        __forceinline uint64_t operator()(Resource* const& p) const {
            uint64_t v = reinterpret_cast<uint64_t>(p);
            return (v >> 6) ^ v;
        }
    };
};
}

typedef GFx::Resource* ValT;
typedef GFx::ResourceLib::ResourcePtrHashFunc HashT;
typedef HashsetEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<ValT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421294d0
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(DAT_146577eb0->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { DAT_146577eb0->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace f4m_1421294d0

// @f4 0x142129600
namespace f4m_142129600 {
namespace Scaleform {

// src: reasoned name (Scaleform Kernel AllocInfo; release build keeps only the stat id)
struct AllocInfo
{
    unsigned StatId;

    AllocInfo(unsigned statId = 0) : StatId(statId) {}
};

// src: PC_PDB_2019 vtable order of Scaleform::MemoryHeap (the two Alloc overloads are laid out in reverse)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, void* psysAlloc);
    virtual void DestroyArena(uint64_t arena);
    virtual bool ArenaIsEmpty(uint64_t arena);
    virtual MemoryHeap* CreateHeap(const char* pname, const void* pdesc);
    virtual void SetLimitHandler(void* phandler);
    virtual void SetLimit(uint64_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(uint64_t size, const AllocInfo* info);
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, uint64_t newSize);
    virtual void Free(void* ptr);
};

namespace Alg {
unsigned char UpperBit(uint64_t val);
}

template <class T, class HashF>
class HashsetCachedEntry
{
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, int SID>
struct AllocatorGH
{
};

namespace GFx {

class Resource;

namespace ResourceLib {
class ResourceSlot;
}

class ResourceWeakLib
{
public:
    struct ResourceNode
    {
        enum NodeType
        {
            Node_Resource = 0,
            Node_Resolver = 1
        };

        struct HashOp
        {
            uint64_t operator()(const ResourceNode& node) const;
        };

        NodeType Type;
        union
        {
            ResourceLib::ResourceSlot* pResolver;
            Resource* pResource;
        };
    };
};

}

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;   // Q14: no default constructor here; setRawCapacity stores pTable = 0 itself, where the game does


    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key)
    {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;  // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

typedef GFx::ResourceWeakLib::ResourceNode ValT;
typedef GFx::ResourceWeakLib::ResourceNode::HashOp HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<ValT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x142129600
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    TargetHashSet newHash;
    {   // Q14: AllocInfo scope opened at the top so its slot is zeroed first and reused after the allocation, as in the game
    AllocInfo info;
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    newHash.pTable = 0;
    info.StatId = 2;
    newHash.pTable = static_cast<TableType*>(DAT_146577eb0->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    }
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { DAT_146577eb0->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace f4m_142129600

// @f4 0x142129a50
namespace f4m_142129a50 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

class MsgFormat;

struct StackMemPool {
    MemoryHeap* pHeap;        // +0x000
    char Buff[512];           // +0x008
    char* BuffPtr;            // +0x208
    unsigned __int64 BuffSize; // +0x210

    void* Alloc(unsigned __int64 size) {
        if (BuffSize >= size) {
            void* ptr = BuffPtr;
            BuffPtr = reinterpret_cast<char*>(((reinterpret_cast<unsigned __int64>(BuffPtr + size - 1) & ~7ULL) + 8));
            unsigned __int64 used = static_cast<unsigned __int64>(BuffPtr - Buff);
            BuffSize = (used < 512) ? (512 - used) : 0;
            return ptr;
        }
        if (pHeap) {
            return pHeap->Alloc(size, 8, 0);
        }
        return DAT_146577eb0->Alloc(size, 8, 0);
    }
};

class Formatter {
public:
    char pad00[0x1a8];
    void* operator new(unsigned __int64 size, StackMemPool& pool) {
        return pool.Alloc(size);
    }
    void operator delete(void*, StackMemPool&) {}
};

class DoubleFormatter : public Formatter {
public:
    DoubleFormatter(MsgFormat& f, double v) throw();
};

class MsgFormat {
public:
    char pad00[0x09];
    unsigned char DataSize; // +0x09
    char pad0a[0x1d6];
    StackMemPool MemPool;   // +0x1e0

private:
    bool NextFormatter();
    void Bind(Formatter* f, bool allocated);

public:
    void FormatD1_142129a50(const float& v);
};

void MsgFormat::FormatD1_142129a50(const float& v) {
    while (NextFormatter()) {
        Bind(new (MemPool) DoubleFormatter(*this, v), true);
    }
    ++DataSize;
}

}
}   // namespace f4m_142129a50

// @f4 0x142129b60
namespace f4m_142129b60 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_142129b60(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_142129b60

// @f4 0x142129bb0
namespace f4m_142129bb0 {
// src: PC_PDB_2019 0x142129bb0

extern "C" char DAT_142d274a0[]; // ??_7RefCountImplCore@Scaleform@@6B@
extern "C" char DAT_142eb9e18[];
extern "C" char DAT_142eb9e28[];
extern "C" void FUN_14210ebf0(void* p);

namespace Scaleform {
class Log;
namespace GFx {

class LogState {
public:
    void* vptr_State;         // 0x00
    volatile int RefCount;    // 0x08
    int pad0C;                // 0x0c
    int SType;                // 0x10
    int pad14;                // 0x14
    void* vptr_LogBase;       // 0x18
    Log* pLog;                // 0x20

    LogState(Log* log);
};

LogState::LogState(Log* log)
{
    vptr_State = DAT_142d274a0;
    RefCount = 1;
    vptr_State = DAT_142eb9e18;
    SType = 2;
    vptr_LogBase = DAT_142eb9e28;
    if (log)
        FUN_14210ebf0(log);
    pLog = log;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142129bb0

// @f4 0x142129c30
namespace f4m_142129c30 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char DAT_142eb8ff8[];
extern unsigned char DAT_142eb9e08[];
extern unsigned char DAT_142eb9e18[];
extern unsigned char DAT_142eb9e28[];
void FUN_14210ead0(void*);
void FUN_14210ec90(void*);

void FUN_142129c30(Object* apArg1)
{
    apArg1->m0 = DAT_142eb9e18;
    apArg1->m18 = DAT_142eb9e28;
    if (apArg1->m20 != 0)
    {
        FUN_14210ec90(apArg1->m20);
    }
    apArg1->m18 = DAT_142eb9e08;
    apArg1->m0 = DAT_142eb8ff8;
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_142129c30

// @f4 0x142129c90
namespace f4m_142129c90 {
void FUN_140003110(void *object);

extern void *DAT_142eb9e08;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_142129c90(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142eb9e08;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_142129c90

// @f4 0x142129cc0
namespace f4m_142129cc0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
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
extern unsigned char DAT_142eb8ff8[];
extern unsigned char DAT_142eb9e08[];
extern unsigned char DAT_142eb9e18[];
extern unsigned char DAT_142eb9e28[];
void FUN_14210ead0(void*);
void FUN_14210ec90(void*, int);

void* FUN_142129cc0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb9e18;
    apArg1->m18 = DAT_142eb9e28;
    if (apArg1->m20 != 0)
    {
        FUN_14210ec90(apArg1->m20, apArg2);
    }
    apArg1->m18 = DAT_142eb9e08;
    apArg1->m0 = DAT_142eb8ff8;
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142129cc0

// @f4 0x142129f30
namespace f4m_142129f30 {
namespace Scaleform {

namespace MsgFormat
{
    class Sink
    {
    public:
        int Kind;
        char* pBuffer;
        uint64_t BufferSize;
    };
}

template <class A0, class A1, class A2, class A3, class A4, class A5, class A6, class A7>
uint64_t Format(const MsgFormat::Sink& sink, const char* fmt, const A0& a0, const A1& a1, const A2& a2, const A3& a3,
                const A4& a4, const A5& a5, const A6& a6, const A7& a7);

namespace Render
{
    class Cxform
    {
    public:
        float M[2][4];
    };
}

namespace GFx {

extern const char DAT_142eb9e80[];

// src: PC_PDB_2019 0x142129f30
char* Format(char* buf, uint64_t bufSize, const Render::Cxform& cxform)
{
    MsgFormat::Sink sink;
    sink.Kind = 2;
    sink.pBuffer = buf;
    sink.BufferSize = bufSize;
    Scaleform::Format(sink, DAT_142eb9e80, cxform.M[0][0], cxform.M[1][0], cxform.M[0][1], cxform.M[1][1],
                      cxform.M[0][2], cxform.M[1][2], cxform.M[0][3], cxform.M[1][3]);
    return buf;
}

}
}
}   // namespace f4m_142129f30

// @f4 0x142129fc0
namespace f4m_142129fc0 {
namespace Scaleform {
class RefCountVImpl;
}
uint8_t * FUN_142129fc0(uint8_t *self,uint8_t *a1);
namespace Scaleform {
class RefCountVImpl {
public:
    void AddRef();
    void Release();
};
}

int64_t FUN_1421afab0();

uint8_t * FUN_142129fc0(uint8_t *self,uint8_t *a1)
{
    struct { int64_t v; } w_v1;
    int64_t v2;

    w_v1.v = (*(int64_t (**)(uint8_t *, uint64_t))(*(int64_t *)self + 0x18))(self,2);
    v2 = *(int64_t *)(w_v1.v + 0x20);
    if (v2 == 0) {
        v2 = FUN_1421afab0();
        if (v2 == 0) goto LAB_142129ffe;
    }
    ((Scaleform::RefCountVImpl *)(v2))->AddRef();
LAB_142129ffe:
    *(int64_t *)a1 = v2;
    ((Scaleform::RefCountVImpl *)(w_v1.v))->Release();
    return a1;
}
}   // namespace f4m_142129fc0
