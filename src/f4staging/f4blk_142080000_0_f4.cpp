// src/f4staging/f4blk_142080000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x142080860
namespace f4m_142080860 {
// src: PC_PDB_2019 0x142080860 (function name, parameter names, the locals r and result)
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

    // src: PDB 1.10.155 (structs AtomicOpsRawBase, AtomicOpsRaw_4ByteImpl, AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>,
    // AtomicOpsRaw<4> and the class template AtomicOps with its ExchangeAdd_NoSync); the raw layers are the library's
    // atomic back ends, written with the intrinsic at the lowest level
    struct AtomicOpsRawBase
    {
    };

    struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
    {
        static long ExchangeAdd_NoSync(volatile long* target, long delta) { return _InterlockedExchangeAdd(target, delta); }
    };

    template <class Impl>
    struct AtomicOpsRaw_DefImpl : public Impl
    {
    };

    template <int Width>
    struct AtomicOpsRaw;

    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };

    template <class T>
    class AtomicOps
    {
    public:
        typedef AtomicOpsRaw<sizeof(T)> Raw;

        union ValueAndRaw
        {
            T asValue;
            long asRaw;
        };

        static T ExchangeAdd_NoSync(volatile T* target, T delta)
        {
            ValueAndRaw amount;

            amount.asValue = delta;
            amount.asRaw = Raw::ExchangeAdd_NoSync(target, amount.asRaw);
            return amount.asValue;
        }
    };

    // src: PDB 1.10.155 (function name): the C string length through the runtime's strlen
    inline unsigned __int64 SFstrlen(const char* text)
    {
        return strlen(text);
    }

    // src: PDB 1.10.155 (class, struct DataDesc with Release, GetLengthFlagBit and GetSize, the member union, the
    // constructors, the destructor, GetData, the conversion to a C string, ToCStr, GetSize, the struct InitStruct, the
    // heap type enumeration)
    class String
    {
    protected:
        struct DataDesc
        {
            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Memory::Free(this);
            }

            // the length flag is the top bit of the size (a literal shift, the PDB lacks the enumerator)
            static unsigned __int64 GetLengthFlagBit() { return static_cast<unsigned __int64>(1) << 63; }
            unsigned __int64 GetSize() const { return Size & ~GetLengthFlagBit(); }

            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        // the data pointer's low bits hold the heap type
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };

        typedef union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        } DataDescUnion;

        // the descriptor with the heap type bits cleared
        DataDesc* GetData() const
        {
            DataDescUnion word;

            word.pData = pData;
            word.HeapTypeBits = (word.HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask));
            return word.pData;
        }

    public:
        struct InitStruct
        {
            virtual ~InitStruct();
            virtual void InitString(char*, unsigned __int64) const = 0;
        };

        String();
        String(const char* first, const char* second, const char* third = 0);
        ~String() { GetData()->Release(); }

        operator const char*() const { return GetData()->Data; }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }
    };

    class StringBuffer;

    // src: PDB 1.10.155 (class, base InitStruct, the nested Sink with its DataType and SinkDataType, the constructor from a
    // sink, the destructor, InitString, Parse, FormatD1, FinishFormatD, GetStrSize, the member StrSize); the members between
    // are gaps
    class MsgFormat : private String::InitStruct
    {
    public:
        class Sink
        {
        public:
            enum DataType
            {
                tStr = 0,
                tStrBuffer = 1,
                tDataPtr = 2
            };

            union SinkDataType
            {
                SinkDataType(String& text) : pStr(&text) {}

                String* pStr;
                StringBuffer* pStrBuffer;
                unsigned char unknown000[0x10];
            };

            Sink(String& text) : Type(tStr), SinkData(text) {}

            DataType Type;
            SinkDataType SinkData;
        };

        MsgFormat(const Sink& out);
        virtual ~MsgFormat();
        virtual void InitString(char*, unsigned __int64) const;

        void Parse(const char* pattern);

        template <class Datum>
        void FormatD1(const Datum& arg);

        void FinishFormatD();

        unsigned __int64 GetStrSize() const { return StrSize; }

    private:
        unsigned char unknown008[0x8];
        unsigned __int64 StrSize;
        unsigned char unknown018[0x3e0];
    };

    // The formatter's one-argument Format and the AsString of a value, as the library's formatter header defines them
    // (templates outside the class): the value is formatted by the pattern "{0}" into a new String
    // src: PC_PDB_2019 0x142052150 and 0x1420521e0 (function name; the kept copies of the long and unsigned long instances)
    template <typename Datum>
    inline unsigned __int64 Format(const MsgFormat::Sink& out, const char* pattern, const Datum& arg)
    {
        MsgFormat formatter(out);

        formatter.Parse(pattern);
        formatter.FormatD1(arg);
        formatter.FinishFormatD();
        return formatter.GetStrSize();
    }

    // src: PC_PDB_2019 0x1420516c0 and 0x142051760 (function name; the kept copies of the long and unsigned long instances)
    template <typename Number>
    String AsString(const Number& number)
    {
        String text;

        Format(text, "{0}", number);
        return text;
    }

    // src: PDB 1.10.155 (function name): a C string followed by a String's text, as the library's header defines it
    inline String operator+(const char* head, const String& tail)
    {
        return String(head, tail);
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

        // src: PDB 1.10.155 (class, base, IsEmpty)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            bool IsEmpty() const { return pNode->Size == 0; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, the three
        // Append overloads, the two += and the two + operators)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& source) : ASConstString(source.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void Append(const char* text, unsigned __int64 length);
            void Append(const char* text) { Append(text, strlen(text)); }
            void Append(const ASString& tail);

            void operator+=(const char* text) { Append(text); }
            void operator+=(const ASString& tail) { Append(tail); }
            ASString operator+(const char* text) const;
            ASString operator+(const ASString& tail) const;
        };

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, CreateEmptyString, CreateString,
        // CreateConstString, CreateStringNode, CreateConstStringNode, GetEmptyStringNode)
        class ASStringManager
        {
            friend class ASString;

            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            unsigned char unknown090[0x10];

        public:
            // the shared empty string
            ASString CreateEmptyString() { return ASString(GetEmptyStringNode()); }

            // an interned string of a String's text
            ASString CreateString(const String& text) { return ASString(CreateStringNode(text.ToCStr(), text.GetSize())); }

            // an interned string over constant text the manager does not copy
            ASString CreateConstString(const char* text) { return ASString(CreateConstStringNode(text, SFstrlen(text), 0)); }

            ASStringNode* CreateStringNode(const char* text, unsigned __int64 length);
            ASStringNode* CreateConstStringNode(const char* text, unsigned __int64 length, unsigned long stringFlags);

            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, GetBuiltinNodeHolder,
        // GetBuiltin, CreateConstString, CreateString, CreateEmptyString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;

        public:
            const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin kind) const { return Builtins[kind]; }

            // a builtin's holder read as the string it holds
            const ASString& GetBuiltin(Builtin kind) const { return (const ASString&)GetBuiltinNodeHolder(kind); }

            ASString CreateConstString(const char* text) const { return pStringManager->CreateConstString(text); }
            ASString CreateString(const String& text) const { return pStringManager->CreateString(text); }
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VM;
            class WeakProxy;

            namespace Abc
            {
                // src: PDB 1.10.155 (enumeration and its enumerators)
                enum NamespaceKind
                {
                    NS_Undefined = -1,
                    NS_Public = 0,
                    NS_Protected = 1,
                    NS_StaticProtected = 2,
                    NS_Private = 3,
                    NS_Explicit = 4,
                    NS_PackageInternal = 5
                };
            }

            // src: PDB 1.10.155 (enumeration and the enumerators used here)
            enum BuiltinType
            {
                AS3Builtin_empty_ = 0,
                AS3Builtin_undefined = 1,
                AS3Builtin_null = 2
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, the first three virtual slots); the members after the virtual table pointer
            // are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x20];
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class, base, the virtual slots IsGlobal and GetName); its members are one gap
            class Traits : public GASRefCountBase
            {
            public:
                virtual bool IsGlobal() const;
                virtual ASString GetName() const = 0;

            private:
                unsigned char unknown028[0xa0];
            };

            // src: PDB 1.10.155 (class template, member pObject, operator*)
            template <class Pointee>
            class SPtr
            {
            public:
                Pointee& operator*() const { return *pObject; }

                Pointee* pObject;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits); the members after pTraits are one gap
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, the members Kind, IsInterface, VMRef and Uri, GetUri, GetKind); the
                    // members after Uri are one gap
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }
                        Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }

                    private:
                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;

                        VM& VMRef;
                        ASString Uri;
                        unsigned char unknown040[0x28];
                    };
                }
            }

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& source) : Result(source.Result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the kind enumerators, GetKind, GetObjectA,
            // AsNamespace, GetVTableInd, Convert2String, the unions Extra, V1U, V2U and VU with VU's conversion operators,
            // the struct VStruct)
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

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                // (the library's own force-inline marker)
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                Object* GetObjectA() const { return value.VS._1.VObj; }
                const Instances::fl::Namespace& AsNamespace() const { return *static_cast<const Instances::fl::Namespace*>(value); }
                long GetVTableInd() const { return value; }

                // Can throw exceptions: false when a script method of the object threw
                CheckResult Convert2String(ASString& result) const;

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its conversion operators)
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
                    operator long() const { return VS._1.VInt; }
                    operator Instances::fl::Namespace*() const { return VS._1.VNs; }

                    double VNumber;
                    VStruct VS;
                };

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (AS3::AsString of a namespace kind: the kind's name; no shared-map name)
            const char* FUN_142080ce0(const Abc::NamespaceKind kind);

            // src: PC_PDB_2019 0x142080860 (function name, parameter names, the locals r and result)
            // The text of a value for messages: the primitive kinds through the value's own string conversion, the
            // internal kinds as fixed words, an object or a class as its traits' name in brackets (a null one as "null"),
            // a namespace as its kind's name followed by its URI
            ASString AsString(const Value& value, StringManager& sm)
            {
                switch (value.GetKind())
                {
                case Value::kUndefined:
                case Value::kBoolean:
                case Value::kInt:
                case Value::kUInt:
                case Value::kNumber:
                case Value::kString:
                    {
                        ASString r = sm.CreateEmptyString();
                        value.Convert2String(r).DoNotCheck();
                        return r;
                    }
                case Value::kThunk:
                    return sm.CreateConstString("thunk");
                case Value::kThunkFunction:
                    return sm.CreateConstString("thunk function");
                case Value::kVTableInd:
                    return sm.CreateString("VTable ind: " + Scaleform::AsString(value.GetVTableInd()));
                case Value::kVTableIndClosure:
                    return sm.CreateConstString("VTableIndClosure");
                case Value::kFunction:
                    return sm.CreateConstString("function Function() {}");
                case Value::kObject:
                    if (value.GetObjectA())
                        return sm.CreateConstString("[object ") + value.GetObjectA()->GetTraits().GetName() + "]";
                    else
                        return sm.GetBuiltin(AS3Builtin_null);
                case Value::kClass:
                    if (value.GetObjectA())
                        return sm.CreateConstString("[class ") + value.GetObjectA()->GetTraits().GetName() + "]";
                    else
                        return sm.GetBuiltin(AS3Builtin_null);
                case Value::kNamespace:
                    {
                        const Instances::fl::Namespace& space = value.AsNamespace();
                        ASString result = sm.CreateConstString(FUN_142080ce0(space.GetKind()));

                        if (!space.GetUri().IsEmpty())
                        {
                            result += " ";
                            result += space.GetUri();
                        }
                        return result;
                    }
                case Value::kThunkClosure:
                    return sm.CreateConstString("ThunkClosure");
                default:
                    break;
                }

                return sm.CreateEmptyString();
            }
        }
    }
}
}   // namespace f4m_142080860
