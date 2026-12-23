// src/f4staging/f4blk_142090000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <string.h>

// @f4 0x14209b410
namespace f4m_14209b410 {
// src: PC_PDB_2019 0x14209b410 (function name, parameter names)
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

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (the array of the global heap with a statistics id; operator[])
    template <class T, int Id, class Sizing>
    class ArrayLH
    {
    public:
        const T& operator[](unsigned __int64 i) const { return Storage.Data[i]; }

        ArrayDataBase<T, AllocatorLH<T, Id>, Sizing> Storage;
    };

    // src: PDB 1.10.155 (the array of the heap with a growth policy; members)
    template <class T, int Id, class Sizing>
    class ArrayDH
    {
    public:
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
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

        // src: PDB 1.10.155 (class, member pNode, the constructor from a node and from another string, the destructor)
        class ASString
        {
        public:
            explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
            ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

        private:
            ASStringNode* pNode;
        };

        namespace AS3
        {
            class Object;
            class Value;
            class VSBase;
            class Traits;
            namespace InstanceTraits
            {
                class Traits;
            }
            namespace ClassTraits
            {
                class Traits;
            }
            class VM;
            class Multiname;
            class PropRef;
            class SlotInfo;
            class Class;
            class VMAbcFile;
            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObjectScript;
                }
            }
            struct ThunkInfo;
            struct TypeInfo;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef); the reference count
            // is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals, the
            // PDB lacks the enumerators); the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    Increment();
                    SetState(0);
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
                void ReleaseInternal() const;
                void SetState(unsigned long state) const { RefCount = (RefCount & ~(7u << 28)) | ((state & 7u) << 28); }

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
                    };
                }
            }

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

            // src: PDB 1.10.155 (class, member Index, Get)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(unsigned long ind) : Index(ind) {}

                unsigned long Get() const { return Index; }

            private:
                unsigned long Index;
            };

            // src: PDB 1.10.155 (struct, the native method record a thunk value points at)
            struct ThunkInfo
            {
                unsigned char unknown000[0x10];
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

            // src: PDB 1.10.155 (struct, member Index)
            struct GlobalSlotIndex
            {
                unsigned __int64 Index;
            };

            // src: PDB 1.10.155 (enumeration)
            enum FindPropAttr
            {
                FindGet = 0,
                FindSet = 1,
                FindCall = 2
            };

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                SPtr(T* p) : pObject(p)
                {
                    if (pObject)
                        pObject->AddRef();
                }

                T* GetPtr() const { return pObject; }
                T* operator->() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, members pTraits, the first virtual slots, FindProperty)
            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute : int;

                virtual CheckResult SetProperty(const Multiname& name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& name, bool checkProto);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& name);
                virtual CheckResult DeleteProperty(const Multiname& name);
                virtual void Call(const Value& thisVal, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall) = 0;
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& name, const Value& value, SlotAttribute attr);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& name);

                void FindProperty(PropRef& result, const Multiname& name, FindPropAttr attr);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the closure constructors, the destructor, the
            // kind enumerators, GetKind, AsThunk, Assign, the release helpers)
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

                Value() : Flags(0) {}

                // the library declares the copy constructor force-inlined (SF_INLINE)
                __forceinline Value(const Value& other)
                    : Flags(other.Flags)
                    , Bonus(other.Bonus)
                    , value(other.value)
                {
                    other.AddRef();
                }

                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                // takes the top value of the stack: its fields are copied and the stack shrinks by one, without
                // a release (the slot above the new top is dead)
                explicit Value(VSBase& vs);

                static bool IsString(const KindType k) { return k == kString; }
                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }

                // a null object or string value
                bool IsNull() const
                {
                    const KindType k = GetKind();
                    return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
                }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

                void SetBool(bool v);
                bool IsObjectStrict() const { return GetKind() == kObject; }
                bool IsClass() const { return GetKind() == kClass; }
                bool IsFunction() const { return GetKind() == kFunction; }

                Object* GetObject() const { return value.VS._1.VObj; }
                ASStringNode* GetStringNode() const { return value.VS._1.VStr; }

                InstanceTraits::Traits& GetInstanceTraits() const { return *value.VS._1.VITraits; }
                ClassTraits::Traits& GetClassTraits() const { return *value.VS._1.VCTraits; }

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                void Assign(const Value& other);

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
                    const ThunkInfo* VThunk;
                    long VInt;
                    ASStringNode* VStr;
                    Object* VObj;
                    Instances::fl::Namespace* VNs;
                    InstanceTraits::Traits* VITraits;
                    ClassTraits::Traits* VCTraits;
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

                    double VNumber;
                    VStruct VS;
                };

                // the weak-reference bit is 0x200, the super bit 0x800 (literals, the PDB lacks the enumerators)
                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void AddRefClosure() const
                {
                    if (value.VS._2.VObj)
                        value.VS._2.VObj->AddRef();
                }

                void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
                void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }

                void AddRefString() const { value.VS._1.VStr->AddRef(); }

                void AddRefObject() const
                {
                    if (value.VS._1.VObj)
                        value.VS._1.VObj->AddRef();
                }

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

                void AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }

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

                void ReleaseWeakRef()
                {
                    Bonus.pWeakProxy->Release();

                    Bonus.pWeakProxy = 0;
                    value.VS._1.VObj = 0;
                    value.VS._2.VObj = 0;

                    SetWeakRef(false);
                    SetKind(kUndefined);
                }

                void ReleaseInternal();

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

            // src: PC_PDB_2019 0x142080fd0 (function name, parameter name)
            // @f4-second-body 0x142080fd0
            // A copy of another value over this one: what it held is let go, the copy's reference is taken
            void Value::Assign(const Value& other)
            {
                if (&other != this)
                {
                    Release();
                    SIMD::IS::PrefetchObj(&other);
                    memcpy(this, &other, sizeof(Value));
                    AddRef();
                }
            }


            // src: PDB 1.10.155 (enumeration, enumerator Traits_XML; the game's order: the PDB values of the other enumerators differ)
            enum BuiltinTraitsType
            {
                Traits_XML = 13
            };

            class Multiname;

            // src: PDB 1.10.155 (class, members Flags, pConstructor and pParent, the virtual slots up to InitOnDemand,
            // HasConstructorSetup, GetConstructor, GetParent, IsDynamic); the members between are gaps
            class Traits : public GASRefCountBase
            {
            public:
                enum QNameFormat : int;

                virtual bool IsGlobal() const;
                virtual ASString GetName() const = 0;
                virtual ASString GetQualifiedName(QNameFormat fmt) const = 0;
                virtual unsigned GetFixedMemSize() const;
                virtual VMAbcFile* GetFilePtr() const;
                virtual CheckResult SetupSlotValues(Object& obj) const;
                virtual Instances::fl::GlobalObjectScript* GetGlobalObjectScript() const;
                virtual void InitOnDemand() const;

                bool HasConstructorSetup() const { return pConstructor.GetPtr() != 0; }

                Class& GetConstructor() const
                {
                    if (!HasConstructorSetup())
                        InitOnDemand();

                    return *pConstructor.GetPtr();
                }

                const Traits* GetParent() const { return pParent.GetPtr(); }

                bool IsDynamic() const { return (Flags & 2) != 0; }
                bool IsClassTraits() const { return (Flags & 0x20) != 0; }
                bool IsInstanceTraits() const { return !IsClassTraits(); }

                BuiltinTraitsType GetTraitsType() const { return TraitsType; }

            private:
                unsigned char unknown028[0x48];
                __int64 Flags;
                BuiltinTraitsType TraitsType;
                unsigned char unknown07c[4];
                VM* pVM;
                SPtr<Class> pConstructor;
                SPtr<const Traits> pParent;
                unsigned char unknown098[0x30];
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (classes, bases)
                class Traits : public AS3::Traits
                {
                };

                class Thunk : public Traits
                {
                };

                class VTableInd : public Traits
                {
                };
            }

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (class, member ITraits, GetInstanceTraits)
                class Traits : public AS3::Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits.GetPtr(); }

                private:
                    SPtr<InstanceTraits::Traits> ITraits;
                };

                // src: PDB 1.10.155 (class, members ThunkTraits and VTableTraits, the accessors); the two members
                // between are gaps
                class Function : public Traits
                {
                public:
                    InstanceTraits::Thunk& GetThunkTraits() const { return *ThunkTraits.GetPtr(); }
                    InstanceTraits::VTableInd& GetVTableTraits() const { return *VTableTraits.GetPtr(); }

                private:
                    SPtr<InstanceTraits::Thunk> ThunkTraits;
                    unsigned char unknown0d8[0x10];
                    SPtr<InstanceTraits::VTableInd> VTableTraits;
                };

                namespace fl
                {
                    // src: PDB 1.10.155 (classes, base)
                    class Object : public Traits
                    {
                    };

                    class Namespace : public Traits
                    {
                    };

                    class Boolean : public Traits
                    {
                    };

                    class Number : public Traits
                    {
                    };

                    class int_ : public Traits
                    {
                    };

                    class uint : public Traits
                    {
                    };

                    class String : public Traits
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (class, the prototype of the class)
            class Class : public Object
            {
            public:
                Object& GetPrototype();
            };

            namespace Instances
            {
                // src: PDB 1.10.155 (class, member ScopeStack after the function base members)
                class Function : public Object
                {
                public:
                    unsigned char unknown040[0x8];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
                };
            }

            extern const TypeInfo DAT_142ebdf70;   // fl::TypeErrorTI (src: PDB 1.10.155)

            // src: PDB 1.10.155 (class, members pCurrent and pStack, Back, Pop)
            class VSBase
            {
            public:
                Value& Back() const { return *pCurrent; }
                void Pop() { --pCurrent; }

            protected:
                Value* pCurrent;
                Value* pStack;
            };

            inline Value::Value(VSBase& vs)
                : Flags(vs.Back().Flags)
                , Bonus(vs.Back().Bonus)
                , value(vs.Back().value)
            {
                vs.Pop();
            }

            // src: PDB 1.10.155 (class, base); the members after the base are one gap
            class ValueStack : public VSBase
            {
                unsigned char unknown010[0x10];
            };

            // src: PDB 1.10.155 (class, members OpStack and PublicNamespace, GetValueTraits, the ErrorID enumeration and
            // the nested class Error with ID, Message and its constructor, ThrowTypeError, ThrowErrorInternal)
            class VM
            {
            public:
                enum ErrorID
                {
                    eConvertNullToObjectError = 1009
                };

                class Error
                {
                public:
                    Error(VM::ErrorID id, VM& vm);

                private:
                    VM::ErrorID ID;
                    ASString Message;
                };

                Traits& GetValueTraits(const Value& v) const;

                void ThrowTypeError(const Error& e) { ThrowErrorInternal(e, DAT_142ebdf70); }

                unsigned char unknown000[0x40];
                ValueStack OpStack;
                unsigned char unknown060[0x148];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                unsigned char unknown1b0[0x28];
                SPtr<ClassTraits::fl::Object> TraitsObject;
                SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
                SPtr<ClassTraits::Function> TraitsFunction;
                SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
                SPtr<ClassTraits::fl::Number> TraitsNumber;
                SPtr<ClassTraits::fl::int_> TraitsInt;
                SPtr<ClassTraits::fl::uint> TraitsUint;
                SPtr<ClassTraits::fl::String> TraitsString;
                unsigned char unknown218[0x58];
                SPtr<InstanceTraits::Traits> TraitsVoid;
                unsigned char unknown278[0x58];

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
            };

            // src: PDB 1.10.155 (enumeration, enumerator MN_QName)
            namespace Abc
            {
                enum MultinameKind
                {
                    MN_QName = 0
                };
            }

            // src: PDB 1.10.155 (class, members Kind, Obj and Name, the constructor from the machine, SetRTNameUnsafe,
            // ContainsNamespace)
            class Multiname
            {
            public:
                explicit Multiname(VM& vm)
                    : Kind(Abc::MN_QName)
                    , Obj(vm.PublicNamespace.GetPtr())
                    , Name()
                {
                }
                ~Multiname();

                void SetRTNameUnsafe(const Value& name);
                bool ContainsNamespace(const Instances::fl::Namespace& ns) const;

            private:
                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            // src: PDB 1.10.155 (class, the tagged slot pointer and slot index, This, the copy constructor from a
            // slot, the found test)
            class PropRef
            {
            public:
                PropRef() : pSI(0), SlotIndex(0) {}

                PropRef(const Value& thisVal, const SlotInfo* si, unsigned __int64 slot)
                    : pSI(si)
                    , SlotIndex(slot)
                    , This(thisVal)
                {
                }

                operator bool() const;

                bool IsFound() const
                {
                    return !This.IsUndefined() && (!IsAsValue() || GetAsValue() != 0) && (!IsAsObject() || GetAsObject() != 0);
                }

            private:
                bool IsAsValue() const { return (reinterpret_cast<unsigned __int64>(pSI) & 1) != 0; }
                bool IsAsObject() const { return (reinterpret_cast<unsigned __int64>(pSI) & 2) != 0; }
                Value* GetAsValue() const { return reinterpret_cast<Value*>(reinterpret_cast<unsigned __int64>(pValue) & ~1ull); }
                Object* GetAsObject() const { return reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(pObject) & ~2ull); }

                union
                {
                    const SlotInfo* pSI;
                    Value* pValue;
                    Object* pObject;
                };
                unsigned __int64 SlotIndex;
                Value This;
            };

            const SlotInfo* FindFixedSlot(VM& vm, const Traits& tr, const Multiname& mn, unsigned __int64& slot_index, Object* obj);
            // src: PC_PDB_2019 0x1420ae7f0 (function name, parameter name)
            // @f4-second-body 0x1420ae7f0
            // The traits that describe a value: the instance traits of its primitive class, those of the object class
            // for a null reference, the object's own traits, or the traits a traits value stands for
            Traits& VM::GetValueTraits(const Value& v) const
            {
                switch (v.GetKind())
                {
                case Value::kBoolean:
                    return TraitsBoolean->GetInstanceTraits();
                case Value::kInt:
                    return TraitsInt->GetInstanceTraits();
                case Value::kUInt:
                    return TraitsUint->GetInstanceTraits();
                case Value::kNumber:
                    return TraitsNumber->GetInstanceTraits();
                case Value::kString:
                    if (v.GetStringNode())
                        return TraitsString->GetInstanceTraits();

                    return TraitsObject->GetInstanceTraits();
                case Value::kNamespace:
                    return TraitsNamespace->GetInstanceTraits();
                case Value::kObject:
                case Value::kClass:
                case Value::kFunction:
                case Value::kThunkFunction:
                    if (v.IsNull())
                        return TraitsObject->GetInstanceTraits();

                    return v.GetObject()->GetTraits();
                case Value::kThunk:
                case Value::kThunkClosure:
                    return TraitsFunction->GetThunkTraits();
                case Value::kVTableInd:
                case Value::kVTableIndClosure:
                    return TraitsFunction->GetVTableTraits();
                case Value::kInstanceTraits:
                    return v.GetInstanceTraits();
                case Value::kClassTraits:
                    return v.GetClassTraits();
                default:
                    break;
                }

                return *TraitsVoid.GetPtr();
            }

            // src: PC_PDB_2019 0x1420b5fa0 (function name, parameter name)
            // @f4-second-body 0x1420b5fa0
            // The value is an XML object: an object value whose traits are the instance traits of the XML class
            bool IsXMLObject(const Value& v)
            {
                return v.IsObject() && v.GetObject() && v.GetObject()->GetTraits().GetTraitsType() == Traits_XML
                    && v.GetObject()->GetTraits().IsInstanceTraits();
            }
            void FindScopeProperty(PropRef& result, VM& vm, const unsigned __int64 start, const ArrayDH<Value, 2, ArrayDefaultPolicy>& scope, const Multiname& mn);

            // src: PC_PDB_2019 0x14209b410 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            void FindObjProperty(PropRef& result, VM& vm, const Value& scope, const Multiname& mn, FindPropAttr attr)
            {
                bool isObject = false;

                switch (scope.GetKind())
                {
                case Value::kObject:
                case Value::kClass:
                case Value::kFunction:
                    isObject = true;
                    break;
                default:
                    break;
                }
                Traits& tr = vm.GetValueTraits(scope);
                unsigned __int64 slot_index = 0;

                const SlotInfo* si = FindFixedSlot(vm, tr, mn, slot_index, isObject ? scope.GetObject() : 0);

                if (si)
                {
                    result = PropRef(scope, si, slot_index);
                    return;
                }

                if (!mn.ContainsNamespace(*vm.PublicNamespace.GetPtr()))
                    return;

                if (isObject && tr.IsDynamic() && !(attr == FindCall && IsXMLObject(scope)))
                    result = scope.GetObject()->FindDynamicSlot(mn);

                if (result.IsFound())
                    return;

                if (attr == FindSet)
                    return;

                for (const Traits* t = &tr; t; t = t->GetParent())
                {
                    t->GetConstructor().GetPrototype().FindProperty(result, mn, attr);

                    if (result)
                        break;
                }

                if (!result && scope.IsFunction())
                    FindScopeProperty(result, vm, 0, static_cast<Instances::Function*>(scope.GetObject())->ScopeStack, mn);
            }

        }
    }
}
}   // namespace f4m_14209b410

// @f4 0x14209b7a0
namespace f4m_14209b7a0 {
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (struct, member StatId, the constructor)
struct AllocInfo
{

    unsigned int StatId;
};

// src: PDB 1.10.155 (class and its slots up to AllocAutoHeap)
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
    virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo*) = 0;
    virtual void* AllocAutoHeap(const void*, size_t, size_t, const AllocInfo*) = 0;
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155 (Free, Realloc, AllocAutoHeap)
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

// src: PDB 1.10.155 (struct, member Capacity, the size policy functions)
struct ArrayDefaultPolicy
{

private:
    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the dynamic-heap allocator base: Alloc takes the heap itself, Free and Realloc go to the global heap)
template <int Tag>
class AllocatorBaseDH
{
public:
    enum { StatId = Tag };

};

// src: PDB 1.10.155 (class template, construction and destruction of movable objects)
template <class ElemT>
class ConstructorMov
{
public:

};

// src: PDB 1.10.155 (struct templates, the allocators over those bases)
template <class ElemT, int Tag>
struct AllocatorDH : AllocatorBaseDH<Tag>, ConstructorMov<ElemT>
{
};

// src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy; Reserve and ResizeNoConstruct)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataBase
{
    typedef ElemT ValueType;
    typedef AllocT AllocatorType;
    typedef PolicyT SizePolicyType;

    ElemT* Data;
    size_t Size;
    PolicyT Policy;
};

// src: PDB 1.10.155 (struct template, the array data with a heap pointer)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataDH : ArrayDataBase<ElemT, AllocT, PolicyT>
{
    typedef ArrayDataBase<ElemT, AllocT, PolicyT> BaseType;

    const MemoryHeap* pHeap;
};

// src: PDB 1.10.155 (class template, the resizable array over its data)
template <class ArrayDataT>
class ArrayBase
{
public:
    typedef typename ArrayDataT::ValueType ValueType;

    size_t GetSize() const { return Data.Size; }

    const ValueType& operator[](size_t index) const { return Data.Data[index]; }

    ArrayDataT Data;
};

template <class ElemT, int Tag, class PolicyT>
class ArrayDH : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >
{
public:
};

template <int Tag>
class AllocatorBaseLH
{
public:
    enum { StatId = Tag };

};

// src: PDB 1.10.155 (struct template, the general array data: the heap is the array's own address)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
{
    typedef ArrayDataBase<ElemT, AllocT, PolicyT> BaseType;

};

template <class ElemT, int Tag>
struct AllocatorLH : AllocatorBaseLH<Tag>, ConstructorMov<ElemT>
{
};

// src: PDB 1.10.155 (class template, the array of movable objects in the global heap)
template <class ElemT, int Tag, class PolicyT>
class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, Tag>, PolicyT> >
{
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

// src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode, the string creators;
// CreateConstStringNode stays out of line)
class ASString;

class ASStringManager
{
public:

    ASString CreateEmptyString();
    ASString CreateConstString(const char* str);
    ASStringNode* CreateConstStringNode(const char* str, size_t length, unsigned long flags);

private:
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

// src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull)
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

};

// src: PDB 1.10.155 (the string manager's creators over the built-in string manager's string manager)
inline ASString ASStringManager::CreateEmptyString() { return ASString(&EmptyStringNode); }

inline ASString ASStringManager::CreateConstString(const char* str)
{
    return ASString(CreateConstStringNode(str, strlen(str), 0));
}

namespace AS3
{
template <int Id>
class RefCountCollector;

struct TypeInfo;
extern const TypeInfo DAT_142ebe2d0;   // the verify error's type info (src: PDB 1.10.155)

class Object;
class Traits;
class SlotInfo;
namespace Instances
{
namespace fl
{
class GlobalObjectScript;
}
}
class VM;
class VMAppDomain;
struct ThunkInfo;

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits;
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

// src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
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

// src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
// GetPtr, AddRef, Release): a pointer with its low bit set holds no reference
template <class T>
class SPtr
{
public:

    T* GetPtr() const { return pObject; }

private:

    T* pObject;
};

// src: PDB 1.10.155 (class, base)
class Object : public GASRefCountBase
{
public:
    Traits& GetTraits() const { return *pTraits.GetPtr(); }

    SPtr<Traits> pTraits;
    unsigned char unknown030[0x10];
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
// enumerators, TraceNullType, GetKind, SetTraceNullType, SetWith, the reference helpers, AddRef,
// AddRefInternal, Release, ReleaseInternal)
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

    enum TraceNullType
    {
        NotNull = 0,
        Null = 1,
        NullOrNot = 2
    };

    Value(Object* v)
        : Flags(kObject)
        , value(v)
    {
        if (v)
            v->AddRef();
    }

    // the library declares the copy constructor, the tracer constructors, AddRef and Release
    // force-inlined
    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , value(other.value)
    {
        other.AddRef();
    }

    __forceinline Value(InstanceTraits::Traits& tr, TraceNullType isNull)
        : Flags(kInstanceTraits)
        , value(tr)
    {
        SetTraceNullType(isNull);
        SetWith(false);
    }

    __forceinline Value(ClassTraits::Traits& tr, TraceNullType isNull)
        : Flags(kClassTraits)
        , value(tr)
    {
        SetTraceNullType(isNull);
        SetWith(false);
    }

    // a vtable index closure's kind carries the index and the traits it belongs to
    Value(long v, const Traits& tr, KindType k)
        : Flags(k)
        , value(v, tr)
    {
    }

    // a number of the machine's integer kind
    __forceinline explicit Value(long v)
        : Flags(kInt)
        , value(v)
    {
    }

    ~Value()
    {
        Release();
    }

    Value& operator=(const Value& other)
    {
        Assign(other);
        return *this;
    }

    // a copy of another value over this one
    void Assign(const Value& other);

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

    static bool IsTraits(const KindType k) { return k == kInstanceTraits || k == kClassTraits; }
    bool IsTraits() const { return IsTraits(GetKind()); }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool GetWith() const { return (Flags & 0x100) != 0; }

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}

        WeakProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
    union V1U
    {
        long VInt;
        ASStringNode* VStr;
        Object* VObj;
        const ThunkInfo* VThunk;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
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
        VU(long v) { VS._1.VInt = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(long v, const Traits& tr)
        {
            VS._1.VInt = v;
            VS._2.pTraits = &tr;
        }

        double VNumber;
        VStruct VS;
    };

    // the weak-reference bit is 0x200, the with bit 0x100, the null-type field the two bits from bit 5
    // (literals, the PDB lacks the enumerators)
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
    void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }
    void SetTraceNullType(TraceNullType v) { Flags = (Flags & ~0x60u) | (static_cast<unsigned long>(v) << 5); }
    void SetWith(bool v) { Flags = (Flags & ~0x100u) | (-static_cast<long>(v) & 0x100); }

    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const
    {
        if (value.VS._1.VObj)
            value.VS._1.VObj->AddRef();
    }

    void AddRefClosure() const
    {
        if (value.VS._2.VObj)
            value.VS._2.VObj->AddRef();
    }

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
    void ReleaseWeakRef();

    __forceinline void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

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
}

namespace NumberUtil
{
// src: PDB 1.10.155 (the not-a-number function); the shared map names it POSITIVE_INFINITY
double POSITIVE_INFINITY();
}

}

namespace GFx
{
namespace AS3
{

class Tracer;
class VMAbcFile;

// src: PDB 1.10.155 (class, the index of a slot over the whole traits chain; Get is the stored index; a negative
// index counts as below any count)
class AbsoluteIndex
{
public:

private:
    __int64 Index;
};

// src: PDB 1.10.155 (class, member Index, the constructor from an absolute index, Get)
class GlobalSlotIndex
{
public:

private:
    unsigned long Index;
};

namespace Abc
{
// src: PDB 1.10.155 (struct, member kind, GetType, the Type enumerators)
struct TraitInfo
{
    enum Type
    {
        tSlot = 0,
        tMethod = 1,
        tGetter = 2,
        tSetter = 3,
        tClass = 4,
        tFunction = 5,
        tConst = 6
    };

    unsigned char kind;
    unsigned char unknown001[0x2f];
};

// src: PDB 1.10.155 (struct, the indexes of a multiname in the constant pool)
class Multiname
{
public:
    long Ind;
    unsigned char unknown004[4];
    long NameIndex;
    unsigned char unknown00c[4];
};
}

// src: PDB 1.10.155 (class, the bind types of a slot, the bit field of the first word, IsCode, IsMethod, the
// indexes of the value; IsClass stays out of line)
class SlotInfo
{
public:
    enum BindingType
    {
        BT_ValueArray = 1,
        BT_ConstChar = 10,
        BT_Code = 11
    };

private:
    long ReadOnly : 2;
    long DontEnum : 2;
    long DontDelete : 2;
    long Internal : 2;
    long CppBinding : 2;
    long BindType : 5;
    long ValueInd : 17;
    long Padding01;
    unsigned char unknown008[0x18];
    const Abc::TraitInfo* TI;
};

// src: PDB 1.10.155 (class template, member pObject, GetPtr)
template <class T>
class Ptr
{
public:

private:
    T* pObject;
};

// src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent and VArray, the nested Pair with Key, Prev and Value,
// GetSlotNameNode, GetSlotName)
class Slots
{
public:
    struct Pair
    {
        Ptr<GFx::ASStringNode> Key;
        __int64 Prev;
        SlotInfo Value;
    };

private:
    unsigned __int64 FirstOwnSlotNum;
    const Slots* Parent;
    ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
    unsigned char unknown028[8];
};

// src: PDB 1.10.155 (class, the virtual table of a traits: GetValue)
class VTable : public NewOverrideBase<331>
{
public:

private:
    Traits* pTraits;
    ArrayLH<Value, 331, ArrayDefaultPolicy> VTMethods;
};

// src: PDB 1.10.155 (class, bases, the members through TraitsType and the accessors the tracer uses)
class Traits : public GASRefCountBase, public Slots
{
public:
    virtual bool IsGlobal() const;
    bool IsAbcObject() const { return (Flags & 0x10) != 0; }

private:
    AbsoluteIndex FirstOwnSlotInd;
    unsigned char unknown060[0x10];
    __int64 Flags;
    int TraitsType;
    unsigned char unknown07c[4];
    VM* pVM;
    unsigned char unknown088[8];
    SPtr<const Traits> pParent;
    unsigned char unknown098[0x30];
};

namespace InstanceTraits
{
// src: PDB 1.10.155 (class, base)
class Traits : public AS3::Traits
{
private:
    SPtr<Instances::fl::Namespace> Ns;
};
}

namespace InstanceTraits
{
// src: PDB 1.10.155 (class, base, a gap for the name)
class RTraits : public Traits
{
private:
    unsigned char unknown0d0[8];
};

// src: PDB 1.10.155 (class, base, the script of the class)
class UserDefined : public RTraits
{
public:
    Instances::fl::GlobalObjectScript& GetScript() const;
};
}

namespace ClassTraits
{
// src: PDB 1.10.155 (class, base, member ITraits, GetInstanceTraits)
class Traits : public AS3::Traits
{
public:
    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits.GetPtr(); }
    bool IsValid() const { return ITraits.GetPtr() != 0; }

private:
    SPtr<InstanceTraits::Traits> ITraits;
};

// src: PDB 1.10.155 (classes, base)
class ClassClass : public Traits
{
};

class Function : public Traits
{
};

// src: PDB 1.10.155 (the traits classes the machine holds)
namespace fl
{
class Object : public Traits
{
};

class Namespace : public Object
{
};

class Boolean : public Object
{
};

class Number : public Object
{
};

class int_ : public Object
{
};

class uint : public Object
{
};

class String : public Object
{
};
}

namespace fl_vec
{
class Vector_int : public fl::Object
{
};

class Vector_uint : public fl::Object
{
};

class Vector_double : public fl::Object
{
};

class Vector_String : public fl::Object
{
};
}
}

// src: PDB 1.10.155 (class, base)
class Instance : public Object
{
};

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (classes, bases: the global object of the machine's own classes)
class Object : public Instance
{
};

class GlobalObject : public Object
{
};

class GlobalObjectCPP : public GlobalObject
{
};

class GlobalObjectScript : public GlobalObject
{
};
}
}

namespace Abc
{
// src: PDB 1.10.155 (enumeration, the multiname kind and its bits)
enum MultinameKind
{
    MN_QName = 0,
    MN_RTQName = 1,
    MN_Invalid = 0x20
};

enum MultinameKindBits
{
    MN_NS_Mask = 3,
    MN_NS_Qualified = 0,
    MN_NS_Runtime = 1,
    MN_NS_Multi = 2,
    MN_NameLate = 4,
    MN_Attr = 8
};

// src: PDB 1.10.155 (class, the OpCode enumeration and the enumerators the tracer's property finds use)
class Code
{
public:
    enum OpCode
    {
        op_pushundefined = 0x21,
        op_pushnan = 0x28,
        op_callmethod = 0x43,
        op_constructprop = 0x4a,
        op_getscopeobject = 0x65,
        op_getouterscope = 0x67,
        op_setproperty = 0x61,
        op_initproperty = 0x68,
        op_getabsslot = 0xb6
    };
};

// src: PDB 1.10.155 (class, the constant pool: the multiname array)
class ConstPool : public NewOverrideBase<339>
{
public:

private:
    unsigned char unknown000[0x88];
    ArrayLH<Multiname, 339, ArrayDefaultPolicy> const_multiname;
    unsigned char unknown0a0[0x18];
};

// src: PDB 1.10.155 (class, the reference count core: the volatile count at 0x8; the reference count base)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    volatile int RefCount;
};

class RefCountImpl : public RefCountImplCore
{
public:
    virtual ~RefCountImpl();
};

// src: PDB 1.10.155 (class, bases, the pool at 0x28)
class File : public NewOverrideBase<338>, public RefCountImpl
{
public:

private:
    unsigned char unknown010[0x18];
    ConstPool Const_Pool;
    unsigned char unknown0e0[0x90];
};
}

// src: PDB 1.10.155 (class, members Kind, Obj and Name, the constructors, the destructor, the kind tests)
class VMFile;

class Multiname
{
public:

    Abc::MultinameKind GetKind() const { return Kind; }
    Abc::MultinameKindBits getNamespaceBits() const { return static_cast<Abc::MultinameKindBits>(Kind & Abc::MN_NS_Mask); }
    bool IsNameLate() const { return (GetKind() & Abc::MN_NameLate) != 0; }
    const Value& GetName() const { return Name; }

    bool IsRunTime() const { return getNamespaceBits() == Abc::MN_NS_Runtime || IsNameLate(); }

private:
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};

// src: PDB 1.10.155 (class, a reference to a property inside an object: a slot, a value or an object, with the
// object it belongs to; the destructor stays out of line)
class PropRef
{
public:
    PropRef(const Value& thisVal, const SlotInfo* si, unsigned __int64 slot)
        : pSI(si)
        , SlotIndex(slot)
        , This(thisVal)
    {
    }

    PropRef(Object* thisObj, const SlotInfo* si, unsigned __int64 slot)
        : pSI(si)
        , SlotIndex(slot)
        , This(thisObj)
    {
    }

    operator bool() const { return IsFound(); }

    bool IsFound() const
    {
        return !(This.IsUndefined() || (IsAsValue() && GetAsValue() == 0) || (IsAsObject() && GetAsObject() == 0));
    }

    bool IsAsValue() const { return (reinterpret_cast<unsigned __int64>(pValue) & ValueFlagMask) != 0; }
    bool IsAsObject() const { return (reinterpret_cast<unsigned __int64>(pValue) & ObjectFlagMask) != 0; }

    Value* GetAsValue() const
    {
        return reinterpret_cast<Value*>(reinterpret_cast<unsigned __int64>(pValue) & ~static_cast<unsigned __int64>(ValueFlagMask));
    }

    Object* GetAsObject() const
    {
        return reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(pObject) & ~static_cast<unsigned __int64>(ObjectFlagMask));
    }

private:
    enum
    {
        SlotInfoFlagMask = 0,
        ValueFlagMask = 1U,
        ObjectFlagMask = 2U
    };

    union
    {
        const SlotInfo* pSI;
        Value* pValue;
        Object* pObject;
    };

    unsigned __int64 SlotIndex;
    Value This;
};

// src: PDB 1.10.155 (class, the call frame: members pFile and OriginationTraits)
class CallFrame
{
public:
    VMAbcFile& GetFile() const { return *pFile; }
    const Traits& GetOriginationTraits() const { return *OriginationTraits; }
    const ArrayDH<Value, 2, ArrayDefaultPolicy>& GetSavedScope() const { return *pSavedScope; }

private:
    unsigned char unknown000[0x28];
    VMAbcFile* pFile;
    unsigned char unknown030[8];
    const ArrayDH<Value, 2, ArrayDefaultPolicy>* pSavedScope;
    const Traits* OriginationTraits;
    unsigned char unknown048[0x40];
};

namespace TR
{
class State;
}

// src: PDB 1.10.155 (class, members VMRef and AppDomain, GetVM; a gap for the tables)
class VMFile : public GASRefCountBase
{
public:
    VMAppDomain& GetAppDomain() const { return *AppDomain.GetPtr(); }
    VM& GetVM() const { return VMRef; }

private:
    VM& VMRef;
    SPtr<VMAppDomain> AppDomain;
    unsigned char unknown038[0x60];
};

// src: PDB 1.10.155 (class, base, member File, GetAbcFile)
class VMAbcFile : public VMFile
{
public:

private:
    Ptr<Abc::File> File;
    unsigned char unknown0a0[0x48];
};

// src: PDB 1.10.155 (class, the nested Error and the machine's traits: the SPtr members the tracer reads
// through, the accessors of the instance traits of each, the global object of the classes)
class VM
{
    friend class TR::State;
    friend class Tracer;

public:
    enum ErrorID
    {
        eClassNotFoundError = 1014
    };

    class Error
    {
    public:

    private:
        VM::ErrorID ID;
        ASString Message;
    };

    Traits& GetValueTraits(const Value& v) const;

    Instances::fl::GlobalObjectCPP& GetGlobalObjectCPP() { return *GlobalObject.GetPtr(); }


private:
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

    unsigned char unknown000[0xd0];
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    unsigned char unknown0e8[0xe8];
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    unsigned char unknown218[0x20];
    SPtr<ClassTraits::fl_vec::Vector_int> TraitsVector_int;
    SPtr<ClassTraits::fl_vec::Vector_uint> TraitsVector_uint;
    SPtr<ClassTraits::fl_vec::Vector_double> TraitsVector_Number;
    SPtr<ClassTraits::fl_vec::Vector_String> TraitsVector_String;
    unsigned char unknown258[0x10];
    SPtr<InstanceTraits::Traits> TraitsNull;
    SPtr<InstanceTraits::Traits> TraitsVoid;
    unsigned char unknown278[0x18];
    SPtr<Instances::fl::GlobalObjectCPP> GlobalObject;
    unsigned char unknown298[0x38];
};

// src: PDB 1.10.155 (class, the result of a call whose failure the caller must see: the constructors, the
// destructor, the conversion to bool)
class CheckResult
{
public:

private:
    bool Result;
};

namespace TR
{
// src: PDB 1.10.155 (class, the operand stack, PushOp, the scope kinds and the finder of a property)
class State : public NewOverrideBase<2>
{
    friend class AS3::Tracer;

public:
    enum ScopeType
    {
        stScopeStack,
        stStoredScope,
        stGlobalObject
    };

private:
    void FindProp(PropRef& result, const Multiname& mn, ScopeType& stype, unsigned __int64& scope_index);
    const Traits* GetValueTraits(const Value& v) const;

    Tracer& GetTracer() const { return *pTracer; }
    const ArrayDH<Value, 2, ArrayDefaultPolicy>& GetScopeStack() const { return ScopeStack; }
    VMAbcFile& GetFile() const;
    VM& GetVM() const;

    Tracer* pTracer;
    unsigned char unknown008[0x30];
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    unsigned char unknown078[0x10];
};
}

// src: PDB 1.10.155 (class, base, members Done, CF and the gaps)
class FlashUI
{
public:
    enum OutputMessageType
    {
        Output_Message = 0,
        Output_Error = 1,
        Output_Warning = 2,
        Output_Action = 3
    };

    enum StateType
    {
        sError = 0,
        sBreakpoint = 1,
        sPreStep = 2,
        sStep = 3
    };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType, const char*) = 0;
    virtual bool OnOpCode(unsigned __int64) = 0;

private:
    StateType State;
    bool NeedToCheck;
};

class Tracer : private FlashUI
{
    friend class TR::State;

public:
    virtual ~Tracer();
    virtual void Output(OutputMessageType, const char*);
    virtual bool OnOpCode(unsigned __int64);

private:
    VMAbcFile& GetFile() const { return CF.GetFile(); }
    VM& GetVM() const { return GetFile().GetVM(); }
    const Traits& GetOriginationTraits() const { return CF.GetOriginationTraits(); }

    unsigned char unknown010[0x10];
    const CallFrame& CF;
    unsigned char unknown028[0x110];
};

inline VMAbcFile& TR::State::GetFile() const { return GetTracer().GetFile(); }
inline VM& TR::State::GetVM() const { return GetTracer().GetVM(); }

const SlotInfo* FindFixedSlot(VM& vm, const Traits& tr, const Multiname& mn, unsigned __int64& ind, Object* obj);
const ClassTraits::Traits* FindClassTraits(VM& vm, const Multiname& mn, VMAppDomain& domain);
void FindGOProperty(PropRef& result, VM& vm, const ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy>& gos, const Multiname& mn, const ClassTraits::Traits* ctr);

//BEGIN 1420c6890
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
//END 1420c6890

//BEGIN 142080fd0
// src: PC_PDB_2019 0x142080fd0 (function name, parameter name)
// @f4-second-body 0x142080fd0
// A copy of another value over this one: what it held is let go, the copy's reference is taken
void Value::Assign(const Value& other)
{
    if (&other != this)
    {
        Release();
        SIMD::IS::PrefetchObj(&other);
        memcpy(this, &other, sizeof(Value));
        AddRef();
    }
}
//END 142080fd0

//BEGIN 1420c6b30
// src: PC_PDB_2019 0x1420c6b30 (function name)
// @f4-second-body 0x1420c6b30
// written after the Scaleform GFx 4.3 source
void Value::ReleaseWeakRef()
{
    Bonus.pWeakProxy->Release();

    Bonus.pWeakProxy = 0;
    value.VS._1.VObj = 0;
    value.VS._2.VObj = 0;

    SetWeakRef(false);
    SetKind(kUndefined);
}
//END 1420c6b30

//BEGIN 14209b7a0
// The tracer's search for a property by name: the scope stack from the top, then the stored scope, then the
// global objects (a with scope or a run-time name leaves the search to the run time)
// src: PC_PDB_2019 0x14209b7a0 (function name, parameter names, the local slot_index)
// written after the Scaleform GFx 4.3 source
void TR::State::FindProp(PropRef& result, const Multiname& mn, ScopeType& stype, unsigned __int64& scope_index)
{
    if (mn.IsRunTime() || mn.IsNameLate())
        return;

    VM& vm = GetVM();
    unsigned __int64 slot_index = 0;

    {
        for (unsigned __int64 i = GetScopeStack().GetSize(); i > 0; --i)
        {
            scope_index = i - 1;
            const Value& v = GetScopeStack()[scope_index];
            const Traits* tr = GetValueTraits(v);

            if (v.GetWith())
                return;

            if (tr && !tr->IsGlobal())
            {
                const SlotInfo* si = FindFixedSlot(vm, *tr, mn, slot_index, 0);

                if (si)
                {
                    stype = stScopeStack;
                    result = PropRef(v, si, slot_index);
                    return;
                }
            }
        }
    }

    {
        const ArrayDH<Value, 2, ArrayDefaultPolicy>& ss = GetTracer().CF.GetSavedScope();

        for (unsigned __int64 i = ss.GetSize(); i > 0; --i)
        {
            scope_index = i - 1;
            const Value& v = ss[scope_index];
            const Traits& tr = vm.GetValueTraits(v);

            if (v.GetWith())
                return;

            const SlotInfo* si = FindFixedSlot(vm, tr, mn, slot_index, 0);

            if (si)
            {
                stype = stStoredScope;
                result = PropRef(v, si, slot_index);
                return;
            }
        }
    }

    if (!mn.GetName().IsTraits())
    {
        const ClassTraits::Traits* ctr = FindClassTraits(vm, mn, GetFile().GetAppDomain());

        if (ctr)
        {
            if (ctr->IsValid())
            {
                InstanceTraits::Traits& itr = ctr->GetInstanceTraits();
                Object* obj = 0;

                if (itr.IsAbcObject())
                {
                    InstanceTraits::UserDefined& ud = static_cast<InstanceTraits::UserDefined&>(itr);
                    obj = &ud.GetScript();
                }
                else
                    obj = &vm.GetGlobalObjectCPP();

                unsigned __int64 slot_index = 0;
                const SlotInfo* si = FindFixedSlot(vm, obj->GetTraits(), mn, slot_index, obj);

                if (si)
                {
                    result = PropRef(obj, si, slot_index);
                    stype = stGlobalObject;
                    return;
                }
            }
        }

        FindGOProperty(result, vm, vm.GlobalObjects, mn, ctr);

        if (result)
        {
            stype = stGlobalObject;
            return;
        }
    }
}
//END 14209b7a0

}
}

}
}   // namespace f4m_14209b7a0

// @f4 0x14209bba0
namespace f4m_14209bba0 {
namespace Scaleform {
struct MemoryHeap;
namespace GFx { namespace AS3 {
class Object;
class Traits;
class Multiname;
class SlotInfo;
class VM;
} } }

extern "C" Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct MemoryHeap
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
    virtual void Free(void* p);
};

namespace GFx { namespace AS3 {

enum FindPropAttr { FindGet, FindSet, FindCall };

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    enum KindType { kUndefined = 0, kObject = 12 };

    explicit Value(Object* obj);
    ~Value() { Release(); }

    void Assign(const Value& other);

    bool IsUndefined() const { return (Flags & 0x1f) == kUndefined; }

    void Release()
    {
        unsigned int f = Flags;
        if ((int)(f & 0x1f) > 9)
        {
            bool weak = ((f >> 9) & 1) != 0;
            if (weak)
            {
                WeakProxy* p = pWeakProxy;
                if (--p->RefCount == 0)
                    DAT_146577eb0->Free(p);
                Flags &= 0xfffffde0;
                pWeakProxy = 0;
                value.VS._1 = 0;
                value.VS._2 = 0;
            }
            else
                ReleaseInternal();
        }
    }

    unsigned int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        Object* VObj;
        struct { void* _1; void* _2; } VS;
    } value;

private:
    void ReleaseInternal();
};

class PropRef
{
public:
    PropRef(Object* _this, const SlotInfo* si, unsigned __int64 index)
        : pSI(si), SlotIndex(index), This(_this)
    {
    }

    PropRef& operator=(const PropRef& other)
    {
        pSI = other.pSI;
        pValue = other.pValue;
        pObject = other.pObject;
        SlotIndex = other.SlotIndex;
        This.Assign(other.This);
        return *this;
    }

    operator bool() const;

    bool IsDynamicValue() const { return ((unsigned __int64)pValue & 1) != 0; }
    bool IsAsValue() const { return (((unsigned __int64)pSI >> 1) & 1) != 0; }
    Value* GetDynamicValue() const { return (Value*)((unsigned __int64)pValue & ~(unsigned __int64)1); }
    Value* GetAsValue() const { return (Value*)((unsigned __int64)pValue & ~(unsigned __int64)2); }

    bool IsFound() const
    {
        if (This.IsUndefined())
            return false;
        if (IsDynamicValue() && GetDynamicValue() == 0)
            return false;
        if (IsAsValue() && GetAsValue() == 0)
            return false;
        return true;
    }

    union
    {
        const SlotInfo* pSI;
        Value* pValue;
        Object* pObject;
    };
    unsigned __int64 SlotIndex;
    Value This;
};

class Class
{
public:
    Object& GetPrototype();
};

class Traits
{
public:
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48();
    virtual void InitOnDemand();

    bool IsDynamic() const { return ((Flags >> 1) & 1) != 0; }
    bool IsNotFlag5() const { return ((FlagsLo >> 5) & 1) == 0; }

    Class& GetConstructor()
    {
        if (pConstructor == 0)
            InitOnDemand();
        return *pConstructor;
    }

    VM& GetVM() const { return *pVM; }
    Traits* GetParent() const { return pParent; }

    char unk08[0x68];
    union
    {
        unsigned __int64 Flags;
        unsigned char FlagsLo;
    };
    int TraitsType;
    VM* pVM;
    Class* pConstructor;
    Traits* pParent;
};

const SlotInfo* FindFixedSlot(VM& vm, const Traits& t, const Multiname& mn, unsigned __int64& index, Object* obj);

class Object
{
public:
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88();
    virtual PropRef FindDynamicSlot(const Multiname& mn);

    void AddRef()
    {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }

    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return pTraits->GetVM(); }

    void FindProperty(PropRef& result, const Multiname& mn, FindPropAttr attr);

    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int RefCount;
    Traits* pTraits;
};

inline Value::Value(Object* obj) : Flags(kObject), pWeakProxy(0)
{
    value.VObj = obj;
    obj->AddRef();
}

// src: PC_PDB_2019 0x14209bba0
void Object::FindProperty(PropRef& result, const Multiname& mn, FindPropAttr attr)
{
    unsigned __int64 slot_index = 0;
    const SlotInfo* si = FindFixedSlot(GetVM(), GetTraits(), mn, slot_index, this);

    if (si)
    {
        result = PropRef(this, si, slot_index);
        return;
    }

    const Traits& tr = GetTraits();
    if (tr.IsDynamic() && !(attr == FindCall && tr.TraitsType == 13 && tr.IsNotFlag5()))
        result = FindDynamicSlot(mn);

    if (!result.IsFound() && attr != FindSet)
    {
        for (Traits* cur = &GetTraits(); cur; cur = cur->GetParent())
        {
            Object& proto = cur->GetConstructor().GetPrototype();
            if (&proto == this)
                break;

            proto.FindProperty(result, mn, attr);
            if (result)
                break;
        }
    }
}

} } }
}   // namespace f4m_14209bba0

// @f4 0x14209bef0
namespace f4m_14209bef0 {
// src: PC_PDB_2019 0x14209b410 (function name, parameter names)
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
        static void Free(void* p) { DAT_146577eb0->Free(p); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (class template)
    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (the array of the global heap with a statistics id; operator[])
    template <class T, int Id, class Sizing>
    class ArrayLH
    {
    public:
        const T& operator[](unsigned __int64 i) const { return Storage.Data[i]; }

        ArrayDataBase<T, AllocatorLH<T, Id>, Sizing> Storage;
    };

    // src: PDB 1.10.155 (the array of the heap with a growth policy; members)
    template <class T, int Id, class Sizing>
    class ArrayDH
    {
    public:
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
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

        // the default instruction set (the PDB has no typedef records: our own word)
        typedef SSE::InstructionSet ActiveSet;
    }

    // src: PDB 1.10.155 (class template)
    template <class Picked>
    class Pickable;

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

        // src: PDB 1.10.155 (class, member pNode, the constructor from a node and from another string, the destructor)
        class ASString
        {
        public:
            explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
            ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

        private:
            ASStringNode* pNode;
        };

        namespace AS3
        {
            class Object;
            class Value;
            class VSBase;
            class Traits;
            namespace InstanceTraits
            {
                class Traits;
            }
            namespace ClassTraits
            {
                class Traits;
            }
            class VM;
            class Multiname;
            class PropRef;
            class SlotInfo;
            class Class;
            class VMAbcFile;
            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObjectScript;
                }
            }
            struct ThunkInfo;
            struct TypeInfo;

            template <int Id>
            class RefCountCollector;

            class ASRefCountCollector;
            class STPtr;

            template <class T>
            class SPtr;

            template <class T>
            class APtr;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first slots, Increment, Decrement,
            // SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference count
            // is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
            // the PDB lacks the enumerators); the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
                friend class RefCountCollector<Id>;
                friend class ASRefCountCollector;
                friend class Value;
                friend class STPtr;
                template <class T>
                friend class SPtr;
                template <class T>
                friend class APtr;
                template <class Picked>
                friend class Scaleform::Pickable;

            private:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

                enum States
                {
                    State_InUse = 0,
                    State_InCycle = 1,
                    State_Garbage = 2,
                    State_Root = 3,
                    State_Removed = 4,
                    State_TempInUse = 5
                };

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return (--RefCount) & 0x3fffffu; }
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
                void ReleaseInternal() const;

            protected:
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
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
            // the library defines Release after the class (a private member, as in the library)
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

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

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

            // src: PDB 1.10.155 (class, member Index, Get)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(unsigned long ind) : Index(ind) {}

                unsigned long Get() const { return Index; }

            private:
                unsigned long Index;
            };

            // src: PDB 1.10.155 (struct, the native method record a thunk value points at)
            struct ThunkInfo
            {
                unsigned char unknown000[0x10];
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor)
            class CheckResult
            {
            public:
                CheckResult(bool r) : Result(r) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (struct, member Index)
            struct GlobalSlotIndex
            {
                unsigned __int64 Index;
            };

            // src: PDB 1.10.155 (enumeration)
            enum FindPropAttr
            {
                FindGet = 0,
                FindSet = 1,
                FindCall = 2
            };

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                SPtr(T* p) : pObject(p)
                {
                    if (pObject)
                        pObject->AddRef();
                }

                T* GetPtr() const { return pObject; }
                T* operator->() const { return pObject; }

            private:
                mutable T* pObject;
            };

            // src: PDB 1.10.155 (class, members pTraits, the first virtual slots, FindProperty)
            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute : int;

                virtual CheckResult SetProperty(const Multiname& name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& name, bool checkProto);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& name);
                virtual CheckResult DeleteProperty(const Multiname& name);
                virtual void Call(const Value& thisVal, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall) = 0;
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& name, const Value& value, SlotAttribute attr);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& name);

                void FindProperty(PropRef& result, const Multiname& name, FindPropAttr attr);

                Traits& GetTraits() { return *pTraits.GetPtr(); }
                const Traits& GetTraits() const { return *pTraits.GetPtr(); }

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the closure constructors, the destructor, the
            // kind enumerators, GetKind, GetObjectA, AsThunk, Assign, the release helpers)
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

                Value() : Flags(0) {}

                // __forceinline: measured need; without it the function differs on both unit flag sets
                __forceinline Value(const Value& other)
                    : Flags(other.Flags)
                    , Bonus(other.Bonus)
                    , value(other.value)
                {
                    other.AddRef();
                }

                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                // takes the top value of the stack: its fields are copied and the stack shrinks by one, without
                // a release (the slot above the new top is dead)
                explicit Value(VSBase& vs);

                static bool IsString(const KindType k) { return k == kString; }
                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }

                // a null object or string value
                bool IsNull() const
                {
                    const KindType k = GetKind();
                    return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
                }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool GetWith() const { return (Flags & 0x100) != 0; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

                void SetBool(bool v);
                bool IsObjectStrict() const { return GetKind() == kObject; }
                bool IsClass() const { return GetKind() == kClass; }
                bool IsFunction() const { return GetKind() == kFunction; }

                Object* GetObjectA() const { return value.VS._1.VObj; }
                ASStringNode* GetStringNode() const { return value.VS._1.VStr; }

                InstanceTraits::Traits& GetInstanceTraits() const { return *value.VS._1.VITraits; }
                ClassTraits::Traits& GetClassTraits() const { return *value.VS._1.VCTraits; }

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                void Assign(const Value& other);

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
                    const ThunkInfo* VThunk;
                    long VInt;
                    ASStringNode* VStr;
                    Object* VObj;
                    Instances::fl::Namespace* VNs;
                    InstanceTraits::Traits* VITraits;
                    ClassTraits::Traits* VCTraits;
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

                    double VNumber;
                    VStruct VS;
                };

                // the weak-reference bit is 0x200, the super bit 0x800 (literals, the PDB lacks the enumerators)
                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void AddRefClosure() const
                {
                    if (value.VS._2.VObj)
                        value.VS._2.VObj->AddRef();
                }

                void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
                void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }

                void AddRefString() const { value.VS._1.VStr->AddRef(); }

                void AddRefObject() const
                {
                    if (value.VS._1.VObj)
                        value.VS._1.VObj->AddRef();
                }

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

                void AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }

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

                void ReleaseWeakRef()
                {
                    Bonus.pWeakProxy->Release();

                    Bonus.pWeakProxy = 0;
                    value.VS._1.VObj = 0;
                    value.VS._2.VObj = 0;

                    SetWeakRef(false);
                    SetKind(kUndefined);
                }

                void ReleaseInternal();

                // __forceinline: measured need; as plain inline the carried Value::Assign copy differs from the game's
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

            // src: PC_PDB_2019 0x142080fd0 (function name, parameter name)
            // @f4-second-body 0x142080fd0
            // A copy of another value over this one: what it held is let go, the copy's reference is taken
            void Value::Assign(const Value& other)
            {
                if (&other != this)
                {
                    Release();
                    SIMD::ActiveSet::PrefetchObj(&other);
                    memcpy(this, &other, sizeof(Value));
                    AddRef();
                }
            }


            // src: PDB 1.10.155 (enumeration, enumerator Traits_XML; the game's order: the PDB values of the other enumerators differ)
            enum BuiltinTraitsType
            {
                Traits_XML = 13
            };

            class Multiname;

            // src: PDB 1.10.155 (class, members Flags, pConstructor and pParent, the virtual slots up to InitOnDemand,
            // HasConstructorSetup, GetConstructor, GetParent, IsDynamic); the members between are gaps
            class Traits : public GASRefCountBase
            {
            public:
                enum QNameFormat : int;

                virtual bool IsGlobal() const;
                virtual ASString GetName() const = 0;
                virtual ASString GetQualifiedName(QNameFormat fmt) const = 0;
                virtual unsigned GetFixedMemSize() const;
                virtual VMAbcFile* GetFilePtr() const;
                virtual CheckResult SetupSlotValues(Object& obj) const;
                virtual Instances::fl::GlobalObjectScript* GetGlobalObjectScript() const;
                virtual void InitOnDemand() const;

                bool HasConstructorSetup() const { return pConstructor.GetPtr() != 0; }

                Class& GetConstructor()
                {
                    if (!HasConstructorSetup())
                        InitOnDemand();

                    return *pConstructor.GetPtr();
                }

                const Class& GetConstructor() const
                {
                    if (!HasConstructorSetup())
                        InitOnDemand();

                    return *pConstructor.GetPtr();
                }

                const Traits* GetParent() const { return pParent.GetPtr(); }

                bool IsDynamic() const { return (Flags & 2) != 0; }
                bool IsClassTraits() const { return (Flags & 0x20) != 0; }
                bool IsInstanceTraits() const { return !IsClassTraits(); }

                BuiltinTraitsType GetTraitsType() const { return TraitsType; }

            private:
                unsigned char unknown028[0x48];
                __int64 Flags;
                BuiltinTraitsType TraitsType;
                unsigned char unknown07c[4];
                VM* pVM;
                SPtr<Class> pConstructor;
                SPtr<const Traits> pParent;
                unsigned char unknown098[0x30];
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (classes, bases)
                class Traits : public AS3::Traits
                {
                };

                // src: PDB 1.10.155 (class, base)
                class Thunk : public Traits
                {
                };

                // src: PDB 1.10.155 (class, base)
                class VTableInd : public Traits
                {
                };
            }

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (class, member ITraits, GetInstanceTraits)
                class Traits : public AS3::Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits.GetPtr(); }

                private:
                    SPtr<InstanceTraits::Traits> ITraits;
                };

                // src: PDB 1.10.155 (class, members ThunkTraits and VTableTraits, the accessors); the two members
                // between are gaps
                class Function : public Traits
                {
                public:
                    InstanceTraits::Thunk& GetThunkTraits() const { return *ThunkTraits.GetPtr(); }
                    InstanceTraits::VTableInd& GetVTableTraits() const { return *VTableTraits.GetPtr(); }

                private:
                    SPtr<InstanceTraits::Thunk> ThunkTraits;
                    unsigned char unknown0d8[0x10];
                    SPtr<InstanceTraits::VTableInd> VTableTraits;
                };

                namespace fl
                {
                    // src: PDB 1.10.155 (classes, base)
                    class Object : public Traits
                    {
                    };

                    // src: PDB 1.10.155 (class, base)
                    class Namespace : public Traits
                    {
                    };

                    // src: PDB 1.10.155 (class, base)
                    class Boolean : public Traits
                    {
                    };

                    // src: PDB 1.10.155 (class, base)
                    class Number : public Traits
                    {
                    };

                    // src: PDB 1.10.155 (class, base)
                    class int_ : public Traits
                    {
                    };

                    // src: PDB 1.10.155 (class, base)
                    class uint : public Traits
                    {
                    };

                    // src: PDB 1.10.155 (class, base)
                    class String : public Traits
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (class, the prototype of the class)
            class Class : public Object
            {
            public:
                Object& GetPrototype();
            };

            namespace Instances
            {
                // src: PDB 1.10.155 (class, member ScopeStack after the function base members)
                class Function : public Object
                {
                public:
                    unsigned char unknown040[0x8];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
                };
            }

            extern const TypeInfo DAT_142ebdf70;   // fl::TypeErrorTI (src: PDB 1.10.155)

            // src: PDB 1.10.155 (class, members pCurrent and pStack, Back, Pop)
            class VSBase
            {
            public:
                Value& Back() const { return *pCurrent; }
                void Pop() { --pCurrent; }

            protected:
                Value* pCurrent;
                Value* pStack;
            };

            // src: PDB 1.10.155 (constructor from a value stack)
            inline Value::Value(VSBase& vs)
                : Flags(vs.Back().Flags)
                , Bonus(vs.Back().Bonus)
                , value(vs.Back().value)
            {
                vs.Pop();
            }

            // src: PDB 1.10.155 (class, base); the members after the base are one gap
            class ValueStack : public VSBase
            {
                unsigned char unknown010[0x10];
            };

            // src: PDB 1.10.155 (class, members OpStack and PublicNamespace, GetValueTraits, the ErrorID enumeration and
            // the nested class Error with ID, Message and its constructor, ThrowTypeError, ThrowErrorInternal)
            class VM
            {
            public:
                enum ErrorID
                {
                    eConvertNullToObjectError = 1009
                };

                class Error
                {
                public:
                    Error(VM::ErrorID id, VM& vm);

                private:
                    VM::ErrorID ID;
                    ASString Message;
                };

                Traits& GetValueTraits(const Value& v) const;

                void ThrowTypeError(const Error& e) { ThrowErrorInternal(e, DAT_142ebdf70); }

                unsigned char unknown000[0x40];
                ValueStack OpStack;
                unsigned char unknown060[0x148];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                unsigned char unknown1b0[0x28];
                SPtr<ClassTraits::fl::Object> TraitsObject;
                SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
                SPtr<ClassTraits::Function> TraitsFunction;
                SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
                SPtr<ClassTraits::fl::Number> TraitsNumber;
                SPtr<ClassTraits::fl::int_> TraitsInt;
                SPtr<ClassTraits::fl::uint> TraitsUint;
                SPtr<ClassTraits::fl::String> TraitsString;
                unsigned char unknown218[0x58];
                SPtr<InstanceTraits::Traits> TraitsVoid;
                unsigned char unknown278[0x58];

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
            };

            // src: PDB 1.10.155 (enumeration, enumerator MN_QName)
            namespace Abc
            {
                enum MultinameKind
                {
                    MN_QName = 0
                };
            }

            // src: PDB 1.10.155 (class, members Kind, Obj and Name, the constructor from the machine, SetRTNameUnsafe,
            // ContainsNamespace)
            class Multiname
            {
            public:
                explicit Multiname(VM& vm)
                    : Kind(Abc::MN_QName)
                    , Obj(vm.PublicNamespace.GetPtr())
                    , Name()
                {
                }
                ~Multiname();

                void SetRTNameUnsafe(const Value& name);
                bool ContainsNamespace(const Instances::fl::Namespace& ns) const;

            private:
                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            // src: PDB 1.10.155 (class, the tagged slot pointer and slot index, This, the copy constructor from a
            // slot, the found test)
            class PropRef
            {
            public:
                PropRef() : pSI(0), SlotIndex(0) {}

                PropRef(const Value& thisVal, const SlotInfo* si, unsigned __int64 slot)
                    : pSI(si)
                    , SlotIndex(slot)
                    , This(thisVal)
                {
                }

                operator bool() const;

                bool IsFound() const
                {
                    return !This.IsUndefined() && (!IsAsValue() || GetAsValue() != 0) && (!IsAsObject() || GetAsObject() != 0);
                }

            private:
                bool IsAsValue() const { return (reinterpret_cast<unsigned __int64>(pSI) & 1) != 0; }
                bool IsAsObject() const { return (reinterpret_cast<unsigned __int64>(pSI) & 2) != 0; }
                Value* GetAsValue() const { return reinterpret_cast<Value*>(reinterpret_cast<unsigned __int64>(pValue) & ~1ull); }
                Object* GetAsObject() const { return reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(pObject) & ~2ull); }

                union
                {
                    const SlotInfo* pSI;
                    Value* pValue;
                    Object* pObject;
                };
                unsigned __int64 SlotIndex;
                Value This;
            };

            const SlotInfo* FindFixedSlot(VM& vm, const Traits& tr, const Multiname& mn, unsigned __int64& slot_index, Object* obj);
            // src: PC_PDB_2019 0x1420ae7f0 (function name, parameter name)
            // @f4-second-body 0x1420ae7f0
            // The traits that describe a value: the instance traits of its primitive class, those of the object class
            // for a null reference, the object's own traits, or the traits a traits value stands for
            Traits& VM::GetValueTraits(const Value& v) const
            {
                switch (v.GetKind())
                {
                case Value::kBoolean:
                    return TraitsBoolean->GetInstanceTraits();
                case Value::kInt:
                    return TraitsInt->GetInstanceTraits();
                case Value::kUInt:
                    return TraitsUint->GetInstanceTraits();
                case Value::kNumber:
                    return TraitsNumber->GetInstanceTraits();
                case Value::kString:
                    if (v.GetStringNode())
                        return TraitsString->GetInstanceTraits();

                    return TraitsObject->GetInstanceTraits();
                case Value::kNamespace:
                    return TraitsNamespace->GetInstanceTraits();
                case Value::kObject:
                case Value::kClass:
                case Value::kFunction:
                case Value::kThunkFunction:
                    if (v.IsNull())
                        return TraitsObject->GetInstanceTraits();

                    return v.GetObjectA()->GetTraits();
                case Value::kThunk:
                case Value::kThunkClosure:
                    return TraitsFunction->GetThunkTraits();
                case Value::kVTableInd:
                case Value::kVTableIndClosure:
                    return TraitsFunction->GetVTableTraits();
                case Value::kInstanceTraits:
                    return v.GetInstanceTraits();
                case Value::kClassTraits:
                    return v.GetClassTraits();
                default:
                    break;
                }

                return *TraitsVoid.GetPtr();
            }

            // src: PC_PDB_2019 0x1420b5fa0 (function name, parameter name)
            // @f4-second-body 0x1420b5fa0
            // The value is an XML object: an object value whose traits are the instance traits of the XML class
            bool IsXMLObject(const Value& v)
            {
                return v.IsObject() && v.GetObjectA() && v.GetObjectA()->GetTraits().GetTraitsType() == Traits_XML
                    && v.GetObjectA()->GetTraits().IsInstanceTraits();
            }
            void FindScopeProperty(PropRef& result, VM& vm, const unsigned __int64 start, const ArrayDH<Value, 2, ArrayDefaultPolicy>& scope, const Multiname& mn);

            // src: PC_PDB_2019 0x14209bef0 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            void FindPropertyWith(PropRef& result, VM& vm, const Value& scope, const Multiname& mn, FindPropAttr attr)
            {
                bool isObject = false;

                switch (scope.GetKind())
                {
                case Value::kObject:
                case Value::kClass:
                case Value::kFunction:
                    isObject = true;
                    break;
                default:
                    break;
                }
                Traits& tr = vm.GetValueTraits(scope);
                unsigned __int64 slot_index = 0;

                const SlotInfo* si = FindFixedSlot(vm, tr, mn, slot_index, isObject ? scope.GetObjectA() : 0);

                if (si)
                {
                    result = PropRef(scope, si, slot_index);
                    return;
                }

                if (!tr.IsGlobal() && !scope.GetWith())
                    return;

                if (isObject && tr.IsDynamic() && !(attr == FindCall && IsXMLObject(scope)))
                    result = scope.GetObjectA()->FindDynamicSlot(mn);

                if (result.IsFound())
                    return;

                if (attr == FindSet)
                    return;

                {
                    PropRef r;

                    for (const Traits* t = &tr; t; t = t->GetParent())
                    {
                        const_cast<Class&>(t->GetConstructor()).GetPrototype().FindProperty(r, mn, attr);

                        if (r.IsFound())
                        {
                            result = PropRef(scope, 0, 0);
                            break;
                        }
                    }
                }

                if (result.IsFound())
                    return;

                if (scope.IsFunction())
                {
                    const ArrayDH<Value, 2, ArrayDefaultPolicy>& ss = static_cast<Instances::Function*>(scope.GetObjectA())->ScopeStack;

                    for (unsigned __int64 i = ss.Size; i > 0; --i)
                    {
                        FindPropertyWith(result, vm, ss.Data[i - 1], mn, FindGet);

                        if (result)
                            break;
                    }
                }
            }

        }
    }
}
}   // namespace f4m_14209bef0
