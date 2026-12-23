// src/f4staging/f4blk_1409d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1409d4090
namespace f4m_1409d4090 {
// src: reasoned name. An element: its kind byte at +0x1a, the part used for kind 0x1d at +0x2a8.
struct KindedElement090 {
    char unk000[0x1a];
    uint8_t kind;      // 01A
    char unk01B[0x28d];
    char part[1];      // 2A8
};

void FUN_1409d76c0(void* part, void* context);  // visits the part

// src: reasoned name (one instance of a visitor template). Visits the part of elements of kind 0x1d with the
// visitor's context; asks to continue.
uint32_t FUN_1409d4090(void* const* visitor, KindedElement090* element)
{
    if (element->kind == 0x1d) {
        char* part = element->part;
        if (part) {
            FUN_1409d76c0(part, *visitor);
        }
    }
    return 1;
}
}   // namespace f4m_1409d4090

// @f4 0x1409d4680
namespace f4m_1409d4680 {
extern "C" void FUN_141b10930(void* lock);
extern "C" void FUN_141b10bf0(void* lock);
extern "C" void* FUN_140080680(void* table, uint8_t index);
extern "C" void FUN_14003ba90(void* object, void* first, void* second, bool flag);
extern "C" bool FUN_140332ea0(void* object, void* extra, void* unused);
extern "C" bool FUN_1409cb2f0(void* object);
extern "C" void* FUN_1409d3390(void* object);
extern "C" void FUN_1402f2df0(void* object, void* first, void* second, bool flag);
extern "C" void* DAT_1459d6fd0;

// A visited object; the byte at +0x1a selects the handling path.  src: reasoned name
struct VisitedObject {
    char pad00[0x1a];
    uint8_t type;  // +0x1a
};

// The spin lock that guards a table.  src: reasoned name
struct SpinLock {
    uint32_t owningThread;  // +0x00
    uint32_t count;         // +0x04
};

// The table owner: a table pointer, a bit set and its lock.  src: reasoned name
struct TableOwner {
    void* table;        // +0x00
    char bits[0x18];    // +0x08
    SpinLock lock;      // +0x20
};

// The visitor's per-call data.  src: reasoned name
struct VisitData {
    VisitedObject* object;  // +0x00
    TableOwner* owner;      // +0x08
};

// The state the visitor matches against.  src: reasoned name
struct VisitState {
    void* first;    // +0x00
    void* second;   // +0x08
    void* third;    // +0x10
    void** fourth;  // +0x18
    uint8_t* flag;  // +0x20
};

// Holds the spin lock for the enclosing scope.  src: reasoned name
class LockGuard {
public:
    explicit LockGuard(SpinLock& lock) : m_lock(&lock) { FUN_141b10930(m_lock); }
    ~LockGuard() { if (m_lock != NULL) FUN_141b10bf0(m_lock); }

private:
    SpinLock* m_lock;
};

// The owner reached through the visitor data.  src: reasoned name
struct VisitOwner {
    char pad00[0x18];
    TableOwner* owner;  // +0x18
};

// Compares the visited object with the state.  src: reasoned name
int MatchObject(VisitState* self, VisitData* data)
{
    VisitedObject* object = data->object;
    if (object == NULL)
        return 1;

    if (object->type == 0x1d) {
        TableOwner* owner = ((VisitOwner*)data->owner)->owner;
        void* found;
        {
            LockGuard guard(owner->lock);
            found = FUN_140080680(owner->bits, 0x35);
        }
        if (found != NULL)
            FUN_14003ba90(found, self->first, self->second, self->third == DAT_1459d6fd0);

        if (FUN_140332ea0(data->object, *self->fourth, NULL))
            *self->flag = 1;
    } else if (FUN_1409cb2f0(object)) {
        void* thing = FUN_1409d3390(object);
        if (thing != NULL)
            FUN_1402f2df0(thing, self->first, self->second, self->third == DAT_1459d6fd0);
    }

    return 1;
}
}   // namespace f4m_1409d4680

// @f4 0x1409d4780
namespace f4m_1409d4780 {
struct TESModel : BaseFormComponent
{
    BSFixedString cModel;
    void* pTexturesA;
    void* pMaterialsA;
    unsigned int* pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;

    virtual const char* GetModel();
};

struct NiNode : NiRefObject
{
};

struct ModelArgs
{
    int eLODFadeMult;
    unsigned int uiLoadLevel;
    unsigned char cFlags;
    unsigned char padding[7];
};

struct ModelEntryData
{
    NiNode* m_pObject;
};

struct ModelEntry
{
    unsigned char padding[0x20];
    ModelEntryData Data;
};

struct ModelHandle
{
    ModelEntry* pEntry;
};

struct ModelEntryBucket
{
    ModelEntry* entries[3];
};

struct ModelReleaseQueue
{
    ModelEntryBucket Buckets[512];
    volatile unsigned int uiStep;
};

struct ModelEntryDB
{
    unsigned char padding[0x88700];
    ModelReleaseQueue ReleaseQueue;
};

extern "C" ModelEntryDB* DAT_1458cd0a0;
extern "C" __declspec(thread) unsigned DAT_146a8c6d4;
extern "C" int FUN_141b42170(BSFixedString* apString);
extern "C" int FUN_141c8df60(const char* apName, ModelHandle* apHandle, ModelArgs* apArgs);
extern "C" char FUN_141b6e100(ModelEntry* apEntry);
extern "C" void FUN_14000e6f0(ModelEntryBucket* apBucket, ModelEntry* apEntry, int aiIndex);
extern "C" void FUN_14281cd30(NiNode* apNode, bool abDegrade);

namespace
{
    // src: PC_PDB_2019 0x1409d4780
    bool DemandAndSetTextureDegrade(TESModel& arModel, bool abDegrade)
    {
        bool bResult = false;
        if (FUN_141b42170(&arModel.cModel) != 0)
        {
            ModelArgs argstype;
            argstype.eLODFadeMult = 3;
            argstype.uiLoadLevel = DAT_146a8c6d4;
            argstype.cFlags = (argstype.cFlags & 0xc0) | 0x2c;

            ModelHandle handle;
            const char* modelName = arModel.GetModel();
            handle.pEntry = nullptr;
            if (FUN_141c8df60(modelName, &handle, &argstype) == 0)
            {
                bResult = true;
                ModelEntry* pEntry = handle.pEntry;
                NiNode* pObject = pEntry->Data.m_pObject;
                if (pObject != nullptr)
                {
                    pObject->IncRefCount();
                    FUN_14281cd30(pObject, abDegrade);
                    pObject->DecRefCount();
                }
            }

            ModelEntry* pEntry = handle.pEntry;
            if (pEntry != nullptr)
            {
                ModelEntryDB* pDB = DAT_1458cd0a0;
                if (FUN_141b6e100(pEntry))
                {
                    unsigned int uiIndex = pDB->ReleaseQueue.uiStep + 511;
                    uiIndex &= 0x1ff;
                    ModelEntryBucket* buckets = pDB->ReleaseQueue.Buckets;
                    FUN_14000e6f0(buckets + uiIndex, pEntry, uiIndex);
                }
            }
        }
        return bResult;
    }
}
}   // namespace f4m_1409d4780

// @f4 0x1409d4b50
namespace f4m_1409d4b50 {
extern "C" float DAT_142c48d60;

struct Cls_1409d4b50 {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct Vtbl_1409d4b50 {
    void* unk00;
    void* fn08;
    uint8_t unk10[0x20];
    void* fn30;
};

extern "C" uint32_t FUN_1409d4b50(Cls_1409d4b50* self, void* arg)
{
    void* obj = self->unk10;
    Vtbl_1409d4b50* vtbl = *reinterpret_cast<Vtbl_1409d4b50**>(reinterpret_cast<uint8_t*>(obj) + 0x58);
    float xmm0 = reinterpret_cast<float(*)(void*)>(vtbl->fn08)(reinterpret_cast<uint8_t*>(obj) + 0x58);

    uint8_t* base = *reinterpret_cast<uint8_t**>(self);
    uint32_t* idxPtr = *reinterpret_cast<uint32_t**>(reinterpret_cast<uint8_t*>(self) + 8);
    float* arr = *reinterpret_cast<float**>(base + 8);
    uint32_t idx = *idxPtr;
    arr[idx] = xmm0;

    uint32_t idx2 = *idxPtr;
    float val = arr[idx2];
    if (!(val > 0.0f)) {
        void* obj2 = self->unk10;
        Vtbl_1409d4b50* vtbl2 = *reinterpret_cast<Vtbl_1409d4b50**>(reinterpret_cast<uint8_t*>(obj2) + 0x58);
        float f = DAT_142c48d60 - val;
        reinterpret_cast<void(*)(void*, int, void*, float)>(vtbl2->fn30)(reinterpret_cast<uint8_t*>(obj2) + 0x58, 2, arg, f);
    }

    uint32_t* cnt = *reinterpret_cast<uint32_t**>(reinterpret_cast<uint8_t*>(self) + 8);
    ++*cnt;
    return 1;
}
}   // namespace f4m_1409d4b50

// @f4 0x1409d4c00
namespace f4m_1409d4c00 {
struct Item;

// Receiver of per-item values.
class ValueSink
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void SetValue(uint32_t kind, Item* item, float value);
};

struct ValueOwner
{
    uint8_t pad00[0x58];
    ValueSink sink;  // 0x58
};

// Array of floats: header word, then the items.
struct FloatList
{
    void* unk00;
    float* values;  // 0x08
};

extern const float DAT_142c48d60;

// Walks items alongside a list of values, reporting each non-positive value (offset) to the owner.
struct ValueVisitor
{
    FloatList* list;
    uint32_t* index;     // 0x08
    ValueOwner* owner;   // 0x10

    uint32_t FUN_1409d4c00(Item* item);
};

uint32_t ValueVisitor::FUN_1409d4c00(Item* item)
{
    float value = list->values[*index];
    if (!(value > 0.0f))
        owner->sink.SetValue(2, item, value - DAT_142c48d60);
    ++*index;
    return 1;
}
}   // namespace f4m_1409d4c00

// @f4 0x1409d4c70
namespace f4m_1409d4c70 {
// A lock that many readers or one writer can hold.  src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    void FUN_141b10930() throw();
    void FUN_141b10bf0() throw();
};

// Holds a lock for reading for as long as it lives.
struct BSAutoReadLock {
    BSAutoReadLock(BSReadWriteLock& toLock) throw() : lock(&toLock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock() throw()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

struct Target;

// One piece of extra data.
struct BSExtraData {
    void FUN_14003ba30(Target* target) throw();
};

// The list the extra data is kept in.
struct BaseExtraList {
    BSExtraData* FUN_140080680(uint8_t type) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// Extra data with its lock.  src: modding community (ExtraDataList layout)
struct ExtraDataList {
    // Finds the extra data of a type, or null.
    BSExtraData* GetByType(uint8_t type) throw()
    {
        BSAutoReadLock locker(lock);
        return extraData.FUN_140080680(type);
    }

    uint64_t unk00;
    BaseExtraList extraData;
    BSReadWriteLock lock;
};

struct ObjectPart;

// What the target is told about objects that are not of form type 0x1D.
struct ObjectPart {
    void FUN_1402f2cd0(void* unk1, void* unk2, uint32_t unk3) throw();
};

// A form that can be held in an inventory.
struct TESBoundObject {
    bool FUN_1409cb2f0() throw();
    ObjectPart* FUN_1409d3390() throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

// One stack of an inventory item.  src: modding community (BGSInventoryItem::Stack layout)
struct InventoryStack {
    uint64_t unk00;
    uint64_t unk08;
    InventoryStack* nextStack;
    ExtraDataList* extra;
};

// An object in an inventory with its stacks.  src: modding community
struct BGSInventoryItem {
    TESBoundObject* object;
    InventoryStack* stackData;
};

// What the visitor passes on.
struct Target {
    uint64_t unk00;
    void* unk08;
    void* unk10;
};

// Visits inventory items on behalf of a target.
struct ItemVisitor {
    uint32_t FUN_1409d4c70(BGSInventoryItem& item);

    Target* target;
};

// For an item of form type 0x1D, hands the target to the item's extra data of type 0x35; for other items that
// pass FUN_1409cb2f0, hands the target's two pointers to the part FUN_1409d3390 gives.  Always answers 1 (go on).
uint32_t ItemVisitor::FUN_1409d4c70(BGSInventoryItem& item)
{
    TESBoundObject* object = item.object;
    if (object) {
        if (object->formType == 0x1D) {
            BSExtraData* data = item.stackData->extra->GetByType(0x35);
            if (data) {
                data->FUN_14003ba30(target);
            }
        } else if (object->FUN_1409cb2f0()) {
            ObjectPart* part = object->FUN_1409d3390();
            if (part) {
                part->FUN_1402f2cd0(target->unk08, target->unk10, 0);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1409d4c70

// @f4 0x1409d4d40
namespace f4m_1409d4d40 {
// A BSScrapArray of pointers: the allocator first, then the element count.
struct PointerScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Collects every visited item into an array.
struct ItemCollector {
    PointerScrapArray* items;
};

// Appends item; always asks the visit to continue.
uint32_t FUN_1409d4d40(ItemCollector* collector, void* item) {
    PointerScrapArray* items = collector->items;
    uint32_t capacity = items->allocator.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&items->allocator);
    uint32_t index = items->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != 0xFFFFFFFF) {
        new (&static_cast<void**>(items->allocator.data)[index]) void*(item);
    }
    return 1;
}
}   // namespace f4m_1409d4d40

// @f4 0x1409d4e60
namespace f4m_1409d4e60 {
// src: PC_PDB_2019 0x1409d4e60
// Original source file: Game/AI/PowerArmor.cpp

struct TESBoundObject {
    unsigned char pad[0x1a];
    unsigned char formType;
};

struct Item {
    TESBoundObject* pobj;
};

struct PowerArmorClosure {
    void* field0;
    void* field8;
    void* field10;
    void* field18;
    void* field20;
};

struct VisitContext {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
};

struct Mod;
struct NiNode;
struct BGSObjectInstanceExtra;
struct CullFormGeometryFunctor {
    Mod** pcoreMod;
};

extern "C" void FUN_1409dbbd0(Item*, VisitContext*);
extern "C" bool FUN_1409cb2f0(const TESBoundObject*);
extern "C" Mod* FUN_1409d3390(TESBoundObject*);
extern "C" void FUN_1402f3360(Mod*, NiNode*, const char*, const void*);
extern "C" void FUN_14003bf70(BGSObjectInstanceExtra*, const Mod&, int, bool, bool);
extern "C" int FUN_1409d92c0(NiNode*, const CullFormGeometryFunctor&);

int FUN_1409d4e60(PowerArmorClosure* self, Item* arItem)
{
    TESBoundObject* pobj = arItem->pobj;
    if (!pobj)
        return true;

    if (pobj->formType == 0x1d) {
        void** nodeSlot = (void**)self->field0;
        if (!*nodeSlot)
            return true;
        VisitContext ctx;
        ctx.a = self->field8;
        ctx.b = arItem;
        ctx.c = self->field10;
        ctx.d = &pobj;
        ctx.e = nodeSlot;
        ctx.f = self->field18;
        FUN_1409dbbd0(arItem, &ctx);
        return true;
    }

    if (FUN_1409cb2f0(pobj)) {
        Mod* pcoreMod = FUN_1409d3390(pobj);
        if (pcoreMod) {
            NiNode* node = *(NiNode**)self->field0;
            if (node)
                FUN_1402f3360(pcoreMod, node, 0, 0);
            BGSObjectInstanceExtra* extra = *(BGSObjectInstanceExtra**)self->field18;
            FUN_14003bf70(extra, *pcoreMod, 0, true, true);
        }
        NiNode* node2 = *(NiNode**)self->field0;
        if (node2 && *(bool*)self->field20) {
            CullFormGeometryFunctor functor;
            functor.pcoreMod = &pcoreMod;
            FUN_1409d92c0(node2, functor);
        }
    }
    return true;
}
}   // namespace f4m_1409d4e60
