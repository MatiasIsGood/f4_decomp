// src/f4staging/f4blk_142090000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142099590
namespace f4m_142099590 {
void FUN_142097b20();

void FUN_142099590(void)
{
    FUN_142097b20();
    return;
}
}   // namespace f4m_142099590

// @f4 0x1420995a0
namespace f4m_1420995a0 {
void FUN_142098020(void* a, void* b, void* c, void* d, uint32_t e, void* f, uint8_t g);

void FUN_1420995a0(void* a, void* b, void* c, void* d, uint32_t e, void* f)
{
    FUN_142098020(a, b, c, d, e, f, 0);
}
}   // namespace f4m_1420995a0

// @f4 0x142099990
namespace f4m_142099990 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

void FUN_142098020(void*, void*, void*, void*, int, void*, unsigned char);
void FUN_1420bcdf0(void*);

void FUN_142099990(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, int apArg5, void* apArg6)
{
    FUN_142098020(apArg1, apArg2, apArg3, apArg4, apArg5, apArg6, 0);
    if (apArg1->ma8 != 0)
    {
        FUN_1420bcdf0(apArg1);
        return;
    }
}
}   // namespace f4m_142099990

// @f4 0x142099c50
namespace f4m_142099c50 {
void FUN_142099af0();

void FUN_142099c50(void)
{
    FUN_142099af0();
    return;
}
}   // namespace f4m_142099c50

// @f4 0x142099c70
namespace f4m_142099c70 {
// Empty stub: returns immediately without touching any state.
void FUN_142099c70() {
}
}   // namespace f4m_142099c70

// @f4 0x142099c80
namespace f4m_142099c80 {
void FUN_1420d9e00();

void FUN_142099c80(void)
{
    FUN_1420d9e00();
    return;
}
}   // namespace f4m_142099c80

// @f4 0x142099c90
namespace f4m_142099c90 {
// src: PC_PDB_2019 0x142099c90
// Scaleform Hash<ASStringNode*, SInt64, AS3::ASStringNodeHashFunc>::Find: looks the string node up by its cached
// hash and returns an iterator to its entry, or an empty iterator when the table is empty or the node is absent.

namespace Scaleform
{
namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

namespace AS3
{
class ASStringNodeHashFunc
{
public:
    unsigned __int64 operator()(ASStringNode* const& node) const { return node->HashFlags; }
};
}
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    __int64 NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    struct Iterator
    {
        Iterator(HashSetBase* phash, __int64 index) : pHash(phash), Index(index) {}

        HashSetBase* pHash;
        __int64 Index;
    };

    template <class K>
    Iterator FindAlt(const K& key)
    {
        __int64 index = findIndexAlt(key);
        if (index >= 0)
            return Iterator(this, index);
        return Iterator(0, 0);
    }

private:
    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    typedef typename Container::Iterator Iterator;

    Iterator Find(const C& key);

    Container mHash;
};

typedef GFx::ASStringNode* NodeKey;
typedef HashNode<NodeKey, __int64, GFx::AS3::ASStringNodeHashFunc> NodeNode;
typedef HashsetNodeEntry<NodeNode, NodeNode::NodeHashF> NodeEntry;
typedef AllocatorLH<NodeKey, 333> NodeAllocator;
typedef HashSet<NodeNode, NodeNode::NodeHashF, NodeNode::NodeAltHashF, NodeAllocator, NodeEntry> NodeSet;

template <>
Hash<NodeKey, __int64, GFx::AS3::ASStringNodeHashFunc, NodeAllocator, NodeNode, NodeEntry, NodeSet>::Iterator Hash<
    NodeKey, __int64, GFx::AS3::ASStringNodeHashFunc, NodeAllocator, NodeNode, NodeEntry, NodeSet>::Find(const NodeKey& key)
{
    return mHash.FindAlt(key);
}
}
}   // namespace f4m_142099c90

// @f4 0x142099d00
namespace f4m_142099d00 {
// src: PC_PDB_2019 0x142099d00 (Scaleform::Hash<Ptr<GFx::ASStringNode>, unsigned long, AS3::ASStringNodePtrHashFunc, ...>::Find,
// Scaleform/GFx/AS3/AS3_All.cpp); body follows the Scaleform SF_Hash.h templates.

namespace Scaleform
{
	typedef __int64 SPInt;
	typedef unsigned __int64 UPInt;

	// src: Scaleform (Kernel/SF_RefCount.h)
	template <class C>
	class Ptr
	{
	public:
		C* operator->() const { return pObject; }

		C* pObject;
	};

	// src: Scaleform (Kernel/SF_Allocator.h)
	template <class T, int SID>
	struct AllocatorLH
	{
	};

	namespace GFx
	{
		// src: Scaleform (GFx/GFx_ASString.h)
		struct ASStringNode
		{
			const char* pData;          // 00
			void* pManager;             // 08
			ASStringNode* pNextAlloc;   // 10
			unsigned RefCount;          // 18
			unsigned HashFlags;         // 1c
		};

		namespace AS3
		{
			// src: Scaleform (GFx/AS3)
			class ASStringNodePtrHashFunc
			{
			public:
				UPInt operator()(const Ptr<ASStringNode>& key) const { return key->HashFlags; }
			};
		}
	}

	// src: Scaleform (Kernel/SF_Hash.h)
	template <class C, class U, class HashF>
	struct HashNode
	{
		struct NodeHashF
		{
			UPInt operator()(const HashNode& data) const { return HashF()(data.First); }
		};

		struct NodeAltHashF
		{
			template <class K>
			UPInt operator()(const K& data) const { return HashF()(data); }
		};

		C First;
		U Second;
	};

	template <class C, class HashF>
	class HashsetNodeEntry
	{
	public:
		SPInt NextInChain;
		C Value;
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry>
	class HashSetBase
	{
	public:
		struct TableType
		{
			UPInt EntryCount;
			UPInt SizeMask;
		};

		struct Iterator
		{
			Iterator(const HashSetBase* h, SPInt i) : pHash(h), Index(i) {}

			const HashSetBase* pHash;
			SPInt Index;
		};

		template <class K>
		SPInt findIndex(const K& key) const
		{
			if (pTable == 0)
				return -1;
			UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
			return findIndexCore(key, hashValue);
		}

	private:
		template <class K>
		SPInt findIndexCore(const K& key, UPInt hashValue) const;

		TableType* pTable;
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry>
	class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
	{
	};

	template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
	class Hash
	{
	public:
		typedef typename Container::Iterator Iterator;

		Iterator Find(const C& key)
		{
			SPInt index = mHash.findIndex(key);
			if (index >= 0)
				return Iterator(&mHash, index);
			return Iterator(0, 0);
		}

		Container mHash;
	};

	typedef Ptr<GFx::ASStringNode> ASStringNodePtr;
	typedef HashNode<ASStringNodePtr, unsigned long, GFx::AS3::ASStringNodePtrHashFunc> ASStringNodeHashNode;
	typedef HashsetNodeEntry<ASStringNodeHashNode, ASStringNodeHashNode::NodeHashF> ASStringNodeHashEntry;
	typedef AllocatorLH<ASStringNodePtr, 333> ASStringNodeAllocator;

	typedef Hash<ASStringNodePtr, unsigned long, GFx::AS3::ASStringNodePtrHashFunc, ASStringNodeAllocator, ASStringNodeHashNode, ASStringNodeHashEntry,
		HashSet<ASStringNodeHashNode, ASStringNodeHashNode::NodeHashF, ASStringNodeHashNode::NodeAltHashF, ASStringNodeAllocator, ASStringNodeHashEntry> > ASStringNodeHash;

	template ASStringNodeHash::Iterator ASStringNodeHash::Find(const ASStringNodePtr& key);
}
}   // namespace f4m_142099d00

// @f4 0x142099db0
namespace f4m_142099db0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    char pad00[0x1c];
    unsigned int HashFlags; // +0x1c
};

class ASString {
public:
    ASStringNode* pNode;
};

namespace AS3 {

class AbsoluteIndex {
public:
    __int64 Index;
    AbsoluteIndex(__int64 i) : Index(i) {}
};

class SlotInfo;

class SlotContainerType {
public:
    struct Entry {
        __int64 NextInChain; // +0x00
        ASStringNode* Key;   // +0x08
        __int64 Value;       // +0x10
    }; // size 0x18

    struct Table {
        unsigned __int64 EntryCount; // +0x00
        unsigned __int64 SizeMask;   // +0x08
        Entry Entries[1];            // +0x10
    };

    struct HashSet {
        Table* pTable;

        __int64 FindIndex(ASStringNode* key) const {
            if (!pTable) {
                return -1;
            }
            unsigned __int64 mask = pTable->SizeMask;
            unsigned __int64 idx = key->HashFlags & mask;
            __int64 cur = static_cast<__int64>(idx);
            Entry* e = &pTable->Entries[idx];
            if (e->NextInChain == -2) {
                return -1;
            }
            if ((e->Key->HashFlags & mask) != idx) {
                return -1;
            }
            for (;;) {
                if ((e->Key->HashFlags & mask) == idx && e->Key == key) {
                    return cur;
                }
                cur = e->NextInChain;
                if (cur == -1) {
                    return -1;
                }
                e = &pTable->Entries[cur];
            }
        }
    };

    struct ConstIterator {
        const HashSet* pHash;
        __int64 Index;

        bool IsEnd() const {
            return Index < 0 || !pHash || !pHash->pTable || Index > static_cast<__int64>(pHash->pTable->SizeMask);
        }
    };

    char pad00[0x20];
    HashSet Set; // +0x20

    AbsoluteIndex Add(const ASString& name, const SlotInfo& val);

    AbsoluteIndex FindOrAdd_142099db0(const ASString& name, const SlotInfo& val);
};

AbsoluteIndex SlotContainerType::FindOrAdd_142099db0(const ASString& name, const SlotInfo& val) {
    AbsoluteIndex res(-1);
    ConstIterator it;
    it.pHash = 0;
    it.Index = -1;
    Table* tbl = Set.pTable;
    ASStringNode* key = name.pNode;
    if (tbl) {
        unsigned __int64 mask = tbl->SizeMask;
        unsigned __int64 bucket = key->HashFlags & mask;
        __int64 cur = static_cast<__int64>(bucket);
        Entry* e = &tbl->Entries[bucket];
        if (e->NextInChain != -2 && (e->Key->HashFlags & mask) == bucket) {
            for (;;) {
                if ((e->Key->HashFlags & mask) == bucket && e->Key == key) {
                    it.pHash = &Set;
                    it.Index = cur;
                    break;
                }
                cur = e->NextInChain;
                if (cur == -1) {
                    break;
                }
                e = &tbl->Entries[cur];
            }
        }
    }
    if (!it.IsEnd()) {
        res = AbsoluteIndex(it.pHash->pTable->Entries[it.Index].Value);
    } else {
        res = Add(name, val);
    }
    return res;
}

}
}
}
}   // namespace f4m_142099db0

// @f4 0x142099ea0
namespace f4m_142099ea0 {
extern uint64_t FUN_14207a930(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_14209c580(uint64_t, uint64_t, uint64_t, uint64_t);

int64_t FUN_142099ea0(int64_t *argument1,uint64_t argument2,int64_t argument3,uint32_t *argument4)
{
  int64_t value1;
  int64_t *value2;
  uint64_t *value3;
  uint8_t buffer8 [8];

  value2 = (int64_t *)FUN_14209c580((uint64_t)(argument1), (uint64_t)(buffer8), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument3 + 8)));
  value1 = *value2;
  *(int64_t *)argument4 = value1;
  if (value1 < 0) {
    value3 = (uint64_t *)FUN_14207a930((uint64_t)(argument1), (uint64_t)(buffer8), (uint64_t)(argument2), (uint64_t)(argument3));
    *(uint64_t *)argument4 = *value3;
  }
  return argument1[2] + 0x10 + ((uint64_t)*argument4 - *argument1) * 0x38;
}
}   // namespace f4m_142099ea0

// @f4 0x142099f20
namespace f4m_142099f20 {
namespace Scaleform {
namespace GFx {
struct ASStringNode {
    char nodeState[24];
    unsigned RefCount, HashFlags;
    void ReleaseNode() throw();
};
class ASString {
  public:
    ASStringNode *pNode;
    ASString(ASStringNode *node) : pNode(node) { ++node->RefCount; }
    ASString(const ASString &other) : pNode(other.pNode) { ++pNode->RefCount; }
    ~ASString() throw() {
        ASStringNode *node = pNode;
        if (!--node->RefCount)
            node->ReleaseNode();
    }
};
namespace AS3 {
class VM;
namespace ClassTraits {
class Traits;
}
namespace Instances {
namespace fl {
class Namespace {
  public:
    char objectState[32];
    unsigned RefCount;
    __int64 Kind : 4;
    void *owner;
    ASString Uri;
};
class GlobalObjectCPP {
  public:
    ClassTraits::Traits *GetClassTraits(const ASString &, const Namespace &) throw();
};
}
}
using Instances::fl::Namespace;
struct NamespaceArray {
    Namespace **Data;
    unsigned __int64 Size;
};
struct NamespaceSet {
    char objectState[40];
    NamespaceArray Namespaces;
};
class Multiname {
  public:
    enum MultinameKind { QName = 0, QNameA = 1, MultinameSet = 2, MultinameSetA = 3 };
    MultinameKind Kind;
    union {
        Namespace *Ns;
        NamespaceSet *Set;
    } Obj;
    struct {
        unsigned Flags;
        unsigned BonusFlags;
        void *Extra;
        ASStringNode *String;
    } Name;
    bool IsQName() const {
        switch (Kind & 3) {
        case QName:
        case QNameA:
            return true;
        default:
            return false;
        }
    }
};
struct MultinameKey;
struct NodeRef;
struct HashTable {
    void *table;
    void *heap;
    void AddKey(const MultinameKey &, ClassTraits::Traits *const &);
    void AddNode(const MultinameKey *, ClassTraits::Traits *const *, unsigned __int64);
};
struct MultinameCache {
    HashTable Map;
    void Add(const ASString &, const Namespace &, ClassTraits::Traits *const &);
};
class VMAppDomain {
  public:
    char gcBase[40];
    VMAppDomain *ParentDomain;
    MultinameCache ClassTraitsSet;
    ClassTraits::Traits **GetClassTrait(const ASString &, const Namespace &) throw();
};
class VM {
  public:
    char executionState[408];
    VMAppDomain *SystemDomain;
    char builtins[240];
    Instances::fl::GlobalObjectCPP *GlobalObject;
    __forceinline const ClassTraits::Traits *Resolve2ClassTraits(const ASString &, const Namespace &,
                                                                 VMAppDomain &);
    const ClassTraits::Traits *Resolve2ClassTraits(const Multiname &, VMAppDomain &);
    __forceinline void RegisterClassTraits(const ASString &, const Namespace &, ClassTraits::Traits &,
                                           VMAppDomain &);
    __forceinline ClassTraits::Traits *GetClassTraits(const ASString &, const Namespace &,
                                                      VMAppDomain &);
};
// Lookup receives the cache subobject and returns the address of its stored traits pointer.
extern ClassTraits::Traits **FUN_1420a02b0(MultinameCache *, const ASString &,
                                           const Namespace &) throw();
// Insertion receives the embedded hash table, key/value pointers, and a precomputed hash.
extern void FUN_142056e20(HashTable *, void *, const NodeRef &, unsigned __int64) throw();
// Release receives the namespace whose reference count just dropped.
extern void FUN_1420c6790(Namespace *) throw();
struct MultinameKey {
    ASString name;
    Namespace *ns;
    MultinameKey(const ASString &n, Namespace *space) : name(n), ns(space) {
        if (ns)
            ns->RefCount = (ns->RefCount + 1) & 0x8fbfffff;
    }
    ~MultinameKey() throw() {
        if (ns) {
            if ((unsigned __int64)ns & 1)
                ns = (Namespace *)((unsigned __int64)ns - 1);
            else {
                Namespace *space = ns;
                if (space->RefCount & 0x3fffff) {
                    --space->RefCount;
                    FUN_1420c6790(space);
                }
            }
        }
    }
};
struct NodeRef {
    const MultinameKey *key;
    ClassTraits::Traits *const *value;
};
__forceinline ClassTraits::Traits *VM::GetClassTraits(const ASString &name, const Namespace &ns,
                                                      VMAppDomain &domain) {
    ClassTraits::Traits **entry = domain.ParentDomain ? domain.ParentDomain->GetClassTrait(name, ns) : 0;
    if (!entry)
        entry = FUN_1420a02b0(&domain.ClassTraitsSet, name, ns);
    return entry ? *entry : 0;
}
__forceinline void VM::RegisterClassTraits(const ASString &name, const Namespace &ns,
                                           ClassTraits::Traits &traits, VMAppDomain &domain) {
    ClassTraits::Traits *value = &traits;
    domain.ClassTraitsSet.Add(name, ns, value);
}
__forceinline void MultinameCache::Add(const ASString &name, const Namespace &ns,
                                       ClassTraits::Traits *const &value) {
    Map.AddKey(MultinameKey(name, const_cast<Namespace *>(&ns)), value);
}
__forceinline void HashTable::AddKey(const MultinameKey &key, ClassTraits::Traits *const &value) {
    unsigned __int64 hash = (unsigned)key.ns->Kind ^ ((key.ns->Uri.pNode->HashFlags & 0xffffffu) << 2) ^
                            (key.name.pNode->HashFlags & 0xffffffu);
    AddNode(&key, &value, hash);
}
__forceinline void HashTable::AddNode(const MultinameKey *key, ClassTraits::Traits *const *value,
                                      unsigned __int64 hash) {
    NodeRef ref = {key, value};
    FUN_142056e20(this, heap, ref, hash);
}
__forceinline const ClassTraits::Traits *
VM::Resolve2ClassTraits(const ASString &name, const Namespace &ns, VMAppDomain &appDomain) {
    ClassTraits::Traits *result = GetClassTraits(name, ns, appDomain);
    if (!result) {
        result = GlobalObject->GetClassTraits(name, ns);
        if (result)
            RegisterClassTraits(name, ns, *result, *SystemDomain);
    }
    return result;
}
// src: PC_PDB_2019 0x142099f20
const ClassTraits::Traits *FindClassTraits(VM &vm, const Multiname &mn, VMAppDomain &appDomain) {
    const ClassTraits::Traits *result = 0;
    if (mn.IsQName()) {
        result = vm.Resolve2ClassTraits(mn, appDomain);
    } else {
        const NamespaceArray &namespaces = mn.Obj.Set->Namespaces;
        unsigned __int64 count = namespaces.Size;
        unsigned __int64 i = 0;
        for (;;) {
            if (i >= count)
                break;
            result = vm.Resolve2ClassTraits(ASString(mn.Name.String), *namespaces.Data[i], appDomain);
            if (result)
                break;
            ++i;
        }
    }
    return result;
}
}
}
}
}   // namespace f4m_142099f20
