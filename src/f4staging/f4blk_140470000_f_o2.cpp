// src/f4staging/f4blk_140470000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x14047f0b0
namespace f4m_14047f0b0 {
extern "C" {
    void* FUN_14008afa0(void* param_rcx);
}

extern "C" bool FUN_14047f0b0(void** param_rcx)
{
    struct TargetContainer {
        uint8_t unk00[0x100];
        void* target;
    };

    TargetContainer* container = (TargetContainer*)param_rcx;
    void* target = container->target;
    void* result = FUN_14008afa0(target);

    return (result != nullptr);
}
}   // namespace f4m_14047f0b0

// @f4 0x14047f0e0
namespace f4m_14047f0e0 {
struct RefCounted;
struct RefCountedVtbl {
    void* f00;
    void (*Release)(__int64 self); // +0x08 (takes the object address as an integer)
};
struct RefCounted {
    RefCountedVtbl* vtbl; // +0x00
    long refCount;        // +0x08 (low 10 bits are the count)
};
struct Node;
struct NodeVtbl {
    void* f00[13];
    int (*SetFlag)(Node* self, int flag); // +0x68
};
struct Node {
    NodeVtbl* vtbl;    // +0x00
    char pad08[0x18];
    RefCounted handle; // +0x20
    char pad30[0xD0];
    __int64 inner;     // +0x100
};

extern unsigned char g_1438cce04[]; // int default handle value
void FUN_14000ac90(int* handleValue, Node** outNode);
void FUN_140086740(__int64 inner, __int64 arg, int flags);
__int64 FUN_14008aee0(__int64 inner);
void FUN_140486670(__int64 source, Node** outNode);

void FUN_14047f0e0(Node* node, __int64 arg)
{
    FUN_140086740(node->inner, arg, 0);
    node->vtbl->SetFlag(node, 64);
    __int64 source = FUN_14008aee0(node->inner);

    Node* linked;
    {   // Q14: address-taken locals live in a block that ends before the final call
        int handleValue = *(int*)g_1438cce04;
        Node* found = 0;
        FUN_14000ac90(&handleValue, &found);
        FUN_140486670(source, &found);
        linked = found;
    }
    if (linked) {
        FUN_140086740(linked->inner, 0, 0);
        linked->vtbl->SetFlag(linked, 64);
        RefCounted* handle = &linked->handle;
        if ((_InterlockedDecrement(&handle->refCount) & 1023) == 0)
            handle->vtbl->Release((__int64)handle); // Q14: tail call through a vtable function pointer; a pointer argument would cost the tail call
    }
}
}   // namespace f4m_14047f0e0

// @f4 0x14047f1a0
namespace f4m_14047f1a0 {
struct RefCounted;
struct RefCountedVtbl {
    void* f00;
    void (*Release)(__int64 self); // +0x08 (takes the object address as an integer)
};
struct RefCounted {
    RefCountedVtbl* vtbl; // +0x00
    long refCount;        // +0x08 (low 10 bits are the count)
};
struct Node;
struct NodeVtbl {
    void* f00[13];
    int (*SetFlag)(Node* self, int flag); // +0x68
};
struct Node {
    NodeVtbl* vtbl;    // +0x00
    char pad08[0x18];
    RefCounted handle; // +0x20
    char pad30[0xD0];
    __int64 inner;     // +0x100
};

extern unsigned char g_1438cce04[]; // int default handle value
void FUN_14000ac90(int* handleValue, Node** outNode);
void FUN_1400869d0(__int64 inner, __int64 arg);
__int64 FUN_14008aee0(__int64 inner);
void FUN_140486670(__int64 source, Node** outNode);

void FUN_14047f1a0(Node* node, __int64 arg)
{
    FUN_1400869d0(node->inner, arg);
    node->vtbl->SetFlag(node, 64);
    __int64 source = FUN_14008aee0(node->inner);

    Node* linked;
    {   // Q14: address-taken locals live in a block that ends before the final call
        int handleValue = *(int*)g_1438cce04;
        Node* found = 0;
        FUN_14000ac90(&handleValue, &found);
        FUN_140486670(source, &found);
        linked = found;
    }
    if (linked) {
        FUN_1400869d0(linked->inner, 0);
        linked->vtbl->SetFlag(linked, 64);
        RefCounted* handle = &linked->handle;
        if ((_InterlockedDecrement(&handle->refCount) & 1023) == 0)
            handle->vtbl->Release((__int64)handle); // Q14: tail call through a vtable function pointer; a pointer argument would cost the tail call
    }
}
}   // namespace f4m_14047f1a0

// @f4 0x14047f320
namespace f4m_14047f320 {
struct FUN_14047f320_Counter {
    virtual void Unknown00();
    virtual void Destroy();
    uint32_t refCount;
};

class FUN_14047f320_Object {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void SetState(int state);

    void FUN_14047f320();
    void Reset();

    char unknown8[0x18];
    FUN_14047f320_Counter counter;
    char unknown30[0xd0];
    void* widget;
};

void FUN_140086740(void* widget, int first, int second);
void FUN_1400869d0(void* widget, int value);
void FUN_140086ab0(void* widget, int value);
void* FUN_14008aee0(void* widget);
void FUN_14000ac90(uint32_t* handle, FUN_14047f320_Object** result);
void FUN_140486670(void* owner, FUN_14047f320_Object** target);

extern uint32_t DAT_1438cce04;

void FUN_14047f320_Object::Reset()
{
    FUN_140086740(widget, 0, 0);
    FUN_1400869d0(widget, 0);
    FUN_140086ab0(widget, -1);
    SetState(0x40);
}

// Resets this object, then resets the object registered under the global handle after handing it the owner.
void FUN_14047f320_Object::FUN_14047f320()
{
    Reset();
    void* owner = FUN_14008aee0(widget);
    uint32_t handle = DAT_1438cce04;
    FUN_14047f320_Object* found = 0;
    FUN_14000ac90(&handle, &found);
    FUN_140486670(owner, &found);
    FUN_14047f320_Object* other = found;
    if (other) {
        other->Reset();
        FUN_14047f320_Counter* held = &other->counter;
        if ((_InterlockedDecrement((long*)&held->refCount) & 0x3ff) == 0) {
            held->Destroy();
        }
    }
}
}   // namespace f4m_14047f320

// @f4 0x14047f420
namespace f4m_14047f420 {
struct ExtraDataList;
struct ReferenceBase;
struct ObjectTemplate;
struct ObjectInstance;
struct InstanceData;

struct ObjectReference
{
    void* vtable;
    uintptr_t referenceData08;
    uintptr_t referenceData10;
    uintptr_t referenceData18;
    uintptr_t referenceData20;
    uintptr_t referenceData28;
    uintptr_t referenceData30;
    uintptr_t referenceData38;
    uintptr_t referenceData40;
    uintptr_t referenceData48;
    uintptr_t referenceData50;
    uintptr_t referenceData58;
    uintptr_t referenceData60;
    uintptr_t referenceData68;
    uintptr_t referenceData70;
    uintptr_t referenceData78;
    uintptr_t referenceData80;
    uintptr_t referenceData88;
    uintptr_t referenceData90;
    uintptr_t referenceData98;
    uintptr_t referenceDataA0;
    uintptr_t referenceDataA8;
    uintptr_t referenceDataB0;
    ReferenceBase* baseObject;
    uintptr_t referenceDataC0;
    uintptr_t referenceDataC8;
    uint64_t instanceKey;
    uintptr_t referenceDataD8;
    uintptr_t referenceDataE0;
    uintptr_t referenceDataE8;
    uintptr_t referenceDataF0;
    uintptr_t referenceDataF8;
    ExtraDataList* extraData;
};

InstanceData* FUN_1400901c0(ExtraDataList* list);
ObjectInstance* FUN_140090360(ExtraDataList* list);
InstanceData* FUN_1403b3400(ReferenceBase* base);
ObjectTemplate* FUN_14040f290(ObjectReference* reference);
ObjectInstance* FUN_140496360(ObjectTemplate* objectTemplate, const uint64_t* key);
InstanceData* FUN_14037f080(ObjectInstance* instance, bool resolve);
InstanceData* FUN_140493450(ObjectTemplate* objectTemplate);

InstanceData* FUN_14047f420(ObjectReference* reference)
{
    InstanceData* data = FUN_1400901c0(reference->extraData);
    if (data)
        return data;

    if (reference->baseObject)
    {
        data = FUN_1403b3400(reference->baseObject);
        if (data)
            return data;
    }

    ObjectTemplate* objectTemplate = FUN_14040f290(reference);
    if (objectTemplate)
    {
        ObjectInstance* instance = FUN_140496360(objectTemplate, &reference->instanceKey);
        if (instance)
        {
            InstanceData* resolved = FUN_14037f080(instance, true);
            if (resolved)
                return resolved;
        }
        return FUN_140493450(objectTemplate);
    }

    ObjectInstance* instance = FUN_140090360(reference->extraData);
    if (instance)
        return FUN_14037f080(instance, true);
    return data;
}
}   // namespace f4m_14047f420

// @f4 0x14047f500
namespace f4m_14047f500 {
extern "C" void* FUN_1403b3400(void* self);
extern "C" void* FUN_14040f290(void* self);
extern "C" void* FUN_140493450(void* self);

extern "C" void* FUN_14047f500(void* self)
{
    void* cell = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xB8);
    if (cell != nullptr) {
        return FUN_1403b3400(cell);
    }
    void* result = FUN_14040f290(self);
    if (result != nullptr) {
        return FUN_140493450(result);
    }
    return nullptr;
}
}   // namespace f4m_14047f500

// @f4 0x14047f540
namespace f4m_14047f540 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0xf8];
	unsigned __int64 u100;
};

void FUN_1400901f0(unsigned __int64);

void FUN_14047f540(Object* apThis)
{
	FUN_1400901f0(apThis->u100);
	apThis->V13(0x20000000);
}
}   // namespace f4m_14047f540

// @f4 0x14047f570
namespace f4m_14047f570 {
class BGSEncounterZone;
class TESWorldSpace;
class Actor;

extern BGSEncounterZone* DAT_1459d6470;
extern Actor* DAT_145aa4388;
extern unsigned short DAT_1459d9630;
extern int DAT_1436eae60;
extern unsigned short DAT_1436eae48;

class Actor
{
public:
    unsigned short GetLevel() const;
};

class BGSEncounterZone
{
public:
    unsigned char ucPad00[0x44];     // 0x00
    unsigned short usLevel;          // 0x44

    unsigned short GetCalcedZoneLevel();
};

class TESWorldSpace
{
public:
    unsigned char ucPad00[0x2C0];    // 0x00
    void* pCellData;                 // 0x2C0

    unsigned int GetDefaultLevelForCell(int iX, int iY) const;
};

class TESObjectREFR;

extern TESWorldSpace* FUN_14040f290(TESObjectREFR* pThis);

class TESObjectREFR
{
public:
    unsigned char ucPad00[0xD0];     // 0x00
    float fPosX;                     // 0xD0
    float fPosY;                     // 0xD4
    unsigned char ucPadD8[0x110 - 0xD8];

    BGSEncounterZone* GetEncounterZone() const;
    unsigned short GetCalcLevel(bool abAllowShift) const;
};

static inline int FloorToInt(float f)
{
    float fInt = (float)(int)f;
    if (!(f - fInt >= 0.0f))
        fInt -= 1.0f;
    return (int)fInt;
}

// src: PC_PDB_2019 0x14047f570
unsigned short TESObjectREFR::GetCalcLevel(bool abAllowShift) const
{
    unsigned short usLevel;
    BGSEncounterZone* pZone = GetEncounterZone();
    if (pZone && pZone != DAT_1459d6470)
    {
        if (pZone->usLevel)
            usLevel = pZone->usLevel;
        else
            usLevel = pZone->GetCalcedZoneLevel();
    }
    else
    {
        TESWorldSpace* pWorld = FUN_14040f290(const_cast<TESObjectREFR*>(this));
        if (pWorld && pWorld->pCellData)
            usLevel = (unsigned short)pWorld->GetDefaultLevelForCell(FloorToInt(fPosX) >> 12, FloorToInt(fPosY) >> 12);
        else
            usLevel = DAT_145aa4388->GetLevel();
    }

    if (abAllowShift)
    {
        unsigned short usShift = ++DAT_1459d9630;
        if (usShift > DAT_1436eae60)
        {
            usShift = (unsigned short)-DAT_1436eae48;
            DAT_1459d9630 = usShift;
        }
        usLevel += usShift;
    }

    if (usLevel < 1)
        return 1;
    return usLevel;
}
}   // namespace f4m_14047f570

// @f4 0x14047f6b0
namespace f4m_14047f6b0 {
extern "C" {
    void FUN_140093e30(void* param1);
}

struct TargetObject {
    void* vtable;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint16_t unk_field_31; 
    void* unk_field_0x100;
};

void FUN_14047f6b0(TargetObject* self) {
    void* arg_rcx = self->unk_field_0x100;
    FUN_140093e30(arg_rcx);

    void* vtable = self->vtable;
    int32_t arg_edx = 0x80000000;

    typedef void (*VirtualFuncPtr)(TargetObject*, int32_t);
    const void** vtable_ptr = static_cast<const void**>(vtable);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);
    func(self, arg_edx);
}
}   // namespace f4m_14047f6b0

// @f4 0x14047f6e0
namespace f4m_14047f6e0 {
extern "C" {
    void FUN_140093f60(void* param1);
}

struct TargetObject {
    void* vtable;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint16_t unk_field_31; 
    void* unk_field_0x100;
};

void FUN_14047f6e0(TargetObject* self) {
    void* arg_rcx = self->unk_field_0x100;
    FUN_140093f60(arg_rcx);

    void* vtable = self->vtable;
    int32_t arg_edx = 0x80000000;

    typedef void (*VirtualFuncPtr)(TargetObject*, int32_t);
    const void** vtable_ptr = static_cast<const void**>(vtable);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);
    func(self, arg_edx);
}
}   // namespace f4m_14047f6e0

// @f4 0x14047f710
namespace f4m_14047f710 {
// Sets the reference's actor cause: stores it in the reference's extra data, then marks the change for saving
// (change flag 0x80000000).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class ActorCause;

class ExtraDataList
{
public:
    void FUN_1400971f0(ActorCause* cause);
};

// Bethesda's intrusive smart pointer (after CommonLibF4 BSTSmartPointer.h).
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return _ptr; }

    T* _ptr;
};

// Slots after CommonLibF4 TESForms.h (AddChange, slot 0D); the others named by their offsets.
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual bool AddChange(uint32_t changeFlags);

    unsigned char unknown008[0x18];
};

// src: RTTI (TESObjectREFR); extraList after CommonLibF4 TESObjectREFRs.h.
class TESObjectREFR : public TESForm
{
public:
    void FUN_14047f710(ActorCause* cause);

    unsigned char unknown020[0xE0];
    BSTSmartPointer<ExtraDataList> extraList;
};

void TESObjectREFR::FUN_14047f710(ActorCause* cause)
{
    extraList->FUN_1400971f0(cause);
    AddChange(0x80000000);
}
}   // namespace f4m_14047f710

// @f4 0x14047f740
namespace f4m_14047f740 {
class BSExtraData;
class ExtraDataList;
class ActorCause;

BSExtraData* GetActorCauseExtraData(const ExtraDataList* list);

// The extra data this getter returns: its payload at +0x18.  src: reasoned name (registry getter)
struct ExtraActorCause {
    char unknown000[0x18];
    ActorCause* actorCause;
};

// A reference with its extra data list at +0x100.  src: reasoned name
struct ReferenceWithExtra {
    char unknown000[0x100];
    ExtraDataList* extraList;

    ActorCause* FUN_14047f740();
};

ActorCause* ReferenceWithExtra::FUN_14047f740()
{
    ExtraActorCause* extra = (ExtraActorCause*)GetActorCauseExtraData(extraList);
    if (extra)
        return extra->actorCause;
    return 0;
}
}   // namespace f4m_14047f740

// @f4 0x14047fac0
namespace f4m_14047fac0 {
struct Object;

struct Object
{
	char pad00[0xe0];
	unsigned __int64 ue0;
	char pade8[0x18];
	unsigned __int64 u100;
};

unsigned __int64 FUN_14008a430(unsigned __int64);
void FUN_140169b10(unsigned __int64, unsigned __int64);

void FUN_14047fac0(Object* apThis)
{
	unsigned __int64 r0 = FUN_14008a430(apThis->u100);
	FUN_140169b10(apThis->ue0, r0);
}
}   // namespace f4m_14047fac0

// @f4 0x14047faf0
namespace f4m_14047faf0 {
class TESObjectREFR;

float FUN_14047e610(const TESObjectREFR* reference);

// src: CommonLibF4 TESObjectREFR::GetActorWidthOrRefDiameter, vtable slot 0x67.
float GetActorWidthOrRefDiameter(const TESObjectREFR* reference)
{
    return FUN_14047e610(reference) * 2.0f;
}
}   // namespace f4m_14047faf0

// @f4 0x14047fb10
namespace f4m_14047fb10 {
void FUN_1404083d0();

void FUN_14047fb10(void)
{
    FUN_1404083d0();
    return;
}
}   // namespace f4m_14047fb10

// @f4 0x14047fb20
namespace f4m_14047fb20 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0xf8];
	unsigned __int64 u100;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
unsigned __int64 FUN_14008aee0(unsigned __int64);
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_1400dfe90(unsigned __int64);
void FUN_1400863c0(unsigned __int64, unsigned __int64);

unsigned __int64 FUN_14047fb20(Object* apThis)
{
	unsigned __int64 r0 = FUN_14008aee0(apThis->u100);
	unsigned __int64 v1;
	v1 = r0;
	if (!r0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x28, 0, false);
	unsigned __int64 v0;
	if (r2)
	{
	unsigned __int64 r3 = FUN_1400dfe90(r2);
	v0 = r3;
	}
	else
	{
	v0 = 0;
	}
	FUN_1400863c0(apThis->u100, v0);
	apThis->V13(0x20000);
	v1 = v0;
	}
	return v1;
}
}   // namespace f4m_14047fb20

// @f4 0x14047fbc0
namespace f4m_14047fbc0 {
class ExtraDataList;
class Owner_14047fbc0;

class BSExtraData {
public:
    char pad[0x18];
    void* target;
};

bool RemoveTeleportExtraData(ExtraDataList* list);
BSExtraData* GetNavmeshPortalExtraData(const ExtraDataList* list);
bool RemoveNavmeshPortalExtraData(ExtraDataList* list);
void FUN_14073e230(void* target, Owner_14047fbc0* owner);

class Owner_14047fbc0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void Notify(uint32_t flags);
    char pad[0x100 - 8];
    ExtraDataList* extraDataList;

    void FUN_14047fbc0();
};

void Owner_14047fbc0::FUN_14047fbc0()
{
    RemoveTeleportExtraData(extraDataList);
    BSExtraData* portal = GetNavmeshPortalExtraData(extraDataList);
    if (portal) {
        void* t = portal->target;
        if (t)
            FUN_14073e230(t, this);
        RemoveNavmeshPortalExtraData(extraDataList);
    }
    Notify(0x20000);
}
}   // namespace f4m_14047fbc0

// @f4 0x14047fc20
namespace f4m_14047fc20 {
// FUN_14047fc20: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_14047fc20 {
    uint64_t unk00;  // 00

    void FUN_14008aee0();
};

struct Object_14047fc20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_14047fc20* inner;  // 100

    void FUN_14047fc20();
};

void Object_14047fc20::FUN_14047fc20()
{
    inner->FUN_14008aee0();
}
}   // namespace f4m_14047fc20

// @f4 0x14047fc40
namespace f4m_14047fc40 {
extern "C" void* FUN_14008aee0(void* self);
extern "C" void* FUN_140486730(void* self);
extern "C" void* FUN_1400dff90(void* self);
extern "C" void* DAT_145c08da0;

extern "C" void* FUN_14047fc40(void* self)
{
    void* p = FUN_14008aee0(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x100));
    void* result = FUN_140486730(p);
    if (result != nullptr) {
        return FUN_1400dff90(result);
    }
    return &DAT_145c08da0;
}
}   // namespace f4m_14047fc40

// @f4 0x14047fc80
namespace f4m_14047fc80 {
extern "C" void* FUN_14008aee0(void* self);
extern "C" void* FUN_140486730(void* self);
extern "C" void* FUN_1400dffa0(void* self);
extern "C" void* DAT_145c08da0;

extern "C" void* FUN_14047fc80(void* self)
{
    void* p = FUN_14008aee0(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x100));
    void* result = FUN_140486730(p);
    if (result != nullptr) {
        return FUN_1400dffa0(result);
    }
    return &DAT_145c08da0;
}
}   // namespace f4m_14047fc80

// @f4 0x14047fcc0
namespace f4m_14047fcc0 {
// FUN_14047fcc0: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_14047fcc0 {
    uint64_t unk00;  // 00

    void FUN_14008af10();
};

struct Object_14047fcc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_14047fcc0* inner;  // 100

    void FUN_14047fcc0();
};

void Object_14047fcc0::FUN_14047fcc0()
{
    inner->FUN_14008af10();
}
}   // namespace f4m_14047fcc0

// @f4 0x14047fce0
namespace f4m_14047fce0 {
uint64_t FUN_14008af10(uint64_t);
uint64_t FUN_1400de9e0(uint64_t);

extern unsigned char DAT_142c4bb83[];

uint64_t FUN_14047fce0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
    const uint64_t callResult1 = FUN_14008af10(value1);
    if (!(callResult1 == 0)) {
        return FUN_1400de9e0(callResult1);
    }
    return reinterpret_cast<uintptr_t>(DAT_142c4bb83);
}
}   // namespace f4m_14047fce0

// @f4 0x14047fd20
namespace f4m_14047fd20 {
extern "C" {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void* FUN_14008ae80(void*);
void FUN_141b0f450(void*, void*);
void FUN_1400862a0(void*, void*);
}

struct Block {
    uint8_t a;
    uint64_t b;
    uint8_t c;
    uint32_t d;
};

struct Owner {
    uint8_t pad0[0x100];
    void* handle;
};

void* FUN_14047fd20(Owner* owner)
{
    void* existing = FUN_14008ae80(owner->handle);
    if (existing)
    {
        return existing;
    }
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Block* mem = (Block*)DAT_1438cc980.Allocate(0x18, 0, false);
    Block* blk;
    if (mem)
    {
        mem->a = 0;
        mem->b = 0;
        mem->c = 0;
        mem->d = 0;
        blk = mem;
    }
    else
    {
        blk = nullptr;
    }
    FUN_1400862a0(owner->handle, blk);
    return blk;
}
}   // namespace f4m_14047fd20

// @f4 0x14047fee0
namespace f4m_14047fee0 {
// addr: 0x14047fee0
// src: RTTI (BSHandleRefObject); Gamebryo (NiPointer<T>); reasoned

struct REFR_LOCK_14047fee0;
struct DoorTeleportData_14047fee0;

struct BSHandleRefObject_14047fee0
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;       // 0x08
};

struct TESObjectREFR_14047fee0
{
    char pad00[0x20];
    BSHandleRefObject_14047fee0 handleRefObject;   // 0x20
    char pad30[0xd0];
    void* extraList;                               // 0x100
};

template <class T>
struct NiPointer_14047fee0
{
    T* m_pObject;

    ~NiPointer_14047fee0() throw()
    {
        if (m_pObject)
        {
            BSHandleRefObject_14047fee0* o = &m_pObject->handleRefObject;
            if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
};

extern uint32_t DAT_1438cce04;

REFR_LOCK_14047fee0* FUN_14008ae80(void* extraList) throw();
DoorTeleportData_14047fee0* FUN_14008aee0(void* extraList) throw();
bool FUN_14000ac90(const uint32_t* handle, TESObjectREFR_14047fee0** out) throw();
void FUN_140486670(DoorTeleportData_14047fee0* teleport, TESObjectREFR_14047fee0** out) throw();

REFR_LOCK_14047fee0* FUN_14047fee0(TESObjectREFR_14047fee0* refr)
{
    REFR_LOCK_14047fee0* lock = FUN_14008ae80(refr->extraList);
    if (!lock)
    {
        DoorTeleportData_14047fee0* teleport = FUN_14008aee0(refr->extraList);
        uint32_t handle = DAT_1438cce04;
        TESObjectREFR_14047fee0* linked = 0;
        FUN_14000ac90(&handle, &linked);
        FUN_140486670(teleport, &linked);
        NiPointer_14047fee0<TESObjectREFR_14047fee0> door;
        door.m_pObject = linked;
        if (door.m_pObject)
            lock = FUN_14008ae80(door.m_pObject->extraList);
    }
    return lock;
}
}   // namespace f4m_14047fee0

// @f4 0x14047ff90
namespace f4m_14047ff90 {
// FUN_14047ff90: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_14047ff90 {
    uint64_t unk00;  // 00

    void FUN_14008ae80();
};

struct Object_14047ff90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_14047ff90* inner;  // 100

    void FUN_14047ff90();
};

void Object_14047ff90::FUN_14047ff90()
{
    inner->FUN_14008ae80();
}
}   // namespace f4m_14047ff90

// @f4 0x14047ffb0
namespace f4m_14047ffb0 {
void FUN_1400b7db0(void*, void*);
void* FUN_14047fee0(void*);

void FUN_14047ffb0(void* object)
{
    void* result = FUN_14047fee0(object);
    if (result != 0) {
        FUN_1400b7db0(result, object);
    }
}
}   // namespace f4m_14047ffb0

// @f4 0x14047ffe0
namespace f4m_14047ffe0 {
extern "C" void* FUN_140480070(void* self);
extern "C" void FUN_1400b7e10(void* self, uint32_t flags);
extern "C" void FUN_1403edba0(void* self);

extern "C" void FUN_14047ffe0(void* self)
{
    void* p = FUN_140480070(self);
    if (p != nullptr) {
        FUN_1400b7e10(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x18), 0);
        FUN_1403edba0(self);
    }
}
}   // namespace f4m_14047ffe0
