// src/f4staging/f4blk_1402a0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1402a4980
namespace f4m_1402a4980 {
template <class T> struct ArrayIterator {
  T *p;
  ArrayIterator(T *start) : p(start) {}
  T &operator*() const { return *p; }
  void operator++() { ++p; }
  bool operator!=(const ArrayIterator &other) const { return p != other.p; }
};
template <class T>
class TintArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  T *begin() const { return empty() ? 0 : static_cast<T *>(data); }
  T *end() const { return empty() ? 0 : static_cast<T *>(data) + size; }
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};

namespace BGSCharacterTint {
namespace Template {
class Entry;
class Groups;
}
struct FindContext {
  const uint16_t *id;
  Template::Entry **result;
};
struct FindFunctor {
  FindContext *context;
};
extern bool FUN_1402a8e00(const Template::Groups *self, FindFunctor *functor);

class Entry {
public:
  char header[0x10];
  uint16_t uniqueID;
  uint8_t value;
  char pad[5];
  uint32_t color;
  uint16_t colorIndex;
};

namespace Template {
class Entry {
public:
  virtual ~Entry();
  virtual float GetDefaultValue();
  char name[0x10];
  int slot;
  uint16_t uniqueID;
  uint8_t flags;
  bool IsPalette() const {
    int type = 0;
    if (slot >= 7)
      type = (slot >= 21) + 1;
    return type == 1;
  }
};

class ColorInfo {
public:
  char header[0x30];
  uint32_t color;
  char pad[0x0c];
  uint8_t flags;
  uint32_t GetColor() const { return (flags & 2) ? 0 : color; }
};

class ColorValue {
public:
  ColorInfo *info;
  char pad[8];
  uint16_t index;
};

class Palette : public Template::Entry {
public:
  char pad[0x10];
  TintArray<ColorValue> colors;
  uint32_t GetDefaultColor() const;
};

class Group {
public:
  char name[0x10];
  TintArray<Entry *> entries;
};

class Groups {
public:
  TintArray<Group *> groups;
  Entry *GetEntryByID(uint16_t ausID) const {
    const Groups *self = this;
    Entry *pret = 0;
    FindContext context = {&ausID, &pret};
    FindFunctor functor = {&context};
    FUN_1402a8e00(self, &functor);
    return pret;
  }
};
}

class Entries {
public:
  TintArray<Entry *> EntriesA;
  Entry *GetEntryByID(uint16_t ausID) const {
    Entry *pret = 0;
    ArrayIterator<Entry *> it(EntriesA.begin()), end(EntriesA.end());
    for (; it != end; ++it) {
      if ((*it)->uniqueID == ausID) {
        pret = *it;
        break;
      }
    }
    return pret;
  }
  void Add(Entry *apEntry, const Template::Groups *apSortTemplate);
  void RemoveAt(unsigned auiIndex);
  void SetEntryData(const Template::Groups &arTemplate, const uint16_t ausID,
                    float afValue, uint32_t auiColor);
};
}

extern uint32_t FUN_1402a63e0(void *self);
extern BGSCharacterTint::Entry *FUN_1402a5330(BGSCharacterTint::Template::Entry *arTemplate);
extern void FUN_1402a45b0(void *self, BGSCharacterTint::Entry *apEntry,
                          const BGSCharacterTint::Template::Groups *apSortTemplate);
extern void FUN_1402ab2b0(void *self, unsigned auiIndex);

extern const float DAT_142c48d60;
extern const float DAT_142c4b7a8;

using namespace BGSCharacterTint;

// src: PC_PDB_2019 0x1402a4980
void Entries::SetEntryData(const Template::Groups &arTemplate, const uint16_t ausID,
                           float afValue, uint32_t auiColor) {
  Template::Entry *pTemplateEntry = arTemplate.GetEntryByID(ausID);
  if (!pTemplateEntry)
    return;
  Entry *pEntry = GetEntryByID(ausID);

  Template::Palette *pPalette =
      pTemplateEntry->IsPalette() ? static_cast<Template::Palette *>(pTemplateEntry) : 0;
  bool bIsDefault;
  if (afValue == pTemplateEntry->GetDefaultValue()) {
    bIsDefault = true;
    if (pPalette && afValue > 0.0f)
      bIsDefault = auiColor == FUN_1402a63e0(pPalette);
  } else {
    bIsDefault = false;
  }

  if (!pEntry) {
    if (bIsDefault)
      return;
    pEntry = FUN_1402a5330(pTemplateEntry);
    FUN_1402a45b0(this, pEntry, &arTemplate);
    if (!pEntry)
      return;
  }

  if (!bIsDefault) {
    pEntry->value = (uint8_t)(((pTemplateEntry->flags & 1) > 0
                                   ? (afValue > 0.0f ? DAT_142c48d60 : 0.0f)
                                   : afValue) *
                              DAT_142c4b7a8);
    if (pPalette) {
      pEntry->color = auiColor;
      pEntry->colorIndex = 0xFFFF;
      ArrayIterator<Template::ColorValue> cv(pPalette->colors.begin()),
          cvEnd(pPalette->colors.end());
      for (; cv != cvEnd; ++cv) {
        if (cv.p->info && cv.p->info->GetColor() == auiColor) {
          pEntry->colorIndex = cv.p->index;
          break;
        }
      }
    }
  } else {
    unsigned index = 0xFFFFFFFF;
    for (unsigned i = 0; i < EntriesA.size && index == 0xFFFFFFFF; ++i) {
      if (EntriesA[i] == pEntry)
        index = i;
    }
    if (index < 0xFFFFFFFFu)
      FUN_1402ab2b0(this, index);
  }
}
}   // namespace f4m_1402a4980
