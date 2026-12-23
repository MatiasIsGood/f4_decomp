// src/f4staging/f4blk_142040000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"
#include <atomic>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x14204e030
namespace f4m_14204e030 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
};

extern void* DAT_142eaed78[];
extern void* DAT_142eaee58[];
void FUN_1421429e0(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

Object* FUN_14204e030(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	FUN_1421429e0(apThis, auiArg1, auiArg2, auiArg3, auiArg4, 0);
	apThis->pVtable = DAT_142eaed78;
	apThis->pVtable10 = DAT_142eaee58;
	return apThis;
}
}   // namespace f4m_14204e030

// @f4 0x14204e110
namespace f4m_14204e110 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
    void* m30; // +0x30
    unsigned char m38; // +0x38
    uint8_t pad39[0x1f];
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

extern unsigned char DAT_142eaed40[];

Object* FUN_14204e110(Object* apArg1)
{
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    (&apArg1->m28)[0] = &apArg1->m38;
    apArg1->m18 = 0;
    apArg1->m20 = 0x10000;
    apArg1->m30 = 0;
    Object2* sub = (Object2*)&apArg1->m38;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0;
    sub->m18 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    apArg1->ma0 = 0;
    apArg1->ma8 = 0;
    apArg1->mb0 = 0;
    apArg1->mb8 = 0;
    apArg1->mc0 = 0;
    apArg1->mc8 = 0;
    apArg1->md0 = 0;
    (&apArg1->m0)[0] = DAT_142eaed40;
    return apArg1;
}
}   // namespace f4m_14204e110

// @f4 0x14204e1b0
namespace f4m_14204e1b0 {
// Scaleform::Render::MappedTextureBase::MappedTextureBase  // src: PC_PDB_2019 0x14204e1b0

namespace Scaleform {
namespace Render {

class MappedTextureBase {
public:
    MappedTextureBase();
    virtual void Reserved();

private:
    void* pTexture;
    void* mipStart;
    void* dataHeader;

    struct LevelCountBlock {
        uint32_t value;
        LevelCountBlock() : value(0x10000) {}
    } levelCount;

    void* imageData;

    struct TailBlock {
        void* value;
        TailBlock() : value(nullptr) {}
    } imageTail;

    struct NodeBlock {
        void* entries[4];
        NodeBlock()
        {
            entries[0] = nullptr;
            entries[1] = nullptr;
            entries[2] = nullptr;
            entries[3] = nullptr;
        }
    } nodes;

    struct PlaneBlock {
        void* entries[16];
        PlaneBlock()
        {
            entries[0] = nullptr;
            entries[1] = nullptr;
            entries[2] = nullptr;
            entries[3] = nullptr;
            entries[4] = nullptr;
            entries[5] = nullptr;
            entries[6] = nullptr;
            entries[7] = nullptr;
            entries[8] = nullptr;
            entries[9] = nullptr;
            entries[10] = nullptr;
            entries[11] = nullptr;
            entries[12] = nullptr;
            entries[13] = nullptr;
            entries[14] = nullptr;
            entries[15] = nullptr;
        }
    } planes;
};

MappedTextureBase::MappedTextureBase()
    : pTexture(nullptr), mipStart(nullptr), dataHeader(nullptr),
      imageData(nodes.entries)
{
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14204e1b0

// @f4 0x14204e250
namespace f4m_14204e250 {
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
};


Object* FUN_14204e250(Object* apThis)
{
	apThis->u0 = 0x300000;
	apThis->u8 = 0x1000000;
	apThis->u10 = 0x300000;
	apThis->u18 = 0xa00000;
	apThis->u20 = 0x200000;
	apThis->u28 = 0x40000;
	apThis->u30 = 0x18;
	apThis->u34 = 5;
	apThis->u38 = 0x2000;
	apThis->u3c = 0x4000;
	apThis->u40 = 0x1800;
	return apThis;
}
}   // namespace f4m_14204e250

// @f4 0x14204e2b0
namespace f4m_14204e2b0 {
namespace Scaleform {

class RefCountImpl
{
public:
    virtual ~RefCountImpl() throw();
    virtual void AddRef();
};

template <class C>
class Ptr
{
public:
    Ptr(C* pobj) throw()
    {
        if (pobj)
            pobj->AddRef();
        pObject = pobj;
    }
    C* pObject;
};

namespace Render {
class RenderBuffer
{
public:
    class RenderTargetData
    {
    public:
        RenderTargetData(RenderBuffer* buffer, RefCountImpl* pdsb) throw()
            : pBuffer(buffer), pDepthStencilBuffer(pdsb), CacheID(0) {}
        virtual ~RenderTargetData() throw();
        RenderBuffer* pBuffer;                      // 0x08
        Ptr<RefCountImpl> pDepthStencilBuffer;      // 0x10
        void* CacheID;                              // 0x18
    };
};
namespace D3D1x {

class RenderTargetData : public RenderBuffer::RenderTargetData
{
public:
    RenderTargetData(RenderBuffer* buffer, RefCountImpl* prt, RefCountImpl* pdsb, RefCountImpl* pdss) throw();
    virtual ~RenderTargetData() throw();

    RefCountImpl* pRenderSurface;   // 0x20
    RefCountImpl* pDSSurface;       // 0x28
};

RenderTargetData::RenderTargetData(RenderBuffer* buffer, RefCountImpl* prt, RefCountImpl* pdsb, RefCountImpl* pdss) throw()
    : RenderBuffer::RenderTargetData(buffer, pdsb), pRenderSurface(prt), pDSSurface(pdss)
{
    if (pRenderSurface)
        pRenderSurface->AddRef();
    if (pDSSurface)
        pDSSurface->AddRef();
}

}
}
}
}   // namespace f4m_14204e2b0

// @f4 0x14204e340
namespace f4m_14204e340 {
namespace Scaleform
{
namespace Render
{
class DepthStencilBuffer
{
public:
    virtual ~DepthStencilBuffer();
    virtual void AddRef();
    virtual void Release();
};

template <class T>
class Ptr
{
public:
    Ptr(T* p)
    {
        if (p)
            p->AddRef();
        object = p;
    }

    T* object;
};

class RenderBuffer
{
public:
    class RenderTargetData
    {
    public:
        RenderTargetData(RenderBuffer* buffer, DepthStencilBuffer* depthStencil);
        virtual ~RenderTargetData();

        RenderBuffer* pBuffer;
        Ptr<DepthStencilBuffer> pDepthStencilBuffer;
        uint64_t CacheID;
    };
};

// src: RTTI
RenderBuffer::RenderTargetData::RenderTargetData(RenderBuffer* buffer, DepthStencilBuffer* depthStencil)
    : pBuffer(buffer), pDepthStencilBuffer(depthStencil), CacheID(0)
{
}
}
}
}   // namespace f4m_14204e340

// @f4 0x14204e3a0
namespace f4m_14204e3a0 {
struct BSTEventSinkSFRendererInitializedEvent;  // BSTEventSink<SFRendererInitializedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<SFRendererInitializedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSFRendererInitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14204e3a0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkSFRendererInitializedEventPtrArray::FUN_14204e3a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14204e3a0

// @f4 0x14204e400
namespace f4m_14204e400 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_14204e400(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_14204e400

// @f4 0x14204e530
namespace f4m_14204e530 {
extern "C" {
    void FUN_14210ec90(void* param);
}

void FUN_14204e530(void* self) {
    void* ptr1 = *(void**)((uint8_t*)self + 0x20);
    if (ptr1 != nullptr) {
        FUN_14210ec90(ptr1);
    }
    void* ptr2 = *(void**)((uint8_t*)self + 0x18);
    if (ptr2 != nullptr) {
        FUN_14210ec90(ptr2);
    }
}
}   // namespace f4m_14204e530

// @f4 0x14204e560
namespace f4m_14204e560 {
void FUN_14210ec90(void* p) throw();

struct Obj_14204e560 {
    char pad[0x18];
    void* a;
    void* b;
};

void FUN_14204e560(Obj_14204e560* self) {
    if (self->b)
        FUN_14210ec90(self->b);
    if (self->a)
        FUN_14210ec90(self->a);
}
}   // namespace f4m_14204e560

// @f4 0x14204e590
namespace f4m_14204e590 {
uint64_t FUN_14213d880();
class DispatchInterface14204e590_2b {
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
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t DAT_146577eb0;

uint64_t FUN_14204e590(uint64_t arg1)
{
    const uint64_t callResult1 = FUN_14213d880();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (value2 == 0) {
        return callResult1;
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        return callResult1;
    }
    const uint64_t value4 = DAT_146577eb0;
    return reinterpret_cast<DispatchInterface14204e590_2b*>(value4)->Invoke(value2);
}
}   // namespace f4m_14204e590

// @f4 0x14204e5d0
namespace f4m_14204e5d0 {
extern void* DAT_142eaed10[]; // ??_7MappedTextureBase@Render@Scaleform@@6B@

struct Allocator_14204e5d0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern Allocator_14204e5d0* DAT_146577eb0;

// A block with its reference count first.
struct Shared_14204e5d0
{
    volatile long refCount; // 0x00
};

void FUN_14213d880(void* member); // member destructor

// The mapped data member: its shared block at 0x18.
struct Mapping_14204e5d0
{
    uint8_t      unk00[0x18];
    Shared_14204e5d0*   shared; // 0x18
};

// src: RTTI (Scaleform::Render::MappedTextureBase)
struct MappedTextureBase_14204e5d0
{
    void FUN_14204e5d0(); // destructor

    void**       vtable;  // 0x00
    uint8_t      unk08[0x10];
    Mapping_14204e5d0   mapping; // 0x18
};

void MappedTextureBase_14204e5d0::FUN_14204e5d0()
{
    vtable = DAT_142eaed10;
    Mapping_14204e5d0* m = &mapping;
    FUN_14213d880(m);
    Shared_14204e5d0* s = m->shared;
    if (s && _InterlockedDecrement(&s->refCount) == 0)
    {
        DAT_146577eb0->Free(s);
    }
}
}   // namespace f4m_14204e5d0

// @f4 0x14204e620
namespace f4m_14204e620 {
extern void* DAT_142eaed10[]; // ??_7MappedTextureBase@Render@Scaleform@@6B@

struct Allocator_14204e620
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern Allocator_14204e620* DAT_146577eb0;

// A block with its reference count first.
struct Shared_14204e620
{
    volatile long refCount; // 0x00
};

void FUN_14213d880(void* member); // member destructor

// The mapped data member: its shared block at 0x18.
struct Mapping_14204e620
{
    uint8_t      unk00[0x18];
    Shared_14204e620*   shared; // 0x18
};

// src: RTTI (Scaleform::Render::MappedTextureBase)
struct MappedTextureBase_14204e620
{
    void FUN_14204e620(); // destructor

    void**       vtable;  // 0x00
    uint8_t      unk08[0x10];
    Mapping_14204e620   mapping; // 0x18
};

void MappedTextureBase_14204e620::FUN_14204e620()
{
    vtable = DAT_142eaed10;
    Mapping_14204e620* m = &mapping;
    FUN_14213d880(m);
    Shared_14204e620* s = m->shared;
    if (s && _InterlockedDecrement(&s->refCount) == 0)
    {
        DAT_146577eb0->Free(s);
    }
}
}   // namespace f4m_14204e620

// @f4 0x14204e670
namespace f4m_14204e670 {
extern const unsigned char DAT_142eaed30[];
extern const unsigned char DAT_142eaed60[];

class RefCounted
{
public:
    virtual ~RefCounted() {}
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};

class ID3D11View
{
public:
    virtual ~ID3D11View() {}
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

template <class T>
struct Ptr
{
    T *pObject;

    // Drops the reference, if any, the pointer holds.
    void Release()
    {
        if (pObject)
            pObject->Release();
    }
};

namespace Scaleform
{
namespace Render
{
class DepthStencilBuffer : public RefCounted
{
};

class RenderBuffer
{
public:
    class RenderTargetData
    {
    public:
        const void *__vftable;
        RenderBuffer *pBuffer;
        Ptr<DepthStencilBuffer> pDepthStencilBuffer;
        unsigned __int64 CacheID;
    };
};
}
}

namespace Scaleform
{
namespace D3D1x
{
// Render target data of the Direct3D 11 renderer: the surfaces it created.
class RenderTargetData : public Render::RenderBuffer::RenderTargetData
{
public:
    ~RenderTargetData();

    ID3D11View *pRenderSurface;
    ID3D11View *pDSSurface;
};
}
}

// src: PDB 1.10.155
Scaleform::D3D1x::RenderTargetData::~RenderTargetData()
{
    __vftable = DAT_142eaed60;
    if (pRenderSurface)
        pRenderSurface->Release();
    if (pDSSurface)
        pDSSurface->Release();
    __vftable = DAT_142eaed30;
    pDepthStencilBuffer.Release();
}
}   // namespace f4m_14204e670

// @f4 0x14204e7c0
namespace f4m_14204e7c0 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* FUN_14204e7c0(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_14204e7c0

// @f4 0x14204e800
namespace f4m_14204e800 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14204e800(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_14204e800(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_14204e800

// @f4 0x14204e840
namespace f4m_14204e840 {
struct Object;
void FUN_14210ebf0(Object* object);
void FUN_14210ec90(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14204e840(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_14204e840(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_14204e840

// @f4 0x14204e880
namespace f4m_14204e880 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14204e880(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_14204e880(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_14204e880

// @f4 0x14204e8c0
namespace f4m_14204e8c0 {
struct Object;
void FUN_14210ebf0(Object* object);
void FUN_14210ec90(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14204e8c0(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_14204e8c0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_14204e8c0

// @f4 0x14204e900
namespace f4m_14204e900 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14204e900(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_14204e900(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_14204e900

// @f4 0x14204e940
namespace f4m_14204e940 {
struct Object;
void FUN_14210ebf0(Object* object);
void FUN_14210ec90(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14204e940(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_14204e940(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_14204e940

// @f4 0x14204ea00
namespace f4m_14204ea00 {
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

void* FUN_14204ea00(void* apArg1, int apArg2)
{
    FUN_142142f30(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14204ea00

// @f4 0x14204ea40
namespace f4m_14204ea40 {
namespace Scaleform { class MemoryHeap { public:
    virtual void HeapSlot0();
    virtual void HeapSlot1();
    virtual void HeapSlot2();
    virtual void HeapSlot3();
    virtual void HeapSlot4();
    virtual void HeapSlot5();
    virtual void HeapSlot6();
    virtual void HeapSlot7();
    virtual void HeapSlot8();
    virtual void HeapSlot9();
    virtual void HeapSlot10();
    virtual void HeapSlot11();
    virtual void Free(void*);
}; }
extern Scaleform::MemoryHeap* DAT_146577eb0;
namespace Scaleform { namespace Render {
struct Palette { volatile long references; void Release() { if (_InterlockedDecrement(&references) == 0) DAT_146577eb0->Free(this); } };
class ImageData {
    unsigned imageFields[6];
    Palette* palette;
    void freePlanes();
public:
    ~ImageData() {
        freePlanes();
        if (palette) palette->Release();
    }
};
class MappedTextureBase {
    void* texture;
    unsigned level, count;
    ImageData data;
public:
    virtual ~MappedTextureBase() {}
    static void operator delete(void* ptr) { DAT_146577eb0->Free(ptr); }
};
namespace D3D1x {
// src: PC_PDB_2019 0x14204ea40
class MappedTexture : public MappedTextureBase {
public:
    virtual ~MappedTexture() {}
    void* FUN_14204ea40(unsigned flags);
};
void* MappedTexture::FUN_14204ea40(unsigned flags) {
    this->MappedTexture::~MappedTexture();
    if (flags & 1) operator delete(this);
    return this;
}
}
} }
}   // namespace f4m_14204ea40

// @f4 0x14204eab0
namespace f4m_14204eab0 {
// src: PC_PDB_2019 0x14204eab0
// `vector deleting destructor' of Scaleform::Render::MappedTextureBase (written out by hand).
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void Free(void* p); // slot 12
};
}
extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform { namespace Render {

struct PlaneBuffer_x
{
    volatile long RefCount;
};

class ImageData
{
public:
    ~ImageData()
    {
        freePlanes();
        PlaneBuffer_x* pbuffer = pPlaneBuffer;
        if (pbuffer && _InterlockedDecrement(&pbuffer->RefCount) == 0)
            DAT_146577eb0->Free(pbuffer);
    }
private:
    void freePlanes();
public:
    char pad[0x18];
    PlaneBuffer_x* pPlaneBuffer; // 0x18
};

class MappedTextureBase
{
public:
    virtual ~MappedTextureBase() {}
    static void operator delete(void* p) { DAT_146577eb0->Free(p); }
    char pad[0x10];
    ImageData Data; // 0x18
};

} }

void* FUN_14204eab0(Scaleform::Render::MappedTextureBase* p, unsigned int flags)
{
    p->Scaleform::Render::MappedTextureBase::~MappedTextureBase();
    if (flags & 1)
        Scaleform::Render::MappedTextureBase::operator delete(p);
    return p;
}
}   // namespace f4m_14204eab0

// @f4 0x14204eb20
namespace f4m_14204eb20 {
namespace {

// COM-style view released by the render target.
struct ViewInterface
{
    virtual void QueryInterface() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};

// The engine heap's interface; slot 12 frees a block.
struct HeapInterface
{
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
    virtual void v50() = 0;
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0;
};

struct RenderTargetData
{
    void** vftable;                    // +0x00
    unsigned char pad08[8];            // +0x08
    ViewInterface* pDepthStencilBuffer; // +0x10
    unsigned char pad18[8];            // +0x18
    ViewInterface* pRenderSurface;     // +0x20
    ViewInterface* pDSSurface;         // +0x28
};

} // namespace

extern "C" {
extern void* DAT_142eaed30[];
extern void* DAT_142eaed60[];
extern HeapInterface* DAT_146577eb0;
}

// src: PC_PDB_2019 0x14204eb20
void* FUN_14204eb20(RenderTargetData* thisPtr, unsigned int flags)
{
    thisPtr->vftable = DAT_142eaed60;

    ViewInterface* surface = thisPtr->pRenderSurface;
    if (surface != nullptr)
        surface->Release();

    surface = thisPtr->pDSSurface;
    if (surface != nullptr)
        surface->Release();

    void*** vftableSlot = &thisPtr->vftable;
    *vftableSlot = DAT_142eaed30;

    ViewInterface* depthBuffer = thisPtr->pDepthStencilBuffer;
    if (depthBuffer != nullptr)
        depthBuffer->Release();

    if ((flags & 1) != 0)
        DAT_146577eb0->Free(thisPtr);

    return thisPtr;
}
}   // namespace f4m_14204eb20

// @f4 0x14204eba0
namespace f4m_14204eba0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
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

extern Object3* DAT_146577eb0;
extern unsigned char DAT_142eaed30[];

void* FUN_14204eba0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eaed30;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14204eba0

// @f4 0x14204ebf0
namespace f4m_14204ebf0 {
// src: PC_PDB_2019 0x14204ebf0

struct SFRendererInitializedEvent;
template <class T>
class BSTEventSink;

// The engine's dynamic array.  The allocator's block sits at the start, the
// element count (BSTArrayBase) behind it.
template <class T, class Alloc>
class BSTArray
{
public:
    unsigned int Add(const T& aValue);

    Alloc allocator;      // +0x00: data, capacity
    BSTArrayBase base;    // +0x10: size
};

template <class T, class Alloc>
unsigned int BSTArray<T, Alloc>::Add(const T& aValue)
{
    BSTArrayAllocatorFunctor<Alloc> functor(&allocator);
    const unsigned int index = base.AddUninitialized(functor, allocator.capacity, sizeof(T));
    if (index != (unsigned int)-1)
    {
        T* pItem = (T*)allocator.data + index;
        if (pItem)
            *pItem = aValue;
    }
    return index;
}

template class BSTArray<BSTEventSink<SFRendererInitializedEvent>*, BSTArrayHeapAllocator>;
}   // namespace f4m_14204ebf0

// @f4 0x14204ec50
namespace f4m_14204ec50 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_14204ec50(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_14204ec50

// @f4 0x14204ecb0
namespace f4m_14204ecb0 {
extern uint64_t FUN_14203f8d0(void);

uint8_t FUN_14204ecb0(int64_t argument1)
{
  int64_t value1;

  if (*(int64_t *)(argument1 + 0x30) != 0) {
    value1 = FUN_14203f8d0();
    if (value1 != *(int64_t *)(argument1 + 0x30)) {
      return 0;
    }
  }
  return 1;
}
}   // namespace f4m_14204ecb0

// @f4 0x14204ece0
namespace f4m_14204ece0 {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void FUN_14204ece0(BGSKeywordPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_14204ece0

// @f4 0x14204ed10
namespace f4m_14204ed10 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_14204ed10();
};

int BGSActionData::FUN_14204ed10() {
    return 0;
}
}   // namespace f4m_14204ed10

// @f4 0x14204ed20
namespace f4m_14204ed20 {
// Empty stub: returns immediately without touching any state.
void FUN_14204ed20() {
}
}   // namespace f4m_14204ed20

// @f4 0x14204ed30
namespace f4m_14204ed30 {
extern uint64_t FUN_14213fad0(uint64_t);
extern void FUN_142142230(uint64_t, uint64_t);

void FUN_14204ed30(uint64_t argument1,uint64_t argument2)
{
  uint64_t value1;

  value1 = FUN_14213fad0((uint64_t)(argument2));
  FUN_142142230((uint64_t)(argument1), (uint64_t)(value1));
  return;
}
}   // namespace f4m_14204ed30

// @f4 0x14204ed60
namespace f4m_14204ed60 {
// Empty stub: returns immediately without touching any state.
void FUN_14204ed60() {
}
}   // namespace f4m_14204ed60

// @f4 0x14204ed70
namespace f4m_14204ed70 {
typedef volatile long atomic_long_t;

// Scaleform::AtomicOps<int>::ExchangeAdd_NoSync
// src: PC_PDB_2019 0x14204ed70
// Atomically adds val to *p and returns the value previously stored there.
int FUN_14204ed70(int volatile* p, int val)
{
    return _InterlockedExchangeAdd((atomic_long_t*)p, val);
}
}   // namespace f4m_14204ed70

// @f4 0x14204ed80
namespace f4m_14204ed80 {
// src: PC_PDB_2019 0x14204ed80
// Scaleform::AtomicOps<int>::ExchangeAdd_NoSync(int volatile* p, int val)
int FUN_14204ed80(volatile long* p, int val)
{
    return _InterlockedExchangeAdd(p, val);
}
}   // namespace f4m_14204ed80

// @f4 0x14204ed90
namespace f4m_14204ed90 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_14204ed90()
{
    return 1;
}
}   // namespace f4m_14204ed90

// @f4 0x14204eda0
namespace f4m_14204eda0 {
struct Obj_14204eda0
{
    void* f;
    void* FUN_14204eda0();
};

void* Obj_14204eda0::FUN_14204eda0()
{
    return f;
}
}   // namespace f4m_14204eda0

// @f4 0x14204edb0
namespace f4m_14204edb0 {
struct Obj_14204edb0
{
    void* f;
    void* FUN_14204edb0();
};

void* Obj_14204edb0::FUN_14204edb0()
{
    return f;
}
}   // namespace f4m_14204edb0

// @f4 0x14204edc0
namespace f4m_14204edc0 {
void FUN_14213fad0();

void FUN_14204edc0(void)
{
    FUN_14213fad0();
    return;
}
}   // namespace f4m_14204edc0

// @f4 0x14204edd0
namespace f4m_14204edd0 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * FUN_14204edd0();
};

// FUN_14204edd0: returns the pointer stored at offset 0x20 of the object.
void * Object20::FUN_14204edd0()
{
    return this->unk20;
}
}   // namespace f4m_14204edd0

// @f4 0x14204ede0
namespace f4m_14204ede0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_14204ede0();
};

int BGSActionData::FUN_14204ede0() {
    return 0;
}
}   // namespace f4m_14204ede0

// @f4 0x14204edf0
namespace f4m_14204edf0 {
// src: PC_PDB_2019 0x14204edf0
//
// TextureManager::IsDrawableImageFormat: the drawable formats are a short
// contiguous run of the format enum, so a subtraction followed by an unsigned
// bound test answers whether the format is one of them.

namespace Scaleform
{
namespace Render
{
enum ImageFormat
{
	kImageFormat_None = 0
};

namespace D3D1x
{
class TextureManager
{
public:
	virtual bool IsDrawableImageFormat(ImageFormat format) const;
};

bool TextureManager::IsDrawableImageFormat(ImageFormat format) const
{
	return (unsigned int)(format - 1) <= 1;
}
}
}
}
}   // namespace f4m_14204edf0

// @f4 0x14204ee00
namespace f4m_14204ee00 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14204ee00()
{
    return true;
}
}   // namespace f4m_14204ee00

// @f4 0x14204ee10
namespace f4m_14204ee10 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_14204ee10(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_14204ee10

// @f4 0x14204ee40
namespace f4m_14204ee40 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14010ac40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown14010ac40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent14204ee40;
class Unknown14204ee40;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14204ee40 {
public:
    virtual ~UnknownSink14204ee40();
    virtual int ProcessEvent(const UnknownEvent14204ee40* event, Unknown14204ee40* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14204ee40 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14204ee40*> sinks;
    BSTArray<UnknownSink14204ee40*> pendingRegisters;
    BSTArray<UnknownSink14204ee40*> pendingUnregisters;
    int8_t notifying;

    void FUN_14204ee40(const UnknownEvent14204ee40* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14204ee40::FUN_14204ee40(const UnknownEvent14204ee40* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_14204ee40
