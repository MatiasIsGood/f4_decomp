// src/f4staging/f4blk_1420c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x1420c51b0
namespace f4m_1420c51b0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct TypeInfo {
    unsigned __int64 Flags;        // +0x00
    unsigned int InstanceSize;     // +0x08
    unsigned short ClassMethodNum; // +0x0c
    const char* Name;              // +0x10
    const char* PkgName;           // +0x18
    const TypeInfo* Parent;        // +0x20
    const TypeInfo* Implements[1]; // +0x28
};

struct ClassInfo {
    const TypeInfo* Type;          // +0x00
    void* Factory;                 // +0x08
    const void* Members[4];        // +0x10..0x2f
};

struct ThunkInfo {
    char data[0x30];
};

extern const ClassInfo DAT_142ebce88;
extern const ThunkInfo DAT_143866690[3];
extern const ThunkInfo DAT_142eaef90[3];
extern const char DAT_142c4bb83[];

class Traits {
protected:
    char pad00[0x58];
    unsigned __int64 SlotCount;

    void Add2VT(const ClassInfo& ci, const ThunkInfo& ti) throw();
public:
    void RegisterSlots_1420c51b0();
};

void Traits::RegisterSlots_1420c51b0() {
    for (unsigned int i = 0; i < 3; ++i) {
        Add2VT(DAT_142ebce88, DAT_143866690[i]);
    }
    TypeInfo ti = { 0, 0, 0, DAT_142c4bb83, DAT_142c4bb83, 0 };
    ClassInfo ci = { &ti, 0 };
    for (unsigned int i = 0; i < 3; ++i) {
        Add2VT(ci, DAT_142eaef90[i]);
    }
    SlotCount += 6;
}

}
}
}
}   // namespace f4m_1420c51b0

// @f4 0x1420c5860
namespace f4m_1420c5860 {
// src: PC_PDB_2019 0x1420c5860 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, members Data, Size and Policy; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (class template, members Data, Size and Policy, GetSize, operator[])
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
        struct ASStringNode;

        // src: PDB 1.10.155 (class, member pNode, operator==)
        class ASString
        {
        public:
            bool operator==(const ASString& other) const { return pNode == other.pNode; }

            ASStringNode* pNode;
        };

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

            namespace ClassTraits
            {
                class Traits;
            }

            // src: PDB 1.10.155 (class template, base members RefCount; the gap holds the state word)
            class GASRefCountBase
            {
            public:
                virtual ~GASRefCountBase();

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, members Kind, IsInterface, VMRef and Uri); the members after Uri
                    // are one gap
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;
                        VM& VMRef;
                        ASString Uri;
                        unsigned char unknown048[0x30];
                    };
                }
            }

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }

            private:
                mutable T* pObject;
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

            // src: PDB 1.10.155 (class, the bit fields and members, the enumeration BindingType, IsValidCodeBT,
            // GetNamespace, GetBindingType)
            class SlotInfo
            {
            public:
                enum BindingType
                {
                    BT_Unknown = 0,
                    BT_ValueArray = 1,
                    BT_Value = 2,
                    BT_ObjectAS = 3,
                    BT_ObjectCpp = 4,
                    BT_Boolean = 5,
                    BT_Int = 6,
                    BT_UInt = 7,
                    BT_Number = 8,
                    BT_String = 9,
                    BT_ConstChar = 10,
                    BT_Code = 11,
                    BT_Get = 12,
                    BT_Set = 13,
                    BT_GetSet = 14
                };

                static bool IsValidCodeBT(BindingType bt) { return bt == BT_Unknown || bt >= BT_Code; }

                const Instances::fl::Namespace& GetNamespace() const { return *pNs; }
                BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }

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
            // FindSlotInfoIndex)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

            protected:
                AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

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

            // src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, members FirstOwnSlotInd, GetSlotInfo,
            // RegisterWithVT, Add2VT, UpdateVT, UpdateVT4IM and GetNewBT; the rest as gaps)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }

            protected:
                CheckResult RegisterWithVT(const ASString& mn_name, const SlotInfo& nsi, const Value& v, SlotInfo::BindingType bt);

            private:
                void Add2VT(const ASString& mn_name, const Instances::fl::Namespace& mn_ns, const SlotInfo& nsi, const Value& v, SlotInfo::BindingType bt);
                void UpdateVT(const SlotInfo& si, const Value& v, SlotInfo::BindingType new_bt);
                void UpdateVT4IM(const ASString& mn_name, const Instances::fl::Namespace& mn_ns, const Value& v, SlotInfo::BindingType bt);
                static SlotInfo::BindingType GetNewBT(SlotInfo::BindingType bt, SlotInfo::BindingType new_bt);

                AbsoluteIndex FirstOwnSlotInd;
                unsigned char unknown060[0x68];
            };

            // src: PC_PDB_2019 0x1420a8f50 (function name, parameter names)
            // @f4-second-body 0x1420a8f50
            // written after the Scaleform GFx 4.3 source
            SlotInfo::BindingType Traits::GetNewBT(SlotInfo::BindingType bt, SlotInfo::BindingType new_bt)
            {
                if ((bt == SlotInfo::BT_Get && new_bt == SlotInfo::BT_Set) || (bt == SlotInfo::BT_Set && new_bt == SlotInfo::BT_Get))
                    bt = SlotInfo::BT_GetSet;

                return bt;
            }

            // src: PC_PDB_2019 0x1420c5860 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            CheckResult Traits::RegisterWithVT(const ASString& mn_name, const SlotInfo& nsi, const Value& v, SlotInfo::BindingType bt)
            {
                bool registered = false;
                const Instances::fl::Namespace& nsRef = nsi.GetNamespace();
                AbsoluteIndex ind = FindSlotInfoIndex(mn_name, nsRef);

                if (ind.IsValid())
                {
                    // an overridden method
                    const SlotInfo& slotRec = GetSlotInfo(ind);
                    const SlotInfo::BindingType curType = slotRec.GetBindingType();

                    if (SlotInfo::IsValidCodeBT(curType))
                    {
                        const SlotInfo::BindingType mergedType = GetNewBT(curType, bt);

                        if (mergedType != bt)
                            Add2VT(mn_name, nsRef, slotRec, v, bt);
                        else
                        {
                            UpdateVT4IM(mn_name, nsRef, v, bt);

                            UpdateVT(slotRec, v, bt);
                        }

                        registered = true;
                    }
                }
                else
                {
                    Add2VT(mn_name, nsRef, nsi, v, bt);
                    registered = true;
                }

                return registered;
            }
        }
    }
}
}   // namespace f4m_1420c5860

// @f4 0x1420c59b0
namespace f4m_1420c59b0 {
void FUN_1420c59b0(int64_t argument1,int64_t argument2)
{
  if ((*(uint8_t *)(argument2 + 0x23) & 1) != 0) {
    *(uint64_t *)(*(int64_t *)(argument2 + 0x18) + 0x10) = *(uint64_t *)(argument2 + 0x10);
    *(uint64_t *)(*(int64_t *)(argument2 + 0x10) + 0x18) = *(uint64_t *)(argument2 + 0x18);
    *(uint64_t *)(argument2 + 0x18) =
         *(uint64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x80) + 0x10) + 0x18);
    *(uint64_t *)(argument2 + 0x10) = *(uint64_t *)(*(int64_t *)(argument1 + 0x80) + 0x10);
    *(int64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x80) + 0x10) + 0x18) = argument2;
    *(int64_t *)(*(int64_t *)(argument1 + 0x80) + 0x10) = argument2;
  }
  return;
}
}   // namespace f4m_1420c59b0

// @f4 0x1420c5a10
namespace f4m_1420c5a10 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value { public: unsigned __int64 storage[4]; };
class VSBase { public: Value* pCurrent; Value* pStack; void Release0(); };
// src: PC_PDB_2019 0x1420c5a10
void VSBase::Release0() { --pCurrent; }
} } }
}   // namespace f4m_1420c5a10

// @f4 0x1420c5a20
namespace f4m_1420c5a20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};


void* FUN_1420c5a20(Object* apArg1)
{
    void* value = apArg1->m0;
    apArg1->m8 = 0;
    return value;
}
}   // namespace f4m_1420c5a20

// @f4 0x1420c5a30
namespace f4m_1420c5a30 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};


void* FUN_1420c5a30(Object* apArg1)
{
    void* value = apArg1->m0;
    apArg1->m8 = 0;
    return value;
}
}   // namespace f4m_1420c5a30

// @f4 0x1420c5a40
namespace f4m_1420c5a40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};


void* FUN_1420c5a40(Object* apArg1)
{
    void* value = apArg1->m0;
    apArg1->m8 = 0;
    return value;
}
}   // namespace f4m_1420c5a40

// @f4 0x1420c5a50
namespace f4m_1420c5a50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};


void* FUN_1420c5a50(Object* apArg1)
{
    void* value = apArg1->m0;
    apArg1->m8 = 0;
    return value;
}
}   // namespace f4m_1420c5a50

// @f4 0x1420c5a60
namespace f4m_1420c5a60 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};


void* FUN_1420c5a60(Object* apArg1)
{
    void* value = apArg1->m0;
    apArg1->m8 = 0;
    return value;
}
}   // namespace f4m_1420c5a60

// @f4 0x1420c5a70
namespace f4m_1420c5a70 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};


void* FUN_1420c5a70(Object* apArg1)
{
    void* value = apArg1->m0;
    apArg1->m8 = 0;
    return value;
}
}   // namespace f4m_1420c5a70

// @f4 0x1420c5a80
namespace f4m_1420c5a80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};


void* FUN_1420c5a80(Object* apArg1)
{
    void* value = apArg1->m0;
    apArg1->m8 = 0;
    return value;
}
}   // namespace f4m_1420c5a80

// @f4 0x1420c5a90
namespace f4m_1420c5a90 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};


void* FUN_1420c5a90(Object* apArg1)
{
    void* value = apArg1->m0;
    apArg1->m8 = 0;
    return value;
}
}   // namespace f4m_1420c5a90

// @f4 0x1420c5aa0
namespace f4m_1420c5aa0 {
struct RefCounted_1420c65f0;

struct Counter_1420c5aa0
{
    uint8_t unk00[0x20];
    uint32_t count;
};
void FUN_1420c6790(RefCounted_1420c65f0*);

void FUN_1420c5aa0(Counter_1420c5aa0* self)
{
    uint32_t count = self->count;
    if ((count & 0x3fffff) != 0)
    {
        self->count = count - 1;
        FUN_1420c6790((RefCounted_1420c65f0*)self);
    }
}
}   // namespace f4m_1420c5aa0

// @f4 0x1420c5ac0
namespace f4m_1420c5ac0 {
// src: PC_PDB_2019 0x1420c5ac0 (Scaleform::GFx::AS3, SPtr, Instances::fl::Namespace: names in the target's decorated
// name), 0x1420c5aa0 (RefCountBaseGC::Release), 0x1420b51d0 (IsRefCntZero), 0x14208b530 (Decrement),
// 0x1420c6790 (ReleaseInternal)
// src: PDB 1.10.155 (GASRefCountBase, the RefCount field and SPtr's pObject field)
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

template <class T> class SPtr;

template <int>
class RefCountBaseGC
{
    // SPtr is a friend: it calls RefCountBaseGC's private members (inferred from the access).
    template <class C> friend class SPtr;

private:
    bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
    unsigned int Decrement() const { return --RefCount & 0x3fffff; }
    void ReleaseInternal() const;

    void Release() const
    {
        if (IsRefCntZero())
            return;
        Decrement();
        ReleaseInternal();
    }

    uint8_t unknown000[0x20];
    mutable unsigned long RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
class Namespace : public GASRefCountBase
{
};
}
}

template <class T>
class SPtr
{
private:
    void Release();

    T* pObject;
};

template <>
void SPtr<const Instances::fl::Namespace>::Release()
{
    if (pObject)
    {
        if ((uintptr_t)pObject & 1)
            pObject = (const Instances::fl::Namespace*)((uintptr_t)pObject - 1);
        else
            pObject->Release();
    }
}

}
}
}
}   // namespace f4m_1420c5ac0

// @f4 0x1420c5af0
namespace f4m_1420c5af0 {
// src: PC_PDB_2019 0x1420c5af0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5af0(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5af0

// @f4 0x1420c5b20
namespace f4m_1420c5b20 {
// src: PC_PDB_2019 0x1420c5b20

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5b20(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5b20

// @f4 0x1420c5b50
namespace f4m_1420c5b50 {
struct Counter_1420c65c0;

struct RefCounted_1420c5b50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;      
};

struct Handle_1420c5b50
{
    uintptr_t value;   
};
void FUN_1421aca00(Counter_1420c65c0*);

void FUN_1420c5b50(Handle_1420c5b50* handle)
{
    uintptr_t value = handle->value;
    if (value == 0)
        return;

    if (value & 1)
    {
        handle->value = value - 1;
        return;
    }

    RefCounted_1420c5b50* object = (RefCounted_1420c5b50*)value;
    if (--object->refCount == 0)
        FUN_1421aca00((Counter_1420c65c0*)object);
}
}   // namespace f4m_1420c5b50

// @f4 0x1420c5b80
namespace f4m_1420c5b80 {
// src: PC_PDB_2019 0x1420c5b80

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5b80(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5b80

// @f4 0x1420c5bb0
namespace f4m_1420c5bb0 {
// src: PC_PDB_2019 0x1420c5bb0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5bb0(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5bb0

// @f4 0x1420c5be0
namespace f4m_1420c5be0 {
// src: PC_PDB_2019 0x1420c5be0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5be0(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5be0

// @f4 0x1420c5c10
namespace f4m_1420c5c10 {
// src: PC_PDB_2019 0x1420c5c10

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5c10(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5c10

// @f4 0x1420c5c40
namespace f4m_1420c5c40 {
// src: PC_PDB_2019 0x1420c5c40

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5c40(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5c40

// @f4 0x1420c5c70
namespace f4m_1420c5c70 {
// src: PC_PDB_2019 0x1420c5c70

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5c70(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5c70

// @f4 0x1420c5ca0
namespace f4m_1420c5ca0 {
// src: PC_PDB_2019 0x1420c5ca0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5ca0(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5ca0

// @f4 0x1420c5cd0
namespace f4m_1420c5cd0 {
// src: PC_PDB_2019 0x1420c5cd0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5cd0(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5cd0

// @f4 0x1420c5d00
namespace f4m_1420c5d00 {
// src: PC_PDB_2019 0x1420c5d00

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5d00(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5d00

// @f4 0x1420c5d30
namespace f4m_1420c5d30 {
// src: PC_PDB_2019 0x1420c5d30

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5d30(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5d30

// @f4 0x1420c5d60
namespace f4m_1420c5d60 {
struct Outer_1420c12a0;
void FUN_14210ecb0(Outer_1420c12a0*);

struct Handle_1420c5d60
{
    uintptr_t value;
};

void FUN_1420c5d60(Handle_1420c5d60* handle)
{
    uintptr_t value = handle->value;
    if (value == 0)
        return;
    if (value & 1)
    {
        handle->value = value - 1;
        return;
    }
    FUN_14210ecb0((Outer_1420c12a0*)((void*)value));
}
}   // namespace f4m_1420c5d60

// @f4 0x1420c5d80
namespace f4m_1420c5d80 {
// src: PC_PDB_2019 0x1420c5d80

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5d80(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5d80

// @f4 0x1420c5db0
namespace f4m_1420c5db0 {
// src: PC_PDB_2019 0x1420c5db0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5db0(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5db0

// @f4 0x1420c5de0
namespace f4m_1420c5de0 {
// src: PC_PDB_2019 0x1420c5de0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5de0(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5de0

// @f4 0x1420c5e10
namespace f4m_1420c5e10 {
// src: PC_PDB_2019 0x1420c5e10

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5e10(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5e10

// @f4 0x1420c5e40
namespace f4m_1420c5e40 {
// src: PC_PDB_2019 0x1420c5e40

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace InstanceTraits
{
class Function;
}

template <int N>
class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

private:
    template <class>
    friend class SPtr;

    void ReleaseRef()
    {
        if ((RefCount & 0x3FFFFF) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

    void ReleaseInternal() const;

    void* pCollector;
    void* pPrev;
    void* pNext;
    unsigned int RefCount;
};

namespace InstanceTraits
{
class Function : public RefCountBaseGC<328>
{
};
}

template <class T>
class SPtr
{
private:
    void Release();

    T* pObject;
};

template <class T>
void SPtr<T>::Release()
{
    if (!pObject)
        return;
    if ((unsigned __int64)pObject & 1)
    {
        pObject = (T*)((unsigned __int64)pObject - 1);
        return;
    }
    pObject->ReleaseRef();
}

template class SPtr<InstanceTraits::Function>;
}
}
}
}   // namespace f4m_1420c5e40

// @f4 0x1420c5e70
namespace f4m_1420c5e70 {
// src: PC_PDB_2019 0x1420c5e70

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5e70(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5e70

// @f4 0x1420c5ea0
namespace f4m_1420c5ea0 {
// src: PC_PDB_2019 0x1420c5ea0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5ea0(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5ea0

// @f4 0x1420c5ed0
namespace f4m_1420c5ed0 {
// src: PC_PDB_2019 0x1420c5ed0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5ed0(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5ed0

// @f4 0x1420c5f00
namespace f4m_1420c5f00 {
// src: PC_PDB_2019 0x1420c5f00

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5f00(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5f00

// @f4 0x1420c5f30
namespace f4m_1420c5f30 {
// src: PC_PDB_2019 0x1420c5f30

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5f30(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5f30

// @f4 0x1420c5f60
namespace f4m_1420c5f60 {
// src: PC_PDB_2019 0x1420c5f60

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5f60(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5f60

// @f4 0x1420c5f90
namespace f4m_1420c5f90 {
// src: PC_PDB_2019 0x1420c5f90

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5f90(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5f90

// @f4 0x1420c5fc0
namespace f4m_1420c5fc0 {
// src: PC_PDB_2019 0x1420c5fc0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target_1420c5fc0(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace f4m_1420c5fc0

// @f4 0x1420c5ff0
namespace f4m_1420c5ff0 {
namespace Scaleform { namespace GFx { namespace AS3 {

// The garbage-collected reference count of AS3 objects.
template <int Stat>
class RefCountBaseGC {
public:
    enum { RefCount_Mask = 0x3fffff };

    void Release() const
    {
        if ((RefCount & RefCount_Mask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;   // 0x20
};

class Object : public RefCountBaseGC<328> {};

namespace Instances { namespace fl_gfx {
class MouseCursorEvent : public AS3::Object {};
} }

// A strong reference to a garbage-collected object; the low bit marks a pointer that is not owned.
template <class T>
class SPtr {
private:
    // src: PC_PDB_2019 0x1420c5ff0
    void Release()
    {
        if (pObject) {
            if ((size_t)pObject & 1)
                pObject = (T*)((size_t)pObject - 1);
            else
                pObject->Release();
        }
    }

public:
    T* pObject;
};

template void SPtr<Instances::fl_gfx::MouseCursorEvent>::Release();

} } }
}   // namespace f4m_1420c5ff0
