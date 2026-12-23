// src/f4staging/f4blk_1420a0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include <new>

// @f4 0x1420a4460
namespace f4m_1420a4460 {
// src: PC_PDB_2019 0x1420a4460 (function name, parameter names, the locals value and v)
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

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* GetNullStringNode() { return &NullStringNode; }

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

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, GetBuiltinNodeHolder,
        // GetBuiltin)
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

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        class Value;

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
                bool operator!() const { return !Result; }

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
            // enumerators, the Hint enumeration, GetKind, IsString, IsObject, IsPrimitive, GetObjectA, AsString, operator=, Assign,
            // AssignUnsafe, Swap, the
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
                Value(const ASString& v) : Flags(kString), value(v.GetNode())
                {
                    if (v.IsNull())
                    {
                        value = static_cast<ASStringNode*>(0);
                        SetKind(kObject);
                    }
                    else
                        AddRefString();
                }
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsString(const KindType k) { return k == kString; }
                bool IsString() const { return IsString(GetKind()); }
                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }

                Object* GetObjectA() const { return value.VS._1.VObj; }
                ASString AsString() const { return ASString(value); }

                enum Hint
                {
                    hintNone = 0,
                    hintNumber = 1,
                    hintString = 2
                };

                static bool IsPrimitive(const KindType k) { return k < kThunk || k == kString; }
                bool IsPrimitive() const { return IsPrimitive(GetKind()); }

                // exchanges every field of two values; no reference is taken or let go
                void Swap(Value& other)
                {
                    const unsigned long tmpFlags = other.Flags;
                    const Extra tmpBonus = other.Bonus;
                    const VU tmpValue = other.value;

                    other.Flags = Flags;
                    other.Bonus = Bonus;
                    other.value = value;

                    Flags = tmpFlags;
                    Bonus = tmpBonus;
                    value = tmpValue;
                }

                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

                void Assign(const ASString& v);
                // a copy of another value over one that holds no reference, with the copy's reference taken
                void AssignUnsafe(const Value& other)
                {
                    if (&other != this)
                    {
                        SIMD::IS::PrefetchObj(&other);
                        memcpy(this, &other, sizeof(Value));
                        AddRef();
                    }
                }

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
                void AddRefInternal() const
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
                void ReleaseInternal();

                void AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }

                void ReleaseWeakRef()
                {
                    Bonus.pWeakProxy->Release();

                    Bonus.pWeakProxy = 0;
                    value.VS._1.VObj = 0;
                    value.VS._2.VObj = 0;

                    SetWeakRef(false);
                    SetKind(kUndefined);
                }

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

                // the library declares Release force-inlined (SF_INLINE)
                __forceinline void Release()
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

            // src: PDB 1.10.155 (enumeration and the enumerators of the date, qualified-name, XML and XML list types)
            enum BuiltinTraitsType
            {
                Traits_Date = 8,
                Traits_QName = 12,
                Traits_XML = 13,
                Traits_XMLList = 14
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

            // src: PDB 1.10.155 (class, base, member pTraits, the virtual slots 3 to 10, GetTraits, GetVM,
            // GetStringManager, GetDefaultValueUnsafe); the members after pTraits are one gap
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

                CheckResult GetDefaultValueUnsafe(Value& result, Value::Hint hint);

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

            // src: PC_PDB_2019 0x1420b5180 (function name, parameter name)
            // A qualified-name instance (not its class) held as an object value
            inline bool IsQNameObject(const Value& v)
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

            // src: PDB 1.10.155 (enumeration and the enumerators of the built-in strings "toString" and "valueOf")
            enum BuiltinType
            {
                AS3Builtin_toString = 24,
                AS3Builtin_valueOf = 25
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, members StringManagerRef and PublicNamespace, GetStringManager,
            // GetPublicNamespace); the members between are gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }

                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x190];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                unsigned char unknown1b0[0x120];
            };

            // The string manager of the object's VM
            inline StringManager& Object::GetStringManager() const
            {
                return GetVM().GetStringManager();
            }

            // src: PDB 1.10.155 (class, members Kind, Obj and Name, the constructor from a namespace and a name, the
            // destructor, GetKind, setKind, SetAttr, SetRTNameUnsafe, SetFromQName, PostProcessName)
            class Multiname
            {
            public:
                // a qualified name in the given namespace
                Multiname(Instances::fl::Namespace& ns, const Value& name) : Kind(Abc::MN_QName), Obj(&ns)
                {
                    SetRTNameUnsafe(name);
                }

                ~Multiname() {}

                Abc::MultinameKind GetKind() const { return Kind; }

                void SetAttr(bool flag = true)
                {
                    Kind = static_cast<Abc::MultinameKind>((Kind & ~Abc::MN_Attr) | (-static_cast<int>(flag) & Abc::MN_Attr));
                }

            protected:
                // The run-time name: a qualified-name object's name and namespace, any other value as the name
                void SetRTNameUnsafe(const Value& nameVal)
                {
                    if (IsQNameObject(nameVal))
                        SetFromQName(nameVal);
                    else
                    {
                        Name.AssignUnsafe(nameVal);
                        PostProcessName(false);
                    }
                }

            private:
                // The name and the namespace of a qualified-name object; the kind becomes a qualified name
                void SetFromQName(const Value& nameVal)
                {
                    Instances::fl::QName* qname = static_cast<Instances::fl::QName*>(nameVal.GetObjectA());

                    Name = qname->GetLocalName();
                    PostProcessName(true);

                    Obj = qname->Ns;

                    setKind(static_cast<Abc::MultinameKind>(GetKind() & ~Abc::MN_NameLate & ~Abc::MN_NS_Multi));
                }

                // A name starting with '@' (unless it came from a qualified-name object) is an attribute name without the '@'
                void PostProcessName(const bool fromQName)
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

                void setKind(Abc::MultinameKind kind) { Kind = kind; }

                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            // src: PC_PDB_2019 0x1420a4460 (function name, parameter names, the locals value and v)
            // written after the Scaleform GFx 4.3 source
            CheckResult Object::GetDefaultValueUnsafe(Value& result, Value::Hint hint)
            {
                StringManager& sm = GetStringManager();
                VM& vm = GetVM();
                Instances::fl::Namespace& ns = vm.GetPublicNamespace();
                BuiltinTraitsType tt = GetTraits().GetTraitsType();

                // XML and XMLList always give a string and ignore the hint
                if (tt == Traits_XML || tt == Traits_XMLList)
                    hint = Value::hintString;

                if (hint == Value::hintNone)
                {
                    if (tt == Traits_Date)
                        hint = Value::hintString;
                    else
                        hint = Value::hintNumber;
                }

                Value value;

                if (hint == Value::hintString)
                {
                    {
                        const ASString& name = sm.GetBuiltin(AS3Builtin_toString);
                        if (!ExecutePropertyUnsafe(Multiname(ns, name), value, 0, 0))
                            return false;

                        result.Swap(value);

                        if (result.IsPrimitive())
                            return true;
                    }

                    {
                        Value v;
                        const ASString& name = sm.GetBuiltin(AS3Builtin_valueOf);
                        if (!ExecutePropertyUnsafe(Multiname(ns, name), v, 0, 0))
                            return false;

                        result.Swap(v);
                    }
                }
                else
                {
                    {
                        const ASString& name = sm.GetBuiltin(AS3Builtin_valueOf);
                        if (!ExecutePropertyUnsafe(Multiname(ns, name), value, 0, 0))
                            return false;

                        result.Swap(value);

                        if (result.IsPrimitive())
                            return true;
                    }

                    {
                        Value v;
                        const ASString& name = sm.GetBuiltin(AS3Builtin_toString);
                        if (!ExecutePropertyUnsafe(Multiname(ns, name), v, 0, 0))
                            return false;

                        result.Swap(v);
                    }
                }

                return true;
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

        }
    }
}
}   // namespace f4m_1420a4460

// @f4 0x1420a4f30
namespace f4m_1420a4f30 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long SInt32;
    typedef unsigned long UInt32;
    typedef __int64 SPInt;

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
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
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            struct WeakProxy
            {
                int RefCount;
            };

            struct StrNode
            {
                void* unk00[3];
                unsigned RefCount;
            };

            // GC ref-counted base (RefCountBaseGC): the count shares its dword with GC flag bits
            struct RefCounted
            {
                enum
                {
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }

                void* unk00[4];
                unsigned RefCount;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public RefCounted
                    {
                    };
                }
            }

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
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17,
                    kKindMask = 0x1F
                };

                Value() : Flags(kUndefined), Bonus() {}
                Value(bool v) : Flags(kBoolean), Bonus(), value(v) {}
                Value(SInt32 v) : Flags(kInt), Bonus(), value(v) {}
                Value(UInt32 v) : Flags(kUInt), Bonus(), value(v) {}
                Value(double v) : Flags(kNumber), Bonus(), value(v) {}
                Value(const ASString& v);
                // Value(Instances::fl::Namespace*) has no decorated name in the symbol map; called through
                // this placeholder (same convention: destination in rcx, returned in rax)
                static Value FUN_142167f10(Instances::fl::Namespace* v);
                __forceinline Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                        other.AddRef();
                }

                static const Value& GetUndefined();
                static const Value& GetNull();

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        ++Bonus.pWeakProxy->RefCount;
                        return;
                    }
                    switch (GetKind())
                    {
                    case kString:
                        ++value.VStrS.VStr->RefCount;
                        break;
                    case kNamespace:
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        if (value.VS.VObj1)
                            value.VS.VObj1->AddRef();
                        break;
                    case kThunkClosure:
                    case kVTableIndClosure:
                        if (value.VS.VObj2)
                            value.VS.VObj2->AddRef();
                        break;
                    default:
                        break;
                    }
                }

            public:
                unsigned Flags;
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union VU
                {
                    VU() {}
                    VU(bool v) : VBool(v) {}
                    VU(SInt32 v) : VInt(v) {}
                    VU(UInt32 v) : VUInt(v) {}
                    VU(double v) : VNumber(v) {}

                    bool VBool;
                    SInt32 VInt;
                    UInt32 VUInt;
                    double VNumber;
                    struct
                    {
                        RefCounted* VObj1;
                        RefCounted* VObj2;
                    } VS;
                    struct
                    {
                        StrNode* VStr;
                    } VStrS;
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
            // the body of Value::GetUndefined(), expanded in place at the fall-through return
            inline const Value& GetUndefinedValue()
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
                enum ConstKind
                {
                    CONSTANT_Undefined = 0x00,
                    CONSTANT_Utf8 = 0x01,
                    CONSTANT_Int = 0x03,
                    CONSTANT_UInt = 0x04,
                    CONSTANT_PrivateNs = 0x05,
                    CONSTANT_Double = 0x06,
                    CONSTANT_Namespace = 0x08,
                    CONSTANT_False = 0x0A,
                    CONSTANT_True = 0x0B,
                    CONSTANT_Null = 0x0C,
                    CONSTANT_PackageNamespace = 0x16,
                    CONSTANT_PackageInternalNs = 0x17,
                    CONSTANT_ProtectedNamespace = 0x18,
                    CONSTANT_ExplicitNamespace = 0x19,
                    CONSTANT_StaticProtectedNs = 0x1A
                };

                class ValueDetail
                {
                public:
                    ConstKind GetKind() const { return static_cast<ConstKind>(Kind); }
                    SInt32 GetIndex() const { return ValueIndex; }

                    unsigned char Kind;
                    SInt32 ValueIndex;
                };

                template <class T>
                struct ConstArray
                {
                    const T& operator[](UPInt i) const { return Data[i]; }

                    T* Data;
                    UPInt Size;
                    UPInt Capacity;
                };

                class ConstPool
                {
                public:
                    SInt32 GetInt(UPInt ind) const { return ConstInt[ind]; }
                    UInt32 GetUInt(UPInt ind) const { return ConstUInt[ind]; }
                    double GetDouble(UPInt ind) const;

                    void* unk00[2];
                    ConstArray<SInt32> ConstInt;
                    ConstArray<UInt32> ConstUInt;
                };

                // stand-in: only the constant pool is reached here
                class File
                {
                public:
                    const ConstPool& GetConstPool() const { return Const_Pool; }

                    void* unk00[5];
                    ConstPool Const_Pool;
                };
            }

            class VMFile
            {
            public:
                ASString GetInternedString(UPInt ind);
                Instances::fl::Namespace& GetInternedNamespace(UPInt ind);
            };

            // stand-in: only the ABC file pointer is reached here
            class VMAbcFile : public VMFile
            {
            public:
                Value GetDetailValue(const Abc::ValueDetail& d);
                const Abc::ConstPool& GetConstPool() const { return File->GetConstPool(); }

                void* unk00[19];
                Abc::File* File;
            };

            // src: PC_PDB_2019 0x1420a4f30
            Value VMAbcFile::GetDetailValue(const Abc::ValueDetail& d)
            {
                if (d.GetIndex() > 0)
                {
                    const SInt32 ind = d.GetIndex();
                    switch (d.GetKind())
                    {
                    case Abc::CONSTANT_Int:
                        return Value(GetConstPool().GetInt(ind));
                    case Abc::CONSTANT_UInt:
                        return Value(GetConstPool().GetUInt(ind));
                    case Abc::CONSTANT_Double:
                        return Value(GetConstPool().GetDouble(ind));
                    case Abc::CONSTANT_Utf8:
                        return Value(GetInternedString(ind));
                    case Abc::CONSTANT_True:
                        return Value(true);
                    case Abc::CONSTANT_False:
                        return Value(false);
                    case Abc::CONSTANT_Null:
                        return Value::GetNull();
                    case Abc::CONSTANT_Undefined:
                        return Value::GetUndefined();
                    case Abc::CONSTANT_Namespace:
                    case Abc::CONSTANT_PackageNamespace:
                    case Abc::CONSTANT_PackageInternalNs:
                    case Abc::CONSTANT_ProtectedNamespace:
                    case Abc::CONSTANT_ExplicitNamespace:
                    case Abc::CONSTANT_StaticProtectedNs:
                    case Abc::CONSTANT_PrivateNs:
                        return Value::FUN_142167f10(&GetInternedNamespace(ind));
                    default:
                        break;
                    }
                }
                return GetUndefinedValue();
            }
        }
    }
}
}   // namespace f4m_1420a4f30
