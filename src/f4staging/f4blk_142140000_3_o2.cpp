// src/f4staging/f4blk_142140000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x142143050
namespace f4m_142143050 {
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

void* FUN_142143050(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142143050

// @f4 0x142143090
namespace f4m_142143090 {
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

void* FUN_142143090(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142143090

// @f4 0x1421430d0
namespace f4m_1421430d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    uint8_t pad28[0x10];
    Object2* m38; // +0x38
    Object3* m40; // +0x40
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

struct Object4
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

extern Object4* DAT_146577eb0;
extern unsigned char DAT_142ebb840[];
void FUN_14210ead0(void*);
void FUN_14210ec90(void*);

void* FUN_1421430d0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ebb840;
    if (apArg1->m38 != 0)
    {
        apArg1->m38->vf2(apArg2);
    }
    if (apArg1->m40 != 0)
    {
        apArg1->m40->vf2();
    }
    if (apArg1->m20 != 0)
    {
        FUN_14210ec90(apArg1->m20);
    }
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421430d0

// @f4 0x142143150
namespace f4m_142143150 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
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
void FUN_14210ead0(void*);
void FUN_14210ec90(void*, int);

void* FUN_142143150(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        FUN_14210ec90(apArg1->m20, apArg2);
    }
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142143150

// @f4 0x1421431a0
namespace f4m_1421431a0 {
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
void FUN_142142e20(void*, int);

void* FUN_1421431a0(void* apArg1, int apArg2)
{
    FUN_142142e20(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421431a0

// @f4 0x1421431e0
namespace f4m_1421431e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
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
extern unsigned char DAT_142ebb670[];
void FUN_14210ead0(void*);
void FUN_14210ec90(void*, int);

void* FUN_1421431e0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ebb670;
    if (apArg1->m20 != 0)
    {
        FUN_14210ec90(apArg1->m20, apArg2);
    }
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421431e0

// @f4 0x142143240
namespace f4m_142143240 {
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
extern unsigned char DAT_142ebb748[];

void* FUN_142143240(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ebb748;
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142143240

// @f4 0x142143280
namespace f4m_142143280 {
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
extern unsigned char DAT_142ebb748[];

void* FUN_142143280(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ebb748;
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142143280

// @f4 0x1421432c0
namespace f4m_1421432c0 {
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
void FUN_142142f30(void*, int);

void* FUN_1421432c0(void* apArg1, int apArg2)
{
    FUN_142142f30(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421432c0

// @f4 0x142143300
namespace f4m_142143300 {
namespace Scaleform {
namespace Render {

struct ImageFillMode
{
    unsigned char Fill;
};

class Texture
{
public:
    virtual void ApplyTexture(unsigned int stageIndex, const ImageFillMode& fm);
};

namespace D3D1x {

class DeviceContext
{
public:
    void* vtable;
};

class TextureManagerContext
{
public:
    void* pad00[0x17];
    DeviceContext* pDeviceContext;
    void* padB8[0x21];
    void* SamplerStates[4];
    void* CurrentSamplers[4];
    void* CurrentTextures[4];

    void SetSamplerState(unsigned int stage, unsigned int viewCount, void** views, void* state);
};

class TextureManagerLocks
{
public:
    void* pad00[2];
    TextureManagerContext* pManager;
};

class DeviceContextVTable
{
public:
    void* pad00[8];
    void (*PSSetShaderResources)(void*, unsigned int, unsigned int, void**);
    void* pad48[1];
    void (*PSSetSamplers)(void*, unsigned int, unsigned int, void**);
};

class Texture : public Render::Texture
{
public:
    virtual void ApplyTexture(unsigned int stageIndex, const ImageFillMode& fm);

private:
    struct HWTextureDesc
    {
        void* pad00[2];
        void* pView;
        void* pad18[1];
    };

    unsigned char pad20[0x18];
    TextureManagerLocks* pManagerLocks;
    unsigned char pad28[0x15];
    unsigned char TextureCount;
    unsigned char pad3e[0x1a];
    HWTextureDesc* pTextures;
    HWTextureDesc Texture0;

    TextureManagerContext* GetManager() const { return pManagerLocks->pManager; }
};

inline void TextureManagerContext::SetSamplerState(unsigned int stage, unsigned int viewCount, void** views, void* state)
{
    bool loadSamplers = false;
    bool loadTextures = false;
    void* states[16];
    for (unsigned int i = 0; i < viewCount; ++i)
    {
        states[i] = state;
        if (CurrentSamplers[i + stage] != state)
            loadSamplers = true;
        if (CurrentTextures[i + stage] != views[i])
            loadTextures = true;
    }
    if (loadSamplers)
    {
        void* dc = pDeviceContext;
        DeviceContextVTable* vtable = *(DeviceContextVTable**)dc;
        vtable->PSSetSamplers(dc, stage, viewCount, states);
        memcpy(CurrentSamplers + stage, states, viewCount * sizeof(void*));
    }
    if (loadTextures)
    {
        void* dc = pDeviceContext;
        DeviceContextVTable* vtable = *(DeviceContextVTable**)dc;
        vtable->PSSetShaderResources(dc, stage, viewCount, views);
        memcpy(CurrentTextures + stage, views, viewCount * sizeof(void*));
    }
}

// src: PC_PDB_2019 0x142143300
void Texture::ApplyTexture(unsigned int stageIndex, const ImageFillMode& fm)
{
    Render::Texture::ApplyTexture(stageIndex, fm);

    TextureManagerContext* pmanager = GetManager();
    void* sampler = pmanager->SamplerStates[fm.Fill];
    void* views[4];
    for (unsigned int view = 0; view < TextureCount; ++view)
        views[view] = pTextures[view].pView;

    pmanager->SetSamplerState(stageIndex, TextureCount, views, sampler);
}

}
}
}
}   // namespace f4m_142143300

// @f4 0x142143460
namespace f4m_142143460 {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_142143460(int64_t argument1)
{
  uint64_t frame48[8];

  *(uint64_t *)(argument1 + 0x1e8) = 0;
  *(uint64_t *)(argument1 + 0x1f0) = 0;
  *(uint64_t *)(argument1 + 0x1f8) = 0;
  *(uint64_t *)(argument1 + 0x200) = 0;
  *(uint64_t *)(argument1 + 0x208) = 0;
  *(uint64_t *)(argument1 + 0x210) = 0;
  *(uint64_t *)(argument1 + 0x218) = 0;
  *(uint64_t *)(argument1 + 0x220) = 0;
  frame48[4] = 0;
  frame48[5] = 0;
  frame48[6] = 0;
  frame48[7] = 0;
  frame48[0] = 0;
  frame48[1] = 0;
  frame48[2] = 0;
  frame48[3] = 0;
  ((Callback4V)(*(uint64_t *)(**(int64_t **)(argument1 + 0xb8) + 0x50)))((uint64_t)(*(int64_t **)(argument1 + 0xb8)), (uint64_t)(0), (uint64_t)(4), (uint64_t)(frame48));
  ((Callback4V)(*(uint64_t *)(**(int64_t **)(argument1 + 0xb8) + 0x40)))((uint64_t)(*(int64_t **)(argument1 + 0xb8)), (uint64_t)(0), (uint64_t)(4), (uint64_t)(&frame48[4]));
  return;
}
}   // namespace f4m_142143460

// @f4 0x142143500
namespace f4m_142143500 {
// Scaleform array (SF_Array.h): clearing an array (resize to zero; the buffer shrinks to the policy minimum).

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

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

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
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

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

}
struct ID3D11Resource;
namespace Scaleform {

// src: PC_PDB_2019 0x142143500
template void ArrayBase<ArrayData<ID3D11Resource*, AllocatorLH<ID3D11Resource*, 72>, ArrayConstPolicy<8, 8, 0> > >::Clear();

}
}   // namespace f4m_142143500

// @f4 0x142143580
namespace f4m_142143580 {
struct ID3D11View;

namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return DAT_146577eb0->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
		static void Free(void* p) { DAT_146577eb0->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	template <int MinCap, int Gran, int NoShrink>
	struct ArrayConstPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return MinCap; }
		UPInt GetGranularity() const { return Gran; }
		bool NeverShrinking() const { return NoShrink != 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity)
		{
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
				UPInt capacity = (newCapacity + gran - 1) / gran * gran;
				if (Data)
					Data = (T*)Allocator::Realloc(Data, sizeof(T) * capacity);
				else
					Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * capacity);
				Policy.SetCapacity(capacity);
			}
		}

		void Resize(UPInt newSize)
		{
			UPInt oldSize = Size;
			if (newSize < oldSize && newSize < (Policy.GetCapacity() >> 1))
				Reserve(this, newSize);
			Size = newSize;
		}
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {};

	template <class ArrayDataType>
	class ArrayBase {
	public:
		void Clear();
		ArrayDataType Data;
	};

	// src: PC_PDB_2019 0x142143580
	template <class ArrayDataType>
	void ArrayBase<ArrayDataType>::Clear()
	{
		Data.Resize(0);
	}

	template class ArrayBase<ArrayData<ID3D11View*, AllocatorLH<ID3D11View*, 72>, ArrayConstPolicy<8, 8, 0> > >;
}
}   // namespace f4m_142143580

// @f4 0x142143660
namespace f4m_142143660 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
    uint8_t pad50[0x60];
    void* mb0; // +0xb0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf4();
    virtual void vf3();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf10() throw();
    virtual void vf11();
    virtual void vf9();
    virtual void vf12();
    virtual void vf13();
    virtual void* vf14(Object*, int, void*);
};

extern Object2* DAT_146577eb0;
int FUN_14213da40(Object*, void*);
void* FUN_142142670(void*, void*, void*);

int32_t FUN_142143660(Object* apArg1, void* apArg2)
{
    if (apArg1->mb0 == 0)
    {
        return 0;
    }
    void* __restrict result;
    {
        uint32_t tmp;
        tmp = 0x48;
        result = DAT_146577eb0->vf14(apArg1, 0x48, &tmp);
    }
    void* value3;
    value3 = result;
    if (result)
    {
        value3 = (FUN_142142670(result, apArg1->m48, apArg2));
    }
    return FUN_14213da40(apArg1, value3);
}
}   // namespace f4m_142143660

// @f4 0x1421438a0
namespace f4m_1421438a0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    unsigned StatId;
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
};

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;     // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

class Memory
{
public:
    static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return DAT_146577eb0->AllocAutoHeap(thisPtr, size, &info); }
};

namespace Render {

enum ImageFormat { Image_None };

template <class T>
class Size
{
public:
    T Width, Height;
};

class ImageBase;
class MemoryManager;
class TextureManagerLocks;
struct TextureFormat { char data[0x10]; };

class Texture
{
public:
    char data[0x60];
};

class TextureManager
{
public:
    virtual void Dummy0();
    virtual Texture* CreateTexture(ImageFormat format, unsigned mipLevels, const Size<unsigned long>& size, unsigned use, ImageBase* pimage, MemoryManager* allocManager);

    char pad08[0x48 - 0x08];
    TextureManagerLocks* pManagerLocks;     // 0x48
    char pad50[0xb0 - 0x50];

protected:
    const TextureFormat* precreateTexture(ImageFormat format, unsigned use, ImageBase* pimage) throw();
    Texture* postCreateTexture(Texture* ptexture, unsigned use);
};

namespace D3D1x {

struct TextureFormat : public Render::TextureFormat {};

class Texture : public Render::Texture
{
public:
    char data2[0x20];
    Texture(TextureManagerLocks* pmanagerLocks, const TextureFormat* pformat, unsigned mipLevels, const Size<unsigned long>& size, unsigned use, ImageBase* pimage) throw();
};

class TextureManager : public Render::TextureManager
{
public:
    virtual Render::Texture* CreateTexture(ImageFormat format, unsigned mipLevels, const Size<unsigned long>& size, unsigned use, ImageBase* pimage, MemoryManager* allocManager);

    void* pDevice;                          // 0xb0
};

// src: PC_PDB_2019 0x1421438a0
Render::Texture* TextureManager::CreateTexture(ImageFormat format, unsigned mipLevels, const Size<unsigned long>& size, unsigned use, ImageBase* pimage, MemoryManager* allocManager)
{
    if (!pDevice)
        return 0;
    const Render::TextureFormat* pformat = precreateTexture(format, use, pimage);
    if (!pformat)
        return 0;
    void* memory = Memory::AllocAutoHeap(this, sizeof(Texture), AllocInfo(0x48));
    Texture* ptexture = new (memory) Texture(pManagerLocks, (const TextureFormat*)pformat, mipLevels, size, use, pimage);
    return postCreateTexture(ptexture, use);
}

}
}
}
}   // namespace f4m_1421438a0

// @f4 0x142143af0
namespace f4m_142143af0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void FUN_142143af0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s5();
    return;
}
}   // namespace f4m_142143af0

// @f4 0x142143b00
namespace f4m_142143b00 {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int FUN_142143b00()
{
    return 8;
}
}   // namespace f4m_142143b00

// @f4 0x142143b10
namespace f4m_142143b10 {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t FUN_142143b10(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace f4m_142143b10

// @f4 0x142143b20
namespace f4m_142143b20 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
namespace Render
{
enum ImageFormat
{
    imageFormatNone = 0
};

struct TextureManager
{
    virtual ImageFormat unknown000();
    virtual ImageFormat unknown008();
};

struct Texture
{
    uint8_t unknown000[0x50];
    TextureManager* manager;
};
}
}

Scaleform::Render::ImageFormat FUN_142143b20(const Scaleform::Render::Texture* object)
{
    Scaleform::Render::TextureManager* manager = object->manager;
    if (manager != nullptr)
        return manager->unknown008();
    return Scaleform::Render::imageFormatNone;
}
}   // namespace f4m_142143b20

// @f4 0x142143b40
namespace f4m_142143b40 {
// src: PC_PDB_2019 0x142143b40

namespace Scaleform
{
    namespace Render
    {
        enum ImageFormat
        {
            kImageFormatNone = 0
        };

        namespace D3D1x
        {
            struct TextureFormat
            {
                struct Mapping
                {
                    ImageFormat Format;  // 0x00
                };

                virtual ImageFormat GetImageFormat() const;

                const Mapping* pMapping;  // 0x08
                unsigned long  D3DUsage;  // 0x10
            };

            ImageFormat TextureFormat::GetImageFormat() const
            {
                return pMapping->Format;
            }
        }
    }
}
}   // namespace f4m_142143b40

// @f4 0x142143b50
namespace f4m_142143b50 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* FUN_142143b50(Object* apArg1)
{
    return apArg1->m20->m10;
}
}   // namespace f4m_142143b50

// @f4 0x142143b60
namespace f4m_142143b60 {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int FUN_142143b60()
{
    return 8;
}
}   // namespace f4m_142143b60

// @f4 0x142143b70
namespace f4m_142143b70 {
typedef uint64_t (*Callback0R)(void);
extern uint64_t FUN_14213a480(uint64_t);

int FUN_142143b70(int64_t *argument1)
{
  uint32_t value1;
  int value2;
  uint32_t value3;

  value3 = 1;
  if ((*(uint8_t *)((int64_t)argument1 + 0x3e) & 2) == 0) {
    value3 = (uint32_t)*(uint8_t *)((int64_t)argument1 + 0x3c);
  }
  value1 = (uint32_t)(((Callback0R)(*(uint64_t *)(*argument1 + 0x20)))());
  value2 = (int)FUN_14213a480((uint64_t)(value1));
  return value2 * value3;
}
}   // namespace f4m_142143b70

// @f4 0x142143ba0
namespace f4m_142143ba0 {
typedef uint64_t (*Callback0R)(void);
extern void FUN_14213a480(uint64_t);

void FUN_142143ba0(int64_t *argument1)
{
  uint32_t value1;

  value1 = (uint32_t)(((Callback0R)(*(uint64_t *)(*argument1 + 8)))());
  FUN_14213a480((uint64_t)(value1));
  return;
}
}   // namespace f4m_142143ba0

// @f4 0x142143bc0
namespace f4m_142143bc0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* FUN_142143bc0(Object* apArg1)
{
    return apArg1->m8->m10;
}
}   // namespace f4m_142143bc0

// @f4 0x142143bd0
namespace f4m_142143bd0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};


void* FUN_142143bd0(Object* apArg1)
{
    return apArg1->m8->m18;
}
}   // namespace f4m_142143bd0

// @f4 0x142143be0
namespace f4m_142143be0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_142143be0();
};

int BGSActionData::FUN_142143be0() {
    return 0;
}
}   // namespace f4m_142143be0

// @f4 0x142143bf0
namespace f4m_142143bf0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_142143bf0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_142143bf0()
{
    return form;
}
}   // namespace f4m_142143bf0

// @f4 0x142143c00
namespace f4m_142143c00 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_142143c00();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_142143c00()
{
    return form;
}
}   // namespace f4m_142143c00

// @f4 0x142143c10
namespace f4m_142143c10 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x2c];
    int m2c; // +0x2c
    int m30; // +0x30
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};


Object2* FUN_142143c10(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m2c;
    apArg2->m4 = apArg1->m30;
    return apArg2;
}
}   // namespace f4m_142143c10

// @f4 0x142143c20
namespace f4m_142143c20 {
namespace Scaleform {
namespace Render {

struct TextureFormat {
    int Format;
};

namespace D3D1x {

struct TextureFormat : public Scaleform::Render::TextureFormat {
    int D3DFormat;
};

class Texture {
public:
    Scaleform::Render::D3D1x::TextureFormat const* GetTextureFormat() const;

private:
    unsigned char reserved[0x50];
    Scaleform::Render::D3D1x::TextureFormat const* pTextureFormat;
};

} // namespace D3D1x
} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x142143c20
Scaleform::Render::D3D1x::TextureFormat const*
Scaleform::Render::D3D1x::Texture::GetTextureFormat() const
{
    return pTextureFormat;
}
}   // namespace f4m_142143c20

// @f4 0x142143c30
namespace f4m_142143c30 {
struct Inner_142143c30
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;   
};

struct Outer_142143c30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Inner_142143c30* unk20;   
};

void* FUN_142143c30(Outer_142143c30* obj)
{
    Inner_142143c30* inner = obj->unk20;
    if (inner != 0)
        return inner->unk10;
    return inner;
}
}   // namespace f4m_142143c30

// @f4 0x142143c40
namespace f4m_142143c40 {
uint32_t * FUN_142143c40(int64_t argument1,uint32_t *argument2,uint32_t argument3)
{
  uint32_t *value1;

  value1 = (uint32_t *)((uint64_t)argument3 * 0x20 + *(int64_t *)(argument1 + 0x58));
  *argument2 = *value1;
  argument2[1] = value1[1];
  return argument2;
}
}   // namespace f4m_142143c40

// @f4 0x142143c60
namespace f4m_142143c60 {
namespace Scaleform
{
namespace Render
{
    enum ImageFormat { Image_None = 0 };
namespace D3D1x
{
    class TextureManager
    {
    public:
        virtual unsigned int GetTextureUseCaps(ImageFormat format);
    };

    // src: PC_PDB_2019 0x142143c60
    unsigned int TextureManager::GetTextureUseCaps(ImageFormat format)
    {
        const unsigned int baseFormat = static_cast<unsigned int>(format) & 0xfff;
        unsigned int caps = 0x110;
        if (baseFormat < 50 || baseFormat > 65)
            caps = 0x132;
        typedef const void* (*GetFormat)(TextureManager*, ImageFormat);
        const GetFormat* formatMethods = *reinterpret_cast<const GetFormat* const*>(this);
        const void* textureFormat = formatMethods[18](this, format);
        if (!textureFormat)
            return 0;
        typedef bool (*CanMapFormat)(TextureManager*, const void*);
        const CanMapFormat* mappingMethods = *reinterpret_cast<const CanMapFormat* const*>(this);
        if (mappingMethods[19](this, textureFormat))
            caps |= 0x80;
        return caps;
    }
}
}
}
}   // namespace f4m_142143c60

// @f4 0x142143cd0
namespace f4m_142143cd0 {
namespace Scaleform { namespace Render {

template <class T>
class Matrix2x4
{
public:
    void SetMatrix(T v0_Sx, T v1_ShX, T v2_Tx, T v3_Shy, T v4_Sy, T v5_Ty)
    {
        M[0][1] = v1_ShX;
        M[0][0] = v0_Sx;
        M[0][2] = 0;
        M[0][3] = v2_Tx;
        M[1][0] = v3_Shy;
        M[1][1] = v4_Sy;
        M[1][2] = 0;
        M[1][3] = v5_Ty;
    }
    T M[2][4];
};

struct ImageSize
{
    unsigned Width, Height;
};

class Texture
{
public:
    virtual void GetUVGenMatrix(Matrix2x4<float>* mat) const;
    enum { TF_Rescale = 1 };
    char pad08[0x30 - 8];
    ImageSize ImgSize;          // 0x30
    char pad38[0x40 - 0x38];
    unsigned char TextureFlags; // 0x40
};

namespace D3D1x {

struct HWTextureDesc
{
    ImageSize Size;
};

class Texture : public Render::Texture
{
public:
    virtual void GetUVGenMatrix(Matrix2x4<float>* mat) const;
    char pad48[0x58 - 0x48];
    HWTextureDesc* pTextures;   // 0x58
};

// src: PC_PDB_2019 0x142143cd0
void Texture::GetUVGenMatrix(Matrix2x4<float>* mat) const
{
    const ImageSize& sz = (TextureFlags & TF_Rescale) ? ImgSize : pTextures[0].Size;
    float sx = 1.0f / (float)sz.Width;
    float sy = 1.0f / (float)sz.Height;
    mat->SetMatrix(sx, 0, 0, 0, sy, 0);
}

}}}
}   // namespace f4m_142143cd0

// @f4 0x142143d20
namespace f4m_142143d20 {
struct Mat_142143d20
{
    float M[2][4];
};

class Tex_142143d20
{
public:
    virtual void FUN_142143d20(Mat_142143d20* mat) const;
    char unk08[0x28];
    unsigned long Width;
    unsigned long Height;
};

void Tex_142143d20::FUN_142143d20(Mat_142143d20* mat) const
{
    float sx = 1.0f / (float)Width;
    float sy = 1.0f / (float)Height;
    mat->M[0][1] = 0.0f;
    mat->M[0][2] = 0.0f;
    mat->M[0][3] = 0.0f;
    mat->M[1][0] = 0.0f;
    mat->M[1][2] = 0.0f;
    mat->M[1][3] = 0.0f;
    mat->M[0][0] = sx;
    mat->M[1][1] = sy;
}
}   // namespace f4m_142143d20

// @f4 0x142143d70
namespace f4m_142143d70 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

void FUN_142143d70(int64_t argument1)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 0x20);
  EnterCriticalSection((void *)(value1 + 0x18));
  *(uint64_t *)(argument1 + 0x28) = 0;
                     LeaveCriticalSection((void *)(value1 + 0x18));
  return;
}
}   // namespace f4m_142143d70
