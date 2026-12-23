// src/f4staging/f4blk_140a00000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a0e080
namespace f4m_140a0e080 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a0e080 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a0e080 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a0e080* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140a0e080* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140a0e080(void* context, Entry140a0e080** item)
{
    EntryManager140a0e080* manager = DAT_1438ccfd0;
    Entry140a0e080* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a0e080

// @f4 0x140a0e0d0
namespace f4m_140a0e0d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a0e0d0(ManagedObject* const& object)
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
}   // namespace f4m_140a0e0d0

// @f4 0x140a0e150
namespace f4m_140a0e150 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a0e150(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a0e150

// @f4 0x140a0e170
namespace f4m_140a0e170 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a0e170(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a0e170

// @f4 0x140a0e1a0
namespace f4m_140a0e1a0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140a0e1a0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140a0e1a0(PointerArray_140a0e1a0* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140a0e1a0

// @f4 0x140a0e200
namespace f4m_140a0e200 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

// First base of the meter: 0x28 bytes with its own vtable.
struct MeterPrimaryBase140a0e200 {
    virtual void Unk00();
    uint8_t unk08[0x20];
};

// Second base of the meter at +0x28; the callback base keeps a pointer to it.
struct MeterCallbackTarget140a0e200 {
    uint64_t unk00;
};

// src: RTTI
class HUDActorValueMeterBase : public MeterPrimaryBase140a0e200, public MeterCallbackTarget140a0e200 {
};

// Shared part of every bound callback; built by its own constructor.
struct FunctionBase140a0e200 {
    uint8_t unk08[0x18];
};

void FUN_1420f0490(void* function, MeterCallbackTarget140a0e200* target, void* arg1, void* arg2);

// A member function of an object, called back later.  src: RTTI (class key)
template <class T>
class BSTFunction : public FunctionBase140a0e200 {
public:
    typedef void (T::*Method)();

    BSTFunction(T* object, Method method) : method(method), object(object) {}
    virtual void Invoke();

    Method method;
    T* object;
};

typedef BSTFunction<HUDActorValueMeterBase> MeterFunction140a0e200;

// Builds the shared part with its constructor, then the bound method on top of it.
inline MeterFunction140a0e200* ConstructMeterFunction140a0e200(void* memory, HUDActorValueMeterBase* meter, MeterFunction140a0e200::Method method, void* arg1, void* arg2)
{
    FUN_1420f0490(memory, meter, arg1, arg2);
    return new (memory) MeterFunction140a0e200(meter, method);
}

// Array of the meter's bound callbacks.
struct MeterFunctionArray140a0e200 : BSTArrayHeapAllocator, BSTArrayBase {
    // Appends one callback pointer.
    void PushBack(MeterFunction140a0e200* function)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(MeterFunction140a0e200*));
        if (index != 0xFFFFFFFF)
            new (static_cast<MeterFunction140a0e200**>(data) + index) MeterFunction140a0e200*(function);
    }

    void FUN_140a0e200(HUDActorValueMeterBase* meter, MeterFunction140a0e200::Method method, void* arg1, void* arg2);
};

// Binds a method of the meter into a new callback and appends it to the array (a null entry when allocation fails).
void MeterFunctionArray140a0e200::FUN_140a0e200(HUDActorValueMeterBase* meter, MeterFunction140a0e200::Method method, void* arg1, void* arg2)
{
    void* memory = FUN_141b0efd0(GetMemoryManager(), sizeof(MeterFunction140a0e200), 0, false);
    MeterFunction140a0e200* function = memory ? ConstructMeterFunction140a0e200(memory, meter, method, arg1, arg2) : 0;
    PushBack(function);
}
}   // namespace f4m_140a0e200

// @f4 0x140a0e330
namespace f4m_140a0e330 {
extern uint8_t DAT_142d13e78[];
void FUN_1420f0490(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t *
FUN_140a0e330(uint64_t *argument1,int64_t argument2,uint64_t *argument3,uint64_t argument4,
             uint64_t argument5)

{
  int64_t value1;
  
  value1 = argument2;
  if (argument2 != 0) {
    value1 = argument2 + 0x28;
  }
  FUN_1420f0490((uint64_t)(argument1),(uint64_t)(value1),(uint64_t)(argument4),(uint64_t)(argument5));
  *argument1 = (uint64_t)DAT_142d13e78;
  argument1[4] = *argument3;
  argument1[5] = argument3[1];
  argument1[6] = argument2;
  return argument1;
}
}   // namespace f4m_140a0e330

// @f4 0x140a0e3c0
namespace f4m_140a0e3c0 {
extern const void* const DAT_142d13e78[];
void FUN_1420f0560(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTFunctionOfHUDActorValueMeterBase; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTFunctionOfHUDActorValueMeterBase(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d13e78;
    FUN_1420f0560(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a0e3c0

// @f4 0x140a0e420
namespace f4m_140a0e420 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (HUDActorValueMeterBase), seen only as the parts its destructor destroys.
struct HUDActorValueMeterBaseView {
    char unk000[0x330];
    char part330[8];  // 330
    char unk338[0xa8];
    char part3E0[8];  // 3E0
    char part3E8[8];  // 3E8
    char part3F0[8];  // 3F0
};

void FUN_141b41e60(void* part);  // destroys a member
void FUN_1420f16d0(void* part);  // destroys a member
void FUN_140a05030(void* object);  // a base part's destructor

// src: RTTI (slot 0 of HUDActorValueMeterBase's vtable: its scalar deleting destructor, written out). Destroys the member at +0x3f0, the member at +0x3e8, the member at +0x3e0, the member at +0x330, the base part,
// then returns the memory to the engine heap when bit 0 of flags is set.
void* FUN_140a0e420(HUDActorValueMeterBaseView* object, unsigned int flags)
{
    FUN_141b41e60(object->part3F0);
    FUN_141b41e60(object->part3E8);
    FUN_141b41e60(object->part3E0);
    FUN_1420f16d0(object->part330);
    FUN_140a05030(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140a0e420

// @f4 0x140a0e4b0
namespace f4m_140a0e4b0 {
struct VirtualTable_140a0e4b0
{
    void* unk00;   
    void* unk08;   
    void* unk10;   
    void* unk18;   
    void* unk20;   
    int32_t unk28;   
    void* unk30;   
};

void FUN_140a0e4b0(void* self)
{
    VirtualTable_140a0e4b0* vtable = static_cast<VirtualTable_140a0e4b0*>(self);
    void (*func)(void*) = static_cast<void (*)(void*)>(vtable->unk20);
    func(static_cast<char*>(vtable->unk30) + vtable->unk28);
}
}   // namespace f4m_140a0e4b0

// @f4 0x140a0e4c0
namespace f4m_140a0e4c0 {
// An object that holds a handle-like value at +0x18 (its earlier fields are not known here).
struct HandleOwner_140a0e4c0
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* m_handle;  // 18

	bool FUN_140a0e4c0(void* const& a_handle) const;
};

// Whether the value held at +0x18 equals the one passed by reference.
bool HandleOwner_140a0e4c0::FUN_140a0e4c0(void* const& a_handle) const
{
	return m_handle == a_handle;
}
}   // namespace f4m_140a0e4c0

// @f4 0x140a0e4d0
namespace f4m_140a0e4d0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140a0e4d0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140a0e4d0

// @f4 0x140a0e4f0
namespace f4m_140a0e4f0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140a0e4f0(void **item);
};

bool HolderStub::FUN_140a0e4f0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140a0e4f0

// @f4 0x140a0e6a0
namespace f4m_140a0e6a0 {
template <class T> struct BSTOptional {
  T value;
  bool engaged;
  BSTOptional() : engaged(false) {}
  void set(const T &v) {
    if (engaged)
      value = v;
    else {
      value = v;
      engaged = true;
    }
  }
};
template <class T, class Inputs> struct LazyValue {
  BSTOptional<T> cached;
  Inputs inputs;
  explicit LazyValue(const Inputs &dependencies) : inputs(dependencies) {}
};

struct AmmoCounts {
  unsigned clip, reserve;
};
template <class T> struct EventData {
  struct {
    T value;
    bool engaged;
  } current;
  bool received;
};
enum WEAPON_STATE : unsigned;
enum CrosshairMode : unsigned;
class HUDComponentBase {
public:
  virtual void UpdateDisplayObject();
  bool IsWidgetDisplayEnabled() const;
  void EnableWidgetDisplayMS(unsigned);
  char componentState[0xf0];
};
class BSGFxDisplayObject {
public:
  bool SetText(const char *);
  char displayState[0x50];
};
class HUDAmmoCounter : public HUDComponentBase {
protected:
  virtual void UpdateDisplayObject();
  BSGFxDisplayObject ClipCount_tf, ReserveCount_tf;
  BSTOptional<unsigned> CurrentClipCount, CurrentReserveCount;
  BSTOptional<CrosshairMode> CurrentCrosshairMode;
  BSTOptional<WEAPON_STATE> CurrentWeaponState;
};
extern void FUN_140a22ce0(HUDComponentBase *);
extern SettingT<INISettingCollection> uAmmoCounterFadeTimeMS;
extern const char DAT_142c4bb83[];

struct FixedText {
  char buffer[64];
  char *data;
  unsigned short length, capacity;
  FixedText() : data(0), length(0), capacity(0) {}
  const char *c_str() const { return data ? data : DAT_142c4bb83; }
};
extern int FUN_140a18c60(FixedText *, const char *, ...);

struct AmmoEventInputs {
  HUDAmmoCounter *counter;
};
typedef LazyValue<EventData<AmmoCounts>, AmmoEventInputs> AmmoEvent;

struct AmmoEventReceivedInputs {
  AmmoEvent &ammoEvent;
};
typedef LazyValue<bool, AmmoEventReceivedInputs> AmmoEventReceived;

struct HasAmmoValueInputs {
  AmmoEvent &ammoEvent;
};
typedef LazyValue<bool, HasAmmoValueInputs> HasAmmoValue;

struct AmmoCountStructInputs {
  AmmoEvent &ammoEvent;
};
typedef LazyValue<AmmoCounts, AmmoCountStructInputs> AmmoCountStruct;

struct ClipAmmoInputs {
  AmmoCountStruct &ammoCountStruct;
};
typedef LazyValue<unsigned, ClipAmmoInputs> ClipAmmo;

struct ReserveAmmoInputs {
  AmmoCountStruct &ammoCountStruct;
};
typedef LazyValue<unsigned, ReserveAmmoInputs> ReserveAmmo;

struct PlayerOutOfAmmoInputs {
  HasAmmoValue &hasAmmoValue;
  ClipAmmo &clipAmmo;
  ReserveAmmo &reserveAmmo;
};
typedef LazyValue<bool, PlayerOutOfAmmoInputs> PlayerOutOfAmmo;

struct LimitedClipAmmoInputs {
  ClipAmmo &clipAmmo;
};
typedef LazyValue<unsigned, LimitedClipAmmoInputs> LimitedClipAmmo;

struct LimitedReserveAmmoInputs {
  ReserveAmmo &reserveAmmo;
};
typedef LazyValue<unsigned, LimitedReserveAmmoInputs> LimitedReserveAmmo;

struct WeaponReloadedInputs {
  HUDAmmoCounter *counter;
};
typedef LazyValue<bool, WeaponReloadedInputs> WeaponReloaded;

struct WeaponStateEventInputs {
  HUDAmmoCounter *counter;
};
typedef LazyValue<EventData<WEAPON_STATE>, WeaponStateEventInputs>
    WeaponStateEvent;

struct HasWeaponStateInputs {
  WeaponStateEvent &weaponStateEvent;
};
typedef LazyValue<bool, HasWeaponStateInputs> HasWeaponState;

struct WeaponStateInputs {
  WeaponStateEvent &weaponStateEvent;
};
typedef LazyValue<WEAPON_STATE, WeaponStateInputs> WeaponState;

struct CrosshairEventInputs {
  HUDAmmoCounter *counter;
};
typedef LazyValue<EventData<CrosshairMode>, CrosshairEventInputs>
    CrosshairEvent;

struct HasCrosshairModeInputs {
  CrosshairEvent &crosshairEvent;
};
typedef LazyValue<bool, HasCrosshairModeInputs> HasCrosshairMode;

struct NextCrosshairModeInputs {
  CrosshairEvent &crosshairEvent;
};
typedef LazyValue<CrosshairMode, NextCrosshairModeInputs> NextCrosshairMode;

struct ClipCountChangedInputs {
  HasAmmoValue &hasAmmoValue;
  HUDAmmoCounter *counter;
  LimitedClipAmmo &limitedClipAmmo;
};
typedef LazyValue<bool, ClipCountChangedInputs> ClipCountChanged;
extern bool FUN_140a0f3d0(ClipCountChangedInputs *);

struct TotalCountChangedInputs {
  HasAmmoValue &hasAmmoValue;
  HUDAmmoCounter *counter;
  LimitedReserveAmmo &limitedReserveAmmo;
};
typedef LazyValue<bool, TotalCountChangedInputs> TotalCountChanged;
extern bool FUN_140a0f4c0(TotalCountChangedInputs *);

struct WeaponStateChangedInputs {
  HasWeaponState &hasWeaponState;
  HUDAmmoCounter *counter;
  WeaponState &weaponState;
};
typedef LazyValue<bool, WeaponStateChangedInputs> WeaponStateChanged;
extern bool FUN_140a0f5b0(WeaponStateChangedInputs *);

struct CrosshairModeChangedInputs {
  HasCrosshairMode &hasCrosshairMode;
  HUDAmmoCounter *counter;
  NextCrosshairMode &nextCrosshairMode;
};
typedef LazyValue<bool, CrosshairModeChangedInputs> CrosshairModeChanged;
extern bool FUN_140a0f6a0(CrosshairModeChangedInputs *);

struct HasWeaponReticleInputs {
  HUDAmmoCounter *counter;
};
typedef LazyValue<bool, HasWeaponReticleInputs> HasWeaponReticle;

struct NextIsWeaponReticleInputs {
  NextCrosshairMode &nextCrosshairMode;
};
typedef LazyValue<bool, NextIsWeaponReticleInputs> NextIsWeaponReticle;

struct WeaponReticleStateChangedInputs {
  HUDAmmoCounter *counter;
  HasWeaponReticle &hasWeaponReticle;
  CrosshairModeChanged &crosshairModeChanged;
  NextIsWeaponReticle &nextIsWeaponReticle;
};
typedef LazyValue<bool, WeaponReticleStateChangedInputs>
    WeaponReticleStateChanged;

struct SuppressAmmoCounterInputs {
  HasAmmoValue &hasAmmoValue;
  HasCrosshairMode &hasCrosshairMode;
  HasWeaponState &hasWeaponState;
  WeaponState &weaponState;
  HUDAmmoCounter *counter;
};
typedef LazyValue<bool, SuppressAmmoCounterInputs> SuppressAmmoCounter;
extern bool FUN_140a0f930(SuppressAmmoCounterInputs *);

struct DisplayAndWeaponEvents {
  SuppressAmmoCounter &suppressAmmoCounter;
  AmmoEventReceived &ammoEventReceived;
  WeaponReloaded &weaponReloaded;
  WeaponStateChanged &weaponStateChanged;
};
struct ReticleAndAmmoState {
  WeaponReticleStateChanged &weaponReticleStateChanged;
  PlayerOutOfAmmo &playerOutOfAmmo;
  ClipCountChanged &clipCountChanged;
  TotalCountChanged &totalCountChanged;
};
struct RefreshTimerInputs {
  DisplayAndWeaponEvents display;
  ReticleAndAmmoState changes;
  RefreshTimerInputs(const DisplayAndWeaponEvents &events,
                     const ReticleAndAmmoState &state)
      : display(events), changes(state) {}
  RefreshTimerInputs(const RefreshTimerInputs &other)
      : display(other.display), changes(other.changes) {}
};
typedef LazyValue<bool, RefreshTimerInputs> RefreshTimer;
extern bool FUN_140a0fa70(RefreshTimerInputs *);

// src: PC_PDB_2019 0x140a0e6a0
void HUDAmmoCounter::UpdateDisplayObject() {
  AmmoEventInputs ammoEventInputs = {this};
  AmmoEvent ammoEvent(ammoEventInputs);
  AmmoEventReceivedInputs ammoEventReceivedInputs = {ammoEvent};
  AmmoEventReceived ammoEventReceived(ammoEventReceivedInputs);
  HasAmmoValueInputs hasAmmoValueInputs = {ammoEvent};
  HasAmmoValue hasAmmoValue(hasAmmoValueInputs);
  AmmoCountStructInputs ammoCountStructInputs = {ammoEvent};
  AmmoCountStruct ammoCountStruct(ammoCountStructInputs);
  ClipAmmoInputs clipAmmoInputs = {ammoCountStruct};
  ClipAmmo clipAmmo(clipAmmoInputs);
  ReserveAmmoInputs reserveAmmoInputs = {ammoCountStruct};
  ReserveAmmo reserveAmmo(reserveAmmoInputs);
  PlayerOutOfAmmoInputs playerOutOfAmmoInputs = {hasAmmoValue, clipAmmo,
                                                 reserveAmmo};
  PlayerOutOfAmmo playerOutOfAmmo(playerOutOfAmmoInputs);
  LimitedClipAmmoInputs limitedClipAmmoInputs = {clipAmmo};
  LimitedClipAmmo limitedClipAmmo(limitedClipAmmoInputs);
  LimitedReserveAmmoInputs limitedReserveAmmoInputs = {reserveAmmo};
  LimitedReserveAmmo limitedReserveAmmo(limitedReserveAmmoInputs);
  WeaponReloadedInputs weaponReloadedInputs = {this};
  WeaponReloaded weaponReloaded(weaponReloadedInputs);
  WeaponStateEventInputs weaponStateEventInputs = {this};
  WeaponStateEvent weaponStateEvent(weaponStateEventInputs);
  HasWeaponStateInputs hasWeaponStateInputs = {weaponStateEvent};
  HasWeaponState hasWeaponState(hasWeaponStateInputs);
  WeaponStateInputs weaponStateInputs = {weaponStateEvent};
  WeaponState weaponState(weaponStateInputs);
  CrosshairEventInputs crosshairEventInputs = {this};
  CrosshairEvent crosshairEvent(crosshairEventInputs);
  HasCrosshairModeInputs hasCrosshairModeInputs = {crosshairEvent};
  HasCrosshairMode hasCrosshairMode(hasCrosshairModeInputs);
  NextCrosshairModeInputs nextCrosshairModeInputs = {crosshairEvent};
  NextCrosshairMode nextCrosshairMode(nextCrosshairModeInputs);
  ClipCountChangedInputs clipCountChangedInputs = {hasAmmoValue, this,
                                                   limitedClipAmmo};
  ClipCountChanged clipCountChanged(clipCountChangedInputs);
  clipCountChanged.cached.set(FUN_140a0f3d0(&clipCountChanged.inputs));
  TotalCountChangedInputs totalCountChangedInputs = {hasAmmoValue, this,
                                                     limitedReserveAmmo};
  TotalCountChanged totalCountChanged(totalCountChangedInputs);
  totalCountChanged.cached.set(FUN_140a0f4c0(&totalCountChanged.inputs));
  WeaponStateChangedInputs weaponStateChangedInputs = {hasWeaponState, this,
                                                       weaponState};
  WeaponStateChanged weaponStateChanged(weaponStateChangedInputs);
  weaponStateChanged.cached.set(FUN_140a0f5b0(&weaponStateChanged.inputs));
  CrosshairModeChangedInputs crosshairModeChangedInputs = {
      hasCrosshairMode, this, nextCrosshairMode};
  CrosshairModeChanged crosshairModeChanged(crosshairModeChangedInputs);
  crosshairModeChanged.cached.set(FUN_140a0f6a0(&crosshairModeChanged.inputs));
  {
    HasWeaponReticleInputs hasWeaponReticleInputs = {this};
    HasWeaponReticle hasWeaponReticle(hasWeaponReticleInputs);
    NextIsWeaponReticleInputs nextIsWeaponReticleInputs = {nextCrosshairMode};
    NextIsWeaponReticle nextIsWeaponReticle(nextIsWeaponReticleInputs);
    WeaponReticleStateChangedInputs weaponReticleStateChangedInputs = {
        this, hasWeaponReticle, crosshairModeChanged, nextIsWeaponReticle};
    WeaponReticleStateChanged weaponReticleStateChanged(
        weaponReticleStateChangedInputs);
    SuppressAmmoCounterInputs suppressAmmoCounterInputs = {
        hasAmmoValue, hasCrosshairMode, hasWeaponState, weaponState, this};
    SuppressAmmoCounter suppressAmmoCounter(suppressAmmoCounterInputs);
    DisplayAndWeaponEvents display = {suppressAmmoCounter, ammoEventReceived,
                                      weaponReloaded, weaponStateChanged};
    ReticleAndAmmoState changes = {weaponReticleStateChanged, playerOutOfAmmo,
                                   clipCountChanged, totalCountChanged};
    RefreshTimerInputs refreshTimerInputs(display, changes);
    RefreshTimer refreshTimer(refreshTimerInputs);
    suppressAmmoCounter.cached.set(FUN_140a0f930(&suppressAmmoCounter.inputs));
    if (suppressAmmoCounter.cached.value && IsWidgetDisplayEnabled())
      FUN_140a22ce0(this);
    if (FUN_140a0fa70(&refreshTimer.inputs))
      EnableWidgetDisplayMS(uAmmoCounterFadeTimeMS.uValue.u);
  }
  if (!clipCountChanged.cached.engaged)
    clipCountChanged.cached.set(FUN_140a0f3d0(&clipCountChanged.inputs));
  if (clipCountChanged.cached.value) {
    FixedText clipText;
    FUN_140a18c60(&clipText, "%03u", CurrentClipCount.value);
    ClipCount_tf.SetText(clipText.c_str());
  }
  if (!totalCountChanged.cached.engaged)
    totalCountChanged.cached.set(FUN_140a0f4c0(&totalCountChanged.inputs));
  if (totalCountChanged.cached.value) {
    FixedText reserveText;
    FUN_140a18c60(&reserveText, "%03u", CurrentReserveCount.value);
    ReserveCount_tf.SetText(reserveText.c_str());
  }
  HUDComponentBase::UpdateDisplayObject();
}
}   // namespace f4m_140a0e6a0

// @f4 0x140a0ec30
namespace f4m_140a0ec30 {
struct HudEventSource {};
struct HudEventSink
{
    const void* dispatch;
};

struct HudEventRegistry
{
    void* dispatch;
    void* eventQueue;
    HudEventSource source;
};

extern HudEventRegistry* DAT_145a60558;
extern const void* const DAT_142d14038[];
extern const void* const DAT_142d14088[];
extern const void* const DAT_142d140a0[];
extern const void* const DAT_142d14020[];

struct HudFlashValue
{
    uint8_t valueState[0x50];
};

struct HUDExplosiveAmmoCounter
{
    const void* dispatch;
    uint8_t menuState[0x48];
    HudEventSink menuEvents;
    uint8_t counterState[0xa0];
    HudEventSink dataEvents;
    void* dataModel;
    void* hudBinding;
    HudFlashValue countDisplay;
    HudFlashValue ammoDisplay;

    void FUN_140a0ec30();
};

void FUN_140a19060(HudEventSource* source, HudEventSink* sink);
void FUN_14210d590(HudFlashValue* value);
void FUN_140a04fa0(HUDExplosiveAmmoCounter* counter);

void HUDExplosiveAmmoCounter::FUN_140a0ec30()
{
    dispatch = DAT_142d14038;
    menuEvents.dispatch = DAT_142d14088;
    dataEvents.dispatch = DAT_142d140a0;

    HudEventRegistry* registry = DAT_145a60558;
    if (registry)
        FUN_140a19060(&registry->source, &dataEvents);

    FUN_14210d590(&ammoDisplay);
    FUN_14210d590(&countDisplay);
    dataEvents.dispatch = DAT_142d14020;
    return FUN_140a04fa0(this);
}
}   // namespace f4m_140a0ec30

// @f4 0x140a0ecc0
namespace f4m_140a0ecc0 {
// A small formatted string with inline storage.
struct LocalString {
    LocalString() : data(0), length(0) {}
    const char* c_str() const;

    char buffer[0x40];
    char* data;
    uint32_t length;
};

extern const char DAT_142c4bde0[];
extern const char DAT_142c4bb83[];

inline const char* LocalString::c_str() const {
    return data ? data : DAT_142c4bb83;
}
extern uint32_t DAT_14375cf30;
void FUN_140a18c60(LocalString* string, const char* format, uint32_t value);
struct LabelText;
struct Counter;
void FUN_14210d680(LabelText* text, const char* value);
void FUN_14210d660(Counter* counter, uint32_t value);

struct CountWidget {
    void FUN_140a0ecc0();
    void FUN_140a22d00(uint32_t color);
    void FUN_140a22b10();

    uint8_t unk000[0x100];
    uint32_t count;
    uint32_t total;
    bool dirty;
    uint8_t unk109[7];
    uint8_t label[0x50];
    uint8_t counter[0x10];
};

// Refreshes the count label when it changed, then redraws.
void CountWidget::FUN_140a0ecc0() {
    if (dirty) {
        LocalString text;
        FUN_140a18c60(&text, DAT_142c4bde0, count > 99 ? 99 : count);
        FUN_14210d680(reinterpret_cast<LabelText*>(label), text.c_str());
        FUN_14210d660(reinterpret_cast<Counter*>(counter), total);
        FUN_140a22d00(DAT_14375cf30);
        dirty = false;
    }
    FUN_140a22b10();
}
}   // namespace f4m_140a0ecc0

// @f4 0x140a0ed60
namespace f4m_140a0ed60 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned char u10;
};



unsigned int FUN_140a0ed60(Object* apThis, Arg1* apArg1)
{
	apThis->u8 = apArg1->u4;
	unsigned int v0 = apArg1->u0;
	apThis->u10 = 1;
	apThis->uc = v0;
	return 0;
}
}   // namespace f4m_140a0ed60

// @f4 0x140a0ed80
namespace f4m_140a0ed80 {
void* FUN_140a0ed80(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140a0ed80

// @f4 0x140a0ed90
namespace f4m_140a0ed90 {
void FUN_1400244d0(BSSpinLock* lock, const char* name); // lock

// Holds a spin lock until released.
struct Locker_140a0ed90
{
    Locker_140a0ed90(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, NULL); }
    void Release()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Result_140a0ed90
{
    uint64_t value;    // 0x00
    bool     hasValue; // 0x08
    uint8_t  pad09[3];
    bool     changed;  // 0x0C
};

struct State_140a0ed90
{
    uint8_t    unk000[0x1C0];
    uint64_t   value;    // 0x1C0
    bool       hasValue; // 0x1C8
    uint8_t    pad1C9[3];
    bool       changed;  // 0x1CC
    uint8_t    pad1CD[3];
    BSSpinLock lock;     // 0x1D0
};

struct Owner_140a0ed90
{
    Result_140a0ed90* FUN_140a0ed90(Result_140a0ed90* result);

    State_140a0ed90* state; // 0x00
};

// Takes, under the lock, a copy of the state's value and its changed flag, clearing the flag.
Result_140a0ed90* Owner_140a0ed90::FUN_140a0ed90(Result_140a0ed90* result)
{
    State_140a0ed90* source = state;
    Locker_140a0ed90 locker(&source->lock);
    result->hasValue = false;
    if (source->hasValue)
    {
        new (&result->value) uint64_t(source->value);
        result->hasValue = true;
    }
    result->changed = source->changed;
    source->changed = false;
    locker.Release();
    return result;
}
}   // namespace f4m_140a0ed90

// @f4 0x140a0ee40
namespace f4m_140a0ee40 {
class ByteLookupKey_140a0ee40;

// src: reasoned name. The record the lookup returns; the test reads its byte at +0xc.
struct ByteLookupRecord_140a0ee40 {
    char unk00[0xc];
    bool value;  // c
};

ByteLookupRecord_140a0ee40* FUN_140a145c0(ByteLookupKey_140a0ee40* key);  // finds the record for the key

// src: reasoned name (one instance of a getter template). Looks the held key up and returns the record's flag.
bool FUN_140a0ee40(ByteLookupKey_140a0ee40** holder)
{
    return FUN_140a145c0(*holder)->value;
}
}   // namespace f4m_140a0ee40

// @f4 0x140a0ee70
namespace f4m_140a0ee70 {
class LookupKey;

// src: reasoned name. The record the lookup returns; the walk reads its byte at +0x8.
struct LookupRecord {
    char unk00[0x8];
    uint8_t value;  // 8
};

LookupRecord* FUN_140a145c0(LookupKey* key);  // finds the record for the key

// src: reasoned name. Holds the key of a record.
struct LookupHolder {
    LookupKey* key;  // 00
};

// src: reasoned name (one instance of a field getter template). Returns the byte at +0x8 of the record found for
// the held key.
uint8_t FUN_140a0ee70(const LookupHolder* holder)
{
    return FUN_140a145c0(holder->key)->value;
}
}   // namespace f4m_140a0ee70

// @f4 0x140a0eea0
namespace f4m_140a0eea0 {
struct Object;
struct Result0;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
};

struct Result0
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

Result0* FUN_140a145c0(unsigned __int64);

Arg1* FUN_140a0eea0(Object* apThis, Arg1* apArg1)
{
	Result0* r0 = FUN_140a145c0(apThis->u0);
	apArg1->u0 = r0->u0;
	return apArg1;
}
}   // namespace f4m_140a0eea0

// @f4 0x140a0eee0
namespace f4m_140a0eee0 {
uint64_t FUN_140a145c0(uint64_t);

uint64_t FUN_140a0eee0(uint64_t *argument1)



{

  uint64_t *destination1;

  uint64_t *value2;

  uint64_t value3;

  

  destination1 = (uint64_t *)*argument1;

  if ((char)destination1[1] == '\0') {

    value2 = (uint64_t *)FUN_140a145c0((uint64_t)(destination1[2]));

    value3 = *value2 & 0xffffffff;

    *destination1 = *value2;

    if ((char)destination1[1] == '\0') {

      *(uint8_t *)(destination1 + 1) = 1;

      return value3;

    }

  }

  else {

    value3 = (uint64_t)(uint32_t)*destination1;

  }

  return value3;

}
}   // namespace f4m_140a0eee0

// @f4 0x140a0ef30
namespace f4m_140a0ef30 {
// src: reasoned name. Two 32-bit halves read together.
struct TwoHalves {
    uint32_t low;   // 00
    uint32_t high;  // 04
};

// src: reasoned name. A lazily read pair of halves: the value, whether it is set, and where it comes from.
struct LazyHalves {
    TwoHalves value;  // 00
    bool isSet;       // 08
    void* source;     // 10
};

const TwoHalves* FUN_140a145c0(void* source);  // reads the halves

// src: reasoned name. A functor holding the lazy halves.
struct LazyHalvesHolder {
    LazyHalves* halves;  // 00
};

// src: reasoned name (one instance of a template). Reads the halves the first time; returns the high one.
uint32_t FUN_140a0ef30(LazyHalvesHolder* holder)
{
    LazyHalves* halves = holder->halves;
    if (!halves->isSet) {
        halves->value = *FUN_140a145c0(halves->source);
        if (!halves->isSet) {
            halves->isSet = true;
        }
    }
    return halves->value.high;
}
}   // namespace f4m_140a0ef30

// @f4 0x140a0ef90
namespace f4m_140a0ef90 {
struct AmmoCounterCache
{
    uint64_t ammoInfo;
    bool hasAmmoInfo;

    bool HasAmmoInfo() const { return hasAmmoInfo; }
};

struct AmmoInfoCalculation;
struct AmmoCountCalculation;

struct AmmoCounterState
{
    bool ready;
    bool initialized;
    AmmoInfoCalculation* source;

    void Emplace(bool value)
    {
        if (initialized)
            ready = value;
        else
        {
            new (&ready) bool(value);
            initialized = true;
        }
    }
};

struct AmmoCounterHandle
{
    AmmoCounterState* state;
    AmmoCountCalculation* first;
    AmmoCountCalculation* second;
};

extern "C" const AmmoCounterCache& FUN_140a145c0(AmmoInfoCalculation* source);
extern "C" const int& FUN_140a14c70(AmmoCountCalculation* source);
extern "C" const int& FUN_140a14360(AmmoCountCalculation* source);

// src: PC_PDB_2019 0x140a0ef90
bool FUN_140a0ef90(AmmoCounterHandle* handle)
{
    AmmoCounterState* state = handle->state;
    if (!state->initialized)
        state->Emplace(FUN_140a145c0(state->source).HasAmmoInfo());

    if (state->ready &&
        FUN_140a14c70(handle->first) == 0 &&
        FUN_140a14360(handle->second) == 0)
        return true;

    return false;
}
}   // namespace f4m_140a0ef90
