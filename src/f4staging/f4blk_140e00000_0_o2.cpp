// src/f4staging/f4blk_140e00000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "AIProcess.h"
#include "ActorState.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "MagicTarget.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"

// @f4 0x140e00030
namespace f4m_140e00030 {
uint64_t FUN_140e0b430(uint64_t, uint8_t, uint64_t);

extern uint32_t DAT_1436e000c;

uint64_t FUN_140e00030(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    uint64_t outputValue2;
    const uint32_t value1 = DAT_1436e000c;
    *reinterpret_cast<uint32_t*>(arg2) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x300);
    if (value3 == 0) {
        return arg2;
    }
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x130);
    if ((value4 & 0xe000000) == 0) {
        return arg2;
    }
    outputValue1 = arg2;
    outputValue2 = reinterpret_cast<uintptr_t>(&outputValue1);
    FUN_140e0b430(value3, 0x2b, reinterpret_cast<uintptr_t>(&outputValue2));
    return arg2;
}
}   // namespace f4m_140e00030

// @f4 0x140e00090
namespace f4m_140e00090 {
// A 4-byte object handle; it starts as the global "no object" handle.
struct ObjectHandle {
	uint32_t handle;
	ObjectHandle();
};

extern uint32_t DAT_1436e000c;
inline ObjectHandle::ObjectHandle() : handle(DAT_1436e000c) {}

BSSpinLock* FUN_140e7ace0(void* manager);
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void* FUN_140e7ad00(void* manager);

// What the search fills in: the result handle and the key it looks for.
struct HandleSearch {
	ObjectHandle* result;
	uint32_t* key;
};

struct HandleSearchRef {
	HandleSearch* search;
};

struct SearchVisitor {
	char* mode;
	HandleSearchRef* search;
};

void FUN_140e0a590(void* list, SearchVisitor* visitor);

struct Owner {
	char pad[0x300];
	void* manager;

	ObjectHandle FUN_140e00090(uint32_t key);
};

// Looks up the handle for key in the owner's manager, under the manager's lock.
ObjectHandle Owner::FUN_140e00090(uint32_t key)
{
	ObjectHandle result;
	void* owned = manager;
	if (owned) {
		HandleSearch search = { &result, &key };
		HandleSearchRef ref = { &search };
		char mode = 0x2b;
		BSSpinLock* lock = FUN_140e7ace0(owned);
		if (lock) {
			FUN_1400244d0(lock, 0);
		}
		void* list = FUN_140e7ad00(owned);
		if (list) {
			SearchVisitor visitor = { &mode, &ref };
			FUN_140e0a590(list, &visitor);
		}
		if (lock) {
			lock->Unlock();
		}
	}
	return result;
}
}   // namespace f4m_140e00090

// @f4 0x140e00170
namespace f4m_140e00170 {
extern "C" uint64_t FUN_1403fe4f0();
extern "C" void FUN_140e0bc30(void* self, void* desc);

struct Desc_140e00170 {
    uint64_t unk00;
    uint64_t unk08;
    float unk10;
    uint32_t unk14;
};

extern "C" float FUN_140e00170(void* self)
{
    Desc_140e00170 desc;
    desc.unk00 = 0;
    uint64_t result = FUN_1403fe4f0();
    desc.unk08 = result;
    desc.unk10 = 0.0f;
    desc.unk14 = 1;
    FUN_140e0bc30(self, &desc);
    return desc.unk10;
}
}   // namespace f4m_140e00170

// @f4 0x140e001c0
namespace f4m_140e001c0 {
extern "C" void* FUN_140e0c7a0(void* self, void* out, uint32_t arg);

struct RefCounted_140e001c0 {
    void* vtable;
    volatile long refCount;
};

extern "C" void* FUN_140e001c0(void* self, uint32_t arg)
{
    uint8_t out[16];
    void* ret = FUN_140e0c7a0(self, out, arg);
    void* result = *reinterpret_cast<void**>(ret);
    RefCounted_140e001c0* obj = *reinterpret_cast<RefCounted_140e001c0**>(out + 8);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            typedef void (__fastcall *Fn)(RefCounted_140e001c0*, int);
            reinterpret_cast<Fn>(vtbl[0])(obj, 1);
        }
    }
    return result;
}
}   // namespace f4m_140e001c0

// @f4 0x140e00200
namespace f4m_140e00200 {
extern "C" void FUN_1402f7b50(void* self, uint64_t a, uint64_t b);
extern "C" void FUN_1402f7c20(void* self, void* other);
extern "C" void* FUN_1401c15b0(void* self);

struct Cls_140e00200 {
    uint8_t unk00[8];
};

struct RefCounted_140e00200 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Pair_140e00200 {
    uint64_t first;
    uint64_t second;
};

extern "C" void* FUN_140e00200(Cls_140e00200* self, void* dst)
{
    FUN_1402f7b50(dst, 0, 0);
    void** vtbl = *reinterpret_cast<void***>(self);
    void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0xa2])(self);
    void* ptr = *reinterpret_cast<void**>(r);
    if (ptr != nullptr) {
        void* obj = FUN_1401c15b0(ptr);
        if (obj != nullptr) {
            Pair_140e00200* p = reinterpret_cast<Pair_140e00200*>(obj);
            Pair_140e00200 tmp;
            FUN_1402f7b50(&tmp, p->first, p->second);
            FUN_1402f7c20(dst, &tmp);
            RefCounted_140e00200* rc = reinterpret_cast<RefCounted_140e00200*>(tmp.second);
            if (rc != nullptr) {
                if (_InterlockedDecrement(&rc->refCount) == 0) {
                    void** vtbl2 = *reinterpret_cast<void***>(rc);
                    reinterpret_cast<void(*)(void*, int)>(vtbl2[0])(rc, 1);
                }
            }
        }
    }
    return dst;
}
}   // namespace f4m_140e00200

// @f4 0x140e00290
namespace f4m_140e00290 {
struct FUN_140e00290_Process;
void* FUN_140e47320(FUN_140e00290_Process* process);

extern uint8_t DAT_145a01740[]; // the default

// Reasoned: FUN_140e47320 of the actor's process (0x300), or the default without one.
struct FUN_140e00290_Actor
{
    void* FUN_140e00290() const;

    uint8_t           unk000[0x300];
    FUN_140e00290_Process* process; // 0x300
};

void* FUN_140e00290_Actor::FUN_140e00290() const
{
    if (process)
        return FUN_140e47320(process);
    return DAT_145a01740;
}
}   // namespace f4m_140e00290

// @f4 0x140e002b0
namespace f4m_140e002b0 {
struct Owner_140e002b0
{
    uint64_t unk000[96];
    void* registry;
};

void* FUN_140e38f40(void* registry, void* unused);
void* FUN_1414a5bd0(void* unused);

uint64_t* FUN_140e002b0(Owner_140e002b0* owner, uint64_t* result)
{
    uint64_t localValue;
    uint64_t spacer;
    uint64_t* found;

    if (owner->registry != 0)
    {
        found = (uint64_t*)FUN_140e38f40(owner->registry, &localValue);
    }
    else
    {
        found = (uint64_t*)FUN_1414a5bd0(&spacer);
    }

    *result = *found;
    return result;
}
}   // namespace f4m_140e002b0

// @f4 0x140e00300
namespace f4m_140e00300 {
extern "C" void FUN_140e7a7b0(void* self, void* arg1, void* arg2);

struct Target_140e00300 {
    uint8_t unk00[0x300];
    void* unk300;
};

struct Arg_140e00300 {
    uint8_t unk00[0x18];
    uint32_t unk18;
};

extern "C" bool FUN_140e00300(Target_140e00300* self, Arg_140e00300* arg)
{
    void* p = self->unk300;
    if (p != nullptr) {
        FUN_140e7a7b0(p, self, arg);
    }
    return arg->unk18 > 0;
}
}   // namespace f4m_140e00300

// @f4 0x140e00340
namespace f4m_140e00340 {
struct ActorProcess;
struct ActorBase;
struct InventoryFilter;

struct EquipmentSelection
{
    void* entry;
    EquipmentSelection();
};

struct Actor
{
    typedef ActorBase* (*GetBase)(Actor*);
    static const size_t GetBaseSlot = 0x488 / sizeof(GetBase);
    static const size_t ProcessOffset = 0x300;
    const GetBase* vtable;

    ActorProcess* GetProcess()
    {
        char* storage = reinterpret_cast<char*>(this);
        return *reinterpret_cast<ActorProcess**>(storage + ProcessOffset);
    }

    bool FUN_140e00340(InventoryFilter* filter);
};

struct ActorProcess
{
    EquipmentSelection FUN_140e38f40();
};
EquipmentSelection FUN_1414a5bd0();
uint32_t FUN_140d74630(Actor* actor);
bool FUN_140199fd0(ActorBase* base, uint32_t mode,
                   const EquipmentSelection* selection, InventoryFilter* filter);

bool Actor::FUN_140e00340(InventoryFilter* filter)
{
    ActorProcess* process = GetProcess();
    EquipmentSelection selection = process ? process->FUN_140e38f40() : FUN_1414a5bd0();
    uint32_t mode = FUN_140d74630(this);
    ActorBase* base = vtable[GetBaseSlot](this);
    return FUN_140199fd0(base, mode, &selection, filter);
}
}   // namespace f4m_140e00340

// @f4 0x140e004d0
namespace f4m_140e004d0 {
// FUN_140e004d0: passes the call on to the object held at +0x300.
// src: reasoned (name unknown)
struct Inner_140e004d0 {
    uint64_t unk00;  // 00

    void FUN_140e76820();
};

struct Object_140e004d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    Inner_140e004d0* inner;  // 300

    void FUN_140e004d0();
};

void Object_140e004d0::FUN_140e004d0()
{
    inner->FUN_140e76820();
}
}   // namespace f4m_140e004d0

// @f4 0x140e004f0
namespace f4m_140e004f0 {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void FUN_140e76840(Part* part);

// Passes the part on when there is one.
void FUN_140e004f0(Owner* owner)
{
    if (owner->part)
        FUN_140e76840(owner->part);
}
}   // namespace f4m_140e004f0

// @f4 0x140e006c0
namespace f4m_140e006c0 {
extern void* DAT_145ac64f0;
void FUN_140d58e50(void*, void*, void*);

void FUN_140e006c0(void* apArg1, void* apArg2)
{
    FUN_140d58e50(DAT_145ac64f0, apArg1, apArg2);
}
}   // namespace f4m_140e006c0

// @f4 0x140e006e0
namespace f4m_140e006e0 {
struct Part;
int FUN_140e78890(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    int FUN_140e006e0();
};

// Hands the part on when there is one.
int Owner::FUN_140e006e0()
{
    if (part)
        return FUN_140e78890(part);
    return 0;
}
}   // namespace f4m_140e006e0

// @f4 0x140e00700
namespace f4m_140e00700 {
// Runs FUN_140e788b0 with the argument on the object's part at +0x300 (when present) inside the thread's memory context 0x71,
// restoring the previous context afterwards. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope140e00700
{
    MemoryContextScope140e00700(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope140e00700() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Part140e00700;
void FUN_140e788b0(Part140e00700* part, void* argument) throw();

struct Owner140e00700
{
    void Update(void* argument);

    char unk000[0x300];
    Part140e00700* part;   // 300
};

void Owner140e00700::Update(void* argument)
{
    MemoryContextScope140e00700 scope(0x71);
    if (part)
        FUN_140e788b0(part, argument);
}
}   // namespace f4m_140e00700

// @f4 0x140e00760
namespace f4m_140e00760 {
// Runs FUN_140e78970 on the object's part at +0x300 (when present) inside the thread's memory context 0x71,
// restoring the previous context afterwards. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope140e00760
{
    MemoryContextScope140e00760(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope140e00760() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Part140e00760;
void FUN_140e78970(Part140e00760* part) throw();

struct Owner140e00760
{
    void Update();

    char unk000[0x300];
    Part140e00760* part;   // 300
};

void Owner140e00760::Update()
{
    MemoryContextScope140e00760 scope(0x71);
    if (part)
        FUN_140e78970(part);
}
}   // namespace f4m_140e00760

// @f4 0x140e007c0
namespace f4m_140e007c0 {
void FUN_1402f7b50(void*, int, int);

struct AIProcess;
struct EquippedWeapon;

bool FUN_140713bf0(AIProcess* apProcess, int aEquipIndex, EquippedWeapon& aWeapon) throw();

struct InstanceData
{
    virtual void vf0(int) throw();
    long refs;
};

struct WeaponData
{
    virtual void vf0() throw();
    virtual void vf1() throw();
    long refs;
    uint8_t padc[0x2c];
    int attackState;
};

struct EquippedWeapon
{
    void* form;
    InstanceData* instanceData;
    unsigned __int64 unk10;
    unsigned int unk18;
    WeaponData* weapon;
};

struct BGSEquipIndex
{
    int index;
};

struct Actor
{
    uint8_t pad0[0x130];
    unsigned int stateFlags;
    uint8_t pad134[0x1cc];
    AIProcess* pCurrentProcess;

    int FUN_140e007c0(BGSEquipIndex aEquipIndex) const;
};

int Actor::FUN_140e007c0(BGSEquipIndex aEquipIndex) const
{
    EquippedWeapon weapon;
    FUN_1402f7b50(&weapon, 0, 0);
    AIProcess* process = pCurrentProcess;
    weapon.unk10 = 0;
    weapon.unk18 = 0xffffffff;
    weapon.weapon = 0;
    int state;
    if (process != 0 && FUN_140713bf0(process, aEquipIndex.index, weapon))
    {
        WeaponData* w = weapon.weapon;
        state = w->attackState;
    }
    else
    {
        state = (int)((stateFlags >> 25) & 7);
    }
    WeaponData* w = weapon.weapon;
    if (w != 0)
    {
        long n = _InterlockedDecrement(&w->refs);
        if (n == 0)
        {
            w->vf1();
        }
    }
    InstanceData* inst = weapon.instanceData;
    if (inst != 0)
    {
        long m = _InterlockedDecrement(&inst->refs);
        if (m == 0)
        {
            inst->vf0(1);
        }
    }
    return state;
}
}   // namespace f4m_140e007c0

// @f4 0x140e00870
namespace f4m_140e00870 {
namespace
{
struct BGSEquipIndex
{
    uint32_t m_index;
    ~BGSEquipIndex() {}
};

struct ActorStandIn
{
    uint8_t unk00[0x130];
    uint32_t flags;
    uint8_t unk134[0x1cc];
    void* aiProcess;
};

struct InstanceData
{
    virtual void Release(int flags) = 0;
    long refCount;
};

struct WeaponData
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    long refCount;
    uint8_t unk0c[0x2c];
    uint32_t attackState;
};

struct EquippedWeapon
{
    void* form;
    InstanceData* instanceData;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    WeaponData* weaponData;
};
}

void FUN_1402f7b50(EquippedWeapon* instance, void* form, InstanceData* data);
bool FUN_140713bf0(void* aiProcess, BGSEquipIndex equipIndex, EquippedWeapon* weapon);
void FUN_140e6f5d0(WeaponData* data);
uint32_t* FUN_140e00090(ActorStandIn* actor, uint32_t* out, uint32_t state);

static inline void ReleaseInstanceData(InstanceData* data)
{
    if (data)
    {
        uint32_t newCount = (uint32_t)_InterlockedDecrement(&data->refCount);
        if (newCount == 0)
            data->Release(1);
    }
}

static inline void ReleaseWeaponData(WeaponData* data)
{
    if (data)
    {
        uint32_t newCount = (uint32_t)_InterlockedDecrement(&data->refCount);
        if (newCount == 0)
            data->Unk08();
    }
}

// src: PC_PDB_2019 0x140e00870
void FUN_140e00870(ActorStandIn* actor, BGSEquipIndex equipIndex, uint32_t state)
{
    uint32_t previousState = (actor->flags >> 25) & 7u;

    EquippedWeapon weapon;
    FUN_1402f7b50(&weapon, 0, 0);
    weapon.unk10 = 0;
    weapon.unk18 = 0xffffffffu;
    weapon.weaponData = 0;

    if (actor->aiProcess && FUN_140713bf0(actor->aiProcess, equipIndex, &weapon))
    {
        previousState = weapon.weaponData->attackState;
        weapon.weaponData->attackState = state;
        if (previousState == 0x10u && (uint32_t)(state - 0xfu) > 1u)
            FUN_140e6f5d0(weapon.weaponData);
    }

    WeaponData* previousWeaponData = 0;

    if ((uint32_t)(state - 1u) <= 5u)
    {
        EquippedWeapon other;
        FUN_1402f7b50(&other, 0, 0);
        other.unk10 = 0;
        other.unk18 = 0xffffffffu;
        other.weaponData = 0;

        if (weapon.form != 0)
        {
            int32_t currentState = (int32_t)((actor->flags >> 25) & 7u);
            if (currentState > 0 && previousState != currentState)
            {
                void* aiProcess = actor->aiProcess;
                uint32_t outIndex;
                uint32_t* indexPointer = FUN_140e00090(actor, &outIndex, currentState);
                BGSEquipIndex indexValue;
                indexValue.m_index = *indexPointer;
                if (FUN_140713bf0(aiProcess, indexValue, &other))
                    other.weaponData->attackState = 0;
                previousWeaponData = other.weaponData;
            }
        }

        actor->flags &= ~(7u << 25);
        actor->flags |= (state & 7u) << 25;

        ReleaseWeaponData(previousWeaponData);
        ReleaseInstanceData(other.instanceData);
    }
    else if ((uint32_t)(previousState - 1u) <= 5u)
    {
        actor->flags &= ~(7u << 25);
    }

    ReleaseWeaponData(weapon.weaponData);
    ReleaseInstanceData(weapon.instanceData);
}
}   // namespace f4m_140e00870

// @f4 0x140e00a20
namespace f4m_140e00a20 {
class BGSKeyword;
class BGSLocation;
class TESForm;
struct ActorCPMEvent;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class MovementMessageUpdateRequestImmediate;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}

// src: PC_PDB_2019 0x140e00a20
class BGSEquipIndex {
public:
    unsigned int uiIndex;
};

// src: PC_PDB_2019 0x140e007c0
enum ATTACK_STATE_ENUM {
    ATTACK_STATE_NONE = 0
};

// src: PC_PDB_2019 0x1402f7b50
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

// src: PC_PDB_2019 0x1402f7b50
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(reinterpret_cast<long*>(&pData->uiRefCount)) == 0) {
            delete pData;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

namespace BSContainer {
    // src: PC_PDB_2019 0x140e0ba90
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

extern "C" BSContainer::ForEachResult FUN_140e0ba90(
    const AIProcess* apProcess, unsigned char acFormType, const void* apVisitor);

template <class Func>
inline BSContainer::ForEachResult ForEachEquippedWeapon(
    const AIProcess* apProcess, const Func& aFunc)
{
    auto wrapper = [&aFunc](const BGSObjectInstance& aItem, ATTACK_STATE_ENUM aState) -> BSContainer::ForEachResult {
        return aFunc(aItem, aState);
    };
    return FUN_140e0ba90(apProcess, 0x2b, &wrapper);
}

// src: PC_PDB_2019 0x140e00a20
class Actor
    : public TESObjectREFR
    , public MagicTarget
    , public ActorState
    , public BSTEventSink<BSMovementDataChangedEvent>
    , public BSTEventSink<BSTransformDeltaEvent>
    , public BSTEventSink<BSSubGraphActivationUpdate>
    , public BSTEventSink<bhkCharacterMoveFinishEvent>
    , public BSTEventSink<bhkNonSupportContactEvent>
    , public BSTEventSink<bhkCharacterStateChangeEvent>
    , public IPostAnimationChannelUpdateFunctor
    , public BSTEventSource<MovementMessageUpdateRequestImmediate>
    , public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>
    , public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>
    , public BSTEventSource<ActorCPMEvent> {
public:
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aEquipIndex) const;
    bool IsAttacking(BGSEquipIndex aEquipIndex) const;

    template <class Func>
    BSContainer::ForEachResult ForEachActiveAttack(const Func& aFunc) const
    {
        bool bHasMeleeAttack = false;
        auto check = [&bHasMeleeAttack, &aFunc](const BGSObjectInstance& aItem, ATTACK_STATE_ENUM aState) -> BSContainer::ForEachResult {
            bHasMeleeAttack = true;
            return aFunc(aItem, aState);
        };
        BSContainer::ForEachResult result = ForEachEquippedWeapon(pCurrentProcess, check);
        if (result == BSContainer::kContinue && !bHasMeleeAttack && nMeleeAttackState != 0) {
            BGSObjectInstance unarmed(nullptr, nullptr);
            result = aFunc(unarmed, static_cast<ATTACK_STATE_ENUM>(nMeleeAttackState));
        }
        return result;
    }

    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140e00a20
bool Actor::IsAttacking(BGSEquipIndex aEquipIndex) const
{
    bool bResult = false;
    if (aEquipIndex.uiIndex != static_cast<unsigned int>(-1)) {
        bResult = GetAttackState(aEquipIndex) != ATTACK_STATE_NONE;
    } else {
        bResult = ForEachActiveAttack([](const BGSObjectInstance&, ATTACK_STATE_ENUM) -> BSContainer::ForEachResult {
            return BSContainer::kStop;
        }) == BSContainer::kStop;
    }
    return bResult;
}
}   // namespace f4m_140e00a20

// @f4 0x140e00ae0
namespace f4m_140e00ae0 {
class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

enum ATTACK_STATE_ENUM : uint32_t
{
    kDraw = 1,
    kHit = 3,
    kBash = 6,
    kFirstGunAttack = 8,
    kLastGunAttack = 12,
    kRangedAttackEnter = 15,
    kRangedAttackLoop = 16
};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

struct MidAttackPredicate
{
    bool operator()(ATTACK_STATE_ENUM state) const
    {
        bool midAttack = false;
        if (state >= kDraw && state <= kHit)
            midAttack = true;
        else if (state == kBash)
            midAttack = true;
        else if (state >= kFirstGunAttack && state <= kLastGunAttack)
            midAttack = true;
        else if (state >= kRangedAttackEnter && state <= kRangedAttackLoop)
            midAttack = true;
        return midAttack;
    }
};

class Actor
{
public:
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex slot) const;
    bool IsMidAttack(BGSEquipIndex slot) const;
};

// Visits equipped attacks, falling back to the unarmed state when necessary.
extern "C" BSContainer::ForEachResult FUN_140e0aef0(const Actor*, const MidAttackPredicate&);

// src: PC_PDB_2019 0x140e00ae0
bool Actor::IsMidAttack(BGSEquipIndex slot) const
{
    if (slot.uiIndex != 0xffffffffu)
        return MidAttackPredicate()(GetAttackState(slot));
    return FUN_140e0aef0(this, MidAttackPredicate()) == BSContainer::kStop;
}
}   // namespace f4m_140e00ae0

// @f4 0x140e00b50
namespace f4m_140e00b50 {
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

enum ATTACK_STATE_ENUM : uint32_t { kBash = 6, kRangedAttackEnter = 15 };
namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

struct StartingAttackPredicate
{
    bool operator()(ATTACK_STATE_ENUM state) const
    {
        bool starting = false;
        if (state >= 1 && state <= 2)
            starting = true;
        else if (state == kBash)
            starting = true;
        else if (state >= 8 && state <= 11)
            starting = true;
        else if (state == kRangedAttackEnter)
            starting = true;
        return starting;
    }
};

class Actor
{
public:
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex slot) const;
    bool IsStartingAttack(BGSEquipIndex slot) const;
};

// Tests equipped weapon states and, when necessary, the actor's unarmed state.
extern "C" BSContainer::ForEachResult FUN_140e0ab30(const Actor*, const StartingAttackPredicate&);

// src: PC_PDB_2019 0x140e00b50
bool Actor::IsStartingAttack(BGSEquipIndex slot) const
{
    if (slot.uiIndex != 0xffffffffu)
        return StartingAttackPredicate()(GetAttackState(slot));
    return FUN_140e0ab30(this, StartingAttackPredicate()) == BSContainer::kStop;
}
}   // namespace f4m_140e00b50

// @f4 0x140e00bc0
namespace f4m_140e00bc0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x130];
    int m130; // +0x130
    uint8_t pad134[0x1cc];
    void* m300; // +0x300
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x28];
    unsigned int m28; // +0x28
};

extern unsigned char DAT_145a01740[];
Object2* FUN_140e47320(void*);

bool FUN_140e00bc0(Object* apArg1)
{
    if ((apArg1->m130 & 0xe000000) != 0)
    {
        Object2* value2;
        if (apArg1->m300 != 0)
        {
            auto t1 = apArg1->m300;
            Object2* result = (Object2*)FUN_140e47320(t1);
            value2 = result;
        }
        else
        {
            value2 = (Object2*)DAT_145a01740;
        }
        if (value2->m0 != 0)
        {
            if ((((uint8_t)(value2->m0->m28 >> 2) & 1)) != 0)
            {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140e00bc0

// @f4 0x140e00c10
namespace f4m_140e00c10 {
bool FUN_140e00c10(const void* self)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x130) & 0xe000000u) != 0;
}
}   // namespace f4m_140e00c10

// @f4 0x140e00c30
namespace f4m_140e00c30 {
// addr: 0x140e00c30
// src: reasoned name

struct S140e00c30 {
    char pad[0x130];
    volatile uint32_t flags;
};

bool FUN_140e00c30(S140e00c30* self)
{
    uint32_t v = (self->flags >> 25) & 7;
    return (v - 1) <= 1;
}
}   // namespace f4m_140e00c30

// @f4 0x140e00c50
namespace f4m_140e00c50 {
struct Object {
    uint8_t pad0[0x130];
    uint32_t flags;
};

static inline bool CheckVal(uint32_t v)
{
    return (v - 1) <= 2;
}

bool FUN_140e00c50(const Object* obj)
{
    uint32_t v = (obj->flags >> 25) & 7;
    return v == 1 || v == 2 || v == 3;
}
}   // namespace f4m_140e00c50

// @f4 0x140e00c70
namespace f4m_140e00c70 {
class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

enum ATTACK_STATE_ENUM : uint32_t
{
    kFirstRangedAttack = 8,
    kLastRangedAttack = 17
};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

struct RangedAttackPredicate
{
    bool operator()(ATTACK_STATE_ENUM state) const
    {
        return state >= kFirstRangedAttack && state <= kLastRangedAttack;
    }
};

class Actor
{
public:
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex slot) const;
    bool IsRangedAttacking(BGSEquipIndex slot) const;
};

// Visits equipped attacks, falling back to the unarmed state when necessary.
extern "C" BSContainer::ForEachResult FUN_140e0add0(const Actor*, const RangedAttackPredicate&);

// src: PC_PDB_2019 0x140e00c70
bool Actor::IsRangedAttacking(BGSEquipIndex slot) const
{
    if (slot.uiIndex != 0xffffffffu)
        return RangedAttackPredicate()(GetAttackState(slot));
    return FUN_140e0add0(this, RangedAttackPredicate()) == BSContainer::kStop;
}
}   // namespace f4m_140e00c70

// @f4 0x140e00cb0
namespace f4m_140e00cb0 {
// Actor::IsMidRangedAttack  // src: PDB 1.10.155 0x140e00cb0

enum ATTACK_STATE_ENUM
{
    kAttackStateNone = 0,
    kAttackState8 = 8,
    kAttackState9 = 9,
    kAttackState10 = 10,
    kAttackState11 = 11,
    kAttackState12 = 12,
    kAttackState15 = 15,
    kAttackState16 = 16
};

class BGSEquipIndex
{
public:
    uint32_t index;
};

struct AttackStatePredicate
{
    bool found;
};

class Actor
{
public:
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex equipIndex) const;
    bool IsMidRangedAttack(BGSEquipIndex equipIndex) const;
};

extern int FUN_140e0b050(const Actor* actor, const void* functor);

bool Actor::IsMidRangedAttack(BGSEquipIndex equipIndex) const
{
    if (equipIndex.index != 0xFFFFFFFF) {
        ATTACK_STATE_ENUM state = GetAttackState(equipIndex);
        bool midRanged = false;
        if (state >= kAttackState8 && state <= kAttackState12) {
            midRanged = true;
        } else if (state == kAttackState15 || state == kAttackState16) {
            midRanged = true;
        }
        return midRanged;
    }

    AttackStatePredicate predicate = {};
    return !FUN_140e0b050(this, &predicate);
}
}   // namespace f4m_140e00cb0

// @f4 0x140e00d10
namespace f4m_140e00d10 {
extern "C" {
    bool FUN_140e00d10(void* param_rcx);
}

extern "C" bool FUN_140e00d10(void* param_rcx) {
    struct UnkStruct {
        uint8_t unk00[0x130];
        uint32_t field_130;
    };

    UnkStruct* self = (UnkStruct*)param_rcx;
    uint32_t val = self->field_130;
    bool result = ((val & 0x0e000000) == 0x0c000000);

    return result;
}
}   // namespace f4m_140e00d10

// @f4 0x140e00d30
namespace f4m_140e00d30 {
extern "C" int DAT_1436e000c;
extern "C" bool FUN_140e00a20(void* self, int value);

struct Cls_140e00d30 {
    uint8_t unk00[0x134];
    uint32_t flags;
};

extern "C" bool FUN_140e00d30(Cls_140e00d30* self)
{
    uint32_t v = (self->flags >> 0xb) & 7;
    if (v - 2 <= 3) {
        if (FUN_140e00a20(self, DAT_1436e000c)) {
            uint32_t w = (self->flags >> 0xe) & 0xf;
            if ((w - 6) & 0xfffffffd) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140e00d30

// @f4 0x140e00d90
namespace f4m_140e00d90 {
// src: PC_PDB_2019 0x140e00d90

enum ATTACK_STATE_ENUM {
    kAttackState_None = 0,
    kAttackState_Draw = 1,
    kAttackState_Swing = 2,
    kAttackState_Hit = 3,
    kAttackState_NextAttack = 4,
    kAttackState_FollowThrough = 5,
    kAttackState_Bash = 6,
    kAttackState_BowDraw = 8,
    kAttackState_BowAttached = 9,
    kAttackState_BowDrawn = 10,
    kAttackState_BowReleasing = 11,
    kAttackState_BowReleased = 12,
    kAttackState_Fire = 15
};

class BGSEquipIndex {
public:
    unsigned int index;
};

extern "C" BGSEquipIndex DAT_1436e000c;

class MagicItem;
class Actor;

extern "C" int FUN_140e0ab30(const Actor* actor, void* lambda);

class IAnimationGraphManagerHolder {
public:
    virtual void vfn0() {}
    virtual void vfn1() {}
    virtual void vfn2() {}
    virtual void vfn3() {}
    virtual void vfn4() {}
    virtual void vfn5() {}
    virtual void vfn6() {}
    virtual void vfn7() {}
    virtual void vfn8() {}
    virtual void vfn9() {}
    virtual void vfn10() {}
    virtual void vfn11() {}
    virtual void vfn12() {}
    virtual void vfn13() {}
    virtual void vfn14() {}
    virtual void vfn15() {}
    virtual void vfn16() {}
    virtual bool GetGraphVariableImpl(unsigned int index, bool& val) const = 0;

    bool GetGraphVariable(unsigned int index, bool& val) const {
        return GetGraphVariableImpl(index, val);
    }
};

class TESObjectREFRBase {
public:
    virtual ~TESObjectREFRBase() {}
    char pad08[0x40];
};

class TESObjectREFR : public TESObjectREFRBase, public IAnimationGraphManagerHolder {
public:
    char pad50[296 - 0x50];
};

class ActorState {
public:
    virtual ~ActorState() {}
    unsigned int flags0;
    unsigned int weaponState : 3;
    unsigned int padBits3 : 6;
    unsigned int bit9 : 1;
    unsigned int padBits10 : 4;
    unsigned int sitSleepState : 4;
    unsigned int padBits18 : 14;

    bool IsBit9() const { return bit9 != 0; }
    unsigned int GetSitSleepState() const { return sitSleepState; }
};

class Actor : public TESObjectREFR, public ActorState {
public:
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex index) const;
    bool IsCasting(MagicItem* item);

    static bool CheckState(ATTACK_STATE_ENUM state) {
        bool b = false;
        if (state >= kAttackState_Draw && state <= kAttackState_Swing)
            b = true;
        else if (state == kAttackState_Bash)
            b = true;
        else if (state >= kAttackState_BowDraw && state <= kAttackState_BowReleasing)
            b = true;
        else if (state == kAttackState_Fire)
            b = true;
        return b;
    }

    bool IsStartingAttack(BGSEquipIndex index) const {
        if (index.index != (unsigned int)-1)
            return CheckState(GetAttackState(index));
        bool found;
        memset(&found, 0, sizeof(found));
        return FUN_140e0ab30(this, &found) == 0;
    }

    bool IsStartingAction();
};

bool Actor::IsStartingAction() {
    bool bresult = false;
    if (IsStartingAttack(DAT_1436e000c) ||
        GetSitSleepState() == 4 ||
        IsCasting(0) ||
        IsBit9())
    {
        return true;
    }
    GetGraphVariable(0x15, bresult);
    return bresult;
}
}   // namespace f4m_140e00d90

// @f4 0x140e00e60
namespace f4m_140e00e60 {
extern uint32_t DAT_1436e000c;

struct Holder {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Query(uint32_t what, uint8_t* result);
};

struct Target {
    uint8_t pad0[0x48];
    Holder holder;
    uint8_t pad1[0x134 - 0x48 - sizeof(Holder)];
    int32_t flags;

    bool Check_FUN_140e00a20(uint32_t id);
    bool Check_FUN_140e13750(uint32_t id);
    uint8_t FUN_140e00e60();
};

uint8_t Target::FUN_140e00e60()
{
    uint8_t result = 0;
    if (Check_FUN_140e00a20(DAT_1436e000c) || ((uint32_t)flags & 0x3c000) == 0x10000 || Check_FUN_140e13750(0) || (bool)(((uint32_t)flags >> 9) & 1))
        return true;
    holder.Query(0x15, &result);
    return result;
}
}   // namespace f4m_140e00e60

// @f4 0x140e00ee0
namespace f4m_140e00ee0 {
// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

extern const BGSEquipIndex DAT_1436e000c;   // the default (right hand) equip index

// src: PC_PDB_2019 (TESRace: its race data flags at 0x1d8; the flag name is assumed)
class TESRace
{
public:
    char cData[0x1d8];
    unsigned int uiRaceFlags;   // 0x1d8

    bool GetAttacksWhileKnockedDown() const { return (uiRaceFlags >> 7) & 1; }
};

// src: PC_PDB_2019 (Actor: its actor-state flags at 0x130, pRace 0x418, uiFlags 0x43c)
class Actor
{
public:
    bool CanMeleeAttack() const;
    bool IsKnockedDown() const;
    bool IsStartingAttack(BGSEquipIndex aEquipIndex) const;
    bool IsAttackReady() const;

    unsigned int GetWeaponState() const { return (uiActorFlags >> 25) & 7; }
    bool IsPlayerControlsDisabled() const { return (uiFlags >> 20) & 1; }

    char cData000[0x130];
    unsigned int uiActorFlags;               // 0x130
    char cData134[0x418 - 0x134];
    TESRace* pRace;                          // 0x418
    char cData420[0x43c - 0x420];
    unsigned int uiFlags;                // 0x43c
};

// Whether the actor can start a melee attack now.
// src: PC_PDB_2019 0x140e00ee0
bool Actor::CanMeleeAttack() const
{
    bool bResult = false;
    if (!IsPlayerControlsDisabled() && (!IsKnockedDown() || pRace->GetAttacksWhileKnockedDown()))
    {
        const unsigned int uiWeaponState = GetWeaponState();
        if ((uiWeaponState == 0 || uiWeaponState == 4) && !IsStartingAttack(DAT_1436e000c))
            bResult = IsAttackReady();
    }
    return bResult;
}
}   // namespace f4m_140e00ee0

// @f4 0x140e00f60
namespace f4m_140e00f60 {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class BGSEquipIndex
{
public:
    uint32_t index;
};

enum ATTACK_STATE_ENUM { kNoAttack = 0, kAttackState13 = 13, kAttackState17 = 17 };

class Actor
{
public:
    bool AttackingDisabled() const { return ((FieldAt<uint32_t>(this, 0x43c) >> 20) & 1) != 0; }
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex slot) const;
    bool IsAttackReady() const;
    bool CanRangedAttack(BGSEquipIndex slot) const;
};

// src: PC_PDB_2019 0x140e00f60
bool Actor::CanRangedAttack(BGSEquipIndex slot) const
{
    if (AttackingDisabled())
        return false;

    switch (GetAttackState(slot)) {
    case kNoAttack:
    case kAttackState13:
    case kAttackState17:
        return IsAttackReady();
    default:
        return false;
    }
}
}   // namespace f4m_140e00f60

// @f4 0x140e00fb0
namespace f4m_140e00fb0 {
class BGSEquipIndex
{
public:
    unsigned int uiIndex;                   // +0x00
};

class Actor
{
public:
    bool CanThrow(BGSEquipIndex aEquipIndex) const;
    bool IsStartingAttack(BGSEquipIndex aEquipIndex) const;
    bool IsAttackReady() const;

    unsigned char m_pad_0000[0x134];        // +0x0000
    unsigned int m_actionFlags;             // +0x0134
    unsigned char m_pad_0138[0x43c - 0x138];// +0x0138
    unsigned int uiFlags;                   // +0x043c
};

// src: PC_PDB_2019 0x140e00fb0
bool Actor::CanThrow(BGSEquipIndex aEquipIndex) const
{
    const bool bThrowBlocked = ((uiFlags >> 0x14) & 1) != 0;
    bool bCanThrow = false;

    if (!bThrowBlocked && (m_actionFlags & 0x3c000) != 0x10000)
    {
        if (!IsStartingAttack(aEquipIndex))
            bCanThrow = IsAttackReady();
    }

    return bCanThrow;
}
}   // namespace f4m_140e00fb0
