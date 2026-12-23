// src/f4staging/f4blk_1421c0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1421cb190
namespace f4m_1421cb190 {
// src: PC_PDB_2019 0x1421cb190 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, union, member and method names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its virtual slots)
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
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class, Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (class, members, constructors, destructor, GetData, ToCStr, GetSize, Clear): a counted string
    // whose data pointer carries the heap type in its low two bits
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            static unsigned __int64 GetLengthFlagBit() { return static_cast<unsigned __int64>(1) << 63; }
            unsigned __int64 GetSize() const { return Size & ~GetLengthFlagBit(); }

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    Memory::Free(this);
                }
            }

            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        String();
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask)); }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }
        void Clear();

        unsigned __int64 HeapTypeBits;
    };

    // src: PDB 1.10.155 (class, members, the constructor with the heap, the destructor, GetLength, ToCStr, AppendChar, AppendString)
    class StringBuffer
    {
    public:
        StringBuffer(MemoryHeap* pheap = DAT_146577eb0);
        ~StringBuffer();

        const char* ToCStr() const { return pData ? pData : ""; }
        unsigned __int64 GetLength() const;
        void AppendChar(unsigned long ch);
        void AppendString(const char* text, __int64 length = -1);

        char* pData;
        unsigned __int64 Size;
        unsigned __int64 BufferSize;
        unsigned __int64 GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (members, the node with its manager)
    template <class Elem, int Id>
    struct AllocatorLH;

    template <class Elem, class Mapped, class HashFn>
    struct HashNode
    {
        struct NodeHashF;
        struct NodeAltHashF;

        Elem First;
        Mapped Second;
    };

    template <class Elem, class HashFn>
    struct HashsetCachedNodeEntry
    {
        bool IsEmpty() const { return NextInChain == -2; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        Elem Value;
    };

    // src: PDB 1.10.155 (members, TableType, ConstIterator, Iterator, both Begin, E)
    template <class Elem, class HashFn, class AltHashFn, class Alloc, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        class ConstIterator
        {
        public:
            ConstIterator(const HashSetBase* hash, __int64 index) : pHash(hash), Index(index) {}

            const Elem* operator->() const { return &pHash->E(Index).Value; }

            void operator++()
            {
                if (Index <= (__int64)pHash->pTable->SizeMask)
                {
                    ++Index;
                    while ((unsigned __int64)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    {
                        ++Index;
                    }
                }
            }

            bool IsEnd() const
            {
                return pHash == 0 || pHash->pTable == 0 || Index > (__int64)pHash->pTable->SizeMask;
            }

            const HashSetBase* pHash;
            __int64 Index;
        };

        class Iterator : public ConstIterator
        {
        public:
            Iterator(const HashSetBase* hash, __int64 index) : ConstIterator(hash, index) {}
        };

        Iterator Begin()
        {
            if (pTable == 0)
            {
                return Iterator(0, 0);
            }
            unsigned __int64 index = 0;
            while (index <= pTable->SizeMask && E(index).IsEmpty())
            {
                ++index;
            }
            return Iterator(this, index);
        }

        ConstIterator Begin() const { return const_cast<HashSetBase*>(this)->Begin(); }

        const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

        TableType* pTable;
    };

    template <class Elem, class HashFn, class AltHashFn, class Alloc, class Entry>
    class HashSet : public HashSetBase<Elem, HashFn, AltHashFn, Alloc, Entry>
    {
    };

    // src: PDB 1.10.155 (member, Begin)
    template <class Elem, class Mapped, class HashFn, class Alloc, class HashNodeType, class Entry, class Container>
    class Hash
    {
    public:
        typedef typename Container::ConstIterator ConstIterator;

        ConstIterator Begin() const { return mHash.Begin(); }

        Container mHash;
    };

    template <class Elem, class Mapped, class HashFn, int Id, class HashNodeType, class Entry>
    class HashLH
        : public Hash<Elem, Mapped, HashFn, AllocatorLH<Elem, Id>, HashNodeType, Entry,
                      HashSet<HashNodeType, typename HashNodeType::NodeHashF, typename HashNodeType::NodeAltHashF,
                              AllocatorLH<Elem, Id>, Entry> >
    {
    };

    namespace GFx
    {
        class ASStringManager;
        class ASString;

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

        // src: PDB 1.10.155 (class, members up to the empty node (gaps), EmptyStringNode, GetEmptyStringNode, CreateStringNode, CreateString)
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
            ASStringNode* CreateStringNode(const char* data);
            ASString CreateString(const char* str);

        private:
            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode, ToCStr, GetSize)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) { pNode = node; }

            ASStringNode* GetNode() const { return pNode; }
            const char* ToCStr() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }
        };

        // src: PDB 1.10.155 (class, base, the constructor from a node, the destructor, the assignment)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString& operator=(const ASString& other)
            {
                other.pNode->AddRef();
                pNode->Release();
                pNode = other.pNode;
                return *this;
            }
        };

        // src: PDB 1.10.155 (ASStringManager::CreateString(const char*): the new node wrapped in a string)
        inline ASString ASStringManager::CreateString(const char* str) { return ASString(CreateStringNode(str)); }

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, CreateString, CreateEmptyString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* str) const { return pStringManager->CreateString(str); }
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        // src: ASUtils::AS3: the URI encoders, free functions
        namespace ASUtils
        {
            namespace AS3
            {
                void EncodeURIComponent(const char* data, unsigned __int64 size, Scaleform::String& out, bool wide);
                void EncodeVar(const char* data, unsigned __int64 size, Scaleform::String& out, bool wide);
            }
        }

        namespace AS3
        {
            class Object;
            class Traits;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (enumeration, the count)
            enum BuiltinType
            {
                AS3Builtin_Count = 65
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, members StringManagerRef, GetStringManager); the members around it are gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x2c0];
            };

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

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* operator->() const { return pObject; }

                T* pObject;
            };

            class CheckResult;

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, Convert2String)
            class Value
            {
            public:
                CheckResult Convert2String(ASString& result) const;

            private:
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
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
                void* Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, the conversion to bool)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, members, DynAttrsKey, GetVM, DynAttrs)
            class Object : public GASRefCountBase
            {
            public:
                // src: PDB 1.10.155 (struct, members Flags and Name, GetName)
                struct DynAttrsKey
                {
                    struct HashFunctor;

                    const ASString& GetName() const { return Name; }

                    unsigned long Flags;
                    ASString Name;
                };

                typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor, 2,
                               HashNode<DynAttrsKey, Value, DynAttrsKey::HashFunctor>,
                               HashsetCachedNodeEntry<HashNode<DynAttrsKey, Value, DynAttrsKey::HashFunctor>,
                                                      HashNode<DynAttrsKey, Value, DynAttrsKey::HashFunctor>::NodeHashF> >
                    DynAttrsType;

                VM& GetVM() const { return pTraits->GetVM(); }
                const DynAttrsType* GetDynamicAttrs() const { return &DynAttrs; }

                SPtr<Traits> pTraits;
                DynAttrsType DynAttrs;
                void* pUserDataHolder;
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

                namespace fl_net
                {
                    // src: PDB 1.10.155 (class, base, toString)
                    class URLVariables : public fl::Object
                    {
                    public:
                        void toString(ASString& result);
                    };

                    // written after the Scaleform GFx 4.3 source: walks the dynamic properties and writes each as name=value
                    // (both URI-encoded, joined by an ampersand) into a buffer, then returns the buffer's text as the result
                    void URLVariables::toString(ASString& result)
                    {
                        StringBuffer sbuf;
                        const Object::DynAttrsType* dynAttrs = GetDynamicAttrs();
                        if (dynAttrs)
                        {
                            Object::DynAttrsType::ConstIterator it = dynAttrs->Begin();
                            for (; !it.IsEnd(); ++it)
                            {
                                const ASString& name = it->First.GetName();
                                const AS3::Value& asval = it->Second;

                                if (sbuf.GetLength() > 0)
                                {
                                    sbuf.AppendChar('&');
                                }
                                String res;
                                ASUtils::AS3::EncodeURIComponent(name.ToCStr(), name.GetSize(), res, true);
                                sbuf.AppendString(res.ToCStr(), res.GetSize());
                                sbuf.AppendChar('=');

                                ASString valueStr(GetVM().GetStringManager().CreateEmptyString());
                                if (asval.Convert2String(valueStr))
                                {
                                    res.Clear();
                                    ASUtils::AS3::EncodeVar(valueStr.ToCStr(), valueStr.GetSize(), res, true);
                                    sbuf.AppendString(res.ToCStr(), res.GetSize());
                                }
                            }
                        }
                        result = GetVM().GetStringManager().CreateString(sbuf.ToCStr());
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421cb190
