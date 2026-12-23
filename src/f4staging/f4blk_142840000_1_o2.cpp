// src/f4staging/f4blk_142840000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x142841060
namespace f4m_142841060 {
extern void* FUN_141b138a0(void* pool, uint32_t size);

void* FUN_142841060(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(FUN_141b138a0(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_142841060

// @f4 0x1428410b0
namespace f4m_1428410b0 {
extern void* FUN_141b138a0(void* pool, uint32_t size);

void* FUN_1428410b0(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x40);
    } else {
        node = static_cast<uint8_t*>(FUN_141b138a0(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 4;
    }
    *reinterpret_cast<void**>(node + 0x40) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_1428410b0

// @f4 0x142841100
namespace f4m_142841100 {
// Does nothing (an empty override or callback).
void FUN_142841100()
{
}
}   // namespace f4m_142841100

// @f4 0x142841110
namespace f4m_142841110 {
// Does nothing (an empty override or callback).
void FUN_142841110()
{
}
}   // namespace f4m_142841110

// @f4 0x142841120
namespace f4m_142841120 {
float FUN_142841120(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x1c8);
}
}   // namespace f4m_142841120

// @f4 0x142841130
namespace f4m_142841130 {
// Returns the pointer it is given (identity).
void* FUN_142841130(void* object)
{
    return object;
}
}   // namespace f4m_142841130

// @f4 0x142841140
namespace f4m_142841140 {
// FUN_142841140: hands its argument back unchanged.
void* FUN_142841140(void* self)
{
    return self;
}
}   // namespace f4m_142841140

// @f4 0x142841150
namespace f4m_142841150 {
void* FUN_142841150(void* self) {
    return self;
}
}   // namespace f4m_142841150

// @f4 0x142841160
namespace f4m_142841160 {
void* FUN_142841160(void* self) {
    return self;
}
}   // namespace f4m_142841160

// @f4 0x142841170
namespace f4m_142841170 {
void* FUN_142841170(void* self) {
    return self;
}
}   // namespace f4m_142841170

// @f4 0x142841180
namespace f4m_142841180 {
struct UnkObject {
    void* unk00;
};

void* FUN_142841180(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_142841180

// @f4 0x142841190
namespace f4m_142841190 {
struct Object_142841190
{
    void* FUN_142841190(uint32_t index) const;

    uint8_t unk00[0x30];
    void* items[1]; // 0x30
};

// Returns the item at the index.
void* Object_142841190::FUN_142841190(uint32_t index) const
{
    return items[index];
}
}   // namespace f4m_142841190

// @f4 0x1428411a0
namespace f4m_1428411a0 {
struct Object_1428411a0
{
    void* FUN_1428411a0(uint32_t index) const;

    uint8_t unk00[0x40];
    void* items[1]; // 0x40
};

// Returns the item at the index.
void* Object_1428411a0::FUN_1428411a0(uint32_t index) const
{
    return items[index];
}
}   // namespace f4m_1428411a0

// @f4 0x1428411b0
namespace f4m_1428411b0 {
struct Object_1428411b0 {
    char pad00[0x170];
    uint32_t values[1];  // 170
};

// Returns entry index of the array at +0x170.
uint32_t FUN_1428411b0(Object_1428411b0* object, uint32_t index)
{
    return object->values[index];
}
}   // namespace f4m_1428411b0

// @f4 0x1428411c0
namespace f4m_1428411c0 {
struct UnkObject {
    void* unk00;
};

void* FUN_1428411c0(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_1428411c0

// @f4 0x1428411d0
namespace f4m_1428411d0 {
float FUN_1428411d0(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x1c4);
}
}   // namespace f4m_1428411d0

// @f4 0x1428411e0
namespace f4m_1428411e0 {
struct Object_1428411e0
{
    void* FUN_1428411e0(uint32_t index) const;

    uint8_t unk00[0x30];
    void* items[1]; // 0x30
};

// Returns the item at the index.
void* Object_1428411e0::FUN_1428411e0(uint32_t index) const
{
    return items[index + 1];
}
}   // namespace f4m_1428411e0

// @f4 0x1428411f0
namespace f4m_1428411f0 {
struct Object_1428411f0
{
    void* FUN_1428411f0(uint32_t index) const;

    uint8_t unk00[0x40];
    void* items[1]; // 0x40
};

// Returns the item at the index.
void* Object_1428411f0::FUN_1428411f0(uint32_t index) const
{
    return items[index + 1];
}
}   // namespace f4m_1428411f0

// @f4 0x142841200
namespace f4m_142841200 {
extern char DAT_1438c92c0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_142841200() const;
};

const void* BGSProcedureRangeExecState::FUN_142841200() const
{
    return &DAT_1438c92c0;
}
}   // namespace f4m_142841200

// @f4 0x142841210
namespace f4m_142841210 {
extern char DAT_1438c92c4;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_142841210() const;
};

const void* BGSProcedureRangeExecState::FUN_142841210() const
{
    return &DAT_1438c92c4;
}
}   // namespace f4m_142841210

// @f4 0x142841220
namespace f4m_142841220 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142841220(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142841220

// @f4 0x142841230
namespace f4m_142841230 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142841230(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142841230

// @f4 0x142841240
namespace f4m_142841240 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142841240(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142841240

// @f4 0x142841250
namespace f4m_142841250 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142841250(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142841250

// @f4 0x142841260
namespace f4m_142841260 {
void* FUN_142841260(void* self) {
    return self;
}
}   // namespace f4m_142841260

// @f4 0x142841270
namespace f4m_142841270 {
// Stand-in for the object whose 16-bit field at +0x08 is read.
struct WordTarget08 {
    uint32_t unk00;  // +0x00
    uint32_t unk04;  // +0x04
    uint16_t word08; // +0x08
};

uint16_t FUN_142841270(WordTarget08* self)
{
    return self->word08;
}
}   // namespace f4m_142841270

// @f4 0x142841280
namespace f4m_142841280 {
void FUN_142841280(unsigned __int64* destination, const unsigned __int64* source)
{
    *destination = *source;
}
}   // namespace f4m_142841280

// @f4 0x142841290
namespace f4m_142841290 {
// A pointer at +0x0 and a 16-bit value at +0x8.
struct PointerAndShort_142841290
{
	void* m_pointer;        // 00
	unsigned short m_value;  // 08

	void FUN_142841290(void* a_pointer, unsigned short a_value);
};

// Sets both.
void PointerAndShort_142841290::FUN_142841290(void* a_pointer, unsigned short a_value)
{
	m_pointer = a_pointer;
	m_value = a_value;
}
}   // namespace f4m_142841290

// @f4 0x1428412a0
namespace f4m_1428412a0 {
void FUN_1428412d0();

void FUN_1428412a0(void)
{
    FUN_1428412d0();
    return;
}
}   // namespace f4m_1428412a0

// @f4 0x1428412b0
namespace f4m_1428412b0 {
void FUN_14283f5f0(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void FUN_1428412b0(void* first, void* second, void* third, void* fourth)
{
    FUN_14283f5f0(first, second, third, fourth, 1);
}
}   // namespace f4m_1428412b0

// @f4 0x1428412d0
namespace f4m_1428412d0 {
struct TreeNode_1428412d0 {
    uint64_t keys[6];
    TreeNode_1428412d0* children[7];
    uint32_t keyCount;
};

struct TreeSplit_1428412d0 {
    uint64_t key;
    TreeNode_1428412d0* right;
    TreeSplit_1428412d0() : right(0) {}
};

struct TreePosition_1428412d0 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_1428412d0(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_1428412d0;
void* FUN_141b138a0(Tree_1428412d0* tree, uint32_t blockSize);
bool FUN_14283f230(Tree_1428412d0* tree, TreeNode_1428412d0* node, uint32_t& splitNeeded,
                   TreeSplit_1428412d0& split, const uint64_t& key, const uint64_t& value,
                   TreePosition_1428412d0& position, bool replace);

struct Tree_1428412d0 {
    uint64_t unk00;
    uint32_t count;
    uint32_t capacity;
    TreeNode_1428412d0* root;
    TreeNode_1428412d0* freeList;

    TreeNode_1428412d0* AllocNode() {
        TreeNode_1428412d0* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_1428412d0*)FUN_141b138a0(this, 0x80);
            capacity += 6;
        }
        return node;
    }
};

bool FUN_1428412d0(Tree_1428412d0* tree, const uint64_t& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_1428412d0* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_1428412d0* oldRoot = tree->root;
    TreeSplit_1428412d0 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_1428412d0 position(&found);
    bool inserted = FUN_14283f230(tree, oldRoot, splitNeeded, split, key, value, position, true);
    if (splitNeeded) {
        TreeNode_1428412d0* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_1428412d0

// @f4 0x1428414d0
namespace f4m_1428414d0 {
// Shifts the slots above index up by one in both 64-bit arrays.
void FUN_1428414d0(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_1428414d0

// @f4 0x142841540
namespace f4m_142841540 {
// One stored entry of the node: a 64-bit key and a small payload.  src: reasoned name
struct NodeEntry
{
    uint64_t m_uKey;    // 0x00
    uint32_t m_uValue;  // 0x08
    uint32_t m_uPad;    // 0x0C
};

// A four-entry node of the tree: the entries, the child pointers and the live
// entry count.  src: reasoned name
struct TreeNode
{
    NodeEntry m_kEntries[4];  // 0x00
    void* m_apChildren[5];    // 0x40
    uint32_t m_uCount;        // 0x68
};

// Opens one slot at pos: the entries from pos on and the child pointers from
// pos+1 on move one place to the right.  src: reasoned name
void FUN_142841540(TreeNode* self, uint32_t pos, uint32_t count)
{
    uint32_t n = count - pos;
    if (n == 0)
        return;

    memmove_s(&self->m_kEntries[pos] + 1, n * sizeof(NodeEntry),
              &self->m_kEntries[pos], n * sizeof(NodeEntry));

    void** child = self->m_apChildren + pos + 1;
    void** dest = self->m_apChildren + pos + 2;
    memmove_s(dest, n * sizeof(void*), child, n * sizeof(void*));
}
}   // namespace f4m_142841540

// @f4 0x142841880
namespace f4m_142841880 {
extern "C" void* FUN_1427d2570(void* self);
extern "C" void FUN_1428420c0(void* self, void* pair);

struct Cls_142841880 {
    uint8_t unk00[0x10];
};

extern "C" void FUN_142841880(Cls_142841880* self, void* arg)
{
    void* res = FUN_1427d2570(self);
    if (res != nullptr) {
        void* tmp[2];
        tmp[0] = arg;
        tmp[1] = res;
        FUN_1428420c0(self, tmp);
    }
}
}   // namespace f4m_142841880

// @f4 0x1428418d0
namespace f4m_1428418d0 {
struct Scratch_1428418d0 {
    void* value;
};
void* FUN_142841f30(void* object, Scratch_1428418d0* scratch);

// Calls FUN_142841f30 with a scratch output it does not read back.
void* FUN_1428418d0(void* object)
{
    Scratch_1428418d0 scratch;
    return FUN_142841f30(object, &scratch);
}
}   // namespace f4m_1428418d0

// @f4 0x142841930
namespace f4m_142841930 {
class NiProperty {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;     // 0x08
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <class T>
class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() throw()
    {
        T* p = m_pObject;
        if (p && AtomicDecrement(&p->m_uiRefCount) == 0)
            p->DeleteThis();
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray() throw();
    void Clear() throw()
    {
        if (data)
        {
            uint32_t n = size;
            if (n != 0)
            {
                T* e = (T*)data;
                uint64_t i = n;
                do {
                    e->~T();
                    ++e;
                    --i;
                } while (i != 0);
            }
            Deallocate();
            size = 0;
        }
    }
};

class BSMaterialObject
{
public:
    virtual ~BSMaterialObject() throw();
    char DirectionalData[0x30];         // 0x08
    BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator> PropertyA;   // 0x38
};

// src: PC_PDB_2019 0x142841930
BSMaterialObject::~BSMaterialObject() throw()
{
    PropertyA.Clear();
}
}   // namespace f4m_142841930

// @f4 0x1428419b0
namespace f4m_1428419b0 {
class BSMaterialObject;

void FUN_1428419b0(BSMaterialObject*)
{
}
}   // namespace f4m_1428419b0

// @f4 0x1428419c0
namespace f4m_1428419c0 {
namespace BSMultiIndexTriShapeUtils {

static inline float FastFloor(float value)
{
    float whole = static_cast<float>(static_cast<int>(value));
    if (!(value - whole >= 0.0f))
        whole -= 1.0f;
    return whole;
}

// src: PC_PDB_2019 0x1428419c0
unsigned int VectorToHash(const NiPoint3& arVector, float afThreshold)
{
    float fx = arVector.x * 0.5f + 0.5f;
    float fy = arVector.y * 0.5f + 0.5f;
    float fz = arVector.z * 0.5f + 0.5f;

    unsigned int x = static_cast<unsigned int>(static_cast<int>(FastFloor(fx * 63.0f)));
    unsigned int y = static_cast<unsigned int>(static_cast<int>(FastFloor(fy * 63.0f)));
    unsigned int z = static_cast<unsigned int>(static_cast<int>(FastFloor(fz * 63.0f)));
    unsigned int w = static_cast<unsigned int>(static_cast<int>(FastFloor(afThreshold)));

    return (((((w << 6) | z) << 6) | y) << 6) | x;
}

} // namespace BSMultiIndexTriShapeUtils
}   // namespace f4m_1428419c0

// @f4 0x142841b60
namespace f4m_142841b60 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void FUN_14010d0b0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_142841b60(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_142841b60

// @f4 0x142841bf0
namespace f4m_142841bf0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_142841bf0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142841bf0

// @f4 0x142841c10
namespace f4m_142841c10 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_142841c10(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142841c10

// @f4 0x142841c40
namespace f4m_142841c40 {
class BSShaderProperty
{
public:
    void SetFlag(uint32_t flag, bool value);

    char pad00[0x48];
    void* extra;                // 0x48
};

struct Geometry_142841c40
{
    char pad00[0x1c0];
    BSShaderProperty* property; // 0x1c0
};

struct Context_142841c40
{
    Geometry_142841c40* geometry;   // 0x00
    void* extra;                    // 0x08
};

class Item_142841c40
{
public:
    virtual void v0();
    virtual void v1();
    virtual const void* GetType();      // 0x10
};

extern char DAT_146721908[];
void FUN_1428be1c0(Geometry_142841c40* geometry, Item_142841c40* item);

struct ItemArray_142841c40
{
    Item_142841c40** data;      // 0x00
    uint32_t pad08;
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Item_142841c40** begin() { return size == 0 ? 0 : data; }
    Item_142841c40** end() { return size == 0 ? 0 : data + size; }

    int FUN_142841c40(Context_142841c40* ctx);
};

int ItemArray_142841c40::FUN_142841c40(Context_142841c40* ctx)
{
    Item_142841c40** it = begin();
    Item_142841c40** last = end();
    for (; it != last; ++it)
    {
        Item_142841c40* item = *it;
        if (item && item->GetType() == (const void*)DAT_146721908)
        {
            FUN_1428be1c0(ctx->geometry, *it);
            ctx->geometry->property->extra = ctx->extra;
            ctx->geometry->property->SetFlag(0x1a, true);
        }
    }
    return 1;
}
}   // namespace f4m_142841c40

// @f4 0x142841cf0
namespace f4m_142841cf0 {
class Object;

struct Member38_Object
{
	char data[0x8];
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	char pad08[0x30];
	Member38_Object k38;
};

void FUN_142841c40(void*, unsigned __int64);

void FUN_142841cf0(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->V1();
	FUN_142841c40(&apThis->k38, auiArg1);
}
}   // namespace f4m_142841cf0

// @f4 0x142841d20
namespace f4m_142841d20 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a160, DAT_1467331d0, DAT_1467331c0, DAT_1467336a8,
    DAT_146721908;
// The enclosing geometry query selects this category.
enum MemoryCategory { Geometry = 0x24 };
extern __declspec(thread) MemoryCategory DAT_146a8c9c0;
struct MemoryContextScope {
  MemoryCategory previous;
  MemoryContextScope(MemoryCategory id) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = id;
  }
  ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};
struct NiNode;
struct BSTriShape;
struct NiObject {
  virtual ~NiObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
};
struct NiAVObject : NiObject {
  virtual const NiNode *AsConstNode() const;
  virtual NiNode *AsNode();
  virtual void *AsSwitchNode();
  virtual void *AsFadeNode();
  virtual void *AsMultiBoundNode();
  virtual void *AsGeometry();
  virtual void *AsTriStrips();
  virtual BSTriShape *AsTriShape();
};
inline bool isType(const NiObject *p, const NiRTTI &t) {
  if (!p)
    return false;
  return p->GetRTTI() == &t;
}
struct NiNode : NiAVObject {
  char sceneData[0x120];
  NiAVObject **children;
  unsigned short capacity, size;
  NiAVObject *childAt(unsigned i) const { return children[i]; }
};
struct NiAlphaProperty {
  char property[0x28];
  unsigned short flags;
};
struct BSShaderProperty : NiObject {
  char propertyData[0x28];
  unsigned __int64 flags;
};
struct BSTriShape : NiAVObject {
  char geometry[0x128];
  NiAlphaProperty *alpha;
  BSShaderProperty *shader;
};

enum VisitResult { Continue, Stop };
struct GeometryVisit {
  float direction[3], cosine;
  bool *found;
  VisitResult operator()(NiAVObject *object) const {
    BSTriShape *shape = object->AsTriShape();
    bool tri = isType(shape, DAT_145c0a160);
    bool multi = isType(shape, DAT_1467331d0);
    bool lod = isType(shape, DAT_1467331c0);
    bool lodMulti = isType(shape, DAT_1467336a8);
    bool decal = false, alphaTest = false, blend = false;
    if (shape && (tri || multi || lod || lodMulti)) {
      BSShaderProperty *shader = shape->shader;
      bool lighting = isType(shader, DAT_146721908);
      if ((shader->flags & (1ull << 26)) > 0)
        decal = true;
      NiAlphaProperty *alpha = shape->alpha;
      if (alpha) {
        alphaTest = ((alpha->flags >> 9) & 1) != 0;
        blend = (alpha->flags & 1) != 0;
      }
      if (lighting && !alphaTest && !blend && (!decal || multi)) {
        MemoryContextScope scope(Geometry);
        float threshold = cosine;
        (void)threshold;
      }
    }
    return Continue;
  }
};
// src: the geometry RTTI tests and the scene traversal virtuals.
VisitResult FUN_142841d20(NiAVObject *object, GeometryVisit &visitor) {
  VisitResult result = Continue;
  if (object) {
    NiNode *node = object->AsNode();
    if (node) {
      unsigned count = node->size;
      for (unsigned i = 0; i < count && result != Stop; ++i)
        result = FUN_142841d20(node->childAt(i), visitor);
    }
    if (result != Stop)
      result = visitor(object);
  }
  return result;
}
}   // namespace f4m_142841d20

// @f4 0x142841f30
namespace f4m_142841f30 {
extern "C" void FUN_1428be180(void* p);

struct NiNode_142841f30;
struct BSGeom_142841f30 {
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void* GetMulti();
};
struct NiAVObject_142841f30 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_142841f30* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom_142841f30* IsGeometry();
};
struct NiNode_142841f30 : public NiAVObject_142841f30 {
    uint8_t pad08[0x120];
    NiAVObject_142841f30** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_142841f30 {

    uint32_t operator()(BSGeom_142841f30* g) const {
        void* m = g->GetMulti();
        if (m) {
            FUN_1428be180(m);
        }
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x142841f30
uint32_t Traverse_142841f30(NiAVObject_142841f30* obj, Functor_142841f30& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom_142841f30* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode_142841f30* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject_142841f30* child = node->children[i];
                    res = Traverse_142841f30(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace f4m_142841f30
