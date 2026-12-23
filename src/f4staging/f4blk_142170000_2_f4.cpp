// src/f4staging/f4blk_142170000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x142172060
namespace f4m_142172060 {
namespace Scaleform {

struct ArrayDefaultPolicy;
template<class T, int SID, class SizePolicy> class ArrayLH;
template<class C, class HashF, class AltHashF, int SID, class Entry> class HashSetDH;
template<class C> class FixedSizeHash;
template<class C, class HashF> class HashsetCachedEntry;
class StringBuffer;

template<class T>
class Pickable
{
public:
    T* pV;
};

namespace GFx {

struct ASStringNode
{
    const char* pData;
    class ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;

    void ReleaseNode();
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class VM;
class Traits;
class Multiname;
class PropRef;
class SlotInfo;
class GlobalSlotIndex;
class AbsoluteIndex;
class NamespaceArray;
template<int Stat> class RefCountCollector;
namespace Instances { namespace fl { class Namespace; class XML; class XMLList; class QName; } }

enum Boolean3 { undefined3, true3, false3 };   // enumerator names and order inferred

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
private:
    bool Result;
};

template<int Stat>
class RefCountBaseGC
{
public:
    enum { Mask_RefCount = 0x3FFFFF };

    virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc,
        void (*op)(RefCountCollector<Stat>* prcc, const RefCountBaseGC<Stat>** pchild)) const;
    virtual ~RefCountBaseGC();

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

protected:
    virtual void Finalize_GC();

private:
    void ReleaseInternal() const;

    // Collector list links; names follow the Scaleform SDK.
    mutable const RefCountBaseGC<Stat>* pNext;
    mutable const RefCountBaseGC<Stat>* pPrev;
    mutable RefCountCollector<Stat>* pRCC;
    mutable unsigned int RefCount;
};

template<class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject)
        {
            if (((size_t)pObject & 1) == 0)
                pObject->Release();
        }
    }

    SPtr& operator=(Pickable<T> other);
    T& operator*() const { return *pObject; }

    T* pObject;
};

class Value
{
public:
    // Kind numbers used here: 0 undefined, 10 string, 12..15 object kinds (names inferred).
    enum KindType
    {
        kUndefined = 0,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15
    };
    enum { kWeakRefBit = 9 };

    ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsString() const { return GetKind() == kString; }
    bool IsObjectStruct() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
    bool IsNull() const { return (IsObjectStruct() || IsString()) && value.VS._1.VObj == NULL; }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> kWeakRefBit) & 1) != 0; }

    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    unsigned long Flags;
    union Extra { void* pWeakProxy; } Bonus;   // member name inferred
    union VU
    {
        struct VSType
        {
            union { void* VObj; } _1;
            union { void* VObj; } _2;
        } VS;
    } value;

private:
    void ReleaseWeakRef();
    void ReleaseInternal();
};

class Multiname
{
public:
    Multiname(VM& vm, const Value& v);

    int Kind;
    SPtr<Instances::fl::Namespace> Obj;
    Value Name;
};

class VM
{
public:
    enum ErrorID { eInvalidArgumentError = 0x5E4 };   // inferred name

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID ID;
        ASString Message;
    };

    bool IsException() const { return HandleException; }
    void ThrowUninitializedError(const Error& e);

    virtual ~VM();
    void* uiUnknown08;   // meaning unknown
    void* uiUnknown10;   // meaning unknown
    void* uiUnknown18;   // meaning unknown
    void* uiUnknown20;   // meaning unknown
    void* uiUnknown28;   // meaning unknown
    void* uiUnknown30;   // meaning unknown
    void* uiUnknown38;   // meaning unknown
    void* uiUnknown40;   // meaning unknown
    void* uiUnknown48;   // meaning unknown
    void* uiUnknown50;   // meaning unknown
    void* uiUnknown58;   // meaning unknown
    void* uiUnknown60;   // meaning unknown
    void* uiUnknown68;   // meaning unknown
    void* uiUnknown70;   // meaning unknown
    void* uiUnknown78;   // meaning unknown
    void* uiUnknown80;   // meaning unknown
    void* uiUnknown88;   // meaning unknown
    void* uiUnknown90;   // meaning unknown
    void* uiUnknown98;   // meaning unknown
    void* uiUnknownA0;   // meaning unknown
    bool HandleException;   // A8, name inferred
};

class Traits : public RefCountBaseGC<328>
{
public:
    VM& GetVM() const { return *pVM; }

    void* uiUnknown28;   // meaning unknown
    void* uiUnknown30;   // meaning unknown
    void* uiUnknown38;   // meaning unknown
    void* uiUnknown40;   // meaning unknown
    void* uiUnknown48;   // meaning unknown
    void* uiUnknown50;   // meaning unknown
    void* uiUnknown58;   // meaning unknown
    void* uiUnknown60;   // meaning unknown
    void* uiUnknown68;   // meaning unknown
    void* uiUnknown70;   // meaning unknown
    void* uiUnknown78;   // meaning unknown
    VM* pVM;             // 80
};

class SlotInfo { public: enum Attribute { aDontEnum }; };   // enumerator name inferred

class Object : public RefCountBaseGC<328>
{
public:
    Traits& GetTraits() const { return *pTraits.pObject; }
    VM& GetVM() const { return GetTraits().GetVM(); }

protected:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
public:
    virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
    virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
protected:
    virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
    virtual CheckResult DeleteProperty(const Multiname& prop_name);
public:
    virtual void Call(const Value& _this, Value& result, unsigned int argc, const Value* const argv);
    virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned int argc, const Value* argv);
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
    virtual void Construct(Value& _this, unsigned int argc, const Value* argv, bool extCall);
    virtual void UnknownVirtual068();   // slot name not known
    virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotInfo::Attribute a);
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
protected:
    virtual PropRef FindDynamicSlot(const Multiname& mn);
public:
    virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name,
        const Instances::fl::Namespace& ns, unsigned __int64& index);

    SPtr<Traits> pTraits;
};

class Instance : public Object {};

namespace Instances {
namespace fl {

class Object : public Instance {};
class Namespace : public Object {};

class XML : public Object
{
public:
    enum Kind { kElement };   // enumerator names not needed here

    virtual const ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy>* GetInScopeNamespaces() const;
    virtual void AddInScopeNamespace(const Namespace& ns);
    virtual void AppendChild(const SPtr<XML>& child);
    virtual CheckResult AppendChild(const Value& child);
    virtual void ToString(StringBuffer& buf, long ident);
    virtual void ToXMLString(StringBuffer& buf, long ident, const NamespaceArray* ancestorNamespaces,
        const NamespaceArray* usedNotDeclared);
    virtual Kind GetKind() const;
    virtual Boolean3 EqualsInternal(const XML& other);
    virtual bool HasSimpleContent() const;
    virtual bool HasOwnProperty(const ASString& p);
    virtual const ASString& GetName() const;
    virtual const Namespace& GetNamespace() const;
    virtual void SetNamespace(Namespace& ns);
    virtual void UnknownVirtual108();   // slot name not known
    virtual Namespace& GetCurrNamespace() const;
    virtual Pickable<XML> DeepCopy(XML* parent);
    virtual void GetChildren(XMLList& list, const Multiname& prop_name);
    virtual void GetChildren(XMLList& list, Kind k, const ASString* name);
    virtual CheckResult GetChildIndex(unsigned __int64& ind) const;
    virtual CheckResult InsertChildAt(unsigned __int64 pos, const Value& child);
    virtual CheckResult InsertChildAfter(const Value& child1, const Value& child2);
    virtual CheckResult InsertChildBefore(const Value& child1, const Value& child2);
    virtual void DeleteChildren(XML* list);
    virtual void DeleteByIndex(unsigned __int64 ind);
    virtual void GetAttributes(XMLList& list);
    virtual SPtr<QName> GetQName();
    virtual void Normalize();
    virtual Namespace* FindNamespaceByPrefix(const ASString& prefix, XML* lastAncestor) const;
    virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* lastAncestor) const;
    virtual void ResolveNamespaces(HashSetDH<ASString, FixedSizeHash<ASString>, FixedSizeHash<ASString>, 2,
        HashsetCachedEntry<ASString, FixedSizeHash<ASString> > >& nsSet, XML* lastAncestor) const;
    virtual XML* RemoveNamespace(const Value& ns);
    virtual CheckResult Replace(const Multiname& prop_name, const Value& value);
    virtual CheckResult AS3Replace(const Multiname& prop_name, const Value& value);
    virtual void SetChildren(const Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, XMLList& list);

    Pickable<XMLList> MakeXMLListInstance(const Multiname& mn);
    void AS3child(SPtr<XMLList>& result, const Value& propertyName);
};

// src: PC_PDB_2019 0x142172060
void XML::AS3child(SPtr<XMLList>& result, const Value& propertyName)
{
    VM& vm = GetVM();

    if (propertyName.IsNullOrUndefined())
        return vm.ThrowUninitializedError(VM::Error(VM::eInvalidArgumentError, vm));

    Multiname prop_name(vm, propertyName);
    if (vm.IsException())
        return;

    result = MakeXMLListInstance(prop_name);
    GetProperty(prop_name, *result);
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142172060

// @f4 0x1421721d0
namespace f4m_1421721d0 {
// Scaleform::GFx::AS3::Instances::fl::XMLList vftable (unnamed in the symbol map)
extern const void* const DAT_142ec25a0[];
// vftable of the XMLList child-collecting callback (unnamed in the symbol map)
extern const void* const DAT_142ec2a58[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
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

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* GetNode() const { return pNode; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASString GetNullString() { return ASString(&NullStringNode); }
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0) { return ASString(CreateConstStringNode(pstr, length, stringFlags)); }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };
    }

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        ArrayData() : ArrayDataBase<T, Allocator, SizePolicy>() {}

        void Append(const T* const other, UPInt count);
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        const T* GetDataPtr() const { return Data.Data; }
        void Append(const T* other, UPInt count) { Data.Append(other, count); }

        ArrayLH() : Data() {}

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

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
                const void* const* vfptr;
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* p);
                SPtr& operator=(const Pickable<T>& v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();
                        pObject = v.GetPtr();
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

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

            class Object;

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10
                };

                Value(const ASString& v);
                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), p1(other.p1), p2(other.p2)
                {
                    if (other.IsRefCounted())
                    {
                        if (other.IsWeakRef())
                            other.AddRefWeakRef();
                        else
                            other.AddRefInternal();
                    }
                }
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

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObject() const { return GetKind() >= 12 && GetKind() <= 15; }
                bool IsNull() const { return (IsObject() || IsString()) && p1 == 0; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                const ASString& AsString() const { return reinterpret_cast<const ASString&>(p1); }
                void Pick(Object* v);
                CheckResult Convert2String(ASString& result) const;

            private:
                void AddRefInternal() const;
                void AddRefWeakRef() const;
                void ReleaseInternal();
                void ReleaseWeakRef();

            public:
                unsigned Flags;
                void* Bonus;
                void* p1;
                void* p2;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            class VM;

            class Multiname
            {
            public:
                const Value& GetName() const { return Name; }
                int GetNsKind() const { return Kind & 3; }
                enum NsType { NS_Qualified = 0, NS_Runtime = 1, NS_Multi = 2, NS_Mask = 3 };
                NsType GetNsType() const { return static_cast<NsType>(Kind & NS_Mask); }
                bool IsQName() const
                {
                    switch (GetNsType())
                    {
                    case NS_Qualified:
                    case NS_Runtime:
                        return true;
                    default:
                        return false;
                    }
                }
                // GetNamespace: out of line and unnamed in the symbol map
                Instances::fl::Namespace& FUN_1420a8e60() const;
                Multiname(Instances::fl::Namespace& ns, const Value& name);
                Multiname(VM& vm);
                bool IsAttr() const { return (Kind & 8) != 0; }

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateEmptyString() { return pStringManager->CreateEmptyString(); }
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the URI and the prefix are reached here
                    class Namespace : public RefCountBaseGC<328>
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }
                        const Value& GetPrefix() const { return Prefix; }

                        void* unk28[2];
                        ASString Uri;
                        void* unk40;
                        Value Prefix;
                    };
                }
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            // stand-in: class traits keep the instance traits at 0xc8
            class ClassTraitsXMLList
            {
            public:
                InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                void* unk00[25];
                InstanceTraits::Traits* ITraits;
            };

            class XMLSupport
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void vf20();
                virtual void vf28();
                virtual void vf30();
                virtual void vf38();
                virtual void vf40();
                virtual void vf48();
                virtual void vf50();
                virtual void vf58();
                virtual ClassTraitsXMLList& GetClassTraitsXMLList() const;
                InstanceTraits::Traits& GetITraitsXMLList() const { return GetClassTraitsXMLList().GetInstanceTraits(); }
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                XMLSupport& GetXMLSupport() const { return *pXMLSupport; }
                Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace.pObject; }

                enum ErrorID
                {
                    eInvalidArgumentError = 1508
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                // ThrowRangeError and friends are folded into this name in the symbol map
                void ThrowUninitializedError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* pXMLSupport;
                void* unk40[45];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                void* unk1b0[26];
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
            };

            // stand-in: traits keep the VM pointer at 0x80
            class Traits
            {
            public:
                void* Alloc() const;
                VM& GetVM() const { return *pVM; }

                void* unk00[16];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            // stand-in: the instance base; its constructor is out of line and the
            // derived constructor stores its own vftable by hand
            class Instance : public RefCountBaseGC<328>
            {
            public:
                Instance(InstanceTraits::Traits& t);

                InstanceTraits::Traits& GetInstanceTraits() const { return *pTraits; }
                VM& GetVM() const { return pTraits->GetVM(); }

                InstanceTraits::Traits* pTraits;
                void* unk30[2];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    public:
                        Object(InstanceTraits::Traits& t) : Instance(t) {}
                        // the derived class passes its vftable (unnamed in the symbol map)
                        Object(InstanceTraits::Traits& t, const void* const* vt) : Instance(t) { vfptr = vt; }
                    };

                    class XMLList;

                    // stand-in: vtable slot 26 returns the node kind
                    class XML
                    {
                    public:
                        enum Kind
                        {
                            kElement = 1
                        };

                        virtual void vf000();
                        virtual void vf008();
                        virtual void vf010();
                        virtual void vf018();
                        virtual void vf020();
                        virtual void vf028();
                        virtual void vf030();
                        virtual void vf038();
                        virtual void vf040();
                        virtual void vf048();
                        virtual void vf050();
                        virtual void vf058();
                        virtual void vf060();
                        virtual void vf068();
                        virtual void vf070();
                        virtual void vf078();
                        virtual void vf080();
                        virtual void vf088();
                        virtual void vf090();
                        virtual void vf098();
                        virtual void vf0a0();
                        virtual void vf0a8();
                        virtual void vf0b0();
                        virtual void vf0b8();
                        virtual void vf0c0();
                        virtual void vf0c8();
                        virtual Kind GetKind() const;
                        virtual void vf0d8();
                        virtual void vf0e0();
                        virtual void vf0e8();
                        virtual void vf0f0();
                        virtual void vf0f8();
                        virtual void vf100();
                        virtual void vf108();
                        virtual void vf110();
                        virtual void vf118();
                        virtual void CollectChildren(XMLList* list, int kind, const ASString* name);
                        virtual void GetElements(XMLList* list, const Multiname& mn);
                        virtual void vf130();
                        virtual void vf138();
                        virtual void vf140();
                        virtual void vf148();
                        virtual void vf150();
                        virtual void vf158();
                        virtual void CollectAttributes(XMLList* list);
                        virtual void vf168();
                        virtual void vf170();
                        virtual void vf178();
                        virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* stop);
                        virtual void vf188();
                        virtual void vf190();
                        virtual void vf198();
                        virtual void vf1a0();
                        virtual void vf1a8();
                        virtual CheckResult GetChildren(const Multiname& prop_name, XMLList* list);

                        VM& GetVM() const { return pTraits->GetVM(); }


                        void* unk08[4];
                        Traits* pTraits;

                    };

                    class XMLList : public Object
                    {
                    public:
                        XMLList(InstanceTraits::Traits& t) : Object(t, DAT_142ec25a0), TargetProperty(0)
                        {
                        }

                        void SetTargetProperty(const ASString& tprop)
                        {
                            if (TargetProperty)
                                TargetProperty->Release();
                            TargetProperty = tprop.GetNode();
                            TargetProperty->AddRef();
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t, Object& tobj, const ASString& tprop, Namespace& tns)
                        {
                            XMLList* p = new (t.Alloc()) XMLList(t);
                            p->TargetObject.SetPtr(&tobj);
                            p->SetTargetProperty(tprop);
                            p->TargetNamespace.SetPtr(&tns);
                            return Pickable<XMLList>(p);
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t)
                        {
                            return Pickable<XMLList>(new (t.Alloc()) XMLList(t));
                        }


                        // base of the callbacks ForEachChild calls; the derived ones store their vftable by hand
                        class CallBack
                        {
                        public:
                            CallBack(const void* const* vt) : vfptr(vt) {}

                            const void* const* vfptr;
                        };

                        unsigned long ForEachChild(const Multiname& prop_name, CallBack& cb);
                        void AS3child(SPtr<XMLList>& result, const Value& name);
                        Pickable<XMLList> MakeListX(InstanceTraits::Traits& itr)
                        {
                            if (TargetNamespace.GetPtr() && TargetObject.GetPtr() && TargetProperty)
                                return MakeInstance(itr, *TargetObject.GetPtr(), ASString(TargetProperty), *TargetNamespace.GetPtr());
                            return MakeInstance(itr);
                        }

                        SPtr<Object> TargetObject;
                        ASStringNode* TargetProperty;
                        SPtr<Namespace> TargetNamespace;
                        ArrayLH<SPtr<XML> > List;
                    };

                    // src: PC_PDB_2019 0x1421721d0
                    void XMLList::AS3child(SPtr<XMLList>& result, const Value& name)
                    {
                        if (name.IsNullOrUndefined())
                        {
                            VM& vm = GetVM();
                            return vm.ThrowUninitializedError(VM::Error(VM::eInvalidArgumentError, vm));
                        }

                        Pickable<XMLList> list = MakeListX(GetInstanceTraits());
                        result = list;

                        Multiname prop_name(GetVM().GetPublicNamespace(), name);
                        const UPInt size = List.GetSize();
                        for (UPInt i = 0; i < size; ++i)
                            List[i]->GetElements(list.GetPtr(), prop_name);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421721d0

// @f4 0x142172620
namespace f4m_142172620 {
// Scaleform::GFx::AS3::Instances::fl::XMLList vftable (unnamed in the symbol map)
extern const void* const DAT_142ec25a0[];
// vftable of the XMLList child-collecting callback (unnamed in the symbol map)
extern const void* const DAT_142ec2a58[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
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

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* GetNode() const { return pNode; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASString GetNullString() { return ASString(&NullStringNode); }
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0) { return ASString(CreateConstStringNode(pstr, length, stringFlags)); }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };
    }

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        ArrayData() : ArrayDataBase<T, Allocator, SizePolicy>() {}

        void Append(const T* const other, UPInt count);
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        const T* GetDataPtr() const { return Data.Data; }
        void Append(const T* other, UPInt count) { Data.Append(other, count); }

        ArrayLH() : Data() {}

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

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
                const void* const* vfptr;
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* p);
                SPtr& operator=(const Pickable<T>& v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();
                        pObject = v.GetPtr();
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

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

            class Object;

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10
                };

                Value(const ASString& v);
                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), p1(other.p1), p2(other.p2)
                {
                    if (other.IsRefCounted())
                    {
                        if (other.IsWeakRef())
                            other.AddRefWeakRef();
                        else
                            other.AddRefInternal();
                    }
                }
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

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsString() const { return GetKind() == kString; }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                const ASString& AsString() const { return reinterpret_cast<const ASString&>(p1); }
                void Pick(Object* v);
                CheckResult Convert2String(ASString& result) const;

            private:
                void AddRefInternal() const;
                void AddRefWeakRef() const;
                void ReleaseInternal();
                void ReleaseWeakRef();

            public:
                unsigned Flags;
                void* Bonus;
                void* p1;
                void* p2;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            class VM;

            class Multiname
            {
            public:
                const Value& GetName() const { return Name; }
                int GetNsKind() const { return Kind & 3; }
                enum NsType { NS_Qualified = 0, NS_Runtime = 1, NS_Multi = 2, NS_Mask = 3 };
                NsType GetNsType() const { return static_cast<NsType>(Kind & NS_Mask); }
                bool IsQName() const
                {
                    switch (GetNsType())
                    {
                    case NS_Qualified:
                    case NS_Runtime:
                        return true;
                    default:
                        return false;
                    }
                }
                // GetNamespace: out of line and unnamed in the symbol map
                Instances::fl::Namespace& FUN_1420a8e60() const;
                Multiname(Instances::fl::Namespace& ns, const Value& name);
                Multiname(VM& vm);
                bool IsAttr() const { return (Kind & 8) != 0; }

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateEmptyString() { return pStringManager->CreateEmptyString(); }
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the URI and the prefix are reached here
                    class Namespace : public RefCountBaseGC<328>
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }
                        const Value& GetPrefix() const { return Prefix; }

                        void* unk28[2];
                        ASString Uri;
                        void* unk40;
                        Value Prefix;
                    };
                }
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            // stand-in: class traits keep the instance traits at 0xc8
            class ClassTraitsXMLList
            {
            public:
                InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                void* unk00[25];
                InstanceTraits::Traits* ITraits;
            };

            class XMLSupport
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void vf20();
                virtual void vf28();
                virtual void vf30();
                virtual void vf38();
                virtual void vf40();
                virtual void vf48();
                virtual void vf50();
                virtual void vf58();
                virtual ClassTraitsXMLList& GetClassTraitsXMLList() const;
                InstanceTraits::Traits& GetITraitsXMLList() const { return GetClassTraitsXMLList().GetInstanceTraits(); }
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                XMLSupport& GetXMLSupport() const { return *pXMLSupport; }
                Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace.pObject; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* pXMLSupport;
                void* unk40[45];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                void* unk1b0[26];
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
            };

            // stand-in: traits keep the VM pointer at 0x80
            class Traits
            {
            public:
                void* Alloc() const;
                VM& GetVM() const { return *pVM; }

                void* unk00[16];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            // stand-in: the instance base; its constructor is out of line and the
            // derived constructor stores its own vftable by hand
            class Instance : public RefCountBaseGC<328>
            {
            public:
                Instance(InstanceTraits::Traits& t);

                InstanceTraits::Traits& GetInstanceTraits() const { return *pTraits; }
                VM& GetVM() const { return pTraits->GetVM(); }

                InstanceTraits::Traits* pTraits;
                void* unk30[2];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    public:
                        Object(InstanceTraits::Traits& t) : Instance(t) {}
                        // the derived class passes its vftable (unnamed in the symbol map)
                        Object(InstanceTraits::Traits& t, const void* const* vt) : Instance(t) { vfptr = vt; }
                    };

                    class XMLList;

                    // stand-in: vtable slot 26 returns the node kind
                    class XML
                    {
                    public:
                        enum Kind
                        {
                            kElement = 1
                        };

                        virtual void vf000();
                        virtual void vf008();
                        virtual void vf010();
                        virtual void vf018();
                        virtual void vf020();
                        virtual void vf028();
                        virtual void vf030();
                        virtual void vf038();
                        virtual void vf040();
                        virtual void vf048();
                        virtual void vf050();
                        virtual void vf058();
                        virtual void vf060();
                        virtual void vf068();
                        virtual void vf070();
                        virtual void vf078();
                        virtual void vf080();
                        virtual void vf088();
                        virtual void vf090();
                        virtual void vf098();
                        virtual void vf0a0();
                        virtual void vf0a8();
                        virtual void vf0b0();
                        virtual void vf0b8();
                        virtual void vf0c0();
                        virtual void vf0c8();
                        virtual Kind GetKind() const;
                        virtual void vf0d8();
                        virtual void vf0e0();
                        virtual void vf0e8();
                        virtual void vf0f0();
                        virtual void vf0f8();
                        virtual void vf100();
                        virtual void vf108();
                        virtual void vf110();
                        virtual void vf118();
                        virtual void CollectChildren(XMLList* list, int kind, const ASString* name);
                        virtual void GetElements(XMLList* list, const Multiname& mn);
                        virtual void vf130();
                        virtual void vf138();
                        virtual void vf140();
                        virtual void vf148();
                        virtual void vf150();
                        virtual void vf158();
                        virtual void CollectAttributes(XMLList* list);
                        virtual void vf168();
                        virtual void vf170();
                        virtual void vf178();
                        virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* stop);
                        virtual void vf188();
                        virtual void vf190();
                        virtual void vf198();
                        virtual void vf1a0();
                        virtual void vf1a8();
                        virtual CheckResult GetChildren(const Multiname& prop_name, XMLList* list);

                        VM& GetVM() const { return pTraits->GetVM(); }


                        void* unk08[4];
                        Traits* pTraits;

                    };

                    class XMLList : public Object
                    {
                    public:
                        XMLList(InstanceTraits::Traits& t) : Object(t, DAT_142ec25a0), TargetProperty(0)
                        {
                        }

                        void SetTargetProperty(const ASString& tprop)
                        {
                            if (TargetProperty)
                                TargetProperty->Release();
                            TargetProperty = tprop.GetNode();
                            TargetProperty->AddRef();
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t, Object& tobj, const ASString& tprop, Namespace& tns)
                        {
                            XMLList* p = new (t.Alloc()) XMLList(t);
                            p->TargetObject.SetPtr(&tobj);
                            p->SetTargetProperty(tprop);
                            p->TargetNamespace.SetPtr(&tns);
                            return Pickable<XMLList>(p);
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t)
                        {
                            return Pickable<XMLList>(new (t.Alloc()) XMLList(t));
                        }


                        // base of the callbacks ForEachChild calls; the derived ones store their vftable by hand
                        class CallBack
                        {
                        public:
                            CallBack(const void* const* vt) : vfptr(vt) {}

                            const void* const* vfptr;
                        };

                        unsigned long ForEachChild(const Multiname& prop_name, CallBack& cb);
                        void AS3children(SPtr<XMLList>& result);
                        Pickable<XMLList> MakeListX(InstanceTraits::Traits& itr)
                        {
                            if (TargetNamespace.GetPtr() && TargetObject.GetPtr() && TargetProperty)
                                return MakeInstance(itr, *TargetObject.GetPtr(), ASString(TargetProperty), *TargetNamespace.GetPtr());
                            return MakeInstance(itr);
                        }

                        SPtr<Object> TargetObject;
                        ASStringNode* TargetProperty;
                        SPtr<Namespace> TargetNamespace;
                        ArrayLH<SPtr<XML> > List;
                    };

                    // collects the children matching a name into a list
                    class ChildrenCallBack : public XMLList::CallBack
                    {
                    public:
                        ChildrenCallBack(XMLList& owner, XMLList* list) : CallBack(DAT_142ec2a58), Owner(owner), List(list) {}

                        XMLList& Owner;
                        XMLList* List;
                    };

                    // src: PC_PDB_2019 0x142172620
                    void XMLList::AS3children(SPtr<XMLList>& result)
                    {
                        result = MakeListX(GetInstanceTraits());

                        Multiname prop_name(GetVM());
                        XMLList* list = result.GetPtr();
                        if (prop_name.IsAttr())
                        {
                            const UPInt size = List.GetSize();
                            for (UPInt i = 0; i < size; ++i)
                                List[i]->GetChildren(prop_name, list);
                        }
                        else
                        {
                            ChildrenCallBack cb(*this, list);
                            ForEachChild(prop_name, cb);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142172620

// @f4 0x1421729f0
namespace f4m_1421729f0 {
// Scaleform::GFx::AS3::Instances::fl::XMLList vftable (unnamed in the symbol map)
extern const void* const DAT_142ec25a0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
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

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* GetNode() const { return pNode; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASString GetNullString() { return ASString(&NullStringNode); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };
    }

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        ArrayData() : ArrayDataBase<T, Allocator, SizePolicy>() {}

        void Append(const T* const other, UPInt count);
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        const T* GetDataPtr() const { return Data.Data; }
        void Append(const T* other, UPInt count) { Data.Append(other, count); }

        ArrayLH() : Data() {}

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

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
                const void* const* vfptr;
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* p);
                SPtr& operator=(const Pickable<T>& v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();
                        pObject = v.GetPtr();
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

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

            class StringManager
            {
            public:
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public RefCountBaseGC<328>
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            class XMLSupport
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void vf20();
                virtual void vf28();
                virtual void vf30();
                virtual void vf38();
                virtual void vf40();
                virtual void vf48();
                virtual void vf50();
                virtual void vf58();
                virtual InstanceTraits::Traits& GetITraitsXMLList() const;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                XMLSupport& GetXMLSupport() const { return *pXMLSupport; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* pXMLSupport;
                void* unk40[45];
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            // stand-in: traits keep the VM pointer at 0x80
            class Traits
            {
            public:
                void* Alloc() const;
                VM& GetVM() const { return *pVM; }

                void* unk00[16];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            // stand-in: the instance base; its constructor is out of line and the
            // derived constructor stores its own vftable by hand
            class Instance : public RefCountBaseGC<328>
            {
            public:
                Instance(InstanceTraits::Traits& t);

                InstanceTraits::Traits& GetInstanceTraits() const { return *pTraits; }
                VM& GetVM() const { return pTraits->GetVM(); }

                InstanceTraits::Traits* pTraits;
                void* unk30[2];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    public:
                        Object(InstanceTraits::Traits& t) : Instance(t) {}
                        // the derived class passes its vftable (unnamed in the symbol map)
                        Object(InstanceTraits::Traits& t, const void* const* vt) : Instance(t) { vfptr = vt; }
                    };

                    class XMLList;

                    // stand-in: vtable slot 26 returns the node kind
                    class XML
                    {
                    public:
                        enum Kind
                        {
                            kElement = 1
                        };

                        virtual void vf000();
                        virtual void vf008();
                        virtual void vf010();
                        virtual void vf018();
                        virtual void vf020();
                        virtual void vf028();
                        virtual void vf030();
                        virtual void vf038();
                        virtual void vf040();
                        virtual void vf048();
                        virtual void vf050();
                        virtual void vf058();
                        virtual void vf060();
                        virtual void vf068();
                        virtual void vf070();
                        virtual void vf078();
                        virtual void vf080();
                        virtual void vf088();
                        virtual void vf090();
                        virtual void vf098();
                        virtual void vf0a0();
                        virtual void vf0a8();
                        virtual void vf0b0();
                        virtual void vf0b8();
                        virtual void vf0c0();
                        virtual void vf0c8();
                        virtual Kind GetKind() const;
                        virtual void vf0d8();
                        virtual void vf0e0();
                        virtual void vf0e8();
                        virtual void vf0f0();
                        virtual void vf0f8();
                        virtual void vf100();
                        virtual void vf108();
                        virtual void vf110();
                        virtual void vf118();
                        virtual void CollectChildren(XMLList* list, int kind, const ASString* name);

                        VM& GetVM() const { return pTraits->GetVM(); }

                        void* unk08[4];
                        Traits* pTraits;

                        void AS3comments(SPtr<XMLList>& result);
                    };

                    class XMLList : public Object
                    {
                    public:
                        XMLList(InstanceTraits::Traits& t) : Object(t, DAT_142ec25a0), TargetProperty(0)
                        {
                        }

                        void SetTargetProperty(const ASString& tprop)
                        {
                            if (TargetProperty)
                                TargetProperty->Release();
                            TargetProperty = tprop.GetNode();
                            TargetProperty->AddRef();
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t, Object& tobj, const ASString& tprop, Namespace& tns)
                        {
                            XMLList* p = new (t.Alloc()) XMLList(t);
                            p->TargetObject.SetPtr(&tobj);
                            p->SetTargetProperty(tprop);
                            p->TargetNamespace.SetPtr(&tns);
                            return Pickable<XMLList>(p);
                        }

                        void AS3comments(SPtr<XMLList>& result);

                        SPtr<Object> TargetObject;
                        ASStringNode* TargetProperty;
                        SPtr<Namespace> TargetNamespace;
                        ArrayLH<SPtr<XML> > List;
                    };

                    inline void XML::AS3comments(SPtr<XMLList>& result)
                    {
                        InstanceTraits::Traits& itr = GetVM().GetXMLSupport().GetITraitsXMLList();
                        result = XMLList::MakeInstance(itr, *reinterpret_cast<Object*>(this), GetVM().GetStringManager().GetStringManager()->GetNullString(), GetVM().GetPublicNamespace());
                        CollectChildren(result.GetPtr(), 3, 0);
                    }

                    // src: PC_PDB_2019 0x1421729f0
                    void XMLList::AS3comments(SPtr<XMLList>& result)
                    {
                        result = MakeInstance(GetInstanceTraits(), *this, GetVM().GetStringManager().GetStringManager()->GetNullString(), GetVM().GetPublicNamespace());

                        const UPInt size = List.GetSize();
                        for (UPInt i = 0; i < size; ++i)
                        {
                            XML* x = List[i].GetPtr();
                            if (x->GetKind() == XML::kElement)
                            {
                                SPtr<XMLList> r;
                                x->AS3comments(r);
                                if (r->List.GetSize() != 0)
                                    result->List.Append(r->List.GetDataPtr(), r->List.GetSize());
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421729f0

// @f4 0x142172c70
namespace f4m_142172c70 {
namespace Scaleform {
namespace GFx {

    class ASStringNode {
    public:
        void ReleaseNode();

        void AddRef() { ++RefCount; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }

        const char* pData;
        void* pManager;
        ASStringNode* pNextAlloc;
        uint32_t RefCount;
    };

    class ASString {
    public:
        explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
        ~ASString() { pNode->Release(); }

        void Append(const ASString& str);

        ASStringNode* pNode;
    };

    // The string table; its empty-string node sits at +0x40.
    class ASStringManager {
    public:
        ASStringNode* GetEmptyStringNode() { return reinterpret_cast<ASStringNode*>(reinterpret_cast<char*>(this) + 0x40); }
    };

    namespace AS3 {

        class StringManager {
        public:
            ASStringManager* GetStringManager() const { return *reinterpret_cast<ASStringManager* const*>(reinterpret_cast<const char*>(this) + 0x208); }
        };

        class CheckResult {
        public:
            CheckResult(bool result) : Result(result) {}
            operator bool() const { return Result; }

            bool Result;
        };

        class Value {
        public:
            CheckResult Convert2String(ASString& result) const;
            void Assign(const ASString& value);

            uint32_t Flags;
            uint32_t Bonus;
            void* value[3];
        };

        class VM {
        public:
            virtual ~VM();

            bool Initialized;
            bool InDestructor;
            bool LoadingAbcFile;
            StringManager& StringManagerRef;

            StringManager& GetStringManager() const { return StringManagerRef; }
        };

        struct ThunkInfo;

        namespace InstanceTraits {
        namespace fl {

            class String {
            public:
                static void AS3concat(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
            };

            // src: PC_PDB_2019 0x142172c70
            void String::AS3concat(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
            {
                StringManager& sm = vm.GetStringManager();
                ASString str(sm.GetStringManager()->GetEmptyStringNode());
                if (!_this.Convert2String(str))
                    return;
                ASString arg(sm.GetStringManager()->GetEmptyStringNode());
                for (unsigned int i = 0; i < argc; ++i) {
                    if (!argv[i].Convert2String(arg))
                        return;
                    str.Append(arg);
                }
                result.Assign(str);
            }

        }  // namespace fl
        }  // namespace InstanceTraits

    }  // namespace AS3

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142172c70

// @f4 0x142172f40
namespace f4m_142172f40 {
extern void FUN_1420c6890(void *self);
extern void FUN_1420c6b30(void *self);
extern void FUN_1421aca00(void *self);

namespace Scaleform {
template<class T> class Pickable {
public:
    T *pV;
    explicit Pickable(T *p) : pV(p) {}
};
namespace GFx {
struct ASStringNode {
    const char *pData;
    void *pManager;
    ASStringNode *pLower;
    unsigned long RefCount;
};
class ASStringManager {
public:
    ASStringNode *CreateConstStringNode(const char *, unsigned __int64, unsigned long);
};
class ASString {
    ASStringNode *pNode;
public:
    template<size_t N> ASString(ASStringManager *manager, const char (&name)[N])
        : pNode(manager->CreateConstStringNode(name, N - 1, 0)) { ++pNode->RefCount; }
    ~ASString() {
        ASStringNode *node = pNode;
        if (!--node->RefCount)
            FUN_1421aca00(node);
    }
};
namespace AS3 {
struct SlotInfo { enum Attribute { None }; };
class Value {
    unsigned long Flags;
    void *Bonus;
    union { bool boolean; int number; void *object[2]; } value;
public:
    Value(bool b) : Flags(1), Bonus(0) { value.boolean = b; }
    Value(int n) : Flags(2), Bonus(0) { value.number = n; }
    ~Value() {
        if (static_cast<int>(Flags & 31) > 9) {
            if (static_cast<unsigned char>(Flags >> 9) & 1)
                FUN_1420c6b30(this);
            else
                FUN_1420c6890(this);
        }
    }
};
template<int Stat> class RefCountBaseGC {
protected:
    virtual ~RefCountBaseGC();
private:
    uintptr_t pRCCRaw;
    const RefCountBaseGC *pNext, *pPrev;
    mutable unsigned long RefCount;
    void ReleaseInternal() const;
public:
    void Release() const {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }
};
class Object : public RefCountBaseGC<328> {
public:
    void AddDynamicSlotValuePair(const ASString&, const Value&, SlotInfo::Attribute);
};
namespace Instances { namespace fl { class Object : public AS3::Object {}; } }
template<class T> class SPtr {
    T *pObject;
public:
    SPtr& operator=(Pickable<T> other) {
        if (other.pV != pObject) {
            if (pObject) {
                if (reinterpret_cast<uintptr_t>(pObject) & 1)
                    pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
                else
                    pObject->Release();
            }
            pObject = other.pV;
        }
        return *this;
    }
};
class StringManager {
public:
    ASStringNode *builtins[65];
    ASStringManager *pStringManager;
};
class VM {
public:
    void *header[2];
    StringManager& StringManagerRef;
    Pickable<Instances::fl::Object> MakeObject() const;
};
struct Traits { char state[128]; VM *pVM; };
namespace Classes { namespace fl {
class XML {
    char objectState[40];
    Traits *pTraits;
public:
    void AS3defaultSettings(SPtr<Instances::fl::Object>&);
};

// src: PC_PDB_2019 0x142172f40
void XML::AS3defaultSettings(SPtr<Instances::fl::Object>& result)
{
    VM& vm = *pTraits->pVM;
    StringManager& sm = vm.StringManagerRef;
    Pickable<Instances::fl::Object> obj = vm.MakeObject();
    result = obj;
    obj.pV->AddDynamicSlotValuePair(ASString(sm.pStringManager, "ignoreComments"), Value(true), SlotInfo::None);
    obj.pV->AddDynamicSlotValuePair(ASString(sm.pStringManager, "ignoreProcessingInstructions"), Value(true), SlotInfo::None);
    obj.pV->AddDynamicSlotValuePair(ASString(sm.pStringManager, "ignoreWhitespace"), Value(true), SlotInfo::None);
    obj.pV->AddDynamicSlotValuePair(ASString(sm.pStringManager, "prettyPrinting"), Value(true), SlotInfo::None);
    obj.pV->AddDynamicSlotValuePair(ASString(sm.pStringManager, "prettyIndent"), Value(2), SlotInfo::None);
}
} } } } }
}   // namespace f4m_142172f40
