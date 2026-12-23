// src/f4staging/f4blk_141400000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"

// @f4 0x14140bb10
namespace f4m_14140bb10 {
// src: PC_PDB_2019 0x14140bb10

struct BSFixedString {
    const char* data;
};

struct FixedStringBuffer260 {
    char text[0x108];
    const char* ptr;
    uint32_t size;
};

struct IAnimationGraphManagerHolder {
    virtual void Slot00();
    virtual bool NotifyAnimationGraph(const BSFixedString& eventName);
};

union TypeInfo {
    uint64_t raw;
    struct {
        uint32_t type;
        uint32_t reserved;
    } value;
    explicit TypeInfo(uint32_t code) {
        raw = 0;
        value.type = code;
    }
};

struct Variable {
    TypeInfo type;
    uint64_t data;
    Variable(const TypeInfo& t) : type(t), data(0) {}
};

struct BSScriptVM {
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
    virtual void SetResult(uint32_t stackId, const Variable& value);
};

struct AnimEvent {
    uint32_t id;
    BSFixedString name;
};

struct TESObjectREFR {
    char pad00[0x10];
    uint32_t flags;
    uint32_t refId;
    char pad18[0x1a - 0x18];
    uint8_t formType;
    char pad1b[0x48 - 0x1b];
    IAnimationGraphManagerHolder animGraph;
    char pad50[0x10a - 0x50];
    uint8_t loadedState;
};


extern char DAT_142da8bb0[];
extern char DAT_142da8a10[];
extern char DAT_142da8a70[];
extern char DAT_142da8af0[];
extern char DAT_142da8b38[];
extern char DAT_142c4bb83[];
extern char DAT_142da8c18[];
extern void* DAT_145adc8f8;

void FUN_141b41ca0(BSFixedString* self);
void FUN_141b41d70(BSFixedString* self, const BSFixedString* other);
void FUN_141b41e60(BSFixedString* self);
const char* FUN_141b41fe0(const BSFixedString* self);
bool FUN_14081cdb0(const IAnimationGraphManagerHolder* holder);
void FUN_14081ce00(const IAnimationGraphManagerHolder* holder, BSFixedString* out);
int FUN_1404de1a0(const TypeInfo* info);
void FUN_1426f0960(Variable* variable);
bool FUN_1412caf30(void* mgr, AnimEvent* event, BSScriptVM* vm, uint32_t stackId);
int FUN_140046b70(FixedStringBuffer260* buf, const char* fmt, ...);
void FUN_141359110(TESObjectREFR* self, const char* text, BSScriptVM* vm, uint32_t stackId, int severity);

bool FUN_14140bb10(BSScriptVM* vm, uint32_t stackId, TESObjectREFR* self, const BSFixedString& animation, const BSFixedString& eventName)
{
    bool result = false;
    TESObjectREFR* actor = self->formType == 0x41 ? self : 0;
    if (!actor) {
        result = self->animGraph.NotifyAnimationGraph(animation);
        if (result) {
            AnimEvent event;
            event.id = self->refId;
            FUN_141b41d70(&event.name, &eventName);
            bool failed = !FUN_1412caf30(DAT_145adc8f8, &event, vm, stackId);
            FUN_141b41e60(&event.name);
            if (!failed)
                return true;
            FUN_141359110(self, DAT_142da8bb0, vm, stackId, 1);
        } else if (self->loadedState != 2) {
            bool fl = ((self->flags >> 11) & 1) != 0;
            if (fl)
                FUN_141359110(self, DAT_142da8a10, vm, stackId, 2);
            else
                FUN_141359110(self, DAT_142da8a70, vm, stackId, 2);
        } else if (!FUN_14081cdb0(&self->animGraph)) {
            FUN_141359110(self, DAT_142da8af0, vm, stackId, 2);
        } else {
            BSFixedString projectName;
            FUN_141b41ca0(&projectName);
            FUN_14081ce00(&self->animGraph, &projectName);
            FixedStringBuffer260 warning;
            warning.ptr = 0;
            warning.size = 0;
            const char* a = FUN_141b41fe0(&animation);
            const char* b = FUN_141b41fe0(&projectName);
            FUN_140046b70(&warning, DAT_142da8b38, b, a);
            FUN_141359110(self, warning.ptr ? warning.ptr : DAT_142c4bb83, vm, stackId, 2);
            warning.ptr = 0;
            FUN_141b41e60(&projectName);
        }
    } else {
        FUN_141359110(self, DAT_142da8c18, vm, stackId, 2);
    }
    {
        TypeInfo info(5);
        Variable value(info);
        if (FUN_1404de1a0(&value.type) == 5)
            value.data = result != 0;
        vm->SetResult(stackId, value);
        FUN_1426f0960(&value);

    }
    return true;
}
}   // namespace f4m_14140bb10

// @f4 0x14140bd60
namespace f4m_14140bd60 {
// src: PC_PDB_2019 0x14140bd60

// Papyrus native ObjectReference.PlayGamebryoAnimation: starts a named Gamebryo sequence on the reference's 3D.

extern const char* DAT_1436e04c0;
extern char DAT_142da8c80;
extern char DAT_142da8cd0;

struct NiAVObject;
struct NiControllerManager;
struct VirtualMachine;
class NiControllerSequence;

class NiControllerSequence {
public:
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
    virtual bool Deactivate(float easeOutTime, bool transition);
    unsigned char field_0008[0x8];
    BSFixedString name;
    bool Activate(char priority, bool startOver, float weight, float easeInTime, NiControllerSequence* timeSyncSequence, bool transition);
};

struct NiControllerManager {
    unsigned char field_0000[0x10];
    unsigned short flags;
    unsigned char field_0012[0x3e];
    NiControllerSequence** sequences;
    unsigned char field_0058[2];
    unsigned short sequenceCount;
};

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
    virtual void Slot13(int flags);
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
    virtual void Slot41(bool flag);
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

NiControllerManager* FUN_141c0f840(NiAVObject* object);
NiControllerSequence* FUN_14013ec10(NiControllerManager* manager, const BSFixedString& name);
const char* FUN_141b41fe0(const BSFixedString* text);
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
void FUN_141359110(TESObjectREFR* form, const char* text, VirtualMachine* vm, unsigned int stackId, int severity);

bool FUN_14140bd60(VirtualMachine* vm, unsigned int stackId, TESObjectREFR* self, const BSFixedString& animation, bool startOver, float easeInTime)
{
    bool ret = false;
    NiAVObject* root = self->Get3D();
    if (root) {
        NiControllerManager* manager = FUN_141c0f840(root);
        if (manager) {
            NiControllerSequence* sequence = FUN_14013ec10(manager, animation);
            if (sequence) {
                self->Slot13(0x10000000);
                for (unsigned int i = 0; i < manager->sequenceCount; ++i) {
                    NiControllerSequence* other = manager->sequences[i];
                    if (_stricmp(FUN_141b41fe0(&other->name), DAT_1436e04c0) != 0)
                        other->Deactivate(0.0f, false);
                }
                sequence->Activate(0, startOver, 1.0f, easeInTime, 0, false);
                manager->flags |= 8;
                self->Slot41(true);
                ret = true;
            } else {
                char serror[1024];
                FUN_1400431d0(serror, 0x400, "does not have an animation named \"%s\"", FUN_141b41fe0(&animation));
                FUN_141359110(self, serror, vm, stackId, 2);
            }
        } else {
            FUN_141359110(self, &DAT_142da8c80, vm, stackId, 2);
        }
    } else {
        FUN_141359110(self, &DAT_142da8cd0, vm, stackId, 2);
    }
    return ret;
}
}   // namespace f4m_14140bd60

// @f4 0x14140bf30
namespace f4m_14140bf30 {
extern void* DAT_1459da120;

struct VirtualMachine;
struct BSFixedString;
struct BGSImpactDataSet;

void* FUN_1403b49a0(TESObjectCELL* cell);
void FUN_141359110(TESObjectREFR* object, const char* message, VirtualMachine* virtualMachine, unsigned int stackId, int severity);
bool FUN_140d1a280(void* manager, TESObjectREFR* object, BGSImpactDataSet* impactData, const BSFixedString* nodeName, NiPoint3* pickDirection, float pickLength, bool applyNodeRotation, bool useNodeLocalRotation);

// Papyrus native body: plays an impact effect on the reference's havok world along a pick direction, or traces why it cannot.
bool FUN_14140bf30(VirtualMachine* virtualMachine, unsigned int stackId, TESObjectREFR* object, BGSImpactDataSet* impactData, const BSFixedString* nodeName, float pickDirX, float pickDirY, float pickDirZ, float pickLength, bool applyNodeRotation, bool useNodeLocalRotation)
{
    if (object->pParentCell != nullptr && FUN_1403b49a0(object->pParentCell) != nullptr) {
        if (impactData != nullptr) {
            NiPoint3 pickDirection;
            pickDirection.x = pickDirX;
            pickDirection.y = pickDirY;
            pickDirection.z = pickDirZ;
            return FUN_140d1a280(DAT_1459da120, object, impactData, nodeName, &pickDirection, pickLength, applyNodeRotation, useNodeLocalRotation);
        }
        FUN_141359110(object, "cannot play a None impact effect", virtualMachine, stackId, 2);
        return false;
    }
    FUN_141359110(object, "has no parent cell or world space", virtualMachine, stackId, 2);
    return false;
}
}   // namespace f4m_14140bf30
