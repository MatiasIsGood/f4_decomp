// src/f4staging/f4blk_141290000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141296040
namespace f4m_141296040 {
struct HashMap_141296040
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141292340(HashMap_141296040* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141295950(HashMap_141296040* map);

void FUN_141296040(HashMap_141296040* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141292340(map, map->entries, keyHash, key, value, &result))
        FUN_141295950(map);
}
}   // namespace f4m_141296040

// @f4 0x1412960d0
namespace f4m_1412960d0 {
struct HashMap_1412960d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141292470(HashMap_1412960d0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141295a60(HashMap_1412960d0* map);

void FUN_1412960d0(HashMap_1412960d0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141292470(map, map->entries, keyHash, key, value, &result))
        FUN_141295a60(map);
}
}   // namespace f4m_1412960d0

// @f4 0x1412963e0
namespace f4m_1412963e0 {
// A 0xA0-byte record kept by value in an array.
struct Entry
{
    char bytes[0xA0];
};

struct EntryArray
{
    Entry* entries;

    void FUN_1412963e0(uint32_t first, uint32_t second);
};

void FUN_141b11260(void* first, void* second, void* scratch, uint32_t size);

// Swaps two entries through a stack buffer.
void EntryArray::FUN_1412963e0(uint32_t first, uint32_t second)
{
    Entry scratch;
    FUN_141b11260(&entries[first], &entries[second], &scratch, sizeof(Entry));
}
}   // namespace f4m_1412963e0

// @f4 0x141296420
namespace f4m_141296420 {
void FUN_141b11260(void* a, void* b, void* buffer, uint32_t size);

void FUN_141296420(void* a, void* b)
{
    uint8_t buffer[0xa0];
    FUN_141b11260(a, b, buffer, sizeof(buffer));
}
}   // namespace f4m_141296420

// @f4 0x1412965f0
namespace f4m_1412965f0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412965f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412965f0

// @f4 0x141296660
namespace f4m_141296660 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141296660 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141296660 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141296660* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry141296660* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141296660(void* context, Entry141296660** item)
{
    EntryManager141296660* manager = DAT_1458cd0a0;
    Entry141296660* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141296660

// @f4 0x141296f60
namespace f4m_141296f60 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f,
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound name)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, unsigned __int64 argCount,
            bool isDisplayObject);
    };
    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsUndefined() const { return GetType() == VT_Undefined; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool Invoke(const char* name, Value* result, const Value* args, unsigned __int64 argCount)
    {
        return pObjectInterface->Invoke(pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    void* pData;
    void* DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Hide = 3,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
    kMessageResult_Ignore = 1,
};

class IUIMessageData;

// A message to a menu.  src: PC_PDB_2019 (class name and layout)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString Menu;           // +08
    UI_MESSAGE_TYPE eType;        // +10
};

// The data of a UI message.  src: PC_PDB_2019 (class name)
class IUIMessageData : public UIMessage {
};

class BGSLocation;

// What the loading menu is told about the load.  src: reasoned (an event name, the location loaded, whether it is
// an interior)
class LoadingMenuData : public IUIMessageData {
public:
    BSFixedString eventName;      // +18
    BGSLocation* location;        // +20
    bool interior;                // +28
};

// The names of the game's menus and UI events.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound names)
    const BSFixedString& QLoadingMenu();
    const BSFixedString& QLoadingMenuNewLocation();
}

// The game's helpers for menus.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void KillScreenEffects();
}

// The game's input contexts.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
    enum INPUT_CONTEXT_ID {
        kContext_MainGameplay = 0,
    };
}

// Maps input to user events.  src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 (bound names)
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID context);
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID context);
};
// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* DAT_1459da210;

// The loading menu was closed before it showed, and it shows its minimal form.  src: reasoned
extern bool DAT_145adbe0e;
extern bool DAT_145adbe0f;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned (the movie object at +20)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
    uint8_t pad40[0xa0];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

class BGSLocation;
class TESLoadScreen;

// The loading screen.  src: PC_PDB_2019 (class name and layout)
class LoadingMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

protected:
    // src: PC_PDB_2019 (bound names)
    void PopulateLoadScreens();
    void SendLoadingText();

public:
    BGSLocation* pLoadLocation;          // +E0
    TESLoadScreen* pArtScreen;           // +E8
    uint8_t padF0[0xa8];
    unsigned int uiNumNonDefaultScreens; // +198
    uint8_t pad19C[0xd4];
    bool bLoadingIntoInterior;           // +270
    uint8_t pad271[7];
    bool bLoadScreenShown;               // +278
};

// Handles a message to the loading menu: opening it (screen effects off, its state reset, the gameplay input contexts
// removed), closing it, and the update that names the location being loaded and fills the loading screens.
// src: PC_PDB_2019 0x141296f60
UI_MESSAGE_RESULTS LoadingMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = kMessageResult_Handled;
    switch (arMessage.eType) {
    case kMessage_Show:
        UIUtils::KillScreenEffects();
        if (DAT_145adbe0e) {
            DAT_145adbe0e = false;
            return kMessageResult_Ignore;
        }
        pLoadLocation = 0;
        bLoadingIntoInterior = false;
        uiNumNonDefaultScreens = 0;
        pArtScreen = 0;
        while (DAT_1459da210->PopInputContext(UserEvents::kContext_MainGameplay)) {
        }
    case kMessage_Update:
        if (!menuObj.IsUndefined() && arMessage.Menu == InterfaceStrings::QLoadingMenu()) {
            if (arMessage.QData()) {
                LoadingMenuData* data = static_cast<LoadingMenuData*>(arMessage.QData());
                if (data->eventName == InterfaceStrings::QLoadingMenuNewLocation() && !pLoadLocation && !DAT_145adbe0e
                    && !bLoadScreenShown) {
                    pLoadLocation = data->location;
                    bLoadingIntoInterior = data->interior;
                }
                if (!bLoadScreenShown) {
                    PopulateLoadScreens();
                    SendLoadingText();
                }
                bLoadScreenShown = true;
            } else if (!DAT_145adbe0f) {
                menuObj.Invoke("SetMinimalMode");
            }
        }
        break;
    case kMessage_Hide:
        DAT_1459da210->PushInputContext(UserEvents::kContext_MainGameplay);
        break;
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }
    return result;
}
}   // namespace f4m_141296f60
