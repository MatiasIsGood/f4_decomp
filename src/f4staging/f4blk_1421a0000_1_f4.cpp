// src/f4staging/f4blk_1421a0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include <stddef.h>

// @f4 0x1421a1490
namespace f4m_1421a1490 {
// src: PC_PDB_2019 0x1421a1490 (function name, parameter names, local names pstr, tmpStr and s2)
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

    template <class Operand>
    class AtomicOps
    {
    public:
        typedef AtomicOpsRaw<sizeof(Operand)> Raw;

        union ValueAndRaw
        {
            Operand asValue;
            long asRaw;
        };

        static Operand ExchangeAdd_NoSync(volatile Operand* target, Operand delta)
        {
            ValueAndRaw amount;

            amount.asValue = delta;
            amount.asRaw = Raw::ExchangeAdd_NoSync(target, amount.asRaw);
            return amount.asValue;
        }
    };

    // src: PDB 1.10.155 (class, the nested DataDesc with its members Size, RefCount and Data and its Release and GetSize,
    // the heap types, the data union, the constructor, the destructor, GetData, GetSize, ToCStr, Clear, AppendChar):
    // a counted string whose data pointer carries the heap type in its low two bits
    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                if (AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1 == 0)
                    Memory::Free(this);
            }

            // the top bit of the size marks a length equal to the size
            static unsigned __int64 GetLengthFlagBit() { return static_cast<unsigned __int64>(1) << 63; }
            unsigned __int64 GetSize() const { return Size & ~GetLengthFlagBit(); }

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

        typedef union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        } DataDescUnion;

        String();
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const
        {
            DataDescUnion word;

            word.pData = pData;
            word.HeapTypeBits = (word.HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask));
            return word.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }

        void Clear();
        void AppendChar(unsigned long);

    private:
        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (namespace, DecodeNextChar_Advance0)
    namespace UTF8Util
    {
        unsigned long DecodeNextChar_Advance0(const char**);

        // the next character; on the terminating null the position stays where it was
        inline unsigned long DecodeNextChar(const char** position)
        {
            unsigned long decoded = DecodeNextChar_Advance0(position);
            if (decoded == 0)
                (*position)--;
            return decoded;
        }
    }

    // src: PDB 1.10.155 (class template, the pointer handed out by the allocating calls, operator->)
    template <class Pointee>
    class Pickable
    {
    public:
        Pointee* operator->() const { return pV; }

    private:
        Pointee* pV;
    };

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (class template, Construct with a source): copies an element into raw storage
    template <class Elem>
    class ConstructorMov
    {
    public:
        static void Construct(void* place, const Elem& from)
        {
            ::new (place) Elem(from);
        }
    };

    // src: PDB 1.10.155 (struct template, the allocator with the heap of the address: its constructing base)
    template <class Elem, int StatTag>
    struct AllocatorDH : ConstructorMov<Elem>
    {
    };

    // src: PDB 1.10.155 (struct template, members Data, Size and Policy, ResizeNoConstruct)
    template <class Elem, class Alloc, class Growth>
    struct ArrayDataBase
    {
        typedef Elem ElemType;

        // resizes the storage; elements past the new size are destroyed, none are made
        void ResizeNoConstruct(const void*, unsigned __int64);

        Elem* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    // src: PDB 1.10.155 (struct template, base, member pHeap, PushBack)
    template <class Elem, class Alloc, class Growth>
    struct ArrayDataDH : ArrayDataBase<Elem, Alloc, Growth>
    {
        typedef ArrayDataBase<Elem, Alloc, Growth> Core;

        // one more element, copied in at the end
        void PushBack(const Elem& val)
        {
            Core::ResizeNoConstruct(pHeap, this->Size + 1);
            Alloc::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (class template, member Data, GetSize, PushBack)
    template <class Store>
    class ArrayBase
    {
    public:
        typedef typename Store::ElemType ElemType;

        unsigned __int64 GetSize() const { return Data.Size; }

        void PushBack(const ElemType& item) { Data.PushBack(item); }

        Store Data;
    };

    // src: PDB 1.10.155 (class template, base: the array with its own heap; the statistics id 2 is the default)
    template <class Elem, int StatTag = 2, class Growth = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<Elem, AllocatorDH<Elem, StatTag>, Growth> >
    {
    };

    // src: PDB 1.10.155 (class template)
    template <class Lookup>
    class FixedSizeHash
    {
    };

    // src: PDB 1.10.155 (struct template, members First and Second, the nested NodeRef with its members pFirst and
    // pSecond and its constructor, the nested NodeHashF and NodeAltHashF)
    template <class Lookup, class Mapped, class Hasher>
    struct HashNode
    {
        struct NodeHashF;
        struct NodeAltHashF;

        struct NodeRef
        {
            NodeRef(const Lookup& first, const Mapped& second) : pFirst(&first), pSecond(&second) {}

            const Lookup* pFirst;
            const Mapped* pSecond;
        };

        Lookup First;
        Mapped Second;
    };

    // src: PDB 1.10.155 (class template)
    template <class Bucket, class Hasher>
    class HashsetCachedNodeEntry
    {
    };

    // src: PDB 1.10.155 (class template, member pTable, TableType, Set)
    template <class Elem, class Hasher, class AltHasher, class Alloc, class Slot>
    class HashSetBase
    {
    public:
        struct TableType;

        template <class KeyRef>
        void Set(void*, const KeyRef&);

        TableType* pTable;
    };

    // src: PDB 1.10.155 (class template, base, member pHeap, Set)
    template <class Elem, class Hasher, class AltHasher, int StatTag, class Slot>
    class HashSetDH : public HashSetBase<Elem, Hasher, AltHasher, AllocatorDH<Elem, StatTag>, Slot>
    {
        void* pHeap;

    public:
        typedef HashSetBase<Elem, Hasher, AltHasher, AllocatorDH<Elem, StatTag>, Slot> Core;

        // the entry set in this hash's own heap
        template <class KeyRef>
        void Set(const KeyRef& entry)
        {
            Core::Set(pHeap, entry);
        }
    };

    // src: PDB 1.10.155 (class template, member mHash, Set)
    template <class Lookup, class Mapped, class Hasher, class Alloc, class Bucket, class Slot, class Holder>
    class Hash
    {
    public:
        // the item stored under the index, through a reference record
        void Set(const Lookup& index, const Mapped& item)
        {
            typename Bucket::NodeRef pair(index, item);
            mHash.Set(pair);
        }

        Holder mHash;
    };

    // src: PDB 1.10.155 (class template, base: the hash with its own heap; the statistics id 2 is the default)
    template <class Lookup, class Mapped, class Hasher = FixedSizeHash<Lookup>, int StatTag = 2,
              class Bucket = HashNode<Lookup, Mapped, Hasher>,
              class Slot = HashsetCachedNodeEntry<Bucket, typename Bucket::NodeHashF> >
    class HashDH : public Hash<Lookup, Mapped, Hasher, AllocatorDH<Lookup, StatTag>, Bucket, Slot,
                               HashSetDH<Bucket, typename Bucket::NodeHashF, typename Bucket::NodeAltHashF, StatTag, Slot> >
    {
    };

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

        // src: PDB 1.10.155 (class, base, ToCStr, GetSize)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            const char* ToCStr() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (class, member EmptyStringNode, GetEmptyStringNode, both CreateString, CreateStringNode); the
        // members before it are one gap
        class ASStringManager
        {
        public:
            // an interned string of a text and a length
            ASString CreateString(const char* text, unsigned __int64 length) { return ASString(CreateStringNode(text, length)); }
            // an interned string of a String's text
            ASString CreateString(const String& text) { return ASString(CreateStringNode(text.ToCStr(), text.GetSize())); }

            ASStringNode* CreateStringNode(const char*, unsigned __int64);

            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

        private:
            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, both CreateString,
        // CreateEmptyString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* text, unsigned __int64 length) const { return pStringManager->CreateString(text, length); }
            ASString CreateString(const String& text) const { return pStringManager->CreateString(text); }
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }

        private:
            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            class Traits;
            class WeakProxy;

            // src: PDB 1.10.155 (class template, member RefCount, the first three virtual slots); the collector links
            // before the count are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class, base); the members after the reference count are one gap
            class Object : public GASRefCountBase
            {
            private:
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
                    class Namespace;
                }
            }

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the kind enumerators, the union Extra with its
            // constructor, the unions V1U, V2U and VU, the struct VStruct, the constructor from a string, the copy
            // constructor, the destructor, GetKind, IsWeakRef, IsRefCounted, AddRefInternal, ReleaseInternal,
            // AddRefWeakRef, ReleaseWeakRef, AddRef, Release)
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

                // the library's own force-inline marker
                __forceinline Value(const Value& from)
                    : Flags(from.Flags)
                    , Bonus(from.Bonus)
                    , value(from.value)
                {
                    from.AddRef();
                }

                Value(const ASString&);

                ~Value()
                {
                    Release();
                }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                // the library declares GetKind force-inlined
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }

            private:
                void AddRefInternal() const;
                void ReleaseInternal();

                void AddRefWeakRef() const;
                void ReleaseWeakRef();

                // the library's own force-inline marker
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

                // the library's own force-inline marker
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

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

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
                    double VNumber;
                    VStruct VS;
                };

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (enumeration, enumerator AS3Builtin_empty_; 65 entries in all)
            enum BuiltinType
            {
                AS3Builtin_empty_ = 0
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            typedef ArrayDH<Value> ValueArray;

            namespace Impl
            {
                // src: PDB 1.10.155 (class, members Length, ValueHLowInd, ValueHHighInd, DefaultValue, ValueA and ValueH,
                // PushBack): the elements up to the first gap in an array, the rest in a hash by index
                class SparseArray
                {
                public:
                    void PushBack(const Value& v);

                private:
                    typedef HashDH<unsigned __int64, Value> IndexHash;

                    unsigned __int64 Length;
                    unsigned __int64 ValueHLowInd;
                    unsigned __int64 ValueHHighInd;
                    const Value DefaultValue;
                    ValueArray ValueA;
                    IndexHash ValueH;
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public Instance
                    {
                    };

                    // src: PDB 1.10.155 (class, base, member SA, PushBack)
                    class Array : public Instances::fl::Object
                    {
                    public:
                        // the library's own force-inline marker
                        __forceinline void PushBack(const Value& v) { SA.PushBack(v); }

                    private:
                        Impl::SparseArray SA;
                    };
                }
            }

            // src: PDB 1.10.155 (class, member StringManagerRef, GetStringManager, MakeArray); the members around it
            // are gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                Pickable<Instances::fl::Array> MakeArray() const;

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x2b8];
            };

            namespace InstanceTraits
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, StringSplit); its base and members are left out
                    class String
                    {
                    public:
                        static Pickable<Instances::fl::Array> StringSplit(VM& vm, const ASString& str, const char* delimiters, unsigned long limit);
                    };

                    // a piece of a C string as an interned string: up to the end pointer, or the whole rest without
                    // one; empty when the piece has no characters
                    static ASString CreateStringFromCStr(StringManager& strings, const char* first, const char* last = 0)
                    {
                        int length = (last == 0) ? (int)strlen(first) : int(last - first);
                        if (length < 0)
                            length = 0;
                        if (length > 0)
                            return strings.CreateString(first, length);
                        return strings.CreateEmptyString();
                    }

                    // written after the Scaleform GFx 4.3 source: the string cut at every occurrence of the delimiter
                    // text into at most limit pieces; no delimiter gives the whole string, an empty one every character
                    Pickable<Instances::fl::Array> String::StringSplit(VM& vm, const ASString& str, const char* delimiters, unsigned long limit)
                    {
                        Pickable<Instances::fl::Array> pieces = vm.MakeArray();

                        const char* delims = delimiters;
                        const char* pstr = str.ToCStr();

                        unsigned long textChar, delimChar;

                        if (delims == 0)
                        {
                            pieces->PushBack(Value(str));
                        }
                        else if (*delims == 0)
                        {
                            if (str.GetSize() == 0)
                                pieces->PushBack(str);
                            else
                            {
                                Scaleform::String tmpStr;

                                while ((textChar = UTF8Util::DecodeNextChar(&pstr)) != 0)
                                {
                                    tmpStr.Clear();
                                    tmpStr.AppendChar(textChar);
                                    pieces->PushBack(Value(vm.GetStringManager().CreateString(tmpStr)));
                                }
                            }
                        }
                        else
                        {
                            unsigned long made = 0;
                            const char* pieceStart = pstr;

                            for (;;)
                            {
                                const char* s2 = delims;
                                const char* pieceEnd = pstr;
                                const char* before = pstr;
                                const char* retry = 0;

                                // compare the text at this position with the delimiter
                                for (;;)
                                {
                                    before = pstr;
                                    textChar = UTF8Util::DecodeNextChar(&pstr);
                                    delimChar = UTF8Util::DecodeNextChar(&s2);
                                    if (!retry)
                                        retry = pstr;
                                    if (textChar == 0 || delimChar == 0)
                                    {
                                        break;
                                    }
                                    if (textChar != delimChar)
                                    {
                                        pstr = retry;
                                        break;
                                    }
                                }
                                if (delimChar == 0)
                                {
                                    if (made >= limit) break;
                                    pieces->PushBack(Value(CreateStringFromCStr(vm.GetStringManager(), pieceStart, pieceEnd)));
                                    pstr = pieceStart = before;
                                    ++made;
                                }
                                if (textChar == 0)
                                {
                                    if (made < limit)
                                    {
                                        if (delimChar == 0)
                                            pieces->PushBack(Value(CreateStringFromCStr(vm.GetStringManager(), pieceStart, pieceEnd)));
                                        else
                                            pieces->PushBack(Value(CreateStringFromCStr(vm.GetStringManager(), pieceStart)));
                                    }
                                    break;
                                }
                            }
                        }

                        return pieces;
                    }
                }
            }

            namespace Impl
            {
                // @f4-second-body 0x14219ad70
                // written after the Scaleform GFx 4.3 source (the array's source, which the unit includes after the
                // string's): the value appended at the end, into the array part while there is no gap, else into the hash
                void SparseArray::PushBack(const Value& v)
                {
                    if (Length == ValueA.GetSize())
                    {
                        ValueA.PushBack(v);
                    }
                    else
                    {
                        ValueHHighInd = Length;
                        ValueH.Set(ValueHHighInd, v);
                    }

                    ++Length;
                }
            }
        }
    }
}
}   // namespace f4m_1421a1490

// @f4 0x1421a1c10
namespace f4m_1421a1c10 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421a1c10
typedef __int64 ptrdiff_t;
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
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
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
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
};
class StringDataPtr
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
                  class AltHashF = HashF,
                  int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
enum PickType { PickValue };
template <typename T>
class Pickable
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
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
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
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
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    ~SPtr()
    {
        Release();
    }
public:
    ObjType* operator->() const
    {
        return pObject;
    }
    operator ObjType*() const
    {
        return pObject;
    }
private:
    void Release()
    {
        if (pObject)
        {
            if ((Scaleform::UPInt)pObject & 1)
                pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct TypeInfo
{
};
struct ThunkInfo;
struct ClassInfo
{
};
namespace Abc
{
    typedef SInt32 SInd;
    class MiInd
    {
    };
    class MbiInd
    {
    };
}
}}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class GlobalObject;
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class CheckResult
{
};
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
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
    ~Value()
    {
        Release();
    }
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void ReleaseInternal();
    void ReleaseWeakRef();
    inline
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
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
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
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    VU      value;
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(SPInt ind)
    : Index(ind)
    {
    }
public:
    UInt32 Get() const
    {
        return static_cast<UInt32>(Index);
    }
protected:
    SPInt Index;
};
class GlobalSlotIndex
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    template <typename T> friend class SPtr;
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum
    {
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
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
    unsigned Decrement() const
    {;
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void ReleaseInternal() const;
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC() ;
private:
    void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class NamespaceInfo
{
};
class NamespaceSetInfo
{
};
enum MultinameKindBits
{
    MN_NS_Mask      = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime   = 0x01,
    MN_NS_Multi     = 0x02,
    MN_NameLate     = 0x04,
    MN_Attr         = 0x08
};
enum MultinameKind
{
    MN_QName        = MN_NS_Qualified,
    MN_QNameA       = MN_NS_Qualified | MN_Attr,
    MN_RTQName      = MN_NS_Runtime,
    MN_RTQNameA     = MN_NS_Runtime | MN_Attr,
    MN_RTQNameL     = MN_NS_Runtime | MN_NameLate,
    MN_RTQNameLA    = MN_NS_Runtime | MN_NameLate | MN_Attr,
    MN_Multiname    = MN_NS_Multi,
    MN_MultinameA   = MN_NS_Multi | MN_Attr,
    MN_MultinameL   = MN_NS_Multi | MN_NameLate,
    MN_MultinameLA  = MN_NS_Multi | MN_NameLate | MN_Attr,
    MN_Typename     = 0x10,
    MN_Invalid      = 0x20
};
class Multiname
{
public:
    SInd            Ind;
    SInd            NextIndex;
    SInd            NameIndex;
    MultinameKind   Kind;
};
class StringView
{
};
class ConstPool : public NewOverrideBase<StatMV_VM_AbcConstPool_Mem>
{
public:
    typedef ArrayLH_POD<SInt32, StatMV_VM_AbcConstPool_Mem> IntType;
    typedef ArrayLH_POD<UInt32, StatMV_VM_AbcConstPool_Mem> UIntType;
    typedef ArrayLH<Multiname, StatMV_VM_AbcConstPool_Mem> MultinamesType;
    typedef ArrayLH<StringView, StatMV_VM_AbcConstPool_Mem> StringsType;
    typedef ArrayLH<NamespaceInfo, StatMV_VM_AbcConstPool_Mem> NamespaceType;
    typedef ArrayLH_POD<NamespaceSetInfo, StatMV_VM_AbcConstPool_Mem> NamespaceSetType;
public:
    const Multiname& GetMultiname(UPInt ind) const
    {
        return const_multiname[ind];
    }
private:
    UInt32              DoubleCount;
    const UInt8*        Doubles;
    IntType             ConstInt;
    UIntType            ConstUInt;
    StringsType         ConstStr;
    NamespaceType       ConstNamespace;
    NamespaceSetType    const_ns_set;
    MultinamesType      const_multiname;
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
    class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class MethodTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class TraitInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class TraitTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    typedef ArrayLH_POD<SInd, StatMV_VM_AbcFile_Mem> ObjectTraits;
private:
    ObjectTraits obj_traits;
};
class HasCode : public HasTraits
{
private:
    SInd    method_info_ind;
};
class Instance : public HasCode
{
public:
    class Interfaces : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
    {
    public:
        UPInt GetSize() const
        {
            return info.GetSize();
        }
        const Multiname& GetName(const ConstPool& cp, AbsoluteIndex ind) const;
    private:
        ArrayLH_POD<int, StatMV_VM_AbcFile_Mem> info;
    };
public:
    const Interfaces& GetInterfaces() const
    {
        return implemented_interfaces;
    }
private:
    UInt8       flags;
    SInd        name_ind;
    SInd        super_name_ind;
    Interfaces  implemented_interfaces;
};
class StaticInfo : public HasCode
{
};
class ClassInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    const Instance& GetInstanceInfo() const
    {
        return inst_info;
    }
private:
    Instance    inst_info;
};
class ClassTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class ScriptInfo : public HasCode
{
};
class MethodBodyInfo : public HasTraits
{
};
class MethodBodyTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class File : public NewOverrideBase<StatMV_VM_AbcFile_Mem>, public RefCountImpl
{
public:
    const ConstPool& GetConstPool() const
    {
        return Const_Pool;
    }
private:
    UInt32          DataSize;
    String          Source;
    UInt16          MinorVersion;
    ConstPool       Const_Pool;
};
inline
const Multiname& Instance::Interfaces::GetName(const ConstPool& cp, AbsoluteIndex ind) const
{
    return cp.GetMultiname(info[ind.Get()]);
}
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable;
class SlotInfo
{
public:
    enum
    {
        aReadOnlyOffset     = 0,
        aDontEnumOffset     = 1,
        aDontDeleteOffset   = 2,
        aInternalOffset     = 3,
        aCppBindingOffset   = 4,
        aBindingTypeOffset  = 5,
        aValueIndOffset     = 9
    };
    enum Attribute
    {
        aNone       = 0,
        aReadOnly   = 1 << aReadOnlyOffset,
        aDontEnum   = 1 << aDontEnumOffset,
        aDontDelete = 1 << aDontDeleteOffset,
        aInternal   = 1 << aInternalOffset,
        aCppBinding = 1 << aCppBindingOffset
    };
public:
    enum BindingType
    {
        BT_Unknown = 0,
        BT_ValueArray,
        BT_Value,
        BT_ObjectAS,
        BT_ObjectCpp,
        BT_Boolean,
        BT_Int,
        BT_UInt,
        BT_Number,
        BT_String,
        BT_ConstChar,
        BT_Code,
        BT_Get,
        BT_Set,
        BT_GetSet
    };
};
}}}
namespace Scaleform {
template<class T> class AutoPtr
{
private:
    T*   pObject;
    bool Owner;
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XMLList;
}}
class VMFile;
class NamespaceSet : public GASRefCountBase
{
};
class Multiname
{
public:
    Multiname(VMFile& file, const Abc::Multiname& mn);
private:
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};
class PropRef
{
};
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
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
    Traits_DisplayObject_End, Traits_ByteArray, Traits_Vector_int, Traits_Vector_uint, Traits_Vector_double, Traits_Vector_String
};
namespace Instances
{
    namespace fl
    {
        class GlobalObjectCPP;
    }
}
namespace InstanceTraits
{
    class UserDefined;
}
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
    virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
    virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
    virtual CheckResult DeleteProperty(const Multiname& prop_name);
    virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
    virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
    virtual void AS3Constructor(unsigned argc, const Value* argv);
    virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall = false) = 0;
    virtual void InitInstance(bool  = false) ;
public:
    virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v,
        SlotInfo::Attribute a = SlotInfo::aNone);
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
public:
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    VM& GetVM() const;
public:
    virtual PropRef FindDynamicSlot(const Multiname& mn);
public:
    virtual const SlotInfo* InitializeOnDemand(
        const SlotInfo* si,
        const ASString& name,
        const Instances::fl::Namespace& ns,
        UPInt& index);
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
class Class : public Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair
    {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
namespace Instances
{
    namespace fl
    {
        class GlobalObjectScript;
    }
}
class Traits : public GASRefCountBase, public Slots
{
public:
    virtual bool IsGlobal() const;
public:
    enum QNameFormat { qnfWithColons, qnfWithDot };
    virtual ASString GetName() const = 0;
    virtual ASString GetQualifiedName(QNameFormat f = qnfWithColons) const = 0;
public:
    virtual unsigned GetFixedMemSize() const;
public:
    VM& GetVM() const
    {
        return *pVM;
    }
    virtual VMAbcFile* GetFilePtr() const;
public:
    virtual CheckResult SetupSlotValues(Object& ) const;
    virtual Instances::fl::GlobalObjectScript* GetGlobalObjectScript() const;
protected:
    virtual void InitOnDemand() const;
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    enum {
        ArrayLikeOffset = 0,
        ObjectTypeOffset = 1,
        IsInterfaceOffset = 2,
        HasTailOffset = 3,
        IsAbcObjectOffset = 4,
        IsClassOffset = 5,
        IsFinalOffset = 6,
        TmpBitOffset = 7,
    };
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
    SPtr<Class>         pConstructor;
    SPtr<const Traits>  pParent;
    mutable AutoPtr<VTable> pVTable;
    ScopeStackType      InitScope;
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    public:
        InstanceTraits::Traits& GetInstanceTraits() const
        {
            return *ITraits;
        }
    private:
        SPtr<InstanceTraits::Traits> ITraits;
    };
}
inline
VM& Object::GetVM() const
{
    return GetTraits().GetVM();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    public:
        virtual void MakeObject(Value& result, Traits& t);
        virtual void AS3Constructor(const AS3::Traits& , const Value& _this, unsigned argc, const Value* argv) const;
        virtual bool SupportsInterface(const Traits&) const;
    private:
        SPtr<Instances::fl::Namespace> Ns;
    };
    class CTraits : public Traits
    {
    private:
        const ClassInfo& CI;
        ArrayLH<Multiname> ImplementsInterfaces;
    };
    class RTraits : public Traits
    {
    private:
        ASString Name;
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
public:
    typedef Value ValueType;
protected:
    ValueType*  pCurrent;
    ValueType*  pStack;
};
class ValueStack : public VSBase
{
public:
    struct Page
    {
    };
private:
    Page*   pCurrentPage;
    Page*   pReserved;
};
class VRFBase
{
public:
    typedef Value ValueType;
protected:
    UInt16      ReservedNum;
    ValueType*  pRF;
};
class ValueRegisterFile : public VRFBase
{
public:
    struct Page
    {
    };
private:
    UInt16      MaxReservedPageSize;
    Page*       pCurrentPage;
    Page*       pReserved;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
template<class C, int SID = Stat_Default_Mem>
class AbcMultinameHash
{
};
class VMFile : public GASRefCountBase
{
public:
    VMAppDomain& GetAppDomain() const
    {
        return *AppDomain;
    }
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
class VMAbcFile : public VMFile
{
public:
    const Abc::ConstPool&       GetConstPool() const  { return File->GetConstPool(); }
private:
    Ptr<Abc::File>  File;
};
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
};
class XMLSupport : public GASRefCountBase
{
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
    friend class Instances::fl::GlobalObjectScript;
public:
    virtual ~VM();
public:
    enum ErrorID
    {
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
    const ClassTraits::Traits* GetRegisteredClassTraits(const Multiname& mn, VMAppDomain& appDomain);
public:
    class Error
    {
    };
private:
    int ExecuteCode(unsigned max_stack_depth = 1);
public:
    typedef ValueStack OpStackType;
    typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType;
public:
    bool IsException() const
    {
        return HandleException;
    }
private:
    class GCGuard
    {
    };
private:
    bool                InDestructor;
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
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
template <typename T, size_t N, typename R, typename A0>
struct ThunkFunc1
{
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class GlobalObject : public Instances::fl::Object
    {
    };
    class GlobalObjectScript : public GlobalObject
    {
        friend class InstanceTraits::UserDefined;
    public:
        virtual void Execute();
    public:
        bool IsInitialized() const
        {
            return Initialized;
        }
    public:
        VMAbcFile& GetFile() const;
    private:
        void InitOnDemand();
    private:
        bool Initialized;
    };
}}
namespace InstanceTraits { namespace fl
{
    class GlobalObject : public CTraits
    {
    };
    class GlobalObjectScript : public GlobalObject
    {
    public:
        VMAbcFile& GetFile() const
        {
            return *File;
        }
    private:
        SPtr<VMAbcFile> File;
    };
}}
namespace Instances { namespace fl
{
    inline
    VMAbcFile& GlobalObjectScript::GetFile() const
    {
        return static_cast<const InstanceTraits::fl::GlobalObjectScript&>(GetTraits()).GetFile();
    }
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class UserDefined : public RTraits
    {
    public:
        virtual bool SupportsInterface(const Traits&) const;
    public:
        VMAbcFile& GetFile() const;
        Instances::fl::GlobalObjectScript& GetScript() const;
    private:
        SPtr<Instances::fl::GlobalObjectScript> Script;
        const Abc::ClassInfo& class_info;
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
// @f4-second-body 0x142194cf0
    void GlobalObjectScript::InitOnDemand()
    {
        if (!Initialized)
        {
            Execute();
            if (GetVM().IsException())
                return;
            GetVM().ExecuteCode();
        }
    }
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    bool UserDefined::SupportsInterface(const Traits& itraits) const
    {
        const Abc::Instance::Interfaces& interfaces = class_info.GetInstanceInfo().GetInterfaces();
        VM& vm = GetVM();
        const UPInt size = interfaces.GetSize();
        for (UPInt i = 0; i < size; i++)
        {
            const Multiname interfaceMN(GetFile(), interfaces.GetName(GetFile().GetConstPool(), AbsoluteIndex(i)));
            const ClassTraits::Traits* ctr = vm.GetRegisteredClassTraits(interfaceMN, GetFile().GetAppDomain());
			if (ctr)
			{
				InstanceTraits::Traits& itr = ctr->GetInstanceTraits();
				if (&itr == &itraits)
					return true;
				if (itr.SupportsInterface(itraits))
					return true;
			}
        }
        return false;
    }
// @f4-second-body 0x142192620
    VMAbcFile& UserDefined::GetFile() const
    {
        return GetScript().GetFile();
    }
// @f4-second-body 0x1421941f0
    Instances::fl::GlobalObjectScript& UserDefined::GetScript() const
    {
        if (!Script->IsInitialized())
            Script->InitOnDemand();
        return *Script;
    }
}
}}}
}   // namespace f4m_1421a1c10

// @f4 0x1421a1f80
namespace f4m_1421a1f80 {
namespace Scaleform {
class MemoryHeap;
class StringBuffer {
public:
  char *pData;
  size_t Size, BufferSize, GrowSize;
  bool LengthIsSize;
  MemoryHeap *pHeap;
  const char *ToCStr() const { return pData ? pData : ""; }
  size_t GetSize() const { return Size; }
  StringBuffer(MemoryHeap *);
  ~StringBuffer();
  void AppendString(const char *, __int64 = -1);
};
namespace GFx {
struct ASStringNode {
  const char *pData;
  void *pManager;
  ASStringNode *pNext;
  unsigned RefCount, HashFlags, Size;
  void ReleaseNode();
};
class ASString {
public:
  ASStringNode *pNode;
  ASString(ASStringNode *node) : pNode(node) { ++pNode->RefCount; }
  ASString(const ASString &other) : pNode(other.pNode) { ++pNode->RefCount; }
  ~ASString() {
    ASStringNode *n = pNode;
    if (!--n->RefCount)
      n->ReleaseNode();
  }
};
class ASStringManager {
public:
  ASStringNode *CreateConstStringNode(const char *, size_t, unsigned long);
  ASStringNode *CreateStringNode(const char *, size_t);
};
namespace AS3 {
extern void FUN_1420c6890(void *);
extern void FUN_1420c6790(void *);
class Value;
extern void FUN_142065bd0(Value *, const ASString &);
class Value {
public:
  unsigned Flags;
  void *Bonus;
  ASStringNode *object;
  void *extra;
  Value() : Flags(0), Bonus(0) {}
  Value(const ASString &s) { FUN_142065bd0(this, s); }

private:
  void ReleaseWeakRef();

public:
  enum ValueKind { Uninitialized, LastPrimitive = 9 };
  ValueKind Kind() const { return (ValueKind)(Flags & 31); }
  ~Value() {
    if (Kind() > LastPrimitive) {
      if (static_cast<unsigned char>(Flags >> 9) & 1)
        ReleaseWeakRef();
      else
        FUN_1420c6890(this);
    }
  }
  bool NullOrUndefined() const {
    unsigned kind = Flags & 31;
    return !kind || ((kind - 12 <= 3 || kind == 10) && !object);
  }
};
namespace Instances {
namespace fl {
class Namespace {
public:
  char gcState[32];
  unsigned RefCount;
  void Release() {
    if (!(reinterpret_cast<size_t>(this) & 1) && (RefCount & 0x3fffff)) {
      --RefCount;
      FUN_1420c6790(this);
    }
  }
};
} // namespace fl
} // namespace Instances
struct NamespacePtr {
  Instances::fl::Namespace *ptr;
  ~NamespacePtr() {
    if (ptr)
      ptr->Release();
  }
};
class Multiname {
  unsigned Kind;
  NamespacePtr Obj;
  Value Name;

public:
  Multiname(Instances::fl::Namespace &, const Value &);
};
class StringManager {
public:
  char strings[520];
  ASStringManager *manager;
  ASStringManager &GetManager() const { return *manager; }
};
class VM {
public:
  char beforeStrings[16];
  StringManager *strings;
  StringManager &GetStringManager() const { return *strings; }
  char state[24];
  MemoryHeap *heap;
  char internals[0x1a8 - 0x38];
  Instances::fl::Namespace *publicNamespace;
};
class CheckResult {
public:
  bool Result;
  ~CheckResult() {}
};
extern CheckResult ExecutePropertyUnsafe(VM &, const Multiname &, const Value &,
                                         Value &, unsigned, const Value *);
extern ASString AsString(const Value &, StringManager &);
extern __int64 FUN_142161fd0(const void *, const size_t &);
struct SparseArray {
  size_t Length, ValueHLowInd, ValueHHighInd;
  Value DefaultValue;
  struct {
    Value *data;
    size_t size;
    size_t capacity;
    void *policy;
  } ValueA;
  struct Node {
    size_t key;
    Value value;
    char metadata[16];
  };
  struct Table {
    char header[32];
    Node entries[1];
  };
  struct {
    Table *table;
    void *heap;
  } ValueH;
  const Value &Get(size_t index) const {
    if (index < ValueA.size)
      return ValueA.data[index];
    if (index >= ValueHLowInd && index <= ValueHHighInd) {
      __int64 slot = FUN_142161fd0(&ValueH, index);
      if (slot >= 0) {
        Node *n = &ValueH.table->entries[slot];
        if (n) {
          const Value *v = &n->value;
          if (v)
            return *v;
        }
      }
    }
    return DefaultValue;
  }
};
namespace Instances {
namespace fl {
class Array {
  char objectData[40];
  struct Traits {
    char state[128];
    VM *vm;
  } *traits;
  char instanceData[16];
  SparseArray SA;
  VM &GetVM() const { return *traits->vm; }

protected:
  ASString ToLocaleStringInternal() const;
};
// src: PC_PDB_2019 0x1421a1f80
ASString Array::ToLocaleStringInternal() const {
  StringBuffer buff(GetVM().heap);
  for (size_t i = 0; i < SA.Length; ++i) {
    if (i)
      buff.AppendString(",");
    const Value &value = SA.Get(i);
    if (value.NullOrUndefined())
      continue;
    Multiname prop_name(
        *GetVM().publicNamespace,
        Value(ASString(
            GetVM().GetStringManager().GetManager().CreateConstStringNode(
                "toLocaleString", 14, 0))));
    Value r;
    if (!ExecutePropertyUnsafe(GetVM(), prop_name, value, r, 0, 0).Result)
      break;
    if (r.Kind() == 10)
      buff.AppendString(ASString(r.object).pNode->pData);
    else
      buff.AppendString(AsString(r, GetVM().GetStringManager()).pNode->pData);
  }
  return ASString(GetVM().GetStringManager().GetManager().CreateStringNode(
      buff.ToCStr(), buff.GetSize()));
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421a1f80
