// src/f4staging/f4blk_1405c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <atomic>

// @f4 0x1405cb190
namespace f4m_1405cb190 {
extern void* FUN_141b41d70(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8(uint8_t* fields, const uintptr_t* name, const uint32_t* metadata) {
    FUN_141b41d70(fields, name);
    *reinterpret_cast<uint32_t*>(fields + 8) = *metadata;
    return fields;
}
}   // namespace f4m_1405cb190

// @f4 0x1405cb290
namespace f4m_1405cb290 {
extern void* FUN_141b41d70(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8WithOwner(uint8_t* fields, const void* owner, const uintptr_t* name, const uint32_t* metadata) {
    FUN_141b41d70(fields, name);
    *reinterpret_cast<uint32_t*>(fields + 8) = *metadata;
    *reinterpret_cast<const void**>(fields + 16) = owner;
    return fields;
}
}   // namespace f4m_1405cb290

// @f4 0x1405cb3f0
namespace f4m_1405cb3f0 {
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
BlockTree* FUN_1405cb3f0(BlockTree* tree)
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
}   // namespace f4m_1405cb3f0

// @f4 0x1405cb450
namespace f4m_1405cb450 {
uint64_t FUN_140151bd0(uint8_t, uint64_t);

extern unsigned char DAT_142cbab58[];
extern unsigned char DAT_142cbabf8[];

uint64_t FUN_1405cb450(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cbab58);
    FUN_140151bd0(0x2d, arg1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cbabf8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg3;
    return arg1;
}
}   // namespace f4m_1405cb450

// @f4 0x1405cb4a0
namespace f4m_1405cb4a0 {
class TESForm;
class TESNPC;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESNPC, 45>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(45, this);
}
}   // namespace f4m_1405cb4a0

// @f4 0x1405cb600
namespace f4m_1405cb600 {
// src: RTTI BSTransformExtra; reasoned initialization of the named extra data.
extern const char DAT_1458d4c18[];
extern uint8_t    DAT_142cba5f8[];  // ??_7BSTransformExtra@@6B@

void FUN_141b96610(void* self, const char* name);

struct BSTransformExtra
{
    uint64_t vptr;          // 0x00
    char     pad[0x54];     // 0x08 .. 0x5b
    float    defaultValue;  // 0x5c
};

BSTransformExtra* FUN_1405cb600(BSTransformExtra* self)
{
    float* tail = &self->defaultValue;
    FUN_141b96610(self, DAT_1458d4c18);
    self->vptr = (uint64_t)DAT_142cba5f8;
    *tail = 1.0f;
    return self;
}
}   // namespace f4m_1405cb600

// @f4 0x1405cb670
namespace f4m_1405cb670 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned char u18;
};
void FUN_141b10fd0(Object* apThis);
void FUN_141b10d00(void* apThis);

Object* FUN_1405cb670(Object* apThis)
{
	FUN_141b10fd0(apThis);
	FUN_141b10d00(&apThis->k10);
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_1405cb670

// @f4 0x1405cb6a0
namespace f4m_1405cb6a0 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

void FUN_141b10fd0();
void FUN_141b10d00(void*);
void FUN_1405d3790(Object*, unsigned int);

Object* FUN_1405cb6a0(Object* apThis, unsigned int auiArg1)
{
	FUN_141b10fd0();
	FUN_141b10d00(&apThis->k10);
	FUN_1405d3790(apThis, (unsigned int)auiArg1);
	return apThis;
}
}   // namespace f4m_1405cb6a0

// @f4 0x1405cbab0
namespace f4m_1405cbab0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_1405cbab0(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_1405cbab0(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_1405cbab0

// @f4 0x1405cbb50
namespace f4m_1405cbb50 {
struct BGSRelationship;  // BGSRelationship
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSRelationship*, BSTArrayHeapAllocator>
struct BGSRelationshipPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1405cbb50();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSRelationshipPtrArray::FUN_1405cbb50()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1405cbb50

// @f4 0x1405cbb90
namespace f4m_1405cbb90 {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1405cbb90();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterTint_EntryPtrArray::FUN_1405cbb90()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1405cbb90

// @f4 0x1405cbbd0
namespace f4m_1405cbbd0 {
struct TESBoundObject;  // TESBoundObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESBoundObject*, BSTArrayHeapAllocator>
struct TESBoundObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1405cbbd0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESBoundObjectPtrArray::FUN_1405cbbd0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1405cbbd0

// @f4 0x1405cbc10
namespace f4m_1405cbc10 {
struct CREATURE_SOUND;  // CREATURE_SOUND
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>
struct CREATURE_SOUNDArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1405cbc10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CREATURE_SOUNDArray::FUN_1405cbc10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1405cbc10

// @f4 0x1405cbcc0
namespace f4m_1405cbcc0 {
struct Node_1405cbcc0 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_1405cbcc0* next;
    };
    uint32_t count;
};

struct Tree_1405cbcc0;
extern "C" void FUN_1405c47d0(Tree_1405cbcc0* self, void** child, void* scratch, bool flag);
extern "C" void FUN_141b138c0(Tree_1405cbcc0* self, void* node);
extern "C" void FUN_141b13890(Tree_1405cbcc0* self);

struct Tree_1405cbcc0 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_1405cbcc0* root;
    Node_1405cbcc0* freeList;

    void FUN_1405cbcc0();
};

void Tree_1405cbcc0::FUN_1405cbcc0() {
    Node_1405cbcc0* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                FUN_1405c47d0(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            FUN_1405c47d0(this, p, &scratch, true);
        }
        FUN_141b138c0(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_1405cbcc0* cur = freeList; cur != nullptr; ) {
        Node_1405cbcc0* p = cur;
        cur = cur->next;
        FUN_141b138c0(this, p);
    }
    size = 0;
    FUN_141b13890(this);
}
}   // namespace f4m_1405cbcc0

// @f4 0x1405cbec0
namespace f4m_1405cbec0 {
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Page_1405cbec0 {
    uint64_t items[6];
    Page_1405cbec0* next;
};

struct ChunkQueue_1405cbec0 {
    uint64_t unk00;
    Page_1405cbec0* head;
    Page_1405cbec0** tailNext;
    Page_1405cbec0* tail;
    Page_1405cbec0* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;

    void PopFrontPage(Page_1405cbec0* cur, Page_1405cbec0* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b138c0(this, cur);
        head = next;
    }

    ~ChunkQueue_1405cbec0();
};

// Drains remaining uint64 items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_1405cbec0::~ChunkQueue_1405cbec0() {
    while (count != 0) {
        Page_1405cbec0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[6]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_1405cbec0* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_1405cbec0
