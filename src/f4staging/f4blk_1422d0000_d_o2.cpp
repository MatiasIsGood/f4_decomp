// src/f4staging/f4blk_1422d0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1422dd210
namespace f4m_1422dd210 {
extern "C" {
void __declspec(dllimport) EnterCriticalSection(void* lock);
void __declspec(dllimport) LeaveCriticalSection(void* lock);
}

// Stand-in for the render manager. The two virtual functions used here occupy
// vftable slots 14 (0x70) and 15 (0x78).
struct RenderManager {
    virtual void v00() {}
    virtual void v01() {}
    virtual void v02() {}
    virtual void v03() {}
    virtual void v04() {}
    virtual void v05() {}
    virtual void v06() {}
    virtual void v07() {}
    virtual void v08() {}
    virtual void v09() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void invalidateSurfaces() {}
    virtual void updateRenderTargetSurface(void* surface, void* info) {}
};

struct CommandQueue {
    char reserved[0x70];
    char lock[0x28];
};

// Object at DrawableImageContext + 0x150; slot 2 fills in the render info.
struct RenderInfoProvider {
    virtual void p00() {}
    virtual void p01() {}
    virtual void getRenderInfo(void* rifs) {}
};

struct DrawableImageContext {
    char reserved0[0x150];
    RenderInfoProvider* provider;
    char reserved1[0x48];
    void* override0;
    void* override1;
    void* override2;
    void* override3;
};

struct RenderTarget {
    char reserved[0x20];
    void* surface;
};

struct RenderInfo {
    void* f0;
    void* f1;
    void* f2;
    void* f3;
};

namespace Scaleform { namespace Render {

struct DrawableImage {
    char reserved0[0x10];
    RenderManager* volatile pManager;         // 0x10
    char reserved1[0x2c];
    volatile uint32_t DrawableImageState;     // 0x44
    char reserved2[0x8];
    CommandQueue* pQueue;                     // 0x50
    char reserved3[0x58];
    DrawableImageContext* pContext;           // 0xb0
    RenderTarget* pRT;                        // 0xb8
    char reserved4[0x40];

    // src: PC_PDB_2019 0x1422dd210
protected: void updateRenderTargetRT();
};

void DrawableImage::updateRenderTargetRT()
{
    if (!this->pManager)
        return;

    CommandQueue* queue = this->pQueue;
    EnterCriticalSection(&queue->lock);
    if (this->DrawableImageState & 3u) {
        if (this->pManager) {
            this->pManager->invalidateSurfaces();
            this->DrawableImageState &= ~3u;
        }
    }
    LeaveCriticalSection(&queue->lock);

    DrawableImageContext* context = this->pContext;
    RenderInfo rifs = {};
    RenderInfo* info = &rifs;
    context->provider->getRenderInfo(info);
    if (context->override0)
        info->f0 = context->override0;
    if (context->override1)
        info->f1 = context->override1;
    if (context->override2)
        info->f2 = context->override2;
    if (context->override3)
        info->f3 = context->override3;

    this->pManager->updateRenderTargetSurface(this->pRT->surface, info->f1);
}

} }
}   // namespace f4m_1422dd210

// @f4 0x1422dd480
namespace f4m_1422dd480 {
struct TaggedStringData_1422dd480
{
    uint64_t header;                                  
    uint32_t unk08;                                   
    char text[1];                                     
};

struct StringProvider_1422dd480
{
    virtual void unk00();
    virtual const char* getString();
    uint8_t unk08[0x14];                              
    uint32_t flags;                                   
};

struct StringNode_1422dd480
{
    uint8_t unk00[0x18];                              
    uint32_t flags;                                   
    uint8_t unk1c[4];                                 
    void* taggedPointer;                              
    uint8_t unk28[8];                                 
    StringProvider_1422dd480* provider;               
};

struct LookupContext_1422dd480
{
    StringNode_1422dd480* node;                       
};
uint64_t FUN_142124630(const char*,size_t,uint32_t);
void FUN_1422ddaa0(void* arg1, void* arg2, LookupContext_1422dd480* arg3, uint64_t key);

void FUN_1422dd480(void* arg1, void* arg2, LookupContext_1422dd480* arg3)
{
    StringNode_1422dd480* node = arg3->node;
    TaggedStringData_1422dd480* data = (TaggedStringData_1422dd480*)((uintptr_t)node->taggedPointer & ~(uintptr_t)3);
    const char* str;
    if ((0x7fffffffffffffffULL & data->header) == 0)
        str = node->provider->getString();
    else
        str = (const char*)((uintptr_t)data + 0xc);

    StringProvider_1422dd480* provider = node->provider;
    uint32_t nodeFlags = node->flags;
    uint32_t providerFlags = provider->flags;
    uint32_t combined = (nodeFlags | providerFlags) & 3;
    size_t length = strlen(str);
    uint64_t hash = FUN_142124630(str, length, 0x1505);
    return FUN_1422ddaa0(arg1, arg2, arg3, (((uint64_t)combined | (uint64_t)providerFlags) & 3) ^ hash);
}
}   // namespace f4m_1422dd480

// @f4 0x1422dd530
namespace f4m_1422dd530 {
struct TaggedStringData_1422dd530
{
    uint64_t header;                                  
    uint32_t field08;                                   
    char text[1];                                     
};

struct StringProvider_1422dd530
{
    virtual void unk00();
    virtual const char* unk08();
    uint8_t field08[0x14];                              
    uint32_t flags;                                   
};

struct StringNode_1422dd530
{
    uint8_t unk00[0x18];                              
    uint32_t flags;                                   
    uint8_t unk1c[4];                                 
    void* taggedPointer;                              
    uint8_t unk28[8];                                 
    StringProvider_1422dd530* provider;               
};

struct LookupContext_1422dd530
{
    StringNode_1422dd530* node;                       
};
uint64_t FUN_142124630(const char*,size_t,uint32_t);
void FUN_1422ddc20(void* arg1, void* arg2, LookupContext_1422dd530* arg3, uint64_t key);

void FUN_1422dd530(void* arg1, void* arg2, LookupContext_1422dd530* arg3)
{
    StringNode_1422dd530* node = arg3->node;
    TaggedStringData_1422dd530* data = (TaggedStringData_1422dd530*)((uintptr_t)node->taggedPointer & ~(uintptr_t)3);
    const char* str;
    if ((0x7fffffffffffffffULL & data->header) == 0)
        str = node->provider->unk08();
    else
        str = (const char*)((uintptr_t)data + 0xc);

    StringProvider_1422dd530* provider = node->provider;
    uint32_t nodeFlags = node->flags;
    uint32_t providerFlags = provider->flags;
    uint32_t combined = (nodeFlags | providerFlags) & 3;
    size_t length = strlen(str);
    uint64_t hash = FUN_142124630(str, length, 0x1505);
    return FUN_1422ddc20(arg1, arg2, arg3, (((uint64_t)combined | (uint64_t)providerFlags) & 3) ^ hash);
}
}   // namespace f4m_1422dd530

// @f4 0x1422dd730
namespace f4m_1422dd730 {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t FUN_1422ddd60(Object* object);

Element* FUN_1422dd730(Object* object)
{
    int64_t index = FUN_1422ddd60(object);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace f4m_1422dd730

// @f4 0x1422dd760
namespace f4m_1422dd760 {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t FUN_1422dde20(Object* object);

Element* FUN_1422dd760(Object* object)
{
    int64_t index = FUN_1422dde20(object);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace f4m_1422dd760

// @f4 0x1422dd7a0
namespace f4m_1422dd7a0 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};
template <class T, int SID> struct AllocatorDH {};

class String {
public:
    struct DataDesc {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
    };
    uintptr_t HeapTypeBits;

    __forceinline DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const {
        return GetData()->Size & 0x7fffffffffffffffULL;
    }
    __forceinline const char* ToCStr() const {
        return GetData()->Data;
    }
    static uint64_t BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    template <class K>
    __forceinline bool operator==(const K& src) const { return First == src; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {
        template <class K>
        __forceinline uint64_t operator()(const K& data) const {
            return HashF()(data);
        }
    };
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    __forceinline Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    template <class K>
    void RemoveAlt(const K& key);

    struct Iterator {
        HashSetBase* pHash;
        int64_t Index;

        template <class K>
        void RemoveAlt(const K& key);
    };
};

namespace GFx {
class FontData {
public:
    virtual ~FontData();
    virtual const char* GetName() const;
    uint8_t unk08[0x14];
    uint32_t Flags;
};
class FontHandle {
public:
    uint8_t unk00[0x18];
    uint32_t OverriddenFontFlags;
    uint32_t unk1c;
    String FontName;
    uint64_t unk28;
    FontData* pFont;
};
class FontManager {
public:
    struct NodePtr {
        FontHandle* pNode;
        bool IsSearch;
        __forceinline NodePtr(FontHandle* p) : pNode(p), IsSearch(false) {}
        __forceinline NodePtr(const NodePtr& o) : pNode(o.pNode), IsSearch(o.IsSearch) {}
        bool operator==(const NodePtr& o) const;
    };
    struct NodePtrHashOp {
        __forceinline uint64_t operator()(FontHandle* p) const {
            const char* name;
            if (p->FontName.GetSize() == 0) {
                name = p->pFont->GetName();
            } else {
                name = p->FontName.ToCStr();
            }
            uint32_t f1 = p->OverriddenFontFlags;
            uint32_t f2 = p->pFont->Flags;
            uint32_t flags = (f1 | f2) & 3;
            uint64_t h = String::BernsteinHashFunctionCIS(name, strlen(name), 5381);
            return h ^ ((flags | f2) & 3);
        }
    };
};
}
}

typedef Scaleform::GFx::FontManager::NodePtr NodeT;
typedef Scaleform::GFx::FontManager::NodePtrHashOp AltHashF_T;
typedef Scaleform::HashsetCachedEntry<NodeT, AltHashF_T> EntryT;
typedef Scaleform::HashSetBase<NodeT, AltHashF_T, AltHashF_T, Scaleform::AllocatorLH<NodeT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1422dd7a0
template <>
template <>
void TargetHashSet::RemoveAlt<Scaleform::GFx::FontHandle* >(Scaleform::GFx::FontHandle* const& key)
{
    if (pTable == 0)
        return;

    uint64_t hashValue = AltHashF_T()(key);
    int64_t index = hashValue & pTable->SizeMask;

    EntryT* e = &E(index);

    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != static_cast<uint64_t>(index)))
        return;

    int64_t naturalIndex = index;
    int64_t prevIndex = -1;

    while ((e->GetCachedHash(pTable->SizeMask) != static_cast<uint64_t>(naturalIndex)) || !(e->Value == key)) {
        prevIndex = index;
        index = e->NextInChain;
        if (index == -1)
            return;
        e = &E(index);
    }

    if (naturalIndex == index) {
        if (!e->IsEndOfChain()) {
            EntryT* nextEntry = &E(e->NextInChain);
            e->Clear();
            new (e) EntryT(*nextEntry);
            e = nextEntry;
        }
    } else {
        E(prevIndex).NextInChain = e->NextInChain;
    }

    e->Clear();
    pTable->EntryCount--;
}
}   // namespace f4m_1422dd7a0

// @f4 0x1422dd920
namespace f4m_1422dd920 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};
template <class T, int SID> struct AllocatorDH {};

class String {
public:
    struct DataDesc {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
    };
    uintptr_t HeapTypeBits;

    __forceinline DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const {
        return GetData()->Size & 0x7fffffffffffffffULL;
    }
    __forceinline const char* ToCStr() const {
        return GetData()->Data;
    }
    static uint64_t BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    template <class K>
    __forceinline bool operator==(const K& src) const { return First == src; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {
        template <class K>
        __forceinline uint64_t operator()(const K& data) const {
            return HashF()(data);
        }
    };
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    __forceinline Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    template <class K>
    void RemoveAlt(const K& key);

    struct Iterator {
        HashSetBase* pHash;
        int64_t Index;

        template <class K>
        void RemoveAlt(const K& key);
    };
};

namespace GFx {
class FontData {
public:
    virtual ~FontData();
    virtual const char* GetName() const;
    uint8_t unk08[0x14];
    uint32_t Flags;
};
class FontHandle {
public:
    uint8_t unk00[0x18];
    uint32_t OverriddenFontFlags;
    uint32_t unk1c;
    String FontName;
    uint64_t unk28;
    FontData* pFont;
};
class FontManager {
public:
    struct NodePtr {
        FontHandle* pNode;
        bool IsSearch;
        __forceinline NodePtr(const NodePtr& o) : pNode(o.pNode), IsSearch(o.IsSearch) {}
        bool operator==(const NodePtr& o) const;
    };
    struct NodePtrHashOp {
        __forceinline uint64_t operator()(const NodePtr& n) const {
            FontHandle* p = n.pNode;
            const char* name;
            if (p->FontName.GetSize() == 0) {
                name = p->pFont->GetName();
            } else {
                name = p->FontName.ToCStr();
            }
            uint32_t f1 = p->OverriddenFontFlags;
            uint32_t f2 = p->pFont->Flags;
            uint32_t flags = (f1 | f2) & 3;
            uint64_t h = String::BernsteinHashFunctionCIS(name, strlen(name), 5381);
            return h ^ ((flags | f2) & 3);
        }
    };
};
}
}

typedef Scaleform::GFx::FontManager::NodePtr NodeT;
typedef Scaleform::GFx::FontManager::NodePtrHashOp AltHashF_T;
typedef Scaleform::HashsetCachedEntry<NodeT, AltHashF_T> EntryT;
typedef Scaleform::HashSetBase<NodeT, AltHashF_T, AltHashF_T, Scaleform::AllocatorLH<NodeT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1422dd920
template <>
template <>
void TargetHashSet::Iterator::RemoveAlt<NodeT >(const NodeT& key)
{
    TargetHashSet* ph = pHash;
    uint64_t hashValue = AltHashF_T()(key);
    int64_t index = hashValue & ph->pTable->SizeMask;

    EntryT* e = &ph->E(index);

    if (e->IsEmpty() || (e->GetCachedHash(ph->pTable->SizeMask) != static_cast<uint64_t>(index)))
        return;

    int64_t naturalIndex = index;
    int64_t prevIndex = -1;

    while ((e->GetCachedHash(ph->pTable->SizeMask) != static_cast<uint64_t>(naturalIndex)) || !(e->Value == key)) {
        prevIndex = index;
        index = e->NextInChain;
        if (index == -1)
            return;
        e = &ph->E(index);
    }

    if (index == Index) {
        if (naturalIndex == index) {
            if (!e->IsEndOfChain()) {
                EntryT* nextEntry = &ph->E(e->NextInChain);
                e->Clear();
                new (e) EntryT(*nextEntry);
                Index--;
                e = nextEntry;
            }
        } else {
            ph->E(prevIndex).NextInChain = e->NextInChain;
        }

        e->Clear();
        ph->pTable->EntryCount--;
    }
}
}   // namespace f4m_1422dd920

// @f4 0x1422ddaa0
namespace f4m_1422ddaa0 {
// src: PC_PDB_2019 0x1422ddaa0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace GFx {
class FontHandle;
}

struct __declspec(align(16)) NodePtr
{
    GFx::FontHandle* pNode;
    bool SearchedForNonDeviceFont;

    NodePtr() { }
    NodePtr(GFx::FontHandle* pnode) : pNode(pnode), SearchedForNonDeviceFont(false) { }
    NodePtr(const NodePtr& o) : pNode(o.pNode), SearchedForNonDeviceFont(o.SearchedForNonDeviceFont) { }
};

struct CachedEntry
{
    SPInt NextInChain;
    UPInt HashValue;
    NodePtr Value;

    CachedEntry() : NextInChain(-2) { }
    CachedEntry(const NodePtr& key, SPInt next) : NextInChain(next), Value(key) { }
    CachedEntry(const CachedEntry& e)
        : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) { }
    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt mask) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
};

struct TableType
{
    UPInt EntryCount;
    UPInt SizeMask;
};

struct HashSetBaseView
{
    TableType* pTable;

    CachedEntry& E(UPInt index)
    {
        return *(((CachedEntry*) (pTable + 1)) + index);
    }
};

} // namespace Scaleform

extern "C" void FUN_1422e1bc0(void* self, void* context, unsigned __int64 capacity);

// src: PC_PDB_2019 0x1422ddaa0
void FUN_1422ddaa0(Scaleform::HashSetBaseView* self,
                   void* pmemAddr,
                   Scaleform::GFx::FontHandle* const& key,
                   Scaleform::UPInt hashValue)
{
    // CheckExpand (inlined)
    if (!self->pTable)
        FUN_1422e1bc0(self, pmemAddr, 8);
    else if (self->pTable->EntryCount * 5 > self->pTable->SizeMask * 4 + 4)
        FUN_1422e1bc0(self, pmemAddr, self->pTable->SizeMask * 2 + 2);

    hashValue &= self->pTable->SizeMask;
    ++self->pTable->EntryCount;

    Scaleform::UPInt index = hashValue;
    Scaleform::CachedEntry* naturalEntry = &self->E(index);

    if (naturalEntry->IsEmpty())
    {
        new (naturalEntry) Scaleform::CachedEntry(Scaleform::NodePtr(key), -1);
    }
    else
    {
        Scaleform::UPInt blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & self->pTable->SizeMask;
        } while (!self->E(blankIndex).IsEmpty());

        Scaleform::CachedEntry* blankEntry = &self->E(blankIndex);

        if (naturalEntry->GetCachedHash(self->pTable->SizeMask) == index)
        {
            new (blankEntry) Scaleform::CachedEntry(*naturalEntry);
            unsigned char npbuf[16];
            *(Scaleform::GFx::FontHandle**)npbuf = key;
            npbuf[8] = 0;
            memcpy(&naturalEntry->Value, npbuf, 16);
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            Scaleform::SPInt collidedIndex = (Scaleform::SPInt)naturalEntry->GetCachedHash(self->pTable->SizeMask);
            for (;;)
            {
                Scaleform::CachedEntry* e = &self->E(collidedIndex);
                if (e->NextInChain == (Scaleform::SPInt)index)
                {
                    new (blankEntry) Scaleform::CachedEntry(*naturalEntry);
                    e->NextInChain = (Scaleform::SPInt)blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            unsigned char npbuf[16];
            *(Scaleform::GFx::FontHandle**)npbuf = key;
            npbuf[8] = 0;
            memcpy(&naturalEntry->Value, npbuf, 16);
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace f4m_1422ddaa0

// @f4 0x1422ddc20
namespace f4m_1422ddc20 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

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
    __forceinline uint64_t operator()(const T& data) const {
        const uint8_t* p = reinterpret_cast<const uint8_t*>(&data);
        uint64_t h = 5381;
        uint64_t n = sizeof(T);
        while (n > 0) {
            h = h * 65599 + p[--n];
        }
        return h;
    }
};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        const C* pFirst;
        const U* pSecond;
    };

    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void CheckExpand(void* pmemAddr);

private:
    void setRawCapacity(void* pheapAddr, uint64_t newSize);

    __forceinline void checkExpandInline(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, 8);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);
};

namespace GFx {
class FontHandle {};
class FontManager {
public:
    struct NodePtr {
        FontHandle* pNode;
        bool bFlag;
        __forceinline NodePtr(const NodePtr& o) : pNode(o.pNode), bFlag(o.bFlag) {}
    };
    struct NodePtrHashOp {};
};
}

typedef GFx::FontManager::NodePtr ValT;
typedef GFx::FontManager::NodePtrHashOp HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorLH<ValT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1422ddc20
template <>
template <>
void TargetHashSet::add<ValT >(void* pmemAddr, const ValT& key, uint64_t hashValue)
{
    CheckExpand(pmemAddr);

    hashValue &= pTable->SizeMask;
    uint64_t index = hashValue;
    pTable->EntryCount++;

    EntryT* naturalEntry = &E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) EntryT(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryT* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;) {
                EntryT* e = &E(collidedIndex);
                if (e->NextInChain == static_cast<int64_t>(index)) {
                    new (blankEntry) EntryT(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}
}   // namespace f4m_1422ddc20

// @f4 0x1422ddd60
namespace f4m_1422ddd60 {
struct VTableObj_1422ddd60;

struct VTableObjVtbl_1422ddd60 {
    void* unk00;                                        
    const char* (*unk08)(VTableObj_1422ddd60* self);    
};

struct VTableObj_1422ddd60 {
    VTableObjVtbl_1422ddd60* vtbl;                      
    uint64_t unk08;                                     
    uint64_t unk10;                                     
    uint32_t unk18;                                     
    uint32_t flags1c;                                   
};

struct StringObj_1422ddd60 {
    uint64_t unk00;                                     
    uint32_t unk08;                                     
    char text[1];                                       
};

struct Node_1422ddd60 {
    uint64_t unk00;                                     
    uint64_t unk08;                                     
    uint64_t unk10;                                     
    uint32_t flags18;                                   
    uint32_t unk1c;                                     
    uint64_t taggedString;                              
    uint64_t unk28;                                     
    VTableObj_1422ddd60* obj30;                         
};

struct TableState_1422ddd60 {
    uint64_t unk00;                                     
    uint64_t mask;                                      
};

struct Table_1422ddd60 {
    TableState_1422ddd60* state;                        
};

uint64_t FUN_142124630(const char* text, size_t length, uint32_t seed);
uint64_t FUN_1422ddea0(Table_1422ddd60* table, Node_1422ddd60** key, uint64_t value);

uint64_t FUN_1422ddd60(Table_1422ddd60* table, Node_1422ddd60** key)
{
    if (table->state == 0)
        return (uint64_t)-1;

    Node_1422ddd60* node = *key;
    StringObj_1422ddd60* strObj = (StringObj_1422ddd60*)(node->taggedString & ~(uint64_t)3);
    const char* text;
    if ((strObj->unk00 & 0x7fffffffffffffffULL) == 0) {
        VTableObj_1422ddd60* obj = node->obj30;
        text = obj->vtbl->unk08(obj);
    } else {
        text = strObj->text;
    }

    VTableObj_1422ddd60* obj = node->obj30;
    uint32_t flags18 = node->flags18;
    uint32_t objFlags = obj->flags1c;
    uint32_t flags = (flags18 | objFlags) & 3;
    size_t length = strlen(text);
    uint64_t hash = FUN_142124630(text, length, 0x1505);
    uint64_t value = (hash ^ ((flags | objFlags) & 3)) & table->state->mask;
    return FUN_1422ddea0(table, key, value);
}
}   // namespace f4m_1422ddd60

// @f4 0x1422dde20
namespace f4m_1422dde20 {
struct HashContext_1422dde20 {
    void* table;                 
};

struct NameInfo_1422dde20 {
    const char* name;            
    uint32_t flags;              
};

struct TableBlock_1422dde20 {
    uint64_t unk00;              
    uint64_t mask;               
};

uint64_t FUN_142124630(const char* name, size_t length, uint32_t seed);
uint64_t FUN_1422ddfd0(HashContext_1422dde20* context, NameInfo_1422dde20* info, uint64_t value);

uint64_t FUN_1422dde20(HashContext_1422dde20* context, NameInfo_1422dde20* info)
{
    if (context->table == 0)
        return (uint64_t)-1;

    const char* name = info->name;
    size_t length = strlen(name);

    uint32_t flags = info->flags;
    uint64_t hash = FUN_142124630(name, length, 0x1505);
    uint64_t value = (hash ^ (flags & 3)) & ((TableBlock_1422dde20*)context->table)->mask;
    return FUN_1422ddfd0(context, info, value);
}
}   // namespace f4m_1422dde20

// @f4 0x1422ddea0
namespace f4m_1422ddea0 {
// src: PC_PDB_2019 0x1422ddea0

namespace Scaleform {

class String {
public:
    static int CompareNoCase(const char* pstr1, const char* pstr2);
};

struct StringData {
    unsigned __int64 Size;
    long RefCount;
    char Data[1];
};

class StringLH {
    StringData* pData;

public:
    StringData* GetData() const
    {
        return (StringData*)((unsigned __int64)pData & ~(unsigned __int64)3);
    }
    bool IsEmpty() const
    {
        return (GetData()->Size & 0x7fffffffffffffffull) == 0;
    }
    const char* ToCStr() const { return GetData()->Data; }
};

namespace GFx {

class Font {
public:
    virtual ~Font();
    virtual const char* GetName() const;

    char pad0[0x14];
    unsigned FontFlags;

    unsigned GetFontFlags() const { return FontFlags; }
};

enum FontFlagBits {
    FF_CreateFont_Mask = 0x00000010,
    FF_DeviceFont      = 0x00000100,
    FF_BoldItalic      = 0x00000203
};

class FontHandle {
public:
    char pad0[0x18];
    unsigned OverridenFontFlags;
    unsigned pad1;
    StringLH FontName;
    float FontScaleFactor;
    unsigned pad2;
    Font* pFont;

    Font* GetFont() const { return pFont; }
    unsigned GetFontFlags() const { return pFont->GetFontFlags() | OverridenFontFlags; }
    const char* GetFontName() const
    {
        return FontName.IsEmpty() ? pFont->GetName() : FontName.ToCStr();
    }
};

struct NodePtr {
    FontHandle* pNode;
    mutable bool SearchedForNonDeviceFont;

    NodePtr() { }
    NodePtr(FontHandle* pnode) : pNode(pnode), SearchedForNonDeviceFont(false) { }
    NodePtr(const NodePtr& other) : pNode(other.pNode),
        SearchedForNonDeviceFont(other.SearchedForNonDeviceFont) { }

    bool operator==(const NodePtr& other) const
    {
        if (pNode == other.pNode)
            return true;
        enum { FontFlagsMask = FF_CreateFont_Mask | FF_DeviceFont | FF_BoldItalic };
        unsigned ourFlags   = pNode->GetFontFlags() & FontFlagsMask;
        unsigned otherFlags = other.pNode->GetFontFlags() & FontFlagsMask;
        return ((ourFlags == otherFlags) &&
            !String::CompareNoCase(pNode->GetFontName(), other.pNode->GetFontName()));
    }
};

} // namespace GFx
} // namespace Scaleform

namespace Scaleform {

struct HashTableHeader {
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

struct CachedEntry {
    __int64 NextInChain;
    unsigned __int64 HashValue;
    GFx::NodePtr Value;
};

struct HashSetBaseView {
    HashTableHeader* pTable;

    const CachedEntry& E(unsigned __int64 index) const
    {
        return ((const CachedEntry*)(pTable + 1))[index];
    }
};

} // namespace Scaleform

// src: PC_PDB_2019 0x1422ddea0
__int64 FUN_1422ddea0(const Scaleform::HashSetBaseView* self,
                      Scaleform::GFx::FontHandle* const& key,
                      unsigned __int64 hashValue)
{
    unsigned __int64 index = hashValue;
    const Scaleform::CachedEntry* e = &self->E(index);

    if (e->NextInChain == -2 || e->HashValue != index)
        return -1;

    for (;;)
    {
        if (e->HashValue == hashValue && e->Value == key)
            return index;

        index = e->NextInChain;
        if (index == (unsigned __int64)-1)
            return -1;

        e = &self->E(index);
    }
}
}   // namespace f4m_1422ddea0

// @f4 0x1422ddfd0
namespace f4m_1422ddfd0 {
// src: PC_PDB_2019 0x1422ddfd0

namespace Scaleform {
class String {
public:
    static int CompareNoCase(const char* a, const char* b);
};
}

struct Font {
    virtual const char* slot0();
    virtual const char* getName();
    char pad08[0x14];               // +0x08..0x1b
    unsigned int Flags;             // +0x1c
};

struct Node {
    void* vptr;                     // +0x00
    char pad08[0x10];               // +0x08..0x17
    unsigned int FontStyle;         // +0x18
    char pad1c[4];                  // +0x1c
    uintptr_t NameData;             // +0x20
    char pad28[8];                  // +0x28..0x2f
    Font* pFont;                    // +0x30
    unsigned int fontFlags() const { return pFont->Flags; }
    const char* fontName() const { return pFont->getName(); }
};

struct FontKey {
    const char* pFontName;          // +0x00
    unsigned int FontStyle;         // +0x08
};

struct NodePtr {
    Node* pNode;                    // +0x00
    char pad08[8];                  // +0x08..0x0f
    bool operator==(const FontKey& key) const
    {
        unsigned int flags = key.FontStyle;
        unsigned int wanted = flags & 0x313u;
        unsigned int mask = ((flags & 0x300u) ? 0x300u : 0u) | (flags & 0x10u) | 3u;
        unsigned int allowed = pNode->fontFlags() | pNode->FontStyle;
        if ((mask & allowed) != wanted)
            return false;
        uintptr_t base = pNode->NameData & ~3ull;
        const char* name;
        if ((*(uint64_t*)base & 0x7fffffffffffffffULL) == 0)
            name = pNode->fontName();
        else
            name = (const char*)(base + 0xc);
        return Scaleform::String::CompareNoCase(name, key.pFontName) == 0;
    }
};

struct Entry {
    int64_t Next;                   // +0x00
    uint64_t Hash;                  // +0x08
    NodePtr Value;                  // +0x10 (16 bytes)
};
struct Table {
    char hdr[0x10];                 // +0x00
    Entry entries[1];               // +0x10
};
struct HashSet {
    Table* pTable;                  // +0x00
};

__int64 FUN_1422ddfd0(HashSet* self, const FontKey* key, uint64_t hashValue)
{
    uint64_t index = hashValue;
    const Entry* e = &self->pTable->entries[index];

    if (e->Next == -2 || e->Hash != index)
        return -1;

    for (;;)
    {
        if (e->Hash == hashValue && e->Value == *key)
            return index;

        index = e->Next;
        if (index == (uint64_t)-1)
            return -1;
        e = &self->pTable->entries[index];
    }
}
}   // namespace f4m_1422ddfd0
