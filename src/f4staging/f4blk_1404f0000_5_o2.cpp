// src/f4staging/f4blk_1404f0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"

// @f4 0x1404f5080
namespace f4m_1404f5080 {
struct ScriptParameters;
struct Script;
struct ScriptState;
struct ObjectReference;

struct ConditionContext
{
    ObjectReference* subject;
    void* evaluationState[11];
    uint32_t flags;
    bool swapSubjectAndTarget;
};

bool FUN_1404e37d0(const ScriptParameters* parameters, const uint8_t* bytecode, uint32_t* offset,
                   ObjectReference* subject, ObjectReference* caller, Script* script, ScriptState* state, ...);
ConditionContext* FUN_14072a7d0(ConditionContext* context, ObjectReference* subject);
bool FUN_1404ce140(ConditionContext* context, const void* deliverySlot, const void* conditionData, float* result);

bool FUN_1404f5080(const ScriptParameters* parameters, const uint8_t* bytecode, ObjectReference* subject,
                  ObjectReference* caller, Script* script, ScriptState* state, float* result, uint32_t* offset)
{
    uint32_t deliverySlot = UINT32_MAX;
    if (FUN_1404e37d0(parameters, bytecode, offset, subject, caller, script, state, &deliverySlot))
    {
        ConditionContext context;
        FUN_14072a7d0(&context, subject);
        const void* slot = reinterpret_cast<const void*>(static_cast<uintptr_t>(deliverySlot));
        return FUN_1404ce140(&context, slot, 0, result);
    }
    return false;
}
}   // namespace f4m_1404f5080

// @f4 0x1404f5120
namespace f4m_1404f5120 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;
class TESForm;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void FUN_14072a7d0(TESObjectREFR* subject);     // the constructor: subject reference, no target

    uint8_t data[0x70];
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool FUN_1404ce1e0(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (IsCurrentSpell)

// src: string in the executable (console command table: IsCurrentSpell)
bool Cmd_IsCurrentSpell_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t castingSource = -1;
    TESForm* spell = 0;
    if (FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &castingSource,
            &spell)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(thisObj);
        return FUN_1404ce1e0(params, (void*)(uintptr_t)(uint32_t)castingSource, spell, result);
    }
    return false;
}
}   // namespace f4m_1404f5120

// @f4 0x1404f51d0
namespace f4m_1404f51d0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;
class BGSKeyword;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void FUN_14072a7d0(TESObjectREFR* subject);     // the constructor: subject reference, no target

    uint8_t data[0x70];
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool FUN_1404ce270(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (SpellHasKeyword)

// src: string in the executable (console command table: SpellHasKeyword)
bool Cmd_SpellHasKeyword_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t castingSource = -1;
    BGSKeyword* keyword = 0;
    if (FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &castingSource,
            &keyword)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(thisObj);
        return FUN_1404ce270(params, (void*)(uintptr_t)(uint32_t)castingSource, keyword, result);
    }
    return false;
}
}   // namespace f4m_1404f51d0

// @f4 0x1404f5280
namespace f4m_1404f5280 {
// A block of working storage that the callees fill in.
struct WorkBlock {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    uint64_t field_68;
};

bool FUN_1404e37d0(void* context, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, uint32_t* index);
void FUN_14072a7d0(WorkBlock* block, void* a3);
bool FUN_1404d3030(WorkBlock* block, uint64_t index, void* unused, void* a7);

bool FUN_1404f5280(void* context, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, void* a8)
{
    uint32_t index = 0xffffffffU;
    if (FUN_1404e37d0(context, a2, a8, a3, a4, a5, a6, &index)) {
        WorkBlock block;
        FUN_14072a7d0(&block, a3);
        return FUN_1404d3030(&block, index, 0, a7);
    }
    return false;
}
}   // namespace f4m_1404f5280

// @f4 0x1404f5320
namespace f4m_1404f5320 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: BSISoundDescriptor
class BSISoundDescriptor {
public:
    virtual ~BSISoundDescriptor();
};

// stand-in: BGSSoundDescriptorForm
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};

// stand-in: BSSoundHandle
struct BSSoundHandle {
    BSSoundHandle() : m_soundID(0xffffffff), m_assumeSuccess(false), m_state(0) {}

    bool FUN_141ac8040();                   // plays the sound

    uint32_t m_soundID;                 // 00
    bool m_assumeSuccess;               // 04
    uint8_t m_state;                    // 05
};

// stand-in: BSAudioManager
class BSAudioManager {
public:
    bool FUN_141aca5d0(BSSoundHandle* handle, BSISoundDescriptor* descriptor, float volume, uint32_t flags, void* a5);
                                                    // builds a sound from a descriptor
};

BSAudioManager* FUN_141ac9a70();        // the audio manager singleton

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: PlaySound)
bool Cmd_PlaySound_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESForm* form = 0;
    int32_t unused = 0;
    if (FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &form, &unused)) {
        if (form && form->cFormType == 0x84) {
            BSSoundHandle handle;
            FUN_141ac9a70()->FUN_141aca5d0(&handle, (BGSSoundDescriptorForm*)form, 0.0f, 0x12, 0);
            handle.FUN_141ac8040();
            return true;
        }
        return true;
    }
    return true;
}
}   // namespace f4m_1404f5320

// @f4 0x1404f53f0
namespace f4m_1404f53f0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class NiAVObject;

// stand-in: TESForm
class TESForm {
public:
    virtual ~TESForm();

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

// stand-in: BSISoundDescriptor
class BSISoundDescriptor {
public:
    virtual ~BSISoundDescriptor();
};

// stand-in: BGSSoundDescriptorForm
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};

// stand-in: TESObjectREFR (virtuals up to the 3D getter)
class TESObjectREFR : public TESForm {
public:
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void vf068(); virtual void vf070(); virtual void vf078(); virtual void vf080();
    virtual void vf088(); virtual void vf090(); virtual void vf098(); virtual void vf0A0();
    virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8(); virtual void vf0C0();
    virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8(); virtual void vf0E0();
    virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8(); virtual void vf1E0();
    virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8(); virtual void vf200();
    virtual void vf208(); virtual void vf210(); virtual void vf218(); virtual void vf220();
    virtual void vf228(); virtual void vf230(); virtual void vf238(); virtual void vf240();
    virtual void vf248(); virtual void vf250(); virtual void vf258(); virtual void vf260();
    virtual void vf268(); virtual void vf270(); virtual void vf278(); virtual void vf280();
    virtual void vf288(); virtual void vf290(); virtual void vf298(); virtual void vf2A0();
    virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8(); virtual void vf2C0();
    virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8(); virtual void vf2E0();
    virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8(); virtual void vf300();
    virtual void vf308(); virtual void vf310(); virtual void vf318(); virtual void vf320();
    virtual void vf328(); virtual void vf330(); virtual void vf338(); virtual void vf340();
    virtual void vf348(); virtual void vf350(); virtual void vf358(); virtual void vf360();
    virtual void vf368(); virtual void vf370(); virtual void vf378(); virtual void vf380();
    virtual void vf388(); virtual void vf390(); virtual void vf398(); virtual void vf3A0();
    virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8(); virtual void vf3C0();
    virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8(); virtual void vf3E0();
    virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8(); virtual void vf400();
    virtual void vf408(); virtual void vf410(); virtual void vf418(); virtual void vf420();
    virtual void vf428(); virtual void vf430(); virtual void vf438(); virtual void vf440();
    virtual void vf448(); virtual void vf450(); virtual void vf458();
    virtual NiAVObject* GetCurrent3D(); // 460

    uint8_t pad20[0xd0 - 0x20];
    NiPoint3 m_position;                // d0
};

// stand-in: BSSoundHandle
struct BSSoundHandle {
    BSSoundHandle() : m_soundID(0xffffffff), m_assumeSuccess(false), m_state(0) {}

    bool FUN_141ac8720(NiAVObject* node);   // makes the sound follow a node
    bool FUN_141ac8040();                   // plays the sound

    uint32_t m_soundID;                 // 00
    bool m_assumeSuccess;               // 04
    uint8_t m_state;                    // 05
};

// stand-in: BSAudioManager
class BSAudioManager {
public:
    float FUN_141accf10(const NiPoint3* position);  // the volume a sound gets at a position
    bool FUN_141aca5d0(BSSoundHandle* handle, BSISoundDescriptor* descriptor, float volume, uint32_t flags, void* a5);
                                                    // builds a sound from a descriptor
};

BSAudioManager* FUN_141ac9a70();        // the audio manager singleton

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: PlaySound3D)
bool Cmd_PlaySound3D_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESForm* form = 0;
    if (FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &form)) {
        if (thisObj && thisObj->GetCurrent3D() && form && form->m_formType == 0x84) {
            BSSoundHandle handle;
            const float volume = FUN_141ac9a70()->FUN_141accf10(&thisObj->m_position);
            FUN_141ac9a70()->FUN_141aca5d0(&handle, (BGSSoundDescriptorForm*)form, volume, 0x11, 0);
            handle.FUN_141ac8720(thisObj->GetCurrent3D());
            handle.FUN_141ac8040();
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1404f53f0

// @f4 0x1404f5530
namespace f4m_1404f5530 {
extern void* DAT_1459da110;

bool FUN_1404e37d0(void* object, void* parent, void* target, void* source, void* entry, void* buffer, void* context, void** result);
void FUN_140c8f0d0(void* manager, void* item);

bool FUN_1404f5530(void* object, void* parent, void* source, void* entry, void* buffer, void* context, void* reserved, void* target)
{
    void* item;
    if (FUN_1404e37d0(object, parent, target, source, entry, buffer, context, &item))
        FUN_140c8f0d0(DAT_1459da110, item);
    return true;
}
}   // namespace f4m_1404f5530

// @f4 0x1404f5590
namespace f4m_1404f5590 {
extern void* DAT_1459da110;

bool FUN_1404e37d0(void* object, void* parent, void* target, void* source, void* entry, void* buffer, void* context, void** result);
void FUN_140c8f020(void* manager, void* item);

bool FUN_1404f5590(void* object, void* parent, void* source, void* entry, void* buffer, void* context, void* reserved, void* target)
{
    void* item;
    if (FUN_1404e37d0(object, parent, target, source, entry, buffer, context, &item))
        FUN_140c8f020(DAT_1459da110, item);
    return true;
}
}   // namespace f4m_1404f5590

// @f4 0x1404f56c0
namespace f4m_1404f56c0 {
// Always true (a trivial override).
bool FUN_1404f56c0()
{
    return true;
}
}   // namespace f4m_1404f56c0
