// src/f4staging/f4blk_140d30000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140d3b4e0
namespace f4m_140d3b4e0 {
extern "C" void FUN_140d57fa0(void* self, float value, uint32_t count);
extern "C" void* FUN_14038ad70();
extern "C" void FUN_1407ed610(void* self);
extern "C" void FUN_140faa140(void* self);
extern "C" void FUN_140811490(void* self);
extern "C" void FUN_1403e1400();
extern "C" void FUN_140191c10(void* self);
extern "C" void FUN_141cbcf00(void* self);
extern "C" void FUN_141084740(void* self, uint8_t flag);
extern "C" float DAT_14378e5d0;
extern "C" void* DAT_145ac64f0;
extern "C" void* DAT_145a6ad70;
extern "C" void* DAT_1459d7608;
extern "C" void* DAT_1458d0a98;
extern "C" void* DAT_146721b70;
extern "C" uint8_t DAT_145aa425c;
extern "C" float DAT_1458d08b4;
extern "C" float DAT_1458d33e0;
extern "C" void* DAT_1459d9dc8;

struct Cls_140d3b4e0 {
    uint8_t unk00[0x2a];
    uint8_t unk2a;
    uint8_t unk2b[0x1d0 - 0x2b];
    uint8_t unk1d0;
};

extern "C" void FUN_140d3b4e0(Cls_140d3b4e0* self)
{
    FUN_140d57fa0(DAT_145ac64f0, DAT_14378e5d0, 8);
    void* r = FUN_14038ad70();
    FUN_1407ed610(r);
    FUN_140faa140(DAT_145a6ad70);
    FUN_140811490(DAT_1459d7608);
    FUN_1403e1400();
    FUN_140191c10(DAT_1458d0a98);
    void* p = DAT_146721b70;
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x238);
    if (q != nullptr) {
        FUN_141cbcf00(q);
    }
    DAT_1458d33e0 = DAT_1458d08b4;
    if (DAT_145aa425c != 0) {
        if (self->unk1d0 != 0 || self->unk2a != 0) {
            FUN_141084740(DAT_1459d9dc8, 1);
            return;
        }
        FUN_141084740(DAT_1459d9dc8, 0);
        return;
    }
}
}   // namespace f4m_140d3b4e0

// @f4 0x140d3b5c0
namespace f4m_140d3b5c0 {
// An object with a byte flag at +0x24.  src: reasoned name
struct Object {
    char unknown000[0x24];
    uint8_t flag;

    void FUN_140d3b5c0();
};

void FUN_140d53d10(Object* object);

// Runs the shared step, then sets the flag to 1.
void Object::FUN_140d3b5c0()
{
    FUN_140d53d10(this);
    flag = 1;
}
}   // namespace f4m_140d3b5c0

// @f4 0x140d3b6f0
namespace f4m_140d3b6f0 {
extern "C" {
void FUN_140c8ec50();
uint8_t FUN_141ac9a90();
float* FUN_140c8ec40();
void* FUN_141ac9a70();
void FUN_141accff0(void* p, float f);
void FUN_141b26490(bool b);
void* FUN_14083d630();
void FUN_141b27d50(void* a, void* b, int c, int d);
extern uint8_t DAT_14379a660;
extern uint8_t DAT_143846340;
extern uint8_t DAT_1437827d8;
extern void* DAT_1459da210;
}

extern "C" void FUN_140d3b6f0()
{
    FUN_140c8ec50();
    if (FUN_141ac9a90()) {
        float v = FUN_140c8ec40()[2];
        FUN_141accff0(FUN_141ac9a70(), v);
    }
    FUN_141b26490(DAT_14379a660 && DAT_143846340);
    if (DAT_1437827d8) {
        void* p = DAT_1459da210;
        if (p) {
            FUN_141b27d50(p, FUN_14083d630(), 2, 12);
        }
    }
}
}   // namespace f4m_140d3b6f0

// @f4 0x140d3b790
namespace f4m_140d3b790 {
// Does nothing (an empty override or callback).
void FUN_140d3b790()
{
}
}   // namespace f4m_140d3b790

// @f4 0x140d3b7a0
namespace f4m_140d3b7a0 {
struct Target;
Target* FUN_140d52290();
void FUN_140d50f40(Target* target, uint32_t* value);

// Hands the shared target the value 1.
void FUN_140d3b7a0()
{
    uint32_t value = 1;
    FUN_140d50f40(FUN_140d52290(), &value);
}
}   // namespace f4m_140d3b7a0

// @f4 0x140d3b7d0
namespace f4m_140d3b7d0 {
extern "C" {
    void* FUN_1414813f0();
}

struct TargetObject_140d3b7d0 {
    uint8_t unk00[0xbd];
    uint8_t flag;
};

extern "C" uint8_t FUN_140d3b7d0() {
    uint8_t result = 0;
    void* rax = FUN_1414813f0();
    TargetObject_140d3b7d0* self = reinterpret_cast<TargetObject_140d3b7d0*>(rax);

    if (self->flag != 0) {
        result = 1;
    }

    return result;
}
}   // namespace f4m_140d3b7d0

// @f4 0x140d3bef0
namespace f4m_140d3bef0 {
// The four global singleton pointers the notification is forwarded to.  Each is
// loaded into rcx before the corresponding call.
extern void* DAT_145a6ad70;
extern void* DAT_145a6bd90;
extern void* DAT_1458d32f0;
extern void* DAT_145a6ab60;

void FUN_140faa160(void* target, double value);
void FUN_140fbade0(void* target, double value);
void FUN_140fc92f0(void* target, double value);
void FUN_140c77900(void* target, double value, int mode);

// Stand-in for the class that owns this forwarding routine: `this` is unused,
// the only explicit argument is the double carried in xmm1.
struct NotificationForwarder {
    void FUN_140d3bef0(double value);
};

void NotificationForwarder::FUN_140d3bef0(double value) {
    FUN_140faa160(DAT_145a6ad70, value);
    FUN_140fbade0(DAT_145a6bd90, value);
    FUN_140fc92f0(DAT_1458d32f0, value);
    return FUN_140c77900(DAT_145a6ab60, value, 0);
}
}   // namespace f4m_140d3bef0

// @f4 0x140d3bf50
namespace f4m_140d3bf50 {
class BGSLocation;
class BSSystemUtility;
class IMessageBoxCallback;
class Main;
class MessageMenuManager;
class NiPoint3;
class TES;
class TESDataHandler;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
enum WARNING_TYPES {};
namespace BSResource { void Update(); }
class BSSystemUtility {
public:
    static BSSystemUtility & QInstance();
};
class Main {
public:
    void StartOfFrameUpdate();
};
class MessageMenuManager {
public:
    void CreateOKMessage(char const *, char const *, IMessageBoxCallback *, WARNING_TYPES, bool);
};
class TES {
public:
    void UpdateCurrentGridCell(NiPoint3 const &, bool, TESObjectCELL *);
    void HandleQueuedLoadedAreaShift();
    void HideLoadingMenu(BGSLocation *, bool, float, bool);
};
class TESDataHandler {
public:
    TESObjectCELL * GetCellFromWorldCoord(float, float, TESWorldSpace *, bool);
};
class TESObjectCELL {
public:
    bool IsPointInCellExterior(NiPoint3 const &);
    void AddReference(TESObjectREFR *, bool);
};

extern uint8_t * DAT_1458cf080;
extern uint8_t * DAT_1458d0ae8;
extern int DAT_145a6b0d4;
extern char DAT_145aa425d;
extern uint8_t * DAT_145aa4288;
extern uint8_t * DAT_145aa4388;
extern char DAT_145adbfa6;

uint8_t FUN_14292c6c0(uint8_t *);

// src: PC_PDB_2019 0x140d3bf50
void Main::StartOfFrameUpdate()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t BVar1;
    uint8_t *this_00;
    bool v2;
    uint8_t *this_01;
    uint8_t *v3;
    uint8_t *v4;
    uint8_t *v5;

    if (DAT_145aa425d != '\0') {
        struct { float f0; float f1; float f2; } m_s18;
        this_00 = *(uint8_t **)(DAT_145aa4388 + 0xb8);
        m_s18.f0 = *(float *)(DAT_145aa4388 + 0xd0);
        m_s18.f1 = *(float *)(DAT_145aa4388 + 0xd4);
        m_s18.f2 = *(float *)(DAT_145aa4388 + 0xd8);
        if ((this_00 != (uint8_t *)0x0) && (((uint8_t)this_00[0x40] & 1) == 0)) {
            v2 = ((TESObjectCELL *)(this_00))->IsPointInCellExterior(*(NiPoint3 const *)(&m_s18.f0));
            if (!v2) {
                v4 = (uint8_t *)0x0;
                v5 = v4;
                if (((uint8_t)this_00[0x40] & 1) == 0) {
                    v5 = *(uint8_t **)(this_00 + 200);
                }
                this_01 = ((uint8_t *)(((TESDataHandler *)(DAT_1458cf080))->GetCellFromWorldCoord(m_s18.f0, m_s18.f1, (TESWorldSpace *)(v5), false)));
                if ((this_01 == (uint8_t *)0x0) || (((uint8_t)(this_01[0x44] - 4) & 0xfb) != 0)) {
                    ((TES *)(DAT_145aa4288))->UpdateCurrentGridCell(*(NiPoint3 const *)((uint8_t *)&m_s18.f0), false, (TESObjectCELL *)((uint8_t *)0x0));
                    if (((uint8_t)this_00[0x40] & 1) == 0) {
                        v4 = *(uint8_t **)(this_00 + 200);
                    }
                    this_01 = ((uint8_t *)(((TESDataHandler *)(DAT_1458cf080))->GetCellFromWorldCoord(m_s18.f0, m_s18.f1, (TESWorldSpace *)(v4), true)));
                }
                _InterlockedIncrement((long *)&DAT_145a6b0d4);
                ((TESObjectCELL *)(this_01))->AddReference((TESObjectREFR *)(DAT_145aa4388), false);
                _InterlockedDecrement((long *)&DAT_145a6b0d4);
            }
        }
        ((TES *)(DAT_145aa4288))->HandleQueuedLoadedAreaShift();
        if ((DAT_145aa4288[0xc5] != (uint8_t)0x0) || (DAT_145aa4288[0xc6] != (uint8_t)0x0)) {
            ((TES *)(DAT_145aa4288))->HideLoadingMenu((BGSLocation *)((uint8_t *)0x0), false, -1.0f, false);
        }
    }
    v3 = ((uint8_t *)&(BSSystemUtility::QInstance()));
    FUN_14292c6c0(v3);
    v3 = ((uint8_t *)&(BSSystemUtility::QInstance()));
    BVar1 = v3[0xe5];
    v3[0xe5] = (uint8_t)0x0;
    if ((BVar1 != (uint8_t)0x0) && (DAT_145adbfa6 == '\0')) {
        ((MessageMenuManager *)(DAT_1458d0ae8))->CreateOKMessage((char const *)(""), (char const *)("$ChangedDLC_WarnReset"), (IMessageBoxCallback *)((uint8_t *)0x0), (WARNING_TYPES)(0x14), true);
    }
    BSResource::Update();
    return;
}
}   // namespace f4m_140d3bf50
