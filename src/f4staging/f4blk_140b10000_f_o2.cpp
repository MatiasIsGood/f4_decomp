// src/f4staging/f4blk_140b10000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b1f5b0
namespace f4m_140b1f5b0 {
extern void* DAT_14377d650;

void* FUN_140b1f5b0()
{
    return DAT_14377d650;
}
}   // namespace f4m_140b1f5b0

// @f4 0x140b1f5c0
namespace f4m_140b1f5c0 {
char* FUN_1401599b0(char*);
void FUN_1400431d0(char*, uint32_t, const char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b1f5c0(char* arg0, char* arg1, uint32_t arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[25](arg0);
    char* value3 = *reinterpret_cast<char**>((result2 + 0x8));
    if (value3 != 0) {
        char* value4 = *reinterpret_cast<char**>(arg0);
        char* result5 = (*reinterpret_cast<char* (***)(char*)>(arg0))[25](arg0);
        char* value6 = *reinterpret_cast<char**>((result5 + 0x8));
        char* value7 = *reinterpret_cast<char**>((value6 + 0x60));
        char* result8 = FUN_1401599b0(value7);
        FUN_1400431d0(arg1, arg2, "$$Make %s?", result8);
    }
}
}   // namespace f4m_140b1f5c0

// @f4 0x140b1f630
namespace f4m_140b1f630 {
class CookingMenu;

bool FUN_140b1f630(const CookingMenu*)
{
    return false;
}
}   // namespace f4m_140b1f630

// @f4 0x140b1f870
namespace f4m_140b1f870 {
class BGSKeyword;
class TBO_InstanceData;
class TESForm {
public:
    enum { kArmor = 0x1d };

    uint8_t GetFormType() const {
        return *reinterpret_cast<const uint8_t*>(reinterpret_cast<const char*>(this) + 0x1a);
    }
};
class TESBoundObject : public TESForm {};

class IKeywordFormBase {
public:
    typedef bool (*HasKeywordFn)(const IKeywordFormBase*, const BGSKeyword*, const TBO_InstanceData*);
    const HasKeywordFn* GetKeywordVTable() const {
        return *reinterpret_cast<const HasKeywordFn* const*>(this);
    }
};
class TESObjectARMO : public TESBoundObject {
public:
    const IKeywordFormBase& GetKeywordForm() const {
        return *reinterpret_cast<const IKeywordFormBase*>(reinterpret_cast<const char*>(this) + 0x210);
    }
};

class BGSInventoryItem {
public:
    TESBoundObject* object;
    TBO_InstanceData* GetInstanceData(unsigned int stackID) const;
};
namespace InventoryUserUIUtils {
bool IsValidItem(const BGSInventoryItem&, unsigned int);
}

// The special form exempted from the standard inventory test.
extern "C" TESBoundObject* DAT_1459dcc90;
// Returns the configured power-armor keyword if the default form is a keyword.
extern "C" BGSKeyword* FUN_1401e2a10();

class ExamineMenu {
    bool IsInspectMode() const {
        return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + 0x5ed);
    }

protected:
    virtual bool GetIsValidInventoryItem(const BGSInventoryItem&, unsigned int) const;
};

// src: PC_PDB_2019 0x140b1f870
bool ExamineMenu::GetIsValidInventoryItem(const BGSInventoryItem& item, unsigned int stackID) const
{
    bool valid = InventoryUserUIUtils::IsValidItem(item, stackID);
    if (!valid && DAT_1459dcc90 == item.object)
        valid = true;
    if (valid && !IsInspectMode()) {
        const TESBoundObject* object = item.object;
        if (object && object->GetFormType() == TESForm::kArmor) {
            const IKeywordFormBase& keywordForm = static_cast<const TESObjectARMO*>(object)->GetKeywordForm();
            const IKeywordFormBase::HasKeywordFn* vtable = keywordForm.GetKeywordVTable();
            const TBO_InstanceData* instance = item.GetInstanceData(stackID);
            if (vtable[1](&keywordForm, FUN_1401e2a10(), instance))
                return false;
        }
        return true;
    }
    return valid;
}
}   // namespace f4m_140b1f870

// @f4 0x140b1f920
namespace f4m_140b1f920 {
struct Arg;
struct Result;
Result* FUN_14204b130(Arg* arg);
void FUN_141b41fe0(Result* result);

// Passes what the first helper finds for the argument to the second.
void FUN_140b1f920(Arg* arg)
{
    FUN_141b41fe0(FUN_14204b130(arg));
}
}   // namespace f4m_140b1f920

// @f4 0x140b1f940
namespace f4m_140b1f940 {
struct CookingMenuView {
    char base[0x20];
    void* movie;
    uint32_t type;
    void* target;
    char reserved[0x5b5];
    bool hasCategory;
    char categoryData[2];
    bool selectionReady;
};

extern void FUN_140beaa10(CookingMenuView*);
extern void FUN_1420b1d20(void*, void*, void*, const char*, void*, size_t, bool);

void FUN_140b1f940(CookingMenuView* menu)
{
    FUN_140beaa10(menu);
    if (menu->hasCategory && menu->selectionReady) {
        FUN_1420b1d20(menu->movie, menu->target, NULL, "UnloadVaultboySWF", NULL, 0,
                      (menu->type & 0x8f) == 0xa);
    }
}
}   // namespace f4m_140b1f940

// @f4 0x140b1f9a0
namespace f4m_140b1f9a0 {
class CookingMenu;

// src: RTTI (slot 55 of CookingMenu's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140b1f9a0(CookingMenu* object)
{
}
}   // namespace f4m_140b1f9a0

// @f4 0x140b1f9b0
namespace f4m_140b1f9b0 {
void FUN_140aed6d0(uint32_t*, void*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b1f9b0(void* p0, char* p1, void* p2, void* p3)
{
    uint32_t l38;
    uint32_t v1 = *reinterpret_cast<uint32_t*>(p1);
    l38 = v1;
    FUN_140aed6d0(&l38, p2, p3);
}
}   // namespace f4m_140b1f9b0

// @f4 0x140b1fef0
namespace f4m_140b1fef0 {
class CookingMenu;

// src: RTTI (slot 58 of CookingMenu's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140b1fef0(CookingMenu* object)
{
}
}   // namespace f4m_140b1fef0
