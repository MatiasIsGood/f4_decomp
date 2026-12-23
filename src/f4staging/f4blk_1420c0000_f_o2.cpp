// src/f4staging/f4blk_1420c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x1420cfb10
namespace f4m_1420cfb10 {
void FUN_1420d33c0(void*, int, void*);

void FUN_1420cfb10(void* apArg1, void* apArg2)
{
    FUN_1420d33c0(apArg1, 2, apArg2);
}
}   // namespace f4m_1420cfb10

// @f4 0x1420cfb20
namespace f4m_1420cfb20 {
// src: REASONED 0x1420cfb20
//
// No name for this address survived in the symbol data. It reads as the setter of one flag
// bit in a 64-bit state word at 0x70 of an engine object: the word is cleared of bit 1 and
// the bit is set from the incoming condition, which is why it is left under the address name.

// The object whose state word this sets. Only the flag word at 0x70 is named; the words
// before it are the object's other state and are not touched here.
struct ObjectState
{
    unsigned __int64 m_state[14];   // 0x00
    unsigned __int64 m_flags;       // 0x70
};

// Stores `value` into bit 1 of the flag word.
void FUN_1420cfb20(ObjectState* self, bool value)
{
    self->m_flags = (self->m_flags & ~2ull) | ((unsigned __int64)(-(__int64)value) & 2u);
}
}   // namespace f4m_1420cfb20

// @f4 0x1420cfb40
namespace f4m_1420cfb40 {
struct Object
{
    uint8_t unknown000[0xd0];
    uint32_t field0d0;
    uint16_t field0d4;
};

void FUN_1420cfb40(Object* object, uint32_t value)
{
    object->field0d0 = value;
    object->field0d4 |= 0x4000;
}
}   // namespace f4m_1420cfb40

// @f4 0x1420cfc00
namespace f4m_1420cfc00 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void FUN_14209ed00(Object*, void*, void*);

void FUN_1420cfc00(Object* apArg1, void* apArg2)
{
    FUN_14209ed00(apArg1, apArg2, &apArg1->m58);
}
}   // namespace f4m_1420cfc00

// @f4 0x1420cfc10
namespace f4m_1420cfc10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx { namespace Value {

class DisplayInfo
{
public:
    double X;
    double Y;
    double Rotation;
    double XScale;
    double YScale;
    double Alpha;
    double Z;
    double XRotation;
    double YRotation;
    double ZScale;
    double FOV;
    uint8_t unknown058[0x7c];
    unsigned short VarsSet;
    bool Visible;
};

} } }

void FUN_1420cfc10(Scaleform::GFx::Value::DisplayInfo* const object, double fov)
{
    object->FOV = fov;
    object->VarsSet |= 0x800;
}
}   // namespace f4m_1420cfc10

// @f4 0x1420cfc30
namespace f4m_1420cfc30 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx { namespace AS3 {

class Traits
{
public:
    void FUN_1420cfc30(bool isFinal);

    uint8_t unknown000[0x70];
    int64_t Flags;
};

} } }

void Scaleform::GFx::AS3::Traits::FUN_1420cfc30(bool isFinal)
{
    Flags &= ~0x40;
    Flags |= -(int64_t)(uint8_t)isFinal & 0x40;
}
}   // namespace f4m_1420cfc30

// @f4 0x1420cfc50
namespace f4m_1420cfc50 {
struct FlagsObject_1420cfc50
{
    uint8_t pad00[0x30];
    uint8_t flags; 
};

void FUN_1420cfc50(FlagsObject_1420cfc50* object, bool enable)
{
    if (enable)
        object->flags |= 2;
    else
        object->flags &= 0xfd;
}
}   // namespace f4m_1420cfc50

// @f4 0x1420cfc60
namespace f4m_1420cfc60 {
// Writes a 32-bit value through the given pointer.
void FUN_1420cfc60(int* target, int value)
{
    *target = value;
}
}   // namespace f4m_1420cfc60

// @f4 0x1420cfc70
namespace f4m_1420cfc70 {
struct Object;

struct Object
{
    int m0; // +0x0
};


void FUN_1420cfc70(Object* apArg1, int apArg2)
{
    apArg1->m0 &= -0x400;
    apArg1->m0 |= ((((((((((unsigned int)apArg2 >> 4) & 1) * 4) | (((unsigned int)apArg2 >> 3) & 1)) * 4) | (((unsigned int)apArg2 >> 2) & 1)) * 4) | (((unsigned int)apArg2 >> 1) & 1)) * 4) | (apArg2 & 1);
}
}   // namespace f4m_1420cfc70

// @f4 0x1420cfcc0
namespace f4m_1420cfcc0 {
namespace Scaleform {
namespace GFx {

class ASString {
public:
    void* pNode;
};

namespace AS3 {

class GASRefCountBase;

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr<T>& SetPtr(T* p);
};

namespace Abc {
    enum MultinameKind : std::uint32_t {
        MN_Invalid = 0
    };
}

class QNameObject {
public:
    std::uint8_t pad00[0x40];
    ASString LocalName;
    GASRefCountBase* Ns;
};

class Value {
public:
    unsigned long Flags;
    std::uint32_t pad04;
    void* Bonus;
    union VU {
        QNameObject* VObj;
        std::uint64_t raw[2];
    } value;

    void Assign(ASString const& v);
};

class Multiname {
private:
    Abc::MultinameKind Kind;
    std::uint32_t pad04;
    SPtr<GASRefCountBase> Obj;
    Value Name;

    void SetFromQName(Value const& nameVal);
};

// src: PC_PDB_2019 0x1420cfcc0
void Multiname::SetFromQName(Value const& nameVal) {
    QNameObject* qname = nameVal.value.VObj;
    Name.Assign(qname->LocalName);
    Obj.SetPtr(qname->Ns);
    Kind = static_cast<Abc::MultinameKind>(Kind & ~6u);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420cfcc0

// @f4 0x1420cfd20
namespace f4m_1420cfd20 {
// Empty stub: returns immediately without touching any state.
void FUN_1420cfd20() {
}
}   // namespace f4m_1420cfd20

// @f4 0x1420cfd30
namespace f4m_1420cfd30 {
void FUN_1420d33c0(void*, int, void*);

void FUN_1420cfd30(void* apArg1, void* apArg2)
{
    FUN_1420d33c0(apArg1, 3, apArg2);
}
}   // namespace f4m_1420cfd30

// @f4 0x1420cfd40
namespace f4m_1420cfd40 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct TextField
{
    uint8_t unknown000[0xfc];
    uint32_t unknown0fc;
};

void FUN_1420cfd40(TextField* object, bool enable)
{
    if (enable)
        object->unknown0fc |= 2;
    else
        object->unknown0fc &= ~2u;
}
}   // namespace f4m_1420cfd40

// @f4 0x1420cfd60
namespace f4m_1420cfd60 {
// src: PC_PDB_2019 0x1420cfd60
namespace Scaleform {
namespace GFx {
namespace AS3 {
class IntervalTimer {
public:
    virtual void SetId(int);
};
}
}
}

void Scaleform::GFx::AS3::IntervalTimer::SetId(int value)
{
    *reinterpret_cast<int*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x68) = value;
}
}   // namespace f4m_1420cfd60

// @f4 0x1420cfd70
namespace f4m_1420cfd70 {
// src: PC_PDB_2019 0x1420cfd70

namespace Scaleform {
namespace GFx {

class Resource
{
public:
    void AddRef();
    void Release();
};

class ImageResource : public Resource
{
};

namespace AS3 {

class AvmBitmap
{
public:
    void SetImage(Scaleform::GFx::ImageResource* img);

private:
    // DisplayObject and AvmDisplayObj bases, then the movie-definition pointer.
    unsigned char m_object[0xc8];
    void* m_pDefImpl;
    Scaleform::GFx::ImageResource* pImage;
};

void AvmBitmap::SetImage(Scaleform::GFx::ImageResource* img)
{
    if (img)
        img->AddRef();
    if (pImage)
        pImage->Release();
    pImage = img;
}

}}}
}   // namespace f4m_1420cfd70

// @f4 0x1420cfdb0
namespace f4m_1420cfdb0 {
struct RefCounted_1420cfdb0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Holder_1420cfdb0
{
    char unk00[0x18];
    RefCounted_1420cfdb0* first;   
    char unk20[0x28];
    RefCounted_1420cfdb0* second;  
};

void FUN_1420cfdb0(Holder_1420cfdb0* holder, RefCounted_1420cfdb0* incoming)
{
    RefCounted_1420cfdb0* oldFirst = holder->first;
    if (oldFirst != 0 && oldFirst != (RefCounted_1420cfdb0*)((char*)holder + 0x20))
        oldFirst->unk10();

    if (incoming != 0)
        incoming->unk08();

    RefCounted_1420cfdb0* oldSecond = holder->second;
    if (oldSecond != 0)
        oldSecond->unk10();

    holder->second = incoming;
    holder->first = (RefCounted_1420cfdb0*)((char*)holder + 0x20);
}
}   // namespace f4m_1420cfdb0

// @f4 0x1420cfe40
namespace f4m_1420cfe40 {
// src: PC_PDB_2019 0x1420cfe40 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template, member pV, the constructors, GetPtr, operator->)
    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}

        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

    private:
        T* pV;
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr);
    };

    namespace GFx
    {
        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal); the reference count is the low 22
            // bits (a literal, the PDB lacks the enumerators); the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void Release() const
                {
                    if (IsRefCntZero())
                        return;

                    Decrement();
                    ReleaseInternal();
                }

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Decrement() const { --RefCount; }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, Pick,
            // the assignment from a pickable, GetPtr, Release); a pointer with its low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr& operator=(Pickable<T> v) { return Pick(v); }

                SPtr& Pick(Pickable<T> v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();

                        pObject = v.GetPtr();
                    }

                    return *this;
                }

                T* GetPtr() const { return pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

                mutable T* pObject;
            };

            // src: PDB 1.10.155 (class, base, member Flags, IsInterface, SetIsInterface and the interface bit); the other
            // members are gaps
            class Traits : public GASRefCountBase
            {
            public:
                bool IsInterface() const { return (Flags & IsInterfaceMask) != 0; }

                void SetIsInterface(bool flag = true)
                {
                    Flags = (Flags & ~IsInterfaceMask) | (-static_cast<__int64>(flag) & IsInterfaceMask);
                }

            private:
                // the interface flag is bit 2 (a literal, the PDB lacks the enumerators)
                enum
                {
                    IsInterfaceMask = 1 << 2
                };

                unsigned char unknown028[0x48];
                __int64 Flags;
                unsigned char unknown078[0x50];
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (class, base)
                class Traits : public AS3::Traits
                {
                public:
                    unsigned char unknown0c8[0x8];
                };
            }

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (class, base, member ITraits, SetInstanceTraits)
                class Traits : public AS3::Traits
                {
                public:
                    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);

                    SPtr<InstanceTraits::Traits> ITraits;
                };
            }

            // src: PC_PDB_2019 0x1420cfe40 (function name, parameter name)
            // written after the Scaleform GFx 4.3 source
            void ClassTraits::Traits::SetInstanceTraits(Pickable<InstanceTraits::Traits> itr)
            {
                SetIsInterface(itr->IsInterface());
                ITraits = itr;
            }
        }
    }
}
}   // namespace f4m_1420cfe40

// @f4 0x1420cfec0
namespace f4m_1420cfec0 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    void SetIdentity()
    {
        M[0][0] = 1;
        M[0][1] = 0;
        M[0][2] = 0;
        M[0][3] = 0;
        M[1][0] = 0;
        M[1][1] = 1;
        M[1][2] = 0;
        M[1][3] = 0;
    }

    // Sets this matrix to the inverse of m (a singular m inverts the translation only).
    // src: PC_PDB_2019 0x1420cfec0
    void SetInverse(const Matrix2x4& m)
    {
        T det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
        if (det == 0)
        {
            SetIdentity();
            M[0][3] = -m.M[0][3];
            M[1][3] = -m.M[1][3];
        }
        else
        {
            T invDet = 1 / det;
            M[0][0] = m.M[1][1] * invDet;
            M[1][1] = m.M[0][0] * invDet;
            M[0][1] = -(m.M[0][1] * invDet);
            M[1][0] = -(m.M[1][0] * invDet);
            M[0][3] = -(m.M[0][3] * M[0][0] + m.M[1][3] * M[0][1]);
            M[1][3] = -(m.M[0][3] * M[1][0] + m.M[1][3] * M[1][1]);
        }
    }

    T M[2][4];
};

template void Matrix2x4<float>::SetInverse(const Matrix2x4<float>& m);

}
}
}   // namespace f4m_1420cfec0
