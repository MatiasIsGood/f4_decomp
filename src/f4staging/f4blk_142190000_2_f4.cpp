// src/f4staging/f4blk_142190000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x142192110
namespace f4m_142192110 {
// src: PC_PDB_2019 0x142192110 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (BernsteinHashFunction)
    class String
    {
    public:
        static unsigned __int64 BernsteinHashFunction(const void* data, unsigned __int64 size, unsigned __int64 seed = 5381);
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    struct ConstructorMov
    {
        static void Construct(void* place, const T& source) { ::new (place) T(source); }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH : public ConstructorMov<T>
    {
    };

    template <class T, int Id>
    struct AllocatorGH
    {
    };

    // src: PDB 1.10.155 (members, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* heapAddr, unsigned __int64 newSize);

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (member, constructor, GetPtr)
    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}

        T* GetPtr() const { return pV; }

    private:
        T* pV;
    };

    // src: PDB 1.10.155 (members, NodeHashF, NodeAltHashF, CalcHash, operator==)
    template <class Key, class Item, class Hashing>
    struct HashNode
    {
        struct NodeHashF
        {
        };

        struct NodeAltHashF
        {
            template <class Arg>
            unsigned __int64 operator()(const Arg& data) const { return CalcHash(data); }
        };

        template <class Arg>
        static unsigned __int64 CalcHash(const Arg& data) { return Hashing()(data); }

        template <class Arg>
        bool operator==(const Arg& other) const { return First == other; }

        Key First;
        Item Second;
    };

    // src: PDB 1.10.155 (members, IsEmpty, GetCachedHash)
    template <class Node, class Hashing>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        Node Value;
    };

    // src: PDB 1.10.155 (member, TableType, GetAlt, E, findIndexAlt, findIndexCore)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        template <class Arg>
        const T* GetAlt(const Arg& key) const
        {
            const __int64 index = findIndexAlt(key);
            if (index >= 0)
            {
                return &E(index).Value;
            }
            return 0;
        }

        TableType* pTable;

    private:
        // the entries follow the table's header
        const EntryType& E(unsigned __int64 index) const { return reinterpret_cast<const EntryType*>(pTable + 1)[index]; }

        template <class Arg>
        __int64 findIndexAlt(const Arg& key) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            const unsigned __int64 hashValue = AltHasher()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class Arg>
        __int64 findIndexCore(const Arg& key, unsigned __int64 hashValue) const
        {
            unsigned __int64 index = hashValue;
            const EntryType* entry = &E(index);

            // an empty slot, or one taken by another chain, means the key is not there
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
    };

    // src: PDB 1.10.155 (base)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSet : public HashSetBase<T, Hasher, AltHasher, Allocation, EntryType>
    {
    };

    // src: PDB 1.10.155 (member, Get)
    template <class Key, class Item, class Hashing, class Allocation, class Node, class EntryType, class SetType>
    class Hash
    {
    public:
        bool Get(const Key& key, Item* out) const
        {
            const Node* found = mHash.GetAlt(key);
            if (found)
            {
                if (out)
                {
                    *out = found->Second;
                }
                return true;
            }
            return false;
        }

        SetType mHash;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members)
        struct ASStringNode
        {
            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, ToCStr, operator==)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
            bool operator==(const char* str) const { return strcmp(ToCStr(), str) == 0; }
        };

        // src: PDB 1.10.155 (base)
        class ASString : public ASConstString
        {
        };

        namespace AS3
        {
            namespace Abc
            {
                // src: PDB 1.10.155 (enum values)
                enum NamespaceKind
                {
                    NS_Undefined = -1,
                    NS_Public = 0
                };
            }

            class VM;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, constructors, destructor, operator*, Release)
            template <class T>
            class SPtr
            {
            public:
                SPtr(Pickable<T> v) : pObject(v.GetPtr()) {}
                SPtr(const SPtr& other) : pObject(other.pObject)
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }
                ~SPtr() { Release(); }

                T& operator*() const { return *pObject; }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (base)
                class Traits : public AS3::Traits
                {
                };
            }

            // src: PDB 1.10.155 (members, GetPkgName)
            struct TypeInfo
            {
                const char* GetPkgName() const { return PkgName; }

                uint8_t unknown000[0x18];
                const char* PkgName;
            };

            // src: PDB 1.10.155 (members, GetPkgName)
            struct ClassInfo
            {
                const char* GetPkgName() const { return Type->GetPkgName(); }

                const TypeInfo* Type;
                Pickable<ClassTraits::Traits> (*Factory)(VM& vm);
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, members, GetKind, GetUri)
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }
                        const ASString& GetUri() const { return Uri; }

                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;
                        VM& VMRef;
                        ASString Uri;
                    };

                    // src: PDB 1.10.155 (member, constructor, operator==)
                    struct ConstStringKey
                    {
                        ConstStringKey(const char* pc) : pChar(pc) {}
                        bool operator==(const ConstStringKey& other) const { return strcmp(pChar, other.pChar) == 0; }

                        const char* pChar;
                    };

                    // src: PDB 1.10.155 (operator())
                    class ConstStringHashFn
                    {
                    public:
                        unsigned __int64 operator()(const ConstStringKey& data) const
                        {
                            return String::BernsteinHashFunction(data.pChar, strlen(data.pChar));
                        }
                    };

                    // src: PDB 1.10.155 (base and its template arguments)
                    template <class Item>
                    class ConstStringHash
                        : public Hash<ConstStringKey, Item, ConstStringHashFn, AllocatorGH<ConstStringKey, 328>,
                                      HashNode<ConstStringKey, Item, ConstStringHashFn>,
                                      HashsetCachedNodeEntry<HashNode<ConstStringKey, Item, ConstStringHashFn>,
                                                             typename HashNode<ConstStringKey, Item, ConstStringHashFn>::NodeHashF>,
                                      HashSet<HashNode<ConstStringKey, Item, ConstStringHashFn>,
                                              typename HashNode<ConstStringKey, Item, ConstStringHashFn>::NodeHashF,
                                              typename HashNode<ConstStringKey, Item, ConstStringHashFn>::NodeAltHashF,
                                              AllocatorGH<ConstStringKey, 328>,
                                              HashsetCachedNodeEntry<HashNode<ConstStringKey, Item, ConstStringHashFn>,
                                                                     typename HashNode<ConstStringKey, Item, ConstStringHashFn>::NodeHashF> > >
                    {
                    };

                    class GlobalObject : public fl::Object
                    {
                    public:
                        uint8_t unknown030[0x10];
                    };

                    // src: PDB 1.10.155 (base, members, GetClassTraits)
                    class GlobalObjectCPP : public GlobalObject
                    {
                    public:
                        ClassTraits::Traits* GetClassTraits(const ASString& name, const Namespace& ns);

                        ConstStringHash<const ClassInfo*> CIRegistrationHash;
                        uint8_t unknown048[0x80];
                        ArrayLH<SPtr<ClassTraits::Traits>, 2, ArrayDefaultPolicy> CTraits;
                    };

                    ClassTraits::Traits* GlobalObjectCPP::GetClassTraits(const ASString& name, const Namespace& ns)
                    {
                        // only public names are registered
                        if (ns.GetKind() != Abc::NS_Public)
                        {
                            return 0;
                        }

                        const ClassInfo* info = 0;
                        if (!CIRegistrationHash.Get(name.ToCStr(), &info) || !info || !(ns.GetUri() == info->GetPkgName()))
                        {
                            // not registered, or registered under another package
                            return 0;
                        }

                        // make the class traits and keep a reference to them here
                        Pickable<ClassTraits::Traits> made = (*info->Factory)(GetVM());
                        CTraits.PushBack(made);
                        return made.GetPtr();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142192110
