// src/f4staging/f4blk_1420a0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1420af030
namespace f4m_1420af030 {
namespace Scaleform {
class MemoryHeap {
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
    virtual void Free(void* ptr);
};
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct WeakProxy {
    unsigned int UseCount;
    void Release() {
        if (--UseCount == 0)
            DAT_146577eb0->Free(this);
    }
};

struct Traits {
    char pad00[0x70];
    unsigned __int64 Flags;
    unsigned int Type;

    bool IsInstanceTraits() const {
        return ((~(Flags >> 5)) & 1) != 0;
    }
};

struct ArrayObj {
    char pad00[0x28];
    Traits* pTraits;
    char pad30[0x10];
    unsigned int Length;
};

class Value {
public:
    enum KindType {
        kUndefined = 0
    };

    unsigned int Flags;
    unsigned int pad04;
    WeakProxy* VWeak;
    ArrayObj* VObj1;
    void* VObj2;

    Value() : Flags(0), VWeak(0) {}

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1F);
    }
    bool IsRefCounted() const {
        return GetKind() > 9;
    }
    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

private:
    void ReleaseInternal();

public:
    ~Value() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                VWeak->Release();
            } else {
                ReleaseInternal();
            }
        }
    }
};

class MovieRoot {
protected:
    bool GetASVariableAtPath(Value* pval, const char* path) const;

public:
    unsigned int GetVariableArraySize(const char* path) const;
};

unsigned int MovieRoot::GetVariableArraySize(const char* path) const {
    Value v;
    unsigned int sz = 0;
    if (GetASVariableAtPath(&v, path)) {
        ArrayObj* obj = v.VObj1;
        if (obj && obj->pTraits->Type == 7 && obj->pTraits->IsInstanceTraits()) {
            sz = obj->Length;
        }
    }
    return sz;
}

}
}
}
}   // namespace f4m_1420af030

// @f4 0x1420afcb0
namespace f4m_1420afcb0 {
// src: PC_PDB_2019 0x1420afcb0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (class template, member pObject, GetPtr, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (class template, member pObject, GetPtr)
    template <class T>
    class AutoPtr
    {
    public:
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    namespace SIMD
    {
        namespace SSE
        {
            // src: PDB 1.10.155 (class, Prefetch, PrefetchObj)
            class InstructionSet
            {
            public:
                // One cache line at the address plus the offset, brought into the second-level cache
                static void Prefetch(const void* p, int offset)
                {
                    _mm_prefetch(static_cast<const char*>(p) + offset, _MM_HINT_T1);
                }

                // Every 32-byte line of the object, the last one first (objects up to eight lines)
                template <class T>
                static void PrefetchObj(const T* obj)
                {
                    switch ((sizeof(T) - 1) / 32)
                    {
                    default:
                    case 7:
                        Prefetch(obj, 7 * 32);
                    case 6:
                        Prefetch(obj, 6 * 32);
                    case 5:
                        Prefetch(obj, 5 * 32);
                    case 4:
                        Prefetch(obj, 4 * 32);
                    case 3:
                        Prefetch(obj, 3 * 32);
                    case 2:
                        Prefetch(obj, 2 * 32);
                    case 1:
                        Prefetch(obj, 1 * 32);
                    case 0:
                        Prefetch(obj, 0);
                    }
                }
            };
        }

        // src: PDB 1.10.155 (the default instruction set)
        typedef SSE::InstructionSet IS;
    }

    class String;

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        class ASString;

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode, CreateStringNode,
        // CreateString)
        class ASStringManager
        {
        public:
            ASStringNode* GetNullStringNode() { return &NullStringNode; }

            ASStringNode* CreateStringNode(const char* pstr);
            ASString CreateString(const char* pstr);

            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            unsigned char unknown090[0x10];
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull, GetSize, IsEmpty, operator[], SubstringNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
            ASStringManager* GetManager() const { return pNode->pManager; }
            bool IsNull() const { return pNode == GetManager()->GetNullStringNode(); }
            unsigned int GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
            char operator[](unsigned int index) const { return pNode->pData[index]; }

            ASStringNode* SubstringNode(int start, int end) const;
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, Substring)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
        };

        // A string over a copy of the text, with a reference taken
        inline ASString ASStringManager::CreateString(const char* pstr)
        {
            return ASString(CreateStringNode(pstr));
        }

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, GetBuiltinNodeHolder,
        // GetBuiltin, CreateString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin type) const { return Builtins[type]; }

            // a built-in node holder read as the string it holds
            const ASString& GetBuiltin(Builtin type) const
            {
                return reinterpret_cast<const ASString&>(GetBuiltinNodeHolder(type));
            }

            ASString CreateString(const char* pstr) const { return pStringManager->CreateString(pstr); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        class AvmDisplayObjBase;
        class AvmSpriteBase;
        class AvmButtonBase;
        class AvmTextFieldBase;
        class AvmInteractiveObjBase;
        class AvmDisplayObjContainerBase;
        class DisplayObjContainer;
        class EventId;

        // src: PDB 1.10.155 (class, members Flags, BlendMode and AvmObjOffset, GetAvmObjImpl, IsDisplayObjContainer,
        // CharToDisplayObjContainer); the members before Flags are one gap; the container flag is bit 9 (a literal, the
        // PDB lacks the enumerator)
        class DisplayObjectBase
        {
        public:
            // the AVM object lives inside the display object, AvmObjOffset four-byte units from its start
            AvmDisplayObjBase* GetAvmObjImpl() { return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset); }
            bool IsDisplayObjContainer() const { return (Flags & 0x200) != 0; }
            DisplayObjContainer* CharToDisplayObjContainer();

            unsigned char unknown000[0x6a];
            unsigned short Flags;
            unsigned char BlendMode;
            unsigned char AvmObjOffset;
            unsigned char unknown06e[2];
        };

        // src: PDB 1.10.155 (class, base); its members are one gap
        class DisplayObject : public DisplayObjectBase
        {
        public:
            unsigned char unknown070[0x20];
        };

        // src: PDB 1.10.155 (class, base); its members are one gap
        class InteractiveObject : public DisplayObject
        {
        public:
            unsigned char unknown090[0x48];
        };

        // src: PDB 1.10.155 (class, GetDisplayObjectByName); its members are one gap
        class DisplayList
        {
        public:
            DisplayObject* GetDisplayObjectByName(const ASString&, bool) const;

            unsigned char unknown000[0x30];
        };

        // src: PDB 1.10.155 (class, base, member mDisplayList, GetDisplayList)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            DisplayList& GetDisplayList() { return mDisplayList; }

            DisplayList mDisplayList;
        };

        // A display object that is a container, as one; any other, none
        inline DisplayObjContainer* DisplayObjectBase::CharToDisplayObjContainer()
        {
            return IsDisplayObjContainer() ? static_cast<DisplayObjContainer*>(this) : 0;
        }

        // src: PDB 1.10.155 (class, the virtual slots 0 to 11)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
            virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
            virtual AvmButtonBase* ToAvmButttonBase() = 0;
            virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
            virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
            virtual const char* GetAbsolutePath(String*) const = 0;
            virtual bool HasEventHandler(const EventId&) const = 0;
            virtual bool OnEvent(const EventId&) = 0;
            virtual void OnEventLoad() = 0;
            virtual void OnEventUnload() = 0;
            virtual bool OnUnloading(bool) = 0;
        };

        // src: PDB 1.10.155 (class, base)
        class AvmInteractiveObjBase : public AvmDisplayObjBase
        {
        };

        // src: PDB 1.10.155 (class, base)
        class AvmDisplayObjContainerBase : public AvmInteractiveObjBase
        {
        };

        // src: PDB 1.10.155 (class)
        class ASMovieRootBase
        {
        };

        // src: PDB 1.10.155 (class, member pASMovieRoot); the bases before it are one gap
        class Movie
        {
        public:
            unsigned char unknown000[0x18];
            Ptr<ASMovieRootBase> pASMovieRoot;
        };

        // src: PDB 1.10.155 (class, base)
        class MovieImpl : public Movie
        {
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VM;
            class StringManager;
            class Multiname;
            class AbsoluteIndex;

            template <int Id>
            class RefCountCollector;

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                }
            }

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
            // count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
            // the PDB lacks the enumerators); the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                enum States
                {
                    State_InUse = 0,
                    State_InCycle = 1,
                    State_Garbage = 2,
                    State_Root = 3,
                    State_Removed = 4,
                    State_TempInUse = 5
                };

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const
                {
                    if (IsRefCntZero())
                        return;

                    Decrement();
                    ReleaseInternal();
                }

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                void Decrement() const { --RefCount; }
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        unsigned char unknown028[0x40];
                    };
                }
            }

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
            // the assignment from a pointer, GetPtr, operator*, the conversion to a pointer, AddRef, Release); a pointer
            // with its low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* v = 0) : pObject(v) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* object);

                SPtr& operator=(T* object) { return SetPtr(object); }

                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }
                operator T*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                        pObject->AddRef();
                }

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

            public:
                T* pObject;
            };

            // src: PDB 1.10.155 (class, base, members RefCount and pObject, AddRef, Release): the proxy a weak value holds
            class WeakProxy : public NewOverrideBase<328>
            {
            public:
                void AddRef() const { ++RefCount; }

                void Release() const
                {
                    if (--RefCount == 0)
                        delete this;
                }

                mutable int RefCount;
                GASRefCountBase* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck, operator bool)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}
                operator bool() const { return Result; }

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
            // enumerators, GetKind, IsUndefined, IsString, IsObject, GetObjectA, AsString, operator=, Assign, AssignUnsafe, the
            // weak-reference and kind helpers, AddRef, AddRefString, AddRefObject, AddRefClosure, AddRefInternal,
            // AddRefWeakRef, Release, ReleaseInternal, ReleaseWeakRef, SetKind, SetWeakRef)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                Value() : Flags(0), Bonus() {}
                Value(const ASString& v);
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                bool IsUndefined() const { return GetKind() == kUndefined; }
                static bool IsString(const KindType k) { return k == kString; }
                bool IsString() const { return IsString(GetKind()); }
                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }

                Object* GetObjectA() const { return value.VS._1.VObj; }
                ASString AsString() const { return ASString(value); }

                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

                void Assign(const ASString& v);
                void AssignUnsafe(const Value& other);

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                    Instances::fl::Namespace* VNs;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}
                    VU(ASStringNode* v) { VS._1.VStr = v; }

                    operator ASStringNode*() const { return VS._1.VStr; }

                    double VNumber;
                    VStruct VS;
                };

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
                void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }

                void AddRefString() const { value.VS._1.VStr->AddRef(); }
                void AddRefObject() const;
                void AddRefClosure() const;
                void AddRefInternal() const;
                void ReleaseInternal();

                void AddRefWeakRef() const;
                void ReleaseWeakRef();

                void AddRef() const
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            AddRefWeakRef();
                        else
                            AddRefInternal();
                    }
                }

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
                Extra Bonus;
                VU value;
            };

            // src: PC_PDB_2019 0x1420810c0 (function name, parameter name)
            // @f4-second-body 0x1420810c0
            void Value::Assign(const ASString& v)
            {
                Release();
                if (v.IsNull())
                {
                    value = static_cast<ASStringNode*>(0);
                    SetKind(kObject);
                }
                else
                {
                    SetKind(kString);
                    value = v.GetNode();
                    AddRefString();
                }
            }

            // src: PDB 1.10.155 (enumeration and the enumerators of the qualified-name type, the first display object
            // container type and the end of the display object types)
            enum BuiltinTraitsType
            {
                Traits_QName = 12,
                Traits_DisplayObjectContainer = 24,
                Traits_DisplayObject_End = 29
            };

            // src: PDB 1.10.155 (class, base, members Flags, TraitsType and pVM, GetTraitsType, IsInstanceTraits, GetVM);
            // the members between are gaps; the class-traits flag is bit 5 (a literal, the PDB lacks the enumerator)
            class Traits : public GASRefCountBase
            {
            public:
                BuiltinTraitsType GetTraitsType() const { return TraitsType; }
                bool IsInstanceTraits() const { return (Flags & 0x20) == 0; }
                VM& GetVM() const { return *pVM; }

                unsigned char unknown028[0x48];
                mutable __int64 Flags;
                BuiltinTraitsType TraitsType;
                unsigned char unknown07c[4];
                VM* pVM;
                unsigned char unknown088[0x40];
            };

            class PropRef;

            // src: PDB 1.10.155 (enumeration and enumerators)
            enum FindPropAttr
            {
                FindGet = 0,
                FindSet = 1,
                FindCall = 2
            };

            // src: PDB 1.10.155 (class, base, member pTraits, the virtual slots 3 to 10, GetTraits, GetVM,
            // GetStringManager, ValueOfUnsafe, FindProperty); the members after pTraits are one gap
            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname&, const Value&);
                virtual CheckResult GetProperty(const Multiname&, Value&);
                virtual void GetDynamicProperty(AbsoluteIndex, Value&);
                virtual bool HasProperty(const Multiname&, bool);
                virtual void GetDescendants(Instances::fl::XMLList&, const Multiname&);
                virtual CheckResult DeleteProperty(const Multiname&);
                virtual void Call(const Value&, Value&, unsigned int, const Value* const);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname&, Value&, unsigned int, const Value*);

                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                StringManager& GetStringManager() const;

                void ValueOfUnsafe(Value& result);
                void FindProperty(PropRef&, const Multiname&, FindPropAttr);

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, members LocalName and Ns, GetLocalName)
                    class QName : public Object
                    {
                    public:
                        const ASString& GetLocalName() const { return LocalName; }

                        ASString LocalName;
                        SPtr<Namespace> Ns;
                    };
                }
            }

            // The object a value holds, with a reference taken
            inline void Value::AddRefObject() const
            {
                if (value.VS._1.VObj)
                    value.VS._1.VObj->AddRef();
            }

            // The object of a closure value, with a reference taken
            inline void Value::AddRefClosure() const
            {
                if (value.VS._2.VObj)
                    value.VS._2.VObj->AddRef();
            }

            bool IsQNameObject(const Value& v);

            namespace Abc
            {
                // src: PDB 1.10.155 (enumerations and enumerators)
                enum MultinameKindBits
                {
                    MN_NS_Mask = 3,
                    MN_NS_Qualified = 0,
                    MN_NS_Runtime = 1,
                    MN_NS_Multi = 2,
                    MN_NameLate = 4,
                    MN_Attr = 8
                };

                enum MultinameKind
                {
                    MN_QName = 0,
                    MN_QNameA = 8,
                    MN_RTQName = 1,
                    MN_RTQNameA = 9,
                    MN_RTQNameL = 5,
                    MN_RTQNameLA = 13,
                    MN_Multiname = 2,
                    MN_MultinameA = 10,
                    MN_MultinameL = 6,
                    MN_MultinameLA = 14,
                    MN_Typename = 0x10,
                    MN_Invalid = 0x20
                };
            }

            // src: PDB 1.10.155 (enumeration and the enumerator of the built-in string "valueOf")
            enum BuiltinType
            {
                AS3Builtin_valueOf = 25
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, members StringManagerRef, HandleException and PublicNamespace, GetStringManager,
            // GetPublicNamespace, IsException, IgnoreException); the members between are gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
                bool IsException() const { return HandleException; }
                void IgnoreException() { HandleException = false; }

                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x90];
                bool HandleException;
                unsigned char unknown0a9[0xff];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                unsigned char unknown1b0[0x120];
            };

            // The string manager of the object's VM
            inline StringManager& Object::GetStringManager() const
            {
                return GetVM().GetStringManager();
            }

            // src: PDB 1.10.155 (class, members Kind, Obj and Name, the constructor from a namespace and a name, GetKind,
            // setKind, SetAttr, SetRTNameUnsafe, SetFromQName, PostProcessName)
            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                Abc::MultinameKind GetKind() const { return Kind; }

                void SetAttr(bool flag = true)
                {
                    Kind = static_cast<Abc::MultinameKind>((Kind & ~Abc::MN_Attr) | (-static_cast<int>(flag) & Abc::MN_Attr));
                }

            protected:
                void SetRTNameUnsafe(const Value& nameVal);

            private:
                void SetFromQName(const Value& nameVal);
                void PostProcessName(const bool fromQName);

                void setKind(Abc::MultinameKind kind) { Kind = kind; }

                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            // src: PC_PDB_2019 0x14207dae0 (function name)
            // @f4-second-body 0x14207dae0
            // A reference taken on whatever the value's kind holds
            void Value::AddRefInternal() const
            {
                switch (GetKind())
                {
                case kString:
                    AddRefString();
                    break;
                case kNamespace:
                case kObject:
                case kClass:
                case kFunction:
                case kThunkFunction:
                    AddRefObject();
                    break;
                case kThunkClosure:
                case kVTableIndClosure:
                    AddRefClosure();
                    break;
                default:
                    break;
                }
            }

            // src: PC_PDB_2019 0x14207db50 (function name)
            // @f4-second-body 0x14207db50
            // One more reference on the weak proxy
            void Value::AddRefWeakRef() const
            {
                Bonus.pWeakProxy->AddRef();
            }

            // src: PC_PDB_2019 0x1420c6b30 (function name)
            // @f4-second-body 0x1420c6b30
            // The weak proxy let go; the value becomes undefined
            void Value::ReleaseWeakRef()
            {
                Bonus.pWeakProxy->Release();

                Bonus.pWeakProxy = 0;
                value.VS._1.VObj = 0;
                value.VS._2.VObj = 0;

                SetWeakRef(false);
                SetKind(kUndefined);
            }

            // src: PC_PDB_2019 0x1420c6890 (function name)
            // @f4-second-body 0x1420c6890
            // The reference the value holds let go: a string's node, or the object of an object or a closure value (an
            // object pointer with its low bit set holds no reference: only the bit is cleared)
            void Value::ReleaseInternal()
            {
                switch (GetKind())
                {
                case kString:
                    value.VS._1.VStr->Release();
                    break;
                case kNamespace:
                    {
                        Instances::fl::Namespace* held = value.VS._1.VNs;

                        if (reinterpret_cast<unsigned __int64>(held) & 1)
                            value.VS._1.VNs = reinterpret_cast<Instances::fl::Namespace*>(reinterpret_cast<unsigned __int64>(held) - 1);
                        else if (held)
                            held->Release();
                    }
                    break;
                case kObject:
                case kClass:
                case kFunction:
                case kThunkFunction:
                    {
                        Object* held = value.VS._1.VObj;

                        if (reinterpret_cast<unsigned __int64>(held) & 1)
                            value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
                        else if (held)
                            held->Release();
                    }
                    break;
                case kThunkClosure:
                case kVTableIndClosure:
                    {
                        Object* held = value.VS._2.VObj;

                        if (reinterpret_cast<unsigned __int64>(held) & 1)
                            value.VS._2.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
                        else if (held)
                            held->Release();
                    }
                    break;
                default:
                    break;
                }
            }

            // src: PC_PDB_2019 0x142065bd0 (function name, parameter name)
            // @f4-second-body 0x142065bd0
            // A string value holding the string's node with a reference; the null string is a null object
            Value::Value(const ASString& v) : Flags(kString), value(v.GetNode())
            {
                if (v.IsNull())
                {
                    value = static_cast<ASStringNode*>(0);
                    SetKind(kObject);
                }
                else
                    AddRefString();
            }

            // src: PC_PDB_2019 0x142081400 (function name, parameter name)
            // @f4-second-body 0x142081400
            // A copy of another value over one that holds no reference, with the copy's reference taken
            void Value::AssignUnsafe(const Value& other)
            {
                if (&other != this)
                {
                    SIMD::IS::PrefetchObj(&other);
                    memcpy(this, &other, sizeof(Value));
                    AddRef();
                }
            }

            // src: PC_PDB_2019 0x1420b5180 (function name, parameter name)
            // @f4-second-body 0x1420b5180
            // A qualified-name instance (not its class) held as an object value
            bool IsQNameObject(const Value& v)
            {
                bool isQName = false;

                if (v.IsObject() && v.GetObjectA())
                {
                    Traits& traits = v.GetObjectA()->GetTraits();

                    if (traits.GetTraitsType() == Traits_QName && traits.IsInstanceTraits())
                        isQName = true;
                }

                return isQName;
            }

            // src: PC_PDB_2019 0x1420bee50 (function name, parameter name)
            // @f4-second-body 0x1420bee50
            // A name starting with '@' (unless it came from a qualified-name object) is an attribute name without the '@'
            void Multiname::PostProcessName(const bool fromQName)
            {
                if (Name.IsString() && !fromQName)
                {
                    const ASString text = Name.AsString();

                    if (!text.IsEmpty() && text[0] == '@')
                    {
                        SetAttr();
                        Name = text.Substring(1, text.GetSize());
                    }
                }
            }

            // src: PC_PDB_2019 0x1420cfcc0 (function name, parameter name)
            // @f4-second-body 0x1420cfcc0
            // The name and the namespace of a qualified-name object; the kind becomes a qualified name
            void Multiname::SetFromQName(const Value& nameVal)
            {
                Instances::fl::QName* qname = static_cast<Instances::fl::QName*>(nameVal.GetObjectA());

                Name = qname->GetLocalName();
                PostProcessName(true);

                Obj = qname->Ns;

                setKind(static_cast<Abc::MultinameKind>(GetKind() & ~Abc::MN_NameLate & ~Abc::MN_NS_Multi));
            }

            // src: PC_PDB_2019 0x1420d1dc0 (function name, parameter name)
            // @f4-second-body 0x1420d1dc0
            // The run-time name: a qualified-name object's name and namespace, any other value as the name
            void Multiname::SetRTNameUnsafe(const Value& nameVal)
            {
                if (IsQNameObject(nameVal))
                    SetFromQName(nameVal);
                else
                {
                    Name.AssignUnsafe(nameVal);
                    PostProcessName(false);
                }
            }

            // src: PC_PDB_2019 0x142061100 (function name, parameter names)
            // @f4-second-body 0x142061100
            // A qualified name in the given namespace
            Multiname::Multiname(Instances::fl::Namespace& ns, const Value& name) : Kind(Abc::MN_QName), Obj(&ns)
            {
                SetRTNameUnsafe(name);
            }

            class SlotInfo;

            // src: PDB 1.10.155 (class, members pSI, pValue, pObject, SlotIndex and This, the default constructor, IsFound,
            // operator bool, IsAsValue, IsAsObject, GetAsValue, GetAsObject); a value or object pointer carries its kind in
            // its low bits (1 a value, 2 an object)
            class PropRef
            {
            public:
                PropRef() : pSI(0), SlotIndex(0) {}

                bool IsFound() const
                {
                    return !This.IsUndefined() && (!IsAsValue() || GetAsValue() != 0) && (!IsAsObject() || GetAsObject() != 0);
                }

                operator bool() const { return IsFound(); }

                bool IsAsValue() const { return (reinterpret_cast<unsigned __int64>(pValue) & 1) != 0; }
                bool IsAsObject() const { return (reinterpret_cast<unsigned __int64>(pObject) & 2) != 0; }
                Value* GetAsValue() const { return reinterpret_cast<Value*>(reinterpret_cast<unsigned __int64>(pValue) & ~1ull); }
                Object* GetAsObject() const { return reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(pObject) & ~2ull); }

            private:
                union
                {
                    const SlotInfo* pSI;
                    Value* pValue;
                    Object* pObject;
                };
                unsigned __int64 SlotIndex;
                Value This;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, member pDispObj); the bases between it and Object and the members before
                    // pDispObj are one gap
                    class DisplayObject : public Object
                    {
                    public:
                        unsigned char unknown040[0x20];
                        Ptr<GFx::DisplayObject> pDispObj;
                        unsigned char unknown068[8];
                    };
                }
            }

            class VMAppDomain;

            // src: PDB 1.10.155 (class, bases, members pAS3CollectiblePtr, pAS3RawPtr, pDispObj, pClassName, AppDomain and
            // Flags, the virtual slots 12 to 14, GetDispObj, GetAS3Obj)
            class AvmDisplayObj : public NewOverrideBase<323>, public AvmDisplayObjBase
            {
            public:
                virtual void Bind(GFx::DisplayObject*);
                virtual void OnRemoved(bool);
                virtual unsigned int CreateASInstance(bool);

                GFx::DisplayObject* GetDispObj() const { return pDispObj; }
                // the object's AS3 instance: the raw pointer, else the collectible one; a pointer with its low bit set is
                // marked (the instance is at the address below it)
                Instances::fl_display::DisplayObject* GetAS3Obj() const
                {
                    Instances::fl_display::DisplayObject* obj = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();

                    if (reinterpret_cast<unsigned __int64>(obj) & 1)
                        obj = reinterpret_cast<Instances::fl_display::DisplayObject*>(reinterpret_cast<unsigned __int64>(obj) - 1);
                    return obj;
                }

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                GFx::DisplayObject* pDispObj;
                const char* pClassName;
                VMAppDomain* AppDomain;
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (class, bases, members MouseOverCnt and Flags)
            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            public:
                unsigned char MouseOverCnt;
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (class, bases, GetDisplayObjContainer, GetDisplayList, GetAS3ChildByName)
            class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
            {
            public:
                DisplayObjContainer* GetDisplayObjContainer() { return static_cast<DisplayObjContainer*>(GetDispObj()); }
                DisplayList& GetDisplayList() { return GetDisplayObjContainer()->GetDisplayList(); }

                SPtr<Instances::fl_display::DisplayObject> GetAS3ChildByName(const ASString& name);
            };

            // The display object's AVM object
            inline AvmDisplayObj* ToAvmDisplayObj(GFx::DisplayObject* po)
            {
                if (!po)
                    return 0;
                return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
            }

            // The container's AVM object
            inline AvmDisplayObjContainer* ToAvmDisplayObjContainer(DisplayObjContainer* po)
            {
                if (!po)
                    return 0;
                return static_cast<AvmDisplayObjContainer*>(po->GetAvmObjImpl()->ToAvmDispContainerBase());
            }

            bool AreDisplayObjectContainerTraits(Object* obj);

            // src: PDB 1.10.155 (function name)
            // @f4-second-body 0x142080740
            // An instance (not a class) of a display object container type
            bool AreDisplayObjectContainerTraits(Object* obj)
            {
                const Traits& traits = obj->GetTraits();

                // the container types run from DisplayObjectContainer to the end of the display object types: one unsigned
                // compare of the distance from the first
                return static_cast<unsigned int>(traits.GetTraitsType() - Traits_DisplayObjectContainer) < static_cast<unsigned int>(Traits_DisplayObject_End - Traits_DisplayObjectContainer) && traits.IsInstanceTraits();
            }

            // src: PC_PDB_2019 0x1420a07e0 (function name)
            // @f4-second-body 0x1420a07e0
            // The AS3 instance of the container's child of that name, the instance created first; none without such a child
            SPtr<Instances::fl_display::DisplayObject> AvmDisplayObjContainer::GetAS3ChildByName(const ASString& name)
            {
                GFx::DisplayObject* child = GetDisplayList().GetDisplayObjectByName(name, true);

                if (child)
                {
                    AvmDisplayObj* avmChild = ToAvmDisplayObj(child);

                    avmChild->CreateASInstance(true);
                    return avmChild->GetAS3Obj();
                }
                return 0;
            }

            // src: PDB 1.10.155 (class, base)
            class ASVM : public VM
            {
            };

            // src: PDB 1.10.155 (class, base, members pAVM and BuiltinsMgr, GetAVM, GetStringManager); the members between
            // are gaps
            class MovieRoot : public ASMovieRootBase
            {
            public:
                ASVM* GetAVM() const { return pAVM.GetPtr(); }
                StringManager* GetStringManager() { return &BuiltinsMgr; }

                unsigned char unknown000[0x48];
                AutoPtr<ASVM> pAVM;
                unsigned char unknown050[0x110];
                StringManager BuiltinsMgr;
            };
        }

        // src: PDB 1.10.155 (class, the nested class ObjectInterface with its base, member pMovieRoot, the destructor,
        // GetMovieImpl, HasMember)
        class Value
        {
        public:
            class ObjectInterface : public NewOverrideBase<327>
            {
            public:
                virtual ~ObjectInterface();

                MovieImpl* GetMovieImpl() const { return pMovieRoot; }

                bool HasMember(void* pdata, const char* name, bool isdobj) const;

                MovieImpl* pMovieRoot;
            };
        };

        // Whether the AS3 object behind pdata has the named property or, a display object container's instance, a child
        // of that name; isdobj is not used
        bool Value::ObjectInterface::HasMember(void* pdata, const char* name, bool isdobj) const
        {
            AS3::Object* obj = static_cast<AS3::Object*>(pdata);
            AS3::MovieRoot* as3Root = static_cast<AS3::MovieRoot*>(GetMovieImpl()->pASMovieRoot.GetPtr());
            AS3::VM* as3Vm = as3Root->GetAVM();

            AS3::Multiname mn(as3Root->GetAVM()->GetPublicNamespace(), as3Root->GetStringManager()->CreateString(name));
            AS3::PropRef prop;

            obj->FindProperty(prop, mn, AS3::FindGet);
            if (!prop)
            {
                // not a property: a container may hold a display object of that name
                if (AS3::AreDisplayObjectContainerTraits(obj))
                {
                    AS3::AvmDisplayObjContainer* avmCont = AS3::ToAvmDisplayObjContainer(static_cast<AS3::Instances::fl_display::DisplayObject*>(obj)->pDispObj->CharToDisplayObjContainer());
                    ASString propName = as3Root->GetStringManager()->CreateString(name);

                    if (avmCont->GetAS3ChildByName(propName))
                        return true;

                    if (as3Vm->IsException())
                        as3Vm->IgnoreException();
                    return false;
                }
            }
            return prop;
        }
    }
}
}   // namespace f4m_1420afcb0
