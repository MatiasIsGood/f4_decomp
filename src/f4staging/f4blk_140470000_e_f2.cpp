// src/f4staging/f4blk_140470000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"

// @f4 0x14047e410
namespace f4m_14047e410 {
// The host holds the object that supplies a displayed numeric value and the
// source from which the current value is read.
struct ValueHost {
    char pad0[0xe0];
    void* valueSource;   // +0xe0
    char pad1[0x18];
    void* readSource;    // +0x100
};

extern "C" float DAT_142c4b1f0;

extern "C" float FUN_14008b3b0(void* source);
extern "C" uint16_t FUN_140150610(void* valueSource, void* readSource);

float FUN_14047e410(ValueHost* self)
{
    float value = FUN_14008b3b0(self->readSource);
    if (value == DAT_142c4b1f0)
        return static_cast<float>(FUN_140150610(self->valueSource, self->readSource));
    return value;
}
}   // namespace f4m_14047e410

// @f4 0x14047e460
namespace f4m_14047e460 {
class TESBoundObject : public TESForm {
public:
    virtual ~TESBoundObject();
};

class TESEnchantableForm {
public:
    virtual ~TESEnchantableForm();
};

struct BSReadWriteLock {
    uint64_t pad;
};

struct BSExtraData {
    uint8_t pad0[0x18];
    float fCharge;
};

struct BaseExtraList {
    uint8_t pad0[0x18];
};

struct ExtraDataList;

extern void FUN_140046150(ExtraDataList* list, BSExtraData* extra, bool freeMem);
extern BSExtraData* FUN_140080680(const BaseExtraList* base, uint8_t type);
extern void FUN_140087160(ExtraDataList* list, float val);
extern uint16_t FUN_140150610(TESForm* form, const ExtraDataList* list);
extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct AutoReadLock {
    BSReadWriteLock* lock;
    void Enter(BSReadWriteLock& l) {
        lock = &l;
        FUN_141b10930(lock);
    }
    void Leave() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct ExtraDataList {
    uint64_t pad0;
    BaseExtraList base;
    BSReadWriteLock lock;

    BSExtraData* GetByType(uint8_t type) {
        AutoReadLock guard;
        guard.Enter(lock);
        BSExtraData* extra = FUN_140080680(&base, type);
        guard.Leave();
        return extra;
    }
};

class TESObjectREFR {
public:
    uint8_t pad0[0xe0];
    TESBoundObject* pObjectReference;
    uint8_t padE8[0x18];
    ExtraDataList* spExtraList;

    // src: PC_PDB_2019 0x14047e460
    void SetCurrentCharge(float afVal);
};

void TESObjectREFR::SetCurrentCharge(float afVal) {
    if (dynamic_cast<TESEnchantableForm*>(pObjectReference)) {
        float baseCharge = static_cast<float>(FUN_140150610(pObjectReference, spExtraList));
        BSExtraData* extra = spExtraList->GetByType(0x28);
        if (extra) {
            if (afVal == baseCharge) {
                FUN_140046150(spExtraList, extra, true);
            } else {
                extra->fCharge = afVal;
            }
        } else if (afVal != baseCharge) {
            FUN_140087160(spExtraList, afVal);
        }
    }
}
}   // namespace f4m_14047e460

// @f4 0x14047e610
namespace f4m_14047e610 {
class TESObjectLIGH;

// src: RTTI
class ExtraDataList {
public:
    float GetRadius() const;
};

// src: RTTI
class TESForm {
public:
    enum FormType {
        kFormType_LIGH = 0x22,   // src: modding community
        kFormType_STAT = 0x24,
        kFormType_PROJ = 0x33,
    };

    FormType GetFormType() const { return static_cast<FormType>(formType); }

    void* vtable;
    uint8_t unk08[0x10 - 0x08];
    uint32_t formFlags;
    uint32_t formID;
    uint8_t unk18[0x1a - 0x18];
    uint8_t formType;
    uint8_t unk1B[0x20 - 0x1b];
};

class TESBoundObject : public TESForm {
};

// src: RTTI
class TESObjectLIGH : public TESBoundObject {
public:
    uint8_t unk20[0x14c - 0x20];
    uint32_t radius;
};

// src: RTTI
class BGSProjectile : public TESBoundObject {
public:
    uint8_t unk20[0xd0 - 0x20];
    TESObjectLIGH* light;
};

// src: PC_PDB_2019
struct LOADED_REF_DATA {
    uint8_t unk00[0x1c];
    float fRadius;   // cached radius; negative until computed
};

// src: PC_PDB_2019
struct OBJ_REFR {
    uint8_t unk00[0x20];
    TESBoundObject* objectReference;
    uint8_t unk28[0x30 - 0x28];
};

inline bool IsNearZero(float value, float epsilon)
{
    if (value > 0.0f) {
        return value < epsilon;
    }
    return -value < epsilon;
}

extern TESBoundObject* DAT_1459d6f30;
extern int DAT_143730328;

// src: PC_PDB_2019 (layout)
class TESObjectREFR : public TESForm {
public:
    bool HasRadiusOverride() const { return (formFlags >> 13) & 1; }

    float GetRadius() const;
    bool IsMarker() const;

    uint8_t unk20[0xb8 - 0x20];
    void* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    void* pInventoryList;
    ExtraDataList* spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

// src: PC_PDB_2019 0x14047e610
float TESObjectREFR::GetRadius() const
{
    if (pLoadedData && pLoadedData->fRadius >= 0.0f) {
        return pLoadedData->fRadius;
    }
    float radius = 0.0f;
    if (IsMarker() && HasRadiusOverride()) {
        radius = spExtraList->GetRadius();
    }
    TESBoundObject* base = data.objectReference;
    switch (base->GetFormType()) {
    case kFormType_LIGH: {
        uint32_t lightRadius = static_cast<TESObjectLIGH*>(base)->radius;
        radius = spExtraList->GetRadius() + static_cast<float>(lightRadius);
        break;
    }
    case kFormType_STAT:
        if (base == DAT_1459d6f30) {
            radius = spExtraList->GetRadius();
            if (IsNearZero(radius, 0.001f)) {
                radius = static_cast<float>(DAT_143730328);
            }
        }
        break;
    case kFormType_PROJ: {
        TESObjectLIGH* light = static_cast<BGSProjectile*>(base)->light;
        if (light) {
            radius = static_cast<float>(light->radius);
        } else {
            radius = 0.0f;
        }
        radius += spExtraList->GetRadius();
        break;
    }
    }
    if (pLoadedData) {
        pLoadedData->fRadius = radius;
    }
    return radius;
}
}   // namespace f4m_14047e610

// @f4 0x14047e920
namespace f4m_14047e920 {
extern float DAT_142c48d68; // the "no value" marker

float FUN_140092660(void* value);

// src: reasoned
struct Form_14047e920
{
    uint8_t unk00[0x1A];
    uint8_t formType; // 0x1A
};

// src: reasoned
struct Owner_14047e920
{
    float FUN_14047e920(float base);

    uint8_t         unk000[0xE0];
    Form_14047e920* form;   // 0xE0
    uint8_t         unk0E8[0x18];
    void*           value;  // 0x100
};

// For form type 0x22, adds the owner's value to the base (keeping the "no value" marker); otherwise the base.
float Owner_14047e920::FUN_14047e920(float base)
{
    if (form->formType == 0x22)
    {
        float v = FUN_140092660(value);
        if (v == DAT_142c48d68)
            return DAT_142c48d68;
        return v + base;
    }
    return base;
}
}   // namespace f4m_14047e920

// @f4 0x14047e9e0
namespace f4m_14047e9e0 {
// src: PDB 1.10.155
struct TESForm
{
    uint8_t pad00[0x1a];
    uint8_t cFormType;
};

// src: PDB 1.10.155
struct __declspec(align(16)) OBJ_REFR
{
    uint8_t pad00[0x20];        // Angle, Location
    TESForm* pObjectReference;
};

struct ExtraDataList
{
    float GetLightEndDistanceCap() const;
};

// src: PDB 1.10.155
struct TESObjectREFR
{
    uint8_t pad00[0xb8];
    void* pParentCell;
    OBJ_REFR data;
    uint8_t padF0[0x10];        // pLoadedData, pInventoryList
    ExtraDataList* spExtraList;

    float GetRadius() const;
    float GetEndDistanceCap() const;
};

// src: PC_PDB_2019 0x14047e9e0
float TESObjectREFR::GetEndDistanceCap() const
{
    float result = 0.0f;
    if (data.pObjectReference->cFormType == 34)
    {
        result = spExtraList->GetLightEndDistanceCap();
        if (result == 0.0f)
            result = GetRadius();
    }
    return result;
}
}   // namespace f4m_14047e9e0

// @f4 0x14047ead0
namespace f4m_14047ead0 {
float FUN_140092cf0(void* source);

// The data the value is read from.
struct Item
{
    uint8_t unk00[0x1a];
    uint8_t kind;    // 0x1a: only kind 0x22 carries a value
    uint8_t unk1b[0x160 - 0x1b];
    float value;     // 0x160
};

// The actor that owns the item and the value source.
struct Holder
{
    uint8_t unk00[0xe0];
    Item* item;      // 0xe0
    uint8_t unkE8[0x100 - 0xe8];
    void* source;    // 0x100
};

// The value of an item of the expected kind, 0.0f for any other kind and when
// the source reports none.
float FUN_14047ead0(Holder* self)
{
    float result = 0.0f;
    if (self->item->kind == 0x22)
    {
        result = FUN_140092cf0(self->source);
        if (result == 0.0f)
            result = self->item->value;
    }
    return result;
}
}   // namespace f4m_14047ead0

// @f4 0x14047ec50
namespace f4m_14047ec50 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock* lock);  // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock* lock;
};

// An extra-data entry holding one float.
struct FloatExtraData {
    void* vftable;   // 00
    void* next;      // 08
    uint8_t type;    // 10
    char pad11[7];
    float value;     // 18
};

struct ExtraDataEntries {
    void* head;
};

// The extra-data list of a reference: entries, then their lock.
struct ExtraDataList {
    void* vftable;              // 00
    ExtraDataEntries entries;   // 08
    char pad10[0x10];
    ReadWriteLock lock;         // 20

    inline FloatExtraData* GetByType(uint8_t type);
};
// Find the entry of a type.
FloatExtraData* FUN_140080680(ExtraDataEntries* entries, uint8_t type) throw();

// Find the entry of a type under the read lock.
inline FloatExtraData* ExtraDataList::GetByType(uint8_t type)
{
    ReadLockGuard guard(&lock);
    return FUN_140080680(&entries, type);
}
// Remove an entry (and free it).
void FUN_140046150(ExtraDataList* list, FloatExtraData* entry, bool free);
// Add a float entry of type 0x27.
void FUN_140087090(ExtraDataList* list, float value);

// The base object of a reference; form type 0x22 carries a default for the value.
struct BaseObject {
    char pad00[0x1a];
    uint8_t formType;  // 1A
    char pad1b[0x12d];
    int32_t defaultValue;  // 148
};

struct ObjectReference {
    char pad00[0xe0];
    BaseObject* baseObject;  // E0
    char padE8[0x18];
    ExtraDataList* extraList;  // 100

    void FUN_14047ec50(float value);
};


// Store `value` in the reference's type-0x27 extra data; drop the entry when it equals the base object's default.
void ObjectReference::FUN_14047ec50(float value)
{
    BaseObject* base = baseObject->formType == 0x22 ? baseObject : NULL;
    if (base == NULL)
    {
        return;
    }
    FloatExtraData* extra = extraList->GetByType(0x27);
    if (extra != NULL)
    {
        if (value == static_cast<float>(base->defaultValue))
        {
            FUN_140046150(extraList, extra, true);
        }
        else
        {
            extra->value = value;
        }
    }
    else if (value != static_cast<float>(base->defaultValue))
    {
        FUN_140087090(extraList, value);
    }
}
}   // namespace f4m_14047ec50
