// src/f4staging/f4blk_140ba0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140bab530
namespace f4m_140bab530 {
// src: RTTI (.?AVRobotModMenu@@, a workbench menu); fields from this function; slot 62 refreshes it
class RobotModMenuView {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();

    uint8_t unk008[0x508];
    uint8_t valueType;   // 510 (a movie value's type)
};

extern bool DAT_1437599b1;      // a refresh is waiting on FUN_1409ecef0
extern bool DAT_1437599b0;      // a refresh is pending
extern float DAT_143759a28;     // the last frame time
void FUN_140b17fe0(RobotModMenuView* menu, float time);   // the base menu's update
bool FUN_1409ecef0();                                    // whether loading is still in progress
void FUN_140bacd80(RobotModMenuView* menu);              // the delayed refresh

// src: RTTI (slot 4 of RobotModMenu's vtable); the function's name is not known. Runs the base update, the delayed
// refresh once loading is done, the pending refresh (slot 62) once the movie value is set, and keeps the frame time.
void FUN_140bab530(RobotModMenuView* menu, float time)
{
    FUN_140b17fe0(menu, time);
    if (DAT_1437599b1 && !FUN_1409ecef0()) {
        DAT_1437599b1 = false;
        FUN_140bacd80(menu);
    }
    if ((menu->valueType & 0x8f) && DAT_1437599b0) {
        menu->v62();
        DAT_1437599b0 = false;
    }
    DAT_143759a28 = time;
}
}   // namespace f4m_140bab530

// @f4 0x140babba0
namespace f4m_140babba0 {
void FUN_1409ed740(void*);
void FUN_140baab90(void*);

void FUN_140babba0(void* apArg1)
{
    FUN_1409ed740(apArg1);
    FUN_140baab90(apArg1);
}
}   // namespace f4m_140babba0

// @f4 0x140babdc0
namespace f4m_140babdc0 {
// RobotModMenu control-menu handler (virtual function slot 63). src: RTTI class RobotModMenu.
struct RobotModMenu {
    virtual void vtableSlot0();
    virtual void vtableSlot1();
    virtual void vtableSlot2();
    virtual void vtableSlot3();
    virtual void vtableSlot4();
    virtual void vtableSlot5();
    virtual void vtableSlot6();
    virtual void vtableSlot7();
    virtual void vtableSlot8();
    virtual void vtableSlot9();
    virtual void vtableSlot10();
    virtual void vtableSlot11();
    virtual void vtableSlot12();
    virtual void vtableSlot13();
    virtual void vtableSlot14();
    virtual void vtableSlot15();
    virtual void vtableSlot16();
    virtual void vtableSlot17();
    virtual void vtableSlot18();
    virtual void vtableSlot19();
    virtual void vtableSlot20();
    virtual void vtableSlot21();
    virtual void vtableSlot22();
    virtual void vtableSlot23();
    virtual void vtableSlot24();
    virtual void vtableSlot25();
    virtual void vtableSlot26();
    virtual void vtableSlot27();
    virtual void vtableSlot28();
    virtual void vtableSlot29();
    virtual void vtableSlot30();
    virtual void vtableSlot31();
    virtual void vtableSlot32();
    virtual void vtableSlot33();
    virtual void vtableSlot34();
    virtual void vtableSlot35();
    virtual void vtableSlot36();
    virtual void vtableSlot37();
    virtual void vtableSlot38();
    virtual void vtableSlot39();
    virtual void vtableSlot40();
    virtual void vtableSlot41();
    virtual void vtableSlot42();
    virtual void vtableSlot43();
    virtual void vtableSlot44();
    virtual void vtableSlot45();
    virtual void vtableSlot46();
    virtual void vtableSlot47();
    virtual void vtableSlot48();
    virtual void vtableSlot49();
    virtual void vtableSlot50();
    virtual void vtableSlot51();
    virtual void vtableSlot52();
    virtual void vtableSlot53();
    virtual void vtableSlot54();
    virtual void vtableSlot55();
    virtual void vtableSlot56();
    virtual void vtableSlot57();
    virtual void vtableSlot58();
    virtual void vtableSlot59();
    virtual void vtableSlot60();
    virtual void vtableSlot61();
    // vtable offset 0x1f0 (slot index 62).
    virtual void refreshMenuState();
};

bool FUN_1409ecef0(RobotModMenu* menu);
void FUN_140baab90(RobotModMenu* menu);
void FUN_140b203e0(RobotModMenu* menu);

extern uint8_t DAT_1437599b0;

void FUN_140babdc0(RobotModMenu* menu)
{
    if (!FUN_1409ecef0(menu))
    {
        if (DAT_1437599b0)
        {
            menu->refreshMenuState();
            DAT_1437599b0 = 0;
        }
        FUN_140baab90(menu);
        FUN_140b203e0(menu);
    }
}
}   // namespace f4m_140babdc0
