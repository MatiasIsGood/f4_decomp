// src/f4staging/f4blk_141270000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x141271480
namespace f4m_141271480 {
struct StringHandle {
    const char* data;
};

struct NameKey {
    const char* pooled;
};

extern unsigned int DAT_145adb708;
extern StringHandle DAT_145adb700;
extern unsigned int DAT_145adb718;
extern StringHandle DAT_145adb710;

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142bf1920();
void FUN_142bf1930();
int FUN_142936bcc(void (*function)());
NameKey* FUN_141275970();
NameKey* FUN_1412759d0();
NameKey* FUN_141275a30();
NameKey* FUN_141275a90();
NameKey* FUN_141275af0();
NameKey* FUN_141275b50();
NameKey* FUN_141275bb0();
NameKey* FUN_141275790();
NameKey* FUN_1412757f0();
NameKey* FUN_141275850();

int FUN_141271480(void* unused, NameKey* key)
{
    int result = 12;
    if ((DAT_145adb708 & 1) == 0) {
        DAT_145adb708 |= 1;
        FUN_141b41d40(&DAT_145adb700, "Quickkey1");
        FUN_142936bcc(FUN_142bf1920);
    }
    if (key->pooled == DAT_145adb700.data) {
        result = 0;
    } else {
        if ((DAT_145adb718 & 1) == 0) {
            DAT_145adb718 |= 1;
            FUN_141b41d40(&DAT_145adb710, "Quickkey2");
            FUN_142936bcc(FUN_142bf1930);
        }
        if (key->pooled == DAT_145adb710.data) {
            result = 1;
        } else if (key->pooled == FUN_141275970()->pooled) {
            result = 2;
        } else if (key->pooled == FUN_1412759d0()->pooled) {
            result = 3;
        } else if (key->pooled == FUN_141275a30()->pooled) {
            result = 4;
        } else if (key->pooled == FUN_141275a90()->pooled) {
            result = 5;
        } else if (key->pooled == FUN_141275af0()->pooled) {
            result = 6;
        } else if (key->pooled == FUN_141275b50()->pooled) {
            result = 7;
        } else if (key->pooled == FUN_141275bb0()->pooled) {
            result = 8;
        } else if (key->pooled == FUN_141275790()->pooled) {
            result = 9;
        } else if (key->pooled == FUN_1412757f0()->pooled) {
            result = 10;
        } else if (key->pooled == FUN_141275850()->pooled) {
            result = 11;
        }
    }
    return result;
}
}   // namespace f4m_141271480

// @f4 0x141271670
namespace f4m_141271670 {
struct Item_141271670;
struct Result_141271670;

// The search state handed to the visitor.
struct Search_141271670
{
    uint32_t*          id;     // 0x00
    Result_141271670** result; // 0x08
};

uint32_t FUN_141272250(Search_141271670* search, Item_141271670* item); // 1 to continue

struct Manager_141271670
{
    Item_141271670** begin() { return size == 0 ? NULL : items; }
    Item_141271670** end() { return size == 0 ? NULL : items + size; }

    uint8_t          unk000[0x4A8];
    Item_141271670** items; // 0x4A8
    uint64_t         unk4B0;
    uint32_t         size;  // 0x4B8
};

extern Manager_141271670* DAT_1458d0af0;

// Finds the result for the id among the manager's items.
Result_141271670* FUN_141271670(void* unused, uint32_t id)
{
    Result_141271670* result = NULL;
    Search_141271670 search;
    search.id = &id;
    search.result = &result;
    for (Item_141271670* item : *DAT_1458d0af0)
    {
        if (FUN_141272250(&search, item) != 1)
        {
            break;
        }
    }
    return result;
}
}   // namespace f4m_141271670

// @f4 0x141271db0
namespace f4m_141271db0 {
void FUN_142110390(void*, const char*, int);

void FUN_141271db0(void* apArg1)
{
    FUN_142110390(apArg1, "useQuickkey", 0);
    FUN_142110390(apArg1, "closeMenu", 1);
    FUN_142110390(apArg1, "PlaySound", 2);
}
}   // namespace f4m_141271db0

// @f4 0x141271e00
namespace f4m_141271e00 {
namespace Scaleform {
namespace GFx {
class Movie;

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_UInt = 4,
        VT_String = 6,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f,
    };

    ValueType GetType() const { return static_cast<ValueType>(Type & VTC_TypeMask); }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsString() const { return GetType() == VT_String; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};

// A Scaleform callback.  src: PC_PDB_2019 (class name)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};
}  // namespace GFx
}  // namespace Scaleform

// The menu helpers.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound(const char* soundName);
}

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Hide = 3,
};

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QFavoritesMenu();
}

// The queue of messages to menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The UI message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* DAT_1458d0ac8;

// The player's favorites and quick keys.  src: PC_PDB_2019 (class name)
class FavoritesManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool UseQuickkeyItem(int key);
};
// The favorites manager.  src: PC_PDB_2019 (FavoritesManager* pinstanceS)
extern FavoritesManager* DAT_145a5fc90;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The favorites wheel.  src: PC_PDB_2019 (class name)
class FavoritesMenu : public GameMenuBase {
public:
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
};

// Answers the favorites menu's movie: callback 0 uses the quick key it passes and closes the menu, 1 closes it, 2
// plays the sound it names.
// src: PC_PDB_2019 0x141271e00
void FavoritesMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    switch (static_cast<int>(reinterpret_cast<intptr_t>(params.pUserData))) {
    case 0:
        if (params.ArgCount == 1 && params.pArgs[0].IsUInt()) {
            DAT_145a5fc90->UseQuickkeyItem(params.pArgs[0].GetUInt());
            UIMessageQueue* queue = DAT_1458d0ac8;
            queue->AddMessage(InterfaceStrings::QFavoritesMenu(), kMessage_Hide);
        }
        break;
    case 1: {
        UIMessageQueue* queue = DAT_1458d0ac8;
        queue->AddMessage(InterfaceStrings::QFavoritesMenu(), kMessage_Hide);
        break;
    }
    case 2:
        if (params.ArgCount == 1 && params.pArgs[0].IsString()) {
            UIUtils::PlayMenuSound(params.pArgs[0].GetString());
        }
        break;
    }
}
}   // namespace f4m_141271e00

// @f4 0x141271eb0
namespace f4m_141271eb0 {
void FUN_141b41d40(char**, const char*);
void FUN_142936bcc(char*);
extern char DAT_142be5980[];
extern char* DAT_145ad42f0;
extern uint32_t DAT_145ad42f8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_141271eb0(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_145ad42f8;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        DAT_145ad42f8 = value2;
        FUN_141b41d40(&DAT_145ad42f0, "PrimaryAttack");
        FUN_142936bcc(DAT_142be5980);
    }
    char* value6 = DAT_145ad42f0;
    char* value7 = *reinterpret_cast<char**>((arg1 + 0x28));
    bool value8 = value7 == value6;
    return value8;
}
}   // namespace f4m_141271eb0
