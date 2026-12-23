// src/f4staging/f4blk_142810000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14281b0f0
namespace f4m_14281b0f0 {
struct SceneObject {
  char objectState[0x108];
  unsigned flags;
  bool hidden() const { return (flags & 1) != 0; }
};
struct SceneBatch {
  SceneObject **items;
  unsigned capacity, allocation;
  unsigned size;
};
struct SceneGroup;
struct BatchCullProcess;
struct CullMethods {
  void *inherited[25];
  void (*add)(BatchCullProcess *, SceneObject *);
  void (*begin)(BatchCullProcess *, SceneGroup *, SceneObject *, unsigned);
};
struct BatchCullProcess {
  CullMethods *methods;
  char processState[0x190];
  bool useVirtual;
  void FUN_141cce490(SceneGroup *, SceneObject *);
  void FUN_141cce2e0(SceneObject *);
};
void FUN_14281b0f0(SceneGroup *group, SceneBatch *batch,
                   BatchCullProcess *process, bool skipHidden) {
  if (!group)
    return;
  unsigned count = batch->size;
  if (count) {
    if (process->useVirtual) {
      if (skipHidden) {
        if (!batch->items[0]->hidden())
          process->methods->begin(process, group, batch->items[0], 0);
        unsigned last = count - 1;
        for (unsigned i = 1; i < last; ++i) {
          SceneObject *object = batch->items[i];
          if (!object->hidden())
            process->methods->add(process, object);
        }
        if (count > 1) {
          if (!batch->items[last]->hidden())
            process->methods->add(process, batch->items[last]);
        }
      } else {
        process->methods->begin(process, group, batch->items[0], 0);
        unsigned last = count - 1;
        for (unsigned i = 1; i < last; ++i) {
          SceneObject *object = batch->items[i];
          process->methods->add(process, object);
        }
        if (count > 1) {
          process->methods->add(process, batch->items[last]);
        }
      }
    } else {
      if (skipHidden) {
        if (!batch->items[0]->hidden())
          process->FUN_141cce490(group, batch->items[0]);
        unsigned last = count - 1;
        for (unsigned i = 1; i < last; ++i) {
          SceneObject *object = batch->items[i];
          if (!object->hidden())
            process->FUN_141cce2e0(object);
        }
        if (count > 1) {
          if (!batch->items[last]->hidden())
            process->FUN_141cce2e0(batch->items[last]);
        }
      } else {
        process->FUN_141cce490(group, batch->items[0]);
        unsigned last = count - 1;
        for (unsigned i = 1; i < last; ++i) {
          SceneObject *object = batch->items[i];
          process->FUN_141cce2e0(object);
        }
        if (count > 1) {
          process->FUN_141cce2e0(batch->items[last]);
        }
      }
    }
  }
}
}   // namespace f4m_14281b0f0

// @f4 0x14281b340
namespace f4m_14281b340 {
extern float DAT_142c48d60;
extern uint8_t DAT_146541ef0;
extern void* DAT_146721ae0;

void FUN_141d215c0(void* locator, void* config, void* passThrough, float minValue, float maxValue);
void FUN_1427d7000(void* target);

class Target_14281b340 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void* unk140(void* config);
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void* unk178();
};

void* FUN_14281b340(void* config, Target_14281b340* target, void* passThrough)
{
    if (config != 0)
    {
        FUN_141d215c0(&DAT_146541ef0, config, passThrough, 0.0f, DAT_142c48d60);
        DAT_146721ae0 = config;
        FUN_1427d7000(target);
        target->unk140(config);
        target->unk170();
    }
    return target->unk178();
}
}   // namespace f4m_14281b340
