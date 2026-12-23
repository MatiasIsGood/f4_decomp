// src/f4staging/f4blk_1404f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <float.h>
#include "TESForm.h"

// @f4 0x1404fb240
namespace f4m_1404fb240 {
uint64_t FUN_1404e37d0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_14072a7d0(uint64_t, uint64_t);
void FUN_1404cf530(uint64_t, uint64_t, uint64_t, uint64_t);

uint8_t
FUN_1404fb240(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4,
             uint64_t argument5,uint64_t argument6,uint64_t argument7,uint64_t argument8)

{
  char value1;
  uint32_t value2 [4];
  uint8_t value3 [112];
  
  value2[0] = 0;
  value1 = (char)(FUN_1404e37d0((uint64_t)(argument1),(uint64_t)(argument2),(uint64_t)(argument8),(uint64_t)(argument3),(uint64_t)(argument4),(uint64_t)(argument5),(uint64_t)(argument6),(uint64_t)(value2)));
  if (value1 == '\0') {
    return 0;
  }
  FUN_14072a7d0((uint64_t)(value3),(uint64_t)(argument3));
  FUN_1404cf530((uint64_t)(value3),(uint64_t)(value2[0]),(uint64_t)(0),(uint64_t)(argument7));
  return 1;
}
}   // namespace f4m_1404fb240

// @f4 0x1404fb2e0
namespace f4m_1404fb2e0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404cf660(LocalState* state, int mode, int options, uint64_t value);

bool FUN_1404fb2e0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404cf660(&state, 0, 0, value);
    return true;
}
}   // namespace f4m_1404fb2e0

// @f4 0x1404fb320
namespace f4m_1404fb320 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void FUN_140d73df0(bool alert);     // sets whether the actor is alerted
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetAlert)
bool Cmd_SetAlert_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t alert = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &alert))
        return false;
    if (thisObj) {
        Actor* actor = dynamic_cast<Actor*>(thisObj);
        if (actor)
            actor->FUN_140d73df0(alert > 0);
    }
    return true;
}
}   // namespace f4m_1404fb320

// @f4 0x1404fb3c0
namespace f4m_1404fb3c0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404cb550(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404fb3c0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404cb550(&state, 0, 0, value);
}
}   // namespace f4m_1404fb3c0

// @f4 0x1404fb400
namespace f4m_1404fb400 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;

// stand-in: ObjectRefHandle (returned through memory, so it is not a plain struct)
struct ObjectRefHandle {
    ObjectRefHandle();

    uint32_t m_handle;
};

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void AddChange(uint32_t changeFlags);   // 68

    ObjectRefHandle FUN_140411410();    // a handle to the reference
    void FUN_1403f4c10(bool a1);        // marks the reference as looked at

    uint8_t pad08[0xd0 - 0x08];
    NiPoint3 m_position;                // d0
};

ObjectRefHandle FUN_14000aac0(TESObjectREFR* ref);  // a handle to a reference

// stand-in: AIProcess (only the look target is used here)
class AIProcess {
public:
    void FUN_140e452b0(Actor* actor, TESObjectREFR* target);    // makes the actor look at a target
    void FUN_140e46320(const ObjectRefHandle& target);          // sets the head-tracking target
};

// stand-in: what the actor keeps at +0x100 (its look controller)
class ActorLookController {
public:
    void FUN_14008a960(const ObjectRefHandle& target);          // sets the look target
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void FUN_140dafad0(const NiPoint3& position, float a2, float a3, float a4);  // turns the head toward a point

    uint8_t pade0[0x100 - 0xe0];
    ActorLookController* m_lookController;  // 100
    uint8_t pad108[0x300 - 0x108];
    AIProcess* m_currentProcess;        // 300
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: Look)
bool Cmd_Look_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* target = 0;
    uint32_t headTrackOnly = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &target, &headTrackOnly))
        return false;
    if (thisObj && target) {
        Actor* actor = dynamic_cast<Actor*>(thisObj);
        if (actor && actor->m_currentProcess) {
            if (headTrackOnly == 0) {
                actor->m_currentProcess->FUN_140e452b0(actor, target);
                ActorLookController* look = actor->m_lookController;
                look->FUN_14008a960(target->FUN_140411410());
            } else {
                actor->FUN_140dafad0(target->m_position, FLT_MIN, 1.0f, 1.0f);
                AIProcess* process = actor->m_currentProcess;
                process->FUN_140e46320(FUN_14000aac0(target));
                target->FUN_1403f4c10(true);
            }
            actor->AddChange(0x80000000);
        }
    }
    return true;
}
}   // namespace f4m_1404fb400

// @f4 0x1404fb560
namespace f4m_1404fb560 {
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t FUN_14008a960(uint64_t, uint64_t);
uint64_t FUN_140e45500(uint64_t, uint64_t);
uint64_t FUN_140dafed0(uint64_t);
uint64_t FUN_140e46320(uint64_t, uint64_t);

extern unsigned char DAT_1436cc750[];
extern unsigned char DAT_1436cb328[];
extern uint32_t DAT_1438cce04;

uint8_t FUN_1404fb560(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint32_t outputValue1;
    if (!(arg3 == 0)) {
        const uint64_t callResult481 = FUN_142936c62(arg3, 0, reinterpret_cast<uintptr_t>(DAT_1436cb328), reinterpret_cast<uintptr_t>(DAT_1436cc750), 0);
        if (!(callResult481 == 0)) {
            const uint32_t value611 = DAT_1438cce04;
            outputValue1 = value611;
            const uint64_t value761 = *reinterpret_cast<const uint64_t*>(callResult481 + 0x100);
            FUN_14008a960(value761, reinterpret_cast<uintptr_t>(&outputValue1));
            const uint64_t value881 = *reinterpret_cast<const uint64_t*>(callResult481 + 0x300);
            if (!(value881 == 0)) {
                FUN_140e45500(value881, callResult481);
                FUN_140dafed0(callResult481);
                const uint32_t value1161 = DAT_1438cce04;
                const uint64_t value1221 = *reinterpret_cast<const uint64_t*>(callResult481 + 0x300);
                outputValue1 = value1161;
                FUN_140e46320(value1221, reinterpret_cast<uintptr_t>(&outputValue1));
            }
        }
    }
    return 1;
}
}   // namespace f4m_1404fb560

// @f4 0x1404fb610
namespace f4m_1404fb610 {
uint64_t FUN_1404e09d0(uint64_t, uint64_t, uint32_t);

uint64_t FUN_1404fb610(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    *reinterpret_cast<uint32_t*>(arg5) = 0;
    if (arg2 == 0) {
        return arg3;
    }
    if (arg4 == 0) {
        return arg3;
    }
    const uint64_t callResult1 = FUN_1404e09d0(arg4, arg3, static_cast<uint32_t>(arg1));
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    *reinterpret_cast<uint32_t*>(arg5) = 0x3f800000;
    return callResult1;
}
}   // namespace f4m_1404fb610

// @f4 0x1404fb660
namespace f4m_1404fb660 {
extern "C" char FUN_1404e37d0(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char FUN_1404e09d0(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat_1404fb660(void* p1, void* p2, __int64 p3, __int64 p4,
    __int64 p5, void* p6, float* pOut, __int64 p8)
{
    __int64 scratch_1404fb660 = 0;

    if (!FUN_1404e37d0(p1, p2, p8, p3, p4, p5, p6, &scratch_1404fb660))
    {
        return 0;
    }

    *pOut = 0.0f;
    if (p3 != 0 && p6 != 0)
    {
        if (FUN_1404e09d0(p6, scratch_1404fb660, 1))
        {
            *pOut = 1.0f;
        }
    }
    return 1;
}
}   // namespace f4m_1404fb660

// @f4 0x1404fb710
namespace f4m_1404fb710 {
extern "C" char FUN_1404e37d0(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char FUN_1404e09d0(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat_1404fb710(void* p1, void* p2, __int64 p3, __int64 p4,
    __int64 p5, void* p6, float* pOut, __int64 p8)
{
    __int64 scratch_1404fb710 = 0;

    if (!FUN_1404e37d0(p1, p2, p8, p3, p4, p5, p6, &scratch_1404fb710))
    {
        return 0;
    }

    *pOut = 0.0f;
    if (p3 != 0 && p6 != 0)
    {
        if (FUN_1404e09d0(p6, scratch_1404fb710, 2))
        {
            *pOut = 1.0f;
        }
    }
    return 1;
}
}   // namespace f4m_1404fb710

// @f4 0x1404fb7c0
namespace f4m_1404fb7c0 {
extern "C" char FUN_1404e37d0(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char FUN_1404e09d0(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat_1404fb7c0(void* p1, void* p2, __int64 p3, __int64 p4,
    __int64 p5, void* p6, float* pOut, __int64 p8)
{
    __int64 scratch_1404fb7c0 = 0;

    if (!FUN_1404e37d0(p1, p2, p8, p3, p4, p5, p6, &scratch_1404fb7c0))
    {
        return 0;
    }

    *pOut = 0.0f;
    if (p3 != 0 && p6 != 0)
    {
        if (FUN_1404e09d0(p6, scratch_1404fb7c0, 8))
        {
            *pOut = 1.0f;
        }
    }
    return 1;
}
}   // namespace f4m_1404fb7c0

// @f4 0x1404fb870
namespace f4m_1404fb870 {
extern "C" char FUN_1404e37d0(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char FUN_1404e09d0(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat_1404fb870(void* p1, void* p2, __int64 p3, __int64 p4,
    __int64 p5, void* p6, float* pOut, __int64 p8)
{
    __int64 scratch_1404fb870 = 0;

    if (!FUN_1404e37d0(p1, p2, p8, p3, p4, p5, p6, &scratch_1404fb870))
    {
        return 0;
    }

    *pOut = 0.0f;
    if (p3 != 0 && p6 != 0)
    {
        if (FUN_1404e09d0(p6, scratch_1404fb870, 4))
        {
            *pOut = 1.0f;
        }
    }
    return 1;
}
}   // namespace f4m_1404fb870

// @f4 0x1404fb920
namespace f4m_1404fb920 {
extern "C" char FUN_1404e37d0(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char FUN_1404e09d0(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat_1404fb920(void* p1, void* p2, __int64 p3, __int64 p4,
    __int64 p5, void* p6, float* pOut, __int64 p8)
{
    __int64 scratch_1404fb920 = 0;

    if (!FUN_1404e37d0(p1, p2, p8, p3, p4, p5, p6, &scratch_1404fb920))
    {
        return 0;
    }

    *pOut = 0.0f;
    if (p3 != 0 && p6 != 0)
    {
        if (FUN_1404e09d0(p6, scratch_1404fb920, 128))
        {
            *pOut = 1.0f;
        }
    }
    return 1;
}
}   // namespace f4m_1404fb920

// @f4 0x1404fb9d0
namespace f4m_1404fb9d0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;

// src: PC_PDB_2019 ScriptLocals, f4decomp_symbols.json
class ScriptLocals {
public:
    bool CheckActionFlag(TESForm* apForm, uint32_t auiFlag);
};

namespace {
// Sets the return value when a form of the list carries the action flag.  src: PC_PDB_2019 `anonymous-namespace'::CheckFlagFunctor
struct CheckFlagFunctor {
    TESObjectREFR& rRefObject;
    ScriptLocals& rScriptLocals;
    float& rReturnValue;
};
}

// A list of forms.  src: PC_PDB_2019 BGSListForm
class BGSListForm : public TESForm {
public:
    // ForEachInList<CheckFlagFunctor>.  src: PC_PDB_2019 0x140514ac0
    void FUN_140514ac0(CheckFlagFunctor& arFunc);
};

class Script;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool OnHitWithFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x1404fb9d0
bool Script::OnHitWithFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESForm* phitform = nullptr;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &phitform)) {
        return false;
    }
    if (phitform && phitform->cFormType == 0x5e) {
        CheckFlagFunctor func = { *apRefObject, *apScriptLocals, afReturnValue };
        static_cast<BGSListForm*>(phitform)->FUN_140514ac0(func);
    } else {
        afReturnValue = 0.0f;
        if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(phitform, 0x100)) {
            afReturnValue = 1.0f;
        }
    }
    return true;
}
}   // namespace f4m_1404fb9d0

// @f4 0x1404fbac0
namespace f4m_1404fbac0 {
extern "C" char FUN_1404e37d0(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char FUN_1404e09d0(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat_1404fbac0(void* p1, void* p2, __int64 p3, __int64 p4,
    __int64 p5, void* p6, float* pOut, __int64 p8)
{
    __int64 scratch_1404fbac0 = 0;

    if (!FUN_1404e37d0(p1, p2, p8, p3, p4, p5, p6, &scratch_1404fbac0))
    {
        return 0;
    }

    *pOut = 0.0f;
    if (p3 != 0 && p6 != 0)
    {
        if (FUN_1404e09d0(p6, scratch_1404fbac0, 16))
        {
            *pOut = 1.0f;
        }
    }
    return 1;
}
}   // namespace f4m_1404fbac0

// @f4 0x1404fbb70
namespace f4m_1404fbb70 {
extern "C" char FUN_1404e37d0(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char FUN_1404e09d0(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat_1404fbb70(void* p1, void* p2, __int64 p3, __int64 p4,
    __int64 p5, void* p6, float* pOut, __int64 p8)
{
    __int64 scratch_1404fbb70 = 0;

    if (!FUN_1404e37d0(p1, p2, p8, p3, p4, p5, p6, &scratch_1404fbb70))
    {
        return 0;
    }

    *pOut = 0.0f;
    if (p3 != 0 && p6 != 0)
    {
        if (FUN_1404e09d0(p6, scratch_1404fbb70, 32))
        {
            *pOut = 1.0f;
        }
    }
    return 1;
}
}   // namespace f4m_1404fbb70

// @f4 0x1404fbc20
namespace f4m_1404fbc20 {
uint64_t FUN_1404e09d0(uint64_t, uint32_t, uint32_t);

uint8_t FUN_1404fbc20(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7)
{
    *reinterpret_cast<uint32_t*>(arg7) = 0;
    if (!(arg3 == 0)) {
        if (!(arg6 == 0)) {
            const uint64_t callResult1 = FUN_1404e09d0(arg6, 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x40));
            if (!(static_cast<uint8_t>(callResult1) == 0)) {
                *reinterpret_cast<uint32_t*>(arg7) = 0x3f800000;
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1404fbc20

// @f4 0x1404fbc70
namespace f4m_1404fbc70 {
extern "C" char FUN_1404e37d0(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char FUN_1404e09d0(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat_1404fbc70(void* p1, void* p2, __int64 p3, __int64 p4,
    __int64 p5, void* p6, float* pOut, __int64 p8)
{
    __int64 scratch_1404fbc70 = 0;

    if (!FUN_1404e37d0(p1, p2, p8, p3, p4, p5, p6, &scratch_1404fbc70))
    {
        return 0;
    }

    *pOut = 0.0f;
    if (p3 != 0 && p6 != 0)
    {
        if (FUN_1404e09d0(p6, scratch_1404fbc70, 512))
        {
            *pOut = 1.0f;
        }
    }
    return 1;
}
}   // namespace f4m_1404fbc70

// @f4 0x1404fbd20
namespace f4m_1404fbd20 {
extern "C" char FUN_1404e37d0(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char FUN_1404e09d0(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat_1404fbd20(void* p1, void* p2, __int64 p3, __int64 p4,
    __int64 p5, void* p6, float* pOut, __int64 p8)
{
    __int64 scratch_1404fbd20 = 0;

    if (!FUN_1404e37d0(p1, p2, p8, p3, p4, p5, p6, &scratch_1404fbd20))
    {
        return 0;
    }

    *pOut = 0.0f;
    if (p3 != 0 && p6 != 0)
    {
        if (FUN_1404e09d0(p6, scratch_1404fbd20, 1024))
        {
            *pOut = 1.0f;
        }
    }
    return 1;
}
}   // namespace f4m_1404fbd20

// @f4 0x1404fbdd0
namespace f4m_1404fbdd0 {
extern "C" char FUN_1404e37d0(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char FUN_1404e09d0(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat_1404fbdd0(void* p1, void* p2, __int64 p3, __int64 p4,
    __int64 p5, void* p6, float* pOut, __int64 p8)
{
    __int64 scratch_1404fbdd0 = 0;

    if (!FUN_1404e37d0(p1, p2, p8, p3, p4, p5, p6, &scratch_1404fbdd0))
    {
        return 0;
    }

    *pOut = 0.0f;
    if (p3 != 0 && p6 != 0)
    {
        if (FUN_1404e09d0(p6, scratch_1404fbdd0, 2048))
        {
            *pOut = 1.0f;
        }
    }
    return 1;
}
}   // namespace f4m_1404fbdd0

// @f4 0x1404fbe80
namespace f4m_1404fbe80 {
uint64_t FUN_1404e09d0(uint64_t, uint32_t, uint32_t);

uint8_t FUN_1404fbe80(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7)
{
    *reinterpret_cast<uint32_t*>(arg7) = 0;
    if (!(arg3 == 0)) {
        if (!(arg6 == 0)) {
            const uint64_t callResult1 = FUN_1404e09d0(arg6, 0, 0x1000);
            if (!(static_cast<uint8_t>(callResult1) == 0)) {
                *reinterpret_cast<uint32_t*>(arg7) = 0x3f800000;
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1404fbe80

// @f4 0x1404fbed0
namespace f4m_1404fbed0 {
extern "C" char FUN_1404e37d0(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char FUN_1404e09d0(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat_1404fbed0(void* p1, void* p2, __int64 p3, __int64 p4,
    __int64 p5, void* p6, float* pOut, __int64 p8)
{
    __int64 scratch_1404fbed0 = 0;

    if (!FUN_1404e37d0(p1, p2, p8, p3, p4, p5, p6, &scratch_1404fbed0))
    {
        return 0;
    }

    *pOut = 0.0f;
    if (p3 != 0 && p6 != 0)
    {
        if (FUN_1404e09d0(p6, scratch_1404fbed0, 8192))
        {
            *pOut = 1.0f;
        }
    }
    return 1;
}
}   // namespace f4m_1404fbed0

// @f4 0x1404fbf80
namespace f4m_1404fbf80 {
extern "C" char FUN_1404e37d0(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char FUN_1404e09d0(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat_1404fbf80(void* p1, void* p2, __int64 p3, __int64 p4,
    __int64 p5, void* p6, float* pOut, __int64 p8)
{
    __int64 scratch_1404fbf80 = 0;

    if (!FUN_1404e37d0(p1, p2, p8, p3, p4, p5, p6, &scratch_1404fbf80))
    {
        return 0;
    }

    *pOut = 0.0f;
    if (p3 != 0 && p6 != 0)
    {
        if (FUN_1404e09d0(p6, scratch_1404fbf80, 16384))
        {
            *pOut = 1.0f;
        }
    }
    return 1;
}
}   // namespace f4m_1404fbf80
