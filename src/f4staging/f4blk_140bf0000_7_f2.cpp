// src/f4staging/f4blk_140bf0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <intrin.h>

// @f4 0x140bf7e60
namespace f4m_140bf7e60 {
// src: PC_PDB_2019 0x140bf7e60

extern const float DAT_142c48d60;
extern const float DAT_142c4b198;
extern const uint16_t DAT_1458df5dc;

struct MenuRowRecord
{
    float x;
    char pad0[4];
    float y;
    char pad1[12];
};

struct WorkshopDisplayState
{
    char pad0[0x310];
    float anchor;
    char pad1[0x14];
    MenuRowRecord rows[1];
};

struct ContextData
{
    char pad0[0x40];
    uint32_t formId;
};

struct BaseLoadedInventoryModel
{
    char pad0[0x44];
    uint32_t formId;
    uint16_t column;
    char pad1[2];
    uint16_t row;

    ~BaseLoadedInventoryModel();
};

struct RowPredicate
{
    WorkshopDisplayState* state;
    uint16_t* firstValue;
    ContextData** context;
};

void* FUN_1401f8cd0(unsigned int auiRow, unsigned int& auiOut);

bool FUN_140bf7e60(RowPredicate* self, BaseLoadedInventoryModel* aDisplayItem, uint16_t auiRow)
{
    WorkshopDisplayState* state = self->state;
    uint16_t first = *self->firstValue;

    float diff = state->anchor - DAT_142c48d60;
    uint16_t index = (uint16_t)((!(fabsf(diff) > DAT_142c4b198) ? 2u : 1u)
                                - DAT_1458df5dc + (uint32_t)auiRow);

    unsigned int auiOut = 0;
    FUN_1401f8cd0(auiRow, auiOut);

    uint16_t expected;
    if (auiRow == DAT_1458df5dc)
    {
        if (state->rows[index].y != 0.0f)
        {
            if (fabsf(state->rows[index].x) > DAT_142c4b198)
            {
                expected = 6;
            }
            else
            {
                expected = 5;
            }
        }
        else
        {
            expected = 5;
        }
    }
    else
    {
        expected = 5;
    }

    bool result;
    if (aDisplayItem->row == index &&
        aDisplayItem->column == (uint16_t)(expected - (uint16_t)auiOut + first) &&
        aDisplayItem->formId == (*self->context)->formId)
    {
        result = true;
    }
    else
    {
        result = false;
    }

    aDisplayItem->~BaseLoadedInventoryModel();
    return result;
}
}   // namespace f4m_140bf7e60

// @f4 0x140bf7f90
namespace f4m_140bf7f90 {
struct TESForm {
  char formFields[0x1a];
  unsigned char formType;
};
struct FormManager;
extern bool FUN_140153cc0(TESForm *);
extern FormManager *DAT_1458d0788;
extern void FUN_140d14a80(FormManager *, TESForm *);
struct SceneObject {
  void *methods;
  long references;
};
struct DisplayItem {
  TESForm *form;
  void *model;
  SceneObject *scene;
  void *geometry;
  void *controller;
  float translation[3], scale, tilt, unused, rotation;
  unsigned id;
  unsigned short column, index, row;
};
struct DisplaySlot : DisplayItem {
  void *displayState;
  void *itemData;
};
struct ItemDisplay {
  char menu[0x160];
  DisplaySlot *items;
  char settings[0x1a8];
  float scroll;
};
struct DisplayVisitor {
  ItemDisplay *display;
  unsigned *selected;
};
extern int FUN_1400431d0(char *, size_t, const char *, ...);
extern void FUN_140bf54e0(ItemDisplay *, void *, SceneObject *, unsigned,
                          unsigned, float);
extern void FUN_141289d20(DisplayItem *);
extern float DAT_143783540, DAT_1437835a8, DAT_145b5b6d0;
int FUN_140bf7f90(DisplayVisitor *visit, const DisplayItem &item) {
  char name[260] = "\0";
  FUN_1400431d0(name, sizeof(name), "Row%u_%02u", (unsigned)item.row,
                (unsigned)item.column);
  bool shifted = fabsf(visit->display->scroll) > 0.01f;
  unsigned row = item.row;
  if (((shifted && row < 3) || (!shifted && row < 2)) &&
      ((shifted && row > 1) || (!shifted && row > 0))) {
    unsigned selected = *visit->selected;
    if (selected != ~0u && visit->display->items[selected].id == item.id) {
      DisplayItem current;
      const DisplayItem &o = visit->display->items[selected];

      current.form = o.form;
      TESForm *sourceForm = o.form;
      if (sourceForm && FUN_140153cc0(sourceForm) &&
          sourceForm->formType == 0x30)
        FUN_140d14a80(DAT_1458d0788, sourceForm);
      current.model = o.model;
      current.scene = o.scene;
      SceneObject *instance = o.scene;
      if (instance)
        _InterlockedIncrement(&instance->references);
      current.scene = instance;
      current.geometry = o.geometry;
      current.controller = o.controller;
      current.translation[0] = o.translation[0];
      current.translation[1] = o.translation[1];
      current.translation[2] = o.translation[2];
      current.scale = o.scale;
      current.tilt = o.tilt;
      current.rotation = o.rotation;
      current.id = o.id;
      current.column = o.column;
      current.index = o.index;
      current.row = o.row;

      float period = DAT_143783540;
      float &rotation = visit->display->items[*visit->selected].rotation;
      rotation += DAT_145b5b6d0 * DAT_1437835a8;
      current.rotation = rotation;
      if (period >= 0) {
        if (current.rotation > period)
          current.rotation = fmodf(current.rotation, period);
        else if (current.rotation < 0)
          current.rotation = fmodf(current.rotation, period) + period;
      }
      FUN_140bf54e0(visit->display, current.model, current.scene, current.row,
                    current.column, current.rotation);
      FUN_141289d20(&current);
    } else
      FUN_140bf54e0(visit->display, item.model, item.scene, item.row,
                    item.column, item.rotation);
  }
  return 1;
}
}   // namespace f4m_140bf7f90
