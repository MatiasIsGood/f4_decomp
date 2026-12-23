// src/f4staging/f4blk_142830000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x142831030
namespace f4m_142831030 {
// src: PC_PDB_2019 0x142831030
// BSDistantObjectInstanceRenderer::InstancedGeom::~InstancedGeom() (BSShader/BSDistantObjectInstanceRenderer.cpp):
// frees the instance blocks, then lets go of the geometry.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    FUN_141b11250(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

class BSTriShape : public NiRefObject
{
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSDistantObjectInstanceRenderer)
class BSDistantObjectInstanceRenderer
{
public:
    // src: PC_PDB_2019 (BSDistantObjectInstanceRenderer::InstanceBlock, reduced)
    struct InstanceBlock
    {
        char data[0x10];
    };

    // src: PC_PDB_2019 (BSDistantObjectInstanceRenderer::InstancedGeom)
    struct InstancedGeom
    {
        ~InstancedGeom();

        unsigned int uiID;                                   // 00
        NiPointer<BSTriShape> spGeom;                        // 08
        BSTArray<InstanceBlock, BSTArrayHeapAllocator> Blocks;   // 10
    };
};

BSDistantObjectInstanceRenderer::InstancedGeom::~InstancedGeom()
{
}
}   // namespace f4m_142831030

// @f4 0x142831250
namespace f4m_142831250 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown142831250Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A reference-counted geometry object whose count sits at 0x08.  src: PC_PDB_2019 BSTriShape (NiRefObject base)
class BSTriShape {
public:
    virtual ~BSTriShape();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }

    uint32_t m_uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& aPtr) : m_pObject(aPtr.m_pObject)
    {
        T* object = aPtr.m_pObject;
        if (object) {
            object->IncRefCount();
        }
        m_pObject = object;
    }

    T* m_pObject;
};

// The engine's dynamic array.  src: PC_PDB_2019 BSTArray (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(const BSTArray& aSource);
};

class BSDistantObjectInstanceRenderer {
public:
    struct InstanceBlock;

    // src: PC_PDB_2019 BSDistantObjectInstanceRenderer::InstancedGeom
    struct InstancedGeom {
        uint32_t uiID;
        NiPointer<BSTriShape> spGeom;
        BSTArray<InstanceBlock, BSTArrayHeapAllocator> Blocks;
    };
};

// BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (layout)
class Unknown142831250Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>::Add.  src: PC_PDB_2019 0x142831250
    uint32_t FUN_142831250(const BSDistantObjectInstanceRenderer::InstancedGeom& aValue);
};

uint32_t Unknown142831250Array::FUN_142831250(const BSDistantObjectInstanceRenderer::InstancedGeom& aValue)
{
    Unknown142831250Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSDistantObjectInstanceRenderer::InstancedGeom));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<BSDistantObjectInstanceRenderer::InstancedGeom*>(data) + index) BSDistantObjectInstanceRenderer::InstancedGeom(aValue);
    }
    return index;
}
}   // namespace f4m_142831250

// @f4 0x142831450
namespace f4m_142831450 {
extern void FUN_141b10fc0(BSTArrayBase*);
extern void FUN_141b11250(BSTArrayHeapAllocator*);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;

    void DecRefCount()
    {
        unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }
};

class BSTriShape : public NiRefObject {};

template<class T>
class NiPointer {
    T* m_pObject;
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }

    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

class BSDistantObjectInstanceRenderer {
public:
    struct InstanceBlock;
    struct InstancedGeom {
        unsigned uiID;
        NiPointer<BSTriShape> spGeom;
        BSTArray<InstanceBlock, BSTArrayHeapAllocator> Blocks;

    };
};

template<>
// src: PC_PDB_2019 0x142831450
void BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    typedef BSDistantObjectInstanceRenderer::InstancedGeom InstancedGeom;
    InstancedGeom* next = static_cast<InstancedGeom*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~InstancedGeom();
}
}   // namespace f4m_142831450

// @f4 0x142831a00
namespace f4m_142831a00 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSShaderProperty
{
public:
    struct RenderPassArray
    {
        RenderPassArray() : pPassList(0) {}

        void* pPassList;
    };

    BSShaderProperty();
    virtual ~BSShaderProperty();

    char propertyState[0x68];
};

class NiPlane
{
public:
    NiPlane();

    float m_kNormal[3];
    float m_fConstant;
};

struct BSShaderPropertyLightData
{
    BSShaderPropertyLightData() : iShadowAccumFlags(-1), uiLightListFence(0), uiShadowLightCount(0) {}

    int iShadowAccumFlags;
    unsigned int uiLightListFence;
    unsigned int uiShadowLightCount;
    BSTArray<void*> LightListA;
};

class BSWaterShaderProperty : public BSShaderProperty
{
public:
    BSWaterShaderProperty();
    virtual ~BSWaterShaderProperty();

    unsigned int uiWaterFlags;
    unsigned int iStencilMask;
    NiPlane kWaterPlane;
    RenderPassArray kSimpleRenderPassArray;
    RenderPassArray kRainOcclusionMapRenderPassList;
    BSShaderPropertyLightData kLightData;
};

// src: PC_PDB_2019 0x142831a00
BSWaterShaderProperty::BSWaterShaderProperty() : uiWaterFlags(0), iStencilMask(0)
{
}
}   // namespace f4m_142831a00
