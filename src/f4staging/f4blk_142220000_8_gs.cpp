// src/f4staging/f4blk_142220000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x142228c00
namespace f4m_142228c00 {
// src: PC_PDB_2019 0x142228c00
// Scaleform/GFx/AS3/Obj/Events/AS3_Obj_Events_All.cpp: the stageX getter: the event's local point taken to stage
// space through the target display object's world matrix, in pixels (0 when the target is not a display object).

// Matrix2x4<float> identity rows ({1,0,0,0} and {0,1,0,0}).
extern const __m128 DAT_142c68f30;
extern const __m128 DAT_142c4c7e0;

namespace Scaleform
{
namespace Render
{
    // src: PC_PDB_2019 (Scaleform::Render::Point<float>)
    template <typename T>
    class Point
    {
    public:
        Point() { }
        Point(T x0, T y0) : x(x0), y(y0) { }

        T x;   // 00
        T y;   // 04
    };
    typedef Point<float> PointF;

    template <typename T>
    class Matrix2x4Data
    {
    public:
        __declspec(align(16)) T M[2][4];
    };

    // src: PC_PDB_2019 (Scaleform::Render::Matrix2x4<float>)
    template <typename T>
    class Matrix2x4 : public Matrix2x4Data<T>
    {
    public:
        Matrix2x4()
        {
            SetIdentity();
        }

        void SetIdentity()
        {
            _mm_store_ps(this->M[0], DAT_142c68f30);
            _mm_store_ps(this->M[1], DAT_142c4c7e0);
        }

        Point<T> Transform(const Point<T>& p) const
        {
            return Point<T>(this->M[0][0] * p.x + this->M[0][1] * p.y + this->M[0][3],
                            this->M[1][0] * p.x + this->M[1][1] * p.y + this->M[1][3]);
        }
    };
    typedef Matrix2x4<float> Matrix2F;

    inline float TwipsToPixels(float x) { return x * 0.05f; }
}

namespace GFx
{
    typedef Render::Matrix2F Matrix;

    class DisplayObjectBase
    {
    public:
        void GetWorldMatrix(Matrix* pmat) const;
    };

    class DisplayObject : public DisplayObjectBase
    {
    };

namespace AS3
{
    class Object;
    class VMAppDomain;

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Value, reduced)
    class Value
    {
    public:
        enum KindType
        {
            kUndefined = 0,
            kKindMask = 0x1f,
            kWeakRef = 0x200
        };

        Value(Object* v) : Flags(0), Bonus(0)
        {
            AssignUnsafe(v);
        }

        ~Value()
        {
            if (IsRefCounted())
                Release();
        }

        KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
        bool IsRefCounted() const { return GetKind() > 9; }
        bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

        void Release()
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }

        void AssignUnsafe(Object* v) throw();

        static void FUN_1420c6890(Value* v);   // ReleaseInternal

    private:
        void ReleaseWeakRef();

        unsigned int Flags;   // 00
        void* Bonus;          // 08
        void* value[2];       // 10
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::VM, reduced)
    class VM
    {
    public:
        VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }
        bool IsOfType(const Value& v, const char* type_name, VMAppDomain& appDomain);

        char pad000[0x1a0];
        VMAppDomain* CurrentDomain;   // 1a0
    };

    class Traits
    {
    public:
        VM& GetVM() const { return *pVM; }

        char pad00[0x80];
        VM* pVM;   // 80
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Object, reduced)
    class Object
    {
    public:
        VM& GetVM() const { return pTraits->GetVM(); }

        char pad00[0x28];
        Traits* pTraits;   // 28
    };

namespace Instances
{
namespace fl_display
{
    class DisplayObject : public Object
    {
    public:
        char pad30[0x60 - 0x30];
        GFx::DisplayObject* pDispObj;   // 60
    };
}

namespace fl_events
{
    class Event : public Object
    {
    public:
        char pad30[0x50 - 0x30];
        Object* Target;          // 50
        Object* CurrentTarget;   // 58
    };

    class MouseEvent : public Event
    {
    public:
        void stageXGet(double& result) throw();

        int Delta;           // 60
        Object* RelatedObj;  // 68
        double LocalX;       // 70
        double LocalY;       // 78
    };

    void MouseEvent::stageXGet(double& result) throw()
    {
        if (Target && GetVM().IsOfType(Value(Target), "flash.display.DisplayObject", GetVM().GetCurrentAppDomain()))
        {
            GFx::DisplayObject* pdispObj = static_cast<fl_display::DisplayObject*>(Target)->pDispObj;
            Matrix m;
            pdispObj->GetWorldMatrix(&m);
            result = Render::TwipsToPixels(m.Transform(Render::PointF((float)LocalX, (float)LocalY)).x);
        }
        else
        {
            result = 0;
        }
    }
}
}
}
}
}
}   // namespace f4m_142228c00

// @f4 0x142228d90
namespace f4m_142228d90 {
// src: PC_PDB_2019 0x142228d90
// Scaleform/GFx/AS3/Obj/Events/AS3_Obj_Events_All.cpp: the stageY getter: the event's local point taken to stage
// space through the target display object's world matrix, in pixels (0 when the target is not a display object).

// Matrix2x4<float> identity rows ({1,0,0,0} and {0,1,0,0}).
extern const __m128 DAT_142c68f30;
extern const __m128 DAT_142c4c7e0;

namespace Scaleform
{
namespace Render
{
    // src: PC_PDB_2019 (Scaleform::Render::Point<float>)
    template <typename T>
    class Point
    {
    public:
        Point() { }
        Point(T x0, T y0) : x(x0), y(y0) { }

        T x;   // 00
        T y;   // 04
    };
    typedef Point<float> PointF;

    template <typename T>
    class Matrix2x4Data
    {
    public:
        __declspec(align(16)) T M[2][4];
    };

    // src: PC_PDB_2019 (Scaleform::Render::Matrix2x4<float>)
    template <typename T>
    class Matrix2x4 : public Matrix2x4Data<T>
    {
    public:
        Matrix2x4()
        {
            SetIdentity();
        }

        void SetIdentity()
        {
            _mm_store_ps(this->M[0], DAT_142c68f30);
            _mm_store_ps(this->M[1], DAT_142c4c7e0);
        }

        Point<T> Transform(const Point<T>& p) const
        {
            return Point<T>(this->M[0][0] * p.x + this->M[0][1] * p.y + this->M[0][3],
                            this->M[1][0] * p.x + this->M[1][1] * p.y + this->M[1][3]);
        }
    };
    typedef Matrix2x4<float> Matrix2F;

    inline float TwipsToPixels(float x) { return x * 0.05f; }
}

namespace GFx
{
    typedef Render::Matrix2F Matrix;

    class DisplayObjectBase
    {
    public:
        void GetWorldMatrix(Matrix* pmat) const;
    };

    class DisplayObject : public DisplayObjectBase
    {
    };

namespace AS3
{
    class Object;
    class VMAppDomain;

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Value, reduced)
    class Value
    {
    public:
        enum KindType
        {
            kUndefined = 0,
            kKindMask = 0x1f,
            kWeakRef = 0x200
        };

        Value(Object* v) : Flags(0), Bonus(0)
        {
            AssignUnsafe(v);
        }

        ~Value()
        {
            if (IsRefCounted())
                Release();
        }

        KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
        bool IsRefCounted() const { return GetKind() > 9; }
        bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

        void Release()
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }

        void AssignUnsafe(Object* v) throw();

        static void FUN_1420c6890(Value* v);   // ReleaseInternal

    private:
        void ReleaseWeakRef();

        unsigned int Flags;   // 00
        void* Bonus;          // 08
        void* value[2];       // 10
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::VM, reduced)
    class VM
    {
    public:
        VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }
        bool IsOfType(const Value& v, const char* type_name, VMAppDomain& appDomain);

        char pad000[0x1a0];
        VMAppDomain* CurrentDomain;   // 1a0
    };

    class Traits
    {
    public:
        VM& GetVM() const { return *pVM; }

        char pad00[0x80];
        VM* pVM;   // 80
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Object, reduced)
    class Object
    {
    public:
        VM& GetVM() const { return pTraits->GetVM(); }

        char pad00[0x28];
        Traits* pTraits;   // 28
    };

namespace Instances
{
namespace fl_display
{
    class DisplayObject : public Object
    {
    public:
        char pad30[0x60 - 0x30];
        GFx::DisplayObject* pDispObj;   // 60
    };
}

namespace fl_events
{
    class Event : public Object
    {
    public:
        char pad30[0x50 - 0x30];
        Object* Target;          // 50
        Object* CurrentTarget;   // 58
    };

    class MouseEvent : public Event
    {
    public:
        void stageYGet(double& result) throw();

        int Delta;           // 60
        Object* RelatedObj;  // 68
        double LocalX;       // 70
        double LocalY;       // 78
    };

    void MouseEvent::stageYGet(double& result) throw()
    {
        if (Target && GetVM().IsOfType(Value(Target), "flash.display.DisplayObject", GetVM().GetCurrentAppDomain()))
        {
            GFx::DisplayObject* pdispObj = static_cast<fl_display::DisplayObject*>(Target)->pDispObj;
            Matrix m;
            pdispObj->GetWorldMatrix(&m);
            Render::PointF p = m.Transform(Render::PointF((float)LocalX, (float)LocalY));
            result = Render::TwipsToPixels(p.y);
        }
        else
        {
            result = 0;
        }
    }
}
}
}
}
}
}   // namespace f4m_142228d90
