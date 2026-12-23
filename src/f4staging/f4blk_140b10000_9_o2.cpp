// src/f4staging/f4blk_140b10000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b19360
namespace f4m_140b19360 {
class SWFToCodeFunctionHandler {
public:
    void FUN_142110390(const char* name, unsigned id);
};

extern void FUN_140beaa20(SWFToCodeFunctionHandler* handler);

void FUN_140b19360(SWFToCodeFunctionHandler* handler)
{
    FUN_140beaa20(handler);
    handler->FUN_142110390("RegisterRequirementList", 9);
    handler->FUN_142110390("UpdateItemSelectList", 10);
    handler->FUN_142110390("ShowItem", 12);
    handler->FUN_142110390("FillModPartArray", 13);
    handler->FUN_142110390("SwitchMod", 14);
    handler->FUN_142110390("ItemSelect", 15);
    handler->FUN_142110390("RequestItemSelectListData", 16);
    handler->FUN_142110390("StartItemSelection", 17);
    handler->FUN_142110390("SetName", 18);
    handler->FUN_142110390("RevertChanges", 19);
    handler->FUN_142110390("CheckRequirements", 20);
    handler->FUN_142110390("HasNullMod", 21);
    handler->FUN_142110390("UpdateRequirements", 22);
    handler->FUN_142110390("SwitchBaseItem", 23);
    handler->FUN_142110390("ToggleFavoriteMod", 24);
    handler->FUN_142110390("ShouldShowTagForSearchButton", 25);
    handler->FUN_142110390("ToggleItemEquipped", 26);
    handler->FUN_142110390("RepairSelectedItem", 27);
    handler->FUN_142110390("CanRepairSelectedItem", 28);
    handler->FUN_142110390("IsSelectedItemEquipped", 29);
    handler->FUN_142110390("ScrapItem", 30);
    handler->FUN_142110390("SetItemSelectValuesForComponents", 31);
    handler->FUN_142110390("OnBuildFailed", 32);
    handler->FUN_142110390("StartRotate3DItem", 33);
    handler->FUN_142110390("EndRotate3DItem", 34);
    handler->FUN_142110390("RemoveHighlight", 35);
    handler->FUN_142110390("ZoomIn", 36);
    handler->FUN_142110390("ZoomOut", 37);
}
}   // namespace f4m_140b19360

// @f4 0x140b199c0
namespace f4m_140b199c0 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);
extern "C" __declspec(dllimport) int __stdcall strcpy_s(char* dest, size_t destSize, const char* src);

extern "C" void FUN_140b199c0(void* self, const char* src)
{
    char* dest = reinterpret_cast<char*>(self) + 0x5F1;
    FUN_142936d38(dest, 0, 0x104);
    if (src != nullptr) {
        strcpy_s(dest, 0x104, src);
    }
}
}   // namespace f4m_140b199c0

// @f4 0x140b19a10
namespace f4m_140b19a10 {
void FUN_142936d38(char*, uint32_t, uint32_t);
extern void* DAT_142c17fe0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b19a10(char* arg0, char* arg1)
{
    if (arg0 != 0) {
        *reinterpret_cast<uint8_t*>((arg0 + 0x5EC)) = 1;
        FUN_142936d38((arg0 + 0x5F1), 0, 0x104);
        if (arg1 != 0) {
            reinterpret_cast<void (*)(char*, uint32_t, char*)>(DAT_142c17fe0)((arg0 + 0x5F1), 0x104, arg1);
        }
    }
}
}   // namespace f4m_140b19a10

// @f4 0x140b19a70
namespace f4m_140b19a70 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_140b1adb0(void* apThis);

void FUN_140b19a70(void* apThis)
{
	if (apThis)
		FUN_140b1adb0(apThis);
}
}   // namespace f4m_140b19a70

// @f4 0x140b19c00
namespace f4m_140b19c00 {
char* FUN_1401414d0(char*);
extern char* DAT_145adc630;
extern char* DAT_145adc638;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b19c00(char* arg0)
{
    char* value1 = DAT_145adc630;
    char* result2 = FUN_1401414d0(value1);
    if (result2 != 0) {
        char* value3 = DAT_145adc638;
        char* value4 = *reinterpret_cast<char**>((result2 + 0x8));
        (*reinterpret_cast<void (***)(char*, char*, char*)>((result2 + 0x8)))[1]((result2 + 0x8), arg0, value3);
    }
}
}   // namespace f4m_140b19c00

// @f4 0x140b19c40
namespace f4m_140b19c40 {
void FUN_140411410(char*, uint64_t*);
void FUN_140aec980(void*, uint64_t*, uint32_t);
extern char* DAT_145aa4388;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b19c40(void* p0, void* p1)
{
    uint64_t l40;
    char* v1 = DAT_145aa4388;
    FUN_140411410(v1, &l40);
    FUN_140aec980(p1, &l40, 0);
}
}   // namespace f4m_140b19c40
