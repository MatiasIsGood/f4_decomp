#include <stddef.h>

class TESForm {
public:
  virtual ~TESForm();
};
class SpellItem : public TESForm {};
class TESLevSpell : public TESForm {};
class TESShout : public TESForm {};
class BGSLoadGameBuffer;
extern unsigned FUN_140d06dc0(BGSLoadGameBuffer *);
extern bool FUN_140d06bc0(BGSLoadGameBuffer *, unsigned &);
extern TESForm *FUN_140152c90(unsigned);
class BGSLoadGameBuffer {
public:
  template <class T> T *LoadForm() {
    unsigned formID = 0;
    FUN_140d06bc0(this, formID);
    return dynamic_cast<T *>(FUN_140152c90(formID));
  }
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
public:
  char bufferState[0x40];
  unsigned changeFlags;
  bool HasChange(unsigned bit) const { return ((changeFlags >> bit) & 1) != 0; }
};
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
inline MemoryManager *SpellMemory() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}
extern void FUN_140021bd0(void *);
extern void *FUN_140042ee0(size_t);
enum FormAllocation { formArray };
inline void *operator new[](size_t bytes, FormAllocation) {
  return FUN_140042ee0(bytes);
}
enum SpellAllocation { spellArray };
inline void *operator new[](size_t bytes, SpellAllocation) {
  return FUN_141b0efd0(SpellMemory(), bytes, 0, false);
}
inline void FreeSpellArray(void *block) {
  FUN_141b0f2e0(SpellMemory(), block, false);
}
class BaseFormComponent {
public:
  virtual ~BaseFormComponent();
};
class TESSpellList : public BaseFormComponent {
public:
  struct SpellData {
    SpellItem **spells;
    TESLevSpell **leveledSpells;
    TESShout **shouts;
    unsigned spellCount, leveledSpellCount, shoutCount;
  };
  SpellData *pSpellData;
  void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x140167e20
void TESSpellList::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
  if (!apLoadGameBuffer->HasChange(4))
    return;
  unsigned count = FUN_140d06dc0(apLoadGameBuffer);
  if (!count) {
    if (pSpellData) {
      FUN_140021bd0(pSpellData->spells);
      pSpellData->spells = 0;
      pSpellData->spellCount = 0;
    }
  } else {
    if (count != pSpellData->spellCount) {
      FUN_140021bd0(pSpellData->spells);
      pSpellData->spells = new (formArray) SpellItem *[count];
      pSpellData->spellCount = count;
    }
    for (unsigned i = 0; i < count; ++i) {
      SpellItem *&slot = pSpellData->spells[i];
      slot = apLoadGameBuffer->LoadForm<SpellItem>();
    }
  }
  count = FUN_140d06dc0(apLoadGameBuffer);
  if (!count) {
    if (pSpellData) {
      FreeSpellArray(pSpellData->leveledSpells);
      pSpellData->leveledSpells = 0;
      pSpellData->leveledSpellCount = 0;
    }
  } else {
    if (count != pSpellData->leveledSpellCount) {
      FreeSpellArray(pSpellData->leveledSpells);
      pSpellData->leveledSpells = new (spellArray) TESLevSpell *[count];
      pSpellData->leveledSpellCount = count;
    }
    for (unsigned i = 0; i < count; ++i) {
      TESLevSpell *&slot = pSpellData->leveledSpells[i];
      slot = apLoadGameBuffer->LoadForm<TESLevSpell>();
    }
  }
  count = FUN_140d06dc0(apLoadGameBuffer);
  if (!count) {
    if (pSpellData) {
      FreeSpellArray(pSpellData->shouts);
      pSpellData->shouts = 0;
      pSpellData->shoutCount = 0;
    }
  } else {
    if (count != pSpellData->shoutCount) {
      FreeSpellArray(pSpellData->shouts);
      pSpellData->shouts = new (spellArray) TESShout *[count];
      pSpellData->shoutCount = count;
    }
    for (unsigned i = 0; i < count; ++i) {
      TESShout *&slot = pSpellData->shouts[i];
      slot = apLoadGameBuffer->LoadForm<TESShout>();
    }
  }
}
