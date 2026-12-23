// src/f4staging/f4blk_141c80000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include <new>
#include <atomic>

// @f4 0x141c850f0
namespace f4m_141c850f0 {

namespace BSBTreeFile
{
class MemoryPager
{
public:
    void DeallocatePage(void* apPage);
};

template <class Key, unsigned int PageSize>
struct PageBasics
{
    struct InteriorNode
    {
        Key KeyA[204];
        unsigned __int64 uiPageIndexA[205];
        unsigned int uiPad;
        unsigned int uiCount;
    };
};

template <class Value, class Key, unsigned int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize>
{
    struct LeafNode
    {
        Value EntryA[102];
        unsigned char aPad[12];
        unsigned int uiCount;
    };

    template <class F>
    static void ClearEach(LeafNode* apLeaf, F& arFunctor);
};
}

namespace BSResource
{
    struct ID
    {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };
    // src: reasoned from the intrusive stream ref count
    class Stream
    {
    public:
        virtual ~Stream();
        void DecRef()
        {
            long flags = lFlags;
            long previous;
            long reduced;
            do
            {
                previous = flags;
                reduced = previous - 0x1000;
                flags = _InterlockedCompareExchange(&lFlags, reduced, previous);
            } while (flags != previous);
            if (!(reduced & 0xFFFFF000))
                delete this;
        }
    private:
        uint32_t uiTotalSize;
        long lFlags;
    };
}
namespace BSStaticTriShapeDB
{
    namespace Index
    {
        // src: PDB 1.10.155
        struct Entry
        {
            BSResource::ID NameID;
            uint32_t BaseOffset;
            BSResource::Stream* pStream;
            uint64_t VertexDesc;
            uint32_t VertexCount;
            uint32_t IndexCount;
        };
        // src: PDB 1.10.155
        class Pager : public BSBTreeFile::MemoryPager
        {
        };
    }
}
namespace BSBTreeFile
{
template <class PagerType, class Leaf, unsigned int Fanout>
class BPTree : public Leaf
{
public:
    struct PagePtr
    {
        union
        {
            typename Leaf::InteriorNode* pIN;
            typename Leaf::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor
    {
        struct PageEntry
        {
            PagePtr pPage;
            unsigned __int64 uiPageIndex;
        };

        PageEntry PageA[Fanout];
        unsigned int uiPosA[Fanout];
        unsigned int uiDepth;
    };

    struct NOOPFunctor
    {
    };


    template <class F>
    void CursorClearEach(Cursor& arCursor, F& arFunctor);

    PagerType* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned int uiActive;
    unsigned int uiDepth;
};

}

typedef BSBTreeFile::PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096> ShapeLeaf;
typedef BSBTreeFile::BPTree<BSStaticTriShapeDB::Index::Pager, ShapeLeaf, 3> ShapeTree;

inline ShapeLeaf::InteriorNode* AsInterior(ShapeLeaf::InteriorNode* apNode)
{
    return (apNode->uiCount & 0x80000000) != 0 ? 0 : apNode;
}

// src: PC_PDB_2019 0x141c850f0
template <>
template <>
void ShapeTree::CursorClearEach<ShapeTree::NOOPFunctor>(Cursor& arCursor, NOOPFunctor& arFunctor)
{
    if (uiDepth > 1)
    {
        unsigned int uiLevel = 0;
        if (arCursor.PageA[0].pPage.pIN != pRoot.pIN)
        {
            arCursor.PageA[0].pPage.pIN = pRoot.pIN;
            arCursor.PageA[0].uiPageIndex = uiRootPageIndex;
        }

        do
        {
            ShapeLeaf::InteriorNode* pPage = arCursor.PageA[uiLevel].pPage.pIN;
            ShapeLeaf::InteriorNode* pNode = AsInterior(pPage);
            if (!pNode)
            {
                arCursor.uiPosA[uiLevel] = 0;
                ++uiLevel;
                continue;
            }

            arCursor.uiPosA[uiLevel] = 0;
            ++uiLevel;
            if (arCursor.PageA[uiLevel].uiPageIndex != pNode->uiPageIndexA[0])
            {
                arCursor.PageA[uiLevel].pPage.pIN = (ShapeLeaf::InteriorNode*)pNode->uiPageIndexA[0];
                arCursor.PageA[uiLevel].uiPageIndex = pNode->uiPageIndexA[0];
            }
        } while (uiLevel < uiDepth);
        --uiLevel;

        bool bFinished = false;
        while (!bFinished)
        {
            ShapeLeaf::LeafNode* apLeaf = arCursor.PageA[uiLevel].pPage.pLN;
            const unsigned int uiCount = apLeaf->uiCount & 0x7fffffff;
            for (unsigned int i = 0; i < uiCount; ++i)
            {
                BSResource::Stream* pStream = apLeaf->EntryA[i].pStream;
                if (pStream)
                    pStream->DecRef();
            }
            apLeaf->uiCount = 0x80000000;
            pFPol->DeallocatePage(arCursor.PageA[uiLevel].pPage.pV);
            arCursor.PageA[uiLevel].uiPageIndex = 0;
            arCursor.PageA[uiLevel].pPage.pIN = 0;

            bool bDescended = false;
            --uiLevel;
            do
            {
                unsigned int uiPos = arCursor.uiPosA[uiLevel] + 1;
                ShapeLeaf::InteriorNode* pPage = arCursor.PageA[uiLevel].pPage.pIN;
                if (uiPos <= pPage->uiCount)
                {
                    ShapeLeaf::InteriorNode* pNode = AsInterior(pPage);
                    unsigned int uiDepthAt = uiLevel;
                    do
                    {
                        arCursor.uiPosA[uiDepthAt] = uiPos;
                        ++uiDepthAt;
                        arCursor.PageA[uiDepthAt].pPage.pIN = (ShapeLeaf::InteriorNode*)pNode->uiPageIndexA[uiPos];
                        arCursor.PageA[uiDepthAt].uiPageIndex = pNode->uiPageIndexA[uiPos];
                        pNode = AsInterior(arCursor.PageA[uiDepthAt].pPage.pIN);
                        uiPos = 0;
                    } while (pNode);
                    uiLevel = uiDepthAt;
                    bDescended = true;
                }
                else
                {
                    if (uiLevel == 0)
                    {
                        bFinished = true;
                        break;
                    }
                    Cursor::PageEntry& rParent = arCursor.PageA[uiLevel];
                    pPage->uiCount = 0;
                    pFPol->DeallocatePage(rParent.pPage.pV);
                    rParent.uiPageIndex = 0;
                    rParent.pPage.pIN = 0;
                    --uiLevel;
                }
            } while (!bDescended);
        }

        unsigned int uiIndex = 1;
        do
        {
            arCursor.PageA[uiIndex].uiPageIndex = 0;
            arCursor.uiPosA[uiIndex] = 0;
        } while (++uiIndex < uiDepth);
    }
    else
    {
        ClearEach(pRoot.pLN, arFunctor);
    }
    pRoot.pIN->uiCount = 0x80000000;
    arCursor.uiDepth = 1;
    uiDepth = 1;
    uiActive = 0;
}
}   // namespace f4m_141c850f0

// @f4 0x141c85330
namespace f4m_141c85330 {
extern "C" int32_t FUN_141b6e290(void* self);
extern "C" void FUN_141c815d0(void* self, void* param_rdx, void* param_r8, void* param_r9);
extern "C" void FUN_141b6dca0(void* self);

struct Target_141c85330 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Source_141c85330 {
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" bool FUN_141c85330(void* param_rcx, Target_141c85330** param_rdx, Source_141c85330* param_r8)
{
    Target_141c85330* target = *param_rdx;
    if (target != nullptr && FUN_141b6e290(target) == 1) {
        uint64_t result;
        FUN_141c815d0((uint8_t*)(*(uint64_t*)param_r8) + 0x50, nullptr, *(void**)((uint8_t*)param_r8 + 8), &result);
        (*param_rdx)->unk20 = result;
        FUN_141b6dca0(*param_rdx);
        return true;
    }
    return false;
}
}   // namespace f4m_141c85330

// @f4 0x141c853a0
namespace f4m_141c853a0 {
namespace BSStaticTriShapeDB
{
    struct DBTraits;
    struct CpuBuffer
    {
        void* vertexData;
        void* indexData;
    };

    CpuBuffer* CreateCpuBuffer(uint64_t descriptor, unsigned vertexBytes, unsigned indexBytes);
}

// Capture and buffer field names are inferred from their use.
struct lambda_7d859c205962a797b160cc5ad868fb3f
{
    uint64_t descriptor;
    unsigned vertexCount;
    unsigned indexCount;
};

namespace BSResource
{
    struct FileID { uint32_t file, ext; };
    struct ID : FileID { uint32_t dir; };
    class Stream;

    struct EntryBase
    {
        ID id;
        long control;
        Stream* stream;
    };

    template <class Resource, class Args>
    class Entry : public EntryBase
    {
    public:
        Entry* next;  // Queue link used by EntryQueue::Push.
        Resource resource;
    };

    struct EntryDBBaseUtil
    {
        enum RequestAction { kCreate = 1 };
        static RequestAction DemandUserCreateAction(EntryBase*);
        static void PostDemandEntryAction(EntryBase*);
    };

    template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template <class T, class DB> class RHandleType
    {
    public:
        T* entry;
    };

    template <class Traits> class EntryDB;
    typedef BSStaticTriShapeDB::DBTraits Traits;
    typedef EntryDB<Traits> DB;
    typedef Entry<BSStaticTriShapeDB::CpuBuffer*, EntryDBTraits<Traits, DB>::CArgs> BufferEntry;
    typedef RHandleType<BufferEntry, DB> Handle;

    template <> class EntryDB<Traits>
    {
    public:
        template <class Create> bool DemandUserCreate(const Handle& arHandle, const Create& arCreate);
    };

    // src: PC_PDB_2019 0x141c853a0
    template <>
    bool EntryDB<Traits>::DemandUserCreate(const Handle& arHandle,
        const lambda_7d859c205962a797b160cc5ad868fb3f& arCreate)
    {
        if (arHandle.entry && EntryDBBaseUtil::DemandUserCreateAction(arHandle.entry) == EntryDBBaseUtil::kCreate)
        {
            unsigned vertexBytes = unsigned((arCreate.descriptor << 2) & 0x3C) * arCreate.vertexCount;
            unsigned indexBytes = arCreate.indexCount * sizeof(uint16_t);
            BSStaticTriShapeDB::CpuBuffer* buffer =
                BSStaticTriShapeDB::CreateCpuBuffer(arCreate.descriptor, vertexBytes, indexBytes);
            memset(buffer->vertexData, 0, vertexBytes);
            memset(buffer->indexData, 0, indexBytes);
            arHandle.entry->resource = buffer;
            EntryDBBaseUtil::PostDemandEntryAction(arHandle.entry);
            return true;
        }
        return false;
    }
}
}   // namespace f4m_141c853a0

// @f4 0x141c85450
namespace f4m_141c85450 {
extern "C" int32_t FUN_141b6e290(void* self);
extern "C" void FUN_141c815d0(void* self, void* param_rdx, void* param_r8, void* param_r9);
extern "C" void FUN_141b6dca0(void* self);

struct Target_141c85330 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Source_141c85330 {
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" bool FUN_141c85450(void* param_rcx, Target_141c85330** param_rdx, Source_141c85330* param_r8)
{
    Target_141c85330* target = *param_rdx;
    if (target != nullptr && FUN_141b6e290(target) == 1) {
        uint64_t result;
        FUN_141c815d0((uint8_t*)(*(uint64_t*)param_r8) + 0x50, nullptr, *(void**)((uint8_t*)param_r8 + 8), &result);
        (*param_rdx)->unk20 = result;
        FUN_141b6dca0(*param_rdx);
        return true;
    }
    return false;
}
}   // namespace f4m_141c85450

// @f4 0x141c854c0
namespace f4m_141c854c0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141c854c0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141c854c0

// @f4 0x141c85510
namespace f4m_141c85510 {
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent;  // BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>

// BSTArray<BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray& array, BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141c85510

// @f4 0x141c85560
namespace f4m_141c85560 {
struct Digest {
  unsigned char data[20];
  Digest() {}
  Digest(const Digest &rhs) {
    memcpy_s(data, sizeof(data), rhs.data, sizeof(data));
  }
  Digest &operator=(const Digest &rhs) {
    memcpy_s(data, sizeof(data), rhs.data, sizeof(data));
    return *this;
  }
  bool operator==(const Digest &rhs) const {
    return memcmp(data, rhs.data, sizeof(data)) == 0;
  }
};
struct ResourceID {
  unsigned __int64 file;
  unsigned directory;
  ResourceID() : file(0), directory(0) {}
  ResourceID &operator=(const ResourceID &r) {
    file = r.file;
    directory = r.directory;
    return *this;
  }
  ResourceID(const ResourceID &r) : file(r.file), directory(r.directory) {}
};
struct ResourceEntry {
  Digest key;
  ResourceID value;
  ResourceEntry() {}
  ResourceEntry(const ResourceEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct ResourcePage {
  ResourceEntry records[20];
  ResourcePage *children[21];
  unsigned count;
};
struct ResourceTree;
struct Promotion {
  ResourceEntry entry;
  ResourcePage *right;
  Promotion() : right(0) { memset(entry.key.data, 0, sizeof(entry.key.data)); }
};
struct InsertResult {
  ResourceEntry *record;
  unsigned added;
};
extern void FUN_141c88c80(Promotion *, ResourcePage *, unsigned);
extern void FUN_141c8af60(ResourcePage *, unsigned, ResourcePage *, unsigned,
                          unsigned);
extern ResourcePage *FUN_141c8b030(ResourceTree *);
extern void FUN_141c8d010(ResourcePage *, unsigned, const Promotion *);
extern void FUN_141c8d0e0(ResourcePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool FUN_141c85560(ResourceTree *tree, ResourcePage *page, unsigned &split,
                   Promotion &promoted, const Digest &key,
                   const ResourceID &value, InsertResult &result, bool unique) {
  unsigned index = 0;
  unsigned count = page->count;
  unsigned first = 0, last = count;
  if (count) {
    do {
      unsigned mid = (first + last) / 2;
      if (memcmp(key.data, page->records[mid].key.data, 20) <= 0)
        last = mid;
      else
        first = mid + 1;
    } while (first < last);
    if (last < count && page->records[last].key == key) {
      result.added = 0;
      if (!unique) {
        page->records[last].value = value;
        return true;
      }
      return false;
    }
  }
  Promotion next;
  if (page->children[last]) {
    bool success = FUN_141c85560(tree, page->children[last], split, next, key,
                                 value, result, unique);
    if (!split)
      return success;
  } else {
    next.entry.key = key;
    next.entry.value = value;
    split = 1;
  }
  if (count < 20) {
    FUN_141c8d0e0(page, last, count);
    new (page->records + last) ResourceEntry(next.entry);
    page->children[last + 1] = next.right;
    page->count = count + 1;
    split = 0;
  } else {
    ResourcePage *right = FUN_141c8b030(tree);
    if (last < 10) {
      FUN_141c88c80(&promoted, page, 9);
      unsigned move = 9 - last;
      if (move) {
        size_t bytes = move * sizeof(ResourceEntry);
        memmove_s(page->records + last + 1, bytes, page->records + last, bytes);
        bytes = move * sizeof(ResourcePage *);
        memmove_s(page->children + 2 + last, bytes, page->children + 1 + last,
                  bytes);
      }
      FUN_141c8d010(page, last, &next);
      FUN_141c8af60(right, 0, page, 10, 10);
    } else {
      unsigned distance = last - 10;
      if (distance) {
        FUN_141c88c80(&promoted, page, 10);
        FUN_141c8af60(right, 0, page, 11, distance - 1);
        FUN_141c8d010(right, distance - 1, &next);
        index = distance;
      } else
        promoted = next;
      if (index < 10)
        FUN_141c8af60(right, index, page, 10 + index, 10 - index);
    }
    page->count = 10;
    right->count = 10;
    right->children[0] = promoted.right;
    promoted.right = right;
  }
  return true;
}
}   // namespace f4m_141c85560

// @f4 0x141c85940
namespace f4m_141c85940 {
struct BSTObjectArenaHeapAlloc {};
class BSSHA1 {
public:
    class Value {
        unsigned char digest[20];
    public:
        Value() { memset(digest, 0, sizeof(digest)); }
        Value(const Value& rhs) {
            memcpy_s(digest, sizeof(digest), rhs.digest, sizeof(digest));
        }
    };
};
namespace BSStaticTriShapeDB {
class Builder {
public:
    struct DataListElem;
    struct DataList {
        DataListElem* head;
        unsigned count;
        DataList() : head(0), count(0) {}
        DataList(const DataList& rhs) : head(rhs.head), count(rhs.count) {}
    };
    struct BTEntry { BSSHA1::Value key; DataList value; };
};
}
typedef BSSHA1::Value Digest;
typedef BSStaticTriShapeDB::Builder::DataList DataList;
typedef BSStaticTriShapeDB::Builder::BTEntry BTEntry;
extern bool FUN_141c85560(void *self, void *apNode, unsigned &aruiHeightModified,
    void *arAccum, Digest const &arKey, DataList const &arValue,
    void *arPreviousValue, bool abRequireUnique);
extern void *FUN_141b13790(BSTObjectArenaHeapAlloc const *self, unsigned auiSize);

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<Digest, DataList, BTEntry,
                       BSTObjectArenaHeapAlloc, 1024, false> ShapeTree;
template <>
class BSTBTreePolicy<Digest, DataList, BTEntry,
                     BSTObjectArenaHeapAlloc, 1024, false> : public BSTObjectArenaHeapAlloc {
    typedef BTEntry Entry;
    struct Node;
    struct EntryAccum { Entry entry; Node *right; EntryAccum() : right(0) {} };
    struct Node {
        Entry keys[20];
        Node *children[21];
        unsigned size;
        void SetFromAccum(unsigned auiIndex, const EntryAccum& arAccum) {
            new (keys + auiIndex) Entry(arAccum.entry);
            children[auiIndex + 1] = arAccum.right;
        }
    };
    struct NoOpFunctor {};
    template <class Visitor> struct PreviousValueInvokedDetect {
        Visitor &visitor;
        unsigned countAdded;
        PreviousValueInvokedDetect(Visitor& previous) : visitor(previous), countAdded(1) {}
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node *pRoot, *pAvailNodes;
    Node* NewNode() {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(FUN_141b13790(this, 1024));
            uiAllocatedSize += 20;
        }
        root->children[0] = 0;
        root->size = 0;
        return root;
    }
    template <class Visitor>
    bool InsertEntry(Node *&arpNode, const Digest &arKey, const DataList &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x141c85940
bool ShapeTree::InsertEntry(Node *&arpNode, const Digest &arKey, const DataList &arValue,
                          NoOpFunctor &arPreviousValue, bool abRequireUnique)
{
    Node *oldRoot = arpNode;
    EntryAccum accum;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<NoOpFunctor> pvhid(arPreviousValue);
    bool inserted = FUN_141c85560(this, oldRoot, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node* root = NewNode();
        ++root->size;
        root->children[0] = oldRoot;
        root->SetFromAccum(0, accum);
        arpNode = root;
    }
    uiActiveEntry += pvhid.countAdded;
    return inserted;
}
}   // namespace f4m_141c85940

// @f4 0x141c85a70
namespace f4m_141c85a70 {
extern "C" void* FUN_141b13790(void* self, uint32_t size);
extern "C" void FUN_141c85940(void* self, void* a, void* b, void* c, void* d, uint8_t e);

struct Cls_141c85a70 {
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

struct Node_141c85a70 {
    uint8_t unk00[0x320];
    Node_141c85a70* unk320;
    uint8_t unk328[0xa0];
    uint32_t unk3c8;
};

extern "C" void FUN_141c85a70(Cls_141c85a70* self, void* a, void* b, void* c, uint8_t d)
{
    if (self->unk08 == nullptr) {
        Node_141c85a70* node = static_cast<Node_141c85a70*>(self->unk10);
        if (node != nullptr) {
            self->unk10 = node->unk320;
        } else {
            node = static_cast<Node_141c85a70*>(FUN_141b13790(self, 0x400));
            self->unk04 += 0x14;
        }
        node->unk3c8 = 0;
        self->unk08 = node;
        node->unk320 = nullptr;
    }
    FUN_141c85940(self, &self->unk08, a, b, c, d);
}
}   // namespace f4m_141c85a70

// @f4 0x141c85b20
namespace f4m_141c85b20 {
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent;  // BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>

// BSTArray<BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>*, BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventEqualFunctor {
    bool operator()(const BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent* a, const BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray& array, BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent*& key, BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141c85b20

// @f4 0x141c85b80
namespace f4m_141c85b80 {
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent;  // BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>

// BSTArray<BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray& array, BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141c85b80

// @f4 0x141c85be0
namespace f4m_141c85be0 {
// An entry waiting to be released.  src: PDB 1.10.155
struct ReleaseEntry {
    char payload[0x18];
    ReleaseEntry* pNext;
};

// One bucket: a non-reentrant spin lock and a singly linked queue.  src: PDB 1.10.155
struct EntryQueue {
    volatile long lock;
    unsigned int reserved;
    ReleaseEntry* pHead;
    ReleaseEntry** ppTail;
};

// 512 buckets followed by the rotating step counter.  src: PDB 1.10.155
struct EntryBucketQueue {
    EntryQueue buckets[512];
    volatile long uiStep;
};

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
    // src: PDB 1.10.155 EntryDBBase<...>::ReleaseEntry
    void __fastcall FUN_140005c60(void* database, ReleaseEntry* entry, unsigned int step);
}

// Drains one bucket of the release queue, releasing every entry it finds.  src: PDB 1.10.155
extern "C" void __fastcall FUN_141c85be0(EntryBucketQueue* queue, void** database)
{
    unsigned int step;
    for (;;)
    {
        step = (unsigned int)queue->uiStep;
        long previous = (long)step;
        if (_InterlockedCompareExchange(&queue->uiStep, (long)((step + 1) & 0x1FF), previous) == previous)
            break;
    }

    EntryQueue* bucket = &queue->buckets[step];
    ReleaseEntry* entry = nullptr;
    ReleaseEntry** head = &bucket->pHead;

    unsigned int spin;
    for (;;)
    {
        spin = 0;
        while (_InterlockedCompareExchange(&bucket->lock, 1L, 0L) != 0L)
        {
            if (spin < 10000)
            {
                ++spin;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();

        ReleaseEntry* current = *head;
        unsigned char tookEntry = (unsigned char)(uintptr_t)current;
        if (current != nullptr)
        {
            entry = current;
            *head = current->pNext;
            current->pNext = nullptr;
            tookEntry = 1;
            if (*head == nullptr)
                bucket->ppTail = head;
        }
        _mm_mfence();
        _InterlockedExchange(&bucket->lock, 0L);

        if (tookEntry == 0)
            break;

        FUN_140005c60(*database, entry, step);
    }
}
}   // namespace f4m_141c85be0

// @f4 0x141c85ce0
namespace f4m_141c85ce0 {
extern "C" void* DAT_1438ccfd8;
extern "C" void FUN_140004050(void* db, void* handle);

struct ResourceEntry_141c85ce0 {
    uint8_t pad00[0x0c];
    volatile uint32_t stateFlags;
};

struct QueuedNode_141c85ce0 {
    ResourceEntry_141c85ce0* entry;
    uint64_t pad08;
    uint32_t nextIndex;
    uint32_t pad14;
};

struct QueuedResourceList_141c85ce0 {
    uint8_t pad00[0x78];
    uint32_t pendingCount;
    uint8_t pad7c[0x0c];
    uint32_t capacityAndFlags;
    uint32_t pad8c;
    union {
        QueuedNode_141c85ce0* heapData;
        uint8_t localStorage[0x38];
    };
    uint32_t headIndex;

    __forceinline QueuedNode_141c85ce0* Data() {
        return (capacityAndFlags & 0x80000000u) ? reinterpret_cast<QueuedNode_141c85ce0*>(localStorage) : heapData;
    }

    uint32_t DrainPending_141c85ce0();
};

// Drains queued resource nodes and requests loading for entries in states 1 or 2.
// src: PC_PDB_2019 0x141c85ce0
uint32_t QueuedResourceList_141c85ce0::DrainPending_141c85ce0() {
    uint32_t* pCur = &headIndex;
    uint32_t idx = *pCur;
    while (idx != 0xffffffffu) {
        ResourceEntry_141c85ce0* entry = Data()[idx].entry;
        if (entry != nullptr) {
            uint32_t state = entry->stateFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                FUN_140004050(DAT_1438ccfd8, &Data()[idx]);
            }
        }
        *pCur = Data()[idx].nextIndex;
        --pendingCount;
        idx = *pCur;
    }
    return pendingCount;
}
}   // namespace f4m_141c85ce0

// @f4 0x141c85dc0
namespace f4m_141c85dc0 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void FUN_140006840(void*, void*, uint32_t);
}
extern void* DAT_1438ccfd8;

struct Element141c9e280 {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item141c9e280 {
    char pad[0xc];
    uint32_t state;
};

struct Group141c9e280 {
    char pad1[0x78];
    uint32_t count;
    char pad2[0xc];
    uint32_t flags;
    void* array;
    char pad3[0x30];
    uint32_t index;
};

uint32_t FUN_141c85dc0(Group141c9e280* self, uint32_t* value)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element141c9e280* d1 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item141c9e280*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d2 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    FUN_140006840((char*)DAT_1438ccfd8 + 0x200, item2, *value);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d3 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element141c9e280* d4 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace f4m_141c85dc0

// @f4 0x141c85fc0
namespace f4m_141c85fc0 {
// BSTBTreePolicy<BSSHA1::Value, BSStaticTriShapeDB::Builder::DataList, ...>::Search<ExtractValueFunctor>
// src: PC_PDB_2019 0x141c85fc0
namespace BSSHA1 {
class Value
{
public:
    bool operator==(const Value& rhs) const { return memcmp(MD, rhs.MD, sizeof(MD)) == 0; }
    unsigned char MD[20];
};
}

namespace BSStaticTriShapeDB { namespace Builder {
struct DataList
{
    DataList& operator=(const DataList& rhs) { pHead = rhs.pHead; uiCount = rhs.uiCount; return *this; }
    void* pHead;
    unsigned int uiCount;
};
struct BTEntry
{
    BSSHA1::Value kKey;   // +0x00
    DataList kValue;      // +0x18
};
} }

struct BSTObjectArenaHeapAlloc {};

template <class K, class V, class E, class A, unsigned int N, unsigned int F> struct BSTBTreePolicy
{
    struct Node
    {
        E Entries[20];        // +0x000
        Node* pNodes[21];     // +0x320
        unsigned int uiUsedEntries; // +0x3c8
    };
    struct ExtractValueFunctor
    {
        V& rValueStore;
        void operator()(const E& arEntry) { rValueStore = arEntry.kValue; }
    };
    template <class FN> static bool Search(const Node* apNode, const K& arKey, FN& arFunctor)
    {
        do
        {
            unsigned int uiCount = apNode->uiUsedEntries;
            unsigned int uiLow = 0;
            unsigned int uiHigh = uiCount;
            while (uiLow < uiHigh)
            {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (memcmp(&arKey, &apNode->Entries[uiMid].kKey, sizeof(K)) <= 0)
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && apNode->Entries[uiHigh].kKey == arKey)
            {
                arFunctor(apNode->Entries[uiHigh]);
                return true;
            }
            apNode = apNode->pNodes[uiHigh];
        } while (apNode);
        return false;
    }
};

typedef BSTBTreePolicy<BSSHA1::Value, BSStaticTriShapeDB::Builder::DataList, BSStaticTriShapeDB::Builder::BTEntry, BSTObjectArenaHeapAlloc, 1024, 0> Policy_141c85fc0;
template bool Policy_141c85fc0::Search<Policy_141c85fc0::ExtractValueFunctor>(const Policy_141c85fc0::Node*, const BSSHA1::Value&, Policy_141c85fc0::ExtractValueFunctor&);
}   // namespace f4m_141c85fc0
