// src/f4staging/f4blk_141400000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x141409050
namespace f4m_141409050 {
struct VirtualMachine;
struct TESObjectCELL;
struct TESObjectREFR;
struct PlayerCharacter;

struct DoorTeleportData
{
    TESObjectCELL* cell;
    uint32_t linkedDoor;
    uint8_t field_0c[0x18];
    uint8_t flags;
};

extern void* DAT_145aa4288;
extern char DAT_142da86f8;
extern char DAT_142da8730;

DoorTeleportData* FUN_14047fc20(TESObjectREFR* reference);
bool FUN_1400f73a0(void* manager, TESObjectCELL* cell, bool flag);
bool FUN_14033e320(PlayerCharacter* player, TESObjectREFR* reference);
void FUN_141359110(TESObjectREFR* object, const char* message, VirtualMachine* virtualMachine, unsigned int stackId, int severity);
void FUN_141394b90(VirtualMachine* virtualMachine, const char* message, unsigned int stackId, int severity);

// Papyrus native body: reports whether the reference's transition cell is loaded and the given reference is in it.
bool FUN_141409050(VirtualMachine* virtualMachine, unsigned int stackId, TESObjectREFR* door, PlayerCharacter* player)
{
    if (FUN_14047fc20(door) != nullptr && FUN_14047fc20(door)->cell != nullptr) {
        if (FUN_1400f73a0(DAT_145aa4288, FUN_14047fc20(door)->cell, false)) {
            if (player != nullptr) {
                return FUN_14033e320(player, door);
            }
            FUN_141394b90(virtualMachine, &DAT_142da86f8, stackId, 2);
            return false;
        }
        FUN_141359110(door, &DAT_142da8730, virtualMachine, stackId, 2);
        return false;
    }
    FUN_141359110(door, "is not a teleport door with a transition cell", virtualMachine, stackId, 2);
    return false;
}
}   // namespace f4m_141409050

// @f4 0x141409330
namespace f4m_141409330 {
uint8_t FUN_1400f73a0(char*, char*, uint32_t);
uint8_t FUN_1400e51a0(char*, char*, uint32_t);
uint8_t FUN_1403b3820(char*);
uint8_t FUN_1403c2d60(char*);
void FUN_1403b3b70(char*);
extern char* DAT_1458cee90;
extern char* DAT_145aa4288;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141409330(char* arg0, char* arg1)
{
    char* value1 = DAT_145aa4288;
    uint8_t result2 = FUN_1400f73a0(value1, arg1, 0);
    if (result2 != 0) {
        char* value3 = DAT_1458cee90;
        uint8_t result4 = FUN_1400e51a0(value3, arg1, 0);
        if (result4 == 0) {
            uint8_t result6 = FUN_1403b3820(arg1);
            if (result6 != 0) {
                uint16_t value7 = *reinterpret_cast<uint16_t*>((arg1 + 0xEC));
                if (value7 != 0) {
                    uint8_t result8 = FUN_1403c2d60(arg1);
                    if (result8 != 0) {
                        char* value10 = *reinterpret_cast<char**>((arg0 + 0x8));
                        *reinterpret_cast<uint32_t*>(value10) += 1;
                        return 1;
                    }
                    FUN_1403b3b70(arg1);
                    return 1;
                }
                char* value11 = *reinterpret_cast<char**>((arg0 + 0x8));
                *reinterpret_cast<uint32_t*>(value11) += 1;
                return 1;
            }
            FUN_1403b3b70(arg1);
            return 1;
        }
        char* value5 = *reinterpret_cast<char**>(arg0);
        *reinterpret_cast<uint8_t*>(value5) = 0;
        return 1;
    }
    char* value13 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint8_t*>(value13) = 0;
    return 1;
}
}   // namespace f4m_141409330

// @f4 0x1414093e0
namespace f4m_1414093e0 {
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

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

struct TESObjectREFR;

void FUN_14270a120(CachedErrorMessageBase* object);
void FUN_14270a140(CachedErrorMessageBase* object);
void FUN_141b41ca0(BSFixedString* name);
void FUN_141b41e60(BSFixedString* name);
bool FUN_1401f2ce0(TESObjectREFR* object);
bool FUN_1401f4960(TESObjectREFR* object, TESObjectREFR* other);
void FUN_141359110(TESObjectREFR* object, const char* message, VirtualMachine* vm, unsigned int stackId, int severity);
extern char DAT_142d8dce0;
extern char DAT_142da87e0;

// Papyrus native body: reports whether the reference lies within the buildable area of the other reference.
bool FUN_1414093e0(VirtualMachine* vm, unsigned int stackId, TESObjectREFR* self, TESObjectREFR* object)
{
    if (object != nullptr) {
        if (FUN_1401f2ce0(object)) {
            return FUN_1401f4960(object, self);
        }
        FUN_141359110(object, "is not a Workshop activator.", vm, stackId, 2);
        return false;
    }
    CachedErrorMessageImpl errorMessage;
    FUN_14270a120(&errorMessage);
    errorMessage.vtable = &DAT_142d8dce0;
    errorMessage.message = &DAT_142da87e0;
    FUN_141b41ca0(&errorMessage.name);
    vm->LogError(&errorMessage, stackId, 2);
    FUN_141b41e60(&errorMessage.name);
    FUN_14270a140(&errorMessage);
    return false;
}
}   // namespace f4m_1414093e0

// @f4 0x1414094b0
namespace f4m_1414094b0 {
namespace BSScript { class IVirtualMachine; }
class TESObjectREFR;
class BGSImpactManager
{
public:
    void KnockAreaEffect(TESObjectREFR* apRef, float afMagnitude, float afRadius);
};
extern BGSImpactManager* DAT_1459da120;   // the impact manager

namespace GameScript {

// src: STRING "KnockAreaEffect" (native function of the script class ObjectReference)
void mem_ObjectReference_KnockAreaEffect(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef, float afMagnitude, float afRadius)
{
    DAT_1459da120->KnockAreaEffect(apRef, afMagnitude, afRadius);
}

}
}   // namespace f4m_1414094b0

// @f4 0x1414094d0
namespace f4m_1414094d0 {
struct Object_1414094d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148(bool flag);
};

bool FUN_1403f9170(Object_1414094d0* object, int mode);
void FUN_140143720(Object_1414094d0* object, int mode, bool flag);
void* FUN_14047fee0(Object_1414094d0* object);
void* FUN_14047fd20(Object_1414094d0* object);
void FUN_1400b7e10(void* target, uint8_t flag);
void FUN_1403edba0(Object_1414094d0* object);
void* FUN_14047fc20(Object_1414094d0* object);
void FUN_1400e0260(void* target, Object_1414094d0* object, bool flag);

void FUN_1414094d0(Object_1414094d0* object, int unused, Object_1414094d0* other, bool flag)
{
    if (flag) {
        if (FUN_1403f9170(other, 4))
            FUN_140143720(other, 0, true);
    }

    void* target = FUN_14047fee0(other);
    if (target == 0) {
        if (!flag)
            return;
        target = FUN_14047fd20(other);
        if (target == 0)
            return;
    }

    FUN_1400b7e10(target, flag);
    FUN_1403edba0(other);

    if (*(uint8_t*)((uint8_t*)&flag + 0x08) != 0) {
        void* extra = FUN_14047fc20(other);
        if (extra != 0)
            FUN_1400e0260(extra, other, !flag);
    }

    other->unk148(true);
}
}   // namespace f4m_1414094d0

// @f4 0x141409690
namespace f4m_141409690 {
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

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

struct ActorValueInfo {
    unsigned char field_0000[0x16c];
    unsigned int flags;
};

struct ValueModifier {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06(int mode, ActorValueInfo* actorValue, float amount) {}
};

struct TESObjectREFR {
    unsigned char field_0000[0x58];
    ValueModifier modifier;
};

void FUN_14270a120(CachedErrorMessageBase* object);
void FUN_14270a140(CachedErrorMessageBase* object);
void FUN_141b41ca0(BSFixedString* name);
void FUN_141b41e60(BSFixedString* name);
void FUN_1413fbad0(ActorValueInfo* actorValue, const char* message, VirtualMachine* vm, unsigned int stackId);
extern char DAT_142d8dce0;
extern char DAT_142da8880;

// Papyrus native body: modifies an actor value on the reference through its modifier, unless the value is script-locked.
void FUN_141409690(VirtualMachine* vm, unsigned int stackId, TESObjectREFR* object, ActorValueInfo* actorValue, float amount)
{
    if (actorValue != nullptr) {
        bool scriptLocked = ((actorValue->flags >> 3) & 1) != 0;
        if (!scriptLocked) {
            object->modifier.Slot06(0, actorValue, amount);
            return;
        }
        FUN_1413fbad0(actorValue, "cannot be modified in scripts", vm, stackId);
        return;
    }
    {
        CachedErrorMessageImpl errorMessage;
        FUN_14270a120(&errorMessage);
        errorMessage.vtable = &DAT_142d8dce0;
        errorMessage.message = &DAT_142da8880;
        FUN_141b41ca0(&errorMessage.name);
        vm->LogError(&errorMessage, stackId, 2);
        FUN_141b41e60(&errorMessage.name);
        FUN_14270a140(&errorMessage);
    }
}
}   // namespace f4m_141409690

// @f4 0x141409760
namespace f4m_141409760 {
struct Object;
struct Type1_e0;

struct Object
{
	char pad00[0xe0];
	Type1_e0* pe0;
};

struct Type1_e0
{
	char pad00[0x1a];
	unsigned char u1a;
};

unsigned char FUN_1403f8980();

unsigned char FUN_141409760(Object* apThis)
{
	unsigned char r0 = FUN_1403f8980();
	if ((unsigned char)r0)
	{
	Type1_e0* v0 = apThis->pe0;
	if (apThis->pe0->u1a != 0x5a)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_141409760
