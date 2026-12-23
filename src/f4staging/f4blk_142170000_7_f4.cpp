// src/f4staging/f4blk_142170000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142177380
namespace f4m_142177380 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <class T> class SPtr;

// src: symbols (RefCountBaseGC<328>::ReleaseInternal); the reference count of a collected object at +0x20
template <int Stat>
class RefCountBaseGC {
public:
    enum {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const { RefCount = (RefCount + 1) & ~Mask_ClearOnAddRef; }
    void Release() const {
        if ((RefCount & Mask_RefCount) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

    char unk000[0x20];
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;
};

// src: PC_PDB_2019 (SPtr<T>: pObject at +0; a set low bit marks a pointer that holds no reference)
template <class T>
class SPtr {
public:
    ~SPtr() {
        if (pObject) {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    SPtr<T>& operator=(const SPtr<T>& other) {
        if (&other != this) {
            if (other.pObject)
                other.pObject->AddRef();
            if (pObject) {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = other.pObject;
        }
        return *this;
    }

    T* pObject;
};

namespace Instances {
namespace fl {

class QName : public RefCountBaseGC<328> {};

// src: PC_PDB_2019 (XML: GetQName is the 46th virtual function)
class XML {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual SPtr<QName> GetQName();

    void AS3name(SPtr<QName>& result);
};

// The qualified name of this node.
// src: PC_PDB_2019 0x142177380
void XML::AS3name(SPtr<QName>& result) {
    result = GetQName();
}

}
}
}
}
}
}   // namespace f4m_142177380

// @f4 0x142177530
namespace f4m_142177530 {
// src: PC_PDB_2019 0x142177530 (function name, parameter name result, local names ancestorNS, a and declaredNS)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)

namespace Scaleform
{
    // src: PDB 1.10.155 (struct, member StatId, the constructor from an id, a file and a line): the statistics id of an
    // allocation; the file and the line are not kept
    struct AllocInfo
    {
        AllocInfo(unsigned int id, const char*, unsigned int) : StatId(id) {}

        unsigned int StatId;
    };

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
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class, AllocInHeap with an allocation record, Realloc, Free)
    class Memory
    {
    public:
        static void* AllocInHeap(MemoryHeap* where, unsigned __int64 bytes, const AllocInfo& details)
        {
            return where->Alloc(bytes, &details);
        }
        static void* Realloc(void* block, unsigned __int64 bytes) { return DAT_146577eb0->Realloc(block, bytes); }
        static void Free(void* block) { DAT_146577eb0->Free(block); }
    };

    class StringBuffer;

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

    // src: PDB 1.10.155 (struct, member Capacity, both constructors, GetMinCapacity, GetGranularity, NeverShrinking,
    // GetCapacity, SetCapacity)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}
        // a copy starts without storage
        ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}

        unsigned __int64 GetMinCapacity() const { return 0; }
        // the capacity grows in steps of four
        unsigned __int64 GetGranularity() const { return 4; }
        bool NeverShrinking() const { return false; }

        unsigned __int64 GetCapacity() const { return Capacity; }
        void SetCapacity(unsigned __int64 count) { Capacity = count; }

    private:
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (class template, Construct with a source, Destruct, DestructArray, IsMovable): copies an
    // element into raw storage; destroys one element, or a run of elements from the last; the elements may be moved
    // in memory
    template <class Elem>
    class ConstructorMov
    {
    public:
        static void Construct(void* place, const Elem& from)
        {
            ::new (place) Elem(from);
        }

        static void Destruct(Elem* item)
        {
            item->~Elem();
        }

        static void DestructArray(Elem* item, unsigned __int64 total)
        {
            item += total - 1;
            for (unsigned __int64 done = 0; done < total; ++done, --item)
                item->~Elem();
        }

        static bool IsMovable() { return true; }
    };

    // src: PDB 1.10.155 (class template, Alloc, Realloc, Free): the allocator base for storage from the heap of an
    // address; the file and line arguments are not used
    template <int StatTag>
    class AllocatorBaseDH
    {
    public:
        static void* Alloc(const void* where, unsigned __int64 bytes, const char*, unsigned int)
        {
            return Memory::AllocInHeap(static_cast<MemoryHeap*>(const_cast<void*>(where)), bytes, AllocInfo(StatTag, 0, 0));
        }
        static void* Realloc(void* block, unsigned __int64 bytes, const char*, unsigned int)
        {
            return Memory::Realloc(block, bytes);
        }
        static void Free(void* block) { Memory::Free(block); }
    };

    // src: PDB 1.10.155 (class template): the allocator base for storage from the heap of its owner; its members are
    // left out
    template <int StatTag>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (struct template, its bases)
    template <class Elem, int StatTag>
    struct AllocatorDH : AllocatorBaseDH<StatTag>, ConstructorMov<Elem>
    {
    };

    // src: PDB 1.10.155 (struct template, its bases)
    template <class Elem, int StatTag>
    struct AllocatorLH : AllocatorBaseLH<StatTag>, ConstructorMov<Elem>
    {
    };

    // src: PDB 1.10.155 (struct template, members Data, Size and Policy, the constructor, the destructor, GetCapacity,
    // Reserve, ResizeNoConstruct)
    template <class Elem, class Alloc, class Growth>
    struct ArrayDataBase
    {
        typedef Elem ElemType;

        ArrayDataBase() : Data(0), Size(0), Policy() {}
        // the elements destroyed, the storage given back
        ~ArrayDataBase()
        {
            Alloc::DestructArray(Data, Size);
            Alloc::Free(Data);
        }

        unsigned __int64 GetCapacity() const { return Policy.GetCapacity(); }

        // the storage set to a capacity rounded up to the granularity (given back at zero); movable elements are
        // reallocated in place, others copied into new storage
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < GetCapacity())
                return;

            if (newCapacity < Policy.GetMinCapacity())
                newCapacity = Policy.GetMinCapacity();

            if (newCapacity == 0)
            {
                if (Data)
                {
                    Alloc::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                unsigned __int64 step = Policy.GetGranularity();
                newCapacity = (newCapacity + step - 1) / step * step;
                if (Data)
                {
                    if (Alloc::IsMovable())
                    {
                        Data = static_cast<Elem*>(Alloc::Realloc(Data, sizeof(Elem) * newCapacity, __FILE__, __LINE__));
                    }
                    else
                    {
                        Elem* fresh = static_cast<Elem*>(Alloc::Alloc(pheapAddr, sizeof(Elem) * newCapacity, __FILE__, __LINE__));
                        unsigned __int64 moved, kept;
                        kept = (Size < newCapacity) ? Size : newCapacity;
                        for (moved = 0; moved < kept; ++moved)
                        {
                            Alloc::Construct(&fresh[moved], Data[moved]);
                            Alloc::Destruct(&Data[moved]);
                        }
                        for (moved = kept; moved < Size; ++moved)
                        {
                            Alloc::Destruct(&Data[moved]);
                        }
                        Alloc::Free(Data);
                        Data = fresh;
                    }
                }
                else
                {
                    Data = static_cast<Elem*>(Alloc::Alloc(pheapAddr, sizeof(Elem) * newCapacity, __FILE__, __LINE__));
                }
                Policy.SetCapacity(newCapacity);
            }
        }

        // resizes the storage; elements past the new size are destroyed, none are made; the size is stored only after
        // the storage is ready
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previous = Size;

            if (newSize < previous)
            {
                Alloc::DestructArray(Data + newSize, previous - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        Elem* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    // src: PDB 1.10.155 (struct template, base)
    template <class Elem, class Alloc, class Growth>
    struct ArrayData : ArrayDataBase<Elem, Alloc, Growth>
    {
    };

    // src: PDB 1.10.155 (struct template, base, member pHeap, the constructor from a heap, PushBack)
    template <class Elem, class Alloc, class Growth>
    struct ArrayDataDH : ArrayDataBase<Elem, Alloc, Growth>
    {
        typedef ArrayDataBase<Elem, Alloc, Growth> Core;

        ArrayDataDH(MemoryHeap* owner) : Core(), pHeap(owner) {}

        // one more element, copied in at the end
        void PushBack(const Elem& val)
        {
            Core::ResizeNoConstruct(pHeap, this->Size + 1);
            Alloc::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (class template, member Data, the constructor from a heap, GetSize, both operator[] forms,
    // PushBack)
    template <class Store>
    class ArrayBase
    {
    public:
        typedef typename Store::ElemType ElemType;

        ArrayBase(MemoryHeap* owner) : Data(owner) {}

        unsigned __int64 GetSize() const { return Data.Size; }

        ElemType& operator[](unsigned __int64 position) { return Data.Data[position]; }
        const ElemType& operator[](unsigned __int64 position) const { return Data.Data[position]; }

        void PushBack(const ElemType& item) { Data.PushBack(item); }

        Store Data;
    };

    // src: PDB 1.10.155 (class template, base, the constructor from a heap: the array with its own heap; the statistics
    // id 2 is the default)
    template <class Elem, int StatTag = 2, class Growth = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<Elem, AllocatorDH<Elem, StatTag>, Growth> >
    {
    public:
        typedef ArrayBase<ArrayDataDH<Elem, AllocatorDH<Elem, StatTag>, Growth> > Base;

        ArrayDH(MemoryHeap* owner) : Base(owner) {}
    };

    // src: PDB 1.10.155 (class template, base: the array in the heap of its owner; the statistics id 2 is the default)
    template <class Elem, int StatTag = 2, class Growth = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<ArrayData<Elem, AllocatorLH<Elem, StatTag>, Growth> >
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
        struct ASStringNode;

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base)
        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (class, base, operator==): two strings of one manager are equal when they share a node
        class ASString : public ASConstString
        {
        public:
            bool operator==(const ASString& other) const { return pNode == other.pNode; }
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            class Traits;
            class WeakProxy;

            class VM;
            class Value;
            class ASRefCountCollector;
            class STPtr;
            class CheckResult;
            class Multiname;
            class AbsoluteIndex;
            class GlobalSlotIndex;
            class PropRef;
            class NamespaceArray;

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                    class XMLList;
                    class Array;
                }
            }

            // src: PDB 1.10.155 (class template, member RefCount, the state enumerators, the first three virtual slots,
            // AddRef, Release, IsRefCntZero, Increment, Decrement, SetState, ReleaseInternal); the reference count is the
            // low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals, the PDB lacks
            // the enumerators); the collector links before it are one gap; the value and the strong pointer are friends, as in
            // the library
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

            private:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

            protected:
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

            // src: PC_PDB_2019 0x1420c5aa0 (function name)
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

            // src: PDB 1.10.155 (class template, member pObject, the constructors from a pointer and from another strong
            // pointer, the destructor, the assignment from a pickable pointer, Pick with a pickable pointer, operator->,
            // operator*, the conversion to a pointer, AddRef, Release); a pointer with its low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
                friend class Value;

            public:
                SPtr(Pointee* object = 0) : pObject(object)
                {
                    AddRef();
                }
                SPtr(const SPtr<Pointee>& source) : pObject(source.pObject)
                {
                    AddRef();
                }
                ~SPtr() { Release(); }

                SPtr& operator=(Pickable<Pointee> picked) { return Pick(picked); }

                // taken over without a new reference; the old one is released
                SPtr& Pick(Pickable<Pointee> picked)
                {
                    if (picked.GetPtr() != pObject)
                    {
                        Release();

                        pObject = picked.GetPtr();
                    }

                    return *this;
                }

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

            // src: PDB 1.10.155 (class, its first base, member pVM, GetVM); the second base and the members before pVM are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, the attribute enumeration with its enumerators); its members are left out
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
            };

            // src: PDB 1.10.155 (class, base, member pTraits, the virtual members from SetProperty to InitializeOnDemand,
            // GetTraits, GetVM); the members after the traits pointer are one gap
            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname&, const Value&);
                virtual CheckResult GetProperty(const Multiname&, Value&);
                virtual void GetDynamicProperty(AbsoluteIndex, Value&);
                virtual bool HasProperty(const Multiname&, bool);
                virtual void GetDescendants(Instances::fl::XMLList&, const Multiname&);
                virtual CheckResult DeleteProperty(const Multiname&);
                virtual void Call(const Value&, Value&, unsigned int, const Value* const);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname&, Value&, unsigned int, const Value*);
                virtual void AS3Constructor(unsigned int, const Value*);
                virtual void Construct(Value&, unsigned int, const Value*, bool) = 0;
                virtual void InitInstance(bool);
                virtual void AddDynamicSlotValuePair(const Value&, const Value&, SlotInfo::Attribute);
                virtual void GetNextPropertyName(Value&, GlobalSlotIndex) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex) const;
                virtual void GetNextPropertyValue(Value&, GlobalSlotIndex);
                virtual PropRef FindDynamicSlot(const Multiname&);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo*, const ASString&, const Instances::fl::Namespace&, unsigned __int64&);

                const Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const;

            private:
                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, base)
            class Instance : public Object
            {
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the kind enumerators, the union Extra with its
            // constructor, the unions V1U, V2U and VU (VU with its constructors from nothing and from a namespace), the
            // struct VStruct, the constructors from nothing, from another value and from a namespace, the destructor,
            // operator==, GetKind, IsWeakRef, IsRefCounted, IsNull, IsString, IsUndefined, IsNullOrUndefined, IsObject,
            // AddRefInternal, ReleaseInternal, AddRefWeakRef, ReleaseWeakRef, AddRef, Release)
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
                __forceinline Value() : Flags(kUndefined) {}

                // the library's own force-inline marker
                __forceinline Value(const Value& from)
                    : Flags(from.Flags)
                    , Bonus(from.Bonus)
                    , value(from.value)
                {
                    from.AddRef();
                }

                explicit Value(Instances::fl::Namespace*);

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

                // an object or string kind without its object
                bool IsNull() const
                {
                    const KindType current = GetKind();
                    return (IsObject(current) || IsString(current)) && value.VS._1.VObj == 0;
                }

                static bool IsString(const KindType kind) { return kind == kString; }

                static bool IsUndefined(const KindType kind) { return kind == kUndefined; }

                bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }

                // the object kinds lie between the namespace and the thunk closure
                static bool IsObject(const KindType kind) { return kind > kNamespace && kind < kThunkClosure; }

                bool operator==(const Value& other) const;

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
                    // left unset
                    VU() {}
                    VU(Instances::fl::Namespace* space) { VS._1.VNs = space; }

                    double VNumber;
                    VStruct VS;
                };

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PC_PDB_2019 0x1420d6340 (function name)
            // the strict equality of two values
            bool StrictEqual(const Value&, const Value&);

            // src: PDB 1.10.155 (function name)
            // the header defines the comparison after the class
            inline bool Value::operator==(const Value& compared) const
            {
                return StrictEqual(*this, compared);
            }

            typedef ArrayDH<Value> ValueList;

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
                    ValueList ValueA;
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

                    // src: PDB 1.10.155 (class, base, members Kind, IsInterface, Uri and Prefix, operator==, GetPrefix);
                    // the member after the flags and the one after Uri are gaps
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        // the same URI and the same kind
                        bool operator==(const Namespace& compared) const
                        {
                            return (Uri == compared.Uri) && (Kind == compared.Kind);
                        }

                        const Value& GetPrefix() const { return Prefix; }

                    private:
                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;
                        unsigned char unknown030[0x8];
                        ASString Uri;
                        unsigned char unknown040[0x8];
                        Value Prefix;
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

            // src: PDB 1.10.155 (class, member Namespaces, the constructor from a heap, the destructor, Add, operator[],
            // GetSize): a list of namespaces
            class NamespaceArray
            {
            public:
                NamespaceArray(MemoryHeap* owner) : Namespaces(owner) {}
                ~NamespaceArray();

                void Add(Instances::fl::Namespace& other, bool checkUnique = true);

                Instances::fl::Namespace& operator[](unsigned __int64 index) const { return *Namespaces[index]; }

                unsigned __int64 GetSize() const { return Namespaces.GetSize(); }

            private:
                ArrayDH<SPtr<Instances::fl::Namespace> > Namespaces;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, members Text and Parent, the in-scope namespace array type, the
                    // kind enumeration with its enumerators, GetParent, the virtual members from GetInScopeNamespaces to
                    // GetKind, AS3namespaceDeclarations)
                    class XML : public Instances::fl::Object
                    {
                    public:
                        typedef ArrayLH<SPtr<Namespace> > NamespaceList;

                        enum Kind
                        {
                            kNone = 0,
                            kElement = 1,
                            kText = 2,
                            kComment = 3,
                            kInstruction = 4,
                            kAttr = 5
                        };

                        XML* GetParent() const { return Parent; }

                        virtual const NamespaceList* GetInScopeNamespaces() const;
                        virtual void AddInScopeNamespace(const Namespace&);
                        virtual void AppendChild(const SPtr<XML>&);
                        virtual CheckResult AppendChild(const Value&);
                        virtual void ToString(StringBuffer&, long);
                        virtual void ToXMLString(StringBuffer&, long, const NamespaceArray*, const NamespaceArray*);
                        virtual Kind GetKind() const;

                        void AS3namespaceDeclarations(SPtr<Instances::fl::Array>& result);

                    private:
                        ASString Text;
                        SPtr<XML> Parent;
                    };
                }
            }

            // src: PDB 1.10.155 (class, member MHeap, GetMemoryHeap, MakeArray); the members before the heap are one gap,
            // the members after it are left out
            class VM
            {
            public:
                MemoryHeap* GetMemoryHeap() const { return MHeap; }

                Pickable<Instances::fl::Array> MakeArray() const;

            private:
                unsigned char unknown000[0x30];
                MemoryHeap* const MHeap;
            };

            // src: PDB 1.10.155 (function name)
            // the header defines this after the classes it needs
            inline VM& Object::GetVM() const
            {
                return GetTraits().GetVM();
            }

            // written after the Scaleform GFx 4.3 source (the namespace's source, which the unit includes first): a value
            // holding a namespace takes a reference to it
            Value::Value(Instances::fl::Namespace* space)
                : Flags(kNamespace)
                , value(space)
            {
                if (space)
                    space->AddRef();
            }

            namespace Impl
            {
                // @f4-second-body 0x14219ad70
                // written after the Scaleform GFx 4.3 source (the array's source, which the unit includes before the
                // XML source): the value appended at the end, into the array part while there is no gap, else
                // into the hash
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

            // written after the Scaleform GFx 4.3 source (the XML source): the array member releases the namespaces
            NamespaceArray::~NamespaceArray()
            {
            }

            // @f4-second-body 0x14217f6d0
            // written after the Scaleform GFx 4.3 source (the XML source): the namespace is appended unless, when asked to
            // check, an equal one (the same URI and kind) is already there
            void NamespaceArray::Add(Instances::fl::Namespace& other, bool checkUnique)
            {
                if (checkUnique)
                {
                    for (unsigned __int64 index = 0; index < Namespaces.GetSize(); ++index)
                    {
                        Instances::fl::Namespace& held = *Namespaces[index];

                        if (held == other)
                            return;
                    }
                }

                Namespaces.PushBack(&other);
            }

            namespace Instances
            {
                namespace fl
                {
                    // written after the Scaleform GFx 4.3 source: XML.prototype.namespaceDeclarations; the result is a
                    // new array of the namespaces with a prefix that this node has in scope, left empty for a text,
                    // comment, processing-instruction or attribute node; the prefixed namespaces of the ancestors are
                    // gathered first (one per prefix), as the library does, though nothing reads them afterwards
                    void XML::AS3namespaceDeclarations(SPtr<Instances::fl::Array>& result)
                    {
                        VM& machine = GetVM();
                        Pickable<Instances::fl::Array> a = machine.MakeArray();
                        result = a;

                        XML::Kind nodeKind = GetKind();
                        if (nodeKind == kText || nodeKind == kComment || nodeKind == kInstruction || nodeKind == kAttr)
                            return;

                        NamespaceArray ancestorNS(machine.GetMemoryHeap());
                        for (XML* ancestor = GetParent(); ancestor != 0; ancestor = ancestor->GetParent())
                        {
                            const NamespaceList* scope = ancestor->GetInScopeNamespaces();
                            if (scope)
                            {
                                const NamespaceList& spaces = *scope;

                                for (unsigned __int64 entry = 0; entry < spaces.GetSize(); ++entry)
                                {
                                    if (!spaces[entry]->GetPrefix().IsNullOrUndefined())
                                    {
                                        bool seen = false;
                                        for (unsigned __int64 earlier = 0; earlier < ancestorNS.GetSize(); ++earlier)
                                        {
                                            if (ancestorNS[earlier].GetPrefix() == spaces[entry]->GetPrefix())
                                            {
                                                seen = true;
                                                break;
                                            }
                                        }

                                        if (!seen)
                                            ancestorNS.Add(*spaces[entry]);
                                    }
                                }
                            }
                        }

                        NamespaceArray declaredNS(machine.GetMemoryHeap());
                        const NamespaceList* ownScope = GetInScopeNamespaces();
                        if (ownScope)
                        {
                            const NamespaceList& spaces = *ownScope;

                            for (unsigned __int64 entry = 0; entry < spaces.GetSize(); ++entry)
                            {
                                if (!spaces[entry]->GetPrefix().IsNullOrUndefined())
                                    declaredNS.Add(*spaces[entry]);
                            }
                        }

                        for (unsigned __int64 entry = 0; entry < declaredNS.GetSize(); ++entry)
                            a->PushBack(Value(&declaredNS[entry]));
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142177530

// @f4 0x142177b40
namespace f4m_142177b40 {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    int32_t refCount;                   // 0x18
    void ReleaseNode() throw();
};

class ASString
{
public:
    ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->refCount; }
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->refCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult { public: bool Result; };

namespace Instances { namespace fl { class Namespace; } }

class Value
{
public:
    CheckResult Convert2String(ASString& result) const;
    Value& operator=(Instances::fl::Namespace* ns);
    void ReleaseInternal_FUN_1420c6890();
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    int GetKind() const { return (int)(Flags & 0x1f); }

    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal_FUN_1420c6890();
        }
    }

    void SetUndefined()
    {
        Release();
        Flags &= ~0x1fu;
    }

private:
    void ReleaseWeakRef();
public:
    unsigned long Flags;
    char pad[0x1c];
};

struct StringBuiltins
{
    char pad00[0x40];
    ASStringNode emptyNode;             // 0x40
};

struct StringTable
{
    char pad00[0x10];
    char* pBuiltinsBase;                // 0x10
};

struct VMServices
{
    char pad00[0x80];
    StringTable* pStrings;              // 0x80
};

namespace Instances { namespace fl {

class Namespace;

class Object
{
public:
    virtual ~Object();
    char pad08[0x20];
    VMServices* pServices;              // 0x28
    char pad30[0x10];
};

class XML : public Object
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual Namespace* GetDefaultNamespace();
    virtual void w35();
    virtual void w36();
    virtual void w37();
    virtual void w38();
    virtual void w39();
    virtual void w40();
    virtual void w41();
    virtual void w42();
    virtual void w43();
    virtual void w44();
    virtual void w45();
    virtual void w46();
    virtual Namespace* GetNamespaceForPrefix(const ASString& prefix, bool flag);

    void AS3namespace_(Value& result, unsigned int argc, const Value* const argv);
};

// src: PC_PDB_2019 0x142177b40
void XML::AS3namespace_(Value& result, unsigned int argc, const Value* const argv)
{
    if (argc == 0)
    {
        result = GetDefaultNamespace();
    }
    else
    {
        StringBuiltins* builtins = *(StringBuiltins**)(pServices->pStrings->pBuiltinsBase + 0x208 - 0x10 + 0x10);
        ASString pref(&builtins->emptyNode);
        if (argv->Convert2String(pref).Result)
        {
            Namespace* ns = GetNamespaceForPrefix(pref, false);
            if (ns)
                result = ns;
            else
                result.SetUndefined();
        }
    }
}

}}}}}
}   // namespace f4m_142177b40
