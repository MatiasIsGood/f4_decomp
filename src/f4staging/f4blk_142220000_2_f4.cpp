// src/f4staging/f4blk_142220000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x142222370
namespace f4m_142222370 {
extern const __m128 DAT_142c68f30, DAT_142c4c7e0;
extern void FUN_1420c6890(void *);

namespace Scaleform {
namespace Render {
template <class T> struct Point {
  T x, y;
  Point() {}
  Point(T x_, T y_) : x(x_), y(y_) {}
};
template <class T> struct Matrix2x4Data {
  T M[2][4];
};
template <class T>
class __declspec(align(16)) Matrix2x4 : public Matrix2x4Data<T> {
public:
  enum NoInit { NoInitValue };
  Matrix2x4(NoInit) {}
  Matrix2x4() {
    _mm_store_ps(M[0], DAT_142c68f30);
    _mm_store_ps(M[1], DAT_142c4c7e0);
  }
  Matrix2x4(const Matrix2x4 &other) {
    M[0][0] = other.M[0][0];
    M[0][1] = other.M[0][1];
    M[0][2] = other.M[0][2];
    M[0][3] = other.M[0][3];
    M[1][0] = other.M[1][0];
    M[1][1] = other.M[1][1];
    M[1][2] = other.M[1][2];
    M[1][3] = other.M[1][3];
  }
  void SetInverse(const Matrix2x4 &s) {
    T det = s.M[0][0] * s.M[1][1] - s.M[0][1] * s.M[1][0];
    if (det == 0) {
      M[0][0] = M[1][1] = 1;
      M[0][1] = M[0][2] = M[0][3] = M[1][0] = M[1][2] = M[1][3] = 0;
      M[0][3] = -s.M[0][3];
      M[1][3] = -s.M[1][3];
    } else {
      T r = T(1) / det;
      M[0][0] = s.M[1][1] * r;
      M[1][1] = s.M[0][0] * r;
      M[0][1] = -(s.M[0][1] * r);
      M[1][0] = -(s.M[1][0] * r);
      M[0][3] = -(M[0][0] * s.M[0][3] + M[0][1] * s.M[1][3]);
      M[1][3] = -(M[1][0] * s.M[0][3] + M[1][1] * s.M[1][3]);
    }
  }
  Point<T> Transform(const Point<T> &p) const {
    Point<T> out(p);
    out.y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
    out.x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
    return out;
  }
  Matrix2x4 GetInverse() const {
    Matrix2x4 inv(*this);
    Matrix2x4 src(inv);
    inv.SetInverse(src);
    return inv;
  }
  Point<T> TransformByInverse(const Point<T> &p) const {
    Matrix2x4 inv = GetInverse();
    return inv.Transform(p);
  }
};
} // namespace Render
namespace GFx {
class DisplayObjectBase {
public:
  Render::Matrix2x4<float> World() const {
    Render::Matrix2x4<float> result;
    GetWorldMatrix(&result);
    return result;
  }
  void GetWorldMatrix(Render::Matrix2x4<float> *) const;
};
namespace AS3 {
class Object;
class Value {
  unsigned Flags;
  void *Bonus;
  void *V[2];
  void ReleaseWeakRef();

public:
  void AssignUnsafe(Object *);
  Value(Object *obj) : Flags(0), Bonus(0) { AssignUnsafe(obj); }
  ~Value() {
    if (int(Flags & 31) > 9) {
      if (static_cast<unsigned char>(Flags >> 9) & 1)
        ReleaseWeakRef();
      else
        FUN_1420c6890(this);
    }
  }
};
class VMAppDomain;
class VM {
public:
  char state[416];
  VMAppDomain *CurrentDomain;
  VMAppDomain *current() const { return CurrentDomain; }
  bool IsOfType(const Value &, const char *, VMAppDomain &);
};
struct Traits {
  char traitData[128];
  VM *pVM;
};
class Object {
public:
  char objectData[40];
  Traits *pTraits;
  Traits &GetTraits() const { return *pTraits; }
  VM &GetVM() const { return *GetTraits().pVM; }
};
namespace Instances {
namespace fl_display {
class DisplayObject : public Object {
public:
  char displayState[48];
  GFx::DisplayObjectBase *pDispObj;
};
} // namespace fl_display
namespace fl_events {
class Event : public Object {
public:
  char eventState[32];
  Object *Target;
  Object *GetTarget() const { return Target; }
  char phaseState[8];
};
class GestureEvent : public Event {
  bool AltKey, CtrlKey, ShiftKey, CommandKey, ControlKey;

public:
  void InitLocalCoords();

private:
  double LocalX, LocalY, StageX, StageY;
  int Phase;
  bool LocalInitialized;
};
} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
using namespace Scaleform;
using namespace GFx::AS3;
using namespace Instances;
// src: PC_PDB_2019 0x142222370
void fl_events::GestureEvent::InitLocalCoords() {
  if (this->LocalInitialized)
    return;
  if (this->Target &&
      GetVM().IsOfType(Value(this->Target), "flash.display.DisplayObject",
                       *GetVM().current())) {
    Render::Matrix2x4<float> m(Render::Matrix2x4<float>::NoInitValue);
    m = static_cast<fl_display::DisplayObject *>(this->Target)
            ->pDispObj->World();
    float x = float(StageX);
    float y = float(StageY);
    Render::Point<float> stage;
    stage.x = x;
    stage.y = y;
    Render::Point<float> local = m.TransformByInverse(stage);
    this->LocalX = local.x;
    this->LocalY = local.y;
  } else {
    this->LocalX = this->LocalY = 0;
  }
  this->LocalInitialized = true;
}
}   // namespace f4m_142222370

// @f4 0x1422225d0
namespace f4m_1422225d0 {
// src: PC_PDB_2019 0x1422225d0 (function name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y, the constructor, SetPoint)
        template <class T>
        class Point
        {
        public:
            Point(T x2, T y2) { SetPoint(x2, y2); }
            Point(const Point& pt) { SetPoint(pt); }

            void SetPoint(T x2, T y2)
            {
                x = x2;
                y = y2;
            }
            void SetPoint(const Point& pt) { SetPoint(pt.x, pt.y); }

            const Point& operator=(const Point& pt)
            {
                SetPoint(pt);
                return *this;
            }

            T x;
            T y;
        };

        typedef Point<float> PointF;

        // src: PDB 1.10.155 (class template Matrix2x4, its data base, the constructors, SetMatrix, SetIdentity, SetInverse, Invert,
        // Transform, TransformByInverse)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            Matrix2x4() { SetIdentity(); }
            Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

            const Matrix2x4& operator=(const Matrix2x4& m)
            {
                SetMatrix(m);
                return *this;
            }

            void SetMatrix(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
            }

            void SetIdentity()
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

            void SetInverse(const Matrix2x4& m);

            Matrix2x4& Invert()
            {
                SetInverse(Matrix2x4(*this));
                return *this;
            }

            void Transform(Point<T>* result, const Point<T>& p) const
            {
                result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
                result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
            }

            void TransformByInverse(Point<T>* result, const Point<T>& p) const { Matrix2x4(*this).Invert().Transform(result, p); }

            Point<T> TransformByInverse(const Point<T>& p) const
            {
                Point<T> pt(0, 0);
                TransformByInverse(&pt, p);
                return pt;
            }
        };

        typedef Matrix2x4<float> Matrix2F;

        // src: PC_PDB_2019 0x1420cfec0 (function name, parameter name)
        // written after the Scaleform GFx 4.3 source: the inverse of the 2x2 part by the determinant (when the determinant is
        // exactly zero the result is the identity), and the translation carried back through it, negated
        // @f4-second-body 0x1420cfec0
        template <>
        void Matrix2x4<float>::SetInverse(const Matrix2x4& m)
        {
            float det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
            if (det == 0.0f)
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
                M[0][3] = -m.M[0][3];
                M[1][3] = -m.M[1][3];
                return;
            }

            float invdet = 1.0f / det;
            M[0][0] = m.M[1][1] * invdet;
            M[1][1] = m.M[0][0] * invdet;
            M[0][1] = -m.M[0][1] * invdet;
            M[1][0] = -m.M[1][0] * invdet;
            M[0][3] = -(m.M[0][3] * M[0][0] + m.M[1][3] * M[0][1]);
            M[1][3] = -(m.M[1][3] * M[1][1] + m.M[0][3] * M[1][0]);
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (class, the world matrix of a display object)
        class DisplayObjectBase
        {
        public:
            void GetWorldMatrix(Render::Matrix2x4<float>* pmat) const;

            Render::Matrix2F GetWorldMatrix() const
            {
                Render::Matrix2F m;
                GetWorldMatrix(&m);
                return m;
            }
        };

        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VMAppDomain;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots); the collector links before the count are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, GetPtr, the pointer access, the conversion to the pointer)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }
                T* operator->() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors from nothing and from an object, the destructor,
            // the kind enumerators, GetKind, the weak-reference and kind helpers, Release, ReleaseInternal, ReleaseWeakRef, AssignUnsafe)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9
                };

                Value() : Flags(0), Bonus() {}
                Value(Object* pobj) : Flags(0), Bonus()
                {
                    AssignUnsafe(pobj);
                }
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                void AssignUnsafe(Object* pobj);

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}
                    void* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}

                    double VNumber;
                    VStruct VS;
                };

                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();
                void ReleaseWeakRef();

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, IsOfType with a class name, GetCurrentAppDomain); the members before the current domain
            // are one gap, those after it another
            class VM
            {
            public:
                bool IsOfType(const Value& v, const char* className, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain.GetPtr(); }

            private:
                unsigned char unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
                unsigned char unknown1a8[0x128];
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM); the dynamic attributes and the user data pointer are one gap
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;

            private:
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, member pDispObj); the members before the display object are one gap
                    class DisplayObject : public fl::Object
                    {
                    public:
                        unsigned char unknown040[0x20];
                        GFx::DisplayObjectBase* pDispObj;
                        unsigned char unknown068[8];
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, member Target); the members before it are one gap
                    class Event : public fl::Object
                    {
                    public:
                        unsigned char unknown040[0x10];
                        SPtr<fl::Object> Target;
                        unsigned char unknown058[0x38];
                    };

                    // src: PDB 1.10.155 (class, base)
                    class GestureEvent : public Event
                    {
                    };

                    // src: PDB 1.10.155 (class, base, members TapLocalX, TapLocalY, TapStageX, TapStageY, LocalInitialized, TapStageSet,
                    // InitLocalCoords)
                    class PressAndTapGestureEvent : public GestureEvent
                    {
                    protected:
                        void InitLocalCoords();

                    private:
                        double TapLocalX;
                        double TapLocalY;
                        double TapStageX;
                        double TapStageY;
                        bool LocalInitialized;
                        bool TapStageSet;
                    };

                    // written after the Scaleform GFx 4.3 source: once only; when the stage position was set and the target is a
                    // display object, the stage position is carried back through the inverse of the target's world matrix to the
                    // target's own coordinates, otherwise both local coordinates are zero
                    void PressAndTapGestureEvent::InitLocalCoords()
                    {
                        if (!LocalInitialized)
                        {
                            if (TapStageSet && Target.GetPtr() && GetVM().IsOfType(Value(Target.GetPtr()), "flash.display.DisplayObject", GetVM().GetCurrentAppDomain()))
                            {
                                fl_display::DisplayObject* dobj = static_cast<fl_display::DisplayObject*>(Target.GetPtr());
                                Render::Matrix2F m = dobj->pDispObj->GetWorldMatrix();

                                Render::PointF p(static_cast<float>(TapStageX), static_cast<float>(TapStageY));
                                p = m.TransformByInverse(p);
                                TapLocalX = p.x;
                                TapLocalY = p.y;
                            }
                            else
                            {
                                TapLocalX = TapLocalY = 0;
                            }
                            LocalInitialized = true;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422225d0

// @f4 0x142222850
namespace f4m_142222850 {
// src: PC_PDB_2019 0x142222850 (function name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y, the constructor, SetPoint)
        template <class T>
        class Point
        {
        public:
            Point(T x2, T y2) { SetPoint(x2, y2); }
            Point(const Point& pt) { SetPoint(pt); }

            void SetPoint(T x2, T y2)
            {
                x = x2;
                y = y2;
            }
            void SetPoint(const Point& pt) { SetPoint(pt.x, pt.y); }

            const Point& operator=(const Point& pt)
            {
                SetPoint(pt);
                return *this;
            }

            T x;
            T y;
        };

        typedef Point<float> PointF;

        // src: PDB 1.10.155 (class template Matrix2x4, its data base, the constructors, SetMatrix, SetIdentity, SetInverse, Invert,
        // Transform, TransformByInverse)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            Matrix2x4() { SetIdentity(); }
            Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

            const Matrix2x4& operator=(const Matrix2x4& m)
            {
                SetMatrix(m);
                return *this;
            }

            void SetMatrix(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
            }

            void SetIdentity()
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

            void SetInverse(const Matrix2x4& m);

            Matrix2x4& Invert()
            {
                SetInverse(Matrix2x4(*this));
                return *this;
            }

            void Transform(Point<T>* result, const Point<T>& p) const
            {
                result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
                result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
            }

            void TransformByInverse(Point<T>* result, const Point<T>& p) const { Matrix2x4(*this).Invert().Transform(result, p); }

            Point<T> TransformByInverse(const Point<T>& p) const
            {
                Point<T> pt(0, 0);
                TransformByInverse(&pt, p);
                return pt;
            }
        };

        typedef Matrix2x4<float> Matrix2F;

        // src: PC_PDB_2019 0x1420cfec0 (function name, parameter name)
        // written after the Scaleform GFx 4.3 source: the inverse of the 2x2 part by the determinant (when the determinant is
        // exactly zero the result is the identity), and the translation carried back through it, negated
        // @f4-second-body 0x1420cfec0
        template <>
        void Matrix2x4<float>::SetInverse(const Matrix2x4& m)
        {
            float det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
            if (det == 0.0f)
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
                M[0][3] = -m.M[0][3];
                M[1][3] = -m.M[1][3];
                return;
            }

            float invdet = 1.0f / det;
            M[0][0] = m.M[1][1] * invdet;
            M[1][1] = m.M[0][0] * invdet;
            M[0][1] = -m.M[0][1] * invdet;
            M[1][0] = -m.M[1][0] * invdet;
            M[0][3] = -(m.M[0][3] * M[0][0] + m.M[1][3] * M[0][1]);
            M[1][3] = -(m.M[1][3] * M[1][1] + m.M[0][3] * M[1][0]);
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (class, the world matrix of a display object)
        class InteractiveObject;

        class DisplayObjectBase
        {
        public:
            void GetWorldMatrix(Render::Matrix2x4<float>* pmat) const;
            InteractiveObject* GetParent() const { return pParent; }

            Render::Matrix2F GetWorldMatrix() const
            {
                Render::Matrix2F m;
                GetWorldMatrix(&m);
                return m;
            }

        private:
            unsigned char unknown000[0x38];
            InteractiveObject* pParent;
        };

        // src: PDB 1.10.155 (class, base)
        class InteractiveObject : public DisplayObjectBase
        {
        };

        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VMAppDomain;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots); the collector links before the count are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, GetPtr, the pointer access, the conversion to the pointer)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }
                T* operator->() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors from nothing and from an object, the destructor,
            // the kind enumerators, GetKind, the weak-reference and kind helpers, Release, ReleaseInternal, ReleaseWeakRef, AssignUnsafe)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9
                };

                Value() : Flags(0), Bonus() {}
                Value(Object* pobj) : Flags(0), Bonus()
                {
                    AssignUnsafe(pobj);
                }
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                void AssignUnsafe(Object* pobj);

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}
                    void* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}

                    double VNumber;
                    VStruct VS;
                };

                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();
                void ReleaseWeakRef();

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, IsOfType with a class name, GetCurrentAppDomain); the members before the current domain
            // are one gap, those after it another
            class VM
            {
            public:
                bool IsOfType(const Value& v, const char* className, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain.GetPtr(); }

            private:
                unsigned char unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
                unsigned char unknown1a8[0x128];
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM); the dynamic attributes and the user data pointer are one gap
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;

            private:
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, member pDispObj); the members before the display object are one gap
                    class DisplayObject : public fl::Object
                    {
                    public:
                        unsigned char unknown040[0x20];
                        GFx::DisplayObjectBase* pDispObj;
                        unsigned char unknown068[8];
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, member Target); the members around it are gaps
                    class Event : public fl::Object
                    {
                    public:
                        unsigned char unknown040[0x10];
                        SPtr<fl::Object> Target;
                        unsigned char unknown058[0x18];
                    };

                    // src: PDB 1.10.155 (class, base, members LocalX, LocalY, SizeX, SizeY, StageX, StageY, LocalInitialized, InitLocalCoords)
                    class TouchEvent : public Event
                    {
                    protected:
                        void InitLocalCoords();

                    private:
                        double LocalX;
                        double LocalY;
                        double SizeX;
                        double SizeY;
                        double StageX;
                        double StageY;
                        unsigned char unknown0a0[0xd];
                        bool LocalInitialized;
                    };

                    // written after the Scaleform GFx 4.3 source: once only; when the target is a display object, the stage position
                    // and the contact size are carried back through the inverse of the target's world matrix into the target's own
                    // coordinates (the position into the local coordinates, the size over itself), otherwise all four are zero
                    void TouchEvent::InitLocalCoords()
                    {
                        if (!LocalInitialized)
                        {
                            if (Target.GetPtr() && GetVM().IsOfType(Value(Target.GetPtr()), "flash.display.DisplayObject", GetVM().GetCurrentAppDomain()))
                            {
                                fl_display::DisplayObject* dobj = static_cast<fl_display::DisplayObject*>(Target.GetPtr());
                                Render::Matrix2F m = dobj->pDispObj->GetWorldMatrix();

                                Render::PointF p(static_cast<float>(StageX), static_cast<float>(StageY));
                                p = m.TransformByInverse(p);
                                LocalX = p.x;
                                LocalY = p.y;

                                Render::PointF p1(static_cast<float>(SizeX), static_cast<float>(SizeY));
                                p1 = m.TransformByInverse(p1);
                                SizeX = p1.x;
                                SizeY = p1.y;
                            }
                            else
                            {
                                LocalX = LocalY = SizeX = SizeY = 0;
                            }
                            LocalInitialized = true;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142222850

// @f4 0x142222c50
namespace f4m_142222c50 {
// src: PC_PDB_2019 0x142222c50 (function name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y, the constructor, SetPoint)
        template <class T>
        class Point
        {
        public:
            Point(T x2, T y2) { SetPoint(x2, y2); }
            Point(const Point& pt) { SetPoint(pt); }

            void SetPoint(T x2, T y2)
            {
                x = x2;
                y = y2;
            }
            void SetPoint(const Point& pt) { SetPoint(pt.x, pt.y); }

            const Point& operator=(const Point& pt)
            {
                SetPoint(pt);
                return *this;
            }

            T x;
            T y;
        };

        typedef Point<float> PointF;

        // src: PDB 1.10.155 (class template Matrix2x4, its data base, the constructors, SetMatrix, SetIdentity, SetInverse, Invert,
        // Transform, TransformByInverse)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            Matrix2x4() { SetIdentity(); }
            Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

            const Matrix2x4& operator=(const Matrix2x4& m)
            {
                SetMatrix(m);
                return *this;
            }

            void SetMatrix(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
            }

            void SetIdentity()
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

            void SetInverse(const Matrix2x4& m);

            Matrix2x4& Invert()
            {
                SetInverse(Matrix2x4(*this));
                return *this;
            }

            void Transform(Point<T>* result, const Point<T>& p) const
            {
                result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
                result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
            }

            void TransformByInverse(Point<T>* result, const Point<T>& p) const { Matrix2x4(*this).Invert().Transform(result, p); }

            Point<T> TransformByInverse(const Point<T>& p) const
            {
                Point<T> pt(0, 0);
                TransformByInverse(&pt, p);
                return pt;
            }
        };

        typedef Matrix2x4<float> Matrix2F;

        // src: PC_PDB_2019 0x1420cfec0 (function name, parameter name)
        // written after the Scaleform GFx 4.3 source: the inverse of the 2x2 part by the determinant (when the determinant is
        // exactly zero the result is the identity), and the translation carried back through it, negated
        // @f4-second-body 0x1420cfec0
        template <>
        void Matrix2x4<float>::SetInverse(const Matrix2x4& m)
        {
            float det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
            if (det == 0.0f)
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
                M[0][3] = -m.M[0][3];
                M[1][3] = -m.M[1][3];
                return;
            }

            float invdet = 1.0f / det;
            M[0][0] = m.M[1][1] * invdet;
            M[1][1] = m.M[0][0] * invdet;
            M[0][1] = -m.M[0][1] * invdet;
            M[1][0] = -m.M[1][0] * invdet;
            M[0][3] = -(m.M[0][3] * M[0][0] + m.M[1][3] * M[0][1]);
            M[1][3] = -(m.M[1][3] * M[1][1] + m.M[0][3] * M[1][0]);
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (class, the world matrix of a display object)
        class InteractiveObject;

        class DisplayObjectBase
        {
        public:
            void GetWorldMatrix(Render::Matrix2x4<float>* pmat) const;
            InteractiveObject* GetParent() const { return pParent; }

            Render::Matrix2F GetWorldMatrix() const
            {
                Render::Matrix2F m;
                GetWorldMatrix(&m);
                return m;
            }

        private:
            unsigned char unknown000[0x38];
            InteractiveObject* pParent;
        };

        // src: PDB 1.10.155 (class, base)
        class InteractiveObject : public DisplayObjectBase
        {
        };

        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VMAppDomain;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots); the collector links before the count are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, GetPtr, the pointer access, the conversion to the pointer)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }
                T* operator->() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors from nothing and from an object, the destructor,
            // the kind enumerators, GetKind, the weak-reference and kind helpers, Release, ReleaseInternal, ReleaseWeakRef, AssignUnsafe)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9
                };

                Value() : Flags(0), Bonus() {}
                Value(Object* pobj) : Flags(0), Bonus()
                {
                    AssignUnsafe(pobj);
                }
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                void AssignUnsafe(Object* pobj);

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}
                    void* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}

                    double VNumber;
                    VStruct VS;
                };

                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();
                void ReleaseWeakRef();

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, IsOfType with a class name, GetCurrentAppDomain); the members before the current domain
            // are one gap, those after it another
            class VM
            {
            public:
                bool IsOfType(const Value& v, const char* className, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain.GetPtr(); }

            private:
                unsigned char unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
                unsigned char unknown1a8[0x128];
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM); the dynamic attributes and the user data pointer are one gap
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;

            private:
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, member pDispObj); the members before the display object are one gap
                    class DisplayObject : public fl::Object
                    {
                    public:
                        unsigned char unknown040[0x20];
                        GFx::DisplayObjectBase* pDispObj;
                        unsigned char unknown068[8];
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, member Target); the members around it are gaps
                    class Event : public fl::Object
                    {
                    public:
                        unsigned char unknown040[0x10];
                        SPtr<fl::Object> Target;
                        unsigned char unknown058[0x18];
                    };

                    // src: PDB 1.10.155 (class, base, members StageX and StageY)
                    class GestureEvent : public Event
                    {
                    protected:
                        unsigned char unknown070[8];
                        double StageX;
                        double StageY;
                    };

                    // src: PDB 1.10.155 (class, base, members OffsetX, OffsetY, LocalOffsetX, LocalOffsetY, LocalInitialized,
                    // InitLocalCoords)
                    class TransformGestureEvent : public GestureEvent
                    {
                    protected:
                        void InitLocalCoords();

                    private:
                        unsigned char unknown088[8];
                        double OffsetX;
                        double OffsetY;
                        double LocalOffsetX;
                        double LocalOffsetY;
                        unsigned char unknown0b0[0x18];
                        bool LocalInitialized;
                    };

                    // written after the Scaleform GFx 4.3 source: once only; when the target is a display object, the stage position
                    // and the stage position moved by the gesture's offset are each carried back through the inverse of the
                    // parent's world matrix (the identity when there is no parent), and the local offset is their difference;
                    // otherwise the local offset is zero
                    void TransformGestureEvent::InitLocalCoords()
                    {
                        if (!LocalInitialized)
                        {
                            if (Target.GetPtr() && GetVM().IsOfType(Value(Target.GetPtr()), "flash.display.DisplayObject", GetVM().GetCurrentAppDomain()))
                            {
                                fl_display::DisplayObject* dobj = static_cast<fl_display::DisplayObject*>(Target.GetPtr());
                                Render::Matrix2F m;
                                if (dobj->pDispObj->GetParent())
                                    m = dobj->pDispObj->GetParent()->GetWorldMatrix();

                                Render::PointF p(static_cast<float>(StageX), static_cast<float>(StageY));
                                p = m.TransformByInverse(p);
                                Render::PointF p1(static_cast<float>(StageX + OffsetX), static_cast<float>(StageY + OffsetY));
                                p1 = m.TransformByInverse(p1);

                                LocalOffsetX = p1.x - p.x;
                                LocalOffsetY = p1.y - p.y;
                            }
                            else
                            {
                                LocalOffsetX = LocalOffsetY = 0;
                            }
                            LocalInitialized = true;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142222c50
