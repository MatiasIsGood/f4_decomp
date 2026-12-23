// src/f4staging/f4blk_1423d0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <math.h>

// @f4 0x1423d1770
#pragma push_macro("SF_DEGTORAD")
#pragma push_macro("SF_MATH_PI")
namespace f4m_1423d1770 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Geom/AS3_Obj_Geom_Transform.cpp:289, Transform::perspectiveProjectionGet

namespace Scaleform {

typedef unsigned int        UInt32;
typedef unsigned __int64    UInt64;
typedef unsigned __int64    UPInt;

} // namespace Scaleform

namespace Scaleform { namespace Render {

// src: Render/Render_Types2D.h:429 (Center), :440 (Width)
template <typename T>
class Point
{
public:
    T x;
    T y;
    Point() { }
    Point(T x2, T y2) { SetPoint(x2, y2); }
    Point(const Point<T>& pt) { SetPoint(pt); }
    void SetPoint(T x2, T y2) { x = x2; y = y2; }
    void SetPoint(const Point<T>& pt) { SetPoint(pt.x, pt.y); }
    const Point<T>& operator = (const Point<T>& pt) { SetPoint(pt); return *this; }
};

template <typename T>
class Rect
{
public:
    __declspec(align(16)) T x1; // src: Render/Render_Types2D.h:833 (RectData<float> specialization, SF_SIMD_ALIGN), Kernel/SF_SIMD_SSE.h:27
    T y1;
    T x2;
    T y2;
    T Width() const { return x2 - x1; }
    T Height() const { return y2 - y1; }
    T HCenter() const { return (x2 + x1) / 2; }
    T VCenter() const { return (y2 + y1) / 2; }
    Point<T> Center() const { return Point<T>(HCenter(), VCenter()); }
};

typedef Point<float> PointF;
typedef Rect<float>  RectF;

// src: Render/Render_Twips.h:28
template <typename T> T TwipsToPixels(T x) { return T((x) / T(20.)); }
template <> inline float TwipsToPixels(float x) { return x * 0.05f; }
template <> inline double TwipsToPixels(double x) { return x * 0.05; }

}} // namespace Scaleform::Render

namespace Scaleform { namespace GFx {

class MovieImpl;
class DisplayObject;
class DisplayObjContainer;
class InteractiveObject;

// src: GFx/GFx_ASUtils.h:78 (NumberUtil helpers are inline bit tests there)
namespace NumberUtil {

inline bool IsNaN(double v)
{
    union
    {
        UInt64 I;
        double D;
    } u;
    u.D = v;
    return ((u.I & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL && (u.I & 0xFFFFFFFFFFFFFULL));
}

} // namespace NumberUtil

// src: GFx/GFx_DisplayObject.h:145 (DisplayObjectBase; virtual order and fields as in the header)
class DisplayObjectBase
{
public:
    struct PerspectiveDataType
    {
        double FieldOfView;
        double FocalLength;
        Render::PointF ProjectionCenter;
    };
    virtual ~DisplayObjectBase();
protected:
    virtual void* CreateRenderNode() const;
public:
    virtual void* GetMatrix() const;
    virtual void* SetMatrix(const void* m);
    virtual void* GetMatrix3D() const;
    virtual void* SetMatrix3D(const void* m);
    virtual void* GetProjectionMatrix3D() const;
    virtual void* SetProjectionMatrix3D(const void* m);
    virtual void* ClearProjectionMatrix3D();
    virtual void* GetViewMatrix3D() const;
    virtual void* SetViewMatrix3D(const void* m);
    virtual void* ClearViewMatrix3D();
    virtual void* UpdateViewAndPerspective();
    virtual void* UpdateTransform3D();
    virtual bool  Has3D();
    virtual void* GetBlendMode() const;
    virtual void* SetBlendMode(int blend);
    virtual float GetRatio() const;
    virtual void* SetRatio(float ratio);
    virtual void* SetScale9Grid(const Render::RectF& rect);
    virtual void* PropagateScale9GridExists();
    virtual void* SetX(double x);
    virtual double GetX() const;
    virtual void* SetY(double y);
    virtual double GetY() const;
    virtual void* SetZ(double z);
    virtual double GetZ() const;
    virtual void* SetXScale(double xscale);
    virtual double GetXScale() const;
    virtual void* SetYScale(double yscale);
    virtual double GetYScale() const;
    virtual void* SetZScale(double zscale);
    virtual double GetZScale() const;
    virtual void* SetRotation(double rotation);
    virtual double GetRotation() const;
    virtual void* SetXRotation(double xrotation);
    virtual double GetXRotation() const;
    virtual void* SetYRotation(double yrotation);
    virtual double GetYRotation() const;
    virtual void  SetFOV(double fovdeg);
    virtual double GetFOV() const;
    virtual void  SetFocalLength(double focalLength);
    virtual double GetFocalLength() const;
    virtual void  SetProjectionCenter(Render::PointF projCenter);
    virtual Render::PointF GetProjectionCenter() const;
    Render::PointF GlobalToLocal(const Render::PointF& ptIn) const; // src: GFx/GFx_DisplayObject.h:426
    InteractiveObject* GetParent() const { return pParent; } // src: GFx/GFx_DisplayObject.h:243
    const PerspectiveDataType* GetPerspectiveDataPtr() const { return pPerspectiveData; } // src: GFx/GFx_DisplayObject.h:654
protected:
    char pad[0x38 - 8];
    InteractiveObject* pParent;
    char pad2[0x58 - 0x40];
    const PerspectiveDataType* pPerspectiveData;
};

class InteractiveObject : public DisplayObjectBase
{
};

class DisplayObject : public DisplayObjectBase
{
};

class DisplayObjContainer : public DisplayObject
{
};

// src: GFx/GFx_ASMovieRootBase.h:41
class ASMovieRootBase
{
    char pad[0x10 - 8];
protected:
    MovieImpl* pMovieImpl;
public:
    virtual ~ASMovieRootBase();
    virtual void* SetMovie();
    virtual void* AdvanceFrame();
    virtual void* ChangeMouseCursorType();
    virtual void* CheckAvm();
    virtual void* ClearDisplayList();
    virtual void* CreateMovieDefRootNode();
    virtual void* DoActions();
    virtual void* FindTarget();
    virtual void* ForceCollect();
    virtual void* ForceEmergencyCollect();
    virtual void* SuspendGC();
    virtual void* ScheduleGC();
    virtual void* GenerateMouseEvents();
    virtual void* GenerateTouchEvents();
    virtual void* GenerateGestureEvents();
    virtual DisplayObjContainer* GetRootMovie(DisplayObject* dobj = 0) const; // src: GFx/GFx_ASMovieRootBase.h:107
    MovieImpl* GetMovieImpl() const { return pMovieImpl; } // src: GFx/GFx_ASMovieRootBase.h:57
};

// src: GFx/GFx_PlayerImpl.h:294 (MovieImpl; GetVisibleFrameRect and VisibleFrameRect as in the header)
class MovieImpl
{
    char pad[0xf0 - 8];
public:
    Render::RectF VisibleFrameRect;
    virtual ~MovieImpl();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* v10();
    virtual void* v11();
    virtual void* v12();
    virtual void* v13();
    virtual void* v14();
    virtual void* v15();
    virtual void* v16();
    virtual void* v17();
    virtual Render::RectF GetVisibleFrameRect() const; // src: GFx/GFx_PlayerImpl.h:710
    const Render::RectF& GetVisibleFrameRectInTwips() const { return VisibleFrameRect; } // src: GFx/GFx_PlayerImpl.h:711
};

}} // namespace Scaleform::GFx

namespace Scaleform { namespace GFx { namespace AS3 {

class Object;
class Traits;
class VM;
class Class;
class MovieRoot;

template <typename T> class SPtr;
template <int Stat> class RefCountCollector;

// src: GFx/AS3/AS3_GC.h:65
template <int Stat = 1>
class RefCountBaseGC
{
    friend class RefCountCollector<Stat>;
    template <typename T> friend class SPtr;
public:
    typedef RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild);
    enum
    {
        Mask_State            = 0x7,
        Shift_State           = 28,
        Flag_DelayedRelease   = 0x0800000,
        Flag_ToBeFinalized    = 0x0400000,
        Mask_RefCount         = 0x03FFFFF
    };
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
private:
    union
    {
        Collector* _pRCC;
        UPInt      pRCCRaw;
    };
    union
    {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union
    {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32 RefCount;
    unsigned Decrement() const { return ((--RefCount) & Mask_RefCount); } // src: GFx/AS3/AS3_GC.h:174
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; } // src: GFx/AS3/AS3_GC.h:270
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    } // src: GFx/AS3/AS3_GC.h:308
    void Increment() const { ++RefCount; } // src: GFx/AS3/AS3_GC.h:168
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    } // src: GFx/AS3/AS3_GC.h:387
    void Release() const
    {
        if (IsRefCntZero())
            return;
        Decrement();
        ReleaseInternal();
    } // src: GFx/AS3/AS3_GC.h:578
    void ReleaseInternal() const; // src: GFx/AS3/AS3_GC.h:625
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
protected:
    virtual ~RefCountBaseGC() { }
};

typedef RefCountBaseGC<328> GASRefCountBaseType; // src: GFx/AS3/AS3_GC.h:1373, GFx/AS3/Abc/AS3_Abc_Type.h:78 (Mem_Stat = StatMV_VM = 320 + 8)

typedef GASRefCountBaseType GASRefCountBase;

// src: GFx/AS3/Abc/AS3_Abc_Type.h:133
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;
    SPtr(ObjType* v = NULL) : pObject(v) { AddRef(); }
    SPtr(const SPtr<ObjType>& other) : pObject(other.pObject) { AddRef(); }
    ~SPtr() { Release(); }
    SelfType& operator = (const SelfType& other) { return Set(other); }
    SelfType& Set(const SelfType& other)
    {
        if (&other != this)
        {
            other.AddRef();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }
    ObjType* operator->() const { return pObject; }
    ObjType& operator*() const { return *pObject; }
    ObjType* GetPtr() const { return pObject; }
    operator ObjType*() const { return pObject; }
private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            if ((UPInt)pObject & 1)
                pObject = (ObjType*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }
    mutable ObjType* pObject;
};

// src: GFx/AS3/AS3_Value.h:250
class Value
{
public:
    typedef double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure
    };
    Value() : Flags(kUndefined) { } // src: GFx/AS3/AS3_Value.h:322
    ~Value() { Release(); } // src: GFx/AS3/AS3_Value.h:426
    void SetNumber(Number v) // src: GFx/AS3/AS3_Value.h:797
    {
        Release();
        SetKind(kNumber);
        value = v;
    }
private:
    enum { kindMask = 0x1F, weakRefMask = 0x200 }; // src: GFx/AS3/AS3_Value.h:1155
    static bool IsRefCounted(KindType k) { return k > kClassTraits; } // src: GFx/AS3/AS3_Value.h:1419
    KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); } // src: GFx/AS3/AS3_Value.h:1158
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; } // src: GFx/AS3/AS3_Value.h:1144
    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    } // src: GFx/AS3/AS3_Value.h:1549
    void ReleaseInternal(); // src: GFx/AS3/AS3_Value.h:1533
    void ReleaseWeakRef(); // src: GFx/AS3/AS3_Value.h:1536
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    } // src: GFx/AS3/AS3_Value.h:1576
    union Extra
    {
        Extra() : pWeakProxy(NULL) { } // src: GFx/AS3/AS3_Value.h:1589
        void* pWeakProxy;
    };
    union VU
    {
        VU() { } // src: GFx/AS3/AS3_Value.h:1640
        VU(Number v) { VNumber = v; } // src: GFx/AS3/AS3_Value.h:1652
        struct VStruct
        {
            void* _1;
            void* _2;
        };
        double  VNumber;
        VStruct VS;
    };
    UInt32 Flags;
    Extra  Bonus;
    VU     value;
};

class VM
{
    char pad[0x2d0];
};

// src: GFx/AS3/AS3_Traits.h:440 (Traits::GetVM returns *pVM; pVM sits at 0x80 in the game build)
class Traits : public GASRefCountBase
{
    char pad[0x80 - 0x28];
    VM* pVM;
public:
    VM& GetVM() const { return *pVM; }
};

// src: GFx/AS3/AS3_Object.h:535 (Object; pTraits and the dynamic-attributes storage end at 0x40)
class Object : public GASRefCountBase
{
    SPtr<Traits> pTraits;
    char DynAttrs[0x40 - 0x30];
public:
    const Traits& GetTraits() const { return *pTraits; } // src: GFx/AS3/AS3_Object.h:827
    VM& GetVM() const { return GetTraits().GetVM(); } // src: GFx/AS3/AS3_Object.h:848
};

class Class : public Object
{
};

class MovieRoot : public GFx::ASMovieRootBase
{
};

// src: GFx/AS3/AS3_MovieRoot.h:270
class ASVM : public VM
{
protected:
    MovieRoot* pMovieRoot;
public:
    SPtr<Class> GraphicsClass;
    SPtr<Class> TransformClass;
    SPtr<Class> MatrixClass;
    SPtr<Class> Matrix3DClass;
    SPtr<Class> PerspectiveProjectionClass;
    MovieRoot* GetMovieRoot() const { return pMovieRoot; } // src: GFx/AS3/AS3_MovieRoot.h:339
    GFx::MovieImpl* GetMovieImpl() const; // src: GFx/AS3/AS3_MovieRoot.h:1115
    template <class T>
    bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned argc = 0, const Value* argv = 0)
    {
        return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
    } // src: GFx/AS3/AS3_MovieRoot.h:351
private:
    bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned argc, const Value* argv); // src: GFx/AS3/AS3_MovieRoot.h:334
};

inline GFx::MovieImpl* ASVM::GetMovieImpl() const
{
    return GetMovieRoot()->GetMovieImpl();
} // src: GFx/AS3/AS3_MovieRoot.h:1115

namespace Instances { namespace fl_geom {

// src: Kernel/SF_Math.h:43, :57
#define SF_MATH_PI (double(3.14159265358979323846))
#define SF_DEGTORAD(d) (double(d) * (SF_MATH_PI) / (double(180.0)))

// src: GFx/AS3/Obj/Geom/AS3_Obj_Geom_PerspectiveProjection.h:75
class PerspectiveProjection : public Object
{
public:
    double CalculateFocalLength(float stageWidth)
    {
        return (stageWidth / 2.f) / tan(SF_DEGTORAD(fieldOfView / 2.f));
    } // src: GFx/AS3/Obj/Geom/AS3_Obj_Geom_PerspectiveProjection.cpp:187
    void SetFocalLength(double f) { focalLength = f; } // src: GFx/AS3/Obj/Geom/AS3_Obj_Geom_PerspectiveProjection.h:165
    Render::PointF projectionCenter;
    double focalLength;
    double fieldOfView;
    GFx::DisplayObject* pDispObj;
};

// src: GFx/AS3/Obj/Geom/AS3_Obj_Geom_Transform.h:85
class Transform : public Object
{
public:
    void perspectiveProjectionGet(SPtr<PerspectiveProjection>& result);
    GFx::DisplayObject* pDispObj; // src: GFx/AS3/Obj/Geom/AS3_Obj_Geom_Transform.h:170
};

// src: GFx/AS3/Obj/Geom/AS3_Obj_Geom_Transform.cpp:289
void Transform::perspectiveProjectionGet(SPtr<PerspectiveProjection>& result)
{
    if (pDispObj && pDispObj->GetPerspectiveDataPtr())
    {
        ASVM& asvm = static_cast<ASVM&>(GetVM());
        SPtr<PerspectiveProjection> pPerspectiveProjection;
        Value argv[4];

        bool bIsRoot = (asvm.GetMovieRoot()->GetRootMovie() == pDispObj);

        argv[0].SetNumber(pDispObj->GetFOV());
        argv[1].SetNumber(Render::TwipsToPixels(pDispObj->GetFocalLength()));

        Render::PointF ctr = (pDispObj->GetParent()) ? pDispObj->GetParent()->GlobalToLocal(pDispObj->GetProjectionCenter()) :
            pDispObj->GetProjectionCenter();
        if (bIsRoot || NumberUtil::IsNaN(ctr.x) || NumberUtil::IsNaN(ctr.y))
            ctr = asvm.GetMovieImpl()->GetVisibleFrameRectInTwips().Center();
        argv[2].SetNumber(Render::TwipsToPixels(ctr.x));
        argv[3].SetNumber(Render::TwipsToPixels(ctr.y));

        if (asvm.ConstructInstance(pPerspectiveProjection, asvm.PerspectiveProjectionClass, 4, argv))
        {
            pPerspectiveProjection->pDispObj = pDispObj;
            if (bIsRoot)
                pPerspectiveProjection->SetFocalLength(pPerspectiveProjection->CalculateFocalLength(asvm.GetMovieImpl()->GetVisibleFrameRect().Width()));
        }
        result = pPerspectiveProjection;
    }
}

}} // namespace Instances::fl_geom

}}} // namespace Scaleform::GFx::AS3
}   // namespace f4m_1423d1770
#pragma pop_macro("SF_DEGTORAD")
#pragma pop_macro("SF_MATH_PI")

// @f4 0x1423d1d70
namespace f4m_1423d1d70 {
// src: PC_PDB_2019 0x1423d1d70 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, enumerator and parameter names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (function name): rounds to the nearest whole number, halves away from zero
    namespace Alg
    {
        template <class Number>
        inline int IRound(const Number value)
        {
            return (value > 0.0) ? (int)(value + 0.5) : (int)(value - 0.5);
        }
    }

    namespace Render
    {
        // src: PDB 1.10.155 (function name and parameter): 20 twips make a pixel; the float form multiplies
        template <class Amount>
        Amount TwipsToPixels(Amount x)
        {
            return Amount(x / Amount(20.));
        }

        template <>
        inline float TwipsToPixels(float x)
        {
            return x * 0.05f;
        }

        // src: PDB 1.10.155 (members)
        template <class Element>
        class Point
        {
        public:
            Point(Element px, Element py) : x(px), y(py) {}

            Element x;
            Element y;
        };

        template <class Element>
        class RectData;

        // src: PDB 1.10.155 (members). The float form starts on a 16-byte boundary, as the library declares it for its
        // SIMD builds.
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, TopLeft, Width, Height)
        template <class Element>
        class Rect : public RectData<Element>
        {
        public:
            Point<Element> TopLeft() const { return Point<Element>(this->x1, this->y1); }
            Element Width() const { return this->x2 - this->x1; }
            Element Height() const { return this->y2 - this->y1; }
        };

        template <class Element>
        class Matrix2x4;
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots 0, 2 and 61 with their names); the slots this function does not call are named
        // by their vtable offsets
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void unknown008();
            virtual const Render::Matrix2x4<float>& GetMatrix() const;
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& transform) const;
        };


        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            class WeakProxy;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= 0x8fbfffff;
                }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, constructor, destructor, operator=, Set, the conversion to a pointer,
            // AddRef, Release)
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* pointer = 0) : pObject(pointer) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& operator=(const SPtr& source) { return Set(source); }

                SPtr& Set(const SPtr& source)
                {
                    if (&source != this)
                    {
                        source.AddRef();
                        Release();
                        pObject = source.pObject;
                    }
                    return *this;
                }

                operator T*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                mutable T* pObject;
            };

            class Object;

            // src: PDB 1.10.155 (class, members, the kinds used here and the masks, constructors, destructor, SetNumber, SetKind,
            // Release and the helpers it calls): an ActionScript value; of its value union only the number is used here
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU() {}
                    VU(double number) : VNumber(number) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value() : Flags(kUndefined) {}
                ~Value() { Release(); }

                void SetNumber(double number)
                {
                    Release();
                    SetKind(kNumber);
                    value = number;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            ReleaseInternal();
                        }
                    }
                }

            private:
                void SetKind(KindType kind) { Flags = (Flags & ~kindMask) | static_cast<unsigned long>(kind); }

                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            class Class;

            class VM
            {
            };

            // src: PDB 1.10.155 (base, members, ConstructInstance, _constructInstance and their parameters): only the
            // rectangle class is used here
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv = 0)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                uint8_t unknown000[0x398];
                SPtr<Class> RectangleClass;

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, member, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

            private:
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (base)
            class Class : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base; size)
                    class Object : public AS3::Object
                    {
                    private:
                        uint8_t unknown030[0x10];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base)
                    class Rectangle : public fl::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, member, pixelBoundsGet)
                    class Transform : public fl::Object
                    {
                    public:
                        void pixelBoundsGet(SPtr<Rectangle>& result);

                    private:
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Transform.pixelBounds: the display object's bounds under its own matrix, as a
                    // new Rectangle in whole pixels (the corner, the width and the height, each rounded). Nothing
                    // without a display object.
                    void Transform::pixelBoundsGet(SPtr<Rectangle>& result)
                    {
                        if (pDispObj)
                        {
                            ASVM& machine = static_cast<ASVM&>(GetVM());
                            SPtr<Rectangle> prectangle;
                            Value argv[4];

                            Render::Rect<float> bounds = pDispObj->GetBounds(pDispObj->GetMatrix());

                            argv[0].SetNumber(Alg::IRound(Render::TwipsToPixels(bounds.TopLeft().x)));
                            argv[1].SetNumber(Alg::IRound(Render::TwipsToPixels(bounds.TopLeft().y)));
                            argv[2].SetNumber(Alg::IRound(Render::TwipsToPixels(bounds.Width())));
                            argv[3].SetNumber(Alg::IRound(Render::TwipsToPixels(bounds.Height())));

                            machine.ConstructInstance(prectangle, machine.RectangleClass, 4, argv);

                            result = prectangle;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423d1d70
