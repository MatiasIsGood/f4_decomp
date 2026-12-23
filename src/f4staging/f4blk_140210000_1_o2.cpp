// src/f4staging/f4blk_140210000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"

// @f4 0x140211870
namespace f4m_140211870 {
struct Object;
struct Local8;

struct Object
{
	char pad00[0x100];
	unsigned __int64 u100;
};

struct Local8
{
	char pad00[0x8];
};

extern unsigned char DAT_1458df615;
extern unsigned __int64 DAT_1458dff40;
void FUN_140226860(unsigned __int64, void*, unsigned __int64);
void FUN_1401f5d40(Object*);

void FUN_140211870(Object* apThis)
{
	Local8 kLocal8;
	if (apThis)
	{
	if (DAT_1458df615)
	{
	FUN_140226860(apThis->u100, &kLocal8, DAT_1458dff40);
	FUN_1401f5d40(apThis);
	DAT_1458df615 = 0;
	}
	}
}
}   // namespace f4m_140211870

// @f4 0x140211bf0
namespace f4m_140211bf0 {
uint64_t FUN_14006b2a0(uint64_t);
uint64_t FUN_1401f5a40(uint64_t, uint64_t);
uint64_t FUN_140211cf0(uint64_t, uint64_t, uint32_t, uint32_t, uint64_t);
uint64_t FUN_140225810(uint64_t, uint64_t);

uint32_t FUN_140211bf0(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState2 localState2;
    uint64_t localState3;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value121 = *reinterpret_cast<const uint64_t*>(value61);
    if (!((value121 == 0) || ((static_cast<uint8_t>(((*reinterpret_cast<const uint32_t*>(value121 + 0x10)) >> 5)) & 1) != 0))) {
        localState3 = arg2;
        const uint64_t callResult431 = FUN_14006b2a0(value121);
        const uint64_t value481 = *reinterpret_cast<const uint64_t*>(callResult431 + 0xc10);
        const uint64_t value551 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value581 = *reinterpret_cast<const uint64_t*>(value551);
        const uint64_t value661 = localState3;
        const uint64_t callResult751 = FUN_1401f5a40(value661, (value481 == value581) ? static_cast<uint64_t>(0) : value581);
        if (!(static_cast<uint8_t>(callResult751) == 0)) {
            const uint64_t value841 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            *reinterpret_cast<uint8_t*>(value841) = 1;
            const uint64_t value911 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
            const uint64_t value951 = localState3;
            localState1.value1 = value911;
            const uint64_t value1051 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
            localState1.value2 = value1051;
            const uint64_t value1141 = *reinterpret_cast<const uint64_t*>(value951 + 0x60);
            if ((value1141 == 0) || ((*reinterpret_cast<const uint8_t*>(value1141 + 0x1a)) != 0x5e)) {
                FUN_140211cf0(reinterpret_cast<uintptr_t>(&localState1), value951, 0, 0, value1141);
            } else {
                localState2.value1 = reinterpret_cast<uintptr_t>(&localState1);
                localState2.value2 = reinterpret_cast<uintptr_t>(&localState3);
                FUN_140225810(value1141, reinterpret_cast<uintptr_t>(&localState2));
            }
        }
    }
    return 1;
}
}   // namespace f4m_140211bf0

// @f4 0x140211ea0
namespace f4m_140211ea0 {
struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct FormRegistry;
struct FormOwner;
void FUN_140211cf0(FormRegistry* registry, FormOwner* owner, TESForm* typed, FormOwner* source, TESForm* other);

struct RegisterFormFunctor {
    uint32_t FUN_140211ea0(TESForm* form);

    FormRegistry* registry;
    FormOwner** owner;
};

// Registers the form under the matching slot.
uint32_t RegisterFormFunctor::FUN_140211ea0(TESForm* form) {
    if (form->formType == 4) {
        FUN_140211cf0(registry, *owner, form, *owner, 0);
    } else {
        FUN_140211cf0(registry, *owner, 0, *owner, form);
    }
    return 1;
}
}   // namespace f4m_140211ea0

// @f4 0x140211ef0
namespace f4m_140211ef0 {
struct TESForm;
struct WorkshopChildren : BSTArrayHeapAllocator, BSTArrayBase {};
extern const char *FUN_1401599b0(TESForm *);
extern int FUN_1404b07c0(TESForm *, TESForm *);
struct BGSConstructibleObject {
  char recordData[0x60];
  TESForm *createdItem;
  struct BGSKeyword *benchKeyword;
  unsigned short numConstructed;
  unsigned short workshopPriority;
};
struct WorkshopMenuNode {
  TESForm *filterKeyword;
  WorkshopMenuNode *parent;
  WorkshopChildren children;
  BGSConstructibleObject *recipe, *sourceFormListRecipe;
  TESForm *form;

  void copyName(char (&buffer)[1024]) const {
    if (recipe) {
      const char *name = FUN_1401599b0(recipe->createdItem);
      if (name && *name) {
        TESForm *item = recipe->createdItem;
        strcpy_s(buffer, sizeof(buffer), FUN_1401599b0(item));
      }
    } else if (form)
      strcpy_s(buffer, sizeof(buffer), FUN_1401599b0(form));
    else if (filterKeyword)
      strcpy_s(buffer, sizeof(buffer), FUN_1401599b0(filterKeyword));
  }
};
int FUN_140211ef0(void *, const WorkshopMenuNode &left,
                  const WorkshopMenuNode &right) {
  TESForm *a =
      left.sourceFormListRecipe ? left.sourceFormListRecipe->createdItem : 0;
  TESForm *b =
      right.sourceFormListRecipe ? right.sourceFormListRecipe->createdItem : 0;
  int comparison = 0;
  if (a != b) {
    if (a && b) {
      unsigned short y = right.sourceFormListRecipe->workshopPriority,
                     x = left.sourceFormListRecipe->workshopPriority;
      if (x < y)
        return -1;
      comparison = x > y;
      if (!comparison) {
        const char *first = FUN_1401599b0(a);
        const char *second = FUN_1401599b0(b);
        if (!first || !*first)
          return -1;
        if (!second || !*second)
          return 1;
        comparison = strcmp(first, second);
      }
    } else {
      unsigned short x = left.recipe->workshopPriority,
                     y = right.recipe->workshopPriority;
      if (x < y)
        return -1;
      comparison = x > y;
    }
  } else if (a) {
    int x = FUN_1404b07c0(a, left.form);
    int y = FUN_1404b07c0(b, right.form);
    if (x < y)
      return -1;
    comparison = x > y;
  }
  if (comparison)
    return comparison;
  if (left.recipe && right.recipe) {
    unsigned x = left.recipe->workshopPriority,
             y = right.recipe->workshopPriority;
    if (x < y)
      return -1;
    if (x > y)
      return 1;
  }
  char first[1024] = "\0";
  left.copyName(first);
  char second[1024] = "\0";
  right.copyName(second);
  return strncmp(first, second, sizeof(first));
}
}   // namespace f4m_140211ef0
