// src/f4staging/f4blk_142170000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142178000
namespace f4m_142178000 {
struct RefCounted_1421768b0;

struct RefCounted_142178000 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;              
};

struct Owner_142178000 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void** unk58;
    uint64_t unk60;
};

struct Result_142178000 {
    uint64_t unk00;
    RefCounted_142178000* unk08;
};

void* FUN_14205fb80(void* out, uint32_t id, void* arg);
void FUN_1420d8800(void* arg, void* value);
void FUN_1421aca00(RefCounted_1421768b0*);
void FUN_142177f70(void* arg);

Result_142178000* FUN_142178000(Owner_142178000* owner, Result_142178000* result)
{
    result->unk00 = 0;

    if (owner->unk60 != 1) {
        void* arg = *(void**)((uint8_t*)owner->unk28 + 0x80);
        uint8_t buffer[0x10];
        void* ret = FUN_14205fb80(buffer, 0x43e, arg);
        FUN_1420d8800(arg, ret);
        RefCounted_142178000* ref = *(RefCounted_142178000**)(buffer + 8);
        if (--ref->refCount == 0)
            FUN_1421aca00((RefCounted_1421768b0*)ref);
    } else {
        FUN_142177f70(*owner->unk58);
    }

    return result;
}
}   // namespace f4m_142178000

// @f4 0x142178760
namespace f4m_142178760 {
namespace Scaleform { namespace GFx { namespace AS3 {

// src: PDB 1.10.155 Scaleform::GFx::AS3::Value
struct ValueExtra
{
    void* pWeakProxy;
};

union Value1
{
    void* VPtr;
    void* VStr;
    bool VBool;
};

union Value2
{
    void* VObj;
};

struct ValueStruct
{
    Value1 _1;
    Value2 _2;
};

union ValueUnion
{
    long double VNumber;
    ValueStruct VS;
};

struct Value
{
    unsigned int Flags;
    ValueExtra Bonus;
    ValueUnion value;
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::CheckResult
struct CheckResult
{
    bool Result;
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::GASRefCountBase
struct GASRefCountBase
{
    void* vftable;
    unsigned char pad0[0x18];
    unsigned int RefCount;
};

template <class T>
struct SPtr
{
    T* pObject;
};

struct Namespace;

// src: PDB 1.10.155 Scaleform::GFx::AS3::Traits
struct Traits
{
    unsigned char pad0[0x80];
    void* pVM;
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::VM
struct VM
{
    unsigned char pad0[0x1a8];
    SPtr<Namespace> PublicNamespace;
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Multiname
struct Multiname
{
    unsigned int Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};

namespace Instances { namespace fl {

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl::XML
struct XML
{
    void* vftable;
    unsigned char pad0[0x18];
    unsigned int RefCount;
    SPtr<Traits> pTraits;

    void AS3propertyIsEnumerable(Value& result, unsigned int argc, const Value* const argv);
};

}} }}}

extern "C" Scaleform::GFx::AS3::Multiname* FUN_142061100(Scaleform::GFx::AS3::Multiname* pName, Scaleform::GFx::AS3::Namespace* pNamespace, const Scaleform::GFx::AS3::Value* value);
extern "C" Scaleform::GFx::AS3::CheckResult* FUN_1420af0d0(Scaleform::GFx::AS3::CheckResult* result, const Scaleform::GFx::AS3::Multiname* name, unsigned int* index);
extern "C" void FUN_1420ce7d0(Scaleform::GFx::AS3::Value* result, bool value);
extern "C" void FUN_1420c6790(Scaleform::GFx::AS3::GASRefCountBase* pObject);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* value);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* value);

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl;

// Scaleform::GFx::AS3::Instances::fl::XML::AS3propertyIsEnumerable
// src: PC_PDB_2019 0x142178760
void XML::AS3propertyIsEnumerable(Value& result, unsigned int argc, const Value* const argv)
{
    unsigned int check = 0;

    if (argc != 0)
    {
        unsigned int valueType = argv->Flags & 0x1Fu;
        if (valueType != 0 &&
            (valueType - 12 > 3 && valueType != 10 || argv->value.VS._1.VStr != nullptr))
        {
            Multiname propName;
            Traits* ownTraits = (Traits*)this->pTraits.pObject;
            Namespace* publicNamespace = (Namespace*)((VM*)ownTraits->pVM)->PublicNamespace.pObject;
            FUN_142061100(&propName, publicNamespace, argv);

            unsigned int index;
            if (FUN_1420af0d0((CheckResult*)&check, &propName, &index)->Result && index == 0)
            {
                FUN_1420ce7d0(&result, true);

                unsigned int nameFlags = propName.Name.Flags;
                if (static_cast<int>(nameFlags & 0x1F) > 9)
                {
                    unsigned char weakRef = static_cast<unsigned char>(nameFlags >> 9);
                    if ((weakRef & 1) != 0)
                        FUN_1420c6b30(&propName.Name);
                    else
                        FUN_1420c6890(&propName.Name);
                }

                GASRefCountBase* pObject = propName.Obj.pObject;
                if (pObject != nullptr && ((unsigned char)(__int64)pObject & 1) == 0)
                {
                    unsigned int refCount = pObject->RefCount;
                    if ((refCount & 0x3FFFFF) != 0)
                    {
                        pObject->RefCount = refCount - 1;
                        FUN_1420c6790(pObject);
                    }
                }
                return;
            }

            unsigned int nameFlags = propName.Name.Flags;
            if (static_cast<int>(nameFlags & 0x1F) > 9)
            {
                unsigned char weakRef = static_cast<unsigned char>(nameFlags >> 9);
                if ((weakRef & 1) != 0)
                    FUN_1420c6b30(&propName.Name);
                else
                    FUN_1420c6890(&propName.Name);
            }

            GASRefCountBase* pObject = propName.Obj.pObject;
            if (pObject != nullptr && ((unsigned char)(__int64)pObject & 1) == 0)
            {
                unsigned int refCount = pObject->RefCount;
                if ((refCount & 0x3FFFFF) != 0)
                {
                    pObject->RefCount = refCount - 1;
                    FUN_1420c6790(pObject);
                }
            }
        }
    }

    unsigned int resultFlags = result.Flags;
    if (static_cast<int>(resultFlags & 0x1F) > 9)
    {
        unsigned char weakRef = static_cast<unsigned char>(resultFlags >> 9);
        if ((weakRef & 1) != 0)
            FUN_1420c6b30(&result);
        else
            FUN_1420c6890(&result);
    }

    result.Flags &= ~0x1Fu;
    result.Flags |= 1u;

    ValueStruct payload;
    payload._1.VBool = false;
    result.value.VS._1 = payload._1;
    Value2* pSecond = &payload._2;
    result.value.VS._2 = *pSecond;
}
}   // namespace f4m_142178760

// @f4 0x142178a60
namespace f4m_142178a60 {
namespace Scaleform {

typedef uint32_t UInt32;
typedef size_t UPInt;

namespace GFx {
namespace AS3 {

// A script value: the kind in the low five bits of Flags, bit 9 marks a weak reference.
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kLastPlainKind = 9 };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    union VU {
        VU() {}
        VU(UInt32 v) { VS._1.VUInt = v; }

        struct {
            union {
                UInt32 VUInt;
                void* VObj;
            } _1;
            void* _2;
        } VS;
    };

    KindType GetKind() const { return (KindType)(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kLastPlainKind; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void Release()
    {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890();
        }
    }

    void SetUInt32(UInt32 v)
    {
        Release();
        SetKind(kUInt);
        value = VU(v);
    }

private:
    void ReleaseWeakRef();
    void FUN_1420c6890();    // releases a strong reference

public:
    unsigned long Flags;
    void* Bonus;
    VU value;
};

namespace Impl {

// The elements of a script array: a dense part and a sparse part.
class SparseArray {
public:
    UPInt GetSize() const { return Length; }
    void Append(unsigned int argc, const Value* argv);

    UPInt Length;
};

}

namespace Instances {
namespace fl {

// The fields of a script object before the class's own.
class Object {
public:
    char base[0x40];
};

// The script Array class.
class Array : public Object {
public:
    void AS3push(Value& result, unsigned int argc, const Value* const argv);

    Impl::SparseArray SA;
};

// Array.push: appends the arguments and returns the new length.  src: PC_PDB_2019 0x142178a60
void Array::AS3push(Value& result, unsigned int argc, const Value* const argv)
{
    SA.Append(argc, argv);
    result.SetUInt32(static_cast<UInt32>(SA.GetSize()));
}

}
}
}
}
}
}   // namespace f4m_142178a60

// @f4 0x142178ad0
namespace f4m_142178ad0 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class Value
			{
			public:
				uint32_t Flags;
				void* Bonus;
				uint64_t value[2];
			};

			template <class T>
			class SPtr
			{
			public:
				SPtr& SetPtr(T* p);

				SPtr& operator=(T* p) { return SetPtr(p); }

				T* pObject;
			};

			namespace Instances
			{
				namespace fl
				{
					class XML
					{
					public:
						virtual ~XML();
						virtual void V01();
						virtual void V02();
						virtual void V03();
						virtual void V04();
						virtual void V05();
						virtual void V06();
						virtual void V07();
						virtual void V08();
						virtual void V09();
						virtual void V10();
						virtual void V11();
						virtual void V12();
						virtual void V13();
						virtual void V14();
						virtual void V15();
						virtual void V16();
						virtual void V17();
						virtual void V18();
						virtual void V19();
						virtual void V20();
						virtual void V21();
						virtual void V22();
						virtual void V23();
						virtual void V24();
						virtual void V25();
						virtual void V26();
						virtual void V27();
						virtual void V28();
						virtual void V29();
						virtual void V30();
						virtual void V31();
						virtual void V32();
						virtual void V33();
						virtual void V34();
						virtual void V35();
						virtual void V36();
						virtual void V37();
						virtual void V38();
						virtual void V39();
						virtual void V40();
						virtual void V41();
						virtual void V42();
						virtual void V43();
						virtual void V44();
						virtual void V45();
						virtual void V46();
						virtual void V47();
						virtual void V48();
						virtual void V49();
						virtual XML* RemoveNamespace(const Value& ns);

						void AS3removeNamespace(SPtr<XML>& result, const Value& ns);
					};

					// src: PC_PDB_2019 0x142178ad0
					void XML::AS3removeNamespace(SPtr<XML>& result, const Value& ns)
					{
						result = RemoveNamespace(ns);
					}
				}
			}
		}
	}
}
}   // namespace f4m_142178ad0

// @f4 0x142178b00
namespace f4m_142178b00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142178b20(void*, Object*);

void* FUN_142178b00(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142178b20(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142178b00

// @f4 0x142178b20
namespace f4m_142178b20 {
struct RefCounted_1421768b0;

struct Vtbl_142178b20 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void* unk190(void* arg);
};

struct Object_142178b20 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void** unk58;
    uint64_t unk60;
};

struct Inner_142178b20 {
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
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    void* unk80;
};

struct RefCounted_142178b20 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;              
};
void* FUN_14205fb80(void*,uint32_t,void*);
void FUN_1420d8800(void* a, void* b);
void FUN_1421aca00(RefCounted_1421768b0*);
void FUN_1421a02a0(void* a, void* b);

void FUN_142178b20(Object_142178b20* object, void* arg, void* arg3)
{
    if (object->unk60 != 1)
    {
        Inner_142178b20* inner = (Inner_142178b20*)object->unk28;
        void* innerArg = inner->unk80;

        uint8_t buffer[16];
        void* result = FUN_14205fb80(buffer, 0x43e, innerArg);
        FUN_1420d8800(innerArg, result);

        RefCounted_142178b20* ref = *(RefCounted_142178b20**)&buffer[8];
        if (--ref->refCount == 0)
            FUN_1421aca00((RefCounted_1421768b0*)ref);
        return;
    }

    Vtbl_142178b20* vtbl = *(Vtbl_142178b20**)object->unk58;
    void* result = vtbl->unk190(arg3);
    FUN_1421a02a0(arg, result);
}
}   // namespace f4m_142178b20
