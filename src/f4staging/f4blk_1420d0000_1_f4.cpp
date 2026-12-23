// src/f4staging/f4blk_1420d0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <new>

// @f4 0x1420d1140
namespace f4m_1420d1140 {
// src: PC_PDB_2019 0x1420d1140
// Scaleform::GFx::AS3::SetProperty(VM&, const Value& _this, const Multiname& prop_name, const Value& value)

namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* ptr); // +0x60
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int32_t RefCount; // +0x18

    void FUN_1421aca00(); // ASStringNode::ReleaseNode
};

namespace AS3
{
class VM;
class Multiname;
class VTable;
struct TypeInfo;

struct CheckResult
{
    bool Result;

    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
};

struct WeakProxy
{
    int32_t RefCount;
};

class Value;
}
}
}

extern Scaleform::MemoryHeap* DAT_146577eb0;
void FUN_1420c6890(Scaleform::GFx::AS3::Value* value); // Value::ReleaseInternal

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value); // +0x18
};

class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kThunkFunction = 9,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kNamespace = 15
    };

    uint32_t Flags;
    WeakProxy* pWeakProxy; // Bonus
    Object* VObj;
    void* V2;

    Value() : Flags(0), pWeakProxy(0) {}
    ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsObjectKind() const
    {
        switch (GetKind())
        {
        case kObject:
        case kClass:
        case kFunction:
        case kNamespace:
            return true;
        default:
            return false;
        }
    }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return VObj; }

    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
            {
                WeakProxy* proxy = pWeakProxy;
                if (--proxy->RefCount == 0)
                    DAT_146577eb0->Free(proxy);
            }
            else
                FUN_1420c6890(this);
        }
    }

    void FUN_142080fd0(const Value& other); // Value::Assign
};

class SlotInfo
{
public:
    CheckResult FUN_1420d2630(VM& vm, const Value& v, const Value& _this, const VTable* vt) const; // SetSlotValue
};

class PropRef
{
public:
    enum
    {
        kSlotInfo = 0,
        kAsValue = 1,
        kAsObject = 2
    };

    uintptr_t pSI;    // SlotInfo* or Value*, kind in the low two bits
    uint64_t SlotIndex;
    Value This;

    PropRef() : pSI(0), SlotIndex(0) {}

    bool IsAsValue() const { return (pSI & 1) != 0; }
    bool IsAsObject() const { return (pSI & 2) != 0; }

    bool IsFound() const
    {
        if (This.IsUndefined())
            return false;
        if (IsAsValue() && (pSI & ~uintptr_t(1)) == 0)
            return false;
        if (IsAsObject() && (pSI & ~uintptr_t(2)) == 0)
            return false;
        return true;
    }

    CheckResult SetSlotValue(VM& vm, const Value& v) const
    {
        bool result = true;
        switch (pSI & 3)
        {
        case kSlotInfo:
            result = reinterpret_cast<const SlotInfo*>(pSI)->FUN_1420d2630(vm, v, This, 0);
            break;
        case kAsValue:
            reinterpret_cast<Value*>(pSI & ~uintptr_t(1))->FUN_142080fd0(v);
            break;
        case kAsObject:
            result = false;
            break;
        }
        return result;
    }
};

void FUN_14209b410(PropRef& result, VM& vm, const Value& _this, const Multiname& mn, int attr); // FindObjProperty

class VM
{
public:
    class Error
    {
    public:
        int32_t ID;
        ASStringNode* Message;

        Error* FUN_14205fb80(int32_t id, VM& vm); // Error::Error
        void Destroy()
        {
            ASStringNode* node = Message;
            if (--node->RefCount == 0)
                node->FUN_1421aca00();
        }
    };

    void FUN_1420d8400(const Error& error, const TypeInfo& type); // ThrowErrorInternal
};
}
}
}

extern Scaleform::GFx::AS3::TypeInfo DAT_142ebdb48; // fl::ReferenceErrorTI

using namespace Scaleform::GFx::AS3;

CheckResult FUN_1420d1140(VM& vm, const Value& _this, const Multiname& prop_name, const Value& value)
{
    if (_this.IsObjectKind() && _this.GetObject())
        return _this.GetObject()->SetProperty(prop_name, value);

    PropRef prop;
    FUN_14209b410(prop, vm, _this, prop_name, 1);
    if (prop.IsFound())
        return prop.SetSlotValue(vm, value);

    VM::Error error;
    vm.FUN_1420d8400(*error.FUN_14205fb80(0x420, vm), DAT_142ebdb48);
    error.Destroy();
    return false;
}
}   // namespace f4m_1420d1140

// @f4 0x1420d1300
namespace f4m_1420d1300 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void vslot00();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void Free(void* block) throw();
};

extern MemoryHeap* DAT_146577eb0;

namespace GFx
{
class ASStringNode
{
public:
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode() throw();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    uint32_t RefCount;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3
{
class Object;
class Traits;
class VM;
class VTable;
class Multiname;
struct TypeInfo;

namespace Instances
{
namespace fl
{
class Namespace;
}
}

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    bool Result;
};

struct WeakProxy
{
    uint32_t RefCount;
};

class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kThunkClosure = 9,
        kObject = 12
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    KindType GetKind() const { return KindType(Flags & 0x1f); }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsRefCounted() const { return GetKind() > kThunkClosure; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void ReleaseWeakRef()
    {
        WeakProxy* proxy = Bonus;
        if (--proxy->RefCount == 0)
            DAT_146577eb0->Free(proxy);
    }

    void Assign(const Value& other) throw();

private:
    friend class ObjectValue;
    void ReleaseInternal() throw();

public:

    unsigned long Flags;
    WeakProxy* Bonus;
    void* VObj;
    void* VObj2;
};

// A Value that adopts a reference already taken on its object and drops it when it goes out of scope.
class ObjectValue
{
public:
    explicit ObjectValue(Object* obj) : Flags(Value::kObject), Bonus(0), VObj(obj) {}
    ~ObjectValue() { ((Value*)this)->ReleaseInternal(); }
    const Value& AsValue() const { return *(const Value*)this; }

    unsigned long Flags;
    WeakProxy* Bonus;
    Object* VObj;
    void* VObj2;
};

class SlotInfo
{
public:
    enum Attribute
    {
        aNone = 0
    };

    CheckResult SetSlotValue(VM& vm, const Value& v, const Value& _this, const VTable* vt = 0) const throw();
};

class PropRef
{
public:
    PropRef() : pSI(0), SlotIndex(0) {}

    bool IsAsValue() const { return (uint64_t(pSI) & 1) != 0; }
    bool IsDynamic() const { return (uint64_t(pSI) & 2) != 0; }
    Value* GetAsValue() const { return (Value*)(uint64_t(pSI) & ~uint64_t(1)); }
    const SlotInfo* GetAsDynamic() const { return (const SlotInfo*)(uint64_t(pSI) & ~uint64_t(2)); }

    operator bool() const
    {
        if (This.IsUndefined())
            return false;
        if (IsAsValue() && GetAsValue() == 0)
            return false;
        if (IsDynamic() && GetAsDynamic() == 0)
            return false;
        return true;
    }

    CheckResult SetSlotValue(VM& vm, const Value& v) const
    {
        bool result = true;
        switch (uint64_t(pSI) & 3)
        {
        case 0:
            result = pSI->SetSlotValue(vm, v, This).Result;
            break;
        case 1:
            GetAsValue()->Assign(v);
            break;
        case 2:
            result = false;
            break;
        }
        return result;
    }

    const SlotInfo* pSI;
    uint64_t SlotIndex;
    Value This;
};

enum FindPropAttr
{
    FindGet,
    FindSet,
    FindCall
};

void FindObjProperty(PropRef& result, VM& vm, const Value& scope, const Multiname& mn, FindPropAttr attr) throw();

class Multiname
{
public:
    const Value& GetName() const { return Name; }
    bool ContainsNamespace(const Instances::fl::Namespace& ns) const throw();

    int Kind;
    void* Obj;
    Value Name;
};

extern const TypeInfo DAT_142ebdb48;

class VM
{
public:
    enum ErrorID
    {
        eWriteSealedError = 1056
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();

        ErrorID ID;
        ASString Message;
    };

    const Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
    void ThrowReferenceError(const Error& e) { ThrowErrorInternal(e, DAT_142ebdb48); }

private:
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti) throw();

public:

    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    Instances::fl::Namespace* PublicNamespace;
};

class Traits
{
public:
    bool IsFlagSet(int n) const { return (uint8_t(Flags >> n) & 1) != 0; }
    bool IsDynamic() const { return IsFlagSet(1); }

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
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    uint64_t Flags;
    void* unk78;
    VM* pVM;
};

class GASRefCountBase
{
public:
    virtual ~GASRefCountBase();

    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }

    void* pRCC;
    void* pNext;
    void* pPrev;
    uint32_t RefCount;
};

class Object : public GASRefCountBase
{
public:
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v,
                                         SlotInfo::Attribute a = SlotInfo::aNone) throw();
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);

    VM& GetVM() const { return *pTraits->pVM; }
    bool IsDynamic() const { return pTraits->IsDynamic(); }

    Traits* pTraits;
};

// src: PC_PDB_2019 0x1420d1300
CheckResult Object::SetProperty(const Multiname& prop_name, const Value& value)
{
    VM& vm = GetVM();
    PropRef prop;
    // Q14: the reference is taken before the VM is read again, and the Value holding this is built after that read.
    AddRef();
    {
        VM& lookupVM = GetVM();
        FindObjProperty(prop, lookupVM, ObjectValue(this).AsValue(), prop_name, FindSet);
    }

    if (prop)
        return prop.SetSlotValue(vm, value);

    if (IsDynamic() && prop_name.ContainsNamespace(vm.GetPublicNamespace()))
    {
        AddDynamicSlotValuePair(prop_name.GetName(), value);
        return true;
    }

    vm.ThrowReferenceError(VM::Error(VM::eWriteSealedError, vm));
    return false;
}
}
}
}

}   // namespace f4m_1420d1300

// @f4 0x1420d1dc0
namespace f4m_1420d1dc0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

    typedef __int64 SPInt;

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class StringDataPtr
    {
    public:
        StringDataPtr(const char* pstr, UPInt sz) : pStr(pstr), Size(sz) {}

        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }
        SPInt FindLastChar(char c, UPInt initialPos = ~UPInt(0)) const;
        StringDataPtr GetTrimLeft(UPInt size) const
        {
            const UPInt lsize = Alg::Min(Size, size);
            return StringDataPtr(pStr + lsize, Size - lsize);
        }

        const char* pStr;
        UPInt Size;
    };

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        enum AddRefType { AddRef };
        Pickable(T* p, AddRefType) : pV(p)
        {
            if (pV)
                pV->AddRef();
        }
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASConstString
        {
        public:
            ASConstString(ASStringNode* pnode) : pNode(pnode) {}

            UPInt GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
            const char* ToCStr() const { return pNode->pData; }
            ASStringNode* SubstringNode(int start, int end) const;

            ASStringNode* pNode;
        };

        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* pnode) : ASConstString(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : ASConstString(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, UInt32 stringFlags = 0) { return ASString(CreateConstStringNode(pstr, length, stringFlags)); }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
        };

        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release()
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                void* unk00[4];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}

                SPtr& operator=(const Pickable<T>& v) { return Pick(v.GetPtr()); }
                // SPtr<T>::SetPtr: the symbol map only names the identical-code-folded SPtr<GASRefCountBase> copy
                SPtr& FUN_1420d1930(T* p);
                SPtr& operator=(T* p) { return FUN_1420d1930(p); }
                SPtr& SetPtr(T* p);
                SPtr& Pick(T* p)
                {
                    if (p != pObject)
                    {
                        Release();
                        pObject = p;
                    }
                    return *this;
                }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class NamespaceSet : public GASRefCountBase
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

            class Traits
            {
            public:
                // Traits flag bit 5 clear: an instance (not a class) traits
                bool IsInstanceTraits() const { return ((unsigned char)~(unsigned char)((unsigned __int64)Flags >> 5) & 1) != 0; }
                enum { Traits_QName = 12 };
                int GetTraitsType() const { return TraitsType; }

                void* unk00[14];
                __int64 Flags;
                int TraitsType;
            };

            // stand-in: only the traits pointer is reached here
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                void* unk00[5];
                Traits* pTraits;
            };

            struct WeakProxy
            {
                int RefCount;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                Value() : Flags(kUndefined), Bonus() {}

                static const Value& GetUndefined();

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                // object-kind test written as a switch (compiles to add eax,-0xc)
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                Object* GetObject() const { return (Object*)value.VS.p1; }
                void AssignUnsafe(const Value& other);
                const ASString& AsString() const { return reinterpret_cast<const ASString&>(value.VS.p1); }
                __declspec(noalias) void Assign(const ASString& v);
                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

                unsigned Flags;
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value DAT_146577d08;
extern unsigned int DAT_146577d28;
void __cdecl FUN_142c01110();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            inline const Value& Value::GetUndefined()
            {
                if (!(DAT_146577d28 & 1))
                {
                    DAT_146577d28 |= 1;
                    ::new (&DAT_146577d08) Value();
                    atexit(FUN_142c01110);
                }
                return DAT_146577d08;
            }

            namespace Abc
            {
                enum NamespaceKind
                {
                    NS_Public = 0
                };

                enum MultinameKind
                {
                    MN_QName = 0,
                    MN_RTNS = 2,
                    MN_RTName = 4,
                    // set when the name was written with a leading '@'
                    MN_Attr = 8
                };
            }

            namespace InstanceTraits
            {
                namespace fl
                {
                    class Namespace
                    {
                    public:
                        Pickable<Instances::fl::Namespace> MakeInternedInstance(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix);
                    };
                }
            }

            namespace ClassTraits
            {
                namespace fl
                {
                    // stand-in: only the instance traits pointer is reached here
                    class Namespace
                    {
                    public:
                        InstanceTraits::fl::Namespace& GetInstanceTraits() const { return *ITraits; }

                        void* unk00[25];
                        InstanceTraits::fl::Namespace* ITraits;
                    };
                }
            }

            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            struct TypeInfo
            {
                void* unk00[2];
                const char* Name;
                const char* PkgName;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                ClassTraits::fl::Namespace& GetClassTraitsNamespace() const { return *TraitsNamespace.pObject; }
                Pickable<Instances::fl::Namespace> MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const;

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[50];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                void* unk1b0[6];
                SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
            };

            inline Pickable<Instances::fl::Namespace> MakePickable(Instances::fl::Namespace* p)
            {
                if (p)
                    p->AddRef();
                return Pickable<Instances::fl::Namespace>(p);
            }

            inline Pickable<Instances::fl::Namespace> VM::MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const
            {
                if (uri.IsEmpty())
                    return Pickable<Instances::fl::Namespace>(&GetPublicNamespace(), Pickable<Instances::fl::Namespace>::AddRef);
                InstanceTraits::fl::Namespace& itr = GetClassTraitsNamespace().GetInstanceTraits();
                return itr.MakeInternedInstance(kind, uri, Value::GetUndefined());
            }

            namespace Abc
            {
                class Multiname
                {
                public:
                    int GetKind() const { return Kind; }
                    int GetNameInd() const { return NameIndex; }
                    int GetNamespaceInd() const { return NamespaceIndex; }
                    bool IsAnyType() const { return Kind == MN_QName && NameIndex == 0 && NamespaceIndex == 0; }

                    int NamespaceIndex;
                    int NamespaceSetIndex;
                    int NameIndex;
                    int Kind;
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the local name and the namespace are reached here
                    class QName : public AS3::Object
                    {
                    public:
                        const ASString& GetLocalName() const { return LocalName; }
                        Namespace* GetNamespace() const { return pNamespace; }

                        void* unk30[2];
                        ASString LocalName;
                        Namespace* pNamespace;
                    };
                }
            }

            class VMFile
            {
            public:
                ASString GetInternedString(UPInt ind);
                Instances::fl::Namespace& GetInternedNamespace(UPInt ind);
                NamespaceSet& GetInternedNamespaceSet(UPInt ind);
            };

            class Multiname
            {
            public:
                void SetRTNameUnsafe(const Value& nameVal);

                __forceinline void PostProcessName()
                {
                    if (Name.IsString())
                    {
                        const ASString str = Name.AsString();
                        if (!str.IsEmpty() && str.ToCStr()[0] == '@')
                        {
                            Kind |= Abc::MN_Attr;
                            ASStringNode* node = str.SubstringNode(1, (int)str.GetSize());
                            node->AddRef();
                            {
                                ASStringNode* view = node;
                                Name.Assign(reinterpret_cast<const ASString&>(view));
                            }
                            node->Release();
                        }
                    }
                }

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            inline bool IsQNameObject(const Value& v)
            {
                return v.IsObjectKind() && v.GetObject() && v.GetObject()->GetTraits().GetTraitsType() == Traits::Traits_QName &&
                       v.GetObject()->GetTraits().IsInstanceTraits();
            }

            // src: PC_PDB_2019 0x1420d1dc0
            void Multiname::SetRTNameUnsafe(const Value& nameVal)
            {
                if (IsQNameObject(nameVal))
                {
                    const Instances::fl::QName* qn = static_cast<const Instances::fl::QName*>(nameVal.GetObject());
                    Name.Assign(qn->GetLocalName());
                    Obj.SetPtr(qn->GetNamespace());
                    Kind &= ~(Abc::MN_RTNS | Abc::MN_RTName);
                }
                else
                {
                    Name.AssignUnsafe(nameVal);
                    PostProcessName();
                }
            }
        }
    }
}
}   // namespace f4m_1420d1dc0
