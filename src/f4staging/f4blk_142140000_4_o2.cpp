// src/f4staging/f4blk_142140000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stddef.h>

// @f4 0x1421442b0
namespace f4m_1421442b0 {
bool FUN_1421442b0(int a_code)
{
    switch (a_code)
    {
    case 2: case 10: case 11: case 13: case 16: case 24: case 26: case 28:
    case 29: case 31: case 34: case 35: case 37: case 41: case 49: case 51:
    case 54: case 56: case 58: case 61: case 63: case 65:
        return true;
    case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 12:
    case 14: case 15: case 17: case 18: case 19: case 20: case 21: case 22:
    case 23: case 25: case 27: case 30: case 32: case 33: case 36: case 38:
    case 39: case 40: case 42: case 43: case 44: case 45: case 46: case 47:
    case 48: case 50: case 52: case 53: case 55: case 57: case 59: case 60:
    case 62: case 64:
        return false;
    }
    return false;
}
}   // namespace f4m_1421442b0

// @f4 0x142144330
namespace f4m_142144330 {
// addr: 0x142144330
// src: reasoned from disassembly

bool FUN_142144330(int key, int* first, int* second)
{
    switch (key)
    {
    case 0x1c:
    case 0x57:
        *first = 1;
        *second = 2;
        return true;
    case 0x41:
        *first = 9;
        *second = 4;
        return true;
    default:
        return false;
    }
}
}   // namespace f4m_142144330

// @f4 0x142144370
namespace f4m_142144370 {
namespace Scaleform
{
    template <class T>
    class ListNode
    {
    public:
        ListNode* pPrev;
        ListNode* pNext;
    };

    namespace Render
    {
        struct Texture;
    }

    template <class C, class B>
    class List
    {
    public:
        ListNode<B> Root;

        bool IsEmpty() const;
    };

    template <class C, class B>
    bool List<C, B>::IsEmpty() const
    {
        return Root.pNext == (this ? (const ListNode<B>*)((const char*)this - 0x10) : 0);
    }
}

namespace Scaleform
{
    namespace Render
    {
        struct Texture : public Scaleform::ListNode<Texture>
        {
        };
    }
}

template bool Scaleform::List<Scaleform::Render::Texture, Scaleform::Render::Texture>::IsEmpty() const;
}   // namespace f4m_142144370

// @f4 0x142144390
namespace f4m_142144390 {
namespace Scaleform {
namespace Render {
class Texture;
}

template <class T, class S = T>
class ListNode {
public:
    ListNode* pPrev;   // +0x00
    ListNode* pNext;   // +0x08
};

// A circular list: the root node is embedded in the list object.
template <class T, class S = T>
class List {
public:
    bool IsEmpty() const;

private:
    ListNode<T, S> Root;   // +0x00
};

} // namespace Scaleform

// src: PC_PDB_2019 0x142144390
template <class T, class S>
bool Scaleform::List<T, S>::IsEmpty() const
{
    return Root.pNext == (this ? (Scaleform::ListNode<T, S>*)this - 1 : 0);
}

template bool Scaleform::List<Scaleform::Render::Texture, Scaleform::Render::Texture>::IsEmpty() const;
}   // namespace f4m_142144390

// @f4 0x1421443b0
namespace f4m_1421443b0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1421443b0()
{
    return true;
}
}   // namespace f4m_1421443b0

// @f4 0x1421443c0
namespace f4m_1421443c0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1421443c0()
{
    return true;
}
}   // namespace f4m_1421443c0

// @f4 0x1421443d0
namespace f4m_1421443d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
};


bool FUN_1421443d0(Object* apArg1)
{
    return (apArg1->m58 != 0);
}
}   // namespace f4m_1421443d0

// @f4 0x142144800
namespace f4m_142144800 {
struct ID3D11Resource;

namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat>
struct AllocatorLH {};

template <int MinCap, int Gran, int NoShrink>
struct ArrayConstPolicy
{
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;                // 0x00
    UPInt Size;             // 0x08
    SizePolicy Policy;      // 0x10

    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    void PushBack(const T& val);
};

// src: PC_PDB_2019 0x142144800
template <>
void ArrayData<ID3D11Resource*, AllocatorLH<ID3D11Resource*, 72>, ArrayConstPolicy<8, 8, 0> >::PushBack(ID3D11Resource* const& val)
{
    ResizeNoConstruct(this, Size + 1);
    new (Data + Size - 1) (ID3D11Resource*)(val);
}

}
}   // namespace f4m_142144800

// @f4 0x142144880
namespace f4m_142144880 {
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

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

struct ID3D11View;

namespace Scaleform {
// src: PC_PDB_2019 0x142144880
template <>
void ArrayData<ID3D11View*, AllocatorLH<ID3D11View*, 72>, ArrayConstPolicy<8, 8, false>>::PushBack(ID3D11View* const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace f4m_142144880

// @f4 0x142144900
namespace f4m_142144900 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace Render { struct TextureFormat; }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x142144900
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<Render::TextureFormat*, AllocatorLH<Render::TextureFormat*, 2>, ArrayDefaultPolicy>::PushBack(Render::TextureFormat* const& val);
}
}   // namespace f4m_142144900

// @f4 0x142144980
namespace f4m_142144980 {
struct IUnknown {
    virtual long QueryInterface(const void*, void**) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};
struct ID3D11Resource : IUnknown {};
struct ID3D11View : IUnknown {};
extern void FUN_142144bf0(void*, const void*, size_t);
extern void FUN_142144ca0(void*, const void*, size_t);
namespace Scaleform {
void* GetCurrentThreadId();
template<class T> struct KillList {
    T* Data;
    size_t Size, Capacity;
    void Reserve(size_t n);
    void PushBack(T value) {
        size_t n = Size + 1;
        if (n < Size) {
            if (n < (Capacity >> 1)) Reserve(n);
        } else if (n > Capacity) Reserve(n + (n >> 2));
        Size = n;
        new (Data + n - 1) T(value);
    }
};
template<> inline void KillList<ID3D11Resource*>::Reserve(size_t n) { FUN_142144bf0(this,this,n); }
template<> inline void KillList<ID3D11View*>::Reserve(size_t n) { FUN_142144ca0(this,this,n); }
namespace Render {
struct TextureManager {
    char managerState[48];
    void* RenderThreadId;
    char deviceAndTextures[352];
    KillList<ID3D11Resource*> D3DTextureKillList;
    KillList<ID3D11View*> D3DViewKillList;
};
struct TextureManagerLocks { char lockState[16]; TextureManager* pManager; };
class Texture {
public:
    virtual void ReleaseHWTextures(bool);
    char refAndList[24];
    TextureManagerLocks* pManagerLocks;
    char imageAndFormat[21];
    unsigned char TextureCount;
    char textureState[26];
};
namespace D3D1x {
class Texture : public Render::Texture {
    struct HWTextureDesc {
        unsigned Width, Height;
        ID3D11Resource* pTexture;
        ID3D11View* pView;
        ID3D11Resource* pStaging;
    };
    HWTextureDesc* pTextures;
    HWTextureDesc Texture0;
public:
    virtual void ReleaseHWTextures(bool staging);
};
// src: PC_PDB_2019 0x142144980
void Texture::ReleaseHWTextures(bool staging) {
    Render::Texture::ReleaseHWTextures(staging);
    TextureManager* manager = pManagerLocks->pManager;
    bool deferred = !manager->RenderThreadId || GetCurrentThreadId() != manager->RenderThreadId;
    for (unsigned i = 0; i < TextureCount; ++i) {
        ID3D11Resource* texture = pTextures[i].pTexture;
        ID3D11View* view = pTextures[i].pView;
        ID3D11Resource* stage = staging ? pTextures[i].pStaging : 0;
        if (texture) {
            if (deferred) {
                manager->D3DTextureKillList.PushBack(texture);
                manager->D3DViewKillList.PushBack(view);
                if (stage) manager->D3DTextureKillList.PushBack(stage);
            } else {
                texture->Release();
                view->Release();
                if (stage) stage->Release();
            }
        }
        pTextures[i].pTexture = 0;
        pTextures[i].pView = 0;
        if (staging) pTextures[i].pStaging = 0;
    }
}
}
}
}
}   // namespace f4m_142144980

// @f4 0x142144bf0
namespace f4m_142144bf0 {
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

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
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
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

struct ID3D11Resource;

namespace Scaleform {
// src: PC_PDB_2019 0x142144bf0
template <>
void ArrayDataBase<ID3D11Resource*, AllocatorLH<ID3D11Resource*, 72>, ArrayConstPolicy<8, 8, false>>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<ID3D11Resource*, 72> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();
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
            Data = (ID3D11Resource**)Allocator::Realloc(Data, sizeof(ID3D11Resource*) * newCapacity);
        } else {
            Data = (ID3D11Resource**)Allocator::Alloc(pheapAddr, sizeof(ID3D11Resource*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142144bf0

// @f4 0x142144ca0
namespace f4m_142144ca0 {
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

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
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
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

struct ID3D11View;

namespace Scaleform {
// src: PC_PDB_2019 0x142144ca0
template <>
void ArrayDataBase<ID3D11View*, AllocatorLH<ID3D11View*, 72>, ArrayConstPolicy<8, 8, false>>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<ID3D11View*, 72> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();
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
            Data = (ID3D11View**)Allocator::Realloc(Data, sizeof(ID3D11View*) * newCapacity);
        } else {
            Data = (ID3D11View**)Allocator::Alloc(pheapAddr, sizeof(ID3D11View*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142144ca0

// @f4 0x142144e30
namespace f4m_142144e30 {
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

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize);
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

struct ID3D11Resource;

namespace Scaleform {
// src: PC_PDB_2019 0x142144e30
template <>
void ArrayData<ID3D11Resource*, AllocatorLH<ID3D11Resource*, 72>, ArrayConstPolicy<8, 8, false>>::Resize(UPInt newSize)
{
    UPInt oldSize = this->Size;
    BaseType::ResizeNoConstruct(this, newSize);
    if (newSize > oldSize)
        AllocatorType::ConstructArray(this->Data + oldSize, newSize - oldSize);
}
}
}   // namespace f4m_142144e30

// @f4 0x142144eb0
namespace f4m_142144eb0 {
struct ID3D11View;
namespace Scaleform {
template <int S, int G, bool NS> struct ArrayConstPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID> struct AllocatorLH {};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    T* Data;              // 00
    size_t Size;          // 08
    SizePolicy Policy;    // 10
};
template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    void Resize(size_t newSize);
};
}

using namespace Scaleform;
typedef ArrayData<ID3D11View*, AllocatorLH<ID3D11View*, 72>, ArrayConstPolicy<8, 8, false> > ViewData;

// src: PC_PDB_2019 0x142144eb0
template <>
void ViewData::Resize(size_t newSize) {
    size_t oldSize = this->Size;
    if (newSize < oldSize) {
        if (newSize < (this->Policy.GetCapacity() >> 1))
            this->Reserve(this, newSize);
    } else if (newSize > this->Policy.GetCapacity()) {
        this->Reserve(this, newSize + (newSize >> 2));
    }
    this->Size = newSize;
}
}   // namespace f4m_142144eb0

// @f4 0x142144f30
namespace f4m_142144f30 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_142144bf0(ArrData* self, void* heap, uint64_t newCap);

void target_142144f30(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_142144bf0(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_142144bf0(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_142144f30

// @f4 0x142144f90
namespace f4m_142144f90 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_142144ca0(ArrData* self, void* heap, uint64_t newCap);

void target_142144f90(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_142144ca0(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_142144ca0(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_142144f90
