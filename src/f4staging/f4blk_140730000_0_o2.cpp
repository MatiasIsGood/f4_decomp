// src/f4staging/f4blk_140730000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140730040
namespace f4m_140730040 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cfd2d8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140730040(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cfd2d8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140730040

// @f4 0x140730090
namespace f4m_140730090 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142cfd2f8;
extern "C" void* DAT_142cfd2d8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_14072ff90 {
    Node_14072ff90* next;
};

struct Cls_14072ff90 {
    void* vtable;
    Node_14072ff90* head;
    void* unk10;
    uint32_t count;
};

extern "C" Cls_14072ff90* FUN_140730090(Cls_14072ff90* self, uint32_t flags)
{
    Node_14072ff90* node = self->head;
    self->vtable = &DAT_142cfd2f8;
    if (node != nullptr) {
        do {
            void** vt = *reinterpret_cast<void***>(self);
            Node_14072ff90* cur = node;
            node = node->next;
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vt[2]);
            fn(self, cur);
        } while (node != nullptr);
    }
    self->count = 0;
    self->head = nullptr;
    self->unk10 = nullptr;
    self->vtable = &DAT_142cfd2d8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140730090

// @f4 0x140730140
namespace f4m_140730140 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14072f610(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140730140(void* apArg1, int apArg2)
{
    FUN_14072f610(apArg1, apArg2);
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
}   // namespace f4m_140730140

// @f4 0x1407301a0
namespace f4m_1407301a0 {
class DispatchInterface1407301a0_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_1407301a0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1407301a0_13*>(arg1)->Invoke();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(callResult1 + 0x10) = value3;
    *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = 0;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(callResult1) = value6;
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value8 == 0)) {
        *reinterpret_cast<uint64_t*>(value8 + 0x8) = callResult1;
        *reinterpret_cast<uint32_t*>(arg1 + 0x18) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x18) + 1);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
        return callResult1;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x18) + 1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = callResult1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
    return callResult1;
}
}   // namespace f4m_1407301a0

// @f4 0x140730240
namespace f4m_140730240 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_14049c970_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_140730240(void* self, FUN_14049c970_Struct* ptr)
{
    ptr->unk10 = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_140730240

// @f4 0x1407302c0
namespace f4m_1407302c0 {
struct NiRTTI;
extern const NiRTTI DAT_145a05e70;

class BSTempEffectDebris {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTempEffectDebris::GetRTTI() const
{
    return &DAT_145a05e70;
}
}   // namespace f4m_1407302c0

// @f4 0x1407302d0
namespace f4m_1407302d0 {
struct Object_1407302d0
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t FUN_1407302d0(const Object_1407302d0* object)
{
    return object->value;
}
}   // namespace f4m_1407302d0

// @f4 0x1407302e0
namespace f4m_1407302e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_1407302e0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1407302e0

// @f4 0x1407302f0
namespace f4m_1407302f0 {
// src: RTTI .?AVBSTempEffectDebris@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BSTempEffectDebris {
public:
    virtual uint32_t FUN_1407302f0();  // vtable slot 47
};

// Returns the constant 5 for this class.
uint32_t BSTempEffectDebris::FUN_1407302f0()
{
    return 5;
}
}   // namespace f4m_1407302f0

// @f4 0x140730300
namespace f4m_140730300 {
// FUN_140730300: whether the 32-bit value at +0x18 is zero.
// src: reasoned (name unknown)
struct Object_140730300 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t value;  // 18

    bool FUN_140730300();
};

bool Object_140730300::FUN_140730300()
{
    return value == 0;
}
}   // namespace f4m_140730300

// @f4 0x140730310
namespace f4m_140730310 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140730310()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_140730310

// @f4 0x140730350
namespace f4m_140730350 {
// Layout of BSListItem from PDB 1.10.155 (src: data/pdb155_types.h)
struct BSListItem
{
    BSListItem *m_pkNext;   // 0x00
    BSListItem *m_pkPrev;   // 0x08
    void *m_element;        // 0x10
};

// Layout of BSListBase from PDB 1.10.155 (src: data/pdb155_types.h)
// VTable slots:
//   0: dtr_BSListBase (destructor)
//   1: NewItem
//   2: DeleteItem
struct BSListBase
{
    virtual ~BSListBase();              // 0x00 slot 0
    virtual BSListItem *NewItem();      // slot 1
    virtual void DeleteItem(BSListItem *); // slot 2
    BSListItem *m_pkHead;               // 0x08
    BSListItem *m_pkTail;               // 0x10
    unsigned int m_uiCount;             // 0x18
};

// FUN_140730350: BSListBase<BSTempEffectDebris *>::RemoveAll  // src: PDB 1.10.155
void FUN_140730350(BSListBase *apList)
{
    BSListItem *pkCurrent = apList->m_pkHead;
    while (pkCurrent != nullptr)
    {
        BSListItem *pkItem = pkCurrent;
        pkCurrent = pkCurrent->m_pkNext;
        apList->DeleteItem(pkItem);
    }
    apList->m_uiCount = 0;
    apList->m_pkHead = nullptr;
    apList->m_pkTail = nullptr;
}
}   // namespace f4m_140730350

// @f4 0x1407303a0
namespace f4m_1407303a0 {
// Adapted from the saved reviewed reference; original concrete FO4 type is unknown.
struct Node { Node* next; Node* previous; void* data; };
struct List {
 virtual void slot0(); virtual void slot1(); virtual void release(Node*);
 Node* head; Node* tail; unsigned int count;
 void* FUN_1407303a0();
};
void* List::FUN_1407303a0() {
 Node* item=head; head=head->next;
 if(head) head->previous=0; else tail=0;
 void* result=item->data; release(item); --count; return result;
}
}   // namespace f4m_1407303a0

// @f4 0x1407303f0
namespace f4m_1407303f0 {
class BSTempEffectDebris;

template <class T>
struct BSPointerListItem
{
	BSPointerListItem* m_pkNext;  // 00
	BSPointerListItem* m_pkPrev;  // 08
	T m_element;                  // 10
};

template <class T>
class BSPointerListBase
{
public:
	typedef BSPointerListItem<T> Item;
	virtual void Unk00();
	virtual void Unk01();
	virtual void DeleteItem(Item* pkItem);  // 10

	T RemovePos(void*& kPos);

	Item* m_pkHead;      // 08
	Item* m_pkTail;      // 10
	unsigned m_uiCount;  // 18
};

// src: PC_PDB_2019 0x1407303f0
template <>
BSTempEffectDebris* BSPointerListBase<BSTempEffectDebris*>::RemovePos(void*& kPos)
{
	Item* pkNode = static_cast<Item*>(kPos);
	if (pkNode == m_pkHead) {
		kPos = pkNode->m_pkNext;
		pkNode = m_pkHead;
		m_pkHead = pkNode->m_pkNext;
		if (m_pkHead)
			m_pkHead->m_pkPrev = 0;
		else
			m_pkTail = 0;
	} else if (pkNode == m_pkTail) {
		kPos = 0;
		pkNode = m_pkTail;
		m_pkTail = pkNode->m_pkPrev;
		if (m_pkTail)
			m_pkTail->m_pkNext = 0;
		else
			m_pkHead = 0;
	} else {
		Item* pkPrev = pkNode->m_pkPrev;
		Item* pkNext = pkNode->m_pkNext;
		kPos = pkNext;
		if (pkPrev)
			pkPrev->m_pkNext = pkNext;
		if (pkNext)
			pkNext->m_pkPrev = pkPrev;
	}
	BSTempEffectDebris* element = pkNode->m_element;
	DeleteItem(pkNode);
	m_uiCount--;
	return element;
}
}   // namespace f4m_1407303f0

// @f4 0x140730490
namespace f4m_140730490 {
struct Node_140730490 {
    Node_140730490* prev;
    Node_140730490* next;
    void* data;
};

struct List_140730490 {
    void** vtable;
    Node_140730490* head;
    Node_140730490* tail;
    uint32_t count;
};

extern "C" void* FUN_140730490(List_140730490* self)
{
    Node_140730490* node = self->tail;
    self->tail = node->next;
    if (self->tail != nullptr) {
        self->tail->prev = nullptr;
    } else {
        self->head = nullptr;
    }
    void* result = node->data;
    void** vt = self->vtable;
    reinterpret_cast<void(*)(List_140730490*, Node_140730490*)>(vt[2])(self, node);
    self->count--;
    return result;
}
}   // namespace f4m_140730490

// @f4 0x1407305a0
namespace f4m_1407305a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407305a0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407305a0

// @f4 0x1407305f0
namespace f4m_1407305f0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1407305f0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1407305f0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1407305f0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1407305f0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1407305f0(void* context, Entry1407305f0** item)
{
    EntryManager1407305f0* manager = DAT_1458cd0a0;
    Entry1407305f0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1407305f0

// @f4 0x140730640
namespace f4m_140730640 {
struct Pool_140730640 { char data[8]; };
extern Pool_140730640 DAT_1461e0900;

void FUN_141d0e940(Pool_140730640* pool, void* item);
void FUN_141b3d950(void* item);

struct Owner_140730640
{
    char pad[0x18];
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;

    void FUN_140730640();
};

void Owner_140730640::FUN_140730640()
{
    FUN_141d0e940(&DAT_1461e0900, d);
    FUN_141b3d950(a);
    FUN_141d0e940(&DAT_1461e0900, e);
    FUN_141b3d950(b);
    FUN_141d0e940(&DAT_1461e0900, f);
    FUN_141b3d950(c);
}
}   // namespace f4m_140730640

// @f4 0x1407306a0
namespace f4m_1407306a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    uint8_t pad68[0x50];
    __int64 mb8; // +0xb8
    int mc0; // +0xc0
    float mc4; // +0xc4
    uint8_t mc8;
    uint8_t mc8_hi; // +0xc8
    unsigned char mca; // +0xca
};

extern unsigned char DAT_142cfd558[];
void FUN_14072e570(void*, int, float);
float FUN_141b12f80();

void* FUN_1407306a0(Object* apArg1)
{
    FUN_14072e570(apArg1, 0, 0.0f);
    apArg1->m0 = DAT_142cfd558;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    (&apArg1->mb8)[0] = 0x3f800000;
    apArg1->mc0 = 0;
    float result2 = FUN_141b12f80();
    apArg1->mc8 = 0xff; apArg1->mc8_hi = 0x0;
    apArg1->mca = 0;
    apArg1->mc4 = result2;
    return apArg1;
}
}   // namespace f4m_1407306a0
