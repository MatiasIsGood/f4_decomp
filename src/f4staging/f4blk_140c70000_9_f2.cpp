// src/f4staging/f4blk_140c70000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140c79ea0
namespace f4m_140c79ea0 {
class ActiveEffect;
class PeakValueModifierEffect;
class BGSKeyword;
struct EffectSlot {
  ActiveEffect *ptr;
  ActiveEffect *get() const { return ptr; }
  operator ActiveEffect *() const { return ptr; }
};
struct EffectSetting {
  char formAndData[0xd0];
  unsigned archetype;
};
extern EffectSetting *FUN_140c4eb80(const ActiveEffect *);
extern BGSKeyword *FUN_14006fd30(const EffectSetting *);
extern float FUN_140c4eb90(const ActiveEffect *);
extern void FUN_140c50190(ActiveEffect *, float);
struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct EffectIterator {
  EffectSlot *current;
  EffectIterator(EffectSlot *p) : current(p) {}
  EffectIterator(const EffectIterator &rhs) : current(rhs.current) {}
  EffectIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const EffectIterator &rhs) const { return current != rhs.current; }
  EffectSlot &operator*() const { return *current; }
};
struct ActiveEffectList {
  EffectArray entries;
  unsigned char iterating;
  EffectIterator begin() const {
    EffectSlot *p;
    if (!entries.size)
      p = 0;
    else
      p = static_cast<EffectSlot *>(entries.data);
    return EffectIterator(p);
  }
  EffectIterator end() const {
    EffectSlot *p;
    if (!entries.size)
      p = 0;
    else
      p = static_cast<EffectSlot *>(entries.data) + entries.size;
    return EffectIterator(p);
  }
};
struct MagicTarget {
  struct Methods {
    void *lifecycle[7];
    ActiveEffectList *(*GetActiveEffectList)(MagicTarget *);
  } *methods;
};
class ActiveEffect {
public:
  virtual ~ActiveEffect();
  long refCount;
  char controllerAndSpell[76];
  MagicTarget *pTarget;
  char sourceAndDuration[36];
  unsigned uiFlags;
  char conditions[16];
  bool hasFlag(unsigned bit) const { return (uiFlags >> bit) & 1; }
};
class ValueModifierEffect : public ActiveEffect {
public:
  void *pWhichActorValue;
  float fLastAVDelta;
};
template <class T> struct EffectPointer {
  T *ptr;
  template <class U> void assign(U *const &value) {
    if (value != ptr) {
      T *old = ptr;
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
  }
};
class PeakValueModifierEffect : public ValueModifierEffect {
public:
  EffectPointer<ActiveEffect> spNext;
  void FindListPosition();
};

struct PositionVisitor {
  PeakValueModifierEffect *&pinsertAfter;
  PeakValueModifierEffect *&poldHead;
  PeakValueModifierEffect *self;
  void consider(PeakValueModifierEffect *effect) const {
    float magnitude = fabsf(FUN_140c4eb90(effect));
    if (magnitude > fabsf(FUN_140c4eb90(self)) &&
        (!pinsertAfter || magnitude < fabsf(FUN_140c4eb90(pinsertAfter))))
      pinsertAfter = effect;
    if (effect->hasFlag(10))
      poldHead = effect;
  }
  bool matches(PeakValueModifierEffect *effect) const {
    BGSKeyword *keyword = FUN_14006fd30(FUN_140c4eb80(effect));
    return keyword && keyword == FUN_14006fd30(FUN_140c4eb80(self)) &&
           self->pWhichActorValue == effect->pWhichActorValue;
  }
  void operator()(const EffectSlot &entry) const {
    if (!entry)
      return;
    PeakValueModifierEffect *effect = FUN_140c4eb80(entry)->archetype == 34
                                          ? static_cast<PeakValueModifierEffect *>(entry.get())
                                          : 0;
    if (!effect)
      return;
    if (!matches(effect))
      return;
    consider(effect);
  }
};

// src: PC_PDB_2019 0x140c79ea0
void PeakValueModifierEffect::FindListPosition() {
  if (!pTarget)
    return;
  PeakValueModifierEffect *pinsertAfter = 0;
  PeakValueModifierEffect *poldHead = 0;
  PositionVisitor visit = {pinsertAfter, poldHead, this};
  ActiveEffectList *list = pTarget->methods->GetActiveEffectList(pTarget);
  if (list) {
    unsigned char &depth = list->iterating;
    ++depth;
    EffectIterator start = list->begin();
    EffectIterator &it = start;
    const EffectIterator end = list->end();
    for (; it != end; ++it)
      visit(*it);
    --depth;
  }
  if (pinsertAfter) {
    ActiveEffect *next = pinsertAfter->spNext.ptr;
    pinsertAfter->spNext.assign(this);
    spNext.assign(next);
  } else {
    uiFlags |= 0x400;
    if (poldHead) {
      poldHead->uiFlags &= ~0x400u;
      FUN_140c50190(poldHead, 0.0f);
      spNext.assign(poldHead);
    }
  }
}
}   // namespace f4m_140c79ea0
