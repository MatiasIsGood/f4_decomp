// src/f4staging/f4blk_1423c0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423cd540
namespace f4m_1423cd540 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
extern "C" void FUN_1420c6890(Value* value);

class Value {
    enum KindType {
        kUndefined = 0,
        kNumber = 4,
        kLastPrimitive = 9,
        KindMask = 0x1f,
        WeakRefShift = 9
    };
    union Payload {
        double Number;
        struct {
            void* First;
            void* Second;
        } Closure;
        Payload() {}
        explicit Payload(double number) : Number(number) {}
    };
    unsigned Flags;
    void* pWeakProxy;
    Payload Data;

    void ReleaseWeakRef();
    void ReleaseRef()
    {
        const unsigned flags = Flags;
        if (static_cast<KindType>(flags & KindMask) > kLastPrimitive) {
            const unsigned char refFlags = static_cast<unsigned char>(flags >> WeakRefShift);
            if (refFlags & 1)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

public:
    Value() : Flags(kUndefined), pWeakProxy(nullptr) {}
    ~Value() { ReleaseRef(); }
    void SetNumber(double number)
    {
        ReleaseRef();
        Flags &= ~KindMask;
        Flags |= kNumber;
        Data = Payload(number);
    }
};

class Object;
template <class T> class SPtr {
    T* pObject;
};
class CheckResult {
    bool Result;

public:
    ~CheckResult() {}
};
class VM {
    CheckResult constructBuiltinObject(SPtr<Object>& result, const char* name, unsigned argc, const Value* argv);

public:
    template <class T> CheckResult ConstructBuiltinObject(SPtr<T>& result, const char* name, unsigned argc, const Value* argv)
    {
        return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(result), name, argc, argv);
    }
};

namespace InstanceTraits {
class Traits {
    char unidentifiedTraits[0x80];
    VM* pVM;

public:
    VM& GetVM() const { return *pVM; }
};
}

namespace Instances {
namespace fl_geom {
class Matrix3D {
    char unidentifiedObjectPrefix[0x28];
    InstanceTraits::Traits* pTraits;
    char unidentifiedObjectSuffix[0x10];
    double Matrix[16];

public:
    void clone(SPtr<Matrix3D>& result);
};

// src: PC_PDB_2019 0x1423cd540
void Matrix3D::clone(SPtr<Matrix3D>& result)
{
    Value args[16];
    for (unsigned i = 0; i < 16; ++i)
        args[i].SetNumber(Matrix[i]);

    pTraits->GetVM().ConstructBuiltinObject(result, "flash.geom.Matrix3D", 16, args);
}
}
}
}
}
}
}   // namespace f4m_1423cd540

// @f4 0x1423cd690
namespace f4m_1423cd690 {
// src: PC_PDB_2019 0x1423cd690 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class WeakProxy;
            class Object;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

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

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, destructor, operator*, Release)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                T& operator*() const { return *pObject; }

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

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, constructor from a number, destructor, kind helpers, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kNumber = 4,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value(double v) : Flags(kNumber), value(v) {}
                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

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
                            FUN_1420c6890();
                        }
                    }
                }

                void FUN_1420c6890();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, constructors, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                // release builds do not track whether the result was looked at
                void DoNotCheck() const {}

                bool Result;
            };

            // src: PDB 1.10.155 (ConstructBuiltinObject, constructBuiltinObject)
            class VM
            {
            public:
                template <class T>
                CheckResult ConstructBuiltinObject(SPtr<T>& obj, const char* className, unsigned int argc, const Value* argv)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(obj), className, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& obj, const char* className, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, clone)
                    class Matrix : public fl::Object
                    {
                    public:
                        void clone(SPtr<Matrix>& result);

                        uint8_t unknown030[0x10];
                        double a;
                        double b;
                        double c;
                        double d;
                        double tx;
                        double ty;
                    };

                    void Matrix::clone(SPtr<Matrix>& result)
                    {
                        // the VM builds a new matrix from this one's six entries
                        Value args[] = {Value(a), Value(b), Value(c), Value(d), Value(tx), Value(ty)};
                        GetVM().ConstructBuiltinObject(result, "flash.geom.Matrix", 6, args).DoNotCheck();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423cd690

// @f4 0x1423cd8a0
namespace f4m_1423cd8a0 {
// src: PC_PDB_2019 0x1423cd8a0 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class WeakProxy;
            class Object;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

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

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, destructor, operator*, Release)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                T& operator*() const { return *pObject; }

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

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, constructor from a number, destructor, kind helpers, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kNumber = 4,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value(double v) : Flags(kNumber), value(v) {}
                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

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
                            FUN_1420c6890();
                        }
                    }
                }

                void FUN_1420c6890();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, constructors, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                // release builds do not track whether the result was looked at
                void DoNotCheck() const {}

                bool Result;
            };

            // src: PDB 1.10.155 (ConstructBuiltinObject, constructBuiltinObject)
            class VM
            {
            public:
                template <class T>
                CheckResult ConstructBuiltinObject(SPtr<T>& obj, const char* className, unsigned int argc, const Value* argv)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(obj), className, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& obj, const char* className, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, clone)
                    class Rectangle : public fl::Object
                    {
                    public:
                        void clone(SPtr<Rectangle>& result);

                        uint8_t unknown030[0x10];
                        double height;
                        double width;
                        double x;
                        double y;
                    };

                    void Rectangle::clone(SPtr<Rectangle>& result)
                    {
                        // a new rectangle built by the VM from this one's position and size
                        Value args[] = {Value(x), Value(y), Value(width), Value(height)};
                        GetVM().ConstructBuiltinObject(result, "flash.geom.Rectangle", 4, args).DoNotCheck();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423cd8a0

// @f4 0x1423cd9b0
namespace f4m_1423cd9b0 {
// src: PC_PDB_2019 0x1423cd9b0 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class WeakProxy;
            class Object;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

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

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, destructor, operator*, Release)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                T& operator*() const { return *pObject; }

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

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, constructor from a number, destructor, kind helpers, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kNumber = 4,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value(double v) : Flags(kNumber), value(v) {}
                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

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
                            FUN_1420c6890();
                        }
                    }
                }

                void FUN_1420c6890();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, constructors, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                // release builds do not track whether the result was looked at
                void DoNotCheck() const {}

                bool Result;
            };

            // src: PDB 1.10.155 (ConstructBuiltinObject, constructBuiltinObject)
            class VM
            {
            public:
                template <class T>
                CheckResult ConstructBuiltinObject(SPtr<T>& obj, const char* className, unsigned int argc, const Value* argv)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(obj), className, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& obj, const char* className, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, clone)
                    class Vector3D : public fl::Object
                    {
                    public:
                        void clone(SPtr<Vector3D>& result);

                        uint8_t unknown030[0x10];
                        double x;
                        double y;
                        double z;
                        double w;
                    };

                    void Vector3D::clone(SPtr<Vector3D>& result)
                    {
                        // a new vector built by the VM from this one's four components
                        Value args[] = {Value(x), Value(y), Value(z), Value(w)};
                        GetVM().ConstructBuiltinObject(result, "flash.geom.Vector3D", 4, args).DoNotCheck();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423cd9b0

// @f4 0x1423cdb70
namespace f4m_1423cdb70 {
// src: PC_PDB_2019 0x1423cdb70 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, enumerator and parameter names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (member): a colour transform, the multiplying row first, then the adding row. The rows
        // start on a 16-byte boundary, as the library declares them for its SIMD builds.
        class Cxform
        {
        public:
            __declspec(align(16)) float M[2][4];
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (GetCxform)
        class DisplayObjectBase
        {
        public:
            const Render::Cxform& GetCxform() const;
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

                    // src: PDB 1.10.155 (base, member, colorTransformGet)
                    class Transform : public fl::Object
                    {
                    public:
                        void colorTransformGet(SPtr<ColorTransform>& result);

                    private:
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Transform.colorTransform: the display object's own colour transform as a new
                    // ColorTransform. Its offsets are scaled from 0..1 to 0..255.
                    void Transform::colorTransformGet(SPtr<ColorTransform>& result)
                    {
                        ASVM& machine = static_cast<ASVM&>(GetVM());
                        SPtr<ColorTransform> pcolorTransform;
                        Value argv[8];
                        const Render::Cxform& objectCxform = pDispObj->GetCxform();

                        argv[0].SetNumber(objectCxform.M[0][0]);
                        argv[1].SetNumber(objectCxform.M[0][1]);
                        argv[2].SetNumber(objectCxform.M[0][2]);
                        argv[3].SetNumber(objectCxform.M[0][3]);
                        argv[4].SetNumber(objectCxform.M[1][0] * 255);
                        argv[5].SetNumber(objectCxform.M[1][1] * 255);
                        argv[6].SetNumber(objectCxform.M[1][2] * 255);
                        argv[7].SetNumber(objectCxform.M[1][3] * 255);

                        machine.ConstructInstance(pcolorTransform, machine.ColorTransformClass, 8, argv);

                        result = pcolorTransform;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423cdb70
