// src/f4staging/f4blk_1412a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1412a1cb0
namespace f4m_1412a1cb0 {
extern "C" uint8_t DAT_143808992;
extern "C" uint8_t DAT_145adbe0d;
extern "C" void* DAT_145a68af0;
extern "C" void* DAT_1458d0ac8;
extern "C" void* FUN_14204b970();
extern "C" void FUN_14204cb90(void* a, void* b, uint32_t c);

extern "C" void FUN_1412a1cb0(uint8_t value)
{
    DAT_143808992 = value;
    if (DAT_145a68af0 == nullptr) {
        void* rbx = DAT_1458d0ac8;
        void* rax = FUN_14204b970();
        FUN_14204cb90(rbx, rax, 1);
        DAT_145adbe0d = 1;
    }
}
}   // namespace f4m_1412a1cb0

// @f4 0x1412a1d00
namespace f4m_1412a1d00 {
extern bool DAT_143808992;
extern uint8_t DAT_143808993;
extern void* DAT_1458d0ac8;
extern void* DAT_145a68af0;
extern bool DAT_145adbe0d;

void* FUN_14204b970();
void FUN_14204cb90(void*, void*, int);

void FUN_1412a1d00()
{
    DAT_143808992 = true;
    DAT_143808993 = 0;
    if (DAT_145a68af0 == 0) {
        void* value = DAT_1458d0ac8;
        FUN_14204cb90(value, FUN_14204b970(), 1);
        DAT_145adbe0d = true;
    }
}
}   // namespace f4m_1412a1d00

// @f4 0x1412a1d60
namespace f4m_1412a1d60 {
class BSFixedString;
class BSSoundHandle;
class BSSystemUtility;
class MainMenu;
namespace BSPlatform {
class BSBethesdaPlatform;
namespace BizInt {
enum ClientTrackingEventType {};
}
}
namespace Scaleform {
namespace GFx {
class Value;
}
}
namespace InterfaceStrings { BSFixedString const & QConsoleNativeUIMenu(); }
namespace InterfaceStrings { BSFixedString const & QCreationClubMenu(); }
uint32_t FUN_1412a1d60(uint8_t *self,uint8_t *a1,uint8_t *a2);
namespace BSPlatform {
class BSBethesdaPlatform {
public:
    void SubmitBizIntClientTrackingEvent(BSPlatform::BizInt::ClientTrackingEventType);
};
}
namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface;
    class ObjectInterface {
    public:
        bool Invoke(void *, Scaleform::GFx::Value *, char const *, Scaleform::GFx::Value const *, unsigned __int64, bool);
    };
};
}
}
class BSSoundHandle {
public:
    bool FadeOutAndRelease(unsigned short);
};
class BSSystemUtility {
public:
    static BSSystemUtility & QInstance();
    bool GetUserSignedIn() const;
};
class MainMenu {
    friend uint32_t FUN_1412a1d60(uint8_t *self,uint8_t *a1,uint8_t *a2);
public:
    void UpdateDLCList(bool);
protected:
    void ShowGamerTagAndIcon(bool);
    void EnableModManagerMusic(bool);
};

extern uint8_t * DAT_143808a30;
extern uint16_t DAT_143808a48;
extern uint16_t DAT_143808a60;
extern uint8_t DAT_143808b48;
extern uint8_t * DAT_145a679f0;
extern uint8_t DAT_145adbf96;
extern uint16_t DAT_145adbf98;
extern uint8_t DAT_145adbff0;
bool FUN_14003b0a0(uint8_t *, char *, uint64_t);

uint32_t FUN_1412a1d60(uint8_t *self,uint8_t *a1,uint8_t *a2)
{
    uint8_t MVar1;
    bool v2;
    uint8_t *v3;
    uint8_t *this_00;

    v3 = ((uint8_t *)&(InterfaceStrings::QConsoleNativeUIMenu()));
    if (*(int64_t *)a1 == *(int64_t *)v3) {
        MVar1 = *(uint8_t *)(a1 + 8);
        self[0x54] = MVar1;
        if (MVar1 == (uint8_t)0x0) {
            ((MainMenu *)(self + -0x228))->UpdateDLCList(false);
            return 0;
        }
    }
    else {
        v3 = ((uint8_t *)&(InterfaceStrings::QCreationClubMenu()));
        if (*(int64_t *)a1 == *(int64_t *)v3) {
            if ((a1[8] != (uint8_t)0x0) && (((MainMenu *)(self + -0x228))->EnableModManagerMusic(true), a1[8] != (uint8_t)0x0)) {
                return 0;
            }
            this_00 = ((uint8_t *)&(BSSystemUtility::QInstance()));
            v2 = ((BSSystemUtility *)(this_00))->GetUserSignedIn();
            if (v2) {
                ((MainMenu *)(self + -0x228))->ShowGamerTagAndIcon(true);
                ((Scaleform::GFx::Value::ObjectInterface *)(*(uint8_t **)(self + -0x208)))->Invoke((void *)(*(uint8_t **)(self + -0x1f8)), (Scaleform::GFx::Value *)((uint8_t *)0x0), (char const *)("ReturnToMainState"), (Scaleform::GFx::Value const *)((uint8_t *)0x0), 0, (*(uint32_t *)(self + -0x200) & 0x8f) == 10);
            }
            ((BSSoundHandle *)((uint8_t *)&DAT_143808b48))->FadeOutAndRelease(DAT_143808a48);
            DAT_145adbf96 = 0;
            FUN_14003b0a0((uint8_t *)&DAT_145adbff0, (char *)(DAT_143808a30),0);
            DAT_145adbf98 = DAT_143808a60;
            ((BSPlatform::BSBethesdaPlatform *)(DAT_145a679f0))->SubmitBizIntClientTrackingEvent((BSPlatform::BizInt::ClientTrackingEventType)(0));
        }
    }
    return 0;
}
}   // namespace f4m_1412a1d60

// @f4 0x1412a1ea0
namespace f4m_1412a1ea0 {
struct MovieValue {
    void* data;
    uint32_t type;
    bool NeedsRelease() const { return ((type >> 6) & 1) != 0; }
};

struct CallTarget {
    char pad[0x20];
    void* movie;
    uint32_t flags;
    char pad2[4];
    void* object;
};

union ArgSlot {
    uint8_t flag;
    uint64_t raw;
    uint64_t wide[2];
};

void FUN_1420b1d20(void* movie, void* object, void* unused, const char* name, MovieValue* result, uint64_t argc, bool isBool);
void FUN_1420b9c80(void* data, MovieValue* value, uint64_t arg);

// Calls the "updateDLCList" movie method with the given flag.
void FUN_1412a1ea0(CallTarget* self, bool flag)
{
    ArgSlot arg;
    arg.flag = flag;
    MovieValue result;
    result.data = 0;
    result.type = 2;
    bool isBool = (self->flags & 0x8f) == 10;
    FUN_1420b1d20(self->movie, self->object, 0, "updateDLCList", &result, 1, isBool);
    if (result.NeedsRelease()) {
        FUN_1420b9c80(result.data, &result, arg.raw);
    }
}
}   // namespace f4m_1412a1ea0
