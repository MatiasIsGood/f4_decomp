// src/f4staging/f4blk_140be0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <type_traits>

// @f4 0x140bea040
namespace f4m_140bea040 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bea040(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bea040

// @f4 0x140bea090
namespace f4m_140bea090 {
extern uint8_t DAT_142c5c8e0[];
extern uint32_t DAT_1438cce04;
extern uint64_t DAT_145aa4388;
void FUN_140411410(uint64_t, uint64_t);
void FUN_1401a34b0(uint64_t, uint64_t);

uint32_t * FUN_140bea090(uint32_t *argument1)

{
  *argument1 = DAT_1438cce04;
  FUN_140411410((uint64_t)(DAT_145aa4388),(uint64_t)(argument1 + 1));
  FUN_1401a34b0((uint64_t)(argument1 + 2),(uint64_t)(DAT_142c5c8e0));
  *(uint64_t *)(argument1 + 4) = 0;
  argument1[6] = 0;
  argument1[7] = 0x1000000;
  return argument1;
}
}   // namespace f4m_140bea090

// @f4 0x140bea2d0
namespace f4m_140bea2d0 {
struct WorkbenchMenuBase;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;

struct WorkbenchMenuBase
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x38];
    unsigned char m50; // +0x50
    uint8_t pad51[0x8f];
    Object11* me0; // +0xe0
    Object9* me8; // +0xe8
    unsigned char mf0; // +0xf0
    uint8_t padf1[0x1f];
    unsigned char m110; // +0x110
    uint8_t pad111[0x13f];
    unsigned char m250; // +0x250
    uint8_t pad251[0x7f];
    unsigned char m2d0; // +0x2d0
    uint8_t pad2d1[0x22];
    unsigned char m2f3; // +0x2f3
    uint8_t pad2f4[0x4];
    Object7* m2f8; // +0x2f8
    Object2* m300; // +0x300
    Object6* m308; // +0x308
    void* m310; // +0x310
    uint8_t pad318[0x8];
    int m320; // +0x320
    uint8_t pad324[0x10];
    unsigned char m334; // +0x334
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x18];
    Object4* m18; // +0x18
    uint8_t pad20[0x190];
    int m1b0; // +0x1b0
};

struct Object4
{
    uint8_t pad0[0x50];
    Object5* m50; // +0x50
};

struct Object5
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object7
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object8
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object9
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object10
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object11
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object12
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern Object3* DAT_1467220e8;
extern int DAT_1438cce00;
extern unsigned char DAT_142d28608[];
extern unsigned char DAT_142d286f8[];
extern unsigned char DAT_143791d70;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_145a690d1;
extern void* DAT_1458d0ac8;
extern void* DAT_1459da210;
void* FUN_140080790(void*);
void* FUN_1401ab1c0(void*);
void* FUN_1401e8220(int, int);
void* FUN_140396c50(void*);
void* FUN_14039b690(void*);
void* FUN_1403d4200(void*);
void* FUN_140411410(void*, void*);
void* FUN_140a50140();
void* FUN_140ae2030(void*);
void FUN_140b325a0(void*);
void* FUN_140bb4a20(void*);
void* FUN_140bea810(WorkbenchMenuBase*);
void* FUN_140d241c0(void*);
void* FUN_14128a280(void*);
void* FUN_1412be320(const char*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);
void* FUN_141b25e20(void*);
void* FUN_141b28690(void*, int);
void* FUN_141b41fe0(void*);
void* FUN_14204c930();
void* FUN_14204cb90(void*, void*, int);

void FUN_140bea2d0(WorkbenchMenuBase* apThis)
{
    apThis->m0 = DAT_142d28608;
    apThis->m10 = DAT_142d286f8;
    FUN_140bea810(apThis);
    void* value6 = apThis->m300;
    if (apThis->m300 != 0)
    {
        Object2* value2 = apThis->m300;
        apThis->m300 = 0;
        long count0 = _InterlockedDecrement((long*)&value2->m0);
        if (count0 == 0)
        {
            FUN_140080790(value2);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value2, 0);
        }
        value6 = value2;
    }
    FUN_1412be320("UIModsMenuExit");
    FUN_141b28690(DAT_1459da210, 1);
    FUN_141b28690(DAT_1459da210, 2);
    FUN_141b28690(DAT_1459da210, 3);
    void* result9 = FUN_140a50140();
    FUN_140ae2030(result9);
    void* value13 = DAT_1458d0ac8;
    void* result11 = FUN_14204c930();
    FUN_14204cb90(value13, result11, 3);
    void* result13 = FUN_141b41fe0(&apThis->m50);
    void* result14 = FUN_14039b690(result13);
    FUN_140396c50(result14);
    DAT_1467220e8->m18->m50->m8 = DAT_145a690d1;
    --DAT_1467220e8->m1b0;
    if (apThis->m2f3 != 0)
    {
        FUN_1401e8220(0, 0);
    }
    DAT_143791d70 = 1;
    {
        char tmp;
        if (apThis->me0 != 0)
        {
            void* result17 = FUN_140411410(apThis->me0, &tmp);
            FUN_140d241c0(result17);
        }
    }
    FUN_141b25e20(&apThis->m334);
    if (apThis->m310 != 0)
    {
        FUN_141b111f0(&apThis->m310);
        apThis->m320 = 0;
    }
    FUN_141b10fc0(&apThis->m320);
    FUN_141b11250(&apThis->m310);
    if (apThis->m308 != 0)
    {
        Object6* value28 = apThis->m308;
        if (_InterlockedDecrement((long*)&apThis->m308->m8) == 0)
        {
            value28->vf1();
        }
    }
    void* value34 = apThis->m300;
    if (apThis->m300 != 0)
    {
        void* value30 = apThis->m300;
        if (_InterlockedDecrement((long*)&apThis->m300->m0) == 0)
        {
            FUN_140080790(value30);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value30, 0);
        }
        value34 = value30;
    }
    if (apThis->m2f8 != 0)
    {
        Object8* sub = (Object8*)&apThis->m2f8->m20;
        long result27 = _InterlockedDecrement((long*)&sub->m8);
        if (((result27) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
    FUN_140bb4a20(&apThis->m2d0);
    FUN_1401ab1c0(&apThis->m250);
    FUN_14128a280(&apThis->m110);
    FUN_1403d4200(&apThis->mf0);
    if (apThis->me8 != 0)
    {
        Object10* sub2 = (Object10*)&apThis->me8->m20;
        long result33 = _InterlockedDecrement((long*)&sub2->m8);
        if (((result33) & 0x3ff) == 0)
        {
            sub2->vf1();
        }
    }
    int value48 = -1;
    if (apThis->me0 != 0)
    {
        Object12* sub3 = (Object12*)&apThis->me0->m20;
        long result35 = _InterlockedDecrement((long*)&sub3->m8);
        if (((result35) & 0x3ff) == 0)
        {
            sub3->vf1();
        }
        value48 = result35;
    }
    FUN_140b325a0(apThis);
}
}   // namespace f4m_140bea2d0

// @f4 0x140bea920
namespace f4m_140bea920 {
struct FixedString
{
    const char* text;
};

struct InputEvent
{
    virtual ~InputEvent();
    virtual bool HasUserEvent() const;
    virtual const FixedString& GetUserEvent() const;
};

struct InputHandler;

struct InputHandlerDispatch
{
    void (*destroy)(InputHandler* handler);
    bool (*canProcess)(InputHandler* handler, InputEvent* event);
};

struct InputHandler
{
    const InputHandlerDispatch* dispatch;

    bool CanProcess(InputEvent* event)
    {
        return dispatch->canProcess(this, event);
    }
};

struct WorkbenchMenuBase
{
    std::aligned_storage<0x100, 8>::type menuState;
    InputHandler inputHandler;
    std::aligned_storage<0x1d9, 1>::type workbenchState;
    bool inputBlocked;
    bool inputSuspended;
};

const FixedString& FUN_140b10620();
bool FUN_14210f6f0(WorkbenchMenuBase* menu, InputEvent* event);

bool FUN_140bea920(WorkbenchMenuBase* menu, InputEvent* event)
{
    if (!menu->inputBlocked && !menu->inputSuspended)
    {
        const FixedString& rightStick = FUN_140b10620();
        const FixedString& userEvent = event->GetUserEvent();
        if (userEvent.text == rightStick.text ||
            FUN_14210f6f0(menu, event) ||
            menu->inputHandler.CanProcess(event))
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140bea920

// @f4 0x140bea9b0
namespace f4m_140bea9b0 {
extern unsigned char DAT_145a690f8[];

void FUN_140ae5bc0(void*, int);
void FUN_140ae5c10(void*);
void* FUN_140ae5ca0(void*);
void FUN_14210f550(void*);
uint8_t FUN_14210f680(void*);

void FUN_140bea9b0(void* object)
{
    FUN_14210f550(object);
    void* result = FUN_140ae5ca0(DAT_145a690f8);
    if (result != 0) {
        if (FUN_14210f680(object) != 0) {
            FUN_140ae5bc0(result, 0);
            return;
        }
        FUN_140ae5c10(result);
    }
}
}   // namespace f4m_140bea9b0

// @f4 0x140beaa10
namespace f4m_140beaa10 {
extern uint32_t DAT_146541f9c;

void FUN_140beaa10()
{
    DAT_146541f9c--;
}
}   // namespace f4m_140beaa10

// @f4 0x140beaa20
namespace f4m_140beaa20 {
void FUN_142110390(void*, const char*, int);

void FUN_140beaa20(void* apArg1)
{
    FUN_142110390(apArg1, "RegisterComponents", 0);
    FUN_142110390(apArg1, "PlaySound", 1);
    FUN_142110390(apArg1, "StartAnimation", 2);
    FUN_142110390(apArg1, "ConfirmBuild", 3);
    FUN_142110390(apArg1, "StartBuildConfirm", 4);
    FUN_142110390(apArg1, "CancelConfirm", 5);
    FUN_142110390(apArg1, "HideMenu", 6);
    FUN_142110390(apArg1, "SendTutorialEvent", 7);
    FUN_142110390(apArg1, "OnAlternateButton", 8);
}
}   // namespace f4m_140beaa20

// @f4 0x140beaaf0
namespace f4m_140beaaf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void FUN_14128a520(void*);

void FUN_140beaaf0(Object* apArg1)
{
    FUN_14128a520(&apArg1->m110);
}
}   // namespace f4m_140beaaf0

// @f4 0x140beafb0
namespace f4m_140beafb0 {
class TESForm;
class BGSSoundDescriptorForm;
class BSISoundDescriptor;
class BSAudioManager;
struct ExtraResolutionData;

struct BSSoundHandle {
    int32_t index;
    uint8_t subIndex;
    uint8_t subIndex_hi;
    uint16_t pad06;
};

extern "C" BGSSoundDescriptorForm* FUN_1400499f0(TESForm* component);
extern "C" BGSSoundDescriptorForm* FUN_140147050(TESForm* component, bool flag);
extern "C" BSAudioManager* FUN_141ac9a70();
extern "C" bool FUN_141aca5d0(BSAudioManager* manager, BSSoundHandle& handle, const BSISoundDescriptor* descriptor, float volume, int count, ExtraResolutionData* extra);
extern "C" void FUN_141ac8850(BSSoundHandle& handle, void (*callback)(void*, bool), void* data);
extern "C" bool FUN_141ac8040(BSSoundHandle& handle);
extern "C" void FUN_140bec530(void* data, bool completed);
extern uint8_t DAT_143783460;

class WorkbenchMenuBase {
public:
    void PlayCraftingUseSound(TESForm* apComponent, bool abIsFinalSound);
};

// src: PC_PDB_2019 0x140beafb0
void WorkbenchMenuBase::PlayCraftingUseSound(TESForm* apComponent, bool abIsFinalSound)
{
    BGSSoundDescriptorForm* sound = FUN_1400499f0(apComponent);
    if (!sound)
        sound = FUN_140147050(apComponent, true);
    if (!sound)
        return;

    BSSoundHandle soundHand;
    soundHand.index = -1;
    soundHand.subIndex = 0x0; soundHand.subIndex_hi = 0x0;

    BSISoundDescriptor* descriptor = sound ? reinterpret_cast<BSISoundDescriptor*>(reinterpret_cast<uint8_t*>(sound) + 0x20) : nullptr;

    BSAudioManager* manager = FUN_141ac9a70();
    FUN_141aca5d0(manager, soundHand, descriptor, 0.0f, 0x10, nullptr);

    if (abIsFinalSound)
        FUN_141ac8850(soundHand, FUN_140bec530, &DAT_143783460);
    FUN_141ac8040(soundHand);
}
}   // namespace f4m_140beafb0
