// src/f4staging/f4blk_142190000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142197fd0
namespace f4m_142197fd0 {
// src: PC_PDB_2019 0x142197fd0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, the allocation request's statistics id)
    struct AllocInfo
    {
        explicit AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: PDB 1.10.155 (struct, the address that picks the heap)
    struct MemAddressPtr
    {
        explicit MemAddressPtr(void* addr) : Address(addr) {}

        void* Address;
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
        // the compiler lays overloaded virtuals out in reverse declaration order: the three-argument form comes first so that it takes the later slot
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class, the static allocation entry points)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo& info) { return DAT_146577eb0->AllocAutoHeap(thisPtr, size, &info); }
        static void Free(void* ptr) { DAT_146577eb0->Free(ptr); }
    };

    // src: PDB 1.10.155 (class template, the new and delete operators)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void* operator new(size_t size, MemAddressPtr heapAddr) { return Memory::AllocAutoHeap(heapAddr.Address, size, AllocInfo(Tag)); }
        static void operator delete(void* ptr, MemAddressPtr) { Memory::Free(ptr); }
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    // src: PDB 1.10.155 (struct template, the allocator argument)
    template <class T, int StatTag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (class template, members NextInChain and Value, IsEmpty, GetCachedHash): the hash of an entry is
    // computed again from its value
    template <class ValT, class HashT>
    class HashsetEntry
    {
    public:
        HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
        HashsetEntry(const ValT& key, ptrdiff_t next) : NextInChain(next), Value(key) {}

        bool IsEmpty() const { return NextInChain == -2; }
        size_t GetCachedHash(size_t maskValue) const { return HashT()(Value) & maskValue; }

        ptrdiff_t NextInChain;
        ValT Value;
    };

    // src: PDB 1.10.155 (class template, member pTable, the table header, GetAlt, Add, findIndexCore, add); the body
    // of add is declared only
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        struct TableType
        {
            size_t EntryCount;
            size_t SizeMask;
        };

        template <class KeyT>
        bool GetAlt(const KeyT& key, ValT* pvalue) const
        {
            ptrdiff_t index = findIndexAlt(key);
            if (index >= 0)
            {
                if (pvalue)
                    *pvalue = E(index).Value;
                return true;
            }
            return false;
        }

        template <class KeyT>
        void Add(void* pmemAddr, const KeyT& key)
        {
            size_t hashValue = HashT()(key);
            add(pmemAddr, key, hashValue);
        }

        TableType* pTable;

    private:
        const EntryT& E(size_t index) const { return *(((const EntryT*)(pTable + 1)) + index); }

        template <class KeyT>
        ptrdiff_t findIndexAlt(const KeyT& key) const
        {
            if (pTable == 0)
                return -1;
            size_t hashValue = AltHashT()(key);
            return findIndexCore(key, hashValue & pTable->SizeMask);
        }

        template <class KeyT>
        ptrdiff_t findIndexCore(const KeyT& key, size_t hashValue) const
        {
            size_t index = hashValue;
            const EntryT* entry = &E(index);

            if (entry->IsEmpty() || (entry->GetCachedHash(pTable->SizeMask) != index))
                return -1;

            while (1)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
                    return index;

                index = entry->NextInChain;
                if (index == (size_t)-1)
                    break;

                entry = &E(index);
            }
            return -1;
        }

        // grows the table when it is missing or more than five quarters full
        void CheckExpand(void* pmemAddr)
        {
            if (pTable == 0)
                setRawCapacity(pmemAddr, 8);
            else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
                setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }

        void setRawCapacity(void* pheapAddr, size_t newSize);

        EntryT& E(size_t index) { return *(((EntryT*)(pTable + 1)) + index); }

        template <class KeyT>
        void add(void* pmemAddr, const KeyT& key, size_t hashValue)
        {
            CheckExpand(pmemAddr);
            hashValue &= pTable->SizeMask;

            pTable->EntryCount++;

            ptrdiff_t index = hashValue;
            EntryT* naturalEntry = &E(index);

            if (naturalEntry->IsEmpty())
            {
                new (naturalEntry) EntryT(key, -1);
            }
            else
            {
                ptrdiff_t blankIndex = index;
                do
                {
                    blankIndex = (blankIndex + 1) & pTable->SizeMask;
                } while (!E(blankIndex).IsEmpty());

                EntryT* blankEntry = &E(blankIndex);

                if (naturalEntry->GetCachedHash(pTable->SizeMask) == (size_t)index)
                {
                    // the natural slot holds the head of a chain: move the head out, put the new value in
                    new (blankEntry) EntryT(*naturalEntry);

                    naturalEntry->Value = key;
                    naturalEntry->NextInChain = blankIndex;
                }
                else
                {
                    // the natural slot is held by an entry of another chain: find its predecessor, move it out
                    ptrdiff_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
                    for (;;)
                    {
                        EntryT* e = &E(collidedIndex);
                        if (e->NextInChain == index)
                        {
                            new (blankEntry) EntryT(*naturalEntry);
                            e->NextInChain = blankIndex;
                            break;
                        }
                        collidedIndex = e->NextInChain;
                    }

                    naturalEntry->Value = key;
                    naturalEntry->NextInChain = -1;
                }
            }
        }
    };

    // src: PDB 1.10.155 (class template, base)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSet : public HashSetBase<ValT, HashT, AltHashT, AllocT, EntryT>
    {
    public:
        typedef HashSetBase<ValT, HashT, AltHashT, AllocT, EntryT> BaseType;

        template <class KeyT>
        void Add(const KeyT& key) { BaseType::Add(this, key); }
    };

    // src: PDB 1.10.155 (class template, base and the allocator)
    template <class ValT, class HashT, class AltHashT, int StatTag>
    class HashSetUncachedLH : public HashSet<ValT, HashT, AltHashT, AllocatorLH<ValT, StatTag>, HashsetEntry<ValT, HashT> >
    {
    };

    // src: PDB 1.10.155 (enumeration, class template, the pointer handed out by the interning code)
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

        // src: PDB 1.10.155 (class, base, GetNode, GetHash)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
            bool operator==(const ASConstString& str) const { return pNode == str.pNode; }
            size_t GetHash() const { return pNode->HashFlags & 0xffffff; }
        };

        // src: PDB 1.10.155 (class, base, the constructor from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            class VM;
            class Value;
            class NamespaceInstanceFactory;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (enumeration, the kinds of namespace)
            namespace Abc
            {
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

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // SetState, AddRef); the reference count is the low 22 bits, the state bits are 28 to 30 and the
            // to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it
            // are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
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

            private:
                void Increment() const { ++RefCount; }
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace InstanceTraits
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, members Kind, IsInterface, VMRef, Uri, pFactory, Prefix, the
                    // constructor from a factory, GetKind, GetUri, CalcHash, GetHash); the constructor is protected and
                    // the traits class makes the instances
                    class Namespace : public GASRefCountBase
                    {
                        friend class InstanceTraits::fl::Namespace;

                    protected:
                        Namespace(VM& vm, NamespaceInstanceFactory* factory, Abc::NamespaceKind kind, const ASString& uri, const Value& prefix);

                    public:
                        virtual void ForEachChild_GC(RefCountCollector<328>*, void (*)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

                        Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }
                        const ASString& GetUri() const { return Uri; }

                        static unsigned CalcHash(Abc::NamespaceKind kind, const ASString& uri) { return (static_cast<unsigned>(uri.GetHash()) << 2) ^ kind; }
                        unsigned GetHash() const { return CalcHash(GetKind(), Uri); }

                    private:
                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;
                        VM& VMRef;
                        ASString Uri;
                        NamespaceInstanceFactory* pFactory;
                        unsigned char Prefix[0x20];
                    };
                }
            }

            // src: PDB 1.10.155 (struct, members Kind and URI, the constructors): the alternative lookup key
            struct NamespaceKey
            {
                NamespaceKey(const NamespaceKey& src) : Kind(src.Kind), URI(src.URI) {}
                NamespaceKey(Abc::NamespaceKind kind, const ASString& uri) : Kind(kind), URI(uri) {}

                Abc::NamespaceKind Kind;
                ASString URI;
            };

            // the interned namespace matches a key when its kind and its uri are the key's
            inline bool operator==(Instances::fl::Namespace* ns, const NamespaceKey& key)
            {
                return (ns->GetKind() == key.Kind) && (ns->GetUri() == key.URI);
            }

            // src: PDB 1.10.155 (class, base, members VMRef, pNamespaceFactory, MakeInstance); the traits base is one
            // gap before the machine pointer
            namespace InstanceTraits
            {
                namespace fl
                {
                    template <class T>
                    class Ptr
                    {
                    public:
                        operator T*() const { return pObject; }

                        T* pObject;
                    };

                    class Namespace
                    {
                    public:
                        Pickable<Instances::fl::Namespace> MakeInstance(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix)
                        {
                            return Pickable<Instances::fl::Namespace>(new(MemAddressPtr(this)) Instances::fl::Namespace(VMRef, pNamespaceFactory, kind, uri, prefix));
                        }

                    private:
                        unsigned char unknown000[0x80];
                        VM& VMRef;
                        unsigned char unknown088[0x68];
                        Ptr<NamespaceInstanceFactory> pNamespaceFactory;
                    };
                }
            }

            // src: PDB 1.10.155 (class, the interning factory: members NamespaceSet and pNamespaceInstanceTraits, the
            // hash functor, MakeNamespace); the reference-counting head is one gap
            class NamespaceInstanceFactory
            {
            public:
                Pickable<Instances::fl::Namespace> MakeNamespace(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix);

            private:
                class NamespaceHashFunc
                {
                public:
                    size_t operator()(const Instances::fl::Namespace* const& ns) const { return ns->GetHash(); }
                    size_t operator()(const NamespaceKey& key) const { return Instances::fl::Namespace::CalcHash(key.Kind, key.URI); }
                };

                unsigned char unknown000[0x10];
                HashSetUncachedLH<Instances::fl::Namespace*, NamespaceHashFunc, NamespaceHashFunc, 2> NamespaceSet;
                InstanceTraits::fl::Namespace* pNamespaceInstanceTraits;
            };

            // written after the Scaleform GFx 4.3 source: an already interned namespace is handed out with a new
            // reference; otherwise a new one is made by the traits, entered in the set and handed out as it is
            Pickable<Instances::fl::Namespace> NamespaceInstanceFactory::MakeNamespace(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix)
            {
                NamespaceKey key(kind, uri);
                Instances::fl::Namespace* ns = 0;

                if (!NamespaceSet.GetAlt(key, &ns))
                {
                    Pickable<Instances::fl::Namespace> result = pNamespaceInstanceTraits->MakeInstance(kind, uri, prefix);
                    NamespaceSet.Add(result.GetPtr());
                    return result;
                }

                return Pickable<Instances::fl::Namespace>(ns, PickValue);
            }
        }
    }
}
}   // namespace f4m_142197fd0
