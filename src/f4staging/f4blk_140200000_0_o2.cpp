// src/f4staging/f4blk_140200000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140200030
namespace f4m_140200030 {
// addr: 0x140200030
// src: reasoned

extern void* DAT_1458d5470;
extern void* DAT_1458d5478;
extern void* DAT_1458d5480;

struct Object_140200030
{
    uint8_t unk00[0x10];
    void*   type;
};

bool FUN_140200030(Object_140200030* const* object, int kind)
{
    void* type = (*object)->type;
    int k = 0;
    if (type == DAT_1458d5478)
    {
        k = 1;
    }
    else
    {
        k = (type == DAT_1458d5480) ? 2 : 0;
    }
    if (k || type == DAT_1458d5470)
    {
        if (k == kind)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140200030

// @f4 0x140200080
namespace f4m_140200080 {
// src: PC_PDB_2019 0x140200080

struct BSFixedString_200080 { const char* data; };
struct NiTransform_200080 { float rot[12]; float trans[3]; float scale; };

class TESObjectREFR
{
public:
    void** vtbl;
    unsigned char pad[0xc8];
    unsigned int fD0, fD4, fD8;
};

extern BSFixedString_200080 DAT_146542bc0;
extern unsigned int DAT_1458e0b38;
extern BSFixedString_200080 DAT_1458e0b30;
extern unsigned char DAT_142b602b0[];
extern float DAT_142c48d60;

void FUN_140408850(TESObjectREFR* obj, NiTransform_200080* out);
void* FUN_141b97a10(void* obj, const BSFixedString_200080* name);
void FUN_141b41d40(BSFixedString_200080* str, const char* text);
void FUN_142936bcc(void* fn);
void FUN_140222130(void* target, void** args);

void FUN_140200080(TESObjectREFR* obj, unsigned int linkType, unsigned int* out)
{
    out[0] = obj->fD0;
    out[1] = obj->fD4;
    out[2] = obj->fD8;

    TESObjectREFR* parent = ((TESObjectREFR* (*)())obj->vtbl[0x8c])();
    if (parent == 0)
        return;

    NiTransform_200080 transform;
    transform.scale = 1.0f;
    FUN_140408850(obj, &transform);

    void* holder;
    void** args[5];
    args[0] = (void**)&linkType;
    args[1] = (void**)&parent;
    args[2] = (void**)obj;
    args[3] = (void**)out;
    args[4] = (void**)&transform;

    (&holder)[0] = 0;
    TESObjectREFR* parent2 = ((TESObjectREFR* (*)(TESObjectREFR*))obj->vtbl[0x8c])(obj);
    if (parent2 == 0)
        return;

    void* extra = FUN_141b97a10(parent2, &DAT_146542bc0);
    if (extra == 0)
        return;

    if ((DAT_1458e0b38 & 1) == 0) {
        DAT_1458e0b38 |= 1;
        FUN_141b41d40(&DAT_1458e0b30, "WorkshopConnectPoints");
        FUN_142936bcc(DAT_142b602b0);
    }

    void** indirect[2];
    indirect[0] = &holder;
    indirect[1] = (void**)args;
    FUN_140222130((void*)((unsigned char*)extra + 0x18), (void**)indirect);
}
}   // namespace f4m_140200080

// @f4 0x1402009a0
namespace f4m_1402009a0 {
struct ReferenceCounter
{
    virtual void Destroy();
    virtual void ReleaseObject();

    long countAndFlags;
};

struct LinkedReferenceList;
struct WorldReference
{
    void* dispatch;
    uint64_t formFlags;
    uint64_t formId;
    uint64_t formState;
    ReferenceCounter counter;
    unsigned char referenceData[0xd0];
    LinkedReferenceList* linkedReferences;
};

struct ReferenceHandle
{
    uint32_t value;
};

struct ReferencePointer
{
    WorldReference* reference;

    ReferencePointer() : reference(0) {}

    static void Release(WorldReference* object)
    {

        if (object)
        {
            ReferenceCounter* counter = &object->counter;
            if (!(_InterlockedDecrement(&counter->countAndFlags) & 0x3ff))
            {
                counter->ReleaseObject();
            }
        }
    }
};

struct LinkedReferenceQuery
{
    const ReferenceHandle* source;
    const ReferenceHandle* target;
    uint32_t* matches;
    uint32_t* visited;
    bool* found;
};

bool FUN_14000ab60(const ReferenceHandle* handle, ReferencePointer* resolved);
void FUN_1402276a0(LinkedReferenceList* list, const LinkedReferenceQuery* query);

bool FUN_1402009a0(const ReferenceHandle& source, const ReferenceHandle& target, uint32_t requiredMatches)
{
    uint32_t matches = 0;
    uint32_t visited = 0;
    bool found = false;
    ReferenceHandle targetHandle = target;
    ReferenceHandle sourceHandle = source;
    ReferencePointer reference;
    FUN_14000ab60(&sourceHandle, &reference);
    WorldReference* object = reference.reference;
    if (object)
    {
        LinkedReferenceList* list = object->linkedReferences;
        LinkedReferenceQuery query = { &sourceHandle, &targetHandle, &matches, &visited, &found };
        FUN_1402276a0(list, &query);
    }
    const bool hasMatch = found;
    ReferencePointer::Release(object);
    if (hasMatch && (!requiredMatches || matches == requiredMatches))
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1402009a0

// @f4 0x140200a90
namespace f4m_140200a90 {
extern "C" uint32_t DAT_1438cce04;
extern "C" void FUN_140227a60(void* self, void* args);

extern "C" void FUN_140200a90(void* self, uint32_t* out1, uint32_t* out2, uint32_t* out3, uint64_t arg5)
{
    uint32_t value = DAT_1438cce04;
    uint64_t args[4];
    args[0] = reinterpret_cast<uint64_t>(out1);
    args[1] = reinterpret_cast<uint64_t>(out2);
    *out3 = value;
    args[2] = reinterpret_cast<uint64_t>(out3);
    *out1 = DAT_1438cce04;
    args[3] = arg5;
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x100);
    FUN_140227a60(target, args);
}
}   // namespace f4m_140200a90

// @f4 0x140200e50
namespace f4m_140200e50 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
typedef void (*StoredCallback3)(uint64_t, uint64_t);
typedef void (*StoredCallback4)(uint64_t, uint64_t);
typedef void (*StoredCallback5)(uint64_t, uint64_t);
extern uint64_t DAT_1458dff40;
void FUN_14008e4e0(uint64_t, uint64_t, uint32_t);
uint64_t FUN_14008dc80(uint64_t, uint64_t, uint8_t);

void FUN_140200e50(int64_t *argument1,uint32_t argument2,int64_t *argument3,uint32_t argument4,
                  int64_t *argument5)

{
  int64_t *value1;
  
  FUN_14008e4e0((uint64_t)(argument1[0x20]),(uint64_t)(argument5),(uint32_t)(argument2));
  (*reinterpret_cast<const StoredCallback1*>((*argument1 + 0x68)))((uint64_t)(argument1), (uint64_t)(0x200));
  FUN_14008e4e0((uint64_t)(argument3[0x20]),(uint64_t)(argument5),(uint32_t)(argument4));
  (*reinterpret_cast<const StoredCallback2*>((*argument3 + 0x68)))((uint64_t)(argument3), (uint64_t)(0x200));
  FUN_14008e4e0((uint64_t)(argument5[0x20]),(uint64_t)(argument1),(uint32_t)(argument2));
  (*reinterpret_cast<const StoredCallback3*>((*argument5 + 0x68)))((uint64_t)(argument5), (uint64_t)(0x200));
  FUN_14008e4e0((uint64_t)(argument5[0x20]),(uint64_t)(argument3),(uint32_t)(argument4));
  (*reinterpret_cast<const StoredCallback4*>((*argument5 + 0x68)))((uint64_t)(argument5), (uint64_t)(0x200));
  value1 = (int64_t *)FUN_14008dc80((uint64_t)(argument1[0x20]),(uint64_t)(DAT_1458dff40),(uint8_t)(1));
  if (value1 != (int64_t *)0x0) {
    (*reinterpret_cast<const StoredCallback5*>((*value1 + 0x68)))((uint64_t)(value1), (uint64_t)(0x200));
  }
  return;
}
}   // namespace f4m_140200e50

// @f4 0x140200f50
namespace f4m_140200f50 {
struct InventoryOwner;
struct ExtraDataList;
struct InventoryEntry;
struct Reference;
struct SpinLock;

void FUN_140227770(InventoryOwner* owner, Reference* const* reference);
void FUN_141b109b0(SpinLock* lock);
void FUN_141b10c00(SpinLock* lock);
void FUN_1400804c0(ExtraDataList* list, uint8_t type);
Reference* FUN_14008dc80(InventoryOwner* owner, InventoryEntry* entry, bool create);
extern InventoryEntry* DAT_1458dff40;

struct ExtraDataList
{
    void* head;
    void* presence;
    void* allocator;
};

struct SpinLock
{
    uint32_t owner;
    uint32_t depth;
};

struct InventoryOwner
{
    void* vtable;
    ExtraDataList extraData;
    SpinLock lock;
};

struct ExtraDataGuard
{
    SpinLock* lock;

    void Enter(SpinLock* target)
    {
        lock = target;
        FUN_141b109b0(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10c00(lock);
    }
};

struct ReferenceChanges
{
    void (*precedingMethods[13])(Reference*);
    void (*MarkChanged)(Reference*, uint32_t);
};

struct Reference
{
    ReferenceChanges* methods;
    uint8_t referenceData[0xf8];
    InventoryOwner* inventory;
};

void FUN_140200f50(Reference* reference)
{
    Reference* trackedReference = reference;
    FUN_140227770(reference->inventory, &trackedReference);

    InventoryOwner* inventory = reference->inventory;
    ExtraDataGuard guard;
    guard.Enter(&inventory->lock);
    FUN_1400804c0(&inventory->extraData, 0xd0);
    guard.Leave();

    reference->methods->MarkChanged(reference, 0x200);
    Reference* related = FUN_14008dc80(reference->inventory, DAT_1458dff40, true);
    if (related)
        related->methods->MarkChanged(related, 0x200);
}
}   // namespace f4m_140200f50
