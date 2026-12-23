// src/f4staging/f4blk_140d80000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140d8e180
namespace f4m_140d8e180 {
// Engine reader/writer lock.
struct ReadWriteLock
{
    uint32_t owningThread;
    volatile long lockCount;
};

void FUN_141b10930(ReadWriteLock* lock) throw();
void FUN_141b10bf0(ReadWriteLock* lock) throw();

// Holds a read lock for the scope.
struct ReadLockGuard
{
    explicit ReadLockGuard(ReadWriteLock* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

    ReadWriteLock* lock;
};

struct FoundItem;
struct ItemSource;
struct GlobalItemRegistry;

// Local item table guarded by its lock.
struct ItemTable
{
    uint8_t header[0x58];
    uint8_t entries[0x20];  // 0x58
    ReadWriteLock lock;     // 0x78
};

// Search request for the global registry.
struct ItemSearch
{
    ItemSource* source;
    FoundItem** result;
};

void FUN_140dd4410(void* entries, FoundItem** result) throw();
GlobalItemRegistry* FUN_1404011f0() throw();
ItemSource* FUN_1401a5f80() throw();
void FUN_140dd6410(GlobalItemRegistry* registry, ItemSearch* search) throw();

// Object with an optional local item table at 0xf8.
struct ItemHolder
{
    uint8_t header[0xf8];
    ItemTable* table;  // 0xf8

    FoundItem* FUN_140d8e180();
};

// Looks the item up in the local table under its read lock, or else in the global registry.
FoundItem* ItemHolder::FUN_140d8e180()
{
    FoundItem* result = 0;
    ItemTable* local = table;
    if (local)
    {
        ReadLockGuard guard(&local->lock);
        FUN_140dd4410(local->entries, &result);
    }
    else
    {
        GlobalItemRegistry* registry = FUN_1404011f0();
        if (registry)
        {
            ItemSearch search = { FUN_1401a5f80(), &result };
            FUN_140dd6410(registry, &search);
        }
    }
    return result;
}
}   // namespace f4m_140d8e180

// @f4 0x140d8e220
namespace f4m_140d8e220 {
struct AIProcess;

bool FUN_140e74980(AIProcess* process);

// Actor: the AI process is at 0x300.
struct Actor
{
    uint8_t pad000[0x300];
    AIProcess* currentProcess;  // 0x300

    bool FUN_140d8e220() const;
};

// Asks the actor's AI process, if it has one.
bool Actor::FUN_140d8e220() const
{
    return currentProcess && FUN_140e74980(currentProcess);
}
}   // namespace f4m_140d8e220

// @f4 0x140d8e250
namespace f4m_140d8e250 {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void FUN_140e74920(Part* part);

// Passes the part on when there is one.
void FUN_140d8e250(Owner* owner)
{
    if (owner->part)
        FUN_140e74920(owner->part);
}
}   // namespace f4m_140d8e250

// @f4 0x140d8e270
namespace f4m_140d8e270 {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void FUN_140e74960(Part* part);

// Passes the part on when there is one.
void FUN_140d8e270(Owner* owner)
{
    if (owner->part)
        FUN_140e74960(owner->part);
}
}   // namespace f4m_140d8e270

// @f4 0x140d8e540
namespace f4m_140d8e540 {
extern "C" void* FUN_1403fdf70(void* self, void* arg);
extern "C" void FUN_140ca70c0(void* out, void* self, uint8_t flag);
extern "C" void FUN_140ca7130(void* self, void* arg, int32_t flag);

struct Cls_140d8e540 {
    uint8_t unk00[0x170];
};

extern "C" float FUN_140d8e540(Cls_140d8e540* self, void* arg2, void* arg3)
{
    if (arg3 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(arg3);
        typedef bool (*Fn)(void*);
        if (reinterpret_cast<Fn>(vtbl[0x170 / 8])(arg3)) {
            void* rbx = FUN_1403fdf70(self, arg3);
            if (rbx != nullptr) {
                uint8_t buf[0x10];
                FUN_140ca70c0(buf, self, 1);
                FUN_140ca7130(buf, rbx, -1);
                return *reinterpret_cast<float*>(buf + 0x10);
            }
        }
    }
    return 0.0f;
}
}   // namespace f4m_140d8e540

// @f4 0x140d8e930
namespace f4m_140d8e930 {
class Actor;
class TESForm;
class TESBoundObject;
class TBO_InstanceData;
class ExtraDataList;
class BGSKeyword;
class BGSObjectInstance;

class TBO_InstanceData
{
public:
    void** vptr;
    volatile long refCount;
    void Release(int b)
    {
        ((void(__cdecl*)(TBO_InstanceData*, int))vptr[0])(this, b);
    }
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

unsigned int HasNonpositiveType25Value(void* data);

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& actor);
}
BGSKeyword* FUN_1401e2a10();

struct MagicTargetSub
{
    virtual void unusedSlot();
    virtual bool HasKeyword(BGSKeyword* keyword, bool b);
};

class TESForm
{
public:
    virtual void unusedSlot();
};

class TESBoundObject : public TESForm
{
public:
    char unused08[0x1a - 8];
    unsigned char formType;
    char unused1b[0x210 - 0x1b];
    MagicTargetSub magicTarget;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char unused00[16];
        void* spNextStack;
        ExtraDataList* spExtra;
        char unused20[4];
        unsigned short usFlags;
    };
};

class BGSObjectInstance
{
public:
    TESForm* form;
    TBO_InstanceData* data;
    BGSObjectInstance(TESForm* form, TBO_InstanceData* data);
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT { ModifyItemWeight = 0x20 };
    static bool HandleEntryPoint(ENTRY_POINT e, Actor* actor, ...);
};

class Actor
{
public:
    // src: PC_PDB_2019 0x140d8e930
    virtual float AdjustItemWeight(TESBoundObject& arObject, const BGSInventoryItem::Stack& arStack,
                                   float afWeight, bool* apShouldModifyWholeStack_OUT);
};

// src: PC_PDB_2019 0x140d8e930
float Actor::AdjustItemWeight(TESBoundObject& arObject, const BGSInventoryItem::Stack& arStack,
                              float afWeight, bool* apShouldModifyWholeStack_OUT)
{
    if (arObject.formType == 0x1d)
    {
        if (arObject.magicTarget.HasKeyword(FUN_1401e2a10(), false))
        {
            if (!PowerArmor::QActorInPowerArmor(*this) || !(arStack.usFlags & 7))
            {
                unsigned char b = (unsigned char)HasNonpositiveType25Value(arStack.spExtra);
                if (!b)
                    goto noModify;
            }
            afWeight = 0.0f;
            if (apShouldModifyWholeStack_OUT)
                *(unsigned char*)apShouldModifyWholeStack_OUT = (unsigned char)HasNonpositiveType25Value(arStack.spExtra);
        }
    noModify:
        if (arStack.usFlags & 7)
        {
            BGSObjectInstance armorInstance(&arObject, arStack.spExtra->GetInstanceData());
            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ModifyItemWeight, this, &armorInstance, &afWeight);
            TBO_InstanceData* owned = armorInstance.data;
            if (owned && _InterlockedDecrement(&owned->refCount) == 0)
                owned->Release(1);
        }
    }
    return afWeight;
}
}   // namespace f4m_140d8e930

// @f4 0x140d8ea40
namespace f4m_140d8ea40 {
// Which hand or slot an item is equipped in.  src: modding community (Buffout 4 PDB)
struct BGSEquipIndex {
    uint32_t index;
};

class TESAmmo;
class BGSAimModel;

// An actor's AI state.  src: modding community (Buffout 4 PDB)
class AIProcess {
public:
    // AIProcess::SetCurrentAmmoCount  // src: modding community (Buffout 4 PDB)
    void FUN_140e70850(BGSEquipIndex equipIndex, uint32_t count);
    // AIProcess::GetCurrentAmmoCount  // src: modding community (Buffout 4 PDB)
    uint32_t FUN_140e70580(BGSEquipIndex equipIndex);
    // AIProcess::GetAimModel  // src: modding community (Buffout 4 PDB)
    BGSAimModel* FUN_140e78370(BGSEquipIndex equipIndex);
    TESAmmo* GetCurrentAmmo(BGSEquipIndex equipIndex) const;
};

// src: modding community (Buffout 4 PDB)
class Actor {
public:
    uint32_t GetCurrentAmmoCount(BGSEquipIndex equipIndex);

    uint8_t pad000[0x300];
    AIProcess* currentProcess;  // src: modding community
};

// The ammo count for one equip slot (0 without AI).  src: modding community (Buffout 4 PDB)
uint32_t Actor::GetCurrentAmmoCount(BGSEquipIndex equipIndex)
{
    if (currentProcess) {
        return currentProcess->FUN_140e70580(equipIndex);
    }
    return 0;
}
}   // namespace f4m_140d8ea40

// @f4 0x140d8ea70
namespace f4m_140d8ea70 {
// The percentage reported when no loaded weapon is equipped there.
extern const float DAT_142c48d60;

// src: PC_PDB_2019
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// src: PC_PDB_2019
class TESObjectWEAP
{
public:
    char m_pad[0x2c8];
    uint16_t usAmmoCapacity;  // +0x2c8 (WeaponData +0x130)
};

// src: RTTI
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData() throw();

    long uiRefCount;  // +0x8
};

// src: PC_PDB_2019
class TESObjectWEAPInstanceData : public TBO_InstanceData
{
public:
    char m_pad[0x120];
    uint16_t usAmmoCapacity;  // +0x130
};

// src: PC_PDB_2019
template <class T>
class BGSObjectInstanceT
{
public:
    ~BGSObjectInstanceT()
    {
        TESObjectWEAPInstanceData* data = spInstanceData;
        if (data && _InterlockedDecrement(&data->uiRefCount) == 0)
            delete data;
    }

    // src: reasoned name. The instance's ammo capacity, else the base weapon's.
    uint16_t GetAmmoCapacity() const
    {
        return spInstanceData ? spInstanceData->usAmmoCapacity : pObject->usAmmoCapacity;
    }

    T* pObject;                                  // +0x0
    TESObjectWEAPInstanceData* spInstanceData;   // +0x8
};

// src: PC_PDB_2019
class AIProcess
{
public:
    unsigned int GetCurrentAmmoCount(BGSEquipIndex aEquipIndex) const throw();
};

// src: PC_PDB_2019
class Actor
{
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const throw();
    float GetAmmoClipPercentage(BGSEquipIndex aEquipIndex) const;

    char m_pad[0x300];
    AIProcess* pCurrentProcess;  // +0x300
};

// src: PC_PDB_2019 0x140d8ea70
float Actor::GetAmmoClipPercentage(BGSEquipIndex aEquipIndex) const
{
    float fPercentage = DAT_142c48d60;
    BGSObjectInstanceT<TESObjectWEAP> weapon = GetCurrentWeapon(aEquipIndex);
    if (weapon.pObject && weapon.GetAmmoCapacity())
    {
        unsigned int uiAmmoCount = pCurrentProcess ? pCurrentProcess->GetCurrentAmmoCount(aEquipIndex) : 0;
        fPercentage = (float)uiAmmoCount / (float)weapon.GetAmmoCapacity();
    }
    return fPercentage;
}
}   // namespace f4m_140d8ea70

// @f4 0x140d8eb40
namespace f4m_140d8eb40 {
// Which hand or slot an item is equipped in.  src: modding community (Buffout 4 PDB)
struct BGSEquipIndex {
    uint32_t index;
};

class TESAmmo;
class BGSAimModel;

// An actor's AI state.  src: modding community (Buffout 4 PDB)
class AIProcess {
public:
    // AIProcess::SetCurrentAmmoCount  // src: modding community (Buffout 4 PDB)
    void FUN_140e70850(BGSEquipIndex equipIndex, uint32_t count);
    // AIProcess::GetCurrentAmmoCount  // src: modding community (Buffout 4 PDB)
    uint32_t FUN_140e70580(BGSEquipIndex equipIndex);
    // AIProcess::GetAimModel  // src: modding community (Buffout 4 PDB)
    BGSAimModel* FUN_140e78370(BGSEquipIndex equipIndex);
    TESAmmo* GetCurrentAmmo(BGSEquipIndex equipIndex) const;
};

// src: modding community (Buffout 4 PDB)
class Actor {
public:
    void SetCurrentAmmoCount(BGSEquipIndex equipIndex, uint32_t count);

    uint8_t pad000[0x300];
    AIProcess* currentProcess;  // src: modding community
};

// Sets the ammo count for one equip slot.  src: modding community (Buffout 4 PDB)
void Actor::SetCurrentAmmoCount(BGSEquipIndex equipIndex, uint32_t count)
{
    if (currentProcess) {
        currentProcess->FUN_140e70850(equipIndex, count);
    }
}
}   // namespace f4m_140d8eb40

// @f4 0x140d8edd0
namespace f4m_140d8edd0 {
// Only the fields this function touches are named; the gaps are named filler fields.
struct ItemState {
    uint64_t field_0000;
    uint64_t field_0008;
    uint64_t field_0010;
    uint64_t field_0018;
    uint64_t field_0020;
    uint64_t field_0028;
    uint64_t field_0030;
    uint64_t field_0038;
    uint64_t field_0040;
    uint64_t field_0048;
    uint64_t field_0050;
    uint64_t field_0058;
    uint64_t field_0060;
    uint64_t field_0068;
    uint64_t field_0070;
    uint64_t field_0078;
    uint64_t field_0080;
    uint64_t field_0088;
    uint64_t field_0090;
    uint64_t field_0098;
    uint64_t field_00a0;
    uint64_t field_00a8;
    uint64_t field_00b0;
    uint64_t field_00b8;
    uint64_t field_00c0;
    uint64_t field_00c8;
    uint64_t field_00d0;
    uint64_t field_00d8;
    uint64_t field_00e0;
    uint64_t field_00e8;
    uint64_t field_00f0;
    uint64_t field_00f8;
    uint64_t field_0100;
    uint64_t field_0108;
    uint64_t field_0110;
    uint64_t field_0118;
    uint64_t field_0120;
    uint64_t field_0128;
    uint64_t field_0130;
    uint64_t field_0138;
    uint64_t field_0140;
    uint64_t field_0148;
    uint64_t field_0150;
    uint64_t field_0158;
    uint64_t field_0160;
    uint64_t field_0168;
    uint64_t field_0170;
    uint64_t field_0178;
    uint64_t field_0180;
    uint64_t field_0188;
    uint64_t field_0190;
    uint64_t field_0198;
    uint64_t field_01a0;
    uint64_t field_01a8;
    uint64_t field_01b0;
    uint64_t field_01b8;
    uint64_t field_01c0;
    uint64_t field_01c8;
    uint64_t field_01d0;
    uint64_t field_01d8;
    uint64_t field_01e0;
    uint64_t field_01e8;
    uint64_t field_01f0;
    uint64_t field_01f8;
    uint64_t field_0200;
    uint64_t field_0208;
    uint64_t field_0210;
    uint64_t field_0218;
    uint64_t field_0220;
    uint64_t field_0228;
    uint64_t field_0230;
    uint64_t field_0238;
    uint64_t field_0240;
    uint64_t field_0248;
    uint64_t field_0250;
    uint64_t field_0258;
    uint64_t field_0260;
    uint64_t field_0268;
    uint64_t field_0270;
    uint64_t field_0278;
    uint64_t field_0280;
    uint64_t field_0288;
    uint64_t field_0290;
    uint64_t field_0298;
    uint64_t field_02a0;
    uint64_t field_02a8;
    uint64_t field_02b0;
    uint64_t field_02b8;
    uint64_t field_02c0;
    uint64_t field_02c8;
    uint64_t field_02d0;
    uint64_t field_02d8;
    uint64_t field_02e0;
    uint64_t field_02e8;
    uint64_t field_02f0;
    uint64_t field_02f8;
    uint64_t field_0300;
    uint64_t field_0308;
    uint64_t field_0310;
    uint64_t field_0318;
    uint64_t field_0320;
    uint64_t field_0328;
    uint64_t field_0330;
    uint64_t field_0338;
    uint64_t field_0340;
    uint64_t field_0348;
    uint64_t field_0350;
    uint64_t field_0358;
    uint64_t field_0360;
    uint64_t field_0368;
    uint64_t field_0370;
    uint64_t field_0378;
    uint64_t field_0380;
    uint64_t field_0388;
    uint64_t field_0390;
    uint64_t field_0398;
    uint64_t field_03a0;
    uint64_t field_03a8;
    uint64_t field_03b0;
    uint64_t field_03b8;
    uint64_t field_03c0;
    uint64_t field_03c8;
    uint64_t field_03d0;
    uint64_t field_03d8;
    uint64_t field_03e0;
    uint64_t field_03e8;
    uint64_t field_03f0;
    uint64_t field_03f8;
    uint64_t field_0400;
    uint64_t field_0408;
    uint64_t field_0410;
    uint64_t field_0418;
    uint64_t field_0420;
    uint64_t field_0428;
    uint64_t field_0430;
    uint64_t field_0438;
    uint64_t field_0440;
    uint64_t field_0448;
    uint64_t field_0450;
    uint64_t field_0458;
    uint64_t field_0460;
    uint64_t field_0468;
    uint64_t field_0470;
    uint32_t field_0478;
    float field_047c;
    float field_0480;
};

struct ItemModel {
    uint64_t field_0000;
    uint64_t field_0008;
    uint64_t field_0010;
    uint64_t field_0018;
    uint64_t field_0020;
    uint64_t field_0028;
    uint64_t field_0030;
    uint64_t field_0038;
    uint64_t field_0040;
    uint64_t field_0048;
    uint64_t field_0050;
    uint64_t field_0058;
    uint64_t field_0060;
    uint64_t field_0068;
    uint64_t field_0070;
    uint64_t field_0078;
    uint64_t field_0080;
    uint64_t field_0088;
    uint64_t field_0090;
    uint64_t field_0098;
    uint64_t field_00a0;
    void* field_00a8;
};

ItemModel* FUN_14006b1f0(ItemState* object);
void* FUN_140e25d20(void* target, void* value);

void* FUN_140d8edd0(ItemState* object)
{
    object->field_047c = -1.0f;
    object->field_0480 = -1.0f;
    ItemModel* model = FUN_14006b1f0(object);
    return FUN_140e25d20(&object->field_0338, model->field_00a8);
}
}   // namespace f4m_140d8edd0
