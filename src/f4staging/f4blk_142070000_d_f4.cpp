// src/f4staging/f4blk_142070000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14207d070
namespace f4m_14207d070 {
// src: PC_PDB_2019 0x14207d070 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member and method names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, the constructor from a pointer, destructor)
    template <class Pointee>
    class Ptr
    {
    public:
        Ptr(Pointee* object)
        {
            if (object)
                object->AddRef();
            pObject = object;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

    private:
        Pointee* pObject;
    };

    // src: PDB 1.10.155 (class)
    template <class Element, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (operator()): the key itself
    template <class KeyType>
    class IdentityHash
    {
    public:
        unsigned __int64 operator()(const KeyType& value) const { return (unsigned __int64)value; }
    };

    // src: PDB 1.10.155 (members, NodeRef with its members, constructor and GetHash, GetHash, CalcHash, operator==,
    // NodeHashF, NodeAltHashF): a key and its value
    template <class KeyType, class MappedType, class HashFunction>
    struct HashNode
    {
        // a key and a value referred to, to be copied into a new node
        struct NodeRef
        {
            NodeRef(const KeyType& keyRef, const MappedType& valueRef) : pFirst(&keyRef), pSecond(&valueRef) {}

            unsigned __int64 GetHash() const { return HashFunction()(*pFirst); }

            const KeyType* pFirst;
            const MappedType* pSecond;
        };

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

    // src: PDB 1.10.155 (member, TableType with its members, GetAlt, Add, add, findIndexAlt, findIndexCore, E): an open
    // hash table; the entries follow the table header in memory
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

        template <class Reference>
        void Add(void* heapAddress, const Reference& item)
        {
            unsigned __int64 hash = HashFunction()(item);
            add(heapAddress, item, hash);
        }

    private:
        template <class Reference>
        void add(void* heapAddress, const Reference& item, unsigned __int64 hash);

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

    // src: PDB 1.10.155 (base, Add)
    template <class Element, class HashFunction, class AltHashFunction, class Store, class EntryType>
    class HashSet : public HashSetBase<Element, HashFunction, AltHashFunction, Store, EntryType>
    {
    public:
        template <class Reference>
        void Add(const Reference& item)
        {
            HashSetBase<Element, HashFunction, AltHashFunction, Store, EntryType>::Add(this, item);
        }
    };

    // src: PDB 1.10.155 (member, Get, Add): a map from keys to values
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

        void Add(const KeyType& newKey, const MappedType& newValue)
        {
            typename KeyedNode::NodeRef item(newKey, newValue);
            mHash.Add(item);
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

    namespace GFx
    {
        // src: PDB 1.10.155 (AddRef, Release)
        class Resource
        {
        public:
            void AddRef();
            void Release();
        };

        // src: PDB 1.10.155 (base)
        class MovieDefImpl : public Resource
        {
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (members, the nested LoadedMovieDefInfo with its members and constructor,
            // AddLoadedMovieDef and its parameter); the range this function does not touch is a gap
            class MovieRoot
            {
            public:
                struct LoadedMovieDefInfo
                {
                    LoadedMovieDefInfo(MovieDefImpl* movieDef) : pMovieDef(movieDef), UseCnt(1) {}

                    Ptr<MovieDefImpl> pMovieDef;
                    unsigned UseCnt;
                };

                void AddLoadedMovieDef(MovieDefImpl* defImpl);

            private:
                uint8_t unknown000[0x468];
                HashIdentityLH<MovieDefImpl*, LoadedMovieDefInfo, 2, IdentityHash<MovieDefImpl*> > LoadedMovieDefs;
            };

            // One more use of a loaded movie: its count goes up, or it is recorded with a count of one.
            void MovieRoot::AddLoadedMovieDef(MovieDefImpl* defImpl)
            {
                LoadedMovieDefInfo* loaded = LoadedMovieDefs.Get(defImpl);
                if (loaded)
                    ++loaded->UseCnt;
                else
                    LoadedMovieDefs.Add(defImpl, LoadedMovieDefInfo(defImpl));
            }
        }
    }
}
}   // namespace f4m_14207d070

// @f4 0x14207d190
namespace f4m_14207d190 {
// src: PC_PDB_2019 0x14207d190 (function name)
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

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PushDefault, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        T& PushDefault();
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 i) { return Data.Data[i]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef); the reference count
            // is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals, the
            // PDB lacks the enumerators); the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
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

            // src: PDB 1.10.155 (class, base)
            class Traits : public GASRefCountBase
            {
            public:
                unsigned char unknown028[0x60];
            };

            // src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
            class WeakProxy : public NewOverrideBase<328>
            {
            public:
                void Release() const
                {
                    if (--RefCount == 0)
                        delete this;
                }

                mutable int RefCount;
                GASRefCountBase* pObject;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor from an index)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(unsigned __int64 ind) : Index(ind) {}

            private:
                unsigned __int64 Index;
            };

            // src: PDB 1.10.155 (class, enum type BindingType)
            class SlotInfo
            {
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

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructor of a method index value, the
            // destructor, the kind enumerators, GetKind, AsInt, Assign, the release helpers)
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

                Value(long ind, const Traits& tr, KindType k)
                    : Flags(k)
                    , value(ind, tr)
                {
                }

                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                long AsInt() const { return value.VS._1.VInt; }

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                void Assign(const Value& other);

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructor)
                union V1U
                {
                    long VInt;
                    void* VObj;
                };

                union V2U
                {
                    void* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU(long v, const Traits& tr)
                    {
                        VS._2.pTraits = &tr;
                        VS._1.VInt = v;
                    }

                    double VNumber;
                    VStruct VS;
                };

                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseWeakRef() { Bonus.pWeakProxy->Release(); }
                void ReleaseInternal();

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

            // src: PDB 1.10.155 (class, members pTraits and VTMethods, GetTraits, AddMethod)
            class VTable
            {
            public:
                AbsoluteIndex AddMethod(const Value& m, SlotInfo::BindingType dt);

            private:
                const Traits& GetTraits() const { return *pTraits; }

                Traits* pTraits;
                ArrayLH<Value, 331, ArrayDefaultPolicy> VTMethods;
            };

            // A method of the class: its place (and the setter's or getter's neighbour) is made in the table, and an
            // int value (a method index) becomes a method-index value of this vtable's traits
            // src: PC_PDB_2019 0x14207d190 (function name)
            // written after the Scaleform GFx 4.3 source
            AbsoluteIndex VTable::AddMethod(const Value& m, SlotInfo::BindingType dt)
            {
                unsigned __int64 at;

                switch (dt)
                {
                case SlotInfo::BT_Code:
                    at = VTMethods.GetSize();
                    VTMethods.PushDefault();
                    break;
                case SlotInfo::BT_Get:
                    at = VTMethods.GetSize();
                    VTMethods.PushDefault();
                    // the place of a setter
                    VTMethods.PushDefault();
                    break;
                case SlotInfo::BT_Set:
                    // the place of a getter
                    VTMethods.PushDefault();
                    at = VTMethods.GetSize();
                    VTMethods.PushDefault();
                    break;
                default:
                    at = 0;
                    break;
                }

                if (m.GetKind() == Value::kInt)
                    VTMethods[at] = Value(m.AsInt(), GetTraits(), Value::kMethodInd);
                else
                    VTMethods[at] = m;

                return AbsoluteIndex(VTMethods.GetSize() - (dt == SlotInfo::BT_Code ? 1 : 2));
            }
        }
    }
}
}   // namespace f4m_14207d190

// @f4 0x14207d2b0
namespace f4m_14207d2b0 {
// src: PC_PDB_2019 0x14207d2b0
extern bool DAT_143866608;

namespace Scaleform {

class MemoryHeap
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void* Alloc(unsigned __int64 size, const void* info); // slot 10 (+0x50)
};

template <class T> class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
    T* pV;
};

namespace GFx { namespace AS3 {

class VM
{
public:
    char pad[0x30];
    MemoryHeap* pHeap; // +0x30
    MemoryHeap* GetMemoryHeap() const { return pHeap; }
};

class GASRefCountBase
{
public:
    void AddRef() const
    {
        RefCount = (RefCount + 1) & 0x8FBFFFFF;
    }
    void* vtbl;
    char pad[0x18];
    mutable unsigned int RefCount; // +0x20
};

template <class T> class SPtr
{
public:
    SPtr(T* p) : pObject(p)
    {
        if (p)
            p->AddRef();
    }
    SPtr(const Pickable<T>& v) : pObject(v.pV) {}
    T* pObject;
};

class VMAppDomain : public GASRefCountBase
{
public:
    VMAppDomain(VM& vm, VMAppDomain* parent);
    static void* operator new(size_t size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
    char pad24[0x2c];

    SPtr<VMAppDomain> AddNewChild(VM& vm);
};

SPtr<VMAppDomain> VMAppDomain::AddNewChild(VM& vm)
{
    if (DAT_143866608)
        return SPtr<VMAppDomain>(Pickable<VMAppDomain>(new (vm.GetMemoryHeap()) VMAppDomain(vm, this)));
    return SPtr<VMAppDomain>(this);
}

} } }
}   // namespace f4m_14207d2b0

// @f4 0x14207d550
namespace f4m_14207d550 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual void VFunc20();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual void VFunc40();
    virtual void VFunc48();
    virtual void* Alloc(size_t size, void* allocInfo = 0);
};

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void Release();
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr() : pObject(0) {}
    Ptr(T& obj) : pObject(&obj) {}
    ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }

    operator T*() const { return pObject; }
};

class String {
public:
    uint64_t pData;

    size_t GetLength() const;
};

namespace GFx {

class State : public RefCountVImpl {
public:
    enum StateType {
        State_TaskManager = 0x18
    };
};

class TaskManager : public State {
};

class StateBag {
public:
    virtual ~StateBag();
    virtual StateBag* GetStateBagImpl() const;
    virtual void SetState(State::StateType state, State* pstate);
    virtual State* GetStateAddRef(State::StateType state) const;

    Ptr<TaskManager> GetTaskManager() const {
        return *static_cast<TaskManager*>(GetStateAddRef(State::State_TaskManager));
    }
};

class LoadQueueEntry {
public:
    enum LoadMethod {
        LM_None = 0
    };

    enum LoadType {
        LT_LoadVariables = 0x04,
        LT_LoadBinary = 0x20
    };

    virtual ~LoadQueueEntry();
    LoadQueueEntry* pNext;
    LoadType Type;
    LoadMethod Method;
    String URL;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

class Movie {
public:
    virtual ~Movie();
    uint64_t unk08;
};

class MovieImpl : public Movie, public StateBag {
public:
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    MemoryHeap* pHeap;

    MemoryHeap* GetHeap() const { return pHeap; }
    void AddLoadQueueEntry(LoadQueueEntry* pentry);
};

namespace AS3 {

namespace Instances {
namespace fl_net {
class URLRequest;
class URLLoader;
}
}

class LoadQueueEntry : public GFx::LoadQueueEntry {
public:
    static void* operator new(size_t size, MemoryHeap* pheap) {
        return pheap->Alloc(size, 0);
    }
    static void operator delete(void*, MemoryHeap*) {}

    LoadQueueEntry(
        Instances::fl_net::URLRequest* urlRequest,
        Instances::fl_net::URLLoader* loader,
        GFx::LoadQueueEntry::LoadMethod method,
        bool quietOpen);
};

class MovieRoot {
public:
    uint64_t unk00;
    uint64_t unk08;
    MovieImpl* pMovieImpl;

    void AddNewLoadQueueEntry(
        Instances::fl_net::URLRequest* urlRequest,
        Instances::fl_net::URLLoader* loader,
        GFx::LoadQueueEntry::LoadMethod method);

    void AddLoadQueueEntryMT(LoadQueueEntry* pentry);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

bool FUN_1421c7660(Scaleform::GFx::AS3::Instances::fl_net::URLLoader* loader);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x14207d550
void MovieRoot::AddNewLoadQueueEntry(
    Instances::fl_net::URLRequest* urlRequest,
    Instances::fl_net::URLLoader* loader,
    GFx::LoadQueueEntry::LoadMethod method) {
    LoadQueueEntry* pentry = new (pMovieImpl->GetHeap()) LoadQueueEntry(urlRequest, loader, method, false);
    if (pentry) {
        pentry->Type = FUN_1421c7660(loader) ? LoadQueueEntry::LT_LoadBinary : LoadQueueEntry::LT_LoadVariables;
        if (pentry->URL.GetLength() > 0 && pMovieImpl->GetTaskManager()) {
            AddLoadQueueEntryMT(pentry);
        } else {
            pMovieImpl->AddLoadQueueEntry(pentry);
        }
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14207d550

// @f4 0x14207dc40
namespace f4m_14207dc40 {
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    typedef size_t UPInt;
    typedef ptrdiff_t SPInt;

    // src: PDB 1.10.155 (class template, the base of the reference-counted classes of a heap)
    template <int StatTag>
    class NewOverrideBase
    {
    };

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    // src: PDB 1.10.155 (class template, the construction of movable objects in place)
    template <class ElemT>
    class ConstructorMov
    {
    public:
        static void Construct(void* where, const ElemT& item)
        {
            ::new (where) ElemT(item);
        }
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

    // src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy; ResizeNoConstruct)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef ElemT ItemType;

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

    // src: PDB 1.10.155 (class template, member Data, GetSize, operator[], PushBack)
    template <class DataT>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }

        typename DataT::ItemType& operator[](UPInt pos) { return Data.Data[pos]; }

        void PushBack(const typename DataT::ItemType& val) { Data.PushBack(val); }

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
        Ptr(T* obj)
        {
            if (obj)
                obj->AddRef();

            pObject = obj;
        }
        Ptr(const Ptr<T>& other)
        {
            if (other.pObject)
                other.pObject->AddRef();

            pObject = other.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        const Ptr<T>& operator=(const Ptr<T>& other)
        {
            if (other)
                other->AddRef();
            if (pObject)
                pObject->Release();

            pObject = other;
            return *this;
        }

        bool operator==(const Ptr& that) const { return pObject == that.pObject; }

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
        bool operator==(const QueryT& query) const { return First == query; }

        template <class QueryT>
        static UPInt CalcHash(const QueryT& query) { return HashT()(query); }

        UPInt GetHash() const { return HashT()(First); }

        struct NodeHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& query) const { return query.GetHash(); }
        };

        struct NodeAltHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& query) const { return HashNode<KeyT, ValT, HashT>::CalcHash(query); }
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
        HashsetNodeEntry(const typename NodeT::NodeRef& ref, SPInt chain) : NextInChain(chain), Value(ref) {}

        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt mask) const { return HashT()(Value) & mask; }
        void SetCachedHash(UPInt) {}
    };

    // src: PDB 1.10.155 (class template: Add, CheckExpand, the iterators, FindAlt; findIndexAlt, findIndexCore, add, E,
    // setRawCapacity, the table header type and the member pTable)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        template <class RefT>
        void Add(void* heapAddr, const RefT& ref)
        {
            UPInt hash = HashT()(ref);
            add(heapAddr, ref, hash);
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

            ConstIterator(const HashSetBase* owner, SPInt pos) : pHash(owner), Index(pos) {}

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

            Iterator(const HashSetBase* owner, SPInt pos) : ConstIterator(owner, pos) {}
        };

        friend struct Iterator;

        template <class QueryT>
        Iterator FindAlt(const QueryT& query)
        {
            SPInt pos = findIndexAlt(query);
            if (pos >= 0)
                return Iterator(this, pos);

            return Iterator(0, 0);
        }

    private:
        template <class QueryT>
        SPInt findIndexAlt(const QueryT& query) const
        {
            if (pTable == 0)
                return -1;

            UPInt hash = AltHashT()(query) & pTable->SizeMask;
            return findIndexCore(query, hash);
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

    // src: PDB 1.10.155 (class template, member pV, GetPtr)
    template <class T>
    class Pickable
    {
    public:
        T* GetPtr() const { return pV; }

    private:
        T* pV;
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

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetEmptyStringNode); the members before
        // and after the nodes are gaps
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

        private:
            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            unsigned char unknown090[0x10];
        };

        // src: PDB 1.10.155 (struct, member pNode, the constructor)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, the constructor from a node, GetNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
        };

        // src: PDB 1.10.155 (class, base, the constructor from a node, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (class template, members Builtins as a gap, pStringManager, CreateEmptyString); the member after
        // the manager pointer is a gap
        template <class KindT, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }

        private:
            unsigned char unknown000[0x208];
            ASStringManager* pStringManager;
            unsigned char unknown210[8];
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
                class TraitInfo;
            }

            namespace ClassTraits
            {
                class Traits;
            }

            class VMAbcFile;

            template <int StatTag>
            class RefCountCollector;

            // src: PDB 1.10.155 (enumeration)
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, member StringManagerRef, GetStringManager, size); the members before and after it are gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x2b8];
            };

            // src: PDB 1.10.155 (class template, base, the states, member RefCount, the first slots, AddRef and Release); the
            // reference count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000
            // (literals, the PDB lacks those enumerators); the collector links before the count are one gap
            template <int StatTag>
            class RefCountBaseGC : public NewOverrideBase<StatTag>
            {
                template <class T>
                friend class SPtr;

            public:
                enum States
                {
                    State_InUse = 0,
                    State_InCycle = 1,
                    State_Garbage = 2,
                    State_Root = 3,
                    State_Removed = 4,
                    State_TempInUse = 5
                };

                virtual void ForEachChild_GC(RefCountCollector<StatTag>*, void (*)(RefCountCollector<StatTag>*, const RefCountBaseGC<StatTag>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned int>(state) & 7u) << 28); }
                bool IsRefCntZero() const { return (RefCount & 0x3FFFFF) == 0; }
                void Increment() const { ++RefCount; }
                unsigned int Decrement() const { return (--RefCount) & 0x3FFFFF; }

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }
                void Release() const;
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy)
            // the library defines it after the class
            template <int StatTag>
            inline void RefCountBaseGC<StatTag>::Release() const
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

            // src: PDB 1.10.155 (class, base and size; the members are a gap)
            class VMFile : public GASRefCountBase
            {
            private:
                unsigned char unknown028[0x70];
            };

            // src: PDB 1.10.155 (class, base and size; the members are a gap)
            class VMAbcFile : public VMFile
            {
            private:
                unsigned char unknown098[0x50];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, members Kind and IsInterface; the members after them are a gap)
                    class Namespace : public GASRefCountBase
                    {
                    private:
                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;
                        unsigned char unknown030[0x38];
                    };
                }
            }

            // src: PDB 1.10.155 (class template, member pObject; the constructors, the destructor, the assignment, Set, AddRef
            // and Release)
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* obj = 0)
                    : pObject(obj)
                {
                    AddRef();
                }
                SPtr(const SPtr<T>& from)
                    : pObject(from.pObject)
                {
                    AddRef();
                }
                SPtr(Pickable<T> picked)
                    : pObject(picked.GetPtr())
                {
                }
                ~SPtr()
                {
                    Release();
                }

                SPtr<T>& operator=(const SPtr<T>& from)
                {
                    return Set(from);
                }

                SPtr<T>& Set(const SPtr<T>& from)
                {
                    if (&from != this)
                    {
                        from.AddRef();
                        Release();

                        pObject = from.pObject;
                    }

                    return *this;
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
                        // A pointer with its low bit set holds no reference: the bit is cleared, nothing is released
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                mutable T* pObject;
            };

            class Traits;

            // src: PDB 1.10.155 (class, member Index, Get)
            class RelativeIndex
            {
            public:
                unsigned long Get() const { return static_cast<unsigned long>(Index); }

            private:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, member Index, the constructors, the assignment, Get)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(SPInt value) : Index(value) {}
                AbsoluteIndex(RelativeIndex rel, const Traits& owner);

                unsigned long Get() const { return static_cast<unsigned long>(Index); }

                AbsoluteIndex& operator=(const AbsoluteIndex& from)
                {
                    Index = from.Index;
                    return *this;
                }

            private:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, the attributes, the bit fields and members, the constructors, the destructor, the
            // assignment, SetFlagsFromInt)
            class SlotInfo
            {
            public:
                enum Attribute
                {
                    aNone = 0,
                    aReadOnly = 1,
                    aDontEnum = 2,
                    aDontDelete = 4,
                    aInternal = 8,
                    aCppBinding = 0x10
                };

                enum BindingType
                {
                    BT_Unknown = 0
                };

                SlotInfo();
                SlotInfo(Pickable<const Instances::fl::Namespace> space, VMAbcFile& abcFile, const Abc::TraitInfo& trait, int attrs);
                SlotInfo(const SlotInfo& other);
                ~SlotInfo();

                SlotInfo& operator=(const SlotInfo& other);

            private:
                void SetFlagsFromInt(int a);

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

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair, GetSlotInfoNum,
            // AddSlotInfo, GetOwnSlotInfo, SetSlotInfo, SetKey, Add)
            class Slots
            {
            public:
                typedef HashUncachedLH<Ptr<ASStringNode>, unsigned long, ASStringNodePtrHashFunc, 333> NameSet;

                UPInt GetSlotInfoNum() const
                {
                    return FirstOwnSlotNum + VArray.GetSize();
                }

                AbsoluteIndex AddSlotInfo(const ASString& name, const SlotInfo& v)
                {
                    return Add(name, v);
                }

                struct Pair
                {
                    Pair(const SlotInfo& info, const Ptr<ASStringNode>& name) : Key(name), Prev(-1), Value(info) {}

                    Ptr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

            protected:
                SlotInfo& GetOwnSlotInfo(AbsoluteIndex slot)
                {
                    return VArray[slot.Get() - FirstOwnSlotNum].Value;
                }

                void SetSlotInfo(AbsoluteIndex ind, const ASString& name, const SlotInfo& v);
                void SetKey(AbsoluteIndex ind, const ASString& k);
                AbsoluteIndex Add(const ASString& k, const SlotInfo& v);

            private:
                UPInt FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                NameSet Set;
            };

            // src: PDB 1.10.155 (class, bases, members FirstOwnSlotInd and pVM, GetVM, GetStringManager, GetFirstOwnSlotIndex,
            // GetOwnSlotInfo, SetSlot, AddSlot, AddSetSlot); the members between and after them are gaps
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const
                {
                    return *pVM;
                }
                StringManager& GetStringManager() const;

                AbsoluteIndex GetFirstOwnSlotIndex() const
                {
                    return FirstOwnSlotInd;
                }

            protected:
                SlotInfo& GetOwnSlotInfo(AbsoluteIndex slot)
                {
                    return Slots::GetOwnSlotInfo(slot);
                }

                void SetSlot(AbsoluteIndex index, const ASString& name, Pickable<const Instances::fl::Namespace> ns, VMAbcFile& file, const Abc::TraitInfo& ti, bool _const = false)
                {
                    SetSlotInfo(index, name, SlotInfo(ns, file, ti, (_const ? (SlotInfo::aDontEnum | SlotInfo::aReadOnly) : SlotInfo::aDontEnum)));
                }

                AbsoluteIndex AddSlot(const ASString& name, Pickable<const Instances::fl::Namespace> ns, VMAbcFile& file, const Abc::TraitInfo& ti, bool const_);

            public:
                SlotInfo& AddSetSlot(RelativeIndex ind, const ASString& name, Pickable<const Instances::fl::Namespace> ns, VMAbcFile& file, const Abc::TraitInfo& ti, bool _const = false);

            private:
                AbsoluteIndex FirstOwnSlotInd;
                unsigned char unknown060[0x20];
                VM* pVM;
                unsigned char unknown088[0x40];
            };

            // The string manager of the traits' VM
            __forceinline StringManager& Traits::GetStringManager() const
            {
                return GetVM().GetStringManager();
            }

            // An index relative to the traits' own slots made absolute
            inline AbsoluteIndex::AbsoluteIndex(RelativeIndex rel, const Traits& owner)
                : Index(static_cast<SPInt>(rel.Get()) + owner.GetFirstOwnSlotIndex().Get())
            {
            }

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (class, base and size; the member after the base is a gap)
                class Traits : public AS3::Traits
                {
                private:
                    unsigned char unknown0c8[8];
                };
            }

            // An empty slot record: no flags, an unknown binding, no value index, no namespace, traits, file or trait
            // src: PDB 1.10.155 (class and method name)
            // written after the Scaleform GFx 4.3 source
            SlotInfo::SlotInfo()
                : ReadOnly(false), DontEnum(false), DontDelete(false), Internal(false), CppBinding(false), BindType(BT_Unknown), ValueInd(-1),
                  Padding01(0), CTraits(0), File(0), TI(0)
            {
            }

            // The slot record of a script trait: its namespace, file and trait, the attribute flags set one by one
            // src: PDB 1.10.155 (class and method name)
            // written after the Scaleform GFx 4.3 source
            SlotInfo::SlotInfo(Pickable<const Instances::fl::Namespace> space, VMAbcFile& abcFile, const Abc::TraitInfo& trait, int attrs)
                : ReadOnly(false), DontEnum(false), DontDelete(false), Internal(false), CppBinding(false), BindType(BT_Unknown), ValueInd(-1),
                  Padding01(0), pNs(space), File(&abcFile), TI(&trait)
            {
                SetFlagsFromInt(attrs);
            }

            // The copy of a slot record: the flags one by one, then a reference on its namespace, traits and file
            // src: PC_PDB_2019 0x142063420 (function name, parameter name)
            // @f4-second-body 0x142063420
            // written after the Scaleform GFx 4.3 source
            SlotInfo::SlotInfo(const SlotInfo& other)
                : ReadOnly(other.ReadOnly), DontEnum(other.DontEnum), DontDelete(other.DontDelete), Internal(other.Internal), CppBinding(other.CppBinding),
                  BindType(other.BindType), ValueInd(other.ValueInd), Padding01(0), pNs(other.pNs), CTraits(other.CTraits), File(other.File), TI(other.TI)
            {
            }

            // src: PC_PDB_2019 0x14206dde0 (function name)
            // @f4-second-body 0x14206dde0
            // written after the Scaleform GFx 4.3 source
            SlotInfo::~SlotInfo()
            {
            }

            // src: PC_PDB_2019 0x1420cfc70 (function name, parameter name)
            // @f4-second-body 0x1420cfc70
            // written after the Scaleform GFx 4.3 source
            void SlotInfo::SetFlagsFromInt(int a)
            {
                ReadOnly = (a & aReadOnly) != 0;
                DontEnum = (a & aDontEnum) != 0;
                DontDelete = (a & aDontDelete) != 0;
                Internal = (a & aInternal) != 0;
                CppBinding = (a & aCppBinding) != 0;
            }

            // src: PC_PDB_2019 0x1420720d0 (function name, parameter name)
            // @f4-second-body 0x1420720d0
            // written after the Scaleform GFx 4.3 source
            SlotInfo& SlotInfo::operator=(const SlotInfo& other)
            {
                if (this != &other)
                {
                    ReadOnly = other.ReadOnly;
                    DontEnum = other.DontEnum;
                    DontDelete = other.DontDelete;
                    Internal = other.Internal;
                    CppBinding = other.CppBinding;
                    BindType = other.BindType;
                    pNs = other.pNs;
                    CTraits = other.CTraits;
                    File = other.File;
                    TI = other.TI;
                    ValueInd = other.ValueInd;
                }

                return *this;
            }

            // src: PC_PDB_2019 0x1420d2490 (function name, parameter names)
            // @f4-second-body 0x1420d2490
            // written after the Scaleform GFx 4.3 source
            void Slots::SetSlotInfo(AbsoluteIndex ind, const ASString& name, const SlotInfo& v)
            {
                VArray[ind.Get() - FirstOwnSlotNum].Value = v;
                SetKey(ind, name);
            }

            // A new own slot goes at the end of the slot array; its name joins the name set, or, when the name is there
            // already, the new slot is linked before the earlier slots of the same name
            // src: PC_PDB_2019 0x14207a930 (function name, parameter names)
            // @f4-second-body 0x14207a930
            // written after the Scaleform GFx 4.3 source
            AbsoluteIndex Slots::Add(const ASString& k, const SlotInfo& v)
            {
                UPInt count;

                count = VArray.GetSize();
                VArray.PushBack(Pair(v, k.GetNode()));

                ASStringNode* name = k.GetNode();

                const SPInt slot = static_cast<SPInt>(count);
                NameSet::Iterator found = Set.Find(name);
                if (found.IsEnd())
                {
                    Set.Add(name, static_cast<unsigned long>(slot + FirstOwnSlotNum));
                    VArray[slot].Prev = -1;
                }
                else
                {
                    const SPInt previous = found->Second;
                    VArray[slot].Prev = previous;
                    found->Second = static_cast<unsigned long>(slot + FirstOwnSlotNum);
                }

                return AbsoluteIndex(count + FirstOwnSlotNum);
            }

            // The slot at a relative index gets the record of a script trait: the slots up to it are filled with empty
            // records named by the empty string, then the slot is added at the end or, when it exists, set
            // src: PC_PDB_2019 0x14207dc40 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            SlotInfo& Traits::AddSetSlot(RelativeIndex ind, const ASString& name, Pickable<const Instances::fl::Namespace> ns, VMAbcFile& file, const Abc::TraitInfo& ti, bool _const)
            {
                AbsoluteIndex target(ind, *this);

                while (target.Get() > GetSlotInfoNum())
                {
                    AddSlotInfo(GetStringManager().CreateEmptyString(), SlotInfo());
                }

                if (target.Get() == GetSlotInfoNum())
                    target = AddSlot(name, ns, file, ti, _const);
                else
                    SetSlot(target, name, ns, file, ti, _const);

                return GetOwnSlotInfo(target);
            }
        }
    }
}
}   // namespace f4m_14207dc40

// @f4 0x14207dd90
namespace f4m_14207dd90 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;
    typedef long SInt32;

    template <class T>
    class Pickable
    {
    public:
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
        };

        class ASString
        {
        public:
            ASString(const ASString& s) : pNode(s.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~0x70400000;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                void* unk00[4];
                mutable unsigned RefCount;
            };

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                SPtr(T* p) : pObject(p)
                {
                    if (p)
                        p->AddRef();
                }
                SPtr(const SPtr& o) : pObject(o.pObject)
                {
                    if (pObject)
                        pObject->AddRef();
                }
                SPtr(const Pickable<T>& v) : pObject(v.GetPtr()) {}
                ~SPtr() { Release(); }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class VMAbcFile : public GASRefCountBase
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

            namespace ClassTraits
            {
                class Traits : public GASRefCountBase
                {
                };
            }

            namespace Abc
            {
                struct TraitInfo;
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(SPInt ind) : Index(ind) {}
                SPInt Get() const { return Index; }

            private:
                SPInt Index;
            };

            class SlotInfo
            {
            public:
                enum BindingType
                {
                    BT_Unknown = 0
                };

                enum Attribute
                {
                    aNone = 0,
                    aReadOnly = 1,
                    aDontEnum = 2,
                    aDontDelete = 4,
                    aInternal = 8,
                    aCppBinding = 16
                };

                SlotInfo(Pickable<const Instances::fl::Namespace> ns, const ClassTraits::Traits* ctr, int attrs = 0)
                    : ReadOnly(false),
                      DontEnum(false),
                      DontDelete(false),
                      Internal(false),
                      CppBinding(false),
                      BindType(BT_Unknown),
                      ValueInd(-1),
                      Padding01(0),
                      pNs(ns),
                      CTraits(ctr),
                      File(NULL),
                      TI(NULL)
                {
                    ReadOnly = (attrs & aReadOnly) != 0;
                    DontEnum = (attrs & aDontEnum) != 0;
                    DontDelete = (attrs & aDontDelete) != 0;
                    Internal = (attrs & aInternal) != 0;
                    CppBinding = (attrs & aCppBinding) != 0;
                }

                SlotInfo(Pickable<const Instances::fl::Namespace> ns, VMAbcFile& file, const Abc::TraitInfo& ti, int attrs = 0)
                    : ReadOnly(false),
                      DontEnum(false),
                      DontDelete(false),
                      Internal(false),
                      CppBinding(false),
                      BindType(BT_Unknown),
                      ValueInd(-1),
                      Padding01(0),
                      pNs(ns),
                      CTraits(NULL),
                      File(&file),
                      TI(&ti)
                {
                    ReadOnly = (attrs & aReadOnly) != 0;
                    DontEnum = (attrs & aDontEnum) != 0;
                    DontDelete = (attrs & aDontDelete) != 0;
                    Internal = (attrs & aInternal) != 0;
                    CppBinding = (attrs & aCppBinding) != 0;
                }

                SlotInfo(const SlotInfo& o)
                    : ReadOnly(o.ReadOnly),
                      DontEnum(o.DontEnum),
                      DontDelete(o.DontDelete),
                      Internal(o.Internal),
                      CppBinding(o.CppBinding),
                      BindType(o.BindType),
                      ValueInd(o.ValueInd),
                      Padding01(0),
                      pNs(o.pNs),
                      CTraits(o.CTraits),
                      File(o.File),
                      TI(o.TI)
                {
                }

                void SetBindingType(BindingType dt) { BindType = dt; }
                void SetValueInd(AbsoluteIndex ind) { ValueInd = (SInt32)ind.Get(); }

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            class Slots
            {
            public:
                struct Pair
                {
                    Pair(const ASString& k, const SlotInfo& v) : First(k), Prev(-1), Second(v) {}

                    ASString First;
                    SPInt Prev;
                    SlotInfo Second;
                };

                struct PairArray
                {
                    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
                    void PushBack(const Pair& val)
                    {
                        ResizeNoConstruct(this, Size + 1);
                        ::new (Data + Size - 1) Pair(val);
                    }
                    Pair& Back() { return Data[Size - 1]; }
                    UPInt GetSize() const { return Size; }

                    Pair* Data;
                    UPInt Size;
                    UPInt Policy;
                };

                struct SetType
                {
                    const SPInt* Get(const ASString& k) const;
                    void Set(const ASString& k, SPInt v);

                    void* pTable;
                };

                SlotInfo& GetOwnSlotInfo(AbsoluteIndex ind) { return VArray.Data[(UInt32)ind.Get() - FirstOwnSlotNum].Second; }

            protected:
                AbsoluteIndex Add(const ASString& name, const SlotInfo& v)
                {
                    const UPInt size = VArray.GetSize();
                    VArray.PushBack(Pair(name, v));
                    const SPInt* pIndex = Set.Get(name);
                    if (pIndex && *pIndex >= 0)
                        VArray.Back().Prev = *pIndex;
                    Set.Set(name, size + FirstOwnSlotNum);
                    return AbsoluteIndex(size + FirstOwnSlotNum);
                }

            public:
                UPInt FirstOwnSlotNum;
                const Slots* Parent;
                PairArray VArray;
                SetType Set;
            };

            class GCBase
            {
            public:
                virtual ~GCBase();

                void* unk08[4];
            };

            class Traits : public GCBase, public Slots
            {
            protected:
                AbsoluteIndex AddSlot(const ASString& name, Pickable<const Instances::fl::Namespace> ns, VMAbcFile& file, const Abc::TraitInfo& ti, bool const_);
            };

            // src: PC_PDB_2019 0x14207dd90
            AbsoluteIndex Traits::AddSlot(const ASString& name, Pickable<const Instances::fl::Namespace> ns, VMAbcFile& file, const Abc::TraitInfo& ti, bool const_)
            {
                return Add(name, SlotInfo(ns, file, ti, const_ ? SlotInfo::aReadOnly | SlotInfo::aDontEnum : SlotInfo::aDontEnum));
            }
        }
    }
}
}   // namespace f4m_14207dd90

// @f4 0x14207dea0
namespace f4m_14207dea0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;
    typedef long SInt32;

    template <class T>
    class Pickable
    {
    public:
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
        };

        class ASString
        {
        public:
            ASString(const ASString& s) : pNode(s.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~0x70400000;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                void* unk00[4];
                mutable unsigned RefCount;
            };

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                SPtr(T* p) : pObject(p)
                {
                    if (p)
                        p->AddRef();
                }
                SPtr(const SPtr& o) : pObject(o.pObject)
                {
                    if (pObject)
                        pObject->AddRef();
                }
                SPtr(const Pickable<T>& v) : pObject(v.GetPtr()) {}
                ~SPtr() { Release(); }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class VMAbcFile : public GASRefCountBase
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

            namespace ClassTraits
            {
                class Traits : public GASRefCountBase
                {
                };
            }

            namespace Abc
            {
                struct TraitInfo;
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(SPInt ind) : Index(ind) {}
                SPInt Get() const { return Index; }

            private:
                SPInt Index;
            };

            class SlotInfo
            {
            public:
                enum BindingType
                {
                    BT_Unknown = 0
                };

                enum Attribute
                {
                    aNone = 0,
                    aReadOnly = 1,
                    aDontEnum = 2,
                    aDontDelete = 4,
                    aInternal = 8,
                    aCppBinding = 16
                };

                SlotInfo(Pickable<const Instances::fl::Namespace> ns, const ClassTraits::Traits* ctr, int attrs = 0)
                    : ReadOnly(false),
                      DontEnum(false),
                      DontDelete(false),
                      Internal(false),
                      CppBinding(false),
                      BindType(BT_Unknown),
                      ValueInd(-1),
                      Padding01(0),
                      pNs(ns),
                      CTraits(ctr),
                      File(NULL),
                      TI(NULL)
                {
                    ReadOnly = (attrs & aReadOnly) != 0;
                    DontEnum = (attrs & aDontEnum) != 0;
                    DontDelete = (attrs & aDontDelete) != 0;
                    Internal = (attrs & aInternal) != 0;
                    CppBinding = (attrs & aCppBinding) != 0;
                }

                SlotInfo(const SlotInfo& o)
                    : ReadOnly(o.ReadOnly),
                      DontEnum(o.DontEnum),
                      DontDelete(o.DontDelete),
                      Internal(o.Internal),
                      CppBinding(o.CppBinding),
                      BindType(o.BindType),
                      ValueInd(o.ValueInd),
                      Padding01(0),
                      pNs(o.pNs),
                      CTraits(o.CTraits),
                      File(o.File),
                      TI(o.TI)
                {
                }

                void SetBindingType(BindingType dt) { BindType = dt; }
                void SetValueInd(AbsoluteIndex ind) { ValueInd = (SInt32)ind.Get(); }

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            class Slots
            {
            public:
                struct Pair
                {
                    Pair(const ASString& k, const SlotInfo& v) : First(k), Prev(-1), Second(v) {}

                    ASString First;
                    SPInt Prev;
                    SlotInfo Second;
                };

                struct PairArray
                {
                    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
                    void PushBack(const Pair& val)
                    {
                        ResizeNoConstruct(this, Size + 1);
                        ::new (Data + Size - 1) Pair(val);
                    }
                    Pair& Back() { return Data[Size - 1]; }
                    UPInt GetSize() const { return Size; }

                    Pair* Data;
                    UPInt Size;
                    UPInt Policy;
                };

                struct SetType
                {
                    const SPInt* Get(const ASString& k) const;
                    void Set(const ASString& k, SPInt v);

                    void* pTable;
                };

                SlotInfo& GetOwnSlotInfo(AbsoluteIndex ind) { return VArray.Data[(UInt32)ind.Get() - FirstOwnSlotNum].Second; }

            protected:
                AbsoluteIndex Add(const ASString& name, const SlotInfo& v)
                {
                    const UPInt size = VArray.GetSize();
                    VArray.PushBack(Pair(name, v));
                    const SPInt* pIndex = Set.Get(name);
                    if (pIndex && *pIndex >= 0)
                        VArray.Back().Prev = *pIndex;
                    Set.Set(name, size + FirstOwnSlotNum);
                    return AbsoluteIndex(size + FirstOwnSlotNum);
                }

            public:
                UPInt FirstOwnSlotNum;
                const Slots* Parent;
                PairArray VArray;
                SetType Set;
            };

            class GCBase
            {
            public:
                virtual ~GCBase();

                void* unk08[4];
            };

            class Traits : public GCBase, public Slots
            {
            protected:
                void AddSlot(const ASString& name, Pickable<const Instances::fl::Namespace> ns, const ClassTraits::Traits* tr, SlotInfo::BindingType dt, AbsoluteIndex offset, bool _const);
            };

            // src: PC_PDB_2019 0x14207dea0
            void Traits::AddSlot(const ASString& name, Pickable<const Instances::fl::Namespace> ns, const ClassTraits::Traits* tr, SlotInfo::BindingType dt, AbsoluteIndex offset, bool _const)
            {
                const AbsoluteIndex index = Add(name, SlotInfo(ns, tr, _const ? SlotInfo::aReadOnly | SlotInfo::aDontEnum : SlotInfo::aDontEnum));
                SlotInfo& si = GetOwnSlotInfo(index);
                si.SetBindingType(dt);
                si.SetValueInd(offset);
            }
        }
    }
}
}   // namespace f4m_14207dea0

// @f4 0x14207dff0
namespace f4m_14207dff0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;
    typedef long SInt32;

    template <class T>
    class Pickable
    {
    public:
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
        };

        class ASString
        {
        public:
            ASString(const ASString& s) : pNode(s.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~0x70400000;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                void* unk00[4];
                mutable unsigned RefCount;
            };

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                SPtr(T* p) : pObject(p)
                {
                    if (p)
                        p->AddRef();
                }
                SPtr(const SPtr& o) : pObject(o.pObject)
                {
                    if (pObject)
                        pObject->AddRef();
                }
                SPtr(const Pickable<T>& v) : pObject(v.GetPtr()) {}
                ~SPtr() { Release(); }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class VMAbcFile : public GASRefCountBase
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

            namespace ClassTraits
            {
                class Traits : public GASRefCountBase
                {
                };
            }

            namespace Abc
            {
                struct TraitInfo;
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(SPInt ind) : Index(ind) {}
                SPInt Get() const { return Index; }

            private:
                SPInt Index;
            };

            class SlotInfo
            {
            public:
                enum BindingType
                {
                    BT_Unknown = 0
                };

                enum Attribute
                {
                    aNone = 0,
                    aReadOnly = 1,
                    aDontEnum = 2,
                    aDontDelete = 4,
                    aInternal = 8,
                    aCppBinding = 16
                };

                SlotInfo(Pickable<const Instances::fl::Namespace> ns, const ClassTraits::Traits* ctr, int attrs = 0)
                    : ReadOnly(false),
                      DontEnum(false),
                      DontDelete(false),
                      Internal(false),
                      CppBinding(false),
                      BindType(BT_Unknown),
                      ValueInd(-1),
                      Padding01(0),
                      pNs(ns),
                      CTraits(ctr),
                      File(NULL),
                      TI(NULL)
                {
                    ReadOnly = (attrs & aReadOnly) != 0;
                    DontEnum = (attrs & aDontEnum) != 0;
                    DontDelete = (attrs & aDontDelete) != 0;
                    Internal = (attrs & aInternal) != 0;
                    CppBinding = (attrs & aCppBinding) != 0;
                }

                SlotInfo(const SlotInfo& o)
                    : ReadOnly(o.ReadOnly),
                      DontEnum(o.DontEnum),
                      DontDelete(o.DontDelete),
                      Internal(o.Internal),
                      CppBinding(o.CppBinding),
                      BindType(o.BindType),
                      ValueInd(o.ValueInd),
                      Padding01(0),
                      pNs(o.pNs),
                      CTraits(o.CTraits),
                      File(o.File),
                      TI(o.TI)
                {
                }

                void SetBindingType(BindingType dt) { BindType = dt; }
                void SetValueInd(AbsoluteIndex ind) { ValueInd = (SInt32)ind.Get(); }

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            class Slots
            {
            public:
                struct Pair
                {
                    Pair(const ASString& k, const SlotInfo& v) : First(k), Prev(-1), Second(v) {}

                    ASString First;
                    SPInt Prev;
                    SlotInfo Second;
                };

                struct PairArray
                {
                    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
                    void PushBack(const Pair& val)
                    {
                        ResizeNoConstruct(this, Size + 1);
                        ::new (Data + Size - 1) Pair(val);
                    }
                    Pair& Back() { return Data[Size - 1]; }
                    UPInt GetSize() const { return Size; }

                    Pair* Data;
                    UPInt Size;
                    UPInt Policy;
                };

                struct SetType
                {
                    const SPInt* Get(const ASString& k) const;
                    void Set(const ASString& k, SPInt v);

                    void* pTable;
                };

                SlotInfo& GetOwnSlotInfo(AbsoluteIndex ind) { return VArray.Data[(UInt32)ind.Get() - FirstOwnSlotNum].Second; }

            protected:
                AbsoluteIndex Add(const ASString& name, const SlotInfo& v)
                {
                    const UPInt size = VArray.GetSize();
                    VArray.PushBack(Pair(name, v));
                    const SPInt* pIndex = Set.Get(name);
                    if (pIndex && *pIndex >= 0)
                        VArray.Back().Prev = *pIndex;
                    Set.Set(name, size + FirstOwnSlotNum);
                    return AbsoluteIndex(size + FirstOwnSlotNum);
                }

            public:
                UPInt FirstOwnSlotNum;
                const Slots* Parent;
                PairArray VArray;
                SetType Set;
            };

            class GCBase
            {
            public:
                virtual ~GCBase();

                void* unk08[4];
            };

            class Traits : public GCBase, public Slots
            {
            protected:
                void AddSlot(const ASString& name, Pickable<const Instances::fl::Namespace> ns, SlotInfo::BindingType dt, AbsoluteIndex offset, bool const_);
            };

            // src: PC_PDB_2019 0x14207dff0
            void Traits::AddSlot(const ASString& name, Pickable<const Instances::fl::Namespace> ns, SlotInfo::BindingType dt, AbsoluteIndex offset, bool const_)
            {
                const AbsoluteIndex index = Add(name, SlotInfo(ns, NULL, const_ ? SlotInfo::aReadOnly | SlotInfo::aDontEnum : SlotInfo::aDontEnum));
                SlotInfo& si = GetOwnSlotInfo(index);
                si.SetBindingType(dt);
                si.SetValueInd(offset);
            }
        }
    }
}
}   // namespace f4m_14207dff0
