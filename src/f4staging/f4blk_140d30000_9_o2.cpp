// src/f4staging/f4blk_140d30000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>

// @f4 0x140d397e0
namespace f4m_140d397e0 {
extern "C" void FUN_141b19570(void* self);
extern "C" void FUN_141b0f450(void* self, void* arg);
extern "C" void FUN_141b0e1e0(void* self, void* arg);
extern "C" void FUN_141ca37d0(void* self);
extern "C" void FUN_141b195c0(void* self);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void* DAT_145fff088;

extern "C" void FUN_140d397e0()
{
    __declspec(align(128)) uint8_t buffer[0x80];
    FUN_141b19570(buffer);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0e1e0(&DAT_1438cc980, buffer);
    FUN_141ca37d0(DAT_145fff088);
    FUN_141b195c0(buffer);
}
}   // namespace f4m_140d397e0

// @f4 0x140d39850
namespace f4m_140d39850 {
void FUN_140d1d850(char*, float);
void FUN_140d1a050(char*, char*);
extern char* DAT_1458d0ac0;
extern char* DAT_1459da120;
extern char* DAT_145aa4358;
extern char* DAT_145b5b6d8;
extern float DAT_145b5b6d0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d39850(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x1D0));
    if (value1 == 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((arg0 + 0x2A));
        if (value2 == 0) {
            char* value3 = DAT_145aa4358;
            float value4 = DAT_145b5b6d0;
            char* value5 = *reinterpret_cast<char**>(value3);
            (*reinterpret_cast<void (***)(char*, float)>(value3))[69](value3, value4);
            char* value7 = DAT_1458d0ac0;
            float value8 = DAT_145b5b6d0;
            FUN_140d1d850(value7, value8);
            char* value10 = DAT_145b5b6d8;
            char* value11 = DAT_1459da120;
            FUN_140d1a050(value11, value10);
        }
        return;
    }
}
}   // namespace f4m_140d39850

// @f4 0x140d398c0
namespace f4m_140d398c0 {
// Source: disassembly of 0x140d398c0 + PC_PDB_2019 layout (pdb Main) + the map's decorated name of BSTreeManager::Update

class BSCullingProcess;
class BSTreeManager;

// the tree manager singleton's instance pointer
extern BSTreeManager* DAT_1458d0890;

// Game/Misc/BSTreeManager.h (only what is used here)
class BSTreeManager
{
public:
    // src: reasoned name (the singleton accessor; inline in the game). Q14: the call is spelled through the accessor
    // because the game reads the instance after the bool argument and before the camera call, which a direct read of
    // the global does not do (VS2012 then loads it after the call).
    static BSTreeManager* GetSingleton() { return DAT_1458d0890; }

    void Update(BSCullingProcess* apCuller, bool abPaused);   // PC_PDB_2019 0x140695b50
};

// DrawWorld::Q1stPersonCamera (named in the pack; the symbol map has no binding for it)
BSCullingProcess* FUN_142857740();

// Game/Misc/Main.h (PDB size 0x268; only the members used here)
class Main
{
public:
    void OnIdle_TreeUpdate();

    char cData00[0x2a];   // 0x0: what precedes sortedVisibleHighActorsA (0x8), uiLocalMapRenderDelay, bQuitGame .. bReloadContent
    bool bFreezeTime;   // 0x2a
    bool bFreezeNextFrame;   // 0x2b
    char cData2c[0x1a4];   // 0x2c: hWnd .. pPageCache
    bool bInMenuMode;   // 0x1d0
};

// src: PC_PDB_2019 0x140d398c0
void Main::OnIdle_TreeUpdate()
{
    BSTreeManager::GetSingleton()->Update(FUN_142857740(), bInMenuMode || bFreezeTime);
}
}   // namespace f4m_140d398c0

// @f4 0x140d39910
namespace f4m_140d39910 {
char* FUN_1400f5350(char*);
void FUN_1403b5480(char*);
void FUN_140f03c70(char*);
void FUN_140f04000(char*);
void FUN_140f05d90(char*);
void FUN_140f06020(char*);
void FUN_140f06090(char*);
void FUN_140f064f0(char*);
void FUN_140f067b0(char*);
extern char* DAT_1458cee98;
extern char* DAT_145aa4288;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d39910(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x1D0));
    if (value1 == 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((arg0 + 0x2A));
        if (value2 == 0) {
            char* value3 = DAT_145aa4288;
            char* result4 = FUN_1400f5350(value3);
            if (result4 != 0) {
                FUN_1403b5480(result4);
            }
            char* value7 = DAT_1458cee98;
            FUN_140f03c70(value7);
            char* value9 = DAT_1458cee98;
            FUN_140f04000(value9);
            char* value11 = DAT_1458cee98;
            FUN_140f05d90(value11);
            char* value13 = DAT_1458cee98;
            FUN_140f06020(value13);
            char* value15 = DAT_1458cee98;
            FUN_140f06090(value15);
            char* value17 = DAT_1458cee98;
            FUN_140f064f0(value17);
            char* value19 = DAT_1458cee98;
            FUN_140f067b0(value19);
        }
        return;
    }
}
}   // namespace f4m_140d39910

// @f4 0x140d399c0
namespace f4m_140d399c0 {
// src: PC_PDB_2019 0x140d399c0

extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;
extern "C" unsigned int DAT_1458cd0c8;
extern "C" char DAT_1458cd0a8[];
extern "C" void DAT_142b51850(void);

namespace BSJobs { class JobList; }
extern "C" void FUN_1424a4830(void*);
extern "C" void FUN_1424a5040(void*, void*);

class Main {
public:
    void OnIdle_UpdatePathingAndNavMesh(BSJobs::JobList* apPhysicsPathingJobList) throw();
    unsigned char pad0[0x2a];
    unsigned char byte2a;
    unsigned char pad2b[0x100];
};

void Main::OnIdle_UpdatePathingAndNavMesh(BSJobs::JobList* apPhysicsPathingJobList) throw()
{
    typedef struct { unsigned int v; } Saved;
    Saved saved;
    saved.v = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x4a;

    if (byte2a == 0)
    {
        unsigned int flags = DAT_1458cd0c8;
        if ((flags & 1) == 0)
        {
            DAT_1458cd0c8 = flags | 1;
            FUN_1424a4830(DAT_1458cd0a8);
            atexit(DAT_142b51850);
        }
        FUN_1424a5040(&DAT_1458cd0a8, apPhysicsPathingJobList);
    }

    DAT_146a8c9c0 = saved.v;
}
}   // namespace f4m_140d399c0

// @f4 0x140d39b30
namespace f4m_140d39b30 {
extern "C" void* FUN_1400f7a80(void* self);
extern "C" void* FUN_1404935a0(void* self, int a);

extern "C" int DAT_145aa4258;
extern "C" void* DAT_145aa4288;
extern "C" void* DAT_145aa4388;
extern "C" float DAT_14378ec60;
extern "C" float DAT_14378ec78;
extern "C" float DAT_14378ec90;
extern "C" float DAT_14378eca8;
extern "C" float DAT_14378ecc0;
extern "C" float DAT_14378ecd8;
extern "C" float DAT_14378ecf0;
extern "C" float DAT_14378ed08;
extern "C" float DAT_14378ed20;
extern "C" float DAT_1438c4e70;
extern "C" float DAT_1438c4e74;
extern "C" float DAT_1438c4e78;

struct Cls_140d39b30 {
    uint8_t unk00[0xb8];
    void* unk_b8;
};

struct Cls2_140d39b30 {
    uint8_t unk00[0x40];
    uint8_t flags;
};

extern "C" void FUN_140d39b30()
{
    if (DAT_145aa4258 != 0) {
        DAT_1438c4e70 = DAT_14378ec60;
        DAT_1438c4e74 = DAT_14378ec78;
        DAT_1438c4e78 = DAT_14378ec90;
        return;
    }
    void* p = FUN_1400f7a80(DAT_145aa4288);
    if (p != nullptr) {
        void* q = FUN_1400f7a80(DAT_145aa4288);
        void* r = FUN_1404935a0(q, 1);
        if (r != nullptr) {
            DAT_1438c4e70 = DAT_14378eca8;
            DAT_1438c4e74 = DAT_14378ecc0;
            DAT_1438c4e78 = DAT_14378ecd8;
            return;
        }
    }
    void* g = DAT_145aa4388;
    if (g != nullptr) {
        Cls_140d39b30* obj = static_cast<Cls_140d39b30*>(g);
        void* c = obj->unk_b8;
        if (c != nullptr) {
            Cls2_140d39b30* c2 = static_cast<Cls2_140d39b30*>(c);
            if ((c2->flags & 1) != 0) {
                DAT_1438c4e70 = DAT_14378ecf0;
                DAT_1438c4e74 = DAT_14378ed08;
                DAT_1438c4e78 = DAT_14378ed20;
                return;
            }
        }
    }
    DAT_1438c4e70 = 1.0f;
    DAT_1438c4e74 = 1.0f;
    DAT_1438c4e78 = 1.0f;
}
}   // namespace f4m_140d39b30

// @f4 0x140d39c60
namespace f4m_140d39c60 {
// Does nothing (an empty override or callback).
void FUN_140d39c60()
{
}
}   // namespace f4m_140d39c60

// @f4 0x140d39c70
namespace f4m_140d39c70 {
struct TimerState;

extern uint8_t DAT_14378e960;
extern uint8_t DAT_145b5b6fc;
extern uint64_t DAT_145b5b6c0;
extern uint64_t DAT_145b5b6b0;
extern float DAT_14378f0e0;
extern float DAT_143851ef8;
extern uint8_t* DAT_1458e2a30;
extern float DAT_145b5b6d0;
extern uint32_t DAT_145aa4258;
extern uint8_t DAT_145aa425c;
extern float DAT_145aa4260;
extern void* DAT_1458d3308;

void FUN_141b13a20();
uint64_t FUN_141b1a1a0(void*);
void FUN_141b138d0(void*, uint64_t);
void FUN_141d6ea00(float, uint8_t, uint8_t);
void FUN_141371fd0(void*);

void FUN_140d39c70(TimerState* timerState)
{
    uint8_t* state = (uint8_t*)timerState;
    DAT_145b5b6fc = DAT_14378e960;

    if (state[0x1D0] == 0) {
        FUN_141b13a20();
    }

    uint64_t now = FUN_141b1a1a0(&DAT_145b5b6c0);
    uint64_t elapsed = (now - DAT_145b5b6c0) * 1000;
    FUN_141b138d0(&DAT_145b5b6c0, elapsed / DAT_145b5b6b0);

    DAT_143851ef8 = DAT_14378f0e0;

    if (state[0x1D0] == 0) {
        uint8_t* timerObject = DAT_1458e2a30;
        float delta = DAT_145b5b6d0;
        uint8_t isMode1 = (*(uint32_t*)(timerObject + 0x40) == 1);
        uint8_t isFlagSet = (DAT_145aa4258 != 0);
        FUN_141d6ea00(delta, isFlagSet, isMode1);
    }

    float outDelta;
    if (state[0x1D0] != 0) {
        outDelta = 0.0f;
    } else {
        outDelta = DAT_145b5b6d0;
    }

    DAT_145aa4260 = outDelta;
    if (DAT_145aa425c != 0) {
        FUN_141371fd0(DAT_1458d3308);
    }
}
}   // namespace f4m_140d39c70

// @f4 0x140d39d50
namespace f4m_140d39d50 {
extern float DAT_145b5b6d4;
extern void* DAT_1459da218;
extern void* DAT_145a59238;
extern void* DAT_145a5f668;
extern void* DAT_145a5fa60;
extern void* DAT_145a62f40;
void FUN_140a51170(void*);
void FUN_14125bf90();
void FUN_141b2be30(void*, float);
void FUN_141b2d300(void*, void*);

void FUN_140d39d50()
{
    FUN_141b2be30(DAT_145a5f668, DAT_145b5b6d4);
    FUN_14125bf90();
    FUN_140a51170(DAT_145a62f40);
    FUN_141b2d300(DAT_145a5fa60, DAT_1459da218);
    FUN_141b2d300(DAT_145a5fa60, DAT_145a59238);
}
}   // namespace f4m_140d39d50

// @f4 0x140d39db0
namespace f4m_140d39db0 {
extern float DAT_14378e5e8;
extern void* DAT_145aa4388;

void FUN_1408323b0(float);
void FUN_140c8c570();
uint8_t FUN_140e00bc0(void*);
void FUN_142486f30();

void FUN_140d39db0()
{
    FUN_142486f30();
    FUN_140c8c570();
    if (DAT_145aa4388 != 0) {
        if (FUN_140e00bc0(DAT_145aa4388) != 0) {
            FUN_1408323b0(DAT_14378e5e8);
            return;
        }
    }
    FUN_1408323b0(0.0f);
}
}   // namespace f4m_140d39db0

// @f4 0x140d39e00
namespace f4m_140d39e00 {
extern void* DAT_1458cee98;
extern void* DAT_145aa4388;
void FUN_140f041e0(void* p);
void FUN_140efd420(void* p, float f, int z);

struct Obj_140d39e00 {
    char pad[0x2a];
    bool b;
    char pad2[0x1d0 - 0x2b];
    bool a;
    void FUN_140d39e00();
};

void Obj_140d39e00::FUN_140d39e00() {
    if (!a && !b) {
        FUN_140f041e0(DAT_1458cee98);
        return;
    }
    if (a || b) {
        FUN_140efd420(DAT_145aa4388, 0.0f, 0);
    }
}
}   // namespace f4m_140d39e00

// @f4 0x140d39e40
namespace f4m_140d39e40 {
class AIProcess;
class Actor;
class PlayerCamera;
class PlayerCharacter;
class TESObjectREFR;
class VATS;
struct PlayerUpdateEvent {};

struct PlayerVTable {
    void *pad0[0x460 / 8];
    void *(*Get3D)(PlayerCharacter *);
    void *pad1[(0x4f8 - 0x468) / 8];
    void (*UpdateAnimation)(PlayerCharacter *, float);
    void *pad2[(0x600 - 0x500) / 8];
    bool (*IsDead)(PlayerCharacter *, bool);
    void *pad3[(0x678 - 0x608) / 8];
    void (*UpdateCamera)(PlayerCharacter *, float);
};

class PlayerCharacter {
public:
    PlayerVTable *vtable;
    char pad[0x130 - 8];
    unsigned int uiActorStateFlags;
    char pad2[0x300 - 0x134];
    AIProcess *pCurrentProcess;
    unsigned int GetLifeState() const { return (uiActorStateFlags >> 17) & 0xf; }
};

extern float FUN_140fe3da0(VATS const *self, TESObjectREFR const *apUpdatingRef) throw();
extern void FUN_140d7c740(PlayerCharacter *self, float afTimeDelta) throw();
extern void FUN_140d87fe0(PlayerCharacter *self) throw();
extern bool FUN_140e99520(PlayerCharacter *self) throw();
extern void FUN_140e147e0(PlayerCharacter *self, float afDelta) throw();
extern void FUN_140ebaea0() throw();
extern void FUN_140ea5cc0(PlayerCharacter *self) throw();
extern void FUN_140e708a0(AIProcess *self, PlayerCharacter *apActor) throw();
extern bool FUN_14124e7f0(PlayerCamera const *self, unsigned int auiState) throw();
extern void FUN_140e9e7a0(PlayerCharacter *self, float afDelta, bool abFreezeTime) throw();
extern float FUN_140fe3ab0(VATS const *self) throw();
extern void FUN_140ea61b0(PlayerCharacter *self) throw();
extern void FUN_140d50c40(void *self, PlayerUpdateEvent const &arEvent) throw();
extern char *FUN_140c2bf30(void *self, void *apKillSDMEventSource) throw();

extern PlayerCharacter *DAT_145aa4388;
extern VATS *DAT_1458e2a30;
extern PlayerCamera *DAT_1458ceb28;
extern float DAT_145b5b6d0;
extern char *DAT_145a697b0;
extern char DAT_145a697c0[];
extern char *DAT_1458cec18;

static inline char *GetPlayerUpdateEventSource() {
    if (!DAT_145a697b0)
        DAT_145a697b0 = FUN_140c2bf30(DAT_145a697c0, DAT_1458cec18 + 16);
    return DAT_145a697b0;
}

class Main {
public:
    void *vtable;
    char pad[0x2a - 8];
    bool bFreezeTime;
    char pad2[0x1d0 - 0x2b];
    bool bInMenuMode;
    void OnIdle_UpdatePlayer();
};

// src: PC_PDB_2019 0x140d39e40
void Main::OnIdle_UpdatePlayer() {
    if (!bInMenuMode && !bFreezeTime) {
        float fDelta = DAT_145b5b6d0;
        float fUpdateDelta = FUN_140fe3da0(DAT_1458e2a30, (TESObjectREFR *)DAT_145aa4388) * fDelta;
        FUN_140d7c740(DAT_145aa4388, fUpdateDelta);
        FUN_140d87fe0(DAT_145aa4388);
        DAT_145aa4388->vtable->UpdateAnimation(DAT_145aa4388, fUpdateDelta);
        if (!DAT_145aa4388->vtable->IsDead(DAT_145aa4388, false) && DAT_145aa4388->GetLifeState() != 1 &&
            !FUN_140e99520(DAT_145aa4388)) {
            FUN_140e147e0(DAT_145aa4388, 0.0f);
            FUN_140ebaea0();
        }
        FUN_140ea5cc0(DAT_145aa4388);
        FUN_140e708a0(DAT_145aa4388->pCurrentProcess, DAT_145aa4388);
    }
    if (FUN_14124e7f0(DAT_1458ceb28, 3)) {
        if (DAT_145aa4388->vtable->Get3D(DAT_145aa4388))
            FUN_140e9e7a0(DAT_145aa4388, DAT_145b5b6d0, bFreezeTime);
    } else if (!bInMenuMode) {
        if (DAT_145aa4388->vtable->Get3D(DAT_145aa4388) && !bFreezeTime) {
            PlayerCharacter *pPlayer = DAT_145aa4388;
            float fDelta = DAT_145b5b6d0;
            pPlayer->vtable->UpdateCamera(pPlayer, FUN_140fe3ab0(DAT_1458e2a30) * fDelta);
        }
        FUN_140ea61b0(DAT_145aa4388);
    }
    FUN_140d50c40(GetPlayerUpdateEventSource() + 16, PlayerUpdateEvent());
}
}   // namespace f4m_140d39e40
