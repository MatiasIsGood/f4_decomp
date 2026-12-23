// src/f4staging/f4blk_140af0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray_inst.h"
#include "TESForm.h"
#include <stdint.h>

// @f4 0x140af3140
namespace f4m_140af3140 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140af3140(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140af3140

// @f4 0x140af31c0
namespace f4m_140af31c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140af31c0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140af31c0

// @f4 0x140af3240
namespace f4m_140af3240 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140af3240(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140af3240

// @f4 0x140af32d0
namespace f4m_140af32d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140af32d0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140af32d0

// @f4 0x140af32f0
namespace f4m_140af32f0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140af32f0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140af32f0

// @f4 0x140af3340
namespace f4m_140af3340 {
struct Resource
{
    const void* vtable;
    uint32_t referenceCount;
    volatile uint32_t flags;
};

struct ResourcePtr
{
    Resource* resource;
};

struct CacheTable;
struct ResourceCache
{
    CacheTable* RegistrationTable()
    {
        const size_t registrationOffset = 0x100;
        return reinterpret_cast<CacheTable*>(reinterpret_cast<char*>(this) + registrationOffset);
    }
};

extern ResourceCache* DAT_1438ccfd0;
void FUN_1400041b0(CacheTable* table, Resource* resource);

struct ResourceVisitor
{
    bool FUN_140af3340(const ResourcePtr& entry);
};

bool ResourceVisitor::FUN_140af3340(const ResourcePtr& entry)
{
    Resource* resource = entry.resource;
    ResourceCache* cache = DAT_1438ccfd0;
    const uint32_t resourceType = resource->flags & 0x70000000;
    switch (resourceType)
    {
    case 0x10000000:
    case 0x20000000:
        FUN_1400041b0(cache->RegistrationTable(), resource);
        static_cast<void>(resource->flags);
        break;
    }
    return true;
}
}   // namespace f4m_140af3340

// @f4 0x140af3390
namespace f4m_140af3390 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140af3390(ManagedObject* const& object)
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
}   // namespace f4m_140af3390

// @f4 0x140af3410
namespace f4m_140af3410 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140af3410 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140af3410 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140af3410* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140af3410* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140af3410(void* context, Entry140af3410** item)
{
    EntryManager140af3410* manager = DAT_1458cd0a0;
    Entry140af3410* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140af3410

// @f4 0x140af3460
namespace f4m_140af3460 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140af3460(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140af3460

// @f4 0x140af34e0
namespace f4m_140af34e0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140af34e0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140af34e0

// @f4 0x140af3520
namespace f4m_140af3520 {
void FUN_1400115b0(void* apArg1);

int FUN_140af3520(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140af3520

// @f4 0x140af3640
namespace f4m_140af3640 {
class VisitContext;

// src: reasoned name. A list of 16-bit indices kept inline when the flag bit of its capacity word is set.
struct SmallIndexList {
    char unk00[8];
    uint32_t capacityFlags;  // 08
    char unk0C[4];
    union {
        uint16_t local[4];   // 10
        uint16_t* heap;      // 10
    };
    uint32_t size;           // 18

    const uint16_t* data() const
    {
        return (capacityFlags & 0x80000000) ? local : heap;
    }
};

// src: reasoned name. A functor that visits the items whose position is named by the next index of the list.
struct IndexListVisitor {
    SmallIndexList* list;   // 00
    uint32_t* next;         // 08
    uint32_t* position;     // 10
    VisitContext* context;  // 18
};

uint32_t FUN_140af1aa0(VisitContext* context, void* item, uint32_t position);  // visits the item

// src: reasoned name (one instance of a functor template). Visits the item when its position is the next listed
// index, stopping (0) once the list is used up; counts the position either way and returns 1 to go on.
uint32_t FUN_140af3640(IndexListVisitor* visitor, void* item)
{
    uint32_t result = 1;
    if (visitor->list->data()[*visitor->next] == *visitor->position) {
        result = FUN_140af1aa0(visitor->context, item, *visitor->position);
        ++*visitor->next;
        if (result == 1 && *visitor->next == visitor->list->size) {
            result = 0;
        }
    }
    ++*visitor->position;
    return result;
}
}   // namespace f4m_140af3640

// @f4 0x140af36e0
namespace f4m_140af36e0 {
struct IndexedItem;
struct ItemVisitor;

struct SelectedIndices
{
    size_t allocation;
    uint32_t storageFlags;
    union
    {
        uint16_t* heap;
        uint16_t local[4];
    } entries;
    uint32_t count;

    const uint16_t* Data() const
    {
        return storageFlags & 0x80000000 ? entries.local : entries.heap;
    }
};

struct SelectionVisitor
{
    const SelectedIndices* selected;
    uint32_t* cursor;
    uint32_t* itemIndex;
    ItemVisitor* visitor;
};

uint32_t FUN_140af1b30(ItemVisitor* visitor, IndexedItem* item, uint32_t index);

uint32_t FUN_140af36e0(SelectionVisitor* selection, IndexedItem* item)
{
    uint32_t status = 1;
    const uint16_t* indices = selection->selected->Data();
    const uint32_t index = *selection->itemIndex;
    if (indices[*selection->cursor] == index)
    {
        status = FUN_140af1b30(selection->visitor, item, index);
        ++*selection->cursor;
        if (status == 1 && *selection->cursor == selection->selected->count)
            status = 0;
    }
    ++*selection->itemIndex;
    return status;
}
}   // namespace f4m_140af36e0

// @f4 0x140af3780
namespace f4m_140af3780 {
extern void* DAT_1458d4980;
extern void FUN_1401a3e50(void* a1, void* a2, uint32_t a3, uint8_t a4);

struct Arr_140af3780 {
    uint8_t m_pad0[0x8];
    uint32_t m_o8;
    uint8_t m_padc[0x4];
    union {
        uint16_t* ptr;
        uint16_t inlineBuf[4];
    } m_o10;
    uint32_t m_o18;
};

struct Extra_140af3780 {
    void* m_o0;
    uint8_t* m_o8;
};

struct Obj_140af3780 {
    Arr_140af3780* m_o0;
    uint32_t* m_o8;
    uint32_t* m_o10;
    Extra_140af3780* m_o18;
};

uint32_t FUN_140af3780(Obj_140af3780* self) {
    uint32_t ret = 1;
    Arr_140af3780* arr = self->m_o0;
    uint16_t* data = (arr->m_o8 & 0x80000000) ? arr->m_o10.inlineBuf : arr->m_o10.ptr;
    uint32_t expected = *self->m_o10;
    if (data[*self->m_o8] == expected) {
        FUN_1401a3e50(DAT_1458d4980, self->m_o18->m_o0, expected, *self->m_o18->m_o8);
        (*self->m_o8)++;
        if (*self->m_o8 == self->m_o0->m_o18) {
            ret = 0;
        }
    }
    (*self->m_o10)++;
    return ret;
}
}   // namespace f4m_140af3780

// @f4 0x140af3830
namespace f4m_140af3830 {
// addr: 0x140af3830
// src: reasoned from disassembly, lambda in InventoryUserUIInterface

class TESObjectREFR;
class ExtraDataList;
template <class T> class NiPointer;

namespace InventoryUserUIUtils
{
    bool FindDroppedItemReference(TESObjectREFR& arRef, const ExtraDataList& arExtra, NiPointer<TESObjectREFR>& arResult);
}

struct IndexArray_140af3830
{
    uint32_t pad00[2];
    uint32_t capacity;
    uint32_t pad0C;
    union
    {
        uint16_t local[4];
        uint16_t* heap;
    } data;
    uint32_t size;

    const uint16_t* GetData() const
    {
        return (capacity & 0x80000000) ? data.local : data.heap;
    }
};

struct StackLike_140af3830
{
    uint8_t pad00[0x18];
    ExtraDataList* extra;
};

struct DropTarget_140af3830
{
    TESObjectREFR* ref;
    NiPointer<TESObjectREFR>* result;
};

enum ForEachResult_140af3830
{
    kStop = 0,
    kContinue = 1
};

struct FUN_140af3830
{
    IndexArray_140af3830& indices;
    uint32_t& index;
    uint32_t& count;
    DropTarget_140af3830& target;

    ForEachResult_140af3830 operator()(StackLike_140af3830& arStack);
};

ForEachResult_140af3830 FUN_140af3830::operator()(StackLike_140af3830& arStack)
{
    ForEachResult_140af3830 result = kContinue;
    if (indices.GetData()[index] == count)
    {
        result = InventoryUserUIUtils::FindDroppedItemReference(*target.ref, *arStack.extra, *target.result) ? kStop : kContinue;
        ++index;
        if (result == kContinue && index == indices.size)
            result = kStop;
    }
    ++count;
    return result;
}
}   // namespace f4m_140af3830

// @f4 0x140af38c0
namespace f4m_140af38c0 {
class QueriedSystem;
class QueryResult;

extern QueriedSystem* DAT_1458d4980;  // the system singleton

QueryResult* FUN_1401a3740(QueriedSystem* system);  // the system's current entry

// src: reasoned name. Whether the system has no current entry.
bool FUN_140af38c0()
{
    return FUN_1401a3740(DAT_1458d4980) == 0;
}
}   // namespace f4m_140af38c0

// @f4 0x140af38f0
namespace f4m_140af38f0 {
struct Registry;
struct RegistryEntry;

extern Registry* DAT_1458d4980;

RegistryEntry* FUN_1401a3740(Registry* registry, const void* key);

// Returns true when the global registry has no entry for the key.
bool FUN_140af38f0(const void* key)
{
    return FUN_1401a3740(DAT_1458d4980, key) == 0;
}
}   // namespace f4m_140af38f0

// @f4 0x140af3950
namespace f4m_140af3950 {
extern "C" void* DAT_1458d4980;
extern "C" void* FUN_1401a3740(void* self);
extern "C" void FUN_140af01b0(void* self, void* a, uint32_t b, uint32_t c);

extern "C" void FUN_140af3950(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* rbx = *reinterpret_cast<uint8_t**>(p + 0x10);
    uint8_t* rdi = *reinterpret_cast<uint8_t**>(p + 0x8);
    void* obj = FUN_1401a3740(DAT_1458d4980);
    uint32_t r9 = *rbx;
    uint32_t r8 = *rdi;
    void* rdx = *reinterpret_cast<void**>(p);
    FUN_140af01b0(obj, rdx, r8, r9);
}
}   // namespace f4m_140af3950

// @f4 0x140af39c0
namespace f4m_140af39c0 {
class TESBoundObject : public TESForm {};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    class Stack;

    const Stack* GetStackAt(unsigned int auiIndex) const;

    TESBoundObject* pObject;   // 0x00
    Stack* pStackData;         // 0x08
};

namespace InventoryUserUIUtils
{
    // form types the two flags of the partial update refer to (ENUM_FORM_ID, ARMO and WEAP)
    const unsigned char FORM_TYPE_ARMOR = 0x1D;
    const unsigned char FORM_TYPE_WEAPON = 0x2B;

    bool IsValidItem(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack);

    inline unsigned int FindUpdatedObject(const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arObjects,
        const TESBoundObject* apObject)
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        for (unsigned int i = 0; i < arObjects.size && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (static_cast<const TESBoundObject* const*>(arObjects.data)[i] == apObject)
                uiIndex = i;
        }
        return uiIndex;
    }

    // Whether apObject is in the updated list. The game searches twice for an object the flags do not exclude and
    // only uses the second result. Defined here because it shares a unit with the filter below.
    bool ShouldPerformPartialUpdate(const TESBoundObject* apObject,
        const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arUpdatedObjects, bool abWeapons, bool abArmor)
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        if (apObject && !(abWeapons && apObject->cFormType == FORM_TYPE_WEAPON) &&
            !(abArmor && apObject->cFormType == FORM_TYPE_ARMOR))
            uiIndex = FindUpdatedObject(arUpdatedObjects, apObject);   // Q14: overwritten below, as in the game
        uiIndex = FindUpdatedObject(arUpdatedObjects, apObject);
        return uiIndex != 0xFFFFFFFF;
    }
}

// The item filter of a partial inventory list update.
struct PartialUpdateFilter
{
    const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& rUpdatedObjects;   // 0x00
    const bool& rbWeapons;                                                           // 0x08
    const bool& rbArmor;                                                             // 0x10

    bool operator()(const BGSInventoryItem& arItem, unsigned int auiStackID) const;
};

// src: PC_PDB_2019 0x140af39c0
bool PartialUpdateFilter::operator()(const BGSInventoryItem& arItem, unsigned int auiStackID) const
{
    return InventoryUserUIUtils::ShouldPerformPartialUpdate(arItem.pObject, rUpdatedObjects, rbWeapons, rbArmor) &&
        arItem.pObject && arItem.pStackData &&
        InventoryUserUIUtils::IsValidItem(arItem, arItem.GetStackAt(auiStackID));
}
}   // namespace f4m_140af39c0

// @f4 0x140af3a60
namespace f4m_140af3a60 {
uint64_t FUN_1401a6c20(uint64_t, uint32_t);
uint64_t FUN_1401a6cd0(uint64_t);
uint64_t FUN_140af4960(uint64_t, uint64_t, uint32_t);

uint32_t FUN_140af3a60(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        const uint32_t value221 = *reinterpret_cast<const uint32_t*>(arg2);
        *reinterpret_cast<uint64_t*>(value151) = value181;
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value151 + 0x8);
        if (!(value281 == 0)) {
            *reinterpret_cast<uint32_t*>(value281 + 0x20) = (value221 < 1) ? 1 : value221;
        }
        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value671 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value631);
        const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value671);
        const uint64_t value761 = *reinterpret_cast<const uint64_t*>(value701);
        const uint8_t value791 = *reinterpret_cast<const uint8_t*>(value761 + 0x1a);
        const uint8_t value831 = *reinterpret_cast<const uint8_t*>(value731 + 0x1a);
        if (!(value831 != static_cast<uint8_t>(static_cast<uint32_t>(value791)))) {
            const uint64_t callResult941 = FUN_1401a6c20(value671, 0);
            if (!(static_cast<uint8_t>(callResult941) == 0)) {
                const uint64_t callResult1061 = FUN_1401a6cd0(value671);
                const uint64_t value1111 = *reinterpret_cast<const uint64_t*>(value631 + 0x8);
                FUN_140af4960(value1111, value671, static_cast<uint32_t>(callResult1061));
            }
        }
    }
    return 1;
}
}   // namespace f4m_140af3a60

// @f4 0x140af3b20
namespace f4m_140af3b20 {
extern "C" bool FUN_1401a6c20(void* self, int mode);
extern "C" int FUN_1401a6cd0(void* self);
extern "C" void* FUN_1401a7c70(void* self, int index);
extern "C" void FUN_140c0ac70(void* self, void* a, void* b);

extern "C" int FUN_140af3b20(void* self, void* arg)
{
    if (FUN_1401a6c20(arg, 0)) {
        void* p = *reinterpret_cast<void**>(arg);
        void** obj = *reinterpret_cast<void***>(self);
        if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(p) + 0x1a) == 0x2b) {
            int idx = FUN_1401a6cd0(arg);
            void* r = FUN_1401a7c70(arg, idx);
            void* r8 = *reinterpret_cast<void**>(obj);
            FUN_140c0ac70(arg, r, r8);
        }
    }
    return 1;
}
}   // namespace f4m_140af3b20

// @f4 0x140af3b90
namespace f4m_140af3b90 {
extern "C" bool FUN_1401a6c20(void*, int);
extern "C" int FUN_140af2c70(void*, void*);
int FUN_140af3b90(void** self, void* arg2) {
    if (FUN_1401a6c20(arg2, 0)) {
        return FUN_140af2c70(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_140af3b90

// @f4 0x140af3c00
namespace f4m_140af3c00 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140af3c00(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140af3c00

// @f4 0x140af3f70
namespace f4m_140af3f70 {
struct Registry_140af3f70;
struct Target_140af3f70;

// A pair handed to the target: a kind (1) and a running count.
struct CountEntry_140af3f70
{
	int m_kind;   // 00
	int m_count;  // 04

	CountEntry_140af3f70(int a_kind, int a_count) : m_kind(a_kind), m_count(a_count) {}
};

extern Registry_140af3f70* DAT_1458d4980;
void* FUN_1401a3740(Registry_140af3f70* a_registry, void* a_item);
void FUN_140aa25e0(Target_140af3f70* a_target, const CountEntry_140af3f70& a_entry);

// A visitor over items: a running count and the target that receives an entry for each item not yet registered.
struct CountingVisitor_140af3f70
{
	void* m_unk00;                // 00
	int* m_count;                 // 08
	Target_140af3f70* m_target;   // 10

	int FUN_140af3f70(void* a_item, bool* a_notRegistered);
};

// Looks a_item up in the registry DAT_1458d4980 and reports whether it is missing; a missing item hands the target an
// entry of kind 1 with the current count, a registered one bumps the count. Always returns 1 (go on).
int CountingVisitor_140af3f70::FUN_140af3f70(void* a_item, bool* a_notRegistered)
{
	*a_notRegistered = FUN_1401a3740(DAT_1458d4980, a_item) == 0;
	int*& count = m_count;
	if (*a_notRegistered) {
		FUN_140aa25e0(m_target, CountEntry_140af3f70(1, *count));
	} else {
		++*count;
	}
	return 1;
}
}   // namespace f4m_140af3f70
