// src/f4staging/f4blk_142080000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>
#include <new>

// @f4 0x142088350
namespace f4m_142088350 {
// src: PC_PDB_2019 0x142088350 (function name, parameter names, the locals n and v)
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

        // src: PDB 1.10.155 (namespace NumberUtil, IsNaNOrInfinity, IsPOSITIVE_ZERO, IsNEGATIVE_ZERO)
        namespace NumberUtil
        {
            // a double's bit pattern read as a 64-bit integer; the exponent bits all set mean not a number or an infinity
            inline bool IsNaNOrInfinity(double v)
            {
                union
                {
                    unsigned __int64 I;
                    double D;
                } u;

                u.D = v;
                return (u.I & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL;
            }

            bool IsPOSITIVE_ZERO(double v);
            bool IsNEGATIVE_ZERO(double v);
        }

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
                    // src: PDB 1.10.155 (class, base, member Uri, GetUri); the members before it are gaps
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }

                        unsigned char unknown028[0x10];
                        ASString Uri;
                        unsigned char unknown040[0x28];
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
                const Instances::fl::Namespace& AsNamespace() const { return *value.VS._1.VNs; }

                // null for an object or a string value that holds no pointer
                bool IsNull() const
                {
                    const KindType k = GetKind();

                    return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
                }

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

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                void Assign(const ASString& v);
                void Assign(const Value& other);

                // a number over a value that holds no reference
                void SetNumberUnsafe(double v)
                {
                    SetKind(kNumber);
                    value = VU(v);
                }

                // a number over any value, the held reference let go
                void SetNumber(double v)
                {
                    Release();
                    SetKind(kNumber);
                    value = VU(v);
                }

                // Can throw exceptions: false when a script method of the object threw
                CheckResult Convert2PrimitiveValueUnsafeHintNumber(Value& result) const;

                CheckResult Convert2Number(double& result) const;

                // Can throw exceptions: false when a script method of the object threw
                CheckResult Convert2UInt32(unsigned long& result) const;

                // Can throw exceptions: false when a script method of the object threw. The cheap kinds are converted on
                // the spot, any other kind by the out-of-line part
                CheckResult Convert2NumberInline(double& result) const;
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
                    bool VBool;
                    long VInt;
                    unsigned long VUInt;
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
                    VU(double v) : VNumber(v) {}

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

                CheckResult Convert2NumberInternal(double& result, KindType kind) const;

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
            // @f4-second-body 0x1420a4460
            // written after the Scaleform GFx 4.3 source
            CheckResult Object::GetDefaultValueUnsafe(Value& result, Value::Hint hint)
            {
                StringManager& strings = GetStringManager();
                VM& machine = GetVM();
                Instances::fl::Namespace& publicNs = machine.GetPublicNamespace();
                BuiltinTraitsType traitsType = GetTraits().GetTraitsType();

                // XML and XMLList always give a string and ignore the hint
                if (traitsType == Traits_XML || traitsType == Traits_XMLList)
                    hint = Value::hintString;

                if (hint == Value::hintNone)
                {
                    if (traitsType == Traits_Date)
                        hint = Value::hintString;
                    else
                        hint = Value::hintNumber;
                }

                Value value;

                if (hint == Value::hintString)
                {
                    {
                        const ASString& methodName = strings.GetBuiltin(AS3Builtin_toString);
                        if (!ExecutePropertyUnsafe(Multiname(publicNs, methodName), value, 0, 0))
                            return false;

                        result.Swap(value);

                        if (result.IsPrimitive())
                            return true;
                    }

                    {
                        Value v;
                        const ASString& methodName = strings.GetBuiltin(AS3Builtin_valueOf);
                        if (!ExecutePropertyUnsafe(Multiname(publicNs, methodName), v, 0, 0))
                            return false;

                        result.Swap(v);
                    }
                }
                else
                {
                    {
                        const ASString& methodName = strings.GetBuiltin(AS3Builtin_valueOf);
                        if (!ExecutePropertyUnsafe(Multiname(publicNs, methodName), value, 0, 0))
                            return false;

                        result.Swap(value);

                        if (result.IsPrimitive())
                            return true;
                    }

                    {
                        Value v;
                        const ASString& methodName = strings.GetBuiltin(AS3Builtin_toString);
                        if (!ExecutePropertyUnsafe(Multiname(publicNs, methodName), v, 0, 0))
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

            // src: PC_PDB_2019 0x142087840 (function name, parameter name)
            // @f4-second-body 0x142087840
            // The primitive value of a value for a number context (ECMA-262 9.1): a primitive is copied, a namespace gives its
            // URI, the thunk kinds give 0, an object is asked for its default value with the number hint and a null one
            // gives 0
            CheckResult Value::Convert2PrimitiveValueUnsafeHintNumber(Value& result) const
            {
                if (IsPrimitive())
                    result = *this;
                else
                {
                    switch (GetKind())
                    {
                    case kNamespace:
                        result = AsNamespace().GetUri();
                        return true;

                    case kThunk:
                    case kThunkClosure:
                    case kVTableInd:
                    case kVTableIndClosure:
                        result.SetNumber(0.0);
                        return true;

                    default:
                        break;
                    }

                    Object* target = GetObjectA();

                    if (target)
                    {
                        if (!target->GetDefaultValueUnsafe(result, hintNumber))
                            return false;
                    }
                    else
                        result.SetNumberUnsafe(0.0);
                }

                return true;
            }

            // src: PC_PDB_2019 0x1420872e0 (function name, parameter name)
            // @f4-second-body 0x1420872e0
            CheckResult Value::Convert2Number(double& result) const
            {
                return Convert2NumberInline(result);
            }

            // src: PC_PDB_2019 0x1420886e0 (function name, parameter name)
            // @f4-second-body 0x1420886e0
            // The 32-bit integer a number converts to (ECMA-262 9.5): not a number, an infinity and both zeros give 0, the
            // fraction is dropped, the magnitude reduced modulo 2^32 and a result from 2^31 up wraps to the negative side
            int ConvertDouble2SInt32(double n)
            {
                if (NumberUtil::IsNaNOrInfinity(n) || NumberUtil::IsNEGATIVE_ZERO(n) || NumberUtil::IsPOSITIVE_ZERO(n))
                    return 0;

                double magnitude = n < 0.0 ? ::floor(-n) : ::floor(n);

                if (magnitude > 4294967295.0)
                    magnitude = ::fmod(magnitude, 4294967296.0);

                if (magnitude >= 2147483648.0)
                {
                    const int excess = static_cast<int>(magnitude - 2147483648.0);

                    if (n < 0.0)
                        return 0x80000000 - excess;
                    else
                        return 0x80000000 + excess;
                }
                else
                    return static_cast<int>(n < 0.0 ? -magnitude : magnitude);
            }

            // src: PC_PDB_2019 0x142088350 (function name, parameter names, the locals n and v)
            // written after the Scaleform GFx 4.3 source
            // The value as an unsigned 32-bit integer (ECMA-262 9.6): the cheap kinds on the spot, a number or a string
            // through the signed conversion of its number, null and the thunks give 0, any other value through its
            // primitive form. False when a conversion threw
            CheckResult Value::Convert2UInt32(unsigned long& result) const
            {
                switch (GetKind())
                {
                case kUndefined:
                case kThunk:
                case kThunkFunction:
                    result = 0;
                    break;
                case kUInt:
                    result = value.VS._1.VUInt;
                    break;
                case kInt:
                    result = static_cast<unsigned long>(value.VS._1.VInt);
                    break;
                case kBoolean:
                    result = value.VS._1.VBool ? 1 : 0;
                    break;
                case kNumber:
                    result = static_cast<unsigned long>(ConvertDouble2SInt32(value.VNumber));
                    break;
                case kString:
                    if (value.VS._1.VStr)
                    {
                        double n;

                        if (!Convert2Number(n))
                            return false;

                        result = static_cast<unsigned long>(ConvertDouble2SInt32(n));
                    }
                    else
                        result = 0;
                    break;
                default:
                    if (IsNull())
                        result = 0;
                    else
                    {
                        Value v;

                        if (!Convert2PrimitiveValueUnsafeHintNumber(v))
                            return false;

                        if (!v.Convert2UInt32(result))
                            return false;
                    }
                }

                return true;
            }

        }
    }
}
}   // namespace f4m_142088350

// @f4 0x1420887e0
#pragma push_macro("SF_INLINE")
namespace f4m_1420887e0 {
// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const DAT_142eaf310[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class MemoryHeap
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
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    template <class T>
    SF_INLINE void ConstructArray(void* p, UPInt count)
    {
        UPInt i;
        T* pdata = (T*)p;
        for (i = 0; i < count; ++i, ++pdata)
            Construct<T>(pdata);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        SF_INLINE void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                ConstructArray<T>(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const ValueType& val) { Data.PushBack(val); }
        ValueType Pop();

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (DAT_142eaf310) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = DAT_142eaf310; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt FUN_1421b8720() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr FUN_1421b8660() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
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

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace InstanceTraits
            {
                class Traits;
            }

            struct ThunkInfo;

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                InstanceTraits::Traits& GetITraitsString() const;
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
            };

            class Object;

            struct WeakProxy
            {
                int RefCount;
            };

            struct StrNode
            {
                void* unk00[3];
                unsigned RefCount;
            };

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
                    kNumber = 4,
                    kInstanceTraits = 8,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (IsRefCounted())
                        AddRef();
                }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            WeakProxy* p = (WeakProxy*)Bonus;
                            if (--p->RefCount == 0)
                                DAT_146577eb0->Free(p);
                        }
                        else
                            ReleaseInternal();
                    }
                }

                Value() : Flags(kUndefined), Bonus(0) {}
                enum TraceNullType
                {
                    NullOrNot = 0,
                    NotNull = 2
                };

                Value(InstanceTraits::Traits& tr, TraceNullType isNull) { Bonus = 0; Flags = kInstanceTraits | ((isNull & ~8u) << 5); value.VS.VObj1 = (RefCounted*)&tr; }

                void Assign(const ASString& v);
                __declspec(noalias) void Assign(const Value& other);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void SetWith() { Flags |= 0x100; }

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        ++((WeakProxy*)Bonus)->RefCount;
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
                void ReleaseWeakRef()
                {
                    WeakProxy* p = (WeakProxy*)Bonus;
                    if (--p->RefCount == 0)
                        DAT_146577eb0->Free(p);
                }
                __declspec(noalias) void ReleaseInternal();

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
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

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(UPInt ind) : Index(ind) {}
                UPInt Get() const { return Index; }

                UPInt Index;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    char unk00[0xc8];
                    InstanceTraits::Traits* ITraits;
                };
            }

            // stand-in: only the String class traits are reached here
            struct VMTraitsTable
            {
                char unk00[0x210];
                ClassTraits::Traits* TraitsString;
            };

            inline InstanceTraits::Traits& VM::GetITraitsString() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsString->GetInstanceTraits(); }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_esc_xattr = 0x72
                    };
                }
            }

            class VMAbcFile
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x28];
                VM* pVM;
            };

            namespace TR
            {
                class State;

                struct MethodContext
                {
                    char unk00[0x28];
                    VMAbcFile* pFile;
                };
            }

            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode);

            public:
                void* unk00[4];
                TR::MethodContext* pContext;
            };

            namespace TR
            {
                // stand-in: only the fields reached here
                class State
                {
                public:

                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void ConvertOpTo(InstanceTraits::Traits& tr, Value::TraceNullType isNull);

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

                // src: PC_PDB_2019 0x1420887e0
                void State::ConvertOpTo(InstanceTraits::Traits& tr, Value::TraceNullType isNull)
                {
                    OpStack.Back().Assign(Value(tr, isNull));
                }
            }
        }
    }
}
}   // namespace f4m_1420887e0
#pragma pop_macro("SF_INLINE")

// @f4 0x1420888e0
namespace f4m_1420888e0 {
namespace Scaleform { namespace GFx {
struct ASStringNode {
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
    uint64_t unk00, unk08, unk10;
    int RefCount;   // 18
};
class ASString {
public:
    ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};
namespace AS3 {
struct TypeInfo;
class Value;
class VMAppDomain;
namespace ClassTraits {
class Traits {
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
    virtual bool Coerce(const Value& value, Value& result) const;   // 58
};
}
class VM;
namespace Impl {
bool ConvertTO(VM& vm, Value& to, const Value& from, VMAppDomain& appDomain, const TypeInfo& ti);
}
class VM {
    friend bool Impl::ConvertTO(VM& vm, Value& to, const Value& from, VMAppDomain& appDomain, const TypeInfo& ti);
public:
    enum ErrorID { eClassNotFoundError = 1014, eCheckTypeFailedError = 1034 };
    class Error {
    public:
        Error(ErrorID id, VM& vm);
        int ID;            // 00
        ASString Message;  // 08
    };
    const ClassTraits::Traits* Resolve2ClassTraits(const TypeInfo& ti, VMAppDomain& appDomain);
private:
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
};
}}}

using namespace Scaleform::GFx::AS3;
extern const TypeInfo DAT_142ebdb48;   // error TypeInfo (class not found)
extern const TypeInfo DAT_142ebdf70;   // error TypeInfo (check type failed)

// src: PC_PDB_2019 0x1420888e0
bool Impl::ConvertTO(VM& vm, Value& to, const Value& from, VMAppDomain& appDomain, const TypeInfo& ti) {
    const ClassTraits::Traits* ctr = vm.Resolve2ClassTraits(ti, appDomain);
    if (ctr == 0) {
        vm.ThrowErrorInternal(VM::Error(VM::eClassNotFoundError, vm), DAT_142ebdb48);
        return false;
    }
    if (!ctr->Coerce(from, to)) {
        vm.ThrowErrorInternal(VM::Error(VM::eCheckTypeFailedError, vm), DAT_142ebdf70);
        return false;
    }
    return true;
}
}   // namespace f4m_1420888e0

// @f4 0x142088b20
namespace f4m_142088b20 {
// src: PC_PDB_2019 0x142088b20 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; gaps and unnamed virtual slots are named by offset)
namespace Scaleform
{
struct AllocInfo;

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
    virtual void* Alloc(size_t, const AllocInfo*) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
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

// src: PDB 1.10.155 (class template, members pObject and Owner, GetPtr)
template <class Owned>
class AutoPtr
{
public:
    Owned* GetPtr() const { return pObject; }

private:
    Owned* pObject;
    bool Owner;
};

// src: PDB 1.10.155 (class template, member pObject, the member access and the conversion)
template <class Held>
class Ptr
{
public:
    Held* operator->() const { return pObject; }
    operator Held*() const { return pObject; }

private:
    Held* pObject;
};

// src: PDB 1.10.155 (class, struct DataDesc, the heap type enumeration, the member union, GetData, the conversion to a
// C string)
class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];
    };

    enum HeapType
    {
        HT_Global = 0,
        HT_Local = 1,
        HT_Dynamic = 2,
        HT_Mask = 3
    };

    operator const char*() const { return GetData()->Data; }

private:
    typedef union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    } DataDescUnion;

    // the descriptor with the heap type bits cleared
    DataDesc* GetData() const
    {
        DataDescUnion plain;
        plain.pData = pData;
        plain.HeapTypeBits = (plain.HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask));
        return plain.pData;
    }

    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
};

// src: PDB 1.10.155 (class, the reference count with its virtual destructor)
class RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImplCore();

protected:
    int RefCount;
};

// src: PDB 1.10.155 (class, base)
class RefCountNTSImpl : public RefCountNTSImplCore
{
};

class WeakPtrProxy;

// src: PDB 1.10.155 (class, base, member pWeakProxy)
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
public:
    virtual ~RefCountWeakSupportImpl();

protected:
    WeakPtrProxy* pWeakProxy;
};

// src: PDB 1.10.155 (class template, base)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
};

// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, StatTag>
{
};

namespace Render
{
// src: PDB 1.10.155 (class template, members Width and Height, the constructors, SetSize)
template <class Extent>
class Size
{
public:
    Size() {}
    Size(const Size<Extent>& source) { SetSize(source.Width, source.Height); }

    void SetSize(Extent newWidth, Extent newHeight)
    {
        Width = newWidth;
        Height = newHeight;
    }

    Extent Width;
    Extent Height;
};

// src: PDB 1.10.155 (class, the virtual destructor, GetSize; the slots between are named by offset)
class ImageBase
{
public:
    virtual ~ImageBase();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual Size<unsigned long> GetSize() const = 0;
};
}

namespace GFx
{
struct ASStringNode;

// src: PDB 1.10.155 (class, member Id, the copy constructor)
class ResourceId
{
public:
    ResourceId(const ResourceId& source) { Id = source.Id; }

private:
    unsigned long Id;
};

// src: PDB 1.10.155 (class, GetNameOfExportedResource)
class MovieDefImpl
{
public:
    const String* GetNameOfExportedResource(ResourceId) const;
};

// src: PDB 1.10.155 (class, member pImage, GetImage); the members before it are one gap
class ImageResource
{
public:
    Render::ImageBase* GetImage() { return pImage; }

private:
    unsigned char unknown000[0x18];
    Render::ImageBase* pImage;
};

// src: PDB 1.10.155 (class, vfptr)
class ASMovieRootBase
{
public:
    virtual ~ASMovieRootBase();
};

// src: PDB 1.10.155 (class template, base of the display object)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase();
    virtual bool IsVerboseActionErrors() const;
};

// src: PDB 1.10.155 (class, bases, members pASRoot and Id, GetId, GetASMovieRoot, GetResourceMovieDef; the slots
// before it are named by offset, the members after Id are one gap)
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
public:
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
    virtual MovieDefImpl* GetResourceMovieDef() const;

    ResourceId GetId() const { return Id; }
    ASMovieRootBase* GetASMovieRoot() const { return pASRoot; }

protected:
    ASMovieRootBase* pASRoot;
    ResourceId Id;
    unsigned char unknown02c[0x44];
};

// src: PDB 1.10.155 (class, base); its members are one gap
class DisplayObject : public DisplayObjectBase
{
protected:
    unsigned char unknown070[0x20];
};

// src: PDB 1.10.155 (class, vfptr)
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
};

namespace AS3
{
template <int Id>
class RefCountCollector;

class ASRefCountCollector;
class STPtr;
class Value;
class VMAppDomain;
class AvmBitmap;

// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck)
class CheckResult
{
public:
    CheckResult(bool success) : Result(success) {}
    CheckResult(const CheckResult& source) : Result(source.Result) {}
    ~CheckResult() {}

    void DoNotCheck() const {}

private:
    bool Result;
};

// src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
// Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
// count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
// the PDB lacks the enumerators); the collector links before it are one gap
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
    friend class RefCountCollector<Id>;
    friend class ASRefCountCollector;
    friend class Value;
    friend class STPtr;
    template <class Pointee>
    friend class SPtr;
    template <class Pointee>
    friend class APtr;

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

private:
    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void Increment() const { ++RefCount; }
    unsigned int Decrement() const { return (--RefCount) & 0x3fffffu; }
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
    void ReleaseInternal() const;

    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }

    void Release() const;

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;
};

// src: PC_PDB_2019 0x1420c5aa0 (function name)
template <int Id>
inline void RefCountBaseGC<Id>::Release() const
{
    if (IsRefCntZero())
        return;

    Decrement();
    ReleaseInternal();
}

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

// src: PDB 1.10.155 (class template, member pObject, the constructor, the destructor, the assignment from a pointer,
// SetPtr, GetPtr, the member access, the dereference, the conversion, AddRef, Release)
template <class Pointee>
class SPtr
{
public:
    SPtr(Pointee* object = 0) : pObject(object) { AddRef(); }
    ~SPtr() { Release(); }

    SPtr<Pointee>& operator=(Pointee* object)
    {
        return SetPtr(object);
    }

    SPtr<Pointee>& SetPtr(Pointee* object)
    {
        if (object != pObject)
        {
            if (object)
                object->AddRef();
            Release();

            pObject = object;
        }

        return *this;
    }

    Pointee* operator->() const { return pObject; }
    Pointee& operator*() const { return *pObject; }
    Pointee* GetPtr() const { return pObject; }
    operator Pointee*() const { return pObject; }

private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }

    // a pointer with its low bit set holds no reference: only that bit is cleared
    void Release()
    {
        if (pObject)
        {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    mutable Pointee* pObject;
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

// src: PDB 1.10.155 (class, base); the members after the base are one gap
class Object : public GASRefCountBase
{
    unsigned char unknown028[0x18];
};

// src: PDB 1.10.155 (class, base)
class Instance : public Object
{
};

namespace Instances
{
namespace fl
{
    // src: PDB 1.10.155 (class, base)
    class Object : public Instance
    {
    };
}

namespace fl_events
{
    // src: PDB 1.10.155 (class, base); its members are one gap
    class EventDispatcher : public fl::Object
    {
        unsigned char unknown040[0x18];
    };
}

namespace fl_display
{
    // src: PDB 1.10.155 (class, base); its members are one gap
    class DisplayObject : public fl_events::EventDispatcher
    {
        unsigned char unknown058[0x18];
    };

    // src: PDB 1.10.155 (class, base, CreateLibraryObject)
    class BitmapData : public fl::Object
    {
    public:
        bool CreateLibraryObject(ImageResource*, MovieDefImpl*);
    };

    // src: PDB 1.10.155 (class, base, member pBitmapData, SetBitmapData); the member after it is a gap
    class Bitmap : public DisplayObject
    {
    public:
        void SetBitmapData(BitmapData*);

        SPtr<BitmapData> pBitmapData;

    private:
        unsigned char unknown078[0x8];
    };
}
}

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind enumerators,
// GetKind, the kind tests, IsNull, IsNullOrUndefined, GetObjectA, operator=, Assign, Release, ReleaseInternal,
// ReleaseWeakRef, SetKind, SetWeakRef)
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

    __forceinline Value() : Flags(kUndefined) {}

    __forceinline explicit Value(unsigned long whole)
        : Flags(kUInt)
        , value(whole)
    {
    }

    __forceinline explicit Value(float number)
        : Flags(kNumber)
        , value(number)
    {
    }

    ~Value() { Release(); }

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

    static bool IsString(const KindType kind) { return kind == kString; }
    static bool IsUndefined(const KindType kind) { return kind == kUndefined; }
    static bool IsObject(const KindType kind) { return kind > kNamespace && kind < kThunkClosure; }

    bool IsNull() const
    {
        const KindType kind = GetKind();
        return (IsObject(kind) || IsString(kind)) && value.VS._1.VObj == 0;
    }

    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }

    Object* GetObjectA() const { return value.VS._1.VObj; }

    static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    Value& operator=(const Value& source)
    {
        Assign(source);
        return *this;
    }

    void Assign(const Value&);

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
        bool VBool;
        long VInt;
        unsigned long VUInt;
        ASStringNode* VStr;
        Object* VObj;
    };

    union V2U
    {
        Object* VObj;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
        VU() {}
        VU(unsigned long whole) { VS._1.VUInt = whole; }
        VU(float number) { VNumber = number; }

        double VNumber;
        VStruct VS;
    };

    __forceinline void SetKind(KindType kind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(kind); }
    __forceinline void SetWeakRef(bool on) { Flags = (Flags & ~0x200) | (-static_cast<long>(on) & 0x200); }

    void ReleaseInternal();
    void ReleaseWeakRef();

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

// src: PDB 1.10.155 (class, members HandleException and CurrentDomain, IsException, IgnoreException,
// OutputAndIgnoreException, GetCurrentAppDomain, ConstructBuiltinObject, ExecuteCode, Construct,
// constructBuiltinObject); the members between are gaps
class VM
{
    friend class AvmBitmap;

public:
    bool IsException() const { return HandleException; }
    void IgnoreException() { HandleException = false; }
    void OutputAndIgnoreException();

    VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

    template <class Built>
    CheckResult ConstructBuiltinObject(SPtr<Built>& pobj, const char* gname, unsigned int argc, const Value* argv)
    {
        return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
    }

private:
    int ExecuteCode(unsigned int = 1);
    bool Construct(const char*, VMAppDomain&, Value&, unsigned int, const Value*, bool = true);
    CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* gname, unsigned int argc, const Value* argv);

    unsigned char unknown000[0xa8];
    bool HandleException;
    unsigned char unknown0a9[0xf7];
    SPtr<VMAppDomain> CurrentDomain;
    unsigned char unknown1a8[0x128];
};

// src: PC_PDB_2019 0x1420dc340 (function name, parameter names, the local v)
// @f4-second-body 0x1420dc340
CheckResult VM::constructBuiltinObject(SPtr<Object>& pobj, const char* gname, unsigned int argc, const Value* argv)
{
    bool built = false;
    Value v;

    // the result (whether code must run) is not used: a builtin class runs none
    Construct(gname, GetCurrentAppDomain(), v, argc, argv);

    if (!IsException() && !v.IsNullOrUndefined())
    {
        pobj = v.GetObjectA();
        built = true;
    }
    else
    {
        pobj = 0;
        if (IsException())
            IgnoreException();
    }

    return built;
}

// src: PDB 1.10.155 (class, base)
class ASVM : public VM
{
};

// src: PDB 1.10.155 (class, base, member pAVM, GetAVM); the members before it are one gap
class MovieRoot : public ASMovieRootBase
{
public:
    ASVM* GetAVM() const { return pAVM.GetPtr(); }

private:
    unsigned char unknown008[0x40];
    AutoPtr<ASVM> pAVM;
};

// src: PDB 1.10.155 (class, bases, members pAS3CollectiblePtr, pAS3RawPtr, pDispObj, pClassName, AppDomain and
// Flags, CreateASInstance, CreateASInstanceNoCtor, CallCtor, GetAS3Root, GetAS3Obj, HasAS3Obj)
class AvmDisplayObj : public NewOverrideBase<323>, public AvmDisplayObjBase
{
public:
    virtual unsigned int CreateASInstance(bool execute);
    bool CreateASInstanceNoCtor();
    unsigned int CallCtor(bool);

    MovieRoot* GetAS3Root() const;

    Instances::fl_display::DisplayObject* GetAS3Obj() const;

    bool HasAS3Obj() const
    {
        return pAS3RawPtr || pAS3CollectiblePtr.GetPtr();
    }

private:
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject* pAS3RawPtr;

protected:
    GFx::DisplayObject* pDispObj;
    const char* pClassName;
    VMAppDomain* AppDomain;
    unsigned char Flags;
};

// src: PC_PDB_2019 0x1420a0940 (function name)
// @f4-second-body 0x1420a0940
MovieRoot* AvmDisplayObj::GetAS3Root() const
{
    return static_cast<MovieRoot*>(pDispObj->GetASMovieRoot());
}

// src: PDB 1.10.155 (GetAS3Obj); the library forces it inline and defines it after the class
__forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
{
    union
    {
        unsigned __int64 bits;
        Instances::fl_display::DisplayObject* ptr;
    } holder;

    holder.ptr = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();

    if (holder.bits & 1)
        holder.bits -= 1;

    return holder.ptr;
}

// src: PC_PDB_2019 0x142088fe0 (function name, parameter name)
// @f4-second-body 0x142088fe0
unsigned int AvmDisplayObj::CreateASInstance(bool execute)
{
    if (!HasAS3Obj())
    {
        if (CreateASInstanceNoCtor())
            return CallCtor(execute);
    }

    return 0;
}

// src: PDB 1.10.155 (class, bases, members pDefImpl and pImage, CreateASInstance)
class AvmBitmap : public GFx::DisplayObject, public AvmDisplayObj
{
public:
    virtual unsigned int CreateASInstance(bool execute);

private:
    Ptr<MovieDefImpl> pDefImpl;
    mutable Ptr<ImageResource> pImage;
};

// src: PC_PDB_2019 0x1420c6b30 (function name)
// @f4-second-body 0x1420c6b30
// The weak proxy let go and the value cleared to undefined
void Value::ReleaseWeakRef()
{
    Bonus.pWeakProxy->Release();

    Bonus.pWeakProxy = 0;
    value.VS._1.VObj = 0;
    value.VS._2.VObj = 0;

    SetWeakRef(false);
    SetKind(kUndefined);
}

// src: PC_PDB_2019 0x142088b20 (function name, parameter name, the locals params, size and v)
// Written after the Scaleform GFx 4.2 source: the script object of the bitmap is created first; then, unless it
// already holds bitmap data, the bitmap data object is built with the image's size (zero without an image) from the
// class the resource exports, or from the builtin bitmap data class, and handed to the bitmap. Returns the number of
// script frames still to run.
unsigned int AvmBitmap::CreateASInstance(bool execute)
{
    unsigned int frames = 0;

    if (!GetAS3Obj())
        frames = AvmDisplayObj::CreateASInstance(execute);

    if (GetAS3Obj())
    {
        Instances::fl_display::Bitmap* bitmap = static_cast<Instances::fl_display::Bitmap*>(GetAS3Obj());

        if (!bitmap->pBitmapData && pDispObj->GetResourceMovieDef())
        {
            Value params[] = { Value(0.f), Value(0.f) };

            if (pImage && pImage->GetImage())
            {
                Render::Size<unsigned long> size = pImage->GetImage()->GetSize();
                params[0] = Value(size.Width);
                params[1] = Value(size.Height);
            }

            SPtr<Instances::fl_display::BitmapData> bitmapData;

            const String* className = pDispObj->GetResourceMovieDef()->GetNameOfExportedResource(pDispObj->GetId());

            if (className)
            {
                ASVM& machine = *GetAS3Root()->GetAVM();
                Value v;
                bool mustRun = machine.Construct(*className, machine.GetCurrentAppDomain(), v, 2, params);

                if (mustRun)
                {
                    if (execute)
                        machine.ExecuteCode();
                    else
                        ++frames;
                }

                if (!GetAS3Root()->GetAVM()->IsException() && !v.IsNullOrUndefined())
                {
                    bitmapData = static_cast<Instances::fl_display::BitmapData*>(v.GetObjectA());
                }
                else
                {
                    bitmapData = 0;
                    if (GetAS3Root()->GetAVM()->IsException())
                        GetAS3Root()->GetAVM()->OutputAndIgnoreException();
                }
            }
            else
            {
                GetAS3Root()->GetAVM()->ConstructBuiltinObject(bitmapData, "flash.display.BitmapData", 2, params).DoNotCheck();
            }

            if (bitmapData)
            {
                bitmapData->CreateLibraryObject(pImage, pDispObj->GetResourceMovieDef());
                bitmap->SetBitmapData(bitmapData);
            }
        }
    }

    return frames;
}
}
}
}
}   // namespace f4m_142088b20
