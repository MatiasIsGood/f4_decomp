// src/f4staging/f4blk_140800000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <atomic>
#include <stdint.h>

// @f4 0x1408050a0
namespace f4m_1408050a0 {
extern uint8_t DAT_142c496c8;
extern unsigned char DAT_142c52e70[];

void FUN_141b10d00(void*);
bool FUN_141b10d50(void*, const BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t) throw();
uint32_t FUN_141b10d80(void*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t);

struct Object
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0x8];
    BSTArrayBase m18;
};

struct Object2
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0x8];
    uint32_t m18;
};

struct FunctorStorage
{
    void* vtable;
    Object* allocator;
};

Object* FUN_1408050a0(Object* aCopy, Object2* aOther)
{
    FunctorStorage functor;
    aCopy->m0 = 0x80000000;
    FUN_141b10d00(&aCopy->m18);
    functor.vtable = DAT_142c52e70;
    functor.allocator = aCopy;
    FUN_141b10d50(&aCopy->m18, *(BSTArrayBase::IAllocatorFunctor*)&functor, aOther->m18, 8);

    uint32_t count = aOther->m18;
    void* first;
    if (count == 0)
        first = 0;
    else if ((aOther->m0 & 0x80000000) != 0)
        first = (uint8_t*)aOther + 8;
    else
        first = *(void**)((uint8_t*)aOther + 8);

    void* last = 0;
    if (count != 0)
    {
        void* src;
        if ((aOther->m0 & 0x80000000) != 0)
            src = (uint8_t*)aOther + 8;
        else
            src = *(void**)((uint8_t*)aOther + 8);
        last = (uint8_t*)src + (uint64_t)count * 8;
    }

    if (first != last)
    {
        void* cur = first;
        do
        {
            uint32_t newCount = aCopy->m0 & 0x7fffffff;
            functor.vtable = DAT_142c52e70;
            functor.allocator = aCopy;
            uint32_t index = FUN_141b10d80(&aCopy->m18, *(BSTArrayBase::IAllocatorFunctor*)&functor, newCount, 8);
            functor.vtable = &DAT_142c496c8;
            if (index != 0xffffffff)
            {
                void* destBase;
                if ((aCopy->m0 & 0x80000000) != 0)
                    destBase = (uint8_t*)aCopy + 8;
                else
                    destBase = *(void**)((uint8_t*)aCopy + 8);
                void* dest = (uint8_t*)destBase + (uint64_t)index * 8;
                if (dest != 0)
                    *(void**)dest = *(void**)cur;
            }
            cur = (uint8_t*)cur + 8;
        } while (cur != last);
    }
    return aCopy;
}
}   // namespace f4m_1408050a0

// @f4 0x1408051c0
namespace f4m_1408051c0 {
void FUN_141b10d00(void*);

void* FUN_1408051c0(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_1408051c0

// @f4 0x1408051f0
namespace f4m_1408051f0 {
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
BlockTree* FUN_1408051f0(BlockTree* tree)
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
}   // namespace f4m_1408051f0

// @f4 0x140805240
namespace f4m_140805240 {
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
BlockTree* FUN_140805240(BlockTree* tree)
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
}   // namespace f4m_140805240

// @f4 0x140805290
namespace f4m_140805290 {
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
BlockTree* FUN_140805290(BlockTree* tree)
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
}   // namespace f4m_140805290

// @f4 0x1408052e0
namespace f4m_1408052e0 {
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

void* FUN_1408052e0(void* apArg1)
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
}   // namespace f4m_1408052e0

// @f4 0x140805320
namespace f4m_140805320 {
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
BlockTree* FUN_140805320(BlockTree* tree)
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
}   // namespace f4m_140805320

// @f4 0x140805370
namespace f4m_140805370 {
void FUN_1408050a0(void* apThis);

void* FUN_140805370(void* apThis)
{
	FUN_1408050a0(apThis);
	return apThis;
}
}   // namespace f4m_140805370

// @f4 0x140805390
namespace f4m_140805390 {
void FUN_141b10d00(void*);

void* FUN_140805390(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_140805390

// @f4 0x1408054b0
namespace f4m_1408054b0 {
// src: reasoned name. A named value: the name part, then an optional 32-bit value (+0x20, flag +0x24).
struct NamedOptionalValue_20 {
    char name[0x20];   // 00
    uint32_t value;    // 20
    bool present;      // 24
};

void FUN_1408050a0(void* name, const void* source);  // builds the name part

// src: reasoned name (a constructor, written out). Builds the name and takes the value; returns the object.
NamedOptionalValue_20* FUN_1408054b0(NamedOptionalValue_20* object, const void* source, const uint32_t* value)
{
    FUN_1408050a0(object->name, source);
    uint32_t taken = *value;
    object->present = true;
    object->value = taken;
    return object;
}
}   // namespace f4m_1408054b0

// @f4 0x140805500
namespace f4m_140805500 {
extern "C" {
void FUN_141b41e60(void* elem);
void FUN_141b11be0(void* arr);
void FUN_141b10fc0(void* member);
}

struct _140805500_Elem {
    uint8_t bytes[8];
};

struct _SmallArr_140805500 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[32];
    };
    uint32_t size;

    void* Data() { return local ? (void*)inlineBuf : buf; }
    void Clear_140805500();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void _SmallArr_140805500::Clear_140805500() {
    if (Data()) {
        uint32_t n = size;
        _140805500_Elem* p = (_140805500_Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            FUN_141b41e60(&p[i]);
        }
        FUN_141b11be0(this);
        size = 0;
    }
    FUN_141b10fc0(&size);
}
}   // namespace f4m_140805500

// @f4 0x140805590
namespace f4m_140805590 {
struct Node_140805590 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_140805590* next;
    };
    uint32_t count;
};

struct Tree_140805590;
extern "C" void FUN_140804670(Tree_140805590* self, void** child, void* scratch, bool flag);
extern "C" void FUN_141b138c0(Tree_140805590* self, void* node);
extern "C" void FUN_141b13890(Tree_140805590* self);

struct Tree_140805590 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_140805590* root;
    Node_140805590* freeList;

    void FUN_140805590();
};

void Tree_140805590::FUN_140805590() {
    Node_140805590* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                FUN_140804670(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            FUN_140804670(this, p, &scratch, true);
        }
        FUN_141b138c0(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_140805590* cur = freeList; cur != nullptr; ) {
        Node_140805590* p = cur;
        cur = cur->next;
        FUN_141b138c0(this, p);
    }
    size = 0;
    FUN_141b13890(this);
}
}   // namespace f4m_140805590

// @f4 0x140805660
namespace f4m_140805660 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct FixedStr_140805660 {
    void* data;
    ~FixedStr_140805660() {
        FUN_141b41e60(this);
    }
};

struct Item_140805660 {
    uint64_t unk00;
    FixedStr_140805660 str1;
    FixedStr_140805660 str2;
    uint8_t unk18[0x18];
};

struct Page_140805660 {
    Item_140805660 items[32];
    Page_140805660* next;
};

struct ChunkQueue_140805660 {
    uint64_t unk00;
    Page_140805660* head;
    Page_140805660** tailNext;
    Page_140805660* tail;
    Page_140805660* freeList;
    Item_140805660* headPtr;
    Item_140805660* curItem;
    uint32_t count;

    void PopFrontPage(Page_140805660* cur, Page_140805660* next) {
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

    ~ChunkQueue_140805660();
};

// Destroys remaining dual-string items and frees active and free-list pages.
// src: reasoned name
ChunkQueue_140805660::~ChunkQueue_140805660() {
    while (count != 0) {
        curItem->~Item_140805660();
        Page_140805660* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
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
        Page_140805660* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_140805660

// @f4 0x1408057c0
namespace f4m_1408057c0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x10 bytes inline (count after the inline space).
struct SmallArrayNoDtor10 : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
};

void FUN_141b11be0(void* allocator);      // frees the heap block of a small array
void FUN_141b10fc0(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void FUN_1408057c0(SmallArrayNoDtor10* array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        FUN_141b11be0(array);
        array->size = 0;
    }
    FUN_141b10fc0(array);
}
}   // namespace f4m_1408057c0

// @f4 0x140805800
namespace f4m_140805800 {
// Reference slot released by the shared ref-counted release routine.
struct RefSlot
{
    void* pointer;   // +0x00
};

// Object holding two released slots at +0x08 and +0x10.
struct RefSlotHolder
{
    void*   unk00;    // +0x00
    RefSlot first;    // +0x08
    RefSlot second;   // +0x10
};

void FUN_141b41e60(RefSlot* slot);

// Releases both held references, the second one in tail position.
void FUN_140805800(RefSlotHolder* self)
{
    FUN_141b41e60(&self->second);
    return FUN_141b41e60(&self->first);
}
}   // namespace f4m_140805800

// @f4 0x1408058b0
namespace f4m_1408058b0 {
extern "C" void* FUN_140805f60(void*, const void*);

struct NiQuaternion
{
    int m_fW;
    int m_fX;
    int m_fY;
    int m_fZ;

    NiQuaternion FUN_1408058b0(const NiQuaternion& q) const;
};

NiQuaternion NiQuaternion::FUN_1408058b0(const NiQuaternion& q) const
{
    NiQuaternion qtemp;
    qtemp.m_fW = m_fW;
    qtemp.m_fX = m_fX;
    qtemp.m_fY = m_fY;
    qtemp.m_fZ = m_fZ;
    return *(NiQuaternion*)FUN_140805f60(&qtemp, &q);
}
}   // namespace f4m_1408058b0

// @f4 0x140805960
namespace f4m_140805960 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    unsigned char m0; // +0x0
};

extern void* DAT_1458d0770;
extern void* DAT_145a58570;
unsigned char FUN_14160ed40(void*, void*);
unsigned char FUN_14160ee10(void*, void*, void*);

// src: PC_PDB_2019 names this the operator() of BSTScrapSet<SubgraphIdentifier>::SetForEachConstShimFunctor for a
// lambda, which has no name a source can spell, so the placeholder stays
int FUN_140805960(Object* apArg1, void* apArg2)
{
    Object2* value = apArg1->m0;
    if ((FUN_14160ed40(DAT_1458d0770, apArg2)) == 0)
    {
        int value2;
        if ((FUN_14160ee10(DAT_1458d0770, apArg2, DAT_145a58570)) == 0 && value->m0->m0 == 0)
        {
            value2 = 0;
        }
        else
        {
            value2 = 1;
        }
        value->m0->m0 = value2;
    }
    return 1;
}
}   // namespace f4m_140805960

// @f4 0x1408059c0
namespace f4m_1408059c0 {
extern unsigned __int64 DAT_145b02e50;

struct SyncInfo_1408059c0
{
    char pad00[0x40];
    float fCurrentTime;
    float fTimeMultiplier;
    float fDuration;
};
struct GetSyncInfoFunctor_1408059c0 { SyncInfo_1408059c0* SyncInfo; };
struct ProjectDBData_1408059c0
{
    char pad00[0xd8];
    char EventNamesA;
};
struct AnimationGraph_1408059c0
{
    char pad00[0x1c8];
    char CharacterInstance;
    char pad01[0x370 - 0x1c8 - 1];
    ProjectDBData_1408059c0* pProjectDBData;
};
struct SmartPointer_1408059c0 { AnimationGraph_1408059c0* pPtr; };
struct Visitor_1408059c0 { GetSyncInfoFunctor_1408059c0* rFunctor; };

extern "C" unsigned __int64* FUN_1416269a0(AnimationGraph_1408059c0* graph);
extern "C" void FUN_141704fc0(char* characterInstance, char* eventNames, float* currentTime, float* timeMultiplier, float* duration, void* syncInfo);

int FUN_1408059c0(Visitor_1408059c0* visitor, SmartPointer_1408059c0* aspGraph)
{
    int result = 1;
    if (aspGraph->pPtr != 0)
    {
        unsigned __int64* typeInfo = FUN_1416269a0(aspGraph->pPtr);
        unsigned __int64 expectedType = DAT_145b02e50;
        if (*typeInfo == expectedType)
        {
            ProjectDBData_1408059c0* projectDBData = aspGraph->pPtr->pProjectDBData;
            GetSyncInfoFunctor_1408059c0* functor = visitor->rFunctor;
            if (projectDBData != 0 && &projectDBData->EventNamesA != 0)
            {
                FUN_141704fc0(&aspGraph->pPtr->CharacterInstance,
                              &projectDBData->EventNamesA,
                              &functor->SyncInfo->fCurrentTime,
                              &functor->SyncInfo->fTimeMultiplier,
                              &functor->SyncInfo->fDuration,
                              functor->SyncInfo);
            }
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_1408059c0

// @f4 0x140805a50
namespace f4m_140805a50 {
enum ForEachResult_140805a50
{
    FOREACH_STOP = 0,
    FOREACH_CONTINUE = 1
};

class hkbCharacter
{
public:
    char data[8];
};

namespace BShkbUtils
{
    bool IsGraphInTransition(const hkbCharacter& arCharacter);
}

struct HkClassInfo_140805a50
{
    void* type;
};

class BShkbAnimationGraph
{
public:
    char pad000[0x1c8];
    hkbCharacter characterInstance;     // 0x1c8
};

extern void* DAT_145b02e50;
HkClassInfo_140805a50* FUN_1416269a0(BShkbAnimationGraph* apGraph);

struct BSTSmartPointer_BShkbAnimationGraph
{
    BShkbAnimationGraph* pPtr;
};

struct GraphInTransitionFunctor_140805a50
{
    bool bInTransition;
    void operator()(const BShkbAnimationGraph& arGraph)
    {
        bInTransition = bInTransition || BShkbUtils::IsGraphInTransition(arGraph.characterInstance);
    }
};

struct VisithkbGraphFunctor_140805a50
{
    GraphInTransitionFunctor_140805a50& rFunctor;

    ForEachResult_140805a50 FUN_140805a50(const BSTSmartPointer_BShkbAnimationGraph& aspGraph) const;
};

// src: PC_PDB_2019 0x140805a50 (AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::GraphInTransitionFunctor>::operator())
ForEachResult_140805a50 VisithkbGraphFunctor_140805a50::FUN_140805a50(const BSTSmartPointer_BShkbAnimationGraph& aspGraph) const
{
    if (aspGraph.pPtr && FUN_1416269a0(aspGraph.pPtr)->type == DAT_145b02e50)
        rFunctor(*aspGraph.pPtr);
    return FOREACH_CONTINUE;
}
}   // namespace f4m_140805a50

// @f4 0x140805ac0
namespace f4m_140805ac0 {
struct UnkTyped_140805ac0
{
    void* type;  // 00
};

struct UnkOwner_140805ac0
{
    void* handler;  // 00
};

extern void* DAT_145b02e50;

UnkTyped_140805ac0* FUN_1416269a0(void* object);
int FUN_140805d10(void* handler, void* object, UnkTyped_140805ac0* typed);
int FUN_140805ac0(UnkOwner_140805ac0* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140805ac0* typed = FUN_1416269a0(*object);
        if (typed->type == DAT_145b02e50)
        {
            result = FUN_140805d10(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140805ac0

// @f4 0x140805b20
namespace f4m_140805b20 {
struct UnkTyped_140805b20
{
    void* type;  // 00
};

struct UnkOwner_140805b20
{
    void* handler;  // 00
};

extern void* DAT_145b02e50;

UnkTyped_140805b20* FUN_1416269a0(void* object);
int FUN_140805e10(void* handler, void* object, UnkTyped_140805b20* typed);
int FUN_140805b20(UnkOwner_140805b20* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140805b20* typed = FUN_1416269a0(*object);
        if (typed->type == DAT_145b02e50)
        {
            result = FUN_140805e10(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140805b20

// @f4 0x140805b80
namespace f4m_140805b80 {
extern "C" void** FUN_1416269a0(void* object);
extern "C" bool FUN_141704c80(void* map, void* key, void* value);
extern "C" void* DAT_145b02e50;

struct Target
{
    uint8_t m_auGap000[0x1c8];
    uint8_t m_kMap1c8[1];     // 0x1c8
    uint8_t m_auGap1c9[0x1a7];
    void* m_pField370;        // 0x370
};

struct Owner
{
    void* m_pKey;       // 0x00
    uint8_t* m_pFlag;   // 0x08
};

struct Self
{
    Owner* m_pOwner;  // 0x00
};

int FUN_140805b80(Self* self, Target** arg)
{
    int result = 1;
    Target* target = *arg;
    if (target)
    {
        if (*(void**)FUN_1416269a0(target) == DAT_145b02e50)
        {
            Target* target2 = *arg;
            Owner* owner = self->m_pOwner;
            void* field = target2->m_pField370;
            if (field)
            {
                void* sub = (uint8_t*)field + 0xa8;
                if (sub)
                {
                    int result = FUN_141704c80(target2->m_kMap1c8, sub, owner->m_pKey);
                    *owner->m_pFlag = result;
                }
            }
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_140805b80

// @f4 0x140805c00
namespace f4m_140805c00 {
// src: reasoned name unknown; kept as the placeholder.

struct Captures140805c00 {
    uint8_t* result;
    void* arg1;
    void* arg2;
};

struct Visitor140805c00 {
    Captures140805c00* captures;
    uint32_t FUN_140805c00(void** item);
};

void** FUN_1416269a0(void* obj);
bool FUN_14161c4c0(void* obj, void* arg1, void* arg2);
extern void* DAT_145b02e50;

// Visits one item: when its kind record matches the global kind, stores the
// query result and stops (returns 0); otherwise continues (returns 1).
uint32_t Visitor140805c00::FUN_140805c00(void** item)
{
    uint32_t keepGoing = 1;
    if (*item) {
        void** kind = FUN_1416269a0(*item);
        if (*kind == DAT_145b02e50) {
            Captures140805c00* c = captures;
            uint32_t found = FUN_14161c4c0(*item, c->arg1, c->arg2);
            *c->result = (uint8_t)found;
            keepGoing = 0;
        }
    }
    return keepGoing;
}
}   // namespace f4m_140805c00

// @f4 0x140805c70
namespace f4m_140805c70 {
uint64_t FUN_141704fc0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint32_t FUN_140805c70(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x370);
    if (value1 == 0) {
        return 0;
    }
    if (value1 + 0xd8 == 0) {
        return 0;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_141704fc0(arg2 + 0x1c8, value1 + 0xd8, value2 + 0x40, value2 + 0x44, value2 + 0x48, value2);
    return 0;
}
}   // namespace f4m_140805c70

// @f4 0x140805cc0
namespace f4m_140805cc0 {
// src: reasoned name. An element whose part at +0x1c8 is tested.
struct TestedPartOwner {
    char unk000[0x1c8];
    char part[8];  // 1C8
};

bool FUN_1417050c0(void* part);  // the test

// src: reasoned name. A visitor remembering whether any element passed.
struct AnyPartVisitor {
    bool any;  // 00
};

// src: reasoned name (one instance of a visitor template). Remembers whether any element's part passes the test;
// always asks for the next one.
uint32_t FUN_140805cc0(AnyPartVisitor* visitor, TestedPartOwner* element)
{
    visitor->any = visitor->any || FUN_1417050c0(element->part);
    return 1;
}
}   // namespace f4m_140805cc0

// @f4 0x140805d10
namespace f4m_140805d10 {
struct SmallArr_140805d10 {
    uint32_t capacity;
    uint32_t unk04;
    union {
        uint64_t* heap;
        uint64_t local[2];
    };
    BSTArrayBase base;
    uint32_t unk1C;
    uint32_t unk20;
    uint8_t flag24;
};

extern void* DAT_145a58600;
extern int32_t FUN_1416f3a80(void* mgr, void* arg2, uint64_t* elem, uint32_t* p20);

uint32_t FUN_140805d10(SmallArr_140805d10* arr, void* arg2) {
    bool done = false;
    for (uint32_t i = 0; i < arr->base.size && !done; ++i) {
        uint64_t* d = (arr->capacity & 0x80000000) ? arr->local : arr->heap;
        int32_t res = FUN_1416f3a80(DAT_145a58600, arg2, &d[i], &arr->unk20);
        done = (res != 0);
        if (res == 2) {
            uint32_t size = arr->base.size;
            uint32_t count = 1;
            uint32_t rem = size - i - 1;
            if (rem < count) {
                count = rem;
            }
            uint32_t src = size - count;
            uint64_t* d2 = (arr->capacity & 0x80000000) ? arr->local : arr->heap;
            arr->base.MoveItems(d2, i, src, count, sizeof(uint64_t));
            arr->base.size--;
        } else if (res == 1) {
            arr->flag24 = 0;
        }
    }
    return arr->flag24 != 0;
}
}   // namespace f4m_140805d10

// @f4 0x140805e10
namespace f4m_140805e10 {
// src: PC_PDB_2019 0x140805e10

namespace BSContainer {
enum ForEachResult {
    kContinue = 1,
    kStop = 0
};
}

class BShkbAnimationGraph;

struct SubgraphIdentifier {
    void* pData;
};

struct SubgraphHandle {
    void* pData;
};

extern "C" void FUN_1414a5bd0(SubgraphIdentifier* identifier);

class BSBehaviorGraphSwapSingleton {
public:
    bool ReleaseSubGraph(BShkbAnimationGraph& graph,
                         SubgraphHandle const& handle,
                         SubgraphIdentifier& identifier,
                         bool remove);
};

extern BSBehaviorGraphSwapSingleton* DAT_145a58600;

struct SubBehaviorArray {
    uint32_t capacity;
    union {
        void* heapBuffer;
        char inlineBuffer[8];
    };
    uint64_t allocatorPad;
    BSTArrayBase base;

    void* Data() {
        return (capacity & 0x80000000u) ? (void*)inlineBuffer : heapBuffer;
    }
};

namespace {
struct SubBehaviorReleaseFunctor {
    BSContainer::ForEachResult operator()(BShkbAnimationGraph& arAnimGraphC);

    SubBehaviorArray* pArray;
};
}

BSContainer::ForEachResult SubBehaviorReleaseFunctor::operator()(BShkbAnimationGraph& arAnimGraphC)
{
    SubgraphIdentifier identifier;
    FUN_1414a5bd0(&identifier);

    uint32_t index = 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (index < pArray->base.size) {
        do {
            if (identifier.pData != 0)
                break;
            SubgraphHandle const& handle = ((SubgraphHandle*)pArray->Data())[index];
            if (DAT_145a58600->ReleaseSubGraph(arAnimGraphC, handle, identifier, true)) {
                uint32_t count = pArray->base.size;
                uint32_t moveCount = 1;
                uint32_t tail = count - index - 1;
                if (tail < moveCount)
                    moveCount = tail;
                uint32_t sourceIndex = count - moveCount;
                BSTArrayBase* base = &pArray->base;
                base->MoveItems(pArray->Data(), index, sourceIndex, moveCount, sizeof(SubgraphHandle));
                --base->size;
            } else {
                ++index;
            }
        } while (index < pArray->base.size);
    }

    return result;
}
}   // namespace f4m_140805e10

// @f4 0x140805f10
namespace f4m_140805f10 {
struct Sub_140805f10
{
    int dummy;
};

struct Inner_140805f10
{
    char pad00[0xa8];
    Sub_140805f10 sub;          // 0xa8
};

struct Object_140805f10
{
    char pad000[0x1c8];
    char field1c8[0x370 - 0x1c8];
    Inner_140805f10* inner;     // 0x370
};

struct Context_140805f10
{
    void* context;              // 0x00
    char* result;               // 0x08
};

uint8_t FUN_141704c80(void* field, Sub_140805f10* sub, void* context);

int FUN_140805f10(Context_140805f10* self, Object_140805f10* object)
{
    Inner_140805f10* inner = object->inner;
    if (inner)
    {
        Sub_140805f10* sub = &inner->sub;
        if (sub)
            *self->result = FUN_141704c80(object->field1c8, sub, self->context);
    }
    return 0;
}
}   // namespace f4m_140805f10

// @f4 0x140805f60
namespace f4m_140805f60 {
class NiQuaternion
{
public:
    NiQuaternion& operator*=(NiQuaternion const& q);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PC_PDB_2019 0x140805f60
NiQuaternion& NiQuaternion::operator*=(NiQuaternion const& q)
{
    float t3 = m_fW * q.m_fW - m_fX * q.m_fX - m_fY * q.m_fY - m_fZ * q.m_fZ;
    float t0 = m_fW * q.m_fX + q.m_fW * m_fX + m_fY * q.m_fZ - m_fZ * q.m_fY;
    float t1 = m_fW * q.m_fY + m_fY * q.m_fW + m_fZ * q.m_fX - q.m_fZ * m_fX;
    float t2 = m_fW * q.m_fZ + m_fZ * q.m_fW + q.m_fY * m_fX - m_fY * q.m_fX;
    m_fW = t3;
    m_fX = t0;
    m_fY = t1;
    m_fZ = t2;
    return *this;
}
}   // namespace f4m_140805f60
