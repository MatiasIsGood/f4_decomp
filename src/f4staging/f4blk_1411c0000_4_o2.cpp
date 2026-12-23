// src/f4staging/f4blk_1411c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <stdint.h>
#include <type_traits>
#include <intrin.h>

// @f4 0x1411c4630
namespace f4m_1411c4630 {
// The weapon, equipped-item and lambda types have no shared header yet; minimal local layouts follow.

class TESObjectWEAP
{
public:
    struct InstanceData
    {
        uint8_t pad000[0x110];
        union { uint32_t flags; struct { uint32_t uiLowFlags : 3; uint32_t bFlag08 : 1; } bits; };  // +0x110
    };

    float GetShotsPerSecond(const InstanceData* apInstanceData) const;

    uint8_t pad000[0x198];
    InstanceData weaponData;  // +0x198
};

struct EquippedWeaponData
{
    uint8_t pad00[0x18];
    uint32_t ammoCount;  // +0x18
};

struct EquippedItem
{
    TESObjectWEAP* pObject;                      // +0x00
    TESObjectWEAP::InstanceData* pInstanceData;  // +0x08
    void* pEquipSlot;                            // +0x10
    uint32_t equipIndex;                         // +0x18
    EquippedWeaponData* pData;                   // +0x20
};

extern SettingT<GameSettingCollection> iCombatCoverBlindFireMinClipCount;
extern SettingT<GameSettingCollection> fCombatCoverBlindFireMinRateOfFire;

class lambda_06d5158cdce3d907b2f71d3ced7576c3
{
public:
    int operator()(const EquippedItem& arEquippedWeapon) const;

    bool* pbCanBlindFire;
};

// src: PC_PDB_2019 0x1411c4630
int lambda_06d5158cdce3d907b2f71d3ced7576c3::operator()(const EquippedItem& arEquippedWeapon) const
{
    float fMinRate;
    *pbCanBlindFire = arEquippedWeapon.pData->ammoCount > (uint32_t)iCombatCoverBlindFireMinClipCount.uValue.i
        && !(arEquippedWeapon.pInstanceData ? (bool)arEquippedWeapon.pInstanceData->bits.bFlag08 : (bool)arEquippedWeapon.pObject->weaponData.bits.bFlag08)
        && (fMinRate = fCombatCoverBlindFireMinRateOfFire.uValue.f,
            arEquippedWeapon.pObject->GetShotsPerSecond(arEquippedWeapon.pInstanceData) > fMinRate);
    return *pbCanBlindFire == false;
}
}   // namespace f4m_1411c4630

// @f4 0x1411c4730
namespace f4m_1411c4730 {
// Direction of the vector (x, y) as an angle in [0, 2*pi).  src: reasoned name
extern "C" float FUN_141b8f780(float* direction);

// Shortest angular difference between two angles, in radians.  src: reasoned name
extern "C" float FUN_1406c7d90(float angleA, float angleB);

// The two limits multiplied into the comparison threshold.  src: reasoned name
extern "C" const float DAT_1437211d0;
extern "C" const float DAT_145ada1f8;

// A point in world space.  src: reasoned name
struct WorldPoint {
    WorldPoint() {}
    WorldPoint(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    float x;  // +0x00
    float y;  // +0x04
    float z;  // +0x08
};

// The placed object the test runs against.  src: reasoned name
struct WorldObject {
    char pad4c[0x4c];
    float x;  // +0x4c
    float y;  // +0x50
    float z;  // +0x54
};

// The holder: the tested object and a reference angle.  src: reasoned name
struct AngleTester {
    char pad08[0x08];
    WorldObject* object;  // +0x08
    float angle;          // +0x10
};

// True when the point lies outside the tested object's angular limit.
bool FUN_1411c4730(AngleTester* self, WorldPoint* point)
{
    WorldObject* object = self->object;

    WorldPoint delta(point->x - object->x,
                     point->y - object->y,
                     point->z - object->z);

    float direction = FUN_141b8f780(&delta.x);
    float difference = FUN_1406c7d90(direction, self->angle);
    float magnitude = difference < 0.0f ? -difference : difference;

    return magnitude > DAT_145ada1f8 * DAT_1437211d0;
}
}   // namespace f4m_1411c4730

// @f4 0x1411c47b0
namespace f4m_1411c47b0 {
extern uint64_t FUN_141011fe0(uint64_t, uint64_t);
extern uint64_t FUN_1411c4730(uint64_t, uint64_t);

uint64_t FUN_1411c47b0(uint64_t argument1,int64_t argument2)
{
  char value1;
  uint64_t value2;

  if (*(char *)(argument2 + 0x26) != '\x01') {
    value1 = (char)(FUN_1411c4730((uint64_t)(argument1), (uint64_t)(argument2 + 0x10)));
    if (value1 == '\0') {
      return 0;
    }
  }
  value2 = FUN_141011fe0((uint64_t)(argument1), (uint64_t)(argument2));
  return value2;
}
}   // namespace f4m_1411c47b0

// @f4 0x1411c4800
namespace f4m_1411c4800 {
uint64_t FUN_1410122a0();
uint64_t FUN_140d0a110(uint64_t, uint32_t);

uint64_t FUN_1411c4800(uint64_t arg1, uint64_t arg2)
{
    FUN_1410122a0();
    const float value261 = *reinterpret_cast<const float*>(arg1 + 0x10);
    const uint32_t value311 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint32_t value371 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if (!((value311 + 4) <= value371)) {
        FUN_140d0a110(arg2, (value311 + 4));
    }
    const uint32_t value521 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint64_t value551 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<float*>(static_cast<uint64_t>(value521) + value551) = value261;
    *reinterpret_cast<uint32_t*>(arg2 + 0x14) = (value311 + 4);
    return value551;
}
}   // namespace f4m_1411c4800

// @f4 0x1411c4860
namespace f4m_1411c4860 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

void FUN_1410122c0();
void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);

void FUN_1411c4860(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1410122c0();
	FUN_140d06e20(auiArg1, &apThis->k10, 4, 4);
}
}   // namespace f4m_1411c4860

// @f4 0x1411c48c0
namespace f4m_1411c48c0 {
struct Point3
{
    float x;
    float y;
    float z;
};

struct PositionedObject
{
    std::aligned_storage<0xd0, 8>::type referenceState;
    Point3 position;
};

struct OriginReference
{
    void* owner;
    const PositionedObject* origin;
};

extern float DAT_1437211e8;
extern float DAT_145ada1f8;

bool FUN_140dab700(const PositionedObject* origin, const Point3* point, float range);

struct RangeCountVisitor
{
    const OriginReference* reference;
    uint32_t* count;
    unsigned int FUN_1411c48c0(const PositionedObject& candidate) const;
};

unsigned int RangeCountVisitor::FUN_1411c48c0(const PositionedObject& candidate) const
{
    const OriginReference* context = reference;
    const float distanceScale = DAT_145ada1f8;
    const PositionedObject* origin = context->origin;
    const Point3& position = candidate.position;
    if (FUN_140dab700(origin, &position, distanceScale * DAT_1437211e8))
    {
        ++*count;
    }
    return 1;
}
}   // namespace f4m_1411c48c0

// @f4 0x1411c4920
namespace f4m_1411c4920 {
// Evaluates the value for the given key.  src: traced callee
extern "C" float FUN_140d8ea70(void* pObject, int iKey);

// The comparison threshold.  src: data in the executable (0.75f)
extern "C" const float DAT_143720948;

// The key object.  src: reasoned name
struct Key {
    uint8_t m_pad00[0x18];
    int32_t m_iField18;   // +0x18
};

// The inner object providing the evaluation target.  src: reasoned name
struct Inner {
    void* m_pad00;
    void* m_pField08;   // +0x08
};

// The outer object.  src: reasoned name
struct Self {
    Inner* m_pField00;   // +0x00
};

// Reports whether the evaluated value reaches the threshold.
// src: reasoned name
//
// Keeping the threshold in a local holds it in xmm6 across the call, and the
// int return makes cl zero eax before the `setbe`.
int FUN_1411c4920(Self* self, Key* pKey)
{
    float fThreshold = DAT_143720948;
    void* pTarget = self->m_pField00->m_pField08;

    float fValue = FUN_140d8ea70(pTarget, pKey->m_iField18);

    return !(fValue < fThreshold);
}
}   // namespace f4m_1411c4920

// @f4 0x1411c4970
namespace f4m_1411c4970 {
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
bool FUN_1411c4970(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1411c4970

// @f4 0x1411c49f0
namespace f4m_1411c49f0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1411c49f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411c49f0

// @f4 0x1411c4a80
namespace f4m_1411c4a80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1411c4a80(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1411c4a80

// @f4 0x1411c4aa0
namespace f4m_1411c4aa0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_1411c4aa0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1411c4aa0

// @f4 0x1411c4af0
namespace f4m_1411c4af0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1411c4af0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1411c4af0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1411c4af0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1411c4af0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1411c4af0(void* context, Entry1411c4af0** item)
{
    EntryManager1411c4af0* manager = DAT_1438ccfd0;
    Entry1411c4af0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1411c4af0

// @f4 0x1411c4b40
namespace f4m_1411c4b40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411c4b40(ManagedObject* const& object)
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
}   // namespace f4m_1411c4b40

// @f4 0x1411c4be0
namespace f4m_1411c4be0 {
// src: modding community (TESForm_1411c4be0, formType at 0x1A)
struct TESForm_1411c4be0
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void FUN_140011500(void* array, TESForm_1411c4be0* const& form);

struct FormTypeFilter_1411c4be0
{
    const uint8_t* formType;
    void** array;
};

uint32_t FUN_1411c4be0(const FormTypeFilter_1411c4be0* filter, TESForm_1411c4be0* const& form)
{
    if (form->formType == *filter->formType)
    {
        FUN_140011500(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_1411c4be0

// @f4 0x1411c4c20
namespace f4m_1411c4c20 {
void FUN_1400115b0(void* apArg1);

int FUN_1411c4c20(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1411c4c20

// @f4 0x1411c4cc0
namespace f4m_1411c4cc0 {
// The threshold the measured value is compared against.  src: data in the executable
extern "C" float DAT_143720948;

// Measures the value for the given id.  src: traced callee
extern "C" float FUN_140d8ea70(void* pObject, uint32_t uId);

// The innermost object holding the measured field.  src: reasoned name
struct MeasureTarget {
    uint8_t m_pad00[8];
    void* m_pField08;   // +0x08
};

// The middle object.  src: reasoned name
struct MeasureOwner {
    MeasureTarget* m_pField00;   // +0x00
};

// The object passed to the function.  src: reasoned name
struct MeasureSelf {
    MeasureOwner* m_pField00;   // +0x00
};

// The argument record.  src: reasoned name
struct MeasureArg {
    uint8_t m_pad00[0x18];
    uint32_t m_uField18;   // +0x18
};

// Returns 1 when the measured value reaches the threshold, 0 otherwise.
// src: reasoned name
int FUN_1411c4cc0(MeasureSelf* self, MeasureArg* arg)
{
    float fThreshold = DAT_143720948;
    float fValue = FUN_140d8ea70(self->m_pField00->m_pField00->m_pField08,
                                 arg->m_uField18);
    return !(fValue < fThreshold);
}
}   // namespace f4m_1411c4cc0

// @f4 0x1411c4d20
namespace f4m_1411c4d20 {
struct Form_1411c4d20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1411c4d20
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_1411c4d20** form);

struct Functor_1411c4d20
{
    const uint8_t* formType;
    Collector_1411c4d20** collector;

    uint32_t operator()(Form_1411c4d20** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_1411c4d20(Functor_1411c4d20* self, Form_1411c4d20** form)
{
    return (*self)(form);
}
}   // namespace f4m_1411c4d20

// @f4 0x1411c4e20
namespace f4m_1411c4e20 {
// src: reasoned
class BGSEquipIndex { public: uint32_t index; };
class Actor { public: float GetAmmoClipPercentage(BGSEquipIndex aIndex) const; };
struct ActorHolder { void* pad; Actor* pActor; };
struct ItemData { uint8_t pad[0x1a]; uint8_t type; };
struct ItemRef { ItemData* pItem; uint8_t pad[0x10]; BGSEquipIndex equipIndex; };
struct Lambda_1411c4e20 {
    const uint8_t* pType;
    ActorHolder*** ppHolder;
};
extern float DAT_143720948;
int FUN_1411c4e20(const Lambda_1411c4e20* self, const ItemRef* pRef)
{
    ItemData* item = pRef->pItem;
    if (item->type == *self->pType) {
        float limit = DAT_143720948;
        Actor* actor = (**self->ppHolder)->pActor;
        float pct = actor->GetAmmoClipPercentage(pRef->equipIndex);
        return !(limit > pct);
    }
    return true;
}
}   // namespace f4m_1411c4e20

// @f4 0x1411c4e90
namespace f4m_1411c4e90 {
struct Object_1411c4e90 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1411c4e90 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1411c4e90 handleRef;
};

struct PathSource_1411c4e90 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1411c4e90 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_1411c4e90* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_1411c4e90 {
    Params_1411c4e90* params;
};

struct __declspec(align(16)) ReferenceHolder_1411c4e90 {
    Reference_1411c4e90* pointer;
};

void FUN_140023740(const uint32_t* handle, Reference_1411c4e90** reference);
float FUN_1410b6b10(Reference_1411c4e90* reference, const void* points);

static inline const void* PointsOrNull_1411c4e90(const PathSource_1411c4e90* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1411c4e90(const Filter_1411c4e90* self, Reference_1411c4e90* reference)
{
    float distance = FUN_1410b6b10(reference, PointsOrNull_1411c4e90(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1411c4e90
int FUN_1411c4e90(Filter_1411c4e90* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1411c4e90 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, &sppartner.pointer);

    Reference_1411c4e90* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1411c4e90(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1411c4e90

// @f4 0x1411c4f60
namespace f4m_1411c4f60 {
struct Reference_1411c4e90;
struct Reference_140853bf0;

struct Object_1411c4f60 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1411c4f60 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1411c4f60 handleRef;
};

struct PathSource_1411c4f60 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1411c4f60 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_1411c4f60* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_1411c4f60 {
    Params_1411c4f60* params;
};

struct __declspec(align(16)) ReferenceHolder_1411c4f60 {
    Reference_1411c4f60* pointer;
};
void FUN_140023740(const uint32_t*,Reference_1411c4e90**);
float FUN_1410b6b10(Reference_1411c4e90*,const void*);

static inline const void* PointsOrNull_1411c4f60(const PathSource_1411c4f60* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1411c4f60(const Filter_1411c4f60* self, Reference_1411c4f60* reference)
{
    float distance = FUN_1410b6b10((Reference_1411c4e90*)((Reference_140853bf0*)reference), PointsOrNull_1411c4f60(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1411c4f60
int FUN_1411c4f60(Filter_1411c4f60* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1411c4f60 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, (Reference_1411c4e90**)((Reference_140853bf0**)&sppartner.pointer));

    Reference_1411c4f60* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1411c4f60(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1411c4f60
