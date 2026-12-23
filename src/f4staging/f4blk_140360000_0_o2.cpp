// src/f4staging/f4blk_140360000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x1403602b0
namespace f4m_1403602b0 {
// addr: 0x1403602b0
// src: reasoned; arena add of a key and a counted task pointer, inferred from the access pattern

class LoadTask1403602b0
{
public:
    virtual ~LoadTask1403602b0();
    char unk08[0x30 - 0x08];
    volatile long refCount;   // 30
};

class KeyInfo1403602b0
{
public:
    KeyInfo1403602b0(const KeyInfo1403602b0& o) : a(o.a), b(o.b) {}
    uint64_t a;
    uint64_t b;
};

class TaskPtr1403602b0
{
public:
    TaskPtr1403602b0(LoadTask1403602b0* p) : m_pObject(p)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->refCount);
    }
    TaskPtr1403602b0(const TaskPtr1403602b0& o) : m_pObject(o.m_pObject)
    {
        if (o.m_pObject)
            _InterlockedIncrement(&o.m_pObject->refCount);
        m_pObject = o.m_pObject;
    }
    ~TaskPtr1403602b0()
    {
        if (m_pObject) {
            if (_InterlockedDecrement(&m_pObject->refCount) == 0)
                delete m_pObject;
        }
    }
    LoadTask1403602b0* m_pObject;
};

struct Tuple1403602b0
{
    Tuple1403602b0(const KeyInfo1403602b0& a, const TaskPtr1403602b0& b) : key(a), task(b) {}
    KeyInfo1403602b0 key;
    TaskPtr1403602b0 task;
};

struct Arena1403602b0
{
    unsigned int FUN_1403602b0(KeyInfo1403602b0 k, LoadTask1403602b0* t);
    void* FUN_14036fed0();
    char unk00[0x38];
    unsigned int count;   // 38
};

unsigned int Arena1403602b0::FUN_1403602b0(KeyInfo1403602b0 k, LoadTask1403602b0* t)
{
    void* p;
    (p = FUN_14036fed0()) ? new (p) Tuple1403602b0(k, t) : 0;
    return count - 1;
}
}   // namespace f4m_1403602b0

// @f4 0x140360390
namespace f4m_140360390 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140360390: hash a 64-bit value with the supplied seed.
uint32_t FUN_140360390(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140360390

// @f4 0x1403603b0
namespace f4m_1403603b0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_1403603b0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1403603b0

// @f4 0x1403603e0
namespace f4m_1403603e0 {
// A node in the B-tree policy.  // src: PDB 1.10.155
struct BTreePolicyNode
{
    void* Entries[6];
    BTreePolicyNode* pNodes[7];
    unsigned int uiUsedEntries;
};

// BSTBTreePolicy<TESBoundObject*,TESBoundObject*,BSTScrapSet<TESBoundObject*>::Entry,BSTObjectArenaScrapAlloc,128,0>.  // src: PDB 1.10.155
struct BTreePolicy
{
    void* pScrapHeap;
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    BTreePolicyNode* pRoot;
    BTreePolicyNode* pAvailNodes;
};

struct NoOpFunctor  // src: PDB 1.10.155
{
};

void FUN_140360440(BTreePolicy*, BTreePolicyNode**, NoOpFunctor*, bool);
void FUN_141b138c0(BTreePolicy*, void*);

// BSTBTreePolicy<...>::ClearEachImpl<NoOpFunctor>  // src: PDB 1.10.155
void FUN_1403603e0(BTreePolicy* policy, NoOpFunctor* arFunctor, bool abFreeMemory)
{
    FUN_140360440(policy, &policy->pRoot, arFunctor, abFreeMemory);
    if (abFreeMemory)
    {
        BTreePolicyNode* pAvailNodes = policy->pAvailNodes;
        while (pAvailNodes)
        {
            BTreePolicyNode* node = pAvailNodes;
            pAvailNodes = pAvailNodes->pNodes[0];
            FUN_141b138c0(policy, node);
        }
    }
    policy->uiActiveEntry = 0;
}
}   // namespace f4m_1403603e0

// @f4 0x140360440
namespace f4m_140360440 {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void FUN_141b138c0(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void FUN_140360440(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                FUN_140360440(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            FUN_140360440(owner, child, context, release);
        }
        if (release) {
            FUN_141b138c0(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_140360440

// @f4 0x140360520
namespace f4m_140360520 {
// src: PC_PDB_2019 0x140360520

namespace BSBTreeFile {

class MemoryPager {
public:
    void DeallocatePage(void* page);
};

template <class Value, class Key, int PageSize>
struct PGFSEDL {};

template <class FilePolicy, class Layout, int MaxDepth>
class BPTree : public Layout {
    
    struct Record {
        unsigned __int64 uiKey;
        unsigned __int64 uiValue;
    };

    struct Page {
        union {
            unsigned char records[255 * sizeof(Record)];
            struct {
                unsigned char keys[0xaa0];
                Page* children[171];
            } branch;
        } data;
        unsigned pageState;
        unsigned countFlags;

        Page* AsBranch()
        {
            return countFlags & 0x80000000u ? 0 : this;
        }

        void ClearLeaf()
        {
            const unsigned count = countFlags & 0x7fffffffu;
            Record* records = reinterpret_cast<Record*>(data.records);
            for (unsigned i = 0; i < count; ++i)
                records[i].~Record();
            countFlags = 0x80000000u;
        }
    };

    typedef Page* PagePtr;
    FilePolicy* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned uiActive;
    unsigned uiDepth;

public:
    struct Cursor {
        struct PageEntry {
            PagePtr page;
            unsigned __int64 pageIndex;

            void Assign(PagePtr const& child)
            {
                page = child;
                pageIndex = reinterpret_cast<unsigned __int64>(child);
            }

            void Clear()
            {
                page = 0;
                pageIndex = 0;
            }
        };

        PageEntry PageA[MaxDepth];
        unsigned uiPosA[MaxDepth];
        unsigned uiDepth;
    };

    struct NOOPFunctor {};

    template <class Functor>
    void CursorClearEach(Cursor& arCursor, Functor& arFunctor);
};

}

namespace BGSCombinedCellGeometryDB {

class CDXInfoKey;

namespace CDX {
class Pager : public BSBTreeFile::MemoryPager {};
}

}

typedef BSBTreeFile::BPTree<
    BGSCombinedCellGeometryDB::CDX::Pager,
    BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>,
    3> CDXTree;


template <>
template <>
void CDXTree::CursorClearEach<CDXTree::NOOPFunctor>(Cursor& arCursor, NOOPFunctor&)
{
    static_assert(sizeof(Page) == 4096, "page size");
    static_assert(offsetof(Page, data.branch.children) == 0xaa0, "children");
    static_assert(offsetof(Page, countFlags) == 0xffc, "count");
    static_assert(offsetof(Cursor, uiDepth) == 0x3c, "cursor depth");
    static_assert(offsetof(CDXTree, pRoot) == 8, "root");
    static_assert(offsetof(CDXTree, uiRootPageIndex) == 0x10, "root index");
    static_assert(offsetof(CDXTree, uiDepth) == 0x1c, "tree depth");
    if (uiDepth > 1) {
        unsigned level = 0;
        if (arCursor.PageA[0].page != pRoot) {
            arCursor.PageA[0].page = pRoot;
            arCursor.PageA[0].pageIndex = uiRootPageIndex;
        }

        do {
            Page* branch = arCursor.PageA[level].page->AsBranch();
            if (branch) {
                arCursor.uiPosA[level] = 0;
                ++level;
                if (arCursor.PageA[level].pageIndex != reinterpret_cast<unsigned __int64>(branch->data.branch.children[0])) {
                    arCursor.PageA[level].page = branch->data.branch.children[0];
                    arCursor.PageA[level].pageIndex = reinterpret_cast<unsigned __int64>(branch->data.branch.children[0]);
                }
            } else {
                arCursor.uiPosA[level] = 0;
                ++level;
            }
        } while (level < uiDepth);
        --level;

        bool finished = false;
        while (!finished) {
            Cursor::PageEntry& leaf = arCursor.PageA[level];
            leaf.page->ClearLeaf();
            pFPol->DeallocatePage(leaf.page);
            leaf.Clear();

            bool descended = false;
            --level;
            do {
                unsigned next = arCursor.uiPosA[level] + 1;
                Page* page = arCursor.PageA[level].page;
                if (next <= page->countFlags) {
                    Page* branch = page->AsBranch();
                    unsigned depth = level;
                    do {
                        arCursor.uiPosA[depth] = next;
                        ++depth;
                        arCursor.PageA[depth].Assign(branch->data.branch.children[next]);
                        branch = arCursor.PageA[depth].page->AsBranch();
                        next = 0;
                    } while (branch);
                    level = depth;
                    descended = true;
                } else {
                    if (level == 0) {
                        finished = true;
                        break;
                    }
                    Cursor::PageEntry& parent = arCursor.PageA[level];
                    page->countFlags = 0;
                    pFPol->DeallocatePage(parent.page);
                    parent.Clear();
                    --level;
                }
            } while (!descended);
        }

        unsigned i = 1;
        do {
            arCursor.PageA[i].pageIndex = 0;
            arCursor.uiPosA[i] = 0;
        } while (++i < uiDepth);
    } else {
        pRoot->ClearLeaf();
    }

    pRoot->countFlags = 0x80000000u;
    arCursor.uiDepth = 1;
    uiDepth = 1;
    uiActive = 0;
}
}   // namespace f4m_140360520

// @f4 0x1403606e0
namespace f4m_1403606e0 {
extern "C" int FUN_141b6e290(void* self);
extern "C" void* FUN_140369150(void* self);
extern "C" void FUN_141b6dca0(void* self);

struct Cls_1403606e0 {
    uint8_t unk00[0x20];
    void* unk20;
};

extern "C" bool FUN_1403606e0(void* a, Cls_1403606e0** b, void** c)
{
    void* p = *reinterpret_cast<void**>(b);
    if (p != nullptr && FUN_141b6e290(p) == 1) {
        void* r = FUN_140369150(*c);
        (*b)->unk20 = r;
        FUN_141b6dca0(*b);
        return true;
    }
    return false;
}
}   // namespace f4m_1403606e0

// @f4 0x140360740
namespace f4m_140360740 {
struct SourceObject;

// Object that caches a resolved pointer at +0x20.
struct CachedTarget
{
    uint8_t header[0x20];
    void* resolved;  // 0x20
};

int FUN_141b6e290(CachedTarget* target);
void* FUN_140369150(SourceObject* source);
void FUN_141b6dca0(CachedTarget* target);

struct TargetResolver
{
    bool FUN_140360740(CachedTarget** target, SourceObject** source);
};

// When the target is in state 1, stores the value resolved from the source in it and finishes it.
bool TargetResolver::FUN_140360740(CachedTarget** target, SourceObject** source)
{
    if (*target && FUN_141b6e290(*target) == 1)
    {
        (*target)->resolved = FUN_140369150(*source);
        FUN_141b6dca0(*target);
        return true;
    }
    return false;
}
}   // namespace f4m_140360740

// @f4 0x1403607b0
namespace f4m_1403607b0 {
class QueuedFile;
class TESModel
{
public:
    void QueueChildData(QueuedFile* apFile, unsigned int aPriority) const;
};
// Slots without a known name are placeholders.
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int aID);
    virtual ~TESForm();
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual class TESObjectREFR* UnknownVirtual198();   // returns the form as a reference, or null (name unknown)
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();
    void* pUnknown08;   // meaning unknown
    unsigned int uiUnknown10;   // meaning unknown
    unsigned int uiUnknown14;   // meaning unknown
    unsigned long long uiUnknown18;   // meaning unknown
};

class TESBoundObject;
class TESObjectCELL;

struct OBJ_REFR
{
    unsigned long long uiUnknown00;   // meaning unknown
    unsigned long long uiUnknown08;   // meaning unknown
    unsigned long long uiUnknown10;   // meaning unknown
    unsigned long long uiUnknown18;   // meaning unknown
    TESBoundObject* pObjectReference;   // +20
};

// The real class has more base classes from +0x20; they are not used here.
class TESObjectREFR : public TESForm
{
public:
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void UnknownVirtual440();
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual void UnknownVirtual458();
    virtual void UnknownVirtual460();
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual TESModel* GetTESModel() const;
    unsigned long long uiUnknown20;   // meaning unknown
    unsigned long long uiUnknown28;   // meaning unknown
    unsigned long long uiUnknown30;   // meaning unknown
    unsigned long long uiUnknown38;   // meaning unknown
    unsigned long long uiUnknown40;   // meaning unknown
    unsigned long long uiUnknown48;   // meaning unknown
    unsigned long long uiUnknown50;   // meaning unknown
    unsigned long long uiUnknown58;   // meaning unknown
    unsigned long long uiUnknown60;   // meaning unknown
    unsigned long long uiUnknown68;   // meaning unknown
    unsigned long long uiUnknown70;   // meaning unknown
    unsigned long long uiUnknown78;   // meaning unknown
    unsigned long long uiUnknown80;   // meaning unknown
    unsigned long long uiUnknown88;   // meaning unknown
    unsigned long long uiUnknown90;   // meaning unknown
    unsigned long long uiUnknown98;   // meaning unknown
    unsigned long long uiUnknownA0;   // meaning unknown
    unsigned long long uiUnknownA8;   // meaning unknown
    unsigned long long uiUnknownB0;   // meaning unknown
    TESObjectCELL* pParentCell;   // +B8
    OBJ_REFR data;   // +C0
};

struct BSTObjectArenaScrapAlloc;

template <class K, class V, class E, class A, int N, int M>
struct BSTBTreePolicy
{
    bool SetAtIfNotPresentImpl(K const& aKey, V const& aValue);
};

// A set kept in a B-tree. Its public members are one-line wrappers over the tree's *Impl
// functions (compare the game's out-of-line BSTScrapSet<T>::GetIsElement).
template <class T>
class BSTScrapSet
{
public:
    struct Entry;
    // Name is a guess: adds aKey if the set does not hold it yet; true if it was added.
    bool Insert(T const& aKey) { return kTree.SetAtIfNotPresentImpl(aKey, aKey); }

    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree;   // +00, name is a guess
};

typedef BSTScrapSet<TESBoundObject*> BoundSet;

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K,V> { BSTScatterTableEntry* pNext; };
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K,V,S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    typename Traits::entry_type* pTerminator;
};

// Name is a guess: the closure type's captures (file pointer and set by reference, priority by value).
struct lambda_c1dcb44410c58d3568f01a458b617dd3
{
    QueuedFile*& rpFile;
    BoundSet& rSet;
    unsigned int uiPriority;

    void operator()(unsigned int auiFormID, unsigned int) const
    {
        TESForm* pForm = TESForm::GetFormByNumericID(auiFormID);
        if (!pForm)
            return;
        TESObjectREFR* pRef = pForm->UnknownVirtual198();
        if (!pRef)
            return;
        TESBoundObject* pBaseObject = pRef->data.pObjectReference;
        if (!rSet.Insert(pBaseObject))
            return;
        TESModel* pModel = pRef->GetTESModel();
        if (pModel)
            pModel->QueueChildData(rpFile, uiPriority);
    }
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type Entry;
    Entry* pTable;

    struct Iterator
    {
        const Entry* current;
        const Entry* limit;

        bool IsFree() const
        {
            return current < limit ? current->pNext == 0 : false;
        }

        void operator++()
        {
            do { ++current; } while (IsFree());
        }

        Iterator(const BSTScatterTableBase& table) : current(0), limit(0)
        {
            if (table.pTable)
            {
                limit = table.pTable + table.uiSize;
                current = table.pTable;
                while (IsFree())
                    ++current;
            }
        }
    };

    // src: PC_PDB_2019 0x1403607b0
    template <class F> void ForEachImpl(F& aFunctor) const
    {
        Iterator it(*this);
        const Entry* end = pTable ? pTable + this->uiSize : 0;
        for (; it.current != end; ++it)
            aFunctor(it.current->key, it.current->value);
    }
};

typedef BSTScatterTableEntry<unsigned, unsigned, BSTScatterTableDefaultKVStorage> IdEntry;
typedef BSTScatterTableTraits<unsigned, unsigned, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned>, BSTScatterTableHeapAllocator<IdEntry>, 8> IdTraits;

template void BSTScatterTableBase<IdTraits>::ForEachImpl(lambda_c1dcb44410c58d3568f01a458b617dd3&) const;
}   // namespace f4m_1403607b0

// @f4 0x1403608a0
namespace f4m_1403608a0 {
struct ScrapKey;
namespace PointerScrapSet {
typedef ScrapKey *Key;
struct Entry {
  Key key;
  Entry() {}
  Entry(const Entry &o) : key(o.key) {}
  Entry(Key v) : key(v) {}
  operator Key() const { return key; }
};
struct TreeNode {
  Entry keys[6];
  TreeNode *children[7];
  unsigned size;
  void FUN_140370f30(unsigned, unsigned);
  void FUN_14036bae0(unsigned, TreeNode *, unsigned, unsigned);
};
struct Promotion {
  Entry key;
  TreeNode *right;
  void FUN_140367c60(TreeNode *, unsigned);
};
struct ExistingValue {
  void *visitor;
  unsigned countAdded;
};
struct ScrapTree {
  TreeNode *FUN_14036bc50();
  bool FUN_1403608a0(TreeNode *, unsigned &, Promotion &, const Entry &, void *,
                     ExistingValue &, bool);
};
bool ScrapTree::FUN_1403608a0(TreeNode *node, unsigned &split,
                              Promotion &result, const Entry &key, void *value,
                              ExistingValue &existing, bool unique) {
  unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    unsigned mid = (lo + hi) >> 1;
    if (key.key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi] == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  Promotion incoming;
  incoming.right = 0;
  TreeNode *child = node->children[hi];
  if (child) {
    bool ok =
        FUN_1403608a0(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.key = key;
    split = 1;
  }
  if (size < 6) {
    node->FUN_140370f30(hi, size);
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  TreeNode *right = FUN_14036bc50();
  if (hi < 3) {
    result.FUN_140367c60(node, 2);
    unsigned n = 2 - hi;
    if (n) {
      size_t bytes = n * sizeof(Key);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = n * sizeof(TreeNode *);
      memmove_s(node->children + hi + 2, bytes, node->children + hi + 1, bytes);
    }
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, sizeof(Key) * 3, node->keys + 3, sizeof(Key) * 3);
    memcpy_s(right->children + 1, sizeof(TreeNode *) * 3, node->children + 4,
             sizeof(TreeNode *) * 3);
  } else {
    unsigned dest = 0;
    unsigned shift = hi - 3;
    if (shift) {
      result.FUN_140367c60(node, 3);
      unsigned prefix = shift - 1;
      right->FUN_14036bae0(0, node, 4, prefix);
      new (right->keys + prefix) Entry(incoming.key);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.key.key = incoming.key.key;
      result.right = incoming.right;
    }
    if (dest < 3)
      right->FUN_14036bae0(dest, node, 3 + dest, 3 - dest);
  }
  node->size = 3;
  right->size = 3;
  right->children[0] = result.right;
  result.right = right;
  return true;
}

} // namespace PointerScrapSet
}   // namespace f4m_1403608a0

// @f4 0x140360b80
namespace f4m_140360b80 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node140360b80 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node140360b80* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls140360b80 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node140360b80* f18;   // +0x18
};

struct A140360b80 {
    void* f0;
    void* f8;
};

struct S140360b80 {
    uint64_t f0;
    int f8;
};

extern bool FUN_1403608a0(Cls140360b80*, Node140360b80*, int*, A140360b80*, void*, void*, S140360b80*, bool);
extern void* FUN_141b138a0(Cls140360b80*, int);

bool FUN_140360b80(Cls140360b80* self, Node140360b80** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node140360b80* cur = *pp;
    A140360b80 a;
    a.f8 = 0;
    int status = 0;
    S140360b80 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = FUN_1403608a0(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node140360b80* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node140360b80*)FUN_141b138a0(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace f4m_140360b80

// @f4 0x140360c60
namespace f4m_140360c60 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* FUN_141b138a0(Pool* pool, uint32_t size);
bool FUN_140360b80(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool FUN_140360c60(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = FUN_141b138a0(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return FUN_140360b80(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_140360c60

// @f4 0x140360d00
namespace f4m_140360d00 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt28(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[3]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[2]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[2]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[5] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[2] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[5] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace f4m_140360d00

// @f4 0x140360d70
namespace f4m_140360d70 {
extern MemoryManager DAT_1438cc980;  // the memory manager
extern int DAT_1438cce00;            // its initialisation state (2 once set up)
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager_140360d70()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return DAT_1438cc980;
}

// A reference-counted object (count at +8) that deletes itself through its second virtual.
class RefObject_140360d70
{
public:
	virtual ~RefObject_140360d70();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;  // 08
};

// A counted pointer that releases its object when destroyed.
struct RefPointer_140360d70
{
	RefObject_140360d70* m_object;

	~RefPointer_140360d70()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry_140360d70
{
	void* m_key;                        // 00
	RefPointer_140360d70 m_value;       // 08
	HashMapEntry_140360d70* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap_140360d70
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry_140360d70* m_entries;  // 20

	void FUN_140360d70(void (*a_visit)(HashMapEntry_140360d70*, RefPointer_140360d70*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap_140360d70::FUN_140360d70(void (*a_visit)(HashMapEntry_140360d70*, RefPointer_140360d70*), bool a_freeEntries)
{
	if (m_entries)
	{
		HashMapEntry_140360d70* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				a_visit(entry, &entry->m_value);
				RefObject_140360d70* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (a_freeEntries)
		{
			HashMapEntry_140360d70* entries = m_entries;
			GetMemoryManager_140360d70().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace f4m_140360d70

// @f4 0x140360e40
namespace f4m_140360e40 {
extern MemoryManager DAT_1438cc980;  // the memory manager
extern int DAT_1438cce00;            // its initialisation state (2 once set up)
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager_140360e40()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return DAT_1438cc980;
}

// A reference-counted object (count at +8) that deletes itself through its second virtual.
class RefObject_140360e40
{
public:
	virtual ~RefObject_140360e40();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;  // 08
};

// A counted pointer that releases its object when destroyed.
struct RefPointer_140360e40
{
	RefObject_140360e40* m_object;

	~RefPointer_140360e40()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry_140360e40
{
	void* m_key;                        // 00
	RefPointer_140360e40 m_value;       // 08
	HashMapEntry_140360e40* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap_140360e40
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry_140360e40* m_entries;  // 20

	void FUN_140360e40(void (*a_visit)(HashMapEntry_140360e40*, RefPointer_140360e40*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap_140360e40::FUN_140360e40(void (*a_visit)(HashMapEntry_140360e40*, RefPointer_140360e40*), bool a_freeEntries)
{
	if (m_entries)
	{
		HashMapEntry_140360e40* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				a_visit(entry, &entry->m_value);
				RefObject_140360e40* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (a_freeEntries)
		{
			HashMapEntry_140360e40* entries = m_entries;
			GetMemoryManager_140360e40().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace f4m_140360e40

// @f4 0x140360f10
namespace f4m_140360f10 {
extern "C" __declspec(dllimport) void Sleep(unsigned long);

struct Node_140360f10
{
    char pad[0x18];
    Node_140360f10* next;               // 0x18
};

struct Bucket_140360f10
{
    volatile long lock;                 // 0x00
    Node_140360f10* head;               // 0x08
    Node_140360f10** tail;              // 0x10
};

struct Queue_140360f10
{
    Bucket_140360f10 buckets[4];        // 0x00
    volatile long cursor;               // 0x60
};

struct Target_140360f10
{
    void* object;
};

void FUN_1400f1a00(void* object, Node_140360f10* node, uint32_t index) throw();

void FUN_140360f10(Queue_140360f10* queue, Target_140360f10* target)
{
    uint32_t index;
    do
    {
        index = (uint32_t)queue->cursor;
    } while (_InterlockedCompareExchange(&queue->cursor, (index + 1) & 3, index) != index);

    Bucket_140360f10* bucket = &queue->buckets[index];
    Node_140360f10* node = 0;
    bool more;
    do
    {
        unsigned spins = 0;
        while (_InterlockedCompareExchange(&bucket->lock, 1, 0) != 0)
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
                Sleep(1);
        }
        _mm_mfence();
        Node_140360f10* first = bucket->head;
        if (first)
        {
            node = first;
            bucket->head = first->next;
            first->next = 0;
            more = true;
            if (bucket->head == 0)
                bucket->tail = &bucket->head;
        }
        else
            more = false;
        _mm_mfence();
        _InterlockedExchange(&bucket->lock, 0);
        if (more)
            FUN_1400f1a00(target->object, node, index);
    } while (more);
}
}   // namespace f4m_140360f10
