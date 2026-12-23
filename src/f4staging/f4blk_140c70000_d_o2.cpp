// src/f4staging/f4blk_140c70000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "TESForm.h"

// @f4 0x140c7d020
namespace f4m_140c7d020 {
// Returns a zero value.
float FUN_140c7d020()
{
    return 0.0f;
}
}   // namespace f4m_140c7d020

// @f4 0x140c7d030
namespace f4m_140c7d030 {
class ReferenceEffectController;

bool FUN_140c7d030(const ReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7d030

// @f4 0x140c7d040
namespace f4m_140c7d040 {
class ReferenceEffectController;

bool FUN_140c7d040(const ReferenceEffectController*)
{
    return true;
}
}   // namespace f4m_140c7d040

// @f4 0x140c7d050
namespace f4m_140c7d050 {
class ReferenceEffectController;

bool FUN_140c7d050(const ReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7d050

// @f4 0x140c7d060
namespace f4m_140c7d060 {
class ReferenceEffectController;

bool FUN_140c7d060(const ReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7d060

// @f4 0x140c7d070
namespace f4m_140c7d070 {
// Whether the controller's target reference (its virtual at +0x58) is an actor (ACHR).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESForm); formType after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x12];
    uint8_t formType;   // 1A (ENUM_FORM_ID: 0x41 is kACHR)
};

class Actor;

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm
{
public:
    Actor* AsActor();
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// The reference as an actor (ACHR), or null.
inline Actor* TESObjectREFR::AsActor()
{
    return formType == 0x41 ? static_cast<Actor*>(this) : NULL;
}

// src: RTTI (ReferenceEffectController); virtual slots by their vtable offset
class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual TESObjectREFR* unknown058();

    bool FUN_140c7d070();
};

bool ReferenceEffectController::FUN_140c7d070()
{
    TESObjectREFR* reference = unknown058();
    if (reference && reference->AsActor())
        return true;
    return false;
}
}   // namespace f4m_140c7d070

// @f4 0x140c7d0b0
namespace f4m_140c7d0b0 {
class ReferenceEffectController;

bool FUN_140c7d0b0(const ReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7d0b0

// @f4 0x140c7d0c0
namespace f4m_140c7d0c0 {
class ReferenceEffectController;

bool FUN_140c7d0c0(const ReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7d0c0

// @f4 0x140c7d0d0
namespace f4m_140c7d0d0 {
class ReferenceEffectController;

int FUN_140c7d0d0(const ReferenceEffectController*)
{
    return 0;
}
}   // namespace f4m_140c7d0d0

// @f4 0x140c7d0e0
namespace f4m_140c7d0e0 {
class ReferenceEffectController;

bool FUN_140c7d0e0(const ReferenceEffectController*)
{
    return true;
}
}   // namespace f4m_140c7d0e0

// @f4 0x140c7d0f0
namespace f4m_140c7d0f0 {
class ReferenceEffectController;

bool FUN_140c7d0f0(const ReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7d0f0

// @f4 0x140c7d100
namespace f4m_140c7d100 {
class ReferenceEffectController;

bool FUN_140c7d100(const ReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7d100

// @f4 0x140c7d110
namespace f4m_140c7d110 {
class ReferenceEffectController;

bool FUN_140c7d110(const ReferenceEffectController*)
{
    return true;
}
}   // namespace f4m_140c7d110

// @f4 0x140c7d120
namespace f4m_140c7d120 {
class ReferenceEffectController;

bool FUN_140c7d120(const ReferenceEffectController*)
{
    return true;
}
}   // namespace f4m_140c7d120

// @f4 0x140c7d130
namespace f4m_140c7d130 {
class ReferenceEffectController;

// src: RTTI (slot 30 of ReferenceEffectController's vtable, shared with 4 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c7d130(ReferenceEffectController* object)
{
}
}   // namespace f4m_140c7d130

// @f4 0x140c7d140
namespace f4m_140c7d140 {
extern char DAT_145c08da0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140c7d140() const;
};

const void* BGSProcedureRangeExecState::FUN_140c7d140() const
{
    return &DAT_145c08da0;
}
}   // namespace f4m_140c7d140

// @f4 0x140c7d150
namespace f4m_140c7d150 {
class ReferenceEffectController;

bool FUN_140c7d150(const ReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7d150

// @f4 0x140c7d160
namespace f4m_140c7d160 {
class ReferenceEffectController;

// src: RTTI (slot 33 of ReferenceEffectController's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c7d160(ReferenceEffectController* object)
{
}
}   // namespace f4m_140c7d160

// @f4 0x140c7d170
namespace f4m_140c7d170 {
class ReferenceEffectController;

// src: RTTI (slot 34 of ReferenceEffectController's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c7d170(ReferenceEffectController* object)
{
}
}   // namespace f4m_140c7d170

// @f4 0x140c7d180
namespace f4m_140c7d180 {
class CameraTargetHandle {
public:
    virtual void Reserved();
    virtual void Destroy();
    long referenceCount;
};

struct CameraTarget {
    char base[0x20];
    CameraTargetHandle handle;
};

struct CameraEffectController {
    char base[0x20];
    unsigned int ownerHandle;
};

extern void FUN_14000ac90(unsigned int* handle, CameraTarget** target);

CameraTarget* FUN_140c7d180(CameraEffectController* controller)
{
    CameraTarget* target = NULL;
    FUN_14000ac90(&controller->ownerHandle, &target);

    if (target) {
        CameraTargetHandle* handle = &target->handle;
        if (((_InterlockedExchangeAdd(&handle->referenceCount, -1) - 1) & 0x3ff) == 0)
            handle->Destroy();
    }

    return target;
}
}   // namespace f4m_140c7d180

// @f4 0x140c7d1d0
namespace f4m_140c7d1d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_140c7d1d0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140c7d1d0

// @f4 0x140c7d1e0
namespace f4m_140c7d1e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140c7d1e0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140c7d1e0

// @f4 0x140c7d1f0
namespace f4m_140c7d1f0 {
extern uint32_t DAT_1438cce04;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140c7d1f0(char* arg0)
{
    uint32_t value1 = DAT_1438cce04;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x24));
    bool value3 = value2 != value1;
    return value3;
}
}   // namespace f4m_140c7d1f0

// @f4 0x140c7d210
namespace f4m_140c7d210 {
extern "C" void FUN_14000ac90(void* self, void** out);

struct RefCounted_140c7d210 {
    void* vtable;
    volatile long refCount;
};

extern "C" void* FUN_140c7d210(void* self)
{
    void* result = nullptr;
    FUN_14000ac90(reinterpret_cast<uint8_t*>(self) + 0x24, &result);
    if (result != nullptr) {
        RefCounted_140c7d210* obj = reinterpret_cast<RefCounted_140c7d210*>(reinterpret_cast<uint8_t*>(result) + 0x20);
        long prev = _InterlockedExchangeAdd(&obj->refCount, -1);
        if ((prev - 1) & 0x3FF) {
        } else {
            void** vt = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(RefCounted_140c7d210*)>(vt[1])(obj);
        }
        result = *reinterpret_cast<void**>(&result);
    }
    return result;
}
}   // namespace f4m_140c7d210

// @f4 0x140c7d260
namespace f4m_140c7d260 {
class OwnedController;

bool FUN_140c7d260(const OwnedController*)
{
    return true;
}
}   // namespace f4m_140c7d260

// @f4 0x140c7d270
namespace f4m_140c7d270 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140c7d270(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value1 == 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        char* result3 = (*reinterpret_cast<char* (***)(char*)>(arg0))[11](arg0);
        if (result3 != 0) {
            char* value4 = *reinterpret_cast<char**>(result3);
            return (*reinterpret_cast<char* (***)(char*)>(result3))[140](result3);
        }
        return result3;
    }
    return value1;
}
}   // namespace f4m_140c7d270

// @f4 0x140c7d3a0
namespace f4m_140c7d3a0 {
// src: RTTI
class TESEffectShader : public TESForm
{
public:
    virtual ~TESEffectShader();
};

// src: RTTI
class BGSArtObject : public TESForm
{
public:
    virtual ~BGSArtObject();
};

struct Reader;

void FUN_140009f10(Reader* reader, void* value);
void FUN_140d06bc0(Reader* reader, uint32_t* value);
TESForm* FUN_140152c90(uint32_t formID);

inline TESForm* ReadForm_140c7d3a0(Reader* reader)
{
    uint32_t formID = 0;
    FUN_140d06bc0(reader, &formID);
    return FUN_140152c90(formID);
}

struct EffectData_140c7d3a0
{
    uint8_t          unk00[8];
    TESEffectShader* effectShader;   
    BGSArtObject*    artObject;      
    uint32_t         unk18;
    uint32_t         unk1c;
    uint32_t         unk20;
    uint32_t         unk24;
};

void FUN_140c7d3a0(EffectData_140c7d3a0* data, Reader* reader)
{
    FUN_140009f10(reader, &data->unk20);

    data->effectShader = dynamic_cast<TESEffectShader*>(ReadForm_140c7d3a0(reader));
    data->artObject = dynamic_cast<BGSArtObject*>(ReadForm_140c7d3a0(reader));

    return FUN_140009f10(reader, &data->unk24);
}
}   // namespace f4m_140c7d3a0

// @f4 0x140c7d550
namespace f4m_140c7d550 {
struct Source
{
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Object
{
    uint8_t unknown000[0x20];
    uint32_t unknown020;
};

extern uint32_t DAT_1438cce04;

void FUN_14000a8a0(uint32_t* result);

void FUN_140c7d550(Object* object, const Source* source)
{
    uint32_t field;
    if (source && (source->unknown028 & 0x3ff) == 0)
        field = DAT_1438cce04;
    else
        FUN_14000a8a0(&field);
    object->unknown020 = field;
}
}   // namespace f4m_140c7d550

// @f4 0x140c7d5a0
namespace f4m_140c7d5a0 {
struct BGSArtObject;

extern uint32_t DAT_1438cce04;

struct RefCountedObject {
    void* vtable;
    volatile long refCount;
    uint8_t pad10[0x18];
    uint8_t pad28[4];
    uint32_t flags;
};

extern RefCountedObject* DAT_145aa4378;
extern RefCountedObject* DAT_145aa4388;

struct BSPointerHandle {
    uint32_t handle;
};

extern "C" BSPointerHandle FUN_14000a8a0(BSPointerHandle* result, void* object);

extern void* DAT_142c5d9b8;
extern void* DAT_142c882e8;

class OwnedController {
public:
    void* vtable;
    uint64_t unk08;
    BGSArtObject* art;
    RefCountedObject* refObject;
    uint64_t handles;
    uint8_t unk28;
};

class OwnedCameraEffectController : public OwnedController {
public:
    OwnedCameraEffectController(BGSArtObject* apArt, bool abInheritRotation);

    bool bInheritRotation;
};

extern "C" void FUN_140c7d460(OwnedController* controller);

// src: PC_PDB_2019 0x140c7d5a0
OwnedCameraEffectController::OwnedCameraEffectController(BGSArtObject* apArt, bool abInheritRotation)
{
    OwnedController* base = this;
    RefCountedObject* ref = DAT_145aa4378;
    RefCountedObject* attachRoot = DAT_145aa4388;
    uint8_t inherit = abInheritRotation;

    base->vtable = &DAT_142c5d9b8;
    base->art = apArt;
    (&base->unk08)[0] = 0;
    base->refObject = ref;
    if (ref)
        _InterlockedIncrement(&ref->refCount);
    base->handles = 0;

    BSPointerHandle created;
    FUN_14000a8a0(&created, 0);
    *(uint32_t*)((uint8_t*)base + 0x24) = created.handle;

    uint32_t value;
    if (attachRoot && !(attachRoot->flags & 0x3ff))
        value = DAT_1438cce04;
    else {
        BSPointerHandle attachHandle;
        FUN_14000a8a0(&attachHandle, attachRoot);
        value = attachHandle.handle;
    }

    *(uint32_t*)((uint8_t*)base + 0x20) = value;
    FUN_140c7d460(base);
    base->vtable = &DAT_142c882e8;
    *(uint8_t*)((uint8_t*)base + 0x28) = inherit;
}
}   // namespace f4m_140c7d5a0

// @f4 0x140c7d660
namespace f4m_140c7d660 {
class OwnedCameraEffectController;

bool FUN_140c7d660(const OwnedCameraEffectController*)
{
    return true;
}
}   // namespace f4m_140c7d660

// @f4 0x140c7d670
namespace f4m_140c7d670 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

unsigned int FUN_140c7d670(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_140c7d670

// @f4 0x140c7d680
namespace f4m_140c7d680 {
class OwnedCameraEffectController;

bool FUN_140c7d680(const OwnedCameraEffectController*)
{
    return true;
}
}   // namespace f4m_140c7d680

// @f4 0x140c7d690
namespace f4m_140c7d690 {
struct CameraEffectSaveBuffer {
    char base[8];
    unsigned char* data;
    unsigned int capacity;
    unsigned int used;
};

struct OwnedCameraEffect {
    char base[0x28];
    unsigned char state;
};

extern void FUN_140d0a110(CameraEffectSaveBuffer*, unsigned int);
extern void FUN_140c7d2b0(OwnedCameraEffect*, CameraEffectSaveBuffer*);

void FUN_140c7d690(OwnedCameraEffect* effect, CameraEffectSaveBuffer* buffer)
{
    const unsigned char state = effect->state;
    const unsigned int next = buffer->used + 1;
    if (next > buffer->capacity)
        FUN_140d0a110(buffer, next);

    buffer->data[buffer->used] = state;
    buffer->used = next;
    FUN_140c7d2b0(effect, buffer);
}
}   // namespace f4m_140c7d690

// @f4 0x140c7d700
namespace f4m_140c7d700 {
void FUN_140d06e20(char*, char*, uint32_t, uint32_t);
void FUN_140c7d3a0(char*, char*);
extern char* DAT_145aa4378;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c7d700(char* arg0, char* arg1)
{
    FUN_140d06e20(arg1, (arg0 + 0x28), 1, 1);
    FUN_140c7d3a0(arg0, arg1);
    char* value3 = DAT_145aa4378;
    char* value4 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value4 != value3) {
        if (value3 != 0) {
            long value5 = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
        *reinterpret_cast<char**>((arg0 + 0x18)) = value3;
        if (value4 != 0) {
            long value6 = _InterlockedDecrement(reinterpret_cast<long*>((value4 + 0x8)));
            if (value6 == 0) {
                char* value7 = *reinterpret_cast<char**>(value4);
                (*reinterpret_cast<void (***)(char*)>(value4))[1](value4);
            }
        }
    }
}
}   // namespace f4m_140c7d700

// @f4 0x140c7d770
namespace f4m_140c7d770 {
// src: RTTI
class ReferenceEffectController
{
public:
    ReferenceEffectController() {}
    virtual ~ReferenceEffectController();

    void FUN_140c7d770();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void ReferenceEffectController::FUN_140c7d770()
{
    this->ReferenceEffectController::ReferenceEffectController();
}
}   // namespace f4m_140c7d770

// @f4 0x140c7d790
namespace f4m_140c7d790 {
// A 32-bit object handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

// An object with flag bits at +0x28.  src: reasoned name
struct Target {
    char unknown000[0x28];
    uint32_t flags;
};

extern Handle DAT_1438cce04;
void FUN_14000a8a0(Handle* handle, Target* target);

// An object holding a handle at +0x1c.  src: reasoned name
struct HandleHolder {
    char unknown000[0x1c];
    Handle handle;

    void FUN_140c7d790(Target* target);
};

// Stores the target's handle, or the null handle for a target with none of flag bits 0x3ff.
void HandleHolder::FUN_140c7d790(Target* target)
{
    HandleHolder* self = this;
    if (target && !(target->flags & 0x3ff)) {
        self->handle = DAT_1438cce04;
    } else {
        Handle made;
        FUN_14000a8a0(&made, target);
        self->handle = made;
    }
}
}   // namespace f4m_140c7d790

// @f4 0x140c7d7e0
namespace f4m_140c7d7e0 {
// FUN_140c7d7e0: calls virtual function 16 of the object held at +0x08.
// src: reasoned (name unknown)
class Inner_140c7d7e0 {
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
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();  // 80
};

struct Object_140c7d7e0 {
    uint64_t unk00;  // 00
    Inner_140c7d7e0* inner;  // 08

    void FUN_140c7d7e0();
};

void Object_140c7d7e0::FUN_140c7d7e0()
{
    inner->Unk10();
}
}   // namespace f4m_140c7d7e0

// @f4 0x140c7d800
namespace f4m_140c7d800 {
struct Inner_140c7d800
{
    uint8_t unk00[0x78];
    float value; // 0x78
};

struct Object_140c7d800
{
    float FUN_140c7d800() const;

    uint8_t unk00[0x8];
    Inner_140c7d800* inner; // 0x08
};

// Returns the inner object's value.
float Object_140c7d800::FUN_140c7d800() const
{
    return inner->value;
}
}   // namespace f4m_140c7d800

// @f4 0x140c7d810
namespace f4m_140c7d810 {
uint64_t FUN_140c4eb80(uint64_t);
uint64_t FUN_14006ffe0(uint64_t);

extern float DAT_142c48d60;

float FUN_140c7d810(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x84);
    if (!((static_cast<uint8_t>((value2 >> 12)) & 1) == 0)) {
        const uint64_t callResult1 = FUN_140c4eb80(value1);
        const uint64_t callResult2 = FUN_14006ffe0(callResult1);
        if (!(static_cast<uint8_t>(callResult2) != 0)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t callResult3 = FUN_140c4eb80(value5);
            const float value7 = *reinterpret_cast<const float*>(callResult3 + 0x128);
            return value7;
        }
        const float value5 = DAT_142c48d60;
        return value5;
    }
    const float value3 = DAT_142c48d60;
    return value3;
}
}   // namespace f4m_140c7d810

// @f4 0x140c7d870
namespace f4m_140c7d870 {
// FUN_140c7d870: calls virtual function 17 of the object held at +0x08.
// src: reasoned (name unknown)
class Inner_140c7d870 {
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
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();  // 88
};

struct Object_140c7d870 {
    uint64_t unk00;  // 00
    Inner_140c7d870* inner;  // 08

    void FUN_140c7d870();
};

void Object_140c7d870::FUN_140c7d870()
{
    inner->Unk11();
}
}   // namespace f4m_140c7d870

// @f4 0x140c7d890
namespace f4m_140c7d890 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140c7d890(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value2 = *reinterpret_cast<char**>((value1 + 0x40));
    return (value2 + 0xA0);
}
}   // namespace f4m_140c7d890

// @f4 0x140c7d8b0
namespace f4m_140c7d8b0 {
class TESForm
{
public:
    char pad00[0x1A];
    uint8_t formType;           // 0x1A
};

class Actor_140c7d8b0
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual uint32_t GetState();       // 0x348
};

class ActiveEffect_140c7d8b0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual TESForm* GetBaseObject();   // 0x20

    bool FUN_140c4fcb0(TESForm* form);

    char pad08[0x40 - 0x8];
    void* data;                 // 0x40
    Actor_140c7d8b0* target;    // 0x48
};

// src: RTTI (class name)
class ActiveEffectReferenceEffectController
{
public:
    bool FUN_140c7d8b0();

    void* vtable;                       // 0x00
    ActiveEffect_140c7d8b0* effect;     // 0x08
};

// Virtual slot 6: the effect is active for its (form type 0x41) base object, its target is in state 2 and it has data.
bool ActiveEffectReferenceEffectController::FUN_140c7d8b0()
{
    TESForm* form = effect->GetBaseObject();
    TESForm* typed = 0;
    if (form && form->formType == 0x41)
        typed = form;
    if (effect->FUN_140c4fcb0(typed) && effect->target->GetState() == 2 && effect->data)
        return true;
    return false;
}
}   // namespace f4m_140c7d8b0

// @f4 0x140c7d920
namespace f4m_140c7d920 {
// Bit 4 of the owning active effect's flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (ActiveEffect); the flags field is named in our own words, with a bit test of our own
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    unsigned char unknown008[0x7C];
    uint32_t flags;   // 084
};

// src: RTTI (ReferenceEffectController)
class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
};

// src: RTTI (ActiveEffectReferenceEffectController); the owner field is named in our own words
class ActiveEffectReferenceEffectController : public ReferenceEffectController
{
public:
    bool FUN_140c7d920();

    ActiveEffect* effect;   // 008
};

bool ActiveEffectReferenceEffectController::FUN_140c7d920()
{
    return effect->IsFlagSet(4);
}
}   // namespace f4m_140c7d920

// @f4 0x140c7d940
namespace f4m_140c7d940 {
struct Object;
struct Result0;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

struct Result0
{
	char pad00[0x70];
	unsigned int u70;
};

Result0* FUN_140c4eb80(unsigned __int64);

unsigned int FUN_140c7d940(Object* apThis)
{
	Result0* r0 = FUN_140c4eb80(apThis->u8);
	return (r0->u70 >> 0xc) & 1;
}
}   // namespace f4m_140c7d940

// @f4 0x140c7d970
namespace f4m_140c7d970 {
struct Object;
struct Result0;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

struct Result0
{
	char pad00[0x70];
	unsigned int u70;
};

Result0* FUN_140c4eb80(unsigned __int64);

unsigned int FUN_140c7d970(Object* apThis)
{
	Result0* r0 = FUN_140c4eb80(apThis->u8);
	return (r0->u70 >> 0xe) & 1;
}
}   // namespace f4m_140c7d970

// @f4 0x140c7d9a0
namespace f4m_140c7d9a0 {
void FUN_140c7e8f0(char*, uint64_t*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c7d9a0(char* arg0, uint64_t arg1)
{
    uint64_t out1;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1 = arg1;
    char* value2 = *reinterpret_cast<char**>((value1 + 0x68));
    if (value2 != 0) {
        FUN_140c7e8f0(value2, &out1, 0, 0);
    }
}
}   // namespace f4m_140c7d9a0

// @f4 0x140c7d9e0
namespace f4m_140c7d9e0 {
extern "C" void FUN_14000ac90(void* self, void** out);

struct RefCounted_140c7d9e0 {
    void* vtable;
    volatile long refCount;
};

extern "C" void* FUN_140c7d9e0(void* self)
{
    void* result = nullptr;
    FUN_14000ac90(static_cast<uint8_t*>(self) + 0x1c, &result);
    if (result != nullptr) {
        RefCounted_140c7d9e0* obj = reinterpret_cast<RefCounted_140c7d9e0*>(static_cast<uint8_t*>(result) + 0x20);
        long prev = _InterlockedExchangeAdd(&obj->refCount, -1);
        if ((prev - 1) & 0x3ff) {
        } else {
            void** vt = static_cast<void**>(obj->vtable);
            typedef void (*Fn)(void*);
            Fn fn = reinterpret_cast<Fn>(vt[1]);
            fn(obj);
        }
    }
    return result;
}
}   // namespace f4m_140c7d9e0

// @f4 0x140c7da30
namespace f4m_140c7da30 {
// The hit effect art: none when flag bit 2 is set, otherwise the base effect's art, chosen with flag bit 12.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSArtObject)
class BGSArtObject;

// src: RTTI (EffectSetting)
class EffectSetting
{
public:
    BGSArtObject* FUN_14006ff40(bool option) const;   // the effect's art for a reference
};

// A bit of a flag word.
inline bool IsBitSet(uint32_t flags, uint32_t bit)
{
    return static_cast<bool>((flags >> bit) & 1);
}

// src: RTTI (ActiveEffect); the flags field is named in our own words
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    EffectSetting* FUN_140c4eb80() const;   // the effect's base object

    unsigned char unknown008[0x7C];
    uint32_t flags;   // 084
};

// src: RTTI (ReferenceEffectController)
class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
};

// src: RTTI (ActiveEffectReferenceEffectController); the owner field is named in our own words
class ActiveEffectReferenceEffectController : public ReferenceEffectController
{
public:
    BGSArtObject* FUN_140c7da30();

    ActiveEffect* effect;   // 008
};

BGSArtObject* ActiveEffectReferenceEffectController::FUN_140c7da30()
{
    ActiveEffect* owner = effect;
    uint32_t flags = owner->flags;
    if (!IsBitSet(flags, 2))
        return owner->FUN_140c4eb80()->FUN_14006ff40(IsBitSet(flags, 12));
    return NULL;
}
}   // namespace f4m_140c7da30

// @f4 0x140c7da80
namespace f4m_140c7da80 {
// The hit effect shader: none when flag bit 1 is set, otherwise the base effect's shader, chosen with flag bit 12.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESEffectShader)
class TESEffectShader;

// src: RTTI (EffectSetting)
class EffectSetting
{
public:
    TESEffectShader* FUN_14006ff00(bool option) const;   // the effect's shader for a reference
};

// A bit of a flag word.
inline bool IsBitSet(uint32_t flags, uint32_t bit)
{
    return static_cast<bool>((flags >> bit) & 1);
}

// src: RTTI (ActiveEffect); the flags field is named in our own words
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    EffectSetting* FUN_140c4eb80() const;   // the effect's base object

    unsigned char unknown008[0x7C];
    uint32_t flags;   // 084
};

// src: RTTI (ReferenceEffectController)
class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
};

// src: RTTI (ActiveEffectReferenceEffectController); the owner field is named in our own words
class ActiveEffectReferenceEffectController : public ReferenceEffectController
{
public:
    TESEffectShader* FUN_140c7da80();

    ActiveEffect* effect;   // 008
};

TESEffectShader* ActiveEffectReferenceEffectController::FUN_140c7da80()
{
    ActiveEffect* owner = effect;
    uint32_t flags = owner->flags;
    if (!IsBitSet(flags, 1))
        return owner->FUN_140c4eb80()->FUN_14006ff00(IsBitSet(flags, 12));
    return NULL;
}
}   // namespace f4m_140c7da80

// @f4 0x140c7dad0
namespace f4m_140c7dad0 {
class ActiveEffectReferenceEffectController;

bool FUN_140c7dad0(const ActiveEffectReferenceEffectController*)
{
    return false;
}
}   // namespace f4m_140c7dad0

// @f4 0x140c7dae0
namespace f4m_140c7dae0 {
struct ActiveEffectReferenceEffectController;
struct Entry;
struct Node;

struct ActiveEffectReferenceEffectController
{
    bool EffectShouldFaceTarget();

    uint8_t unknown000[0x8];
    void* unknown008;
};

struct Entry
{
    uint8_t unknown000[0x138];
    Node* unknown138;
};

struct Node
{
    uint8_t unknown000[0x30];
    uint8_t unknown030;
};

Entry* FUN_140c4eb80(void*);  // ActiveEffect::QEffectSetting (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, class names)
bool ActiveEffectReferenceEffectController::EffectShouldFaceTarget()
{
    Entry* entry;

    if (this->unknown008 != NULL)
    {
        entry = FUN_140c4eb80(this->unknown008);
        if (entry != NULL)
        {
            entry = FUN_140c4eb80(this->unknown008);
            if (entry->unknown138 != 0)
            {
                entry = FUN_140c4eb80(this->unknown008);
                if ((entry->unknown138->unknown030 & 1) != 0)
                {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_140c7dae0

// @f4 0x140c7db40
namespace f4m_140c7db40 {
class ActiveEffectReferenceEffectController;

// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class EffectHandleRefObject {
public:
    virtual ~EffectHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct EffectTargetReference {
    uint8_t unk00[0x20];
    EffectHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference: releasing it drops the handle reference count)
struct EffectTargetPointer {
    EffectTargetReference* object;

    // src: modding community (the reference's handle reference released without clearing the pointer)
    void Release()
    {
        if (object) {
            EffectHandleRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

// src: modding community (ObjectRefHandle: a 32-bit handle to a reference)
struct EffectRefHandle {
    uint32_t value;

    EffectRefHandle(uint32_t handle) : value(handle) {}
    EffectRefHandle(const EffectRefHandle& other) : value(other.value) {}
};

// src: reasoned layout from this function: the active effect, its target's handle at +0x38
struct ControllerActiveEffectView {
    uint8_t unk00[0x38];
    uint32_t targetHandle;  // 38
};

// src: RTTI (.?AVActiveEffectReferenceEffectController@@); fields from this function
struct ActiveEffectControllerView {
    void* vtable;
    ControllerActiveEffectView* effect;  // 08
};

extern uint32_t DAT_1438cce04;  // the null reference handle
bool FUN_140023870(const EffectRefHandle& handle, EffectTargetPointer& reference) throw();  // looks the handle up (modding community: LookupREFRByHandle)

// src: RTTI (slot 24 of ActiveEffectReferenceEffectController's vtable); the function's name is not known. Returns
// the reference the effect is on, looked up from the effect's target handle (the null handle without an effect).
EffectTargetReference* FUN_140c7db40(ActiveEffectControllerView* controller)
{
    EffectRefHandle handle = controller->effect ? EffectRefHandle(controller->effect->targetHandle) : EffectRefHandle(DAT_1438cce04);
    EffectTargetPointer reference;
    reference.object = 0;
    FUN_140023870(handle, reference);
    reference.Release();
    return reference.object;
}
}   // namespace f4m_140c7db40

// @f4 0x140c7dbc0
namespace f4m_140c7dbc0 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct SourceStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" void FUN_140c7dbc0(TargetStruct* dest, SourceStruct* src)
{
    dest->unk10 = src->unk00;
    dest->unk14 = src->unk04;
    dest->unk18 = src->unk08;
}
}   // namespace f4m_140c7dbc0

// @f4 0x140c7dbe0
namespace f4m_140c7dbe0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_140c7dbe0(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_140c7dbe0

// @f4 0x140c7dbf0
namespace f4m_140c7dbf0 {
class NiAVObject;
class TESObjectREFR
{
public:
    virtual void vfn000() {} virtual void vfn001() {} virtual void vfn002() {} virtual void vfn003() {}
    virtual void vfn004() {} virtual void vfn005() {} virtual void vfn006() {} virtual void vfn007() {}
    virtual void vfn008() {} virtual void vfn009() {} virtual void vfn010() {} virtual void vfn011() {}
    virtual void vfn012() {} virtual void vfn013() {} virtual void vfn014() {} virtual void vfn015() {}
    virtual void vfn016() {} virtual void vfn017() {} virtual void vfn018() {} virtual void vfn019() {}
    virtual void vfn020() {} virtual void vfn021() {} virtual void vfn022() {} virtual void vfn023() {}
    virtual void vfn024() {} virtual void vfn025() {} virtual void vfn026() {} virtual void vfn027() {}
    virtual void vfn028() {} virtual void vfn029() {} virtual void vfn030() {} virtual void vfn031() {}
    virtual void vfn032() {} virtual void vfn033() {} virtual void vfn034() {} virtual void vfn035() {}
    virtual void vfn036() {} virtual void vfn037() {} virtual void vfn038() {} virtual void vfn039() {}
    virtual void vfn040() {} virtual void vfn041() {} virtual void vfn042() {} virtual void vfn043() {}
    virtual void vfn044() {} virtual void vfn045() {} virtual void vfn046() {} virtual void vfn047() {}
    virtual void vfn048() {} virtual void vfn049() {} virtual void vfn050() {} virtual void vfn051() {}
    virtual void vfn052() {} virtual void vfn053() {} virtual void vfn054() {} virtual void vfn055() {}
    virtual void vfn056() {} virtual void vfn057() {} virtual void vfn058() {} virtual void vfn059() {}
    virtual void vfn060() {} virtual void vfn061() {} virtual void vfn062() {} virtual void vfn063() {}
    virtual void vfn064() {} virtual void vfn065() {} virtual void vfn066() {} virtual void vfn067() {}
    virtual void vfn068() {} virtual void vfn069() {} virtual void vfn070() {} virtual void vfn071() {}
    virtual void vfn072() {} virtual void vfn073() {} virtual void vfn074() {} virtual void vfn075() {}
    virtual void vfn076() {} virtual void vfn077() {} virtual void vfn078() {} virtual void vfn079() {}
    virtual void vfn080() {} virtual void vfn081() {} virtual void vfn082() {} virtual void vfn083() {}
    virtual void vfn084() {} virtual void vfn085() {} virtual void vfn086() {} virtual void vfn087() {}
    virtual void vfn088() {} virtual void vfn089() {} virtual void vfn090() {} virtual void vfn091() {}
    virtual void vfn092() {} virtual void vfn093() {} virtual void vfn094() {} virtual void vfn095() {}
    virtual void vfn096() {} virtual void vfn097() {} virtual void vfn098() {} virtual void vfn099() {}
    virtual void vfn100() {} virtual void vfn101() {} virtual void vfn102() {} virtual void vfn103() {}
    virtual void vfn104() {} virtual void vfn105() {} virtual void vfn106() {} virtual void vfn107() {}
    virtual void vfn108() {} virtual void vfn109() {} virtual void vfn110() {} virtual void vfn111() {}
    virtual void vfn112() {} virtual void vfn113() {} virtual void vfn114() {} virtual void vfn115() {}
    virtual void vfn116() {} virtual void vfn117() {} virtual void vfn118() {} virtual void vfn119() {}
    virtual void vfn120() {} virtual void vfn121() {} virtual void vfn122() {} virtual void vfn123() {}
    virtual void vfn124() {} virtual void vfn125() {} virtual void vfn126() {} virtual void vfn127() {}
    virtual void vfn128() {} virtual void vfn129() {} virtual void vfn130() {} virtual void vfn131() {}
    virtual void vfn132() {} virtual void vfn133() {} virtual void vfn134() {} virtual void vfn135() {}
    virtual void vfn136() {} virtual void vfn137() {} virtual void vfn138() {} virtual void vfn139() {}
    virtual NiAVObject* Get3D() const;
};

class MagicTarget
{
public:
    struct AddTargetData;
    virtual ~MagicTarget();
    virtual bool AddTarget(AddTargetData& data);
    virtual TESObjectREFR* GetTargetStatsObject();
};

class ActiveEffect
{
public:
    MagicTarget* GetTarget() const { return target; }

private:
    char pad[0x58];
    MagicTarget* target;
};

class ActiveEffectReferenceEffectController
{
public:
    virtual bool GetAllowNo3D() const;

private:
    ActiveEffect* effect;
};

// src: PC_PDB_2019 0x140c7dbf0
bool ActiveEffectReferenceEffectController::GetAllowNo3D() const
{
    if (effect && effect->GetTarget())
    {
        TESObjectREFR* target = effect->GetTarget()->GetTargetStatsObject();
        if (!target)
            return false;
        if (target->Get3D())
            return true;
    }
    return false;
}
}   // namespace f4m_140c7dbf0

// @f4 0x140c7dcb0
namespace f4m_140c7dcb0 {
void FUN_140009f10(void* arg, uint32_t* handle);

// src: RTTI (ActiveEffectReferenceEffectController, virtual function slot 34)
struct ActiveEffectReferenceEffectController {
    virtual void FUN_140c7dcb0(void* arg);

    uint8_t pad08[0x14];
    uint32_t targetHandle;
};

// Passes the argument and this controller's reference handle on to the shared handler.
void ActiveEffectReferenceEffectController::FUN_140c7dcb0(void* arg)
{
    FUN_140009f10(arg, &targetHandle);
}
}   // namespace f4m_140c7dcb0

// @f4 0x140c7dcd0
namespace f4m_140c7dcd0 {
struct Inner_140c7dcd0
{
    char pad00[0x20];
    void* field20;          // 0x20
    void* field28;          // 0x28
};

struct Object_140c7dcd0
{
    char pad00[0xb0];
    void* fieldB0;          // 0xb0
    char padb8[0x130 - 0xb8];
    void* field130;         // 0x130
    char pad138[8];
    Inner_140c7dcd0* inner; // 0x140
};

class Actor_140c7dcd0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void v4e();
    virtual void v4f();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v5a();
    virtual void v5b();
    virtual void v5c();
    virtual void v5d();
    virtual void v5e();
    virtual void v5f();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v6a();
    virtual void v6b();
    virtual void v6c();
    virtual void v6d();
    virtual void v6e();
    virtual void v6f();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v7a();
    virtual void v7b();
    virtual void v7c();
    virtual void v7d();
    virtual void v7e();
    virtual void v7f();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v8a();
    virtual void v8b();
    virtual void v8c();
    virtual void v8d();
    virtual bool IsPlayer();    // 0x470
};

Object_140c7dcd0* FUN_140078040(void* handle) throw();

extern Actor_140c7dcd0* DAT_1459d6fd0;

class WeaponEnchantmentController
{
public:
    WeaponEnchantmentController(void* owner, Actor_140c7dcd0* actor, void* handle);
    virtual ~WeaponEnchantmentController();

    void* owner;            // 0x08
    Actor_140c7dcd0* actor; // 0x10
    void* value18;          // 0x18
    void* value20;          // 0x20
    void* value28;          // 0x28
    void* value30;          // 0x30
    bool flag38;            // 0x38
};

WeaponEnchantmentController::WeaponEnchantmentController(void* ownerArg, Actor_140c7dcd0* actorArg, void* handle)
    : owner(ownerArg), actor(actorArg), value28(0), value30(0)
{
    Object_140c7dcd0* object = FUN_140078040(handle);
    value18 = object ? (object->inner ? object->inner->field28 : object->fieldB0) : 0;
    value20 = object ? (object->inner ? object->inner->field20 : object->field130) : 0;
    flag38 = actorArg && actorArg == DAT_1459d6fd0 && actorArg->IsPlayer();
}
}   // namespace f4m_140c7dcd0

// @f4 0x140c7ddc0
namespace f4m_140c7ddc0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_140c7ddc0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140c7ddc0

// @f4 0x140c7ddd0
namespace f4m_140c7ddd0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_140c7ddd0(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_140c7ddd0

// @f4 0x140c7dde0
namespace f4m_140c7dde0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_140c7dde0(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_140c7dde0

// @f4 0x140c7ddf0
namespace f4m_140c7ddf0 {
class WeaponEnchantmentController;

bool FUN_140c7ddf0(const WeaponEnchantmentController*)
{
    return false;
}
}   // namespace f4m_140c7ddf0

// @f4 0x140c7de00
namespace f4m_140c7de00 {
// src: PC_PDB_2019 0x140c7de00
// WeaponEnchantmentController::GetAttachRoot -- virtual function slot 15.

class TESObjectWEAP;
class BGSEquipSlot;
class NiAVObject;

namespace MagicSystem { enum CastingSource { kCastingSource_Default = 0 }; }

class BGSEquipIndex { public: unsigned int value; };

class RefObj {
public:
    void** vptr;
    volatile long refCount;
};

template <class T> class BGSObjectInstanceT {
public:
    T*       ptr;      // +0x00
    RefObj*  refObj;   // +0x08
    ~BGSObjectInstanceT()
    {
        RefObj* r = refObj;
        if (r && _InterlockedDecrement(&r->refCount) == 0)
            ((void (*)(RefObj*, unsigned int))r->vptr[0])(r, 1);
    }
    operator T*() const { return ptr; }
};

class TESObjectREFR {
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* slot) const;
};

class Actor : public TESObjectREFR {
public:
    const BGSEquipSlot* GetMagicEquipSlot(MagicSystem::CastingSource src) const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex idx) const;
};

extern "C" { extern void* const DAT_1459d6fd0; }

class WeaponEnchantmentController {
public:
    virtual NiAVObject* GetAttachRoot() const;
private:
    void SetAttachRoot();
    void*         pCaster;        // +0x08
    Actor*        pTarget;        // +0x10
    void*         pShader;        // +0x18
    void*         pArt;           // +0x20
    NiAVObject*   pAttachRoot;    // +0x28
    void*         pLastWeapon;    // +0x30
    bool          bFirstPerson;   // +0x38
};

NiAVObject* WeaponEnchantmentController::GetAttachRoot() const
{
    void** casterVt = *(void***)pCaster;
    int source = ((int (*)(void*))casterVt[0xb0 / 8])(pCaster);

    Actor* target = pTarget;
    const BGSEquipSlot* slot = target->GetMagicEquipSlot((MagicSystem::CastingSource)source);
    TESObjectWEAP* weapon = target->GetCurrentWeapon(target->GetEquipIndex(slot));

    if (!weapon || weapon != pLastWeapon)
        ((WeaponEnchantmentController*)this)->pAttachRoot = 0;

    bool firstPerson = (pTarget == DAT_1459d6fd0) && !((bool (*)(void*))(*(void***)pTarget)[0x470 / 8])(pTarget);

    if (!pAttachRoot || firstPerson != bFirstPerson)
        ((WeaponEnchantmentController*)this)->SetAttachRoot();

    return pAttachRoot;
}
}   // namespace f4m_140c7de00
