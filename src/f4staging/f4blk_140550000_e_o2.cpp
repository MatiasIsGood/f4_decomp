// src/f4staging/f4blk_140550000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x14055e040
namespace f4m_14055e040 {
struct Node_14055e040;
struct Leaf_14055e040;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_14055e040 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_14055e040* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_14055e040* AsLeaf();
};

struct Node_14055e040 {
    uint8_t unk00[0x128];
    Object_14055e040** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_14055d510(void* visitor, Leaf_14055e040* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_14055e040(Object_14055e040* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_14055e040* leaf = object->AsLeaf()) {
            result = FUN_14055d510(visitor, leaf);
        } else if (Node_14055e040* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_14055e040* child = node->children[i];
                result = FUN_14055e040(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_14055e040

// @f4 0x14055e100
namespace f4m_14055e100 {
struct Node_14055e100;
struct Leaf_14055e100;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_14055e100 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_14055e100* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_14055e100* AsLeaf();
};

struct Node_14055e100 {
    uint8_t unk00[0x128];
    Object_14055e100** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_14055d7d0(void* visitor, Leaf_14055e100* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_14055e100(Object_14055e100* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_14055e100* leaf = object->AsLeaf()) {
            result = FUN_14055d7d0(visitor, leaf);
        } else if (Node_14055e100* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_14055e100* child = node->children[i];
                result = FUN_14055e100(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_14055e100

// @f4 0x14055e1c0
namespace f4m_14055e1c0 {
struct Node_14055e1c0;
struct Leaf_14055e1c0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_14055e1c0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_14055e1c0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_14055e1c0* AsLeaf();
};

struct Node_14055e1c0 {
    uint8_t unk00[0x128];
    Object_14055e1c0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_14055d5a0(void* visitor, Leaf_14055e1c0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_14055e1c0(Object_14055e1c0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_14055e1c0* leaf = object->AsLeaf()) {
            result = FUN_14055d5a0(visitor, leaf);
        } else if (Node_14055e1c0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_14055e1c0* child = node->children[i];
                result = FUN_14055e1c0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_14055e1c0

// @f4 0x14055e2d0
namespace f4m_14055e2d0 {
// The BSFixedString default constructor.  src: traced callee
extern "C" void FUN_141b41ca0(void* pString);

// The object holding five strings.  src: reasoned name
struct StringOwner {
    uint64_t m_string00;   // +0x00
    uint64_t m_string08;   // +0x08
    uint64_t m_string10;   // +0x10
    uint64_t m_string18;   // +0x18
    uint64_t m_string20;   // +0x20
};

// Constructs the five strings.  src: reasoned name
StringOwner* FUN_14055e2d0(StringOwner* self)
{
    FUN_141b41ca0(&self->m_string00);
    FUN_141b41ca0(&self->m_string08);
    FUN_141b41ca0(&self->m_string10);
    FUN_141b41ca0(&self->m_string18);
    FUN_141b41ca0(&self->m_string20);
    return self;
}
}   // namespace f4m_14055e2d0

// @f4 0x14055e3c0
namespace f4m_14055e3c0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_14055e660();
void FUN_141b0f450(uint64_t, uint64_t);
uint64_t FUN_141b0e470(uint64_t);
void FUN_141b14580(uint64_t, uint64_t);

void FUN_14055e3c0(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  FUN_14055e660();
  value1 = *argument1;
  if (value1 != 0) {
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    value2 = FUN_141b0e470((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)));
    FUN_141b14580((uint64_t)(value2),(uint64_t)(value1));
    *argument1 = 0;
  }
  return;
}
}   // namespace f4m_14055e3c0

// @f4 0x14055e420
namespace f4m_14055e420 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

struct ScrapHeap_14055e420
{
    void FUN_141b14580(void* block); // frees a block
};

void                 FUN_141b0f450(MemoryManager* manager, uint32_t* state);
ScrapHeap_14055e420* FUN_141b0e470(MemoryManager* manager); // the thread's scrap heap

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct Buffer_14055e420
{
    void FUN_14055e420();
    void FUN_14055e660(); // releases the contents

    void* block; // 0x00
};

// Releases the contents and returns the block to the thread's scrap heap.
void Buffer_14055e420::FUN_14055e420()
{
    FUN_14055e660();
    void* b = block;
    if (b)
    {
        FUN_141b0e470(&MemoryManager::GetSingleton())->FUN_141b14580(b);
        block = NULL;
    }
}
}   // namespace f4m_14055e420

// @f4 0x14055e4a0
namespace f4m_14055e4a0 {
uint64_t FUN_141b41e60(uint64_t);

uint64_t FUN_14055e4a0(uint64_t arg1)
{
    FUN_141b41e60((arg1 + 0x20));
    FUN_141b41e60(arg1 + 0x18);
    FUN_141b41e60(arg1 + 0x10);
    FUN_141b41e60(arg1 + 0x8);
    return FUN_141b41e60(arg1);
}
}   // namespace f4m_14055e4a0

// @f4 0x14055e540
namespace f4m_14055e540 {
// src: PC_PDB_2019 0x14055e540

class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b13f70(ScrapHeap* heap, size_t size, size_t alignment);

class ModelReferenceEffect;

struct ListNode_14055e540
{
    ListNode_14055e540* pNext;      // 0x00
    ListNode_14055e540* pPrev;      // 0x08
    ModelReferenceEffect* value;    // 0x10
};

struct List_14055e540
{
    ListNode_14055e540* pHead;      // 0x00
};

bool FUN_14055e800(List_14055e540* list);

bool FUN_14055e540(List_14055e540* list, ModelReferenceEffect* const& aValue)
{
    bool result = false;
    if (list->pHead || FUN_14055e800(list))
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ListNode_14055e540* pNode = (ListNode_14055e540*)FUN_141b13f70(DAT_1438cc980.GetThreadScrapHeap(), sizeof(ListNode_14055e540), 8);
        if (pNode)
        {
            new (&pNode->value) ModelReferenceEffect*(aValue);
            pNode->pPrev = list->pHead;
            pNode->pNext = list->pHead->pNext;
            list->pHead->pNext->pPrev = pNode;
            list->pHead->pNext = pNode;
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_14055e540

// @f4 0x14055e5f0
namespace f4m_14055e5f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_14055e5f0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, 24, 8);
}
}   // namespace f4m_14055e5f0

// @f4 0x14055e660
namespace f4m_14055e660 {
// One node of a circular doubly linked list.  src: reasoned name
struct ListNode {
    ListNode* m_pNext;          // 0x00
    ListNode* m_pPrev;          // 0x08
};

// The owner: its head is a sentinel node.  src: reasoned name
struct ListOwner {
    ListNode* m_pHead;          // 0x00
};

// The memory manager and its thread mode word.  src: reasoned name
extern "C" char DAT_1438cc980[];
extern "C" int DAT_1438cce00;

extern "C" void FUN_141b0f450(void* manager, void* mode);
extern "C" void* FUN_141b0e470(void* manager);
extern "C" void FUN_141b14580(void* heap, void* block);

// Frees every node of the list and re-links the sentinel to itself.
// src: reasoned name
void FUN_14055e660(ListOwner* self)
{
    if (self->m_pHead != 0) {
        ListNode* node = self->m_pHead->m_pNext;
        while (node != self->m_pHead) {
            ListNode* next = node->m_pNext;

            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

            FUN_141b14580(FUN_141b0e470(DAT_1438cc980), node);
            node = next;
        }

        self->m_pHead->m_pPrev = self->m_pHead;
        self->m_pHead->m_pNext = self->m_pHead;
    }
}
}   // namespace f4m_14055e660

// @f4 0x14055e6f0
namespace f4m_14055e6f0 {
// Copies a decal record (a different layout) into the object that owns the decal state, field by field. The two
// layouts do not line up, so every field is copied on its own; the last field is the result of a lookup by one of the
// source flags, and only the id of that result is kept.

// src: the field offsets come from the machine code; the record is not in include/ yet (Q5).
struct DecalRecord
{
    uint32_t    unknown_00;         // 0x00
    char        unknown_04[4];
    const void* texture;            // 0x08
    const void* normal;             // 0x10
    uint32_t    unknown_18;         // 0x18
    char        unknown_1c[4];
    const void* unknown_20;         // 0x20
    const void* unknown_28;         // 0x28
    uint32_t    unknown_30;         // 0x30
    uint32_t    unknown_34;         // 0x34
    uint32_t    unknown_38;         // 0x38
    uint32_t    unknown_3c;         // 0x3c
    uint32_t    unknown_40;         // 0x40
    uint32_t    unknown_44;         // 0x44
    uint32_t    unknown_48;         // 0x48
    char        unknown_4c[4];
    const void* unknown_50;         // 0x50
    const void* unknown_58;         // 0x58
    uint32_t    unknown_60;         // 0x60
    uint8_t     unknown_64;         // 0x64
    uint8_t     unknown_65;         // 0x65
    uint8_t     unknown_66;         // 0x66
    uint8_t     form_type;          // 0x67
    uint8_t     unknown_68;         // 0x68
    uint8_t     unknown_69;         // 0x69
    uint8_t     unknown_6a;         // 0x6a
    uint8_t     unknown_6b;         // 0x6b
    uint8_t     unknown_6c;         // 0x6c
    uint8_t     unknown_6d;         // 0x6d
    uint8_t     unknown_6e;         // 0x6e
};

// The object the record is copied into; it is in include/ under its class name, which RTTI does not give for this
// address, so the fields are laid out here instead (Q5).
struct DecalState
{
    uint32_t    unknown_00;         // 0x00
    char        unknown_04[4];
    const void* texture;            // 0x08
    const void* normal;             // 0x10
    uint32_t    unknown_18;         // 0x18
    char        unknown_1c[4];
    const void* unknown_20;         // 0x20
    const void* unknown_28;         // 0x28
    uint32_t    unknown_30;         // 0x30
    char        unknown_34[0x18];
    uint32_t    unknown_4c;         // 0x4c
    uint32_t    unknown_50;         // 0x50
    uint32_t    unknown_54;         // 0x54
    uint32_t    unknown_58;         // 0x58
    uint32_t    unknown_5c;         // 0x5c
    uint32_t    unknown_60;         // 0x60
    char        unknown_64[4];
    const void* unknown_68;         // 0x68
    const void* unknown_70;         // 0x70
    char        unknown_78[8];
    uintptr_t   form_id;            // 0x80
    char        unknown_88[8];
    uint32_t    unknown_90;         // 0x90
    uint8_t     unknown_94;         // 0x94
    uint8_t     unknown_95;         // 0x95
    uint8_t     unknown_96;         // 0x96
    uint8_t     unknown_97;         // 0x97
    uint8_t     unknown_98;         // 0x98
    char        unknown_99[1];
    uint8_t     unknown_9a;         // 0x9a
    char        unknown_9b[1];
    uint8_t     unknown_9c;         // 0x9c
    uint8_t     unknown_9d;         // 0x9d
    char        unknown_9e[1];
    uint8_t     unknown_9f;         // 0x9f
    uint8_t     unknown_a0;         // 0xa0
};

// Looks up a form by the decal's form type; its id is the last value the decal keeps.
struct DecalForm
{
    char     unknown_00[0x14];
    uint32_t form_id;               // 0x14
};

DecalForm* FUN_14069b3a0(uint8_t formType);

void FUN_14055e6f0(const DecalRecord* record, DecalState* state)
{
    state->unknown_00 = record->unknown_00;
    state->texture = record->texture;
    state->normal = record->normal;
    state->unknown_18 = record->unknown_18;
    state->unknown_20 = record->unknown_20;
    state->unknown_28 = record->unknown_28;
    state->unknown_30 = record->unknown_30;
    state->unknown_4c = record->unknown_34;
    state->unknown_50 = record->unknown_38;
    state->unknown_54 = record->unknown_3c;
    state->unknown_58 = record->unknown_40;
    state->unknown_5c = record->unknown_44;
    state->unknown_60 = record->unknown_48;
    state->unknown_68 = record->unknown_50;
    state->unknown_70 = record->unknown_58;
    state->unknown_90 = record->unknown_60;
    state->unknown_94 = record->unknown_64;
    state->unknown_95 = record->unknown_65;
    state->unknown_96 = record->unknown_66;
    state->unknown_97 = record->unknown_68;
    state->unknown_98 = record->unknown_69;
    state->unknown_9a = record->unknown_6a;
    state->unknown_9c = record->unknown_6b;
    state->unknown_9d = record->unknown_6c;
    state->unknown_9f = record->unknown_6d;
    state->unknown_a0 = record->unknown_6e;

    DecalForm* form = FUN_14069b3a0(record->form_type);
    state->form_id = form ? form->form_id : 0;
}
}   // namespace f4m_14055e6f0

// @f4 0x14055e800
namespace f4m_14055e800 {
// The scrap heap the small blocks come from.  src: reasoned name
class ScrapHeap;

// The engine heap, whose per-thread scrap heap serves these small blocks.
// src: symbol (?GetThreadScrapHeap@MemoryManager@@QEAAPEAVScrapHeap@@XZ)
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};

// The engine heap tag and its once-only initialisation state.  src: reasoned name
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

// Brings the memory manager up.  src: reasoned name
extern "C" void FUN_141b0f450(void* pManager, uint32_t* pState);

// Allocates a block from the scrap heap.  src: reasoned name
extern "C" void* FUN_141b13f70(ScrapHeap* pHeap, uint64_t uiBytes, uint32_t uiAlign);

// One self-linked list node.  src: reasoned name
struct ListNode {
    ListNode* m_pNext;  // +0x00
    ListNode* m_pPrev;  // +0x08
};

// Allocates a self-linked list head from the thread's scrap heap.
// src: reasoned name
bool FUN_14055e800(ListNode** ppHead)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* pHeap = ((MemoryManager*)DAT_1438cc980)->GetThreadScrapHeap();
    *ppHead = (ListNode*)FUN_141b13f70(pHeap, 0x18, 8);

    if (*ppHead != NULL)
    {
        (*ppHead)->m_pNext = *ppHead;
        (*ppHead)->m_pPrev = *ppHead;
    }

    return *ppHead != NULL;
}
}   // namespace f4m_14055e800

// @f4 0x14055e870
namespace f4m_14055e870 {
struct ScrapHeap;

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(void* cbuffer, unsigned* initFence);
ScrapHeap* FUN_141b0e470(void* cbuffer);
void* FUN_141b13f70(ScrapHeap* heap, size_t size, size_t alignment);

struct ModelReferenceEffect;

// Payload slot of a list node. // src: PDB 1.10.155
struct BSTListNode
{
    BSTListNode* pNext;
    BSTListNode* pPrev;
    ModelReferenceEffect* pData;
};

// Intrusive list head, a sentinel node of the same type. // src: PDB 1.10.155
struct BSTList
{
    BSTListNode* pList;
};

// BSTList<ModelReferenceEffect *,BSTListScrapAllocator>::CreateNode // src: PDB 1.10.155
BSTListNode* FUN_14055e870(BSTList* self, ModelReferenceEffect** apData)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    BSTListNode* node = (BSTListNode*)FUN_141b13f70(FUN_141b0e470(DAT_1438cc980),
        sizeof(BSTListNode), __alignof(BSTListNode));
    if (node)
    {
        ModelReferenceEffect** ppData = &node->pData;
        if (ppData)
            *ppData = *apData;
    }
    return node;
}
}   // namespace f4m_14055e870

// @f4 0x14055e8d0
namespace f4m_14055e8d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_14055e8d0(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_14055e8d0

// @f4 0x14055e920
namespace f4m_14055e920 {
// Memory-manager state and the notifier that brings it up.
// src: reasoned name
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

// src: reasoned name
extern "C" void FUN_141b0f450(void* manager, uint32_t* state);

// Returns a block to a scrap heap.  src: reasoned name
extern "C" void FUN_141b14580(void* heap, void* block);

class ScrapHeap;

// The engine heap, whose per-thread scrap heap serves these small blocks.
// src: symbol (?GetThreadScrapHeap@MemoryManager@@QEAAPEAVScrapHeap@@XZ)
typedef class
{
public:
    ScrapHeap* GetThreadScrapHeap();
} MemoryManager;

// A slot owning one scrap-heap block:  src: reasoned name
typedef struct
{
    void* block;   // 0x00
} PtrHolder;

// Returns the held block to the thread's scrap heap and clears the slot;
// src: reasoned name
void ResetPtr(PtrHolder* self)
{
    void* block = self->block;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b14580(((MemoryManager*)DAT_1438cc980)->GetThreadScrapHeap(), block);
    self->block = 0;
}
}   // namespace f4m_14055e920

// @f4 0x14055ea30
namespace f4m_14055ea30 {
struct SavedRecordReader {
    const unsigned char* bufferStart;
    const unsigned char* bufferEnd;
    const unsigned char* cursor;

    void ReadBytes(void* buffer, uint32_t size) {
        unsigned char* destination = static_cast<unsigned char*>(buffer);
        for (uint32_t index = 0; index < size; ++index) {
            destination[index] = *cursor;
            ++cursor;
        }
    }
};

struct SavedRecord {
    uint32_t header;
    uint64_t headerForms[2];
    uint32_t type;
    uint64_t typeForms[2];
    uint32_t attributes[7];
    uint64_t relatedForms[2];
    uint32_t state;
    unsigned char flags[11];

    void FUN_14055ea30(SavedRecordReader* reader);
};

void SavedRecord::FUN_14055ea30(SavedRecordReader* reader) {
    uint32_t headerID = 0, secondHeaderID = 0, typeID = 0, secondTypeID = 0;
    uint32_t relatedID = 0, secondRelatedID = 0;
    reader->ReadBytes(&header, 4);
    reader->ReadBytes(&headerID, 4);
    reader->ReadBytes(&secondHeaderID, 4);
    reader->ReadBytes(&type, 4);
    reader->ReadBytes(&typeID, 4);
    reader->ReadBytes(&secondTypeID, 4);
    reader->ReadBytes(&attributes[0], 4);
    reader->ReadBytes(&attributes[1], 4);
    reader->ReadBytes(&attributes[2], 4);
    reader->ReadBytes(&attributes[3], 4);
    reader->ReadBytes(&attributes[4], 4);
    reader->ReadBytes(&attributes[5], 4);
    reader->ReadBytes(&attributes[6], 4);
    reader->ReadBytes(&relatedID, 4);
    reader->ReadBytes(&secondRelatedID, 4);
    reader->ReadBytes(&state, 4);
    reader->ReadBytes(&flags[0], 1);
    reader->ReadBytes(&flags[1], 1);
    reader->ReadBytes(&flags[2], 1);
    reader->ReadBytes(&flags[3], 1);
    reader->ReadBytes(&flags[4], 1);
    reader->ReadBytes(&flags[5], 1);
    reader->ReadBytes(&flags[6], 1);
    reader->ReadBytes(&flags[7], 1);
    reader->ReadBytes(&flags[8], 1);
    reader->ReadBytes(&flags[9], 1);
    reader->ReadBytes(&flags[10], 1);
    headerForms[0] = headerID;
    headerForms[1] = secondHeaderID;
    typeForms[0] = typeID;
    typeForms[1] = secondTypeID;
    relatedForms[0] = relatedID;
    relatedForms[1] = secondRelatedID;
}
}   // namespace f4m_14055ea30

// @f4 0x14055ef40
namespace f4m_14055ef40 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14055ef40(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14055ef40

// @f4 0x14055ef90
namespace f4m_14055ef90 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_14055ef90(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14055ef90

// @f4 0x14055efe0
namespace f4m_14055efe0 {
extern uint8_t DAT_142cb2618[];
extern uint8_t DAT_142cb2878[];
extern uint8_t DAT_142cb28d8[];
void FUN_140151e30();
void FUN_14015fd20(uint64_t);
void FUN_141b41ca0(uint64_t);
void FUN_142936d38(uint64_t, uint64_t, uint64_t);

uint64_t * FUN_14055efe0(uint64_t *argument1)

{
  FUN_140151e30();
  FUN_14015fd20((uint64_t)(argument1 + 4));
  *argument1 = (uint64_t)DAT_142cb2618;
  argument1[4] = (uint64_t)DAT_142cb2878;
  argument1[10] = (uint64_t)DAT_142cb28d8;
  FUN_141b41ca0((uint64_t)(argument1 + 0x25));
  FUN_141b41ca0((uint64_t)(argument1 + 0x26));
  FUN_141b41ca0((uint64_t)(argument1 + 0x27));
  FUN_141b41ca0((uint64_t)(argument1 + 0x28));
  FUN_141b41ca0((uint64_t)(argument1 + 0x29));
  *(uint8_t *)((int64_t)argument1 + 0x1a) = 0x60;
  FUN_142936d38((uint64_t)(argument1 + 0xb),(uint64_t)(0),(uint64_t)(0xd0));
  return argument1;
}
}   // namespace f4m_14055efe0
