// src/f4staging/f4blk_1413e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x1413e7040
namespace f4m_1413e7040 {
void FUN_141391590(void*);
void FUN_1413bbaf0(void*);
void FUN_141416480(void*);
void FUN_14144ac00(void*);
void FUN_14144dc90(void*);

void FUN_1413e7040(void* apArg1)
{
    FUN_141416480(apArg1);
    FUN_141391590(apArg1);
    FUN_14144ac00(apArg1);
    FUN_14144dc90(apArg1);
    FUN_1413bbaf0(apArg1);
}
}   // namespace f4m_1413e7040

// @f4 0x1413e7080
namespace f4m_1413e7080 {
void FUN_1414164f0();

void FUN_1413e7080(void)
{
    FUN_1414164f0();
    return;
}
}   // namespace f4m_1413e7080

// @f4 0x1413e7090
namespace f4m_1413e7090 {
void FUN_141416560();

void FUN_1413e7090(void)
{
    FUN_141416560();
    return;
}
}   // namespace f4m_1413e7090

// @f4 0x1413e70a0
namespace f4m_1413e70a0 {
void FUN_141416790();

void FUN_1413e70a0(void)
{
    FUN_141416790();
    return;
}
}   // namespace f4m_1413e70a0

// @f4 0x1413e70b0
namespace f4m_1413e70b0 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_1413e70b0(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_1413e70b0

// @f4 0x1413e70d0
namespace f4m_1413e70d0 {
void FUN_141b45660();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &FUN_141b45660;
}

bool FUN_1413e70d0(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_1413e70d0

// @f4 0x1413e7110
namespace f4m_1413e7110 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1413e7110(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1413e7110

// @f4 0x1413e7120
namespace f4m_1413e7120 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413e7120(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413e7120

// @f4 0x1413e7170
namespace f4m_1413e7170 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413e7170(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413e7170

// @f4 0x1413e71c0
namespace f4m_1413e71c0 {
// Papyrus Spell.Cast helper: checks the source reference and casts the spell through its magic caster.
// src: strings "Cannot cast a spell from a None source", "Ref does not have capacity to cast spells."

struct CastVM;
struct CastSpell;
struct CastRef;
struct CastCaster;
struct CastCell;

struct CachedErrorMessage
{
    void* vtable;
    const char* text;
    void* cached;
};

struct CastVMVtbl
{
    void* pad[0x3c];
    void (*PostError)(CastVM* vm, CachedErrorMessage* message, uint32_t stackId, int severity);
};

struct CastVM
{
    CastVMVtbl* vt;
};

struct CastSpellVtbl
{
    void* pad[0x67];
    uint32_t (*GetCastingType)(CastSpell* spell);
};

struct CastSpell
{
    CastSpellVtbl* vt;
};

struct CastRefVtbl
{
    void* pad[0x7c];
    CastCaster* (*GetMagicCaster)(CastRef* ref, int source);
};

struct CastRef
{
    CastRefVtbl* vt;
    char pad08[0xb8 - 0x08];
    CastCell* parentCell;
};

struct CastCasterVtbl
{
    void* pad[2];
    void (*CastSpellImmediate)(CastCaster* caster, CastSpell* spell, bool noHitEffectArt, CastRef* target,
        float effectiveness, bool hostileOnly, float magnitude, void* blame);
};

struct CastCaster
{
    CastCasterVtbl* vt;
};

extern void* DAT_142d8dce0;
extern void* DAT_145aa4288;
extern const char DAT_142da3540[];
extern const char DAT_142da34d0[];
extern const char DAT_142da3508[];
extern const char DAT_142da31d0[];
extern const float DAT_142c48d60;

void FUN_14270a120(CachedErrorMessage* message);
void FUN_14270a140(CachedErrorMessage* message);
void FUN_141b41ca0(void** cached);
void FUN_141b41e60(void** cached);
void FUN_141359110(void* object, const char* text, CastVM* vm, uint32_t stackId, int severity);
bool FUN_1400f73a0(void* manager, CastCell* cell, bool flag);
void FUN_140c63910(CastCaster* caster, int value);

void FUN_1413e71c0(CastSpell* spell, CastRef* source, CastRef* target, void* blame, CastVM* vm, uint32_t stackId)
{
    if (source)
    {
        uint32_t type = spell->vt->GetCastingType(spell);
        if (type == 1 || type == 4 || type == 10)
        {
            FUN_141359110(spell, DAT_142da3540, vm, stackId, 2);
            return;
        }
        CastCaster* caster = source->vt->GetMagicCaster(source, 3);
        if (caster)
        {
            CastCell* cell = source->parentCell;
            if (cell && FUN_1400f73a0(DAT_145aa4288, cell, true) && FUN_1400f73a0(DAT_145aa4288, cell, false))
            {
                FUN_140c63910(caster, 0);
                caster->vt->CastSpellImmediate(caster, spell, false, target, DAT_142c48d60, false, 0.0f, blame);
            }
            else
            {
                FUN_141359110(source, DAT_142da34d0, vm, stackId, 1);
            }
        }
        else
        {
            FUN_141359110(source, DAT_142da3508, vm, stackId, 2);
        }
    }
    else
    {
        CachedErrorMessage message;
        FUN_14270a120(&message);
        message.vtable = &DAT_142d8dce0;
        message.text = DAT_142da31d0;
        FUN_141b41ca0(&message.cached);
        vm->vt->PostError(vm, &message, stackId, 2);
        FUN_141b41e60(&message.cached);
        FUN_14270a140(&message);
    }
}
}   // namespace f4m_1413e71c0

// @f4 0x1413e7690
namespace f4m_1413e7690 {
class BSStorage;

class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;

    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class TESObjectREFR;

template <int N1, int N2>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};

template <class T, class HandleT = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    unsigned int handle;
};

class Actor : public TESForm {
public:
    BSPointerHandle<Actor> GetActorHandle();
};

namespace BSScript {
namespace Internal {
class VirtualMachine {
public:
    virtual ~VirtualMachine();
    volatile long uiRefCount;
};
}
}

class GameVM {
public:
    uint8_t pad00[0xB0];
    BSScript::Internal::VirtualMachine* pVM;
};

extern GameVM* DAT_1458d3308;

namespace GameScript {

bool ReadFormIDFromSave(const BSStorage& aStorage, unsigned int& arFormID);
bool LoadObjectReferenceHandle(const BSStorage& aStorage, BSPointerHandle<TESObjectREFR>& arHandle, bool& arDataValid);

namespace {

class CastFunctor {
public:
    virtual ~CastFunctor();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual bool LoadImpl(const BSStorage& aStorage, unsigned int auiVersion, bool& arDataValid);

    uint8_t pad08[0x08];
    TESForm* pSpell;
    BSPointerHandle<TESObjectREFR> hCaster;
    BSPointerHandle<TESObjectREFR> hTarget;
    BSPointerHandle<Actor> hBlameActor;
    BSScript::Internal::VirtualMachine* pVM;
};

// src: PC_PDB_2019 0x1413e7690
bool CastFunctor::LoadImpl(const BSStorage& aStorage, unsigned int auiVersion, bool& arDataValid) {
    (void)auiVersion;
    unsigned int formID = 0;
    bool bLoaded;
    if (ReadFormIDFromSave(aStorage, formID)) {
        if (formID != 0) {
            TESForm* pForm = TESForm::GetFormByNumericID(formID);
            bool bValid;
            if (pForm && pForm->formType == 0x19) {
                bValid = true;
                pSpell = pForm;
            } else {
                bValid = false;
            }
            arDataValid = arDataValid && bValid;
        }
        bLoaded = LoadObjectReferenceHandle(aStorage, hCaster, arDataValid) &&
            LoadObjectReferenceHandle(aStorage, hTarget, arDataValid);
    } else {
        bLoaded = false;
    }

    formID = 0;
    bool bResult = bLoaded && ReadFormIDFromSave(aStorage, formID);
    if (bResult && formID != 0) {
        TESForm* pForm = TESForm::GetFormByNumericID(formID);
        bool bValid;
        if (pForm && pForm->formType == 0x41) {
            bValid = true;
            hBlameActor = static_cast<Actor*>(pForm)->GetActorHandle();
        } else {
            bValid = false;
        }
        arDataValid = arDataValid && bValid;
    }

    BSScript::Internal::VirtualMachine* pNewVM = DAT_1458d3308->pVM;
    BSScript::Internal::VirtualMachine* pOldVM = pVM;
    if (pNewVM != pOldVM) {
        if (pNewVM) {
            _InterlockedIncrement(&pNewVM->uiRefCount);
        }
        pVM = pNewVM;
        if (pOldVM && _InterlockedDecrement(&pOldVM->uiRefCount) == 0) {
            delete pOldVM;
        }
    }

    return bResult;
}

} // namespace

} // namespace GameScript
}   // namespace f4m_1413e7690

// @f4 0x1413e7920
namespace f4m_1413e7920 {
extern "C" {
    extern MemoryManager DAT_1438cc980;
    extern int DAT_1438cce00;
    extern void* DAT_1458d3308;
    extern void* DAT_142da3598[];
    void FUN_141b0f450(void* heap, int* state);
    uint32_t* FUN_140d89690(void* arg, uint32_t* out);
    uint32_t* FUN_140411410(void* arg, uint32_t* out);
}

struct Shared_1413e7920 {
    uint64_t unk00;              
    uint32_t refCount;           
};

class Functor_1413e7920 {
public:
    virtual void unk00(uint32_t flags) = 0;

    void DecRef() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0)
            unk00(1);
    }

    uint32_t refCount;           
    uint32_t id;                 
    void* arg3;                  
    uint32_t valueFromArg4;      
    uint32_t valueFromArg6;      
    uint32_t valueFromArg5;      
    uint32_t unk24;              
    Shared_1413e7920* source;    
};

struct FunctorHeader_1413e7920 {
    void** vtbl;                 
};

struct FunctorRef_1413e7920 {
    FunctorRef_1413e7920(Functor_1413e7920* target) : object(target) {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
    }
    ~FunctorRef_1413e7920() {
        if (object)
            object->DecRef();
    }

    Functor_1413e7920* object;   
};

extern "C" bool FUN_1413730b0(void* manager, Functor_1413e7920** ref);

bool FUN_1413e7920(Shared_1413e7920* source, uint32_t id, void* arg3, void* arg4, void* arg5, void* arg6)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    Functor_1413e7920* functor = (Functor_1413e7920*)DAT_1438cc980.Allocate(0x30, 0, false);
    if (functor != 0) {
        uint32_t local1;
        uint32_t local2;
        uint32_t local3;
        uint32_t* p5 = FUN_140d89690(arg5, &local1);
        uint32_t* p6 = FUN_140411410(arg6, &local2);
        uint32_t* p4 = FUN_140411410(arg4, &local3);
        functor->refCount = 0;
        functor->id = id;
        functor->arg3 = arg3;
        reinterpret_cast<FunctorHeader_1413e7920*>(functor)->vtbl = DAT_142da3598;
        functor->valueFromArg4 = *p4;
        functor->valueFromArg6 = *p6;
        functor->valueFromArg5 = *p5;
        functor->source = source;
        if (source)
            _InterlockedIncrement(reinterpret_cast<long*>(&source->refCount));
    } else {
        functor = 0;
    }

    FunctorRef_1413e7920 held(functor);
    bool result = FUN_1413730b0(DAT_1458d3308, &held.object);
    return result;
}
}   // namespace f4m_1413e7920

// @f4 0x1413e7a70
namespace f4m_1413e7a70 {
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

// Reports entry 25 as "Spell".  src: STRING "Spell"
void FUN_1413e7a70(Holder* holder)
{
    holder->sink->Report(25, "Spell");
}
}   // namespace f4m_1413e7a70

// @f4 0x1413e7a90
namespace f4m_1413e7a90 {
class SpellItem;
class TESObjectREFR;
class Actor;
struct SpellNative;
struct PapyrusVM;
struct VMDispatch {
    void (*operations[27])();
    void (*bind)(PapyrusVM*, SpellNative*);
    void (*reserved)();
    void (*setTaskletCallable)(PapyrusVM*, const char*, const char*, bool);
};
struct PapyrusVM { VMDispatch* methods; };

union ParameterType {
    uintptr_t value;
    unsigned rawType;
    ParameterType &operator=(const ParameterType &other) { value = other.value; return *this; }
    ParameterType() {}
    ParameterType(unsigned type) : value(0) { rawType = type; }
};
struct NativeParameter { const char* name; ParameterType type; };
extern char DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern void FUN_141b0f450(void*, unsigned*);
extern void* FUN_141b0efd0(void*, size_t, size_t, bool);

typedef bool (*CastCallback)(PapyrusVM*, unsigned, SpellItem*, TESObjectREFR*, TESObjectREFR*);
typedef bool (*RemoteCastCallback)(PapyrusVM*, unsigned, SpellItem*, TESObjectREFR*, Actor*, TESObjectREFR*);
typedef bool (*HostileCallback)(PapyrusVM*, unsigned, SpellItem*);
extern bool FUN_1413e77f0(PapyrusVM*, unsigned, SpellItem*, TESObjectREFR*, TESObjectREFR*);
extern bool FUN_1413e7920(PapyrusVM*, unsigned, SpellItem*, TESObjectREFR*, Actor*, TESObjectREFR*);
extern bool FUN_1413e7cf0(PapyrusVM*, unsigned, SpellItem*);
extern void FUN_1413e8150(SpellNative*, const char*, const char*, CastCallback, PapyrusVM**);
extern void FUN_1413e82e0(SpellNative*, const char*, const char*, RemoteCastCallback, PapyrusVM**);
extern void FUN_14270da50(SpellNative*, const char*, const char*, bool, unsigned);
extern const char DAT_142da36d8, DAT_142da3858, DAT_142da3928;

struct HeapContext {
    unsigned previous;
    explicit HeapContext(unsigned category) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = category;
    }
    void restore() const { DAT_146a8c9c0 = previous; }
};

struct SpellNative {
    const void* dispatch;
    unsigned references;
    const char* functionName;
    const char* objectName;
    const char* stateName;
    ParameterType result;
    struct { NativeParameter* entries; unsigned short count, total; } parameters;
    bool isStatic, isTasklet, isLatent;
    unsigned userFlags;
    const char* documentation;
    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void*);
};
struct CastNative : SpellNative {
    CastCallback callback;
    CastNative(PapyrusVM** vm) throw() {
        FUN_1413e8150(this, "Cast", "Spell", FUN_1413e77f0, vm);
        dispatch = &DAT_142da36d8;
        result = ParameterType(0);
        isLatent = true;
    }
};
struct RemoteCastNative : SpellNative {
    RemoteCastCallback callback;
    RemoteCastNative(PapyrusVM** vm) throw() {
        FUN_1413e82e0(this, "RemoteCast", "Spell", FUN_1413e7920, vm);
        dispatch = &DAT_142da3858;
        result = ParameterType(0);
        isLatent = true;
    }
};
struct HostileNative : SpellNative {
    HostileCallback callback;
    HostileNative(const char *name, HostileCallback cb) throw() {
        FUN_14270da50(this, name, "Spell", false, 0);
        dispatch = &DAT_142da3928;
        callback = cb;
        unsigned prior = DAT_146a8c9c0;
        DAT_146a8c9c0 = 18;
        result = ParameterType(5);
        DAT_146a8c9c0 = prior;
    }
};

void FUN_1413e7a90(PapyrusVM** machine) {
    HeapContext context(23);
    SpellNative *cast = new CastNative(machine);
    (*machine)->methods->bind(*machine, cast);
    (*machine)->methods->setTaskletCallable(*machine, "Spell", "Cast", true);
    SpellNative *remote = new RemoteCastNative(machine);
    (*machine)->methods->bind(*machine, remote);
    (*machine)->methods->setTaskletCallable(*machine, "Spell", "RemoteCast", true);
    SpellNative *hostile = new HostileNative("IsHostile", FUN_1413e7cf0);
    (*machine)->methods->bind(*machine, hostile);
    context.restore();
}
}   // namespace f4m_1413e7a90

// @f4 0x1413e7cf0
namespace f4m_1413e7cf0 {
struct Record_1413e7cf0 { unsigned char unknown[0xb0]; int count; };

bool FUN_1413e7cf0(void*, void*, const Record_1413e7cf0* self)
{
    return self->count > 0;
}
}   // namespace f4m_1413e7cf0

// @f4 0x1413e7d20
namespace f4m_1413e7d20 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413e7d20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413e7d20

// @f4 0x1413e7da0
namespace f4m_1413e7da0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413e7da0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413e7da0

// @f4 0x1413e7e20
namespace f4m_1413e7e20 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413e7e20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413e7e20

// @f4 0x1413e7eb0
namespace f4m_1413e7eb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1413e7eb0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413e7eb0

// @f4 0x1413e7ed0
namespace f4m_1413e7ed0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1413e7ed0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1413e7ed0

// @f4 0x1413e7f00
namespace f4m_1413e7f00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413e7f00(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413e7f00

// @f4 0x1413e7f50
namespace f4m_1413e7f50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413e7f50(ManagedObject* const& object)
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
}   // namespace f4m_1413e7f50

// @f4 0x1413e7fd0
namespace f4m_1413e7fd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413e7fd0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413e7fd0
