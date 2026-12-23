// src/f4staging/f4blk_140730000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140736240
namespace f4m_140736240 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node140736240 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node140736240* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls140736240 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node140736240* f18;   // +0x18
};

struct A140736240 {
    void* f0;
    void* f8;
};

struct S140736240 {
    uint64_t f0;
    int f8;
};

extern bool FUN_140735f60(Cls140736240*, Node140736240*, int*, A140736240*, void*, void*, S140736240*, bool);
extern void* FUN_141b138a0(Cls140736240*, int);

bool FUN_140736240(Cls140736240* self, Node140736240** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node140736240* cur = *pp;
    A140736240 a;
    a.f8 = 0;
    int status = 0;
    S140736240 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = FUN_140735f60(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node140736240* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node140736240*)FUN_141b138a0(self, 0x80);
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
}   // namespace f4m_140736240

// @f4 0x140736320
namespace f4m_140736320 {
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
bool FUN_140736240(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool FUN_140736320(Pool* pool, void* first, void* second, void* third, bool flag)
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
    return FUN_140736240(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_140736320

// @f4 0x1407363c0
namespace f4m_1407363c0 {
struct Visitor_1407363c0;

int FUN_140735970(Visitor_1407363c0* v, void* key);

struct Node_1407363c0
{
    void* keys[6];
    Node_1407363c0* children[7];
    uint32_t count;

    int FUN_1407363c0(Visitor_1407363c0** v);
};

int Node_1407363c0::FUN_1407363c0(Visitor_1407363c0** v)
{
    uint32_t n = count;
    int result;
    if (n != 0)
    {
    void** k = keys;
    Node_1407363c0** c = children;
    do
    {
        if (*c)
        {
            result = (*c)->FUN_1407363c0(v);
            if (result != 1) return result;
        }
        result = FUN_140735970(*v, *k);
        if (result != 1) return result;
        ++c; ++k;
    } while (--n);
    if (*c)
        result = (*c)->FUN_1407363c0(v);
    return result;
    }
    return 1;
}
}   // namespace f4m_1407363c0

// @f4 0x140736550
namespace f4m_140736550 {
struct Arg;
void FUN_140736320(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_140736550(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_140736320(a, b, c, d, false);
}
}   // namespace f4m_140736550

// @f4 0x140736570
namespace f4m_140736570 {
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
BlockTree* FUN_140736570(BlockTree* tree)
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
}   // namespace f4m_140736570

// @f4 0x1407365c0
namespace f4m_1407365c0 {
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
BlockTree* FUN_1407365c0(BlockTree* tree)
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
}   // namespace f4m_1407365c0

// @f4 0x140736610
namespace f4m_140736610 {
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
BlockTree* FUN_140736610(BlockTree* tree)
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
}   // namespace f4m_140736610

// @f4 0x140736660
namespace f4m_140736660 {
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
BlockTree* FUN_140736660(BlockTree* tree)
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
}   // namespace f4m_140736660

// @f4 0x1407366e0
namespace f4m_1407366e0 {
extern uint8_t DAT_142cfda98[];
void FUN_141ca4bd0(uint64_t, uint64_t, uint8_t);

uint64_t * FUN_1407366e0(uint64_t *argument1,uint64_t *argument2,uint32_t argument3)

{
  uint64_t value1;
  
  FUN_141ca4bd0((uint64_t)(argument1),(uint64_t)(1),(uint8_t)(1));
  *argument1 = (uint64_t)DAT_142cfda98;
  value1 = *argument2;
  *argument2 = 0;
  argument1[8] = value1;
  *(uint32_t *)(argument1 + 9) = argument3;
  argument1[10] = 0;
  *(uint32_t *)(argument1 + 0xb) = 0;
  return argument1;
}
}   // namespace f4m_1407366e0

// @f4 0x1407367e0
namespace f4m_1407367e0 {
struct TreeNode {
    uint64_t keys[6];
    TreeNode* children[7];
    uint32_t count;
};

struct ReleaseVisitor {
};

struct NodeTree {
    void* unk00;
    uint32_t size;
    int32_t nodeBudget;
    TreeNode* root;
    TreeNode* freeNodes;

    void FUN_140735dd0(TreeNode** slot, ReleaseVisitor& visitor, bool release);
    void FUN_141b138c0(TreeNode* node);
    void FUN_141b13890();
    void FUN_1407367e0();
};

// Releases every node of the tree and of the free list, then resets the tree.
void NodeTree::FUN_1407367e0()
{
    TreeNode* node = root;
    if (node) {
        ReleaseVisitor visitor;
        uint32_t count = node->count;
        if (count) {
            TreeNode** child = node->children;
            do {
                FUN_140735dd0(child, visitor, true);
                ++child;
            } while (--count);
            FUN_140735dd0(child, visitor, true);
        }
        FUN_141b138c0(node);
        nodeBudget -= 6;
    }
    TreeNode** slot = &root;
    *slot = 0;
    TreeNode* entry = freeNodes;
    while (entry) {
        TreeNode* current = entry;
        entry = entry->children[0];
        FUN_141b138c0(current);
    }
    size = 0;
    FUN_141b13890();
}
}   // namespace f4m_1407367e0

// @f4 0x140736990
namespace f4m_140736990 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_140736990(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140736990

// @f4 0x140736a60
namespace f4m_140736a60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1407368e0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140736a60(void* apArg1, int apArg2)
{
    FUN_1407368e0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140736a60

// @f4 0x140736ac0
namespace f4m_140736ac0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140734410(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140736ac0(void* apArg1, int apArg2)
{
    FUN_140734410(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140736ac0

// @f4 0x140736b20
namespace f4m_140736b20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140736b20(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140736b20

// @f4 0x140736b90
namespace f4m_140736b90 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void FUN_140736b90(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace f4m_140736b90

// @f4 0x140736be0
namespace f4m_140736be0 {
extern void FUN_140735dd0(void* self, void* a2, uint32_t* a3, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_140736be0(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    FUN_140735dd0(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_140736be0

// @f4 0x140736c40
namespace f4m_140736c40 {
void FUN_141b138c0(void);

void FUN_140736c40(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        FUN_141b138c0();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_140736c40

// @f4 0x140736c80
namespace f4m_140736c80 {
// src: RTTI .?AVBGSParticleObjectCloneTask@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSParticleObjectCloneTask {
public:
    virtual void FUN_140736ef0();  // vtable slot 2
    virtual void FUN_140736c80();  // vtable slot 3
};

// Does nothing in this class.
void BGSParticleObjectCloneTask::FUN_140736c80()
{
}
}   // namespace f4m_140736c80

// @f4 0x140736c90
namespace f4m_140736c90 {
// src: reasoned name - the owner of the float this accessor returns.
class RateHolder
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float unk18;
    float unk1C;
};

float FUN_140736c90(RateHolder* object)
{
    return object->unk1C;
}
}   // namespace f4m_140736c90

// @f4 0x140736ca0
namespace f4m_140736ca0 {
// Returns the float at offset 0x20 of the object, the ninth float slot.
float FUN_140736ca0(float* fields)
{
    return fields[8];
}
}   // namespace f4m_140736ca0

// @f4 0x140736cb0
namespace f4m_140736cb0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* FUN_140736cb0(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_140736cb0

// @f4 0x140736cc0
namespace f4m_140736cc0 {
struct Node_140736cc0 {
    Node_140736cc0* next;
    void* prev;
    void* item;
};

struct Owner_140736cc0 {
    char unk000[0x170];
    Node_140736cc0* head;
    Node_140736cc0* tail;
    uint32_t count;
};

// Returns the item at the given position in the owner's list, or null.
void* FUN_140736cc0(Owner_140736cc0* owner, uint32_t index)
{
    if (index >= owner->count) {
        return 0;
    }
    uint32_t i = 0;
    for (Node_140736cc0* node = owner->head; node;) {
        void* const& item = (&node->item)[0];
        node = node->next;
        void* value = item;
        if (i++ == index) {
            return value;
        }
    }
    return 0;
}
}   // namespace f4m_140736cc0

// @f4 0x140736d00
namespace f4m_140736d00 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    unsigned int unk180;
};

unsigned int FUN_140736d00(C* self)
{
    return self->unk180;
}
}   // namespace f4m_140736d00

// @f4 0x140736d10
namespace f4m_140736d10 {
struct NiRTTI;
extern const NiRTTI DAT_145a05ec0;

class BSTempEffectParticle {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTempEffectParticle::GetRTTI() const
{
    return &DAT_145a05ec0;
}
}   // namespace f4m_140736d10

// @f4 0x140736d20
namespace f4m_140736d20 {
struct Object_140736d20
{
    uint8_t unk00[0x10];
    uint32_t value; // 0x10
};

// Returns the 32-bit field at offset 0x10.
uint32_t FUN_140736d20(const Object_140736d20* object)
{
    return object->value;
}
}   // namespace f4m_140736d20

// @f4 0x140736d30
namespace f4m_140736d30 {
// src: RTTI .?AVBSTempEffectParticle@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BSTempEffectParticle {
public:
    virtual uint32_t FUN_140736d30();  // vtable slot 47
};

// Returns the constant 4 for this class.
uint32_t BSTempEffectParticle::FUN_140736d30()
{
    return 4;
}
}   // namespace f4m_140736d30

// @f4 0x140736d40
namespace f4m_140736d40 {
struct Object_140736d40
{
    void FUN_140736d40();

    uint8_t unk00[0x58];
    uint32_t value; // 0x58
};

// Sets the field at 0x58 to 1.
void Object_140736d40::FUN_140736d40()
{
    value = 1;
}
}   // namespace f4m_140736d40

// @f4 0x140736d50
namespace f4m_140736d50 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void FUN_140736d50(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_140736d50

// @f4 0x140736dd0
namespace f4m_140736dd0 {
extern void* FUN_141b138a0(void* pool, uint32_t size);

void* FUN_140736dd0(void* pool)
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
}   // namespace f4m_140736dd0

// @f4 0x140736e20
namespace f4m_140736e20 {
// src: reasoned name
struct Source {
    char unknown000[1];
};

struct Target {
    char unknown000[1];
};

struct Object {
    char unknown000[0x40];
    Source source;
    char unknown041[7];
    uint32_t count;
    char unknown04c[4];
    Target target;

    bool FUN_140736e20();
};

void FUN_140735650(Target* target, Source* source, uint32_t count);

// Copies the source into the target; reports false.
bool Object::FUN_140736e20()
{
    FUN_140735650(&target, &source, count);
    return false;
}
}   // namespace f4m_140736e20

// @f4 0x140736ef0
namespace f4m_140736ef0 {
// src: RTTI .?AVBGSParticleObjectCloneTask@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSParticleObjectCloneTask {
public:
    virtual void FUN_140736ef0();  // vtable slot 2
    virtual void FUN_140736c80();  // vtable slot 3
};

// Does nothing in this class.
void BGSParticleObjectCloneTask::FUN_140736ef0()
{
}
}   // namespace f4m_140736ef0

// @f4 0x140736f00
namespace f4m_140736f00 {
// Copies the leading pointer-sized value from src into dst.
void FUN_140736f00(void** dst, void** src) {
    *dst = *src;
}
}   // namespace f4m_140736f00

// @f4 0x140736f10
namespace f4m_140736f10 {
void FUN_140736f20();

void FUN_140736f10(void)
{
    FUN_140736f20();
    return;
}
}   // namespace f4m_140736f10

// @f4 0x140736f20
namespace f4m_140736f20 {
struct BTreeNode {
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTree {
    void* field_0;
    uint32_t size;
    uint32_t nodeCount;
    BTreeNode* root;
    BTreeNode* freeList;
};

struct BTreeSplit {
    uint64_t key;
    BTreeNode* right;
};

struct BTreeInsertState {
    bool* owner;
    uint32_t added;
};

BTreeNode* FUN_141b138a0(BTree* tree, uint32_t size);
bool FUN_140735f60(BTree* tree, BTreeNode* node, int* split, BTreeSplit* result, const uint64_t* key, void* value,
                   BTreeInsertState* state, bool replace);

bool FUN_140736f20(BTree* tree, const uint64_t* key, void* value)
{
    if (!tree->root) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = FUN_141b138a0(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 0;
        tree->root = node;
        node->children[0] = 0;
    }
    BTreeNode* root = tree->root;
    bool seen;
    BTreeSplit result;
    result.right = 0;
    int split = 0;
    BTreeInsertState state = { &seen, 1 };
    bool added = FUN_140735f60(tree, root, &split, &result, key, value, &state, false);
    if (split) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = FUN_141b138a0(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 1;
        node->children[0] = root;
        node->keys[0] = result.key;
        node->children[1] = result.right;
        tree->root = node;
    }
    tree->size += state.added;
    return added;
}
}   // namespace f4m_140736f20
