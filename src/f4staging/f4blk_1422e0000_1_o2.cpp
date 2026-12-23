// src/f4staging/f4blk_1422e0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1422e16d0
namespace f4m_1422e16d0 {
extern char* DAT_1438718a0;
extern char* DAT_1438718a8;
extern char* DAT_1438718b0;
extern char* DAT_1438718b8;
extern char* DAT_1438718c0;
extern char* DAT_1438718c8;
extern char* DAT_1438718d0;
extern char* DAT_1438718d8;

namespace Scaleform { namespace GFx {

// src: PC_PDB_2019 0x1422e16d0
const char* FontFlagsToString(unsigned int matchFontFlags)
{
    if (matchFontFlags == 0)
        return DAT_1438718a0;
    unsigned style = matchFontFlags & 3;
    if (matchFontFlags & 0x10)
    {
        if ((unsigned char)style == 3)
            return DAT_1438718d8;
        if (matchFontFlags & 2)
            return DAT_1438718c8;
        char* r = DAT_1438718c0;
        if (matchFontFlags & 1)
            r = DAT_1438718d0;
        return r;
    }
    if ((unsigned char)style == 3)
        return DAT_1438718b8;
    if (matchFontFlags & 2)
        return DAT_1438718a8;
    char* r = DAT_1438718a0;
    if (matchFontFlags & 1)
        r = DAT_1438718b0;
    return r;
}

}}
}   // namespace f4m_1422e16d0

// @f4 0x1422e1740
namespace f4m_1422e1740 {
struct Object;

struct Object
{
    __int64 m0; // +0x0
};


void FUN_1422e1740(Object* apArg1)
{
    apArg1->m0 = -2;
}
}   // namespace f4m_1422e1740

// @f4 0x1422e1750
namespace f4m_1422e1750 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1422e1750();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1422e1750()
{
    return form;
}
}   // namespace f4m_1422e1750

// @f4 0x1422e1760
namespace f4m_1422e1760 {
extern void FUN_14210ebf0(uint64_t);

uint64_t FUN_1422e1760(int64_t argument1)
{
  FUN_14210ebf0((uint64_t)(*(uint64_t *)(argument1 + 0x48)));
  return *(uint64_t *)(argument1 + 0x48);
}
}   // namespace f4m_1422e1760

// @f4 0x1422e1890
namespace f4m_1422e1890 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

void FUN_14210ebf0(void*, int);

void* FUN_1422e1890(Object* apArg1, int apArg2)
{
    if (apArg2 == 0x14)
    {
        if (apArg1->m8 != 0)
        {
            FUN_14210ebf0(apArg1->m8, apArg2);
        }
        return apArg1->m8;
    }
    if (apArg2 == 0x17)
    {
        if (apArg1->m10 != 0)
        {
            FUN_14210ebf0(apArg1->m10, apArg2);
        }
        return apArg1->m10;
    }
    if (apArg2 == 0x16)
    {
        if (apArg1->m18 != 0)
        {
            FUN_14210ebf0(apArg1->m18, apArg2);
        }
        return apArg1->m18;
    }
    if (apArg2 == 1)
    {
        if (apArg1->m20 != 0)
        {
            FUN_14210ebf0(apArg1->m20, apArg2);
        }
        return apArg1->m20;
    }
    return apArg1->m28->vf3(apArg2);
}
}   // namespace f4m_1422e1890

// @f4 0x1422e19a0
namespace f4m_1422e19a0 {
extern void FUN_1422dd7a0(uint64_t, uint64_t);

void FUN_1422e19a0(int64_t argument1,int64_t argument2)
{

  if (argument2 != *(int64_t *)(argument1 + 0x48)) {
    FUN_1422dd7a0((uint64_t)(argument1 + 0x10), (uint64_t)(&argument2));
  }
  return;
}
}   // namespace f4m_1422e19a0

// @f4 0x1422e19d0
namespace f4m_1422e19d0 {
void FUN_142936d4a(void*);

void* FUN_1422e19d0(void* apArg1)
{
    FUN_142936d4a(apArg1);
    return apArg1;
}
}   // namespace f4m_1422e19d0

// @f4 0x1422e1a00
namespace f4m_1422e1a00 {
struct Object;

struct Object
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void FUN_1422e1a00(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m68 != 0)
    {
        FUN_14210ec90(apArg1->m68);
    }
    apArg1->m68 = apArg2;
}
}   // namespace f4m_1422e1a00

// @f4 0x1422e1bc0
namespace f4m_1422e1bc0 {
// src: PC_PDB_2019 0x1422e1bc0

extern "C" void FUN_14210ec90(void* p);

namespace Scaleform {
namespace Alg {
uint8_t UpperBit(size_t val);
}

struct AllocInfo {
    uint32_t StatId;
    __forceinline AllocInfo(uint32_t id) : StatId(id) {}
};

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void* Alloc(size_t size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, size_t newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAutoHeapAlign(const void* pthis, size_t size, size_t align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* pthis, size_t size, const AllocInfo* info = 0);
};

extern "C" MemoryHeap* DAT_146577eb0;

template <class T, int SID>
struct AllocatorLH {
    __forceinline static void* Alloc(const void* pheapAddr, size_t size) {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    __forceinline static void Free(void* ptr) {
        DAT_146577eb0->Free(ptr);
    }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    struct NodeHashF {
        __forceinline size_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetCachedEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetNodeEntry {
public:
    ptrdiff_t NextInChain;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    enum { HashMinSize = 8 };
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };

    TableType* pTable;

    __forceinline HashSetBase() : pTable(0) {}

    __forceinline Entry& E(size_t index) {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    void Clear();

private:
    template <class CRef>
    void add(void* pheapAddr, const CRef& key, size_t hashValue);
    void setRawCapacity(void* pheapAddr, size_t newSize);
};
}

namespace Scaleform {
class String {
public:
    struct DataDesc {
        size_t Size;
        int32_t RefCount;
        char Data[1];
    };
    uintptr_t HeapTypeBits;
    static size_t BernsteinHashFunctionCIS(const void* pdataIn, size_t size, size_t seed = 5381);
};

namespace GFx {
class Font {
public:
    virtual void vfn0();
    virtual const char* GetName();
    uint64_t fields[2];
    uint32_t flagsPad;
    uint32_t Flags;
};

class FontHandle {
public:
    uint64_t baseFields[3];
    uint32_t OverriddenFontFlags;
    String FontName;
    uint64_t handleMember;
    Font* pFont;
};

struct FontManager {
    struct NodePtr {
        FontHandle* pNode;
        bool SearchedForNonDeviceFont;
    };
    struct NodePtrHashOp {
        __forceinline size_t operator()(const NodePtr& data) const {
            FontHandle* node = data.pNode;
            String::DataDesc* desc = reinterpret_cast<String::DataDesc*>(
                node->FontName.HeapTypeBits & ~uintptr_t(3));
            const char* name;
            if ((desc->Size & 0x7fffffffffffffffULL) == 0) {
                name = node->pFont->GetName();
            } else {
                name = desc->Data;
            }
            uint32_t fontFlags = node->pFont->Flags;
            uint32_t matchFlags = (node->OverriddenFontFlags | fontFlags) & 3;
            size_t len = strlen(name);
            size_t h = String::BernsteinHashFunctionCIS(name, len, 5381);
            return h ^ ((matchFlags | fontFlags) & 3);
        }
    };
};
}}

typedef Scaleform::GFx::FontManager::NodePtr NodeT;
typedef Scaleform::GFx::FontManager::NodePtrHashOp HashFT;
typedef Scaleform::AllocatorLH<NodeT, 2> AllocT;
typedef Scaleform::HashsetCachedEntry<NodeT, HashFT> EntryT;
typedef Scaleform::HashSetBase<NodeT, HashFT, HashFT, AllocT, EntryT> SelfSet;

template <>
void SelfSet::setRawCapacity(void* pheapAddr, size_t newSize) {

    if (newSize == 0) {
        Clear();
        return;
    }
    if (newSize < HashMinSize) {
        newSize = HashMinSize;
    } else {
        newSize = size_t(1) << (Scaleform::Alg::UpperBit(newSize - 1) + 1);
    }
    SelfSet newHash;
    newHash.pTable = static_cast<TableType*>(
        AllocT::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (size_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }
    if (pTable) {
        for (size_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT* e = &E(i);
            if (!e->IsEmpty()) {
                size_t hv = HashFT()(e->Value);
                newHash.add<NodeT>(pheapAddr, e->Value, hv);
                e->Free();
            }
        }
        AllocT::Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace f4m_1422e1bc0

// @f4 0x1422e1f00
namespace f4m_1422e1f00 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* FUN_1422e23c0(void*, void*, void*);

void* FUN_1422e1f00(void* apArg1, Object* apArg2, void* apArg3)
{
    void* result = FUN_1422e23c0(apArg1, apArg3, apArg3);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1422e1f00
