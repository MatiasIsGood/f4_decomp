// src/f4staging/f4blk_1421d0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421d7e10
namespace f4m_1421d7e10 {
namespace Scaleform {

class RefCountVImpl {
public:
    virtual void v00() {}
    virtual void v08() {}
    virtual void v10() {}
    virtual void v18() {}
    virtual void v20() {}
    virtual void v28() {}
    virtual void* GetVal() { return 0; } // +0x30

    void AddRef();
    void Release();
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr(T* p) {
        if (p)
            p->AddRef();
        pObject = p;
    }
    Ptr(const Ptr& src) {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }
    operator T*() const { return pObject; }
};

struct ParentObj {
    char pad00[0x48];
    RefCountVImpl Bag; // +0x48
};

class Obj_1421d7e10 {
public:
    char pad00[0x10];
    Ptr<RefCountVImpl> pBag; // +0x10
    ParentObj* pParent; // +0x18

    void* GetVal_1421d7e10();
};

void* Obj_1421d7e10::GetVal_1421d7e10() {
    RefCountVImpl* p = pParent ? Ptr<RefCountVImpl>(&pParent->Bag) : pBag;
    return p->GetVal();
}

}
}   // namespace f4m_1421d7e10

// @f4 0x1421d7ee0
namespace f4m_1421d7ee0 {
namespace Scaleform {
namespace Render {

void FUN_14210ec90(void* obj);   // Scaleform::RefCountVImpl::Release (not in symbol map)

template <class T>
class Ptr
{
public:
    Ptr() throw() : pObject(0) {}
    ~Ptr() throw() { if (pObject) FUN_14210ec90(pObject); }
    T* operator->() const throw() { return pObject; }
    operator bool() const throw() { return pObject != 0; }
    T* pObject;
};

class Color
{
public:
    Color() throw() {}
    Color(const Color& c) throw() : Raw(c.Raw) {}
    static Color Blend(Color c1, Color c2, float ratio) throw();
    uint32_t Raw;
};

class ComplexFill;
class DashArray;

struct StrokeStyleType
{
    float Width;
    float Units;
    unsigned Flags;
    float Miter;
    Color color;
    Ptr<ComplexFill> pFill;
    Ptr<DashArray> pDashes;
};

class ShapeDataInterface
{
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* s) const = 0;
    char pad[8];
};

class MorphShapeData
{
public:
    char pad[0x10];
    Ptr<ShapeDataInterface> pShape;
};

class MorphInterpolator : public ShapeDataInterface
{
public:
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* s1) const;
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;
    float MorphRatio;
};

// src: PC_PDB_2019 0x1421d7ee0
void MorphInterpolator::GetStrokeStyle(unsigned idx, StrokeStyleType* s1) const
{
    pShapeData->GetStrokeStyle(idx, s1);
    if (pMorphData && MorphRatio != 0.0f)
    {
        StrokeStyleType s2;
        pMorphData->pShape->GetStrokeStyle(idx, &s2);
        s1->Width = s1->Width + (s2.Width - s1->Width) * MorphRatio;
        if (!s1->pFill)
            s1->color = Color::Blend(s1->color, s2.color, MorphRatio);
    }
}

} }
}   // namespace f4m_1421d7ee0

// @f4 0x1421d7fc0
namespace f4m_1421d7fc0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShapeMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421d7fc0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    FUN_14210ec90();
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->FUN_14210ec90();
    }
    inline C* GetPtr() const               { return pObject; }
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline T       Lerp(T a, T b, T f)
    { return (b - a) * f + a; }
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(const Color &c)                                              ;
    inline Color(UInt32 raw32)                                                { SetColor(raw32); }
    inline void            SetColor(UInt32 raw)                                { Raw = raw; }
     static Color __stdcall Blend    (Color c1, Color c2, float factor);
};
}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace Render {
struct ComplexFill : public RefCountBase<ComplexFill, StatRender_TreeCache_Mem>
{
};
struct FillStyleType
{
};
struct DashArray : public RefCountBase<DashArray, StatRender_TreeCache_Mem>
{
};
struct StrokeStyleType
{
    float               Width;
    float               Units;
    unsigned            Flags;
    float               Miter;
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
    Ptr<DashArray>      pDashes;
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
public:
    virtual bool     IsEmpty() const ;
    virtual unsigned GetFillStyleCount()   const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;
    virtual void GetFillStyle(unsigned idx, FillStyleType* p) const = 0;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const = 0;
};
}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshProvider
{
public:
    virtual unsigned    GetLayerCount() const ;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform { namespace Render {
class MeshKeySet;
class MeshKeySetHandle
{
    friend class MeshKeyManager;
    AtomicPtr<MeshKeyManager> pManager;
    MeshKeySet* pKeySet;
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
    MeshKeySetHandle hKeySet;
};
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
struct MorphShapeData : public RefCountBase<MorphShapeData, StatRender_TreeCache_Mem>
{
    Ptr<ShapeDataInterface>             pMorphTo;
};
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    struct DrawLayerType
    {
    };
    void     GetStrokeStyle(unsigned idx, StrokeStyleType* , float morphRatiop) const;
private:
    ArrayLH_POD<DrawLayerType>  DrawLayers;
    ArrayLH_POD<unsigned>       FillToStyleTable;
    Ptr<ShapeDataInterface>     pShapeData;
    Ptr<MorphShapeData>         pMorphData;
};
}}
namespace Scaleform { namespace Render {
void ShapeMeshProvider::GetStrokeStyle(unsigned idx, StrokeStyleType* s1, float morphRatio) const
{
    pShapeData->GetStrokeStyle(idx, s1);
    if (pMorphData.GetPtr() == 0 || morphRatio == 0)
        return;
    StrokeStyleType s2;
    pMorphData->pMorphTo->GetStrokeStyle(idx, &s2);
    s1->Width = Alg::Lerp(s1->Width, s2.Width, morphRatio);
    if (s1->pFill.GetPtr() == 0)
    {
        s1->Color = Color::Blend(Color(s1->Color), Color(s2.Color), morphRatio).Raw;
        return;
    }
}
}}
}   // namespace f4m_1421d7fc0
