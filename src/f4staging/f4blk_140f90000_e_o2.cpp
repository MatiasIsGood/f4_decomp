// src/f4staging/f4blk_140f90000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140f9e110
namespace f4m_140f9e110 {
void FUN_140f9dd90(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void FUN_140f9e110(void* first, void* second, void* third, void* fourth)
{
    FUN_140f9dd90(first, second, third, fourth, 1);
}
}   // namespace f4m_140f9e110

// @f4 0x140f9e130
namespace f4m_140f9e130 {
struct KeyObject;

void FUN_141b10830(uint32_t& crc, const KeyObject* value, uint32_t seed);

// Reference-counted key held by pointer.
struct KeyPointer
{
    KeyObject* object;
};

struct ScatterEntry
{
    KeyObject* key;
    ScatterEntry* next;
};

// Hash table keyed by an object pointer (entries at +0x20).
struct KeyedTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0C;
    ScatterEntry* sentinel;
    void* unk18;
    ScatterEntry* entries;

    int FUN_140f9df90(ScatterEntry* table, uint32_t hash, const KeyPointer& key, const void* value, const void* extra);
    void FUN_140f9fff0();
    bool FUN_140f9e130(const KeyPointer& key, const void* value, const void* extra);
};

// Inserts the key, growing the table until the insert finds room.
bool KeyedTable::FUN_140f9e130(const KeyPointer& key, const void* value, const void* extra)
{
    uint32_t crc;
    FUN_141b10830(crc, key.object, 0);
    uint32_t hash = crc;
    int result;
    while ((result = FUN_140f9df90(entries, hash, key, value, extra)) == 0)
        FUN_140f9fff0();
    return result == 1;
}
}   // namespace f4m_140f9e130

// @f4 0x140f9e1d0
namespace f4m_140f9e1d0 {
class SceneNode;

class CollisionObject
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void* GetBody();  // C8

	const uint32_t* FUN_141d7f7c0(uint32_t& a_out);
	void* FUN_141d7f880();
};

void FUN_140f9c850(uint32_t a_value, void* a_body, bool a_flag);

class SceneObject
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual SceneNode* AsNode();  // 20

	uint8_t          unk008[0xF8];
	CollisionObject* collision;  // 100
};

class SceneNode : public SceneObject
{
public:
	SceneObject* GetAt(uint32_t a_index) const { return children[a_index]; }

	uint8_t       unk108[0x20];
	SceneObject** children;    // 128
	uint16_t      capacity;    // 130
	uint16_t      childCount;  // 132
};

uint32_t FUN_140f9e1d0(SceneObject* a_object, void* a_context)
{
	uint32_t result = 0;
	if (a_object) {
		CollisionObject* collision = a_object->collision;
		if (collision && collision->GetBody()) {
			uint32_t value;
			const uint32_t* id = collision->FUN_141d7f7c0(value);
			FUN_140f9c850(*id, collision->FUN_141d7f880(), true);
			result = 0;
		}
		SceneNode* node = a_object->AsNode();
		if (node) {
			uint32_t count = node->childCount;
			for (uint32_t i = 0; i < count && result != 1; ++i)
				result = FUN_140f9e1d0(node->GetAt(i), a_context);
		}
	}
	return result;
}
}   // namespace f4m_140f9e1d0

// @f4 0x140f9e2b0
namespace f4m_140f9e2b0 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_140f9cbd0(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_140f9e2b0(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_140f9cbd0(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_140f9e2b0(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140f9e2b0

// @f4 0x140f9e390
namespace f4m_140f9e390 {
extern "C" void FUN_140fa0600(void* set, void* a, void* b);

struct NiNode_140f9e390;
struct ColObj_140f9e390 {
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
    virtual void* Check();
    uint8_t pad08[0x18];
    void* p20;
};
struct NiAVObject_140f9e390 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_140f9e390* IsNode();
    uint8_t pad08[0xf8];
    ColObj_140f9e390* colObj;
};
struct NiNode_140f9e390 : public NiAVObject_140f9e390 {
    uint8_t pad108[0x20];
    NiAVObject_140f9e390** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_140f9e390 {
    void* pSet;
    uint32_t operator()(ColObj_140f9e390* c) const {
        void* k = c->p20;
        FUN_140fa0600(pSet, &k, &k);
        return 0;
    }
};

// Recursively traverses scenegraph collision objects and applies the visitor.
// src: PC_PDB_2019 0x140f9e390
uint32_t Traverse_140f9e390(NiAVObject_140f9e390* obj, Functor_140f9e390& fn) {
    uint32_t res = 0;
    if (obj) {
        ColObj_140f9e390* col = obj->colObj;
        if (col && col->Check()) {
            res = fn(col);
        }
        NiNode_140f9e390* node = obj->IsNode();
        if (node) {
            uint32_t count = node->childrenCount;
            for (uint32_t i = 0; i < count && res != 1; ++i) {
                NiAVObject_140f9e390* child = node->children[i];
                res = Traverse_140f9e390(child, fn);
            }
        }
    }
    return res;
}
}   // namespace f4m_140f9e390

// @f4 0x140f9e460
namespace f4m_140f9e460 {
typedef float Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void* AllocateBufferWithSize(int& bytes);
    Element* FUN_140f9e460(int& count);
};

// src: New Vegas Havok buffer allocation reference.
Element* Allocator::FUN_140f9e460(int& count)
{
    const int stride = sizeof(Element);
    int bytes = count * stride;
    void* buffer = AllocateBufferWithSize(bytes);
    count = bytes / stride;
    return static_cast<Element*>(buffer);
}
}   // namespace f4m_140f9e460

// @f4 0x140f9e4b0
namespace f4m_140f9e4b0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x6e8.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x6e4];
    Member member;

    Holder* FUN_140f9e4b0();
};

void FUN_141b10d00(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::FUN_140f9e4b0()
{
    count = 2147483648;
    FUN_141b10d00(&member);
    return this;
}
}   // namespace f4m_140f9e4b0

// @f4 0x140f9e540
namespace f4m_140f9e540 {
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
BlockTree* FUN_140f9e540(BlockTree* tree)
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
}   // namespace f4m_140f9e540

// @f4 0x140f9e590
namespace f4m_140f9e590 {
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
BlockTree* FUN_140f9e590(BlockTree* tree)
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
}   // namespace f4m_140f9e590

// @f4 0x140f9e5e0
namespace f4m_140f9e5e0 {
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
BlockTree* FUN_140f9e5e0(BlockTree* tree)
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
}   // namespace f4m_140f9e5e0

// @f4 0x140f9e6d0
namespace f4m_140f9e6d0 {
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
BlockTree* FUN_140f9e6d0(BlockTree* tree)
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
}   // namespace f4m_140f9e6d0

// @f4 0x140f9e7f0
namespace f4m_140f9e7f0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x6e8.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x6e4];
    Member member;

    Holder* FUN_140f9e7f0();
};

void FUN_141b10d00(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::FUN_140f9e7f0()
{
    count = 2147483648;
    FUN_141b10d00(&member);
    return this;
}
}   // namespace f4m_140f9e7f0

// @f4 0x140f9e8b0
namespace f4m_140f9e8b0 {
// The heap every buffer's block comes from.
class Allocator;

extern Allocator DAT_14382a4d0;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class BufferHeap_140f9e8b0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray_140f9e8b0 {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(BufferHeap_140f9e8b0& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.unk18(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray_140f9e8b0* FUN_140f9e8b0(ItemArray_140f9e8b0* array, int count)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray_140f9e8b0::kNotOwned);
    int size = count;
    uint32_t* block = count != 0
        ? ItemArray_140f9e8b0::Allocate(*reinterpret_cast<BufferHeap_140f9e8b0*>(&DAT_14382a4d0), count)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = count != 0 ? count : static_cast<int>(ItemArray_140f9e8b0::kNotOwned);
    return array;
}
}   // namespace f4m_140f9e8b0

// @f4 0x140f9ea50
namespace f4m_140f9ea50 {
extern "C" {
void FUN_140f9ef50(void* elem);
void FUN_141b11be0(void* arr);
void FUN_141b10fc0(void* member);
}

struct _140f9ea50_Elem {
    uint8_t bytes[88];
};

struct _SmallArr_140f9ea50 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[1760];
    };
    uint32_t size;

    void* Data() { return local ? (void*)inlineBuf : buf; }
    void Clear_140f9ea50();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void _SmallArr_140f9ea50::Clear_140f9ea50() {
    if (Data()) {
        uint32_t n = size;
        _140f9ea50_Elem* p = (_140f9ea50_Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            FUN_140f9ef50(&p[i]);
        }
        FUN_141b11be0(this);
        size = 0;
    }
    FUN_141b10fc0(&size);
}
}   // namespace f4m_140f9ea50

// @f4 0x140f9eb10
namespace f4m_140f9eb10 {
struct Node_140f9eb10 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_140f9eb10* next;
    };
    uint32_t count;
};

struct Tree_140f9eb10;
extern "C" void FUN_140f9d2c0(Tree_140f9eb10* self, void** child, void* scratch, bool flag);
extern "C" void FUN_141b138c0(Tree_140f9eb10* self, void* node);
extern "C" void FUN_141b13890(Tree_140f9eb10* self);

struct Tree_140f9eb10 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_140f9eb10* root;
    Node_140f9eb10* freeList;

    void FUN_140f9eb10();
};

void Tree_140f9eb10::FUN_140f9eb10() {
    Node_140f9eb10* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                FUN_140f9d2c0(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            FUN_140f9d2c0(this, p, &scratch, true);
        }
        FUN_141b138c0(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_140f9eb10* cur = freeList; cur != nullptr; ) {
        Node_140f9eb10* p = cur;
        cur = cur->next;
        FUN_141b138c0(this, p);
    }
    size = 0;
    FUN_141b13890(this);
}
}   // namespace f4m_140f9eb10

// @f4 0x140f9ebf0
namespace f4m_140f9ebf0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class RefCounted_140f9ebf0
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Entry_140f9ebf0
{
    RefCounted_140f9ebf0* ref;      // 0x00
    void* object;                   // 0x08
};

void FUN_140f9fec0(Entry_140f9ebf0* self, Entry_140f9ebf0* entry);

struct Table_140f9ebf0
{
    uint32_t pad00;
    uint32_t count;                 // 0x04
    uint32_t pad08;
    uint32_t pad0c;
    char pad10[0x10];
    Entry_140f9ebf0* entries;       // 0x20

    void FUN_140f9ebf0();
};

void Table_140f9ebf0::FUN_140f9ebf0()
{
    Entry_140f9ebf0* e = entries;
    if (e)
    {
        uint32_t n = count;
        if (n)
        {
            do
            {
                --n;
                if (e->object)
                {
                    FUN_140f9fec0(e, e);
                    RefCounted_140f9ebf0* ref = e->ref;
                    e->object = 0;
                    if (ref && AtomicDecrement(&ref->refCount) == 0)
                        ref->DeleteThis();
                }
                ++e;
            } while (n);
        }
        Entry_140f9ebf0* memory = entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(memory, false);
        count = 0;
        pad08 = 0;
        entries = 0;
        pad0c = 0;
    }
    else
    {
        count = 0;
        pad08 = 0;
        pad0c = 0;
    }
}
}   // namespace f4m_140f9ebf0

// @f4 0x140f9edc0
namespace f4m_140f9edc0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_140f9edc0(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_140f9edc0

// @f4 0x140f9ee20
namespace f4m_140f9ee20 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_140f9ee20(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_140f9ee20

// @f4 0x140f9ee80
namespace f4m_140f9ee80 {
class hkClass;

class hkReferencedObject140f9ee80 {
public:
    virtual ~hkReferencedObject140f9ee80();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields140f9ee80 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields140f9ee80 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_140f9ee80(hkReferencedObject140f9ee80*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject140f9ee80* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_140f9ee80

// @f4 0x140f9eee0
namespace f4m_140f9eee0 {
class hkClass;

class hkReferencedObject140f9eee0 {
public:
    virtual ~hkReferencedObject140f9eee0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields140f9eee0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields140f9eee0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_140f9eee0(hkReferencedObject140f9eee0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject140f9eee0* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_140f9eee0

// @f4 0x140f9ef50
namespace f4m_140f9ef50 {
struct Ref_FUN_1416a3fc0 {
 virtual void Delete(unsigned); virtual void slot1(); virtual void slot2(); virtual void Release();
 union { long refs; struct { unsigned short count, flags; }; };
 void Drop() { if(flags) { long old,next; do { old=refs; next=(old&0xffff0000)|((old-1)&0xffff); } while(_InterlockedCompareExchange(&refs,next,old)!=old); if((unsigned short)next==0) Release(); } }
};
inline void Reset(Ref_FUN_1416a3fc0*& ptr) { if(ptr)ptr->Drop();ptr=0; }

struct Heap;struct HeapVtable{void* s0;void* s1;void* s2;void* s3;void(*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int bytes){vtable->Free(this,p,bytes);}};extern Heap DAT_14382a4d0;
struct Array {void* data;int count,capacity;void Clear(){count=0;if(capacity>=0)DAT_14382a4d0.Free(data,(capacity&0x3fffffff)*4);data=0;capacity=0x80000000u;}};
struct Part_FUN_140f9ebf0 {char bytes[0x28];void FUN_140f9ebf0();};
struct Object_FUN_140f9ef50 {void* first;Part_FUN_140f9ebf0 part;Ref_FUN_1416a3fc0* p30;Ref_FUN_1416a3fc0* p38;Array array;void FUN_140f9ef50();};
void Object_FUN_140f9ef50::FUN_140f9ef50(){array.Clear();Reset(p38);Reset(p30);part.FUN_140f9ebf0();}
}   // namespace f4m_140f9ef50
