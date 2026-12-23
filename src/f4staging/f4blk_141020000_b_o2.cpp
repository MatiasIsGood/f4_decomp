// src/f4staging/f4blk_141020000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14102b240
namespace f4m_14102b240 {
struct CallArgs
{
    void* handle;
    float* floatPtr;
};

int FUN_141035c30(void* object, CallArgs* args, int flags);

bool FUN_14102b240(void* object, void* handle, float value)
{
    CallArgs args;
    args.handle = handle;
    args.floatPtr = &value;
    return FUN_141035c30(object, &args, 0) == 0;
}
}   // namespace f4m_14102b240

// @f4 0x14102b280
namespace f4m_14102b280 {
struct CallArgs
{
    void* handle;
    float* floatPtr;
};

int FUN_141035a10(void* object, CallArgs* args, int flags);

bool FUN_14102b280(void* object, void* handle, float value)
{
    CallArgs args;
    args.handle = handle;
    args.floatPtr = &value;
    return FUN_141035a10(object, &args, 0) == 0;
}
}   // namespace f4m_14102b280

// @f4 0x14102b2c0
namespace f4m_14102b2c0 {
struct CallArgs
{
    void* handle;
    float* floatPtr;
};

int FUN_141035e40(void* object, CallArgs* args, int flags);

bool FUN_14102b2c0(void* object, void* handle, float value)
{
    CallArgs args;
    args.handle = handle;
    args.floatPtr = &value;
    return FUN_141035e40(object, &args, 0) == 0;
}
}   // namespace f4m_14102b2c0

// @f4 0x14102b300
namespace f4m_14102b300 {
struct UnkStruct_141030520 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" UnkStruct_141030520* FUN_141030520();

extern "C" uint64_t FUN_14102b300()
{
    UnkStruct_141030520* ptr = FUN_141030520();

    if (ptr != nullptr)
    {
        return ptr->unk10;
    }

    return 0;
}
}   // namespace f4m_14102b300

// @f4 0x14102b330
namespace f4m_14102b330 {
struct QueryVTable {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    bool (*query)(void* self, int arg);
};

union Flags {
    uint32_t raw;
    struct {
        uint32_t unk00_04 : 5;
        uint32_t bit5 : 1;
        uint32_t unk06_10 : 5;
        uint32_t bit11 : 1;
        uint32_t rest : 20;
    };
};

struct QueryObject {
    QueryVTable* vtable;      // 0x00
    uint32_t unk08;
    uint32_t unk0c;
    Flags flags10;            // 0x10
    uint32_t unk014;
    uint32_t unk018;
    uint32_t unk01c;
    uint32_t unk020;
    uint32_t unk024;
    uint32_t unk028;
    uint32_t unk02c;
    uint32_t unk030;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03c;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    uint32_t unk04c;
    uint32_t unk050;
    uint32_t unk054;
    uint32_t unk058;
    uint32_t unk05c;
    uint32_t unk060;
    uint32_t unk064;
    uint32_t unk068;
    uint32_t unk06c;
    uint32_t unk070;
    uint32_t unk074;
    uint32_t unk078;
    uint32_t unk07c;
    uint32_t unk080;
    uint32_t unk084;
    uint32_t unk088;
    uint32_t unk08c;
    uint32_t unk090;
    uint32_t unk094;
    uint32_t unk098;
    uint32_t unk09c;
    uint32_t unk0a0;
    uint32_t unk0a4;
    uint32_t unk0a8;
    uint32_t unk0ac;
    uint32_t unk0b0;
    uint32_t unk0b4;
    uint32_t unk0b8;
    uint32_t unk0bc;
    uint32_t unk0c0;
    uint32_t unk0c4;
    uint32_t unk0c8;
    uint32_t unk0cc;
    uint32_t unk0d0;
    uint32_t unk0d4;
    uint32_t unk0d8;
    uint32_t unk0dc;
    uint32_t unk0e0;
    uint32_t unk0e4;
    uint32_t unk0e8;
    uint32_t unk0ec;
    uint32_t unk0f0;
    uint32_t unk0f4;
    uint32_t unk0f8;
    uint32_t unk0fc;
    uint32_t unk100;
    uint32_t unk104;
    uint32_t unk108;
    uint32_t unk10c;
    uint32_t unk110;
    uint32_t unk114;
    uint32_t unk118;
    uint32_t unk11c;
    uint32_t unk120;
    uint32_t unk124;
    uint32_t unk128;
    uint32_t unk12c;
    uint32_t flags130;        // 0x130
};

extern "C" bool FUN_141025f90(void* a, void* b);

bool FUN_14102b330(void* arg1, QueryObject* arg2)
{
    bool result = true;
    if (!arg2) goto fail;
    if ((arg2->flags130 & 0x1e0000u) == 0x60000u) goto fail;
    uint32_t flags = arg2->flags10.raw;
    bool b11 = (flags >> 11) & (uint32_t)result;
    bool b5 = (flags >> 5) & (uint32_t)result;
    if (b11) goto fail;
    if (b5) goto fail;
    if (arg2->vtable->query(arg2, 0)) goto fail;
    if (!FUN_141025f90(arg1, arg2)) result = false;
    return result;
fail:
    return false;
}
}   // namespace f4m_14102b330

// @f4 0x14102b3d0
namespace f4m_14102b3d0 {
uint64_t FUN_141036770(uint64_t, uint64_t, uint32_t);

bool FUN_14102b3d0(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    outputValue1 = arg2;
    const uint64_t callResult1 = FUN_141036770(arg1, reinterpret_cast<uintptr_t>(&outputValue1), 0);
    return static_cast<uint32_t>(callResult1) == 0;
}
}   // namespace f4m_14102b3d0

// @f4 0x14102b4d0
namespace f4m_14102b4d0 {
struct RefCounted_14102b4d0 {
    void** vtable;             // +0
    volatile long refCount;    // +8
};

struct Actor_14102b4d0;

struct NiPointerActor_14102b4d0 {
    Actor_14102b4d0* ptr;
};

struct CombatHandlePtr_14102b4d0 {
    NiPointerActor_14102b4d0 spObject;
    Actor_14102b4d0* pObject;
};

struct TESObjectREFR_14102b4d0 {
    char pad00[0x20];
    RefCounted_14102b4d0 handleRef;
};

struct NiPointerRef_14102b4d0 {
    TESObjectREFR_14102b4d0* ptr;
};

struct SmartPtrRef_14102b4d0 {
    NiPointerRef_14102b4d0 spObject;
};

struct Crime_14102b4d0 {
    char pad00[4];
    unsigned int ecrime;             // +4
    unsigned int crimeTargetHandle;  // +8
    char pad0c[0x4c];
    unsigned int crimeGoldAdded;     // +0x58
};

struct PlayerGlobal_14102b4d0 {
    char pad00[0xcf8];
    Crime_14102b4d0* resistArrestCrime;
};

struct CombatTarget_14102b4d0 {
    unsigned int handle;
    char pad[0xcc];
};

struct CombatGroup_14102b4d0 {
    char pad00[8];
    CombatTarget_14102b4d0* targetBuffer;  // +8
    char pad10[8];
    unsigned int targetCount;              // +0x18
};

struct ActorFlags_14102b4d0 {
    unsigned int Flags;

    bool IsGuardCombat() const { return ((Flags >> 30) & 1) != 0; }
};

struct Actor_14102b4d0 {
    char pad00[0x20];
    RefCounted_14102b4d0 handleRef;  // +0x20
    char pad30[0x2a0];
    ActorFlags_14102b4d0 flags;      // +0x2d0
};

extern PlayerGlobal_14102b4d0* DAT_145aa4388;

struct IndexHolder_14102b4d0 {
    unsigned int value;
};

void FUN_140023740(unsigned int* handle, NiPointerActor_14102b4d0* out);
void FUN_14000ac90(unsigned int* handle, NiPointerRef_14102b4d0* out);
bool FUN_140d75700(Actor_14102b4d0* actor, unsigned int ecrime, PlayerGlobal_14102b4d0* player,
                   TESObjectREFR_14102b4d0* ref, unsigned int gold);
void FUN_140d949c0(Actor_14102b4d0* actor, Crime_14102b4d0* crime, int arg3, bool arg4, Actor_14102b4d0* arg5);

static void ReleaseRefCount(RefCounted_14102b4d0* ref)
{
    if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
    {
        void** vtable = ref->vtable;
        ((void(__fastcall*)(RefCounted_14102b4d0*))vtable[1])(ref);
    }
}

void FUN_14102b4d0(CombatGroup_14102b4d0* group) // src: PC_PDB_2019 0x14102b4d0
{
    if (DAT_145aa4388->resistArrestCrime == nullptr)
        return;

    unsigned int count = group->targetCount;
    IndexHolder_14102b4d0 index;
    index.value = 0;
    for (; index.value < count; ++index.value)
    {
        unsigned int handle = group->targetBuffer[index.value].handle;
        CombatHandlePtr_14102b4d0 target;
        target.spObject.ptr = nullptr;
        FUN_140023740(&handle, &target.spObject);
        Actor_14102b4d0* actor = target.spObject.ptr;
        target.pObject = target.spObject.ptr;
        if (actor == nullptr)
            continue;

        if (actor->flags.IsGuardCombat())
        {
            void** vtable = *(void***)actor;
            ((void(__fastcall*)(Actor_14102b4d0*))vtable[0x100])(actor);

            if (DAT_145aa4388->resistArrestCrime != nullptr)
            {
                unsigned int crimeHandle = DAT_145aa4388->resistArrestCrime->crimeTargetHandle;
                SmartPtrRef_14102b4d0 refPtr;
                refPtr.spObject.ptr = nullptr;
                FUN_14000ac90(&crimeHandle, &refPtr.spObject);
                TESObjectREFR_14102b4d0* ref = refPtr.spObject.ptr;

                unsigned int goldAdded = DAT_145aa4388->resistArrestCrime->crimeGoldAdded;
                unsigned int crimeType = DAT_145aa4388->resistArrestCrime->ecrime;
                if (!FUN_140d75700(actor, crimeType, DAT_145aa4388, ref, goldAdded))
                    FUN_140d949c0(actor, DAT_145aa4388->resistArrestCrime, 0, true, nullptr);

                if (ref != nullptr)
                {
                    ReleaseRefCount(&ref->handleRef);
                    actor = target.spObject.ptr;
                }
            }

            count = group->targetCount;
            index.value = 0;
        }

        ReleaseRefCount(&actor->handleRef);
    }
}
}   // namespace f4m_14102b4d0

// @f4 0x14102b670
namespace f4m_14102b670 {
struct TargetStruct
{
    uint8_t unk00[0x114];
    uint32_t unk114;
    uint32_t unk118;
};

extern "C" bool FUN_14102b670(TargetStruct* self)
{
    if (self->unk118 == 0)
    {
        if (self->unk114 != 0)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_14102b670

// @f4 0x14102b690
namespace f4m_14102b690 {
class ResolvedKey;
class ResolvedValue;
ResolvedValue* FUN_140d89690(ResolvedKey* key, void** extra);       // resolves the key
void* FUN_14102b6d0(void* owner, ResolvedValue* value);              // the work on the value

// src: the function's name is not known. Returns FUN_14102b6d0(owner, the value FUN_140d89690 resolves for the key), or null for
// no key.
void* FUN_14102b690(void* owner, ResolvedKey* key)
{
    if (key) {
        void* extra;
        return FUN_14102b6d0(owner, FUN_140d89690(key, &extra));
    }
    return 0;
}
}   // namespace f4m_14102b690

// @f4 0x14102b740
namespace f4m_14102b740 {
class ResolvedKey;
class ResolvedValue;
ResolvedValue* FUN_140d89690(ResolvedKey* key, void** extra);       // resolves the key
void* FUN_14102b780(void* owner, ResolvedValue* value);              // the work on the value

// src: the function's name is not known. Returns FUN_14102b780(owner, the value FUN_140d89690 resolves for the key), or null for
// no key.
void* FUN_14102b740(void* owner, ResolvedKey* key)
{
    if (key) {
        void* extra;
        return FUN_14102b780(owner, FUN_140d89690(key, &extra));
    }
    return 0;
}
}   // namespace f4m_14102b740
