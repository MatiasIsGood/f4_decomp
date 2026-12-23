// src/f4staging/f4blk_140150000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <string.h>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "TESForm.h"

// @f4 0x14015bb10
namespace f4m_14015bb10 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryManager {
  void FUN_141b0f450(unsigned *);
  void *FUN_141b0efd0(size_t, size_t, bool);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
struct MemoryScope {
  unsigned previous;
  MemoryScope() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 98; }
  void restore() { DAT_146a8c9c0 = previous; }
};
struct TESForm;
struct ContainerItemExtra;
struct LEVELED_OBJECT {
  TESForm *form;
  ContainerItemExtra *itemExtra;
  unsigned short count, level;
  signed char chanceNone;
  LEVELED_OBJECT() : form(0), itemExtra(0), count(1), level(1), chanceNone(0) {}
  ~LEVELED_OBJECT();
  static void *operator new[](size_t bytes) throw() {
    if (DAT_1438cce00 != 2)
      DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
    return DAT_1438cc980.FUN_141b0efd0(bytes, 0, false);
  }
  void FUN_140042ca0(unsigned);
};
// src: reasoned from leveled entries and script-added slot maintenance.
struct TESLeveledList {
  void *dispatch, *chanceGlobal, *keywordChances;
  LEVELED_OBJECT *leveledLists;
  LEVELED_OBJECT **scriptAddedLists;
  unsigned char scriptListCount, count;
  LEVELED_OBJECT *InsertLeveledEntry(unsigned short level, unsigned short amount,
                                signed char chanceNone, TESForm *form,
                                ContainerItemExtra *itemExtra);
};
LEVELED_OBJECT *TESLeveledList::InsertLeveledEntry(unsigned short level,
                                              unsigned short amount,
                                              signed char chanceNone,
                                              TESForm *form,
                                              ContainerItemExtra *itemExtra) {
  MemoryScope memory;
  unsigned char pos = 0;
  LEVELED_OBJECT *old = leveledLists;
  LEVELED_OBJECT *replacement = 0;
  if (old) {
    for (; pos < count; ++pos) {
      if (old[pos].level > level)
        break;
      if (!old[pos].form) {
        replacement = old;
        break;
      }
    }
  }
  if (!replacement)
    replacement = new LEVELED_OBJECT[count + 1];
  LEVELED_OBJECT *entry = &replacement[pos];
  entry->form = form;
  entry->level = level;
  entry->count = amount;
  entry->itemExtra = itemExtra;
  entry->chanceNone = chanceNone;
  if (replacement != old) {
    if (pos)
      memcpy_s(replacement, (count + 1) * sizeof(LEVELED_OBJECT), old,
               pos * sizeof(LEVELED_OBJECT));
    if (pos < count)
      memcpy_s(entry + 1, (count + 1) * sizeof(LEVELED_OBJECT), old + pos,
               (count - pos) * sizeof(LEVELED_OBJECT));
    for (unsigned i = 0; i < scriptListCount; ++i) {
      unsigned index =
          static_cast<unsigned>((reinterpret_cast<size_t>(scriptAddedLists[i]) -
                                 reinterpret_cast<size_t>(old)) /
                                sizeof(LEVELED_OBJECT));
      if (index >= pos)
        ++index;
      scriptAddedLists[i] = replacement + index;
    }
    memset(old, 0, count * sizeof(LEVELED_OBJECT));
    ++count;
    leveledLists = replacement;
    if (old)
      old->FUN_140042ca0(3);
  }
  memory.restore();
  return entry;
}
}   // namespace f4m_14015bb10

// @f4 0x14015bdb0
namespace f4m_14015bdb0 {
class Actor;
class TESGlobal;
class TESBoundObject;
class BGSKeyword;
class TESLeveledList;
struct INSTANCE_FILTER;
enum LeveledListAllBelowForce {};

extern unsigned short FUN_140d79e90(const Actor *self);
extern void FUN_141b10d00(BSTArrayBase *self);
extern void FUN_141b10fc0(BSTArrayBase *self);

extern void FUN_14015dac0(unsigned short aPlayerLevel, int &arTargetLevel, INSTANCE_FILTER &arOutInstanceFilter);

template <class T, class U>
struct BSTTuple {
    T first;
    U second;
};

typedef BSTArray<BSTTuple<BGSKeyword *, unsigned>, BSScrapArrayAllocator> KeywordArray;
extern bool FUN_14015e2b0(const KeywordArray *self, KeywordArray &dest);
extern void FUN_14015ea00(KeywordArray *self, const KeywordArray &other);

struct KeywordChances : KeywordArray {
    KeywordChances() {
        heap = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(this);
    }
    KeywordChances(const KeywordChances &other) { FUN_14015ea00(this, other); }
    KeywordChances &operator=(const KeywordChances &other) {
        FUN_14015e2b0(&other, *this);
        return *this;
    }
    ~KeywordChances() {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(unsigned auiReserve) {
        this->heap = 0;
        this->data = 0;
        this->capacity = 0;
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        this->InitialReserve(functor, auiReserve, sizeof(T));
    }
    ~BSScrapArray() {
        if (this->data) {
            T *pItem = static_cast<T *>(this->data);
            const unsigned count = this->size;
            for (unsigned i = 0; i < count; ++i, ++pItem)
                pItem->~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
    T &operator[](unsigned index) { return static_cast<T *>(this->data)[index]; }
    void PopBack() {
        (*this)[this->size - 1].~T();
        --this->size;
    }
};

class ContainerItemExtra {
public:
    ~ContainerItemExtra();

    TESForm *pOwnerForm;
    void *pOwnerGlobal;
    float fHealthMult;
};

struct INSTANCE_FILTER {
    INSTANCE_FILTER() : levelOverride(0), tierStartLevel(0), altLevelsPerTier(0), epic(false) {}
    INSTANCE_FILTER &operator=(const INSTANCE_FILTER &arOther) {
        levelOverride = arOther.levelOverride;
        tierStartLevel = arOther.tierStartLevel;
        altLevelsPerTier = arOther.altLevelsPerTier;
        keywordChances = arOther.keywordChances;
        epic = arOther.epic;
        return *this;
    }

    unsigned levelOverride;
    unsigned char tierStartLevel;
    unsigned char altLevelsPerTier;
    bool epic;
    KeywordChances keywordChances;
};

struct CALCED_OBJECT {
    TESBoundObject *object;
    const char *overrideName;
    int count;
    ContainerItemExtra itemExtra;
    INSTANCE_FILTER instanceFilter;
};

struct LEVELED_OBJECT {
    TESForm *pForm;
    ContainerItemExtra *pItemExtra;
    unsigned short sCount;
    unsigned short sLevel;
    unsigned char cChanceNone;
};

class TESGlobal : public TESForm {
public:
    char globalData[0x10];
    float value;
};

namespace BSRandom {
unsigned UnsignedInt(unsigned aMin, unsigned aMax);
unsigned UnsignedInt(unsigned aMax);
}

struct KeywordChanceApplier {
    INSTANCE_FILTER *pFilter;
};
extern void FUN_14015e4d0(KeywordChanceApplier *self, void *apKeywordChances);

class TESBoundObject : public TESForm {
public:
    char boundObjectData[0x48];
};

class TESLeveledList : public BaseFormComponent {
public:
    virtual unsigned char GetChanceNone();
    virtual bool GetMultCalc();
    virtual int GetMaxLevelDifference();
    virtual const char *GetOverrideName();

    void CalculateCurrentFormList(unsigned short asLevel, unsigned short asCount, BSScrapArray<CALCED_OBJECT> &arOutCont,
                                  LeveledListAllBelowForce aeAllBelowForce, bool abClampToPlayer,
                                  INSTANCE_FILTER *apInstanceFilter, const char *apOverrideName);
    static TESLeveledList *AddCalcedObject(BSScrapArray<CALCED_OBJECT> &arCont, TESBoundObject *apObject, int aiCount,
                                           const ContainerItemExtra *apExtra, const INSTANCE_FILTER *apInstanceFilter,
                                           const char *apOverrideName);
    TESGlobal *GetSpecialGlobal() const;

protected:
    void CalculateCurrentForm(unsigned short asLevel, TESForm *&apOutForm, unsigned short &asOutCount,
                              ContainerItemExtra *&apOutExtra, INSTANCE_FILTER &arOutInstanceFilter, bool abRecurse,
                              LeveledListAllBelowForce aeAllBelowForce, bool abEpicLoot, bool abClampToPlayer);

    TESGlobal *pChanceGlobal;
    void *pKeywordChanceA;
    LEVELED_OBJECT *pLeveledListA;
    LEVELED_OBJECT **pScriptAddedListA;
    unsigned char ucScriptListCount;
    unsigned char ucBaseListCount;
    unsigned char cChanceNone;
    unsigned char cLLFlags;
    unsigned char cMaxUseAllCount;
};

class TESLevItem : public TESBoundObject, public TESLeveledList {
};

class TESLevCharacter : public TESBoundObject, public TESLeveledList {
};
class TESLevSpell : public TESBoundObject, public TESLeveledList {
};
static inline TESLeveledList *GetLeveledList(TESForm *apForm) {
    int eType = apForm->cFormType;
    if (eType == 0x2e)
        return &static_cast<TESLevCharacter &>(*apForm);
    else if (eType == 0x38)
        return &static_cast<TESLevItem &>(*apForm);
    else if (eType == 0x55)
        return &static_cast<TESLevSpell &>(*apForm);
    return 0;
}

extern Actor *DAT_145aa4388;

// src: PC_PDB_2019 0x14015bdb0
void TESLeveledList::CalculateCurrentFormList(unsigned short asLevel, unsigned short asCount,
                                              BSScrapArray<CALCED_OBJECT> &arOutCont,
                                              LeveledListAllBelowForce aeAllBelowForce, bool abClampToPlayer,
                                              INSTANCE_FILTER *apInstanceFilter, const char *apOverrideName) {
    if (asLevel < 1)
        asLevel = 1;
    if (asCount == 0)
        return;

    INSTANCE_FILTER localfilter;
    INSTANCE_FILTER *instancefilter = apInstanceFilter ? apInstanceFilter : &localfilter;
    BSScrapArray<CALCED_OBJECT> tempcalcA(16);
    if (!apOverrideName || !*apOverrideName)
        apOverrideName = GetOverrideName();

    if (GetMultCalc()) {
        for (int i = 0; i < asCount; ++i) {
            TESForm *pcalcform = 0;
            unsigned short uscalccount = 0;
            ContainerItemExtra *pcalcextra = 0;
            INSTANCE_FILTER localfilter2;
            localfilter2 = *instancefilter;
            CalculateCurrentForm(asLevel, pcalcform, uscalccount, pcalcextra, localfilter2, false, aeAllBelowForce, false,
                                 abClampToPlayer);
            if (pcalcform && uscalccount) {
                unsigned short count = uscalccount;
                TESForm *form = pcalcform;
                TESLeveledList *pList = GetLeveledList(form);
                if (pList) {
                    pList->CalculateCurrentFormList(asLevel, count, tempcalcA, aeAllBelowForce, abClampToPlayer,
                                                    &localfilter2, apOverrideName);
                } else if (form->IsBoundObject()) {
                    TESLeveledList *pAdded = AddCalcedObject(tempcalcA, static_cast<TESBoundObject *>(form),
                                                             count, pcalcextra, &localfilter2, apOverrideName);
                    if (pAdded)
                        pAdded->CalculateCurrentFormList(asLevel, count, tempcalcA, aeAllBelowForce,
                                                         abClampToPlayer, &localfilter2, 0);
                }
            }
        }
    } else {
        {
            TESForm *pcalcform = 0;
            unsigned short uscalccount = 0;
            ContainerItemExtra *pcalcextra = 0;
            // The flag test follows initialization. The other path reuses all three output slots.
            if (cLLFlags & 4)
                goto useAll;

            CalculateCurrentForm(asLevel, pcalcform, uscalccount, pcalcextra, *instancefilter, false, aeAllBelowForce,
                                 false, abClampToPlayer);
            if (pcalcform && uscalccount) {
                unsigned short count = uscalccount;
                TESForm *form = pcalcform;
                TESLeveledList *pList = GetLeveledList(form);
                if (pList) {
                    pList->CalculateCurrentFormList(asLevel, count, tempcalcA, aeAllBelowForce, abClampToPlayer,
                                                    instancefilter, apOverrideName);
                } else if (form->IsBoundObject()) {
                    // The single draw checks the virtual predicate again before adding the form.
                    form->IsBoundObject();
                    TESLeveledList *pAdded = AddCalcedObject(tempcalcA, static_cast<TESBoundObject *>(form),
                                                             count, pcalcextra, instancefilter, apOverrideName);
                    if (pAdded)
                        pAdded->CalculateCurrentFormList(asLevel, count, tempcalcA, aeAllBelowForce,
                                                         abClampToPlayer, instancefilter, 0);
                }
            }
        }
        // Both paths join at the count loop, skipping the chance roll after a single draw.
        goto scaleCounts;

    useAll:
        {
            unsigned char ucChanceNone = GetChanceNone();
            if (BSRandom::UnsignedInt(0, 100) >= ucChanceNone) {
                {
                    KeywordChanceApplier applier;
                    applier.pFilter = instancefilter;
                    FUN_14015e4d0(&applier, pKeywordChanceA);
                }
                TESGlobal *pSpecial = GetSpecialGlobal();
                if (pSpecial) {
                    int itargetlevel = asLevel;
                    unsigned uiRoll = BSRandom::UnsignedInt(100);
                    unsigned short usPlayerLevel = FUN_140d79e90(DAT_145aa4388);
                    if (uiRoll < static_cast<unsigned>(pSpecial->value)) {
                        FUN_14015dac0(usPlayerLevel, itargetlevel, *instancefilter);
                        instancefilter->epic = true;
                        asLevel = static_cast<unsigned short>(itargetlevel);
                    }
                }
                LEVELED_OBJECT *pList = pLeveledListA;
                if (pList) {
                    unsigned uiAdded = 0;
                    for (unsigned char i = 0; i < ucBaseListCount; ++i) {
                        if (asLevel < pList[i].sLevel)
                            continue;
                        if (pList[i].cChanceNone && BSRandom::UnsignedInt(0, 100) <= pList[i].cChanceNone)
                            continue;
                        TESForm *pForm = pList[i].pForm;
                        unsigned short usCount = pList[i].sCount;
                        ContainerItemExtra *pExtra = pList[i].pItemExtra;
                        if (pForm && usCount) {
                            TESLeveledList *pSubList = 0;
                            int type = pForm->cFormType;
                            if (type == 0x2e)
                                pSubList = &static_cast<TESLevCharacter &>(*pForm);
                            else if (type == 0x38)
                                pSubList = &static_cast<TESLevItem &>(*pForm);
                            else if (type == 0x55)
                                pSubList = &static_cast<TESLevSpell &>(*pForm);
                            unsigned uiOldSize = tempcalcA.size;
                            if (pSubList) {
                                INSTANCE_FILTER localfilter2(*instancefilter);
                                pSubList->CalculateCurrentFormList(asLevel, usCount, tempcalcA, aeAllBelowForce,
                                                                   abClampToPlayer, &localfilter2, apOverrideName);
                            } else if (pForm->IsBoundObject()) {
                                instancefilter->levelOverride = asLevel;
                                TESLeveledList *pAdded =
                                    AddCalcedObject(tempcalcA, static_cast<TESBoundObject *>(pForm), usCount, pExtra,
                                                    instancefilter, apOverrideName);
                                if (pAdded) {
                                    INSTANCE_FILTER localfilter2(*instancefilter);
                                    pAdded->CalculateCurrentFormList(asLevel, usCount, tempcalcA, aeAllBelowForce,
                                                                     abClampToPlayer, &localfilter2, 0);
                                }
                            }
                            if (uiOldSize < tempcalcA.size) {
                                uiAdded += tempcalcA.size - uiOldSize;
                                if (cMaxUseAllCount && uiAdded >= cMaxUseAllCount) {
                                    while (tempcalcA.size > cMaxUseAllCount)
                                        tempcalcA.PopBack();
                                    i = ucBaseListCount;
                                }
                            }
                        }
                    }
                }
            }
        }

    scaleCounts:
        for (unsigned i = 0; i < tempcalcA.size; ++i)
            tempcalcA[i].count *= asCount;
    }
    for (unsigned i = 0; i < tempcalcA.size; ++i)
        AddCalcedObject(arOutCont, tempcalcA[i].object, tempcalcA[i].count, &tempcalcA[i].itemExtra,
                        &tempcalcA[i].instanceFilter, tempcalcA[i].overrideName);
}
}   // namespace f4m_14015bdb0
