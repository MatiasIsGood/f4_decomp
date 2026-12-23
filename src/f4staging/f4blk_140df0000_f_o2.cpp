// src/f4staging/f4blk_140df0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "NiRefObject.h"

// @f4 0x140dff280
namespace f4m_140dff280 {
struct TargetStruct
{
    uint8_t unk00[0x18c];
    uint8_t unk18c;
};

struct ContainerStruct
{
    uint8_t unk00[0x328];
    TargetStruct* target;
};

extern "C" bool FUN_140dff280(ContainerStruct* self)
{
    TargetStruct* target = self->target;
    if (target != nullptr)
    {
        if (target->unk18c == 0)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_140dff280

// @f4 0x140dff2b0
namespace f4m_140dff2b0 {
extern "C" bool FUN_140e29f70(void* self);

struct Cls_140dff2b0 {
    void** vtable;
    uint8_t unk08[0x2f8];
    void* ptr300;
};

extern "C" bool FUN_140dff2b0(Cls_140dff2b0* self)
{
    bool result = reinterpret_cast<bool(*)(Cls_140dff2b0*)>(self->vtable[0xfe])(self);
    if (result) {
        void* p = self->ptr300;
        if (p != nullptr) {
            if (FUN_140e29f70(p)) {
                return false;
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140dff2b0

// @f4 0x140dff300
namespace f4m_140dff300 {
extern "C" {
    bool FUN_140e29f70(void* param_rcx);
}

bool FUN_140dff300(void* param_rcx)
{
    
    void* ptr = *(void**)((uint8_t*)param_rcx + 0x300);

    if (ptr != nullptr)
    {
        if (FUN_140e29f70(ptr))
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_140dff300

// @f4 0x140dff890
namespace f4m_140dff890 {
// src: PC_PDB_2019 0x140dff890 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_145a73360;
void FUN_14089d760(uint8_t*, int32_t, int32_t);

void FUN_140dff890(uint8_t* self, int32_t a1, int32_t a2)
{
    uint64_t t0;
    if (((uint8_t)((uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)DAT_145a73360 + 0x360) >> (uint8_t)0x1) & (uint8_t)0x1) != (uint8_t)0x0)) {
        if (((uint8_t)((uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)DAT_145a73360 + 0x360) >> (uint8_t)0x3) & (uint8_t)0x1) != (uint8_t)0x0)) {
            if ((*(uint64_t*)(self + 0x328) == (uint64_t)0)) {
                return;
            } else {
                FUN_14089d760((uint8_t*)*(uint64_t*)(self + 0x328), a1, a2);
                return;
            }
        } else {
            return;
        }
    } else {
        t0 = *(uint64_t*)(self + 0x328);
        if ((t0 == (uint64_t)0)) {
            return;
        } else {
            FUN_14089d760((uint8_t*)t0, a1, a2);
            return;
        }
    }
}
}   // namespace f4m_140dff890

// @f4 0x140dff8d0
namespace f4m_140dff8d0 {
// The object at +0x58: its second virtual function receives one pointer.
struct Receiver {
    virtual void unk00();
    virtual void unk08(void* value);
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Receiver receiver;
};

char* FUN_14006b1f0(Owner* self);

// FUN_140dff8d0: passes the pointer at +0xa8 of a looked-up object to the receiver.  src: reasoned name (placeholder kept)
void FUN_140dff8d0(Owner* self)
{
    char* source = FUN_14006b1f0(self);
    self->receiver.unk08(*(void**)(source + 0xa8));
}
}   // namespace f4m_140dff8d0

// @f4 0x140dff900
namespace f4m_140dff900 {
class ActorValueInfo;
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};
class ActorBaseParts
{
public:
    virtual ~ActorBaseParts();
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
};
class Actor : public ActorBaseParts, public ActorValueOwner     // the value owner is at 0x58
{
public:
    float CalcArmorRating();
};

// Value function of the actor value "DamageResist", given to ActorValue::RegisterActorValue.
float FUN_140dff900(ActorValueOwner* owner, const ActorValueInfo&)
{
    return static_cast<Actor*>(owner)->CalcArmorRating();
}
}   // namespace f4m_140dff900

// @f4 0x140dff920
namespace f4m_140dff920 {
struct Inner_140dff920;
void* FUN_140099c60(void* object);

class Obj_140dff920
{
public:
    void* FUN_140dff920();
    char* FUN_140d702a0();

    char pad[0x100];
    void* member;
};

void* Obj_140dff920::FUN_140dff920()
{
    char* p = (char*)FUN_140099c60(member);
    if (p)
        return p + 0xa0;
    return FUN_140d702a0() + 0x180;
}
}   // namespace f4m_140dff920

// @f4 0x140dff960
namespace f4m_140dff960 {
void FUN_141025f90(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140dff960(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[242](arg0);
    if (result2 != 0) {
        FUN_141025f90(result2, arg1);
    }
}
}   // namespace f4m_140dff960

// @f4 0x140dffad0
namespace f4m_140dffad0 {
extern "C" unsigned __int64 DAT_1459d6fd0;
extern "C" unsigned __int64 DAT_145aa4388;
extern "C" unsigned char DAT_145c08da0[];

struct BGSEquipIndex {
    unsigned int uiIndex;
}; // src: PDB 1.10.155

struct NiNode;

struct NiTransform {
    unsigned char pad_0000[0x30];
    NiPoint3 m_Translate;
    float m_fScale;
}; // src: PDB 1.10.155

struct NiAVObject : NiRefObject {
    unsigned char pad_0010[0x18];
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    unsigned char pad_00b0[0x70];
}; // src: PDB 1.10.155

struct BoneBasePointer {
    NiAVObject* m_pObject;
}; // src: PDB 1.10.155

struct BSFlattenedBoneRef {
    BoneBasePointer spBaseObj;
    int iBone;
}; // src: PDB 1.10.155

struct BoneTransformRecord {
    unsigned char pad_0000[0x70];
    NiPoint3 m_Translate;
    unsigned char pad_007c[0x0c];
    struct BoneWorldTransform* pWorldTransform;
    unsigned char pad_0090[0x10];
}; // src: PDB 1.10.155

struct BoneWorldTransform {
    unsigned char pad_0000[0xa0];
    NiPoint3 m_Translate;
}; // src: PDB 1.10.155

struct ActorVTable {
    void* slots_000_to_08b[0x8c];
    NiAVObject* (*Get3D)(Actor*);
    void* slot_08d;
    bool (*Is3rdPersonVisible)(Actor*);
    void* slots_08f_to_090[2];
    const TESRace* (*GetVisualsRace)(Actor*);
};

struct ActorWeaponPosition : Actor {
    const NiPoint3 GetWeaponPosition(BGSEquipIndex aEquipIndex);
}; // src: reasoned

extern "C" const BSFixedString* FUN_1401e6c30(const TESRace* race, BGSEquipIndex equipIndex);
extern "C" bool FUN_141ba1420(NiAVObject* root, const BSFixedString* boneName, BSFlattenedBoneRef* foundBone);

const NiPoint3 ActorWeaponPosition::GetWeaponPosition(BGSEquipIndex aEquipIndex) // src: PC_PDB_2019 0x140dffad0
{
    Actor* actor = this;
    NiPoint3 result;
    NiPoint3* p_m_Translate = reinterpret_cast<NiPoint3*>(DAT_145c08da0);
    NiPoint3A* p_Location;
    if (actor != reinterpret_cast<Actor*>(DAT_1459d6fd0) ||
        (*reinterpret_cast<ActorVTable* const*>(reinterpret_cast<Actor*>(DAT_145aa4388)))
            ->Is3rdPersonVisible(reinterpret_cast<Actor*>(DAT_145aa4388))) {
        p_Location = reinterpret_cast<NiPoint3A*>(DAT_145c08da0);
    } else {
        p_Location = &reinterpret_cast<Actor*>(DAT_145aa4388)->data.Location;
    }
    result.x = p_Location->x;
    result.y = p_Location->y;
    result.z = p_Location->z;

    NiAVObject* root = (*reinterpret_cast<ActorVTable* const*>(actor))->Get3D(actor);
    if (root != nullptr) {
        const TESRace* race = (*reinterpret_cast<ActorVTable* const*>(actor))->GetVisualsRace(actor);
        const BSFixedString* boneName = FUN_1401e6c30(race, aEquipIndex);
        BSFlattenedBoneRef foundBone;
        foundBone.spBaseObj.m_pObject = nullptr;
        foundBone.iBone = -1;

        const bool boneByName = FUN_141ba1420(root, boneName, &foundBone);
        NiAVObject* m_pObject = foundBone.spBaseObj.m_pObject;
        if (boneByName) {
            if (m_pObject != nullptr) {
                if (foundBone.iBone >= 0) {
                    BoneTransformRecord* boneTransform = reinterpret_cast<BoneTransformRecord*>(m_pObject[1].m_pkParent) + foundBone.iBone;
                    if (boneTransform->pWorldTransform != nullptr) {
                        p_m_Translate = &boneTransform->pWorldTransform->m_Translate;
                    } else {
                        p_m_Translate = &boneTransform->m_Translate;
                    }
                } else {
                    p_m_Translate = &m_pObject->m_kWorld.m_Translate;
                }
            }
            float translatedY = p_m_Translate->y + result.y;
            result.x = p_m_Translate->x + result.x;
            float z = p_m_Translate->z;
            result.y = translatedY;
            result.z = z + result.z;
        }

        if (m_pObject != nullptr) {
            m_pObject->DecRefCount();
        }
    }

    return result;
}
}   // namespace f4m_140dffad0

// @f4 0x140dffc20
namespace f4m_140dffc20 {
struct BGSEquipIndex
{
    uint32_t index;
};

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        NiPoint3 r;
        r.x = x - rhs.x;
        r.y = y - rhs.y;
        r.z = z - rhs.z;
        return r;
    }
};

extern NiPoint3 DAT_145c08da0;

struct AIProcess;
struct Actor;

const NiPoint3& FUN_140e3c990(const AIProcess* process, BGSEquipIndex equipIndex);
NiPoint3* FUN_140dffad0(Actor* actor, NiPoint3* outPos, BGSEquipIndex equipIndex);
void FUN_1400269b0(NiPoint3* pt);

struct Actor
{
    virtual ~Actor();
    virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0a0(); virtual void vf0a8(); virtual void vf0b0(); virtual void vf0b8();
    virtual void vf0c0(); virtual void vf0c8(); virtual void vf0d0(); virtual void vf0d8();
    virtual void vf0e0(); virtual void vf0e8(); virtual void vf0f0(); virtual void vf0f8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1a0(); virtual void vf1a8(); virtual void vf1b0(); virtual void vf1b8();
    virtual void vf1c0(); virtual void vf1c8(); virtual void vf1d0(); virtual void vf1d8();
    virtual void vf1e0(); virtual void vf1e8(); virtual void vf1f0(); virtual void vf1f8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2a0(); virtual void vf2a8(); virtual void vf2b0(); virtual void vf2b8();
    virtual void vf2c0(); virtual void vf2c8(); virtual void vf2d0(); virtual void vf2d8();
    virtual void vf2e0(); virtual void vf2e8(); virtual void vf2f0(); virtual void vf2f8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3a0(); virtual void vf3a8(); virtual void vf3b0(); virtual void vf3b8();
    virtual void vf3c0(); virtual void vf3c8(); virtual void vf3d0(); virtual void vf3d8();
    virtual void vf3e0(); virtual void vf3e8(); virtual void vf3f0(); virtual void vf3f8();
    virtual void vf400(); virtual void vf408(); virtual void vf410(); virtual void vf418();
    virtual void vf420(); virtual void vf428(); virtual void vf430(); virtual void vf438();
    virtual void vf440(); virtual void vf448(); virtual void vf450();
    virtual void* Get3D(bool firstPerson) const;

    uint8_t pad08[0x2F8];
    AIProcess* currentProcess;

    // src: PC_PDB_2019 0x140dffc20
    bool GetWeaponMovement(BGSEquipIndex aEquipIndex, NiPoint3& arDirection);
};

bool Actor::GetWeaponMovement(BGSEquipIndex aEquipIndex, NiPoint3& arDirection)
{
    arDirection.x = DAT_145c08da0.x;
    arDirection.y = DAT_145c08da0.y;
    arDirection.z = DAT_145c08da0.z;
    if (!Get3D(false) || !currentProcess)
    {
        return false;
    }

    const NiPoint3& lastPos = FUN_140e3c990(currentProcess, aEquipIndex);
    NiPoint3 curPosBuf;
    const NiPoint3* curPos = FUN_140dffad0(this, &curPosBuf, aEquipIndex);
    arDirection = *curPos - lastPos;
    FUN_1400269b0(&arDirection);
    return true;
}
}   // namespace f4m_140dffc20

// @f4 0x140dffd00
namespace f4m_140dffd00 {
void FUN_140e0c880(void*, void*);

void* FUN_140dffd00(void* apArg1, void* apArg2)
{
    FUN_140e0c880(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_140dffd00

// @f4 0x140dffd20
namespace f4m_140dffd20 {
extern "C" void FUN_1402f7b50(void* self, uint32_t a, uint32_t b);
extern "C" void FUN_140e0be50(void* self, void* ptr);

struct Cls_140dffd20 {
    uint8_t unk00[0x130];
    uint32_t flags130;
    uint8_t unk134[0x1cc];
    void* ptr300;
};

extern "C" void* FUN_140dffd20(Cls_140dffd20* self, void* arg)
{
    FUN_1402f7b50(arg, 0, 0);
    void* p = self->ptr300;
    if (p != nullptr && (self->flags130 & 0xE000000U) != 0) {
        void* local = arg;
        FUN_140e0be50(p, &local);
    }
    return arg;
}
}   // namespace f4m_140dffd20

// @f4 0x140dffd80
namespace f4m_140dffd80 {
void FUN_1402f7b50(char*, char*, uint32_t);
extern char* DAT_1459d6f70;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140dffd80(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[145](arg0);
    char* value3 = DAT_1459d6f70;
    char* value4 = *reinterpret_cast<char**>((result2 + 0x5F8));
    char* value5 = value4 != 0 ? value4 : value3;
    FUN_1402f7b50(arg1, value5, 0);
    return arg1;
}
}   // namespace f4m_140dffd80
