// src/f4staging/f4blk_140b00000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b0a090
namespace f4m_140b0a090 {
struct VObject {
    virtual void Unk_00(int);
};
struct VObject2 {
    virtual void Unk_00(int);
};
struct VObject3 {
    virtual void Unk_00(int);
};
struct VObject4 {
    virtual void Unk_00(int);
};
struct VObject5 {
    virtual void Unk_00(int);
};
struct VObject6 {
    virtual void Unk_00(int);
};
struct VObject7 {
    virtual void Unk_00(int);
};

extern unsigned char DAT_142b57d10[];
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142cb9d28[];
extern unsigned char DAT_142d1b0f0[];
extern unsigned char DAT_142d1b138[];
extern unsigned char DAT_142d1b248[];
extern unsigned char DAT_142d1b298[];
extern unsigned char DAT_142d1b2b0[];
extern int DAT_1438cce04;
extern __int64 DAT_1458d0898;
extern __int64 DAT_1458d0ac8;
extern unsigned char DAT_1458d4170[];
extern int DAT_1458d4178;
extern __int64 DAT_1459da210;
extern unsigned char DAT_145a670e0[];
void FUN_1405d3ad0(__int64, __int64);
__int64 FUN_140a4fea0();
void FUN_140a9cd20(__int64);
void FUN_140aa1470(__int64, unsigned char);
void FUN_140ae2030(__int64);
void FUN_140ae5ad0(__int64);
__int64 FUN_140ae5ca0(__int64);
void FUN_140aed4c0(__int64);
void FUN_140b10920(__int64, __int64);
void FUN_140b325a0(__int64);
void FUN_14128a280(__int64);
void FUN_14128a6a0(__int64);
void FUN_141b10fc0(__int64);
void FUN_141b111f0(__int64);
void FUN_141b11250(__int64);
void FUN_141b25e20(__int64);
void FUN_141b28690(__int64, int);
void FUN_141b41d40(__int64, __int64);
void FUN_141b41ed0(__int64, __int64);
__int64 FUN_14204c930();
void FUN_14204cb90(__int64, __int64, int);
void FUN_142936bcc(__int64);

void FUN_140b0a090(__int64 obj)
{
    *(__int64*)obj = (__int64)DAT_142d1b138;
    *(__int64*)((char*)obj + 0x10) = (__int64)DAT_142d1b248;
    *(__int64*)((char*)obj + 0xe0) = (__int64)DAT_142d1b298;
    *(__int64*)((char*)obj + 0xe8) = (__int64)DAT_142d1b2b0;
    __int64 value = DAT_1459da210;
    FUN_141b28690(value, 3);
    __int64 value2 = obj + 416;
    FUN_140b10920(value2, obj + 224);
    __int64 value3 = obj + 544;
    FUN_140b10920(value3, obj + 224);
    __int64 value4 = DAT_1458d0898;
    FUN_1405d3ad0(value4 + 24, obj + 232);
    FUN_140aed4c0(value2);
    FUN_140aed4c0(value3);
    FUN_140ae2030(FUN_140a4fea0());
    FUN_14128a6a0(obj + 672);
    unsigned int value5 = DAT_1458d4178;
    if (((unsigned char)value5 & 1) == 0) {
        DAT_1458d4178 = value5 | 1;
        FUN_141b41d40((__int64)DAT_1458d4170, (__int64)DAT_142c4bb83);
        FUN_142936bcc((__int64)DAT_142b57d10);
    }
    FUN_141b41ed0(obj + 864, (__int64)DAT_1458d4170);
    __int64 value6 = FUN_140ae5ca0((__int64)DAT_145a670e0);
    if (value6 != 0) {
        FUN_140ae5ad0(value6);
    }
    *(int*)((char*)obj + 0x428) = (unsigned int)DAT_1438cce04;
    __int64 value7 = DAT_1458d0ac8;
    FUN_14204cb90(value7, FUN_14204c930(), 3);
    FUN_141b25e20(obj + 1044);
    if (*(__int64*)((char*)obj + 0x3f8) != 0) {
        FUN_141b111f0(obj + 1016);
        *(int*)((char*)obj + 0x408) = 0;
    }
    FUN_141b10fc0(obj + 1032);
    FUN_141b11250(obj + 1016);
    if (*(__int64*)((char*)obj + 0x3e0) != 0) {
        FUN_141b111f0(obj + 992);
        *(int*)((char*)obj + 0x3f0) = 0;
    }
    FUN_141b10fc0(obj + 1008);
    FUN_141b11250(obj + 992);
    FUN_14128a280(obj + 672);
    FUN_140aa1470(value3 + 96, 1);
    FUN_141b10fc0(value3 + 112);
    FUN_141b11250(value3 + 96);
    FUN_140a9cd20(value3);
    FUN_140aa1470(value2 + 96, 1);
    FUN_141b10fc0(value2 + 112);
    FUN_141b11250(value2 + 96);
    FUN_140a9cd20(value2);
    __int64 ptr = *(__int64*)((char*)obj + 0x198);
    if (ptr != 0) {
        *(__int64*)ptr;
        ((VObject*)ptr)->Unk_00(1);
    }
    __int64 ptr2 = *(__int64*)((char*)obj + 0x190);
    if (ptr2 != 0) {
        *(__int64*)ptr2;
        ((VObject2*)ptr2)->Unk_00(1);
    }
    __int64 ptr3 = *(__int64*)((char*)obj + 0x188);
    if (ptr3 != 0) {
        *(__int64*)ptr3;
        ((VObject3*)ptr3)->Unk_00(1);
    }
    __int64 ptr4 = *(__int64*)((char*)obj + 0x180);
    if (ptr4 != 0) {
        *(__int64*)ptr4;
        ((VObject4*)ptr4)->Unk_00(1);
    }
    __int64 ptr5 = *(__int64*)((char*)obj + 0x178);
    if (ptr5 != 0) {
        *(__int64*)ptr5;
        ((VObject5*)ptr5)->Unk_00(1);
    }
    __int64 ptr6 = *(__int64*)((char*)obj + 0x170);
    if (ptr6 != 0) {
        *(__int64*)ptr6;
        ((VObject6*)ptr6)->Unk_00(1);
    }
    __int64 ptr7 = *(__int64*)((char*)obj + 0x168);
    if (ptr7 != 0) {
        *(__int64*)ptr7;
        ((VObject7*)ptr7)->Unk_00(1);
    }
    *(__int64*)((char*)obj + 0xe8) = (__int64)DAT_142cb9d28;
    *(__int64*)((char*)obj + 0xe0) = (__int64)DAT_142d1b0f0;
    FUN_140b325a0(obj);
}
}   // namespace f4m_140b0a090

// @f4 0x140b0a800
namespace f4m_140b0a800 {
struct Object;

struct Object
{
    uint8_t pad0[0x2a0];
    unsigned char m8; // +0x8
};

void FUN_14128a520(void*);

void FUN_140b0a800(Object* apArg1)
{
    FUN_14128a520(&apArg1->m8);
}
}   // namespace f4m_140b0a800

// @f4 0x140b0a820
namespace f4m_140b0a820 {
struct FrameUpdate_140b0a820 {
    float elapsed;
    float reserved;
};

struct BarterMenuState_140b0a820 { char unknown; };
extern const float DAT_1437815e0;
extern float DAT_145a670b4;
void FUN_14128bf60(BarterMenuState_140b0a820* state, const FrameUpdate_140b0a820& update);

class GameMenuBase {
    char unknown[0x2a0];
public:
    void AdvanceMovie(float elapsed, unsigned frame);
};

struct BarterMenu : GameMenuBase {
    BarterMenuState_140b0a820 state;

    void FUN_140b0a820(float elapsed, unsigned frame);
};

void BarterMenu::FUN_140b0a820(float elapsed, unsigned frame)
{
    AdvanceMovie(elapsed, frame);
    DAT_145a670b4 = elapsed;
    FrameUpdate_140b0a820 update = { DAT_1437815e0 * elapsed, 0.0f };
    FUN_14128bf60(&state, update);
}
}   // namespace f4m_140b0a820

// @f4 0x140b0a880
namespace f4m_140b0a880 {
void FUN_142110390(char*, const char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b0a880(char* arg0)
{
    FUN_142110390(arg0, "PlaySound", 0);
    FUN_142110390(arg0, "transferItem", 1);
    FUN_142110390(arg0, "onIntroAnimComplete", 2);
    FUN_142110390(arg0, "show3D", 3);
    FUN_142110390(arg0, "exitMenu", 4);
    FUN_142110390(arg0, "takeAllItems", 5);
    FUN_142110390(arg0, "getItemValue", 6);
    FUN_142110390(arg0, "updateItemPickpocketInfo", 7);
    FUN_142110390(arg0, "getSelectedItemEquippable", 8);
    FUN_142110390(arg0, "getSelectedItemEquipped", 9);
    FUN_142110390(arg0, "toggleSelectedItemEquipped", 0xA);
    FUN_142110390(arg0, "confirmInvest", 0xB);
    FUN_142110390(arg0, "sendXButton", 0xC);
    FUN_142110390(arg0, "sendYButton", 0xD);
    FUN_142110390(arg0, "updateSortButtonLabel", 0xF);
    FUN_142110390(arg0, "sortItems", 0x10);
    FUN_142110390(arg0, "inspectItem", 0x11);
}
}   // namespace f4m_140b0a880

// @f4 0x140b0aa00
namespace f4m_140b0aa00 {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint64_t FUN_140b10620(void);
extern uint64_t FUN_14210f6f0(uint64_t, uint64_t);

uint8_t FUN_140b0aa00(int64_t argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t *value2;
  char value3;

  if ((*(char *)(argument1 + 0x41d) != '\0') || (*(char *)(argument1 + 0x41c) != '\0')) {
    return 0;
  }
  value1 = (int64_t *)FUN_140b10620();
  value2 = (int64_t *)((Callback1R)(*(uint64_t *)(*argument2 + 0x10)))((uint64_t)(argument2));
  if ((*value2 == *value1) || (value3 = (char)(FUN_14210f6f0((uint64_t)(argument1), (uint64_t)(argument2))), value3 != '\0')) {
    return 1;
  }
  return 0;
}
}   // namespace f4m_140b0aa00

// @f4 0x140b0af60
namespace f4m_140b0af60 {
class ContainerMenuBase {
public:
    class ItemSorter {
    public:
        enum SORT_ON_FIELD {
            SOF_COUNT = 7
        };

        void IncrementSort();

        SORT_ON_FIELD CurrentSortA[14];
        unsigned int CurrentTab;
    };
};

// Mask per CurrentTab index (initialized data in .dataapr): 0xffffffff, 2, 4, 8, 0x200, 0x400, 0x800, 0x1000, ...
extern unsigned int DAT_14377d260[];

static inline unsigned int GetSortFieldTabMask(ContainerMenuBase::ItemSorter::SORT_ON_FIELD aeField) {
    unsigned int uiMask = 0;
    switch (aeField) {
    case 0:
    case 5:
    case 6:
        uiMask = 0xFFFFFFFF;
        break;
    case 1:
        uiMask = 6;
        break;
    case 2:
    case 4:
        uiMask = 2;
        break;
    }
    return uiMask;
}

// src: PC_PDB_2019 0x140b0af60
void ContainerMenuBase::ItemSorter::IncrementSort() {
    unsigned int uiNewSort = SOF_COUNT;
    unsigned int uiField = CurrentSortA[CurrentTab];
    do {
        uiField = (uiField + 1) % SOF_COUNT;
        if ((GetSortFieldTabMask(static_cast<SORT_ON_FIELD>(uiField)) & DAT_14377d260[CurrentTab]) > 0) {
            uiNewSort = uiField;
        }
    } while (uiNewSort == SOF_COUNT);
    CurrentSortA[CurrentTab] = static_cast<SORT_ON_FIELD>(uiNewSort);
}
}   // namespace f4m_140b0af60
