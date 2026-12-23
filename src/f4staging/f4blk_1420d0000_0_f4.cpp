// src/f4staging/f4blk_1420d0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420d0190
namespace f4m_1420d0190 {
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    typedef size_t UPInt;
    typedef ptrdiff_t SPInt;

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    // src: PDB 1.10.155 (class template, the construction of movable objects in place)
    template <class ElemT>
    class ConstructorMov
    {
    };

    // src: PDB 1.10.155 (class template, the base of the allocators of the local heap)
    template <int StatTag>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (struct template, the allocator of movable objects in the local heap)
    template <class ElemT, int StatTag>
    struct AllocatorLH : AllocatorBaseLH<StatTag>, ConstructorMov<ElemT>
    {
    };

    // src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef ElemT ItemType;

        ElemT* Data;
        UPInt Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, base)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
    {
    };

    // src: PDB 1.10.155 (class template, member Data, operator[])
    template <class DataT>
    class ArrayBase
    {
    public:
        typename DataT::ItemType& operator[](UPInt index) { return Data.Data[index]; }

        DataT Data;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class ElemT, int StatTag, class PolicyT>
    class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, StatTag>, PolicyT> >
    {
    };

    // src: PDB 1.10.155 (class template, member pObject; the constructors, the destructor, the assignment, operator==,
    // operator-> and the conversion to the pointer)
    template <class T>
    class Ptr
    {
    public:
        Ptr(T* pobj)
        {
            if (pobj)
                pobj->AddRef();

            pObject = pobj;
        }
        Ptr(const Ptr<T>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();

            pObject = src.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        const Ptr<T>& operator=(T* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();

            pObject = psrc;
            return *this;
        }

        const Ptr<T>& operator=(const Ptr<T>& src)
        {
            if (src)
                src->AddRef();
            if (pObject)
                pObject->Release();

            pObject = src;
            return *this;
        }

        bool operator==(T* pother) const { return pObject == pother; }
        bool operator==(const Ptr& other) const { return pObject == other.pObject; }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

    protected:
        T* pObject;
    };

    // src: PDB 1.10.155 (struct template of the hash node: members First and Second, the nested reference and the hash functors)
    template <class KeyT, class ValT, class HashT>
    struct HashNode
    {
        KeyT First;
        ValT Second;

        struct NodeRef
        {
            const KeyT* pFirst;
            const ValT* pSecond;

            NodeRef(const KeyT& f, const ValT& s) : pFirst(&f), pSecond(&s) {}
            NodeRef(const NodeRef& other) : pFirst(other.pFirst), pSecond(other.pSecond) {}

            UPInt GetHash() const { return HashT()(*pFirst); }
        };

        HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
        HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

        void operator=(const NodeRef& src)
        {
            First = *src.pFirst;
            Second = *src.pSecond;
        }

        template <class QueryT>
        bool operator==(const QueryT& src) const { return First == src; }

        template <class QueryT>
        static UPInt CalcHash(const QueryT& data) { return HashT()(data); }

        UPInt GetHash() const { return HashT()(First); }

        struct NodeHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return data.GetHash(); }
        };

        struct NodeAltHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return HashNode<KeyT, ValT, HashT>::CalcHash(data); }
        };
    };

    // src: PDB 1.10.155 (class template, the chained table entry that recomputes the hash from its node)
    template <class NodeT, class HashT>
    class HashsetNodeEntry
    {
    public:
        SPInt NextInChain;
        NodeT Value;

        HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
        HashsetNodeEntry(const typename NodeT::NodeRef& keyRef, SPInt next) : NextInChain(next), Value(keyRef) {}

        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const { return HashT()(Value) & maskValue; }
        void SetCachedHash(UPInt hashValue) {}
    };

    // src: PDB 1.10.155 (class template: Add, CheckExpand, the iterators, FindAlt; findIndexAlt, findIndexCore, add, E,
    // setRawCapacity, the table header type and the member pTable)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        template <class RefT>
        void Add(void* pmemAddr, const RefT& key)
        {
            UPInt hash = HashT()(key);
            add(pmemAddr, key, hash);
        }

        void CheckExpand(void* pmemAddr)
        {
            if (pTable == 0)
            {
                setRawCapacity(pmemAddr, 8);
            }
            else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
            {
                setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
            }
        }

        struct ConstIterator
        {
            bool IsEnd() const
            {
                return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask);
            }

            ConstIterator(const HashSetBase* h, SPInt index) : pHash(h), Index(index) {}

        protected:
            const HashSetBase* pHash;
            SPInt Index;
        };

        friend struct ConstIterator;

        struct Iterator : public ConstIterator
        {
            ValT& operator*() const
            {
                return const_cast<HashSetBase*>(ConstIterator::pHash)->E(ConstIterator::Index).Value;
            }

            ValT* operator->() const
            {
                return &(operator*());
            }

            Iterator(const HashSetBase* h, SPInt index) : ConstIterator(h, index) {}
        };

        friend struct Iterator;

        template <class QueryT>
        Iterator FindAlt(const QueryT& key)
        {
            SPInt pos = findIndexAlt(key);
            if (pos >= 0)
                return Iterator(this, pos);

            return Iterator(0, 0);
        }

    private:
        template <class QueryT>
        SPInt findIndexAlt(const QueryT& key) const
        {
            if (pTable == 0)
                return -1;

            UPInt hash = AltHashT()(key) & pTable->SizeMask;
            return findIndexCore(key, hash);
        }

        template <class QueryT>
        SPInt findIndexCore(const QueryT& key, UPInt hashValue) const
        {
            UPInt pos = hashValue;
            const EntryT* entry = &E(pos);

            if (entry->IsEmpty() || (entry->GetCachedHash(pTable->SizeMask) != pos))
                return -1;

            while (1)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
                    return pos;

                pos = entry->NextInChain;
                if (pos == (UPInt)-1)
                    break;

                entry = &E(pos);
            }

            return -1;
        }

        template <class RefT>
        void add(void* pmemAddr, const RefT& key, UPInt hashValue)
        {
            CheckExpand(pmemAddr);
            hashValue &= pTable->SizeMask;

            pTable->EntryCount++;

            SPInt home = hashValue;
            EntryT* homeEntry = &(E(home));

            if (homeEntry->IsEmpty())
            {
                new (homeEntry) EntryT(key, -1);
            }
            else
            {
                SPInt vacant = home;
                do
                {
                    vacant = (vacant + 1) & pTable->SizeMask;
                } while (!E(vacant).IsEmpty());

                EntryT* vacantEntry = &E(vacant);

                if (homeEntry->GetCachedHash(pTable->SizeMask) == (UPInt)home)
                {
                    // The occupant belongs here: it moves to the vacant entry and the new node heads the chain
                    new (vacantEntry) EntryT(*homeEntry);

                    homeEntry->Value = key;
                    homeEntry->NextInChain = vacant;
                }
                else
                {
                    // The occupant belongs to another chain: the link to it is moved to the vacant entry
                    SPInt walk = homeEntry->GetCachedHash(pTable->SizeMask);
                    for (;;)
                    {
                        EntryT* link = &E(walk);
                        if (link->NextInChain == home)
                        {
                            new (vacantEntry) EntryT(*homeEntry);
                            link->NextInChain = vacant;
                            break;
                        }
                        walk = link->NextInChain;
                    }

                    homeEntry->Value = key;
                    homeEntry->NextInChain = -1;
                }
            }

            homeEntry->SetCachedHash(hashValue);
        }

        EntryT& E(UPInt index)
        {
            return *(((EntryT*)(pTable + 1)) + index);
        }
        const EntryT& E(UPInt index) const
        {
            return *(((EntryT*)(pTable + 1)) + index);
        }

        void setRawCapacity(void* pheapAddr, UPInt newSize);

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        TableType* pTable;
    };

    // src: PDB 1.10.155 (class template, base, Add)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSet : public HashSetBase<ValT, HashT, AltHashT, AllocT, EntryT>
    {
    public:
        template <class RefT>
        void Add(const RefT& ref)
        {
            HashSetBase<ValT, HashT, AltHashT, AllocT, EntryT>::Add(this, ref);
        }
    };

    // src: PDB 1.10.155 (class template, member mHash, Add, the iterator, Find)
    template <class KeyT, class ValT, class HashT, class AllocT, class NodeT, class EntryT,
              class ContainerT = HashSet<NodeT, typename NodeT::NodeHashF, typename NodeT::NodeAltHashF, AllocT, EntryT> >
    class Hash
    {
    public:
        ContainerT mHash;

        void Add(const KeyT& key, const ValT& value)
        {
            typename NodeT::NodeRef e(key, value);
            mHash.Add(e);
        }

        typedef typename ContainerT::Iterator Iterator;

        Iterator Find(const KeyT& key) { return mHash.FindAlt(key); }
    };

    // src: PDB 1.10.155 (class template, base)
    template <class KeyT, class ValT, class HashT, int StatTag, class NodeT, class EntryT>
    class HashLH : public Hash<KeyT, ValT, HashT, AllocatorLH<KeyT, StatTag>, NodeT, EntryT>
    {
    };

    // src: PDB 1.10.155 (class template, base: the hash whose entries do not cache the hash)
    template <class KeyT, class ValT, class HashT, int StatTag>
    class HashUncachedLH
        : public HashLH<KeyT, ValT, HashT, StatTag, HashNode<KeyT, ValT, HashT>,
              HashsetNodeEntry<HashNode<KeyT, ValT, HashT>, typename HashNode<KeyT, ValT, HashT>::NodeHashF> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (struct, members RefCount and HashFlags, AddRef, Release, ReleaseNode); the members before and
        // after them are gaps
        struct ASStringNode
        {
            void AddRef() { RefCount++; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            unsigned char unknown000[0x18];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned char unknown020[8];
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            ASStringNode* GetNode() const { return pNode; }
        };

        // src: PDB 1.10.155 (class, base)
        class ASString : public ASConstString
        {
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (class, the hash of a string node pointer: the node's raw hash flags)
            class ASStringNodePtrHashFunc
            {
            public:
                UPInt operator()(const Ptr<ASStringNode>& node) const { return (UPInt)node->HashFlags; }
            };

            namespace Abc
            {
                struct TraitInfo;
            }

            namespace ClassTraits
            {
                class Traits;
            }

            class VMAbcFile;

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            private:
                mutable T* pObject;
            };


            // src: PDB 1.10.155 (class, member Index, the constructor, Get)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(SPInt ind) : Index(ind) {}

                unsigned long Get() const { return static_cast<unsigned long>(Index); }

            private:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, the copy constructor, the destructor)
            class SlotInfo
            {
            public:
                SlotInfo(const SlotInfo& other);
                ~SlotInfo();

            private:
                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                mutable SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair, SetKey)
            class Slots
            {
            public:
                typedef HashUncachedLH<Ptr<ASStringNode>, unsigned long, ASStringNodePtrHashFunc, 333> NameSet;

                struct Pair
                {
                    Pair(const SlotInfo& _1, const Ptr<ASStringNode>& _2) : Key(_2), Prev(-1), Value(_1) {}

                    Ptr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

            protected:
                void SetKey(AbsoluteIndex ind, const ASString& k);

            private:
                UPInt FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                NameSet Set;
            };

            // src: PC_PDB_2019 0x1420d0190 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            void Slots::SetKey(AbsoluteIndex ind, const ASString& k)
            {
                const UPInt rel = ind.Get() - FirstOwnSlotNum;

                if (VArray[rel].Key == k.GetNode())
                    return;

                ASStringNode* keyNode = k.GetNode();
                VArray[rel].Key = keyNode;
                NameSet::Iterator hit = Set.Find(keyNode);

                if (hit.IsEnd())
                {
                    Set.Add(keyNode, static_cast<unsigned long>(rel + FirstOwnSlotNum));
                    VArray[rel].Prev = -1;
                }
                else
                {
                    const SPInt oldHead = hit->Second;
                    VArray[rel].Prev = oldHead;
                    hit->Second = static_cast<unsigned long>(rel + FirstOwnSlotNum);
                }
            }
        }
    }
}
}   // namespace f4m_1420d0190

// @f4 0x1420d0b10
namespace f4m_1420d0b10 {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform { namespace GFx { namespace AS3 {

struct WeakProxy
{
    int RefCount;
};

class Traits;

class Value
{
public:
    enum KindType { kInt = 2, kThunkFunction = 6, kNamespace = 9 };
    union VU
    {
        int VInt;
        void* VObj;
    };
    Value(KindType k, int v, Traits* t) throw() : Flags(k), Bonus(0), extra(t)
    {
        value.VInt = v;
    }
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void FUN_1420c6890() throw();
    void Assign(const Value& other);

    unsigned long Flags;
    void* Bonus;
    VU value;
    void* extra;
    int GetInt() const { return value.VInt; }
private:
    void ReleaseWeakRef() throw()
    {
        WeakProxy* proxy = (WeakProxy*)Bonus;
        if (--proxy->RefCount == 0)
            DAT_146577eb0->Free(proxy);
    }
};

class AbsoluteIndex
{
public:
    __int64 Index;
};

class SlotInfo
{
public:
    enum BindingType { BT_Dummy };
};

class VTable
{
public:
    Traits* pTraits;
    Value* pData;
    void SetMethod(AbsoluteIndex ind, const Value& m, SlotInfo::BindingType dt);
};

// src: PC_PDB_2019 0x1420d0b10
void VTable::SetMethod(AbsoluteIndex ind, const Value& m, SlotInfo::BindingType dt)
{
    Value* v = 0;
    switch ((int)dt)
    {
    case 11:
    case 12:
        v = &pData[(unsigned int)ind.Index];
        break;
    case 13:
        v = &pData[(unsigned int)ind.Index + 1];
        break;
    }
    if (m.GetKind() == Value::kInt)
    {
        Value tmp(Value::kThunkFunction, m.GetInt(), pTraits);
        v->Assign(tmp);
    }
    else
        v->Assign(m);
}

}}}
}   // namespace f4m_1420d0b10
