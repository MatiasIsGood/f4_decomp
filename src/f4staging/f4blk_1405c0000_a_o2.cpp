// src/f4staging/f4blk_1405c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x1405ca050
namespace f4m_1405ca050 {
struct FixedStr_1405ca050 {
    void* pData;
};

extern "C" {
void FUN_141b41d70(FixedStr_1405ca050* dst, const FixedStr_1405ca050* src);
}

struct ScatterEntry_1405ca050;
extern "C" void FUN_1405cf000(ScatterEntry_1405ca050* dst, ScatterEntry_1405ca050* next, const FixedStr_1405ca050* key, const uint32_t* value);

struct ScatterEntry_1405ca050 {
    FixedStr_1405ca050 key;
    uint32_t value;
    ScatterEntry_1405ca050* next;

    ScatterEntry_1405ca050(ScatterEntry_1405ca050* nextEntry, const FixedStr_1405ca050& newKey, const uint32_t& newValue) {
        FUN_141b41d70(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1405ca050;
extern ScatterEntry_1405ca050* FUN_1405d0100(ScatterTable_1405ca050* table, ScatterEntry_1405ca050* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_1405ca050 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1405ca050* sentinel;
    bool SetAt(ScatterEntry_1405ca050* entries, uint32_t hash, const FixedStr_1405ca050* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x1405ca050
bool ScatterTable_1405ca050::SetAt(ScatterEntry_1405ca050* entries, uint32_t hash, const FixedStr_1405ca050* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1405ca050* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1405ca050(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1405ca050* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1405ca050* freeEntry = FUN_1405d0100(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1405ca050* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1405cf000(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1405ca050), entry, sizeof(ScatterEntry_1405ca050));
                        home->next = freeEntry;
                        FUN_1405cf000(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1405ca050

// @f4 0x1405ca1c0
namespace f4m_1405ca1c0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1405d1890(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1405c98d0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1405ca1c0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1405c98d0(table, table->entries, keyHash, key, value, extra)) {
        FUN_1405d1890(table);
    }
}
}   // namespace f4m_1405ca1c0

// @f4 0x1405ca250
namespace f4m_1405ca250 {
struct Arg;
void FUN_1405c8c20(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_1405ca250(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_1405c8c20(a, b, c, d, false);
}
}   // namespace f4m_1405ca250

// @f4 0x1405ca270
namespace f4m_1405ca270 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1405c9a50(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1405d1450(Object* object);

// Retries an operation until it succeeds.
void FUN_1405ca270(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1405c9a50(object, object->field_20, value, id, arg, extra))
        FUN_1405d1450(object);
}
}   // namespace f4m_1405ca270

// @f4 0x1405ca300
namespace f4m_1405ca300 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1405c9bc0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1405d1560(Object* object);

// Retries an operation until it succeeds.
void FUN_1405ca300(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1405c9bc0(object, object->field_20, value, id, arg, extra))
        FUN_1405d1560(object);
}
}   // namespace f4m_1405ca300

// @f4 0x1405ca390
namespace f4m_1405ca390 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1405d1670(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1405c9d70(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1405ca390(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1405c9d70(table, table->entries, keyHash, key, value, extra)) {
        FUN_1405d1670(table);
    }
}
}   // namespace f4m_1405ca390

// @f4 0x1405ca420
namespace f4m_1405ca420 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1405d1780(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1405c9ee0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1405ca420(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1405c9ee0(table, table->entries, keyHash, key, value, extra)) {
        FUN_1405d1780(table);
    }
}
}   // namespace f4m_1405ca420

// @f4 0x1405ca4b0
namespace f4m_1405ca4b0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1405d19a0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1405ca050(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1405ca4b0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1405ca050(table, table->entries, keyHash, key, value, extra)) {
        FUN_1405d19a0(table);
    }
}
}   // namespace f4m_1405ca4b0

// @f4 0x1405ca540
namespace f4m_1405ca540 {
struct Node_1405ca540;
struct Leaf_1405ca540;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1405ca540 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1405ca540* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1405ca540* AsLeaf();
};

struct Node_1405ca540 {
    uint8_t unk00[0x128];
    Object_1405ca540** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1405c2b50(void* visitor, Leaf_1405ca540* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1405ca540(Object_1405ca540* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1405ca540* leaf = object->AsLeaf()) {
            result = FUN_1405c2b50(visitor, leaf);
        } else if (Node_1405ca540* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1405ca540* child = node->children[i];
                result = FUN_1405ca540(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1405ca540

// @f4 0x1405ca600
namespace f4m_1405ca600 {
// FUN_1405ca600: walks a scene graph depth first. Each node is handed to FUN_1405c2dd0 with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t FUN_1405c2dd0(Visitor* visitor, NiNode* node);

uint32_t FUN_1405ca600(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = FUN_1405c2dd0(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = FUN_1405ca600(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1405ca600

// @f4 0x1405ca6c0
namespace f4m_1405ca6c0 {
// FUN_1405ca6c0: walks a scene graph depth first. Each node is handed to FUN_1405c2740 with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t FUN_1405c2740(Visitor* visitor, NiNode* node);

uint32_t FUN_1405ca6c0(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = FUN_1405c2740(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = FUN_1405ca6c0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1405ca6c0

// @f4 0x1405ca780
namespace f4m_1405ca780 {
// FUN_1405ca780: walks a scene graph depth first. Each node is handed to FUN_1405c2ee0 with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t FUN_1405c2ee0(Visitor* visitor, NiNode* node);

uint32_t FUN_1405ca780(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = FUN_1405c2ee0(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = FUN_1405ca780(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1405ca780

// @f4 0x1405ca8f0
namespace f4m_1405ca8f0 {
extern "C" void FUN_1405c4340(void* self, const float* vec);

extern "C" void FUN_1405ca8f0(void* self, const float* vec)
{
    float tmp[3];
    tmp[0] = vec[0];
    tmp[1] = vec[1];
    tmp[2] = vec[2];
    FUN_1405c4340(self, tmp);
}
}   // namespace f4m_1405ca8f0

// @f4 0x1405ca970
namespace f4m_1405ca970 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void FUN_1402f7b50(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 FUN_1405ca970(unsigned __int64 auiArg0, Arg1* apArg1)
{
	FUN_1402f7b50(auiArg0, apArg1->u0, apArg1->u8);
	return auiArg0;
}
}   // namespace f4m_1405ca970

// @f4 0x1405ca990
namespace f4m_1405ca990 {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    void* field_00;
    void* field_08;
    uint32_t field_10;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* FUN_1405ca990(ScrapArray* array, uint32_t capacity)
{
    array->allocator.field_00 = 0;
    array->allocator.field_08 = 0;
    array->allocator.field_10 = 0;
    FUN_141b10d00(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    FUN_141b10d50(&array->base, functor, capacity, 8);
    return array;
}
}   // namespace f4m_1405ca990

// @f4 0x1405caa30
namespace f4m_1405caa30 {
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_141b10d50(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142c4a948;

struct BSTArray_1400a7ca0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
    void* allocator;
};

extern "C" BSTArray_1400a7ca0* FUN_1405caa30(BSTArray_1400a7ca0* self, uint32_t count)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->size);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &DAT_142c4a948;
    functor.allocator = self;
    FUN_141b10d50(&self->size, &functor, count, 4);
    return self;
}
}   // namespace f4m_1405caa30

// @f4 0x1405caa90
namespace f4m_1405caa90 {
class BGSHeadPart;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
class BGSHeadPartPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSHeadPartPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSHeadPartPtrScrapBSTArray* BGSHeadPartPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(BGSHeadPart*));
    return this;
}
}   // namespace f4m_1405caa90

// @f4 0x1405cab00
namespace f4m_1405cab00 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1405cab00(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1405cab00

// @f4 0x1405cab20
namespace f4m_1405cab20 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1405cab20(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1405cab20

// @f4 0x1405cab40
namespace f4m_1405cab40 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1405cab40(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1405cab40

// @f4 0x1405cab60
namespace f4m_1405cab60 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1405cab60(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1405cab60

// @f4 0x1405cabe0
namespace f4m_1405cabe0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1405cabe0(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1405cabe0

// @f4 0x1405cac30
namespace f4m_1405cac30 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1405cac30(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1405cac30

// @f4 0x1405cae50
namespace f4m_1405cae50 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1405cae50(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1405cae50

// @f4 0x1405caf20
namespace f4m_1405caf20 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1405caf20(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1405caf20
