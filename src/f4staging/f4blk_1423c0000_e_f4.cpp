// src/f4staging/f4blk_1423c0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1423ce2b0
namespace f4m_1423ce2b0 {
// src: PC_PDB_2019 0x1423ce2b0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, enumerator and parameter names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (member, constructor, Append): a colour transform, the multiplying row first, then the
        // adding row. The rows start on a 16-byte boundary, as the library declares them for its SIMD builds.
        class Cxform
        {
        public:
            Cxform();

            void Append(const Cxform& c);

            __declspec(align(16)) float M[2][4];
        };
    }

    namespace GFx
    {
        class InteractiveObject;

        // src: PDB 1.10.155 (member, GetCxform, GetParent): only the parent link is used here
        class DisplayObjectBase
        {
        public:
            const Render::Cxform& GetCxform() const;
            InteractiveObject* GetParent() const { return pParent; }

        private:
            uint8_t unknown000[0x38];
            InteractiveObject* pParent;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (base)
        class InteractiveObject : public DisplayObject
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
            // colour transform class is used here
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv = 0)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                uint8_t unknown000[0x300];
                SPtr<Class> ColorTransformClass;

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
                    class ColorTransform : public fl::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, member, concatenatedColorTransformGet)
                    class Transform : public fl::Object
                    {
                    public:
                        void concatenatedColorTransformGet(SPtr<ColorTransform>& result);

                    private:
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Transform.concatenatedColorTransform: the colour transforms of the display object
                    // and of every parent above it, combined, as a new ColorTransform. Its offsets are scaled from
                    // 0..1 to 0..255.
                    void Transform::concatenatedColorTransformGet(SPtr<ColorTransform>& result)
                    {
                        SPtr<ColorTransform> pcolorTransform;
                        Render::Cxform cform;
                        Value argv[8];

                        ASVM& machine = static_cast<ASVM&>(GetVM());
                        DisplayObject* object = pDispObj;

                        while (object)
                        {
                            cform.Append(object->GetCxform());
                            object = object->GetParent();
                        }

                        argv[0].SetNumber(cform.M[0][0]);
                        argv[1].SetNumber(cform.M[0][1]);
                        argv[2].SetNumber(cform.M[0][2]);
                        argv[3].SetNumber(cform.M[0][3]);
                        argv[4].SetNumber(cform.M[1][0] * 255);
                        argv[5].SetNumber(cform.M[1][1] * 255);
                        argv[6].SetNumber(cform.M[1][2] * 255);
                        argv[7].SetNumber(cform.M[1][3] * 255);

                        machine.ConstructInstance(pcolorTransform, machine.ColorTransformClass, 8, argv);

                        result = pcolorTransform;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423ce2b0

// @f4 0x1423ce6f0
namespace f4m_1423ce6f0 {
extern void FUN_1420c6890(void*);
extern void FUN_1420c6b30(void*);
extern void FUN_1420c6790(void*);
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
    unsigned Flags;
    void *Bonus;
    union NumberData { double number; void* objectAndClosure[2]; } data;
    void release() {
        if (static_cast<int>(Flags & 31) > 9) {
            if (static_cast<unsigned char>(Flags >> 9) & 1)
                FUN_1420c6b30(this);
            else
                FUN_1420c6890(this);
        }
    }
public:
    Value() : Flags(0), Bonus(0) {}
    ~Value() { release(); }
    void setNumber(const double& n) {
        release();
        NumberData value;
        value.number = n;
        Flags = (Flags & ~31u) | 4;
        data = value;
    }
};
class Object {
public:
    char gcState[32];
    unsigned RefCount;
    void addRef() { ++RefCount; RefCount &= 0x8fbfffff; }
    void release() {
        if (RefCount & 0x3fffff) {
            --RefCount;
            FUN_1420c6790(this);
        }
    }
};
template<class T> class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
    void release() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject)-1);
            else
                pObject->release();
        }
    }
    ~SPtr() { release(); }
    void assign(const SPtr& rhs) {
        if (&rhs != this) {
            if (rhs.pObject) rhs.pObject->addRef();
            release();
            pObject = rhs.pObject;
        }
    }
};
extern bool FUN_1420dbef0(void*, void*, void*,unsigned,const void*);
class ASVM {
public:
    char vmState[744];
    Object *matrixClass;
};
struct Traits { char state[128]; ASVM* pVM; };
struct __declspec(align(16)) Matrix2F {
    float M[2][4];
    Matrix2F() {
        extern const __m128 DAT_142c68f30, DAT_142c4c7e0;
        _mm_store_ps(M[0], DAT_142c68f30);
        _mm_store_ps(M[1], DAT_142c4c7e0);
    }
};
extern void *FUN_1421ad690(Matrix2F *, const Matrix2F &);
class DisplayObject {
public:
    virtual ~DisplayObject();
    virtual void reserved();
    virtual const Matrix2F& getMatrix() const;
    char displayState[0x30];
    DisplayObject *pParent;
};
namespace Instances { namespace fl_geom {
class Matrix : public Object {};
class Transform {
    char objectState[40];
    Traits* pTraits;
    char transformState[16];
    DisplayObject* pDispObj;
public:
    void concatenatedMatrixGet(SPtr<Matrix>& result);
};
// src: PC_PDB_2019 0x1423ce6f0
void Transform::concatenatedMatrixGet(SPtr<Matrix>& result) {
    SPtr<Matrix> pmatrix;
    Matrix2F gmatrix;
    Value argv[6];
    ASVM *vm = pTraits->pVM;
    for (DisplayObject *object = pDispObj; object; object = object->pParent)
        FUN_1421ad690(&gmatrix, object->getMatrix());
    argv[0].setNumber(gmatrix.M[0][0]);
    argv[1].setNumber(gmatrix.M[1][0]);
    argv[2].setNumber(gmatrix.M[0][1]);
    argv[3].setNumber(gmatrix.M[1][1]);
    argv[4].setNumber(gmatrix.M[0][3] * 0.05f);
    argv[5].setNumber(gmatrix.M[1][3] * 0.05f);
    FUN_1420dbef0(vm,&pmatrix,vm->matrixClass,6,argv);
    result.assign(pmatrix);
}
} } } } }
}   // namespace f4m_1423ce6f0
