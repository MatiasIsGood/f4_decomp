// src/f4staging/f4blk_1405c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>

// @f4 0x1405c3020
namespace f4m_1405c3020 {
// src: PC_PDB_2019 0x1405c3020

struct TreeNode_1405c3020 {
    uint64_t key[6];                  
    TreeNode_1405c3020* child[7];     
    uint32_t count;                   
};

struct Holder_1405c3020 {
    uint64_t unk00;                   
    uint64_t unk08;                   
    TreeNode_1405c3020* root;         
};

struct NPC_1405c3020 {
};

struct Context_1405c3020 {
    void** root;                      
    uint32_t* valuePtr;               
    uint64_t unk10;                   
    Holder_1405c3020* holder18;       
    NPC_1405c3020* npc20;             
};

struct LookupResult_1405c3020 {
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint32_t unk18;                   
    uint32_t field1c;                 
};

LookupResult_1405c3020* FUN_140606590(void* root, uint32_t id, uint32_t type, bool* out);
uint64_t FUN_140604e20(void* root, uint32_t value, uint32_t subType);
void* FUN_140604490(void* root, uint32_t id);
void* FUN_140604e80(void* root, uint32_t sex, uint32_t id);
void FUN_1405d3030(Holder_1405c3020* holder, uint64_t* keyA, uint64_t* keyB);
extern "C" unsigned int FUN_1405a2560(void* npc);


int FUN_1405c3020(Context_1405c3020* self, uint32_t id, uint32_t type, bool* out)
{
    LookupResult_1405c3020* lookup = FUN_140606590(*self->root, id, type, out);
    if (lookup != nullptr)
    {
        LookupResult_1405c3020* found = lookup;
        uint32_t field = found->field1c;
        uint64_t key = FUN_140604e20(*self->root, *self->valuePtr, field);
        if (key == 0)
        {
            *out = true;
            return 1;
        }

        Holder_1405c3020* holder = self->holder18;
        TreeNode_1405c3020* node = holder->root;
        if (node != nullptr)
        {
            do
            {
                uint32_t count = node->count;
                uint32_t low = 0;
                uint32_t high = count;
                if (count > 0)
                {
                    while (low < high)
                    {
                        uint32_t mid = (low + high) >> 1;
                        if (key <= node->key[mid])
                            high = mid;
                        else
                            low = mid + 1;
                    }
                    if (high < count && node->key[high] == key)
                    {
                        *out = true;
                        return 1;
                    }
                }
                node = node->child[high];
            } while (node != nullptr);
        }
        FUN_1405d3030(holder, &key, &key);
    }
    else
    {
        if (FUN_140604490(*self->root, id) != nullptr)
        {
            uint32_t sex = FUN_1405a2560(self->npc20);
            if (FUN_140604e80(*self->root, sex, id) != nullptr)
                return 1;
            *out = true;
            return 1;
        }
        *out = true;
    }
    return 1;
}
}   // namespace f4m_1405c3020

// @f4 0x1405c3160
namespace f4m_1405c3160 {
struct Inner_1405c3160;

void* FUN_140604490(Inner_1405c3160* inner, uint32_t key);
void* FUN_140606590(Inner_1405c3160* inner, uint32_t key);

struct Outer_1405c3160
{
    Inner_1405c3160* inner;
};

int FUN_1405c3160(Outer_1405c3160** self, uint32_t key, void* unused, uint8_t* out)
{
    if (!FUN_140604490((*self)->inner, key))
    {
        if (!FUN_140606590((*self)->inner, key))
            *out = 1;
    }
    return 1;
}
}   // namespace f4m_1405c3160

// @f4 0x1405c31e0
namespace f4m_1405c31e0 {
extern "C" void* FUN_140148890(void* self, uint32_t index);
extern "C" void FUN_140148800(void* self, uint32_t index);

struct Cls_1405c31e0 {
    void* unk00;
};

struct Cls_1405c31e0_rdx {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

struct Cls_1405c31e0_rdi {
    void* vtable;
};

extern "C" uint32_t FUN_1405c31e0(Cls_1405c31e0* self, Cls_1405c31e0_rdx* arg)
{
    uint32_t ebx = 0;
    Cls_1405c31e0_rdx* rdx = arg;
    if (rdx == nullptr || rdx->unk1a != 0x2d) {
        rdx = nullptr;
    }
    Cls_1405c31e0_rdi* rdi = reinterpret_cast<Cls_1405c31e0_rdi*>(reinterpret_cast<uint8_t*>(rdx) + 0x68);
    while (ebx < 0xd) {
        void* rax = FUN_140148890(rdi, ebx);
        if (rax == self->unk00) {
            FUN_140148800(rdi, 0);
            void** vtbl = *reinterpret_cast<void***>(rdi);
            reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[7])(rdi, 0);
            break;
        }
        ++ebx;
    }
    return 1;
}
}   // namespace f4m_1405c31e0

// @f4 0x1405c3260
#pragma push_macro("VPAD")
#pragma push_macro("VPAD10")
namespace f4m_1405c3260 {
#define VPAD(n) virtual void VirtualPad##n();
#define VPAD10(t) VPAD(t##0) VPAD(t##1) VPAD(t##2) VPAD(t##3) VPAD(t##4) VPAD(t##5) VPAD(t##6) VPAD(t##7) VPAD(t##8) VPAD(t##9)

class BSGeometry;
class NiExtraData;
class BGSBodyPartData;

// Stand-ins at the PDB offsets; virtual slots from the listing.
class BSGeometrySegmentData {
public:
    unsigned int GetNumPrimitives(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;
    char m_object[0x38];
    unsigned int uiSegToZeroMap;   // 0x38
};
class NiObjectNET {
public:
    virtual ~NiObjectNET();
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;
};
class NiAVObject : public NiObjectNET {
public:
    VPAD(1) VPAD(2) VPAD(3) VPAD(4) VPAD(5) VPAD(6) VPAD(7)
    virtual BSGeometry* IsGeometry();   // slot 8 (+0x40)
    unsigned int m_uiRefCount;
    BSFixedString m_name;      // 0x10
    char m_objectNET[0x28 - 0x18];
    NiAVObject* m_pkParent;    // 0x28
};
class BSGeometry : public NiAVObject {
public:
    VPAD(9) VPAD10(1) VPAD10(2) VPAD10(3) VPAD10(4) VPAD(50) VPAD(51) VPAD(52) VPAD(53) VPAD(54) VPAD(55) VPAD(56) VPAD(57) VPAD(58)
    virtual BSGeometrySegmentData* GetSegmentData();   // slot 59 (+0x1d8); the facts do not name it
};
class NiExtraData {
public:
    char m_extraData[0x20];
    NiAVObject* pNode;   // 0x20: the node the segment data belongs to (the facts do not name the class)
};
class BGSBodyPart {
public:
    BSFixedString NodeName;   // 0x0
    char partHead[0x80 + 0xa0 - 0x8];
    unsigned char cGeometrySegmentIndex;   // 0x120: Data.cGeometrySegmentIndex
};
class BGSBodyPartData {
public:
    char formHead[0x58];
    BGSBodyPart* pPartArray[26];   // 0x58
};
class TESRace {
public:
    BGSBodyPartData* GetBodyPartData() const;
};
extern BSFixedString DAT_146542bd8;

namespace BSVisit {
enum BSVisitControl { kContinue = 1 };
}

// The nested lambda's captures (the race by reference, isegment by reference); its body is the out-of-line
// CheckUpSceneGraph<lambda_9a560339...> instance, called by address.
struct SegmentFinder {
    TESRace* const* ppRace;
    int* pisegment;
};
extern const NiAVObject* FUN_1405c4710(const NiAVObject* apObject, const SegmentFinder& arFunctor);

// The lambda's captures: the race by reference.
struct SegmentVisitor {
    TESRace* const* ppRace;
};

// External functions (bound by address via FUN_ names)
extern unsigned int FUN_141b9d7a0(BSGeometrySegmentData const* self, unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex);
extern NiExtraData* FUN_141b97a10(NiObjectNET const* self, const BSFixedString& kKey);
extern BGSBodyPartData* FUN_140602970(TESRace const* self);

// src: PC_PDB_2019 0x1405c3260 (<lambda_20415c28efd257cda1f07110c9b9b5d8>::operator(), written as a plain function)
BSVisit::BSVisitControl FUN_1405c3260(const SegmentVisitor* self, NiAVObject* apChild)
{
    if (apChild) {
        BSGeometry* pGeometry = apChild->IsGeometry();
        if (pGeometry) {
            BSGeometrySegmentData* pSegmentData = pGeometry->GetSegmentData();
            if (pSegmentData && FUN_141b9d7a0(pSegmentData, 0, 0xff)) {
                NiExtraData* pExtra = FUN_141b97a10(pGeometry, DAT_146542bd8);
                if (pExtra) {
                    int isegment = -1;
                    SegmentFinder finder = { self->ppRace, &isegment };
                    NiAVObject* pNode = pExtra->pNode;
                    if (pNode) {
                        bool isBodyPartRoot = true;
                        BGSBodyPartData* pBodyPartData = FUN_140602970(*self->ppRace);
                        bool bContinue = isBodyPartRoot;
                        for (unsigned int i = 0; i < 26 && bContinue; ++i) {
                            if (pBodyPartData->pPartArray[i]) {
                                isBodyPartRoot = pBodyPartData->pPartArray[i]->NodeName.pData != pNode->m_name.pData;
                                if (!isBodyPartRoot)
                                    isegment = pBodyPartData->pPartArray[i]->cGeometrySegmentIndex;
                                bContinue = isBodyPartRoot;
                            }
                        }
                        if (isBodyPartRoot)
                            FUN_1405c4710(pNode->m_pkParent, finder);
                        if (isegment >= 0)
                            pSegmentData->uiSegToZeroMap = isegment > 0 ? isegment : 0;
                    }
                }
            }
        }
    }
    return BSVisit::kContinue;
}
}   // namespace f4m_1405c3260
#pragma pop_macro("VPAD")
#pragma pop_macro("VPAD10")

// @f4 0x1405c33f0
namespace f4m_1405c33f0 {
// src: PDB 1.10.155 (BGSHeadPart::GetHeadPartForRace)
class BGSBodyPartData;

class TESRace {
public:
    BGSBodyPartData* GetBodyPartData() const;
};

struct BGSBodyPart {
    uint64_t name;
    uint8_t pad[0x118];
    uint8_t type;
};

class BGSBodyPartData {
public:
    uint8_t pad[0x58];
    BGSBodyPart* parts[0x1a];

    template <class Func>
    void ForEachPart(Func fn) const {
        bool cont = true;
        for (uint32_t i = 0; i < 0x1a && cont; ++i) {
            if (parts[i] != nullptr)
                cont = fn(parts[i]);
        }
    }
};

struct HeadPartContext {
    uint64_t pad0;
    uint64_t pad1;
    uint64_t name;
};

struct BodyPartOwner {
    TESRace** race;
    uint32_t* valueOut;
};

bool FUN_1405c33f0(BodyPartOwner* owner, HeadPartContext* context) {
    bool result = true;
    uint32_t* valueOut = owner->valueOut;
    BGSBodyPartData* list = owner->race[0]->GetBodyPartData();
    list->ForEachPart([&](BGSBodyPart* data) -> bool {
        result = data->name != context->name;
        if (!result)
            *valueOut = data->type;
        return result;
    });
    return result;
}
}   // namespace f4m_1405c33f0

// @f4 0x1405c34e0
namespace f4m_1405c34e0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1405c34e0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1405c34e0

// @f4 0x1405c3560
namespace f4m_1405c3560 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405c3560(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405c3560

// @f4 0x1405c35e0
namespace f4m_1405c35e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d08a0;
void FUN_1400f2d90(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405c35e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_1400f2d90(&DAT_1458d08a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405c35e0

// @f4 0x1405c3660
namespace f4m_1405c3660 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405c3660(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405c3660

// @f4 0x1405c36e0
namespace f4m_1405c36e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d0800;
void FUN_14010d0b0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405c36e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14010d0b0(&DAT_1458d0800->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405c36e0

// @f4 0x1405c3760
namespace f4m_1405c3760 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void FUN_14010ced0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405c3760(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14010ced0(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405c3760

// @f4 0x1405c37f0
namespace f4m_1405c37f0 {
struct ContainerSlot_1405c37f0 {
    void* value;                        
};

struct HandlerContainer_1405c37f0 {
    ContainerSlot_1405c37f0* first;     
    ContainerSlot_1405c37f0* second;    
};

struct StatusObject_1405c37f0 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    uint64_t unk18;    
    uint64_t unk20;    
    uint64_t unk28;    
    uint64_t unk30;    
    uint64_t unk38;    
    uint64_t unk40;    
    uint64_t unk48;    
    uint64_t unk50;    
    uint64_t unk58;    
    uint64_t unk60;    
    uint64_t unk68;    
    uint64_t unk70;    
    uint64_t unk78;    
    uint64_t unk80;    
    uint64_t unk88;    
    uint64_t unk90;    
    uint64_t unk98;    
    uint64_t unkA0;    
    uint64_t unkA8;    
    uint64_t unkB0;    
    uint64_t unkB8;    
    uint16_t unkC0;    
    uint8_t unkC2;     
};

struct IndexObject_1405c37f0 {
    uint64_t unk00;    
    uint32_t index;    
    uint32_t unk0c;    
};

typedef void (*HandlerFunc_1405c37f0)(void* first, IndexObject_1405c37f0* context, void* second);
typedef void (*HandlerCallFunc_1405c37f0)(void* first, IndexObject_1405c37f0* context, void* second, void* extra);

extern HandlerFunc_1405c37f0 DAT_143715700[];

int FUN_1405c37f0(HandlerContainer_1405c37f0* container, StatusObject_1405c37f0* status, IndexObject_1405c37f0* context, void* extra)
{
    if (status != 0) {
        uint8_t flag = status->unkC2;
        if (flag != 0 && flag != 0x2d)
            return 1;
    }

    uint32_t index = context->index & 0x7ff;
    if (index >= 6)
        return 1;

    HandlerFunc_1405c37f0 handler = DAT_143715700[(uint64_t)index * 6];
    if (handler == 0)
        return 1;

    ((HandlerCallFunc_1405c37f0)handler)(container->first->value, context, container->second->value, extra);
    return 1;
}
}   // namespace f4m_1405c37f0

// @f4 0x1405c3880
namespace f4m_1405c3880 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1405c3880(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1405c3880

// @f4 0x1405c38a0
namespace f4m_1405c38a0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1405c38a0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405c38a0

// @f4 0x1405c38f0
namespace f4m_1405c38f0 {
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

bool FUN_1405c38f0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405c38f0

// @f4 0x1405c3940
namespace f4m_1405c3940 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1405c3940(ManagedObject* const& object)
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
}   // namespace f4m_1405c3940

// @f4 0x1405c39e0
namespace f4m_1405c39e0 {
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

extern Dispatcher* DAT_1458d08a0;

void FUN_1400ee940(DispatchSink* sink, Record* record);

bool FUN_1405c39e0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400ee940(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405c39e0

// @f4 0x1405c3a30
namespace f4m_1405c3a30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void FUN_1400ee940(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1405c3a30(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee940(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1405c3a30

// @f4 0x1405c3af0
namespace f4m_1405c3af0 {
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

bool FUN_1405c3af0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405c3af0

// @f4 0x1405c3b40
namespace f4m_1405c3b40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1405c3b40(ManagedObject* const& object)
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
}   // namespace f4m_1405c3b40

// @f4 0x1405c3ba0
namespace f4m_1405c3ba0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1405c3ba0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1405c3ba0

// @f4 0x1405c3bc0
namespace f4m_1405c3bc0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1405c3bc0(void* object) {
    FUN_1400ee6d0(DAT_1458d0800, object);
    return true;
}
}   // namespace f4m_1405c3bc0

// @f4 0x1405c3bf0
namespace f4m_1405c3bf0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_1405c3bf0(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1405c3bf0

// @f4 0x1405c3c10
namespace f4m_1405c3c10 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1405c3c10(void* object) {
    FUN_140109b50(DAT_1458cf070, object);
    return true;
}
}   // namespace f4m_1405c3c10

// @f4 0x1405c3cb0
namespace f4m_1405c3cb0 {
class TESForm;
class FormEntryArray;

struct FormEntry1405c3cb0 {
    TESForm* form;
};

struct FormTypeCollector1405c3cb0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1405c3cb0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1405c3cb0(FormTypeCollector1405c3cb0* collector, const FormEntry1405c3cb0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1405c3cb0

// @f4 0x1405c3cf0
namespace f4m_1405c3cf0 {
void FUN_1400115b0(void* apArg1);

int FUN_1405c3cf0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1405c3cf0

// @f4 0x1405c3d30
namespace f4m_1405c3d30 {
// src: PC_PDB_2019 0x1405c3d30 (declaration types; members are read and written at byte offsets)

void FUN_140054d90(uint8_t*, uint8_t*, float);

uint32_t FUN_1405c3d30(uint8_t* a0, uint8_t* a1)
{
    uint32_t t0;
    uint64_t t1;
    uint64_t t2;
    if (((uint64_t)a1 != (uint64_t)0)) {
        if ((*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0)) != 0xa)) {
            if ((*(uint32_t*)(a1 + 0x170) == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0)))) {
                if (((uint8_t)((uint8_t)(*(uint32_t*)(a1 + 0x16c) >> (uint8_t)0x1) & (uint8_t)0x1) == (uint8_t)0x0)) {
                    FUN_140054d90((uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x8)) + (uint64_t)0x1a0), a1, 0.0f);
                }
            }
        } else {
            t0 = *(uint32_t*)(a1 + 0x16c);
            if (((uint8_t)((uint8_t)(t0 >> (uint8_t)0x1) & (uint8_t)0x1) == (uint8_t)0x0)) {
                t1 = *(uint64_t*)(a0 + 0x8);
                t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1);
                FUN_140054d90((uint8_t*)(t2 + (uint64_t)0x1a0), a1, 0.0f);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1405c3d30

// @f4 0x1405c3da0
namespace f4m_1405c3da0 {
class ActorValueInfo {
public:
    uint8_t unk000[0x16c];
    uint32_t uiFlags;           // 0x16c
    uint32_t eSkillType;        // 0x170

    bool IsHidden() const { return ((uiFlags >> 1) & 1) != 0; }
};

class BGSPropertySheet {
public:
    void SetPropertyValue(const ActorValueInfo& arInfo, float afValue);
};

struct NPCSkillData {
    uint8_t unk00[0x12];
    uint8_t ucSkillValues[1];   // 0x12
};

class TESNPC {
public:
    uint8_t unk000[0x1a0];
    BGSPropertySheet PropertySheet; // 0x1a0
};

// The values the skill loader walks through.
struct SkillLoadState {
    TESNPC* pNPC;               // 0x00
    NPCSkillData* pData;        // 0x08
    uint32_t* pIndex;           // 0x10
};

enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};

// Closure of the per-actor-value lambda in the NPC skill loader.
struct LoadSkillFunctor {
    const uint32_t* pSkillType;     // 0x00
    SkillLoadState* pState;         // 0x08

    ForEachResult FUN_1405c3da0(ActorValueInfo* apForm);
};

// Sets one skill value from the loaded data for each matching actor value.
ForEachResult LoadSkillFunctor::FUN_1405c3da0(ActorValueInfo* apForm)
{
    if (apForm) {
        uint32_t skillType = *pSkillType;
        if ((skillType == 10 || apForm->eSkillType == skillType) && !apForm->IsHidden()) {
            SkillLoadState* state = pState;
            float value = state->pData->ucSkillValues[(*state->pIndex)++];
            state->pNPC->PropertySheet.SetPropertyValue(*apForm, value);
        }
    }
    return FOR_EACH_CONTINUE;
}
}   // namespace f4m_1405c3da0

// @f4 0x1405c3e20
namespace f4m_1405c3e20 {
extern "C" bool FUN_1401a6c20(void*, int);
extern "C" int FUN_1405c2980(void*, void*);
int FUN_1405c3e20(void** self, void* arg2) {
    if (FUN_1401a6c20(arg2, 0)) {
        return FUN_1405c2980(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_1405c3e20

// @f4 0x1405c3ea0
namespace f4m_1405c3ea0 {
// src: reasoned. A lambda body from TESNPC.cpp, written as a plain function over its by-reference captures:
// for each entry it notes which of the two entry kinds it has seen, and for entries of the wanted kind
// (3 = any) it runs the handler registered for the entry's type, unless the form is of the wrong kind.

class TESForm;

// One entry: the low 11 bits of the packed word are its type, the next two bits its kind.
struct PackedEntry
{
    enum
    {
        kTypeMask = 0x7FF,
        kKindShift = 11,
        kKindMask = 3,
        kKindAny = 3
    };

    unsigned int GetType() const { return uiPacked & kTypeMask; }
    unsigned int GetKind() const { return (uiPacked >> kKindShift) & kKindMask; }

    void* pData;            // 00
    unsigned int uiPacked;  // 08
};

// The handler table, one 0x30-byte record per entry type.
typedef void (*EntryHandler)(void* apTarget, PackedEntry* apEntry, void* apSource, bool abFlag);
struct EntryHandlerRecord
{
    EntryHandler pHandler;  // 00
    void* pUnused[5];
};
extern EntryHandlerRecord DAT_143715700[6];

// The form whose kind byte (+0xc2) filters the handlers.
class TESForm
{
public:
    char unk00[0xc2];
    unsigned char ucKind;   // c2
};

// The captures of the enclosing lambda that this one reaches through.
struct OuterCaptures
{
    void** ppTarget;    // 00
    void** ppSource;    // 08
};

struct Captures
{
    unsigned int* puiWantedKind;    // 00
    bool* pbSawKind1;               // 08
    bool* pbSawKind2;               // 10
    OuterCaptures* pOuter;          // 18
    TESForm** ppForm;               // 20
    bool* pbFlag;                   // 28
};

int FUN_1405c3ea0(Captures* apCaptures, PackedEntry* apEntry)
{
    if (*apCaptures->puiWantedKind != PackedEntry::kKindAny)
    {
        unsigned int uiKind = apEntry->GetKind();
        if (uiKind == 1)
            *apCaptures->pbSawKind1 = true;
        else if (uiKind == 2)
            *apCaptures->pbSawKind2 = true;
    }

    unsigned int uiWanted = *apCaptures->puiWantedKind;
    if (uiWanted == PackedEntry::kKindAny || apEntry->GetKind() == uiWanted)
    {
        bool bFlag = *apCaptures->pbFlag;
        TESForm* pForm = *apCaptures->ppForm;
        OuterCaptures* pOuter = apCaptures->pOuter;
        if (!pForm || !pForm->ucKind || pForm->ucKind == 0x2d)
        {
            unsigned int uiType = apEntry->GetType();
            if (uiType < 6)
            {
                EntryHandler pHandler = DAT_143715700[uiType].pHandler;
                if (pHandler)
                    pHandler(*pOuter->ppTarget, apEntry, *pOuter->ppSource, bFlag);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1405c3ea0
