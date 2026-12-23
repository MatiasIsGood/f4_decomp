// src/f4staging/f4blk_140d70000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140d77810
namespace f4m_140d77810 {
extern "C" void* FUN_140e72d50(void* self);
extern "C" void FUN_14040c4f0(void* self, void* out);

struct Cls_140d77810 {
    uint8_t unk00[0x300];
    void* unk300;
};

struct Sub_140d77810 {
    uint8_t unk00[0x250];
    uint32_t unk250;
    uint32_t unk254;
    uint32_t unk258;
};

extern "C" void FUN_140d77810(Cls_140d77810* self, void* out)
{
    void* obj = self->unk300;
    if (obj != nullptr) {
        Sub_140d77810* sub = static_cast<Sub_140d77810*>(FUN_140e72d50(obj));
        if (sub != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(sub);
            void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x40])(sub);
            if (r != nullptr) {
                void** selfVtbl = *reinterpret_cast<void***>(self);
                bool b = reinterpret_cast<bool(*)(void*, uint8_t)>(selfVtbl[0xc0])(self, 1);
                if (!b) {
                    *reinterpret_cast<uint32_t*>(out) = sub->unk250;
                    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(out) + 4) = sub->unk254;
                    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(out) + 8) = sub->unk258;
                    return;
                }
            }
        }
    }
    FUN_14040c4f0(self, out);
}
}   // namespace f4m_140d77810

// @f4 0x140d779b0
namespace f4m_140d779b0 {
struct Object_140d779b0 {};
struct Record_140d779b0 {};
struct TaskQueue_140d779b0 {};
struct Locker_140d779b0
{
    uint64_t unk00;                      
};
struct Process_140d779b0 {};
struct BipedAnim_140d779b0;

struct EquipIndex_140d779b0
{
    uint32_t value;                      
};

struct Block_140d779b0
{
    uint8_t unk00[0x2a8];                
    uint32_t flags;                      
};

struct WeaponRef_140d779b0
{
    Block_140d779b0* form;             
};

struct Part_140d779b0
{
    const char* data;                    
};

struct BipedHandle_140d779b0
{
    BipedAnim_140d779b0* biped;          
};

struct RefObjA_140d779b0
{
    virtual void unk00();
    virtual void unk08();

    long refCount;                       
    uint32_t unk0c;                      
    uint8_t unk10[0x20];                 
    uint64_t unk30;                      
};

struct RefObjB_140d779b0
{
    virtual void unk00(uint32_t flags);

    long refCount;                       
};

struct LocalState_140d779b0
{
    void* unk00;                         
    RefObjB_140d779b0* handle;           
    void* unk10;                         
    uint32_t unk18;                      
    RefObjA_140d779b0* result;           
};

struct Node_140d779b0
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
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460();
    virtual void unk468();
    virtual void unk470();
    virtual void unk478();
    virtual void unk480();
    virtual void unk488();
    virtual void unk490();
    virtual void unk498();
    virtual void unk4a0();
    virtual void unk4a8();
    virtual void unk4b0();
    virtual void unk4b8();
    virtual void unk4c0();
    virtual void unk4c8();
    virtual void unk4d0();
    virtual void unk4d8();
    virtual void unk4e0();
    virtual void unk4e8();
    virtual void unk4f0();
    virtual void unk4f8();
    virtual void unk500();
};

struct Slot_140d779b0 : Node_140d779b0
{
    virtual BipedHandle_140d779b0* unk508(uint32_t mode);
    virtual void unk510();
    virtual void unk518();
    virtual void unk520();
    virtual void unk528();
    virtual void unk530();
    virtual void unk538();
    virtual void unk540();
    virtual void unk548();
    virtual void unk550();
    virtual void unk558();
    virtual void unk560();
    virtual void unk568();
    virtual void unk570();
    virtual void unk578();
    virtual void unk580();
    virtual void unk588();
    virtual void unk590();
    virtual void unk598();
    virtual void unk5a0();
    virtual void unk5a8();
    virtual void unk5b0();
    virtual void unk5b8();
    virtual void unk5c0();
    virtual void unk5c8();
    virtual void unk5d0();
    virtual void unk5d8();
    virtual void unk5e0();
    virtual void unk5e8();
    virtual void unk5f0();
    virtual void unk5f8();
    virtual void unk600();
    virtual void unk608();
    virtual void unk610();
    virtual void unk618();
    virtual void unk620();
    virtual void unk628();
    virtual void unk630();
    virtual void unk638();
    virtual void unk640();
    virtual void unk648();
    virtual void unk650();
    virtual void unk658();
    virtual void unk660();
    virtual void unk668();
    virtual void unk670();
    virtual void unk678();
    virtual void unk680();
    virtual void unk688();
    virtual void unk690();
    virtual void unk698();
    virtual void unk6a0();
    virtual void unk6a8();
    virtual void unk6b0();
    virtual void unk6b8();
    virtual void unk6c0();
    virtual void unk6c8();
    virtual void unk6d0();
    virtual void unk6d8();
    virtual void unk6e0();
    virtual void unk6e8();
    virtual void unk6f0();
    virtual void unk6f8();
    virtual void unk700();
    virtual void unk708();
    virtual void unk710();
    virtual void unk718();
    virtual void unk720();
    virtual void unk728();
    virtual void unk730();
    virtual void unk738();
    virtual void unk740();
    virtual void unk748();
    virtual void unk750();
    virtual void unk758();
    virtual void unk760();
    virtual void unk768();
    virtual void unk770(BipedHandle_140d779b0* biped, uint32_t equipIndex);

    uint8_t unk08[0x2f8];                
    Process_140d779b0* pCurrentProcess;  
};

extern void* DAT_145ac64f0;

Object_140d779b0* FUN_140405e50(Slot_140d779b0* actor);
void FUN_1404011c0(Locker_140d779b0* locker);
void FUN_1404011e0(Locker_140d779b0* locker);
int FUN_1401c2dd0(Slot_140d779b0* actor, Block_140d779b0* form, uint32_t equipIndex);
void FUN_1401c03e0(BipedAnim_140d779b0* biped, int object, bool queue);
Record_140d779b0* FUN_140e70ef0(Process_140d779b0* process, Slot_140d779b0* actor, BipedHandle_140d779b0* biped, uint32_t equipIndex);
const Part_140d779b0& FUN_140347fc0(int weaponType);
Record_140d779b0* FUN_141c93980(Object_140d779b0* root, const Part_140d779b0& name, bool recursive, bool includeHidden);
void FUN_1402f7b50(LocalState_140d779b0* state, uint32_t mode, void* tag);
bool FUN_140713bf0(Process_140d779b0* process, uint32_t equipIndex, LocalState_140d779b0* state);
void FUN_140d58bb0(TaskQueue_140d779b0* queue, Record_140d779b0* node);
void FUN_141b98df0(Record_140d779b0* node);

static inline void RemoveChildren_140d779b0(Record_140d779b0* node, bool queue)
{
    if (queue)
        FUN_140d58bb0((*reinterpret_cast<TaskQueue_140d779b0**>(&DAT_145ac64f0)), node);
    else
        FUN_141b98df0(node);
}

static inline void ReleaseRefObjA_140d779b0(RefObjA_140d779b0* object)
{
    if (object)
    {
        long remaining = _InterlockedDecrement(&object->refCount);
        if (remaining == 0)
            object->unk08();
    }
}

static inline void ReleaseRefObjB_140d779b0(RefObjB_140d779b0* object)
{
    if (object)
    {
        long remaining = _InterlockedDecrement(&object->refCount);
        if (remaining == 0)
            object->unk00(1);
    }
}

// src: PC_PDB_2019 0x140d779b0
void FUN_140d779b0(Slot_140d779b0* actor, WeaponRef_140d779b0* weapon, EquipIndex_140d779b0 equipIndex, bool abQueue3DTasks)
{
    bool queue = abQueue3DTasks;

    Object_140d779b0* threeD = FUN_140405e50(actor);
    if (!threeD)
        return;

    BipedHandle_140d779b0* biped = actor->unk508(0);
    Process_140d779b0* process = actor->pCurrentProcess;
    int bipedObject = FUN_1401c2dd0(actor, weapon->form, equipIndex.value);

    if (biped->biped)
    {
        Locker_140d779b0 locker;
        FUN_1404011c0(&locker);
        FUN_1401c03e0(biped->biped, bipedObject, queue);
        FUN_1404011e0(&locker);
    }

    if (!process)
        return;

    if (bipedObject >= 0x20)
    {
        uint32_t formFlags = weapon->form->flags >> 0x13;
        uint8_t flagBit = static_cast<uint8_t>(formFlags);
        if (!(flagBit & 1))
        {
            int boneIndex = bipedObject - 0x20;
            if (bipedObject >= 0x26)
                ++boneIndex;

            Record_140d779b0* weaponBone = FUN_140e70ef0(actor->pCurrentProcess, actor, biped, equipIndex.value);
            if (weaponBone)
            {
                RemoveChildren_140d779b0(weaponBone, queue);
                if (bipedObject == 0x26)
                    actor->unk770(biped, equipIndex.value);
            }

            const Part_140d779b0& boneName = FUN_140347fc0(boneIndex);
            Record_140d779b0* named = FUN_141c93980(threeD, boneName, true, true);
            if (named)
                RemoveChildren_140d779b0(named, queue);
        }
    }

    LocalState_140d779b0 state;
    FUN_1402f7b50(&state, 0, 0);
    (&state.unk10)[0] = reinterpret_cast<void*>(0ull);
    (&state.unk18)[0] = 0xffffffffu;
    (&state.result)[0] = reinterpret_cast<RefObjA_140d779b0*>(0ull);
    if (FUN_140713bf0(process, equipIndex.value, &state))
        state.result->unk30 = 0ull;
    ReleaseRefObjA_140d779b0(state.result);
    ReleaseRefObjB_140d779b0(state.handle);
}
}   // namespace f4m_140d779b0

// @f4 0x140d77bb0
namespace f4m_140d77bb0 {
struct Arg1;

struct Arg1
{
	char pad00[0x44];
	unsigned char u44;
};

extern unsigned __int64 DAT_145aa4388;
unsigned char FUN_140e99520(unsigned __int64);

unsigned char FUN_140d77bb0(void*, Arg1* apArg1)
{
	unsigned char r0 = FUN_140e99520(DAT_145aa4388);
	unsigned __int64 v0 = r0;
	if (!(unsigned char)v0)
	{
	if (apArg1->u44 != 3)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140d77bb0

// @f4 0x140d77bf0
namespace f4m_140d77bf0 {
extern "C" bool FUN_1403b5780(void* self);
extern "C" void* FUN_14040f290(void* self);
extern "C" bool FUN_1404931d0(void* self);

struct Cls_140d77bf0 {
    uint8_t unk00[0xb8];
    void* ptr0b8;
};

extern "C" bool FUN_140d77bf0(Cls_140d77bf0* self)
{
    bool flag = false;
    void* p = self->ptr0b8;
    if (p != nullptr) {
        flag = FUN_1403b5780(p);
    }
    void* q = FUN_14040f290(self);
    if (q != nullptr && !flag) {
        return FUN_1404931d0(q);
    }
    return flag;
}
}   // namespace f4m_140d77bf0
