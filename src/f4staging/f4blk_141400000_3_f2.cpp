// src/f4staging/f4blk_141400000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>

// @f4 0x141403320
namespace f4m_141403320 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PC_PDB_2019 0x141403320

// Papyrus native ObjectReference.ApplyHavokImpulse: normalises the direction and queues a delayed impulse functor.

struct ICachedErrorMessage {
    void* vtable;
};

struct CachedErrorMessageImpl : ICachedErrorMessage {
    const char* message;
    BSFixedString name;
};

struct TESObjectREFR;
struct VirtualMachine {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void ReturnVariable(unsigned int stackId, const void* value);
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void LogError(const ICachedErrorMessage& message, unsigned int stackId, int severity);
    int refCount;
    bool FUN_141403320(unsigned int stackId, TESObjectREFR* self, float x, float y, float z, float magnitude);
};

struct NiAVObject;

struct TESObjectREFR {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual NiAVObject* Get3D();
};

struct ApplyHavokImpulseFunctor {
    void* vtable;
    int refCount;
    unsigned int stackId;
    unsigned int handle;
    float x;
    float y;
    float z;
    float magnitude;
    VirtualMachine* vm;
};

struct FunctorPointer {
    ApplyHavokImpulseFunctor* ptr;
    explicit FunctorPointer(ApplyHavokImpulseFunctor* p) throw() : ptr(p)
    {
        if (ptr)
            _InterlockedIncrement(reinterpret_cast<long*>(&ptr->refCount));
    }
    ~FunctorPointer() throw()
    {
        ApplyHavokImpulseFunctor* object = ptr;
        if (object) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
                reinterpret_cast<void (**)(ApplyHavokImpulseFunctor*, int)>(object->vtable)[0](object, 1u);
        }
    }
};

extern void* DAT_1458d3308;
extern unsigned long long DAT_145a69250;
extern unsigned long long DAT_145a69258;
extern unsigned int DAT_145a69260;
extern void DAT_142bd23c0();
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142da7e88;
extern char DAT_142da79c8;
extern char DAT_142d8dce0;
extern NiPoint3 DAT_145c08da0;
extern float DAT_142c4b190;

void FUN_14270a120(ICachedErrorMessage* message) throw();
void FUN_14270a140(ICachedErrorMessage* message) throw();
void FUN_141b41ca0(BSFixedString* name) throw();
void FUN_141b41e60(BSFixedString* name) throw();
void FUN_141361ec0(VirtualMachine* vm, const char* text, unsigned int stackId, int severity) throw();
void FUN_141b0f450(void* heap, void* flags) throw();
void* FUN_141b0efd0(void* heap, size_t size, size_t align, bool flag) throw();
void FUN_142936bcc(void (*function)()) throw();
unsigned int* FUN_140411410(TESObjectREFR* self, unsigned int* handle) throw();
bool FUN_141373170(void* gameVM, const FunctorPointer& functor) throw();

bool VirtualMachine::FUN_141403320(unsigned int stackId, TESObjectREFR* self, float x, float y, float z, float magnitude)
{
    bool failed;
    failed = true;
    bool result = true;
    if (self->Get3D()) {
        if (x == DAT_145c08da0.x && y == DAT_145c08da0.y && z == DAT_145c08da0.z) {
            FUN_141361ec0(this, &DAT_142da7e88, stackId, 2);
        } else {
            float length = sqrtf(x*x + y*y + z*z);
            float nx;
            float ny;
            float nz;
            if (length > DAT_142c4b190) {
                float inverse = 1.0f / length;
                nx = x * inverse;
                ny = inverse * y;
                nz = inverse * z;
            } else {
                ny = 0.0f;
                nx = 0.0f;
                nz = 0.0f;
            }
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false);
            ApplyHavokImpulseFunctor* functor;
            if (memory) {
                functor = static_cast<ApplyHavokImpulseFunctor*>(memory);
                unsigned int handleStorage;
                unsigned int* handle = FUN_140411410(self, &handleStorage);
                functor->refCount = 0;
                (&functor->stackId)[0] = stackId;
                functor->vtable = &DAT_142da79c8;
                functor->handle = *handle;
                (&functor->x)[0] = nx;
                functor->y = ny;
                functor->z = nz;
                (&functor->magnitude)[0] = magnitude;
                *reinterpret_cast<VirtualMachine**>(&functor->vm) = this;
                if (this) {
                    _InterlockedIncrement(reinterpret_cast<long*>(&this->refCount));
                }
            } else {
                functor = 0;
            }
            result = FUN_141373170(DAT_1458d3308, FunctorPointer(functor));
            failed = false;
        }
    } else {
        CachedErrorMessageImpl message;
        FUN_14270a120(&message);
        message.vtable = &DAT_142d8dce0;
        message.message = "Object has no 3D";
        FUN_141b41ca0(&message.name);
        this->LogError(message, stackId, 2);
        FUN_141b41e60(&message.name);
        FUN_14270a140(&message);
    }
    if (failed) {
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250 = 0;
        *reinterpret_cast<int*>(&DAT_145a69250) = 0;
        DAT_145a69258 = 0;
        FUN_142936bcc(DAT_142bd23c0);
    }
    this->ReturnVariable(stackId, &DAT_145a69250);
    }
    return result;
}
}   // namespace f4m_141403320

// @f4 0x141403ea0
namespace f4m_141403ea0 {
namespace BSScript
{
	class IVirtualMachine;
}

class TESObjectREFR
{
public:
	unsigned short GetCalcLevel(bool abAdjustLevel) const;
};

enum LEV_CREA_MODIFIER
{
};

class ExtraLevCreaModifier
{
public:
	static float GetMultiplier(LEV_CREA_MODIFIER aeModifier);
};

namespace GameScript
{
	namespace
	{
		// src: PC_PDB_2019 0x141403ea0
		unsigned int mem_ObjectReference_CalculateEncounterLevel(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, unsigned int arg1)
		{
			const float level = floorf(static_cast<float>(apSelf->GetCalcLevel(false)) * ExtraLevCreaModifier::GetMultiplier(static_cast<LEV_CREA_MODIFIER>(arg1)));
			return static_cast<unsigned int>(!(level >= 1.0f) ? 1.0f : level);
		}
	}
}
}   // namespace f4m_141403ea0
