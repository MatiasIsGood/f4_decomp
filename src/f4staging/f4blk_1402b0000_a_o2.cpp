// src/f4staging/f4blk_1402b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include "BSFixedString.h"
#include "NiRefObject.h"

// @f4 0x1402ba1e0
namespace f4m_1402ba1e0 {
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
bool FUN_1402b9fc0(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool FUN_1402ba1e0(Pool* pool, void* first, void* second, void* third, bool flag)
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
    return FUN_1402b9fc0(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_1402ba1e0

// @f4 0x1402ba280
namespace f4m_1402ba280 {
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
bool FUN_1402ba0d0(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool FUN_1402ba280(Pool* pool, void* first, void* second, void* third, bool flag)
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
    return FUN_1402ba0d0(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_1402ba280

// @f4 0x1402ba320
namespace f4m_1402ba320 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void FUN_1402ba320(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1402ba320

// @f4 0x1402ba3e0
namespace f4m_1402ba3e0 {
struct OwnedObject;
struct PoolEntryObject_1402ba3e0;
struct VisitOwner;

void FUN_1402b2e40(uint32_t* key, VisitOwner* owner);
void FUN_1402bce10(PoolEntryObject_1402ba3e0* object);
void FUN_141b0f2e0(uint64_t*, OwnedObject*, int);
void FUN_141b0f450(uint64_t*, int*);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

struct PoolEntry_1402ba3e0 {
    uint32_t key;
    uint32_t unk04;
    PoolEntryObject_1402ba3e0* object;
    int64_t handle;
};

struct PoolTable_1402ba3e0 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry_1402ba3e0* entries;
};

int FUN_1402ba3e0(PoolTable_1402ba3e0* self, void* unused, bool freeAll)
{
    PoolEntry_1402ba3e0* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->handle != 0)
            {
                PoolEntryObject_1402ba3e0* object = entry->object;
                uint32_t key = entry->key;
                FUN_1402b2e40(&key, (VisitOwner*)object);
                if (object != nullptr)
                {
                    FUN_1402bce10(object);
                    if (DAT_1438cce00 != 2)
                    {
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)object, 0);
                }
                entry->handle = 0;
            }
            ++entry;
        }
        if (freeAll)
        {
            PoolEntry_1402ba3e0* released = self->entries;
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace f4m_1402ba3e0

// @f4 0x1402ba4f0
namespace f4m_1402ba4f0 {
// B-tree lookup: binary search on the key hashes of a node's 6 keys, then
// descend into the matching child until a leaf or a hit.
// src: reasoned name (B-tree node with keys[6], children[7], keyCount).
struct Node
{
    uint64_t keys[6];
    Node* children[7];
    uint32_t keyCount;
};

extern uint64_t FUN_141b41fe0(const uint64_t& key);

bool FUN_1402ba4f0(Node* node, const uint64_t& key)
{
    do
    {
        uint32_t count = node->keyCount;
        uint32_t lo = 0;
        uint32_t hi = count;
        while (lo < hi)
        {
            uint32_t mid = (lo + hi) >> 1;
            uint64_t keyHash = FUN_141b41fe0(key);
            if (keyHash <= FUN_141b41fe0(node->keys[mid]))
                hi = mid;
            else
                lo = mid + 1;
        }
        if (hi < count && node->keys[hi] == key)
            return true;
        node = node->children[hi];
    } while (node);
    return false;
}
}   // namespace f4m_1402ba4f0

// @f4 0x1402ba5b0
namespace f4m_1402ba5b0 {
struct ScatterEntry_1402ba5b0 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_1402ba5b0* next;

    ScatterEntry_1402ba5b0(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry_1402ba5b0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1402ba5b0;
extern ScatterEntry_1402ba5b0* FUN_1402bf190(ScatterTable_1402ba5b0* table, ScatterEntry_1402ba5b0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1402ba5b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1402ba5b0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1402ba5b0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable_1402ba5b0::InsertEntry(ScatterEntry_1402ba5b0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1402ba5b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1402ba5b0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1402ba5b0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1402ba5b0* freeEntry = FUN_1402bf190(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_1402ba5b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1402ba5b0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1402ba5b0), entry, sizeof(ScatterEntry_1402ba5b0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1402ba5b0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402ba5b0

// @f4 0x1402ba720
namespace f4m_1402ba720 {
void FUN_1402ba280(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void FUN_1402ba720(void* first, void* second, void* third, void* fourth)
{
    FUN_1402ba280(first, second, third, fourth, 1);
}
}   // namespace f4m_1402ba720

// @f4 0x1402ba740
namespace f4m_1402ba740 {
struct Arg;
void FUN_1402ba1e0(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_1402ba740(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_1402ba1e0(a, b, c, d, false);
}
}   // namespace f4m_1402ba740

// @f4 0x1402ba760
namespace f4m_1402ba760 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1402ba5b0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1402bfbc0(Object* object);

// Retries an operation until it succeeds.
void FUN_1402ba760(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1402ba5b0(object, object->field_20, value, id, arg, extra))
        FUN_1402bfbc0(object);
}
}   // namespace f4m_1402ba760

// @f4 0x1402ba7f0
namespace f4m_1402ba7f0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_1402b3b00(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_1402ba7f0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_1402b3b00(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_1402ba7f0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402ba7f0

// @f4 0x1402ba8c0
namespace f4m_1402ba8c0 {
struct NiNode;
struct BSGeometry;
struct BSGeometrySegmentData;

// NiAVObject  // src: PDB 1.10.155
struct NiAVObject
{
    virtual void dtr() {}
    virtual void DeleteThis() {}
    virtual void* GetRTTI() { return nullptr; }
    virtual const NiNode* IsNode() { return nullptr; }
    virtual NiNode* IsNode_2() { return nullptr; }          // vtable +0x20
    virtual void* IsSwitchNode() { return nullptr; }
    virtual void* IsFadeNode() { return nullptr; }
    virtual void* IsMultiBoundNode() { return nullptr; }
    virtual BSGeometry* IsGeometry() { return nullptr; }    // vtable +0x40

    char pad0[0x8];
    BSFixedString m_kName;   // 0x10
};

// NiPointer<NiAVObject>  // src: PDB 1.10.155
struct NiChildPointer
{
    NiAVObject* m_pObject;
};

// NiTObjectArray<NiPointer<NiAVObject> >  // src: PDB 1.10.155
struct NiChildArray
{
    void* vftable;                    // 0x00
    NiChildPointer* m_pBase;          // 0x08
    unsigned short m_usMaxSize;       // 0x10
    unsigned short m_usSize;          // 0x12
};

// NiNode  // src: PDB 1.10.155
struct NiNode
{
    void* vftable;
    char pad0[0x118];
    NiChildArray m_kChildren;   // 0x120
};

// BSGeometry  // src: PDB 1.10.155
struct BSGeometry
{
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual void v42() {}
    virtual void v43() {}
    virtual void v44() {}
    virtual void v45() {}
    virtual void v46() {}
    virtual void v47() {}
    virtual void v48() {}
    virtual void v49() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void v52() {}
    virtual void v53() {}
    virtual void v54() {}
    virtual void v55() {}
    virtual void v56() {}
    virtual void v57() {}
    virtual void v58() {}
    virtual BSGeometrySegmentData* GetSegmentData() { return nullptr; }   // vtable +0x1d8
};

// BSGeometrySegmentData::DisableAllSegments  // src: PDB 1.10.155
void FUN_141b9cd40(BSGeometrySegmentData* apSegmentData);

// FixedStrings::strLimbNodeName  // src: PDB 1.10.155
extern BSFixedString DAT_1458d5010;

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVC_Continue = 0,   // src: reasoned
        BSVC_Abort = 1,      // src: reasoned
    };
}

// Visitor functor of the dismembered-limb pass  // src: PDB 1.10.155
struct LimbDismemberVisitor;

// BSVisit::TraverseScenegraphAVObjects<<lambda_ff08384228dd0cc010a0f640ff5d3bc0> >  // src: PC_PDB_2019 0x1402ba8c0
BSVisit::BSVisitControl FUN_1402ba8c0(NiAVObject* apAVObject, const LimbDismemberVisitor& visitor)
{
    BSVisit::BSVisitControl eResult = BSVisit::BSVC_Continue;
    if (apAVObject != nullptr && apAVObject->m_kName.pData != DAT_1458d5010.pData) {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry != nullptr) {
            BSGeometrySegmentData* pSegmentData = pGeometry->GetSegmentData();
            if (pSegmentData != nullptr)
                FUN_141b9cd40(pSegmentData);
        }

        NiNode* pNode = apAVObject->IsNode_2();
        if (pNode != nullptr) {
            unsigned int uiChildCount = pNode->m_kChildren.m_usSize;
            for (unsigned int uiIndex = 0; uiIndex < uiChildCount; ++uiIndex) {
                if (eResult == BSVisit::BSVC_Abort)
                    break;
                NiChildPointer* pChildren = pNode->m_kChildren.m_pBase;
                NiAVObject* pChild = pChildren[uiIndex].m_pObject;
                eResult = FUN_1402ba8c0(pChild, visitor);
            }
        }
    }
    return eResult;
}
}   // namespace f4m_1402ba8c0

// @f4 0x1402ba9b0
namespace f4m_1402ba9b0 {
struct Node_1402ba9b0;
struct Leaf_1402ba9b0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1402ba9b0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1402ba9b0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1402ba9b0* AsLeaf();
};

struct Node_1402ba9b0 {
    uint8_t unk00[0x128];
    Object_1402ba9b0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1402b7750(void* visitor, Leaf_1402ba9b0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1402ba9b0(Object_1402ba9b0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1402ba9b0* leaf = object->AsLeaf()) {
            result = FUN_1402b7750(visitor, leaf);
        } else if (Node_1402ba9b0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1402ba9b0* child = node->children[i];
                result = FUN_1402ba9b0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1402ba9b0

// @f4 0x1402baa70
namespace f4m_1402baa70 {
struct Node_1402baa70;
struct Leaf_1402baa70;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1402baa70 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1402baa70* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1402baa70* AsLeaf();
};

struct Node_1402baa70 {
    uint8_t unk00[0x128];
    Object_1402baa70** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1402b3510(void* visitor, Leaf_1402baa70* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1402baa70(Object_1402baa70* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1402baa70* leaf = object->AsLeaf()) {
            result = FUN_1402b3510(visitor, leaf);
        } else if (Node_1402baa70* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1402baa70* child = node->children[i];
                result = FUN_1402baa70(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1402baa70

// @f4 0x1402bab30
namespace f4m_1402bab30 {
struct Node_1402bab30;
struct Leaf_1402bab30;

class Object_1402bab30 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_1402bab30* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Leaf_1402bab30* unk40();
};

struct Leaf_1402bab30 {
    uint8_t field00[0x108];
    uint64_t flags;                 
};

struct Node_1402bab30 {
    uint8_t field00[0x128];
    Object_1402bab30** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

int FUN_1402bab30(Object_1402bab30* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1402bab30* leaf = object->unk40()) {
            leaf->flags |= 0x100000;
        } else if (Node_1402bab30* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1402bab30* child = node->children[i];
                result = FUN_1402bab30(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bab30

// @f4 0x1402babf0
namespace f4m_1402babf0 {
struct Node_1402babf0;
struct Leaf_1402babf0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1402babf0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1402babf0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1402babf0* AsLeaf();
};

struct Node_1402babf0 {
    uint8_t unk00[0x128];
    Object_1402babf0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1402b3360(void* visitor, Leaf_1402babf0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1402babf0(Object_1402babf0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1402babf0* leaf = object->AsLeaf()) {
            result = FUN_1402b3360(visitor, leaf);
        } else if (Node_1402babf0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1402babf0* child = node->children[i];
                result = FUN_1402babf0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1402babf0

// @f4 0x1402bacb0
namespace f4m_1402bacb0 {
struct Node_1402bacb0;
struct Leaf_1402bacb0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1402bacb0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1402bacb0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1402bacb0* AsLeaf();
};

struct Node_1402bacb0 {
    uint8_t unk00[0x128];
    Object_1402bacb0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1402b3490(void* visitor, Leaf_1402bacb0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1402bacb0(Object_1402bacb0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1402bacb0* leaf = object->AsLeaf()) {
            result = FUN_1402b3490(visitor, leaf);
        } else if (Node_1402bacb0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1402bacb0* child = node->children[i];
                result = FUN_1402bacb0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bacb0

// @f4 0x1402bad70
namespace f4m_1402bad70 {
struct Node_1402bad70;
struct Leaf_1402bad70;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1402bad70 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1402bad70* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1402bad70* AsLeaf();
};

struct Node_1402bad70 {
    uint8_t unk00[0x128];
    Object_1402bad70** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1402b22d0(void* visitor, Leaf_1402bad70* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1402bad70(Object_1402bad70* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1402bad70* leaf = object->AsLeaf()) {
            result = FUN_1402b22d0(visitor, leaf);
        } else if (Node_1402bad70* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1402bad70* child = node->children[i];
                result = FUN_1402bad70(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bad70

// @f4 0x1402bae30
namespace f4m_1402bae30 {
struct Node_1402bae30;
struct Leaf_1402bae30;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1402bae30 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1402bae30* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1402bae30* AsLeaf();
};

struct Node_1402bae30 {
    uint8_t unk00[0x128];
    Object_1402bae30** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1402b3020(void* visitor, Leaf_1402bae30* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1402bae30(Object_1402bae30* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1402bae30* leaf = object->AsLeaf()) {
            result = FUN_1402b3020(visitor, leaf);
        } else if (Node_1402bae30* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1402bae30* child = node->children[i];
                result = FUN_1402bae30(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bae30

// @f4 0x1402baef0
namespace f4m_1402baef0 {
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiRTTI;

template <class T>
class NiPointer {
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

// NiObjectNET (0x10-0x27) and NiAVObject (0x28-0x11F) fields; this function reads none of them.
class NiAVObject : public NiObject {
public:
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
};

template <class T>
class NiTArray {
public:
    virtual ~NiTArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T> {};

class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

namespace BSSkin {
class Instance {
public:
    void MakeBonesReal();
};
} // namespace BSSkin

class BSGeometry : public NiAVObject {
public:
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    NiPointer<BSSkin::Instance> spSkinInstance;
};

namespace BSVisit {

enum BSVisitControl {
    BS_VISIT_CONTINUE = 0,
    BS_VISIT_STOP = 1,
};

// <lambda_e74b430e2a980466f22f9ed28213d61e> (BSDismember.cpp): makes the bones of every skinned geometry real.
struct MakeBonesRealVisitor {
    BSVisitControl operator()(BSGeometry* apGeometry) const {
        if (apGeometry->spSkinInstance) {
            apGeometry->spSkinInstance->MakeBonesReal();
        }
        return BS_VISIT_CONTINUE;
    }
};

// BSVisit::TraverseScenegraphGeometries<<lambda_e74b430e2a980466f22f9ed28213d61e> >
// src: PC_PDB_2019 0x1402baef0
BSVisitControl FUN_1402baef0(NiAVObject* apAVObject, const MakeBonesRealVisitor& visitor) {
    BSVisitControl eControl = BS_VISIT_CONTINUE;
    if (apAVObject) {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry) {
            eControl = visitor(pGeometry);
        } else {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode) {
                const unsigned int uiCount = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiCount && eControl != BS_VISIT_STOP; ++i) {
                    eControl = FUN_1402baef0(pNode->m_kChildren.GetAt(i), visitor);
                }
            }
        }
    }
    return eControl;
}

} // namespace BSVisit
}   // namespace f4m_1402baef0

// @f4 0x1402bafc0
namespace f4m_1402bafc0 {
struct Node_1402bafc0;
struct Leaf_1402bafc0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1402bafc0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1402bafc0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1402bafc0* AsLeaf();
};

struct Node_1402bafc0 {
    uint8_t unk00[0x128];
    Object_1402bafc0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1402b33f0(void* visitor, Leaf_1402bafc0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1402bafc0(Object_1402bafc0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1402bafc0* leaf = object->AsLeaf()) {
            result = FUN_1402b33f0(visitor, leaf);
        } else if (Node_1402bafc0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1402bafc0* child = node->children[i];
                result = FUN_1402bafc0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bafc0
