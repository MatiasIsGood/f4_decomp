// src/f4staging/f4blk_1404d0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1404d7140
namespace f4m_1404d7140 {
class TESObjectREFR;

// stand-in: TESForm (only the known flag and the name getter are used here)
class TESForm {
public:
    virtual void vf000();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual bool vf0d8();               // d8 whether the player knows the form
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual void vf1c8();
    virtual const char* vf1d0();        // 1d0 the full name
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: PlayerKnows, condition function)
bool Cmd_PlayerKnows_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    TESForm* form = (TESForm*)param1;
    result = 0;
    if (form) {
        result = (float)form->vf0d8();
        if (DAT_146a8c830) {
            const char* knows = result != 0.0f ? "Knows" : "Doesn't Know";
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("Player %s %s", knows, form->vf1d0());
        }
    }
    return true;
}
}   // namespace f4m_1404d7140

// @f4 0x1404d7200
namespace f4m_1404d7200 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x43c - 0x1b];
    uint8_t m_scenePackageFlags;        // 43c (bit 0: running a scene package)
};

const char* FUN_14040bc60(TESObjectREFR* ref);      // the display name of a reference

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsScenePackageRunning, condition function)
bool Cmd_IsScenePackageRunning_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    result = (actor && (actor->m_scenePackageFlags & 1)) ? 1.0f : 0.0f;
    if (DAT_146a8c830 && actor) {
        if (result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s is running scene package.", FUN_14040bc60(actor));
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s is not running scene package.", FUN_14040bc60(actor));
        }
    }
    return true;
}
}   // namespace f4m_1404d7200

// @f4 0x1404d72b0
namespace f4m_1404d72b0 {
// stand-in: TESObjectREFR (only the distance query is used here)
class TESObjectREFR {
public:
    float FUN_14040f6f0(TESObjectREFR* other, bool arg2, bool arg3, bool arg4);  // the distance to another reference
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsCloserToAThanB, condition function)
bool Cmd_IsCloserToAThanB_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    TESObjectREFR* a = (TESObjectREFR*)param1;
    TESObjectREFR* b = (TESObjectREFR*)param2;
    result = 0;
    if (params.m_actionRef && a && b) {
        const float distanceA = a->FUN_14040f6f0(params.m_actionRef, false, false, true);
        const float distanceB = b->FUN_14040f6f0(params.m_actionRef, false, false, true);
        result = distanceA < distanceB ? 1.0f : 0.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsCloserToAThanBFunction >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d72b0

// @f4 0x1404d75c0
namespace f4m_1404d75c0 {
class Actor;
class BGSEquipSlot;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESObjectWEAP (only the weapon flags are used here)
class TESObjectWEAP : public TESForm {
public:
    bool IsBoundWeapon() const { return (m_weaponFlags >> 13) & 1; }

    uint8_t pad20[0x2a8 - 0x20];
    uint32_t m_weaponFlags;             // 2a8 (bit 13: bound weapon)
};

// stand-in: TBO_InstanceData (reference counted)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long m_refCount;           // 08
};

// stand-in: BSTSmartPointer<TBO_InstanceData>
struct InstanceDataPointer {
    ~InstanceDataPointer()
    {
        TBO_InstanceData* ptr = m_ptr;
        if (ptr && _InterlockedDecrement(&ptr->m_refCount) == 0)
            delete ptr;
    }

    TBO_InstanceData* m_ptr;
};

// stand-in: BGSObjectInstance (an object and its instance data)
struct BGSObjectInstance {
    TESForm* m_object;                  // 00
    InstanceDataPointer m_instanceData; // 08
};

// stand-in: AIProcess (only the equipped item query is used here)
class AIProcess {
public:
    BGSObjectInstance FUN_140e2bf70(BGSEquipSlot* slot);  // the item equipped in a slot
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the process is used here)
class Actor : public TESObjectREFR {
public:
    BGSEquipSlot* FUN_140e11710(uint32_t hand);     // the equip slot of a hand

    uint8_t pad20[0x300 - 0x20];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasBoundWeaponEquipped, condition function)
bool Cmd_HasBoundWeaponEquipped_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    const uint32_t hand = (uint32_t)(uintptr_t)param1;
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->m_currentProcess) {
            TESForm* item = actor->m_currentProcess->FUN_140e2bf70(actor->FUN_140e11710(hand)).m_object;
            if (item && item->m_formType == 0x2b && ((TESObjectWEAP*)item)->IsBoundWeapon())
                result = 1.0f;
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Bound weapon %sequipped in %s hand.", result == 0 ? "not " : "",
            hand == 0 ? "left" : "right");
    return true;
}
}   // namespace f4m_1404d75c0

// @f4 0x1404d76d0
namespace f4m_1404d76d0 {
// stand-in: TESObjectWEAP::InstanceData (the weapon data an instance can override)
class WeaponInstanceData {
public:
    virtual ~WeaponInstanceData();

    bool HasScope() const { return (m_flags >> 21) & 1; }

    volatile long m_refCount;           // 08
    uint8_t pad0c[0x110 - 0x0c];
    uint32_t m_flags;                   // 110
};

// stand-in: TESObjectWEAP
class TESObjectWEAP {
public:
    uint8_t pad00[0x198];
    WeaponInstanceData m_weaponData;    // 198
};

// stand-in: BGSObjectInstance (an object with its instance data)
struct BGSObjectInstance {
    TESObjectWEAP* m_object;            // 00
    WeaponInstanceData* m_instanceData; // 08
};

extern uint32_t DAT_1458e2998;          // the equip slot of the right hand weapon

class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    BGSObjectInstance FUN_140dffd00(uint32_t slot);     // the weapon equipped in a slot
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasScopeWeaponEquipped, condition function)
bool Cmd_HasScopeWeaponEquipped_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            BGSObjectInstance weapon = actor->FUN_140dffd00(DAT_1458e2998);
            if (weapon.m_object) {
                if (weapon.m_instanceData ? weapon.m_instanceData->HasScope() : weapon.m_object->m_weaponData.HasScope())
                    result = 1.0f;
            }
            WeaponInstanceData* instanceData = weapon.m_instanceData;
            if (instanceData && _InterlockedDecrement(&instanceData->m_refCount) == 0)
                delete instanceData;
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Equipped weapon does %shave a scope.", result == 0.0f ? "not " : "");
    return true;
}
}   // namespace f4m_1404d76d0

// @f4 0x1404d7c20
namespace f4m_1404d7c20 {
class TESObjectREFR;
class TESRegion;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a (0x3d: region)
};

class TESRegion : public TESForm {};

// stand-in: the regions a cell belongs to (a BSSimpleList<TESRegion*> after the vtable)
struct TESRegionList {
    struct Node {
        TESRegion* m_item;              // 00
        Node* m_next;                   // 08
    };

    void* m_vtable;                     // 00
    Node m_head;                        // 08
};

// stand-in: TESObjectCELL
class TESObjectCELL {
public:
    TESRegionList* FUN_1403b4bb0(bool create);  // the cell's region list
};

// stand-in: the player character (only the fields used here)
struct PlayerCharacter {
    bool IsInChargen() const { return (m_flagsDFF & 0x10) != 0; }
    bool IsTeleporting() const { return (m_flagsDFC & 8) != 0; }

    uint8_t pad00[0xb8];
    TESObjectCELL* m_parentCell;        // b8
    uint8_t padC0[0xdfc - 0xc0];
    uint8_t m_flagsDFC;                 // dfc
    uint8_t m_flagsDFD;                 // dfd
    uint8_t m_flagsDFE;                 // dfe
    uint8_t m_flagsDFF;                 // dff
};

extern PlayerCharacter* DAT_145aa4388;              // the player

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsPlayerInRegion, condition function)
bool Cmd_IsPlayerInRegion_Eval(ConditionCheckParams& params, TESForm* region, void* param2, float& result)
{
    result = 0;
    if (region && region->m_formType == 0x3d) {
        PlayerCharacter* player = DAT_145aa4388;
        if (player && player->m_parentCell && !player->IsInChargen() && !player->IsTeleporting()) {
            TESRegionList* regions = player->m_parentCell->FUN_1403b4bb0(false);
            if (regions) {
                for (TESRegionList::Node* node = &regions->m_head; node; node = node->m_next) {
                    if (node->m_item == region) {
                        result = 1.0f;
                        break;
                    }
                }
            }
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Player is%s in region.", result == 0.0f ? " not" : "");
    return true;
}
}   // namespace f4m_1404d7c20
