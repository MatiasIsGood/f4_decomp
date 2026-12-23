// src/f4staging/f4blk_140a00000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140a03020
namespace f4m_140a03020 {
struct HUDItem;
struct HUDItemTable;

extern HUDItemTable* DAT_1458d0898;

HUDItem* FUN_140ae5ca0(HUDItemTable* table);
bool FUN_142043830(HUDItemTable* table, HUDItemTable* screenData);
void FUN_140ae5bc0(HUDItem* item, bool value);
void FUN_140ae5c10(HUDItem* item);

struct HUDItem {
    uint8_t padding[0x4c];
    bool enabled;
};

struct HUDItemTable {
};

struct HUDScreenModel {
    uint8_t padding[0x10];
    HUDItemTable data;
};

// HUDScreenModel virtual function slot 1: refresh the highlighted item state.
int FUN_140a03020(HUDScreenModel* self)
{
    HUDItemTable* data = &self->data;
    HUDItem* item = FUN_140ae5ca0(data);
    if (item == nullptr)
        return 0;
    bool state = FUN_142043830(DAT_1458d0898, data);
    if (state == item->enabled)
        return 0;
    if (state)
        FUN_140ae5bc0(item, false);
    else
        FUN_140ae5c10(item);
    return 0;
}
}   // namespace f4m_140a03020

// @f4 0x140a030a0
namespace f4m_140a030a0 {
struct HUDScreenModel;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct HUDScreenModel
{
    uint8_t pad0[0x10];
    unsigned char m10;
    uint8_t pad11[0x7];
    Object2* m18;
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual Object4* vf4();
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
    uint8_t padc[0x54];
    float m60;
    float m64;
    float m68;
};

struct Object5
{
    uint8_t pad0[0x48];
    float m48;
    uint8_t pad4c[0x7];
    unsigned char m53;
};

struct StackObj20
{
    float m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    int m18;
};

extern "C" float DAT_14375abe8;
extern "C" float DAT_14375ac00;
extern "C" float DAT_14375ac18;
extern "C" float DAT_143782628;
extern "C" void* DAT_14375aba0;
extern "C" void* DAT_14375abb8;
extern "C" void* DAT_14375abd0;
extern "C" Object5* FUN_140ae5ca0(void*);
extern "C" void FUN_140ae5eb0(Object5*, int);
extern "C" void FUN_140ae5ec0(Object5*, Object4*);
extern "C" void FUN_140ae6350(Object5*, void*, void*);
extern "C" void FUN_140ae63d0(Object5*, int);
extern "C" void FUN_140ae6420(Object5*, int, int, void*);
extern "C" void FUN_140ae6470(Object5*, int);
extern "C" void FUN_141ba3be0(Object4*, void*);

void FUN_140a030a0(HUDScreenModel* apThis)
{
    StackObj20 data;
    Object4* result = (Object4*)apThis->m18->m20->vf4();
    if (result != 0)
    {
        _InterlockedIncrement((long*)&result->m8);
    }
    float value0 = DAT_14375abe8;
    float value1 = DAT_14375ac00;
    float value2 = DAT_14375ac18;
    result->m60 = value0;
    result->m64 = value1;
    result->m68 = value2;
    data.m8 = 0;
    data.m10 = 0;
    data.m18 = 0;
    data.m0 = 0.0f;
    FUN_141ba3be0(result, &data);
    Object5* renderer = FUN_140ae5ca0(&apThis->m10);
    FUN_140ae5ec0(renderer, result);
    FUN_140ae6420(renderer, 2, 0, DAT_14375abb8);
    FUN_140ae6350(renderer, DAT_14375aba0, DAT_14375abd0);
    FUN_140ae6470(renderer, 2);
    renderer->m53 = 1;
    FUN_140ae5eb0(renderer, 0);
    renderer->m48 = DAT_143782628;
    FUN_140ae63d0(renderer, 1);
    long count0 = _InterlockedDecrement((long*)&result->m8);
    if (count0 == 0)
    {
        result->vf1();
    }
}
}   // namespace f4m_140a030a0

// @f4 0x140a03250
namespace f4m_140a03250 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a02f50(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a03250(void* apArg1, int apArg2)
{
    FUN_140a02f50(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a03250

// @f4 0x140a03350
namespace f4m_140a03350 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a03350(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a03350

// @f4 0x140a033a0
namespace f4m_140a033a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a033a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a033a0

// @f4 0x140a03580
namespace f4m_140a03580 {
extern uint8_t DAT_142d13688[];
extern uint8_t DAT_142d136a0[];
extern uint8_t DAT_142d136b8[];
extern uint8_t DAT_142d136d8[];
extern uint8_t DAT_142d13760[];
extern uint8_t DAT_142d13778[];
extern uint64_t DAT_145a601b8;
extern uint64_t DAT_145a601c0;
extern void FUN_140a05030(uint64_t);
extern void FUN_140a066c0(uint64_t, uint64_t);
extern void FUN_140a06860(uint64_t, uint64_t);
extern void FUN_141b41e60(uint64_t);
extern void FUN_1420f16d0(uint64_t);

void FUN_140a03580(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142d136d8);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142d13760);
  argument1[0x81] = reinterpret_cast<uint64_t>(DAT_142d13778);
  if (DAT_145a601b8 != 0) {
    FUN_140a066c0((uint64_t)(DAT_145a601b8 + 0x10), (uint64_t)(argument1 + 0x81));
  }
  FUN_1420f16d0((uint64_t)(argument1 + 0x85));
  argument1[0x82] = reinterpret_cast<uint64_t>(DAT_142d136b8);
  if (DAT_145a601c0 != 0) {
    FUN_140a06860((uint64_t)(DAT_145a601c0 + 0x10), (uint64_t)(argument1 + 0x82));
  }
  if (*(char *)((int64_t)argument1 + 0x419) != '\0') {
    *(uint8_t *)((int64_t)argument1 + 0x419) = 0;
  }
  argument1[0x82] = reinterpret_cast<uint64_t>(DAT_142d136a0);
  argument1[0x81] = reinterpret_cast<uint64_t>(DAT_142d13688);
  FUN_141b41e60((uint64_t)(argument1 + 0x7e));
  FUN_141b41e60((uint64_t)(argument1 + 0x7d));
  FUN_141b41e60((uint64_t)(argument1 + 0x7c));
  FUN_1420f16d0((uint64_t)(argument1 + 0x66));
  FUN_140a05030((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140a03580

// @f4 0x140a03680
namespace f4m_140a03680 {
class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

class PlayerCharacter
{
public:
    uint8_t uiFormHeader[0x58];
    ActorValueOwner kActorValueOwner;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    uint8_t uiEarlierValues[0x1E0];
    ActorValueInfo* pActionPoints;
};

extern PlayerCharacter* DAT_145aa4388;
extern float DAT_14372c528;

class HUDMeterBase
{
public:
    virtual ~HUDMeterBase();

protected:
    void SetBackgroundPercent(float afPercent);
};

class HUDMeter : public HUDMeterBase
{
protected:
    virtual void UpdateDisplayObject();
};

class HUDActorValueMeterBase : public HUDMeter
{
};

class HUDActionPointMeter : public HUDActorValueMeterBase
{
private:
    virtual void UpdateDisplayObject();
};

// src: PC_PDB_2019 0x140a03680
// Shows the player's current action points as a percentage of the maximum.
void HUDActionPointMeter::UpdateDisplayObject()
{
    PlayerCharacter* pPlayer = DAT_145aa4388;
    const float fMaxActionPoints = DAT_14372c528;
    const ActorValueInfo& rActionPoints = *ActorValue::QInstance().pActionPoints;
    const float fFraction = pPlayer->kActorValueOwner.GetActorValue(rActionPoints) / fMaxActionPoints;
    const float fClamped = fFraction > 1.0f ? 1.0f : (fFraction >= 0.0f ? fFraction : 0.0f);
    SetBackgroundPercent(fClamped * 100.0f);
    HUDMeter::UpdateDisplayObject();
}
}   // namespace f4m_140a03680

// @f4 0x140a03710
namespace f4m_140a03710 {
// addr: 0x140a03710
// src: public symbol name, PC_PDB_2019 0x140a03710
// HUDActionPointMeter::CanBeVisible; the base visibility test is HUDComponentBase::Impl_IsVisible.

class HUDActionPointMeter_140a03710
{
public:
    bool FUN_140a03710();

    char base[0x418];
    bool showingWideSubtitles;
    bool subtitlesActive;
    char pad[2];
    BSSpinLock dataLock;
};

bool FUN_140a22db0(HUDActionPointMeter_140a03710* self);

// Reads the subtitle state under the data lock; expanded in place in the caller.
static inline bool IsHiddenByWideSubtitles(HUDActionPointMeter_140a03710* self)
{
    BSAutoLock<BSSpinLock> locker(self->dataLock);
    bool hidden = false;
    if (self->subtitlesActive)
    {
        hidden = self->showingWideSubtitles == true;
    }
    return hidden;
}

bool HUDActionPointMeter_140a03710::FUN_140a03710()
{
    return FUN_140a22db0(this) && !IsHiddenByWideSubtitles(this);
}
}   // namespace f4m_140a03710

// @f4 0x140a03900
namespace f4m_140a03900 {
extern float DAT_142c48d60;

class AnimationGraph;
void FUN_1420f1d90(void* channel, int32_t channels, float value);

struct FaceAnimation {
    void FUN_140a03900();

    uint8_t unk00[0xf8];
    uint8_t eyes[0xb0];
    uint8_t brows[0xb0];
    uint8_t mouth[0xb0];
    void* jaw;
    uint8_t unk310[0x118];
    uint8_t phonemes[8];
};

// Resets every face channel to the default value.
void FaceAnimation::FUN_140a03900() {
    float value = DAT_142c48d60;
    FUN_1420f1d90(eyes, 2, value);
    FUN_1420f1d90(brows, 2, value);
    FUN_1420f1d90(mouth, 2, value);
    FUN_1420f1d90(phonemes, 5, value);
    FUN_1420f1d90(jaw, 5, value);
}
}   // namespace f4m_140a03900

// @f4 0x140a03990
namespace f4m_140a03990 {
extern void* DAT_145aa4388;
void FUN_140df7770(void*);

void FUN_140a03990()
{
    FUN_140df7770(DAT_145aa4388);
}
}   // namespace f4m_140a03990

// @f4 0x140a039b0
namespace f4m_140a039b0 {
struct ActionPointMeter {
    char base[0x4d8];
    bool disabled;
};

struct HudMode;
extern HudMode* DAT_145a601b0;
extern bool FUN_140a22db0(ActionPointMeter*);
extern bool FUN_14127aa80(HudMode*);

bool FUN_140a039b0(ActionPointMeter* meter)
{
    if (!meter->disabled && (FUN_140a22db0(meter) || FUN_14127aa80(DAT_145a601b0)))
        return true;
    return false;
}
}   // namespace f4m_140a039b0

// @f4 0x140a039f0
namespace f4m_140a039f0 {
struct HUDActionPointMeter {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual bool ShouldRefresh();

    char unknown[0x4d0];
    bool needsRefresh;

    void FUN_140a039f0();
};

void FUN_140a0dd90(HUDActionPointMeter* meter);

void HUDActionPointMeter::FUN_140a039f0()
{
    FUN_140a0dd90(this);
    if (ShouldRefresh()) {
        needsRefresh = true;
    }
}
}   // namespace f4m_140a039f0

// @f4 0x140a03a20
namespace f4m_140a03a20 {
struct ActionPointMeter;
struct ActionPointSource {
    void* owner;
    void* values;
};

extern ActionPointSource* FUN_14006b1f0(ActionPointMeter*);
extern float FUN_140a0da30(void* values);
extern void FUN_140a4e680(ActionPointMeter*, bool);
extern const float DAT_142c4b7a8;

void FUN_140a03a20(ActionPointMeter* meter, bool forceVisible)
{
    bool visible = forceVisible || !(FUN_140a0da30(FUN_14006b1f0(meter)->values) >= DAT_142c4b7a8);
    FUN_140a4e680(meter, visible);
}
}   // namespace f4m_140a03a20

// @f4 0x140a03a70
namespace f4m_140a03a70 {
// src: reasoned name. The fields this function touches.
struct Record_140a03a70 {
    char unk0[0xd0];
    bool flag;  // d0
};

// src: reasoned name. Clears the flag at +0xd0 and returns 0.
uint32_t FUN_140a03a70(Record_140a03a70* record)
{
    record->flag = false;
    return 0;
}
}   // namespace f4m_140a03a70

// @f4 0x140a03a80
namespace f4m_140a03a80 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& FUN_140a03a80(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::FUN_140a03a80(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140a03a80

// @f4 0x140a03a90
namespace f4m_140a03a90 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a03a90(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a03a90

// @f4 0x140a03b10
namespace f4m_140a03b10 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a03b10(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a03b10

// @f4 0x140a03ba0
namespace f4m_140a03ba0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a03ba0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a03ba0

// @f4 0x140a03bf0
namespace f4m_140a03bf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a03bf0(ManagedObject* const& object)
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
}   // namespace f4m_140a03bf0

// @f4 0x140a03c70
namespace f4m_140a03c70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a03c70(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a03c70

// @f4 0x140a03c90
namespace f4m_140a03c90 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a03c90(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a03c90

// @f4 0x140a03d80
namespace f4m_140a03d80 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a03d80(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a03d80

// @f4 0x140a03dd0
namespace f4m_140a03dd0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a03dd0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a03dd0

// @f4 0x140a03e20
namespace f4m_140a03e20 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a03e20(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a03e20

// @f4 0x140a03e70
namespace f4m_140a03e70 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a03e70(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a03e70

// @f4 0x140a03ec0
namespace f4m_140a03ec0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a03ec0(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a03ec0

// @f4 0x140a03f10
namespace f4m_140a03f10 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a03f10(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a03f10

// @f4 0x140a03f60
namespace f4m_140a03f60 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a04800(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a601d0;   // the static object
extern LazyResult* DAT_145a601b8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a03f60(LazyArgument* argument)
{
    if (!DAT_145a601b8) {
        DAT_145a601b8 = FUN_140a04800(&DAT_145a601d0, argument);
    }
}
}   // namespace f4m_140a03f60

// @f4 0x140a03f90
namespace f4m_140a03f90 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a048b0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a602b0;   // the static object
extern LazyResult* DAT_145a601c8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a03f90(LazyArgument* argument)
{
    if (!DAT_145a601c8) {
        DAT_145a601c8 = FUN_140a048b0(&DAT_145a602b0, argument);
    }
}
}   // namespace f4m_140a03f90

// @f4 0x140a03fc0
namespace f4m_140a03fc0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a04960(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60240;   // the static object
extern LazyResult* DAT_145a601c0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a03fc0(LazyArgument* argument)
{
    if (!DAT_145a601c0) {
        DAT_145a601c0 = FUN_140a04960(&DAT_145a60240, argument);
    }
}
}   // namespace f4m_140a03fc0

// @f4 0x140a03ff0
namespace f4m_140a03ff0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a04800(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a601d0;   // the static object
extern LazyResult* DAT_145a601b8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a03ff0(LazyArgument* argument)
{
    if (!DAT_145a601b8) {
        DAT_145a601b8 = FUN_140a04800(&DAT_145a601d0, argument);
    }
}
}   // namespace f4m_140a03ff0
