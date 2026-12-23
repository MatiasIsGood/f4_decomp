// src/f4staging/f4blk_141290000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x14129d2b0
namespace f4m_14129d2b0 {
struct Object;

struct Member168_Object
{
	char data[0x8];
};

struct Member170_Object
{
	char data[0x28];
};

struct Member198_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x168];
	Member168_Object k168;
	Member170_Object k170;
	Member198_Object k198;
	unsigned char u1b0;
	char pad1b1[0x2];
	unsigned char u1b3;
};

extern unsigned int DAT_14380872c;
extern unsigned int DAT_143808728;
extern unsigned int DAT_143808720;
void FUN_141b26390(unsigned int, float);
unsigned __int64 FUN_140a50260();
void FUN_140ae2030(unsigned __int64);
void FUN_141ac88c0(void*, unsigned char);
unsigned __int64 FUN_14204b850();
unsigned __int64 FUN_140ae5ca0(unsigned __int64);
void FUN_140ae5ad0(unsigned __int64);
void FUN_140195840(void*, unsigned int);

void FUN_14129d2b0(Object* apThis)
{
	if (!apThis->u1b3)
	{
	FUN_141b26390(DAT_14380872c, 0.0f);
	FUN_141b26390(DAT_143808728, 0.0f);
	unsigned __int64 r2 = FUN_140a50260();
	FUN_140ae2030(r2);
	FUN_141ac88c0(&apThis->k198, 1);
	unsigned __int64 r5 = FUN_14204b850();
	unsigned __int64 r6 = FUN_140ae5ca0(r5);
	if (r6)
	{
	FUN_140ae5ad0(r6);
	}
	DAT_143808720 = 9;
	FUN_140195840(&apThis->k170, 0);
	FUN_140195840(&apThis->k168, 0);
	apThis->u1b0 = 0;
	apThis->u1b3 = 1;
	return;
	}
	apThis->u1b3 = 1;
}
}   // namespace f4m_14129d2b0

// @f4 0x14129d370
namespace f4m_14129d370 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class LockpickingMenu
{
public:
    NiPoint3 FUN_14129d370();

    uint8_t unknown000[0x18c];
    float fLockAngle;
    uint8_t unknown190[0x30];
};

extern float DAT_1438087d8;
extern float DAT_143808730;
extern float DAT_143808850;

NiPoint3 LockpickingMenu::FUN_14129d370()
{
    NiPoint3 result;
    float angle = (DAT_1438087d8 - fLockAngle) * DAT_143808730;
    result.x = cosf(angle) * DAT_143808850;
    result.y = 0.0f * DAT_143808850;
    result.z = sinf(angle) * DAT_143808850;
    return result;
}
}   // namespace f4m_14129d370

// @f4 0x14129d7e0
namespace f4m_14129d7e0 {
void FUN_14129d850(float);
void FUN_14129dc00(char*);
void FUN_14129e490(char*, float);
void FUN_14129d3f0(char*);
extern float DAT_142c4b7a8;
extern float DAT_143808724;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14129d7e0(char* arg0)
{
    float value1 = DAT_142c4b7a8;
    DAT_143808724 = value1;
    *reinterpret_cast<uint8_t*>((arg0 + 0x1B2)) = 0;
    FUN_14129d850(value1);
    FUN_14129dc00(arg0);
    float value4 = *reinterpret_cast<float*>((arg0 + 0x188));
    FUN_14129e490(arg0, value4);
    FUN_14129d3f0(arg0);
}
}   // namespace f4m_14129d7e0

// @f4 0x14129d850
namespace f4m_14129d850 {
// FUN_14129d850: lockpicking start: when the player carries bobby pins (or the alternate pick
// item), begins picking and plays "UILockpickingEnter"; otherwise shows the no-picks message
// and closes the menu.

struct DefaultObjectList
{
    unsigned char pad00[0x48];
    void* alternatePick;
};

DefaultObjectList* FUN_14006b2a0();

struct PickPlayer;

extern PickPlayer* DAT_145aa4388;
extern void* DAT_1459d6f60;
extern void* DAT_14372e7f8;

int FUN_1403fb480(PickPlayer* a_player, void* a_item);
void FUN_140ae1e90(void* a_message, void* a_unk, bool a_flag1, bool a_flag2);
void FUN_1412be320(const char* a_sound);

void* FUN_14204b7f0();

struct MenuQueue
{
    void FUN_14204cb90(void* a_menu, unsigned int a_action);
};

extern MenuQueue* DAT_1458d0ac8;

struct LockpickingMenu
{
    void FUN_14129d850();
    void FUN_14129db60(void* a_lock, void* a_target);

    unsigned char pad000[0x138];
    void* lock;
    void* target;
};

void LockpickingMenu::FUN_14129d850()
{
    void* alternate = FUN_14006b2a0()->alternatePick;
    if (FUN_1403fb480(DAT_145aa4388, DAT_1459d6f60) || (alternate && FUN_1403fb480(DAT_145aa4388, alternate))) {
        FUN_14129db60(lock, target);
        FUN_1412be320("UILockpickingEnter");
        return;
    }
    FUN_140ae1e90(DAT_14372e7f8, 0, true, true);
    MenuQueue* queue = DAT_1458d0ac8;
    queue->FUN_14204cb90(FUN_14204b7f0(), 3);
}
}   // namespace f4m_14129d850

// @f4 0x14129db60
namespace f4m_14129db60 {
extern float DAT_142c48d60;

void FUN_141c15670(void* p, int a, bool b, float d, float e, long long f, bool g);

struct ItemTarget
{
    char pad0[0x120];
    void* p120;
    char pad128[0x30];
    void* p158;
    void* p160;
    char pad168[0x18];
    int i180;
    int i184;
    char pad188[0x29];
    bool b1b1;
};

void FUN_14129db60(ItemTarget* self, void* key, void* obj)
{
    if (!key)
        return;
    if (!obj)
        return;

    FUN_141c15670(obj, 0, true, DAT_142c48d60, 0.0f, 0, false);

    if (key == self->p120)
    {
        self->p160 = obj;
        self->i184 = 0;
    }
    else
    {
        self->p158 = obj;
        self->i180 = 0;
    }
    self->b1b1 = true;
}
}   // namespace f4m_14129db60

// @f4 0x14129ddd0
namespace f4m_14129ddd0 {
// src: PC_PDB_2019 0x14129ddd0
class NiControllerSequence
{
public:
    bool Activate(char cPriority, bool bStartOver, float fWeight, float fEaseInTime, NiControllerSequence* pkTimeSyncSeq, bool bTransition);
};

enum DEFAULT_OBJECT { kTutorialPad = 0x118, kTutorialKbd = 0x117 };

class TutorialMenu
{
public:
    static void OpenTutorialMenu(DEFAULT_OBJECT aeObject);
};

class BSInputDeviceManager
{
public:
    bool FUN_141b2bf40(); // IsGamepadConnected
};
extern BSInputDeviceManager* DAT_145a5f668;

class LockpickingMenu
{
public:
    char pad000[0x128];
    NiControllerSequence* pAnimA;      // +0x128
    NiControllerSequence* pSeqA;       // +0x130
    char pad138[0x8];
    NiControllerSequence* pAnimB;      // +0x140
    NiControllerSequence* pSeqB;       // +0x148
    NiControllerSequence* pAnimReset;  // +0x150
    char pad158[0x5c];
    bool bTutorialShown;               // +0x1b4
protected:
    void ResetLock();
    void OnAnimationFinished(NiControllerSequence* apAnimComplete);
};

void LockpickingMenu::OnAnimationFinished(NiControllerSequence* apAnimComplete)
{
    if (apAnimComplete == pAnimA)
    {
        pSeqA->Activate(0, true, 1.0f, 0.0f, 0, false);
        if (DAT_145a5f668->FUN_141b2bf40())
            TutorialMenu::OpenTutorialMenu(kTutorialPad);
        else
            TutorialMenu::OpenTutorialMenu(kTutorialKbd);
        bTutorialShown = true;
    }
    else if (apAnimComplete == pAnimB)
    {
        pSeqB->Activate(0, true, 1.0f, 0.0f, 0, false);
    }
    else if (apAnimComplete == pAnimReset)
    {
        ResetLock();
    }
}
}   // namespace f4m_14129ddd0
