// src/f4staging/f4blk_142830000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>

// @f4 0x14283e650
namespace f4m_14283e650 {
class BSShaderMaterial {
public:
    virtual ~BSShaderMaterial();
    virtual void v1();
    virtual void v2();
    // vtable slot 3 (+0x18): listing calls with (edx = 0, r8b = 1) and compares the 32-bit eax return values
    virtual unsigned int ComputeCRC32(unsigned int aiSrcHash, bool abTextures);
};

class BSShaderProperty : public NiRefObject {
public:
    char pad10[0x58 - sizeof(NiRefObject)];
    BSShaderMaterial* pMaterial;
};

class NiAlphaProperty : public NiRefObject {
public:
    enum AlphaFunction {
        ALPHA_ONE
    };
    enum TestFunction {
        TEST_ALWAYS
    };

    char pad10[0x28 - sizeof(NiRefObject)];
    unsigned short usFlags;
    unsigned char ucTestRef;

    bool GetAlphaBlending() const { return (usFlags & 0x1) != 0; }
    AlphaFunction GetSrcBlendMode() const { return static_cast<AlphaFunction>((usFlags >> 1) & 0xf); }
    AlphaFunction GetDestBlendMode() const { return static_cast<AlphaFunction>((usFlags >> 5) & 0xf); }
    bool GetAlphaTesting() const { return ((usFlags >> 9) & 0x1) != 0; }
    TestFunction GetTestMode() const { return static_cast<TestFunction>((usFlags >> 10) & 0x7); }
};

class BSTriShape : public NiRefObject {
public:
    char pad10[0x130 - sizeof(NiRefObject)];
    NiAlphaProperty* spAlphaProperty;
    BSShaderProperty* spShaderProperty;
};

class BSMeshCombiner {
public:
    static bool MaterialsCompatible(const BSTriShape* apShape0, const BSTriShape* apShape1);
};

// src: PC_PDB_2019 0x14283e650
bool BSMeshCombiner::MaterialsCompatible(const BSTriShape* apShape0, const BSTriShape* apShape1)
{
    if (apShape0->spShaderProperty->pMaterial->ComputeCRC32(0, true) !=
        apShape1->spShaderProperty->pMaterial->ComputeCRC32(0, true))
        return false;

    const NiAlphaProperty* pAlpha0 = apShape0->spAlphaProperty;
    const NiAlphaProperty* pAlpha1 = apShape1->spAlphaProperty;
    if (pAlpha0) {
        if (!pAlpha1) {
        incompat:
            return false;
        }
        if (pAlpha0->GetAlphaTesting() != pAlpha1->GetAlphaTesting())
            return false;
        if (pAlpha0->GetAlphaTesting() &&
            (pAlpha0->ucTestRef != pAlpha1->ucTestRef || pAlpha0->GetTestMode() != pAlpha1->GetTestMode()))
            return false;
        if (pAlpha0->GetAlphaBlending() != pAlpha1->GetAlphaBlending())
            return false;
        if (pAlpha0->GetAlphaBlending() &&
            (pAlpha0->GetSrcBlendMode() != pAlpha1->GetSrcBlendMode() ||
             pAlpha0->GetDestBlendMode() != pAlpha1->GetDestBlendMode()))
            return false;
    } else if (pAlpha1) {
        // Listing +0x00ed..+0x00f2 emits `test rdx, rdx; jne +0xe9; mov al, 1`, sharing the single
        // `xor al, al; jmp +0xf4` block at +0x00e9; plain `return false` here falls through `je +0xf6`
        // into a non-whole block (13 B <= 20 B tail-merge threshold) and duplicates `xor al, al; jmp`.
        goto incompat;
    }
    return true;
}
}   // namespace f4m_14283e650

// @f4 0x14283e780
namespace f4m_14283e780 {
class BSLeafAnimNode;
class BSMeshLODTriShape;
class BSFadeNode;
class BSTriShape;

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVisitControl_Continue = 0,
        BSVisitControl_Stop = 1,
        BSVisitControl_StopRecurse = 2
    };
}

class NiAVObject : public NiRefObject
{
public:
    virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual BSFadeNode* IsFadeNode();
    virtual void v07(); virtual void v08(); virtual void v09();
    virtual BSTriShape* IsTriShape();
};

class BSTriShape : public NiAVObject
{
public:
    BSFixedString kName;
    void* pControllers;
    void* pExtraData;
    uint64_t unk28;
    void* pParent;
    uint64_t unk38;
    NiTransform kLocal;
    NiTransform kWorld;
    NiTransform kPreviousWorld;
    NiPoint3 kWorldBoundCenter;
    float fWorldBoundRadius;
    uint64_t unk110;
    uint64_t unk118;
    NiPoint3 kModelBoundCenter;
    float fModelBoundRadius;
    void* pAlphaProperty;
    void* pShaderProperty;
    void* pSkinInstance;
    void* pRendererData;
    uint64_t uiVertexDesc;
    uint8_t ucType;
    uint8_t bRegistered;
    uint16_t unk15A;
    uint32_t unk15C;
    uint32_t uiNumTriangles;
};

class BSFadeNode : public NiAVObject
{
public:
    virtual void v0b(); virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
    virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v3a(); virtual void v3b();
    virtual void v3c(); virtual void v3d(); virtual void v3e(); virtual void v3f();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual BSLeafAnimNode* IsLeafAnimNode();
};

class BSMeshCombiner
{
public:
    void AddTriShape(BSTriShape* apShape, bool abFlag, uint16_t ausFlags, uint32_t auiNumTris, uint32_t auiStartTri, BSLeafAnimNode* apAnimNode, uint32_t* apuiOut);
    void AddLODTriShape(BSMeshLODTriShape* apShape, bool abFlag, BSLeafAnimNode* apAnimNode);
};

struct BSMeshCombiner_LeafGeometryVisitor
{
    bool& rbFlag;
    BSLeafAnimNode*& rpAnimNode;
    BSMeshCombiner* const& rpCombiner;
    uint32_t& ruiCount;
};

BSVisit::BSVisitControl FUN_14283f9c0(BSLeafAnimNode* apNode, const BSMeshCombiner_LeafGeometryVisitor& arVisitor);

struct lambda_54fc6ccbc9d5f7f52cf768c3a8d4082c
{
    BSMeshCombiner* pCombiner;
    bool& rbFlag;
    uint32_t& ruiCount;

    BSVisit::BSVisitControl operator()(NiAVObject* ap3D) const;
};

// src: PC_PDB_2019 0x14283e780
BSVisit::BSVisitControl lambda_54fc6ccbc9d5f7f52cf768c3a8d4082c::operator()(NiAVObject* ap3D) const
{
    BSVisit::BSVisitControl eRet = BSVisit::BSVisitControl_Continue;
    if (BSFadeNode* pFadeNode = ap3D->IsFadeNode())
    {
        if (BSLeafAnimNode* pAnimNode = pFadeNode->IsLeafAnimNode())
        {
            eRet = BSVisit::BSVisitControl_StopRecurse;
            BSMeshCombiner_LeafGeometryVisitor kVisitor = { rbFlag, pAnimNode, pCombiner, ruiCount };
            FUN_14283f9c0(pAnimNode, kVisitor);
        }
    }
    else if (BSTriShape* pTriShape = ap3D->IsTriShape())
    {
        if (pTriShape->ucType == 5)
        {
            pCombiner->AddLODTriShape(reinterpret_cast<BSMeshLODTriShape*>(pTriShape), rbFlag, 0);
        }
        else
        {
            pCombiner->AddTriShape(pTriShape, rbFlag, 0, pTriShape->uiNumTriangles, 0, 0, 0);
        }
        ++ruiCount;
    }
    return eRet;
}
}   // namespace f4m_14283e780

// @f4 0x14283e890
namespace f4m_14283e890 {
struct Handler;
struct Target {
    char pad[0x158];
    uint8_t kind;
    char pad2[7];
    uint32_t amount;
};

struct Source {
    virtual void Vfunc0();
    virtual void Vfunc1();
    virtual void Vfunc2();
    virtual void Vfunc3();
    virtual void Vfunc4();
    virtual void Vfunc5();
    virtual void Vfunc6();
    virtual void Vfunc7();
    virtual void Vfunc8();
    virtual void Vfunc9();
    virtual Target* GetTarget();
};

void FUN_14283b5a0(Handler* handler, Target* target, uint8_t mode, void* arg);
void FUN_14283b090(Handler* handler, Target* target, uint8_t mode, void* arg, uint32_t amount, uint32_t zero, void* extra, void* none);

struct Captures {
    uint8_t* mode;
    void** arg;
    Handler** handler;
    int* counter;
};

int FUN_14283e890(Captures* c, Source* source) {
    Target* target = source->GetTarget();
    if (target) {
        if (target->kind == 5)
            FUN_14283b5a0(*c->handler, target, *c->mode, *c->arg);
        else
            FUN_14283b090(*c->handler, target, *c->mode, 0, target->amount, 0, *c->arg, 0);
        ++*c->counter;
    }
    return 0;
}
}   // namespace f4m_14283e890

// @f4 0x14283e940
namespace f4m_14283e940 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14283e940(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14283e940

// @f4 0x14283e9c0
namespace f4m_14283e9c0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14283e9c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14283e9c0

// @f4 0x14283ea50
namespace f4m_14283ea50 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_14283ea50(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14283ea50

// @f4 0x14283ea70
namespace f4m_14283ea70 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_14283ea70(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14283ea70

// @f4 0x14283eac0
namespace f4m_14283eac0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14283eac0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14283eac0

// @f4 0x14283eae0
namespace f4m_14283eae0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_14283eae0(void* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14283eae0

// @f4 0x14283eb10
namespace f4m_14283eb10 {
extern void FUN_14283ebd0(void* self, void* a2, void* arg, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_14283eb10(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    FUN_14283ebd0(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_14283eb10

// @f4 0x14283eb70
namespace f4m_14283eb70 {
extern void FUN_14283ecb0(void* self, void* a2, void* arg, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_14283eb70(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    FUN_14283ecb0(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x40);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_14283eb70

// @f4 0x14283ebd0
namespace f4m_14283ebd0 {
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
void FUN_14283ebd0(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                FUN_14283ebd0(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            FUN_14283ebd0(owner, child, context, release);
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
}   // namespace f4m_14283ebd0

// @f4 0x14283ecb0
namespace f4m_14283ecb0 {
struct Node_14283ecb0 {
    uint8_t unk00[0x40];
    union {
        Node_14283ecb0* children[5];
        Node_14283ecb0* next;
    };
    uint32_t count;
};

struct Tree_14283ecb0;
extern "C" void FUN_141b138c0(Tree_14283ecb0* self, void* node);

struct Tree_14283ecb0 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_14283ecb0* root;
    Node_14283ecb0* freeList;

    void FUN_14283ecb0(Node_14283ecb0*& nodeRef, void* scratch, bool releaseMem);
};

void Tree_14283ecb0::FUN_14283ecb0(Node_14283ecb0*& nodeRef, void* scratch, bool releaseMem) {
    Node_14283ecb0* node = nodeRef;
    if (node != nullptr) {
        uint32_t n = node->count;
        if (n != 0) {
            Node_14283ecb0** p = node->children;
            do {
                FUN_14283ecb0(*p, scratch, releaseMem);
                ++p;
            } while (--n != 0);
            FUN_14283ecb0(*p, scratch, releaseMem);
        }
        if (releaseMem) {
            FUN_141b138c0(this, node);
            cap -= 4;
            nodeRef = nullptr;
            return;
        }
        node->next = freeList;
        node->count = 0;
        freeList = node;
        nodeRef = nullptr;
        return;
    }
    nodeRef = nullptr;
}
}   // namespace f4m_14283ecb0

// @f4 0x14283ede0
namespace f4m_14283ede0 {
struct BSTObjectArenaScrapAlloc {
    void* arena;
};
struct MeshOffsetsEntry {
    const void *key;
    unsigned short value;
    MeshOffsetsEntry() : key(0), value(0) {}
    MeshOffsetsEntry& operator=(const MeshOffsetsEntry& rhs) {
        key = rhs.key;
        value = rhs.value;
        return *this;
    }
};

extern bool FUN_14283eed0(void *self, void *apNode, unsigned &aruiHeightModified,
    void *arAccum, const void *const &arKey, unsigned short const &arValue,
    void *arPreviousValue, bool abRequireUnique);
extern void *FUN_141b138a0(BSTObjectArenaScrapAlloc const *self, unsigned auiSize);

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<const void *, unsigned short, MeshOffsetsEntry,
                       BSTObjectArenaScrapAlloc, 128, false> MeshOffsetsTree;
template <>
class BSTBTreePolicy<const void *, unsigned short, MeshOffsetsEntry,
                     BSTObjectArenaScrapAlloc, 128, false> : public BSTObjectArenaScrapAlloc {
    typedef MeshOffsetsEntry Entry;
    struct Node {
        Entry keys[4];
        Node *children[5];
        unsigned size;
    };
    struct EntryAccum { Entry entry; Node *right; EntryAccum() : right(0) {} };
    template <class Visitor> struct PreviousValueInvokedDetect {
        Visitor &visitor;
        unsigned countAdded;
        PreviousValueInvokedDetect(Visitor& previous) : visitor(previous), countAdded(1) {}
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node *pRoot, *pAvailNodes;
    template <class Visitor>
    bool InsertEntry(Node *&arpNode, const void *const &arKey, const unsigned short &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x14283ede0
bool MeshOffsetsTree::InsertEntry(Node *&arpNode, const void *const &arKey, const unsigned short &arValue,
                          unsigned short &arPreviousValue, bool abRequireUnique)
{
    Node *oldRoot = arpNode;
    EntryAccum accum;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<unsigned short> pvhid(arPreviousValue);
    bool inserted = FUN_14283eed0(this, oldRoot, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(FUN_141b138a0(this, 128));
            uiAllocatedSize += 4;
        }
        root->size = 1;
        root->children[0] = oldRoot;
        root->keys[0] = accum.entry;
        root->children[1] = accum.right;
        arpNode = root;
    }
    uiActiveEntry += pvhid.countAdded;
    return inserted;
}
}   // namespace f4m_14283ede0

// @f4 0x14283eed0
namespace f4m_14283eed0 {
typedef unsigned __int64 Key;
typedef unsigned short Value;
struct TreeEntry {
  Key key;
  Value value;
  TreeEntry() : key(0), value(0) {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct TreePage {
  TreeEntry records[4];
  TreePage *children[5];
  unsigned count;
};
struct Tree;
struct Promotion {
  TreeEntry entry;
  TreePage *right;
  Promotion() : right(0) {}
};
struct InsertResult {
  Value *previous;
  unsigned added;
};
extern void FUN_142840b60(Promotion *, TreePage *, unsigned);
extern void FUN_142840fc0(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *FUN_1428410b0(Tree *);
inline void putEntry(TreePage *page, unsigned index, const Promotion &p) {
  new (page->records + index) TreeEntry(p.entry);
  page->children[index + 1] = p.right;
}
extern void FUN_142841540(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool FUN_14283eed0(Tree *tree, TreePage *page, unsigned &split,
                   Promotion &promoted, const Key &key, const Value &value,
                   InsertResult &result, bool unique) {
  unsigned index = 0;
  unsigned count = page->count;
  unsigned first = 0, last = count;
  if (count) {
    do {
      unsigned mid = (first + last) / 2;
      if (key <= page->records[mid].key)
        last = mid;
      else
        first = mid + 1;
    } while (first < last);
    if (last < count && page->records[last].key == key) {
      *result.previous = page->records[last].value;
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
    bool success = FUN_14283eed0(tree, page->children[last], split, next, key,
                                 value, result, unique);
    if (!split)
      return success;
  } else {
    next.entry.key = key;
    next.entry.value = value;
    split = 1;
  }
  if (count < 4) {
    FUN_142841540(page, last, count);
    putEntry(page, last, next);
    page->count = count + 1;
    split = 0;
  } else {
    TreePage *right = FUN_1428410b0(tree);
    if (last < 2) {
      FUN_142840b60(&promoted, page, 1);
      unsigned move = 1 - last;
      if (move) {
        size_t bytes = move * sizeof(TreeEntry);
        memmove_s(page->records + last + 1, bytes, page->records + last, bytes);
        bytes = move * sizeof(TreePage *);
        memmove_s(page->children + 2 + last, bytes, page->children + 1 + last,
                  bytes);
      }
      putEntry(page, last, next);
      memcpy_s(right->records, 2 * sizeof(TreeEntry), page->records + 2,
               2 * sizeof(TreeEntry));
      memcpy_s(right->children + 1, 2 * sizeof(TreePage *), page->children + 3,
               2 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 2;
      if (distance) {
        FUN_142840b60(&promoted, page, 2);
        FUN_142840fc0(right, 0, page, 3, distance - 1);
        putEntry(right, distance - 1, next);
        index = distance;
      } else
        promoted = next;
      if (index < 2)
        FUN_142840fc0(right, index, page, 2 + index, 2 - index);
    }
    page->count = 2;
    right->count = 2;
    right->children[0] = promoted.right;
    promoted.right = right;
  }
  return true;
}
}   // namespace f4m_14283eed0
