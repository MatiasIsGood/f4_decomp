// src/f4staging/f4blk_141380000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <stdint.h>

// @f4 0x141386000
namespace f4m_141386000 {
extern "C" void* FUN_1426fcb40(void* dst, void* src, int flag);

// One tagged script value, stored as a 64-bit word.  src: reasoned name
struct Variable {
    uint32_t type;   // +0x00
    uint32_t pad;    // +0x04
};

// A reference-counted object; releases itself through slot 0.  src: reasoned name
struct RefCounted {
    virtual void DeleteThis(uint32_t flag);
    volatile long refCount;   // +0x08
};

// The interface used to read a value out of a source object.  src: reasoned name
struct SourceVtbl {
    void* unused[9];
    bool (*getValue)(void* self, uint32_t type, RefCounted** value);
};

// Drops one reference and releases the object when it was the last one.  src: reasoned name
static inline void ReleaseRef(RefCounted* p)
{
    if (p != NULL && _InterlockedDecrement(&p->refCount) == 0)
        p->DeleteThis(1);
}

// Converts a source value into a tagged script value.  src: reasoned name
Variable* FUN_141386000(Variable* out, void* source)
{
    RefCounted* tmp = NULL;
    Variable* value;

    if ((*(SourceVtbl**)source)->getValue(source, 0x41, &tmp)) {
        Variable storage;
        value = (Variable*)FUN_1426fcb40(&storage, &tmp, 0);
    } else {
        uint64_t none = 0;
        Variable* empty = (Variable*)&none;
        empty->type = 1;
        value = empty;
    }

    *out = *value;
    ReleaseRef(tmp);
    return out;
}
}   // namespace f4m_141386000

// @f4 0x141386100
namespace f4m_141386100 {
struct ScriptVariable;
struct ScriptObject;

struct ObjectHandlePolicy
{
    virtual ~ObjectHandlePolicy();
    virtual bool IsType(uint32_t formType, uint64_t handle);
};

extern ObjectHandlePolicy* DAT_14671e578;

uint32_t FUN_1404de1a0(const ScriptVariable* value);
ScriptObject* const* FUN_1426ef0f0(const ScriptVariable* value);
uint64_t FUN_1426ec110(const ScriptObject* object);

inline bool IsObject(const ScriptVariable* value)
{
    return FUN_1404de1a0(value) == 1 ? true : false;
}

bool FUN_141386100(const ScriptVariable* value)
{
    const bool isObject = IsObject(value);
    if (isObject)
    {
        ScriptObject* object = *FUN_1426ef0f0(value);
        if (object && DAT_14671e578->IsType(0xa3, FUN_1426ec110(object)))
            return true;
        return false;
    }
    return isObject;
}
}   // namespace f4m_141386100

// @f4 0x141386200
namespace f4m_141386200 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141386200(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141386200

// @f4 0x141386250
namespace f4m_141386250 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141386250(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141386250

// @f4 0x141386310
namespace f4m_141386310 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141386310(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_141386310

// @f4 0x141386340
namespace f4m_141386340 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141386340(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_141386340

// @f4 0x1413863c0
namespace f4m_1413863c0 {
extern "C" __declspec(dllimport) int __cdecl strncpy_s(char* dest, size_t size,
                                                        const char* source, size_t count);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern "C" void FUN_14270a120(void* self);
extern "C" void FUN_14270a140(void* self);
extern "C" void* FUN_141b41ca0(void* self);

// The concrete error message vtable.  src: RTTI
extern "C" char DAT_142d8dfc8[];

// Ownership-checked string; only its destructor is needed here.  src: reasoned name
class BSFixedString {
public:
    ~BSFixedString();
};

// The script error interface the message is delivered to.  src: reasoned name
struct TargetVtbl {
    void* unused[0x3c];
    void (*send)(void* self, void* error, int32_t id, int32_t flags);    // +0x1e0
};

// A cached error message: vtable plus the text it reports.  src: reasoned name
struct ErrorObject {
    void* vtable;           // +0x00
    const char* message;    // +0x08
};

// The message object together with its compressed name.  src: reasoned name
struct ErrorBlock {
    ErrorObject error;      // +0x00
    char name[8];           // +0x10
};

// Reports that an actor value is missing or invalid.  src: reasoned name
void FUN_1413863c0(const char* value, const char* extra, void* target, int32_t id)
{
    char valueBuf[0x50];
    char extraBuf[0x50];
    char text[0x100];
    ErrorBlock block;

    strncpy_s(valueBuf, 0x50, value, 0x4f);
    valueBuf[0x4f] = 0;
    strncpy_s(extraBuf, 0x50, extra, 0x4f);
    extraBuf[0x4f] = 0;
    FormatTextBuffer(text, 0x100, "Actor value \"%s\" %s.", valueBuf, extraBuf);

    FUN_14270a120(&block.error);
    block.error.vtable = DAT_142d8dfc8;
    block.error.message = text;
    FUN_141b41ca0(block.name);

    (*(TargetVtbl**)target)->send(target, &block.error, id, 2);
    ((BSFixedString*)block.name)->~BSFixedString();
    FUN_14270a140(&block.error);
}
}   // namespace f4m_1413863c0

// @f4 0x1413864c0
namespace f4m_1413864c0 {
struct FixedString_1413864c0
{
    const char* data;
};

void FUN_141b41ca0(FixedString_1413864c0* self) throw();
void FUN_141b41e60(FixedString_1413864c0* self) throw();
void FUN_14270a140(void* self) throw();

namespace BSScript {

class __declspec(novtable) ErrorMessageBase_FUN_14270a120
{
public:
    ErrorMessageBase_FUN_14270a120() throw();
    virtual void Dummy0() = 0;
    virtual void Dummy1() = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ErrorMessageBase_FUN_14270a120
{
public:
    CachedErrorMessageImpl(T v) throw() : value(v) { FUN_141b41ca0(&text); }
    virtual void Dummy0() {}
    virtual void Dummy1() {}
    T value;
    FixedString_1413864c0 text;
};

template class CachedErrorMessageImpl<const char*>;

}

class Logger_1413864c0
{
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
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Log(void* msg, uint32_t stackId, int severity);
};

}

struct Actor_1413864c0
{
    uint8_t pad00[0x300];
    void* process;              // 0x300
};

bool FUN_140e35510(void* process, Actor_1413864c0* actor, int type, void* idle, bool flag, void* arg) throw();
void FUN_141359110(Actor_1413864c0* actor, const char* text, BSScript::Logger_1413864c0* vm, uint32_t stackId, int severity);
void FUN_141394560(BSScript::Logger_1413864c0* vm, const char* text, uint32_t stackId, int severity);

bool FUN_1413864c0(Actor_1413864c0* actor, void* idle, void* arg, BSScript::Logger_1413864c0* vm, uint32_t stackId)
{
    if (actor)
    {
        if (idle)
        {
            if (actor->process)
                return FUN_140e35510(actor->process, actor, 0x35, idle, true, arg);
            FUN_141359110(actor, "has no AI process, so no idle can be played.", vm, stackId, 2);
            return false;
        }
        FUN_141394560(vm, "Cannot play a None idle on an actor", stackId, 2);
        return false;
    }
    BSScript::Internal::CachedErrorMessageImpl<const char*> msg("Cannot play an idle on a None actor");
    vm->Log(&msg, stackId, 2);
    FUN_141b41e60(&msg.text);
    FUN_14270a140(&msg);
    return false;
}
}   // namespace f4m_1413864c0

// @f4 0x141386dd0
namespace f4m_141386dd0 {
struct RefPointer
{
    TESObjectREFR* object;
};

struct ConditionList;

void FUN_140023870(const uint32_t* handle, RefPointer& out);
bool FUN_141359470(ConditionList* list, uint32_t formID);

struct TargetPair
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t targetHandle;
    uint32_t unk14;
    TESForm* other;

    bool FUN_141386dd0(ConditionList* list);
};

// True when the list accepts both the target reference and the other form.
bool TargetPair::FUN_141386dd0(ConditionList* list)
{
    RefPointer ref = { 0 };
    FUN_140023870(&targetHandle, ref);
    RefPointer held = ref;
    uint32_t targetID = 0;
    if (held.object)
        targetID = held.object->iFormID;
    bool first = FUN_141359470(list, targetID);
    uint32_t otherID = 0;
    if (other)
        otherID = other->iFormID;
    bool result = first && FUN_141359470(list, otherID);
    if (held.object)
        held.object->DecRefCount();
    return result;
}
}   // namespace f4m_141386dd0

// @f4 0x141386e80
namespace f4m_141386e80 {
struct BSStorage;

struct BSPointerHandle {
    unsigned int handle;
};

struct TESForm {
    void** vptr;
    char pad[0x12];
    unsigned char formType;
};

struct Actor : TESForm {
    BSPointerHandle FUN_140d89690();
};

struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

struct GameVM {
    char pad[0xb0];
    RefObject* ref;
};

extern GameVM* DAT_1458d3308;

extern "C" bool FUN_1413594c0(BSStorage const& aStorage, unsigned int& formID);
extern "C" TESForm* FUN_140152c90(unsigned int formID);

struct AttachAshPileFunctor {
    void* vptr;
    char pad0[8];
    BSPointerHandle actorHandle;
    char pad1[4];
    TESForm* ashPile;
    RefObject* ref;
};

// src: PC_PDB_2019 0x141386e80
extern "C" bool FUN_141386e80(AttachAshPileFunctor* self, BSStorage const& aStorage, unsigned int, bool& arDataValid)
{
    unsigned int formID = 0;
    bool ret;

    if (FUN_1413594c0(aStorage, formID))
    {
        if (formID)
        {
            TESForm* form = FUN_140152c90(formID);
            if (form && form->formType == 0x41)
                self->actorHandle = ((Actor*)form)->FUN_140d89690();
        }
        if (FUN_1413594c0(aStorage, formID))
        {
            ret = true;
            if (formID)
            {
                TESForm* form2 = FUN_140152c90(formID);
                bool valid;
                if (form2 && ((bool (*)(TESForm*))form2->vptr[0x170 / 8])(form2))
                {
                    valid = ret;
                    self->ashPile = form2;
                }
                else
                    valid = false;
                arDataValid = arDataValid && valid;
            }
        }
        else
            ret = false;
    }
    else
        ret = false;

    RefObject* newRef = DAT_1458d3308->ref;
    RefObject* oldRef = self->ref;
    if (newRef != oldRef)
    {
        if (newRef)
            _InterlockedIncrement(&newRef->refCount);
        self->ref = newRef;
        if (oldRef)
        {
            if (_InterlockedDecrement(&oldRef->refCount) == 0)
                delete oldRef;
        }
    }
    return ret;
}
}   // namespace f4m_141386e80
