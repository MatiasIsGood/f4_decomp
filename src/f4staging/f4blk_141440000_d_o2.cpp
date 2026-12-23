// src/f4staging/f4blk_141440000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>

// @f4 0x14144d040
namespace f4m_14144d040 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_14144d040(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 11, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_14144d040

// @f4 0x14144d0c0
namespace f4m_14144d0c0 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_14144d0c0(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 160, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_14144d0c0

// @f4 0x14144d150
namespace f4m_14144d150 {
uint64_t FUN_14134b0d0(uint64_t, uint64_t, uint8_t, uint32_t, uint32_t, uint64_t);

uint64_t FUN_14144d150(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint64_t callResult1 = FUN_14134b0d0(arg1, arg2, 1, static_cast<uint32_t>(arg3), static_cast<uint32_t>(arg4), arg5);
    return callResult1;
}
}   // namespace f4m_14144d150

// @f4 0x14144d180
namespace f4m_14144d180 {
void* FUN_14134b0d0(void* a, void* b, void* c, void* d, unsigned int e, void* f);

// src: reasoned; forwards to FUN_14134b0d0 with two null arguments in between. Name unknown.
void* FUN_14144d180(void* a, void* b, unsigned int e, void* f)
{
    return FUN_14134b0d0(a, b, 0, 0, e, f);
}
}   // namespace f4m_14144d180

// @f4 0x14144d1d0
namespace f4m_14144d1d0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14144d1d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14144d1d0

// @f4 0x14144d220
namespace f4m_14144d220 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14144d220(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14144d220

// @f4 0x14144d270
namespace f4m_14144d270 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 17 as "Race".  src: STRING "Race"
void FUN_14144d270(Holder* holder)
{
    holder->sink->Report(17, "Race");
}
}   // namespace f4m_14144d270

// @f4 0x14144d290
namespace f4m_14144d290 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14144d290(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14144d290

// @f4 0x14144d2a0
namespace f4m_14144d2a0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14144d2a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14144d2a0

// @f4 0x14144d330
namespace f4m_14144d330 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14144d330(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14144d330

// @f4 0x14144d380
namespace f4m_14144d380 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14144d380(ManagedObject* const& object)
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
}   // namespace f4m_14144d380

// @f4 0x14144d3e0
namespace f4m_14144d3e0 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 123 as "Shout".  src: STRING "Shout"
void FUN_14144d3e0(Holder* holder)
{
    holder->sink->Report(123, "Shout");
}
}   // namespace f4m_14144d3e0

// @f4 0x14144d400
namespace f4m_14144d400 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 54 as "SoulGem".  src: STRING "SoulGem"
void FUN_14144d400(Holder* holder)
{
    holder->sink->Report(54, "SoulGem");
}
}   // namespace f4m_14144d400

// @f4 0x14144d420
namespace f4m_14144d420 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14144d420(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14144d420

// @f4 0x14144d440
namespace f4m_14144d440 {
// An intrusive handle whose first word holds the controlled object, or null when empty.
struct RefHandle {
    void* object;
};

struct HandleOwner {
    RefHandle* pending;   // offset 0
    RefHandle* current;   // offset 8
};

// BSTSmartPointerPrivate::IfHelperDummy — the error callback installed in handles.  src: string in executable
void FUN_141b45660();

typedef void (*NotifyFn)();

bool FUN_14144d440(HandleOwner* owner, RefHandle* other)
{
    NotifyFn otherFn = &FUN_141b45660;
    NotifyFn pendingFn = otherFn;
    if (!owner->pending->object)
        pendingFn = nullptr;
    if (!other->object)
        otherFn = nullptr;
    if (otherFn == pendingFn)
        owner->current->object = other;
    return owner->current->object == nullptr;
}
}   // namespace f4m_14144d440

// @f4 0x14144d620
namespace f4m_14144d620 {
// src: PC_PDB_2019 0x14144d620

class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();

    void* data;
};

class NiAVObject;
class BGSSoundDescriptorForm;
class TESForm;

class BSISoundDescriptor {
public:
    struct ExtraResolutionData;

    virtual void d00();
    uint8_t unk_0008[0x18];
};

class TESObjectREFR {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiAVObject* Get3D() const;

    uint8_t unk_0008[0xc8];
    NiPoint3 location;
};

class BSSoundHandle {
public:
    BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}

    void SetObjectToFollow(NiAVObject* object) throw();
    bool Play() throw();

    uint32_t soundID;
    bool assumeSuccess;
    int8_t state;
};

class TESFormBase {
public:
    virtual void f00();
    uint8_t unk_0008[0x18];
};

class BGSSoundDescriptorForm : public TESFormBase, public BSISoundDescriptor {
public:
    uint8_t unk_0050[8];
};

class BSAudioManager {
public:
    float GetListenerDistance(const NiPoint3& position) const throw();
    bool GetSoundHandle(BSSoundHandle& handle, const BSISoundDescriptor& descriptor, float distance, unsigned int flags, BSISoundDescriptor::ExtraResolutionData* extra) throw();
};

namespace TESAudio {
bool SoundDistanceTest(const BGSSoundDescriptorForm& descriptor, const TESObjectREFR& source, const NiPoint3* position) throw();
}

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T a_message) : message(a_message) {}

    T message;
    BSFixedString string;
};

}  // namespace Internal

namespace ErrorLogger {
enum Severity {
    kInfo,
    kWarning,
    kError,
    kFatal
};
}  // namespace ErrorLogger

enum Type {
    kType_None,
    kType_Object,
    kType_String,
    kType_Int,
    kType_Float,
    kType_Bool
};

class TypeInfo {
public:
    enum RawType {
        kNone,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool
    };

    explicit TypeInfo(Type code) { raw = 0; value.type = code; }

    RawType GetRawType() const throw();

    union {
        uint64_t raw;
        struct {
            uint32_t type;
            uint32_t reserved;
        } value;
    };
};

class Variable {
public:
    Variable() : type(kType_None) { data = 0; }
    ~Variable() throw() { Cleanup(); }

    TypeInfo type;
    uint64_t data;

private:
    void Cleanup() throw();
};

class IVirtualMachine {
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
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void SetReturn(unsigned int stackId, const Variable& value);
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
    virtual void ReportError(const ICachedErrorMessage& message, unsigned int stackId, ErrorLogger::Severity severity);

    template <class T>
    void PostErrorToLogger(T& message, unsigned int stackId, ErrorLogger::Severity severity) const throw();
};

}  // namespace BSScript

namespace GameScript {
class SoundCallbackMgr {
public:
    bool WaitForSoundFinished(BSSoundHandle& handle, unsigned int stackId, BSScript::IVirtualMachine* vm) throw();
};
}

extern uint8_t DAT_143822a70;
extern GameScript::SoundCallbackMgr* DAT_145add0c8;
BSAudioManager* FUN_141ac9a70() throw();

namespace GameScript {
namespace {
bool latentMem_Sound_PlayAndWait(BSScript::IVirtualMachine* vm, unsigned int stackId, BGSSoundDescriptorForm* self, TESObjectREFR* source) throw()
{
    if (source) {
        NiAVObject* object3D = source->Get3D();
        if (object3D) {
            if (DAT_143822a70 && TESAudio::SoundDistanceTest(*self, *source, 0)) {
                BSSoundHandle handle;
                float distance = FUN_141ac9a70()->GetListenerDistance(source->location);
                FUN_141ac9a70()->GetSoundHandle(handle, *self, distance, 0x11, 0);
                handle.SetObjectToFollow(object3D);
                if (DAT_145add0c8->WaitForSoundFinished(handle, stackId, vm)) {
                    handle.Play();
                    return true;
                }
                vm->PostErrorToLogger("Failed to set up sound callback", stackId, BSScript::ErrorLogger::kError);
            }
        } else {
            vm->PostErrorToLogger("Object reference has no 3D", stackId, BSScript::ErrorLogger::kError);
        }
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> error("Cannot play a sound from a None object");
        vm->ReportError(error, stackId, BSScript::ErrorLogger::kError);
    }
    {
        BSScript::Variable result;
        result.type = BSScript::TypeInfo(BSScript::kType_Bool);
        if (result.type.GetRawType() == BSScript::TypeInfo::kBool) {
            result.data = 0;
        }
        vm->SetReturn(stackId, result);
    }
    return true;
}
}
}
}   // namespace f4m_14144d620

// @f4 0x14144d810
namespace f4m_14144d810 {
namespace BSScript {
class IVirtualMachine;
}

struct BSSoundHandle {
    uint32_t id;
    uint8_t field04;
    uint8_t field04_hi;
};

struct CachedErrorMessage {
    const void* const* vtable;
    const char* text;
};

extern const void* const DAT_142d8dce0[];
extern const char DAT_142db2298[];

void FUN_141ac8110(BSSoundHandle* handle);
void FUN_141b41ca0(void* string);
void FUN_141b41e60(void* string);
void FUN_14270a120(CachedErrorMessage* error);
void FUN_14270a140(CachedErrorMessage* error);

namespace GameScript {
namespace {
// src: PC_PDB_2019 0x14144d810
void st_Sound_StopInstance(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, unsigned int arg1)
{
    BSSoundHandle hsoundHandle;
    CachedErrorMessage error;
    void* message;

    if (arg1 != 0) {
        hsoundHandle.id = arg1;
        hsoundHandle.field04 = 0x0; hsoundHandle.field04_hi = 0x0;
        FUN_141ac8110(&hsoundHandle);
        return;
    }

    FUN_14270a120(&error);
    error.vtable = DAT_142d8dce0;
    error.text = DAT_142db2298;
    message = reinterpret_cast<uint8_t*>(&error) + 0x10;
    FUN_141b41ca0(message);
    reinterpret_cast<void(__fastcall**)(void*, CachedErrorMessage*, unsigned int, unsigned int)>(
        *reinterpret_cast<void***>(apVM))[0x1e0 / 8](apVM, &error, auiStackID, 2);
    FUN_141b41e60(message);
    FUN_14270a140(&error);
}
}
}
}   // namespace f4m_14144d810

// @f4 0x14144d8b0
namespace f4m_14144d8b0 {
namespace BSScript {
class IVirtualMachine {
public:
    void** vtable;
    unsigned char pad08[8];
};
}

extern "C" {

bool FUN_141ac8450(void* handle, float volume);
void FUN_14270a120(void* error);
void FUN_14270a140(void* error);
void FUN_141b41ca0(void** str);
void FUN_141b41e60(void** str);

}

extern const void* const DAT_142d8dce0[];
extern const char DAT_142db22c8[];

namespace GameScript {
namespace {

struct SoundHandle14144d8b0 {
    uint32_t handle;
    uint8_t pad04;
    uint8_t pad04_hi;
};

struct ErrorMessage14144d8b0 {
    const void* const* vtable;
    const char* text;
    void* message;
};

// src: PC_PDB_2019 0x14144d8b0
void st_Sound_SetInstanceVolume(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, unsigned int arg1, float arg2)
{
    unsigned int stackId = auiStackID;
    if (arg1 != 0) {
        SoundHandle14144d8b0 hsoundHandle;
        hsoundHandle.handle = arg1;
        hsoundHandle.pad04 = 0x0; hsoundHandle.pad04_hi = 0x0;
        FUN_141ac8450(&hsoundHandle, arg2);
        return;
    }

    ErrorMessage14144d8b0 error;
    FUN_14270a120(&error);
    error.vtable = DAT_142d8dce0;
    error.text = DAT_142db22c8;
    FUN_141b41ca0(&error.message);
    reinterpret_cast<void (*)(BSScript::IVirtualMachine*, ErrorMessage14144d8b0*, uint32_t, uint32_t)>(apVM->vtable[60])(apVM, &error, stackId, 2);
    FUN_141b41e60(&error.message);
    FUN_14270a140(&error);
}

}
}
}   // namespace f4m_14144d8b0

// @f4 0x14144d960
namespace f4m_14144d960 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 132 as "Sound".  src: STRING "Sound"
void FUN_14144d960(Holder* holder)
{
    holder->sink->Report(132, "Sound");
}
}   // namespace f4m_14144d960

// @f4 0x14144d980
namespace f4m_14144d980 {
class BGSSoundDescriptorForm;
class TESObjectREFR;
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch DAT_142db2498, DAT_142d9e608, DAT_142db2578;
extern void FUN_14270da50(NativeFunctionBase *, const char *, const char *,
                          bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
  void (*precedingMethods[27])();
  void (*bindNativeMethod)(PapyrusVM *, NativeFunctionBase *);
};
struct PapyrusVM {
  const VMDispatch *methods;
};

struct ParameterType {
  union TypeData {
    uintptr_t value;
    unsigned rawType;
  } data;

  ParameterType &operator=(const ParameterType &other) {
    data = other.data;
    return *this;
  }
  ParameterType() {}
  ParameterType(unsigned type) {
    data.value = 0;
    data.rawType = type;
  }
};
struct NativeParameter {
  const char *name;
  ParameterType type;
};

struct ParameterList {
  NativeParameter *entries;
  unsigned short parameterCount;
  unsigned short totalCount;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) int DAT_146a8c9c0;
extern void FUN_141b0f450(MemoryManager *, int *) throw();
extern void *FUN_141b0efd0(MemoryManager *, size_t, size_t, bool) throw();

namespace BSScript {
struct StaticFunctionTag;
}
enum MemoryCategory { ScriptTypes = 18, NativeRegistration = 23 };

class MemoryContext {
  int previous;

public:
  MemoryContext(int category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  void restore() const { DAT_146a8c9c0 = previous; }
};

struct NativeFunctionBase {
  const NativeDispatch *dispatch;
  unsigned references;
  const char *functionName;
  const char *objectName;
  const char *stateName;
  ParameterType result;
  ParameterList parameters;
  bool isStatic;
  bool callableFromTasklets, isLatent;
  unsigned userFlags;
  const char *documentation;
  NativeFunctionBase() {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
  }
  static void operator delete(void *);
  NativeFunctionBase(const char *name, const char *object, bool isStatic,
                     unsigned arity) throw() {
    FUN_14270da50(this, name, object, isStatic, arity);
  }
};

namespace GameScript { class SoundCallbackMgr; }
extern GameScript::SoundCallbackMgr DAT_145adf140;
extern GameScript::SoundCallbackMgr* DAT_145add0c8;
extern GameScript::SoundCallbackMgr* FUN_141355b00(GameScript::SoundCallbackMgr*);
typedef unsigned (*PlayCallback)(PapyrusVM*, unsigned, BGSSoundDescriptorForm*, TESObjectREFR*);
typedef bool (*WaitCallback)(PapyrusVM*, unsigned, BGSSoundDescriptorForm*, TESObjectREFR*);
extern unsigned FUN_14144d480(PapyrusVM*, unsigned, BGSSoundDescriptorForm*, TESObjectREFR*);
extern bool FUN_14144d620(PapyrusVM*, unsigned, BGSSoundDescriptorForm*, TESObjectREFR*);
extern void FUN_14144d810(PapyrusVM*, unsigned, BSScript::StaticFunctionTag*, unsigned);
extern void FUN_14144d8b0(PapyrusVM*, unsigned, BSScript::StaticFunctionTag*, unsigned, float);
extern NativeFunctionBase* FUN_14144df30(void*, const char*, const char*, PlayCallback, PapyrusVM**) throw();
extern void FUN_14144e030(NativeFunctionBase*, const char*, const char*, WaitCallback, PapyrusVM**) throw();

struct PlayNative : NativeFunctionBase { PlayCallback callback; };
struct WaitNative : NativeFunctionBase {
    WaitCallback callback;
    WaitNative(PapyrusVM** machine) throw() {
        FUN_14144e030(this, "PlayAndWait", "Sound", FUN_14144d620, machine);
        dispatch = &DAT_142db2498;
        result = ParameterType(5);
        isLatent = true;
    }
};

template<class Callback> struct StaticSoundNative : NativeFunctionBase {
    Callback callback;
    StaticSoundNative(const char* name, Callback cb, const NativeDispatch& table, unsigned arity) throw()
        : NativeFunctionBase(name, "Sound", true, arity) {
        dispatch = &table;
        callback = cb;
        MemoryContext context(ScriptTypes);
        result = ParameterType(0);
        parameters.entries[0].type = ParameterType(3);
        if (arity == 2) parameters.entries[1].type = ParameterType(4);
        context.restore();
    }
};

void FUN_14144d980(PapyrusVM** machine) {
    MemoryContext registration(NativeRegistration);
    if (!DAT_145add0c8)
        DAT_145add0c8 = FUN_141355b00(&DAT_145adf140);
    void* storage = NativeFunctionBase::operator new(sizeof(PlayNative));
    NativeFunctionBase* play = storage ? FUN_14144df30(storage, "Play", "Sound", FUN_14144d480, machine) : 0;
    (*machine)->methods->bindNativeMethod(*machine, play);
    (*machine)->methods->bindNativeMethod(*machine, new WaitNative(machine));
    (*machine)->methods->bindNativeMethod(*machine,
        new StaticSoundNative<decltype(&FUN_14144d810)>("StopInstance", FUN_14144d810, DAT_142d9e608, 1));
    (*machine)->methods->bindNativeMethod(*machine,
        new StaticSoundNative<decltype(&FUN_14144d8b0)>("SetInstanceVolume", FUN_14144d8b0, DAT_142db2578, 2));
    registration.restore();
}
}   // namespace f4m_14144d980

// @f4 0x14144dc90
namespace f4m_14144dc90 {
// The thread's current allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Switches the thread's allocation context until Restore.  src: reasoned name
struct AllocationContext {
    uint32_t saved;

    AllocationContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = saved; }
};

// A singleton destroyed at shutdown.  src: reasoned name
struct Singleton {
    virtual ~Singleton();
};

extern Singleton* DAT_145add0c8;

// Destroys the singleton (without freeing it) in allocation context 0x17 and clears the pointer.
void FUN_14144dc90()
{
    AllocationContext context(0x17);
    if (DAT_145add0c8) {
        DAT_145add0c8->~Singleton();
        DAT_145add0c8 = 0;
    }
    context.Restore();
}
}   // namespace f4m_14144dc90

// @f4 0x14144dd00
namespace f4m_14144dd00 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14144dd00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14144dd00

// @f4 0x14144dd80
namespace f4m_14144dd80 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14144dd80(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14144dd80

// @f4 0x14144de10
namespace f4m_14144de10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14144de10(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14144de10

// @f4 0x14144de60
namespace f4m_14144de60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14144de60(ManagedObject* const& object)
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
}   // namespace f4m_14144de60

// @f4 0x14144dee0
namespace f4m_14144dee0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14144dee0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14144dee0

// @f4 0x14144df00
namespace f4m_14144df00 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_14144df00(void* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14144df00
