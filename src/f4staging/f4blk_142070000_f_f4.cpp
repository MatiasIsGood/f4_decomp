// src/f4staging/f4blk_142070000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14207f0e0
namespace f4m_14207f0e0 {
// src: PC_PDB_2019 0x14207f0e0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    typedef size_t UPInt;
    typedef ptrdiff_t SPInt;

    // src: PDB 1.10.155 (struct, member StatId)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char*, unsigned int) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (class, the slots the code calls)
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
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
        virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo*) = 0;
        virtual void* AllocAutoHeap(const void*, size_t, size_t, const AllocInfo*) = 0;
    };

    extern MemoryHeap* DAT_146577eb0; // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class, AllocAutoHeap and Free)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* owner, size_t bytes, const AllocInfo& allocInfo)
        {
            return DAT_146577eb0->AllocAutoHeap(owner, bytes, &allocInfo);
        }
        static void Free(void* block) { DAT_146577eb0->Free(block); }
    };

    // src: PDB 1.10.155 (class template, the base of the heap-allocated classes: the placement new and the delete)
    template <int StatTag>
    class NewOverrideBase
    {
    public:
        static void* operator new(size_t bytes, const void* heapOwner)
        {
            return Memory::AllocAutoHeap(heapOwner, bytes, AllocInfo(StatTag, 0, 0));
        }
        static void operator delete(void* block, const void*) { Memory::Free(block); }
        static void operator delete(void* block) { Memory::Free(block); }
    };

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    // src: PDB 1.10.155 (class template, the construction of movable objects in place)
    template <class ElemT>
    class ConstructorMov
    {
    public:
        static void Construct(void* where, const ElemT& item) { ::new (where) ElemT(item); }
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

    // src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy; the destructor, ResizeNoConstruct)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef ElemT ItemType;

        ArrayDataBase() : Data(0), Size(0) {}
        ~ArrayDataBase();

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        ElemT* Data;
        UPInt Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, base, PushBack)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
    {
        void PushBack(const ElemT& val)
        {
            ArrayDataBase<ElemT, AllocT, PolicyT>::ResizeNoConstruct(this, this->Size + 1);
            AllocT::Construct(this->Data + this->Size - 1, val);
        }
    };

    // src: PDB 1.10.155 (class template, member Data, PushBack)
    template <class DataT>
    class ArrayBase
    {
    public:
        void PushBack(const typename DataT::ItemType& val) { Data.PushBack(val); }

        DataT Data;
    };

    // src: PDB 1.10.155 (class template, bases)
    template <class ElemT, int StatTag, class PolicyT>
    class ArrayLH : public NewOverrideBase<StatTag>, public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, StatTag>, PolicyT> >
    {
    };

    // src: PDB 1.10.155 (struct template, the pick of a reference without a count)
    template <class T>
    struct Pickable
    {
        explicit Pickable(T* raw) : pV(raw) {}

        T* pV;
    };

    // src: PDB 1.10.155 (class template, member pObject; the constructors, the destructor, SetPtr)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(const Ptr<T>& other)
        {
            if (other.pObject)
                other.pObject->AddRef();

            pObject = other.pObject;
        }
        Ptr(Pickable<T> picked) : pObject(picked.pV) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        Ptr<T>& SetPtr(Pickable<T> picked)
        {
            if (pObject)
                pObject->Release();

            pObject = picked.pV;
            return *this;
        }

    protected:
        T* pObject;
    };

    class RefCountWeakSupportImpl;

    // src: PDB 1.10.155 (class, bases, members RefCount and pObject, AddRef and Release)
    class WeakPtrProxy : public NewOverrideBase<2>
    {
    public:
        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
                delete this;
        }

        int RefCount;
        RefCountWeakSupportImpl* pObject;
    };

    // src: PDB 1.10.155 (class, CreateWeakProxy)
    class RefCountWeakSupportImpl
    {
    public:
        WeakPtrProxy* CreateWeakProxy() const;
    };

    // src: PDB 1.10.155 (class template, member pProxy, the constructors)
    template <class T>
    class WeakPtr
    {
    public:
        WeakPtr(T* target)
        {
            if (target)
                pProxy.SetPtr(Pickable<WeakPtrProxy>(target->CreateWeakProxy()));
        }

        Ptr<WeakPtrProxy> pProxy;
    };

    // src: PDB 1.10.155 (class template, members pObject and Owner, the constructors, the destructor, the assignment, constRelease, GetPtr)
    template <class T>
    class AutoPtr
    {
    public:
        AutoPtr(T* target) : pObject(target), Owner(true) {}
        // The pointer is stored empty first and set after the source gave up its ownership, as the game's copy does.
        AutoPtr(const AutoPtr<T>& src) : pObject(0), Owner(src.Owner) { pObject = src.constRelease(); }
        ~AutoPtr()
        {
            if (pObject && Owner)
            {
                Owner = false;
                delete pObject;
            }
        }

        AutoPtr<T>& operator=(const AutoPtr<T>& p)
        {
            if (this != &p)
            {
                bool otherOwner = p.Owner;
                T* otherObject = p.constRelease();
                if (pObject != otherObject)
                {
                    if (pObject && Owner)
                    {
                        Owner = false;
                        delete pObject;
                    }
                    pObject = otherObject;
                }
                Owner = otherOwner;
            }
            return *this;
        }

        T* GetPtr() const { return pObject; }

        // Gives up the ownership and returns the object; the object is not deleted.
        T* constRelease() const
        {
            Owner = false;
            return pObject;
        }

    private:
        T* pObject;
        mutable bool Owner;
    };

    // src: PDB 1.10.155 (class template, the hash of an integer)
    template <class T>
    class IdentityHash
    {
    public:
        UPInt operator()(const T& data) const { return (UPInt)data; }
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

            NodeRef(const KeyT& key, const ValT& value) : pFirst(&key), pSecond(&value) {}
            NodeRef(const NodeRef& other) : pFirst(other.pFirst), pSecond(other.pSecond) {}

            UPInt GetHash() const { return HashT()(*pFirst); }
        };

        HashNode(const HashNode& from) : First(from.First), Second(from.Second) {}
        HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

        void operator=(const NodeRef& ref)
        {
            First = *ref.pFirst;
            Second = *ref.pSecond;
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

        HashsetNodeEntry(const HashsetNodeEntry& other) : NextInChain(other.NextInChain), Value(other.Value) {}
        HashsetNodeEntry(const typename NodeT::NodeRef& keyRef, SPInt next) : NextInChain(next), Value(keyRef) {}

        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt mask) const { return HashT()(Value) & mask; }
        void SetCachedHash(UPInt) {}
    };

    // src: PDB 1.10.155 (class template: Add, CheckExpand, GetAlt; findIndexAlt, findIndexCore, add, E,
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

        template <class QueryT>
        ValT* GetAlt(const QueryT& key)
        {
            SPInt found = findIndexAlt(key);
            if (found >= 0)
                return &E(found).Value;

            return 0;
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
                    new (vacantEntry) EntryT(*homeEntry);

                    homeEntry->Value = key;
                    homeEntry->NextInChain = vacant;
                }
                else
                {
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

        EntryT& E(UPInt pos)
        {
            return *(((EntryT*)(pTable + 1)) + pos);
        }
        const EntryT& E(UPInt pos) const
        {
            return *(((EntryT*)(pTable + 1)) + pos);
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
        void Add(const RefT& key)
        {
            HashSetBase<ValT, HashT, AltHashT, AllocT, EntryT>::Add(this, key);
        }
    };

    // src: PDB 1.10.155 (class template, member mHash, Add, Get)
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

        ValT* Get(const KeyT& key)
        {
            NodeT* node = mHash.GetAlt(key);
            if (node)
                return &node->Second;

            return 0;
        }    };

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
        // src: PDB 1.10.155 (class, base; the weak proxy)
        class DisplayObject : public RefCountWeakSupportImpl
        {
        };

        // src: PDB 1.10.155 (struct, the enumeration IdCode)
        struct EventId
        {
            enum IdCode
            {
                Event_Invalid
            };
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (class, member Chains; FindObjectIndexInChain, AddToChain)
            class EventChains
            {
            public:
                void AddToChain(EventId::IdCode evtId, DisplayObject* obj);

            private:
                UPInt FindObjectIndexInChain(ArrayLH<WeakPtr<DisplayObject>, 2, ArrayDefaultPolicy>* chain, DisplayObject* obj);

                HashUncachedLH<int, AutoPtr<ArrayLH<WeakPtr<DisplayObject>, 2, ArrayDefaultPolicy> >, IdentityHash<int>, 2> Chains;
            };

            // src: PC_PDB_2019 0x14207f0e0 (function name, parameter names)
            void EventChains::AddToChain(EventId::IdCode evtId, DisplayObject* obj)
            {
                typedef ArrayLH<WeakPtr<DisplayObject>, 2, ArrayDefaultPolicy> ChainType;

                ChainType* receivers;
                AutoPtr<ChainType>* existing = Chains.Get(evtId);
                if (existing)
                {
                    receivers = existing->GetPtr();
                }
                else
                {
                    receivers = new (this) ChainType;
                    AutoPtr<ChainType> owner(receivers);
                    Chains.Add(evtId, owner);
                }

                if (FindObjectIndexInChain(receivers, obj) == (UPInt)-1)
                    receivers->PushBack(WeakPtr<DisplayObject>(obj));
            }
        }
    }
}
}   // namespace f4m_14207f0e0

// @f4 0x14207f960
namespace f4m_14207f960 {
// src: PC_PDB_2019 0x14207f960 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and method names, layouts and template arguments of the stand-in types; gaps and unnamed virtual slots are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the accessors)
    template <class Elem>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(Elem* ptr)
        {
            if (ptr)
                ptr->AddRef();
            pObject = ptr;
        }

        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        Elem* GetPtr() const { return pObject; }
        Elem* operator->() const { return pObject; }
        operator Elem*() const { return pObject; }

    private:
        Elem* pObject;
    };

    // src: PDB 1.10.155 (class, the reference count with its virtual destructor)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

    protected:
        int RefCount;
    };

    // src: PDB 1.10.155 (class, base, AddRef, Release); the non-thread-safe counter is released out of line
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { const_cast<RefCountNTSImpl*>(this)->RefCount++; }
        void Release() const;
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (class, base, member pWeakProxy)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    public:
        virtual ~RefCountWeakSupportImpl();

    protected:
        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class ParentT, int StatTag>
    class RefCountBaseStatImpl : public ParentT
    {
    };

    // src: PDB 1.10.155 (class template, base)
    template <class T, int StatTag>
    class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, StatTag>
    {
    };

    namespace GFx
    {
        class ASMovieRootBase;

        // src: PDB 1.10.155 (enumeration, the values the timeline uses)
        enum PlayState
        {
            State_Playing,
            State_Stopped
        };

        // src: PDB 1.10.155 (class template, base of the display object)
        template <class T>
        class LogBase
        {
        public:
            virtual ~LogBase();
            virtual bool IsVerboseActionErrors() const;
        };

        // src: PDB 1.10.155 (class, base, members Depth and Flags, IsUnloading)
        class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
        {
        public:
            enum
            {
                Mask_Unloading = 0x1000
            };

            bool IsUnloadQueuedUp() const { return Depth < -1; }
            bool IsUnloading() const { return (Flags & Mask_Unloading) != 0 || IsUnloadQueuedUp(); }

        protected:
            ASMovieRootBase* pASRoot;
            unsigned int Id;
            int Depth;
            unsigned char unknown030[0x38];
            unsigned short ClipDepth;
            unsigned short Flags;
            unsigned char unknown06c[0x4];
        };

        // src: PDB 1.10.155 (class, base)
        class DisplayObject : public DisplayObjectBase
        {
        protected:
            unsigned char unknown070[0x18];
            unsigned short Flags;
        };

        // src: PDB 1.10.155 (class, base, member Flags, IsAdvanceDisabled, IsInPlayList, AddToOptimizedPlayList)
        class InteractiveObject : public DisplayObject
        {
        public:
            enum
            {
                Mask_NoAdvanceLocal = 0x000004,
                Mask_NoAdvanceGlobal = 0x000008
            };

            bool IsAdvanceDisabled() const { return (Flags & (Mask_NoAdvanceLocal | Mask_NoAdvanceGlobal)) != 0; }

            bool IsInPlayList() const;
            void AddToOptimizedPlayList();

        protected:
            unsigned char unknown090[0x28];
            unsigned long Flags;
            unsigned char unknown0bc[0x1c];
        };

        class DisplayList;

        // src: PDB 1.10.155 (class, the list of the children; UnloadMarkedObjects is called out of line)
        class DisplayList
        {
        public:
            void UnloadMarkedObjects(DisplayObjectBase* owner);

        private:
            unsigned char unknown000[0x30];
        };

        // src: PDB 1.10.155 (class, base, member mDisplayList)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            DisplayList mDisplayList;

        private:
            void* pRootNode;
        };

        // src: PDB 1.10.155 (class, base, the frame members; the vtable slots are named by offset except the two the function calls)
        class Sprite : public DisplayObjContainer
        {
        public:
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
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual void unknown2c8();
            virtual void unknown2d0();
            virtual void unknown2d8();
            virtual void unknown2e0();
            virtual void unknown2e8();
            virtual void unknown2f0();
            virtual void unknown2f8();
            virtual void unknown300();
            virtual void unknown308();
            virtual void unknown310();
            virtual void unknown318();
            virtual void unknown320();
            virtual void unknown328();
            virtual void unknown330();
            virtual void unknown338();
            virtual void unknown340();
            virtual void unknown348();
            virtual void unknown350();
            virtual unsigned int GetCurrentFrame() const;
            virtual void unknown360();
            virtual void unknown368();
            virtual void unknown370();
            virtual void unknown378();
            virtual void unknown380();
            virtual void unknown388();
            virtual void unknown390();
            virtual PlayState GetPlayState() const;

            void IncrementFrameAndCheckForLoop();
            void ExecuteFrameTags(unsigned int frame);
        };

        // src: PDB 1.10.155 (class, the base of the display object's script side; its vtable slots are named by offset)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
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
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
        };

        // src: PDB 1.10.155 (class, base of the interactive objects' script side)
        class AvmInteractiveObjBase
        {
        public:
            virtual void unknown000();
        };

        // src: PDB 1.10.155 (class, base)
        class AvmDisplayObjContainerBase : public AvmInteractiveObjBase
        {
        };

        // src: PDB 1.10.155 (class, base, AdvanceFrame)
        class AvmSpriteBase : public AvmDisplayObjContainerBase
        {
        public:
            virtual void AdvanceFrame(bool nextFrame, float framePos);
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (class, base, member pDispObj)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            protected:
                void* pAS3CollectiblePtr;
                void* pAS3RawPtr;
                DisplayObject* pDispObj;
                const char* pClassName;
                void* AppDomain;
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (class, base)
            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            protected:
                unsigned char MouseOverCnt;
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (class, base, GetDisplayList)
            class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
            {
            protected:
                DisplayList& GetDisplayList() const { return static_cast<DisplayObjContainer*>(pDispObj)->mDisplayList; }
            };

            // src: PDB 1.10.155 (class, bases, members Flags, GetSprite, the need-execute-frame flag, AdvanceFrame)
            class AvmSprite : public AvmDisplayObjContainer, public AvmSpriteBase
            {
            public:
                enum
                {
                    Flag_NeedExecuteFrame = 0x02
                };

                virtual void ExecuteInitActionFrameTags(unsigned int frame);
                virtual void AdvanceFrame(bool nextFrame, float framePos);

                Sprite* GetSprite() const { return static_cast<Sprite*>(pDispObj); }

                void SetNeedExecuteFrameFlag(bool v = true)
                {
                    if (v)
                    {
                        Flags |= Flag_NeedExecuteFrame;
                        if (GetSprite()->IsInPlayList())
                            GetSprite()->AddToOptimizedPlayList();
                    }
                    else
                        Flags &= ~Flag_NeedExecuteFrame;
                }

                bool IsNeedExecuteFrameFlagSet() const { return (Flags & Flag_NeedExecuteFrame) != 0; }

            private:
                unsigned char unknown058[0x10];
                unsigned char Flags;
            };

            // src: PC_PDB_2019 0x14207f960 (function name, parameter names)
            void AvmSprite::AdvanceFrame(bool nextFrame, float framePos)
            {
                Ptr<Sprite> sprite = GetSprite();
                if (sprite->IsAdvanceDisabled() || sprite->IsUnloading())
                    return;

                if (nextFrame && !IsNeedExecuteFrameFlagSet())
                {
                    unsigned int frame = sprite->GetCurrentFrame();

                    if (sprite->GetPlayState() == State_Playing)
                    {
                        unsigned int oldFrame = frame;
                        sprite->IncrementFrameAndCheckForLoop();
                        frame = sprite->GetCurrentFrame();

                        if (frame != oldFrame)
                        {
                            ExecuteInitActionFrameTags(frame);
                            sprite->ExecuteFrameTags(frame);
                            SetNeedExecuteFrameFlag();
                        }
                    }

                    if (frame == 0)
                        GetDisplayList().UnloadMarkedObjects(GetSprite());
                }
            }
        }
    }
}
}   // namespace f4m_14207f960

// @f4 0x14207fb00
namespace f4m_14207fb00 {
// Scaleform::GFx::AS3::MovieRoot::AdvanceFrame
// src: PC_PDB_2019 0x14207fb00
// src: Scaleform GFx 4.3 Src/GFx/AS3/AS3_MovieRoot.cpp:1364 (function body)

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned int UInt32;
typedef unsigned __int64 UInt64;
typedef unsigned __int64 UPInt;

class AmpStats;

// src: Scaleform GFx 4.3 Src/Kernel/SF_RefCount.h:364
template <class C>
class Ptr
{
protected:
    C* pObject;

public:
    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
};

namespace GFx {

class DisplayObject;
class DisplayObjContainer;
class AvmDisplayObjContainerBase;

// src: Scaleform GFx 4.3 Src/GFx/GFx_Event.h (EventId::IdCode)
struct EventId
{
    enum IdCode
    {
        Event_Render = 0x1000013
    };
};

// src: Scaleform GFx 4.3 Src/GFx/GFx_MovieDef.h:1318 (MovieDataDef data, layout from the PDB)
struct MovieHeaderData
{
    UInt32 FileLength;
};

struct LoadTaskData
{
    char pad_00[0x50];
    MovieHeaderData Header;
};

// src: Scaleform GFx 4.3 Src/GFx/GFx_MovieDef.h
class MovieDataDef
{
public:
    char pad_00[0x40];
    Ptr<LoadTaskData> pData;

    // src: Scaleform GFx 4.3 Src/GFx/GFx_MovieDef.h:834
    UInt32 GetFileBytes() const { return pData->Header.FileLength; }
};

// src: Scaleform GFx 4.3 Src/GFx/GFx_MovieDef.h:1229 (MovieDefImpl::BindTaskData)
class BindTaskData
{
public:
    char pad_00[0x18];
    Ptr<MovieDataDef> pDataDef;
    char pad_20[0xf4 - 0x20];
    // src: Scaleform GFx 4.3 Src/GFx/GFx_MovieDef.h:1292 (declared volatile there: the binding thread writes it)
    volatile UInt32 BytesLoaded;

    MovieDataDef* GetDataDef() const { return pDataDef; }
    UInt32 GetBytesLoaded() const { return BytesLoaded; }
};

// src: Scaleform GFx 4.3 Src/GFx/GFx_Player.h:183 (MovieDef virtual slots), GFx_MovieDef.h:1429
class MovieDefImpl
{
public:
    virtual ~MovieDefImpl();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual unsigned GetLoadingFrame() const;
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual unsigned GetFrameCount() const;

    char pad_08[0x30];
    Ptr<BindTaskData> pBindData;

    MovieDataDef* GetDataDef() const { return pBindData->GetDataDef(); }
    UInt32 GetFileBytes() const { return GetDataDef()->GetFileBytes(); }
    UInt32 GetBytesLoaded() const { return pBindData->GetBytesLoaded(); }
};

// src: Scaleform GFx 4.3 Src/GFx/GFx_DisplayObject.h:60
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual void* ToAvmInteractiveObjBase() = 0;
    virtual void* ToAvmSpriteBase() = 0;
    virtual void* ToAvmButttonBase() = 0;
    virtual void* ToAvmTextFieldBase() = 0;
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
};

// src: Scaleform GFx 4.3 Src/GFx/GFx_DisplayObject.h (DisplayObjectBase, layout from the PDB)
class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();

    char pad_08[0x6d - 0x08];
    UByte AvmObjOffset;

    // src: Scaleform GFx 4.3 Src/GFx/GFx_DisplayObject.h:948
    AvmDisplayObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<UInt32*>(this) + AvmObjOffset);
    }
};

class DisplayObject : public DisplayObjectBase
{
};

class DisplayObjContainer : public DisplayObject
{
};

// Virtual slot 66 is GetResourceMovieDef (GFx_InteractiveObject.h:196).
class InteractiveObject
{
public:
    virtual ~InteractiveObject();
    virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03(); virtual void vfunc_04();
    virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07(); virtual void vfunc_08();
    virtual void vfunc_09(); virtual void vfunc_10(); virtual void vfunc_11(); virtual void vfunc_12();
    virtual void vfunc_13(); virtual void vfunc_14(); virtual void vfunc_15(); virtual void vfunc_16();
    virtual void vfunc_17(); virtual void vfunc_18(); virtual void vfunc_19(); virtual void vfunc_20();
    virtual void vfunc_21(); virtual void vfunc_22(); virtual void vfunc_23(); virtual void vfunc_24();
    virtual void vfunc_25(); virtual void vfunc_26(); virtual void vfunc_27(); virtual void vfunc_28();
    virtual void vfunc_29(); virtual void vfunc_30(); virtual void vfunc_31(); virtual void vfunc_32();
    virtual void vfunc_33(); virtual void vfunc_34(); virtual void vfunc_35(); virtual void vfunc_36();
    virtual void vfunc_37(); virtual void vfunc_38(); virtual void vfunc_39(); virtual void vfunc_40();
    virtual void vfunc_41(); virtual void vfunc_42(); virtual void vfunc_43(); virtual void vfunc_44();
    virtual void vfunc_45(); virtual void vfunc_46(); virtual void vfunc_47(); virtual void vfunc_48();
    virtual void vfunc_49(); virtual void vfunc_50(); virtual void vfunc_51(); virtual void vfunc_52();
    virtual void vfunc_53(); virtual void vfunc_54(); virtual void vfunc_55(); virtual void vfunc_56();
    virtual void vfunc_57(); virtual void vfunc_58(); virtual void vfunc_59(); virtual void vfunc_60();
    virtual void vfunc_61(); virtual void vfunc_62(); virtual void vfunc_63(); virtual void vfunc_64();
    virtual void vfunc_65();
    virtual MovieDefImpl* GetResourceMovieDef() const;
};

// src: Scaleform GFx 4.3 Src/GFx/GFx_PlayerImpl.h:560 (MovieImpl, layout from the PDB)
class MovieImpl
{
public:
    char pad_00[0x30];
    Ptr<AmpStats> AdvanceStats;
    char pad_38[0x50 - 0x38];
    InteractiveObject* pMainMovie;

    InteractiveObject* GetMainContainer() const { return pMainMovie; }
};

// src: Scaleform GFx 4.3 Src/GFx/GFx_ASMovieRootBase.h:41
class ASMovieRootBase
{
public:
    virtual ~ASMovieRootBase();
    virtual void SetMovie(MovieImpl* pmovie);
    virtual void AdvanceFrame(bool nextFrame) = 0;
    virtual void ChangeMouseCursorType(unsigned mouseIdx, unsigned newCursorType) = 0;
    virtual bool CheckAvm() = 0;
    virtual void ClearDisplayList() = 0;
    virtual void* CreateMovieDefRootNode(void* pheap, MovieDefImpl* pdefImpl, bool importFlag) = 0;
    virtual void DoActions() = 0;
    virtual InteractiveObject* FindTarget(const void* path) const = 0;
    virtual void ForceCollect(unsigned gcFlags) = 0;
    virtual void ForceEmergencyCollect() = 0;
    virtual void SuspendGC(bool suspend) = 0;
    virtual void ScheduleGC(unsigned gcFlags) = 0;
    virtual void GenerateMouseEvents(unsigned mouseIndex) = 0;
    virtual void GenerateTouchEvents(unsigned mouseStateIndex);
    virtual void GenerateGestureEvents(InteractiveObject* topmost, unsigned phase);
    virtual DisplayObjContainer* GetRootMovie(DisplayObject* dobj = 0) const = 0;

protected:
    int RefCount;
    MovieImpl* pMovieImpl;
    void* pASSupport;
    UByte AVMVersion;
};

namespace AS3 {

class AvmDisplayObj;

// src: Scaleform GFx 4.3 Src/GFx/AS3/AS3_GC.h:66
template <int Stat>
class RefCountBaseGC
{
    template <typename T> friend class SPtr;

    enum
    {
        Mask_State = 0x7,
        Shift_State = 28,
        Flag_ToBeFinalized = 0x0400000,
        Mask_RefCount = 0x03FFFFF
    };

    enum States
    {
        State_InUse = 0
    };

public:
    virtual ~RefCountBaseGC();

private:
    UPInt pRCCRaw;
    const RefCountBaseGC* pNext;
    const RefCountBaseGC* pPrev;
    mutable UInt32 RefCount;

    void Increment() const
    {
        ++RefCount;
    }
    unsigned Decrement() const
    {
        return ((--RefCount) & Mask_RefCount);
    }
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }

    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }

    void ReleaseInternal() const;

    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }

    void Release() const
    {
        if (IsRefCntZero())
            return;

        Decrement();
        ReleaseInternal();
    }
};

// src: Scaleform GFx 4.3 Src/GFx/AS3/Abc/AS3_Abc_Type.h:134
template <typename T>
class SPtr
{
public:
    typedef T ObjType;

    SPtr(ObjType* v = 0)
        : pObject(v)
    {
        AddRef();
    }
    ~SPtr()
    {
        Release();
    }

    ObjType* operator->() const
    {
        return pObject;
    }
    ObjType* GetPtr() const
    {
        return pObject;
    }
    operator ObjType*() const
    {
        return pObject;
    }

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
            if ((UPInt)pObject & 1)
                pObject = (ObjType*)((UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }

    mutable ObjType* pObject;
};

namespace Instances { namespace fl_display {

class LoaderInfo
{
public:
    void ExecuteInitEvent(GFx::DisplayObject* dobj);
    void ExecuteProgressEvent(UInt64 bytesLoaded, UInt64 totalBytes);
    void ExecuteCompleteEvent();
};

// src: Scaleform GFx 4.3 Src/GFx/AS3/Obj/Display/AS3_Obj_Display_DisplayObject.h (layout from the PDB)
class DisplayObject : public RefCountBaseGC<328>
{
public:
    char pad_28[0x58 - 0x28];
    SPtr<LoaderInfo> pLoaderInfo;
};

}} // namespace Instances::fl_display

// DisplayObject::HasLoaderInfo (out of line, no binding in the kit)
bool FUN_1422528b0(const Instances::fl_display::DisplayObject* object);

// src: Scaleform GFx 4.3 Src/GFx/AS3/AS3_AvmDisplayObj.h:48
class AvmDisplayObj : public AvmDisplayObjBase
{
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject* pAS3RawPtr;

protected:
    GFx::DisplayObject* pDispObj;
    const char* pClassName;
    void* AppDomain;
    UByte Flags;

public:
    inline Instances::fl_display::DisplayObject* GetAS3Obj() const;
};

// src: Scaleform GFx 4.3 Src/GFx/AS3/AS3_AvmDisplayObj.h:281
inline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
{
    union
    {
        UPInt v;
        Instances::fl_display::DisplayObject* p;
    } u;
    u.p = (pAS3RawPtr) ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
    if (u.v & 1)
        u.v -= 1;
    return u.p;
}

class AvmInteractiveObjBase
{
public:
    virtual ~AvmInteractiveObjBase();
};

// src: Scaleform GFx 4.3 Src/GFx/AS3/AS3_AvmInteractiveObj.h:45
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
    UByte MouseOverCnt;
};

} // namespace AS3

class AvmDisplayObjContainerBase
{
public:
    virtual ~AvmDisplayObjContainerBase();
};

namespace AS3 {

// src: Scaleform GFx 4.3 Src/GFx/AS3/AS3_AvmDisplayObjContainer.h:29
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
{
};

// src: Scaleform GFx 4.3 Src/GFx/AS3/AS3_AvmDisplayObjContainer.h:195
inline AvmDisplayObjContainer* ToAvmDisplayObjContainer(DisplayObjContainer* po)
{
    if (!po)
        return 0;
    return static_cast<AvmDisplayObjContainer*>(po->GetAvmObjImpl()->ToAvmDispContainerBase());
}

// src: Scaleform GFx 4.3 Src/GFx/AS3/AS3_GC.h:1278
class ASRefCountCollector
{
public:
    char pad_00[0xe0];
    unsigned CollectionScheduledFlags;

    void ForceCollect(AmpStats* ampStats, unsigned flags);
    void AdvanceFrame(unsigned* movieFrameCnt, unsigned* movieLastCollectFrame, AmpStats* ampStats);

    // src: Scaleform GFx 4.3 Src/GFx/AS3/AS3_GC.h:1342
    void CollectIfScheduled(AmpStats* ampStats)
    {
        if (CollectionScheduledFlags)
        {
            unsigned flags = CollectionScheduledFlags;
            CollectionScheduledFlags = 0;
            ForceCollect(ampStats, flags);
        }
    }
};

// src: Scaleform GFx 4.3 Src/GFx/AS3/AS3_MovieRoot.h:220
struct MemoryContextImpl
{
    char pad_00[0x20];
    Ptr<ASRefCountCollector> ASGC;
};

class EventChains
{
public:
    void QueueEvents(EventId::IdCode evtId);
};

// src: Scaleform GFx 4.3 Src/GFx/AS3/AS3_MovieRoot.h (layout from the PDB)
class MovieRoot : public ASMovieRootBase
{
public:
    enum MainLoaderInfoEventsStateFlags
    {
        MLISE_InitExecuted = 1,
        MLISE_Completed = 2
    };

    virtual void AdvanceFrame(bool nextFrame);

    void QueueEventChain(EventId::IdCode evtId)
    {
        mEventChains.QueueEvents(evtId);
    }
    void ValidateStage() { StageInvalidated = false; }
    bool IsStageInvalidated() const { return StageInvalidated; }

    char pad_28[0x40 - 0x28];
    MemoryContextImpl* MemContext;
    char pad_48[0x78 - 0x48];
    unsigned NumAdvancesSinceCollection;
    unsigned LastCollectionFrame;
    char pad_80[0x150 - 0x80];
    EventChains mEventChains;
    char pad_151[0x460 - 0x151];
    bool StageInvalidated;
    UByte MainLoaderInfoEventsState;
};

// src: Scaleform GFx 4.3 Src/GFx/AS3/AS3_MovieRoot.cpp:1364
void MovieRoot::AdvanceFrame(bool nextFrame)
{
    if (!(MainLoaderInfoEventsState & MLISE_Completed))
    {
        MovieDefImpl* md = pMovieImpl->GetMainContainer()->GetResourceMovieDef();
        DisplayObjContainer* rt = GetRootMovie(0);
        SPtr<Instances::fl_display::DisplayObject> as3obj = ToAvmDisplayObjContainer(rt)->GetAS3Obj();

        if (as3obj && FUN_1422528b0(as3obj))
        {
            if (!(MainLoaderInfoEventsState & MLISE_InitExecuted))
            {
                // init
                as3obj->pLoaderInfo->ExecuteInitEvent(rt);
                MainLoaderInfoEventsState |= MLISE_InitExecuted;
            }
            bool loadingFinished = (md->GetLoadingFrame() >= md->GetFrameCount());

            // progress: only on a full frame
            if (nextFrame || loadingFinished)
            {
                as3obj->pLoaderInfo->ExecuteProgressEvent(md->GetBytesLoaded(),
                                                          md->GetFileBytes());
            }

            if (loadingFinished)
            {
                // finished: fire the COMPLETE event
                as3obj->pLoaderInfo->ExecuteCompleteEvent();
                MainLoaderInfoEventsState |= MLISE_Completed;
            }
        }
        else
            MainLoaderInfoEventsState |= MLISE_Completed;
    }

    if (IsStageInvalidated())
    {
        // fire RENDER events
        QueueEventChain(EventId::Event_Render);
        DoActions();
        ValidateStage();
    }

    if (nextFrame)
    {
        // collect if System.gc scheduled a collection
        if (MemContext->ASGC)
        {
            MemContext->ASGC->CollectIfScheduled(pMovieImpl->AdvanceStats);
            MemContext->ASGC->AdvanceFrame(&NumAdvancesSinceCollection, &LastCollectionFrame,
                                           pMovieImpl->AdvanceStats);
        }
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14207fb00
