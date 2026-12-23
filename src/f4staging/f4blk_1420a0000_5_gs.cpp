// src/f4staging/f4blk_1420a0000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1420a5240
namespace f4m_1420a5240 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GFxValueImpl.cpp:1061 (AS3ValueObjectInterface::GetDisplayInfo, i.e. GFx::Value::ObjectInterface::GetDisplayInfo)
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Player.h:465 (Value::DisplayInfo), GFx_DisplayObject.h:133 (GeomDataType),
//      Render/Render_Matrix3x4.h, Render_Matrix4x4.h (identity ctors, copy), Render_TreeNode.h:216 + Render_Context.h:593 (GetEdgeAAMode via EntryRef)
// src: PC_PDB_2019 0x1420a5240
// Note: virtual slots 1..81 are named from PDB (pdb_types.py --show Scaleform::GFx::DisplayObjectBase) and GFx_DisplayObject.h
//       in the same order (slot 0 = destructor, IsVerboseActionErrors is an override with no new slot).

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned long UInt32;
typedef long SInt32;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef double Double;

class Log;                                   // src: Kernel/SF_Log.h:153
template <class C> class Ptr;                // src: Kernel/SF_RefCount.h:364

namespace Render {

template <typename T> T TwipsToPixels(T x) { return T((x) / T(20.)); }
template <> inline float  TwipsToPixels(float x)  { return x * 0.05f; }
template <> inline double TwipsToPixels(double x) { return x * 0.05;  }

// src: Render/Render_Constants.h:33-39
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};

// src: Render/Render_States.h:36-63 (full enum, transcribed)
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid
};

// src: Render/Render_Types2D.h:186 (Point), :344 (Rect), :817-819 (PointF, RectF)
template <class T> class Point;
template <class T> class Rect;
// src: Render/Render_CxForm.h:25 (Cxform)
class Cxform;
// src: Render/Render_Filters.h:364 (FilterSet)
class FilterSet;
// src: Render/Render_TreeNode.h:490 (TreeContainer)
class TreeContainer;
class TreeNode;
namespace ContextImpl { class Context; }     // src: Render/Render_Context.h:61-62

template<typename T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];          // src: Render/Render_Matrix2x4.h:1157 (SF_SIMD_ALIGN)

    inline Matrix2x4();
    void SetIdentity();
};

template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}

template<typename T>
void Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}

typedef Matrix2x4<float> Matrix2F;

template <typename T>
class Matrix3x4Data
{
public:
    static const unsigned Rows = 3;
    T   M[Rows][4];
};

template <>
class Matrix3x4Data<float>
{
public:
    static const unsigned Rows = 3;
    __declspec(align(16)) float M[Rows][4];   // src: Render/Render_Matrix3x4.h:937 (SF_SIMD_ALIGN)
};

template <typename T>
class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    using Matrix3x4Data<T>::M;

    Matrix3x4()                              { SetIdentity(); }
    Matrix3x4(const Matrix3x4 &mat)          { *this = mat;  }

    inline const Matrix3x4&            operator =  (const Matrix3x4 &m)
    {
        Set(m);
        return *this;
    }

    void Set(const T *pVals, int count) { memcpy(M, pVals, count*sizeof(T));   }
    void Set(const Matrix3x4 &mat)      { Set(&mat.M[0][0], 12); }
    inline void SetIdentity();
    void Clear()                        {  memset(M, 0, sizeof(M)); }
};

template<typename T>
inline void Matrix3x4<T>::SetIdentity()
{
    Clear();

    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
}

template <typename T>
class Matrix4x4Data
{
public:
    static const unsigned Rows = 4;
    T   M[Rows][4];
};

template <>
class Matrix4x4Data<float>
{
public:
    static const unsigned Rows = 4;
    __declspec(align(16)) float M[Rows][4];   // src: Render/Render_Matrix4x4.h:84 (SF_SIMD_ALIGN)
};

template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    using Matrix4x4Data<T>::M;

    Matrix4x4()                              { SetIdentity(); }
    Matrix4x4(const Matrix4x4 &mat)          { *this = mat;  }

    inline const Matrix4x4&            operator =  (const Matrix4x4 &m)
    {
        Set(m);
        return *this;
    }

    void Set(const T *pVals, int count) { memcpy(M, pVals, count*sizeof(T));   }
    void Set(const Matrix4x4 &mat)      { Set(&mat.M[0][0], 16); }
    inline void SetIdentity();
    void Clear()                        {  memset(M, 0, sizeof(M)); }
};

template<typename T>
inline void Matrix4x4<T>::SetIdentity()
{
    Clear();

    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
    M[3][3] = 1;
}

typedef Matrix3x4<float> Matrix3F;
typedef Matrix4x4<float> Matrix4F;

class Cxform
{
public:
    float M[2][4];
};

// Render node access (Render/Render_Context.h Entry / EntryData / EntryPage / SnapshotPage / EntryRef)
namespace ContextImpl {

class EntryData                              // src: Render/Render_Context.h:355-370 (Type at +0x8, Flags at +0xA)
{
public:
    virtual ~EntryData();
    UInt16 Type;
    UInt16 Flags;
    unsigned GetFlags() const { return Flags; }
};

struct EntryPage;
struct SnapshotPage;
class Snapshot;

struct SnapshotPage                          // src: Render/Render_Context.h:616-632
{
    void*           pPrev;                   // ListNode<SnapshotPage> base
    void*           pNext;
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
    EntryData*      pData[1];                // PageEntryCount entries in the SDK
};

struct EntryPageBase                         // src: Render/Render_Context.h:587-595
{
    void*           pPrev;                   // ListNode<EntryPageBase> base
    void*           pNext;
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
};

class Entry                                  // src: Render/Render_Context.h:204-232 (unions flattened to same-size pointers)
{
protected:
    void* pPrev;
    void* pNext;
    EntryData* pNative;
    void* pRenderer;
    Entry* pParent;
    void* PNode[2];                          // PropagateNode (ListNode pair), Render_Context.h:234-245
public:
    inline const EntryData* GetReadOnlyDataBase() const;
};

struct EntryPage : public EntryPageBase      // src: Render/Render_Context.h:604-606
{
    Entry Entries[1];
};

enum { EntryPageAllocAlign = 0x1000 };      // src: Render/Render_Context.h:598

class EntryRef                               // src: Render/Render_Context.h:554-573, 910-918
{
public:
    EntryPage* pPage;
    unsigned Index;

    EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    EntryData* GetData() const
    {
        return pPage->pSnapshotPage->pData[Index];
    }
};

inline const EntryData* Entry::GetReadOnlyDataBase() const
{
    return EntryRef(this).GetData();         // src: Render/Render_Context.h:893-903
}

} // namespace ContextImpl

class TreeNode : public ContextImpl::Entry   // src: Render/Render_TreeNode.h:40
{
public:
    enum { NF_EdgeAA_Mask = 0x000C };        // src: Render/Render_Constants.h:70

    const ContextImpl::EntryData* GetReadOnlyData() const
    {
        return (const ContextImpl::EntryData*)Entry::GetReadOnlyDataBase();
    }
    unsigned        GetFlags() const
    {
        return GetReadOnlyData()->GetFlags();
    }
    EdgeAAMode      GetEdgeAAMode() const
    {
        return (EdgeAAMode)(GetFlags() & NF_EdgeAA_Mask);   // src: Render/Render_TreeNode.h:216-219
    }
};

} // namespace Render

namespace GFx {

typedef Render::Matrix2F Matrix2F;
typedef Render::Matrix3F Matrix3F;
typedef Render::Matrix4F Matrix4F;

class CharacterDef
{
public:
    // src: GFx/GFx_CharacterDef.h:74-87 (full enum, transcribed)
    enum CharacterDefType
    {
        Unknown,
        Shape,
        MovieData,
        Sprite,
        TextField,
        StaticText,
        Button,
        Video,
        Bitmap,
        EmptySprite
    };
};

class Value
{
public:
    class ObjectInterface;

    class DisplayInfo
    {
    public:
        enum Flags
        {
            V_x         = 0x01,
            V_y         = 0x02,
            V_rotation  = 0x04,
            V_xscale    = 0x08,
            V_yscale    = 0x10,
            V_alpha     = 0x20,
            V_visible   = 0x40,
            V_z         = 0x80,
            V_xrotation = 0x100,
            V_yrotation = 0x200,
            V_zscale    = 0x400,
            V_FOV       = 0x800,
            V_projMatrix3D = 0x1000,
            V_viewMatrix3D = 0x2000,
            V_edgeaaMode   = 0x4000,
        };

        DisplayInfo() : VarsSet(0)                     {}

        inline void    SetFOV(double fov)              { SetFlags(V_FOV); FOV = fov; }
        // src: Scaleform GFx 4.3.28 Src/GFx/GFx_Player.h:531 (SF_INLINE void SetProjectionMatrix3D)
        __forceinline void    SetProjectionMatrix3D(const Matrix4F *pmat)
        {
            if (pmat)
            {
                SetFlags(V_projMatrix3D);
                ProjectionMatrix3D = *pmat;
            }
            else
                ClearFlags(V_projMatrix3D);
        }
        void    SetViewMatrix3D(const Matrix3F *pmat)
        {
            if (pmat)
            {
                SetFlags(V_viewMatrix3D);
                ViewMatrix3D = *pmat;
            }
            else
                ClearFlags(V_viewMatrix3D);
        }
        inline void  SetEdgeAAMode(Render::EdgeAAMode edgeaaMode)    { SetFlags(V_edgeaaMode); EdgeAAMode = edgeaaMode; }

        inline void    Set(double x, double y, double rotation, double xscale, double yscale, double alpha, bool visible,
            double z, double xrotation, double yrotation, double zscale)
        {
            X = x;
            Y = y;
            Rotation = rotation;
            XScale = xscale;
            YScale = yscale;
            Alpha = alpha;
            Visible = visible;
            Z = z;
            XRotation = xrotation;
            YRotation = yrotation;
            ZScale = zscale;
            SetFlags(V_x | V_y | V_rotation | V_xscale | V_yscale | V_alpha | V_visible |
                V_z | V_zscale | V_xrotation | V_yrotation);
        }

    private:
        double              X;
        double              Y;
        double              Rotation;
        double              XScale;
        double              YScale;
        double              Alpha;
        double              Z;
        double              XRotation;
        double              YRotation;
        double              ZScale;
        double              FOV;
        Matrix3F            ViewMatrix3D;
        Matrix4F            ProjectionMatrix3D;
        Render::EdgeAAMode  EdgeAAMode;
        UInt16              VarsSet;
        bool                Visible;

        inline void    SetFlags(unsigned flags)              { VarsSet |= flags; }
        inline void    ClearFlags(unsigned flags)            { VarsSet &= ~flags; }
    };
};

// Forward declarations for the GFx types named in the DisplayObjectBase slots below (GFx_DisplayObject.h).
class DisplayObjectBase;
class MovieDefImpl;                          // src: GFx/GFx_MovieDef.h:1159
class FontManager;                           // src: GFx/GFx_FontManager.h:85
class InteractiveObject;                     // src: GFx/GFx_InteractiveObject.h:39
class EventId;                               // src: GFx/GFx_Input.h:466

class DisplayObjectBase                      // src: GFx/GFx_DisplayObject.h:118-... (virtual slots 1..81 below)
{
public:
    typedef Render::BlendMode BlendType;     // src: GFx/GFx_DisplayObject.h:131

    struct GeomDataType
    {
        int     X, Y; // stored in twips
        Double  XScale, YScale;
        Double  Rotation;
        Matrix2F  OrigMatrix;
        Double  Z;
        Double  ZScale;                 // this is a percentage, ie. 100
        Double  XRotation, YRotation;   // in degrees

        GeomDataType() { X=Y=0; Rotation = 0; XScale=YScale = 100; Z=XRotation=YRotation=0; ZScale=100; }
    };

    struct TopMostDescr;                     // src: GFx/GFx_DisplayObject.h:454-467
    enum TopMostResult                       // src: GFx/GFx_DisplayObject.h:468-475
    {
        TopMost_Found           = 1,
        TopMost_FoundNothing    = 2,
        TopMost_Continue        = 3
    };

    virtual ~DisplayObjectBase();                                                       // slot 0
    virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context& context) const = 0;  // slot 1, GFx_DisplayObject.h:209
    virtual const Matrix2F& GetMatrix() const;                                          // slot 2, :249
    virtual void            SetMatrix(const Matrix2F& m);                               // slot 3, :250
    virtual const Matrix3F& GetMatrix3D() const;                                        // slot 4, :251
    virtual void            SetMatrix3D(const Matrix3F& m);                             // slot 5, :252
    virtual bool GetProjectionMatrix3D(Matrix4F *m, bool bInherit = false) const;       // slot 6, :253
    virtual void            SetProjectionMatrix3D(const Matrix4F& m);                   // slot 7, :254
    virtual void            ClearProjectionMatrix3D();                                  // slot 8, :255
    virtual bool GetViewMatrix3D(Matrix3F *m, bool bInherit = false) const;             // slot 9, :256
    virtual void            SetViewMatrix3D(const Matrix3F& m);                         // slot 10, :257
    virtual void            ClearViewMatrix3D();                                        // slot 11, :258
    virtual void            UpdateViewAndPerspective();                                 // slot 12, :259
    virtual void            UpdateTransform3D();                                        // slot 13, :260
    virtual bool            Has3D();                                                    // slot 14, :261
    virtual Render::BlendMode GetBlendMode() const;                                     // slot 15, :269
    virtual void            SetBlendMode(Render::BlendMode blend);                      // slot 16, :270
    virtual float           GetRatio() const;                                           // slot 17, :271
    virtual void            SetRatio(float);                                            // slot 18, :272
    virtual void            SetScale9Grid(const Render::Rect<float>& rect);             // slot 19, :282
    virtual void            PropagateScale9GridExists();                                // slot 20, :285
    virtual void            SetX(Double x);                                             // slot 21, :291
    virtual Double          GetX() const;                                               // slot 22, :292
    virtual void            SetY(Double y);                                             // slot 23, :294
    virtual Double          GetY() const;                                               // slot 24, :295
    virtual void            SetZ(Double yz);                                            // slot 25, :297
    virtual Double          GetZ() const;                                               // slot 26, :298
    virtual void            SetXScale(Double xscale);                                   // slot 27, :300
    virtual Double          GetXScale() const;                                          // slot 28, :301
    virtual void            SetYScale(Double yscale);                                   // slot 29, :303
    virtual Double          GetYScale() const;                                          // slot 30, :304
    virtual void            SetZScale(Double zscale);                                   // slot 31, :306
    virtual Double          GetZScale() const;                                          // slot 32, :307
    virtual void            SetRotation(Double rotation);                               // slot 33, :309
    virtual Double          GetRotation() const;                                        // slot 34, :310
    virtual void            SetXRotation(Double xrotation);                             // slot 35, :312
    virtual Double          GetXRotation() const;                                       // slot 36, :313
    virtual void            SetYRotation(Double yrotation);                             // slot 37, :315
    virtual Double          GetYRotation() const;                                       // slot 38, :316
    virtual void            SetFOV(Double fovdeg);                                      // slot 39, :318
    virtual Double          GetFOV() const;                                             // slot 40, :319
    virtual void            SetFocalLength(Double focalLength);                         // slot 41, :321
    virtual Double          GetFocalLength() const;                                     // slot 42, :322
    virtual void            SetProjectionCenter(Render::Point<float> projCenter);       // slot 43, :324
    virtual Render::Point<float> GetProjectionCenter() const;                           // slot 44, :325
    virtual void            SetWidth(Double width);                                     // slot 45, :327
    virtual Double          GetWidth() const;                                           // slot 46, :328
    virtual void            SetHeight(Double height);                                   // slot 47, :330
    virtual Double          GetHeight() const;                                          // slot 48, :331
    virtual Double          GetMouseX() const;                                          // slot 49, :337
    virtual Double          GetMouseY() const;                                          // slot 50, :339
    virtual bool            GetAcceptAnimMoves() const;                                 // slot 51, :344
    virtual bool            GetContinueAnimationFlag() const;                           // slot 52, :345
    virtual void            SetAcceptAnimMoves(bool accept);                            // slot 53, :349
    virtual bool            GetCacheAsBitmap() const;                                   // slot 54, :351
    virtual void            SetCacheAsBitmap(bool enable);                              // slot 55, :352
    virtual void            SetFilters(const Render::FilterSet* filters);               // slot 56, :354
    virtual const Render::FilterSet* GetFilters() const;                                // slot 57, :355
    virtual void            SetVisible(bool visible);                                   // slot 58, :357
    virtual bool            GetVisible() const;                                         // slot 59, :358
    virtual void            ForceShutdown();                                            // slot 60, :360
    virtual Render::Rect<float> GetBounds(const Matrix2F &t) const;                     // slot 61, :436
    virtual Render::Rect<float> GetRectBounds(const Matrix2F &t) const;                 // slot 62, :439
    virtual bool            PointTestLocal(const Render::Point<float> &pt, UInt8 hitTestMask = 0) const;  // slot 63, :451
    virtual TopMostResult   GetTopMostMouseEntity(const Render::Point<float> &pt, TopMostDescr* pdescr);  // slot 64, :478
    virtual CharacterDef*   GetCharacterDef() const = 0;                                // slot 65, :491
    virtual MovieDefImpl*   GetResourceMovieDef() const;                                // slot 66, :496
    virtual FontManager*    GetFontManager() const;                                     // slot 67, :499
    virtual InteractiveObject* GetTopParent(bool ignoreLockRoot = false) const;         // slot 68, :507
    virtual Render::TreeContainer* GetRenderContainer();                                // slot 69, :526
    virtual void            Restart();                                                  // slot 70, :531
    virtual void            AdvanceFrame(bool nextFrame, float framePos = 0.0f);        // slot 71, :537
    virtual bool            OnEvent(const EventId& id);                                 // slot 72, :541
    virtual void            OnEventLoad();                                              // slot 73, :543
    virtual bool            OnUnloading();                                              // slot 74, :545
    virtual void            OnEventUnload();                                            // slot 75, :547
    virtual Scaleform::Log* GetLog() const;                                             // slot 76, :563
    virtual bool            IsVerboseAction() const;                                    // slot 77, :564
    // IsVerboseActionErrors (:565) overrides an inherited virtual and adds no slot.
    virtual bool            IsUsedAsMask() const;                                       // slot 78, :617
    virtual void            SetStateChangeFlags(UInt8 flags);                           // slot 79, :626
    virtual UInt8           GetStateChangeFlags() const;                                // slot 80, :627
    virtual CharacterDef::CharacterDefType GetType() const;                             // slot 81, :656

    GeomDataType&           GetGeomData(GeomDataType&) const;
    const Render::Cxform&   GetCxform() const;
    Render::TreeNode*       GetRenderNode() const;
};

class DisplayObject : public DisplayObjectBase
{
};

class TextField : public DisplayObject
{
public:
    void GetPosition(Value::DisplayInfo* pinfo);
};

namespace AS3 {

enum BuiltinTraitsType
{
    Traits_DisplayObject_Begin = 17,
    Traits_DisplayObject_End = 29
};

class Traits
{
public:
    BuiltinTraitsType GetTraitsType() const { return TraitsType; }
    bool IsInstanceTraits() const { return (~IsClass & 1) != 0; }

    char pad0[0x70];
    UInt8 b0 : 1;
    UInt8 b1 : 1;
    UInt8 b2 : 1;
    UInt8 b3 : 1;
    UInt8 b4 : 1;
    UInt8 IsClass : 1;
    char pad1[4];
    BuiltinTraitsType TraitsType;
};

class Object
{
public:
    virtual ~Object();
    char padO[0x20];
    Traits* pTraits;

    Traits& GetTraits() const { return *pTraits; }
    BuiltinTraitsType GetTraitsType() const { return GetTraits().GetTraitsType(); }
};

namespace Instances { namespace fl_display {

class DisplayObject : public Object
{
public:
    char pad[0x60 - 0x30];
    GFx::DisplayObject* pDispObj;
};

} }

inline bool AreDisplayObjectTraits(AS3::Object* obj)
{
    const BuiltinTraitsType tt = obj->GetTraitsType();
    return ((unsigned)(tt-Traits_DisplayObject_Begin) <
            (unsigned)(Traits_DisplayObject_End-Traits_DisplayObject_Begin) &&
            obj->GetTraits().IsInstanceTraits());
}

} // namespace AS3

class Value::ObjectInterface
{
public:
    typedef Value::DisplayInfo DisplayInfo;
    virtual ~ObjectInterface();
    void* pMovieImpl;

    bool GetDisplayInfo(void* pdata, DisplayInfo* pinfo) const;
};

bool Value::ObjectInterface::GetDisplayInfo(void* pdata, Value::DisplayInfo* pinfo) const
{
    AS3::Object*    obj  = (AS3::Object*)pdata;
    if (!AS3::AreDisplayObjectTraits(obj)) return false;
    DisplayObject* pd = static_cast<AS3::Instances::fl_display::DisplayObject*>(obj)->pDispObj;
    if (!pd) return false;

    DisplayObject::GeomDataType geomData;
    pd->GetGeomData(geomData);
    if (pd->GetType() == CharacterDef::TextField)
    {
        // Special case for TextField
        ((TextField*)pd)->GetPosition(pinfo);
    }
    else
    {
        Double x = Render::TwipsToPixels(Double(geomData.X));
        Double y = Render::TwipsToPixels(Double(geomData.Y));
        Double rotation = geomData.Rotation;
        Double xscale = geomData.XScale;
        Double yscale = geomData.YScale;
        Double alpha = pd->GetCxform().M[0][3] * 100.F;
        bool visible = pd->GetVisible();
        Double xrotation = geomData.XRotation;
        Double yrotation = geomData.YRotation;
        Double zscale = geomData.ZScale;
        Double z = Render::TwipsToPixels(geomData.Z);
        pinfo->Set(x, y, rotation, xscale, yscale, alpha, visible, z, xrotation, yrotation, zscale);
    }

    pinfo->SetFOV(pd->GetFOV());
    Matrix4F matProj;
    if (pd->GetProjectionMatrix3D(&matProj))
        pinfo->SetProjectionMatrix3D(&matProj);
    Matrix3F matView;
    if (pd->GetViewMatrix3D(&matView))
        pinfo->SetViewMatrix3D(&matView);

    Render::EdgeAAMode edgeaaMode = pd->GetRenderNode()->GetEdgeAAMode();
    pinfo->SetEdgeAAMode(edgeaaMode);

    return true;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420a5240
