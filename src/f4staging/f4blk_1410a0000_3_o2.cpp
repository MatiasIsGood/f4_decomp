// src/f4staging/f4blk_1410a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410a3020
namespace f4m_1410a3020 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x28];
    Member member;

    void FUN_1410a3020(Arg* arg);
};

void FUN_1410a2be0(Owner* owner, Arg* arg);
void FUN_140e8f060(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::FUN_1410a3020(Arg* arg)
{
    FUN_1410a2be0(this, arg);
    FUN_140e8f060(&member, arg);
}
}   // namespace f4m_1410a3020

// @f4 0x1410a3060
namespace f4m_1410a3060 {
struct Object;

struct Member18_Object
{
	char data[0x4];
};

struct Member1c_Object
{
	char data[0x4];
};

struct Member20_Object
{
	char data[0x8];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	Member18_Object k18;
	Member1c_Object k1c;
	Member20_Object k20;
	Member28_Object k28;
};

void FUN_14108b4c0();
void FUN_14001de60(unsigned __int64, void*);
void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);
void FUN_1408ab020(void*, unsigned __int64);
void FUN_140e8f110(void*, unsigned __int64);

void FUN_1410a3060(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14108b4c0();
	apThis->u10 = 0;
	FUN_14001de60(auiArg1, &apThis->k18);
	FUN_140d06e20(auiArg1, &apThis->k1c, 4, 4);
	FUN_1408ab020(&apThis->k20, auiArg1);
	FUN_140e8f110(&apThis->k28, auiArg1);
}
}   // namespace f4m_1410a3060

// @f4 0x1410a30d0
namespace f4m_1410a30d0 {
struct Object;
struct Localm28;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Localm28
{
	char pad00[0x10];
	void (*pfn10)();
	char pad18[0x8];
};

extern unsigned int DAT_145ad85a4;
void FUN_1410a48f0();
void FUN_1409b3be0(void*, Object*);
void FUN_14087a350(unsigned __int64, unsigned int, void*);

void FUN_1410a30d0(Object* apThis)
{
	Localm28 kLocalm28;
	if (apThis->u10)
	{
	FUN_1409b3be0(&kLocalm28, apThis);
	unsigned int v0 = DAT_145ad85a4;
	unsigned __int64 v1 = apThis->u10;
	kLocalm28.pfn10 = FUN_1410a48f0;
	FUN_14087a350(v1, v0, &kLocalm28);
	}
}
}   // namespace f4m_1410a30d0

// @f4 0x1410a3120
namespace f4m_1410a3120 {
extern uint32_t DAT_145ad871c, DAT_145ad8718;
extern const char DAT_142d64fd8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatTargetSelectorStandard; caches the registered type ID.
uint32_t FUN_1410a3120() {
    if (!(DAT_145ad871c & 1)) {
        DAT_145ad871c |= 1;
        return DAT_145ad8718 = FUN_14108a550(DAT_142d64fd8);
    }
    return DAT_145ad8718;
}
}   // namespace f4m_1410a3120

// @f4 0x1410a3d70
namespace f4m_1410a3d70 {
struct Local8;
struct Arg1;
struct Object;
struct Result0;

struct Local8
{
	char pad00[0x8];
};

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
};

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	char pad1c[0x10];
	unsigned int u2c;
};

struct Result0
{
	unsigned int u0;
};

Result0* FUN_140d89690(unsigned __int64, void*);

Result0* FUN_1410a3d70(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	Result0* r0 = FUN_140d89690(apArg1->u8, &kLocal8);
	if (r0->u0 == apThis->u18)
	{
	apThis->u2c = 0xbf800000;
	}
	return r0;
}
}   // namespace f4m_1410a3d70

// @f4 0x1410a3db0
namespace f4m_1410a3db0 {
struct TargetHandle
{
    TargetHandle() : handle(0) {}
    TargetHandle(const TargetHandle& other) : handle(other.handle) {}
    TargetHandle& operator=(const TargetHandle& other) { handle = other.handle; return *this; }

    uint32_t handle;
};

class TargetSource
{
public:
    TargetHandle FUN_140d89690() throw();
};

class CombatTargetSelectorBase_FUN_1410a2d40
{
public:
    CombatTargetSelectorBase_FUN_1410a2d40(void* owner, uint32_t flags) throw();
    virtual ~CombatTargetSelectorBase_FUN_1410a2d40() throw();

    char pad08[0x30 - 0x8];
};

class CombatTargetSelectorPreferred : public CombatTargetSelectorBase_FUN_1410a2d40
{
public:
    CombatTargetSelectorPreferred(void* owner, TargetSource* source, uint32_t flags);
    virtual ~CombatTargetSelectorPreferred() throw();

    TargetHandle target;    // 0x30
};

CombatTargetSelectorPreferred::CombatTargetSelectorPreferred(void* owner, TargetSource* source, uint32_t flags)
    : CombatTargetSelectorBase_FUN_1410a2d40(owner, flags)
{
    target = source->FUN_140d89690();
}
}   // namespace f4m_1410a3db0

// @f4 0x1410a3e00
namespace f4m_1410a3e00 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class PreferredHandleRefObject {
public:
    virtual ~PreferredHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct PreferrededReference {
    uint8_t unk00[0x20];
    PreferredHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference; released by hand below)
struct PreferrededReferencePointer {
    PreferrededReference* object;
};

// src: modding community (ObjectRefHandle: a 32-bit handle to a reference)
struct PreferredRefHandle {
    uint32_t value;

    PreferredRefHandle(const PreferredRefHandle& other) : value(other.value) {}
};

class PreferredSaveBuffer;
bool FUN_140023740(const PreferredRefHandle& handle, PreferrededReferencePointer& reference) throw();  // looks the handle up
void FUN_140d09aa0(PreferredSaveBuffer* buffer, PreferrededReference* reference, int unk) throw();      // writes a reference
void FUN_140e8f060(void* value, PreferredSaveBuffer* buffer);  // saves the member at +0x28
// src: RTTI (.?AVCombatTargetSelectorPreferred@@, a CombatTargetSelector); fields from this function
struct PreferredSaveView {
    uint8_t unk00[0x28];
    uint8_t unk28[8];             // 28
    PreferredRefHandle preferred; // 30
};

void FUN_1410a2be0(PreferredSaveView* selector, PreferredSaveBuffer* buffer);  // the base selector's save

// src: RTTI (slot 3 of CombatTargetSelectorPreferred's vtable); the function's name is not known. Saves the base
// selector, the member at +0x28, then the preferred target (looked up from its handle).
void FUN_1410a3e00(PreferredSaveView* object, PreferredSaveBuffer* buffer)
{
    FUN_1410a2be0(object, buffer);
    FUN_140e8f060(object->unk28, buffer);
    PreferrededReferencePointer target;
    target.object = 0;
    FUN_140023740(PreferredRefHandle(object->preferred), target);
    PreferrededReference* reference = target.object;
    FUN_140d09aa0(buffer, reference, 0);
    // the NiPointer's release
    if (reference) {
        PreferredHandleRefObject* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
}
}   // namespace f4m_1410a3e00

// @f4 0x1410a3e90
namespace f4m_1410a3e90 {
class SelectorLoadBuffer;
void FUN_14001de60(SelectorLoadBuffer* buffer, uint32_t* formID);                            // reads a form ID
void FUN_140d06e20(SelectorLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes
void FUN_1408ab020(void* value, SelectorLoadBuffer* buffer);                                 // loads the member at +0x20
void FUN_140e8f110(void* value, SelectorLoadBuffer* buffer);                                 // loads the member at +0x28

// src: RTTI (.?AVCombatTargetSelectorPreferred@@, a CombatTargetSelector); fields from this function
struct TargetSelectorPreferredLoadView {
    void* vtable;
    void* unk08;
    void* unk10;          // 10 (cleared before loading)
    uint32_t unk18;       // 18 (a form ID)
    uint32_t unk1C;       // 1C
    uint8_t unk20[8];     // 20
    uint8_t unk28[8];     // 28
    uint32_t unk30;       // 30 (a form ID)
};

void FUN_14108b4c0(TargetSelectorPreferredLoadView* selector, SelectorLoadBuffer* buffer);  // the base object's load

// src: RTTI (slot 4 of CombatTargetSelectorPreferred's vtable); the function's name is not known. Loads the base object,
// clears +0x10, then reads the form ID at +0x18, the value at +0x1C, the members at +0x20 and +0x28 and the form ID
// at +0x30.
void FUN_1410a3e90(TargetSelectorPreferredLoadView* selector, SelectorLoadBuffer* buffer)
{
    FUN_14108b4c0(selector, buffer);
    selector->unk10 = 0;
    FUN_14001de60(buffer, &selector->unk18);
    FUN_140d06e20(buffer, &selector->unk1C, 4, 4);
    FUN_1408ab020(selector->unk20, buffer);
    FUN_140e8f110(selector->unk28, buffer);
    FUN_14001de60(buffer, &selector->unk30);
}
}   // namespace f4m_1410a3e90

// @f4 0x1410a3f10
namespace f4m_1410a3f10 {
extern uint32_t DAT_145ad8724, DAT_145ad8720;
extern const char DAT_142d65058[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatTargetSelectorPreferred; caches the registered type ID.
uint32_t FUN_1410a3f10() {
    if (!(DAT_145ad8724 & 1)) {
        DAT_145ad8724 |= 1;
        return DAT_145ad8720 = FUN_14108a550(DAT_142d65058);
    }
    return DAT_145ad8720;
}
}   // namespace f4m_1410a3f10

// @f4 0x1410a3f50
namespace f4m_1410a3f50 {
extern const float DAT_142c4b1f4;
extern const float DAT_143725430;

struct Object_1410a3f50;
float FUN_1410a3360(Object_1410a3f50* object, void* a, const uint32_t* id);

struct Object_1410a3f50
{
    float FUN_1410a3f50(void* a, const uint32_t* id);

    uint8_t  unk00[0x30];
    uint32_t id; // 0x30
};

// The base value, with a bonus when it is positive enough and the id is this object's.
float Object_1410a3f50::FUN_1410a3f50(void* a, const uint32_t* other)
{
    float value = FUN_1410a3360(this, a, other);
    if (value > DAT_142c4b1f4 && *other == id)
    {
        value += DAT_143725430;
    }
    return value;
}
}   // namespace f4m_1410a3f50

// @f4 0x1410a3f90
namespace f4m_1410a3f90 {
// src: RTTI (global reference-count tally and class vtables in the executable)
extern volatile long DAT_145c08e70;
extern char DAT_142c4cc38[];   // NiRefObject
extern char DAT_142d64f18[];   // CombatTargetSelector
extern char DAT_142d65088[];   // CombatTargetSelectorFixed

void FUN_14089e960(void* container, void* item);
int* FUN_140d89690(void* arg, int* out);

// CombatTargetSelectorFixed: only the fields touched by construction are modelled.  src: RTTI
struct CombatTargetSelectorFixed {
    void* vftable;             // 0x00
    volatile long refCount;    // 0x08
    void* volatile owner;      // 0x10
    volatile int value;        // 0x18
    volatile int fixedIndex;   // 0x1c
    volatile int field20;      // 0x20

    CombatTargetSelectorFixed(void* o, void* arg3, int idx);
};

CombatTargetSelectorFixed::CombatTargetSelectorFixed(void* o, void* arg3, int idx)
{
    int zero = 0;
    void** vt = &this->vftable;
    *vt = DAT_142c4cc38;
    this->refCount = zero;
    _InterlockedIncrement(&DAT_145c08e70);
    this->owner = o;
    vt = &this->vftable;
    *vt = DAT_142d64f18;
    this->value = zero;
    this->fixedIndex = idx;
    this->field20 = 1;
    FUN_14089e960(this->owner, this);
    int initialValue;
    this->vftable = DAT_142d65088;
    int* result = FUN_140d89690(arg3, &initialValue);
    this->value = *result;
}
}   // namespace f4m_1410a3f90
