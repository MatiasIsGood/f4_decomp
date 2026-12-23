// src/f4staging/f4blk_142080000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x14208b160
namespace f4m_14208b160 {
// src: PC_PDB_2019 0x14208b160 (function name, parameter names)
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

    // src: PDB 1.10.155 (class template, member pObject, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }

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

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
            // enumerators, GetKind, IsString, IsObject, GetObjectA, AsString, operator=, Assign, AssignUnsafe, the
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

            // src: PDB 1.10.155 (enumeration and the enumerator of the qualified-name type)
            enum BuiltinTraitsType
            {
                Traits_QName = 12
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
            // GetStringManager, ValueOfUnsafe); the members after pTraits are one gap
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

            // src: PDB 1.10.155 (class, base)
            class ASVM : public VM
            {
            };

            // src: PDB 1.10.155 (class, base, members pAVM and BuiltinsMgr, GetAVM, GetStringManager); the members between
            // are gaps
            class MovieRoot : public ASMovieRootBase
            {
            public:
                virtual void CreateString(GFx::Value* pvalue, const char* pstring);
                void ASValue2GFxValue(const Value& value, GFx::Value* pdest) const;
                ASVM* GetAVM() const { return pAVM.GetPtr(); }
                StringManager* GetStringManager() { return &BuiltinsMgr; }

                unsigned char unknown008[0x40];
                AutoPtr<ASVM> pAVM;
                unsigned char unknown050[0x110];
                StringManager BuiltinsMgr;
            };
        }

        // A string value for the host: the text becomes a string of the movie's own manager, wrapped as a value of the VM
        // and converted for the host's value
        void AS3::MovieRoot::CreateString(GFx::Value* pvalue, const char* pstring)
        {
            ASString str = GetStringManager()->CreateString(pstring);

            ASValue2GFxValue(AS3::Value(str), pvalue);
        }
    }
}
}   // namespace f4m_14208b160

// @f4 0x14208b240
namespace f4m_14208b240 {
// src: PC_PDB_2019 0x14208b240 (function name, parameter names)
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

    // src: PDB 1.10.155 (class template, member pObject, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }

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
            ASStringNode* CreateStringNode(const wchar_t* pstr, __int64 len);
            ASString CreateString(const wchar_t* pstr, __int64 len = -1);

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

        inline ASString ASStringManager::CreateString(const wchar_t* pstr, __int64 len)
        {
            return ASString(CreateStringNode(pstr, len));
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
            ASString CreateString(const wchar_t* pstr) const { return pStringManager->CreateString(pstr); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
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

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
            // enumerators, GetKind, IsString, IsObject, GetObjectA, AsString, operator=, Assign, AssignUnsafe, the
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

            // src: PDB 1.10.155 (enumeration and the enumerator of the qualified-name type)
            enum BuiltinTraitsType
            {
                Traits_QName = 12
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
            // GetStringManager, ValueOfUnsafe); the members after pTraits are one gap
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

            // src: PDB 1.10.155 (class, base)
            class ASVM : public VM
            {
            };

            // src: PDB 1.10.155 (class, base, members pAVM and BuiltinsMgr, GetAVM, GetStringManager); the members between
            // are gaps
            class MovieRoot : public ASMovieRootBase
            {
            public:
                virtual void CreateString(GFx::Value* pvalue, const char* pstring);
                void ASValue2GFxValue(const Value& value, GFx::Value* pdest) const;
                virtual void CreateStringW(GFx::Value* pvalue, const wchar_t* pstring);
                ASVM* GetAVM() const { return pAVM.GetPtr(); }
                StringManager* GetStringManager() { return &BuiltinsMgr; }

                unsigned char unknown008[0x40];
                AutoPtr<ASVM> pAVM;
                unsigned char unknown050[0x110];
                StringManager BuiltinsMgr;
            };
        }

        // The wide-text form of the same: a string of the movie's manager over the text, whole length
        void AS3::MovieRoot::CreateStringW(GFx::Value* pvalue, const wchar_t* pstring)
        {
            ASString str = GetStringManager()->CreateString(pstring);

            ASValue2GFxValue(AS3::Value(str), pvalue);
        }
    }
}
}   // namespace f4m_14208b240

// @f4 0x14208b330
namespace f4m_14208b330 {
// src: PC_PDB_2019 0x14208b330 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots, template arguments)
namespace Scaleform
{
    class SysAllocPaged;
    class MemAddressStub;

    // src: PDB 1.10.155 (member, constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char* file, unsigned int line) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
        virtual void* AllocAutoHeap(const void* address, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* address, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    template <int> class NewOverrideBase;

    // src: PDB 1.10.155 (operator new and delete by address)
    template <>
    class NewOverrideBase<328>
    {
    public:
        static void* operator new(unsigned __int64 size, MemAddressStub* address)
        {
            AllocInfo info(328, 0, 0);
            return DAT_146577eb0->AllocAutoHeap(address, size, &info);
        }

        static void operator delete(void* memory, MemAddressStub* address)
        {
            DAT_146577eb0->Free(memory);
        }
    };

    namespace GFx
    {
        namespace AS3
        {
            class GASRefCountBase;
            class WeakProxy;
        }
    }

    template <class T, int Id> struct AllocatorGH;
    template <class T> class FixedSizeHash;
    template <class T, class Mapped, class Hasher> struct HashNode;
    template <class T, class Hasher> class HashsetCachedNodeEntry;
    template <class T, class Hasher, class AltHasher, class Allocation, class Element> class HashSetBase;
    template <class T, class Hasher, class AltHasher, class Allocation, class Element> class HashSet;
    template <class T, class Mapped, class Hasher, class Allocation, class Node, class Element, class Storage> class Hash;

    // src: PDB 1.10.155 (SDBM_Hash, operator())
    template <>
    class FixedSizeHash<GFx::AS3::GASRefCountBase*>
    {
    public:
        static unsigned __int64 SDBM_Hash(const void* data, unsigned __int64 size, unsigned __int64 seed)
        {
            const unsigned char* bytes = static_cast<const unsigned char*>(data);
            unsigned __int64 hash = seed;
            while (size > 0)
            {
                --size;
                hash = (hash << 16) + (hash << 6) - hash + bytes[size];
            }
            return hash;
        }

        unsigned __int64 operator()(GFx::AS3::GASRefCountBase* const& data) const
        {
            return SDBM_Hash(&data, sizeof(data), 5381);
        }
    };

    // src: PDB 1.10.155 (members, NodeRef, NodeHashF, NodeAltHashF, CalcHash, operator==)
    template <>
    struct HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*, FixedSizeHash<GFx::AS3::GASRefCountBase*> >
    {
        struct NodeRef
        {
            NodeRef(GFx::AS3::GASRefCountBase* const& first, GFx::AS3::WeakProxy* const& second)
                : pFirst(&first), pSecond(&second)
            {
            }

            unsigned __int64 GetHash() const { return FixedSizeHash<GFx::AS3::GASRefCountBase*>()(*pFirst); }

            GFx::AS3::GASRefCountBase* const* pFirst;
            GFx::AS3::WeakProxy* const* pSecond;
        };

        struct NodeHashF
        {
            unsigned __int64 operator()(const NodeRef& data) const { return data.GetHash(); }
        };

        struct NodeAltHashF
        {
            unsigned __int64 operator()(GFx::AS3::GASRefCountBase* const& data) const { return CalcHash(data); }
        };

        static unsigned __int64 CalcHash(GFx::AS3::GASRefCountBase* const& data)
        {
            return FixedSizeHash<GFx::AS3::GASRefCountBase*>()(data);
        }

        bool operator==(GFx::AS3::GASRefCountBase* const& other) const { return First == other; }

        GFx::AS3::GASRefCountBase* First;
        GFx::AS3::WeakProxy* Second;
    };

    // src: PDB 1.10.155 (members, IsEmpty, GetCachedHash)
    template <>
    class HashsetCachedNodeEntry<
        HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*, FixedSizeHash<GFx::AS3::GASRefCountBase*> >,
        HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*,
                 FixedSizeHash<GFx::AS3::GASRefCountBase*> >::NodeHashF>
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*, FixedSizeHash<GFx::AS3::GASRefCountBase*> > Value;
    };

    // src: PDB 1.10.155 (members, TableType, E, GetAlt, Add, findIndexAlt, findIndexCore, add)
    template <>
    class HashSetBase<
        HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*, FixedSizeHash<GFx::AS3::GASRefCountBase*> >,
        HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*,
                 FixedSizeHash<GFx::AS3::GASRefCountBase*> >::NodeHashF,
        HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*,
                 FixedSizeHash<GFx::AS3::GASRefCountBase*> >::NodeAltHashF,
        AllocatorGH<GFx::AS3::GASRefCountBase*, 2>,
        HashsetCachedNodeEntry<
            HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*, FixedSizeHash<GFx::AS3::GASRefCountBase*> >,
            HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*,
                     FixedSizeHash<GFx::AS3::GASRefCountBase*> >::NodeHashF> >
    {
    public:
        typedef HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*, FixedSizeHash<GFx::AS3::GASRefCountBase*> >
            Node;
        typedef HashsetCachedNodeEntry<Node, Node::NodeHashF> Element;

        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        const Element& E(unsigned __int64 index) const { return reinterpret_cast<const Element*>(pTable + 1)[index]; }

        const Node* GetAlt(GFx::AS3::GASRefCountBase* const& key) const
        {
            __int64 index = findIndexAlt(key);
            if (index >= 0)
            {
                return &E(index).Value;
            }
            return 0;
        }

        void Add(void* heapAddr, const Node::NodeRef& key)
        {
            unsigned __int64 hashValue = Node::NodeHashF()(key);
            add(heapAddr, key, hashValue);
        }

        __int64 findIndexAlt(GFx::AS3::GASRefCountBase* const& key) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            unsigned __int64 hashValue = Node::NodeAltHashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        __int64 findIndexCore(GFx::AS3::GASRefCountBase* const& key, unsigned __int64 hashValue) const
        {
            unsigned __int64 index = hashValue;
            const Element* entry = &E(index);
            if (entry->IsEmpty() || entry->GetCachedHash(pTable->SizeMask) != index)
            {
                return -1;
            }
            for (;;)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
                {
                    return index;
                }
                index = entry->NextInChain;
                if (index == (unsigned __int64)-1)
                {
                    break;
                }
                entry = &E(index);
            }
            return -1;
        }

        TableType* pTable;

    private:
        template <class Ref>
        void add(void* heapAddr, const Ref& key, unsigned __int64 hashValue);
    };

    // src: PDB 1.10.155 (base, Add)
    template <>
    class HashSet<
        HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*, FixedSizeHash<GFx::AS3::GASRefCountBase*> >,
        HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*,
                 FixedSizeHash<GFx::AS3::GASRefCountBase*> >::NodeHashF,
        HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*,
                 FixedSizeHash<GFx::AS3::GASRefCountBase*> >::NodeAltHashF,
        AllocatorGH<GFx::AS3::GASRefCountBase*, 2>,
        HashsetCachedNodeEntry<
            HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*, FixedSizeHash<GFx::AS3::GASRefCountBase*> >,
            HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*,
                     FixedSizeHash<GFx::AS3::GASRefCountBase*> >::NodeHashF> >
        : public HashSetBase<
              HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*, FixedSizeHash<GFx::AS3::GASRefCountBase*> >,
              HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*,
                       FixedSizeHash<GFx::AS3::GASRefCountBase*> >::NodeHashF,
              HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*,
                       FixedSizeHash<GFx::AS3::GASRefCountBase*> >::NodeAltHashF,
              AllocatorGH<GFx::AS3::GASRefCountBase*, 2>,
              HashsetCachedNodeEntry<
                  HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*,
                           FixedSizeHash<GFx::AS3::GASRefCountBase*> >,
                  HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*,
                           FixedSizeHash<GFx::AS3::GASRefCountBase*> >::NodeHashF> >
    {
    public:
        void Add(const Node::NodeRef& key) { HashSetBase::Add(this, key); }
    };

    // src: PDB 1.10.155 (member, Get, Add)
    template <>
    class Hash<
        GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*, FixedSizeHash<GFx::AS3::GASRefCountBase*>,
        AllocatorGH<GFx::AS3::GASRefCountBase*, 2>,
        HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*, FixedSizeHash<GFx::AS3::GASRefCountBase*> >,
        HashsetCachedNodeEntry<
            HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*, FixedSizeHash<GFx::AS3::GASRefCountBase*> >,
            HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*,
                     FixedSizeHash<GFx::AS3::GASRefCountBase*> >::NodeHashF>,
        HashSet<
            HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*, FixedSizeHash<GFx::AS3::GASRefCountBase*> >,
            HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*,
                     FixedSizeHash<GFx::AS3::GASRefCountBase*> >::NodeHashF,
            HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*,
                     FixedSizeHash<GFx::AS3::GASRefCountBase*> >::NodeAltHashF,
            AllocatorGH<GFx::AS3::GASRefCountBase*, 2>,
            HashsetCachedNodeEntry<
                HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*,
                         FixedSizeHash<GFx::AS3::GASRefCountBase*> >,
                HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*,
                         FixedSizeHash<GFx::AS3::GASRefCountBase*> >::NodeHashF> > >
    {
    public:
        typedef HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*, FixedSizeHash<GFx::AS3::GASRefCountBase*> >
            Node;
        typedef HashSet<Node, Node::NodeHashF, Node::NodeAltHashF, AllocatorGH<GFx::AS3::GASRefCountBase*, 2>,
                        HashsetCachedNodeEntry<Node, Node::NodeHashF> >
            Storage;

        bool Get(GFx::AS3::GASRefCountBase* const& key, GFx::AS3::WeakProxy** value) const
        {
            const Node* node = mHash.GetAlt(key);
            if (node)
            {
                if (value)
                {
                    *value = node->Second;
                }
                return true;
            }
            return false;
        }

        void Add(GFx::AS3::GASRefCountBase* const& key, GFx::AS3::WeakProxy* const& value)
        {
            Node::NodeRef ref(key, value);
            mHash.Add(ref);
        }

        Storage mHash;
    };

    template <class T> class Pickable;

    namespace GFx
    {
        namespace AS3
        {
            template <int> class RefCountCollector;
            template <int> class RefCountBaseGC;

            // src: PDB 1.10.155 (base, members, constructor, AddRef)
            class WeakProxy : public NewOverrideBase<328>
            {
            public:
                WeakProxy(GASRefCountBase* object) : RefCount(1), pObject(object) {}

                void AddRef() const { ++RefCount; }

                mutable int RefCount;
                GASRefCountBase* pObject;
            };

            // src: PDB 1.10.155 (member)
            template <>
            class RefCountCollector<328>
            {
            public:
                uint8_t unknown000[0x88];
                Hash<GASRefCountBase*, WeakProxy*, FixedSizeHash<GASRefCountBase*>, AllocatorGH<GASRefCountBase*, 2>,
                     HashNode<GASRefCountBase*, WeakProxy*, FixedSizeHash<GASRefCountBase*> >,
                     HashsetCachedNodeEntry<HashNode<GASRefCountBase*, WeakProxy*, FixedSizeHash<GASRefCountBase*> >,
                                            HashNode<GASRefCountBase*, WeakProxy*,
                                                     FixedSizeHash<GASRefCountBase*> >::NodeHashF>,
                     HashSet<HashNode<GASRefCountBase*, WeakProxy*, FixedSizeHash<GASRefCountBase*> >,
                             HashNode<GASRefCountBase*, WeakProxy*, FixedSizeHash<GASRefCountBase*> >::NodeHashF,
                             HashNode<GASRefCountBase*, WeakProxy*, FixedSizeHash<GASRefCountBase*> >::NodeAltHashF,
                             AllocatorGH<GASRefCountBase*, 2>,
                             HashsetCachedNodeEntry<HashNode<GASRefCountBase*, WeakProxy*,
                                                             FixedSizeHash<GASRefCountBase*> >,
                                                    HashNode<GASRefCountBase*, WeakProxy*,
                                                             FixedSizeHash<GASRefCountBase*> >::NodeHashF> > >
                    WProxyHash;
            };

            // src: PDB 1.10.155 (slots, members, GetCollector, SetWeakRef)
            template <>
            class RefCountBaseGC<328> : public NewOverrideBase<328>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* collector,
                                             void (*visit)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                RefCountCollector<328>* GetCollector() const
                {
                    return reinterpret_cast<RefCountCollector<328>*>(pRCCRaw & ~3);
                }
                void SetWeakRef() const { RefCount |= 0x4000000; }

                unsigned __int64 pRCCRaw;
                uint8_t unknown010[0x10];
                mutable unsigned long RefCount;
            };
        }
    }

    // src: PDB 1.10.155 (member, constructor)
    template <>
    class Pickable<GFx::AS3::WeakProxy>
    {
    public:
        explicit Pickable(GFx::AS3::WeakProxy* p) : pV(p) {}

        GFx::AS3::WeakProxy* pV;
    };

    namespace GFx
    {
        namespace AS3
        {
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            public:
                Pickable<WeakProxy> CreateWeakProxy();
            };

            Pickable<WeakProxy> GASRefCountBase::CreateWeakProxy()
            {
                RefCountCollector<328>* collector = GetCollector();
                WeakProxy* wp = 0;

                if (!collector->WProxyHash.Get(this, &wp))
                {
                    wp = new (reinterpret_cast<MemAddressStub*>(this)) WeakProxy(this);
                    if (wp == 0)
                    {
                        return Pickable<WeakProxy>(0);
                    }
                    SetWeakRef();
                    collector->WProxyHash.Add(this, wp);
                }

                wp->AddRef();
                return Pickable<WeakProxy>(wp);
            }
        }
    }
}
}   // namespace f4m_14208b330

// @f4 0x14208b6d0
namespace f4m_14208b6d0 {
// src: PC_PDB_2019 0x14208b6d0 (function name, parameter names)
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

    // src: PDB 1.10.155 (class template, member pObject, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }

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
            // enumerators, GetKind, IsString, IsObject, GetObjectA, AsString, operator=, Assign, AssignUnsafe, the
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

            // src: PDB 1.10.155 (enumeration and the enumerator of the qualified-name type)
            enum BuiltinTraitsType
            {
                Traits_QName = 12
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
            // GetStringManager, ValueOfUnsafe); the members after pTraits are one gap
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
        // GetMovieImpl, DeleteMember)
        class Value
        {
        public:
            class ObjectInterface : public NewOverrideBase<327>
            {
            public:
                virtual ~ObjectInterface();

                MovieImpl* GetMovieImpl() const { return pMovieRoot; }

                bool DeleteMember(void* pdata, const char* name, bool isdobj);

                MovieImpl* pMovieRoot;
            };
        };

        // The named member of an AS3 object deleted: the name as a string in the movie's VM's public namespace
        bool Value::ObjectInterface::DeleteMember(void* pdata, const char* name, bool isdobj)
        {
            AS3::MovieRoot* as3Root = static_cast<AS3::MovieRoot*>(GetMovieImpl()->pASMovieRoot.GetPtr());
            AS3::VM* as3Vm = as3Root->GetAVM();

            AS3::Multiname mn(as3Vm->GetPublicNamespace(), as3Root->GetStringManager()->CreateString(name));

            return static_cast<AS3::Object*>(pdata)->DeleteProperty(mn);
        }
    }
}
}   // namespace f4m_14208b6d0

// @f4 0x14208b9d0
namespace f4m_14208b9d0 {
// src: PC_PDB_2019 0x14208b9d0 (function name, parameter names, local names _name, _metadata, _arg, _key, _value, metadata and arg)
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

// src: PDB 1.10.155 (class, Free)
class Memory
{
public:
    static void Free(void* block) { DAT_146577eb0->Free(block); }
};

// src: PDB 1.10.155 (class template and its delete operator)
template <int Tag>
class NewOverrideBase
{
public:
    static void operator delete(void* block) { Memory::Free(block); }
};

// src: PDB 1.10.155 (class template, member pV, GetPtr, operator->): the pointer an allocating call hands out
template <class Pointee>
class Pickable
{
public:
    Pointee* GetPtr() const { return pV; }
    Pointee* operator->() const { return pV; }

private:
    Pointee* pV;
};

// src: PDB 1.10.155 (class template, member pObject, operator->)
template <class Pointee>
class Ptr
{
public:
    Pointee* operator->() const { return pObject; }

protected:
    Pointee* pObject;
};

// src: PDB 1.10.155 (class, members pStr and Size, the copy constructor, ToCStr, GetSize): a string's bytes and length
class StringDataPtr
{
public:
    StringDataPtr(const StringDataPtr& other) : pStr(other.pStr), Size(other.Size) {}

    const char* ToCStr() const { return pStr; }
    unsigned __int64 GetSize() const { return Size; }

protected:
    const char* pStr;
    unsigned __int64 Size;
};

// src: PDB 1.10.155 (struct, member Capacity)
struct ArrayDefaultPolicy
{
private:
    unsigned __int64 Capacity;
};

// src: PDB 1.10.155 (struct template): the allocator of arrays in the heap of their owner; its bases and members are
// left out
template <class Elem, int StatTag>
struct AllocatorLH
{
};

// src: PDB 1.10.155 (struct template): the allocator of plain-data arrays in the heap of their owner; its bases and
// members are left out
template <class Elem, int StatTag>
struct AllocatorLH_POD
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy)
template <class Elem, class Alloc, class Growth>
struct ArrayDataBase
{
    typedef Elem ElemType;

    Elem* Data;
    unsigned __int64 Size;
    Growth Policy;
};

// src: PDB 1.10.155 (struct template, base)
template <class Elem, class Alloc, class Growth>
struct ArrayData : ArrayDataBase<Elem, Alloc, Growth>
{
};

// src: PDB 1.10.155 (class template, member Data, GetSize, operator[])
template <class Store>
class ArrayBase
{
public:
    typedef typename Store::ElemType ElemType;

    unsigned __int64 GetSize() const { return Data.Size; }

    const ElemType& operator[](unsigned __int64 position) const { return Data.Data[position]; }

protected:
    Store Data;
};

// src: PDB 1.10.155 (class template, base): the array in the heap of its owner; the statistics id 2 is the default
template <class Elem, int StatTag = 2, class Growth = ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<Elem, AllocatorLH<Elem, StatTag>, Growth> >
{
};

// src: PDB 1.10.155 (class template, base): the plain-data array in the heap of its owner; the statistics id 2 is the
// default
template <class Elem, int StatTag = 2, class Growth = ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<Elem, AllocatorLH_POD<Elem, StatTag>, Growth> >
{
};

// src: PDB 1.10.155 (function name): a C string's length
inline unsigned __int64 SFstrlen(const char* text)
{
    return strlen(text);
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

// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base, the constructor from a node)
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
};

// src: PDB 1.10.155 (class, base, the constructor from a node, the destructor)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
};

// src: PDB 1.10.155 (class, CreateStringNode, CreateConstStringNode, CreateString, CreateConstString)
class ASStringManager
{
public:
    ASString CreateString(const char* text, unsigned __int64 byteCount)
    {
        return ASString(CreateStringNode(text, byteCount));
    }
    ASString CreateConstString(const char* text)
    {
        return ASString(CreateConstStringNode(text, SFstrlen(text), 0));
    }

    ASStringNode* CreateStringNode(const char*, unsigned __int64);
    ASStringNode* CreateConstStringNode(const char*, unsigned __int64, unsigned long);
};

// src: PDB 1.10.155 (class template, members Builtins and pStringManager, CreateConstString, CreateString)
template <class Builtin, unsigned int Count>
class ASStringBuiltinManagerT
{
    ASStringNodeHolder Builtins[Count];
    ASStringManager* pStringManager;

public:
    ASString CreateConstString(const char* text) const { return pStringManager->CreateConstString(text); }
    ASString CreateString(const char* text, unsigned __int64 byteCount) const { return pStringManager->CreateString(text, byteCount); }
};

namespace AS3
{
template <int Id>
class RefCountCollector;

class ASRefCountCollector;
class STPtr;
class Value;
class Object;
class Traits;
class VM;
class Multiname;
class AbsoluteIndex;
class GlobalSlotIndex;
class PropRef;

template <class Pointee>
class SPtr;

namespace Instances
{
namespace fl
{
class Namespace;
class XML;
class XMLList;
class QName;
}
}

namespace ClassTraits
{
class Traits;

namespace fl
{
class XML;
class XMLList;
}
}

namespace InstanceTraits
{
class Traits;
}

// src: PDB 1.10.155 (class template, base, member RefCount, the first slots, Release, ReleaseInternal, the States
// enumerators); the reference count is the low 22 bits (a literal, the PDB lacks the enumerator); the collector links
// before it are one gap; the access and friend lines are the library's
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
    template <class Picked>
    friend class Scaleform::Pickable;

private:
    enum States
    {
        State_InUse,
        State_InCycle,
        State_Garbage,
        State_Root,
        State_Removed,
        State_TempInUse
    };

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;

    unsigned Decrement() const { return --RefCount & 0x3fffffu; }

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void ReleaseInternal() const;

protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();

private:
    void Release() const;
};

// src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy); defined after its class, as the library's header does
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

// src: PDB 1.10.155 (class template, member pObject, operator*); the access and friend lines are the library's
template <class Pointee>
class SPtr
{
public:
    friend class Value;
    template <class Pointee2>
    friend class APtr;

public:
    Pointee& operator*() const { return *pObject; }

private:
    mutable Pointee* pObject;
};

// src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
class WeakProxy : public NewOverrideBase<328>
{
public:
    void Release() const
    {
        if (--RefCount == 0)
            delete this;
    }

private:
    mutable int RefCount;
    GASRefCountBase* pObject;
};

// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, operator bool)
class CheckResult
{
public:
    CheckResult(bool outcome) : Result(outcome) {}
    CheckResult(const CheckResult& copied) : Result(copied.Result) {}
    ~CheckResult() {}

public:
    operator bool() const { return Result; }

private:
    bool Result;
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the kind enumerators, the constructor from a pickable
// pointer, the destructor, PickUnsafe, SetWeakRef, IsWeakRef, GetKind, IsRefCounted, ReleaseInternal, ReleaseWeakRef,
// Release, SetKind, the unions Extra, V1U, V2U and VU, the struct VStruct); the kind is the low five flag bits and the
// weak-reference flag is 0x200 (literals, the PDB lacks the enumerators)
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

public:
    ~Value()
    {
        Release();
    }

public:
    template <class Picked>
    Value(Pickable<Picked> picked) : Flags(0) { PickUnsafe(picked); }

public:
    template <class Picked>
    void PickUnsafe(Pickable<Picked> picked) { PickUnsafe(picked.GetPtr()); }

    void PickUnsafe(Object* v);

public:
    __forceinline void SetWeakRef(bool on = true)
    {
        Flags = (Flags & ~0x200) | (-static_cast<long>(on) & 0x200);
    }

public:
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

public:
    __forceinline KindType GetKind() const
    {
        return static_cast<KindType>(Flags & 0x1f);
    }

public:
    static bool IsRefCounted(const KindType which) { return which > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }

private:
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

private:
    __forceinline void SetKind(KindType kindValue)
    {
        Flags = (Flags & ~0x1f) | static_cast<unsigned long>(kindValue);
    }

private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}

        WeakProxy* pWeakProxy;
    };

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
    public:
        VU() {}
        VU(Object* held) { VS._1.VObj = held; }

    public:
        double VNumber;
        VStruct VS;
    };

private:
    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PDB 1.10.155 (class, base); its members are left out
class Traits : public GASRefCountBase
{
};

// src: PDB 1.10.155 (class, the attribute enumeration with its enumerators); its members are left out
class SlotInfo
{
public:
    enum Attribute
    {
        aNone = 0,
        aReadOnly = 1,
        aDontEnum = 2,
        aDontDelete = 4,
        aInternal = 8,
        aCppBinding = 0x10
    };
};

// src: PDB 1.10.155 (class, base, the virtual members from SetProperty to InitializeOnDemand); its members are left out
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
    virtual void AS3Constructor(unsigned int, const Value*);
    virtual void Construct(Value&, unsigned int, const Value*, bool) = 0;
    virtual void InitInstance(bool);
    virtual void AddDynamicSlotValuePair(const Value&, const Value&, SlotInfo::Attribute);
    virtual void GetNextPropertyName(Value&, GlobalSlotIndex) const;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex) const;
    virtual void GetNextPropertyValue(Value&, GlobalSlotIndex);
    virtual PropRef FindDynamicSlot(const Multiname&);
    virtual const SlotInfo* InitializeOnDemand(const SlotInfo*, const ASString&, const Instances::fl::Namespace&, unsigned __int64&);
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

// src: PDB 1.10.155 (class, base); its members are left out
class Namespace : public GASRefCountBase
{
};
}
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
// The reference the value holds let go: a string's node, or the object of an object or a closure value (an object
// pointer with its low bit set holds no reference: only the bit is cleared)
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
    case kClass:
    case kFunction:
    case kThunkFunction:
    case kObject:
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

// written after the Scaleform GFx 4.3 source (the object's source, which the unit includes first): an object pointer
// taken over by a value that holds no reference; no reference is added
void Value::PickUnsafe(Object* v)
{
    SetKind(kObject);
    value = v;
}

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base, the virtual members GetInScopeNamespaces, AddInScopeNamespace and both AppendChild
// forms); its members and its later virtual members are left out
class XML : public Instances::fl::Object
{
public:
    virtual const ArrayLH<SPtr<Namespace> >* GetInScopeNamespaces() const;
    virtual void AddInScopeNamespace(const Namespace&);
    virtual void AppendChild(const SPtr<XML>&);
    virtual CheckResult AppendChild(const Value&);
};

// src: PDB 1.10.155 (class, base, AddAttr); its members and its overrides are left out
class XMLElement : public XML
{
public:
    void AddAttr(Namespace&, const ASString&, const ASString&);
};
}
}

namespace InstanceTraits
{
// src: PDB 1.10.155 (class, base)
class Traits : public AS3::Traits
{
};

namespace fl
{
// src: PDB 1.10.155 (class, base: the traits' bases between it and the instance traits are left out)
class Object : public Traits
{
};

// src: PDB 1.10.155 (class, base, MakeInstanceElement); its members are left out
class XML : public fl::Object
{
public:
    Pickable<Instances::fl::XMLElement> MakeInstanceElement(Traits&, Instances::fl::Namespace&, const ASString&, Instances::fl::XML* = 0);
};
}
}

// src: PDB 1.10.155 (class, member Index, the constructor from a number, Get)
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(__int64 position) : Index(position) {}

public:
    unsigned int Get() const
    {
        return static_cast<unsigned int>(Index);
    }

protected:
    __int64 Index;
};

namespace Abc
{
// src: PDB 1.10.155 (class, member Data, ToStringDataPtr, the conversion to a string data pointer)
class StringView
{
public:
    StringDataPtr ToStringDataPtr() const;
    operator StringDataPtr() const { return ToStringDataPtr(); }

private:
    const unsigned char* Data;
};

// src: PDB 1.10.155 (class, member ConstStr, GetString); the members before and after it are gaps
class ConstPool
{
public:
    StringDataPtr GetString(AbsoluteIndex at) const
    {
        return ConstStr[at.Get()];
    }

private:
    unsigned char unknown000[0x40];
    ArrayLH<StringView, 339> ConstStr;
    unsigned char unknown058[0x60];
};

// src: PDB 1.10.155 (class, members Name and Items, the class Item with its members KeyInd and ValueInd, GetKeyInd,
// GetValueInd, GetName, GetItems)
class MetadataInfo
{
public:
    class Item
    {
    public:
        long GetKeyInd() const { return KeyInd; }
        long GetValueInd() const { return ValueInd; }

    private:
        long KeyInd;
        long ValueInd;
    };

public:
    StringDataPtr GetName() const
    {
        return Name;
    }

    const ArrayLH<Item, 338>& GetItems() const
    {
        return Items;
    }

private:
    StringDataPtr Name;
    ArrayLH<Item, 338> Items;
};

// src: PDB 1.10.155 (class, member Info, Get)
class MetadataTable
{
public:
    const MetadataInfo& Get(unsigned __int64 position) const
    {
        return *Info[position];
    }

private:
    ArrayLH_POD<MetadataInfo*, 338> Info;
};

// src: PDB 1.10.155 (class, members kind and meta_info, the kind enumeration with its enumerators, the class MetaInfo
// with its member info, GetSize and Get, HasMetaData, GetMetaInfo, GetKind); the members between are a gap
class TraitInfo
{
public:
    enum Kind
    {
        kFinal = 1,
        kOverride = 2,
        kMetadata = 4
    };

    class MetaInfo
    {
    public:
        unsigned __int64 GetSize() const
        {
            return info.GetSize();
        }
        inline const MetadataInfo& Get(const MetadataTable& table, AbsoluteIndex at) const;

    private:
        ArrayLH_POD<long, 338> info;
    };

public:
    bool HasMetaData() const
    {
        return HasMetaData(GetKind());
    }
    const MetaInfo& GetMetaInfo() const
    {
        return meta_info;
    }

public:
    unsigned char GetKind() const
    {
        return kind >> 4;
    }

private:
    static bool HasMetaData(unsigned char bits)
    {
        return (bits & kMetadata) != 0;
    }

private:
    unsigned char kind;
    unsigned char unknown001[0x17];
    MetaInfo meta_info;
};

// src: PDB 1.10.155 (Get); defined after the classes it needs, as the library's header does
inline const MetadataInfo& TraitInfo::MetaInfo::Get(const MetadataTable& table, AbsoluteIndex at) const
{
    return table.Get(info[at.Get()]);
}

// src: PDB 1.10.155 (class, members Const_Pool and Metadata, GetConstPool, GetMetadata); its bases and the members
// before and between them are gaps
class File
{
public:
    const ConstPool& GetConstPool() const
    {
        return Const_Pool;
    }

    const MetadataTable& GetMetadata() const
    {
        return Metadata;
    }

private:
    unsigned char unknown000[0x28];
    ConstPool Const_Pool;
    unsigned char unknown0e0[0x18];
    MetadataTable Metadata;
};
}

// src: PDB 1.10.155 (enumeration and its first enumerator)
enum BuiltinType
{
    AS3Builtin_empty_ = 0
};

// src: PDB 1.10.155 (class, base)
class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
{
};

// src: PDB 1.10.155 (class, members StringManagerRef and PublicNamespace, GetStringManager, GetPublicNamespace); the
// members before and between them are gaps
class VM
{
public:
    StringManager& GetStringManager() const
    {
        return StringManagerRef;
    }

public:
    Instances::fl::Namespace& GetPublicNamespace() const
    {
        return *PublicNamespace;
    }

private:
    unsigned char unknown000[0x10];
    StringManager& StringManagerRef;
    unsigned char unknown018[0x190];
    SPtr<Instances::fl::Namespace> PublicNamespace;
};

// src: PDB 1.10.155 (class, member File, GetConstPool, GetMetadata); its bases and the members before File are one gap
class VMAbcFile
{
public:
    const Abc::ConstPool& GetConstPool() const { return File->GetConstPool(); }
    const Abc::MetadataTable& GetMetadata() const { return File->GetMetadata(); }

private:
    unsigned char unknown000[0x98];
    Ptr<Abc::File> File;
};

// src: PDB 1.10.155 (class, base, member Enabled, the virtual members from the destructor to GetITraitsXMLList)
class XMLSupport : public GASRefCountBase
{
    friend class VM;

public:
    virtual ~XMLSupport();

public:
    virtual void ForEachChild_GC(RefCountCollector<328>*, void (*)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

public:
    virtual CheckResult EqualsXML(bool&, Instances::fl::XML&, Instances::fl::XML&) const;
    virtual CheckResult EqualsXML(bool&, bool&, Instances::fl::XML&, const Value&) const;
    virtual CheckResult EqualsXMLList(bool&, Instances::fl::XMLList&, const Value&) const;
    virtual CheckResult EqualsQName(bool&, Instances::fl::QName&, Instances::fl::QName&) const;

    virtual bool Add(Value&, Object&, Object&) const;
    virtual CheckResult ToXMLString(VM&, Value&) const;
    virtual void DescribeType(VM&, SPtr<Instances::fl::XML>&, const Value&) const;

    virtual const ClassTraits::Traits* GetClassTraitsXML() const;
    virtual InstanceTraits::Traits* GetITraitsXML() const;
    virtual const ClassTraits::Traits* GetClassTraitsXMLList() const;
    virtual InstanceTraits::Traits* GetITraitsXMLList() const;

private:
    bool Enabled;
};

// src: PDB 1.10.155 (class, base, members VMRef, TraitsXML and TraitsXMLList, the virtual members from the destructor
// to GetITraitsXMLList, DescribeMetaData)
class XMLSupportImpl : public XMLSupport
{
    friend class VM;

public:
    virtual ~XMLSupportImpl();

public:
    virtual void ForEachChild_GC(RefCountCollector<328>*, void (*)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

public:
    virtual CheckResult EqualsXML(bool&, Instances::fl::XML&, Instances::fl::XML&) const;
    virtual CheckResult EqualsXML(bool&, bool&, Instances::fl::XML&, const Value&) const;
    virtual CheckResult EqualsXMLList(bool&, Instances::fl::XMLList&, const Value&) const;
    virtual CheckResult EqualsQName(bool&, Instances::fl::QName&, Instances::fl::QName&) const;

    virtual bool Add(Value&, Object&, Object&) const;
    virtual CheckResult ToXMLString(VM&, Value&) const;
    virtual void DescribeType(VM&, SPtr<Instances::fl::XML>&, const Value&) const;

    virtual const ClassTraits::Traits* GetClassTraitsXML() const;
    virtual InstanceTraits::Traits* GetITraitsXML() const;
    virtual const ClassTraits::Traits* GetClassTraitsXMLList() const;
    virtual InstanceTraits::Traits* GetITraitsXMLList() const;

private:
    void DescribeMetaData(VM& vm, Instances::fl::XMLElement& xml, const VMAbcFile& file, const Abc::TraitInfo& ti) const;

private:
    VM& VMRef;
    SPtr<ClassTraits::fl::XML> TraitsXML;
    SPtr<ClassTraits::fl::XMLList> TraitsXMLList;
};

// The trait's metadata described as XML children of the element: one metadata element per entry, named by an
// attribute, with one arg element per key / value pair (the key attribute only where the pair has a key)
void XMLSupportImpl::DescribeMetaData(VM& vm, Instances::fl::XMLElement& xml, const VMAbcFile& file, const Abc::TraitInfo& ti) const
{
    if (!ti.HasMetaData())
        return;

    InstanceTraits::fl::XML& xmlTraits = static_cast<InstanceTraits::fl::XML&>(*GetITraitsXML());
    Instances::fl::Namespace& publicNs = vm.GetPublicNamespace();
    StringManager& strings = vm.GetStringManager();
    const Abc::TraitInfo::MetaInfo& metaInfo = ti.GetMetaInfo();
    const unsigned __int64 entryCount = metaInfo.GetSize();

    if (entryCount > 0)
    {
        const ASString _name = strings.CreateConstString("name");
        const ASString _metadata = strings.CreateConstString("metadata");
        const ASString _arg = strings.CreateConstString("arg");
        const ASString _key = strings.CreateConstString("key");
        const ASString _value = strings.CreateConstString("value");
        const Abc::ConstPool& pool = file.GetConstPool();

        for (unsigned __int64 entryIndex = 0; entryIndex < entryCount; ++entryIndex)
        {
            const Abc::MetadataInfo& entry = metaInfo.Get(file.GetMetadata(), AbsoluteIndex(entryIndex));
            const StringDataPtr entryName = entry.GetName();

            Pickable<Instances::fl::XMLElement> metadata = xmlTraits.MakeInstanceElement(xmlTraits, publicNs, _metadata);
            if (!xml.AppendChild(metadata))
                // a script exception was raised
                return;

            metadata->AddAttr(publicNs, _name, strings.CreateString(entryName.ToCStr(), entryName.GetSize()));

            const ArrayLH<Abc::MetadataInfo::Item, 338>& pairs = entry.GetItems();
            const unsigned __int64 pairCount = pairs.GetSize();
            for (unsigned __int64 pairIndex = 0; pairIndex < pairCount; ++pairIndex)
            {
                Pickable<Instances::fl::XMLElement> arg = xmlTraits.MakeInstanceElement(xmlTraits, publicNs, _arg);
                if (!metadata->AppendChild(arg))
                    // a script exception was raised
                    return;

                const Abc::MetadataInfo::Item& pair = pairs[pairIndex];

                if (pair.GetKeyInd() > 0)
                {
                    const StringDataPtr keyText = pool.GetString(AbsoluteIndex(pair.GetKeyInd()));
                    arg->AddAttr(publicNs, _key, strings.CreateString(keyText.ToCStr(), keyText.GetSize()));
                }

                const StringDataPtr valueText = pool.GetString(AbsoluteIndex(pair.GetValueInd()));
                arg->AddAttr(publicNs, _value, strings.CreateString(valueText.ToCStr(), valueText.GetSize()));
            }
        }
    }
}
}
}
}
}   // namespace f4m_14208b9d0
