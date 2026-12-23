// src/f4staging/f4blk_1420c0000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1420c52a0
namespace f4m_1420c52a0 {
// src: PC_PDB_2019 0x1420c52a0 (function name, local name)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
struct AllocInfo;

// src: PDB 1.10.155 (class and its first slots; the two Alloc overloads take their slots in the reverse order of
// their declaration)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(unsigned __int64, void*) = 0;
    virtual void DestroyArena(unsigned __int64) = 0;
    virtual bool ArenaIsEmpty(unsigned __int64) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
    virtual void SetLimitHandler(void*) = 0;
    virtual void SetLimit(unsigned __int64) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(unsigned __int64, const AllocInfo* = 0) = 0;
    virtual void* Alloc(unsigned __int64, unsigned __int64, const AllocInfo* = 0) = 0;
    virtual void* Realloc(void*, unsigned __int64) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155 (class, AllocInHeap, Free)
class Memory
{
public:
    static void* AllocInHeap(MemoryHeap* heap, unsigned __int64 bytes) { return heap->Alloc(bytes); }
    static void Free(void* block) { DAT_146577eb0->Free(block); }
};

// src: PDB 1.10.155 (class template; the operator new that takes a heap and a statistics id, and its matching
// operator delete)
template <int StatTag>
class NewOverrideBase
{
public:
    void* operator new(unsigned __int64 bytes, MemoryHeap* heap, int)
    {
        void* block = Memory::AllocInHeap(heap, bytes);
        return block;
    }
    void operator delete(void* block, MemoryHeap*, int)
    {
        Memory::Free(block);
    }
};

// src: PDB 1.10.155 (class template, member pV, the constructor from a pointer, GetPtr)
template <class Held>
class Pickable
{
public:
    explicit Pickable(Held* held) : pV(held) {}

public:
    Held* GetPtr() const { return pV; }

private:
    Held* pV;
};

// src: PDB 1.10.155 (class template, the construction of movable objects in place)
template <class ElemT>
class ConstructorMov
{
public:
    static void Construct(void* where)
    {
        ::new (where) ElemT;
    }

    static void Construct(void* where, const ElemT& item)
    {
        ::new (where) ElemT(item);
    }

    static void ConstructArray(void* where, unsigned __int64 count)
    {
        unsigned char* place = (unsigned char*)where;
        for (unsigned __int64 made = 0; made < count; ++made, place += sizeof(ElemT))
            Construct(place);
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

// src: PDB 1.10.155 (struct, member Capacity); the access line is the library's
struct ArrayDefaultPolicy
{
private:
    unsigned __int64 Capacity;
};

// src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy; ResizeNoConstruct)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataBase
{
    typedef ElemT ItemType;

    void ResizeNoConstruct(const void*, unsigned __int64);

    ElemT* Data;
    unsigned __int64 Size;
    PolicyT Policy;
};

// src: PDB 1.10.155 (struct template, base, Resize, PushBack)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
{
    void Resize(unsigned __int64 wanted)
    {
        unsigned __int64 had = this->Size;
        ArrayDataBase<ElemT, AllocT, PolicyT>::ResizeNoConstruct(this, wanted);
        if (wanted > had)
            AllocT::ConstructArray(this->Data + had, wanted - had);
    }

    void PushBack(const ElemT& item)
    {
        ArrayDataBase<ElemT, AllocT, PolicyT>::ResizeNoConstruct(this, this->Size + 1);
        AllocT::Construct(this->Data + this->Size - 1, item);
    }
};

// src: PDB 1.10.155 (class template, member Data, GetSize, Resize, operator[], PushBack); the access lines are the
// library's
template <class DataT>
class ArrayBase
{
public:
    unsigned __int64 GetSize() const { return Data.Size; }
    void Resize(unsigned __int64 wanted) { Data.Resize(wanted); }

    typename DataT::ItemType& operator[](unsigned __int64 at) { return Data.Data[at]; }
    const typename DataT::ItemType& operator[](unsigned __int64 at) const { return Data.Data[at]; }

    void PushBack(const typename DataT::ItemType& item) { Data.PushBack(item); }

protected:
    DataT Data;
};

// src: PDB 1.10.155 (class template, base)
template <class ElemT, int StatTag, class PolicyT>
class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, StatTag>, PolicyT> >
{
};

// src: PDB 1.10.155 (class template, the construction of plain objects in place)
template <class ElemT>
class ConstructorPOD
{
};

// src: PDB 1.10.155 (struct template, the allocator of plain objects in the local heap)
template <class ElemT, int StatTag>
struct AllocatorLH_POD : AllocatorBaseLH<StatTag>, ConstructorPOD<ElemT>
{
};

// src: PDB 1.10.155 (class template, base)
template <class ElemT, int StatTag, class PolicyT>
class ArrayLH_POD : public ArrayBase<ArrayData<ElemT, AllocatorLH_POD<ElemT, StatTag>, PolicyT> >
{
};

// src: PDB 1.10.155 (class template, member pObject, operator-> with the library's force-inline marker)
template <class T>
class Ptr
{
public:
    __forceinline T* operator->() const { return pObject; }

protected:
    T* pObject;
};

// src: PDB 1.10.155 (class, the virtual destructor); the reference count is one gap
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    unsigned char unknown008[8];
};

// src: PDB 1.10.155 (class, base)
class RefCountImpl : public RefCountImplCore
{
};

// src: PDB 1.10.155 (inline functions)
inline unsigned __int64 SFstrlen(const char* text)
{
    return strlen(text);
}

// src: PDB 1.10.155 (inline functions)
inline int SFstrncmp(const char* left, const char* right, unsigned __int64 count)
{
    return strncmp(left, right, count);
}

// src: PDB 1.10.155 (class, members pStr and Size, the constructors from a pointer and a size and from a C string,
// ToCStr, GetSize)
class StringDataPtr
{
public:
    StringDataPtr(const char* text, unsigned __int64 count)
        : pStr(text), Size(count) {}
    StringDataPtr(const char* text)
        : pStr(text), Size((text != NULL) ? SFstrlen(text) : 0) {}

public:
    const char* ToCStr() const { return pStr; }
    unsigned __int64 GetSize() const { return Size; }

protected:
    const char* pStr;
    unsigned __int64 Size;
};

// src: PDB 1.10.155 (struct template; the allocator that takes the heap as an argument)
template <class T, int Id>
struct AllocatorDH
{
};

// src: PDB 1.10.155 (struct template of the library's hash node, its nested reference and functors)
template <class KeyT, class ValT, class HashT>
struct HashNode
{
    KeyT First;
    ValT Second;

    struct NodeRef
    {
        const KeyT* pFirst;
        const ValT* pSecond;

        NodeRef(const KeyT& firstItem, const ValT& secondItem) : pFirst(&firstItem), pSecond(&secondItem) {}
        NodeRef(const NodeRef& other) : pFirst(other.pFirst), pSecond(other.pSecond) {}

        unsigned __int64 GetHash() const { return HashT()(*pFirst); }
    };

    HashNode(const HashNode& from) : First(from.First), Second(from.Second) {}
    HashNode(const NodeRef& from) : First(*from.pFirst), Second(*from.pSecond) {}

    void operator=(const NodeRef& from)
    {
        First = *from.pFirst;
        Second = *from.pSecond;
    }

    struct NodeHashF
    {
        template <class QueryT>
        unsigned __int64 operator()(const QueryT& probe) const { return probe.GetHash(); }
    };

    struct NodeAltHashF
    {
        template <class QueryT>
        unsigned __int64 operator()(const QueryT& probe) const { return HashNode<KeyT, ValT, HashT>::CalcHash(probe); }
    };

    template <class QueryT>
    bool operator==(const QueryT& probe) const { return (First == probe); }

    template <class QueryT>
    static unsigned __int64 CalcHash(const QueryT& probe) { return HashT()(probe); }
};

// src: PDB 1.10.155 (class template, the chained table entry that caches the hash)
template <class NodeT, class HashT>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    NodeT Value;

    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    HashsetCachedNodeEntry(const typename NodeT::NodeRef& ref, __int64 chain) : NextInChain(chain), Value(ref) {}

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }
    void SetCachedHash(unsigned __int64 hash) { HashValue = hash; }

    void Clear()
    {
        Value.~NodeT();
        NextInChain = -2;
    }
};

// src: PDB 1.10.155 (class template, Add, RemoveAlt, CheckExpand, add, E, setRawCapacity, the table and the member
// pTable); the access lines are the library's
template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
class HashSetBase
{
public:
    template <class RefT>
    void Add(void* heapAt, const RefT& item)
    {
        unsigned __int64 keyHash = HashT()(item);
        add(heapAt, item, keyHash);
    }

    template <class QueryT>
    void RemoveAlt(const QueryT& wanted)
    {
        if (pTable == NULL)
            return;

        unsigned __int64 wantedHash = AltHashT()(wanted);
        __int64 at = wantedHash & pTable->SizeMask;

        EntryT* entry = &E(at);

        // An empty entry, or one another chain holds: nothing to remove
        if (entry->IsEmpty() || (entry->GetCachedHash(pTable->SizeMask) != (unsigned __int64)at))
            return;

        __int64 home = at;
        __int64 previous = -1;

        while ((entry->GetCachedHash(pTable->SizeMask) != (unsigned __int64)home) || !(entry->Value == wanted))
        {
            // Walk the chain; its end means the key is not there
            previous = at;
            at = entry->NextInChain;
            if (at == -1)
                return;
            entry = &E(at);
        }

        if (home == at)
        {
            // The entry heads its chain: its follower moves up into it, and the follower's entry is cleared
            if (!entry->IsEndOfChain())
            {
                EntryT* follower = &E(entry->NextInChain);
                entry->Clear();
                new (entry) EntryT(*follower);
                entry = follower;
            }
        }
        else
        {
            // The entry before it in the chain is linked past it
            E(previous).NextInChain = entry->NextInChain;
        }

        entry->Clear();
        pTable->EntryCount--;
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

private:
    template <class RefT>
    void add(void* pmemAddr, const RefT& key, unsigned __int64 hashValue)
    {
        CheckExpand(pmemAddr);
        hashValue &= pTable->SizeMask;

        pTable->EntryCount++;

        __int64 home = hashValue;
        EntryT* homeEntry = &(E(home));

        if (homeEntry->IsEmpty())
        {
            new (homeEntry) EntryT(key, -1);
        }
        else
        {
            __int64 vacant = home;
            do
            {
                vacant = (vacant + 1) & pTable->SizeMask;
            } while (!E(vacant).IsEmpty());

            EntryT* vacantEntry = &E(vacant);

            if (homeEntry->GetCachedHash(pTable->SizeMask) == (unsigned __int64)home)
            {
                // The occupant belongs here: it moves to the vacant entry and the new node heads the chain
                new (vacantEntry) EntryT(*homeEntry);

                homeEntry->Value = key;
                homeEntry->NextInChain = vacant;
            }
            else
            {
                // The occupant belongs to another chain: the link to it is moved to the vacant entry
                __int64 walk = homeEntry->GetCachedHash(pTable->SizeMask);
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

    EntryT& E(unsigned __int64 pos)
    {
        return *(((EntryT*)(pTable + 1)) + pos);
    }

    void setRawCapacity(void*, unsigned __int64);

    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    TableType* pTable;
};

// src: PDB 1.10.155 (class template, member pHeap, Add); the access lines are the library's
template <class ValT, class HashT, class AltHashT, int Id, class EntryT>
class HashSetDH : public HashSetBase<ValT, HashT, AltHashT, AllocatorDH<ValT, Id>, EntryT>
{
    void* pHeap;

public:
    template <class RefT>
    void Add(const RefT& item)
    {
        HashSetBase<ValT, HashT, AltHashT, AllocatorDH<ValT, Id>, EntryT>::Add(pHeap, item);
    }
};

// src: PDB 1.10.155 (class template, member mHash, Add, Remove)
template <class KeyT, class ValT, class HashT, class AllocT, class NodeT, class EntryT, class ContainerT>
class Hash
{
public:
    ContainerT mHash;

public:
    void Add(const KeyT& key, const ValT& value)
    {
        typename NodeT::NodeRef e(key, value);
        mHash.Add(e);
    }

    inline void Remove(const KeyT& doomed)
    {
        mHash.RemoveAlt(doomed);
    }
};

// src: PDB 1.10.155 (class template, the hash of the heap-argument allocator)
template <class KeyT, class ValT, class HashT, int Id>
class HashDH
    : public Hash<KeyT, ValT, HashT, AllocatorDH<KeyT, Id>, HashNode<KeyT, ValT, HashT>,
        HashsetCachedNodeEntry<HashNode<KeyT, ValT, HashT>, typename HashNode<KeyT, ValT, HashT>::NodeHashF>,
        HashSetDH<HashNode<KeyT, ValT, HashT>, typename HashNode<KeyT, ValT, HashT>::NodeHashF,
            typename HashNode<KeyT, ValT, HashT>::NodeAltHashF, Id,
            HashsetCachedNodeEntry<HashNode<KeyT, ValT, HashT>, typename HashNode<KeyT, ValT, HashT>::NodeHashF> > >
{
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
    ASStringNode* pNextAlloc;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

// src: PDB 1.10.155 (struct, member pNode, the constructor from a node)
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* node) : pNode(node) {}

    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, protected base, the constructor from a node, the copy constructor, ToCStr, GetSize,
// GetHashFlags, GetHash, GetNode); the hash is the low 24 bits of the node's flags
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
    ASConstString(const ASConstString& from) : ASStringNodeHolder(from.pNode) {}

public:
    const char* ToCStr() const { return pNode->pData; }
    unsigned GetSize() const { return pNode->Size; }

    unsigned GetHashFlags() const { return pNode->HashFlags; }
    unsigned GetHash() const { return GetHashFlags() & 0xffffff; }

    ASStringNode* GetNode() const { return pNode; }
};

// src: PDB 1.10.155 (class, base, the constructor from a node, the copy constructor, the destructor, operator=,
// operator==, AssignNode)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ASString(const ASString& from) : ASConstString(from) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void operator=(const ASString& src) { AssignNode(src.pNode); }

    bool operator==(const ASString& that) const { return pNode == that.pNode; }

    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
};

namespace AS3
{
class Value;
class VM;
class VMAbcFile;
class VMAppDomain;

template <int Id>
class RefCountCollector;

class ASRefCountCollector;
class STPtr;

template <class Pointee>
class SPtr;

// src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal,
// the States enumerators); the reference count is the low 22 bits, the state bits are 28 to 30 and the
// to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it are
// one gap; the access and friend lines are the library's
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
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
    enum States
    {
        State_InUse,
        State_InCycle,
        State_Garbage,
        State_Root,
        State_Removed,
        State_TempInUse
    };

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;

    void Increment() const { ++RefCount; }
    unsigned Decrement() const { return --RefCount & 0x3fffffu; }

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }
    void ReleaseInternal() const;

protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();

private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }

    void Release() const;
};

// src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy); defined after its class, as the library's header does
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

namespace Abc
{
// src: PDB 1.10.155 (enumeration and enumerators)
enum NamespaceKind
{
    NS_Undefined = -1,
    NS_Public,
    NS_Protected,
    NS_StaticProtected,
    NS_Private,
    NS_Explicit,
    NS_PackageInternal
};

// src: PDB 1.10.155 (class, members Ind, NextIndex and NameIndex, GetNameInd, GetNamespaceInd); the kind is one gap
class Multiname
{
public:
    long GetNameInd() const { return NameIndex; }
    long GetNamespaceInd() const { return Ind; }

public:
    long Ind;
    long NextIndex;
    long NameIndex;
    unsigned char unknown00c[4];
};

// src: PDB 1.10.155 (class, base, member const_multiname, GetMultiname); the members before and after it are gaps
class ConstPool : public NewOverrideBase<339>
{
public:
    const Multiname& GetMultiname(unsigned __int64 at) const { return const_multiname[at]; }

private:
    unsigned char unknown000[0x88];
    ArrayLH<Multiname, 339, ArrayDefaultPolicy> const_multiname;
    unsigned char unknown0a0[0x18];
};

// src: PDB 1.10.155 (class); its base and members are one gap
class HasCode
{
    unsigned char unknown000[0x20];
};

// src: PDB 1.10.155 (class, base, member name_ind, GetName); the members around name_ind are gaps
class Instance : public HasCode
{
public:
    const Multiname& GetName(const ConstPool& pool) const;

private:
    unsigned char unknown020[4];
    long name_ind;
    unsigned char unknown028[0x20];
};

// src: PDB 1.10.155 (the instance's name, defined after the classes in the library's header)
inline const Multiname& Instance::GetName(const ConstPool& pool) const
{
    const Multiname& qname = pool.GetMultiname(name_ind);

    return qname;
}

// src: PDB 1.10.155 (class, base, member inst_info, GetName, GetInstanceInfo); the static part is one gap
class ClassInfo : public NewOverrideBase<338>
{
public:
    const Multiname& GetName(const ConstPool& pool) const
    {
        return GetInstanceInfo().GetName(pool);
    }

public:
    const Instance& GetInstanceInfo() const
    {
        return inst_info;
    }

private:
    Instance inst_info;
    unsigned char unknown048[0x20];
};

// src: PDB 1.10.155 (class, base, member Info, GetSize, Get)
class ClassTable : public NewOverrideBase<338>
{
public:
    unsigned __int64 GetSize() const
    {
        return Info.GetSize();
    }
    const ClassInfo& Get(unsigned __int64 at) const
    {
        return *Info[at];
    }

private:
    ArrayLH_POD<ClassInfo*, 338, ArrayDefaultPolicy> Info;
};

// src: PDB 1.10.155 (class, bases, members Const_Pool and AS3_Classes, GetConstPool, GetClasses); the members
// between are gaps
class File : public NewOverrideBase<338>, public RefCountImpl
{
public:
    const ConstPool& GetConstPool() const
    {
        return Const_Pool;
    }
    const ClassTable& GetClasses() const
    {
        return AS3_Classes;
    }

private:
    unsigned char unknown010[0x18];
    ConstPool Const_Pool;
    unsigned char unknown0e0[0x48];
    ClassTable AS3_Classes;
    unsigned char unknown140[0x30];
};
}

namespace ClassTraits
{
class Traits;
class UserDefined;
}

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base, members Kind, IsInterface, VMRef and Uri, operator==, GetUri, GetKind, CalcHash,
// GetHash); the members after Uri are one gap
class Namespace : public GASRefCountBase
{
public:
    bool operator==(const Namespace& that) const
    {
        return (Uri == that.Uri) && (Kind == that.Kind);
    }

    const ASString& GetUri() const { return Uri; }
    Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }

    static unsigned CalcHash(Abc::NamespaceKind nsKind, const ASString& uriText)
    {
        return (uriText.GetHash() << 2) ^ nsKind;
    }
    unsigned GetHash() const
    {
        return CalcHash(GetKind(), Uri);
    }

private:
    __int64 Kind : 4;
    unsigned __int64 IsInterface : 1;
    VM& VMRef;
    ASString Uri;
    unsigned char unknown040[0x28];
};

// src: PDB 1.10.155 (class, base, GetClassTraits)
class GlobalObjectCPP : public GASRefCountBase
{
public:
    ClassTraits::Traits* GetClassTraits(const ASString& name, const Namespace& ns);

private:
    unsigned char unknown028[0x40];
};
}
}

// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, the conversion to bool)
class CheckResult
{
public:
    CheckResult(bool passed) : Result(passed) {}
    CheckResult(const CheckResult& from) : Result(from.Result) {}
    ~CheckResult() {}

    operator bool() const { return Result; }

private:
    bool Result;
};

// src: PDB 1.10.155 (class template, member pObject; the constructors from a pointer and from a pickable pointer, the
// copy constructor, the destructor, the assignment, SetPtr, Set, operator->, operator*, GetPtr, the conversion to a
// pointer, AddRef and Release); the access and friend lines are the library's
template <class Pointee>
class SPtr
{
public:
    friend class Value;
    template <class Held>
    friend class APtr;

public:
    SPtr(Pointee* target = NULL)
        : pObject(target)
    {
        AddRef();
    }
    SPtr(const SPtr<Pointee>& from)
        : pObject(from.pObject)
    {
        AddRef();
    }
    ~SPtr()
    {
        Release();
    }

public:
    SPtr(Pickable<Pointee> picked)
        : pObject(picked.GetPtr())
    {
    }

public:
    SPtr<Pointee>& operator=(const SPtr<Pointee>& from)
    {
        return Set(from);
    }

public:
    SPtr<Pointee>& SetPtr(Pointee* target)
    {
        if (target != pObject)
        {
            if (target)
                target->AddRef();
            Release();

            pObject = target;
        }

        return *this;
    }
    SPtr<Pointee>& Set(const SPtr<Pointee>& from)
    {
        if (&from != this)
        {
            from.AddRef();
            Release();

            pObject = from.pObject;
        }

        return *this;
    }

public:
    Pointee* operator->() const { return pObject; }
    Pointee& operator*() const { return *pObject; }
    Pointee* GetPtr() const { return pObject; }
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
            // A pointer with its low bit set holds no reference: the bit is cleared, nothing is released
            if ((unsigned __int64)pObject & 1)
                pObject = (Pointee*)((unsigned __int64)pObject - 1);
            else
                pObject->Release();
        }
    }

private:
    mutable Pointee* pObject;
};

// src: PDB 1.10.155 (class); its members are one gap
class Slots
{
    unsigned char unknown000[0x50];
};

// src: PDB 1.10.155 (class, bases, the virtual members up to GetFilePtr, the name format enumeration); the members
// after the slots are one gap
class Traits : public GASRefCountBase, public Slots
{
public:
    virtual bool IsGlobal() const;

public:
    enum QNameFormat { qnfWithColons, qnfWithDot };
    virtual ASString GetName() const = 0;
    virtual ASString GetQualifiedName(QNameFormat = qnfWithColons) const = 0;

public:
    virtual unsigned GetFixedMemSize() const;

public:
    virtual VMAbcFile* GetFilePtr() const;

private:
    unsigned char unknown078[0x50];
};

namespace ClassTraits
{
// src: PDB 1.10.155 (class, base, the overrides of the collector walk and the names); its member is one gap
class Traits : public AS3::Traits
{
public:
    virtual void ForEachChild_GC(RefCountCollector<328>*, void (*)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

public:
    virtual ASString GetName() const;
    virtual ASString GetQualifiedName(QNameFormat = qnfWithColons) const;

private:
    unsigned char unknown0c8[8];
};

// src: PDB 1.10.155 (class, base, members File and class_info, the constructor, the destructor, GetFile, Initialize)
class UserDefined : public Traits
{
public:
    UserDefined(VMAbcFile&, VM&, const Abc::ClassInfo&);
    ~UserDefined();

public:
    VMAbcFile& GetFile() const { return *File; }

    CheckResult Initialize();

private:
    SPtr<VMAbcFile> File;
    const Abc::ClassInfo& class_info;
};
}

// src: PDB 1.10.155 (class template, nested struct Key with its hash functor, the container, Get, Add, Remove); the
// access and friend lines are the library's
template <class MappedT, int Id>
class MultinameHash
{
    friend class VM;

    struct Key
    {
        ASString Name;
        SPtr<const Instances::fl::Namespace> pNs;

        Key(const ASString& keyName, const Instances::fl::Namespace* keySpace) : Name(keyName), pNs(keySpace) {}
        Key(const Key& from) : Name(from.Name), pNs(from.pNs) {}

        bool operator==(const Key& that) const
        {
            return (Name == that.Name) && (*pNs == *that.pNs);
        }

        struct HashFunctor
        {
            unsigned __int64 operator()(const Key& data) const { return data.Name.GetHash() ^ data.pNs->GetHash(); }
        };
    };

    HashDH<Key, MappedT, typename Key::HashFunctor, Id> Entries;

public:
    MappedT* Get(const ASString&, const Instances::fl::Namespace&);

    void Add(const ASString& name, const Instances::fl::Namespace& ns, const MappedT& val)
    {
        Entries.Add(Key(name, &ns), val);
    }
    void Remove(const ASString& name, const Instances::fl::Namespace& ns)
    {
        Entries.Remove(Key(name, &ns));
    }
};

class NamespaceSet;

namespace InstanceTraits
{
class Traits;
}

namespace Abc
{
class MbiInd;
}

// src: PDB 1.10.155 (class, base, members VMRef, AppDomain, IntStrings and LoadedClasses, the interned look-ups,
// GetMultiname, RegisterLoadedClass, GetAppDomain, GetVM, the virtual makers of the interned entries,
// AddClassTrait, RemoveClassTrait, UnregisterUserDefinedClassTraits); the members between are gaps
class VMFile : public GASRefCountBase
{
public:
    Instances::fl::Namespace& GetInternedNamespace(unsigned __int64);
    ASString GetInternedString(unsigned __int64);

    virtual const Abc::Multiname& GetMultiname(unsigned __int64) const = 0;

    void RegisterLoadedClass(const SPtr<ClassTraits::Traits>& loaded)
    {
        LoadedClasses.PushBack(loaded);
    }

public:
    VMAppDomain& GetAppDomain() const
    {
        return *AppDomain;
    }

    VM& GetVM() const
    {
        return VMRef;
    }

protected:
    virtual Pickable<Instances::fl::Namespace> MakeInternedNamespace(const Abc::Multiname&) const = 0;
    virtual Pickable<Instances::fl::Namespace> MakeInternedNamespace(unsigned __int64) const = 0;
    virtual Pickable<NamespaceSet> MakeInternedNamespaceSet(unsigned __int64) = 0;
    virtual Pickable<InstanceTraits::Traits> MakeActivationInstanceTraits(const Abc::MbiInd) = 0;
    virtual ASString MakeInternedString(unsigned __int64) const = 0;

    void AddClassTrait(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits* val);
    void RemoveClassTrait(const ASString& name, const Instances::fl::Namespace& ns);

    void UnregisterUserDefinedClassTraits();

private:
    VM& VMRef;
    SPtr<VMAppDomain> AppDomain;
    unsigned char unknown038[0x20];
    ArrayLH<SPtr<ASStringNode>, 340, ArrayDefaultPolicy> IntStrings;
    unsigned char unknown070[8];
    ArrayLH<SPtr<ClassTraits::Traits>, 340, ArrayDefaultPolicy> LoadedClasses;
    unsigned char unknown090[8];
};

// src: PDB 1.10.155 (class, base, members File and Children, GetConstPool, GetClasses,
// RegisterUserDefinedClassTraits); the members between and after are gaps
class VMAbcFile : public VMFile
{
public:
    const Abc::ConstPool& GetConstPool() const { return File->GetConstPool(); }
    const Abc::ClassTable& GetClasses() const { return File->GetClasses(); }

private:
    bool RegisterUserDefinedClassTraits();

private:
    Ptr<Abc::File> File;
    unsigned char unknown0a0[0x10];
    ArrayLH<SPtr<VMAbcFile>, 340, ArrayDefaultPolicy> Children;
    unsigned char unknown0c8[0x20];
};

bool IsScaleformGFx(const Instances::fl::Namespace& ns);

// src: PDB 1.10.155 (class, base, members ParentDomain and ClassTraitsSet, GetClassTrait, AddClassTrait,
// RemoveClassTrait); the child domains are one gap
class VMAppDomain : public GASRefCountBase
{
public:
    ClassTraits::Traits** GetClassTrait(const ASString& name, const Instances::fl::Namespace& ns);
    void AddClassTrait(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits* val);
    void RemoveClassTrait(const ASString& name, const Instances::fl::Namespace& ns);

private:
    VMAppDomain* ParentDomain;
    MultinameHash<ClassTraits::Traits*, 329> ClassTraitsSet;
    unsigned char unknown040[0x18];
};

// src: PC_PDB_2019 0x14207b380 (function name, parameter names; kept copy); defined after the domain class, as the
// library's header does
inline void VMFile::AddClassTrait(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits* val)
{
    GetAppDomain().AddClassTrait(name, ns, val);
}

// src: PDB 1.10.155 (method); defined after the domain class, as the library's header does
inline void VMFile::RemoveClassTrait(const ASString& name, const Instances::fl::Namespace& ns)
{
    GetAppDomain().RemoveClassTrait(name, ns);
}

// src: PDB 1.10.155 (class, members MHeap, HandleException, SystemDomain and GlobalObject, the class traits look-ups,
// GetMemoryHeap, IsException, OutputAndIgnoreException, GetGlobalObjectCPP, GetSystemAppDomain); the members between
// are gaps; the access and friend lines are the library's
class VM
{
    friend class VMAbcFile;

public:
    const ClassTraits::Traits* GetRegisteredClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain);
    const ClassTraits::Traits* Resolve2ClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain);

public:
    MemoryHeap* GetMemoryHeap() const
    {
        return MHeap;
    }

public:
    bool IsException() const
    {
        return HandleException;
    }

    void OutputAndIgnoreException();

public:
    Instances::fl::GlobalObjectCPP& GetGlobalObjectCPP()
    {
        return *GlobalObject;
    }

private:
    // src: PDB 1.10.155 (VM::GetUserDefinedTraits, at this address; the shared map has no name for it)
    ClassTraits::UserDefined& FUN_1420ae2b0(VMFile&, const Abc::ClassInfo&);

public:
    VMAppDomain& GetSystemAppDomain() const
    {
        return *SystemDomain;
    }

private:
    unsigned char unknown000[0x30];
    MemoryHeap* const MHeap;
    unsigned char unknown038[0x70];
    bool HandleException;
    unsigned char unknown0a9[0xef];
    SPtr<VMAppDomain> SystemDomain;
    unsigned char unknown1a0[0xf0];
    SPtr<Instances::fl::GlobalObjectCPP> GlobalObject;
    unsigned char unknown298[0x38];
};

// src: PC_PDB_2019 0x1420a7ab0 (function name, parameter name)
// @f4-second-body 0x1420a7ab0
// The interned string of an index: the table grows to hold the index, an empty entry is made by the file
// written after the Scaleform GFx 4.3 source
ASString VMFile::GetInternedString(unsigned __int64 strIndex)
{
    if (strIndex >= IntStrings.GetSize())
        IntStrings.Resize(strIndex + 1);

    if (IntStrings[strIndex].GetPtr() == NULL)
        IntStrings[strIndex].SetPtr(MakeInternedString(strIndex).GetNode());

    return ASString(IntStrings[strIndex]);
}

// The classes of the file are registered as user-defined class traits, then initialized; a class another file
// already defines makes that file a child of this one. False when classes were found but none was registered, or
// when one failed to initialize (the whole file is then unregistered).
// src: PC_PDB_2019 0x1420c52a0 (function name, local name)
// written after the Scaleform GFx 4.2 source
bool VMAbcFile::RegisterUserDefinedClassTraits()
{
    const Abc::ClassTable& table = GetClasses();
    unsigned __int64 registered = 0;
    VM& machine = GetVM();

    // Register the traits of the classes no file has registered yet
    for (unsigned __int64 at = 0; at < table.GetSize(); ++at)
    {
        const Abc::ClassInfo& info = table.Get(at);
        const Abc::Multiname& qname = info.GetName(GetConstPool());
        const ASString str_name = GetInternedString(qname.GetNameInd());
        const Instances::fl::Namespace& space = GetInternedNamespace(qname.GetNamespaceInd());

        // The scaleform extension packages are skipped
        if (IsScaleformGFx(space))
            continue;

        const ClassTraits::Traits* known = machine.Resolve2ClassTraits(str_name, space, GetAppDomain());
        if (known == NULL)
        {
            // 334: the statistics id of class traits memory (a literal, the PDB lacks the enumerator)
            Pickable<ClassTraits::Traits> created(new (machine.GetMemoryHeap(), 334) ClassTraits::UserDefined(*this, machine, info));
            AddClassTrait(str_name, space, created.GetPtr());
            ++registered;
            RegisterLoadedClass(created);
        }
        else
        {
            // Another file defines the class: that file becomes a child of this one, once
            VMAbcFile* owner = known->GetFilePtr();
            if (owner)
            {
                bool listed = false;
                const unsigned __int64 count = Children.GetSize();
                for (unsigned __int64 k = 0; k < count; ++k)
                {
                    if (Children[k].GetPtr() == owner)
                    {
                        listed = true;
                        break;
                    }
                }

                if (!listed)
                    Children.PushBack(owner);
            }
        }
    }

    if (registered == 0 && table.GetSize() != 0)
        return false;

    bool failed = false;

    // Initialize the traits this file registered
    for (unsigned __int64 at = 0; at < table.GetSize(); ++at)
    {
        const Abc::ClassInfo& info = table.Get(at);
        const Abc::Multiname& qname = info.GetName(GetConstPool());
        const ASString str_name = GetInternedString(qname.GetNameInd());
        const Instances::fl::Namespace& space = GetInternedNamespace(qname.GetNamespaceInd());

        if (IsScaleformGFx(space))
            continue;

        ClassTraits::UserDefined& traits = machine.FUN_1420ae2b0(*this, info);

        // A class another file defines is left to that file
        if (&traits.GetFile() != this)
            continue;

        // Initialize() can throw: the traits are then removed and the whole file is unregistered
        if (!traits.Initialize())
        {
            if (machine.IsException())
                machine.OutputAndIgnoreException();

            RemoveClassTrait(str_name, space);
            --registered;
            failed = true;
            break;
        }
    }

    if (failed)
    {
        UnregisterUserDefinedClassTraits();
        return false;
    }

    return (table.GetSize() == 0 || (table.GetSize() != 0 && registered != 0));
}

// src: PC_PDB_2019 0x1420a3420 (function name, parameter names)
// @f4-second-body 0x1420a3420
// The class traits of a name and namespace: the parent domain's first, else this domain's own
// written after the Scaleform GFx 4.3 source
ClassTraits::Traits** VMAppDomain::GetClassTrait(const ASString& name, const Instances::fl::Namespace& ns)
{
    ClassTraits::Traits** found = NULL;

    if (ParentDomain != NULL)
        found = ParentDomain->GetClassTrait(name, ns);

    if (found == NULL)
        found = ClassTraitsSet.Get(name, ns);

    return found;
}

// src: PC_PDB_2019 0x14207b360 (function name, parameter names)
// @f4-second-body 0x14207b360
// The class traits of a name and namespace are added to the domain's set
// written after the Scaleform GFx 4.3 source
void VMAppDomain::AddClassTrait(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits* val)
{
    ClassTraitsSet.Add(name, ns, val);
}

// The class traits of a name and namespace are removed from the domain's set
// written after the Scaleform GFx 4.3 source
void VMAppDomain::RemoveClassTrait(const ASString& name, const Instances::fl::Namespace& ns)
{
    ClassTraitsSet.Remove(name, ns);
}

// src: PC_PDB_2019 0x1420b52e0 (function name, parameter names)
// @f4-second-body 0x1420b52e0
// True when the namespace's uri starts with the scaleform extension package name
// written after the Scaleform GFx 4.3 source
// The function-local static string view of the package name is written out (its guard word and the object), because
// the shared map names neither; the human form's failed test is kept
bool IsScaleformGFx(const Instances::fl::Namespace& ns)
{
    // The static, written out: its guard word (bit 0) and the string view of the package name
    extern unsigned int DAT_146577d68;
    extern StringDataPtr DAT_146577d58;

    if ((DAT_146577d68 & 1) == 0)
    {
        DAT_146577d68 |= 1;
        DAT_146577d58 = StringDataPtr("scaleform.gfx");
    }

    const ASString& uriString = ns.GetUri();
    const StringDataPtr uriText(uriString.ToCStr(), uriString.GetSize());

    return (uriText.GetSize() >= DAT_146577d58.GetSize() && SFstrncmp(uriText.ToCStr(), DAT_146577d58.ToCStr(), DAT_146577d58.GetSize()) == 0);
}

// src: PC_PDB_2019 0x1420ab800 (function name, parameter names)
// @f4-second-body 0x1420ab800
// The class traits registered under a name and namespace in a domain, or null
// written after the Scaleform GFx 4.3 source
const ClassTraits::Traits* VM::GetRegisteredClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain)
{
    ClassTraits::Traits** slot = appDomain.GetClassTrait(name, ns);
    return slot ? *slot : NULL;
}

// src: PC_PDB_2019 0x1420cc770 (function name, parameter names)
// @f4-second-body 0x1420cc770
// The class traits of a name and namespace: the registered ones first, else the global object's, which are then
// registered in the system domain
// written after the Scaleform GFx 4.3 source
const ClassTraits::Traits* VM::Resolve2ClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain)
{
    const ClassTraits::Traits* found = GetRegisteredClassTraits(name, ns, appDomain);

    if (found == NULL)
    {
        ClassTraits::Traits* traits = GetGlobalObjectCPP().GetClassTraits(name, ns);
        found = traits;

        if (found)
            GetSystemAppDomain().AddClassTrait(name, ns, traits);
    }

    return found;
}

}
}
}
}   // namespace f4m_1420c52a0
