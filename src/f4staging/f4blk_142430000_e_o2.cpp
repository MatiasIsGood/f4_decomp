// src/f4staging/f4blk_142430000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>

// @f4 0x14243e010
namespace f4m_14243e010 {
class DispatchInterface14243e010_82 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint32_t, uint64_t, uint32_t, uint64_t, uint64_t) = 0;
};
uint64_t FUN_142936d44(uint64_t, uint64_t, uint32_t, uint32_t);

void FUN_14243e010(uint64_t arg1, uint32_t arg2, uint32_t arg3, uint64_t arg4, uint32_t arg5)
{
    if (!(arg2 != 0)) {
        const uint32_t value131 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        if (!(static_cast<int32_t>(value131) > static_cast<int32_t>(1))) {
            const uint8_t value281 = *reinterpret_cast<const uint8_t*>(arg1 + 0x38);
            if (!((value281 & 1) != 0)) {
                const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
                const uint32_t value381 = *reinterpret_cast<const uint32_t*>(value341);
                const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value401 + 0x68);
                const uint64_t value661 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
                const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value661 + 0x30);
                FUN_142936d44(((static_cast<uint64_t>((value381 * arg3)) + value621) + value701), arg4, (value381 * arg5), arg3);
            } else {
                const uint64_t value841 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
                const uint64_t value881 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                const uint64_t value921 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
                const uint64_t value961 = *reinterpret_cast<const uint64_t*>(value881);
                const uint64_t value991 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
                const uint64_t value1081 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
                reinterpret_cast<DispatchInterface14243e010_82*>(value881)->Invoke(value991, value921, arg3, arg4, arg5, value1081, value841);
            }
        }
    }
}
}   // namespace f4m_14243e010

// @f4 0x14243e0a0
namespace f4m_14243e0a0 {
// Does nothing (an empty override or callback).
void FUN_14243e0a0()
{
}
}   // namespace f4m_14243e0a0

// @f4 0x14243e0b0
namespace f4m_14243e0b0 {
void FUN_14243e0b0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    if (value1 == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(arg2 + 0x40) = (value1 - 1);
    if ((value1 - 1) != 0) {
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x28);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x10) - value3);
    return;
}
}   // namespace f4m_14243e0b0

// @f4 0x14243e0d0
namespace f4m_14243e0d0 {
typedef uint64_t (*Callback4R)(uint64_t, uint64_t, uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;

int64_t FUN_14243e0d0(uint64_t argument1,uint64_t argument2,int64_t argument3,uint64_t argument4, int64_t argument5)
{
  int64_t value1;

  value1 = ((Callback4R)(*(uint64_t *)(*DAT_146577eb0 + 0x70)))((uint64_t)(DAT_146577eb0), (uint64_t)(argument1), (uint64_t)(argument5 * 8), (uint64_t)(0));
  if (value1 != 0) {
    if (argument2 != 0) {
      memcpy((void *)(value1), (const void *)(argument3), (size_t)(argument2 * 8));
    }
    if (argument2 < argument4) {
      memcpy((void *)(value1 + (argument2 + 1) * 8), (const void *)(argument3 + argument2 * 8), (size_t)((argument4 - argument2) * 8));
    }
  }
  return value1;
}
}   // namespace f4m_14243e0d0

// @f4 0x14243e1c0
namespace f4m_14243e1c0 {
extern "C" void* FUN_142936d6e(void* d, const void* s, unsigned long long n);   // memmove, src: reasoned

// src: PC_PDB_2019 0x14243e1c0 Scaleform::Render::ArrayReserveLH_Mov<MeshCacheItem*,2>::insertSpot
class SysHeapLike {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};
extern SysHeapLike* DAT_146577eb0;   // src: reasoned

struct MeshArr {
    unsigned long long Size;
    union {
        void* Data[2];
        struct { void** pData; unsigned long long Cap; };
    };
};

void** FUN_14243e0d0(MeshArr* self, unsigned long long idx, void** old, unsigned long long oldSize, unsigned long long newCap);

void** FUN_14243e1c0(MeshArr* self, unsigned long long index)
{
    unsigned long long n = self->Size;
    void** p;
    if (n < 2) {
        void** base = self->Data;
        if (index < n)
            FUN_142936d6e(base + index + 1, base + index, (n - index) * 8);
        p = (void**)self + (index + 1);
    } else if (n == 2) {
        void** r = FUN_14243e0d0(self, index, self->Data, 2, 4);
        if (!r) return 0;
        p = r + index;
        self->pData = r;
        self->Cap = 4;
    } else if (n < self->Cap) {
        void** d = self->pData;
        if (index < n)
            FUN_142936d6e(d + index + 1, d + index, (n - index) * 8);
        p = self->pData + index;
    } else {
        unsigned long long newCap = (n + 4) & ~3ULL;
        void** r = FUN_14243e0d0(self, index, self->pData, n, newCap);
        if (!r) return 0;
        p = r + index;
        DAT_146577eb0->Free(self->pData);
        self->pData = r;
        self->Cap = newCap;
    }
    ++self->Size;
    return p;
}
}   // namespace f4m_14243e1c0

// @f4 0x14243e2d0
namespace f4m_14243e2d0 {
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

namespace Render {
class MeshCacheItem {
public:
    uint8_t unk00[0x30];
    uint32_t HashKey;
    class HashFunctor {
    public:
        __forceinline uint64_t operator()(MeshCacheItem* const& p) const {
            return p->HashKey;
        }
    };
};
}

typedef Render::MeshCacheItem* ValT;
typedef Render::MeshCacheItem::HashFunctor HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorLH<ValT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x14243e2d0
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
    newHash.pTable = static_cast<TableType*>(DAT_146577eb0->AllocAutoHeap(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize, &info));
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
        DAT_146577eb0->Free(pTable);
    }

    pTable = newHash.pTable;
}
}
}   // namespace f4m_14243e2d0

// @f4 0x14243e410
namespace f4m_14243e410 {
// Does nothing (an empty override or callback).
void FUN_14243e410()
{
}
}   // namespace f4m_14243e410

// @f4 0x14243e420
namespace f4m_14243e420 {
struct Object_14243e420
{
    Object_14243e420* FUN_14243e420();

    Object_14243e420* next; // 0x00
    Object_14243e420* prev; // 0x08
};

// Constructor: an empty circular list (the head points at itself).
Object_14243e420* Object_14243e420::FUN_14243e420()
{
    next = this;
    prev = this;
    return this;
}
}   // namespace f4m_14243e420

// @f4 0x14243e430
namespace f4m_14243e430 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14243e430(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14243e430

// @f4 0x14243e440
namespace f4m_14243e440 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14243e440(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14243e440

// @f4 0x14243e450
namespace f4m_14243e450 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14243e450(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14243e450

// @f4 0x14243e460
namespace f4m_14243e460 {
// src: REASONED initializes selected object fields from the argument and defaults.
uint8_t* InitializeFieldsFromArgumentAt0And8And10(uint8_t* fields, uint64_t value) {
    *reinterpret_cast<uint64_t*>(fields + 0) = value;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    return fields;
}
}   // namespace f4m_14243e460

// @f4 0x14243e480
namespace f4m_14243e480 {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void* Alloc(uint64_t size, const void* info);
};

struct AllocAddrNode;

struct TreeRoot
{
    AllocAddrNode* Root;
    TreeRoot() : Root(0) {}
};

class AllocAddr
{
public:
    AllocAddr(MemoryHeap* nodeHeap, uint64_t start, uint64_t size);
private:
    void pushNode(AllocAddrNode* node, uint64_t start, uint64_t size);

    MemoryHeap* pNodeHeap;
    TreeRoot AddrTree;
    TreeRoot SizeTree;
};

// src: PC_PDB_2019 0x14243e480
AllocAddr::AllocAddr(MemoryHeap* nodeHeap, uint64_t start, uint64_t size)
    : pNodeHeap(nodeHeap)
{
    pushNode((AllocAddrNode*)pNodeHeap->Alloc(0x50, 0), start, size);
}

}
}   // namespace f4m_14243e480

// @f4 0x14243e4e0
namespace f4m_14243e4e0 {
void FUN_14243f0b0();

void FUN_14243e4e0(void)
{
    FUN_14243f0b0();
    return;
}
}   // namespace f4m_14243e4e0

// @f4 0x14243e4f0
namespace f4m_14243e4f0 {
void FUN_14243e950();

void FUN_14243e4f0(void)
{
    FUN_14243e950();
    return;
}
}   // namespace f4m_14243e4f0

// @f4 0x14243e500
namespace f4m_14243e500 {
namespace Scaleform
{
typedef unsigned __int64 UPInt;

class MemoryHeap;

struct AllocAddrNode
{
    AllocAddrNode* pPrev;
    AllocAddrNode* pNext;
    AllocAddrNode* AddrParent;
    AllocAddrNode* AddrChild[2];
    AllocAddrNode* SizeParent;
    AllocAddrNode* SizeChild[2];
    UPInt Addr;
    UPInt Size;
};

template <class T, class Accessor>
class RadixTree
{
public:
    const T* FindGrEq(UPInt key) const;
    void Remove(T* node);

    T* Root;
};

template <class T, class Accessor>
class RadixTreeMulti
{
public:
    const T* FindGrEq(UPInt key) const { return Tree.FindGrEq(key); }

    void Remove(T* node)
    {
        if (node->pPrev != node)
        {
            T* prev = node->pPrev;
            T* next = node->pNext;
            next->pPrev = prev;
            prev->pNext = next;
            T* parent = node->SizeParent;
            if (parent)
            {
                if (node == Tree.Root)
                    Tree.Root = prev;
                else
                    parent->SizeChild[parent->SizeChild[0] != node] = prev;
                prev->SizeParent = parent;
                T* child;
                if ((child = node->SizeChild[0]) != 0)
                {
                    prev->SizeChild[0] = child;
                    child->SizeParent = prev;
                }
                if ((child = node->SizeChild[1]) != 0)
                {
                    prev->SizeChild[1] = child;
                    child->SizeParent = prev;
                }
            }
            node->SizeChild[1] = 0;
            node->SizeChild[0] = 0;
            node->SizeParent = 0;
        }
        else
        {
            Tree.Remove(node);
        }
    }

    RadixTree<T, Accessor> Tree;
};

class AllocAddr
{
public:
    struct SizeAccessor;
    struct AddrAccessor;

    UPInt Alloc(UPInt size);
    UPInt Alloc(UPInt size, UPInt align);
    void splitNode(AllocAddrNode* node, UPInt addr, UPInt size);

    MemoryHeap* pNodeHeap;
    RadixTreeMulti<AllocAddrNode, SizeAccessor> SizeTree;
    RadixTree<AllocAddrNode, AddrAccessor> AddrTree;
};

// src: PC_PDB_2019 0x14243e500
UPInt AllocAddr::Alloc(UPInt size, UPInt align)
{
    if (align < 2)
        return Alloc(size);

    AllocAddrNode* node = const_cast<AllocAddrNode*>(SizeTree.FindGrEq(size));
    while (node)
    {
        AllocAddrNode* first = node;
        UPInt nextSize = node->Size + 1;
        do
        {
            UPInt start = (node->Addr + align - 1) & ~(align - 1);
            if (start + size < node->Addr + node->Size)
            {
                SizeTree.Remove(node);
                AddrTree.Remove(node);
                splitNode(node, start, size);
                return start;
            }
            node = node->pNext;
        } while (node != first);
        node = const_cast<AllocAddrNode*>(SizeTree.FindGrEq(nextSize));
    }
    return ~UPInt(0);
}
}
}   // namespace f4m_14243e500

// @f4 0x14243e670
namespace f4m_14243e670 {
uint64_t FUN_14243e7f0(uint64_t);
void FUN_14243ef30(uint64_t, uint64_t);
void FUN_14243ed50(uint64_t, uint64_t);
void FUN_14243f450(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_14243e670(int64_t argument1,uint64_t argument2)

{
  uint64_t value1;
  int64_t value2;
  
  value2 = FUN_14243e7f0((uint64_t)(argument1 + 8));
  if (value2 != 0) {
    value2 = *(int64_t *)(value2 + 8);
    FUN_14243ef30((uint64_t)(argument1 + 8),(uint64_t)(value2));
    if (value2 != 0) {
      FUN_14243ed50((uint64_t)(argument1 + 0x10),(uint64_t)(value2));
      value1 = *(uint64_t *)(value2 + 0x40);
      FUN_14243f450((uint64_t)(argument1),(uint64_t)(value2),(uint64_t)(value1),(uint64_t)(argument2));
      return value1;
    }
  }
  return 0xffffffffffffffff;
}
}   // namespace f4m_14243e670

// @f4 0x14243e740
namespace f4m_14243e740 {
// Node of a radix tree keyed by block size.
struct SizeTreeNode
{
    uint8_t unk00[0x18];
    SizeTreeNode* child[2];  // 0x18
    uint8_t unk28[0x18];
    size_t size;             // 0x40
};

struct SizeTree
{
    SizeTreeNode* root;

    const SizeTreeNode* FUN_14243e740(size_t size) const;
};

// Returns the node with the smallest size not below size (null when there is none).
const SizeTreeNode* SizeTree::FUN_14243e740(size_t size) const
{
    const SizeTreeNode* best = 0;
    size_t bestRemainder = ~size_t(0);
    const SizeTreeNode* node = root;
    if (node) {
        const SizeTreeNode* rightmost = 0;
        size_t key = size;
        for (;;) {
            size_t remainder = node->size - size;
            if (node->size >= size && remainder < bestRemainder) {
                best = node;
                bestRemainder = remainder;
                if (remainder == 0)
                    return best;
            }
            const SizeTreeNode* right = node->child[1];
            node = node->child[(key >> (sizeof(size_t) * 8 - 1)) & 1];
            if (right != 0 && right != node)
                rightmost = right;
            if (node == 0) {
                node = rightmost;
                break;
            }
            key <<= 1;
        }
        while (node) {
            size_t remainder = node->size - size;
            if (node->size >= size && remainder < bestRemainder) {
                bestRemainder = remainder;
                best = node;
            }
            node = node->child[node->child[0] == 0];
        }
    }
    return best;
}
}   // namespace f4m_14243e740

// @f4 0x14243e7f0
namespace f4m_14243e7f0 {
namespace Scaleform
{
    typedef size_t UPInt;

    struct AllocAddrNode
    {
        AllocAddrNode* pPrev;
        AllocAddrNode* pNext;
        AllocAddrNode* AddrParent;
        AllocAddrNode* AddrChild[2];
        AllocAddrNode* SizeParent;
        AllocAddrNode* SizeChild[2];
        UPInt          Addr;
        UPInt          Size;
    };

    class AllocAddr
    {
    public:
        struct AddrAccessor
        {
            static UPInt GetKey(const AllocAddrNode* n) { return n->Addr; }
            static const AllocAddrNode* GetChild(const AllocAddrNode* n, UPInt i) { return n->AddrChild[i]; }
        };

        struct SizeAccessor
        {
            static UPInt GetKey(const AllocAddrNode* n) { return n->Size; }
            static const AllocAddrNode* GetChild(const AllocAddrNode* n, UPInt i) { return n->SizeChild[i]; }
        };
    };

    template<class T, class Accessor>
    class RadixTree
    {
    public:
        // The node with the smallest key >= key, or null.
        // src: PC_PDB_2019 0x14243e7f0
        const T* FindGrEq(UPInt key) const
        {
            const T* node = Root;
            const T* best = 0;
            UPInt bestDist = ~UPInt(0);
            if (node)
            {
                const T* rst = 0;
                UPInt bits = key;
                for (;;)
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = nodeKey - key;
                    if (nodeKey >= key && dist < bestDist)
                    {
                        best = node;
                        bestDist = dist;
                        if (dist == 0)
                        {
                            return node;
                        }
                    }
                    const T* rt = Accessor::GetChild(node, 1);
                    node = Accessor::GetChild(node, bits >> (8 * sizeof(UPInt) - 1));
                    if (rt && rt != node)
                    {
                        rst = rt;
                    }
                    if (node == 0)
                    {
                        break;
                    }
                    bits <<= 1;
                }
                for (node = rst; node; node = Accessor::GetChild(node, Accessor::GetChild(node, 0) == 0))
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = nodeKey - key;
                    if (nodeKey >= key && dist < bestDist)
                    {
                        bestDist = dist;
                        best = node;
                    }
                }
            }
            return best;
        }


        // The node with the largest key <= key, or null.
        const T* FindLeEq(UPInt key) const
        {
            const T* node = Root;
            const T* best = 0;
            UPInt bestDist = ~UPInt(0);
            if (node)
            {
                const T* lst = 0;
                UPInt bits = key;
                for (;;)
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = key - nodeKey;
                    if (nodeKey <= key && dist < bestDist)
                    {
                        best = node;
                        bestDist = dist;
                        if (dist == 0)
                        {
                            return node;
                        }
                    }
                    const T* lt = Accessor::GetChild(node, 0);
                    node = Accessor::GetChild(node, bits >> (8 * sizeof(UPInt) - 1));
                    if (lt && lt != node)
                    {
                        lst = lt;
                    }
                    if (node == 0)
                    {
                        break;
                    }
                    bits <<= 1;
                }
                for (node = lst; node; node = Accessor::GetChild(node, Accessor::GetChild(node, 1) != 0))
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = key - nodeKey;
                    if (nodeKey <= key && dist < bestDist)
                    {
                        bestDist = dist;
                        best = node;
                    }
                }
            }
            return best;
        }


        T* Root;
    };

    template const AllocAddrNode* RadixTree<AllocAddrNode, AllocAddr::SizeAccessor>::FindGrEq(UPInt key) const;
}
}   // namespace f4m_14243e7f0

// @f4 0x14243e8a0
namespace f4m_14243e8a0 {
namespace Scaleform
{
    typedef size_t UPInt;

    struct AllocAddrNode
    {
        AllocAddrNode* pPrev;
        AllocAddrNode* pNext;
        AllocAddrNode* AddrParent;
        AllocAddrNode* AddrChild[2];
        AllocAddrNode* SizeParent;
        AllocAddrNode* SizeChild[2];
        UPInt          Addr;
        UPInt          Size;
    };

    class AllocAddr
    {
    public:
        struct AddrAccessor
        {
            static UPInt GetKey(const AllocAddrNode* n) { return n->Addr; }
            static const AllocAddrNode* GetChild(const AllocAddrNode* n, UPInt i) { return n->AddrChild[i]; }
        };

        struct SizeAccessor
        {
            static UPInt GetKey(const AllocAddrNode* n) { return n->Size; }
            static const AllocAddrNode* GetChild(const AllocAddrNode* n, UPInt i) { return n->SizeChild[i]; }
        };
    };

    template<class T, class Accessor>
    class RadixTree
    {
    public:
        // The node with the smallest key >= key, or null.
        const T* FindGrEq(UPInt key) const
        {
            const T* node = Root;
            const T* best = 0;
            UPInt bestDist = ~UPInt(0);
            if (node)
            {
                const T* rst = 0;
                UPInt bits = key;
                for (;;)
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = nodeKey - key;
                    if (nodeKey >= key && dist < bestDist)
                    {
                        best = node;
                        bestDist = dist;
                        if (dist == 0)
                        {
                            return node;
                        }
                    }
                    const T* rt = Accessor::GetChild(node, 1);
                    node = Accessor::GetChild(node, bits >> (8 * sizeof(UPInt) - 1));
                    if (rt && rt != node)
                    {
                        rst = rt;
                    }
                    if (node == 0)
                    {
                        break;
                    }
                    bits <<= 1;
                }
                for (node = rst; node; node = Accessor::GetChild(node, Accessor::GetChild(node, 0) == 0))
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = nodeKey - key;
                    if (nodeKey >= key && dist < bestDist)
                    {
                        bestDist = dist;
                        best = node;
                    }
                }
            }
            return best;
        }


        // The node with the largest key <= key, or null.
        // src: PC_PDB_2019 0x14243e8a0
        const T* FindLeEq(UPInt key) const
        {
            const T* node = Root;
            const T* best = 0;
            UPInt bestDist = ~UPInt(0);
            if (node)
            {
                const T* lst = 0;
                UPInt bits = key;
                for (;;)
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = key - nodeKey;
                    if (nodeKey <= key && dist < bestDist)
                    {
                        best = node;
                        bestDist = dist;
                        if (dist == 0)
                        {
                            return node;
                        }
                    }
                    const T* lt = Accessor::GetChild(node, 0);
                    node = Accessor::GetChild(node, bits >> (8 * sizeof(UPInt) - 1));
                    if (lt && lt != node)
                    {
                        lst = lt;
                    }
                    if (node == 0)
                    {
                        break;
                    }
                    bits <<= 1;
                }
                for (node = lst; node; node = Accessor::GetChild(node, Accessor::GetChild(node, 1) != 0))
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = key - nodeKey;
                    if (nodeKey <= key && dist < bestDist)
                    {
                        bestDist = dist;
                        best = node;
                    }
                }
            }
            return best;
        }


        T* Root;
    };

    template const AllocAddrNode* RadixTree<AllocAddrNode, AllocAddr::AddrAccessor>::FindLeEq(UPInt key) const;
}
}   // namespace f4m_14243e8a0

// @f4 0x14243e950
namespace f4m_14243e950 {
// src: PC_PDB_2019 0x14243e950
namespace Scaleform {

struct AllocAddrNode
{
    char pad[0x40];
    unsigned __int64 Addr;  // +0x40
    unsigned __int64 Size;  // +0x48
};

template <class T, class Accessor> class RadixTree
{
public:
    const T* FindLeEq(unsigned __int64 key) const;
    const T* FindGrEq(unsigned __int64 key) const;
    void* Root;
};

class AllocAddr
{
public:
    struct AddrAccessor {};
    void* pHeap;
    void* SizeTree;
    RadixTree<AllocAddrNode, AddrAccessor> AddrTree; // +0x10

    unsigned __int64 Free(unsigned __int64 addr, unsigned __int64 size);
private:
    unsigned __int64 mergeNodes(AllocAddrNode* prev, AllocAddrNode* next, unsigned __int64 addr, unsigned __int64 size);
};

unsigned __int64 AllocAddr::Free(unsigned __int64 addr, unsigned __int64 size)
{
    if (size == 0)
        return 0;
    AllocAddrNode* prev = (AllocAddrNode*)AddrTree.FindLeEq(addr);
    unsigned __int64 end = addr + size;
    AllocAddrNode* next = (AllocAddrNode*)AddrTree.FindGrEq(end);
    if (!prev || prev->Addr + prev->Size != addr)
        prev = 0;
    if (!next || next->Addr != end)
        next = 0;
    return mergeNodes(prev, next, addr, size);
}

}
}   // namespace f4m_14243e950

// @f4 0x14243ea60
namespace f4m_14243ea60 {
namespace Scaleform {
struct FreeNode {
    unsigned char treeLinks[0x18];
    FreeNode* child[2];
    unsigned char sizeTree[0x20];
    size_t size;
};
class AllocAddr {
public:
    size_t GetFreeSize() const;
    unsigned char allocator[0x10];
    FreeNode* root;
};
}
// src: recursive accumulation of the two address-tree branches
static inline void FUN_14243f060(const Scaleform::FreeNode* node, size_t& total) {
    if (node) {
        total += node->size;
        FUN_14243f060(node->child[0], total);
        FUN_14243f060(node->child[1], total);
    }
}
// src: PC_PDB_2019 0x14243ea60
size_t Scaleform::AllocAddr::GetFreeSize() const {
    size_t total = 0;
    FUN_14243f060(root, total);
    return total;
}
}   // namespace f4m_14243ea60

// @f4 0x14243ebe0
namespace f4m_14243ebe0 {
namespace Scaleform
{
typedef size_t UPInt;

struct AllocAddrNode
{
    AllocAddrNode* pPrev;
    AllocAddrNode* pNext;
    AllocAddrNode* AddrParent;
    AllocAddrNode* AddrChild[2];
    AllocAddrNode* SizeParent;
    AllocAddrNode* SizeChild[2];
    UPInt Addr;
    UPInt Size;
};

class AllocAddr
{
public:
    struct SizeAccessor
    {
        static UPInt GetKey(const AllocAddrNode* n) { return n->Size; }
        static AllocAddrNode** GetChildPtr(AllocAddrNode* n, UPInt i) { return &n->SizeChild[i]; }
        static void SetParent(AllocAddrNode* n, AllocAddrNode* p) { n->SizeParent = p; }
        static void ClearLinks(AllocAddrNode* n) { n->SizeParent = n->SizeChild[0] = n->SizeChild[1] = 0; }
    };
};

template <class T, class Accessor>
class RadixTreeMulti
{
public:
    void Insert(T* node);

    T* Root;
};

template <class T, class Accessor>
void RadixTreeMulti<T, Accessor>::Insert(T* node)
{
    node->pPrev = node;
    node->pNext = node;
    Accessor::ClearLinks(node);
    if (Root == 0) {
        Root = node;
        Accessor::SetParent(node, (T*)&Root);
        return;
    }

    T* tree = Root;
    UPInt key = Accessor::GetKey(node);
    UPInt bits = key;
    T** link;
    while (Accessor::GetKey(tree) != key) {
        link = Accessor::GetChildPtr(tree, bits >> (sizeof(UPInt) * 8 - 1));
        bits <<= 1;
        if (*link == 0) {
            *link = node;
            Accessor::SetParent(node, tree);
            return;
        }
        tree = *link;
    }
    node->pNext = tree->pNext;
    node->pPrev = tree;
    tree->pNext = node;
    node->pNext->pPrev = node;
}

// src: PC_PDB_2019 0x14243ebe0
template void RadixTreeMulti<AllocAddrNode, AllocAddr::SizeAccessor>::Insert(AllocAddrNode* node);
}  // namespace Scaleform
}   // namespace f4m_14243ebe0

// @f4 0x14243ec60
namespace f4m_14243ec60 {
// A node whose back link at +0x08 may point at the node itself.
struct SelfLinkedNode {
    void* unk00;
    SelfLinkedNode* unk08;
};

// True when the node's back link points at the node itself.
bool FUN_14243ec60(SelfLinkedNode* node) {
    return node->unk08 == node;
}
}   // namespace f4m_14243ec60

// @f4 0x14243ec70
namespace f4m_14243ec70 {
struct Result0;

struct Result0
{
	char pad00[0x8];
	unsigned __int64 u8;
};

Result0* FUN_14243e7f0();
void FUN_14243ef30(unsigned __int64, unsigned __int64);

unsigned __int64 FUN_14243ec70(unsigned __int64 auiArg0)
{
	Result0* r0 = FUN_14243e7f0();
	unsigned __int64 v1;
	v1 = (unsigned __int64)r0;
	if (r0)
	{
	unsigned __int64 v0 = r0->u8;
	FUN_14243ef30(auiArg0, v0);
	v1 = v0;
	}
	return v1;
}
}   // namespace f4m_14243ec70

// @f4 0x14243ed50
namespace f4m_14243ed50 {
struct TreeNode_14243ed50
{
    char pad00[0x10];
    TreeNode_14243ed50* parent;         // 0x10
    TreeNode_14243ed50* children[2];    // 0x18 left, 0x20 right
};

struct Tree_14243ed50
{
    TreeNode_14243ed50* root;

    void FUN_14243ed50(TreeNode_14243ed50* node);
};

void Tree_14243ed50::FUN_14243ed50(TreeNode_14243ed50* node)
{
    TreeNode_14243ed50** slot = &node->children[1];
    TreeNode_14243ed50* leaf = *slot;
    if (!leaf)
    {
        slot = &node->children[0];
        leaf = *slot;
    }
    if (leaf)
    {
        while (true)
        {
            TreeNode_14243ed50** next = &leaf->children[1];
            TreeNode_14243ed50* child = *next;
            if (!child)
            {
                next = &leaf->children[0];
                child = *next;
                if (!child)
                    break;
            }
            slot = next;
            leaf = child;
        }
        *slot = 0;
    }
    TreeNode_14243ed50* parent = node->parent;
    if (parent)
    {
        if (node == root)
            root = leaf;
        else
            parent->children[parent->children[0] != node] = leaf;
        if (leaf)
        {
            leaf->parent = parent;
            TreeNode_14243ed50* left = node->children[0];
            if (left)
            {
                leaf->children[0] = left;
                left->parent = leaf;
            }
            TreeNode_14243ed50* right = node->children[1];
            if (right)
            {
                leaf->children[1] = right;
                right->parent = leaf;
            }
        }
    }
    node->children[1] = 0;
    node->children[0] = 0;
    node->parent = 0;
}
}   // namespace f4m_14243ed50

// @f4 0x14243ee70
namespace f4m_14243ee70 {
struct BoundsTreeNode
{
    float minimum[4];
    float maximum[4];
    uintptr_t payload;
    BoundsTreeNode* parent;
    BoundsTreeNode* children[2];
};

struct BoundsTree
{
    BoundsTreeNode* root;
};

void FUN_14243ee70(BoundsTree* tree, BoundsTreeNode* node)
{
    BoundsTreeNode* replacement = node->children[1];
    BoundsTreeNode* const empty = 0;
    BoundsTreeNode** link = &node->children[1];
    if (replacement == empty)
    {
        replacement = node->children[0];
        link = &node->children[0];
    }
    if (replacement != empty)
    {
        for (;;)
        {
            BoundsTreeNode** nextLink = &replacement->children[1];
            BoundsTreeNode* next = *nextLink;
            if (!next)
            {
                nextLink = &replacement->children[0];
                next = *nextLink;
            }
            if (next == empty)
                break;
            link = nextLink;
            replacement = next;
        }
        *link = empty;
    }

    BoundsTreeNode* parent = node->parent;
    if (parent)
    {
        if (node == tree->root)
            tree->root = replacement;
        else
            parent->children[parent->children[0] != node] = replacement;

        if (replacement != empty)
        {
            replacement->parent = parent;
            BoundsTreeNode* left = node->children[0];
            if (left)
            {
                replacement->children[0] = left;
                left->parent = replacement;
            }
            BoundsTreeNode* right = node->children[1];
            if (right)
            {
                replacement->children[1] = right;
                right->parent = replacement;
            }
        }
    }

    node->children[1] = empty;
    node->children[0] = empty;
    node->parent = empty;
}
}   // namespace f4m_14243ee70

// @f4 0x14243ef30
namespace f4m_14243ef30 {
uint64_t FUN_14243ee70(uint64_t, uint64_t, uint64_t);

void FUN_14243ef30(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value1 == arg2)) {
        const uint64_t value81 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        *reinterpret_cast<uint64_t*>(value81) = value1;
        *reinterpret_cast<uint64_t*>(value1 + 0x8) = value81;
        const uint64_t value221 = *reinterpret_cast<const uint64_t*>(arg2 + 0x28);
        if (!(value221 == 0)) {
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>(arg1);
            if (!(arg2 != value311)) {
                *reinterpret_cast<uint64_t*>(arg1) = value1;
            } else {
                const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value221 + 0x30);
                *reinterpret_cast<uint64_t*>(value221 + (((static_cast<uint64_t>(0) & 0xffffffffffffff00ULL) | static_cast<uint8_t>(value411 != arg2)) * 8) + 0x30) = value1;
            }
            *reinterpret_cast<uint64_t*>(value1 + 0x28) = value221;
            const uint64_t value601 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
            if (!(value601 == 0)) {
                *reinterpret_cast<uint64_t*>(value1 + 0x30) = value601;
                *reinterpret_cast<uint64_t*>(value601 + 0x28) = value1;
            }
            const uint64_t value771 = *reinterpret_cast<const uint64_t*>(arg2 + 0x38);
            if (!(value771 == 0)) {
                *reinterpret_cast<uint64_t*>(value1 + 0x38) = value771;
                *reinterpret_cast<uint64_t*>(value771 + 0x28) = value1;
            }
        }
        *reinterpret_cast<uint64_t*>(arg2 + 0x38) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg2 + 0x30) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg2 + 0x28) = static_cast<uint64_t>(0);
    } else {
        FUN_14243ee70(arg1, arg2, value1);
    }
}
}   // namespace f4m_14243ef30

// @f4 0x14243efa0
namespace f4m_14243efa0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member10_Object k10;
};

unsigned __int64 FUN_14243e8a0(void*);
void FUN_14243ef30(void*, unsigned __int64);
void FUN_14243ed50(void*, unsigned __int64);
void FUN_14243f450(Object*, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_14243efa0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = FUN_14243e8a0(&apThis->k10);
	unsigned __int64 v0 = r0;
	FUN_14243ef30(&apThis->k8, v0);
	FUN_14243ed50(&apThis->k10, v0);
	FUN_14243f450(apThis, v0, auiArg1, auiArg2);
}
}   // namespace f4m_14243efa0
