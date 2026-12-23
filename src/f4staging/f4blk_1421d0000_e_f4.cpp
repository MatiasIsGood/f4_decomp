// src/f4staging/f4blk_1421d0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421de820
namespace f4m_1421de820 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShapeMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421de820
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
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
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
    inline operator C* () const            { return pObject; }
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
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
};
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
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
}}
namespace Scaleform { namespace Render {
class StateData
{
};
}}
namespace Scaleform { namespace Render {
struct ComplexFill : public RefCountBase<ComplexFill, StatRender_TreeCache_Mem>
{
};
struct FillStyleType
{
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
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
    virtual ~MeshProvider() ;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class RenderQueueItem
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
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    enum I9gType
    {
        I9gNone,
        I9gNormalSlice,
        I9gMergedSlice
    };
    struct DrawLayerType
    {
        unsigned StartPos;
        unsigned StartFill;
        unsigned FillCount;
        unsigned StrokeStyle;
        I9gType  Image9GridType;
    };
    unsigned GetLayerStroke(unsigned drawLayer) const { return DrawLayers[drawLayer].StrokeStyle; }
    unsigned GetStyleByFillIdx(unsigned drawLayer, unsigned fillIdx) const
    {
        return FillToStyleTable[DrawLayers[drawLayer].StartFill + fillIdx];
    }
private:
    ComplexFill* getComplexFill(unsigned drawLayer, unsigned fillIndex, unsigned* imgFillStyle) const;
    ArrayLH_POD<DrawLayerType>  DrawLayers;
    ArrayLH_POD<unsigned>       FillToStyleTable;
    Ptr<ShapeDataInterface>     pShapeData;
};
}}
namespace Scaleform { namespace Render {
ComplexFill* ShapeMeshProvider::getComplexFill(unsigned drawLayer, unsigned fillIndex,
                                               unsigned* imgFillStyle) const
{
    unsigned strokeStyleIdx = GetLayerStroke(drawLayer);
    ComplexFill* fill = 0;
    if (strokeStyleIdx == 0)
    {
        unsigned fillStyleIdx = GetStyleByFillIdx(drawLayer, fillIndex);
        if (fillStyleIdx)
        {
            FillStyleType fillStyle;
            pShapeData->GetFillStyle(fillStyleIdx, &fillStyle);
            fill = fillStyle.pFill.GetPtr();
            if (imgFillStyle)
               *imgFillStyle = fillStyleIdx;
        }
    }
    else
    {
        StrokeStyleType stroke;
        pShapeData->GetStrokeStyle(strokeStyleIdx, &stroke);
        fill = stroke.pFill;
    }
    return fill;
}
}}
}   // namespace f4m_1421de820

// @f4 0x1421dea40
namespace f4m_1421dea40 {
namespace Scaleform {
class RefCountImplCore {
public:
    virtual ~RefCountImplCore();

private:
    unsigned RefCount;
};

class RefCountVImpl : public RefCountImplCore {
public:
    void Release();
};

template<class T> class Ptr {
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

private:
    T* pObject;
};

template<class T> struct ShapeArray {
    T* Data;
    size_t Size;
    size_t Capacity;
};

namespace Render {
template<class T> class Matrix2x4Data {
public:
    T M[2][4];
};

template<class T> class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() {
        this->M[0][0] = 1;
        this->M[0][1] = 0;
        this->M[0][2] = 0;
        this->M[0][3] = 0;
        this->M[1][0] = 0;
        this->M[1][1] = 1;
        this->M[1][2] = 0;
        this->M[1][3] = 0;
    }

    Matrix2x4(const Matrix2x4& src) {
        this->M[0][0] = src.M[0][0];
        this->M[0][1] = src.M[0][1];
        this->M[0][2] = src.M[0][2];
        this->M[0][3] = src.M[0][3];
        this->M[1][0] = src.M[1][0];
        this->M[1][1] = src.M[1][1];
        this->M[1][2] = src.M[1][2];
        this->M[1][3] = src.M[1][3];
    }
};

class ComplexFill : public RefCountVImpl {
    unsigned char ResourceState[0x10];
public:
    Matrix2x4<float> ImageMatrix;
};

class DashArray : public RefCountVImpl {};

struct FillStyleType {
    unsigned Color;
    Ptr<ComplexFill> pFill;
};

struct StrokeStyleType {
    float Width;
    float Units;
    unsigned Flags;
    float Miter;
    unsigned Color;
    Ptr<ComplexFill> pFill;
    Ptr<DashArray> pDashes;
};

class ShapeDataInterface : public RefCountVImpl {
public:
    virtual ~ShapeDataInterface();
    virtual bool IsEmpty() const;
    virtual unsigned GetFillStyleCount() const;
    virtual unsigned GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned index, FillStyleType* style) const;
    virtual void GetStrokeStyle(unsigned index, StrokeStyleType* style) const;
};

struct MorphShapeData : RefCountVImpl {
public:
    Ptr<ShapeDataInterface> pShape2;
};

class ShapeMeshProvider {
    struct DrawLayerType {
        unsigned StartPos;
        unsigned FillToStyleTable;
        unsigned FillCount;
        unsigned StrokeStyle;
        unsigned Image9GridType;
    };

    unsigned char MeshProviderState[0x28];
    ShapeArray<DrawLayerType> DrawLayers;
    ShapeArray<unsigned> FillToStyleTable;
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;

    Matrix2x4<float> getMorphMatrix(unsigned drawLayer, unsigned fillIndex) const;
};

// src: PC_PDB_2019 0x1421dea40
Matrix2x4<float> ShapeMeshProvider::getMorphMatrix(unsigned drawLayer, unsigned fillIndex) const {
    unsigned strokeStyle = DrawLayers.Data[drawLayer].StrokeStyle;
    if (!strokeStyle) {
        unsigned styleIndex = FillToStyleTable.Data[DrawLayers.Data[drawLayer].FillToStyleTable + fillIndex];
        FillStyleType fillStyle;
        pMorphData->pShape2->GetFillStyle(styleIndex, &fillStyle);
        return fillStyle.pFill->ImageMatrix;
    }

    StrokeStyleType stroke;
    pMorphData->pShape2->GetStrokeStyle(strokeStyle, &stroke);
    if (stroke.pFill)
        return stroke.pFill->ImageMatrix;
    return Matrix2x4<float>();
}
}
}
}   // namespace f4m_1421dea40
