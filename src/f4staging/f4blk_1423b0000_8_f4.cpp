// src/f4staging/f4blk_1423b0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>

// @f4 0x1423b8060
namespace f4m_1423b8060 {
// src: PC_PDB_2019 0x14225f300 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, members pData and Size, the constructors from a pointer and a length and from a text)
    class StringDataPtr
    {
    public:
        StringDataPtr(const char* pstr, size_t sz) : pStr(pstr), Size(sz) {}
        StringDataPtr(const char* pstr) : pStr(pstr), Size((pstr != 0) ? strlen(pstr) : 0) {}

        const char* pStr;
        size_t Size;
    };

    // src: PDB 1.10.155 (class and its virtual slots; the slots before Realloc are named by their offset)
    class MemoryHeap
    {
    public:
        virtual void unknown000();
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
        virtual void* Realloc(void* oldPtr, size_t newSize) = 0;
        virtual void Free(void* ptr) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class, the static release entry point)
    class Memory
    {
    public:
        static void Free(void* ptr) { DAT_146577eb0->Free(ptr); }
    };

    // src: PDB 1.10.155 (class, members pData and HeapTypeBits, DataDesc with Size, RefCount, Data, AddRef and Release,
    // GetData, ToCStr, GetSize, the destructor)
    class String
    {
    public:
        struct DataDesc
        {
            void AddRef() { _InterlockedIncrement(&RefCount); }
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    Memory::Free(this);
                }
            }

            // the top bit of the size word flags a counted length (a literal, the PDB lacks the enumerator)
            size_t GetSize() const { return Size & ~(static_cast<size_t>(1) << 63); }

            size_t Size;
            volatile long RefCount;
            char Data[1];
        };

        String();
        ~String() { GetData()->Release(); }

        void Clear();
        void AppendChar(unsigned long ch);
        void operator+=(const String& src);

        // the two low bits of the pointer word carry the heap type (literals, the PDB lacks the enumerator)
        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<size_t>(3)); }
        const char* ToCStr() const { return GetData()->Data; }
        size_t GetSize() const { return GetData()->GetSize(); }

    private:
        union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class, the string with its own heap: same layout)
    class StringLH : public String
    {
    };

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct template, the allocator argument)
    template <class T, int StatTag>
    struct AllocatorGH
    {
        // the elements are destroyed from the last to the first
        static void DestructArray(T* pdata, size_t count)
        {
            pdata += count - 1;
            for (size_t i = 0; i < count; ++i, --pdata)
            {
                pdata->~T();
            }
        }

        static void Free(void* p)
        {
            if (p)
                Memory::Free(p);
        }
    };

    // unused here
    template <class T, class AllocType, class Policy>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) { Policy_.Capacity = 0; }

        ~ArrayDataBase()
        {
            AllocType::DestructArray(Data, Size);
            AllocType::Free(Data);
        }

        // resizes the storage; elements past the new size are destroyed, none are made
        void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

        T* Data;
        size_t Size;
        Policy Policy_;
    };

    // src: PDB 1.10.155 (class template, member Data, GetSize, operator[], Clear)
    template <class T, int StatTag, class Policy>
    class Array
    {
    public:
        size_t GetSize() const { return Data.Size; }
        T& operator[](size_t index) { return Data.Data[index]; }
        void Clear() { Data.ResizeNoConstruct(this, 0); }

        ArrayDataBase<T, AllocatorGH<T, StatTag>, Policy> Data;
    };

    // src: PDB 1.10.155 (class template, member Data and the heap pointer: the array with its own heap)
    template <class T, int StatTag, class Policy>
    class ArrayDH
    {
    public:
        size_t GetSize() const { return Data.Size; }
        const T& operator[](size_t index) const { return Data.Data[index]; }

        ArrayDataBase<T, AllocatorGH<T, StatTag>, Policy> Data;
        MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (class template, member pObject, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (enumeration, class template, the pointer handed out by the allocating calls)
    enum PickType
    {
        PickValue
    };

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        Pickable(T* p, PickType) : pV(p)
        {
            if (pV)
                pV->AddRef();
        }

        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

    private:
        T* pV;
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

        // src: PDB 1.10.155 (class, base, GetNode, GetManager)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
            ASStringManager* GetManager() const { return pNode->pManager; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor,
        // operator=, AssignNode)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& str) { AssignNode(str.pNode); }

            // takes the new node's reference first, then lets go of the old one
            void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        // src: PDB 1.10.155 (class, CreateStringNode with and without a length); the members before are one gap
        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* pstr, size_t length);
            ASStringNode* CreateStringNode(const char* pstr);
        };

        // src: PDB 1.10.155 (class template, members Builtins and pStringManager, CreateString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const String& str) const { return ASString(pStringManager->CreateStringNode(str.ToCStr(), str.GetSize())); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
        };


        // src: PDB 1.10.155 (class, the style record of the text renderer: used by pointer only)
        namespace Text
        {
            // src: PDB 1.10.155 (struct, members Type, Value and HashValue; the key kinds)
            struct StyleKey
            {
                enum KeyType
                {
                    CSS_None = 0,
                    CSS_Tag = 2,
                    CSS_Class = 1
                };

                KeyType Type;
                StringLH Value;
                size_t HashValue;
            };

            template <class StyleT>
            class StyleHashFunc
            {
            };
        }
    }

    namespace Render
    {
        namespace Text
        {
            struct Style;
        }
    }

    // src: PDB 1.10.155 (struct template, members First and Second of the hash node)
    template <class KeyT, class MappedT, class HashT>
    struct HashNode
    {
        KeyT First;
        MappedT Second;
    };

    // src: PDB 1.10.155 (class template, member pTable, the table header, the iterator, Begin, End)
    template <class KeyT, class MappedT, class HashT, int StatId>
    class HashUncachedLH
    {
    public:
        typedef HashNode<KeyT, MappedT, HashT> NodeType;
        typedef HashUncachedLH<KeyT, MappedT, HashT, StatId> SelfType;

        struct TableType
        {
            size_t EntryCount;
            size_t SizeMask;
        };

        struct EntryType
        {
            bool IsEmpty() const { return NextInChain == -2; }

            ptrdiff_t NextInChain;
            NodeType Value;
        };

        // the iterator walks the non-empty entries in table order; an iterator at the end holds no container
        struct ConstIterator
        {
            ConstIterator(const SelfType* h, ptrdiff_t index) : pHash(h), Index(index) {}

            const NodeType* operator->() const { return &pHash->E(Index).Value; }

            void operator++()
            {
                if (Index <= static_cast<ptrdiff_t>(pHash->pTable->SizeMask))
                {
                    Index++;
                    while (static_cast<size_t>(Index) <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    {
                        Index++;
                    }
                }
            }

            bool operator==(const ConstIterator& it) const
            {
                if (IsEnd() && it.IsEnd())
                {
                    return true;
                }
                return (pHash == it.pHash) && (Index == it.Index);
            }

            bool operator!=(const ConstIterator& it) const { return !(*this == it); }

            bool IsEnd() const
            {
                return (pHash == 0) || (pHash->pTable == 0) || (Index > static_cast<ptrdiff_t>(pHash->pTable->SizeMask));
            }

            const SelfType* pHash;
            ptrdiff_t Index;
        };

        // the iterator that may change the table: the same walk, its own type
        struct Iterator : public ConstIterator
        {
            Iterator(const SelfType* h, ptrdiff_t index) : ConstIterator(h, index) {}
        };

        Iterator Begin()
        {
            if (pTable == 0)
                return Iterator(0, 0);

            size_t i0 = 0;
            while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            {
                i0++;
            }
            return Iterator(this, i0);
        }

        Iterator End() { return Iterator(0, 0); }

        ConstIterator Begin() const { return const_cast<SelfType*>(this)->Begin(); }
        ConstIterator End() const { return const_cast<SelfType*>(this)->End(); }

        const EntryType& E(size_t index) const { const EntryType* e = reinterpret_cast<const EntryType*>(pTable + 1); return e[index]; }

        TableType* pTable;
    };

    namespace GFx
    {
        namespace Text
        {
            typedef HashUncachedLH<StyleKey, Render::Text::Style*, StyleHashFunc<StyleKey>, 325> StyleHash;

            // src: PDB 1.10.155 (class, GetStyles); the members before are the vtable pointer and the rest of the base
            class StyleManager
            {
            public:
                virtual ~StyleManager();
                const StyleHash& GetStyles() const;

            private:
                unsigned char unknown008[0x28];
            };
        }

        namespace AS3
        {
            class Class;
            class VMAppDomain;
            class Traits;
            class WeakProxy;
            class Object;

            template <int Id>
            class RefCountCollector;

            enum BuiltinType
            {
                AS3Builtin_Count = 65
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            template <int Id>
            class RefCountBaseGC
            {
            public:
                enum States
                {
                    State_InUse = 0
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
                void ReleaseInternal() const;
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            template <class T>
            class SPtr
            {
            public:
                SPtr(T* v = 0) : pObject(v) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& operator=(Pickable<T> v) { return Pick(v); }

                SPtr& Pick(Pickable<T> v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();
                        pObject = v.GetPtr();
                    }
                    return *this;
                }

                T* GetPtr() const { return pObject; }
                T* operator->() const { return pObject; }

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
                    kString = 10
                };

                Value() : Flags(0), Bonus() {}
                Value(const ASString& v);
                ~Value() { Release(); }

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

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

                    double VNumber;
                    VStruct VS;
                };

                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();
                void ReleaseWeakRef();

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

            namespace Impl
            {
                class SparseArray
                {
                public:
                    void PushBack(const Value& v);
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    class Array;
                }
            }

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

            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknownVirtual030();
                virtual void unknown038();
                virtual void unknown040();
                virtual void unknown048();
                virtual void unknown050();
                virtual void unknown058();

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    class Array : public Object
                    {
                    public:
                        void PushBack(const Value& v) { SA.PushBack(v); }

                    private:
                        Impl::SparseArray SA;
                    };
                }

                namespace fl_text
                {
                    // src: PDB 1.10.155 (class, base, member CSS, styleNamesGet); the members before CSS are one gap
                    class StyleSheet : public fl::Object
                    {
                    public:
                        void styleNamesGet(SPtr<fl::Array>& result);

                    private:
                        unsigned char unknown040[0x18];
                        GFx::Text::StyleManager CSS;
                    };

                    // written after the Scaleform GFx 4.3 source: lists the names of the registered styles as an array
                    // of strings, a class style with its leading dot
                    void StyleSheet::styleNamesGet(SPtr<fl::Array>& result)
                    {
                        Pickable<fl::Array> array = GetVM().MakeArray();
                        StringManager& smgr = GetStringManager();
                        String temp;
                        for (GFx::Text::StyleHash::ConstIterator iter = CSS.GetStyles().Begin(); iter != CSS.GetStyles().End(); ++iter)
                        {
                            temp.Clear();
                            if (iter->First.Type == GFx::Text::StyleKey::CSS_Class)
                                temp.AppendChar('.');
                            temp += iter->First.Value;
                            array->PushBack(smgr.CreateString(temp));
                        }
                        result = array;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423b8060
