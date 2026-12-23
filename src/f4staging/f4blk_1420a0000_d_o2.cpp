// src/f4staging/f4blk_1420a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420ad240
namespace f4m_1420ad240 {
// src: PC_PDB_2019 0x1420ad240 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, members Data, Size and Policy; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index) { return Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    namespace GFx
    {
        class ASString;
        struct ASStringNode;

        namespace AS3
        {
            class Object;
            class Traits;
            class Value;
            class VM;
            class VMAbcFile;

            namespace Abc
            {
                struct TraitInfo;
            }

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            namespace ClassTraits
            {
                class Traits;
            }

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, operator<, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}
                explicit AbsoluteIndex(class SlotIndex ind, const Traits& t);
                explicit AbsoluteIndex(class GlobalSlotIndex ind);

                AbsoluteIndex& operator=(const AbsoluteIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }
                bool IsValid() const { return Index >= 0; }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, Get, operator=, operator++)
            class SlotIndex
            {
            public:
                explicit SlotIndex(unsigned long ind) : Index(ind) {}
                SlotIndex& operator=(const SlotIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned long ind) : Index(ind) {}
                GlobalSlotIndex& operator=(const GlobalSlotIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                GlobalSlotIndex& operator++()
                {
                    ++Index;
                    return *this;
                }
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, IsDontEnum, GetSlotValueUnsafe)
            class SlotInfo
            {
            public:
                bool IsDontEnum() const { return DontEnum != 0; }
                CheckResult GetSlotValueUnsafe(Value& value, Object* obj) const;

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair, GetSlotInfo,
            // GetSlotInfoNum, FindSlotInfoIndex, FindSlotInfo)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

                unsigned __int64 GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.GetSize(); }

                AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
                {
                    AbsoluteIndex ind = FindSlotInfoIndex(name, ns);

                    return (ind.IsValid() ? &GetSlotInfo(ind) : 0);
                }

            private:
                struct Pair
                {
                    SPtr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                void* Set;
            };

            // src: PDB 1.10.155 (class template, base members RefCount; the gap holds the state word)
            class GASRefCountBase
            {
            public:
                virtual ~GASRefCountBase();

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, members FirstOwnSlotInd and the rest as gaps)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                AbsoluteIndex GetFirstOwnSlotIndex() const { return FirstOwnSlotInd; }

                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }

                CheckResult GetSlotValueUnsafe(Value& value, AbsoluteIndex ind, Object* const obj = 0) const;


                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
                {
                    return Slots::FindSlotInfo(name, ns);
                }


                GlobalSlotIndex GetNextPropertyIndex(GlobalSlotIndex ind);

                AbsoluteIndex FirstOwnSlotInd;
                unsigned char unknown060[0x68];
            };

            inline AbsoluteIndex::AbsoluteIndex(SlotIndex ind, const Traits& t)
                : Index(static_cast<__int64>(ind.Get()) - 1 + t.GetFirstOwnSlotIndex().Get())
            {
            }

            inline AbsoluteIndex::AbsoluteIndex(GlobalSlotIndex ind)
                : Index(static_cast<__int64>(ind.Get()) - 1)
            {
            }

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetSlotValueUnsafe); the members after it are gaps
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                CheckResult GetSlotValueUnsafe(SlotIndex ind, Value& value)
                {
                    return GetTraits().GetSlotValueUnsafe(value, AbsoluteIndex(ind, GetTraits()), this);
                }


                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PC_PDB_2019 0x1420ad240 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            CheckResult Traits::GetSlotValueUnsafe(Value& value, AbsoluteIndex ind, Object* const obj) const
            {
                return GetSlotInfo(ind).GetSlotValueUnsafe(value, obj);
            }

        }
    }
}
}   // namespace f4m_1420ad240

// @f4 0x1420ad310
namespace f4m_1420ad310 {
struct RefTarget_1420ad310
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct RefHolderInner_1420ad310
{
    uint64_t unk00;
    uint64_t unk08;
    RefTarget_1420ad310* target;   
};

struct RefHolder_1420ad310
{
    uint64_t unk00;
    uint64_t unk08;
    RefHolderInner_1420ad310* inner;   
};

void FUN_1421aca00(RefTarget_1420ad310* target);

void FUN_1420ad310(RefHolder_1420ad310* holder, RefTarget_1420ad310** slot)
{
    RefTarget_1420ad310* incoming = holder->inner->target;
    ++incoming->refCount;

    RefTarget_1420ad310* previous = *slot;
    if (--previous->refCount == 0)
    {
        FUN_1421aca00(previous);
        *slot = incoming;
    }
    else
    {
        *slot = incoming;
    }
}
}   // namespace f4m_1420ad310

// @f4 0x1420ad360
namespace f4m_1420ad360 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x158];
    void* m158; // +0x158
};


void* FUN_1420ad360(Object* apArg1)
{
    return apArg1->m18->m20->m158;
}
}   // namespace f4m_1420ad360

// @f4 0x1420ad370
namespace f4m_1420ad370 {
struct Object;

struct Object
{
    uint8_t pad0[0x158];
    void* m158; // +0x158
};


void* FUN_1420ad370(Object* apArg1)
{
    return apArg1->m158;
}
}   // namespace f4m_1420ad370

// @f4 0x1420ad380
namespace f4m_1420ad380 {
struct Obj_1420ad380
{
    char pad[80];
    int f;
    int FUN_1420ad380();
};

int Obj_1420ad380::FUN_1420ad380()
{
    return f;
}
}   // namespace f4m_1420ad380

// @f4 0x1420ad390
namespace f4m_1420ad390 {
struct UnkObject_1420ad390 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

uint32_t FUN_1420ad390(UnkObject_1420ad390* obj)
{
    return (obj->unk20 >> 28) & 7;
}
}   // namespace f4m_1420ad390

// @f4 0x1420ad3a0
namespace f4m_1420ad3a0 {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk142596440 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* FUN_1420ad3a0();
};

void* Unk142596440::FUN_1420ad3a0() {
    return unk18;
}
}   // namespace f4m_1420ad3a0

// @f4 0x1420ad3b0
namespace f4m_1420ad3b0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1420ad3b0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1420ad3b0()
{
    return form;
}
}   // namespace f4m_1420ad3b0

// @f4 0x1420ad3c0
namespace f4m_1420ad3c0 {
struct B_1420ad3c0 { char pad[24]; void* s; };
struct Obj_1420ad3c0 { void* FUN_1420ad3c0(const B_1420ad3c0* b) const; };
void* Obj_1420ad3c0::FUN_1420ad3c0(const B_1420ad3c0* b) const { return b->s; }
}   // namespace f4m_1420ad3c0

// @f4 0x1420ad3d0
namespace f4m_1420ad3d0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420ad3d0()
{
    return false;
}
}   // namespace f4m_1420ad3d0

// @f4 0x1420ad3e0
namespace f4m_1420ad3e0 {
struct Object;

struct Object
{
    uint8_t pad0[0xba];
    unsigned short mba; // +0xba
};


int FUN_1420ad3e0(Object* apArg1)
{
    return apArg1->mba & 0xf;
}
}   // namespace f4m_1420ad3e0

// @f4 0x1420ad3f0
namespace f4m_1420ad3f0 {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk142596440 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* FUN_1420ad3f0();
};

void* Unk142596440::FUN_1420ad3f0() {
    return unk18;
}
}   // namespace f4m_1420ad3f0

// @f4 0x1420ad400
namespace f4m_1420ad400 {
void* FUN_1420ad400(void* base, int index)
{
    return *(void**)((uint8_t*)base + ((int64_t)index + 7) * 32);
}
}   // namespace f4m_1420ad400

// @f4 0x1420ad410
namespace f4m_1420ad410 {
struct Obj_1420ad410
{
    char pad[72];
    char f;
};

void* FUN_1420ad410(Obj_1420ad410* p)
{
    return &p->f;
}
}   // namespace f4m_1420ad410

// @f4 0x1420ad420
namespace f4m_1420ad420 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};


void* FUN_1420ad420(Object* apArg1)
{
    return &apArg1->ma8;
}
}   // namespace f4m_1420ad420

// @f4 0x1420ad430
namespace f4m_1420ad430 {
extern "C" double FUN_142936e90(const char*, char**);

namespace Scaleform {
namespace GFx {

struct ASStringManager;

struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

namespace AS3 {

class CheckResult_1420ad430
{
public:
    CheckResult_1420ad430(bool result) : Result(result) {}

private:
    bool Result;
};

// src: PC_PDB_2019 0x1420ad430
CheckResult_1420ad430 GetStrNumber(ASStringNode* sn, double& result)
{
    if (!sn)
        return false;

    const unsigned int size = sn->Size;
    if (!size)
        return false;

    const char* data = sn->pData;
    if (data[0] < '0' || data[0] > '9')
        return false;

    for (unsigned int i = 1; i < size; ++i) {
        char c = data[i];
        if (c >= '0' && c <= '9')
            continue;
        if (c == '.') {
            for (unsigned int j = i + 1; j < size; ++j) {
                if (data[j] != '0')
                    return false;
            }
            break;
        }
        return false;
    }

    char* end;
    result = FUN_142936e90(data, &end);
    return true;
}

}
}
}
}   // namespace f4m_1420ad430

// @f4 0x1420ad520
namespace f4m_1420ad520 {
struct Container_1420ad520 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t* items;
};

struct Object_1420ad520 {
    uint64_t first;
    uint64_t second;
};

void FUN_1421b0770(uint64_t* item, Object_1420ad520* out, uint32_t index);

Object_1420ad520* FUN_1420ad520(Container_1420ad520* self, Object_1420ad520* dest, uint32_t index)
{
    Object_1420ad520 tmp;
    FUN_1421b0770(&self->items[index], &tmp, index);
    dest->first = tmp.first;
    dest->second = tmp.second;
    return dest;
}
}   // namespace f4m_1420ad520

// @f4 0x1420ad5b0
namespace f4m_1420ad5b0 {
struct Inner_1420ad5b0
{
    uint8_t unknown000[0x18];
    void* value;   
};

struct Outer_1420ad5b0
{
    uint8_t unknown000[0x40];
    Inner_1420ad5b0* inner;   
};

void* FUN_1420ad5b0(Outer_1420ad5b0* object)
{
    return object->inner->value;
}
}   // namespace f4m_1420ad5b0

// @f4 0x1420ad5c0
namespace f4m_1420ad5c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* FUN_1420ad5c0(Object* apArg1)
{
    return apArg1->m28->m80->m10;
}
}   // namespace f4m_1420ad5c0

// @f4 0x1420ad5d0
namespace f4m_1420ad5d0 {
struct Inner_1420ad5d0 {
    uint64_t unk00;
    uint64_t unk08;
    void* value;   
};

struct Outer_1420ad5d0 {
    uint8_t unk00[0x80];
    Inner_1420ad5d0* inner;   
};

void* FUN_1420ad5d0(Outer_1420ad5d0* obj)
{
    return obj->inner->value;
}
}   // namespace f4m_1420ad5d0

// @f4 0x1420ad5e0
namespace f4m_1420ad5e0 {
// FUN_1420ad5e0: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1420ad5e0(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1420ad5e0

// @f4 0x1420ad5f0
namespace f4m_1420ad5f0 {
// FUN_1420ad5f0: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1420ad5f0(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1420ad5f0

// @f4 0x1420ad600
namespace f4m_1420ad600 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x28];
    Object5* m28; // +0x28
};

struct Object5
{
    uint8_t pad0[0x210];
    Object6* m210; // +0x210
};

struct Object6
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420ad600(Object* apArg1)
{
    return apArg1->m0->m20->m28->m28->m210->mc8;
}
}   // namespace f4m_1420ad600

// @f4 0x1420ad620
namespace f4m_1420ad620 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x210];
    Object5* m210; // +0x210
};

struct Object5
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420ad620(Object* apArg1)
{
    return apArg1->m20->m28->m28->m210->mc8;
}
}   // namespace f4m_1420ad620

// @f4 0x1420ad640
namespace f4m_1420ad640 {
// src: PC_PDB_2019 0x1420ad640
// Scaleform::Render::ShapeDataFloatTempl<
//     Scaleform::Array<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyle
// Copies the indexed stroke style into the caller's slot.

namespace Scaleform
{

struct ArrayDefaultPolicy
{
};

template <class T, int N, class Policy>
class Array
{
};

template <class T, int N, class Policy>
class ArrayLH
{
public:
	T* m_pData;        // 0x0
	int m_size;        // 0x8
	int m_capacity;    // 0xc
	int m_allocFlags;  // 0x10
};

namespace Render
{

class FillStyleType
{
};

struct StrokeStyleType
{
public:
	StrokeStyleType& operator=(StrokeStyleType const& other);

	char m_data[40];
};

// Shared state of a shape data object.
class ShapeDataInterface
{
public:
	virtual ~ShapeDataInterface();

	int m_refCount;   // 0x8
	int m_flags;      // 0xc
};

template <class T>
class ShapeDataFloatTempl : public ShapeDataInterface
{
public:
	virtual void GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const;

	int Status;                                                                 // 0x10
	Scaleform::ArrayLH<FillStyleType, 2, Scaleform::ArrayDefaultPolicy> Fills;  // 0x18
	Scaleform::ArrayLH<StrokeStyleType, 2, Scaleform::ArrayDefaultPolicy> Strokes;  // 0x30
};

template <class T>
void ShapeDataFloatTempl<T>::GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const
{
	*p = Strokes.m_pData[idx - 1];
}

}   // namespace Render
}   // namespace Scaleform

template void Scaleform::Render::ShapeDataFloatTempl<Scaleform::Array<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyle(unsigned int idx, Scaleform::Render::StrokeStyleType* p) const;
}   // namespace f4m_1420ad640

// @f4 0x1420ad660
namespace f4m_1420ad660 {
struct Obj_1420ad660
{
    char pad[56];
    int f;
    int FUN_1420ad660();
};

int Obj_1420ad660::FUN_1420ad660()
{
    return f;
}
}   // namespace f4m_1420ad660

// @f4 0x1420ad670
namespace f4m_1420ad670 {
struct Result_1420ad670
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t* unk28;
};

struct Object_1420ad670
{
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
    virtual bool unkb8();
};

Result_1420ad670* FUN_1422931e0(void* object);

uint8_t* FUN_1420ad670(Object_1420ad670* object)
{
    Result_1420ad670* result = FUN_1422931e0(*(void**)((uint8_t*)object - 0x30));

    if (object->unkb8())
        return result->unk28 + 0x58;

    return 0;
}
}   // namespace f4m_1420ad670

// @f4 0x1420ad8b0
namespace f4m_1420ad8b0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* FUN_1420ad8b0(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x18);
    return apArg2;
}
}   // namespace f4m_1420ad8b0

// @f4 0x1420ada90
namespace f4m_1420ada90 {
struct VTableObject_1420ada90 {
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
    virtual void* unk50(uint32_t id, uint32_t flags);
};

struct SubObject_1420ada90 {
    uint8_t unk00[0x10];                    
    VTableObject_1420ada90* factory;        
    uint8_t unk18[0x10];                    
    void* handle;                           
};

struct Object_1420ada90 {
    uint8_t unk00[0x40];                    
    SubObject_1420ada90* sub;               
};

void* FUN_14205e7a0(void* created, VTableObject_1420ada90* factory, uint32_t flags);
void FUN_14210ecb0(void* handle);

void* FUN_1420ada90(Object_1420ada90* self)
{
    if (self->sub->handle == 0)
    {
        void* created = self->sub->factory->unk50(0x90, 0);
        void* handle;
        if (created != 0)
            handle = FUN_14205e7a0(created, self->sub->factory, 0);
        else
            handle = 0;

        SubObject_1420ada90* sub = self->sub;
        if (sub->handle != 0)
            FUN_14210ecb0(sub->handle);
        sub->handle = handle;
    }
    return self->sub->handle;
}
}   // namespace f4m_1420ada90

// @f4 0x1420adb80
namespace f4m_1420adb80 {
// FUN_1420adb80: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1420adb80(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1420adb80

// @f4 0x1420adb90
namespace f4m_1420adb90 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
};


void FUN_1420adb90(Object* apArg1)
{
    apArg1->m28->vf21();
}
}   // namespace f4m_1420adb90

// @f4 0x1420adba0
namespace f4m_1420adba0 {
// src: PC_PDB_2019 0x1420adba0
namespace Scaleform {
namespace GFx {
namespace AS3 {
class ShapeObject {
private:
    class Scaleform::GFx::AS3::ShapeObject * GetThis();
};
}
}
}

class Scaleform::GFx::AS3::ShapeObject * Scaleform::GFx::AS3::ShapeObject::GetThis()
{
    return this;
}
}   // namespace f4m_1420adba0

// @f4 0x1420adbb0
namespace f4m_1420adbb0 {
// src: PC_PDB_2019 0x1420adbb0
namespace Scaleform {
namespace GFx {
namespace AS3 {
class AvmBitmap {
private:
    class Scaleform::GFx::AS3::AvmBitmap * GetThis();
};
}
}
}

class Scaleform::GFx::AS3::AvmBitmap * Scaleform::GFx::AS3::AvmBitmap::GetThis()
{
    return this;
}
}   // namespace f4m_1420adbb0

// @f4 0x1420adbc0
namespace f4m_1420adbc0 {
struct Obj_1420adbc0
{
    char pad[16];
    char f;
    void* FUN_1420adbc0();
};

void* Obj_1420adbc0::FUN_1420adbc0()
{
    return &f;
}
}   // namespace f4m_1420adbc0

// @f4 0x1420adbd0
namespace f4m_1420adbd0 {
namespace Scaleform { namespace GFx { namespace AS3 {
class AvmLoader {
public:
    AvmLoader* GetThis();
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
};
}}}

// src: PC_PDB_2019 0x1420adbd0
Scaleform::GFx::AS3::AvmLoader* Scaleform::GFx::AS3::AvmLoader::GetThis() {
    return this;
}
}   // namespace f4m_1420adbd0

// @f4 0x1420adbe0
namespace f4m_1420adbe0 {
// Object read by the getter below; only the accessed field is known.
// Fields are named placeholders at their offsets.
class Unk141c1a190 {
public:
    void* FUN_1420adbe0();

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
};

static_assert(offsetof(Unk141c1a190, unk48) == 0x48, "field offset");

// Returns the pointer stored at offset 0x48.
void* Unk141c1a190::FUN_1420adbe0()
{
    return unk48;
}
}   // namespace f4m_1420adbe0

// @f4 0x1420adbf0
namespace f4m_1420adbf0 {
// src: PC_PDB_2019 0x1420adbf0
namespace Scaleform { namespace GFx { namespace AS3 { struct ThunkInfo; } } }
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Value {
class VU {
public:
    struct Scaleform::GFx::AS3::ThunkInfo const & GetThunkFunct() const;
};
}
}
}
}

struct Scaleform::GFx::AS3::ThunkInfo const & Scaleform::GFx::AS3::Value::VU::GetThunkFunct() const
{
    return **reinterpret_cast<struct Scaleform::GFx::AS3::ThunkInfo const* const*>(reinterpret_cast<const char*>(this));
}
}   // namespace f4m_1420adbf0

// @f4 0x1420adc00
namespace f4m_1420adc00 {
// FUN_1420adc00: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1420adc00(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1420adc00

// @f4 0x1420adc10
namespace f4m_1420adc10 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    void* md8; // +0xd8
};


void* FUN_1420adc10(Object* apArg1)
{
    return apArg1->md8;
}
}   // namespace f4m_1420adc10

// @f4 0x1420adc20
namespace f4m_1420adc20 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    void* md0; // +0xd0
};


void* FUN_1420adc20(Object* apArg1)
{
    return apArg1->md0;
}
}   // namespace f4m_1420adc20

// @f4 0x1420adc30
namespace f4m_1420adc30 {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    unsigned __int64 GetTimeElapsedMks() const;

    char             Unknown000[0x250];
    unsigned __int64 TimeElapsed;
};

// src: PC_PDB_2019 0x1420adc30
// Returns the movie's elapsed time in microseconds.
unsigned __int64 MovieImpl::GetTimeElapsedMks() const
{
    return TimeElapsed;
}

} }
}   // namespace f4m_1420adc30

// @f4 0x1420adc40
namespace f4m_1420adc40 {
// src: PC_PDB_2019 0x1420adc40
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
namespace MethodBodyInfo {
class ExceptionInfo {
public:
    unsigned long GetTo() const;
};
}
}
}
}
}

unsigned long Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo::GetTo() const
{
    return *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(this) + 0x4);
}
}   // namespace f4m_1420adc40

// @f4 0x1420addd0
namespace f4m_1420addd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


int FUN_1420addd0(void* apArg1, void* apArg2, Object* apArg3)
{
    apArg3->m0 = 0;
    return 2;
}
}   // namespace f4m_1420addd0

// @f4 0x1420adde0
namespace f4m_1420adde0 {
// src: PC_PDB_2019 0x1420adde0
namespace Scaleform {
namespace Render {
template <class T> class Point { public: T x; T y; };
template <class T> class Matrix2x4;
}
template <class C> class Ptr { public: C* pObject; C* GetPtr() const { return pObject; } };
namespace GFx {
class InteractiveObject;
class CharacterDef;
class ShapeBaseCharacterDef;
class DisplayObject;
class DisplayObjectBase {
public:
    enum TopMostResult { TopMost_FoundNothing = 0, TopMost_Found = 1, TopMost_Continue = 2, TopMost_FoundDef = 3 };
    struct TopMostDescr {
        InteractiveObject* pResult;
        Render::Point<float> LocalPt;
        const InteractiveObject* pIgnoreMC;
        const DisplayObject* pHitArea;
        unsigned int ControllerIdx;
        bool TestAll;
    };
    virtual ~DisplayObjectBase();
    InteractiveObject* GetTopMostMouseEntityDef(CharacterDef* pdef, const Render::Point<float>& pt, bool testAll, const InteractiveObject* ignoreMC);
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    InteractiveObject* pParent;
};
class DisplayObject : public DisplayObjectBase {
public:
    bool TransformPointToLocalAndCheckBounds(Render::Point<float>* ppt, const Render::Point<float>& pt, bool testAll, const Render::Matrix2x4<float>* pm) const;
    void* pUnknown40; void* pUnknown48; void* pUnknown50; void* pUnknown58;
    void* pUnknown60; void* pUnknown68; void* pUnknown70; void* pUnknown78;
    void* pUnknown80; void* pUnknown88;
};
class DrawingContext {
public:
    bool DefPointTestLocal(const Render::Point<float>& pt, bool testShape, const DisplayObjectBase* pinst) const;
};
class CharacterDef {};
class ShapeBaseCharacterDef : public CharacterDef {};
namespace AS3 {
class AvmDisplayObj { public: void* pUnknown00; void* pUnknown08; void* pUnknown10; void* pUnknown18; void* pUnknown20; void* pUnknown28; void* pUnknown30; };
class ShapeObject : public DisplayObject, public AvmDisplayObj {
public:
    virtual TopMostResult GetTopMostMouseEntity(const Render::Point<float>& pt, TopMostDescr* pdescr);
    Ptr<ShapeBaseCharacterDef> pDef;
    Ptr<DrawingContext> pDrawing;
};

DisplayObjectBase::TopMostResult ShapeObject::GetTopMostMouseEntity(const Render::Point<float>& pt, TopMostDescr* pdescr)
{
    if (pDrawing.GetPtr())
    {
        Render::Point<float> p;
        if (TransformPointToLocalAndCheckBounds(&p, pt, true, 0) &&
            pDrawing.GetPtr()->DefPointTestLocal(p, true, this))
        {
            pdescr->pResult = pParent;
            return TopMost_Found;
        }
    }
    else
    {
        pdescr->pResult = GetTopMostMouseEntityDef(pDef.GetPtr(), pt, pdescr->TestAll, pdescr->pIgnoreMC);
        if (pdescr->pResult)
            return TopMost_FoundDef;
    }
    return TopMost_Continue;
}
}
}
}
}   // namespace f4m_1420adde0

// @f4 0x1420ade90
namespace f4m_1420ade90 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct AvmInteractiveObj;
struct Object2;
struct Object3;
struct Object4;

struct AvmInteractiveObj
{
    void* GetTopParent(void* ignoreLockRoot) const;
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x38];
    Object3* m38; // +0x38
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void* vf68(void*, void*);
    uint8_t pad8[0x18];
    Object4* m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};


// src: PC_PDB_2019 0x1420ade90
void* AvmInteractiveObj::GetTopParent(void* ignoreLockRoot) const
{
    if (this->m18->m38 != 0 && this->m18->m38->m20->m20 == 2)
    {
        return this->m18->m38->vf68(ignoreLockRoot, this->m18);
    }
    return this->m18;
}
}   // namespace f4m_1420ade90

// @f4 0x1420adec0
namespace f4m_1420adec0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {

class InteractiveObject;

class DisplayObjectInterface
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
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
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual InteractiveObject* unknown220(bool flag);
};

class DisplayObjectBase : public DisplayObjectInterface
{
public:
    uint8_t unknown008[0x30];
    DisplayObjectBase* parent;
};

}
}

Scaleform::GFx::InteractiveObject* FUN_1420adec0(const Scaleform::GFx::DisplayObjectBase* object, bool includeSelf)
{
    Scaleform::GFx::DisplayObjectBase* parent = object->parent;
    if (!parent)
        return nullptr;
    return parent->unknown220(includeSelf);
}
}   // namespace f4m_1420adec0

// @f4 0x1420adee0
namespace f4m_1420adee0 {
// src: PC_PDB_2019 0x1420adee0

namespace Scaleform
{
namespace GFx
{
class InteractiveObject
{
public:
    virtual void reserved00();
    virtual void reserved01();
    virtual void reserved02();
    virtual void reserved03();
    virtual void reserved04();
    virtual void reserved05();
    virtual void reserved06();
    virtual void reserved07();
    virtual void reserved08();
    virtual void reserved09();
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual void reserved16();
    virtual void reserved17();
    virtual void reserved18();
    virtual void reserved19();
    virtual void reserved20();
    virtual void reserved21();
    virtual void reserved22();
    virtual void reserved23();
    virtual void reserved24();
    virtual void reserved25();
    virtual void reserved26();
    virtual void reserved27();
    virtual void reserved28();
    virtual void reserved29();
    virtual void reserved30();
    virtual void reserved31();
    virtual void reserved32();
    virtual void reserved33();
    virtual void reserved34();
    virtual void reserved35();
    virtual void reserved36();
    virtual void reserved37();
    virtual void reserved38();
    virtual void reserved39();
    virtual void reserved40();
    virtual void reserved41();
    virtual void reserved42();
    virtual void reserved43();
    virtual void reserved44();
    virtual void reserved45();
    virtual void reserved46();
    virtual void reserved47();
    virtual void reserved48();
    virtual void reserved49();
    virtual void reserved50();
    virtual void reserved51();
    virtual void reserved52();
    virtual void reserved53();
    virtual void reserved54();
    virtual void reserved55();
    virtual void reserved56();
    virtual void reserved57();
    virtual void reserved58();
    virtual void reserved59();
    virtual void reserved60();
    virtual void reserved61();
    virtual void reserved62();
    virtual void reserved63();
    virtual void reserved64();
    virtual void reserved65();
    virtual void reserved66();
    virtual void reserved67();
    virtual InteractiveObject* GetTopParent(bool ignoreLockRoot) const;
};

namespace AS3
{
class Stage : public InteractiveObject
{
public:
    virtual InteractiveObject* GetTopParent(bool ignoreLockRoot) const;

private:
    unsigned char m_state[0x30];
    InteractiveObject* m_delegate;
};
}
}
}

Scaleform::GFx::InteractiveObject* Scaleform::GFx::AS3::Stage::GetTopParent(bool ignoreLockRoot) const
{
    if (!m_delegate)
    {
        return const_cast<Stage*>(this);
    }
    return m_delegate->GetTopParent(ignoreLockRoot);
}
}   // namespace f4m_1420adee0
