// src/f4staging/f4blk_1404c0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1404c0240
namespace f4m_1404c0240 {
struct CurveKey {
  float time, value;
  void set(float t, float v) {
    time = t;
    value = v;
  }
};
struct KeyBlock {
  CurveKey keys[32];
  KeyBlock *next;
};
struct KeyList;
extern KeyBlock *FUN_141b138a0(KeyList *, unsigned long long);
struct KeyIterator {
  CurveKey *key;
  KeyBlock *block;
  KeyIterator(CurveKey *k, KeyBlock *b) : key(k), block(b) {}
  KeyIterator(const KeyIterator &it) : key(it.key), block(it.block) {}
  CurveKey *operator->() const { return key; }
};
extern CurveKey *FUN_1404c1880(KeyList *);
struct KeyList {
  void *allocator;
  KeyBlock *first, **link, *last, *spare;
  CurveKey *next, *beginKey;
  unsigned size;

  KeyBlock *acquireBlock() {
    KeyBlock *block = spare;
    if (block)
      spare = block->next;
    else
      block = FUN_141b138a0(this, sizeof(KeyBlock));
    return block;
  }
  KeyBlock *appendBlock() {
    KeyBlock *block = acquireBlock();
    if (block) {
      block->next = 0;
      *link = block;
      link = &block->next;
      return block;
    }
    return 0;
  }
  CurveKey *reserveKey() {
    if (!last || next == last->keys + 32) {
      KeyBlock *block = appendBlock();
      last = block;
      next = block ? block->keys : 0;
      if (!beginKey)
        beginKey = next;
    }
    ++size;
    return next++;
  }

  KeyIterator end() const {
    CurveKey *k = next;
    if (last && k >= last->keys + 32 && last->next)
      k = last->next->keys;
    return KeyIterator(k, 0);
  }
  KeyIterator begin() const {
    return beginKey == next ? end() : KeyIterator(first ? beginKey : 0, first);
  }
};
struct Envelope {
  char header[8];
  float attackStart, attackEnd, releaseStart, releaseEnd;
  unsigned char attack[4], release[4];
};
extern float DAT_1459d9c28;
void FUN_1404c0240(const Envelope &shape, KeyList &keys) {
  if (CurveKey *key = FUN_1404c1880(&keys))
    key->set(0.0f, 1.0f);
  if (shape.attackEnd != 0.0f) {
    float initial = shape.attack[0] * 0.01f;
    keys.begin()->value = initial;
    float start = shape.attackStart;
    if (start != 0.0f) {
      if (CurveKey *key = FUN_1404c1880(&keys))
        key->set(start, initial);
    }
    float step = (shape.attackEnd - shape.attackStart) * 0.25f;
    float time = shape.attackStart + step;
    const unsigned char *value = shape.attack + 1;
    for (int i = 0; i < 3; ++i, time += step) {
      float level = *value * 0.01f;
      if (CurveKey *key = FUN_1404c1880(&keys))
        key->set(time, level);
      ++value;
    }
    float end = shape.attackEnd;
    if (CurveKey *key = FUN_1404c1880(&keys))
      key->set(end, 1.0f);
  }
  float release = shape.releaseStart;
  if (release != shape.attackEnd) {
    if (CurveKey *key = FUN_1404c1880(&keys))
      key->set(release, 1.0f);
  }
  float step = (shape.releaseEnd - shape.releaseStart) * 0.25f;
  float time = shape.releaseStart + step;
  const unsigned char *value = shape.release;
  for (int i = 0; i < 3; ++i, time += step) {
    float level = *value * 0.01f;
    if (CurveKey *key = keys.reserveKey())
      key->set(time, level);
    ++value;
  }
  float finalValue = shape.release[3] * 0.01f;
  float end = shape.releaseEnd;
  if (CurveKey *key = keys.reserveKey())
    key->set(end, finalValue);
  if (finalValue > 0.0f && DAT_1459d9c28 > shape.releaseEnd) {
    float endTime = DAT_1459d9c28;
    if (CurveKey *key = FUN_1404c1880(&keys))
      key->set(endTime, finalValue);
  }
}
}   // namespace f4m_1404c0240

// @f4 0x1404c05d0
namespace f4m_1404c05d0 {
struct CurveKey {
  float position, value;
};
struct KeyPage {
  CurveKey keys[32];
  KeyPage *next;
};
struct KeyIterator {
  CurveKey *key;
  KeyPage *page;
  KeyIterator(CurveKey *value, KeyPage *owner) : key(value), page(owner) {}
  void operator++() {
    ++key;
    if (key >= page->keys + 32) {
      page = page->next;
      if (page)
        key = page->keys;
    }
  }
};
struct CurveKeyQueue {
  void *allocator;
  KeyPage *head;
  KeyPage **appendLink;
  KeyPage *tail;
  void *spare;
  CurveKey *back;
  CurveKey *front;
  unsigned size;
  void FUN_141b13830();
  void FUN_1404c0e50();
  CurveKeyQueue() {
    FUN_141b13830();
    head = 0;
    appendLink = &head;
    tail = 0;
    spare = 0;
    back = 0;
    front = 0;
    size = 0;
  }
  KeyIterator end() const {
    CurveKey *last = back;
    if (tail && last >= tail->keys + 32 && tail->next)
      last = tail->next->keys;
    return KeyIterator(last, 0);
  }
  KeyIterator begin() const {
    return front == back ? end() : KeyIterator(head ? front : 0, head);
  }
};
struct AttenuationCurve {
  virtual ~AttenuationCurve();
  virtual void reset() = 0;
  virtual void fillKeys(CurveKeyQueue &) const = 0;
  float start, fullStart, fullEnd, end;
  unsigned char levels[8];
  float FUN_1404c05d0(float distance) const;
};
float AttenuationCurve::FUN_1404c05d0(float distance) const {
  float result = 0.00001f;
  if (fullStart != 0.0f && distance <= start)
    return levels[0] * 0.01f;
  if (distance >= end)
    return levels[7] * 0.01f;
  if (distance >= fullStart && distance <= fullEnd)
    return 1.0f;
  CurveKeyQueue keys;
  fillKeys(keys);
  bool found = false;
  KeyIterator current = keys.begin();
  ++current;
  KeyIterator previous = keys.begin();
  for (; !found && current.key != keys.end().key; ++current, ++previous) {
    if (current.key->position >= distance) {
      float fraction = (distance - previous.key->position) /
                       (current.key->position - previous.key->position);
      result = fraction * (current.key->value - previous.key->value) +
               previous.key->value;
      found = true;
    }
  }
  keys.FUN_1404c0e50();
  return result;
}
}   // namespace f4m_1404c05d0

// @f4 0x1404c0ac0
namespace f4m_1404c0ac0 {
extern float DAT_142c49180;
extern float DAT_142c4b1a0;

namespace {
struct DynamicAttenuationCharacteristicsDataType {
    float fFadeInStart;
    float fFadeInEnd;
    float fFadeOutStart;
    float fFadeOutEnd;
    uint8_t ucFadeInCurveA[4];
    uint8_t ucFadeOutCurveA[4];
};

// src: PC_PDB_2019 0x1404c0ac0
void SetupDoubleFade(DynamicAttenuationCharacteristicsDataType& arNewData, float afMin, float afMax,
                     unsigned char aucFadeIn, unsigned char aucFadeOut)
{
    float threshold = DAT_142c49180;
    float value = afMax - afMin;
    if (value <= threshold)
        value = threshold;
    value *= DAT_142c4b1a0;

    DynamicAttenuationCharacteristicsDataType* data = &arNewData;
    data->fFadeInStart = afMin;
    data->fFadeInEnd = value + afMin;
    data->fFadeOutStart = value + afMin;
    data->fFadeOutEnd = afMax;

    unsigned char fadeIn = aucFadeIn;
    unsigned char fadeOut = aucFadeOut;

    data->ucFadeInCurveA[0] = 0;
    data->ucFadeInCurveA[1] = static_cast<unsigned char>(fadeIn >> 1);
    data->ucFadeInCurveA[2] = fadeIn;
    data->ucFadeInCurveA[3] = static_cast<unsigned char>(fadeIn + static_cast<unsigned char>((100 - static_cast<int>(fadeIn)) / 2));

    data->ucFadeOutCurveA[0] = static_cast<unsigned char>(100 - static_cast<unsigned char>((100 - static_cast<int>(fadeOut)) / 2));
    data->ucFadeOutCurveA[1] = fadeOut;
    data->ucFadeOutCurveA[2] = static_cast<unsigned char>(fadeOut >> 1);
    data->ucFadeOutCurveA[3] = 0;
}
}
}   // namespace f4m_1404c0ac0
