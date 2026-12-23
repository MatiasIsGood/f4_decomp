// src/f4staging/f4blk_1420c0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <emmintrin.h>

// @f4 0x1420cc3a0
namespace f4m_1420cc3a0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;
    typedef long SInt32;

    class StringDataPtr
    {
    public:
        const char* pStr;
        UPInt Size;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            bool operator==(const ASString& other) const { return pNode == other.pNode; }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class VMAppDomain;

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            namespace Abc
            {
                class Multiname
                {
                public:
                    bool IsAnyType() const { return Kind == 0 && NameIndex == 0 && Ind == 0; }
                    SInt32 GetNamespaceInd() const { return Ind; }
                    SInt32 GetNextMultinameIndex() const { return NextIndex; }
                    SInt32 GetNameInd() const { return NameIndex; }

                    long Ind;
                    long NextIndex;
                    long NameIndex;
                    int Kind;
                };
            }

            class StringManager
            {
            public:
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
            };

            enum BuiltinType
            {
                // index of the "*" type name in the builtin string table
                AS3Builtin_any = 3
            };

            class Class;

            class Traits
            {
            public:
                // Traits::GetClass: no decorated name in the symbol map
                Class& FUN_1420a2e70() const;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            namespace ClassTraits
            {
                // stand-in: only the instance traits pointer is reached here
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }
                    bool HasInstanceTraits() const { return ITraits != NULL; }

                    void* unk00[25];
                    InstanceTraits::Traits* ITraits;
                };
            }

            namespace Classes
            {
                namespace fl_vec
                {
                    // the Vector class object; a shared header owns the name Vector, so its
                    // Resolve2Vector is reached through the address placeholder
                    class VectorClass
                    {
                    public:
                        const ClassTraits::Traits& FUN_1422ce0b0(const ClassTraits::Traits& elem) const;
                    };
                }
            }

            // stand-in: vtable slot 3 is GetMultiname; the app domain follows the VM reference
            class VMFile
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual const Abc::Multiname& GetMultiname(UPInt ind) const;

                ASString GetInternedString(UPInt ind);
                Instances::fl::Namespace& GetInternedNamespace(UPInt ind);
                VMAppDomain& GetAppDomain() const { return *AppDomain; }

                void* unk08[5];
                VMAppDomain* AppDomain;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);
                const ClassTraits::Traits* Resolve2ClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[55];
                ClassTraits::Traits* TraitsClassClass;
                ClassTraits::Traits* TraitsObject;
                ClassTraits::Traits* TraitsNamespace;
                ClassTraits::Traits* TraitsFunction;
                ClassTraits::Traits* TraitsBoolean;
                ClassTraits::Traits* TraitsNumber;
                ClassTraits::Traits* TraitsInt;
                ClassTraits::Traits* TraitsUint;
                ClassTraits::Traits* TraitsString;
                ClassTraits::Traits* TraitsArray;
                ClassTraits::Traits* TraitsQName;
                ClassTraits::Traits* TraitsCatch;
                ClassTraits::Traits* TraitsVector;
                ClassTraits::Traits* TraitsVector_int;
                ClassTraits::Traits* TraitsVector_uint;
                ClassTraits::Traits* TraitsVector_Number;
                ClassTraits::Traits* TraitsVector_String;
            };

            // src: PC_PDB_2019 0x1420cc3a0
            const ClassTraits::Traits* VM::Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn)
            {
                if (mn.IsAnyType())
                    return TraitsClassClass;

                const ASString name = file.GetInternedString(mn.GetNameInd());
                if (name == GetStringManager().GetBuiltin(AS3Builtin_any))
                    return TraitsObject;

                const Instances::fl::Namespace& ns = file.GetInternedNamespace(mn.GetNamespaceInd());
                const ClassTraits::Traits* ctr = Resolve2ClassTraits(name, ns, file.GetAppDomain());
                if (ctr == TraitsVector)
                {
                    const ClassTraits::Traits* elem;
                    if (mn.GetNextMultinameIndex() <= 0)
                        elem = TraitsObject;
                    else
                        elem = Resolve2ClassTraits(file, file.GetMultiname(mn.GetNextMultinameIndex()));

                    if (elem)
                    {
                        if (elem == TraitsInt)
                            ctr = TraitsVector_int;
                        else if (elem == TraitsUint)
                            ctr = TraitsVector_uint;
                        else if (elem == TraitsNumber)
                            ctr = TraitsVector_Number;
                        else if (elem == TraitsString)
                            ctr = TraitsVector_String;
                        else if (elem->HasInstanceTraits())
                            ctr = &reinterpret_cast<Classes::fl_vec::VectorClass&>(ctr->GetInstanceTraits().FUN_1420a2e70()).FUN_1422ce0b0(*elem);
                    }
                }
                return ctr;
            }
        }
    }
}
}   // namespace f4m_1420cc3a0

// @f4 0x1420cc820
namespace f4m_1420cc820 {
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

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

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

    template <class QueryT>
    static UPInt CalcHash(const QueryT& data) { return HashT()(data); }
};

// src: PDB 1.10.155 (class template, the chained table entry that caches the hash)
template <class NodeT, class HashT>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    NodeT Value;

    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    HashsetCachedNodeEntry(const typename NodeT::NodeRef& keyRef, SPInt next) : NextInChain(next), Value(keyRef) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt) const { return HashValue; }
    void SetCachedHash(UPInt hash) { HashValue = hash; }
};

// src: PDB 1.10.155 (class template, member pTable, Add, add)
template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    template <class RefT>
    void Add(void* pmemAddr, const RefT& key)
    {
        UPInt keyHash = HashT()(key);
        add(pmemAddr, key, keyHash);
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

    TableType* pTable;

private:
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

    void setRawCapacity(void* pheapAddr, UPInt newSize);
};

// src: PDB 1.10.155 (class template, member pHeap, Add)
template <class ValT, class HashT, class AltHashT, int Id, class EntryT>
class HashSetDH : public HashSetBase<ValT, HashT, AltHashT, AllocatorDH<ValT, Id>, EntryT>
{
public:
    typedef HashSetBase<ValT, HashT, AltHashT, AllocatorDH<ValT, Id>, EntryT> BaseType;

    template <class RefT>
    void Add(const RefT& key)
    {
        BaseType::Add(pHeap, key);
    }

    void* pHeap;
};

// src: PDB 1.10.155 (class template, member mHash, Add)
template <class KeyT, class ValT, class HashT, class AllocT, class NodeT, class EntryT, class ContainerT>
class Hash
{
public:
    void Add(const KeyT& key, const ValT& value)
    {
        typename NodeT::NodeRef e(key, value);
        mHash.Add(e);
    }

    ContainerT mHash;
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
    ASStringNodeHolder(ASStringNode* pnode) : pNode(pnode) {}

    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, protected base, the copy constructor and the constructor from a node, GetHashFlags,
// GetHash); the hash is the low 24 bits of the node's flags
class ASConstString : protected ASStringNodeHolder
{
public:
    ASConstString(const ASConstString& other) : ASStringNodeHolder(other.pNode) {}
    ASConstString(ASStringNode* pnode) : ASStringNodeHolder(pnode) {}

    unsigned GetHashFlags() const { return pNode->HashFlags; }
    unsigned GetHash() const { return GetHashFlags() & 0xffffff; }
};

// src: PDB 1.10.155 (class, base, the constructors, the destructor, operator=, AssignNode)
class ASString : public ASConstString
{
public:
    ASString(const ASString& src) : ASConstString(src) { pNode->AddRef(); }
    ASString(ASStringNode* pnode) : ASConstString(pnode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void operator=(const ASString& src) { AssignNode(src.pNode); }

    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
};

// src: PDB 1.10.155 (class, members up to EmptyStringNode, GetEmptyStringNode)
class ASStringManager
{
public:
    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

private:
    unsigned char unknown000[0x40];
    ASStringNode EmptyStringNode;
    unsigned char unknown068[0x38];
};

// src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, CreateEmptyString)
template <class Builtin, unsigned int Count>
class ASStringBuiltinManagerT
{
public:
    ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }

    ASStringNodeHolder Builtins[Count];
    ASStringManager* pStringManager;
    const char** pStaticStrings;
};

namespace AS3
{
template <int Id>
class RefCountCollector;

// src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release); the reference count
// is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals, the PDB
// lacks the enumerators); the collector links before it are one gap
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
public:
    enum States
    {
        State_InUse,
        State_InCycle,
        State_Garbage,
        State_Root,
        State_Removed,
        State_TempInUse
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

    void Release() const;

private:
    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void Increment() const { ++RefCount; }
    unsigned int Decrement() const { return (--RefCount) & 0x3fffffu; }
    void ReleaseInternal() const;
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((state & 7u) << 28); }

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;
};

// src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy)
// the library defines it after the class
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

class VM;
class VMAppDomain;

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
}

namespace ClassTraits
{
class Traits;
}

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base, members Kind, IsInterface, VMRef and Uri, GetKind, GetHash, CalcHash); the
// members after Uri are one gap
class Namespace : public GASRefCountBase
{
public:
    Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }

    static unsigned CalcHash(Abc::NamespaceKind kind, const ASString& uri)
    {
        return (uri.GetHash() << 2) ^ kind;
    }

    unsigned GetHash() const { return CalcHash(GetKind(), Uri); }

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
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}

    operator bool() const { return Result; }

private:
    bool Result;
};

// src: PDB 1.10.155 (class template, member pObject)
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(T* v) : pObject(v)
    {
        if (pObject)
            pObject->AddRef();
    }
    SPtr(const SPtr<T>& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }

    SPtr<T>& operator=(const SPtr<T>& other)
    {
        return Set(other);
    }

    SPtr<T>& Set(const SPtr<T>& other)
    {
        if (&other != this)
        {
            if (other.pObject)
                other.pObject->AddRef();
            if (pObject)
            {
                if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                    pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                else
                    pObject->Release();
            }

            pObject = other.pObject;
        }

        return *this;
    }

    // an object pointer with its low bit set holds no reference: only the bit is cleared
    ~SPtr()
    {
        if (pObject)
        {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PDB 1.10.155 (class, base, members Kind, Obj and Name, GetName, GetNamespace); Name is the value at 0x10
class Value
{
public:
    CheckResult Convert2String(ASString& result) const;

private:
    unsigned char unknown000[0x20];
};

class Multiname
{
public:
    const Value& GetName() const { return Name; }
    Instances::fl::Namespace& GetNamespace() const;

private:
    unsigned long Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};

// src: PDB 1.10.155 (class template, nested struct Key with its hash functor, the container, Add)
template <class MappedT, int Id>
class MultinameHash
{
    struct Key
    {
        ASString Name;
        SPtr<const Instances::fl::Namespace> pNs;

        Key(const ASString& name, const Instances::fl::Namespace* ns) : Name(name), pNs(ns) {}
        Key(const Key& other) : Name(other.Name), pNs(other.pNs) {}

        struct HashFunctor
        {
            UPInt operator()(const Key& data) const { return data.Name.GetHash() ^ data.pNs->GetHash(); }
        };
    };

    typedef HashDH<Key, MappedT, typename Key::HashFunctor, Id> TContainer;
    TContainer Entries;

public:
    void Add(const ASString& name, const Instances::fl::Namespace& ns, const MappedT& val)
    {
        Entries.Add(Key(name, &ns), val);
    }
};

// src: PDB 1.10.155 (class, base, members ParentDomain and ClassTraitsSet, AddClassTrait)
class VMAppDomain : public GASRefCountBase
{
public:
    void AddClassTrait(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits* val);

    VMAppDomain* ParentDomain;
    MultinameHash<ClassTraits::Traits*, 329> ClassTraitsSet;
    unsigned char unknown040[0x18];
};

// src: PDB 1.10.155 (enumeration of the built-in strings, class, base)
enum BuiltinType
{
    AS3Builtin_empty_ = 0
};

class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
{
};

// src: PDB 1.10.155 (class, members StringManagerRef, SystemDomain and GlobalObject, the accessors, the lookups);
// the members between are gaps
class VM
{
public:
    StringManager& GetStringManager() const { return StringManagerRef; }
    Instances::fl::GlobalObjectCPP& GetGlobalObjectCPP() { return *GlobalObject.GetPtr(); }
    VMAppDomain& GetSystemAppDomain() const { return *SystemDomain.GetPtr(); }

    const ClassTraits::Traits* GetRegisteredClassTraits(const Multiname& mn, VMAppDomain& appDomain);
    const ClassTraits::Traits* Resolve2ClassTraits(const Multiname& mn, VMAppDomain& appDomain);

private:
    unsigned char unknown000[0x10];
    StringManager& StringManagerRef;
    unsigned char unknown018[0x180];
    SPtr<VMAppDomain> SystemDomain;
    unsigned char unknown1a0[0xf0];
    SPtr<Instances::fl::GlobalObjectCPP> GlobalObject;
    unsigned char unknown298[0x38];
};

// src: PC_PDB_2019 0x14207b360 (function name, parameter names)
// @f4-second-body 0x14207b360
// The class traits of a name and namespace are added to the domain's set
// written after the Scaleform GFx 4.3 source
void VMAppDomain::AddClassTrait(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits* val)
{
    ClassTraitsSet.Add(name, ns, val);
}

// The namespace object of a multiname
Instances::fl::Namespace& Multiname::GetNamespace() const
{
    return *static_cast<Instances::fl::Namespace*>(Obj.GetPtr());
}

// The class traits registered under a name: the registered ones first, else the global object's, which are then
// registered in the system domain
// src: PC_PDB_2019 0x1420cc820 (function name, parameter names)
// written after the Scaleform GFx 4.3 source
const ClassTraits::Traits* VM::Resolve2ClassTraits(const Multiname& mn, VMAppDomain& appDomain)
{
    const ClassTraits::Traits* found = GetRegisteredClassTraits(mn, appDomain);

    if (found == 0)
    {
        StringManager& strings = GetStringManager();
        ASString name = strings.CreateEmptyString();

        if (!mn.GetName().Convert2String(name))
            return found;

        ClassTraits::Traits* traits = GetGlobalObjectCPP().GetClassTraits(name, mn.GetNamespace());
        found = traits;

        if (found)
            GetSystemAppDomain().AddClassTrait(name, mn.GetNamespace(), traits);
    }

    return found;
}

}
}
}
}   // namespace f4m_1420cc820

// @f4 0x1420cc9b0
namespace f4m_1420cc9b0 {
// src: PC_PDB_2019 0x1420cc9b0
// MovieRoot::ResolveInvokeAlias: the ActionScript value registered under an ExternalInterface invoke alias, or null.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace GFx {

// src: PC_PDB_2019 (Scaleform::GFx::ASStringNode)
struct ASStringNode
{
    void ReleaseNode();

    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;    // 18
    unsigned int HashFlags;   // 1c
};

// src: PC_PDB_2019 (Scaleform::GFx::ASString)
class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    UPInt GetHash() const { return pNode->HashFlags; }
    bool operator==(const ASString& str) const { return pNode == str.pNode; }

    ASStringNode* pNode;
};

// src: PC_PDB_2019 (Scaleform::GFx::ASStringManager)
class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr);
    ASString CreateString(const char* pstr) { return ASString(CreateStringNode(pstr)); }
};

namespace AS3 {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::Value, 32 bytes)
class Value
{
public:
    unsigned long Flags;
    void* Bonus;
    char value[16];
};

// src: Scaleform SDK (HashNode<ASString, Value>, HashsetNodeEntry, HashSetBase::findIndex, Hash::Get)
struct InvokeAliasNode
{
    ASString First;
    Value Second;

    bool operator==(const ASString& key) const { return First == key; }
};

struct InvokeAliasEntry
{
    SPInt NextInChain;
    InvokeAliasNode Value;

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return Value.First.GetHash() & maskValue; }
};

struct InvokeAliasTable
{
    UPInt EntryCount;
    UPInt SizeMask;
    InvokeAliasEntry Entries[1];
};

// ASStringHash<Value>
class InvokeAliasHash
{
public:
    InvokeAliasEntry& E(UPInt index) const { return pTable->Entries[index]; }

    SPInt findIndexCore(const ASString& key, UPInt hashValue) const
    {
        UPInt index = hashValue;
        const InvokeAliasEntry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        while (1)
        {
            if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && e->Value == key)
                return index;
            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    SPInt findIndex(const ASString& key) const
    {
        if (!pTable)
            return -1;
        UPInt hashValue = key.GetHash() & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    InvokeAliasNode* GetNode(const ASString& key)
    {
        SPInt index = findIndex(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }

    Value* Get(const ASString& key)
    {
        InvokeAliasNode* p = GetNode(key);
        if (p)
            return &p->Second;
        return 0;
    }

    InvokeAliasTable* pTable;
};

// src: Scaleform SDK (AS3::StringManager: the builtin strings, then the string manager)
class StringManager
{
public:
    ASStringManager* GetStringManager() const { return pStringManager; }

    ASStringNode* Builtins[65];
    ASStringManager* pStringManager;   // 208
};

class MovieRoot
{
public:
    Value* ResolveInvokeAlias(const char* pstr);

    char unk0[0x80];
    InvokeAliasHash* pInvokeAliases;   // 80
    char unk88[0x160 - 0x88];
    StringManager BuiltinsMgr;         // 160
};

Value* MovieRoot::ResolveInvokeAlias(const char* pstr)
{
    if (pInvokeAliases)
    {
        ASString str = BuiltinsMgr.GetStringManager()->CreateString(pstr);
        return pInvokeAliases->Get(str);
    }
    return 0;
}

}
}
}
}   // namespace f4m_1420cc9b0

// @f4 0x1420ccaa0
namespace f4m_1420ccaa0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
extern "C" void* memcpy(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
enum StatBasicValues {
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup {
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode {
};
}
namespace Scaleform {
class SysAllocBase {
};
class SysAllocPaged : public SysAllocBase {
};
}
namespace Scaleform {
struct AllocInfo {
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap> {
public:
    struct HeapDesc {
    };
    struct LimitHandler {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory {
public:
    static MemoryHeap *DAT_146577eb0;
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase {
public:
    void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap(heap, sz); return p; }
    void operator delete(void *p) { Scaleform::Memory::Free(p); }
    void operator delete(void *p, Scaleform::MemoryHeap*);
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH {
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH {
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH {
};
template<class T>
class ConstructorPOD {
};
template<class T>
class ConstructorMov {
};
template<class T>
class ConstructorCPP {
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH_POD : AllocatorBaseGH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy {
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase {
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy> {
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy> {
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase {
public:
    typedef typename ArrayData::ValueType       ValueType;
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayPOD : public ArrayBase<ArrayData<T, AllocatorGH_POD<T, SID>, SizePolicy> > {
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> > {
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> > {
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T> {
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator {
public:
    typedef T                                                   ValueType;
private:
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> > {
private:
    ValueType DefaultValue;
};
}
namespace Scaleform {
class StringDataPtr {
public:
    StringDataPtr(const char* pstr);
public:
    const char* ToCStr() const  ;
    UPInt       GetSize() const ;
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry {
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase {
public:
    template<class K>
    void RemoveAlt(const K& key);
    template<class K>
    const C* GetAlt(const K& key) const {
        SPInt   index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const {
        if (pTable == 0)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }
    // src: Scaleform GFx 4.3.28 Src/Kernel/SF_Hash.h HashSetBase::findIndexCore (template member, header body)
    template<class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const {
        UPInt           index = hashValue;
        const Entry*    e     = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        while(1) {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key) {
                return index;
            }
            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;
            e = &E(index);
        }
        return -1;
    }
    const Entry& E(UPInt index) const {
        return *(((Entry*) (pTable + 1)) + index);
    }
    struct TableType {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> {
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry> {
};
template<class C, class HashF = FixedSizeHash<C>,
                  class AltHashF = HashF,
                  int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> > {
};
template<class C, class U, class HashF>
struct HashNode {
    C   First;
    U   Second;
    template<class K>
    bool operator == (const K& src) const   { return (First == src); }
    template<class K>
    static UPInt CalcHash(const K& data)   { return HashF()(data); }
    inline UPInt GetHash() const           { return HashF()(First); }
    struct NodeHashF {
        template<class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF {
        template<class K>
        UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); }
    };
};
template<class C, class HashF>
class HashsetNodeEntry {
public:
    SPInt       NextInChain;
    C           Value;
    bool    IsEmpty() const             { return NextInChain == -2;  }
    UPInt   GetCachedHash(UPInt maskValue) const  { return HashF()(Value) & maskValue; }
};
template<class C, class HashF>
class HashsetCachedNodeEntry {
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash {
public:
    Container   mHash;
public:
    void    Set(const C& key, const U& value);
    inline void     Remove(const C& key) {
        mHash.RemoveAlt(key);
    }
    bool    Get(const C& key, U* pvalue) const {
        const HashNode* p = mHash.GetAlt(key);
        if (p) {
            if (pvalue)
                *pvalue = p->Second;
            return true;
        }
        return false;
    }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry> {
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> > {
};
}
namespace Scaleform {
class RefCountImplCore {
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore {
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore {
};
class RefCountNTSImpl : public RefCountNTSImplCore {
};
class WeakPtrProxy;
class RefCountWeakSupportImpl : public RefCountNTSImpl {
protected:
    mutable WeakPtrProxy*   pWeakProxy;
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base {
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> {
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat> {
};
enum PickType { PickValue };
template <typename T>
class Pickable {
};
template<class C>
class Ptr {
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        ;
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView {
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
class   LogState;
struct ASStringNode {
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    UInt32              HashFlags;
    unsigned            Size;
    ASStringManager*   GetManager() const {
        return pManager;
    }
    void    AddRef() {
        RefCount++;
    }
    void    Release() {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder {
    ASStringNodeHolder(ASStringNode* pnode = 0): pNode(pnode) {}
    ASStringNode*  pNode;
};
class ASString;
class ASConstString : protected ASStringNodeHolder {
public:
    explicit ASConstString(ASStringNode *pnode)
    : ASStringNodeHolder(pnode) {
    }
    explicit ASConstString(const ASString& other);
public:
    const char* ToCStr() const          { return pNode->pData; }
    unsigned    GetSize() const         { return pNode->Size; }
    UInt32      GetHashFlags() const    { return pNode->HashFlags; }
    bool        IsEmpty() const         { return pNode->Size == 0; }
    bool        IsNull() const;
    ASStringNode*       GetNode() const    { return pNode; }
    ASStringManager*    GetManager() const { return pNode->GetManager(); }
    ASStringNode*   SubstringNode(int start, int end) const;
public:
    char operator [] (unsigned index) const {
        return pNode->pData[index];
    }
};
class ASString : public ASConstString {
public:
    explicit ASString(ASStringNode *pnode)
    : ASConstString(pnode) {
        pNode->AddRef();
    }
    ASString(const ASString& src)
    : ASConstString(src) {
        pNode->AddRef();
    }
    ~ASString() {
        pNode->Release();
    }
    ASString    Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
    bool        operator == (const ASString& str) const {
        return pNode == str.pNode;
    }
    inline void    AssignNode(ASStringNode *pnode) {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
};
inline
ASConstString::ASConstString(const ASString& other)
: ASStringNodeHolder(other.GetNode()) {
}
template<class C>
class ASStringNodeHashFunc {
};
typedef HashSetUncachedLH<ASStringNode*,
                           ASStringNodeHashFunc<ASStringNode*>,
                           ASStringNodeHashFunc<ASStringNode*>,
                           StatMV_ASString_Mem> ASStringNodeHash;
class ASStringManager : public RefCountBase<ASStringManager, StatMV_ASString_Mem> {
    ASStringNodeHash StringSet;
    MemoryHeap*      pHeap;
    struct StringNodePage {
    };
    struct TextPage {
        struct Entry {
        };
    };
    ASStringNode*   pFreeStringNodes;
    StringNodePage* pStringNodePages;
    TextPage::Entry* pFreeTextBuffers;
    TextPage*       pTextBufferPages;
    ASStringNode    EmptyStringNode;
    ASStringNode    NullStringNode;
public:
    ASStringNode*  CreateStringNode(const char* pstr);
    ASStringNode* GetNullStringNode() { return &NullStringNode;  }
};
inline
bool ASConstString::IsNull() const {
    return pNode == GetManager()->GetNullStringNode();
}
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT {
    ASStringNodeHolder  Builtins[Builtin_Count];
    ASStringManager*    pStringManager;
public:
    const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin_Type btype) const { return Builtins[btype]; }
    const ASString& GetBuiltin(Builtin_Type btype) const            { return (const ASString&)GetBuiltinNodeHolder(btype); }
    ASString        CreateConstString(const char *pstr) const       ;
    ASString        CreateString(const char *pstr) const            { return pStringManager->CreateString(pstr); }
    ASString        CreateString(const char *pstr, UPInt length) const  ;
};
struct ASStringHashFunctor {
    inline UPInt  operator() (const ASString& str) const {
        return str.GetHashFlags();
    }
};
template<class U, class BaseType>
class ASStringHashBase : public BaseType {
};
template <class U>
class ASStringHash : public ASStringHashBase<U, HashUncachedLH<ASString, U, ASStringHashFunctor, StatMV_ASString_Mem> > {
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType {
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_> {
};
}}}
namespace Scaleform {
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3 {
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T>
class SPtr {
public:
    friend class Value;
    typedef T       ObjType;
    typedef SPtr<T> SelfType;
public:
    SPtr(ObjType* v = 0)
        : pObject(v) {
        AddRef();
    }
    ~SPtr() {
        Release();
    }
public:
    SelfType& operator =(ObjType* p) {
        return SetPtr(p);
    }
public:
    SelfType& SetPtr(ObjType* p);
public:
    operator ObjType*() const {
        return pObject;
    }
    ObjType* GetPtr() const {
        return pObject;
    }
private:
    void AddRef() const {
        if (pObject)
            pObject->AddRef();
    }
    void Release() {
        if (pObject) {
            if ((Scaleform::UPInt)pObject & 1)
                pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
            else {
                pObject->Release();
            }
        }
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits {
    class Traits;
}
struct TypeInfo {
};
namespace Abc {
    typedef SInt32 SInd;
    class MbiInd {
    };
}
}}}
namespace Scaleform { namespace GFx {
class InteractiveObject;
class KeyboardState : public RefCountBase<KeyboardState, Stat_Default_Mem> {
public:
    class IListener {
    public:
        virtual ~IListener() ;
    };
};
}}
namespace Scaleform { namespace SIMD {
namespace SSE {
class InstructionSet {
public:
    static void Prefetch(const void * p, int offset) {
        return _mm_prefetch( (const char*)p + offset, 2 );
    }
    template<class T>
    static void PrefetchObj( const T * obj ) {
        static const int cacheLineSize = 32;
        switch((sizeof(T)-1)/cacheLineSize) {
            default:
            case 7: Prefetch(obj, 7*cacheLineSize);
            case 6: Prefetch(obj, 6*cacheLineSize);
            case 5: Prefetch(obj, 5*cacheLineSize);
            case 4: Prefetch(obj, 4*cacheLineSize);
            case 3: Prefetch(obj, 3*cacheLineSize);
            case 2: Prefetch(obj, 2*cacheLineSize);
            case 1: Prefetch(obj, 1*cacheLineSize);
            case 0: Prefetch(obj, 0*cacheLineSize);
        }
    }
};
}
typedef SSE::InstructionSet IS;
}}
namespace Scaleform { namespace GFx { namespace AS3 {
class Traits;
class GASRefCountBase;
class WeakProxy;
namespace Instances {
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl {
        class GlobalObject;
        class Namespace;
    }
}
namespace InstanceTraits {
    class Traits;
}
class CheckResult {
public:
private:
    bool Result;
};
struct ThunkInfo {
};
class Value {
public:
    typedef Double Number;
    enum KindType {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
    enum TraceNullType {NotNull, Null, NullOrNot};
public:
    inline
    Value(const Value& other)
    : Flags(other.Flags)
    , Bonus(other.Bonus)
    , value(other.value) {
        other.AddRef();
    }
    inline
    Value() : Flags(kUndefined) {
    }
    Value(const ASString& v);
    explicit Value(Object* v);
    ~Value() {
        Release();
    }
public:
    void AssignUnsafe(const Value& other);
    void Assign(const ASString& v);
public:
    Value& operator =(const ASString& v) { Assign(v); return *this; }
public:
    void SetNull();
    inline
    void SetWeakRef(bool v = true) {
        Flags = (Flags & ~weakRefMask) | (-static_cast<SInt32>(v) & weakRefMask);
    }
    void Swap(Value& other);
public:
    ASString AsString() const {
        return ASString(value);
    }
    Object* GetObjectA() const {
        return value.VS._1.VObj;
    }
public:
    static const Value& GetUndefined();
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    static bool IsString(const KindType k) { return k == kString; }
    bool IsString() const { return IsString(GetKind()); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    inline
    void AddRefString() const {
        value.VS._1.VStr->AddRef();
    }
    void AddRefObject() const;
    void AddRefClosure() const;
    void AddRefInternal() const;
    void ReleaseInternal();
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
    inline
    void AddRef() const {
        if (IsRefCounted()) {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
    inline
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
private:
    inline
    void SetKind(KindType v) {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }
private:
    union Extra {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct {
        V1U _1;
        V2U _2;
    };
    union VU {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f) {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v) {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr) {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;
bool IsQNameObject(const Value& v);
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class AbsoluteIndex {
};
}}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem> {
public:
    inline void LogError(const char* fmt, ...);
};
}
namespace Scaleform {
class AmpStats;
}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat> {
    friend class Value;
    template <typename T> friend class SPtr;
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum {
        Flag_InRootList     = 0x80000000u,
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_DeleteLast     = 0x8000000,
        Flag_HasWeakRef     = 0x4000000,
        Flag_HasFinalize    = 0x2000000,
        Flag_InList         = 0x1000000,
        Flag_DelayedRelease = 0x0800000,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    enum States {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
    void Increment() const {
        ++RefCount;
    }
    unsigned Decrement() const
    {;
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void SetState(States c) const {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
    void ReleaseInternal() const;
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC() ;
private:
    void AddRef() const {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
private:
    void Release() const;
};
template <int Stat = Stat_Default_Mem>
struct PtrReleaseProxy : public RefCountBase<PtrReleaseProxy<Stat>, Stat> {
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat> {
};
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const {
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class WeakProxy : public NewOverrideBase<Mem_Stat> {
public:
    void AddRef() const {
        ++RefCount;
    }
    void Release() const {
        if (--RefCount == 0)
            delete this;
    }
private:
    mutable int      RefCount;
};
class GASRefCountBase : public GASRefCountBaseType {
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
enum MultinameKindBits {
    MN_NS_Mask      = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime   = 0x01,
    MN_NS_Multi     = 0x02,
    MN_NameLate     = 0x04,
    MN_Attr         = 0x08
};
enum MultinameKind {
    MN_QName        = MN_NS_Qualified,
    MN_QNameA       = MN_NS_Qualified | MN_Attr,
    MN_RTQName      = MN_NS_Runtime,
    MN_RTQNameA     = MN_NS_Runtime | MN_Attr,
    MN_RTQNameL     = MN_NS_Runtime | MN_NameLate,
    MN_RTQNameLA    = MN_NS_Runtime | MN_NameLate | MN_Attr,
    MN_Multiname    = MN_NS_Multi,
    MN_MultinameA   = MN_NS_Multi | MN_Attr,
    MN_MultinameL   = MN_NS_Multi | MN_NameLate,
    MN_MultinameLA  = MN_NS_Multi | MN_NameLate | MN_Attr,
    MN_Typename     = 0x10,
    MN_Invalid      = 0x20
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3 {
    class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
    typedef ArrayLH_POD<UPInt, StatMV_VM_AbcFile_Mem>  TOpCode;
typedef const TOpCode::ValueType*   TOpCodeVTP;
}}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class SlotInfo {
public:
    enum ValTarget {
        valGet,
        valExecute,
    };
};
}}}
namespace Scaleform {
template<class T> class AutoPtr {
public:
    T& operator* ()     const ;
    T* operator->()     const { return  pObject; }
private:
    T*   pObject;
    bool Owner;
};
}
namespace Scaleform { namespace GFx { namespace AS3 {
class VMFile;
class Multiname {
public:
    Multiname(Instances::fl::Namespace& ns, const Value& name = Value::GetUndefined());
    Multiname(const VM& vm, const StringDataPtr& qname);
public:
    Abc::MultinameKind GetKind() const {
        return Kind;
    }
    void SetAttr(bool flag = true) {
        Kind = static_cast<Abc::MultinameKind>((Kind & ~Abc::MN_Attr) | (-static_cast<int>(flag) & Abc::MN_Attr));
    }
protected:
    void SetRTNameUnsafe(const Value& nameVal);
private:
    void SetFromQName(const Value& nameVal);
    void PostProcessName(const bool fromQName);
private:
    void setKind(Abc::MultinameKind kind) {
        Kind = kind;
    }
private:
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};
class PropRef {
public:
    bool IsFound() const;
    CheckResult GetSlotValueUnsafe(VM& vm, Value& value, SlotInfo::ValTarget vtt = SlotInfo::valGet) const;
};
enum BuiltinTraitsType {
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_SimpleButton,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_DisplayObject_End, Traits_ByteArray, Traits_Vector_int, Traits_Vector_uint, Traits_Vector_double, Traits_Vector_String
};
class Object : public GASRefCountBase {
public:
    struct DynAttrsKey {
        struct HashFunctor {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
public:
    Traits& GetTraits() {
        return *pTraits;
    }
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem> {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
inline
void Value::AddRefObject() const {
    if (value.VS._1.VObj)
        value.VS._1.VObj->AddRef();
}
inline
void Value::AddRefClosure() const {
    if (value.VS._2.VObj)
        value.VS._2.VObj->AddRef();
}
void FindGOProperty(PropRef& result, VM& vm, const TGlobalObjects& go, const Multiname& mn, const ClassTraits::Traits* ctr);
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class ASStringNodePtrHashFunc {
};
class Slots {
public:
    typedef SlotInfo ValueType;
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
class Traits : public GASRefCountBase, public Slots {
public:
    BuiltinTraitsType GetTraitsType() const { return TraitsType; }
public:
    bool IsInstanceTraits() const { return (Flags & IsClassMask) == 0; }
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    enum {
        ArrayLikeOffset = 0,
        ObjectTypeOffset = 1,
        IsInterfaceOffset = 2,
        HasTailOffset = 3,
        IsAbcObjectOffset = 4,
        IsClassOffset = 5,
        IsFinalOffset = 6,
        TmpBitOffset = 7,
    };
    enum {
        ArrayLikeMask = 1 << ArrayLikeOffset,
        ObjectTypeMask = 1 << ObjectTypeOffset,
        IsInterfaceMask = 1 << IsInterfaceOffset,
        HasTailMask = 1 << HasTailOffset,
        IsAbcObjectMask = 1 << IsAbcObjectOffset,
        IsClassMask = 1 << IsClassOffset,
        IsFinalMask = 1 << IsFinalOffset,
        TmpBitMask = 1 << TmpBitOffset,
    };
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
};
namespace ClassTraits {
    class Traits : public AS3::Traits {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
extern const char* NS_AS3;
namespace InstanceTraits {
    class Traits : public AS3::Traits {
    };
    class CTraits : public Traits {
    };
}
class Instance : public AS3::Object {
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace fl {
    extern const TypeInfo ObjectTI;
}
namespace Instances { namespace fl {
    class Object : public Instance {
    };
}}
namespace InstanceTraits { namespace fl {
    class Object : public CTraits {
    };
}}
namespace ClassTraits { namespace fl {
    class Object : public Traits {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace fl {
    extern const TypeInfo StringTI;
}
namespace Instances { namespace fl {
    class Namespace : public GASRefCountBase {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class FlashUI {
public:
    enum StateType {sError, sBreakpoint, sPreStep, sStep};
public:
    virtual ~FlashUI() ;
protected:
    StateType State;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class VSBase {
public:
    typedef Value ValueType;
protected:
    ValueType*  pCurrent;
    ValueType*  pStack;
};
class ValueStack : public VSBase {
public:
    struct Page {
    };
private:
    Page*   pCurrentPage;
    Page*   pReserved;
};
class VRFBase {
public:
    typedef Value ValueType;
protected:
    UInt16      ReservedNum;
    ValueType*  pRF;
};
class ValueRegisterFile : public VRFBase {
public:
    struct Page {
    };
private:
    UInt16      MaxAllocatedPageSize;
    Page*       pCurrentPage;
    Page*       pReserved;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem> {
private:
    bool                        DiscardResult;
    UPInt                       ScopeStackBaseInd;
    mutable Abc::TOpCodeVTP     CP;
    RegistersType*              pRegisterFile;
    MemoryHeap*                 pHeap;
    VMAbcFile*                  pFile;
    Abc::MbiInd                 MBIIndex;
    const ScopeStackType*       pSavedScope;
    const Traits*               OriginationTraits;
    ScopeStackType*             pScopeStack;
    Value*                      PrevInitialStackPos;
    SPtr<Instances::fl::Namespace>  DefXMLNamespace;
    Value*                          PrevFirstStackPos;
    Value                           Invoker;
};
class XMLSupport : public GASRefCountBase {
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem> {
public:
    virtual ~VM();
public:
    const ClassTraits::Traits* GetRegisteredClassTraits(const Multiname& mn, VMAppDomain& appDomain);
public:
    typedef ValueStack OpStackType;
    typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType;
public:
    const TGlobalObjects& GetGlobalObjects() const;
public:
    void OutputAndIgnoreException();
public:
    Instances::fl::Namespace& GetPublicNamespace() const {
        return *PublicNamespace;
    }
private:
    class GCGuard {
    };
private:
    bool                LoadingAbcFile;
    AS3::StringManager& StringManagerRef;
    GCGuard             GC;
    FlashUI&            UI;
    int                 InInitializer;
    MemoryHeap* const   MHeap;
    SPtr<XMLSupport>    XMLSupport_;
    OpStackType         OpStack;
    RegistersType       RegisterFile;
    ScopeStackType      ScopeStack;
    bool                HandleException;
    Value               ExceptionObj;
    TGlobalObjects      GlobalObjects;
    CallStackType       CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace>          PublicNamespace;
};
}}}
namespace Scaleform { namespace GFx {
class FileTypeConstants {
};
}}
namespace Scaleform {
namespace GFx {
struct  TagInfo;
class   ASMovieRootBase;
class State :  public RefCountBase<State, Stat_Default_Mem> {
};
class ASSupport : public State {
};
class StateBag : public FileTypeConstants {
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase {
public:
    virtual ~LogBase();
};
}}
namespace Scaleform {
namespace GFx {
class MemoryContext : public RefCountBase<MemoryContext, Stat_Default_Mem> {
};
class Value : public ListNode<Value> {
    friend class MovieImpl;
protected:
    class ObjectInterface : public NewOverrideBase<StatMV_Other_Mem> {
    };
};
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag {
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
    enum SetVarType {
        SV_Normal,
        SV_Sticky,
        SV_Permanent
    };
};
}}
namespace Scaleform {
namespace GFx {
class LoadQueueEntry;
class DisplayObjContainer;
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem> {
protected:
    MovieImpl*          pMovieImpl;
    Ptr<ASSupport>      pASSupport;
    UByte               AVMVersion;
public:
    virtual bool        CheckAvm() =0;
};
}}
namespace Scaleform {
namespace GFx {
class AvmInteractiveObjBase;
class CharacterHandle;
class DisplayObject;
class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase*    ToAvmInteractiveObjBase() =0;
};
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase> {
public:
    bool                        IsDisplayObjContainer() const;
    DisplayObjContainer*        CharToDisplayObjContainer();
    AvmDisplayObjBase*          GetAvmObjImpl();
protected:
    ASMovieRootBase*        pASRoot;
    UInt32                  Id;
    int                     Depth;
    unsigned                CreateFrame;
    InteractiveObject*      pParent;
    float                   LastHitTestX;
    float                   LastHitTestY;
    void*                   pRenNode;
    void*                   pGeomData;
    void*                   pPerspectiveData;
    void*                   pIndXFormData;
    UInt16                  ClipDepth;
    UInt16                  Flags;
    UInt8                   BlendMode;
    UInt8                   AvmObjOffset;
};
inline
AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl() {
    return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<UInt32*>(this) + AvmObjOffset);
}
class CharacterHandle {
    int                         RefCount;
    DisplayObject*              pCharacter;
    ASString                    Name;
    ASString                    NamePath;
public:
    const ASString&             GetNamePath() const     { return NamePath; }
};
class DisplayObject : public DisplayObjectBase {
protected:
    CharacterHandle*            CreateCharacterHandle() const;
public:
    inline CharacterHandle* GetCharacterHandle() const {
        if (!pNameHandle)
            return CreateCharacterHandle();
        return pNameHandle;
    }
protected:
    mutable Ptr<CharacterHandle>    pNameHandle;
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject {
};
class AvmInteractiveObjBase : public AvmDisplayObjBase {
};
}}
namespace Scaleform { namespace GFx {
class DisplayList : public NewOverrideBase<StatMV_MovieClip_Mem> {
public:
    DisplayObject*  GetDisplayObjectByName(const ASString& name, bool caseSensitive = true) const;
};
}}
namespace Scaleform { namespace GFx {
class AvmDisplayObjContainerBase : public AvmInteractiveObjBase {
};
class DisplayObjContainer : public InteractiveObject {
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl_events {
    class EventDispatcher : public Instances::fl::Object {
    };
}}
namespace InstanceTraits { namespace fl_events {
    class EventDispatcher : public fl::Object {
    };
}}
namespace ClassTraits { namespace fl_events {
    class EventDispatcher : public fl::Object {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl_display {
    class DisplayObject : public Instances::fl_events::EventDispatcher {
    public:
        Ptr<GFx::DisplayObject> pDispObj;
    };
}}
inline bool AreDisplayObjectContainerTraits(AS3::Object* obj);
}}}
namespace Scaleform {
namespace GFx {
namespace AS3 {
class AvmDisplayObj :
    public NewOverrideBase<StatMV_ActionScript_Mem>,
    public AvmDisplayObjBase {
private:
    SPtr<Instances::fl_display::DisplayObject>  pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject*       pAS3RawPtr;
protected:
    DisplayObject*                  pDispObj;
    const char*                     pClassName;
    VMAppDomain*                    AppDomain;
    UByte                           Flags;
public:
    inline Instances::fl_display::DisplayObject* GetAS3Obj() const;
    VMAppDomain&                            GetAppDomain() const ;
};
}}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie {
public:
    struct StickyVarNode : public NewOverrideBase<StatMV_ActionScript_Mem> {
        ASString            Name;
        StickyVarNode*      pNext;
        bool                Permanent;
        StickyVarNode(const ASString& name, bool permanent)
            : Name(name), pNext(0), Permanent(permanent) { }
        virtual ~StickyVarNode() ;
    };
    MemoryHeap*             GetMovieHeap() const { return pHeap; }
    LoadQueueEntry*     pLoadQueueHead;
    UInt32              LastLoadQueueEntryCnt;
    void                AddStickyVariableNode(const ASString& path, StickyVarNode* pnode);
    Ptr<AmpStats> AdvanceStats;
public:
    Value::ObjectInterface*     pObjectInterface;
    MemoryHeap*                 pHeap;
    UByte                       StateBeforeStickyVariables[0x28f8 - 0x48];
    ASStringHash<StickyVarNode*>    StickyVariables;
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl_display {
    class InteractiveObject : public Instances::fl_display::DisplayObject {
    };
}}
}}}
namespace Scaleform {
namespace GFx {
namespace AS3 {
class AvmInteractiveObj :
    public AvmDisplayObj,
    public AvmInteractiveObjBase {
};
}}}
namespace Scaleform {
namespace GFx {
namespace AS3 {
class AvmDisplayObjContainer :
    public AvmInteractiveObj,
    public AvmDisplayObjContainerBase {
public:
    DisplayList&                        GetDisplayList();
    SPtr<Instances::fl_display::DisplayObject> GetAS3ChildByName(const ASString& name);
};
inline AvmDisplayObjContainer* ToAvmDisplayObjContainer(DisplayObjContainer* po);
}}}
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Stage : public DisplayObjContainer {
};
}}}
namespace Scaleform {
namespace GFx {
namespace AS3 {
class MemoryContextImpl : public MemoryContext {
};
class ASVM : public VM {
};
class EventChains {
};
class MovieRoot :   public ASMovieRootBase,
                    public FlashUI,
                    public KeyboardState::IListener {
protected:
    struct MemContextPtr : public Ptr<MemoryContextImpl> {
    };
    MemContextPtr       MemContext;
    AutoPtr<ASVM>       pAVM;
public:
    enum ActionLevel {
        AL_Highest      = 0,
        AL_High,
        AL_EnterFrame,
        AL_Frame,
        AL_ControllerEvents,
        AL_Render,
        AL_Count_,
        AL_Lowest      = AL_Count_ - 1,
        AL_Manual = AL_Count_,
        AL_Total
    };
    Value                   ExternalIntfRetVal;
protected:
    unsigned                NumAdvancesSinceCollection;
    ASStringHash<Value>*    pInvokeAliases;
public:
    struct ActionEntry : public NewOverrideBase<StatMV_ActionScript_Mem> {
    };
protected:
    struct ActionQueueEntry {
        ActionEntry*    pActionRoot;
        ActionEntry*    pInsertEntry;
        ActionEntry*    pLastEntry;
    };
    struct ActionQueueType {
        ActionQueueEntry    Entries[AL_Total];
        int                 ModId;
        ActionEntry*        pFreeEntry;
        unsigned            FreeEntriesCount;
        MemoryHeap*         pHeap;
    };
    ActionQueueType                 ActionQueue;
    EventChains                     mEventChains;
    Ptr<Stage>                      pStage;
    StringManager                   BuiltinsMgr;
    struct StickyVarNode : public GFx::MovieImpl::StickyVarNode {
        Value mValue;
        StickyVarNode(const ASString& name, const Value& value, bool permanent)
            : GFx::MovieImpl::StickyVarNode(name, permanent), mValue(value) { }
    };
public:
    inline MemoryHeap*       GetMovieHeap() const { return pMovieImpl->GetMovieHeap(); }
    inline AS3::StringManager* GetStringManager() { return &BuiltinsMgr; }
    inline Log*              GetLog() const ;
    const StringManager&        GetBuiltinsMgr() const { return BuiltinsMgr; }
    void                GFxValue2ASValue(const GFx::Value& gfxVal, Value* pdestVal);
    virtual bool        SetVariable(const char* ppathToVar, const GFx::Value& value,
                                    Movie::SetVarType setType = Movie::SV_Sticky);
    AvmDisplayObjContainer* GetAvmMainMovie() const;
    virtual void        ResolveStickyVariables(InteractiveObject *pch);
protected:
    void                AddStickyVariable(const ASString& path, const ASString& name,
                                          const Value &val, Movie::SetVarType setType);
    bool                ExtractPathAndName(const char* fullPath, ASString* ppath,
                                           ASString* pname);
    bool                GetASVariableAtPath(Value* pval, const char* ppathToVar) const;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl_display {
    class DisplayObjectContainer : public Instances::fl_display::InteractiveObject {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace fl {
    extern const TypeInfo BooleanTI;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
inline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const {
    union {
        UPInt v;
        Instances::fl_display::DisplayObject* p;
    } u;
    u.p = (pAS3RawPtr)?pAS3RawPtr:pAS3CollectiblePtr.GetPtr();
    if (u.v & 1)
        u.v -= 1;
    return u.p;
}
inline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* po) {
    if (!po)
        return 0;
    return static_cast<AvmInteractiveObj*>(po->GetAvmObjImpl()->ToAvmInteractiveObjBase());
}
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_MovieRoot.cpp MovieRoot::ResolveStickyVariables
void    MovieRoot::ResolveStickyVariables(InteractiveObject *pch) {
    const ASString &path  = pch->GetCharacterHandle()->GetNamePath();
    MovieImpl::StickyVarNode* _pnode = 0;
    StickyVarNode*   p, *pnext, *pnode;
    Object* pobj = ToAvmInteractiveObj(pch)->GetAS3Obj();
    if (pobj != 0 && pMovieImpl->StickyVariables.Get(path, &_pnode)) {
        pnode = static_cast<StickyVarNode*>(_pnode);
        StickyVarNode*  ppermanent = 0;
        StickyVarNode*  ppermanentTail = 0;
        p = pnode;
        while (p) {
            Multiname propname(pAVM->GetPublicNamespace(), Value(p->Name));
            pobj->SetProperty(propname, p->mValue);
            pnext = static_cast<StickyVarNode*>(p->pNext);
            if (p->Permanent) {
                if (!ppermanent) {
                    ppermanent = p;
                }
                else {
                    ppermanentTail->pNext = p;
                }
                ppermanentTail = p;
                p->pNext = 0;
            }
            else {
                delete p;
            }
            p = pnext;
        }
        if (ppermanent) {
            if (ppermanent != pnode)
                pMovieImpl->StickyVariables.Set(path, ppermanent);
        }
        else {
            pMovieImpl->StickyVariables.Remove(path);
        }
    }
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
    class QName : public Instances::fl::Object {
    public:
        const ASString& GetLocalName() const {
            return LocalName;
        }
    public:
        ASString        LocalName;
        SPtr<Namespace> Ns;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
void Value::AddRefInternal() const {
    KindType k = GetKind();
    switch(k) {
    case kString:
        ((void)0);
        AddRefString();
        break;
    case kClass:
    case kFunction:
    case kThunkFunction:
    case kObject:
    case kNamespace:
        AddRefObject();
        break;
    case kThunkClosure:
    case kVTableIndClosure:
        AddRefClosure();
        break;
    default:
        break;
    }
}
void Value::AddRefWeakRef() const {
    Bonus.pWeakProxy->AddRef();
}
void Value::ReleaseWeakRef() {
    Bonus.pWeakProxy->Release();
    Bonus.pWeakProxy = 0;
    value.VS._1.VObj = 0;
    value.VS._2.VObj = 0;
    SetWeakRef(false);
    SetKind(kUndefined);
}
void Value::ReleaseInternal() {
    const Value::KindType kind = GetKind();
    switch(kind) {
    case kString:
        ((void)0);
        value.VS._1.VStr->Release();
        break;
    case kNamespace: {
            Instances::fl::Namespace* ns = value.VS._1.VNs;
            if ((UPInt)ns & 1)
                value.VS._1.VNs = (Instances::fl::Namespace*)((UPInt)ns - 1);
            else if (ns)
                ns->Release();
        }
        break;
    case kClass:
    case kFunction:
    case kThunkFunction:
    case kObject: {
            Object* obj = value.VS._1.VObj;
            if ((UPInt)obj & 1)
                value.VS._1.VObj = (Object*)((UPInt)obj - 1);
            else if (obj)
                obj->Release();
        }
        break;
    case kThunkClosure:
    case kVTableIndClosure: {
            Object* obj = value.VS._2.VObj;
            if ((UPInt)obj & 1)
                value.VS._2.VObj = (Object*)((UPInt)obj - 1);
            else if (obj)
                obj->Release();
        }
        break;
    default:
        ((void)0);
        break;
    }
}
Multiname::Multiname(Instances::fl::Namespace& ns, const Value& name)
: Kind(Abc::MN_QName)
, Obj(&ns) {
    SetRTNameUnsafe(name);
}
void Multiname::SetFromQName(const Value& nameVal) {
    Instances::fl::QName* qn = static_cast<Instances::fl::QName*>(nameVal.GetObjectA());
    Name = qn->GetLocalName();
    PostProcessName(true);
    Obj = qn->Ns;
    setKind((Abc::MultinameKind)(GetKind() & ~Abc::MN_NameLate & ~Abc::MN_NS_Multi));
}
void Multiname::SetRTNameUnsafe(const Value& nameVal) {
    if (IsQNameObject(nameVal))
        SetFromQName(nameVal);
    else {
        Name.AssignUnsafe(nameVal);
        PostProcessName(false);
    }
}
void Multiname::PostProcessName(const bool fromQName) {
    if (Name.IsString() && !fromQName) {
        const ASString name = Name.AsString();
        if (!name.IsEmpty() && name[0] == '@') {
            SetAttr();
            Name = name.Substring(1, name.GetSize());
        }
    }
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace fl {
    extern const TypeInfo int_TI;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <typename T, size_t N, typename R>
struct ThunkFunc0 {
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
typedef ThunkFunc0<Class, 1369, Value> TFunc_prototypeGet;
typedef ThunkFunc0<Class, 1370, SInt32> TFunc_lengthGet;
typedef ThunkFunc0<Class, 1371, ASString> TFunc_toString;
namespace ClassTraits {
    static const TypeInfo* tit[6] = {
        &AS3::fl::BooleanTI, &AS3::fl::ObjectTI,
        &AS3::fl::BooleanTI, &AS3::fl::StringTI,
        &AS3::fl::BooleanTI, &AS3::fl::StringTI,
    };
    static const TypeInfo* ft[3] = {
        &AS3::fl::ObjectTI,
        &AS3::fl::int_TI,
        &AS3::fl::StringTI,
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
Value::Value(const ASString& v)
: Flags(kString)
, value(v.GetNode()) {
    if (v.IsNull()) {
        value = (ASStringNode*)0;
        SetKind(kObject);
    }
    else
        AddRefString();
}
void Value::AssignUnsafe(const Value& other) {
    if (&other != this) {
        SIMD::IS::PrefetchObj(&other);
        memcpy(this, &other, sizeof(Value));
        AddRef();
    }
}
void Value::Assign(const ASString& v) {
    Release();
    if (v.IsNull()) {
        value = (ASStringNode*)0;
        SetKind(kObject);
    }
    else {
        SetKind(kString);
        value = v.GetNode();
        AddRefString();
    }
}
void Value::Swap(Value& other) {
    const UInt32 tmpFlags = other.Flags;
    const Extra tmpBonus = other.Bonus;
    const VU tmpValue = other.value;
    other.Flags = Flags;
    other.Bonus = Bonus;
    other.value = value;
    Flags = tmpFlags;
    Bonus = tmpBonus;
    value = tmpValue;
}
bool IsQNameObject(const Value& v) {
    bool result = false;
    if (v.IsObject() && v.GetObjectA()) {
        Traits& tr = v.GetObjectA()->GetTraits();
        if (tr.GetTraitsType() == Traits_QName && tr.IsInstanceTraits())
            result = true;
    }
    return result;
}
}}}
}   // namespace f4m_1420ccaa0
