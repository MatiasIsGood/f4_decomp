// src/f4staging/f4blk_142170000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x14217c920
namespace f4m_14217c920 {
// src: PC_PDB_2019 0x14217c920 (function name, parameter names, local names str, delimStr, delimiter, nlimit, src and substr)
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
    // the heap types, the data union, the constructor from a text and a length, the destructor, GetData, GetSize, ToCStr):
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

        String(const char*, unsigned __int64);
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

    private:
        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class template, the pointer handed out by the allocating calls, GetPtr, operator->)
    template <class Pointee>
    class Pickable
    {
    public:
        Pointee* GetPtr() const { return pV; }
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

        // src: PDB 1.10.155 (class, base, ToCStr, GetSize, IsEmpty)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            const char* ToCStr() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return pNode->Size == 0; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, the
        // assignment, AssignNode)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& other) { AssignNode(other.pNode); }

            // the new node held, the old one let go (the library's own force-inline marker)
            __forceinline void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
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

            struct ThunkInfo;
            class VM;
            class VMAppDomain;
            class StringManager;
            class ASRefCountCollector;
            class STPtr;

            // src: PDB 1.10.155 (class template, member RefCount, the state enumerators, the first three virtual slots,
            // AddRef, Release, IsRefCntZero, Increment, Decrement, SetState, ReleaseInternal); the reference count is the
            // low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals, the PDB lacks
            // the enumerators); the collector links before it are one gap; the strong pointer is a friend, as in the
            // library
            template <int Id>
            class RefCountBaseGC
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
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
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

            // src: PDB 1.10.155 (class template, member pObject, the constructors from a pointer and from a pickable
            // pointer, the destructor, SetPtr, the assignment from a pointer, GetPtr, operator->, operator*, the conversion
            // to a pointer, AddRef, Release); a pointer with its low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
                friend class Value;

            public:
                SPtr(Pointee* object = 0) : pObject(object) { AddRef(); }
                // taken over without a new reference
                SPtr(Pickable<Pointee> picked) : pObject(picked.GetPtr()) {}
                ~SPtr() { Release(); }

                SPtr& operator=(Pointee* object) { return SetPtr(object); }

                SPtr& SetPtr(Pointee* object)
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

                Pointee* GetPtr() const { return pObject; }
                Pointee* operator->() const { return pObject; }
                Pointee& operator*() const { return *pObject; }
                operator Pointee*() const { return pObject; }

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
                            pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

                mutable Pointee* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructor, the copy constructor, the destructor, operator!)
            class CheckResult
            {
            public:
                CheckResult(bool outcome) : Result(outcome) {}
                CheckResult(const CheckResult& source) : Result(source.Result) {}
                ~CheckResult() {}

                bool operator!() const { return !Result; }

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, its first base, member pVM, GetVM); the second base and the members before pVM are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetVM, GetStringManager); the members after the
            // traits pointer are one gap
            class Object : public GASRefCountBase
            {
            public:
                const Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const;
                StringManager& GetStringManager() const;

            private:
                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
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
            // constructor, the unions V1U, V2U and VU, the struct VStruct, the constructors from nothing, from a string
            // and from another value, the destructor, GetKind, IsWeakRef, IsRefCounted, IsString, IsUndefined, IsNull,
            // IsNullOrUndefined, IsObject, GetObjectA, Convert2String, Convert2Number, the three Assign forms and the one
            // from a strong pointer, the matching assignments, both Pick forms, AddRefInternal, ReleaseInternal,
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
                // the library's own force-inline marker
                __forceinline Value() : Flags(kUndefined) {}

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

                Object* GetObjectA() const { return value.VS._1.VObj; }

                bool IsNull() const
                {
                    const KindType kind = GetKind();
                    return (IsObject(kind) || IsString(kind)) && value.VS._1.VObj == 0;
                }

                static bool IsString(const KindType kind) { return kind == kString; }

                static bool IsUndefined(const KindType kind) { return kind == kUndefined; }

                bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }

                // the object kinds lie between the namespace and the thunk closure
                static bool IsObject(const KindType kind) { return kind > kNamespace && kind < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }

                CheckResult Convert2String(ASString&) const;
                CheckResult Convert2Number(double&) const;

                void Assign(const Value&);
                void Assign(const ASString&);
                void Assign(Object*);
                // the strong pointer's object
                template <class Held>
                void Assign(const SPtr<Held>& held) { Assign(held.GetPtr()); }

                Value& operator=(const Value& source) { Assign(source); return *this; }
                Value& operator=(const ASString& text) { Assign(text); return *this; }
                template <class Held>
                Value& operator=(const SPtr<Held>& held) { Assign(held); return *this; }

                void Pick(Object*);
                // the pickable pointer's object, taken over without a new reference
                template <class Held>
                void Pick(Pickable<Held> picked) { Pick(picked.GetPtr()); }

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

                    struct real_pcre;

                    // src: PDB 1.10.155 (class, base, members CompRegExp, MatchOffset, MatchLength, Pattern, IsGlobal,
                    // LastIndex, OptionFlags and HasNamedGroups, SetGlobal, GetMatchOffset, GetMatchLength, both sourceGet
                    // and both AS3exec forms)
                    class RegExp : public Instances::fl::Object
                    {
                    public:
                        void SetGlobal(bool flag) { IsGlobal = flag; }
                        long GetMatchOffset() { return MatchOffset; }
                        long GetMatchLength() { return MatchLength; }

                        void sourceGet(ASString& text);
                        void AS3exec(SPtr<Instances::fl::Object>&, const ASString&);

                        // the call forms returning their answer
                        ASString sourceGet()
                        {
                            ASString text(GetStringManager().CreateEmptyString());
                            sourceGet(text);
                            return text;
                        }
                        SPtr<Instances::fl::Object> AS3exec(const ASString& subject)
                        {
                            SPtr<Instances::fl::Object> found;
                            AS3exec(found, subject);
                            return found;
                        }

                        real_pcre* CompRegExp;
                        long MatchOffset;
                        long MatchLength;
                        Scaleform::String Pattern;
                        bool IsGlobal;
                        long LastIndex;
                        int OptionFlags;
                        bool HasNamedGroups;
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

            // src: PDB 1.10.155 (class, members StringManagerRef and CurrentDomain, GetStringManager, MakeArray, IsOfType,
            // GetCurrentAppDomain); the members between are gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                Pickable<Instances::fl::Array> MakeArray() const;

                bool IsOfType(const Value&, const char*, VMAppDomain&);

                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x188];
                SPtr<VMAppDomain> CurrentDomain;
                unsigned char unknown1a8[0x128];
            };

            // the header defines these after the classes they need
            inline VM& Object::GetVM() const
            {
                return GetTraits().GetVM();
            }

            // the library's own force-inline marker
            __forceinline StringManager& Object::GetStringManager() const
            {
                return GetVM().GetStringManager();
            }

            namespace InstanceTraits
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, StringSplit, AS3split); its base and members are left out
                    class String
                    {
                    public:
                        static Pickable<Instances::fl::Array> StringSplit(VM& vm, const ASString& str, const char* delimiters, unsigned long limit);
                        static void AS3split(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
                    };

                    // written after the Scaleform GFx 4.3 source: String.prototype.split; the receiver as a string cut at
                    // each match of a regular-expression delimiter, or else at each occurrence of the delimiter's text,
                    // into at most limit pieces
                    void String::AS3split(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
                    {
                        StringManager& strings = vm.GetStringManager();

                        ASString str = strings.CreateEmptyString();
                        if (!_this.Convert2String(str))
                            return;

                        // the delimiter argument
                        Value delimiter;
                        const char* searchText = 0;
                        if (argc >= 1 && !argv[0].IsNullOrUndefined())
                            delimiter = argv[0];

                        // the limit argument
                        unsigned long maxPieces = 0x7fffffff;
                        if (argc >= 2 && !argv[1].IsNullOrUndefined())
                        {
                            double nlimit;
                            if (!argv[1].Convert2Number(nlimit))
                                return;
                            maxPieces = (unsigned long)nlimit;
                        }

                        // a regular-expression delimiter matches globally
                        if (delimiter.IsObject() && vm.IsOfType(delimiter, "RegExp", vm.GetCurrentAppDomain()))
                        {
                            SPtr<Instances::fl::RegExp> regex = static_cast<Instances::fl::RegExp*>(delimiter.GetObjectA());
                            regex->SetGlobal(true);

                            ASString src = regex->sourceGet();
                            if (!src.IsEmpty())
                            {
                                SPtr<Instances::fl::Array> pieces = vm.MakeArray();

                                unsigned int pieceAt = 0;
                                unsigned int matches = 0;
                                while (regex->AS3exec(str) && matches++ < maxPieces)
                                {
                                    int matchAt = regex->GetMatchOffset();
                                    int matchLen = regex->GetMatchLength();
                                    Scaleform::String substr(str.ToCStr() + pieceAt, matchAt - pieceAt);
                                    pieces->PushBack(strings.CreateString(substr));
                                    pieceAt = matchAt + matchLen;
                                }
                                if (matches < maxPieces)
                                {
                                    Scaleform::String substr(str.ToCStr() + pieceAt, str.GetSize() - pieceAt);
                                    pieces->PushBack(strings.CreateString(substr));
                                }
                                result = pieces;
                                return;
                            }
                            // an empty pattern splits as an empty text
                            delimiter = src;
                        }

                        // any other delimiter as a text
                        ASString delimStr = strings.CreateEmptyString();
                        if (!delimiter.Convert2String(delimStr))
                            return;
                        searchText = delimStr.ToCStr();

                        result.Pick(StringSplit(vm, str, searchText, maxPieces));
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

            namespace Instances
            {
                namespace fl
                {
                    // @f4-second-body 0x1421a7df0
                    // written after the Scaleform GFx 4.3 source (the regular-expression source, which the unit includes
                    // after the string's and the array's): the pattern's text as an interned string
                    void RegExp::sourceGet(ASString& text)
                    {
                        text = GetStringManager().CreateString(Pattern);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14217c920

// @f4 0x14217cff0
namespace f4m_14217cff0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t unk00[3];
    uint32_t RefCount;

    void ReleaseNode();

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASStringManager {
public:
    uint64_t unk00[8];
    ASStringNode EmptyStringNode;
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }

    unsigned int GetLength() const;
    ASStringNode* SubstringNode(int start, int end) const;
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool v) : Result(v) {}
    operator bool() const { return Result; }
};

class StringManager {
public:
    uint64_t unk00[65];
    ASStringManager* pStringManager;

    ASString CreateEmptyString() {
        return ASString(&pStringManager->EmptyStringNode);
    }
};

struct ThunkInfo {
    uint64_t unk00[6];
};

class VM {
public:
    virtual ~VM();
    uint8_t unk08[8];
    StringManager& StringManagerRef;

    StringManager& GetStringManager() const { return StringManagerRef; }
};

class Value {
public:
    uint64_t unk00[4];

    CheckResult Convert2String(ASString& result) const;
    CheckResult Convert2Number(double& result) const;
    void Assign(const ASString& s);
};

namespace InstanceTraits {
namespace fl {

class Object {
public:
    uint64_t unk00[30];
};

class String : public Object {
public:
    static void AS3substr(
        const ThunkInfo& ti,
        VM& vm,
        const Value& _this,
        Value& result,
        unsigned int argc,
        const Value* argv);
};

static inline ASString SubstrHelper(StringManager& sm, const ASString& str, int start, int length) {
    if (length == 0) {
        return sm.CreateEmptyString();
    }
    if (start < 0) {
        start = 0;
    }
    const int curLen = static_cast<int>(str.GetLength());
    if (start >= curLen) {
        return sm.CreateEmptyString();
    }
    if (length < 0 || start + length > curLen) {
        length = curLen - start;
    }
    return ASString(str.SubstringNode(start, start + length));
}

// src: PC_PDB_2019 0x14217cff0
void String::AS3substr(
    const ThunkInfo& ti,
    VM& vm,
    const Value& _this,
    Value& result,
    unsigned int argc,
    const Value* argv)
{
    (void)ti;
    StringManager& sm = vm.GetStringManager();
    ASString thisStr = sm.CreateEmptyString();
    if (!_this.Convert2String(thisStr)) {
        return;
    }

    int length = -1;
    int start = 0;
    const unsigned int strLen = thisStr.GetLength();
    double startNumber;
    double lengthNumber;

    if (argc >= 1) {
        if (!argv[0].Convert2Number(startNumber)) {
            return;
        }
        start = (startNumber > static_cast<double>(strLen)) ? static_cast<int>(strLen) : static_cast<int>(startNumber);
        if (start < 0) {
            start += static_cast<int>(strLen);
        }
    }

    if (argc >= 2) {
        if (!argv[1].Convert2Number(lengthNumber)) {
            return;
        }
        length = (lengthNumber > static_cast<double>(strLen)) ? static_cast<int>(strLen) : static_cast<int>(lengthNumber);
        length = (length < 0) ? 0 : length;
    }

    result.Assign(SubstrHelper(sm, thisStr, start, length));
}

} // namespace fl
} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14217cff0
