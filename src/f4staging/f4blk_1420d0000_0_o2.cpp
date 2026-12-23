// src/f4staging/f4blk_1420d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <atomic>

// @f4 0x1420d0040
namespace f4m_1420d0040 {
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
            // src: PDB 1.10.155 (class, the call operator taking a node, which is the node's cached hash code)
            class ASStringNodeHashFunc
            {
            public:
                UPInt operator()(const ASStringNode* data) const { return (UPInt)data->HashFlags; }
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

            // src: PDB 1.10.155 (class, members Size, VArray and KVHashSet, the nested Pair, SetType, SetKey)
            class SlotContainerType
            {
            public:
                struct Pair
                {
                    Ptr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                typedef HashUncachedLH<ASStringNode*, __int64, ASStringNodeHashFunc, 333> SetType;

                void SetKey(AbsoluteIndex ind, const ASString& k);

            private:
                typedef ArrayLH<Pair, 332, ArrayDefaultPolicy> VArrayType;

                UPInt Size;
                VArrayType VArray;
                SetType KVHashSet;
            };

            // src: PC_PDB_2019 0x1420d0040 (function name, parameter names, local name)
            // written after the Scaleform GFx 4.3 source
            void SlotContainerType::SetKey(AbsoluteIndex ind, const ASString& k)
            {
                const UPInt slot = ind.Get(); // Q14: kept for the bytes; ind.Get() or a widening cast at every use changes them

                if (VArray[slot].Key == k.GetNode())
                    return;

                ASStringNode* node = k.GetNode();
                VArray[slot].Key = node;
                SetType::Iterator found = KVHashSet.Find(node);

                if (found.IsEnd())
                {
                    KVHashSet.Add(node, slot);
                    VArray[slot].Prev = -1;
                }
                else
                {
                    VArray[slot].Prev = (*found).Second;
                    found->Second = slot;
                }
            }
        }
    }
}
}   // namespace f4m_1420d0040

// @f4 0x1420d05b0
namespace f4m_1420d05b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
};


void FUN_1420d05b0(Object* apArg1)
{
    apArg1->m28->vf13();
}
}   // namespace f4m_1420d05b0

// @f4 0x1420d05c0
namespace f4m_1420d05c0 {
struct Object_1420d05c0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
};

struct Holder_1420d05c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Object_1420d05c0* object;   
};

void FUN_1420d05c0(Holder_1420d05c0* holder)
{
    holder->object->unk78();
}
}   // namespace f4m_1420d05c0

// @f4 0x1420d05d0
namespace f4m_1420d05d0 {
// src: PC_PDB_2019 0x1420d05d0
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits {
protected:
    void SetMemSize(unsigned int);
};
}
}
}

void Scaleform::GFx::AS3::Traits::SetMemSize(unsigned int value)
{
    *reinterpret_cast<unsigned int*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x68) = value;
}
}   // namespace f4m_1420d05d0

// @f4 0x1420d0b00
namespace f4m_1420d0b00 {
// Empty stub: returns immediately without touching any state.
void FUN_1420d0b00() {
}
}   // namespace f4m_1420d0b00

// @f4 0x1420d0bc0
namespace f4m_1420d0bc0 {
namespace Scaleform { namespace Render
{
    namespace ContextImpl
    {
        class EntryData
        {
        };

        class Entry
        {
        public:
            template<class D>
            D* GetWritableData(unsigned changeBits)
            {
                return static_cast<D*>(getWritableData(changeBits));
            }

        protected:
            EntryData* getWritableData(unsigned changeBits);
        };
    }

    enum ChangeBits
    {
        Change_MorphRatio = 0x10
    };

    class TreeNode : public ContextImpl::Entry
    {
    };

    class TreeShape : public TreeNode
    {
    public:
        class NodeData : public ContextImpl::EntryData
        {
        public:
                uint64_t unk00;
                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
                uint64_t unk40;
                uint64_t unk48;
                uint64_t unk50;
                uint64_t unk58;
                uint64_t unk60;
                uint64_t unk68;
                uint64_t unk70;
                uint64_t unk78;
                uint64_t unk80;
                uint64_t unk88;
                uint64_t unk90;
                float    MorphRatio;
        };

        void SetMorphRatio(float ratio);
    };

    // src: PC_PDB_2019 0x1420d0bc0
    void TreeShape::SetMorphRatio(float ratio)
    {
        NodeData* data = GetWritableData<NodeData>(Change_MorphRatio);
        data->MorphRatio = ratio;
    }
} }
}   // namespace f4m_1420d0bc0

// @f4 0x1420d0bf0
namespace f4m_1420d0bf0 {
// src: PC_PDB_2019 0x1420d0bf0 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (SFstrcmp)
    inline int SFstrcmp(const char* dest, const char* src)
    {
        return strcmp(dest, src);
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (member)
        struct ASStringNode
        {
            const char* pData;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, operator==)
        class ASString : public ASConstString
        {
        public:
            bool operator==(const char* str) const { return SFstrcmp(pNode->pData, str) == 0; }
        };

        // src: PDB 1.10.155 (enum values)
        class MouseCursorEvent
        {
        public:
            enum CursorShapeType
            {
                ARROW = 0,
                HAND = 1,
                IBEAM = 2,
                BUTTON = 3
            };
        };

        // src: PDB 1.10.155 (members, PresetCursorType)
        class MouseState
        {
        public:
            void PresetCursorType(unsigned int type) { CursorType = mPresetCursorType = type; }

            uint8_t unknown000[0x40];
            unsigned int mPresetCursorType;
            unsigned int CursorType;
            uint8_t unknown048[0x8];
        };

        // src: PDB 1.10.155 (member, GetMouseState)
        class MovieImpl
        {
        public:
            MouseState* GetMouseState(unsigned int mouseIndex)
            {
                if (mouseIndex >= 1)
                {
                    return 0;
                }
                return &mMouseState[mouseIndex];
            }

            uint8_t unknown000[0x21d0];
            MouseState mMouseState[1];
        };

        // src: PDB 1.10.155 (slots, member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            virtual ~ASMovieRootBase();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void ChangeMouseCursorType(unsigned int mouseIdx, unsigned int newCursorType) = 0;

            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown008[0x8];
            MovieImpl* pMovieImpl;
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (base, ChangeMouseCursorType)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                virtual void ChangeMouseCursorType(unsigned int mouseIdx, unsigned int newCursorType);

                void SetMouseCursorType(const ASString& cursor, unsigned long mouseIndex);
            };

            void MovieRoot::SetMouseCursorType(const ASString& cursor, unsigned long mouseIndex)
            {
                unsigned int shape = ~0u;
                if (cursor == "arrow")
                {
                    shape = MouseCursorEvent::ARROW;
                }
                else if (cursor == "button")
                {
                    shape = MouseCursorEvent::BUTTON;
                }
                else if (cursor == "hand")
                {
                    shape = MouseCursorEvent::HAND;
                }
                else if (cursor == "ibeam")
                {
                    shape = MouseCursorEvent::IBEAM;
                }

                MouseState* state = GetMovieImpl()->GetMouseState(mouseIndex);
                ChangeMouseCursorType(mouseIndex, shape);
                state->PresetCursorType(shape);
            }
        }
    }
}
}   // namespace f4m_1420d0bf0

// @f4 0x1420d0d40
namespace f4m_1420d0d40 {
struct Obj_1420d0d40
{
    char pad[16];
    __int64 f;
    void FUN_1420d0d40(__int64 v);
};

void Obj_1420d0d40::FUN_1420d0d40(__int64 v)
{
    f = v;
}
}   // namespace f4m_1420d0d40

// @f4 0x1420d0d50
namespace f4m_1420d0d50 {
struct FlagsObject_1420d0d50
{
    uint8_t unk00[0x6a];
    uint16_t flags;      
};

void FUN_1420d0d50(FlagsObject_1420d0d50* object)
{
    object->flags |= 0x800;
}
}   // namespace f4m_1420d0d50

// @f4 0x1420d0d60
namespace f4m_1420d0d60 {
struct Object_1420d0d60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint8_t flags;      
};

bool FUN_142204880(void* object);
void FUN_142203f40(void* object);

void FUN_1420d0d60(Object_1420d0d60* object, bool enable)
{
    if (enable)
    {
        object->flags |= 2;
        if (FUN_142204880(object->unk18))
            FUN_142203f40(object->unk18);
    }
    else
    {
        object->flags &= ~2;
    }
}
}   // namespace f4m_1420d0d60

// @f4 0x1420d0df0
namespace f4m_1420d0df0 {
extern unsigned __int64 DAT_146577eb0;
extern "C" void FUN_1420c6890(void* value);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

struct WeakProxy
{
    int refCount;
};

class Value
{
public:
    // src: PC_PDB_2019 0x1420d0df0
    void SetNull();

private:
    unsigned int Flags;
    union Extra
    {
        WeakProxy* pWeakProxy;
    } Bonus;
    union VU
    {
        struct
        {
            unsigned __int64 pStr;
            unsigned __int64 obj;
        } parts;
    } value;
};

void Value::SetNull()
{
    struct __declspec(align(16)) Scratch
    {
        unsigned __int64 first;
        unsigned __int64 second;
    } scratch;
    unsigned __int64* scratchPtr = &scratch.second;

    unsigned int flags = Flags;
    if ((int)(flags & 0x1F) > 9)
    {
        if (((unsigned char)(flags >> 9) & 1) != 0)
        {
            WeakProxy* proxy = Bonus.pWeakProxy;
            if (--proxy->refCount == 0)
            {
                void* heap = (void*)DAT_146577eb0;
                void** vtable = *(void***)heap;
                ((void (*)(void*, void*))vtable[0x60 / 8])(heap, proxy);
            }
            Flags &= 0xFFFFFDE0;
            Bonus.pWeakProxy = nullptr;
            value.parts.pStr = 0;
            value.parts.obj = 0;
        }
        else
        {
            FUN_1420c6890(this);
        }
    }

    unsigned __int64 savedObject = *scratchPtr;
    Flags &= 0xFFFFFFEC;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    Flags |= 0xC;
    value.parts.pStr = 0;
    value.parts.obj = savedObject;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420d0df0

// @f4 0x1420d0e70
namespace f4m_1420d0e70 {
union ValueData
{
    uint64_t q[2];
    struct { uint64_t a; uint64_t b; } parts;
};

struct Value
{
    uint32_t flags;
    char pad[0xc];
    ValueData data;
};

void FUN_1420d0e70(Value* self)
{
    self->flags = (self->flags & 0xffffffecu) | 0xcu;
    ValueData temp;
    temp.parts.a = 0;
    self->data = temp;
}
}   // namespace f4m_1420d0e70

// @f4 0x1420d0e90
namespace f4m_1420d0e90 {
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

class Value
{
public:
    enum { kKindMask = 0x1f, kNumber = 4, kNamespace = 9 };
    union VU
    {
        double NValue;
        void* VObj[2];
    };
    void FUN_1420c6890() throw();
    void SetNumber(double v);

    unsigned long Flags;
    void* Bonus;
    VU value;
private:
    void ReleaseWeakRef() throw()
    {
        WeakProxy* proxy = (WeakProxy*)Bonus;
        if (--proxy->RefCount == 0)
            DAT_146577eb0->Free(proxy);
    }
    void Release()
    {
        if (IsWeakRef())
        {
            ReleaseWeakRef();
            Bonus = 0;
            Flags &= ~0x21f;
            value.VObj[0] = 0;
            value.VObj[1] = 0;
        }
        else
            FUN_1420c6890();
    }
public:
    enum KindType { kKNum = 4, kKNs = 9 };
    KindType GetKind() const { return KindType(Flags & kKindMask); }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Clean()
    {
        if (GetKind() > kNamespace)
            Release();
    }
};

// src: PC_PDB_2019 0x1420d0e90
void Value::SetNumber(double v)
{
    Clean();
    Flags = (Flags & ~kKindMask) | kNumber;
    VU t;
    t.NValue = v;
    value = t;
}

}}}
}   // namespace f4m_1420d0e90

// @f4 0x1420d0f10
namespace f4m_1420d0f10 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;     // +0x00
    unsigned __int64 Bonus;  // +0x08

    union VU {
        VU(int v) : m_int(v) {}
        VU(unsigned v) : m_uint(v) {}
        VU(double v) : m_num(v) {}

        int m_int;
        unsigned int m_uint;
        double m_num;
        void* pV;
        unsigned char m_bytes[16];
    } value;   // +0x10

    void SetNumberUnsafe(double v);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1420d0f10
void Scaleform::GFx::AS3::Value::SetNumberUnsafe(double v)
{
    Flags = (Flags & ~0x1Bu) | 4u;
    value = v;
}
}   // namespace f4m_1420d0f10

// @f4 0x1420d0f30
namespace f4m_1420d0f30 {
struct RefCounted_1420d0f30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct Holder_1420d0f30
{
    uint8_t unk000[0x120];
    RefCounted_1420d0f30* target;   
};

void FUN_1421aca00(RefCounted_1420d0f30* object);

void FUN_1420d0f30(Holder_1420d0f30* self, RefCounted_1420d0f30** source)
{
    RefCounted_1420d0f30* incoming = *source;
    ++incoming->refCount;

    RefCounted_1420d0f30* previous = self->target;
    if (--previous->refCount == 0)
        FUN_1421aca00(previous);

    self->target = incoming;
}
}   // namespace f4m_1420d0f30

// @f4 0x1420d0f70
namespace f4m_1420d0f70 {
void FUN_1420d33c0(void*, int, void*);

void FUN_1420d0f70(void* apArg1, void* apArg2)
{
    FUN_1420d33c0(apArg1, 1, apArg2);
}
}   // namespace f4m_1420d0f70

// @f4 0x1420d0f80
namespace f4m_1420d0f80 {
struct Object_1420d0f80
{
    uint8_t unk00[0xac];     
    uint32_t unkAC;          
    uint8_t unkB0[0x18];     
    uint32_t unkC8;          
    uint32_t unkCC;          
    uint8_t unkD0[4];        
    uint32_t unkD4;          
    uint32_t unkD8;          
    uint32_t unkDC;          
};

void FUN_1420d0f80(Object_1420d0f80* object, int a, int b, int c, int d, int e)
{
    object->unkCC = (a != -1) ? a : 0;

    if (b != -1)
    {
        object->unkAC = b;
        object->unkC8 = b;
    }
    else
    {
        object->unkAC = 1000;
        object->unkC8 = 1000;
    }

    object->unkD4 = (c != -1) ? c : 5;
    object->unkD8 = (d != -1) ? d : 5;
    object->unkDC = (e != -1) ? e : 10;
}
}   // namespace f4m_1420d0f80
