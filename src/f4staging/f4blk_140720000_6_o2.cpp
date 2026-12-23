// src/f4staging/f4blk_140720000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x140726010
namespace f4m_140726010 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode140726010 {
    explicit ListNode140726010(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode140726010* next;  // 08

    void FUN_140726010(void* const& value, ListNode140726010* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode140726010::FUN_140726010(void* const& value, ListNode140726010* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode140726010* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(ListNode140726010), 0, false);
        node->next = memory ? new (memory) ListNode140726010(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_140726010

// @f4 0x140726140
namespace f4m_140726140 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void FUN_140726270(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void FUN_140726140(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                FUN_140726270(second, 0);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            FUN_140726270(node, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_140726140

// @f4 0x140726270
namespace f4m_140726270 {
// FUN_140726270: clears a singly linked list of nodes, optionally applying a
// callback to each node before unlinking it.  The default path frees each node.
// src: reasoned name (linked-list clear / destroy helper)

extern "C" {
    void FUN_141b0f2e0(void*, void*, void*);
    void FUN_141b0f450(void*, void*);
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980;
}

struct ClearListNode {
    void* first;
    ClearListNode* next;
};

void FUN_140726270(ClearListNode* owner, void (*callback)(ClearListNode*, void*), void* context)
{
    if (owner->next != nullptr) {
        ClearListNode* nextNode;
        do {
            nextNode = owner->next->next;
            owner->next->next = nullptr;
            if (callback) {
                callback(owner->next, context);
            } else if (ClearListNode* node = owner->next) {
                FUN_140726270(node, nullptr, nullptr);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, node, nullptr);
            }
            owner->next = nextNode;
        } while (nextNode);
    }
    owner->first = nullptr;
}
}   // namespace f4m_140726270

// @f4 0x140726340
namespace f4m_140726340 {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void FUN_140726270(ListNode* node, int arg1, int arg2);
void FUN_141b0f450(NodePool* pool, int* initState);
void FUN_141b0f2e0(NodePool* pool, void* memory, int flags);

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_140726340(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            FUN_140726270(node, 0, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace f4m_140726340

// @f4 0x140726450
namespace f4m_140726450 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140726450(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140726450

// @f4 0x1407264a0
namespace f4m_1407264a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1407264a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1407264a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1407264a0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1407264a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1407264a0(void* context, Entry1407264a0** item)
{
    EntryManager1407264a0* manager = DAT_1458cd0a0;
    Entry1407264a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1407264a0

// @f4 0x1407264f0
namespace f4m_1407264f0 {
#pragma pack(push, 1)
struct Object
{
	void** pVtable;
	unsigned char u8;
	char pad09[0x3];
	unsigned __int64 uc;
	char pad14[0x4];
	unsigned __int64 u18;
};
#pragma pack(pop)
extern void* DAT_142cfc750[];

Object* FUN_1407264f0(Object* apThis)
{
	apThis->u8 = 3;
	apThis->pVtable = DAT_142cfc750;
	apThis->uc = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_1407264f0

// @f4 0x140726520
namespace f4m_140726520 {
class TESForm;
class TESObjectREFR;
class TESObjectCELL;

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t DAT_1438cce04;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = DAT_1438cce04; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    bool operator==(const BSPointerHandle& other) const { return m_handle.m_handle == other.m_handle.m_handle; }
    bool operator!=(const BSPointerHandle& other) const { return m_handle.m_handle != other.m_handle.m_handle; }

    Handle m_handle;
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_LOCATION)
enum PACK_INTERRUPT_LOCATION
{
};

// src: PC_PDB_2019 (IAIWorldLocationHandle)
class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
};

// src: PC_PDB_2019 (PACK_LOC_FILE)
struct PACK_LOC_FILE
{
    char eLocType;                  // 00
    uint32_t iFormID;               // 04
    uint32_t iRadius;               // 08
    uint32_t uiRefCollectionIndex;  // 0c
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation : public IAIWorldLocationHandle
{
public:
    PackageLocation(PACK_LOC_FILE* apPLFile);
    virtual ~PackageLocation();

    char eLocType;                  // 08
    uint32_t iRad;                  // 0c
    uint32_t uiRefCollectionIndex;  // 10
    union {
        TESForm* pObject;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t iRefHandle;
        TESObjectCELL* pCell;
        TESForm* pLocForm;
        uint32_t uiAliasID;
        PACK_INTERRUPT_LOCATION eInterruptLoc;
        uint8_t uiPackDataUID;
    };                              // 18
};

// src: PC_PDB_2019 0x140726520
PackageLocation::PackageLocation(PACK_LOC_FILE* apPLFile)
{
    eLocType = apPLFile->eLocType;
    iRad = apPLFile->iRadius;
    uiRefCollectionIndex = apPLFile->uiRefCollectionIndex;
    switch (eLocType) {
    case 1:
        pCell = (TESObjectCELL*)(uintptr_t)apPLFile->iFormID;
        iRad = 0;
        break;
    case 0:
    case 5:
    case 8:
    case 9:
    case 10:
    case 14:
        uiAliasID = apPLFile->iFormID;
        break;
    case 4:
    case 6:
        pObject = (TESForm*)(uintptr_t)apPLFile->iFormID;
        break;
    case 2:
    case 3:
    case 12:
    case 13:
        pObject = 0;
        break;
    case 11:
        uiPackDataUID = (uint8_t)apPLFile->iFormID;
        break;
    }
}
}   // namespace f4m_140726520

// @f4 0x1407265f0
namespace f4m_1407265f0 {
struct Object
{
	void** pVtable;
	unsigned char u8;
	char pad09[0x3];
	unsigned int uc;
	char pad10[0x8];
	unsigned __int64 u18;
};
extern void* DAT_142cee0b8[];

void FUN_1407265f0(Object* apThis)
{
	apThis->u8 = 0xff;
	apThis->uc = 0;
	apThis->u18 = 0;
	apThis->pVtable = DAT_142cee0b8;
}
}   // namespace f4m_1407265f0

// @f4 0x140726610
namespace f4m_140726610 {
struct UnkObject {
    uint64_t unk00;
    int8_t unk08;
};

int FUN_140726610(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140726610

// @f4 0x140726620
namespace f4m_140726620 {
class TESForm;
class TESObjectREFR;
class TESObjectCELL;

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t DAT_1438cce04;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = DAT_1438cce04; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    bool operator==(const BSPointerHandle& other) const { return m_handle.m_handle == other.m_handle.m_handle; }
    bool operator!=(const BSPointerHandle& other) const { return m_handle.m_handle != other.m_handle.m_handle; }

    Handle m_handle;
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_LOCATION)
enum PACK_INTERRUPT_LOCATION
{
};

// src: PC_PDB_2019 (IAIWorldLocationHandle)
class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation : public IAIWorldLocationHandle
{
public:
    void SetLocType(PACK_LOC_TYPE aeType);

    char eLocType;                  // 08
    uint32_t iRad;                  // 0c
    uint32_t uiRefCollectionIndex;  // 10
    union {
        TESForm* pObject;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t iRefHandle;
        TESObjectCELL* pCell;
        TESForm* pLocForm;
        uint32_t uiAliasID;
        PACK_INTERRUPT_LOCATION eInterruptLoc;
        uint8_t uiPackDataUID;
    };                              // 18
};

// src: PC_PDB_2019 0x140726620
void PackageLocation::SetLocType(PACK_LOC_TYPE aeType)
{
    if (aeType == eLocType)
        return;
    eLocType = (char)aeType;
    uiRefCollectionIndex = 0;
    switch (eLocType) {
    case 0:
        iRefHandle = 0;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 12:
        pObject = 0;
        break;
    case 1:
    case 13:
        pObject = 0;
        iRad = 0;
        break;
    case 8:
    case 9:
    case 14:
        uiAliasID = (uint32_t)-1;
        break;
    case 10:
        eInterruptLoc = (PACK_INTERRUPT_LOCATION)-1;
        break;
    case 11:
        uiPackDataUID = (uint8_t)-1;
        break;
    }
}
}   // namespace f4m_140726620

// @f4 0x1407266d0
namespace f4m_1407266d0 {
struct Object {
    uint8_t pad0[0x8];
    int8_t type;
    uint8_t pad9[0x3];
    uint32_t value;
};

void FUN_1407266d0(Object* obj, uint32_t val)
{
    int8_t t = obj->type;
    if (t != -1 && t != 1 && t != 13) {
        obj->value = val;
    }
}
}   // namespace f4m_1407266d0

// @f4 0x140726700
namespace f4m_140726700 {
struct RefObject {
    void** vtable;
    volatile long refCount;
};
struct TESObjectREFR {
    uint8_t base[32];
    RefObject refObject;
};
struct PointerHandle { uint32_t handle; };
struct NiPointerRef { TESObjectREFR* ptr; };
bool FUN_14000ac90(const PointerHandle* aHandle, NiPointerRef* aOut);

struct PackageLocation {
    uint8_t base[8];
    char eLocType;
    uint8_t pad[15];
    uint32_t iRefHandle;
    TESObjectREFR* GetLocReference() const;
};
// src: PC_PDB_2019 0x140726700
TESObjectREFR* PackageLocation::GetLocReference() const
{

    TESObjectREFR* p = nullptr;
    if (eLocType == 0) {
        PointerHandle handle = { iRefHandle };
        NiPointerRef spref = { nullptr };
        FUN_14000ac90(&handle, &spref);
        p = spref.ptr;
        if (p) {
            RefObject* ro = &p->refObject;
            uint32_t n = (uint32_t)_InterlockedDecrement(&ro->refCount);
            if ((n & 0x3ff) == 0) {
                void** vt = ro->vtable;
                ((void(*)(RefObject*))vt[1])(ro);
            }
        }
    }
    return p;
}
}   // namespace f4m_140726700

// @f4 0x140726790
namespace f4m_140726790 {
struct Obj {
    char m_pad_0x0[0x8];
    unsigned char m_type;
    char m_pad_0x9[0xf];
    void* m_value;
};

void* FUN_140726790(Obj* self) { return self->m_type == 1 ? self->m_value : 0; }
}   // namespace f4m_140726790

// @f4 0x1407267b0
namespace f4m_1407267b0 {
struct Obj {
    char m_pad_0x0[0x8];
    unsigned char m_type;
    char m_pad_0x9[0xf];
    void* m_value;
};

void* FUN_1407267b0(Obj* self) { return self->m_type == 4 ? self->m_value : 0; }
}   // namespace f4m_1407267b0

// @f4 0x1407267d0
namespace f4m_1407267d0 {
// Returns the stored index when the record is of kind 0xA, otherwise -1.
int FUN_1407267d0(void* apRecord)
{
    if (*((unsigned char*)apRecord + 8) == 0xA)
        return *((int*)((char*)apRecord + 0x18));
    return -1;
}
}   // namespace f4m_1407267d0

// @f4 0x1407267f0
namespace f4m_1407267f0 {
// Reasoned: a typed value (type at 0x08); the byte payload when the type is 11, else 0xFF.
struct FUN_1407267f0_Value
{
    uint8_t FUN_1407267f0() const;

    uint64_t unk00;
    uint8_t  type;    // 0x08
    uint8_t  unk09[0xf];
    uint8_t  value;   // 0x18
};

uint8_t FUN_1407267f0_Value::FUN_1407267f0() const
{
    return type == 11 ? value : 0xFF;
}
}   // namespace f4m_1407267f0

// @f4 0x140726810
namespace f4m_140726810 {
struct Obj {
    char m_pad_0x0[0x8];
    unsigned char m_type;
    char m_pad_0x9[0xf];
    int m_value;
};

int FUN_140726810(Obj* self) { return self->m_type == 5 ? self->m_value : 0; }
}   // namespace f4m_140726810

// @f4 0x140726830
namespace f4m_140726830 {
struct Obj {
    char m_pad_0x0[0x8];
    unsigned char m_type;
    char m_pad_0x9[0xf];
    void* m_value;
};

void* FUN_140726830(Obj* self) { return self->m_type == 6 ? self->m_value : 0; }
}   // namespace f4m_140726830

// @f4 0x140726850
namespace f4m_140726850 {
uint64_t FUN_14000a8a0(uint64_t);

extern uint32_t DAT_1438cce04;

uint32_t FUN_140726850(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 0;
    if (!(arg2 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
        if (!((value2 & 0x3ff) != 0)) {
            const uint32_t value3 = DAT_1438cce04;
            *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value3;
            return value3;
        }
        const uint64_t callResult1 = FUN_14000a8a0(reinterpret_cast<uintptr_t>(&outputValue1));
        const uint32_t value4 = outputValue1;
        *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value4;
        return value4;
    }
    const uint64_t callResult1 = FUN_14000a8a0(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value3 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value3;
    return value3;
}
}   // namespace f4m_140726850

// @f4 0x1407268b0
namespace f4m_1407268b0 {
struct Record_1407268b0
{
    unsigned __int64 field00;
    bool enabled;
    unsigned char field09;
    unsigned short field0a;
    unsigned int field0c;
    unsigned __int64 field10;
    void* object;
};

// src: reasoned - enables the record and assigns its object pointer.
void EnableRecordWithObject(Record_1407268b0* record, void* object)
{
    record->enabled = true;
    record->object = object;
}
}   // namespace f4m_1407268b0

// @f4 0x1407268c0
namespace f4m_1407268c0 {
struct Record_1407268c0
{
    unsigned __int64 field00;
    unsigned char kind;
    unsigned char field09;
    unsigned short field0a;
    unsigned int field0c;
    unsigned __int64 field10;
    void* object;
};

// src: reasoned - assigns the record's kind tag and object pointer.
void SetRecordKindFour(Record_1407268c0* record, void* object)
{
    record->kind = 4;
    record->object = object;
}
}   // namespace f4m_1407268c0

// @f4 0x1407268d0
namespace f4m_1407268d0 {
// A typed value: the one-byte kind at 0x08 selects how the value at 0x18 is
// read back. Kind 5 is a 32-bit value.
struct KindValue
{
    uint32_t unk00;
    uint32_t unk04;
    int8_t   unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;

    void FUN_1407268d0(uint32_t value);
};

void KindValue::FUN_1407268d0(uint32_t value)
{
    unk08 = 5;
    unk18 = value;
}
}   // namespace f4m_1407268d0

// @f4 0x1407268e0
namespace f4m_1407268e0 {
// Struct_1407268e0: stand-in for an unknown 0x20-byte structure; this member
// marks it (byte at 0x08) and records a value at 0x18.

struct Struct_1407268e0
{
    void FUN_1407268e0(int value);

    void* unk00;
    uint8_t unk08;
    void* unk10;
    int unk18;
};

static_assert(offsetof(Struct_1407268e0, unk08) == 0x08, "");
static_assert(offsetof(Struct_1407268e0, unk18) == 0x18, "");

void Struct_1407268e0::FUN_1407268e0(int value)
{
    unk08 = 8;
    unk18 = value;
}
}   // namespace f4m_1407268e0

// @f4 0x1407268f0
namespace f4m_1407268f0 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned char u8;
	char pad09[0x7];
	unsigned int u10;
	char pad14[0x4];
	unsigned int u18;
};



void FUN_1407268f0(Object* apThis, unsigned int auiArg1, unsigned int auiArg2)
{
	apThis->u8 = 0xe;
	apThis->u18 = (unsigned int)auiArg1;
	apThis->u10 = (unsigned int)auiArg2;
}
}   // namespace f4m_1407268f0

// @f4 0x140726910
namespace f4m_140726910 {
// FUN_140726910: placeholder name (no provenance found). Sets the byte at
// offset 0x08 of its first argument to 9 and stores its second argument in
// the 32-bit field at offset 0x18.
struct FUN_140726910_Arg {
    int unk00;
    int unk04;
    unsigned char unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};

static_assert(offsetof(FUN_140726910_Arg, unk08) == 0x08, "");
static_assert(offsetof(FUN_140726910_Arg, unk18) == 0x18, "");

void FUN_140726910(FUN_140726910_Arg* p, int v) {
    p->unk08 = 9;
    p->unk18 = v;
}
}   // namespace f4m_140726910

// @f4 0x140726920
namespace f4m_140726920 {
// Stand-in for the object FUN_140726920 writes into; named fields mark the
// offsets it touches (a byte state tag at +8, a value at +0x18).
struct St {
  int unk00;
  int unk04;
  unsigned char unk08;
  int unk0c;
  int unk10;
  int unk14;
  int unk18;
};

// src: no RTTI, string, or community name; the function sets a small
// two-argument state tag and stores the second argument, so it stays a
// placeholder (Q9).
void FUN_140726920(St* a, int b) {
  a->unk08 = 0xa;
  a->unk18 = b;
}
}   // namespace f4m_140726920

// @f4 0x140726930
namespace f4m_140726930 {
// src: unknown; stores the type tag 11 and a one-byte value into a tagged value record.
struct TaggedByteValue
{
    uint64_t header;    // +0x00
    uint8_t  type;      // +0x08
    uint8_t  pad09[7];
    uint64_t reserved;  // +0x10
    uint8_t  value;     // +0x18
};

void FUN_140726930(TaggedByteValue* record, uint8_t value)
{
    record->type = 11;
    record->value = value;
}
}   // namespace f4m_140726930

// @f4 0x140726940
namespace f4m_140726940 {
// Reasoned: a typed value (type at 0x08); stores the pointer only for type 6.
struct FUN_140726940_Value
{
    void FUN_140726940(void* value);

    uint64_t unk00;
    uint8_t  type;   // 0x08
    uint8_t  unk09[0xf];
    void*    object; // 0x18
};

void FUN_140726940_Value::FUN_140726940(void* value)
{
    if (type == 6)
        object = value;
}
}   // namespace f4m_140726940

// @f4 0x140726960
namespace f4m_140726960 {
class AIWorldLocationContext;
class IAIWorldLocation;
class TESObjectREFR;
class TESObjectCELL;
class TESForm;
class BGSKeyword;
class PackageLocation;

// src: PDB 1.10.155
enum PACK_LOC_TYPE
{
	PLT_NONE = -1,
	PLT_REFERENCE = 0,
	PLT_CELL = 1,
	PLT_CURRLOC = 2,
	PLT_EDITORLOC = 3,
	PLT_OBJECT = 4,
	PLT_TYPE = 5,
	PLT_LINKEDREF = 6,
	PLT_FIRSTLOC = 7,
	PLT_REF_ALIAS = 8,
	PLT_LOC_ALIAS = 9,
	PLT_INTERRUPT_DATA = 10,
	PLT_PACK_DATA_TARGET = 11,
	PLT_SELF = 12,
	PLT_EDITOR_CELL = 13,
	PLT_REF_COLLECTION = 14
};

// src: PDB 1.10.155
enum PACKAGE_OBJECT_TYPE
{
	POTYPE_NONE = 0
};

// src: PDB 1.10.155
enum PACK_INTERRUPT_LOCATION
{
	PIL_NONE = -1
};

// src: PDB 1.10.155
class IAIWorldLocationHandle
{
public:
	virtual ~IAIWorldLocationHandle();
	virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& aContext) const = 0;
	virtual const PackageLocation* GetAsPackageLocation() const;
	virtual bool IsRefAtLocation(AIWorldLocationContext& aContext, TESObjectREFR* apRef) const = 0;
};

// src: PDB 1.10.155
class PackageLocation : public IAIWorldLocationHandle
{
public:
	void Copy(const PackageLocation* apCopy, bool abNoneOK);
	void SetLocType(PACK_LOC_TYPE aeLocType);
	unsigned int GetRadius() const;
	void SetRadius(unsigned int aiRad);
	unsigned int GetLocRefHandle() const;
	TESObjectCELL* GetLocCell() const;
	TESForm* GetLocObject() const;
	PACKAGE_OBJECT_TYPE GetLocObjectType() const;
	BGSKeyword* GetLocLinkedRefKeyword() const;
	void SetLocRefHandle(unsigned int aiRefHandle);
	void SetLocCell(TESObjectCELL* apCell);
	void SetLocObject(TESForm* apObject);
	void SetLocObjectType(PACKAGE_OBJECT_TYPE aeObjType);
	void SetLocLinkedRefKeyword(BGSKeyword* apKeyword);

	char eLocType;
	unsigned int iRad;
	unsigned int uiRefCollectionIndex;
	union
	{
		TESForm* pObject;
		PACKAGE_OBJECT_TYPE eObjType;
		unsigned int iRefHandle;
		TESObjectCELL* pCell;
		TESForm* pLocForm;
		unsigned int uiAliasID;
		PACK_INTERRUPT_LOCATION eInterruptLoc;
		unsigned char uiPackDataUID;
	};
};

extern unsigned int DAT_1438cce04;

unsigned int PackageLocation::GetRadius() const
{
	switch (eLocType)
	{
	case PLT_NONE:
	case PLT_CELL:
	case PLT_EDITOR_CELL:
		return 0;
	default:
		return iRad;
	}
}

void PackageLocation::SetRadius(unsigned int aiRad)
{
	switch (eLocType)
	{
	case PLT_NONE:
	case PLT_CELL:
	case PLT_EDITOR_CELL:
		break;
	default:
		iRad = aiRad;
		break;
	}
}

unsigned int PackageLocation::GetLocRefHandle() const
{
	if (eLocType == PLT_REFERENCE)
		return iRefHandle;
	return DAT_1438cce04;
}

TESObjectCELL* PackageLocation::GetLocCell() const
{
	return eLocType == PLT_CELL ? pCell : nullptr;
}

TESForm* PackageLocation::GetLocObject() const
{
	return eLocType == PLT_OBJECT ? pObject : nullptr;
}

PACKAGE_OBJECT_TYPE PackageLocation::GetLocObjectType() const
{
	return eLocType == PLT_TYPE ? eObjType : POTYPE_NONE;
}

BGSKeyword* PackageLocation::GetLocLinkedRefKeyword() const
{
	return eLocType == PLT_LINKEDREF ? (BGSKeyword*)pLocForm : nullptr;
}

void PackageLocation::SetLocRefHandle(unsigned int aiRefHandle)
{
	eLocType = PLT_REFERENCE;
	iRefHandle = aiRefHandle;
}

void PackageLocation::SetLocCell(TESObjectCELL* apCell)
{
	eLocType = PLT_CELL;
	pCell = apCell;
}

void PackageLocation::SetLocObject(TESForm* apObject)
{
	eLocType = PLT_OBJECT;
	pObject = apObject;
}

void PackageLocation::SetLocObjectType(PACKAGE_OBJECT_TYPE aeObjType)
{
	eLocType = PLT_TYPE;
	eObjType = aeObjType;
}

void PackageLocation::SetLocLinkedRefKeyword(BGSKeyword* apKeyword)
{
	if (eLocType == PLT_LINKEDREF)
		pLocForm = (TESForm*)apKeyword;
}

// src: PC_PDB_2019 0x140726960
void PackageLocation::Copy(const PackageLocation* apCopy, bool abNoneOK)
{
	if (apCopy != nullptr && (abNoneOK || apCopy->eLocType != PLT_NONE))
	{
		SetLocType((PACK_LOC_TYPE)apCopy->eLocType);
		uiRefCollectionIndex = apCopy->uiRefCollectionIndex;
		switch (eLocType)
		{
		case PLT_REFERENCE:
		{
			SetRadius(apCopy->GetRadius());
			unsigned int refHandle = DAT_1438cce04;
			if (apCopy->eLocType == PLT_REFERENCE)
				refHandle = apCopy->iRefHandle;
			SetLocRefHandle(refHandle);
			break;
		}
		case PLT_CELL:
			SetLocCell(apCopy->GetLocCell());
			break;
		case PLT_OBJECT:
			SetRadius(apCopy->GetRadius());
			SetLocObject(apCopy->GetLocObject());
			break;
		case PLT_TYPE:
			SetRadius(apCopy->GetRadius());
			SetLocObjectType(apCopy->GetLocObjectType());
			break;
		case PLT_LINKEDREF:
			SetLocLinkedRefKeyword(apCopy->GetLocLinkedRefKeyword());
		case PLT_CURRLOC:
		case PLT_EDITORLOC:
		case PLT_FIRSTLOC:
		case PLT_SELF:
			SetRadius(apCopy->GetRadius());
			break;
		case PLT_REF_ALIAS:
		case PLT_LOC_ALIAS:
		case PLT_INTERRUPT_DATA:
		case PLT_REF_COLLECTION:
			iRefHandle = apCopy->iRefHandle;
			SetRadius(apCopy->GetRadius());
			break;
		case PLT_PACK_DATA_TARGET:
			uiPackDataUID = apCopy->uiPackDataUID;
			SetRadius(apCopy->GetRadius());
			break;
		case PLT_EDITOR_CELL:
			pCell = nullptr;
			break;
		}
	}
}
}   // namespace f4m_140726960

// @f4 0x140726b70
namespace f4m_140726b70 {
class TESForm;
class TESObjectREFR;
class TESObjectCELL;

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t DAT_1438cce04;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = DAT_1438cce04; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    bool operator==(const BSPointerHandle& other) const { return m_handle.m_handle == other.m_handle.m_handle; }
    bool operator!=(const BSPointerHandle& other) const { return m_handle.m_handle != other.m_handle.m_handle; }

    Handle m_handle;
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_LOCATION)
enum PACK_INTERRUPT_LOCATION
{
};

// src: PC_PDB_2019 (IAIWorldLocationHandle)
class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation : public IAIWorldLocationHandle
{
public:
    bool Compare(PackageLocation* apCompare);

    PACKAGE_OBJECT_TYPE GetLocObjectType() const { return eLocType == 5 ? eObjType : (PACKAGE_OBJECT_TYPE)0; }
    // src: reasoned name (cell location accessor, type 1)
    TESObjectCELL* GetLocCell() const { return eLocType == 1 ? pCell : 0; }
    // src: reasoned name (object location accessor, type 4)
    TESForm* GetLocObject() const { return eLocType == 4 ? pObject : 0; }
    // src: reasoned name (interrupt location accessor, type 10)
    PACK_INTERRUPT_LOCATION GetLocInterrupt() const { return eLocType == 10 ? eInterruptLoc : (PACK_INTERRUPT_LOCATION)-1; }
    // src: reasoned name (package data location accessor, type 11)
    uint8_t GetLocPackDataUID() const { return eLocType == 11 ? uiPackDataUID : (uint8_t)-1; }
    // src: reasoned name (location form accessor, type 6)
    TESForm* GetLocForm() const { return eLocType == 6 ? pLocForm : 0; }

private:
    uint32_t GetRadius() const
    {
        switch (eLocType) {
        case -1:
        case 1:
        case 13:
            return 0;
        }
        return iRad;
    }

    // src: reasoned name (reference handle of a near-reference location, type 0)
    BSPointerHandle<TESObjectREFR> GetLocReferenceHandle() const
    {
        BSPointerHandle<TESObjectREFR> handle;
        if (eLocType == 0)
            handle.m_handle.m_handle = iRefHandle;
        return handle;
    }

public:
    char eLocType;                  // 08
    uint32_t iRad;                  // 0c
    uint32_t uiRefCollectionIndex;  // 10
    union {
        TESForm* pObject;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t iRefHandle;
        TESObjectCELL* pCell;
        TESForm* pLocForm;
        uint32_t uiAliasID;
        PACK_INTERRUPT_LOCATION eInterruptLoc;
        uint8_t uiPackDataUID;
    };                              // 18
};

// src: PC_PDB_2019 0x140726b70
bool PackageLocation::Compare(PackageLocation* apCompare)
{
    if (!apCompare)
        return true;
    if (eLocType != apCompare->eLocType)
        return true;
    if (GetRadius() != apCompare->GetRadius())
        return true;
    if (GetLocReferenceHandle() != apCompare->GetLocReferenceHandle())
        return true;
    if (GetLocCell() != apCompare->GetLocCell())
        return true;
    if (GetLocObject() != apCompare->GetLocObject())
        return true;
    if (GetLocObjectType() != apCompare->GetLocObjectType())
        return true;
    if (eLocType == 8 || eLocType == 9 || eLocType == 14) {
        if (uiAliasID != apCompare->uiAliasID)
            return true;
        if (eLocType == 14 && uiRefCollectionIndex != apCompare->uiRefCollectionIndex)
            return true;
    }
    if (GetLocInterrupt() != apCompare->GetLocInterrupt())
        return true;
    if (GetLocPackDataUID() != apCompare->GetLocPackDataUID())
        return true;
    if (GetLocForm() != apCompare->GetLocForm())
        return true;
    return false;
}
}   // namespace f4m_140726b70

// @f4 0x140726d10
namespace f4m_140726d10 {
class TESFile;

class TESForm // src: RTTI
{
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual01();
    virtual void UnknownVirtual02();
    virtual void UnknownVirtual03();
    virtual void UnknownVirtual04();
    virtual void UnknownVirtual05();
    virtual void UnknownVirtual06();
    virtual void UnknownVirtual07();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual09();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual11();
    virtual void UnknownVirtual12();
    virtual void UnknownVirtual13();
    virtual void UnknownVirtual14();
    virtual void UnknownVirtual15();
    virtual void UnknownVirtual16();
    virtual void UnknownVirtual17();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual19();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual21();
    virtual void UnknownVirtual22();
    virtual void UnknownVirtual23();
    virtual void UnknownVirtual24();
    virtual void UnknownVirtual25();
    virtual void UnknownVirtual26();
    virtual void UnknownVirtual27();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual29();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual31();
    virtual void UnknownVirtual32();
    virtual void UnknownVirtual33();
    virtual void UnknownVirtual34();
    virtual void UnknownVirtual35();
    virtual void UnknownVirtual36();
    virtual void UnknownVirtual37();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual39();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual41();
    virtual void UnknownVirtual42();
    virtual void UnknownVirtual43();
    virtual void UnknownVirtual44();
    virtual void UnknownVirtual45();
    virtual void UnknownVirtual46();
    virtual void UnknownVirtual47();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual49();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual51();
    virtual void UnknownVirtual52();
    virtual void UnknownVirtual53();
    virtual void UnknownVirtual54();
    virtual void UnknownVirtual55();
    virtual void UnknownVirtual56();
    virtual void ReportUnresolvedReference(); // src: reasoned name from failed form resolution

    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    enum FormType : uint8_t
    {
        kPackage = 0x52
    };

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

class TESObjectCELL : public TESForm // src: RTTI
{
};

class TESObjectREFR : public TESForm // src: RTTI
{
};

struct ObjectRefHandle // src: reasoned name from reference-to-handle conversion
{
    uint32_t value;
};

class PackageLocation // src: RTTI
{
public:
    virtual void Destroy();

    enum Type : int8_t
    {
        kNearReference = 0,
        kInCell = 1,
        kObjectID = 4,
        kObjectType = 5,
        kLinkedReference = 6,
        kReferenceAlias = 8,
        kLocationAlias = 9,
        kPackageData = 10
    };

    void ResolveLocationForms(TESForm* owner);

private:
    Type type;
    uint32_t radius;
    uint64_t locationFlags;
    union
    {
        uint32_t formID;
        TESForm* form;
        ObjectRefHandle reference;
    } location;
};

TESForm* FUN_140152c90(uint32_t formID);
ObjectRefHandle& FUN_14000aac0(ObjectRefHandle& handle, TESObjectREFR* reference);
void FUN_140718fa0(TESForm* owner);
extern ObjectRefHandle DAT_1438cce04;

// src: reasoned name from resolving serialized location form IDs
void PackageLocation::ResolveLocationForms(TESForm* owner)
{
    const uint8_t locationType = static_cast<uint8_t>(type);
    if (locationType == kObjectType || locationType == kReferenceAlias ||
        locationType == kLocationAlias || locationType == 11 ||
        locationType == 13 || locationType == 14)
        return;

    uint32_t formID = location.formID;
    TESForm::AddCompileIndex(formID, owner->GetFile(-1));

    switch (type)
    {
        case kNearReference:
        {
            TESObjectREFR* reference = dynamic_cast<TESObjectREFR*>(FUN_140152c90(formID));
            if (reference)
            {
                ObjectRefHandle handle;
                const ObjectRefHandle& referenceHandle = FUN_14000aac0(handle, reference);
                type = kNearReference;
                location.reference = referenceHandle;
            }
            else
            {
                owner->ReportUnresolvedReference();
                const ObjectRefHandle invalidReference = DAT_1438cce04;
                type = kNearReference;
                location.reference = invalidReference;
            }
            return;
        }
        case kInCell:
        {
            TESObjectCELL* cell = dynamic_cast<TESObjectCELL*>(FUN_140152c90(formID));
            if (cell)
            {
                type = kInCell;
                location.form = cell;
            }
            else
            {
                owner->ReportUnresolvedReference();
                type = kInCell;
                location.form = nullptr;
            }
            return;
        }
        case kObjectID:
        {
            TESForm* form = FUN_140152c90(formID);
            if (form)
            {
                type = kObjectID;
                location.form = form;
            }
            else
            {
                owner->ReportUnresolvedReference();
                type = kObjectID;
                location.form = nullptr;
            }
            return;
        }
        case kLinkedReference:
            if (formID)
            {
                formID = location.formID;
                if (formID && owner)
                {
                    TESForm::AddCompileIndex(formID, owner->GetFile(-1));
                    location.form = FUN_140152c90(formID);
                }
            }
            return;
        case kPackageData:
            if (owner->formType == TESForm::kPackage)
                FUN_140718fa0(owner);
            return;
    }
}
}   // namespace f4m_140726d10

// @f4 0x140726f10
namespace f4m_140726f10 {
// src: PC_PDB_2019 0x140726f10
// PackageLocation::IsLocationGeneric: whether the location is one of the two generic kinds (types 4 and 5).

class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
};

class PackageLocation : public IAIWorldLocationHandle
{
public:
    enum PACKAGE_LOCATION_TYPE
    {
        PL_NEAR_REFERENCE = 0,
        PL_GENERIC_A = 4,
        PL_GENERIC_B = 5
    };

    PACKAGE_LOCATION_TYPE GetLocType() const { return (PACKAGE_LOCATION_TYPE)eLocType; }
    bool IsLocationGeneric();

    char eLocType;
};

bool PackageLocation::IsLocationGeneric()
{
    bool bGeneric = false;
    switch (GetLocType())
    {
    case PL_GENERIC_A:
    case PL_GENERIC_B:
        bGeneric = true;
        break;
    }
    return bGeneric;
}
}   // namespace f4m_140726f10

// @f4 0x140726f30
namespace f4m_140726f30 {
class TESForm;
class TESObjectREFR;
class TESObjectCELL;

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t DAT_1438cce04;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = DAT_1438cce04; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    bool operator==(const BSPointerHandle& other) const { return m_handle.m_handle == other.m_handle.m_handle; }
    bool operator!=(const BSPointerHandle& other) const { return m_handle.m_handle != other.m_handle.m_handle; }

    Handle m_handle;
};


// src: symbol map (NiPointer<TESObjectREFR>); stand-in without destructor, released by hand as in the original
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (HandleManager)
class HandleManager;

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    void* SourceFiles;          // 08
    uint32_t iFormFlags;        // 10
    uint32_t iFormID;           // 14
    uint16_t sInGameFormFlags;  // 18
    uint8_t cFormType;          // 1a
};

class TESObjectREFR : public TESForm
{
public:
    BSHandleRefObject handleRefObject;  // 20
};

class TESObjectCELL : public TESForm
{
};

class TESFaction : public TESForm
{
};

class BGSListForm : public TESForm
{
public:
    int GetItemIndex(const TESForm* apForm) const;
};

class TESActorBaseData
{
public:
    char GetFactionRank(const TESFaction* apFaction, bool abPlayer) const;
};

class TESNPC : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
    TESActorBaseData actorData;     // 68
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_LOCATION)
enum PACK_INTERRUPT_LOCATION
{
};

// src: PC_PDB_2019 (IAIWorldLocationHandle)
class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation : public IAIWorldLocationHandle
{
public:
    bool GetIsValidLocation(TESForm* apForm) const;

    // src: reasoned name (cell location accessor, type 1)
    TESObjectCELL* GetLocCell() const { return eLocType == 1 ? pCell : 0; }
    // src: reasoned name (object location accessor, type 4)
    TESForm* GetLocObject() const { return eLocType == 4 ? pObject : 0; }

    // src: reasoned name (reference handle of a near-reference location, type 0)
    BSPointerHandle<TESObjectREFR> GetLocReferenceHandle() const
    {
        BSPointerHandle<TESObjectREFR> handle;
        if (eLocType == 0)
            handle.m_handle.m_handle = iRefHandle;
        return handle;
    }

    char eLocType;                  // 08
    uint32_t iRad;                  // 0c
    uint32_t uiRefCollectionIndex;  // 10
    union {
        TESForm* pObject;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t iRefHandle;
        TESObjectCELL* pCell;
        TESForm* pLocForm;
        uint32_t uiAliasID;
        PACK_INTERRUPT_LOCATION eInterruptLoc;
        uint8_t uiPackDataUID;
    };                              // 18
};

// src: PC_PDB_2019 0x140726f30
bool PackageLocation::GetIsValidLocation(TESForm* apForm) const
{
    bool result = false;
    if (apForm) {
        switch (eLocType) {
        case 1:
            if (apForm->cFormType == 0x3f && apForm == GetLocCell())
                result = true;
            break;
        case 0:
            if (apForm->cFormType == 0x40) {
                const BSPointerHandle<TESObjectREFR> handle = GetLocReferenceHandle();
                NiPointer<TESObjectREFR> spref;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
                result = apForm == spref.m_pObject;
                TESObjectREFR* ref = spref.m_pObject;
                if (ref)
                    ref->handleRefObject.DecRefHandle();
            }
            break;
        case 4: {
            TESForm* object = GetLocObject();
            if (object) {
                if (object == apForm)
                    result = true;
                else if (object->cFormType == 0x5e)     // list form: it may hold the form itself
                    result = static_cast<BGSListForm*>(object)->GetItemIndex(apForm) >= 0;
                else if (object->cFormType == 0xe      // faction: the actor may be a member
                         && apForm->cFormType == 0x2d)
                    result = static_cast<TESNPC*>(apForm)->actorData.GetFactionRank(static_cast<TESFaction*>(object), false) > -1;
            }
            break;
        }
        case 5:
            if (apForm->cFormType == 5)
                result = true;
            break;
        case 3:
            result = true;
            break;
        case 6:
            result = true;
            break;
        case 12:
            result = true;
            break;
        case 13:
            result = true;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140726f30
