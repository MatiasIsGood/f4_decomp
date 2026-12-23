// src/f4staging/f4blk_142190000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14219e1d0
namespace f4m_14219e1d0 {
struct RefTarget_14219e1d0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct RefPtr_14219e1d0 {
    RefTarget_14219e1d0* ptr;
};

struct Holder_14219e1d0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    RefTarget_14219e1d0* target;   
};

void FUN_1421aca00(RefTarget_14219e1d0* target);

void FUN_14219e1d0(Holder_14219e1d0* self, RefPtr_14219e1d0* source)
{
    RefTarget_14219e1d0* incoming = source->ptr;
    ++incoming->refCount;

    RefTarget_14219e1d0* previous = self->target;
    if (--previous->refCount == 0)
        FUN_1421aca00(previous);

    self->target = incoming;
}
}   // namespace f4m_14219e1d0

// @f4 0x14219e250
namespace f4m_14219e250 {
// Empty stub: returns immediately without touching any state.
void FUN_14219e250() {
}
}   // namespace f4m_14219e250

// @f4 0x14219e260
namespace f4m_14219e260 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void FUN_1420d1a30(void*);

void FUN_14219e260(Object* apArg1)
{
    FUN_1420d1a30(&apArg1->m50);
}
}   // namespace f4m_14219e260

// @f4 0x14219e270
namespace f4m_14219e270 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void FUN_1420d1a30(void*);

void FUN_14219e270(Object* apArg1)
{
    FUN_1420d1a30(&apArg1->m50);
}
}   // namespace f4m_14219e270

// @f4 0x14219e280
namespace f4m_14219e280 {
// Empty stub: returns immediately without touching any state.
void FUN_14219e280() {
}
}   // namespace f4m_14219e280

// @f4 0x14219e290
namespace f4m_14219e290 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void FUN_1420d1a30(void*);

void FUN_14219e290(Object* apArg1)
{
    FUN_1420d1a30(&apArg1->m50);
}
}   // namespace f4m_14219e290

// @f4 0x14219e2a0
namespace f4m_14219e2a0 {
namespace Scaleform
{
    typedef size_t UPInt;

    template <class T, int SID, class Policy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Size; }
        T& operator[](UPInt aIndex) { return Data[aIndex]; }

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    class ArrayDefaultPolicy
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            template <class T>
            class SPtr
            {
            public:
                SPtr& SetPtr(T* apObject);

                SPtr& operator=(T* apObject) { return SetPtr(apObject); }
                T* operator->() const { return pObject; }

                T* pObject;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;

                    class XML
                    {
                    public:
                        virtual ~XML();
                        virtual void v01();
                        virtual void v02();
                        virtual void v03();
                        virtual void v04();
                        virtual void v05();
                        virtual void v06();
                        virtual void v07();
                        virtual void v08();
                        virtual void v09();
                        virtual void v0A();
                        virtual void v0B();
                        virtual void v0C();
                        virtual void v0D();
                        virtual void v0E();
                        virtual void v0F();
                        virtual void v10();
                        virtual void v11();
                        virtual void v12();
                        virtual void v13();
                        virtual void v14();
                        virtual void v15();
                        virtual void v16();
                        virtual void v17();
                        virtual void v18();
                        virtual void v19();
                        virtual void v1A();
                        virtual void v1B();
                        virtual void v1C();
                        virtual void v1D();
                        virtual void v1E();
                        virtual void v1F();
                        virtual void SetNamespace(Namespace& ns);

                        uint64_t unk08;
                        uint64_t unk10;
                        uint64_t unk18;
                        uint64_t unk20;
                        uint64_t unk28;
                        uint64_t unk30;
                        uint64_t unk38;
                        uint64_t unk40;
                        uint64_t unk48;
                    };

                    class XMLAttr : public XML
                    {
                    };

                    class XMLElement : public XML
                    {
                    public:
                        virtual void SetNamespace(Namespace& ns);

                        SPtr<Namespace> Ns;
                        ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> Namespaces;
                        ArrayLH<SPtr<XMLAttr>, 2, ArrayDefaultPolicy> Attrs;
                        ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;
                    };
                }
            }
        }
    }
}

// src: PC_PDB_2019 0x14219e2a0
void Scaleform::GFx::AS3::Instances::fl::XMLElement::SetNamespace(Namespace& ns)
{
    Ns = &ns;
    const UPInt size = Attrs.GetSize();
    for (UPInt i = 0; i < size; ++i)
        Attrs[i]->SetNamespace(ns);
}
}   // namespace f4m_14219e2a0

// @f4 0x14219e4c0
namespace f4m_14219e4c0 {
struct RefTarget_14219e1d0;

struct Owner_14219e4c0;

struct CountedObject_14219e4c0
{
    uint64_t unk00;                          
    Owner_14219e4c0* owner;                  
    uint64_t unk10;                          
    int32_t refCount;                        
};

struct Owner_14219e4c0
{
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint64_t unk10;                          
    uint64_t unk18;                          
    uint64_t unk20;                          
    uint64_t unk28;                          
    uint64_t unk30;                          
    uint64_t unk38;                          
    uint64_t unk40;                          
    uint64_t unk48;                          
    uint64_t unk50;                          
    uint64_t unk58;                          
    uint64_t unk60;                          
    CountedObject_14219e4c0 embedded;        
};

struct ObjectHandle_14219e4c0
{
    CountedObject_14219e4c0* object;         
};
void FUN_1421aca00(RefTarget_14219e1d0*);

void FUN_14219e4c0(ObjectHandle_14219e4c0* handle)
{
    CountedObject_14219e4c0* newObject = &handle->object->owner->embedded;
    ++newObject->refCount;
    CountedObject_14219e4c0* oldObject = handle->object;
    if (--oldObject->refCount == 0)
        FUN_1421aca00((RefTarget_14219e1d0*)oldObject);
    handle->object = newObject;
}
}   // namespace f4m_14219e4c0

// @f4 0x14219e550
namespace f4m_14219e550 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult() : Result(false) {}
    explicit CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
};

class Value {
public:
    char opaque[32];
};

class Multiname {
public:
    char opaque[48];
};

CheckResult GetArrayInd(const Multiname& prop_name, unsigned long& ind);

class Object {
public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
};

namespace Impl {
class SparseArray {
public:
    void Set(unsigned __int64 idx, const Value& value);
};
}

namespace Instances {
namespace fl {
class Array : public Scaleform::GFx::AS3::Object {
public:
    char pad[56];
    Impl::SparseArray SA;
    virtual CheckResult FUN_14219e550(const Multiname& prop_name, const Value& value);
};
}
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14219e550
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Instances::fl::Array::FUN_14219e550(
    const Multiname& prop_name, const Value& value)
{
    unsigned long ind;
    if (GetArrayInd(prop_name, ind).Result) {
        SA.Set(ind, value);
        return CheckResult(true);
    }
    return Object::SetProperty(prop_name, value);
}
}   // namespace f4m_14219e550
