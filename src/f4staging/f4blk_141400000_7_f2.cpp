// src/f4staging/f4blk_141400000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <windows.h>

// @f4 0x141407970
namespace f4m_141407970 {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct ActorValueOwner {
    virtual void Slot00() {}
    virtual float GetCurrentValue(void* actorValue) { return 0.0f; }
    virtual float GetBaseValue(void* actorValue) { return 0.0f; }
};

struct ObjectReferenceStandIn {
    unsigned char field_00[0x58];
    ActorValueOwner valueOwner;
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

void FUN_14270a120(CachedErrorMessageBase* object);
void FUN_14270a140(CachedErrorMessageBase* object);
void FUN_141b41ca0(BSFixedString* name);
void FUN_141b41e60(BSFixedString* name);
extern char DAT_142d8dce0;
extern float DAT_142c48d60;

// Papyrus native: returns the current value of an actor value as a fraction of its base value.
float FUN_141407970(VirtualMachine* vm, unsigned int stackId, ObjectReferenceStandIn* reference, void* actorValue)
{
    float result = 0.0f;
    if (actorValue != 0) {
        ActorValueOwner* owner = &reference->valueOwner;
        float baseValue = owner->GetBaseValue(actorValue);
        if (baseValue != 0.0f) {
            result = owner->GetCurrentValue(actorValue) / baseValue;
        } else {
            result = DAT_142c48d60;
        }
    } else {
        CachedErrorMessageImpl errorMessage;
        FUN_14270a120(&errorMessage);
        errorMessage.vtable = &DAT_142d8dce0;
        errorMessage.message = "Cannot GetValuePercentage with None ActorValue";
        FUN_141b41ca0(&errorMessage.name);
        vm->LogError(&errorMessage, stackId, 2);
        FUN_141b41e60(&errorMessage.name);
        FUN_14270a140(&errorMessage);
    }
    return result;
}
}   // namespace f4m_141407970

// @f4 0x141407cc0
namespace f4m_141407cc0 {
class TESObjectREFR;
class HandleManager;
class BSScrapArrayAllocator {};
template<class T, class M> class BSPointerHandleManagerInterface {};
template<class I> class BSPointerHandleSmartPointer {
public:
    BSPointerHandleSmartPointer(TESObjectREFR* p) : m_ptr(p) {}
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer& o) : m_ptr(o.m_ptr) {}
    ~BSPointerHandleSmartPointer() { }
    TESObjectREFR* m_ptr;
};
template<class T, class A> class BSTArray {
public:
    template<class U> unsigned int Add(U);
};
struct Arg {};
class Cond { void* vptr; public:
    float get() { return ((float(*)(Cond*))(*(void***)this)[3])(this); }
    float check(Arg* a) { return ((float(*)(Cond*, Arg*))(*(void***)this)[1])(this, a); }
};
class TESObjectREFR {
public:
    char pad0[0x28];
    volatile long refCount;
    char pad1[0x2b];
    Cond cond;   // +0x58
};
class State { public: void* array; char pad[8]; unsigned int mode; }; // mode +0x10
class Holder { public: TESObjectREFR* refr; };
class Lambda {
public:
    State* state;       // +0x00
    Holder* holder;     // +0x08
    int* counter1;      // +0x10
    int* counter2;      // +0x18
};

struct WC { int* p; };

// src: PC_PDB_2019 0x141407cc0
int FUN_141407cc0(Lambda* self, Arg* arInfo)
{
    Holder* holder = self->holder;
    WC c1w = { self->counter1 };
    State* st = self->state;
    TESObjectREFR* refr = holder->refr;
    Cond* cond = &refr->cond;
    int result = 1;
    float v1 = cond->get();
    if (v1 != 0.0f) {
        ++*c1w.p;
        if (st->mode != 0) {
            float v2 = cond->check(arInfo);
            float diff = v2 - v1;
            if (st->mode == 1) {
                if (diff == 0.0f) goto ok;
            } else {
                if (diff != 0.0f) goto ok;
            }
        }
    } else goto ok;
    if (self->state->mode >= 2) { ++*self->counter2; goto ok; }
    {
        TESObjectREFR* r2 = self->holder->refr;
        if (r2) _InterlockedIncrement(&r2->refCount);
        typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > Handle;
        Handle h(r2);
        ((BSTArray<TESObjectREFR*, BSScrapArrayAllocator>*)self->state->array)->Add(h);
        result = 0;
    }
ok:
    return result;
}
}   // namespace f4m_141407cc0
