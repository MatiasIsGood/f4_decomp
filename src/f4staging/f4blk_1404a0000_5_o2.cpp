// src/f4staging/f4blk_1404a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstring>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1404a5480
namespace f4m_1404a5480 {
extern "C" void* DAT_1436eb8d0;
struct Obj {
    char m_pad_0[0xd0];
    void* m_v;
};

void* FUN_1404a5480() { return ((Obj*)DAT_1436eb8d0)->m_v; }
}   // namespace f4m_1404a5480

// @f4 0x1404a54a0
namespace f4m_1404a54a0 {
extern "C" void* DAT_1436eb8d0;
struct Obj {
    char m_pad_0[0xe0];
    void* m_v;
};

void* FUN_1404a54a0() { return ((Obj*)DAT_1436eb8d0)->m_v; }
}   // namespace f4m_1404a54a0

// @f4 0x1404a54c0
namespace f4m_1404a54c0 {
extern void *DAT_1436eb8d0;

uint32_t *FUN_1404a54c0(void *, uint32_t *destination) {
  const char *global = static_cast<const char *>(DAT_1436eb8d0);
  uint32_t value = *reinterpret_cast<const uint32_t *>(global + 0xf0);
  *destination = value;
  return destination;
}
}   // namespace f4m_1404a54c0

// @f4 0x1404a54e0
namespace f4m_1404a54e0 {
struct Singleton1404a54e0 {
    uint8_t unk000[0x100];
    void* entry100;
};

extern Singleton1404a54e0* DAT_1436eb8d0;

// Returns the entry the global singleton keeps at +0x100.
void* FUN_1404a54e0()
{
    return DAT_1436eb8d0->entry100;
}
}   // namespace f4m_1404a54e0

// @f4 0x1404a5500
namespace f4m_1404a5500 {
extern "C" void* DAT_1436eb8d0;

char* FUN_1404a5500() { return (char*)DAT_1436eb8d0 + 0x130; }
}   // namespace f4m_1404a5500

// @f4 0x1404a5520
namespace f4m_1404a5520 {
struct Settings_1404a5520
{
    uint8_t unk00[0x18];
    float value; // 0x18
};

extern Settings_1404a5520* DAT_1436eb8d0;

// Returns the setting.
float FUN_1404a5520()
{
    return DAT_1436eb8d0->value;
}
}   // namespace f4m_1404a5520

// @f4 0x1404a5540
namespace f4m_1404a5540 {
struct Settings_1404a5540
{
    uint8_t unk00[0x38];
    float value; // 0x38
};

extern Settings_1404a5540* DAT_1436eb8d0;

// Returns the setting.
float FUN_1404a5540()
{
    return DAT_1436eb8d0->value;
}
}   // namespace f4m_1404a5540

// @f4 0x1404a5560
namespace f4m_1404a5560 {
struct Settings_1404a5560
{
    uint8_t unk00[0x5C];
    float value; // 0x5C
};

extern Settings_1404a5560* DAT_1436eb8d0;

// Returns the setting.
float FUN_1404a5560()
{
    return DAT_1436eb8d0->value;
}
}   // namespace f4m_1404a5560

// @f4 0x1404a5580
namespace f4m_1404a5580 {
extern unsigned __int64 DAT_1436eb8d0;

unsigned __int64 FUN_1404a5580()
{

	return DAT_1436eb8d0 + 0x1c;
}
}   // namespace f4m_1404a5580

// @f4 0x1404a55a0
namespace f4m_1404a55a0 {
extern "C" void* DAT_1436eb8d0;

char* FUN_1404a55a0() { return (char*)DAT_1436eb8d0 + 0x98; }
}   // namespace f4m_1404a55a0

// @f4 0x1404a55c0
namespace f4m_1404a55c0 {
extern void* DAT_1436eb8d0;
void FUN_1404a65b0(void*);

void FUN_1404a55c0()
{
    FUN_1404a65b0(DAT_1436eb8d0);
}
}   // namespace f4m_1404a55c0

// @f4 0x1404a55e0
namespace f4m_1404a55e0 {
struct State {
    uint8_t unk000[0x120];
    void*   object;
    uint8_t unk128[3];
    bool    flag;
};
extern State* DAT_1436eb8d0;
void FUN_1404a55e0() {
    State* s = DAT_1436eb8d0;
    s->flag = false;
    memset(&s->object, 0, 8);
}
}   // namespace f4m_1404a55e0

// @f4 0x1404a5600
namespace f4m_1404a5600 {
struct Type_1436eb8d0;

struct Type_1436eb8d0
{
	char pad00[0x12c];
	unsigned char u12c;
};

extern Type_1436eb8d0* DAT_1436eb8d0;

void FUN_1404a5600(unsigned char auiArg0)
{
	Type_1436eb8d0* v0 = DAT_1436eb8d0;
	DAT_1436eb8d0->u12c = (unsigned char)auiArg0;
}
}   // namespace f4m_1404a5600

// @f4 0x1404a5620
namespace f4m_1404a5620 {
void* FUN_1404a5620(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1404a5620

// @f4 0x1404a5630
namespace f4m_1404a5630 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1404a5630(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1404a5630

// @f4 0x1404a5660
namespace f4m_1404a5660 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1404a5660(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1404a5660

// @f4 0x1404a5690
namespace f4m_1404a5690 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404a5690(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404a5690

// @f4 0x1404a5710
namespace f4m_1404a5710 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404a5710(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404a5710

// @f4 0x1404a57c0
namespace f4m_1404a57c0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1404a57c0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404a57c0

// @f4 0x1404a57e0
namespace f4m_1404a57e0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1404a57e0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404a57e0

// @f4 0x1404a5830
namespace f4m_1404a5830 {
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

bool FUN_1404a5830(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404a5830

// @f4 0x1404a5880
namespace f4m_1404a5880 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1404a5880(ManagedObject* const& object)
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
}   // namespace f4m_1404a5880

// @f4 0x1404a5900
namespace f4m_1404a5900 {
class TESForm;
class FormEntryArray;

struct FormEntry1404a5900 {
    TESForm* form;
};

struct FormTypeCollector1404a5900 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1404a5900* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1404a5900(FormTypeCollector1404a5900* collector, const FormEntry1404a5900& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1404a5900

// @f4 0x1404a5940
namespace f4m_1404a5940 {
void FUN_1400115b0(void* apArg1);

int FUN_1404a5940(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1404a5940

// @f4 0x1404a5980
namespace f4m_1404a5980 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1404a5980(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1404a5980

// @f4 0x1404a5aa0
namespace f4m_1404a5aa0 {
// FUN_1404a5aa0: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to FUN_1404a59c0, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_1404a5aa0 {
public:
    virtual ~Result_1404a5aa0();

    volatile long refCount;  // 08
};

void FUN_1404a59c0(Result_1404a5aa0* a_result, void* a_arg);

class Object_1404a5aa0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_1404a5aa0** a_result);  // 20

    void FUN_1404a5aa0(void* a_arg);
};

void Object_1404a5aa0::FUN_1404a5aa0(void* a_arg)
{
    Result_1404a5aa0* result = 0;
    if (Unk04(&result)) {
        FUN_1404a59c0(result, a_arg);
    }
    Result_1404a5aa0* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_1404a5aa0

// @f4 0x1404a5af0
namespace f4m_1404a5af0 {
class TESForm;
class BGSCameraShot;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSCameraShot, 99>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(99, this);
}
}   // namespace f4m_1404a5af0

// @f4 0x1404a5bd0
namespace f4m_1404a5bd0 {
// SkyLightingState constructor (initializes color blend pairs, object pointers, handles, effect name, and resets state) // src: reasoned

struct NiColor {
    float r;
    float g;
    float b;

    NiColor() {}
    NiColor(const NiColor& other) : r(other.r), g(other.g), b(other.b) {}
    NiColor& operator=(const NiColor& other) {
        r = other.r;
        g = other.g;
        b = other.b;
        return *this;
    }
};

extern NiColor DAT_145c08da0;

struct ColorBlendPair {
    NiColor start;
    NiColor end;
    float blend;

    void Init() {
        start = DAT_145c08da0;
        end = DAT_145c08da0;
        blend = 1.0f;
    }
};

template <class T>
struct NiPointer {
    T* ptr;

    NiPointer& operator=(T* rhs) {
        ptr = rhs;
        return *this;
    }
};

struct NiAVObject;
struct BSFixedString;
extern BSFixedString* FUN_141b41ca0(BSFixedString* str);

struct BSFixedString {
    const char* data;

    void Init() {
        FUN_141b41ca0(this);
    }
};

struct SkyLightingState;
extern void FUN_1404a6370(SkyLightingState* state);

struct SkyLightingState {
    ColorBlendPair primaryBlend;
    ColorBlendPair secondaryBlend;
    uint32_t activeMode;
    uint32_t pendingMode;
    float transitionAlpha;
    ColorBlendPair upperBlend;
    ColorBlendPair lowerBlend;
    ColorBlendPair horizonBlend;
    ColorBlendPair fogBlend;
    NiColor cachedColor;
    NiColor defaultColor;
    uint32_t colorFlags;
    NiPointer<NiAVObject> primaryObject;
    void* primaryContext;
    NiPointer<NiAVObject> secondaryObject;
    void* secondaryContext;
    uint32_t sourceHandle;
    uint32_t targetHandle;
    NiPointer<NiAVObject> auxiliaryObject;
    NiPointer<NiAVObject> overlayObject;
    NiPointer<NiAVObject> effectTarget;
    BSFixedString effectName;
    uint32_t effectFlags;
    float fadeDelay;
    float fadeDuration;
    float fadeElapsed;
    uint8_t effectStage;
    bool enablePrimary;
    bool enableSecondary;
    uint8_t effectMode;
    bool enableUpdate;

    SkyLightingState* FUN_1404a5bd0();
};

SkyLightingState* SkyLightingState::FUN_1404a5bd0() {
    primaryBlend.Init();
    secondaryBlend.Init();
    activeMode = 0;
    pendingMode = 0;
    transitionAlpha = 1.0f;
    upperBlend.Init();
    lowerBlend.Init();
    horizonBlend.Init();
    fogBlend.Init();
    primaryObject = 0;
    primaryContext = 0;
    secondaryObject = 0;
    secondaryContext = 0;
    sourceHandle = 0;
    targetHandle = 0;
    auxiliaryObject = 0;
    overlayObject = 0;
    effectTarget = 0;
    effectName.Init();
    effectFlags = 0;
    enablePrimary = true;
    enableSecondary = false;
    enableUpdate = true;
    FUN_1404a6370(this);
    return this;
}
}   // namespace f4m_1404a5bd0

// @f4 0x1404a5e90
namespace f4m_1404a5e90 {
class TESForm;
class BGSCameraShot;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSCameraShot, 99>::~ConcreteFormFactory()
{
    FUN_140151c30(99);
    FUN_140151af0(this);
}
}   // namespace f4m_1404a5e90
