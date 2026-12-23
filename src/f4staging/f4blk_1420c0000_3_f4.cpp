// src/f4staging/f4blk_1420c0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420c30e0
#pragma push_macro("SF_INLINE")
namespace f4m_1420c30e0 {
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
                    if (other.IsRefCounted())
                        other.AddRef();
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
                    void PushOp(InstanceTraits::Traits& tr, Value::TraceNullType isNull);

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

                // src: PC_PDB_2019 0x1420c30e0
                void State::PushOp(InstanceTraits::Traits& tr, Value::TraceNullType isNull)
                {
                    OpStack.PushBack(Value(tr, isNull));
                }
            }
        }
    }
}
}   // namespace f4m_1420c30e0
#pragma pop_macro("SF_INLINE")

// @f4 0x1420c3630
namespace f4m_1420c3630 {
// src: PC_PDB_2019 0x1420c3630 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, the reference count of the host's non-thread-safe objects, AddRef, Release)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { ++RefCount; }
        void Release() const;

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (class, the reference count of the thread-safe objects, AddRef, Release)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void AddRef();
        void Release();

    protected:
        int RefCount;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class OwnerT, int StatsId>
    class RefCountBase : public RefCountImpl
    {
    };

    // src: PDB 1.10.155 (class template, member pObject, the assignment from a pointer)
    template <class T>
    class Ptr
    {
    public:
        const Ptr<T>& operator=(T* newObject)
        {
            if (newObject)
                newObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = newObject;
            return *this;
        }

        T* pObject;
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

    namespace GFx
    {
        // src: PDB 1.10.155 (class, vfptr)
        class ASMovieRootBase
        {
        public:
            virtual ~ASMovieRootBase();
        };

        // src: PDB 1.10.155 (class, base, member pASRoot; the members between are one gap)
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            unsigned char unknown010[0x10];
            ASMovieRootBase* pASRoot;
        };

        // src: PDB 1.10.155 (classes, bases)
        class DisplayObject : public DisplayObjectBase
        {
        };

        class InteractiveObject : public DisplayObject
        {
        };

        class DisplayObjContainer : public InteractiveObject
        {
        };

        class Sprite : public DisplayObjContainer
        {
        };

        // src: PDB 1.10.155 (class, vfptr)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        // src: PDB 1.10.155 (class, vfptr)
        class AvmDisplayObjContainerBase
        {
        public:
            virtual ~AvmDisplayObjContainerBase();
        };

        // src: PDB 1.10.155 (class, base)
        class AvmSpriteBase : public AvmDisplayObjContainerBase
        {
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal);
            // the reference count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is
            // 0x400000 (literals, the PDB lacks the enumerators); the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                enum States
                {
                    State_InUse,
                    State_InCycle,
                    State_Garbage,
                    State_Root,
                    State_Removed,
                    State_TempInUse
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

                void Release() const;

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return --RefCount & 0x3fffffu; }
                void ReleaseInternal() const;
                void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }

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

            // src: PDB 1.10.155 (class template, member pObject, the assignment from a pointer, AddRef, Release); a
            // pointer with its low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr& operator=(T* newObject)
                {
                    return SetPtr(newObject);
                }

                SPtr& SetPtr(T* p)
                {
                    if (p != pObject)
                    {
                        if (p)
                            p->AddRef();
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
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class NotifyLoadInitC : public RefCountBase<NotifyLoadInitC, 2>
            {
            };

            // src: PDB 1.10.155 (class, the base of the script objects; the slots of the property access, left
            // unnamed by offset)
            class Object : public GASRefCountBase
            {
            public:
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
            };

            class Value;

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    class EventDispatcher : public fl::Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (classes, bases; CreateStageObject, HasFrameScript and GetFrameScript are
                    // Sprite's own slots)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    };

                    class InteractiveObject : public DisplayObject
                    {
                    };

                    class DisplayObjectContainer : public InteractiveObject
                    {
                    };

                    class Sprite : public DisplayObjectContainer
                    {
                    public:
                        virtual GFx::DisplayObject* CreateStageObject();
                        virtual bool HasFrameScript() const;
                        virtual bool GetFrameScript(unsigned int frame, Value* pmethod);
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
            class WeakProxy : public NewOverrideBase<328>
            {
            public:
                void Release() const
                {
                    if (--RefCount == 0)
                        delete this;
                }

                mutable int RefCount;
                GASRefCountBase* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the destructor, the kind enumerators, GetKind,
            // the release helpers)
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

                ~Value() { Release(); }

                void Assign(const Value& src);

                Value& operator=(const Value& rhs)
                {
                    Assign(rhs);
                    return *this;
                }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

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

                    double VNumber;
                    VStruct VS;
                };

            public:
                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType valueKind) { return valueKind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void SetKind(KindType newKind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(newKind); }
                void SetWeakRef(bool isWeak) { Flags = (Flags & ~0x200) | (-static_cast<long>(isWeak) & 0x200); }

                void ReleaseWeakRef();

                void ReleaseInternal();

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

            // src: PC_PDB_2019 0x1420c6b30 (function name)
            // @f4-second-body 0x1420c6b30
            // The weak proxy the value holds let go; the value becomes undefined
            void Value::ReleaseWeakRef()
            {
                Bonus.pWeakProxy->Release();

                Bonus.pWeakProxy = 0;
                value.VS._1.VObj = 0;
                value.VS._2.VObj = 0;

                SetWeakRef(false);
                SetKind(kUndefined);
            }

            // src: PDB 1.10.155 (class, base, InsertEmptyAction and the nested types of the action queue)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                // src: PDB 1.10.155 (enumeration and enumerators)
                enum ActionLevel
                {
                    AL_Highest = 0,
                    AL_High = 1,
                    AL_EnterFrame = 2,
                    AL_Frame = 3,
                    AL_ControllerEvents = 4,
                    AL_Render = 5,
                    AL_Count_ = 6,
                    AL_Lowest = 5,
                    AL_Manual = 6,
                    AL_Total = 7
                };

                // src: PDB 1.10.155 (struct, members, SetAction)
                struct ActionEntry
                {
                    enum EntryType
                    {
                        Entry_None = 0,
                        Entry_Event = 1,
                        Entry_Function = 2,
                        Entry_CFunction = 3
                    };
                    typedef void (*CFunctionPtr)(const ActionEntry&);

                    void SetAction(DisplayObject* pcharacter, const Value& v);

                    unsigned char unknown000[8];
                    EntryType Type;
                    Ptr<DisplayObject> pCharacter;
                    SPtr<Instances::fl_display::DisplayObject> pAS3Obj;
                    unsigned char unknown020[0x18];
                    Value Function;
                    CFunctionPtr CFunction;
                    Ptr<NotifyLoadInitC> pNLoadInitCL;
                };

                ActionEntry* InsertEmptyAction(ActionLevel lvl);
            };

            // src: PC_PDB_2019 0x1420ce460 (function name, parameter names); the library declares it force-inlined, written as the
            // plain keyword
            __forceinline void MovieRoot::ActionEntry::SetAction(DisplayObject* pcharacter, const Value& v)
            {
                Type = Entry_Function;
                pCharacter = pcharacter;
                Function = v;
                CFunction = 0;
                pAS3Obj = 0;
                pNLoadInitCL = 0;
            }

            // src: PDB 1.10.155 (class, base, members pAS3CollectiblePtr, pAS3RawPtr, pDispObj, pClassName, AppDomain and
            // Flags, GetAS3Root, GetAS3Obj)
            class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
            {
            public:
                MovieRoot* GetAS3Root() const;

                // the script object of the display object; a pointer with its low bit set is read without it
                Instances::fl_display::DisplayObject* GetAS3Obj() const;

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                GFx::DisplayObject* pDispObj;
                const char* pClassName;
                void* AppDomain;
                unsigned char Flags;
            };

            // src: PC_PDB_2019 0x1420a0940 (function name)
            // @f4-second-body 0x1420a0940
            MovieRoot* AvmDisplayObj::GetAS3Root() const
            {
                return static_cast<MovieRoot*>(pDispObj->pASRoot);
            }

            // src: PDB 1.10.155 (GetAS3Obj); the library declares it force-inlined and defines it after the class,
            // written as the plain keyword
            __forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
            {
                union
                {
                    unsigned __int64 bits;
                    Instances::fl_display::DisplayObject* ptr;
                } holder;

                holder.ptr = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.pObject;

                if (holder.bits & 1)
                    holder.bits -= 1;

                return holder.ptr;
            }

            // src: PDB 1.10.155 (class, base)
            class AvmInteractiveObj : public AvmDisplayObj
            {
            public:
                unsigned char unknown038[0x10];
            };

            // src: PDB 1.10.155 (class, bases)
            class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
            {
            };

            // src: PDB 1.10.155 (class, bases, members InitActionsExecuted and Flags, GetSprite, GetFrameScript,
            // QueueFrameScript)
            class AvmSprite : public AvmDisplayObjContainer, public AvmSpriteBase
            {
            public:
                GFx::Sprite* GetSprite() const { return static_cast<GFx::Sprite*>(pDispObj); }

                bool GetFrameScript(unsigned int frame, Value* pmethod);

                void QueueFrameScript(unsigned int frame);

                unsigned char unknown058[0x10];
                unsigned char Flags;
            };

            // src: PC_PDB_2019 0x1420c3630 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            void AvmSprite::QueueFrameScript(unsigned int frame)
            {
                Value method;

                if (GetFrameScript(frame, &method))
                {
                    GetAS3Root()->InsertEmptyAction(MovieRoot::AL_Frame)->SetAction(GetSprite(), method);
                }
            }

            // src: PC_PDB_2019 0x1420a63e0 (function name, parameter names)
            // @f4-second-body 0x1420a63e0
            bool AvmSprite::GetFrameScript(unsigned int frame, Value* pmethod)
            {
                if (GetAS3Obj())
                    return static_cast<Instances::fl_display::Sprite*>(GetAS3Obj())->GetFrameScript(frame, pmethod);

                return false;
            }
        }
    }
}
}   // namespace f4m_1420c3630

// @f4 0x1420c3a60
namespace f4m_1420c3a60 {
extern void FUN_1420c6890(void *);
namespace Scaleform {
class MemoryHeap {
public:
  struct Operations {
    void *previous[12];
    void (*free)(MemoryHeap *, void *);
  } *ops;
};
} // namespace Scaleform
extern Scaleform::MemoryHeap *DAT_146577eb0;
namespace Scaleform {
template <class T, int Stat> struct AllocatorDH {};
struct ArrayDefaultPolicy {};
template <class T, class A, class P> struct ArrayDataDH {};
template <class Data> class ArrayBase;
namespace GFx {
namespace AS3 {
struct WeakProxy {
  unsigned RefCount;
};
class Value {
public:
  unsigned Flags;
  WeakProxy *pWeakProxy;
  void *payload[2];
  void Assign(const Value &);
  enum Kind { kPrimitive, kLastPrimitive = 9 };
  Kind GetKind() const { return static_cast<Kind>(Flags & 31); }
  bool IsWeak() const { return static_cast<unsigned char>(Flags >> 9) & 1; }
  ~Value() {
    if (GetKind() > kLastPrimitive) {
      if (IsWeak()) {
        WeakProxy *proxy = pWeakProxy;
        if (!--proxy->RefCount)
          DAT_146577eb0->ops->free(DAT_146577eb0, proxy);
      } else
        FUN_1420c6890(this);
    }
  }
};
} // namespace AS3
} // namespace GFx
template <>
class ArrayBase<ArrayDataDH<GFx::AS3::Value, AllocatorDH<GFx::AS3::Value, 2>,
                            ArrayDefaultPolicy>> {
public:
  GFx::AS3::Value Pop();
};
namespace GFx {
namespace AS3 {
struct UI {
  struct Operations {
    void *base;
    void (*output)(UI *, int, const char *);
  } *ops;
};
class VM {
public:
  char vmState[0x20];
  UI *pUI;
};
class Multiname {
public:
  int Kind;
  void *Obj;
  Value Name;
};
namespace TR {
class State {
public:
  char registersAndPositions[0x38];
  ArrayBase<ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy>>
      OpStack;
};
class StackReader {
  VM &VMRef;
  State &StateRef;
  int Num;

protected:
  int Read(Multiname &obj) const;
};
// src: PC_PDB_2019 0x1420c3a60
int StackReader::Read(Multiname &obj) const {
  for (;;)
    switch (obj.Kind) {
    case 16:
      VMRef.pUI->ops->output(VMRef.pUI, 2,
                             "Reading chained multiname in itself.");
      break;

    default:
      return 0;
    case 1:
    case 9: {
      Value discarded = StateRef.OpStack.Pop();
    }
      return 1;

    case 5:
    case 13: {
      Value discarded = StateRef.OpStack.Pop();
    }
      {
        Value name = StateRef.OpStack.Pop();
        obj.Name.Assign(name);
      }
      return 2;

    case 6:
    case 14: {
      Value name = StateRef.OpStack.Pop();
      obj.Name.Assign(name);
    }
      return 1;
    }
}
} // namespace TR
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420c3a60
