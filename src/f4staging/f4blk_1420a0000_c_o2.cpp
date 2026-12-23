// src/f4staging/f4blk_1420a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420ac2f0
namespace f4m_1420ac2f0 {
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
    virtual void vf5(void*);
};


void* FUN_1420ac2f0(Object* apArg1, void* apArg2)
{
    apArg1->m28->vf5(apArg2);
    return apArg2;
}
}   // namespace f4m_1420ac2f0

// @f4 0x1420ac380
namespace f4m_1420ac380 {
struct HeapRegion_1420ac380;

struct HeapRegion_1420ac380 {
    uint8_t unk00[0x20];
    struct HeapPageLookup_1420ac380* lookup;  
};

struct HeapPageLookup_1420ac380 {
    uint8_t unk00[0x28];
    void* slots[1];                           
};

struct HeapSlotOwner_1420ac380 {
    uint8_t unk00[0x90];
    uintptr_t info;                           
    uint64_t unk98;                           
};

uint64_t FUN_1420ac380(void* block)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion_1420ac380* region = (HeapRegion_1420ac380*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner_1420ac380* owner = (HeapSlotOwner_1420ac380*)region->lookup->slots[(uint32_t)index];
    uintptr_t info = owner->info;
    if (info == 0)
        return 0;
    if (info & 1)
        return *(uint64_t*)((info & 0xfffffffffffffffeULL) + 8);
    uint64_t result = (owner->unk98 != 0 ? 1 : 0);
    return result + 1;
}
}   // namespace f4m_1420ac380

// @f4 0x1420ac3f0
namespace f4m_1420ac3f0 {
struct Holder_1420ac3f0
{
    uintptr_t value;   
    void* other;       
};

uint64_t FUN_1420ac3f0(Holder_1420ac3f0* holder)
{
    uintptr_t value = holder->value;
    if (value == 0)
        return 0;

    if (value & 1)
        return *(uint64_t*)((value & ~(uintptr_t)1) + 8);

    return (holder->other != 0) ? 2 : 1;
}
}   // namespace f4m_1420ac3f0

// @f4 0x1420ac420
namespace f4m_1420ac420 {
int64_t FUN_1420ac420(uint16_t *argument1)
{
  return (uint64_t)*argument1 -
         ((int64_t)((uint64_t)(uint32_t)(*(int *)(argument1 + 4) - *(int *)(argument1 + 0xc)) - 0x20) >> 5
         );
}
}   // namespace f4m_1420ac420

// @f4 0x1420ac440
namespace f4m_1420ac440 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object;

// src: PC_PDB_2019 0x1420ac440
bool GetSlotBoolean(Object* const obj, unsigned long offset)
{
    return reinterpret_cast<const bool*>(obj)[offset];
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420ac440

// @f4 0x1420ac450
namespace f4m_1420ac450 {
// src: PC_PDB_2019 0x1420ac450 (function name, parameter names)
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
                const ClassTraits::Traits* GetDataType(VM& vm) const;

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

                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const;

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

            // src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, members FirstOwnSlotInd and pVM, GetVM; the rest as gaps)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                AbsoluteIndex GetFirstOwnSlotIndex() const { return FirstOwnSlotInd; }

                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }

                CheckResult GetSlotValueUnsafe(Value& value, AbsoluteIndex ind, Object* const obj = 0) const;


                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const;


                GlobalSlotIndex GetNextPropertyIndex(GlobalSlotIndex ind);

                AbsoluteIndex FirstOwnSlotInd;
                unsigned char unknown060[0x20];
                VM* pVM;
                unsigned char unknown088[0x40];

                VM& GetVM() const { return *pVM; }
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

                CheckResult GetSlotValueUnsafe(SlotIndex ind, Value& value);


                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, the static member GetSlotCTraits; the class has no layout here)
            class Tracer
            {
            public:
                static const ClassTraits::Traits* GetSlotCTraits(const Traits& tr, SlotIndex ind);
            };

            // src: PC_PDB_2019 0x1420ac450 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            const ClassTraits::Traits* Tracer::GetSlotCTraits(const Traits& tr, SlotIndex ind)
            {
                const SlotInfo& si = tr.GetSlotInfo(AbsoluteIndex(ind, tr));

                return const_cast<SlotInfo&>(si).GetDataType(tr.GetVM());
            }

        }
    }
}
}   // namespace f4m_1420ac450

// @f4 0x1420ac520
namespace f4m_1420ac520 {
// src: Scaleform GFx 4.3.28 public source (GPL-3), Src/GFx/AS3/AS3_Traits.h; names and layouts from that header and the PDB.

// Scaleform::GFx::AS3::Slots::GetSlotInfo, from Src/GFx/AS3/AS3_Traits.h (public GFx 4.3.28).
struct ASStringNode;

struct SlotInfo {
    char pad_0x28[0x28];
};

struct SlotPair {
    ASStringNode* Key;
    long long Prev;
    SlotInfo Value;
};

struct AbsoluteIndex {
    long long Index;
    unsigned int Get() const { return static_cast<unsigned int>(Index); }
    bool operator<(unsigned long long other) const
    {
        return Index < 0 ? true : static_cast<unsigned long long>(Index) < other;
    }
};

template<class T>
struct ArrayLH {
    T* Data;
    unsigned long long Size;
    unsigned long long Capacity;
    T& operator[](unsigned long long i) { return Data[i]; }
    const T& operator[](unsigned long long i) const { return Data[i]; }
};

struct Slots {
    unsigned long long FirstOwnSlotNum;
    const Slots* Parent;
    ArrayLH<SlotPair> VArray;

    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const;
};

const SlotInfo& Slots::GetSlotInfo(AbsoluteIndex ind) const
{
    if (ind < FirstOwnSlotNum)
    {
        return Parent->GetSlotInfo(ind);
    }
    return VArray[ind.Get() - FirstOwnSlotNum].Value;
}
}   // namespace f4m_1420ac520

// @f4 0x1420ac560
namespace f4m_1420ac560 {
// src: Scaleform GFx 4.3.28 public source (GPL-3), Src/GFx/AS3/AS3_Traits.h:509.
// The target body is the original text: it forwards to Slots::GetSlotInfo. In the game's build the
// whole AS3 unit was one translation unit (AS3_All.obj), so Slots::GetSlotInfo's body was visible
// here and MSVC inlined its fast path, leaving a call only for the parent-slot case - which is
// exactly what the original does at +0x32. So the helper carries the same body from the same header
// (:159) and is marked inline, as it is there.
// Layouts are the game's own from the PDB: Slots 0x30 (FirstOwnSlotNum +0x00, Parent +0x08,
// VArray +0x10), SlotPair 0x38 with Value at +0x10, SlotInfo 0x28, AbsoluteIndex 0x8; Traits
// derives GASRefCountBase (0x28) then Slots, so FirstOwnSlotNum lands at +0x28 as the code reads it.

struct GASRefCountBase { char pad_0x28[0x28]; };

struct SlotInfo { char pad_0x28[0x28]; };

struct SlotPair {
    void* Key;
    long long Prev;
    SlotInfo Value;
};

struct AbsoluteIndex {
    long long Index;
    unsigned int Get() const { return static_cast<unsigned int>(Index); }
    bool operator<(unsigned long long other) const
    {
        return Index < 0 ? true : static_cast<unsigned long long>(Index) < other;
    }
};

template<class T>
struct ArrayLH {
    T* Data;
    unsigned long long Size;
    unsigned long long Capacity;
    T& operator[](unsigned long long i) { return Data[i]; }
    const T& operator[](unsigned long long i) const { return Data[i]; }
};

struct Slots {
    unsigned long long FirstOwnSlotNum;
    const Slots* Parent;
    ArrayLH<SlotPair> VArray;

    inline const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
    {
        if (ind < FirstOwnSlotNum)
        {
            return Parent->GetSlotInfo(ind);
        }
        return VArray[ind.Get() - FirstOwnSlotNum].Value;
    }
};

struct Traits : GASRefCountBase, Slots {
    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const;
};

// Defined out of class so it is a real function with its own code, the way the game has it.
const SlotInfo& Traits::GetSlotInfo(AbsoluteIndex ind) const
{
    return Slots::GetSlotInfo(ind);
}
}   // namespace f4m_1420ac560

// @f4 0x1420ac5e0
namespace f4m_1420ac5e0 {
// src: Scaleform GFx 4.3.28 public source (GPL-3), Src/GFx/AS3/AS3_Traits.h and Src/GFx/GFx_ASString.h.
// Layouts: Slots and Pair from AS3_Traits.h / PDB; ASStringNode's reference count sits at +0x18 (see the game's `inc [rax+0x18]`).

struct ASStringNode {
    char pad_0x18[0x18];
    unsigned int RefCount;

    void AddRef() { ++RefCount; }
};

struct ASString {
    ASStringNode* pNode;

    explicit ASString(ASStringNode* node) : pNode(node) { node->AddRef(); }
};

struct SlotInfo {
    char pad_0x28[0x28];
};

struct SlotPair {
    ASStringNode* Key;
    long long Prev;
    SlotInfo Value;
};

struct AbsoluteIndex {
    long long Index;
    unsigned int Get() const { return static_cast<unsigned int>(Index); }
    bool IsValid() const { return Index >= 0; }
    bool operator<(unsigned long long other) const
    {
        return Index < 0 ? true : static_cast<unsigned long long>(Index) < other;
    }
};

template<class T>
struct ArrayLH {
    T* Data;
    unsigned long long Size;
    unsigned long long Capacity;
    T& operator[](unsigned long long i) { return Data[i]; }
    const T& operator[](unsigned long long i) const { return Data[i]; }
};

struct Slots;
ASStringNode* FUN_1420ac640(const Slots* self, AbsoluteIndex ind);

struct Slots {
    unsigned long long FirstOwnSlotNum;
    const Slots* Parent;
    ArrayLH<SlotPair> VArray;

    ASStringNode* GetSlotNameNode(AbsoluteIndex ind) const
    {
        if (ind < FirstOwnSlotNum)
        {
            return FUN_1420ac640(Parent, ind);
        }
        return VArray[ind.Get() - FirstOwnSlotNum].Key;
    }

    ASString GetSlotName(AbsoluteIndex ind) const;
};

ASString Slots::GetSlotName(AbsoluteIndex ind) const
{
    return ASString(GetSlotNameNode(ind));
}
}   // namespace f4m_1420ac5e0

// @f4 0x1420ac640
namespace f4m_1420ac640 {
// src: Scaleform GFx 4.3.28 public source (GPL-3), Src/GFx/AS3/AS3_Traits.h; names and layouts from that header and the PDB.

struct ASStringNode;

struct SlotInfo { char pad_0x28[0x28]; };

struct SlotPair {
    ASStringNode* Key;
    long long Prev;
    SlotInfo Value;
};

struct AbsoluteIndex {
    long long Index;
    unsigned int Get() const { return static_cast<unsigned int>(Index); }
    bool operator<(unsigned long long other) const
    {
        return Index < 0 ? true : static_cast<unsigned long long>(Index) < other;
    }
};

template<class T>
struct ArrayLH {
    T* Data;
    unsigned long long Size;
    unsigned long long Capacity;
    T& operator[](unsigned long long i) { return Data[i]; }
    const T& operator[](unsigned long long i) const { return Data[i]; }
};

struct Slots {
    unsigned long long FirstOwnSlotNum;
    const Slots* Parent;
    ArrayLH<SlotPair> VArray;

    ASStringNode* GetSlotNameNode(AbsoluteIndex ind) const;
};

ASStringNode* Slots::GetSlotNameNode(AbsoluteIndex ind) const
{
    if (ind < FirstOwnSlotNum)
    {
        return Parent->GetSlotNameNode(ind);
    }
    return VArray[ind.Get() - FirstOwnSlotNum].Key;
}
}   // namespace f4m_1420ac640

// @f4 0x1420ac760
namespace f4m_1420ac760 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};

class VM;
class VTable;

struct RefCountBaseGC_328 {
    char pad00[0x20];
    unsigned int RefCount; // +0x20
    void AddRef() {
        RefCount = (RefCount + 1) & 0x8FBFFFFFu;
    }
};

class Value {
public:
    struct VU {
        void* V1;
        void* V2;
        VU() {}
        VU(void* v) : V1(v) {}
    };

    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    VU Val;

    void AssignUnsafe(const Value& other);
};

class SlotInfo {
public:
    enum ValTarget {
        valGet = 0
    };
    CheckResult GetSlotValueUnsafe(VM& vm, Value& value, const Value& _this, const VTable* vt, ValTarget vtt) const;
};

struct PropRef_1420ac760 {
    unsigned __int64 PtrBits; // +0x00
    unsigned __int64 pad08;   // +0x08
    Value This;               // +0x10

    CheckResult GetSlotValueUnsafe_1420ac760(VM& vm, Value& value, const VTable* vt) const;
};

CheckResult PropRef_1420ac760::GetSlotValueUnsafe_1420ac760(VM& vm, Value& value, const VTable* vt) const {
    bool result = true;
    unsigned __int64 p = PtrBits;
    switch (p & 3) {
    case 0:
        result = reinterpret_cast<const SlotInfo*>(p)->GetSlotValueUnsafe(vm, value, This, vt, SlotInfo::valGet);
        break;
    case 1:
        value.AssignUnsafe(*reinterpret_cast<const Value*>(p & ~static_cast<unsigned __int64>(1)));
        break;
    case 2: {
        RefCountBaseGC_328* obj = reinterpret_cast<RefCountBaseGC_328*>(p & ~static_cast<unsigned __int64>(2));
        value.Flags = (value.Flags & ~0x13u) | 0xCu;
        value.Val = Value::VU(obj);
        if (obj) {
            obj->AddRef();
        }
        break;
    }
    default:
        break;
    }
    return result;
}

}
}
}
}   // namespace f4m_1420ac760

// @f4 0x1420ac830
namespace f4m_1420ac830 {
// src: PC_PDB_2019 0x1420ac830

namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
class VTable;

class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};

class Object {
public:
    char pad[0x20];
    unsigned int RefCount;

    void AddRef() {
        ++RefCount;
        RefCount &= ~0x70400000U;
    }
};

class Value {
public:
    struct Extra {
        unsigned __int64 pad;
    };
    union VU {
        Object* VObj;
        void* p[2];
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    void AssignUnsafe(const Value& other);
    void AssignUnsafe(Object* p) {
        Flags = (Flags & ~0x1FUL) | 12;
        VU v;
        v.VObj = p;
        value = v;
        if (p)
            p->AddRef();
    }
};

class SlotInfo {
public:
    enum ValTarget {
        vtDefault = 0
    };

    CheckResult GetSlotValueUnsafe(VM& vm, Value& value, const Value& _this, const VTable* vt, ValTarget vtt) const;
};

class PropRef {
public:
    union {
        const SlotInfo* pSI;
        Value* pValue;
        Object* pObject;
    };
    unsigned __int64 SlotIndex;
    Value This;

    const SlotInfo* GetAsSlotInfo() const {
        return pSI;
    }

    Value* GetAsValue() const {
        return (Value*)((unsigned __int64)pValue & ~1ULL);
    }

    Object* GetAsObject() const {
        return (Object*)((unsigned __int64)pObject & ~2ULL);
    }

    CheckResult GetSlotValueUnsafe(VM& vm, Value& value, SlotInfo::ValTarget vtt) const;
};

CheckResult PropRef::GetSlotValueUnsafe(VM& vm, Value& value, SlotInfo::ValTarget vtt) const {
    bool result = true;
    switch ((unsigned __int64)pSI & 3) {
    case 0:
        result = GetAsSlotInfo()->GetSlotValueUnsafe(vm, value, This, 0, vtt);
        break;
    case 1:
        value.AssignUnsafe(*GetAsValue());
        break;
    case 2:
        value.AssignUnsafe(GetAsObject());
        break;
    default:
        break;
    }
    return result;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420ac830
