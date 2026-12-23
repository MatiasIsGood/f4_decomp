// src/f4staging/f4blk_1404f0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1404fda70
namespace f4m_1404fda70 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class NiNode;
class NiCamera;

// stand-in: NiUpdateData
struct NiUpdateData {
    float m_time;                       // 00
    NiCamera* m_camera;                 // 08
    uint64_t m_flags;                   // 10
    uint32_t m_renderObjects;           // 18
};

// stand-in: NiAVObject (virtuals up to the node cast)
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual NiNode* IsNode();           // 20
};

// stand-in: NiNode
class NiNode : public NiAVObject {
public:
    void FUN_141ba3be0(NiUpdateData& data);     // updates the node
};

bool FUN_1403f5fa0(NiNode* root);       // adds flame effects under a node

// stand-in: TESObjectREFR (virtuals up to the 3D getter)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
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
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: AddFlames)
bool Cmd_AddFlames_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj && thisObj->GetCurrent3D()) {
        NiAVObject* obj = thisObj->GetCurrent3D();
        NiNode* node = 0;
        if (obj)
            node = obj->IsNode();
        result = FUN_1403f5fa0(node);
        if (node && result != 0.0f) {
            NiUpdateData data;
            data.m_time = 0;
            data.m_camera = 0;
            data.m_flags = 1;
            data.m_renderObjects = 0;
            node->FUN_141ba3be0(data);
        }
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("AddFlames >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_1404fda70
