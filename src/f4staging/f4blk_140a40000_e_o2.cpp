// src/f4staging/f4blk_140a40000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x140a4e2c0
namespace f4m_140a4e2c0 {
class GFxObjectInterface;

class GFxValue {
public:
    GFxValue() throw() {}
    ~GFxValue() throw();
    GFxValue& Storage() throw() { return *this; }

private:
    GFxObjectInterface* interface;
    uint32_t type;
    bool IsManaged() const { return (type >> 6) & 1; }
    void* object;
};

void FUN_1420b9c80(GFxObjectInterface*, GFxValue*, void*) throw();

inline GFxValue::~GFxValue() throw() {
    if (IsManaged())
        FUN_1420b9c80(interface, this, object);
}

GFxValue* FUN_1420f0dc0(GFxValue*, GFxValue&, const char*) throw();

class __declspec(novtable) BSGFxDisplayObject {
public:
    virtual void UpdateDisplay() = 0;
protected:
    GFxValue value;
    unsigned char displayState[0x30];
};

struct ApplyColorUpdateEvent;

template <class Event>
class __declspec(novtable) BSTEventSink {
public:
    virtual void ProcessEvent() = 0;
};

class BSGFxShaderFXTarget_FUN_1420f1770;

struct DisplayChildren {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(BSGFxShaderFXTarget_FUN_1420f1770* display) throw() {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(display));
        BSGFxShaderFXTarget_FUN_1420f1770** data =
            static_cast<BSGFxShaderFXTarget_FUN_1420f1770**>(allocator.data);
        BSGFxShaderFXTarget_FUN_1420f1770** slot = data + index;
        if (slot)
            *slot = display;
    }
};

class __declspec(novtable) BSGFxShaderFXTarget_FUN_1420f1770
    : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    BSGFxShaderFXTarget_FUN_1420f1770(const GFxValue&) throw();

    virtual void UpdateDisplay();
    virtual void ProcessEvent();

protected:
    unsigned char effects[0x38];
    DisplayChildren children;
    void* effectOwner;
};



// src: RTTI at the base-class construction helper.
class __declspec(novtable) HUDComponentBase_FUN_140a22a70
    : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    HUDComponentBase_FUN_140a22a70(const GFxValue& parent, void* context, void* options) throw();
    virtual void UpdateDisplay();
    virtual void ProcessEvent();

protected:
    unsigned char effects[0x38];
    DisplayChildren children;
    unsigned char componentState[0x50];
};

typedef BSGFxShaderFXTarget_FUN_1420f1770 DisplayTarget;

void FUN_140a4e9b0(GFxValue*, DisplayTarget**, const char*) throw();

// src: named primary and ApplyColorUpdateEvent vtables, and the meter child names.
class HUDMeterBase : public HUDComponentBase_FUN_140a22a70 {
public:
    HUDMeterBase(const GFxValue& parent, void* context, void* options) throw();
    virtual void UpdateDisplay();
    virtual void ProcessEvent();

private:
    DisplayTarget label;
    DisplayTarget meterBar;
    DisplayTarget bracket;
    DisplayTarget* optionalClip;
    void* optionalState;
    bool initialized;
};

HUDMeterBase::HUDMeterBase(const GFxValue& parent, void* context, void* options) throw()
    : HUDComponentBase_FUN_140a22a70(parent, context, options),
      label(*FUN_1420f0dc0(&value, GFxValue().Storage(), "DisplayText_tf")),
      meterBar(*FUN_1420f0dc0(&value, GFxValue().Storage(), "MeterBar_mc")),
      bracket(*FUN_1420f0dc0(&value, GFxValue().Storage(), "Bracket_mc"))
{
    FUN_140a4e9b0(&value, &optionalClip, "Optional_mc");
    initialized = false;
    children.Add(&label);
    children.Add(&meterBar);
    children.Add(&bracket);
    DisplayTarget* clip = optionalClip;
    if (clip)
        children.Add(clip);
}
}   // namespace f4m_140a4e2c0

// @f4 0x140a4e4f0
namespace f4m_140a4e4f0 {
struct Object;

struct Member1b0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x1b0];
	Member1b0_Object k1b0;
};

extern char DAT_142d157c0[];
void FUN_1420f1280(void*, void*, float);

void FUN_140a4e4f0(Object* apThis, float afArg1)
{
	FUN_1420f1280(&apThis->k1b0, DAT_142d157c0, afArg1 * 0.01f);
}
}   // namespace f4m_140a4e4f0

// @f4 0x140a4e520
namespace f4m_140a4e520 {
void FUN_1420f1280(void* target, const char* name, float value);  // sets a named number on the target

// src: reasoned name. An object with an optional display holder at +0x308 (its target at +8).
struct PercentDisplayOwner {
    char unk000[0x308];
    char* display;  // 308
};

// src: reasoned name. Shows the percentage as a fraction on the display's "Percent" member, if there is a display.
void FUN_140a4e520(PercentDisplayOwner* owner, float percent)
{
    char* display = owner->display;
    if (display) {
        FUN_1420f1280(display + 8, "Percent", percent * 0.01f);
    }
}
}   // namespace f4m_140a4e520

// @f4 0x140a4e600
namespace f4m_140a4e600 {
// src: reasoned name. The fields this function touches.
struct Record_140a4e600 {
    char unk0[0x1a8];
    void* part;  // 1a8
};

extern char DAT_142d16d80[];  // the setting used when enabling

void FUN_14210d600(void* part, void* setting);  // enables
void FUN_14210d660(void* part, uint32_t value);  // disables

// src: reasoned name. Enables the part at +0x1a8 with DAT_142d16d80, or disables it.
void FUN_140a4e600(Record_140a4e600* record, bool enable)
{
    if (enable) {
        FUN_14210d600(&record->part, DAT_142d16d80);
    } else {
        FUN_14210d660(&record->part, 1);
    }
}
}   // namespace f4m_140a4e600

// @f4 0x140a4e630
namespace f4m_140a4e630 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0x2c8];
	unsigned int u320;
	unsigned int u324;
	char pad328[0x4];
	unsigned char u32c;
};

extern unsigned int DAT_143806870;
extern void* DAT_142d16cc8[];
extern void* DAT_142d16d30[];
void FUN_140a4e2c0();

Object* FUN_140a4e630(Object* apThis)
{
	FUN_140a4e2c0();
	apThis->pVtable = DAT_142d16cc8;
	apThis->u320 = 0x42c80000;
	apThis->pVtable50 = DAT_142d16d30;
	unsigned int v0 = DAT_143806870;
	apThis->u32c = 0;
	apThis->u324 = v0;
	return apThis;
}
}   // namespace f4m_140a4e630

// @f4 0x140a4e6f0
namespace f4m_140a4e6f0 {
extern float DAT_142c4b7a8;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float FUN_140a4e6f0()
{
    return DAT_142c4b7a8;
}
}   // namespace f4m_140a4e6f0

// @f4 0x140a4e700
namespace f4m_140a4e700 {
// src: reasoned name. An object whose virtual at slot 9 (+0x48) takes its mode byte at +0x32c.
class ModedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void ApplyMode(uint8_t mode);  // slot 9

    void FUN_140a22b10();  // finishes the update
    void FUN_140a4e700();

    char unk008[0x32c - 8];
    uint8_t mode;  // 32c
};

// Applies the current mode, then finishes the update.
void ModedObject::FUN_140a4e700()
{
    ApplyMode(mode);
    FUN_140a22b10();
}
}   // namespace f4m_140a4e700

// @f4 0x140a4e730
namespace f4m_140a4e730 {
struct CriticalMeterEvent_140a4e730 {
    char unknown0[0x18];
    const void* source;
    char unknown1[0x1c];
    unsigned char state;
    char unknown2[3];
    unsigned meterId;
};

extern const void* DAT_145a60c20;

struct HUDCriticalMeter {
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
    virtual void SetState(unsigned char state);

    char unknown[0x320];
    unsigned meterId;

    bool FUN_140a4e730(const CriticalMeterEvent_140a4e730& event);
};

bool HUDCriticalMeter::FUN_140a4e730(const CriticalMeterEvent_140a4e730& event)
{
    if (event.source != DAT_145a60c20 || event.meterId != meterId) {
        return false;
    }
    SetState(event.state);
    return true;
}
}   // namespace f4m_140a4e730

// @f4 0x140a4e780
namespace f4m_140a4e780 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a4e780(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a4e780

// @f4 0x140a4e800
namespace f4m_140a4e800 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a4e800(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a4e800

// @f4 0x140a4e890
namespace f4m_140a4e890 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a4e890 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a4e890 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a4e890* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140a4e890* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140a4e890(void* context, Entry140a4e890** item)
{
    EntryManager140a4e890* manager = DAT_1438ccfd0;
    Entry140a4e890* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a4e890

// @f4 0x140a4e8e0
namespace f4m_140a4e8e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a4e8e0(ManagedObject* const& object)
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
}   // namespace f4m_140a4e8e0

// @f4 0x140a4e960
namespace f4m_140a4e960 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a4e960(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a4e960

// @f4 0x140a4e980
namespace f4m_140a4e980 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a4e980(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a4e980

// @f4 0x140a4eb30
namespace f4m_140a4eb30 {
struct _140a4eb30_Base {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct _140a4eb30_Ptr {
    _140a4eb30_Base* p;

    // src: reasoned name
    _140a4eb30_Ptr* __fastcall MoveAssign(_140a4eb30_Ptr* rhs);
};

_140a4eb30_Ptr* __fastcall _140a4eb30_Ptr::MoveAssign(_140a4eb30_Ptr* rhs) {
    if (this != rhs) {
        _140a4eb30_Base* np = rhs->p;
        rhs->p = 0;
        _140a4eb30_Base* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}
}   // namespace f4m_140a4eb30

// @f4 0x140a4ebb0
namespace f4m_140a4ebb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a05030(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a4ebb0(void* apArg1, int apArg2)
{
    FUN_140a05030(apArg1, apArg2);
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
}   // namespace f4m_140a4ebb0

// @f4 0x140a4ec10
namespace f4m_140a4ec10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a05030(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a4ec10(void* apArg1, int apArg2)
{
    FUN_140a05030(apArg1, apArg2);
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
}   // namespace f4m_140a4ec10

// @f4 0x140a4ec70
namespace f4m_140a4ec70 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalPlacedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void FUN_141b42770(OptionalPlacedF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void FUN_140a4ec70(OptionalPlacedF8* optional)
{
    if (optional) {
        FUN_141b42770(optional);
    }
    optional->present = true;
}
}   // namespace f4m_140a4ec70

// @f4 0x140a4ecf0
namespace f4m_140a4ecf0 {
// src: reasoned name. An optional value with its flag at +0x8.
struct OptionalAssignedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void FUN_141b42850(OptionalAssignedF8* optional, const void* value);  // assigns over the held value
void FUN_141b42770(OptionalAssignedF8* optional, const void* value);  // constructs the value in place

// src: reasoned name (one instance of an optional assignment template). Assigns over the held value, or
// constructs it and marks it held when the optional is empty.
void FUN_140a4ecf0(OptionalAssignedF8* optional, const void* value)
{
    if (optional->present) {
        FUN_141b42850(optional, value);
    } else {
        FUN_141b42770(optional, value);
        optional->present = true;
    }
}
}   // namespace f4m_140a4ecf0

// @f4 0x140a4ed20
namespace f4m_140a4ed20 {
struct Object_140a4ed20
{
    void* value;       
    uint8_t flag;      
};

void FUN_141b42850(Object_140a4ed20* object);
void FUN_141b42770(Object_140a4ed20* object);

bool FUN_140a4ed20(Object_140a4ed20* object, Object_140a4ed20* source)
{
    uint8_t flag = object->flag;
    int matches = flag != 0 && object->value == source->value;
    bool changed = !static_cast<uint8_t>(matches);
    if (changed)
    {
        if (flag != 0)
            FUN_141b42850(object);
        else
        {
            FUN_141b42770(object);
            object->flag = 1;
        }
    }
    return changed;
}
}   // namespace f4m_140a4ed20

// @f4 0x140a4eda0
namespace f4m_140a4eda0 {
// src: reasoned name. An object owned through the holder (virtual destructor in slot 0).
class ResetOwnedObject {
public:
    virtual ~ResetOwnedObject();
};

// src: reasoned name. A holder owning one object.
struct ResetOwningHolder {
    ResetOwnedObject* object;  // 00
};

// src: reasoned name (an owning pointer's reset, one instance of the template, written out as a free function).
// Deletes the old object and takes the new one unless they are the same.
void FUN_140a4eda0(ResetOwningHolder* holder, ResetOwnedObject* object)
{
    ResetOwnedObject* old = holder->object;
    if (object != old) {
        delete old;
        holder->object = object;
    }
}
}   // namespace f4m_140a4eda0

// @f4 0x140a4ede0
namespace f4m_140a4ede0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a4ede0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a4ede0

// @f4 0x140a4ee40
namespace f4m_140a4ee40 {
extern "C" void FUN_141b41d40(void* self, const char* str);
extern "C" void FUN_142936bcc(void* self);
extern "C" uint32_t DAT_145a621d8;
extern "C" char DAT_145a621d0;
extern "C" char DAT_142d16da4;
extern "C" char DAT_142bc9770;

struct Cls_140a4ee40 {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;
};

extern "C" void* FUN_140a4ee40(Cls_140a4ee40* self)
{
    uint32_t count = self->size;
    if (count == 0) {
        uint32_t flags = DAT_145a621d8;
        if ((flags & 1) == 0) {
            DAT_145a621d8 = flags | 1;
            FUN_141b41d40(&DAT_145a621d0, &DAT_142d16da4);
            FUN_142936bcc(&DAT_142bc9770);
        }
        return &DAT_145a621d0;
    }
    void** data = static_cast<void**>(self->data);
    return &data[count - 1];
}
}   // namespace f4m_140a4ee40

// @f4 0x140a4eeb0
namespace f4m_140a4eeb0 {
// The allocator constructor at 0x141b10fd0: clears the block pointer and capacity.  src: shared header note
extern "C" void* FUN_141b10fd0(void* allocator);

// The array-base constructor at 0x141b10d00: clears the element count.  src: shared header note
extern "C" void* FUN_141b10d00(void* base);

// The object built here: a heap-backed array header, then a count and a flag.  src: reasoned name
struct ArrayHolder {
    BSTArrayHeapAllocator heap;  // 0x00
    BSTArrayBase base;           // 0x10
    char pad14[4];               // 0x14
    uint32_t field18;            // 0x18
    uint8_t field1c;             // 0x1c
};

// Initializes the array header and clears the holder's count and flag.  src: reasoned name
void* InitArrayHolder(ArrayHolder* self)
{
    FUN_141b10fd0(&self->heap);
    FUN_141b10d00(&self->base);
    self->field18 = 0;
    self->field1c = 0;
    return self;
}
}   // namespace f4m_140a4eeb0
