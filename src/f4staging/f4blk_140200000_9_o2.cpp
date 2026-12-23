// src/f4staging/f4blk_140200000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140209520
namespace f4m_140209520 {
struct SelectionOwner {
    char state[0x60];
    void *target;
};
struct SelectionEntry {
    char state[0x28];
    SelectionOwner *owner;
};
struct WorkshopState {
    char state[0xb1c];
    unsigned contextID;
};
struct WorkshopHighlightController;
extern unsigned short DAT_1458df5dc;
extern void *DAT_1459d6fb0;
extern WorkshopState *DAT_145aa4388;
extern unsigned DAT_1438cce04;
extern bool DAT_1436dbca8, DAT_1436dbc90;
extern float DAT_1436dbc48, DAT_1436dbc60, DAT_1436dbc78;
extern float DAT_1436dbcd8, DAT_1436dbcc0, DAT_1467230d0;
extern SelectionEntry *FUN_1401f8cd0(unsigned short, unsigned *);
extern void FUN_1428340f0(float, float, float);
extern void FUN_142834180();
extern void FUN_1401e82a0(bool);
extern void FUN_140208b30(WorkshopHighlightController *);

enum HighlightMode { Default, Alternate, Wire, Blue, DimmedWire, Yellow };

static inline void setBurstAmount(bool alternate) {
    DAT_1467230d0 = alternate ? DAT_1436dbcc0 : DAT_1436dbcd8;
}
static inline void setDefaultColor() {
    if (DAT_1436dbc90)
        FUN_1428340f0(.49f, .99f, .42f);
    else
        FUN_142834180();
}

void FUN_140209520(WorkshopHighlightController *controller) {
    void *target;
    {
        unsigned index = 0;
        SelectionEntry *entry = FUN_1401f8cd0(DAT_1458df5dc, &index);
        target = entry && entry->owner ? entry->owner->target : 0;
    }
    if (target == DAT_1459d6fb0) {
        HighlightMode mode = Wire;
        if (DAT_145aa4388->contextID != DAT_1438cce04)
            mode = Alternate;
        setBurstAmount(DAT_1436dbca8);
        switch (mode) {
        case Alternate:
            DAT_1467230d0 = DAT_1436dbca8 ? DAT_1436dbcd8 : DAT_1436dbcc0;
            // Fall through to the default color after reversing the outline setting.
        case Default:
            setDefaultColor();
            break;
        case Wire:
            FUN_1428340f0(DAT_1436dbc48, DAT_1436dbc60, DAT_1436dbc78);
            break;
        case DimmedWire:
            FUN_1428340f0(DAT_1436dbc48 - .1f, DAT_1436dbc60 - .1f, DAT_1436dbc78 - .1f);
            break;
        case Blue:
            FUN_1428340f0(.93f, .337f, .2157f);
            break;
        case Yellow:
            FUN_1428340f0(1.f, .843f, 0.f);
            break;
        default:
            FUN_142834180();
            break;
        }
        FUN_140208b30(controller);
    } else {
        FUN_1401e82a0(true);
        HighlightMode mode = Default;
        if (DAT_145aa4388->contextID != DAT_1438cce04)
            mode = Alternate;
        setBurstAmount(DAT_1436dbca8);
        switch (mode) {
        case Alternate:
            DAT_1467230d0 = DAT_1436dbca8 ? DAT_1436dbcd8 : DAT_1436dbcc0;
            // Fall through to the default color after reversing the outline setting.
        case Default:
            setDefaultColor();
            break;
        case Wire:
            FUN_1428340f0(DAT_1436dbc48, DAT_1436dbc60, DAT_1436dbc78);
            break;
        case DimmedWire:
            FUN_1428340f0(DAT_1436dbc48 - .1f, DAT_1436dbc60 - .1f, DAT_1436dbc78 - .1f);
            break;
        case Blue:
            FUN_1428340f0(.93f, .337f, .2157f);
            break;
        case Yellow:
            FUN_1428340f0(1.f, .843f, 0.f);
            break;
        default:
            FUN_142834180();
            break;
        }
    }
}
}   // namespace f4m_140209520
