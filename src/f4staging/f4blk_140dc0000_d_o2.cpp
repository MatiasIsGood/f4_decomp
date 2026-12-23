// src/f4staging/f4blk_140dc0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include <string.h>

// @f4 0x140dcd0d0
namespace f4m_140dcd0d0 {
struct EffectItem_140dcd0d0
{
    uint8_t pad00[0x70];
    int32_t flags;
    uint8_t pad74[0x54];
    float magnitudeOffset;
};

struct EffectController_140dcd0d0
{
    uint8_t pad00[0x10];
    EffectItem_140dcd0d0* item;
};

struct EffectCallback_140dcd0d0
{
    virtual void unk00() throw();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30() throw();
    virtual void unk38();
    virtual float notify(void* first, void* second, void* third);
};

struct ActiveEffect_140dcd0d0
{
    uint8_t pad00[0x48];
    void* arg48;
    EffectController_140dcd0d0* controller;
    EffectCallback_140dcd0d0* callback;
    void* arg60;
    char pad68[0x14];
    float magnitude;
};

struct EffectHolder_140dcd0d0
{
    ActiveEffect_140dcd0d0* effect;
};

uint32_t FUN_14006d290(EffectController_140dcd0d0* controller) throw();
void FUN_140c50da0(ActiveEffect_140dcd0d0* effect, float value, void* actor, void* __restrict modification) throw();
// src: PC_PDB_2019 0x140dcd0d0
int FUN_140dcd0d0(void*, EffectHolder_140dcd0d0* holder)
{
    ActiveEffect_140dcd0d0* __restrict effect = (&holder->effect)[0];
    EffectController_140dcd0d0* controller = (&effect->controller)[0];
    EffectItem_140dcd0d0* item = (&controller->item)[0];
    float offset = (0x600 & (&item->flags)[0]) == 0 ? (&item->magnitudeOffset)[0] : 0.0f;
    int duration = FUN_14006d290(controller);
    effect = (&holder->effect)[0];
    EffectCallback_140dcd0d0* callback = (&effect->callback)[0];
    void* arg60 = effect->arg60;
    void* arg50 = effect->controller;
    float value = (float)duration + offset;
    void* arg48 = effect->arg48;
    (&effect->magnitude)[0] = value;
    float notified = callback->notify(arg48, arg50, arg60);
    FUN_140c50da0(effect, notified, nullptr, nullptr);
    return 1;
}
}   // namespace f4m_140dcd0d0

// @f4 0x140dcd1a0
namespace f4m_140dcd1a0 {
class TESForm;

class BGSListForm {
public:
    int GetItemIndex(const TESForm* form) const;
};

struct SubData {
    uint8_t pad00[0xc8];
    BGSListForm* listForm;
};

struct OwnerData {
    uint8_t pad00[0x330];
    SubData* sub;
    __forceinline BGSListForm* GetList() const { return sub->listForm; }
};

struct FindFunctor {
    bool* found;
    OwnerData* owner;
};

extern "C" uint32_t FUN_140dcd1a0(FindFunctor* self, const TESForm* form) {
    *self->found = form && self->owner->GetList()->GetItemIndex(form) >= 0;
    return *self->found ? 0 : 1;
}
}   // namespace f4m_140dcd1a0

// @f4 0x140dcd220
namespace f4m_140dcd220 {
struct Object_140dcd220
{
    char pad00[0x1a];
    uint8_t type;               // 0x1a
};

struct Inner_140dcd220;

struct Data_140dcd220
{
    char pad00[0xb1];
    uint8_t flag;               // 0xb1
    char padb2[0xc8 - 0xb2];
    Inner_140dcd220* inner;     // 0xc8
};

struct Owner_140dcd220
{
    char pad00[0x330];
    Data_140dcd220* data;       // 0x330
};

int FUN_1404b07c0(Inner_140dcd220* inner, Object_140dcd220* object, Data_140dcd220* data);

class Functor_140dcd220
{
public:
    int FUN_140dcd220(Object_140dcd220* object);

    Owner_140dcd220* owner;     // 0x00
    bool* result;               // 0x08
};

int Functor_140dcd220::FUN_140dcd220(Object_140dcd220* object)
{
    if (object && object->type == 8)
    {
        Inner_140dcd220* inner = owner->data->inner;
        if (FUN_1404b07c0(inner, object, owner->data) >= 0)
        {
            *result = owner->data->flag == 0;
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_140dcd220

// @f4 0x140dcd370
namespace f4m_140dcd370 {
bool FUN_141d7f8a0(void* object, float* out);

float FUN_140dcd370(void* object)
{
    __declspec(align(16)) float components[4];
    float result = 0.0f;

    if (object != 0)
    {
        if (FUN_141d7f8a0(object, components))
        {
            __m128 values = _mm_load_ps(components);
            __m128 squared = _mm_mul_ps(values, values);
            __m128 a = _mm_shuffle_ps(squared, squared, 0);
            __m128 b = _mm_shuffle_ps(squared, squared, 0x55);
            __m128 c = _mm_shuffle_ps(squared, squared, 0xaa);
            __m128 sum = _mm_add_ps(a, b);
            sum = _mm_add_ps(sum, c);
            result = _mm_cvtss_f32(sum);
        }
    }

    return result;
}
}   // namespace f4m_140dcd370

// @f4 0x140dcd490
namespace f4m_140dcd490 {
class Object;
struct Arg1;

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
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177();
	virtual void V178();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void V183();
	virtual void V184();
	virtual void V185();
	virtual void V186();
	virtual void V187();
	virtual void V188();
	virtual void V189();
	virtual void V190();
	virtual void V191();
	virtual unsigned char V192(unsigned int);
	char pad08[0x128];
	unsigned int u130;
};

struct Arg1
{
	char pad00[0x18];
	unsigned char u18;
};



unsigned char FUN_140dcd490(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = apThis->V192(0);
	if (!(unsigned char)r0)
	{
	unsigned int v0 = apThis->u130 & 0x1e0000;
	if ((v0) != 0x60000 || !apArg1->u18)
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace f4m_140dcd490

// @f4 0x140dcd500
namespace f4m_140dcd500 {
extern unsigned __int64 DAT_1459d75c8;

// src: PDB 1.10.155
struct TBO_InstanceDataVtbl
{
	void (__fastcall *dtr_TBO_InstanceData)(void *pInstance, int flags);
};

// src: PDB 1.10.155
struct TBO_InstanceData
{
	TBO_InstanceDataVtbl *vtable; // +0
	volatile long refCount;       // +8  BSIntrusiveRefCounted
};

// src: PDB 1.10.155  BSTSmartPointer<TBO_InstanceData,BSTSmartPointerIntrusiveRefCount>
struct TBO_InstanceDataPtr
{
	TBO_InstanceData *pPtr; // +0
};

// src: PDB 1.10.155
struct BGSObjectInstance
{
	void *pObject;                   // +0
	TBO_InstanceDataPtr spInstanceData; // +8
};

// src: PDB 1.10.155  (TESBoundObject view: only the field used here)
struct TESBoundObjectView
{
	char pad0[0x1a];
	unsigned char cFormType; // +0x1a
};

extern "C" bool FUN_14014f2a0(TESBoundObjectView *pObj); // TESContainer::ContainerCanHoldForm
extern "C" void FUN_1402f7b50(BGSObjectInstance *pInstance, TESBoundObjectView *pObj, void *pData); // BGSObjectInstance::BGSObjectInstance
extern "C" void FUN_140e1bcd0(void *pManager, void *pActor, BGSObjectInstance *pInstance, int a4,
	unsigned int a5, void *a6, bool a7, bool a8, bool a9, bool a10, bool a11); // ActorEquipManager::EquipObject
extern "C" long _InterlockedDecrement(volatile long *pValue);

// <lambda_168a5c8fba40805c2e3f00e60e57a9cb>::operator()  // src: PDB 1.10.155
__int64 FUN_140dcd500(void **apObj, TESBoundObjectView *a2)
{
	if (a2 != nullptr && FUN_14014f2a0(a2) && a2->cFormType != 0x2b)
	{
		BGSObjectInstance arObject;
		FUN_1402f7b50(&arObject, a2, nullptr);
		FUN_140e1bcd0((void *)DAT_1459d75c8, *apObj, &arObject, 0,
			1u, nullptr, true, false, false, true, false);
		TBO_InstanceData *pPtr = arObject.spInstanceData.pPtr;
		if (pPtr != nullptr)
		{
			long remaining = _InterlockedDecrement(&pPtr->refCount);
			if (remaining == 0)
				pPtr->vtable->dtr_TBO_InstanceData(pPtr, 1);
		}
	}
	return 1;
}
}   // namespace f4m_140dcd500

// @f4 0x140dcd5c0
namespace f4m_140dcd5c0 {
struct RefObj { virtual void Delete(unsigned int); long refs; };
struct Handle {
    void* key; RefObj* ref;
    ~Handle() throw() { RefObj* r = ref; if (r && _InterlockedDecrement(&r->refs) == 0) r->Delete(1); }
};
struct Entry { void* form; };
int FUN_1401a6cd0(Entry*) throw();
void* FUN_1401a61f0(Entry*, int) throw();
Handle* FUN_1402f7b50(Handle*, void*, void*) throw();
void FUN_140de8a80(void*, Handle*) throw();
struct Caps {
    void* target;
    int FUN_140dcd5c0(Entry* e);
};
int Caps::FUN_140dcd5c0(Entry* e) {
    void* form = e->form;
    void* extra = FUN_1401a61f0(e, FUN_1401a6cd0(e));
    Handle h;
    FUN_140de8a80(target, FUN_1402f7b50(&h, form, extra));
    return 1;
}
}   // namespace f4m_140dcd5c0

// @f4 0x140dcd690
namespace f4m_140dcd690 {
// The object that holds the reference pointer.  src: reasoned name
struct ReferenceOwner {
    TESObjectREFR* reference;   // +0x00
};

// Resolves the reference's current target into the out slot and returns it.
// src: traced callee
extern "C" void* FUN_140411410(TESObjectREFR* reference, void** out);

// Applies the record to the form.  src: traced callee
extern "C" void FUN_1405b1e50(void* form, void* target, void* source, void* data, uint8_t flag);

// Releases the queued reference handle.  src: traced callee
extern "C" void FUN_140d5acd0(void* queue, void* source, TESObjectREFR* reference);
extern "C" void* DAT_145ac64f0;

// Hands the reference's target to its base form and releases the handle.
// src: reasoned name
void FUN_140dcd690(ReferenceOwner* self, void* source, bool flag, void* data)
{
    TESObjectREFR* reference = self->reference;
    void* form = reference->data.pObjectReference;

    void* target;
    void* resolved = FUN_140411410(reference, &target);

    FUN_1405b1e50(form, resolved, source, data, flag);

    if (source != NULL)
        FUN_140d5acd0(DAT_145ac64f0, source, self->reference);
}
}   // namespace f4m_140dcd690

// @f4 0x140dcd720
namespace f4m_140dcd720 {
struct FUN_140dcd720_Item {
    char unknown0[0x10];
    char name[8];
};

struct FUN_140dcd720_Owner {
    void* context;

    int FUN_140dcd720(FUN_140dcd720_Item* item);
};

extern char DAT_145ac67a0[];

const char* FUN_141b41fe0(const void* string);
FUN_140dcd720_Item** FUN_140df2780(void* context);

// Records the item in the context's slot when its name starts with the global prefix; always returns zero.
int FUN_140dcd720_Owner::FUN_140dcd720(FUN_140dcd720_Item* item)
{
    const char* prefix = FUN_141b41fe0(DAT_145ac67a0);
    const char* compare = FUN_141b41fe0(DAT_145ac67a0);
    const char* text = FUN_141b41fe0(item->name);
    if (_strnicmp(text, compare, strlen(prefix)) == 0) {
        FUN_140dcd720_Item** slot = FUN_140df2780(context);
        if (slot) {
            *slot = item;
        }
    }
    return 0;
}
}   // namespace f4m_140dcd720

// @f4 0x140dcda00
namespace f4m_140dcda00 {
// src: PC_PDB_2019 0x140dcda00

namespace BSContainer {
    enum ForEachResult {
        kContinue = 1,
        kBreak = 0
    };
}

struct TESBoundObject;

typedef struct {
    TESBoundObject* object;
    void* stackData;

    bool IsEquipped(unsigned int a_index = 0) const;
    unsigned int SumStackCounts() const;
} BGSInventoryItem;

typedef struct {
    TESBoundObject* const& target;
    bool& bFound;
    bool& bEquipped;
    uint16_t& count;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const;
} ActorInventoryFunctor;

BSContainer::ForEachResult ActorInventoryFunctor::operator()(const BGSInventoryItem& arItem) const
{
    BSContainer::ForEachResult res = BSContainer::kContinue;
    if (arItem.object == target) {
        bFound = true;
        bEquipped = arItem.IsEquipped(0);
        count = (uint16_t)arItem.SumStackCounts();
        res = BSContainer::kBreak;
    }
    return res;
}
}   // namespace f4m_140dcda00

// @f4 0x140dcda80
namespace f4m_140dcda80 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140dcda80(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140dcda80

// @f4 0x140dcdb00
namespace f4m_140dcdb00 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140dcdb00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140dcdb00

// @f4 0x140dcdb80
namespace f4m_140dcdb80 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140dcdb80(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140dcdb80

// @f4 0x140dcdc00
namespace f4m_140dcdc00 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140dcdc00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140dcdc00

// @f4 0x140dcdc80
namespace f4m_140dcdc80 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140dcdc80(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140dcdc80

// @f4 0x140dcdd10
namespace f4m_140dcdd10 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140dcdd10(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140dcdd10

// @f4 0x140dcdd30
namespace f4m_140dcdd30 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140dcdd30(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140dcdd30

// @f4 0x140dcdd80
namespace f4m_140dcdd80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140dcdd80(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140dcdd80

// @f4 0x140dcddd0
namespace f4m_140dcddd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140dcddd0(ManagedObject* const& object)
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
}   // namespace f4m_140dcddd0

// @f4 0x140dcde30
namespace f4m_140dcde30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140dcde30(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140dcde30

// @f4 0x140dcde80
namespace f4m_140dcde80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140dcde80(ManagedObject* const& object)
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
}   // namespace f4m_140dcde80

// @f4 0x140dcdee0
namespace f4m_140dcdee0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140dcdee0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140dcdee0

// @f4 0x140dcdf00
namespace f4m_140dcdf00 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_140dcdf00(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_140dcdf00

// @f4 0x140dcdf30
namespace f4m_140dcdf30 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140dcdf30(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140dcdf30

// @f4 0x140dcdf50
namespace f4m_140dcdf50 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* apManager, void* apArg);

bool FUN_140dcdf50(void* apArg)
{
	FUN_140109b50(DAT_1458cf070, apArg);
	return true;
}
}   // namespace f4m_140dcdf50
