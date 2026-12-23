// src/f4staging/f4blk_1403c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x1403cc0d0
namespace f4m_1403cc0d0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct CollectedObjectData;
struct AttachData;

struct ObjectDataMap;
struct FormIDSet;
struct InnerLambda;

bool FUN_1403da9e0(const ObjectDataMap* apMap, const unsigned int& arKey, CollectedObjectData*& arOut);
bool FUN_14024c670(FormIDSet* apSet, const unsigned int& arKey, const unsigned int& arValue);
BSContainer::ForEachResult FUN_1403cae20(const InnerLambda* apLambda, unsigned int auiFormID, CollectedObjectData* apData, AttachData* apAttach);

inline bool LookupObjectData(const ObjectDataMap* apMap, unsigned int auiKey, CollectedObjectData*& arOut)
{
    return FUN_1403da9e0(apMap, auiKey, arOut);
}

inline bool InsertFormID(FormIDSet* apSet, unsigned int auiKey)
{
    return FUN_14024c670(apSet, auiKey, auiKey);
}

struct CollectRefLambda
{
    const ObjectDataMap* pObjectDataMap;
    CollectedObjectData** ppCollectedData;
    FormIDSet* pVisitedIDs;
    const InnerLambda* pInnerLambda;

    // src: PC_PDB_2019 0x1403cc0d0
    BSContainer::ForEachResult operator()(AttachData* apAttach, TESObjectREFR* apRef) const;
};

BSContainer::ForEachResult CollectRefLambda::operator()(AttachData* apAttach, TESObjectREFR* apRef) const
{
    if (LookupObjectData(pObjectDataMap, apRef->iFormID, *ppCollectedData))
    {
        InsertFormID(pVisitedIDs, apRef->iFormID);
        return FUN_1403cae20(pInnerLambda, apRef->iFormID, *ppCollectedData, apAttach);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1403cc0d0

// @f4 0x1403cc180
namespace f4m_1403cc180 {
class NiNode;
struct TESObjectCELL;

// One node of the second key tree the visitor consults: the sorted keys, one child pointer more than there are
// keys, then the key count (the layout the game's own B-tree code walks).
struct CombinedObjectKeyNode {
    uint32_t keys[8];
    CombinedObjectKeyNode* children[9];
    uint32_t count;
};

// The second tree the visitor consults, keyed like the collected objects; its root node lives at +0x10.
struct CombinedObjectKeyTree {
    uint64_t unk00;
    uint64_t unk08;
    CombinedObjectKeyNode* root;

    bool QContainsKeyImpl(const uint32_t& key) const;
};

// The visitor the cell's collected-object tree is walked with. Captures, in order: that second key tree, the
// functor that adds one object, and the cell.
struct lambda_cf5dae61d3609b09902aea2664c088d3 {
    CombinedObjectKeyTree* knownKeys;
    void* addFunctor;
    TESObjectCELL* cell;

    uint32_t operator()(uint32_t auiKey, const void* apData) const;
};

NiNode* FUN_1403bfd20(const TESObjectCELL* cell);
void FUN_1403cae20(void* functor, uint32_t key, const void* data, NiNode* node);

// Whether the tree holds a key: top down, a lower bound among each node's keys, a hit ends the walk, otherwise the
// child at that index. The empty tree answers before the flag is initialised, as in the helper's out-of-line copies.
inline bool CombinedObjectKeyTree::QContainsKeyImpl(const uint32_t& key) const
{
    if (!root)
        return false;
    const CombinedObjectKeyNode* node = root;
    bool result = false;
    while (node) {
        // Q14: count, low and high are declared in this order on purpose; it is what gives the walk its registers
        uint32_t count = node->count;
        uint32_t low = 0;
        uint32_t high = count;
        while (low < high) {
            uint32_t mid = (high + low) >> 1;
            if (key <= node->keys[mid])
                high = mid;
            else
                low = mid + 1;
        }
        if (high < count && node->keys[high] == key) {
            result = true;
            break;
        }
        node = node->children[high];
    }
    return result;
}

// Adds one collected object unless its key is already in the second tree: under the cell's combined object node,
// or straight to the functor when bit 30 of the key is set. Always answers "continue" (1).
// src: PC_PDB_2019 0x1403cc180
uint32_t lambda_cf5dae61d3609b09902aea2664c088d3::operator()(uint32_t auiKey, const void* apData) const
{
    if (!knownKeys->QContainsKeyImpl(auiKey)) {
        NiNode* objectNode;
        if ((auiKey & 0x40000000u) == 0) {
            objectNode = FUN_1403bfd20(cell);
            FUN_1403cae20(addFunctor, auiKey, apData, objectNode);
        } else {
            FUN_1403cae20(addFunctor, auiKey, apData, 0);
        }
    }
    return 1;
}
}   // namespace f4m_1403cc180

// @f4 0x1403cc260
namespace f4m_1403cc260 {
extern "C" void* FUN_1403bfd20(void* self);
extern "C" void FUN_1403cae20(void* self, uint32_t flags, void* a, void* b);

struct Cls_1403cc260 {
    void* vtable;
    void* unk08;
};

extern "C" void FUN_1403cc260(Cls_1403cc260* self, uint32_t flags, void* r8)
{
    void* r9;
    if ((flags & 0x40000000U) != 0) {
        void* q = *reinterpret_cast<void**>(static_cast<uint8_t*>(self->unk08) + 0xd0);
        if (q != nullptr) {
            void* r = *reinterpret_cast<void**>(static_cast<uint8_t*>(q) + 0x1c0);
            if (r != nullptr && static_cast<uint16_t>(9) < *reinterpret_cast<uint16_t*>(static_cast<uint8_t*>(r) + 0x132)) {
                void* s = *reinterpret_cast<void**>(static_cast<uint8_t*>(r) + 0x128);
                r9 = *reinterpret_cast<void**>(static_cast<uint8_t*>(s) + 0x48);
            } else {
                r9 = nullptr;
            }
        } else {
            r9 = nullptr;
        }
    } else {
        r9 = FUN_1403bfd20(self->unk08);
    }
    FUN_1403cae20(self->vtable, flags, r8, r9);
}
}   // namespace f4m_1403cc260

// @f4 0x1403cc300
namespace f4m_1403cc300 {
struct SourceObject;
struct ObjectForm;
struct LinkedForm;
struct Destination;
struct PendingObjects;
struct VisitorState;

struct LinkedForm
{
    struct Dispatch
    {
        void (*precedingMethods[0x220 / sizeof(void*)])();
        Destination* (*GetDestination)(LinkedForm* form);
    };
    const Dispatch* dispatch;
    Destination* GetDestination() { return dispatch->GetDestination(this); }
};

struct ObjectForm
{
    struct Dispatch
    {
        void (*precedingMethods[0x30 / sizeof(void*)])();
        LinkedForm* (*GetLinkedForm)(ObjectForm* form);
    };
    const Dispatch* dispatch;
    LinkedForm* GetLinkedForm() { return dispatch->GetLinkedForm(this); }
};

struct SourceObject
{
    struct Dispatch
    {
        void (*precedingMethods[4])();
        ObjectForm* (*GetForm)(SourceObject* source);
        void (*otherMethods[5])();
        void* (*GetPendingData)(SourceObject* source);
    };
    const Dispatch* dispatch;
    long references;

    ObjectForm* GetForm() { return dispatch->GetForm(this); }
    void* GetPendingData() { return dispatch->GetPendingData(this); }
};

struct ObjectCollector
{
    uint8_t collectorState[0x80];
    PendingObjects& Destinations()
    {
        return *reinterpret_cast<PendingObjects*>(reinterpret_cast<char*>(this) + sizeof(collectorState));
    }
};

SourceObject** FUN_1403dd640(ObjectCollector* collector);
void FUN_1403cd1c0(PendingObjects* destinations, Destination* destination);

struct ObjectVisitor
{
    ObjectCollector** collector;
    uint32_t FUN_1403cc300(SourceObject* source);
};

uint32_t ObjectVisitor::FUN_1403cc300(SourceObject* source)
{
    if (source->GetPendingData())
    {
        SourceObject** slot = FUN_1403dd640(*collector);
        if (slot)
        {
            *slot = source;
            _InterlockedIncrement(&source->references);
        }
        return 0;
    }
    if (source->GetForm() && source->GetForm()->GetLinkedForm())
    {
        Destination* destination = source->GetForm()->GetLinkedForm()->GetDestination();
        if (destination)
        {
            FUN_1403cd1c0(&(*collector)->Destinations(), destination);
            return 2;
        }
    }
    return 0;
}
}   // namespace f4m_1403cc300

// @f4 0x1403cc3e0
namespace f4m_1403cc3e0 {
class DispatchInterface1403cc3e0_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_14283b090(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t, uint32_t, uint64_t, uint64_t);
uint64_t FUN_14283b5a0(uint64_t, uint64_t, uint32_t, uint64_t);

uint32_t FUN_1403cc3e0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1403cc3e0_f*>(arg2)->Invoke();
    if (!(callResult1 == 0)) {
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x158);
        if (!(value3 != 5)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value4);
            const uint64_t callResult2 = FUN_14283b5a0(value5, callResult1, 0, value6);
            return 0;
        }
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x160);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult2 = FUN_14283b090(value7, callResult1, 0, 0, value6, 0, value5, static_cast<uint64_t>(0));
        return 0;
    }
    return 0;
}
}   // namespace f4m_1403cc3e0

// @f4 0x1403cc480
namespace f4m_1403cc480 {
struct PhysicsSystem_1403cc480;
struct Shape_1403cc480;
struct CollisionObject_1403cc480;
struct FilterInfo_1403cc480;
struct InfoResult_1403cc480;
struct TaggedData_1403cc480;
struct LambdaState_1403cc480;

CollisionObject_1403cc480** FUN_1403dd370(void* arena);
InfoResult_1403cc480* FUN_141d83fb0(PhysicsSystem_1403cc480* physics, uint32_t info);
FilterInfo_1403cc480* FUN_141d80640(CollisionObject_1403cc480* self, FilterInfo_1403cc480* result);
bool FUN_141d80870(CollisionObject_1403cc480* self);
uint32_t FUN_141d84070(PhysicsSystem_1403cc480* physics);
TaggedData_1403cc480* FUN_141d83ff0(PhysicsSystem_1403cc480* physics, uint16_t index);
int FUN_141654840(const char* left, const char* right);
int FUN_141655100(const void* left, const void* right, int count);
Shape_1403cc480* FUN_141d7f810(CollisionObject_1403cc480* self);
bool FUN_141d8c7c0(Shape_1403cc480* shape);

struct FilterInfo_1403cc480 {
    uint32_t flags;                    
};

struct InfoResult_1403cc480 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint16_t unk10;                    
    uint16_t index;                    
};

struct TaggedData_1403cc480 {
    void* name;                        
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint64_t unk18;                    
    uint64_t unk20;                    
    uint64_t unk28;                    
    uint64_t unk30;                    
    uint64_t unk38;                    
    uint64_t unk40;                    
};

struct CollisionObject_1403cc480 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint64_t unk18;                    
    PhysicsSystem_1403cc480* physics;  
    uint32_t info;                     
};

struct LambdaState_1403cc480 {
    uint8_t* result;                   
    void* arena;                       
    TaggedData_1403cc480* expected;    
};

static inline int compareNames_1403cc480(const char* left, const char* right)
{
    if (left != 0)
    {
        if (right == 0)
            return 1;
        return FUN_141654840(left, right);
    }
    return right != 0 ? -1 : 0;
}


// src: PC_PDB_2019 0x1403cc480
int FUN_1403cc480(LambdaState_1403cc480* self, CollisionObject_1403cc480* apColObj)
{
    CollisionObject_1403cc480** slot = FUN_1403dd370(self->arena);
    if (slot != 0)
        *slot = apColObj;

    InfoResult_1403cc480* info = FUN_141d83fb0(apColObj->physics, apColObj->info);

    int accepted;
    if (*self->result)
    {
        FilterInfo_1403cc480 filter;
        if ((FUN_141d80640(apColObj, &filter)->flags & 0x7f) == 1)
        {
            if (!FUN_141d80870(apColObj))
            {
                if (FUN_141d84070(apColObj->physics) == 0)
                {
                    TaggedData_1403cc480* actual = FUN_141d83ff0(apColObj->physics, info->index);
                    TaggedData_1403cc480* expected = self->expected;
                    const char* left = (const char*)((uintptr_t)expected->name & ~(uintptr_t)1);
                    const char* right = (const char*)((uintptr_t)actual->name & ~(uintptr_t)1);
                    if (compareNames_1403cc480(left, right) == 0)
                    {
                        if (FUN_141655100(&expected->unk08, &actual->unk08, 64) == 0)
                        {
                            Shape_1403cc480* shape = FUN_141d7f810(apColObj);
                            if (FUN_141d8c7c0(shape))
                            {
                                accepted = 1;
                                goto done_1403cc480;
                            }
                        }
                    }
                }
            }
        }
    }
    accepted = 0;
done_1403cc480:
    *self->result = accepted;
    return 0;
}
}   // namespace f4m_1403cc480

// @f4 0x1403cc930
namespace f4m_1403cc930 {
// src: PC_PDB_2019 0x1403cc930

class BSFadeNode;

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual BSFadeNode* IsFadeNode();

    bool GetFlagBit(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }

    char pUnknown008[0x108 - 0x8];
    unsigned __int64 uiFlags;
};

namespace BSPreCulledObjects {
void UpdateIDto3DMap(unsigned int auiID, NiAVObject* apObject);
}

namespace BSVisit {
enum BSVisitControl {
    kStop = 0,
    kContinue = 1,
};
}

// The lambda in TESObjectCELL.cpp that gives each pre-culled fade node of a cell an ID: 0xFD000000, the cell's
// grid X and Y (mod 32) and a running counter.
struct FUN_1403cc930_Lambda {
    BSVisit::BSVisitControl FUN_1403cc930(NiAVObject*& arNode) const;

    const int* piCellX;
    const int* piCellY;
    unsigned int* puiCounter;
};

BSVisit::BSVisitControl FUN_1403cc930_Lambda::FUN_1403cc930(NiAVObject*& arNode) const
{
    if (arNode->GetFlagBit(14) && arNode->IsFadeNode()) {
        const unsigned int uiCounter = *puiCounter;
        const unsigned int uiBase = (uiCounter & 0x3FFF) | 0xFD000000;
        int iX = *piCellX % 32;
        int iY = *piCellY % 32;
        if (iX < 0) iX += 32;
        if (iY < 0) iY += 32;
        *puiCounter = uiCounter + 1;
        BSPreCulledObjects::UpdateIDto3DMap((((iX << 5) | iY) << 14) | uiBase, arNode);
    }
    return BSVisit::kContinue;
}
}   // namespace f4m_1403cc930

// @f4 0x1403cca00
namespace f4m_1403cca00 {
class NiAVObject;
class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

struct NiMatrix3 { float m_entry[3][4]; }; // Three rows of four floats.
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

class NiRTTI;
class NiSwitchNode;
class BSFadeNode;

// Slot names follow which classes override them in the vtables
// (NiNode: IsNode, NiSwitchNode: IsSwitchNode, BSFadeNode: IsFadeNode at 0x30).
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual const NiNode* IsNode() const;
    virtual NiNode* IsNode();
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
};

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
};

namespace BSPreCulledObjects
{
    void UpdateIDto3DMap(unsigned int, NiAVObject*);
}

// Capture names inferred from the cell coordinates and object index.
struct lambda_51433d86e0ddbec6246f4d88a4553331
{
    int& cellX;
    int& cellY;
    unsigned int& index;
    int operator()(NiAVObject* const& arNode) const;
};

// src: PC_PDB_2019 0x1403cca00
int lambda_51433d86e0ddbec6246f4d88a4553331::operator()(NiAVObject* const& arNode) const
{
    if (static_cast<bool>((arNode->m_uFlags >> 14) & 1) && arNode->IsFadeNode()) {
        unsigned int id = (index & 0x3fff) | 0xfd000000;
        int x = cellX % 32;
        int y = cellY % 32;
        if (x < 0) x += 32;
        if (y < 0) y += 32;
        id |= ((x << 5) | y) << 14;
        ++index;
        BSPreCulledObjects::UpdateIDto3DMap(id, 0);
    }
    return 1;
}
}   // namespace f4m_1403cca00

// @f4 0x1403ccab0
namespace f4m_1403ccab0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403ccab0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403ccab0

// @f4 0x1403ccb30
namespace f4m_1403ccb30 {
extern void* DAT_1458d08a8;

void FUN_1400f2bb0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403ccb30(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_1400f2bb0(static_cast<char*>(DAT_1458d08a8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403ccb30

// @f4 0x1403ccbb0
namespace f4m_1403ccbb0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403ccbb0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403ccbb0

// @f4 0x1403ccc30
namespace f4m_1403ccc30 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403ccc30(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403ccc30

// @f4 0x1403ccd00
namespace f4m_1403ccd00 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1403ccd00(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1403ccd00

// @f4 0x1403ccd20
namespace f4m_1403ccd20 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1403ccd20(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1403ccd20

// @f4 0x1403ccd70
namespace f4m_1403ccd70 {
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

extern Dispatcher* DAT_1458d08a8;

void FUN_1400ee8d0(DispatchSink* sink, Record* record);

bool FUN_1403ccd70(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a8;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400ee8d0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403ccd70

// @f4 0x1403ccdc0
namespace f4m_1403ccdc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void FUN_1400ee8d0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1403ccdc0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee8d0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1403ccdc0

// @f4 0x1403cce60
namespace f4m_1403cce60 {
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

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1403cce60(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403cce60

// @f4 0x1403cceb0
namespace f4m_1403cceb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1403cceb0(ManagedObject* const& object)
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
}   // namespace f4m_1403cceb0

// @f4 0x1403ccf30
namespace f4m_1403ccf30 {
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

bool FUN_1403ccf30(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403ccf30

// @f4 0x1403ccf80
namespace f4m_1403ccf80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1403ccf80(ManagedObject* const& object)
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
}   // namespace f4m_1403ccf80

// @f4 0x1403ccff0
namespace f4m_1403ccff0 {
void* FUN_14012ad40();
void FUN_1401b8c10(void*, void*);

uint32_t FUN_1403ccff0(void*, void* object)
{
    FUN_1401b8c10(FUN_14012ad40(), object);
    return 1;
}
}   // namespace f4m_1403ccff0
