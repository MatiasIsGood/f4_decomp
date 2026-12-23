// src/f4staging/f4blk_141c80000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141c83380
namespace f4m_141c83380 {
// BSTObjectArena<DataListElem*,BSTObjectArenaHeapAlloc,1024>::~BSTObjectArena (0x141c87560)
struct ObjectArena_FUN_141c87560
{
    ~ObjectArena_FUN_141c87560() throw();
    char pad[0x38];
};

class BSTObjectArenaHeapAlloc
{
public:
    void Deallocate(void* apObject) const throw();      // 0x141b137e0
};

struct DataListNode_141c83380
{
    char pad00[0x320];
    DataListNode_141c83380* pNext;                      // 0x320
};

struct ClearFunc_141c83380
{
};

// BSTBTreePolicy<...>::~BSTBTreePolicy (0x141c87400); its first dword is the node count.
struct BTreePolicy_FUN_141c87400
{
    ~BTreePolicy_FUN_141c87400() throw();
    uint32_t uiCount;                       // 0x48 in the Builder
    uint32_t pad04;
    void* pRoot;                            // 0x50
    DataListNode_141c83380* pNodes;         // 0x58
};

// BSTBTreePolicy<...>::ClearNode<lambda> (0x141c84f80, anonymous lambda type)
void FUN_141c84f80(BTreePolicy_FUN_141c87400* apPolicy, void** apNode, const ClearFunc_141c83380* apFunc, bool abFree) throw();

struct ShapeMap_141c83380
{
    char pad00[8];
    BTreePolicy_FUN_141c87400 policy;       // 0x48 in the Builder
    BSTObjectArenaHeapAlloc& Alloc() { return *(BSTObjectArenaHeapAlloc*)&policy; }

    ~ShapeMap_141c83380() throw()
    {
        ClearFunc_141c83380 clearFun;
        FUN_141c84f80(&policy, &policy.pRoot, &clearFun, true);
        DataListNode_141c83380* pNode = policy.pNodes;
        if (pNode)
        {
            do
            {
                DataListNode_141c83380* pCurrent = pNode;
                pNode = pNode->pNext;
                Alloc().Deallocate(pCurrent);
            } while (pNode);
        }
        policy.uiCount = 0;
    }
};

namespace BSStaticTriShapeDB
{
// src: RTTI (class name)
class Builder
{
public:
    virtual ~Builder() throw();

    ObjectArena_FUN_141c87560 OutputDataA;      // 0x08
    ShapeMap_141c83380 ShapeMap;                // 0x40
};

// src: PC_PDB_2019 0x141c83380
Builder::~Builder() throw()
{
}

}
}   // namespace f4m_141c83380

// @f4 0x141c83580
namespace f4m_141c83580 {
// Temporary heap block that frees itself.
struct TempBuffer
{
    char* data;
};

void FUN_141b0ecc0(TempBuffer* buffer, uint32_t size, uint32_t alignment) throw();
void FUN_141b0ed40(TempBuffer* buffer) throw();

// Owns a TempBuffer for the lifetime of a scope.
struct ScopedTempBuffer : TempBuffer
{
    ScopedTempBuffer(uint32_t size, uint32_t alignment) { FUN_141b0ecc0(this, size, alignment); }
    ~ScopedTempBuffer() { FUN_141b0ed40(this); }
};

// Geometry source: vertex data, 16-bit index data and the vertex descriptor.
struct GeometrySource
{
    void* vertices;
    void* indices;    // 0x08
    uint64_t unk10;
    uint64_t vertexDesc;  // 0x18; the low four bits are the vertex size in dwords
};

struct GeometryBuilder
{
    bool FUN_141c83580(const GeometrySource* source, uint32_t vertexCount, uint32_t indexCount, void* userData);
};

bool FUN_141c83660(GeometryBuilder* builder, uint64_t vertexDesc, const char* data, uint32_t size,
                   uint32_t vertexCount, uint32_t indexCount, void* userData) throw();

// Packs the vertices and the indices into one block and builds from it.
bool GeometryBuilder::FUN_141c83580(const GeometrySource* source, uint32_t vertexCount, uint32_t indexCount,
                                    void* userData)
{
    uint32_t vertexBytes = (static_cast<uint32_t>(source->vertexDesc << 2) & 0x3C) * vertexCount;
    uint32_t indexBytes = indexCount * 2;
    uint32_t size = indexBytes + vertexBytes;
    ScopedTempBuffer buffer(size, 8);
    char* data = buffer.data;
    memcpy_s(data, vertexBytes, source->vertices, vertexBytes);
    memcpy_s(data + vertexBytes, indexBytes, source->indices, indexBytes);
    bool result = FUN_141c83660(this, source->vertexDesc, data, size, vertexCount, indexCount, userData);
    return result;
}
}   // namespace f4m_141c83580

// @f4 0x141c83660
namespace f4m_141c83660 {
struct Digest {
  unsigned char data[20];
};
extern void FUN_14296e990(Digest *, void *, unsigned);


namespace BSStaticTriShapeDB {
struct ShapeID {
  unsigned file, offset;
};
struct DataListElem {
  DataListElem *next;
  unsigned offset, vertexDescLow, vertexDescHigh, vertices, indexes;
  unsigned fileOffset, size;
  void *payload() { return this + 1; }
};
struct DataList {
  DataListElem *head;
  unsigned count;
  DataList() : head(0), count(0) {}
  DataList &operator=(const DataList &rhs) {
    head = rhs.head;
    count = rhs.count;
    return *this;
  }
};
struct BTEntry {
  Digest key;
  DataList value;
};
struct TreePage {
  BTEntry entries[20];
  TreePage *left;
  TreePage *right[20];
  unsigned count;
};
struct Promotion {
  BTEntry entry;
  TreePage *right;
  Promotion() : right(0) { memset(entry.key.data, 0, sizeof(entry.key.data)); }
};
struct NoOpFunctor {};
struct InsertResult {
  NoOpFunctor *visitor;
  unsigned added;
};
struct Tree {
  unsigned count, capacity;
  TreePage *root, *free;
  bool find(const Digest &, DataList &);
};
extern bool FUN_141c85fc0(TreePage *, const Digest &, DataList **);
inline bool Tree::find(const Digest &key, DataList &list) {
  DataList *found = &list;
  return root && FUN_141c85fc0(root, key, &found);
}
extern TreePage *FUN_141b13790(Tree *, unsigned);
extern bool FUN_141c85560(Tree *, TreePage *, unsigned &, Promotion &,
                          const Digest &, const DataList &, InsertResult &,
                          bool);
static inline TreePage *AllocatePage(Tree &tree) {
  TreePage *page = tree.free;
  if (page)
    tree.free = page->left;
  else {
    page = FUN_141b13790(&tree, 1024);
    tree.capacity += 20;
  }
  return page;
}
struct OutputArena {
  char state[56];
  DataListElem **FUN_141c8ca30();
};
class Builder {
  void *builderState;
  OutputArena OutputDataA;
  struct ShapeTree {
    void *allocator;
    Tree policy;
  } ShapeMap;
  unsigned OutFileID[3];
  unsigned __int64 TotalBytes;
  unsigned UniqueBytes, TotalShapes, UniqueShapes, CurrOffset;
  bool bLockedRenderer, bReadOnly;
  bool AddShape(unsigned __int64, void *, unsigned, unsigned, unsigned,
                ShapeID &);
};

// src: PC_PDB_2019 0x141c83660
bool Builder::AddShape(unsigned __int64 aVertexDesc, void *apSrc,
                       unsigned aDataSize, unsigned aTotalVertexes,
                       unsigned aTotalIndexes, ShapeID &aOutID) {
  const size_t payloadSize = aDataSize;
  Digest key;
  FUN_14296e990(&key, apSrc, aDataSize);
  DataList list;

  bool success = false, unique = true;
  if (ShapeMap.policy.find(key, list)) {
    for (DataListElem *elem = list.head; elem && unique; elem = elem->next) {
      if (aDataSize == elem->size &&
          memcmp(apSrc, elem->payload(), payloadSize) == 0) {
        aOutID.file = OutFileID[0];
        aOutID.offset = elem->fileOffset;
        unique = false;
        success = true;
      } else
        unique = true;
    }
  }
  if (unique && !bReadOnly) {
    DataListElem *elem = static_cast<DataListElem *>(
        MemoryManager::Instance().Allocate(sizeof(DataListElem) + payloadSize, 0, false));
    DataListElem **slot = OutputDataA.FUN_141c8ca30();
    if (slot)
      *slot = elem;
    aOutID.file = OutFileID[0];
    aOutID.offset = elem->fileOffset = CurrOffset;
    elem->size = aDataSize;
    elem->offset = CurrOffset;
    elem->vertexDescLow = static_cast<unsigned>(aVertexDesc);
    elem->vertexDescHigh = static_cast<unsigned>(aVertexDesc >> 32);
    elem->vertices = aTotalVertexes;
    elem->indexes = aTotalIndexes;
    memcpy_s(elem->payload(), payloadSize, apSrc, payloadSize);
    elem->next = list.head;
    list.head = elem;
    ++list.count;
    Tree &tree = ShapeMap.policy;
    if (!tree.root) {
      TreePage *page = AllocatePage(tree);
      page->count = 0;
      tree.root = page;
      tree.root->left = 0;
    }
    TreePage *root = tree.root;
    NoOpFunctor visitor;
    Promotion promoted;
    unsigned split = 0;
    InsertResult result = {&visitor, 1};
    FUN_141c85560(&tree, root, split, promoted, key, list, result, false);
    if (split) {
      TreePage *page = AllocatePage(tree);
      page->count = 1;
      page->left = root;
      memcpy_s(&page->entries[0].key, sizeof(Digest), &promoted.entry.key,
               sizeof(Digest));
      page->entries[0].value = promoted.entry.value;
      page->right[0] = promoted.right;
      tree.root = page;
    }
    tree.count += result.added;
    ++UniqueShapes;
    UniqueBytes += aDataSize;
    CurrOffset += aDataSize;
    success = true;
  }
  if (success) {
    ++TotalShapes;
    ++TotalBytes;
  }
  return success;
}
} // namespace BSStaticTriShapeDB
}   // namespace f4m_141c83660

// @f4 0x141c83bc0
namespace f4m_141c83bc0 {
extern uint32_t DAT_1438cce00;      // memory manager initialization state (2 = ready)

extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(void* manager, uint32_t* state) throw();

struct Block_141c83bc0
{
    char* begin;        // 0x00
    char* end;          // 0x08
    void* unk10;        // 0x10
    void* owner;        // 0x18
    uint32_t count;     // 0x20
    uint32_t pad24;
    char payload[1];    // 0x28
};

Block_141c83bc0* FUN_141c83bc0(void* owner, uint32_t first, uint32_t second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Block_141c83bc0* block = (Block_141c83bc0*)DAT_1438cc980.Allocate((size_t)second + 0x28 + first, 0x10, true);
    if (block)
    {
        block->begin = block->payload;
        block->end = block->begin + first;
        block->unk10 = 0;
        block->owner = owner;
        block->count = 1;
        return block;
    }
    return 0;
}
}   // namespace f4m_141c83bc0

// @f4 0x141c83c60
namespace f4m_141c83c60 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct SharedResource
{
    const void* operations;
    void* data;
    SharedResource* parent;
    void* metadata;
    long references;
};

SharedResource* FUN_141c83c60(SharedResource* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    SharedResource* resource = static_cast<SharedResource*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(SharedResource), 16, true));
    if (resource)
    {
        resource->operations = source->operations;
        resource->data = source->data;
        resource->parent = source;
        resource->metadata = source->metadata;
        resource->references = 1;
        _InterlockedIncrement(&source->references);
        return resource;
    }
    return resource;
}
}   // namespace f4m_141c83c60
