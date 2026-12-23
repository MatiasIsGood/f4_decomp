// src/f4staging/f4blk_140720000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14072f010
namespace f4m_14072f010 {
struct HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const void* DAT_142cfcf68[];

void FUN_141b0f450(HeapManager* heap, int* state);
void* FUN_141b0efd0(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);
void FUN_141b94ee0(void* object);

// A temporary effect: an NiObject followed by its own state.
struct BSTempEffect
{
    const void* const* vtable;
    uint32_t refCount;
    uint32_t unk0C;
    uint32_t unk10;
    void* unk18;
    uint32_t unk20;
    bool unk24;
    uint32_t unk28;
};

BSTempEffect* FUN_14072f010()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    BSTempEffect* effect = static_cast<BSTempEffect*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(BSTempEffect), 0, false));
    if (effect)
    {
        FUN_141b94ee0(effect);
        effect->vtable = DAT_142cfcf68;
        effect->unk10 = 0;
        effect->unk18 = 0;
        effect->unk20 = 0;
        effect->unk24 = false;
        effect->unk28 = 0;
        return effect;
    }
    return 0;
}
}   // namespace f4m_14072f010

// @f4 0x14072f090
namespace f4m_14072f090 {
struct NiRTTI;
extern const NiRTTI DAT_145a05dd8;

class BSTempEffect {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTempEffect::GetRTTI() const
{
    return &DAT_145a05dd8;
}
}   // namespace f4m_14072f090

// @f4 0x14072f0a0
namespace f4m_14072f0a0 {
// src: RTTI .?AVBSTempEffect@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BSTempEffect {
public:
    virtual uint32_t FUN_14072f0a0();  // vtable slot 47
};

// Returns the constant 7 for this class.
uint32_t BSTempEffect::FUN_14072f0a0()
{
    return 7;
}
}   // namespace f4m_14072f0a0

// @f4 0x14072f0b0
namespace f4m_14072f0b0 {
uint64_t FUN_142936d38(uint64_t, uint32_t, uint32_t);

extern uint8_t DAT_145a05dd0;
extern unsigned char DAT_145a05df0[];

void FUN_14072f0b0()
{
    const uint8_t value1 = DAT_145a05dd0;
    if (value1 != 0) {
        return;
    }
    FUN_142936d38(reinterpret_cast<uintptr_t>(DAT_145a05df0), 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x60));
    DAT_145a05dd0 = 1;
    return;
}
}   // namespace f4m_14072f0b0

// @f4 0x14072f150
namespace f4m_14072f150 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14072f150(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072f150

// @f4 0x14072f1a0
namespace f4m_14072f1a0 {
// Control word of a model database entry. // src: PDB 1.10.155
struct ModelDBEntry
{
    char Reserved[0xC];
    volatile uint32_t Ctrl;
};

extern unsigned __int64 DAT_1458cd0a0;

extern "C" void FUN_14000e040(void* aDatabase, ModelDBEntry* aEntry);

// Force-loads the model entry when its control word is in the pending state.
// src: PDB 1.10.155 (<lambda_4b8419320259b2f2cc53891aa22d910e>::operator())
char FUN_14072f1a0(void* aHandle, ModelDBEntry** aEntryPtr)
{
    (void)aHandle;
    ModelDBEntry* entry = *aEntryPtr;
    unsigned __int64 databasePtr = DAT_1458cd0a0;
    uint32_t state = entry->Ctrl & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0)
    {
        FUN_14000e040((void*)(databasePtr + 0x100), entry);
        (void)entry->Ctrl;
    }
    return 1;
}
}   // namespace f4m_14072f1a0

// @f4 0x14072f1f0
namespace f4m_14072f1f0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned short u40;
	unsigned char u42;
};

extern void* DAT_142cfd338[];
void FUN_14072e570(Object*, unsigned int, float);

Object* FUN_14072f1f0(Object* apThis)
{
	FUN_14072e570(apThis, 0, 0.0f);
	apThis->pVtable = DAT_142cfd338;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u42 = 0;
	return apThis;
}
}   // namespace f4m_14072f1f0

// @f4 0x14072f610
namespace f4m_14072f610 {
class BSTempEffectDebris;
class NiAVObject;
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData;
}
void FUN_14072f610(uint8_t *self);
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    void UnregisterDynamicObject(NiAVObject *);
};
}
class BSTempEffectDebris {
public:
    static void RemoveFromDebrisCounter(BSTempEffectDebris *);
};

extern uint8_t DAT_142cfd338;
extern uint8_t * DAT_1458d0aa8;
extern uint8_t * DAT_145ac64f0;
void FUN_14072e5f0(uint8_t *);

void FUN_140d5a190(uint8_t *, uint8_t *);

inline uint32_t decref_18(int64_t * v1, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v3 + 8))(v3);
    }
    return count;
}

void FUN_14072f610(uint8_t *self)
{
    int64_t *v1;
    int64_t v2;
    int64_t *v3;

    v2 = *(int64_t *)(self + 0x30);
    *(uint8_t ***)self = (uint8_t **)(&DAT_142cfd338);
    if ((v2 != 0) && (v3 = *(int64_t **)(v2 + 0x28), v3 != (int64_t *)0x0)) {
        (*(void (**)(int64_t *, int64_t))(*v3 + 0x1e8))(v3,v2);
    }
    FUN_140d5a190(DAT_145ac64f0,*(uint8_t **)(self + 0x30));
    if (self[0x40] != (uint8_t)0x0) {
        BSTempEffectDebris::RemoveFromDebrisCounter((BSTempEffectDebris *)(self));
    }
    ((BSPrecomputedVisibility::MultiCellVisibilityData *)(DAT_1458d0aa8))->UnregisterDynamicObject((NiAVObject *)(*(uint8_t **)(self + 0x30)));
    v3 = *(int64_t **)(self + 0x30);
    if (v3 != (int64_t *)0x0) {
        *(uint64_t *)(self + 0x30) = 0;
        v1 = v3 + 1;
        decref_18(v1, v3);
    }
    v3 = *(int64_t **)(self + 0x30);
    if (v3 != (int64_t *)0x0) {
        v1 = v3 + 1;
        if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
            (*(void (**)(int64_t *))(*v3 + 8))(v3);
        }
    }
    FUN_14072e5f0((uint8_t *)self);
    return;
}
}   // namespace f4m_14072f610

// @f4 0x14072f6c0
namespace f4m_14072f6c0 {
class NiNode;
class Actor;
class BSFadeNode;
class bhkNPCollisionObject;

class NiAVObject {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual NiNode* IsNode();
    virtual void V05();
    virtual BSFadeNode* IsFadeNode();

    bool GetSelectiveUpdate() const { return ((uiFlags >> 14) & 1) != 0; }

    char objectState[0x100];
    unsigned __int64 uiFlags;
};

class NiNode : public NiAVObject {
public:
    NiAVObject* GetAt(unsigned int i) const
    {
        if (usChildSize > i)
            return pChildren[i];
        return 0;
    }

    char nodeState[0x10];
    void* childVtable;
    NiAVObject** pChildren;
    unsigned short usChildMax;
    unsigned short usChildSize;
};

class BSFadeNode : public NiNode {
};

class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObj) throw();
};

class CFilter {
public:
    CFilter() {}
    unsigned short GetSystemGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }
    unsigned int uiFilter;
};

class hknpBSWorld;
class bhkWorld {
public:
    bool AddObjectsAndMoveController(NiAVObject* apObject, NiAVObject* apRoot) throw();
    static bool SetCollisionGroup(NiAVObject* apObject, unsigned int aiGroup, bool abRecurse, bool abForce) throw();

    char worldState[0x60];
    hknpBSWorld* world;
};

extern __declspec(thread) bool DAT_146a8d539;
extern void FUN_141d6d890(hknpBSWorld const* self) throw();
extern void FUN_141d6d8f0(hknpBSWorld const* self) throw();
extern void FUN_141d6d8b0(hknpBSWorld const* self) throw();

struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld* world;
    Mode mode;
    WorldLock(bhkWorld* owner) throw() : mode(Write)
    {
        if (!DAT_146a8d539) {
            world = owner ? owner->world : 0;
            if (world)
                FUN_141d6d890(world);
        } else {
            world = 0;
            mode = None;
        }
    }
    ~WorldLock() throw()
    {
        if (world) {
            if (mode == Read)
                FUN_141d6d8f0(world);
            else
                FUN_141d6d8b0(world);
        }
    }
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld() throw();
};

class TESForm {
public:
    virtual ~TESForm();
    char formState[0x12];
    unsigned char formType;
};

class TESObjectREFR : public TESForm {
public:
    Actor* AsActor() { return formType == 0x41 ? (Actor*)this : 0; }
};

class Actor : public TESObjectREFR {
public:
    CFilter GetCollisionFilter() const throw();
};

class BSTempEffect {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0a(); virtual void V0b();
    virtual void V0c(); virtual void V0d(); virtual void V0e(); virtual void V0f();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1a(); virtual void V1b();
    virtual void V1c(); virtual void V1d(); virtual void V1e(); virtual void V1f();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V2a(); virtual void V2b();
    virtual NiAVObject* Get3D() const throw();

    unsigned int uiRefCount;
    unsigned int uiPad0c;
    float fLifetime;
    TESObjectCELL* pCell;
    char effectState[0x10];
};

class BSTempEffectDebris : public BSTempEffect {
public:
    void InitHavok(TESObjectREFR* apSourceRef);

    NiAVObject* sp3D;
    const char* pFilename;
    bool bUseDebrisCounter;
    bool bForceDelete;
    bool b1stPerson;
};

// src: PC_PDB_2019 0x14072f6c0
void BSTempEffectDebris::InitHavok(TESObjectREFR* apSourceRef)
{
    NiAVObject* p3D = Get3D();
    NiAVObject* pObject = p3D;
    if (!p3D)
        return;

    
    BSFadeNode* pFadeNode = p3D->GetSelectiveUpdate() ? p3D->IsFadeNode() : 0;
    if (pFadeNode) {
        pObject = pFadeNode->GetAt(0);
    } else {
        NiNode* pNode = p3D->IsNode();
        if (!bhkNPCollisionObject::GetbhkNPCollisionObject(p3D) && pNode && pNode->usChildSize != 0) {
            NiAVObject* pChild = pNode->pChildren[0];
            if (pChild) {
                pObject = pChild;
                if (!bhkNPCollisionObject::GetbhkNPCollisionObject(pChild)) {
                    pChild = pNode->GetAt(1);
                    if (pChild)
                        pObject = pChild;
                }
            }
        }
    }

    if (!pObject || !pCell)
        return;

    bhkWorld* pWorld = pCell->GetHavokWorld();
    if (!pWorld)
        return;

    WorldLock lock(pWorld);
    pWorld->AddObjectsAndMoveController(pObject, p3D);
    Actor* pActor = apSourceRef ? apSourceRef->AsActor() : 0;
    if (pActor)
        bhkWorld::SetCollisionGroup(pObject, pActor->GetCollisionFilter().GetSystemGroup(), true, true);
}
}   // namespace f4m_14072f6c0

// @f4 0x14072f9e0
namespace f4m_14072f9e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* FUN_14072f9e0(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_14072f9e0

// @f4 0x14072f9f0
namespace f4m_14072f9f0 {
// A node of the global doubly-linked list.  src: reasoned from the field accesses.
struct ListNode {
    ListNode* next;   // +0x00
    ListNode* prev;   // +0x08
    void*     value;  // +0x10
};

// The global pool whose second virtual slot hands out a fresh node.  src: reasoned.
struct NodeAllocator {
    virtual void*     slot0();
    virtual ListNode* allocate();
};

extern NodeAllocator DAT_143743920;  // allocator object (vtable at +0)
extern ListNode*     DAT_143743928;  // list head
extern ListNode*     DAT_143743930;  // list tail
extern uint32_t      DAT_143743938;  // element count

// FUN_14072f9f0: insert value at the head of the global list.
// Name unknown; kept as the address placeholder (Q9).
void FUN_14072f9f0(void* value) {
    if (!value)
        return;

    NodeAllocator* allocator = &DAT_143743920;
    ListNode* node = allocator->allocate();
    node->value = value;
    node->prev = nullptr;
    node->next = DAT_143743928;

    if (DAT_143743928) {
        DAT_143743928->prev = node;
        ++DAT_143743938;
        DAT_143743928 = node;
    } else {
        ++DAT_143743938;
        DAT_143743930 = node;
        DAT_143743928 = node;
    }
}
}   // namespace f4m_14072f9f0

// @f4 0x14072fa70
namespace f4m_14072fa70 {
// A node of the global list: next, previous and the item.
struct GlobalListNode {
    GlobalListNode* next;   // 00
    GlobalListNode* prev;   // 08
    void* item;             // 10
};

// The global list: its node allocator interface (slot 2 frees a node), head, tail and count.
class GlobalList {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void FreeNode(GlobalListNode* node);  // 2

    GlobalListNode* head;   // 08
    GlobalListNode* tail;   // 10
    uint32_t count;         // 18
};

extern GlobalList DAT_143743920;  // the list

// The list as its node allocator interface.
inline GlobalList* GlobalListAllocator()
{
    return &DAT_143743920;
}

// src: reasoned name (removes an item from a global list; the real name is not known yet).
// Removes the last node holding the item (searching from the tail), relinking its neighbours or the list's ends,
// and frees it.
void FUN_14072fa70(void* item)
{
    if (!item || !DAT_143743920.count) {
        return;
    }
    GlobalListNode* tail = DAT_143743920.tail;
    bool removed = false;
    GlobalListNode* node = tail;
    while (node && !removed) {
        if (node->item == item) {
            GlobalListNode* head = DAT_143743920.head;
            GlobalListNode* current = node;
            if (node == head) {
                GlobalListNode* newHead = head->next;
                node = node->next;
                DAT_143743920.head = newHead;
                if (DAT_143743920.head) {
                    DAT_143743920.head->prev = NULL;
                } else {
                    DAT_143743920.tail = NULL;
                }
                GlobalListAllocator()->FreeNode(head);
            } else if (node == tail) {
                DAT_143743920.tail = tail->prev;
                node = NULL;
                if (DAT_143743920.tail) {
                    DAT_143743920.tail->next = NULL;
                } else {
                    DAT_143743920.head = NULL;
                }
                GlobalListAllocator()->FreeNode(tail);
            } else {
                GlobalListNode* prev = node->prev;
                GlobalListNode* next = node->next;
                node = next;
                if (prev) {
                    prev->next = next;
                }
                if (next) {
                    next->prev = prev;
                }
                GlobalListAllocator()->FreeNode(current);
            }
            --DAT_143743920.count;
            tail = DAT_143743920.tail;
            removed = true;
        } else {
            node = node->prev;
        }
    }
}
}   // namespace f4m_14072fa70

// @f4 0x14072fb90
namespace f4m_14072fb90 {
struct QueueItem {
    uint8_t unk00[0x41];
    bool expired;
};

struct QueueNode {
    void* unk00;
    QueueNode* next;
    QueueItem* item;
};

struct ItemQueue {
    QueueNode* head;
    uint32_t count;
};

extern ItemQueue DAT_143743930;
extern uint32_t DAT_143727698;

// Marks the oldest items beyond the limit as expired.
void FUN_14072fb90() {
    uint32_t count = DAT_143743930.count;
    if (count && count > DAT_143727698) {
        int32_t excess = count - DAT_143727698;
        for (QueueNode* node = DAT_143743930.head; node && excess > 0; node = node->next) {
            QueueItem* item = node->item;
            if (item) {
                item->expired = true;
                --excess;
            }
        }
    }
}
}   // namespace f4m_14072fb90

// @f4 0x14072fbe0
namespace f4m_14072fbe0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14072fbe0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14072fbe0

// @f4 0x14072fbf0
namespace f4m_14072fbf0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14072fbf0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072fbf0

// @f4 0x14072fc70
namespace f4m_14072fc70 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14072fc70(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072fc70

// @f4 0x14072fd00
namespace f4m_14072fd00 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14072fd00(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14072fd00

// @f4 0x14072fd20
namespace f4m_14072fd20 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14072fd20(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14072fd20

// @f4 0x14072fd70
namespace f4m_14072fd70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14072fd70(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14072fd70

// @f4 0x14072fdc0
namespace f4m_14072fdc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14072fdc0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14072fdc0

// @f4 0x14072fec0
namespace f4m_14072fec0 {
extern "C" void* DAT_142cfd2f8;
extern "C" void* DAT_142cfd2d8;

struct BSListBase_14072fec0 {
    void* vtable;
    void* head;
    void* unk10;
    uint32_t count;
};

struct Node_14072fec0 {
    Node_14072fec0* next;
};

extern "C" void FUN_14072fec0(BSListBase_14072fec0* self)
{
    Node_14072fec0* node = static_cast<Node_14072fec0*>(self->head);
    self->vtable = &DAT_142cfd2f8;
    if (node != nullptr) {
        do {
            void** vtbl = *reinterpret_cast<void***>(self);
            Node_14072fec0* cur = node;
            node = node->next;
            typedef void (*FreeFn)(void*, void*);
            FreeFn fn = reinterpret_cast<FreeFn>(vtbl[2]);
            fn(self, cur);
        } while (node != nullptr);
    }
    self->count = 0;
    self->head = nullptr;
    self->unk10 = nullptr;
    self->vtable = &DAT_142cfd2d8;
}
}   // namespace f4m_14072fec0

// @f4 0x14072ff30
namespace f4m_14072ff30 {
extern "C" void* DAT_142cfd2f8;
extern "C" void* DAT_142cfd2d8;

struct BSListBase_14072fec0 {
    void* vtable;
    void* head;
    void* unk10;
    uint32_t count;
};

struct Node_14072fec0 {
    Node_14072fec0* next;
};

extern "C" void FUN_14072ff30(BSListBase_14072fec0* self)
{
    Node_14072fec0* node = static_cast<Node_14072fec0*>(self->head);
    self->vtable = &DAT_142cfd2f8;
    if (node != nullptr) {
        do {
            void** vtbl = *reinterpret_cast<void***>(self);
            Node_14072fec0* cur = node;
            node = node->next;
            typedef void (*FreeFn)(void*, void*);
            FreeFn fn = reinterpret_cast<FreeFn>(vtbl[2]);
            fn(self, cur);
        } while (node != nullptr);
    }
    self->count = 0;
    self->head = nullptr;
    self->unk10 = nullptr;
    self->vtable = &DAT_142cfd2d8;
}
}   // namespace f4m_14072ff30

// @f4 0x14072ff90
namespace f4m_14072ff90 {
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

extern "C" Cls_14072ff90* FUN_14072ff90(Cls_14072ff90* self, uint32_t flags)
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
}   // namespace f4m_14072ff90
