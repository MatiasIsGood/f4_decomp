// src/f4staging/f4blk_142090000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <emmintrin.h>

// @f4 0x1420990c0
namespace f4m_1420990c0 {
// src: PC_PDB_2019 0x1420990c0 (function name, parameter names, the locals prop, _this and funct)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, member StatId, the constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int stat, const char*, unsigned int) : StatId(stat) {}

        unsigned int StatId;
    };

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

    template <class Picked>
    class Pickable;

    namespace SIMD
    {
        namespace SSE
        {
            // src: PDB 1.10.155 (class, Prefetch, PrefetchObj)
            class InstructionSet
            {
            public:
                // One cache line at the address plus the offset, brought into the second-level cache
                static void Prefetch(const void* where, int lineOffset)
                {
                    _mm_prefetch(static_cast<const char*>(where) + lineOffset, _MM_HINT_T1);
                }

                // Every 32-byte line of the object, the last one first (objects up to eight lines)
                template <class Item>
                static void PrefetchObj(const Item* object)
                {
                    switch ((sizeof(Item) - 1) / 32)
                    {
                    default:
                    case 7:
                        Prefetch(object, 7 * 32);
                    case 6:
                        Prefetch(object, 6 * 32);
                    case 5:
                        Prefetch(object, 5 * 32);
                    case 4:
                        Prefetch(object, 4 * 32);
                    case 3:
                        Prefetch(object, 3 * 32);
                    case 2:
                        Prefetch(object, 2 * 32);
                    case 1:
                        Prefetch(object, 1 * 32);
                    case 0:
                        Prefetch(object, 0);
                    }
                }
            };
        }

        // src: PDB 1.10.155 (the default instruction set)
        typedef SSE::InstructionSet IS;
    }

    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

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

        // src: PDB 1.10.155 (class, base)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
        };

        // src: PDB 1.10.155 (class, base, the destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VM;
            class Multiname;
            class VTable;
            struct TypeInfo;

            class VSBase;
            template <int Id>
            class RefCountCollector;

            class ASRefCountCollector;
            class STPtr;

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
                template <class Picked>
                friend class Scaleform::Pickable;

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
                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const;

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                unsigned int Decrement() const { return (--RefCount) & 0x3fffffu; }
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy)
            // the library defines it after the class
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
                    public:
                        unsigned char unknown028[0x40];
                    };
                }
            }

            // src: PDB 1.10.155 (class template, member pObject, the destructor, operator*, Release); a pointer with its
            // low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                Pointee& operator*() const { return *pObject; }

            private:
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

            public:
                Pointee* pObject;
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

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck, operator bool,
            // operator!)
            class CheckResult
            {
            public:
                CheckResult(bool succeeded) : Result(succeeded) {}
                CheckResult(const CheckResult& source) : Result(source.Result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}
                operator bool() const { return Result; }
                bool operator!() const { return !Result; }

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor,
            // the kind enumerators, GetKind, IsNull, IsString, IsUndefined, IsNullOrUndefined, IsObject, IsPrimitive,
            // IsRefCounted, IsWeakRef, AssignUnsafe, SetKind, SetWeakRef, AddRef, AddRefString, AddRefObject,
            // AddRefClosure, AddRefInternal, AddRefWeakRef, Release, ReleaseInternal, ReleaseWeakRef)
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

                __forceinline Value() : Flags(0), Bonus() {}

                __forceinline Value(const Value& source)
                    : Flags(source.Flags)
                    , Bonus(source.Bonus)
                    , value(source.value)
                {
                    source.AddRef();
                }
                explicit Value(Object* object);
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                // null: an object or string kind with no object or string behind it
                bool IsNull() const
                {
                    const KindType kind = GetKind();
                    return (IsObject(kind) || IsString(kind)) && value.VS._1.VObj == 0;
                }

                static bool IsString(const KindType kind) { return kind == kString; }

                static bool IsUndefined(const KindType kind) { return kind == kUndefined; }
                bool IsUndefined() const { return IsUndefined(GetKind()); }

                bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }

                // the object kinds: the kinds after the namespace and before the thunk closure
                static bool IsObject(const KindType kind) { return kind > kNamespace && kind < kThunkClosure; }

                // the primitive kinds: every kind before the thunk, and the string
                static bool IsPrimitive(const KindType kind) { return (kind < kThunk || kind == kString); }
                bool IsPrimitive() const { return IsPrimitive(GetKind()); }

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void AssignUnsafe(const Value& other);
                void AssignUnsafe(Object* v);

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors from nothing and
                // from an object)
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
                    VU(Object* object) { VS._1.VObj = object; }

                    double VNumber;
                    VStruct VS;
                };

                __forceinline void SetKind(KindType kind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(kind); }

                __forceinline void SetWeakRef(bool on) { Flags = (Flags & ~0x200) | (-static_cast<long>(on) & 0x200); }

                __forceinline void AddRefString() const { value.VS._1.VStr->AddRef(); }
                void AddRefObject() const;
                void AddRefClosure() const;
                void AddRefInternal() const;
                void ReleaseInternal();

                void AddRefWeakRef() const;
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

            // src: PDB 1.10.155 (class, the value target enumeration and its enumerators, GetSlotValueUnsafe)
            class SlotInfo
            {
            public:
                enum ValTarget
                {
                    valGet = 0,
                    valExecute = 1
                };

                CheckResult GetSlotValueUnsafe(VM&, Value&, const Value&, const VTable* = 0, ValTarget = valGet) const;
            };

            class AbsoluteIndex;

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                }
            }

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetVM); the virtual slots SetProperty to
            // ExecutePropertyUnsafe carry the shared map's names (PC_PDB_2019); the members after pTraits are one gap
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
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);

                const Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const;

            private:
                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // An object value, with a reference taken on the object (the library defines it in its .cpp)
            Value::Value(Object* object)
                : Flags(kObject)
                , value(object)
            {
                if (object)
                    object->AddRef();
            }

            // The object a value holds, with a reference taken
            // src: PC_PDB_2019 0x14207db20 (function name)
            inline void Value::AddRefObject() const
            {
                if (value.VS._1.VObj)
                    value.VS._1.VObj->AddRef();
            }

            // The object of a closure value, with a reference taken
            // src: PC_PDB_2019 0x14207dac0 (function name)
            inline void Value::AddRefClosure() const
            {
                if (value.VS._2.VObj)
                    value.VS._2.VObj->AddRef();
            }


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

            // src: PDB 1.10.155 (class, members pSI / pValue / pObject, SlotIndex and This, the default constructor,
            // operator bool, IsFound, IsAsValue, IsAsObject, GetAsValue, GetAsObject, GetSlotValueUnsafe); a pointer with the
            // low bit set is a value, with the next bit set an object
            class PropRef
            {
            public:
                PropRef() : pSI(0), SlotIndex(0) {}

                operator bool() const { return IsFound(); }

                bool IsFound() const
                {
                    return !(This.IsUndefined() || (IsAsValue() && GetAsValue() == 0) || (IsAsObject() && GetAsObject() == 0));
                }

                bool IsAsValue() const { return (reinterpret_cast<UPInt>(pValue) & kValueTag) != 0; }
                bool IsAsObject() const { return (reinterpret_cast<UPInt>(pValue) & kObjectTag) != 0; }

                Value* GetAsValue() const { return reinterpret_cast<Value*>(reinterpret_cast<UPInt>(pValue) & ~kValueTag); }
                Object* GetAsObject() const { return reinterpret_cast<Object*>(reinterpret_cast<UPInt>(pValue) & ~kObjectTag); }

                CheckResult GetSlotValueUnsafe(VM& vm, Value& value, SlotInfo::ValTarget vtt = SlotInfo::valGet) const;

            private:
                enum
                {
                    kSlotTag = 0,
                    kValueTag = 1U,
                    kObjectTag = 2U
                };

                union
                {
                    const SlotInfo* pSI;
                    Value* pValue;
                    Object* pObject;
                };

                UPInt SlotIndex;
                Value This;
            };

            // src: PDB 1.10.155 (class, members pCurrent and pStack)
            class VSBase
            {
            protected:
                Value* pCurrent;
                Value* pStack;
            };

            // src: PDB 1.10.155 (class, base); the members after the base are one gap
            class ValueStack : public VSBase
            {
                unsigned char unknown010[0x10];
            };

            // src: PDB 1.10.155 (class, base, members Flags and pVM, GetVM, IsDynamic); the members before Flags, between
            // them and after pVM are one gap each; the dynamic flag is 2 (a literal, the PDB lacks the enumerator)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                bool IsDynamic() const { return (Flags & 2) != 0; }

            private:
                unsigned char unknown028[0x48];
                mutable SPInt Flags;
                unsigned char unknown078[0x8];
                VM* pVM;
                unsigned char unknown088[0x40];
            };

            // The object's machine, through its traits (the library defines it in its header after the traits class)
            inline VM& Object::GetVM() const
            {
                return GetTraits().GetVM();
            }

            // src: PDB 1.10.155 (enumeration and enumerators)
            enum FindPropAttr
            {
                FindGet = 0,
                FindSet = 1,
                FindCall = 2
            };

            void FindObjProperty(PropRef&, VM&, const Value&, const Multiname&, FindPropAttr = FindGet);

            extern const TypeInfo DAT_142ebdb48;   // fl::ReferenceErrorTI (src: PDB 1.10.155)
            extern const TypeInfo DAT_142ebdf70;   // fl::TypeErrorTI (src: PDB 1.10.155)

            // src: PDB 1.10.155 (class, members OpStack and HandleException, the ErrorID enumeration and its enumerators,
            // the nested class Error with ID, Message and its constructor, IsException, ThrowReferenceError,
            // ThrowTypeError, GetValueTraits, ExecuteUnsafe, ThrowErrorInternal, ExecuteInternalUnsafe); the
            // members between are gaps
            class VM
            {
            public:
                enum ErrorID
                {
                    eCallOfNonFunctionError = 1006,
                    ePropertyNotFoundError = 1069
                };

                class Error
                {
                public:
                    Error(VM::ErrorID, VM&);

                private:
                    VM::ErrorID ID;
                    ASString Message;
                };

                bool IsException() const { return HandleException; }

                void ThrowReferenceError(const Error& e);
                void ThrowTypeError(const Error& error);

                Traits& GetValueTraits(const Value&) const;

                // the result returned through the argument (the library forces it inline)
                __forceinline void ExecuteUnsafe(const Value& callee, const Value& receiver, Value& returned, unsigned count,
                    const Value* values)
                {
                    ExecuteInternalUnsafe(callee, receiver, returned, count, values);
                }

                unsigned char unknown000[0x40];
                ValueStack OpStack;
                unsigned char unknown060[0x48];
                bool HandleException;
                unsigned char unknown0a9[0x227];

            private:
                void ThrowErrorInternal(const Error&, const TypeInfo&);
                void ExecuteInternalUnsafe(const Value&, const Value&, Value&, unsigned int, const Value*, bool = false);
            };

            // src: PC_PDB_2019 0x142081400 (function name, parameter name)
            // @f4-second-body 0x142081400
            // written after the Scaleform GFx 4.3 source
            // The other value copied into this one, which holds nothing yet, with a reference taken
            void Value::AssignUnsafe(const Value& other)
            {
                if (&other != this)
                {
                    SIMD::IS::PrefetchObj(&other);
                    memcpy(this, &other, sizeof(Value));
                    AddRef();
                }
            }

            // src: PC_PDB_2019 0x142081560 (function name, parameter name)
            // @f4-second-body 0x142081560
            // written after the Scaleform GFx 4.3 source
            // The object taken as this value's object, with a reference taken (the value holds nothing yet)
            void Value::AssignUnsafe(Object* v)
            {
                SetKind(kObject);
                value = v;
                if (v)
                    v->AddRef();
            }

            // src: PC_PDB_2019 0x1420ac830 (function name, parameter names)
            // @f4-second-body 0x1420ac830
            // written after the Scaleform GFx 4.3 source
            // The value of the property found: the slot asked, or the value or the object the reference holds copied
            CheckResult PropRef::GetSlotValueUnsafe(VM& vm, Value& value, SlotInfo::ValTarget vtt) const
            {
                bool succeeded = true;

                switch (reinterpret_cast<UPInt>(pValue) & 3U)
                {
                case kSlotTag:
                    succeeded = pSI->GetSlotValueUnsafe(vm, value, This, 0, vtt);
                    break;
                case kValueTag:
                    value.AssignUnsafe(*GetAsValue());
                    break;
                case kObjectTag:
                    value.AssignUnsafe(GetAsObject());
                    break;
                default:
                    break;
                }

                return succeeded;
            }

            // src: PC_PDB_2019 0x1420d87d0 (function name, parameter name)
            // @f4-second-body 0x1420d87d0
            // A reference error thrown
            void VM::ThrowReferenceError(const Error& e)
            {
                ThrowErrorInternal(e, DAT_142ebdb48);
            }

            // src: PDB 1.10.155 (function name)
            // @f4-second-body 0x1420d8800
            // A type error thrown
            void VM::ThrowTypeError(const Error& error)
            {
                ThrowErrorInternal(error, DAT_142ebdf70);
            }

            // src: PC_PDB_2019 0x1420990c0 (function name, parameter names, the locals prop, _this and funct)
            // written after the Scaleform GFx 4.3 source
            // A property of this object called: looked up for a call, then called with this object as this and the
            // result returned through the argument; a type error for a null or undefined property and for a missing
            // property of a dynamic object or a primitive, else a reference error. False when the property's value
            // cannot be read or the call raised an exception.
            CheckResult Object::ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv)
            {
                PropRef prop;
                const Value _this(this);
                VM& machine = GetVM();

                FindObjProperty(prop, machine, _this, prop_name, FindCall);

                if (prop)
                {
                    Value funct;

                    if (prop.GetSlotValueUnsafe(machine, funct, SlotInfo::valExecute))
                    {
                        // a null or undefined property cannot be called
                        if (funct.IsNullOrUndefined())
                            machine.ThrowTypeError(VM::Error(VM::eCallOfNonFunctionError, machine));
                        else
                            machine.ExecuteUnsafe(funct, _this, result, argc, argv);
                    }
                    else
                        // the property's value could not be read
                        return false;
                }
                else
                {
                    // no such property: a type error on a dynamic object or a primitive, else a reference error
                    if (machine.GetValueTraits(_this).IsDynamic() || _this.IsPrimitive())
                    {
                        machine.ThrowTypeError(VM::Error(VM::eCallOfNonFunctionError, machine));
                    }
                    else
                    {
                        machine.ThrowReferenceError(VM::Error(VM::ePropertyNotFoundError, machine));
                    }
                }

                return !machine.IsException();
            }
        }
    }
}
}   // namespace f4m_1420990c0

// @f4 0x1420994a0
namespace f4m_1420994a0 {
// src: PC_PDB_2019 0x1420994a0 (Scaleform/GFx/AS3/AS3_All.cpp)
// VM::ExecuteThunkUnsafe: checks the argument count against the thunk's limits (ArgumentError 1063 when it is out of
// range), calls the native method and, when asked, moves the result onto the operand stack.

namespace Scaleform {
namespace GFx {

// src: Scaleform SDK (ASStringNode, reduced)
class ASStringNode
{
public:
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;          // 00
    void* pManager;             // 08
    ASStringNode* pNextAlloc;   // 10
    unsigned int RefCount;      // 18
};

// src: Scaleform SDK (ASString, reduced)
class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct TypeInfo;

extern const TypeInfo DAT_142ebc770;   // the AS3 ArgumentError class

class VM;

// src: Scaleform SDK (AS3::Value, reduced)
class Value
{
public:
    enum PickValue
    {
        kPickValue
    };

    // Takes the value over and leaves the source undefined.
    Value(Value& other, PickValue) : Flags(other.Flags), Bonus(other.Bonus)
    {
        value._1 = other.value._1;
        value._2 = other.value._2;
        other.Flags = 0;
    }

    unsigned int Flags;   // 00
    void* Bonus;          // 08
    struct
    {
        void* _1;
        void* _2;
    } value;              // 10
};

// src: Scaleform SDK (AS3::ValueStack, reduced)
class ValueStack
{
public:
    void PickPushBack(Value& v)
    {
        ++pCurrent;
        new (pCurrent) Value(v, Value::kPickValue);
    }

    Value* pCurrent;   // 00
};

// src: Scaleform SDK (AS3::ThunkInfo)
struct ThunkInfo
{
    typedef void (*TThunkFunc)(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc,
                               const Value* argv);

    unsigned GetMinArgNum() const { return (unsigned)MinArgNum; }
    unsigned GetMaxArgNum() const { return (unsigned)MaxArgNum; }
    bool IsVarArg() const { return VarArg != 0; }

    TThunkFunc Method;                     // 00
    const TypeInfo** ArgType;              // 08
    const char* Name;                      // 10
    const char* NamespaceName;             // 18
    unsigned __int64 NamespaceType : 3;    // 20
    unsigned __int64 CodeType : 3;
    unsigned __int64 MinArgNum : 3;
    unsigned __int64 MaxArgNum : 12;
    unsigned __int64 VarArg : 1;
};

// src: PC_PDB_2019 (AS3::VM, the members used here)
class VM
{
public:
    enum ErrorID
    {
        eWrongArgumentCountError = 1063
    };

    // src: Scaleform SDK (VM::Error)
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int ID;              // 00
        ASString Message;    // 08
    };

    virtual ~VM();

    void ExecuteThunkUnsafe(const ThunkInfo& thunk, const Value& _this, Value& result, unsigned argc,
                            const Value* argv, bool result_on_stack);

    bool IsException() const { return HandleException; }

private:
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
    void ThrowArgumentError(const Error& e) { ThrowErrorInternal(e, DAT_142ebc770); }

    bool Initialized;        // 08
    bool InDestructor;       // 09
    bool LoadingAbcFile;     // 0a
    void* StringManagerRef;  // 10
    void* GC;                // 18
    void* UI;                // 20
    int InInitializer;       // 28
    void* MHeap;             // 30
    void* XMLSupport_;       // 38
    ValueStack OpStack;      // 40
    char unk48[0xa8 - 0x48];
    bool HandleException;    // a8
};

void VM::ExecuteThunkUnsafe(const ThunkInfo& thunk, const Value& _this, Value& result, unsigned argc,
                            const Value* argv, bool result_on_stack)
{
    if (argc < thunk.GetMinArgNum() || (!thunk.IsVarArg() && argc > thunk.GetMaxArgNum()))
        return ThrowArgumentError(Error(eWrongArgumentCountError, *this));

    (*thunk.Method)(thunk, *this, _this, result, argc, argv);

    if (result_on_stack && !IsException())
        OpStack.PickPushBack(result);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420994a0

// @f4 0x1420995d0
namespace f4m_1420995d0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on AddFrame (GFx/AS3/AS3_VM.h:1743), CallFrame (GFx/AS3/AS3_VM.h:3010).
// src: PC_PDB_2019 0x1420995d0
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform { typedef double  Double; }
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
enum StatBasicValues {
  StatGroup_Default              = 0,
  StatGroup_Core                 = 16,
  Stat_Mem                       = StatGroup_Default + 1,
  Stat_Default_Mem               = Stat_Mem + 1,
  StatHeap_Start                 =  StatGroup_Core,
  Stat_MaxId         = 64 << 6,
  Stat_EntryCount    = 512,
  HeapId_Default     = 1
};
enum StatGroup {
  StatGroup_Renderer             = 1 << 6,
  StatGroup_RenderGen            = 2 << 6,
  StatGroup_GFxFontCache         = 3 << 6,
  StatGroup_GFxMovieData         = 4 << 6,
  StatGroup_GFxMovieView         = 5 << 6,
  StatGroup_GFxRenderCache       = 6 << 6,
  StatGroup_GFxPlayer            = 7 << 6,
  StatGroup_GFxIME               = 8 << 6,
  StatGroup_GFxAmp               = 9 << 6,
  Stat_Image_Mem = Stat_Default_Mem + 1,
  Stat_String_Mem,
  Stat_Debug_Mem,
    Stat_DebugHUD_Mem,
    Stat_DebugTracker_Mem,
    Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T> struct ListNode { };
}
namespace Scaleform {
class SysAllocBase { };
class SysAllocPaged : public SysAllocBase { };
}
namespace Scaleform { struct AllocInfo { }; }
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap> {
public:
  struct HeapDesc { };
  struct LimitHandler { };
protected:
  virtual ~MemoryHeap() ;
public:
  virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
  virtual void DestroyArena(UPInt arena) = 0;
  virtual bool ArenaIsEmpty(UPInt arena) = 0;
  virtual MemoryHeap* CreateHeap(const char* name,
                  const HeapDesc& desc) = 0;
  virtual void    SetLimitHandler(LimitHandler* handler) = 0;
  virtual void    SetLimit(UPInt newLimit) = 0;
  virtual void    AddRef() = 0;
  virtual void    Release() = 0;
  virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
  virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
  virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
  virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory {
public:
  static MemoryHeap *DAT_146577eb0;
  static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
};
struct MemAddressStub { };
template<int Stat> class NewOverrideBase {
public:
       void operator delete(void *p) { Scaleform::Memory::Free(p); }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem> class AllocatorBaseLH { };
template<int SID = Stat_Default_Mem> class AllocatorBaseDH { };
template<int SID = Stat_Default_Mem> class AllocatorBaseGH { };
template<class T> class ConstructorPOD { };
template<class T> class ConstructorMov {
public:
  static void Construct(void* p, const T& source) { ::new(p) T(source); }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy { };
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase {
  typedef T                                           ValueType;
  ValueType*  Data;
  UPInt       Size;
  SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy> { };
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy> { const MemoryHeap* pHeap; };
template<class ArrayData> class ArrayBase {
public:
  typedef typename ArrayData::ValueType       ValueType;
  UPInt   GetSize()       const       { return Data.Size;  }
  bool    IsEmpty()       const       ;
  void    Resize(UPInt newSize)       ;
  const ValueType& operator [] (UPInt index) const { return Data.Data[index]; }
protected:
  ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> > { };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> > { };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > { };
}
namespace Scaleform {
template<typename T> class ConstructorPagedMovCC : public ConstructorMov<T> { };
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator> class ArrayPagedBase : public Allocator {
public:
  enum PageConsts {
    PageShift = PageSh,
    PageSize  = 1 << PageShift,
    PageMask  = PageSize - 1
  };
  typedef T                                                   ValueType;
  void PushBack(const T& val) {
    Allocator::Construct(acquireDataPtr(), val);
    ++Size;
  }
  UPInt GetSize() const { return Size; }
private:
  void allocatePage(UPInt nb);
  inline T* acquireDataPtr() {
    UPInt np = Size >> PageShift;
    if(np >= NumPages) { allocatePage(np); }
    return Pages[np] + (Size & PageMask);
  }
  UPInt Size;
  UPInt NumPages;
  UPInt MaxPages;
  T**   Pages;
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem> class ArrayPagedCC :
  public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> > {
private:
  ValueType DefaultValue;
};
}
namespace Scaleform {
class String {
protected:
  struct DataDesc { };
  union { DataDesc* pData; };
};
class StringDataPtr {
protected:
  const char* pStr;
  UPInt       Size;
};
}
namespace Scaleform {
template<class C> class FixedSizeHash { };
template<class C, class HashF> class HashsetEntry { };
template<class C, class HashF = FixedSizeHash<C>,
     class AltHashF = HashF,
     class Allocator = AllocatorGH<C>,
     class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase { };
template<class C, class HashF = FixedSizeHash<C>,
     class AltHashF = HashF,
     class Allocator = AllocatorGH<C>,
     class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> { };
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> > { };
template<class C, class U, class HashF> struct HashNode {
  struct NodeHashF { };
  struct NodeAltHashF { };
};
template<class C, class HashF> class HashsetNodeEntry { };
template<class C, class HashF> class HashsetCachedNodeEntry { };
template<class C, class U,
     class HashF = FixedSizeHash<C>,
     class Allocator = AllocatorGH<C>,
     class HashNode = Scaleform::HashNode<C,U,HashF>,
     class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
     class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
       typename HashNode::NodeAltHashF, Allocator,
       Entry> >
class Hash { };
template<class C, class U,
     class HashF = FixedSizeHash<C>,
     int SID = Stat_Default_Mem,
     class HashNode = Scaleform::HashNode<C,U,HashF>,
     class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
  : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry> { };
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem> class HashUncachedLH
  : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
          HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> > { };
}
namespace Scaleform {
class RefCountImplCore {
protected:
  int    RefCount;
public:
   virtual ~RefCountImplCore();
};
class RefCountNTSImplCore { };
class RefCountImpl : public RefCountImplCore { };
class RefCountNTSImpl : public RefCountNTSImplCore { };
class RefCountWeakSupportImpl : public RefCountNTSImpl { };
template<class Base, int StatType> class RefCountBaseStatImpl : public Base { };
template<class C, int Stat> class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat> { };
enum PickType { PickValue };
template <typename T> class Pickable {
public:
  T* operator->() const;
};
template<class C> class Ptr {
protected:
  C   *pObject;
public:
  inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView {
  StatMV_Default = StatGroup_GFxMovieView,
  StatMV_Mem,
   StatMV_MovieClip_Mem,
   StatMV_ActionScript_Mem,
     StatMV_ASString_Mem,
   StatMV_Text_Mem,
   StatMV_XML_Mem,
   StatMV_Other_Mem,
   StatMV_VM,
    StatMV_VM_VM_Mem,
    StatMV_VM_CallFrame_Mem,
    StatMV_VM_VTable_Mem,
    StatMV_VM_SlotInfo_Mem,
      StatMV_VM_SlotInfoHash_Mem,
    StatMV_VM_CTraits_Mem,
    StatMV_VM_Class_Mem,
    StatMV_VM_ITraits_Mem,
    StatMV_VM_Instance_Mem,
    StatMV_VM_AbcFile_Mem,
    StatMV_VM_AbcConstPool_Mem,
    StatMV_VM_VMAbcFile_Mem,
    StatMV_VM_Tracer_Mem,
  StatMV_Tks,
   StatMV_Advance_Tks,
    StatMV_Action_Tks,
     StatMV_Seek_Tks,
    StatMV_Timeline_Tks,
    StatMV_Input_Tks,
      StatMV_Mouse_Tks,
   StatMV_ScriptCommunication_Tks,
    StatMV_GetVariable_Tks,
    StatMV_SetVariable_Tks,
    StatMV_Invoke_Tks,
     StatMV_InvokeAction_Tks,
   StatMV_Display_Tks,
    StatMV_FontThrash_Tks,
    StatMV_GradientGen_Tks,
    StatMV_FontMiss_Tks,
  StatMV_Counters,
   StatMV_Invoke_Cnt,
   StatMV_MCAdvance_Cnt,
   StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode {
  const char*         pData;
  ASStringManager*    pManager;
  union { ASStringNode*   pLower; };
  UInt32              RefCount;
  void    AddRef();
  void    Release() {
    if (--RefCount == 0)
      ReleaseNode();
  }
  void    ReleaseNode();
};
struct ASStringNodeHolder { ASStringNode*  pNode; };
class ASConstString : protected ASStringNodeHolder { };
class ASString : public ASConstString {
public:
  ~ASString() { pNode->Release(); }
};
template<class Builtin_Type, unsigned Builtin_Count> class ASStringBuiltinManagerT {
public:
  ASString        CreateConstString(const char *pstr) const       ;
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType {
  AS3Builtin_empty_,
  AS3Builtin_undefined,
  AS3Builtin_null,
  AS3Builtin_void,
  AS3Builtin_true,
  AS3Builtin_false,
  AS3Builtin_boolean,
  AS3Builtin_number,
  AS3Builtin_string,
  AS3Builtin_function,
  AS3Builtin_object,
  AS3Builtin_xml,
  AS3Builtin_unknown,
  AS3Builtin_hitArea,
  AS3Builtin_comma,
  AS3Builtin_zero,
  AS3Builtin_NaN,
  AS3Builtin_Infinity,
  AS3Builtin_minusInfinity_,
  AS3Builtin_objPrefix,
  AS3Builtin_squareBracketClose,
  AS3Builtin_namespace,
  AS3Builtin_global,
  AS3Builtin_length,
  AS3Builtin_toString,
  AS3Builtin_valueOf,
  AS3Builtin_Class,
  AS3Builtin_Date,
  AS3Builtin_activate,
  AS3Builtin_added,
  AS3Builtin_addedToStage,
  AS3Builtin_removed,
  AS3Builtin_removedFromStage,
  AS3Builtin_deactivate,
  AS3Builtin_enterFrame,
  AS3Builtin_frameConstructed,
  AS3Builtin_exitFrame,
  AS3Builtin_timer,
  AS3Builtin_timerComplete,
  AS3Builtin_complete,
  AS3Builtin_progress,
  AS3Builtin_socketData,
  AS3Builtin_open,
  AS3Builtin_init,
  AS3Builtin_render,
	AS3Builtin_resize,
  AS3Builtin_mouseCursorChange,
  AS3Builtin_click,
  AS3Builtin_doubleClick,
  AS3Builtin_mouseDown,
  AS3Builtin_mouseMove,
  AS3Builtin_mouseOut,
  AS3Builtin_mouseOver,
  AS3Builtin_mouseUp,
  AS3Builtin_mouseWheel,
  AS3Builtin_rollOut,
  AS3Builtin_rollOver,
  AS3Builtin_keyDown,
  AS3Builtin_keyUp,
  AS3Builtin_gamePadAnalogChange,
  AS3Builtin_update,
	AS3Builtin_status,
  AS3Builtin_textInput,
  AS3Builtin_change,
  AS3Builtin_scroll,
  AS3BuiltinConst_Count_
};
class StringManager
  : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_> { };
}}}
namespace Scaleform { enum { Mem_Stat = GFx::StatMV_VM }; }
namespace Scaleform { namespace GFx { namespace AS3 {
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T> class SPtr {
public:
  friend class Value;
  typedef T       ObjType;
  typedef SPtr<T> SelfType;
public:
  SPtr(ObjType* v = 0)
    : pObject(v) { AddRef(); }
public:
  SelfType& operator =(const SelfType& other) { return Set(other); }
  SelfType& operator =(ObjType* p) { return SetPtr(p); }
public:
  SelfType& SetPtr(ObjType* p) {
    if (p != pObject) {
      if (p)
        p->AddRef();
      Release();
      pObject = p;
    }
    return *this;
  }
  SelfType& Set(const SelfType& other) {
    if (&other != this) {
      other.AddRef();
      Release();
      pObject = other.pObject;
    }
    return *this;
  }
public:
  operator ObjType*() const { return pObject; }
private:
  void AddRef() const {
    if (pObject)
      pObject->AddRef();
  }
  void Release() {
    if (pObject) {
      if ((Scaleform::UPInt)pObject & 1)
        pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
      else { pObject->Release(); }
    }
  }
private:
  mutable ObjType* pObject;
};
namespace ClassTraits { class Traits; }
struct TypeInfo { };
struct ClassInfo { };
namespace Abc {
  enum NamespaceKind {
    NS_Undefined = -1,
    NS_Public,
    NS_Protected,
    NS_StaticProtected,
    NS_Private,
    NS_Explicit,
    NS_PackageInternal
  };
  typedef SInt32 SInd;
  class MiInd {
  public:
    explicit MiInd(SInd ind = -1) : Ind(ind) {}
  public:
    SInd Get() const { return Ind; }
  private:
    SInd    Ind;
  };
  class MbiInd {
  public:
    explicit MbiInd(SInd ind = -1) : Ind(ind) {}
  public:
    SInd Get() const { return Ind; }
  private:
    SInd    Ind;
  };
}
}}}
namespace Scaleform { namespace SIMD {
namespace SSE {
class InstructionSet {
public:
  static void Prefetch(const void * p, int offset) { return _mm_prefetch( (const char*)p + offset, 2 ); }
  template<class T> static void PrefetchObj( const T * obj ) {
    static const int cacheLineSize = 32;
    switch((sizeof(T)-1)/cacheLineSize) {
      default:
      case 7: Prefetch(obj, 7*cacheLineSize);
      case 6: Prefetch(obj, 6*cacheLineSize);
      case 5: Prefetch(obj, 5*cacheLineSize);
      case 4: Prefetch(obj, 4*cacheLineSize);
      case 3: Prefetch(obj, 3*cacheLineSize);
      case 2: Prefetch(obj, 2*cacheLineSize);
      case 1: Prefetch(obj, 1*cacheLineSize);
      case 0: Prefetch(obj, 0*cacheLineSize);
    }
  }
};
}
typedef SSE::InstructionSet IS;
}}
namespace Scaleform { namespace GFx { namespace AS3 {
class Traits;
class WeakProxy;
namespace Instances {
  class Function;
  class ThunkFunction;
}
namespace Instances {
  namespace fl {
    class GlobalObject;
    class Namespace;
  }
}
namespace InstanceTraits { class Traits; }
struct ThunkInfo {
  typedef void (*TThunkFunc)(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
  TThunkFunc Method;
  const TypeInfo** ArgType;
  const char* Name;
  const char* NamespaceName;
  UPInt   NsKind:4;
  UPInt   CodeType_:2;
  UPInt   MinArgNum_:3;
  UPInt   MaxArgNum_:12;
  UPInt   Ellipsis_:1;
  UPInt GetMinArgNum() const { return MinArgNum_; }
  UPInt GetMaxArgNum() const { return MaxArgNum_; }
  bool HasEllipsis() const { return Ellipsis_ != 0; }
};
class Value {
public:
  enum KindType {
    kUndefined = 0,
    kBoolean,
    kInt,
    kUInt,
    kNumber,
    kThunk,
    kMethodInd,
    kVTableInd,
    kInstanceTraits,
    kClassTraits,
    kString,
    kNamespace,
    kObject,
    kClass,
    kFunction,
    kThunkFunction,
    kThunkClosure,
    kVTableIndClosure,
  };
public:
  inline Value(const Value& other)
  : Flags(other.Flags)
  , Bonus(other.Bonus)
  , value(other.value) { other.AddRef(); }
  inline Value() : Flags(kUndefined) { }
  inline Value(SInt32 v, const Traits& tr, KindType k)
  : Flags(k)
  , value(v, tr) { }
  Value(const ASString& v);
  explicit Value(Object* v);
  inline Value(Object* p, SInt32 ind, bool super);
  ~Value() { Release(); }
public:
  inline Value(Value& other, PickType)
    : Flags(other.Flags)
    , Bonus(other.Bonus)
    , value(other.value) { other.SetFlags(0); }
  template <typename OT> Value(Pickable<OT> v) ;
public:
  inline void SetWeakRef(bool v = true) {
    Flags = (Flags & ~weakRefMask) | (-static_cast<SInt32>(v) & weakRefMask);
  }
public:
  Object* GetObjectA() const;
  const ThunkInfo& AsThunk() const { return value; }
  inline const Traits& GetTraits() const {
    return value.GetTraits();
  }
public:
  static const Value& GetUndefined();
public:
  bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
  enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
  inline KindType GetKind() const {
    return static_cast<KindType>(Flags & kindMask);
  }
  Abc::MiInd GetMethodInfoInd() const { return Abc::MiInd(static_cast<SInt32>(value)); }
  SInt32 GetVTableInd() const { return value; }
public:
  bool IsNullOrUndefined() const ;
  bool IsObject() const ;
  static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
  bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
  inline void AddRefString() const {
    value.VS._1.VStr->AddRef();
  }
  void AddRefObject() const;
  void AddRefClosure() const;
  void AddRefInternal() const;
  void ReleaseInternal();
  void AddRefWeakRef() const;
  void ReleaseWeakRef();
  inline void AddRef() const {
    if (IsRefCounted()) {
      if (IsWeakRef())
        AddRefWeakRef();
      else
        AddRefInternal();
    }
  }
  inline void Release() {
    if (IsRefCounted()) {
      if (IsWeakRef())
        ReleaseWeakRef();
      else
        ReleaseInternal();
    }
  }
private:
  void SetFlags(UInt32 flags) { Flags = flags; }
  inline void SetKind(KindType v) {
    Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
  }
private:
  union Extra {
    Extra() : pWeakProxy(0) {}
    WeakProxy* pWeakProxy;
  };
  union V1U {
    bool VBool;
    SInt32 VInt;
    UInt32 VUInt;
    ASStringNode* VStr;
    Object* VObj;
    Class* VClass;
    Instances::Function* VFunct;
    const ThunkInfo* VThunk;
    Instances::fl::Namespace* VNs;
  };
  union V2U {
    Object* VObj;
    const Traits* pTraits;
  };
  struct VStruct {
    V1U _1;
    V2U _2;
  };
  union VU {
  public:
    VU() {}
    VU(SInt32 v, const Traits& tr) {
      VS._2.pTraits = &tr;
      VS._1.VInt = v;
    }
  public:
    operator SInt32() const { return VS._1.VInt; }
    operator const ThunkInfo&() const { return *VS._1.VThunk; }
    const Traits& GetTraits() const { return *VS._2.pTraits; }
  public:
    VStruct VS;
  };
private:
  UInt32  Flags;
  Extra   Bonus;
  VU      value;
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class AbsoluteIndex {
public:
  explicit AbsoluteIndex(SPInt ind)
  : Index(ind) { }
public:
  UInt32 Get() const { return static_cast<UInt32>(Index); }
protected:
  SPInt Index;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem> class RefCountBaseGC : public NewOverrideBase<Stat> {
  friend class Value;
  template <typename T> friend class SPtr;
public:
  typedef class RefCountCollector<Stat> Collector;
  typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
  enum {
    Flag_InRootList     = 0x80000000u,
    Mask_State          = 0x7,
    Shift_State         = 28,
    Flag_DeleteLast     = 0x8000000,
    Flag_HasWeakRef     = 0x4000000,
    Flag_HasFinalize    = 0x2000000,
    Flag_InList         = 0x1000000,
    Flag_DelayedRelease = 0x0800000,
    Flag_ToBeFinalized  = 0x0400000,
    Mask_RefCount       = 0x03FFFFF
  };
  enum States {
    State_InUse     = 0,
    State_InCycle   = 1,
    State_Garbage   = 2,
    State_Root      = 3,
    State_Removed   = 4,
    State_TempInUse = 5
  };
  union { mutable Collector*            _pRCC; };
  union { };
  union { mutable const RefCountBaseGC* pPrev; };
  mutable UInt32                    RefCount;
  void Increment() const;
  unsigned Decrement() const
  {;
    return ((--RefCount) & Mask_RefCount);
  }
private:
  virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
  bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
  void SetState(States c) const;
  void ReleaseInternal() const;
protected:
  virtual ~RefCountBaseGC();
  virtual void Finalize_GC() ;
private:
  void AddRef() const {
    Increment();
    SetState(State_InUse);
    RefCount &= ~Flag_ToBeFinalized;
  }
private:
  void Release() const;
};
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:578 (the debug parameters and SF_ASSERT of the library text are removed: shipping build)
template <int Stat> inline
void RefCountBaseGC<Stat>::Release() const {
  if (IsRefCntZero())
    return;
  Decrement();
  ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class WeakProxy : public NewOverrideBase<Mem_Stat> {
public:
  void AddRef() const;
  void Release() const {
    if (--RefCount == 0)
      delete this;
  }
private:
  mutable int      RefCount;
};
class GASRefCountBase : public GASRefCountBaseType { };
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
class NamespaceInfo {
private:
  NamespaceKind   Kind;
  StringDataPtr   NameURI;
};
class NamespaceSetInfo { };
enum MultinameKindBits {
  MN_NS_Mask      = 0x03,
  MN_NS_Qualified = 0x00,
  MN_NS_Runtime   = 0x01,
  MN_NS_Multi     = 0x02,
  MN_NameLate     = 0x04,
  MN_Attr         = 0x08
};
class Multiname { };
class StringView { };
class ConstPool : public NewOverrideBase<StatMV_VM_AbcConstPool_Mem> {
public:
  typedef ArrayLH_POD<SInt32, StatMV_VM_AbcConstPool_Mem> IntType;
  typedef ArrayLH_POD<UInt32, StatMV_VM_AbcConstPool_Mem> UIntType;
  typedef ArrayLH<Multiname, StatMV_VM_AbcConstPool_Mem> MultinamesType;
  typedef ArrayLH<StringView, StatMV_VM_AbcConstPool_Mem> StringsType;
  typedef ArrayLH<NamespaceInfo, StatMV_VM_AbcConstPool_Mem> NamespaceType;
  typedef ArrayLH_POD<NamespaceSetInfo, StatMV_VM_AbcConstPool_Mem> NamespaceSetType;
private:
  UInt32              DoubleCount;
  const UInt8*        Doubles;
  IntType             ConstInt;
  UIntType            ConstUInt;
  StringsType         ConstStr;
  NamespaceType       ConstNamespace;
  NamespaceSetType    const_ns_set;
  MultinamesType      const_multiname;
  const NamespaceInfo any_namespace;
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3 {
  class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
  typedef ArrayLH_POD<UPInt, StatMV_VM_AbcFile_Mem>  TOpCode;
typedef const TOpCode::ValueType*   TOpCodeVTP;
class ValueDetail { };
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem> {
public:
  bool NeedArguments() const;
  bool NeedRest() const;
  bool HasOptionalParams() const;
  UPInt GetOptionalParamCount() const;
  const ValueDetail& GetOptionalParam(UPInt ind) const;
  const Multiname& GetParamType(const ConstPool& cp, UPInt ind) const;
  UPInt GetParamCount() const;
  MbiInd GetMethodBodyInfoInd() const { return MbiInd(MethodBodyInfoInd); }
public:
  UInt8                   Flags;
  SInd                    RetTypeInd;
  SInd                    MethodBodyInfoInd;
};
class MethodTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem> {
public:
  const MethodInfo& Get(Abc::MiInd ind) const { return *Info[ind.Get()]; }
private:
  ArrayLH_POD<MethodInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class MetadataInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem> { public: };
class MetadataTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem> {
private:
  ArrayLH_POD<MetadataInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class TraitInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem> { };
class TraitTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem> {
private:
  ArrayLH_POD<TraitInfo*, StatMV_VM_AbcFile_Mem> TraitInfos;
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem> {
public:
  typedef ArrayLH_POD<SInd, StatMV_VM_AbcFile_Mem> ObjectTraits;
private:
  ObjectTraits obj_traits;
};
class HasCode : public HasTraits { };
class ClassTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem> {
private:
  ArrayLH_POD<ClassInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class ScriptInfo : public HasCode { };
class ScriptTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem> {
private:
  ArrayLH_POD<ScriptInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class MethodBodyInfo : public HasTraits {
public:
public:
  const MethodInfo& GetMethodInfo(const MethodTable& m) const { return m.Get(MiInd(method_info_ind)); }
public:
  SInt32 GetMaxStackSize() const { return max_stack; }
  SInt32 GetMaxLocalRegisterIndex() const { return local_reg_count; }
private:
  SInd      method_info_ind;
  SInt32    max_stack;
  SInt32    local_reg_count;
};
class MethodBodyTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem> {
public:
  const MethodBodyInfo& Get(MbiInd ind) const { return *Info[ind.Get()]; }
private:
  ArrayLH_POD<MethodBodyInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class File : public NewOverrideBase<StatMV_VM_AbcFile_Mem>, public RefCountImpl {
public:
  const MethodTable& GetMethods() const { return Methods; }
  const MethodBodyTable& GetMethodBodyTable() const { return MethodBodies; }
private:
  UInt32          DataSize;
  String          Source;
  UInt16          MajorVersion;
  ConstPool       Const_Pool;
  MethodTable     Methods;
  MetadataTable   Metadata;
  TraitTable      Traits;
  ClassTable      AS3_Classes;
  ScriptTable     Scripts;
  MethodBodyTable MethodBodies;
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class VTable;
class SlotInfo {
public:
  enum {
    aReadOnlyOffset     = 0,
    aDontEnumOffset     = 1,
    aDontDeleteOffset   = 2,
    aInternalOffset     = 3,
    aCppBindingOffset   = 4,
    aBindingTypeOffset  = 5,
    aValueIndOffset     = 9
  };
  enum Attribute {
    aNone       = 0,
    aReadOnly   = 1 << aReadOnlyOffset,
    aDontEnum   = 1 << aDontEnumOffset,
    aDontDelete = 1 << aDontDeleteOffset,
    aInternal   = 1 << aInternalOffset,
    aCppBinding = 1 << aCppBindingOffset
  };
};
}}}
namespace Scaleform {
template<class T> class AutoPtr {
private:
  T*   pObject;
  bool Owner;
};
}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  class Array;
}}
class NamespaceSet : public GASRefCountBase { };
enum BuiltinTraitsType {
  Traits_Unknown,
  Traits_Boolean,
  Traits_SInt,
  Traits_UInt,
  Traits_Number,
  Traits_String,
  Traits_Namespace,
  Traits_Array,
  Traits_ByteArray,
  Traits_Date,
  Traits_Function,
  Traits_Dictionary,
  Traits_Vector_int,
  Traits_Vector_uint,
  Traits_Vector_double,
  Traits_Vector_String,
  Traits_Vector_object,
  Traits_QName,
  Traits_XML,
  Traits_XMLList,
  Traits_Activation,
  Traits_Catch,
  Traits_DisplayObject_Begin,
  Traits_DisplayObject = Traits_DisplayObject_Begin,
  Traits_InteractiveObject,
  Traits_Shape,
  Traits_MorphShape,
  Traits_AVM1Movie,
  Traits_Bitmap,
  Traits_SimpleButton,
  Traits_DisplayObjectContainer,
  Traits_Sprite,
  Traits_MovieClip,
  Traits_Stage,
  Traits_Loader,
  Traits_DisplayObject_End
};
class Object : public GASRefCountBase {
public:
  virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v,
    SlotInfo::Attribute a = SlotInfo::aNone);
};
inline void Value::AddRefObject() const {
  if (value.VS._1.VObj)
    value.VS._1.VObj->AddRef();
}
inline void Value::AddRefClosure() const {
  if (value.VS._2.VObj)
    value.VS._2.VObj->AddRef();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class ASStringNodePtrHashFunc { };
class Slots {
public:
  typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
  struct Pair { };
  typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
  UPInt           FirstOwnSlotNum;
  const Slots*    Parent;
  VArrayType      VArray;
  SetType         Set;
};
namespace Instances {
  namespace fl { class GlobalObjectScript; }
}
class Traits : public GASRefCountBase, public Slots {
public:
  virtual bool IsGlobal() const;
public:
  enum QNameFormat { qnfWithColons, qnfWithDot };
  virtual ASString GetName() const = 0;
  virtual ASString GetQualifiedName(QNameFormat f = qnfWithColons) const = 0;
public:
  virtual unsigned GetFixedMemSize() const;
public:
  VTable& GetVT() const;
  virtual VMAbcFile* GetFilePtr() const;
  const ScopeStackType& GetStoredScopeStack() const { return InitScope; }
protected:
  AbsoluteIndex       FirstOwnSlotInd;
  UPInt               FixedValueSlotNumber;
private:
  unsigned            MemSize;
  mutable SPInt       Flags;
  BuiltinTraitsType   TraitsType;
  VM*                 pVM;
  SPtr<Class>         pConstructor;
  SPtr<const Traits>  pParent;
  mutable AutoPtr<VTable> pVTable;
  ScopeStackType      InitScope;
};
namespace ClassTraits {
  class Traits : public AS3::Traits {
  public:
    virtual bool Coerce(const Value& value, Value& result) const;
  };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits {
  class Traits : public AS3::Traits { };
  class CTraits : public Traits { };
}
class Instance : public AS3::Object { };
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  class Object : public Instance { };
}}
namespace ClassTraits { namespace fl {
  class Object : public Traits { };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits { class Function : public CTraits { }; }
namespace ClassTraits { class Function : public Traits { }; }
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  class Namespace : public GASRefCountBase { };
}}
namespace ClassTraits { namespace fl {
  class Namespace : public fl::Object { };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { class ClassClass : public Traits { }; }
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class FlashUI { };
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class VSBase {
public:
  typedef Value ValueType;
public:
  inline Value* GetCurrent() const { return pCurrent; }
  inline void PickPushBack(ValueType& val) {
    ++pCurrent;
    ::new(pCurrent) ValueType(val, PickValue);
  }
protected:
  ValueType*  pCurrent;
  ValueType*  pStack;
};
class ValueStack : public VSBase {
public:
  struct Page { };
public:
  void Reserve(UInt16 n);
  void ReleaseReserved(ValueType* first );
  inline Value* GetFirst() const { return pStack; }
private:
  Page*   pCurrentPage;
  Page*   pReserved;
};
class VRFBase {
public:
  typedef Value ValueType;
public:
  ValueType& operator [] (UPInt i);
protected:
  UInt16      ReservedNum;
  ValueType*  pRF;
};
class ValueRegisterFile : public VRFBase {
public:
  struct Page { };
public:
  void Reserve(UInt16 n);
  void ReleaseReserved(UInt16 n);
private:
  UInt16      MaxReservedPageSize;
  Page*       pCurrentPage;
  Page*       pReserved;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits {
  namespace fl {
    class Boolean;
    class Number;
    class int_;
    class uint;
    class String;
    class Array;
    class Catch;
    class QName;
    class Domain;
  }
  namespace fl_vec {
    class Vector;
    class Vector_int;
    class Vector_uint;
    class Vector_double;
    class Vector_String;
  }
  namespace fl_system { class ApplicationDomain; }
}
template<class C, int SID = Stat_Default_Mem> class AbcMultinameHash { };
class VMFile : public GASRefCountBase {
public:
  VM& GetVM() const { return VMRef; }
private:
  typedef HashLH<Abc::MbiInd, SPtr<InstanceTraits::Traits>, FixedSizeHash<Abc::MbiInd>, StatMV_VM_VMAbcFile_Mem> TActivationTraitsCache;
  typedef HashSetUncachedLH<Ptr<ASStringNode>, ASStringNodePtrHashFunc, ASStringNodePtrHashFunc, StatMV_VM_VMAbcFile_Mem> TASStringNodeSet;
  VM& VMRef;
  SPtr<VMAppDomain> AppDomain;
  AbcMultinameHash<SPtr<Instances::fl::Namespace>, StatMV_VM_VMAbcFile_Mem> IntNamespaces;
  ArrayLH<SPtr<NamespaceSet>, StatMV_VM_VMAbcFile_Mem> IntNamespaceSets;
  ArrayLH<SPtr<ASStringNode>, StatMV_VM_VMAbcFile_Mem> IntStrings;
  TActivationTraitsCache ActivationTraitsCache;
  ArrayLH<SPtr<ClassTraits::Traits>, StatMV_VM_VMAbcFile_Mem> LoadedClasses;
  TASStringNodeSet ASStringNodeSet;
};
class VMAbcFile : public VMFile {
public:
  Value                       GetDetailValue(const Abc::ValueDetail& d);
  const Abc::ConstPool&       GetConstPool() const  ;
  const Abc::MethodTable&     GetMethods() const    { return File->GetMethods(); }
  const Abc::MethodBodyTable& GetMethodBody() const { return File->GetMethodBodyTable(); }
	const Abc::MethodInfo&		GetMethodInfo(Abc::MiInd ind) const { return File->GetMethods().Get(ind); }
  Abc::MbiInd GetMethodBodyInfoInd(Abc::MiInd ind) const { return GetMethodInfo(ind).GetMethodBodyInfoInd(); }
private:
  Ptr<Abc::File>  File;
};
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem> {
  friend class VM;
public:
  CallFrame(
    const Value& invoker,
    VMAbcFile& file,
    Abc::MbiInd mbi_ind,
    bool discard_result,
    const ScopeStackType& _saved_scope,
    const Traits& ot
    );
  CallFrame(const CallFrame& other);
  ~CallFrame();
public:
  Abc::MbiInd GetMethodBodyInd() const { return MBIIndex; }
  const Abc::MethodBodyInfo& GetMethodBodyInfo() const { return GetFile().GetMethodBody().Get(GetMethodBodyInd()); }
  const ScopeStackType& GetSavedScope() const { return *pSavedScope; }
  Value& GetRegister(UPInt ind) const { return pRegisterFile->operator[](ind); }
  VM& GetVM() const { return GetFile().GetVM(); }
  VMAbcFile& GetFile() const { return *pFile; }
  Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace; }
  Instances::fl::GlobalObjectScript* GetGlobalObject() const;
public:
  void ClearScopeStack() { pScopeStack->Resize(ScopeStackBaseInd); }
private:
  inline void SetRegister(UPInt ind, const Value& value) {
    pRegisterFile->operator[](ind) = value;
  }
  void SetupRegisters(const Abc::MethodInfo& mi, const Value& _this, unsigned argc, const Value* argv);
private:
  bool                        DiscardResult;
  bool                        ACopy;
  UPInt                       ScopeStackBaseInd;
  mutable Abc::TOpCodeVTP     CP;
  RegistersType*              pRegisterFile;
  MemoryHeap*                 pHeap;
  VMAbcFile*                  pFile;
  Abc::MbiInd                 MBIIndex;
  const ScopeStackType*       pSavedScope;
  const Traits*               OriginationTraits;
  ScopeStackType*             pScopeStack;
  Value*                      PrevInitialStackPos;
  SPtr<Instances::fl::Namespace>  DefXMLNamespace;
  Value*                          PrevFirstStackPos;
  Value                           Invoker;
};
class XMLSupport : public GASRefCountBase { };
class VM : public NewOverrideBase<StatMV_VM_VM_Mem> {
  friend class CallFrame;
public:
  virtual ~VM();
public:
  enum ErrorID {
    eOutOfMemoryError                               = 1000,
    eNotImplementedError                            = 1001,
    eInvalidPrecisionError                          = 1002,
    eInvalidRadixError                              = 1003,
    eInvokeOnIncompatibleObjectError                = 1004,
    eArrayIndexNotIntegerError                      = 1005,
    eCallOfNonFunctionError                         = 1006,
    eConstructOfNonFunctionError                    = 1007,
    eAmbiguousBindingError                          = 1008,
    eConvertNullToObjectError                       = 1009,
    eConvertUndefinedToObjectError                  = 1010,
    eIllegalOpcodeError                             = 1011,
    eLastInstExceedsCodeSizeError                   = 1012,
    eFindVarWithNoScopeError                        = 1013,
    eClassNotFoundError                             = 1014,
    eIllegalSetDxns                                 = 1015,
    eDescendentsError                               = 1016,
    eScopeStackOverflowError                        = 1017,
    eScopeStackUnderflowError                       = 1018,
    eGetScopeObjectBoundsError                      = 1019,
    eCannotFallOffMethodError                       = 1020,
    eInvalidBranchTargetError                       = 1021,
    eIllegalVoidError                               = 1022,
    eStackOverflowError                             = 1023,
    eStackUnderflowError                            = 1024,
    eInvalidRegisterError                           = 1025,
    eSlotExceedsCountError                          = 1026,
    eMethodInfoExceedsCountError                    = 1027,
    eDispIdExceedsCountError                        = 1028,
    eDispIdUndefinedError                           = 1029,
    eStackDepthUnbalancedError                      = 1030,
    eScopeDepthUnbalancedError                      = 1031,
    eCpoolIndexRangeError                           = 1032,
    eCpoolEntryWrongTypeError                       = 1033,
    eCheckTypeFailedError                           = 1034,
    eIllegalSuperCallError                          = 1035,
    eCannotAssignToMethodError                      = 1037,
    eRedefinedError                                 = 1038,
    eCannotVerifyUntilReferencedError               = 1039,
    eCantUseInstanceofOnNonObjectError              = 1040,
    eIsTypeMustBeClassError                         = 1041,
    eInvalidMagicError                              = 1042,
    eInvalidCodeLengthError                         = 1043,
    eInvalidMethodInfoFlagsError                    = 1044,
    eUnsupportedTraitsKindError                     = 1045,
    eMethodInfoOrderError                           = 1046,
    eMissingEntryPointError                         = 1047,
    ePrototypeTypeError                             = 1049,
    eConvertToPrimitiveError                        = 1050,
    eIllegalEarlyBindingError                       = 1051,
    eInvalidURIError                                = 1052,
    eIllegalOverrideError                           = 1053,
    eIllegalExceptionHandlerError                   = 1054,
    eWriteSealedError                               = 1056,
    eIllegalSlotError                               = 1057,
    eIllegalOperandTypeError                        = 1058,
    eClassInfoOrderError                            = 1059,
    eClassInfoExceedsCountError                     = 1060,
    eNumberOutOfRangeError                          = 1061,
    eWrongArgumentCountError                        = 1063,
    eCannotCallMethodAsConstructor                  = 1064,
    eUndefinedVarError                              = 1065,
    eFunctionConstructorError                       = 1066,
    eIllegalNativeMethodBodyError                   = 1067,
    eCannotMergeTypesError                          = 1068,
    eReadSealedError                                = 1069,
    ePropertyNotFoundError                          = 1069,
    eCallNotFoundError                              = 1070,
    eAlreadyBoundError                              = 1071,
    eZeroDispIdError                                = 1072,
    eDuplicateDispIdError                           = 1073,
    eConstWriteError                                = 1074,
    eMathNotFunctionError                           = 1075,
    eMathNotConstructorError                        = 1076,
    eWriteOnlyError                                 = 1077,
    eIllegalOpMultinameError                        = 1078,
    eIllegalNativeMethodError                       = 1079,
    eIllegalNamespaceError                          = 1080,
    eReadSealedErrorNs                              = 1081,
    eNoDefaultNamespaceError                        = 1082,
    eXMLPrefixNotBound                              = 1083,
    eXMLBadQName                                    = 1084,
    eXMLUnterminatedElementTag                      = 1085,
    eXMLOnlyWorksWithOneItemLists                   = 1086,
    eXMLAssignmentToIndexedXMLNotAllowed            = 1087,
    eXMLMarkupMustBeWellFormed                      = 1088,
    eXMLAssigmentOneItemLists                       = 1089,
    eXMLMalformedElement                            = 1090,
    eXMLUnterminatedCData                           = 1091,
    eXMLUnterminatedXMLDecl                         = 1092,
    eXMLUnterminatedDocTypeDecl                     = 1093,
    eXMLUnterminatedComment                         = 1094,
    eXMLUnterminatedAttribute                       = 1095,
    eXMLUnterminatedElement                         = 1096,
    eXMLUnterminatedProcessingInstruction           = 1097,
    eXMLNamespaceWithPrefixAndNoURI                 = 1098,
    eRegExpFlagsArgumentError                       = 1100,
    eNoScopeError                                   = 1101,
    eIllegalDefaultValue                            = 1102,
    eCannotExtendFinalClass                         = 1103,
    eXMLDuplicateAttribute                          = 1104,
    eCorruptABCError                                = 1107,
    eInvalidBaseClassError                          = 1108,
    eDanglingFunctionError                          = 1109,
    eCannotExtendError                              = 1110,
    eCannotImplementError                           = 1111,
    eCoerceArgumentCountError                       = 1112,
    eInvalidNewActivationError                      = 1113,
    eNoGlobalScopeError                             = 1114,
    eNotConstructorError                            = 1115,
    eApplyError                                     = 1116,
    eXMLInvalidName                                 = 1117,
    eXMLIllegalCyclicalLoop                         = 1118,
    eDeleteTypeError                                = 1119,
    eDeleteSealedError                              = 1120,
    eDuplicateMethodBodyError                       = 1121,
    eIllegalInterfaceMethodBodyError                = 1122,
    eFilterError                                    = 1123,
    eInvalidHasNextError                            = 1124,
    eOutOfRangeError                                = 1125,
    eVectorFixedError                               = 1126,
    eTypeAppOfNonParamType                          = 1127,
    eWrongTypeArgCountError                         = 1128,
    eFileOpenError                                  = 1500,
    eFileWriteError                                 = 1501,
    eScriptTimeoutError                             = 1502,
    eScriptTerminatedError                          = 1503,
    eEndOfFileError                                 = 1504,
    eStringIndexOutOfBoundsError                    = 1505,
    eInvalidRangeError                              = 1506,
    eNullArgumentError                              = 1507,
    eInvalidArgumentError                           = 1508,
    eShellCompressedDataError                       = 1509,
    eArrayFilterNonNullObjectError                  = 1510,
    eParamRangeError                                = 2006,
    eNullPointerError                               = 2007,
    eInvalidEnumError                               = 2008,
    eCannotInstantiateError                         = 2012,
    eArgumentError                                  = 2015,
    eAddObjectItselfError                           = 2024,
    eMustBeChildError                               = 2025,
    eMustBeNonNegative                              = 2027,
    eEOFError                                       = 2030,
    eCompressedDataError                            = 2058,
    eIllegalOperationError                          = 2077,
    eProxyGetPropertyError                          = 2088,
    eProxySetPropertyError                          = 2089,
    eProxyCallPropertyError                         = 2090,
    eProxyHasPropertyError                          = 2091,
    eProxyDeletePropertyError                       = 2092,
    eProxyGetDescendantsError                       = 2093,
    eProxyNextNameIndexError                        = 2105,
    eProxyNextNameError                             = 2106,
    eProxyNextValueError                            = 2107,
    eSceneNotFound                                  = 2108,
    eFrameLabelNotFoundInScene                      = 2109,
    eSWFHasInvalidData                              = 2136,
  };
public:
  const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);
public:
  class Error {
  public:
    Error(VM::ErrorID id, VM& vm);
  private:
    VM::ErrorID ID;
    ASString Message;
  };
private:
  __forceinline
  void AddFrame(
    const Value& invoker,
    VMAbcFile& file,
    Abc::MbiInd mbi_ind,
    const Value& _this,
    int arg_count,
    const Value* args,
    bool discard_result,
    const ScopeStackType& saved_scope,
    const Traits& ot
    ) {
    if (CallStack.GetSize() == MaxCallStackSize)
      return ThrowError(Error(eStackOverflowError, *this));
    CallFrame cf(
      invoker,
      file,
      mbi_ind,
      discard_result,
      saved_scope,
      ot
      );
    const Abc::MethodInfo& mi = file.GetMethodBody().Get(mbi_ind).GetMethodInfo(file.GetMethods());
    cf.SetupRegisters(mi, _this, arg_count, args);
    if (IsException()) {
      cf.ACopy = true;
      return;
    }
    CallStack.PushBack(cf);
  }
public:
  Pickable<Instances::fl::Array>              MakeArray() const;
public:
  typedef ValueStack OpStackType;
  typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType;
public:
  StringManager& GetStringManager() const;
private:
  RegistersType& GetRegisters() { return RegisterFile; }
  ScopeStackType& GetScopeStack() { return ScopeStack; }
public:
  MemoryHeap* GetMemoryHeap() const { return MHeap; }
public:
  const ClassTraits::ClassClass& GetClassTraitsClassClass() const;
public:
  void ThrowError(const Error& e);
  void ThrowReferenceError(const Error& e);
  void ThrowTypeError(const Error& e);
  void ThrowArgumentError(const Error& e);
  bool IsException() const { return HandleException; }
public:
  Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace; }
  void SetDefXMLNamespace(const SPtr<Instances::fl::Namespace>& ns) { DefXMLNamespace = ns; }
private:
  void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
private:
  void ExecuteVTableIndUnsafe(UInt32 ind, const Traits& tr, Value& _this, unsigned argc, const Value* argv);
  void ExecuteThunkUnsafe(const ThunkInfo& thunk, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack);
private:
  class GCGuard { };
private:
  enum {MaxCallStackSize = 128};
  bool                LoadingAbcFile;
  AS3::StringManager& StringManagerRef;
  GCGuard             GC;
  FlashUI&            UI;
  int                 InInitializer;
  MemoryHeap* const   MHeap;
  SPtr<XMLSupport>    XMLSupport_;
  OpStackType         OpStack;
  RegistersType       RegisterFile;
  ScopeStackType      ScopeStack;
  bool                HandleException;
  Value               ExceptionObj;
  TGlobalObjects      GlobalObjects;
  CallStackType       CallStack;
  SPtr<VMAppDomain> SystemDomain;
  SPtr<VMAppDomain> CurrentDomain;
  SPtr<Instances::fl::Namespace>          PublicNamespace;
  SPtr<Instances::fl::Namespace>          AS3Namespace;
  SPtr<Instances::fl::Namespace>          VectorNamespace;
  SPtr<Instances::fl::Namespace>          ProxyNamespace;
  SPtr<Instances::fl::Namespace>          XMLNamespace;
  SPtr<ClassTraits::ClassClass>               TraitsClassClass;
  SPtr<ClassTraits::fl::Object>               TraitsObject;
  SPtr<ClassTraits::fl::Namespace>            TraitsNamespace;
  SPtr<ClassTraits::Function>                 TraitsFunction;
  SPtr<ClassTraits::fl::Boolean>              TraitsBoolean;
  SPtr<ClassTraits::fl::Number>               TraitsNumber;
  SPtr<ClassTraits::fl::int_>                 TraitsInt;
  SPtr<ClassTraits::fl::uint>                 TraitsUint;
  SPtr<ClassTraits::fl::String>               TraitsString;
  SPtr<ClassTraits::fl::Array>                TraitsArray;
  SPtr<ClassTraits::fl::QName>                TraitsQName;
  SPtr<ClassTraits::fl::Catch>                TraitsCatch;
  SPtr<ClassTraits::fl_vec::Vector>           TraitsVector;
  SPtr<ClassTraits::fl_vec::Vector_int>       TraitsVector_int;
  SPtr<ClassTraits::fl_vec::Vector_uint>      TraitsVector_uint;
  SPtr<ClassTraits::fl_vec::Vector_double>    TraitsVector_Number;
  SPtr<ClassTraits::fl_vec::Vector_String>    TraitsVector_String;
  SPtr<ClassTraits::fl_system::ApplicationDomain>    TraitsApplicationDomain;
  SPtr<ClassTraits::fl::Domain>               TraitsDomain;
  SPtr<InstanceTraits::Traits>        TraitsNull;
  SPtr<InstanceTraits::Traits>        TraitsVoid;
  SPtr<InstanceTraits::Function>      NoFunctionTraits;
  SPtr<Instances::fl::Namespace>      DefXMLNamespace;
};
__forceinline
CallFrame::CallFrame(
  const Value& invoker,
  VMAbcFile& file,
  Abc::MbiInd mbi_ind,
  bool discard_result,
  const ScopeStackType& _saved_scope,
  const Traits& ot
  )
  : DiscardResult(discard_result)
  , ACopy(false)
  , ScopeStackBaseInd(file.GetVM().GetScopeStack().GetSize())
  , CP(0)
  , pRegisterFile(&file.GetVM().GetRegisters())
  , pHeap(file.GetVM().GetMemoryHeap())
  , pFile(&file)
  , MBIIndex(mbi_ind)
  , pSavedScope(&_saved_scope)
  , OriginationTraits(&ot)
  , pScopeStack(&file.GetVM().GetScopeStack())
  , Invoker(invoker) {
  VM::OpStackType& stack = file.GetVM().OpStack;
  PrevInitialStackPos = stack.GetCurrent();
  PrevFirstStackPos = stack.GetFirst();
  const Abc::MethodBodyInfo& mbi = GetMethodBodyInfo();
  stack.Reserve(static_cast<UInt16>(mbi.GetMaxStackSize() + 1));
  pRegisterFile->Reserve(static_cast<UInt16>(mbi.GetMaxLocalRegisterIndex()));
  VM& vm = GetVM();
  if (vm.GetDefXMLNamespace()) {
    DefXMLNamespace = vm.GetDefXMLNamespace();
    vm.SetDefXMLNamespace(0);
  }
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class VTable : public NewOverrideBase<StatMV_VM_VTable_Mem> {
public:
  const Value& GetRaw(AbsoluteIndex ind) const { return VTMethods[ind.Get()]; }
private:
  typedef ArrayLH<Value, StatMV_VM_VTable_Mem>    MethodsT;
  Traits*         pTraits;
  MethodsT        VTMethods;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  class GlobalObject : public Instances::fl::Object { };
  class GlobalObjectScript : public GlobalObject { };
}}
}}}
namespace Scaleform { namespace GFx {
class FileTypeConstants { };
}}
namespace Scaleform { namespace GFx {
template<class Derived> class LogBase { };
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
             public LogBase<DisplayObjectBase> { };
}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  class Array : public Instances::fl::Object {
  public:
    inline void PushBack(const Value& v) ;
    inline void Append(unsigned argc, const Value* argv) ;
  };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace fl { extern const TypeInfo DAT_142ebdf10; }
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
void Value::AddRefInternal() const {
  KindType k = GetKind();
  switch(k) {
  case kString:
    ((void)0);
    AddRefString();
    break;
  case kClass:
  case kFunction:
  case kThunkFunction:
  case kObject:
  case kNamespace:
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
void Value::AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }
void Value::ReleaseWeakRef() {
  Bonus.pWeakProxy->Release();
  Bonus.pWeakProxy = 0;
  value.VS._1.VObj = 0;
  value.VS._2.VObj = 0;
  SetWeakRef(false);
  SetKind(kUndefined);
}
void Value::ReleaseInternal() {
  const Value::KindType kind = GetKind();
  switch(kind) {
  case kString:
    ((void)0);
    value.VS._1.VStr->Release();
    break;
  case kNamespace: {
      Instances::fl::Namespace* ns = value.VS._1.VNs;
      if ((UPInt)ns & 1)
        value.VS._1.VNs = (Instances::fl::Namespace*)((UPInt)ns - 1);
      else if (ns)
        ns->Release();
    }
    break;
  case kClass:
  case kFunction:
  case kThunkFunction:
  case kObject: {
      Object* obj = value.VS._1.VObj;
      if ((UPInt)obj & 1)
        value.VS._1.VObj = (Object*)((UPInt)obj - 1);
      else if (obj)
        obj->Release();
    }
    break;
  case kThunkClosure:
  case kVTableIndClosure: {
      Object* obj = value.VS._2.VObj;
      if ((UPInt)obj & 1)
        value.VS._2.VObj = (Object*)((UPInt)obj - 1);
      else if (obj)
        obj->Release();
    }
    break;
  default:
    ((void)0);
    break;
  }
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
  namespace fl { extern const TypeInfo DAT_142ebc770; }
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
CallFrame::CallFrame(const CallFrame& other)
: DiscardResult(other.DiscardResult)
, ACopy(true)
, ScopeStackBaseInd(other.ScopeStackBaseInd)
, CP(other.CP)
, pRegisterFile(other.pRegisterFile)
, pHeap(other.pHeap)
, pFile(other.pFile)
, MBIIndex(other.MBIIndex)
, pSavedScope(other.pSavedScope)
, OriginationTraits(other.OriginationTraits)
, pScopeStack(other.pScopeStack)
, PrevInitialStackPos(other.PrevInitialStackPos)
, DefXMLNamespace(other.DefXMLNamespace)
, PrevFirstStackPos(other.PrevFirstStackPos)
, Invoker(other.Invoker) { }
CallFrame::~CallFrame() {
  if (pRegisterFile && pScopeStack && ACopy) {
    VM::OpStackType& stack = GetVM().OpStack;
    stack.ReleaseReserved(PrevFirstStackPos );
    pRegisterFile->ReleaseReserved(static_cast<UInt16>(GetMethodBodyInfo().GetMaxLocalRegisterIndex()));
    ClearScopeStack();
    GetVM().SetDefXMLNamespace(GetDefXMLNamespace());
  }
}
void CallFrame::SetupRegisters(const Abc::MethodInfo& mi, const Value& _this, unsigned argc, const Value* argv) {
  int reg = 0;
  SetRegister(reg++, (_this.IsNullOrUndefined() ? Value(GetGlobalObject()) : _this));
  const UPInt param_count = mi.GetParamCount();
  const UPInt first_opt_param_num = param_count - mi.GetOptionalParamCount();
  VM& vm = GetVM();
  for(unsigned i = 0; i < param_count; ++i) {
    const Abc::Multiname& mn = mi.GetParamType(GetFile().GetConstPool(), i);
    const ClassTraits::Traits* to = vm.Resolve2ClassTraits(GetFile(), mn);
    if (to == 0) {
      return vm.ThrowReferenceError(VM::Error(VM::eClassNotFoundError, vm
        ));
    }
    Value result = Value::GetUndefined();
    if (i < argc) {
      if (!to->Coerce(argv[i], result)) {
        return vm.ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, vm
          ));
      }
    } else {
      if(mi.HasOptionalParams() && i >= first_opt_param_num) {
        if (!to->Coerce(GetFile().GetDetailValue(mi.GetOptionalParam(i - first_opt_param_num)), result)) {
          return vm.ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, vm
            ));
        }
      }
      else if (to != &vm.GetClassTraitsClassClass()) {
        return vm.ThrowArgumentError(VM::Error(VM::eWrongArgumentCountError, vm
          ));
      }
    }
    SetRegister(reg++, result);
  }
  if (mi.NeedRest()) {
    Pickable<Instances::fl::Array> arr = vm.MakeArray();
    SetRegister(reg++, arr);
    if (argc > param_count)
      arr->Append((unsigned)(argc - param_count), argv + param_count);
  } else if (mi.NeedArguments()) {
    Pickable<Instances::fl::Array> arr = vm.MakeArray();
    SetRegister(reg++, arr);
    const unsigned avail_regn = reg - 2;
    for (unsigned i = 0; i < argc; ++i) {
      if (i < avail_regn)
        arr->PushBack(GetRegister(i + 1));
      else
        arr->PushBack(argv[i]);
    }
    {
      Value callee;
      Value::KindType vk = Invoker.GetKind();
      switch (vk) {
      case Value::kVTableInd:
        ((void)0);
        callee = Value(_this.GetObjectA(), Invoker.GetVTableInd(), false);
        break;
      case Value::kFunction:
        callee = Invoker;
        break;
      default:
        callee = Invoker;
      }
      arr->AddDynamicSlotValuePair(
        vm.GetStringManager().CreateConstString("callee"),
        callee
        );
    }
  }
}
Instances::fl::GlobalObjectScript* CallFrame::GetGlobalObject() const {
  const ScopeStackType& sss = GetSavedScope();
  if (!sss.IsEmpty())
    return static_cast<Instances::fl::GlobalObjectScript*>(sss[0].GetObjectA());
  const Value& reg0 = GetRegister(0);
  if (reg0.IsObject())
    return static_cast<Instances::fl::GlobalObjectScript*>(reg0.GetObjectA());
  return 0;
}
void VM::ExecuteVTableIndUnsafe(UInt32 ind, const Traits& tr, Value& _this, unsigned argc, const Value* argv) {
  const Value& real_func = tr.GetVT().GetRaw(AbsoluteIndex(ind));
  SIMD::IS::PrefetchObj(&real_func);
  if (real_func.GetKind() == Value::kMethodInd) {
    const Value func(ind, tr, Value::kVTableInd);
    const Abc::MiInd method_ind(real_func.GetMethodInfoInd());
    const AS3::Traits& real_tr = real_func.GetTraits();
    VMAbcFile& file = *real_tr.GetFilePtr();
    const Abc::MbiInd mbi_ind = file.GetMethodBodyInfoInd(method_ind);
    AddFrame(
      func,
      file,
      mbi_ind,
      _this,
      argc,
      argv,
      false,
      real_tr.GetStoredScopeStack(),
      real_tr
      );
  }
  else {
    SIMD::IS::PrefetchObj(&real_func.AsThunk());
    const ThunkInfo& thunk = real_func.AsThunk();
    Value result;
    ExecuteThunkUnsafe(thunk, _this, result, argc, argv, true);
  }
}
inline void VM::ExecuteThunkUnsafe(const ThunkInfo& thunk, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack) {
  const unsigned max_arg_num = static_cast<unsigned>(thunk.GetMaxArgNum());
  if (argc < static_cast<unsigned>(thunk.GetMinArgNum()) || (!thunk.HasEllipsis() && argc > max_arg_num))
    return ThrowArgumentError(
      VM::Error(
        VM::eWrongArgumentCountError,
        *this
        )
      );
  (*thunk.Method)(thunk, *this, _this, result, argc, argv);
  if (result_on_stack && !IsException())
    OpStack.PickPushBack(result);
}
void VM::ThrowError(const Error& e) { ThrowErrorInternal(e, fl::DAT_142ebdf10); }
void VM::ThrowArgumentError(const Error& e) { ThrowErrorInternal(e, fl::DAT_142ebc770); }
}}}
}   // namespace f4m_1420995d0

// @f4 0x1420999e0
namespace f4m_1420999e0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    unsigned char reserved[0x18];
    unsigned int RefCount;

    void ReleaseNode();
};

struct ASString {
    ASStringNode* pNode;

    ASString(ASStringNode* node) : pNode(node) { ++pNode->RefCount; }
    ASString(const ASString& other) : pNode(other.pNode) { ++pNode->RefCount; }
    ~ASString() { if (--pNode->RefCount == 0) pNode->ReleaseNode(); }

    ASString& operator=(const ASString& other)
    {
        ASStringNode* p = other.pNode;
        ++p->RefCount;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0)
            old->ReleaseNode();
        pNode = p;
        return *this;
    }
};

struct ASStringManager {
    ASStringNode* CreateStringNode(const char* text);
    ASStringNode* CreateStringNode(const char* text, unsigned __int64 length);
};

namespace AS3 {

class MovieRoot {
    unsigned char reserved[0x368];
    ASStringManager* pStringManager;

protected:
    // src: PC_PDB_2019 0x1420999e0
    bool ExtractPathAndName(char const* fullPath, ASString* ppath, ASString* pname);
};

bool MovieRoot::ExtractPathAndName(char const* fullPath, ASString* ppath, ASString* pname)
{
    const char* cstr = fullPath;
    size_t i = strlen(cstr);
    const char* dot = 0;
    while (i != 0)
    {
        if (cstr[i] == '.')
        {
            dot = cstr + i;
            goto dotFound;
        }
        --i;
    }
    if (!dot)
        dot = (cstr[0] == '.') ? cstr : 0;
dotFound:

    if (dot)
    {
        int colonIndex = (int)(dot - cstr);
        *pname = ASString(pStringManager->CreateStringNode(fullPath + colonIndex + 1));
        *ppath = ASString(pStringManager->CreateStringNode(fullPath, colonIndex));
        return true;
    }
    return false;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420999e0

// @f4 0x142099af0
namespace f4m_142099af0 {
// src: PC_PDB_2019 0x142099af0 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, enum values, virtual slots, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot 0, member)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;
    };

    // src: PDB 1.10.155 (member, constructor from a pointer, destructor)
    template <class T>
    class Ptr
    {
    public:
        Ptr(T* p)
        {
            if (p)
            {
                p->AddRef();
            }
            pObject = p;
        }
        Ptr(const Ptr& other)
        {
            if (other.pObject)
            {
                other.pObject->AddRef();
            }
            pObject = other.pObject;
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        T* pObject;
    };

    // src: PDB 1.10.155 (type name)
    template <class T, int Id>
    struct AllocatorDH
    {
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        size_t Capacity;
    };

    // src: PDB 1.10.155 (members, ResizeNoConstruct)
    template <class T, class A, class P>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* heap, size_t count);

        T* Data;
        size_t Size;
        P Policy;
    };

    // src: PDB 1.10.155 (member)
    template <class T, class A, class P>
    struct ArrayDataDH : public ArrayDataBase<T, A, P>
    {
        const void* pHeap;
    };

    // src: PDB 1.10.155 (members of the local-heap array: Data, Size, Policy)
    template <class T, int Id, class P>
    struct ArrayLH
    {
        T* Data;
        size_t Size;
        P Policy;
    };

    // src: PDB 1.10.155 (member, PushBack)
    template <class D>
    class ArrayBase
    {
    public:
        // the game's clear: a bare resize to zero on the array's heap
        void MakeEmpty() { Data.ResizeNoConstruct(Data.pHeap, 0); }

        template <class V>
        void PushBack(const V& value)
        {
            Data.ResizeNoConstruct(Data.pHeap, Data.Size + 1);
            ::new (&Data.Data[Data.Size - 1]) V(value);
        }

        D Data;
    };

    // src: PDB 1.10.155 (type name, base)
    template <class T, int Id, class P>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, P> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (enum values)
        enum FocusMovedType
        {
            GFx_FocusMovedByMouse = 1,
            GFx_FocusMovedByKeyboard = 2,
            GFx_FocusMovedByAS = 3,
        };

        // src: PDB 1.10.155 (members, GetVisible slot, IsInteractiveObject, IsDisplayObjContainer)
        class DisplayObjectBase : public RefCountNTSImpl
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
            virtual bool GetVisible() const;
            bool IsInteractiveObject() const { return (Flags & 0x80) != 0; }
            bool IsDisplayObjContainer() const { return (Flags & 0x200) != 0; }

            uint8_t gap010[0x5a];
            unsigned short Flags;
            uint8_t unknown06c[0x4];
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            uint8_t unknown070[0x20];
        };

        class DisplayObjContainer;

        // src: PDB 1.10.155 (members, IsTabable and IsFocusEnabled slots, helpers)
        class InteractiveObject : public DisplayObject
        {
        public:
            // src: PDB 1.10.155 (members)
            struct FillTabableParams
            {
                ArrayDH<Ptr<InteractiveObject>, 327, ArrayDefaultPolicy>* Array;
                bool TabIndexed;
                bool InclFocusEnabled;
                uint8_t unknown00a[0xe];
            };

            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual bool IsTabable() const;
            virtual void unknown2c0();
            virtual bool IsFocusEnabled(FocusMovedType how) const;
            bool IsTabChildrenDisabledFlagSet() const { return (Flags & 0x8000) != 0; }
            bool IsTabIndexed() const { return TabIndex > 0; }
            DisplayObjContainer* CharToDisplayObjContainer_Unsafe();

            uint8_t unknown090[0x28];
            unsigned long Flags;
            short TabIndex;
            uint8_t unknown0be[0x1a];
        };

        // src: PDB 1.10.155 (member, FillTabableArray)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            // src: PDB 1.10.155 (members)
            class DisplayList
            {
            public:
                // src: PDB 1.10.155 (members)
                struct DisplayEntry
                {
                    DisplayObjectBase* pCharacter;
                    unsigned int TreeIndex;
                    unsigned int MaskTreeIndex;
                };

                size_t GetCount() const { return DisplayObjectArray.Size; }
                DisplayObjectBase* GetDisplayObject(size_t index) const { return DisplayObjectArray.Data[index].pCharacter; }

                ArrayLH<DisplayEntry, 2, ArrayDefaultPolicy> DisplayObjectArray;
                uint8_t unknown018[0x18];
            };

            DisplayList& GetDisplayList() { return mDisplayList; }
            void FillTabableArray(FillTabableParams* params);

            DisplayList mDisplayList;
        };

        inline DisplayObjContainer* InteractiveObject::CharToDisplayObjContainer_Unsafe()
        {
            return static_cast<DisplayObjContainer*>(this);
        }

        // src: PDB 1.10.155 (slot 0)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        // src: PDB 1.10.155 (slot 0)
        class AvmInteractiveObjBase
        {
        public:
            virtual ~AvmInteractiveObjBase();
        };

        // src: PDB 1.10.155 (slot 0, FillTabableArray slot)
        class AvmDisplayObjContainerBase
        {
        public:
            virtual ~AvmDisplayObjContainerBase();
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
            virtual void FillTabableArray(InteractiveObject::FillTabableParams* params) = 0;
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (members)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                uint8_t unknown008[0x10];
                DisplayObject* pDispObj;
                uint8_t unknown020[0x18];
            };

            // src: PDB 1.10.155 (bases)
            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            public:
                uint8_t unknown040[0x8];
            };

            // src: PDB 1.10.155 (bases, helpers)
            class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
            {
            public:
                DisplayObjContainer* GetDisplayObjContainer() { return static_cast<DisplayObjContainer*>(pDispObj); }
                DisplayObjContainer::DisplayList& GetDisplayList() { return GetDisplayObjContainer()->GetDisplayList(); }

                void FillTabableArray(InteractiveObject::FillTabableParams* params) override;
            };

            // src: PC_PDB_2019 0x142099af0
            void AvmDisplayObjContainer::FillTabableArray(InteractiveObject::FillTabableParams* params)
            {
                size_t count = GetDisplayList().GetCount();
                if (count == 0)
                {
                    return;
                }
                if (GetDisplayObjContainer()->IsTabChildrenDisabledFlagSet())
                {
                    return;
                }
                for (size_t index = 0; index < count; index++)
                {
                    DisplayObjectBase* child = GetDisplayList().GetDisplayObject(index);
                    if (child && child->IsInteractiveObject() && child->GetVisible())
                    {
                        InteractiveObject* obj = static_cast<InteractiveObject*>(child);
                        if (obj->IsTabIndexed() && !params->TabIndexed)
                        {
                            params->Array->MakeEmpty();
                            params->TabIndexed = true;
                        }
                        if ((obj->IsTabable() || (params->InclFocusEnabled && obj->IsFocusEnabled(GFx_FocusMovedByKeyboard))) &&
                            (!params->TabIndexed || obj->IsTabIndexed()))
                        {
                            params->Array->PushBack(Ptr<InteractiveObject>(obj));
                        }
                        if (obj->IsDisplayObjContainer())
                        {
                            obj->CharToDisplayObjContainer_Unsafe()->FillTabableArray(params);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142099af0
