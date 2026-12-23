// src/f4staging/f4blk_1423c0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423cf030
namespace f4m_1423cf030 {
// A garbage-collected object.  src: modding community (Scaleform GFx AS3 RefCountBaseGC)
struct GCObject {
    uint8_t unk00[0x18];
    int32_t refCount;
};

void FUN_1421aca00(GCObject* object);

// A value holding a counted reference.
struct TraitValue {
    ~TraitValue() {
        GCObject* held = object;
        if (--held->refCount == 0) {
            FUN_1421aca00(held);
        }
    }

    uint64_t kind;
    GCObject* object;
};

struct ResultPointer {
    ResultPointer() : object(0) {}

    void* object;
};

struct VMContext {
    uint8_t unk00[0x80];
    void* machine;
};

struct ClassHolder {
    uint8_t unk00[0x28];
    VMContext* context;

    ResultPointer FUN_1423cf030();
};

TraitValue FUN_14205fb80(uint32_t id, void* machine);
void FUN_1420d83f0(void* machine, const TraitValue& value);

// Throws error 1001 in the context's VM and returns an empty result.
ResultPointer ClassHolder::FUN_1423cf030() {
    ResultPointer result;
    void* machine = context->machine;
    FUN_1420d83f0(machine, FUN_14205fb80(0x3e9, machine));
    return result;
}
}   // namespace f4m_1423cf030

// @f4 0x1423cf190
namespace f4m_1423cf190 {
// src: PC_PDB_2019 0x1423cf190 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (members, ReleaseNode, Release)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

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

            // src: PDB 1.10.155 (ErrorID, Error, ConstructBuiltinObject, constructBuiltinObject)
            class VM
            {
            public:
                enum ErrorID
                {
                    eConvertNullToObjectError = 0x3f1
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void ThrowUninitializedError(const Error& e);   // the source calls ThrowTypeError here; the map gives this address the name ThrowUninitializedError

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
                    // src: PDB 1.10.155 (base, members)
                    class Point : public fl::Object
                    {
                    public:
                        uint8_t unknown030[0x10];
                        double x;
                        double y;
                    };

                    // src: PDB 1.10.155 (base, members, deltaTransformPoint)
                    class Matrix : public fl::Object
                    {
                    public:
                        void deltaTransformPoint(SPtr<Point>& result, Point* point);

                        uint8_t unknown030[0x10];
                        double a;
                        double b;
                        double c;
                        double d;
                        double tx;
                        double ty;
                    };

                    void Matrix::deltaTransformPoint(SPtr<Point>& result, Point* point)
                    {
                        // a missing point is a type error; otherwise the point is mapped by the matrix without the translation
                        if (!point)
                        {
                            return GetVM().ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, GetVM()));
                        }
                        double pointX = point->x;
                        double pointY = point->y;
                        Value args[] = {Value(a * pointX + c * pointY), Value(b * pointX + d * pointY)};
                        GetVM().ConstructBuiltinObject(result, "flash.geom.Point", 2, args).DoNotCheck();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423cf190

// @f4 0x1423cf7c0
namespace f4m_1423cf7c0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount;

    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    ~ASString() {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0)
            p->ReleaseNode();
    }
};

namespace AS3 {

class VM {
public:
    enum ErrorID {
        eNullArgumentError = 0x3f1
    };

    class Error {
    public:
        ErrorID ID;
        unsigned int pad04;
        ASString Message;

        Error(ErrorID id, VM& vm);
    };

    void ThrowUninitializedError(const Error& e);
};

struct Traits {
    char pad00[0x80];
    VM* pVM;
};

struct Vector3D {
    char pad00[0x28];
    Traits* pTraits;
    char pad30[0x10];
    double x;
    double y;
    double z;
    double w;

    void equals(bool& result, const Vector3D* toCompare, bool allFour);
};

void Vector3D::equals(bool& result, const Vector3D* toCompare, bool allFour) {
    if (!toCompare) {
        VM& vm = *pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eNullArgumentError, vm));
        return;
    }
    result = (x == toCompare->x && y == toCompare->y && z == toCompare->z);
    if (allFour) {
        result = result && (w == toCompare->w);
    }
}

}
}
}
}   // namespace f4m_1423cf7c0

// @f4 0x1423cff00
namespace f4m_1423cff00 {
struct Counted {
    uint8_t unk00[0x18];
    int32_t refCount;
};
void FUN_1421aca00(Counted* object);

struct Ref {
    __forceinline ~Ref() {
        Counted* o = object;
        if (--o->refCount == 0) {
            FUN_1421aca00(o);
        }
    }
    uint64_t unk00;
    Counted* object;
};

struct World;
Ref FUN_14205fb80(uint32_t id, World* world);
void FUN_1420d8800(World* world, const Ref& ref);

struct Owner {
    uint8_t unk00[0x80];
    World* world;
};

struct Body {
    void FUN_1423cff00(void* unused, const Body* other);

    uint8_t unk00[0x28];
    Owner* owner;
    uint8_t unk30[0x10];
    double x;
    double y;
    double z;
};

// Adds other's offset, or resets through the world when there is none.
void Body::FUN_1423cff00(void* unused, const Body* other) {
    if (!other) {
        World* world = owner->world;
        FUN_1420d8800(world, FUN_14205fb80(0x3f1, world));
    } else {
        x = other->x + x;
        y = other->y + y;
        z = other->z + z;
    }
}
}   // namespace f4m_1423cff00
