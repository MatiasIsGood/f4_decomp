// src/f4staging/f4blk_140bf0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140bf66b0
namespace f4m_140bf66b0 {
// WorkshopMenu::FXWorkshopMenu constructor (src: RTTI vtable and the clip name strings): builds the
// shader-effect menu base, installs the vtables, looks up every effect clip of the workshop menu,
// sets two default effect values on them and registers them in the effect list.

struct ShaderTarget;

// The menu's movie view that owns the effect clips.
struct ShaderMovieView {
    void* movie;
    char viewState[0x40];
};

void FUN_140bfb370(ShaderMovieView* view, ShaderTarget** target, const char* path);
void FUN_140bfb1c0(ShaderMovieView* view, ShaderTarget** target, const char* path);
void FUN_140bfb6d0(ShaderMovieView* view, ShaderTarget** target, const char* path);
void FUN_140bfb760(ShaderMovieView* view, ShaderTarget** target, const char* path);
void FUN_140bfb250(ShaderMovieView* view, ShaderTarget** target, const char* path);
void FUN_140bfb2e0(ShaderMovieView* view, ShaderTarget** target, const char* path);
void FUN_140bfb640(ShaderMovieView* view, ShaderTarget** target, const char* path);
void FUN_140bfb5b0(ShaderMovieView* view, ShaderTarget** target, const char* path);
void FUN_140bfb400(ShaderMovieView* view, ShaderTarget** target, const char* path);
void FUN_140bfaf80(ShaderMovieView* view, ShaderTarget** target, const char* path);
void FUN_140bfb010(ShaderMovieView* view, ShaderTarget** target, const char* path);
void FUN_140bfb490(ShaderMovieView* view, ShaderTarget** target, const char* path);
void FUN_140bfb7f0(ShaderMovieView* view, ShaderTarget** target, const char* path);
void FUN_140bfb520(ShaderMovieView* view, ShaderTarget** target, const char* path);
void FUN_140bfb910(ShaderMovieView* view, ShaderTarget** target, const char* path);
void FUN_140bfb130(ShaderMovieView* view, ShaderTarget** target, const char* path);
void FUN_140bfb880(ShaderMovieView* view, ShaderTarget** target, const char* path);
void FUN_140bfb0a0(ShaderMovieView* view, ShaderTarget** target, const char* path);
void FUN_1420f1c20(ShaderTarget* target, int32_t mode, float value);
void FUN_1420f1d90(ShaderTarget* target, int32_t mode, float value);

typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> TargetAllocator;

struct ShaderTargetArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Push(ShaderTarget* target) {
        TargetAllocator allocator(&heap);
        const uint32_t index = base.AddUninitialized(allocator, heap.capacity, sizeof(ShaderTarget*));
        new (static_cast<ShaderTarget**>(heap.data) + index) ShaderTarget*(target);
    }
};

extern const void* DAT_142d28e78[];
extern const void* DAT_142d28e90[];

struct FXWorkshopMenu {
    const void** vtable;
    ShaderMovieView view;
    const void** eventVtable;
    char eventState[0x38];
    ShaderTargetArray effects;
    uint32_t effectsReserved;

    ShaderTarget* happyBarBackground1;  // 0xb0
    ShaderTarget* happyBarBackground2;  // 0xb8
    ShaderTarget* happyBarBackground3;  // 0xc0
    ShaderTarget* happyBarBackground4;  // 0xc8
    ShaderTarget* happyBarBackground5;  // 0xd0
    ShaderTarget* happyBarBackground6;  // 0xd8
    ShaderTarget* happyBarBackground7;  // 0xe0
    ShaderTarget* happyBarBackground8;  // 0xe8
    ShaderTarget* buttonBackground;  // 0xf0
    ShaderTarget* iconBackgroundClip;  // 0xf8
    ShaderTarget* requirementsListBackground;  // 0x100
    ShaderTarget* happinessPeopleBase;  // 0x108
    ShaderTarget* happinessFoodBase;  // 0x110
    ShaderTarget* happinessWaterBase;  // 0x118
    ShaderTarget* happinessPowerBase;  // 0x120
    ShaderTarget* happinessSafetyBase;  // 0x128
    ShaderTarget* happinessBedsBase;  // 0x130
    ShaderTarget* happyValueText;  // 0x138
    ShaderTarget* happyLabelText;  // 0x140
    ShaderTarget* happyIcon;  // 0x148
    ShaderTarget* happyArrow;  // 0x150
    ShaderTarget* happinessSizeBase;  // 0x158
    ShaderTarget* happinessBarBrackets;  // 0x160
    ShaderTarget* requirementsBase;  // 0x168
    ShaderTarget* itemNameBase;  // 0x170
    ShaderTarget* selectionBracket;  // 0x178
    ShaderTarget* builtItemCountText;  // 0x180
    ShaderTarget* newRecipeIcon;  // 0x188
    ShaderTarget* iconCardBaseIconBackgroundClip;  // 0x190
    ShaderTarget* producesIcons;  // 0x198
    ShaderTarget* requiresIcon1;  // 0x1a0
    ShaderTarget* requiresIcon2;  // 0x1a8
    ShaderTarget* assignmentIcon;  // 0x1b0
    ShaderTarget* rowBrackets;  // 0x1b8
    ShaderTarget* displayPathBase;  // 0x1c0
    ShaderTarget* perkPanel0;  // 0x1c8
    ShaderTarget* perkPanel1;  // 0x1d0
    ShaderTarget* descriptionBase;  // 0x1d8
    ShaderTarget* iconBackground;  // 0x1e0
};

void FUN_1420f1770(FXWorkshopMenu* menu);

FXWorkshopMenu* FUN_140bf66b0(FXWorkshopMenu* menu) {
    FUN_1420f1770(menu);
    menu->vtable = DAT_142d28e78;
    menu->eventVtable = DAT_142d28e90;
    ShaderMovieView* view = &menu->view;
    FUN_140bfb370(view, &menu->happyBarBackground1, "HappyBarBackground1_mc");
    FUN_140bfb370(view, &menu->happyBarBackground2, "HappyBarBackground2_mc");
    FUN_140bfb370(view, &menu->happyBarBackground3, "HappyBarBackground3_mc");
    FUN_140bfb370(view, &menu->happyBarBackground4, "HappyBarBackground4_mc");
    FUN_140bfb370(view, &menu->happyBarBackground5, "HappyBarBackground5_mc");
    FUN_140bfb370(view, &menu->happyBarBackground6, "HappyBarBackground6_mc");
    FUN_140bfb370(view, &menu->happyBarBackground7, "HappyBarBackground7_mc");
    FUN_140bfb370(view, &menu->happyBarBackground8, "HappyBarBackground8_mc");
    FUN_140bfb1c0(view, &menu->buttonBackground, "ButtonBackground_mc");
    FUN_140bfb6d0(view, &menu->iconBackgroundClip, "IconCardBase_mc.IconBackgroundClip_mc");
    FUN_140bfb760(view, &menu->requirementsListBackground, "RequirementsBase_mc.RequirementsListBackground_mc");
    FUN_140bfb370(view, &menu->happinessPeopleBase, "HappinessPeopleBase_mc");
    FUN_140bfb250(view, &menu->happinessFoodBase, "HappinessFoodBase_mc");
    FUN_140bfb2e0(view, &menu->happinessWaterBase, "HappinessWaterBase_mc");
    FUN_140bfb2e0(view, &menu->happinessPowerBase, "HappinessPowerBase_mc");
    FUN_140bfb370(view, &menu->happinessSafetyBase, "HappinessSafetyBase_mc");
    FUN_140bfb250(view, &menu->happinessBedsBase, "HappinessBedsBase_mc");
    FUN_140bfb640(view, &menu->happyValueText, "HappinessHappyBase_mc.HappyValue_tf");
    FUN_140bfb640(view, &menu->happyLabelText, "HappinessHappyBase_mc.HappyLabel_tf");
    FUN_140bfb5b0(view, &menu->happyIcon, "HappinessHappyBase_mc.HappyIcon_mc");
    FUN_140bfb640(view, &menu->happyArrow, "HappinessHappyBase_mc.HappyArrow_mc");
    FUN_140bfb250(view, &menu->happinessSizeBase, "HappinessSizeBase_mc");
    FUN_140bfb400(view, &menu->happinessBarBrackets, "HappinessBarBrackets_mc");
    FUN_140bfb1c0(view, &menu->requirementsBase, "RequirementsBase_mc");
    FUN_140bfaf80(view, &menu->itemNameBase, "ItemNameBase_mc");
    FUN_140bfb1c0(view, &menu->selectionBracket, "SelectionBracket_mc");
    FUN_140bfb2e0(view, &menu->builtItemCountText, "BuiltItemCountText_mc");
    FUN_140bfb010(view, &menu->newRecipeIcon, "NewRecipeIcon_mc");
    FUN_140bfb6d0(view, &menu->iconCardBaseIconBackgroundClip, "IconCardBase_mc.IconBackgroundClip_mc");
    FUN_140bfb490(view, &menu->producesIcons, "IconCardBase_mc.ProducesIcons_mc");
    FUN_140bfb7f0(view, &menu->requiresIcon1, "IconCardBase_mc.RequirementIcons_mc.RequiresIcon1_mc");
    FUN_140bfb7f0(view, &menu->requiresIcon2, "IconCardBase_mc.RequirementIcons_mc.RequiresIcon2_mc");
    FUN_140bfb520(view, &menu->assignmentIcon, "IconCardBase_mc.AssignmentIcon_mc");
    FUN_140bfb910(view, &menu->rowBrackets, "RowBrackets_mc");
    FUN_140bfb130(view, &menu->displayPathBase, "DisplayPathBase_mc");
    FUN_140bfb880(view, &menu->perkPanel0, "PerkPanel0_mc");
    FUN_140bfb880(view, &menu->perkPanel1, "PerkPanel1_mc");
    FUN_140bfb130(view, &menu->descriptionBase, "DescriptionBase_mc");
    FUN_140bfb0a0(view, &menu->iconBackground, "IconBackground_mc");
    FUN_1420f1c20(menu->happyBarBackground1, 1, 1.0f);
    FUN_1420f1c20(menu->happyBarBackground2, 1, 1.0f);
    FUN_1420f1c20(menu->happyBarBackground3, 1, 1.0f);
    FUN_1420f1c20(menu->happyBarBackground4, 1, 1.0f);
    FUN_1420f1c20(menu->happyBarBackground5, 1, 1.0f);
    FUN_1420f1c20(menu->happyBarBackground6, 1, 1.0f);
    FUN_1420f1c20(menu->happyBarBackground7, 1, 1.0f);
    FUN_1420f1c20(menu->happyBarBackground8, 1, 1.0f);
    FUN_1420f1c20(menu->buttonBackground, 1, 1.0f);
    FUN_1420f1c20(menu->iconBackgroundClip, 1, 1.0f);
    FUN_1420f1c20(menu->requirementsListBackground, 1, 1.0f);
    FUN_1420f1c20(menu->perkPanel0, 1, 1.0f);
    FUN_1420f1c20(menu->perkPanel1, 1, 1.0f);
    FUN_1420f1c20(menu->descriptionBase, 1, 1.0f);
    FUN_1420f1c20(menu->iconBackground, 1, 1.0f);
    FUN_1420f1d90(menu->requirementsBase, 2, 1.0f);
    FUN_1420f1d90(menu->itemNameBase, 2, 1.0f);
    FUN_1420f1d90(menu->selectionBracket, 2, 1.0f);
    FUN_1420f1d90(menu->builtItemCountText, 2, 1.0f);
    FUN_1420f1d90(menu->newRecipeIcon, 2, 1.0f);
    FUN_1420f1d90(menu->requiresIcon1, 2, 1.0f);
    FUN_1420f1d90(menu->requiresIcon2, 2, 1.0f);
    FUN_1420f1d90(menu->assignmentIcon, 2, 1.0f);
    FUN_1420f1d90(menu->iconCardBaseIconBackgroundClip, 2, 1.0f);
    FUN_1420f1d90(menu->producesIcons, 2, 1.0f);
    FUN_1420f1d90(menu->rowBrackets, 2, 1.0f);
    FUN_1420f1d90(menu->displayPathBase, 2, 1.0f);
    FUN_1420f1d90(menu->perkPanel0, 2, 1.0f);
    FUN_1420f1d90(menu->perkPanel1, 2, 1.0f);
    FUN_1420f1d90(menu->descriptionBase, 2, 1.0f);
    FUN_1420f1d90(menu->happinessPeopleBase, 2, 1.0f);
    FUN_1420f1d90(menu->happinessFoodBase, 2, 1.0f);
    FUN_1420f1d90(menu->happinessWaterBase, 2, 1.0f);
    FUN_1420f1d90(menu->happinessPowerBase, 2, 1.0f);
    FUN_1420f1d90(menu->happinessSafetyBase, 2, 1.0f);
    FUN_1420f1d90(menu->happinessBedsBase, 2, 1.0f);
    FUN_1420f1d90(menu->happinessBarBrackets, 2, 1.0f);
    FUN_1420f1d90(menu->happinessSizeBase, 2, 1.0f);
    FUN_1420f1d90(menu->happyValueText, 2, 1.0f);
    FUN_1420f1d90(menu->happyLabelText, 2, 1.0f);
    FUN_1420f1d90(menu->happyIcon, 2, 1.0f);
    FUN_1420f1d90(menu->happyArrow, 2, 1.0f);
    menu->effects.Push(menu->happyBarBackground1);
    menu->effects.Push(menu->happyBarBackground2);
    menu->effects.Push(menu->happyBarBackground3);
    menu->effects.Push(menu->happyBarBackground4);
    menu->effects.Push(menu->happyBarBackground5);
    menu->effects.Push(menu->happyBarBackground6);
    menu->effects.Push(menu->happyBarBackground7);
    menu->effects.Push(menu->happyBarBackground8);
    menu->effects.Push(menu->buttonBackground);
    menu->effects.Push(menu->iconBackgroundClip);
    menu->effects.Push(menu->requirementsListBackground);
    menu->effects.Push(menu->happinessPeopleBase);
    menu->effects.Push(menu->happinessFoodBase);
    menu->effects.Push(menu->happinessWaterBase);
    menu->effects.Push(menu->happinessPowerBase);
    menu->effects.Push(menu->happinessSafetyBase);
    menu->effects.Push(menu->happinessBedsBase);
    menu->effects.Push(menu->happinessBarBrackets);
    menu->effects.Push(menu->happinessSizeBase);
    menu->effects.Push(menu->happyValueText);
    menu->effects.Push(menu->happyLabelText);
    menu->effects.Push(menu->happyIcon);
    menu->effects.Push(menu->happyArrow);
    menu->effects.Push(menu->requirementsBase);
    menu->effects.Push(menu->itemNameBase);
    menu->effects.Push(menu->selectionBracket);
    menu->effects.Push(menu->builtItemCountText);
    menu->effects.Push(menu->newRecipeIcon);
    menu->effects.Push(menu->requiresIcon1);
    menu->effects.Push(menu->requiresIcon2);
    menu->effects.Push(menu->assignmentIcon);
    menu->effects.Push(menu->iconCardBaseIconBackgroundClip);
    menu->effects.Push(menu->producesIcons);
    menu->effects.Push(menu->rowBrackets);
    menu->effects.Push(menu->displayPathBase);
    menu->effects.Push(menu->perkPanel0);
    menu->effects.Push(menu->perkPanel1);
    menu->effects.Push(menu->descriptionBase);
    return menu;
}
}   // namespace f4m_140bf66b0
