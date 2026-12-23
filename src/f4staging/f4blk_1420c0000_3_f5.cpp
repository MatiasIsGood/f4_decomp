// src/f4staging/f4blk_1420c0000_3_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x1420c32c0
namespace f4m_1420c32c0 {
// src: PC_PDB_2019 0x1420c32c0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, base classes, template
// arguments)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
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

    // src: PDB 1.10.155 (operator delete)
    template <int Id>
    class NewOverrideBase
    {
    public:
        void operator delete(void* block) { Memory::Free(block); }
    };

    // src: PDB 1.10.155 (member, constructors, destructor, Clear, the conversion to a pointer, the member access)
    template <class Element>
    class Ptr
    {
    public:
        Ptr(Element* object)
        {
            if (object)
            {
                object->AddRef();
            }
            pObject = object;
        }

        Ptr(const Ptr& src)
        {
            if (src.pObject)
            {
                src.pObject->AddRef();
            }
            pObject = src.pObject;
        }

        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        void Clear()
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = 0;
        }

        operator Element*() const { return pObject; }
        Element* operator->() const { return pObject; }

    private:
        Element* pObject;
    };

    // src: PDB 1.10.155 (slot 0, member, GetRefCount)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int GetRefCount() const { return RefCount; }

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (base, member)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    private:
        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (base, members, IsAlive, GetObject, AddRef, Release): stays behind when its object dies
    class WeakPtrProxy : public NewOverrideBase<2>
    {
    public:
        bool IsAlive() const { return pObject != 0; }
        RefCountWeakSupportImpl* GetObject() const { return pObject; }

        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
            {
                delete this;
            }
        }

    private:
        int RefCount;
        RefCountWeakSupportImpl* pObject;
    };

    // src: PDB 1.10.155 (member, comparison with a pointer, the conversion to a Ptr, GetObjectThroughProxy)
    template <class Element>
    class WeakPtr
    {
    public:
        bool operator==(Element* ptr) { return GetObjectThroughProxy() == ptr; }

        operator Ptr<Element>() const { return Ptr<Element>(GetObjectThroughProxy()); }

    private:
        // the object, or none once it has died (the proxy is then let go) or is dying
        Element* GetObjectThroughProxy() const
        {
            Element* object = 0;

            if (pProxy)
            {
                if (pProxy->IsAlive())
                {
                    object = (Element*)pProxy->GetObject();
                    if (object->GetRefCount() == 0)
                    {
                        object = 0;
                    }
                }
                else
                {
                    pProxy.Clear();
                }
            }
            return object;
        }

        mutable Ptr<WeakPtrProxy> pProxy;
    };

    // src: PDB 1.10.155 (base)
    template <class Parent, int Id>
    class RefCountBaseStatImpl : public Parent
    {
    };

    // src: PDB 1.10.155 (base)
    template <class Owner, int Id>
    class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Id>
    {
    };

    // src: PDB 1.10.155 (members, GetPtr)
    template <class Element>
    class AutoPtr
    {
    public:
        Element* GetPtr() const { return pObject; }

    private:
        Element* pObject;
        bool Owner;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Destruct, CopyArrayForward): elements that may be moved in memory
    template <class Element>
    class ConstructorMov
    {
    public:
        static void Destruct(Element* item) { item->~Element(); }
        static void CopyArrayForward(Element* to, const Element* from, unsigned __int64 elementCount)
        {
            memmove(to, from, elementCount * sizeof(Element));
        }
    };

    // src: PDB 1.10.155 (bases)
    template <class Element, int Id>
    struct AllocatorLH : AllocatorBaseLH<Id>, ConstructorMov<Element>
    {
    };

    // src: PDB 1.10.155 (members, ResizeNoConstruct)
    template <class Element, class Store, class Growth>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* heapOwner, unsigned __int64 elementCount);

        Element* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    // src: PDB 1.10.155 (base, Resize): the array itself is the address that names its heap
    template <class Element, class Store, class Growth>
    struct ArrayData : public ArrayDataBase<Element, Store, Growth>
    {
        void Resize(unsigned __int64 elementCount) { this->ResizeNoConstruct(this, elementCount); }
    };

    template <class Contents> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], Clear, RemoveAt)
    template <class Element, class Store, class Growth>
    class ArrayBase<ArrayData<Element, Store, Growth> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        Element& operator[](unsigned __int64 slot) { return Data.Data[slot]; }

        void Clear() { Data.Resize(0); }

        // takes out one element; the ones after it move down
        void RemoveAt(unsigned __int64 slot)
        {
            if (Data.Size == 1)
            {
                Clear();
            }
            else
            {
                Store::Destruct(Data.Data + slot);
                Store::CopyArrayForward(Data.Data + slot, Data.Data + slot + 1, Data.Size - 1 - slot);
                --Data.Size;
            }
        }

    private:
        ArrayData<Element, Store, Growth> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class Element, int Id, class Growth>
    class ArrayLH : public ArrayBase<ArrayData<Element, AllocatorLH<Element, Id>, Growth> >
    {
    };

    // src: PDB 1.10.155 (operator()): the key itself
    template <class KeyType>
    class IdentityHash
    {
    public:
        unsigned __int64 operator()(const KeyType& value) const { return (unsigned __int64)value; }
    };

    // src: PDB 1.10.155 (members, GetHash, CalcHash, operator==, NodeHashF, NodeAltHashF): a key and its value
    template <class KeyType, class MappedType, class HashFunction>
    struct HashNode
    {
        template <class Wanted>
        bool operator==(const Wanted& other) const { return First == other; }

        template <class Wanted>
        static unsigned __int64 CalcHash(const Wanted& lookup) { return HashFunction()(lookup); }

        unsigned __int64 GetHash() const { return HashFunction()(First); }

        struct NodeHashF
        {
            template <class Item>
            unsigned __int64 operator()(const Item& item) const { return item.GetHash(); }
        };

        struct NodeAltHashF
        {
            template <class Item>
            unsigned __int64 operator()(const Item& item) const { return HashNode::CalcHash(item); }
        };

        KeyType First;
        MappedType Second;
    };

    // src: PDB 1.10.155 (members, IsEmpty, GetCachedHash): an entry that recomputes its hash; -2 marks it unused
    template <class KeyedNode, class HashFunction>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64 mask) const { return HashFunction()(Value) & mask; }

        __int64 NextInChain;
        KeyedNode Value;
    };

    // src: PDB 1.10.155 (member, TableType with its members, GetAlt, findIndexAlt, findIndexCore, E): an open hash
    // table; the entries follow the table header in memory
    template <class Element, class HashFunction, class AltHashFunction, class Store, class EntryType>
    class HashSetBase
    {
    public:
        template <class Wanted>
        Element* GetAlt(const Wanted& wanted)
        {
            __int64 found = findIndexAlt(wanted);
            if (found >= 0)
            {
                return &E(found).Value;
            }
            return 0;
        }

    private:
        template <class Wanted>
        __int64 findIndexAlt(const Wanted& wanted) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            unsigned __int64 hash = AltHashFunction()(wanted) & pTable->SizeMask;
            return findIndexCore(wanted, hash);
        }

        // the entry holding the key, found through the chain that starts at its own bucket
        template <class Wanted>
        __int64 findIndexCore(const Wanted& wanted, unsigned __int64 hash) const
        {
            unsigned __int64 position = hash;
            const EntryType* entry = &E(position);

            if (entry->IsEmpty() || (entry->GetCachedHash(pTable->SizeMask) != position))
            {
                return -1;
            }

            for (;;)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hash && entry->Value == wanted)
                {
                    return position;
                }

                position = entry->NextInChain;
                if (position == (unsigned __int64)-1)
                {
                    break;
                }

                entry = &E(position);
            }
            return -1;
        }

        EntryType& E(unsigned __int64 position) { return *(((EntryType*)(pTable + 1)) + position); }
        const EntryType& E(unsigned __int64 position) const { return *(((EntryType*)(pTable + 1)) + position); }

        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        TableType* pTable;
    };

    // src: PDB 1.10.155 (base)
    template <class Element, class HashFunction, class AltHashFunction, class Store, class EntryType>
    class HashSet : public HashSetBase<Element, HashFunction, AltHashFunction, Store, EntryType>
    {
    };

    // src: PDB 1.10.155 (member, Get): a map from keys to values
    template <class KeyType, class MappedType, class HashFunction, class Store, class KeyedNode, class EntryType,
              class ContainerType = HashSet<KeyedNode, typename KeyedNode::NodeHashF, typename KeyedNode::NodeAltHashF,
                                            Store, EntryType> >
    class Hash
    {
    public:
        // the value under the key, none without one
        MappedType* Get(const KeyType& wanted)
        {
            KeyedNode* node = mHash.GetAlt(wanted);
            return node ? &node->Second : 0;
        }

    private:
        ContainerType mHash;
    };

    // src: PDB 1.10.155 (base)
    template <class KeyType, class MappedType, class HashFunction, int Id, class KeyedNode, class EntryType>
    class HashLH : public Hash<KeyType, MappedType, HashFunction, AllocatorLH<KeyType, Id>, KeyedNode, EntryType>
    {
    };

    // src: PDB 1.10.155 (base)
    template <class KeyType, class MappedType, class HashFunction, int Id>
    class HashUncachedLH
        : public HashLH<KeyType, MappedType, HashFunction, Id, HashNode<KeyType, MappedType, HashFunction>,
                        HashsetNodeEntry<HashNode<KeyType, MappedType, HashFunction>,
                                         typename HashNode<KeyType, MappedType, HashFunction>::NodeHashF> >
    {
    };

    // src: PDB 1.10.155 (base)
    template <class KeyType, class MappedType, int Id, class HashFunction>
    class HashIdentityLH : public HashUncachedLH<KeyType, MappedType, HashFunction, Id>
    {
    };

    // src: PDB 1.10.155 (member, constructor)
    class KeyModifiers
    {
    public:
        KeyModifiers() : States(0) {}

    private:
        unsigned char States;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, the event codes, constructor): an event and its input details
        class EventId
        {
        public:
            enum IdCode
            {
                Event_Invalid = 0
            };

            EventId(unsigned long id)
                : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0), RollOverCnt(0), MouseWheelDelta(0)
            {
                ControllerIndex = -1;
            }

        private:
            unsigned long Id;
            unsigned long WcharCode;
            unsigned long KeyCode;
            union
            {
                unsigned char AsciiCode;
                unsigned char ButtonId;
                unsigned int TouchID;
            };
            unsigned char RollOverCnt;
            union
            {
                char ControllerIndex;
                char MouseIndex;
                char KeyboardIndex;
            };
            KeyModifiers KeysState;
            char MouseWheelDelta;
        };

        // src: PDB 1.10.155 (slot 0)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        // src: PDB 1.10.155 (bases, member, GetAvmObjImpl): the display object's ActionScript side sits
        // AvmObjOffset four-byte units into it
        class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>
        {
        public:
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
            }

        private:
            uint8_t unknown018[0x55];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (bases, virtual slot 8 with its name); the slots this function does not call are named
            // by their vtable offsets
            class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
            {
            public:
                virtual void unknown008();
                virtual void unknown010();
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknown030();
                virtual void unknown038();
                virtual bool OnEvent(const EventId& id);
            };

            // src: PDB 1.10.155 (function name and parameter): the ActionScript side of a display object, none for
            // none
            inline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* po)
            {
                if (!po)
                {
                    return 0;
                }
                return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
            }

            // src: PDB 1.10.155 (member, QueueEvents): the display objects listening to each event
            class EventChains
            {
            public:
                typedef ArrayLH<WeakPtr<DisplayObject>, 2, ArrayDefaultPolicy> Chain;

                void QueueEvents(EventId::IdCode evtId);

            private:
                HashIdentityLH<int, AutoPtr<Chain>, 2, IdentityHash<int> > Chains;
            };

            // Queues the event on every display object of its chain still alive; the entries of dead ones are taken
            // out on the way.
            void EventChains::QueueEvents(EventId::IdCode evtId)
            {
                AutoPtr<Chain>* listeners = Chains.Get(evtId);
                if (listeners)
                {
                    Chain* entries = listeners->GetPtr();
                    for (unsigned __int64 position = 0; position < entries->GetSize();)
                    {
                        if ((*entries)[position] == 0)
                        {
                            entries->RemoveAt(position);
                            continue;
                        }
                        EventId evt(evtId);
                        Ptr<DisplayObject> target = (*entries)[position];
                        ToAvmDisplayObj(target)->OnEvent(evt);
                        ++position;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1420c32c0
