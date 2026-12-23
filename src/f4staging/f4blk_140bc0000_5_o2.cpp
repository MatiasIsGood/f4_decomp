// src/f4staging/f4blk_140bc0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <new>

// @f4 0x140bc5040
namespace f4m_140bc5040 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bc5040(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bc5040

// @f4 0x140bc50c0
namespace f4m_140bc50c0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bc50c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bc50c0

// @f4 0x140bc5140
namespace f4m_140bc5140 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bc5140(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bc5140

// @f4 0x140bc51d0
namespace f4m_140bc51d0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140bc51d0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140bc51d0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140bc51d0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140bc51d0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140bc51d0(void* context, Entry140bc51d0** item)
{
    EntryManager140bc51d0* manager = DAT_1438ccfd0;
    Entry140bc51d0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140bc51d0

// @f4 0x140bc5220
namespace f4m_140bc5220 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bc5220(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bc5220

// @f4 0x140bc52a0
namespace f4m_140bc52a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140bc52a0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140bc52a0

// @f4 0x140bc52c0
namespace f4m_140bc52c0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140bc52c0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140bc52c0

// @f4 0x140bc5310
namespace f4m_140bc5310 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bc5310(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bc5310

// @f4 0x140bc5360
namespace f4m_140bc5360 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bc5360(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bc5360

// @f4 0x140bc53c0
namespace f4m_140bc53c0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140bc4f60(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140bc53c0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140bc4f60(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140bc53c0

// @f4 0x140bc5430
namespace f4m_140bc5430 {
class TESObjectREFR;

void FUN_140bc53c0(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140bc5430();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140bc5430()
{
    unk18++;
    FUN_140bc53c0(this);
    unk18--;
}
}   // namespace f4m_140bc5430

// @f4 0x140bc5450
namespace f4m_140bc5450 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140bc53c0(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140bc5450(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140bc53c0(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140bc5450

// @f4 0x140bc5490
namespace f4m_140bc5490 {
// Record whose pointer at 0x128 is read here.
struct LookupRecord
{
    uint8_t header[0x128];
    void* value;  // 0x128
};

LookupRecord* FUN_14006b1f0(void* key);

// Looks the record up and returns its value at 0x128.
void* FUN_140bc5490(void* key)
{
    return FUN_14006b1f0(key)->value;
}
}   // namespace f4m_140bc5490

// @f4 0x140bc54b0
namespace f4m_140bc54b0 {
// FUN_140bc54b0: the pointer at +0x208 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_140bc54b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    void*    value;  // 208
};

Inner_140bc54b0* FUN_14006b1f0();

void* FUN_140bc54b0()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_140bc54b0

// @f4 0x140bc58b0
namespace f4m_140bc58b0 {
void FUN_140b5a940(char*);
void FUN_140b325a0(char*);
extern char DAT_142d26648[];
extern char DAT_142d266f8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140bc58b0(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x128) - 0x128)) = DAT_142d26648;
    *reinterpret_cast<char**>(((arg0 + 0x128) - 0x118)) = DAT_142d266f8;
    FUN_140b5a940((arg0 + 0x128));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x110));
    if (value2 != 0) {
        char* value3 = *reinterpret_cast<char**>(value2);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value2))[0](value2, 1);
    }
    char* value6 = *reinterpret_cast<char**>((arg0 + 0x108));
    if (value6 != 0) {
        char* value7 = *reinterpret_cast<char**>(value6);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value6))[0](value6, 1);
    }
    char* value10 = *reinterpret_cast<char**>((arg0 + 0x100));
    if (value10 != 0) {
        char* value11 = *reinterpret_cast<char**>(value10);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value10))[0](value10, 1);
    }
    char* value14 = *reinterpret_cast<char**>((arg0 + 0xF8));
    if (value14 != 0) {
        char* value15 = *reinterpret_cast<char**>(value14);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value14))[0](value14, 1);
    }
    char* value18 = *reinterpret_cast<char**>((arg0 + 0xF0));
    if (value18 != 0) {
        char* value19 = *reinterpret_cast<char**>(value18);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value18))[0](value18, 1);
    }
    char* value22 = *reinterpret_cast<char**>((arg0 + 0xE8));
    if (value22 != 0) {
        char* value23 = *reinterpret_cast<char**>(value22);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value22))[0](value22, 1);
    }
    FUN_140b325a0(arg0);
}
}   // namespace f4m_140bc58b0

// @f4 0x140bc5980
namespace f4m_140bc5980 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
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
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool Invoke(const char* name, Value* result, const Value* args, unsigned __int64 argCount)
    {
        return pObjectInterface->Invoke(pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    unsigned int Type;
    void* pData;
    void* DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
    kMessage_Hide = 3,
    kMessage_UserEvent = 6,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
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

class DynamicMemoryManagementPol;
// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    // src: PC_PDB_2019 (bound names)
    bool Set(const C* text, unsigned __int64 length);
    BSStringT& operator+=(const C* text);
    const C* c_str() const { return pString ? pString : ""; }

    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// A UI message's data of a string, a name and a value.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4 BSUIMessageData)
class BSUIMessageData : public IUIMessageData {
public:
    BSString* data;               // +18
    BSFixedString fixedData;      // +20
    union {
        bool b;
        unsigned int u;
        void* p;
    } data2;                      // +28
};

// The game's input contexts.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // src: PC_PDB_2019 (enum name)
    enum INPUT_CONTEXT_ID {
        kContext_Menu = 3,                   // src: reasoned
        kContext_StreamingInstallMenu = 30,  // src: reasoned
    };
}

// Maps input to user events.  src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 (bound name)
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID context);
};
// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* DAT_1459da210;

// A Bink movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie plays.  src: PC_PDB_2019 (struct name); layout src: reasoned (32 bytes, flags at +18)
    struct PlaybackSettings {
        // Movie::PlaybackSettings::Create  // src: PC_PDB_2019 0x142483730
        static PlaybackSettings FUN_142483730(char* name, unsigned char type, char* suffix, unsigned int language);

        uint64_t unknown00[3];
        uint8_t unknownFlag0 : 1;
        uint8_t bLoop : 1;          // src: reasoned
        uint8_t unknownFlag2 : 1;
        uint8_t bSkippable : 1;     // src: reasoned
        uint8_t unknownFlag4 : 1;
        uint8_t unknownFlag5 : 1;
        uint8_t unknownFlag6 : 1;
        uint8_t unknownFlag7 : 1;
        uint8_t pad19[7];
    };
};

// Plays Bink movies.  src: PC_PDB_2019 (class name)
class MoviePlayer {
public:
    // src: PC_PDB_2019 (bound name)
    bool PlayBackground(const Movie::PlaybackSettings& settings);
};
// The movie player.  src: reasoned
extern MoviePlayer* DAT_146593be8;

// System information.  src: PC_PDB_2019 (class name)
class BSSystemUtility {
public:
    // src: PC_PDB_2019 (bound name)
    static BSSystemUtility& QInstance();
};
class BSSysInfoSystemUtility {
public:
    // The game's languages.  src: PC_PDB_2019 (enum name)
    enum LANGUAGE {
    };
    // src: PC_PDB_2019 (bound names)
    static BSSysInfoSystemUtility& QInstance();
    static LANGUAGE GetLanguage(const char* const name);
    static LANGUAGE GetEFIGSLanguage(LANGUAGE language);
    // The file suffixes of the languages.  src: reasoned
    static const char* const DAT_1430a2050[];
};

// The game's language.  src: PC_PDB_2019 (bound name)
extern SettingT<INISettingCollection> sLanguage;

// The event that starts the install movie, the movie's name and its language suffix, and whether the background
// still shows.  src: reasoned
extern BSFixedString DAT_145a68c28;
extern BSString DAT_145a68c08;
extern BSString DAT_145a68c18;
extern bool DAT_145a68bd0;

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
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The menu shown while the game streams its install.  src: PC_PDB_2019 (class name)
class StreamingInstallMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
};

// Handles a message to the streaming install menu: its input contexts when it opens or closes, and the event that
// plays the install movie in the game's language and hides the background.
// src: PC_PDB_2019 0x140bc5980
UI_MESSAGE_RESULTS StreamingInstallMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = kMessageResult_Handled;
    switch (arMessage.eType) {
    case kMessage_Show:
        DAT_1459da210->PopInputContext(UserEvents::kContext_StreamingInstallMenu);
        break;
    case kMessage_Hide:
        DAT_1459da210->PopInputContext(UserEvents::kContext_Menu);
        break;
    case kMessage_UserEvent:
        if (arMessage.QData() && static_cast<BSUIMessageData*>(arMessage.QData())->fixedData.pData == DAT_145a68c28.pData) {
            BSSystemUtility::QInstance();
            BSSysInfoSystemUtility::QInstance();
            BSSysInfoSystemUtility::LANGUAGE language = BSSysInfoSystemUtility::GetLanguage(sLanguage.uValue.str);
            DAT_145a68c18.Set("_", 0);
            BSSystemUtility::QInstance();
            BSSysInfoSystemUtility::QInstance();
            DAT_145a68c18 += BSSysInfoSystemUtility::DAT_1430a2050[language];
            BSSystemUtility::QInstance();
            BSSysInfoSystemUtility::QInstance();
            Movie::PlaybackSettings settings;
            settings = Movie::PlaybackSettings::FUN_142483730(const_cast<char*>(DAT_145a68c08.c_str()), 0x30,
                const_cast<char*>(DAT_145a68c18.c_str()), BSSysInfoSystemUtility::GetEFIGSLanguage(language));
            settings.unknownFlag0 = 1;
            settings.unknownFlag2 = 1;
            settings.unknownFlag6 = 1;
            DAT_146593be8->PlayBackground(settings);
            menuObj.Invoke("HideBackground");
            DAT_145a68bd0 = false;
        }
        break;
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }
    return result;
}
}   // namespace f4m_140bc5980

// @f4 0x140bc5b70
namespace f4m_140bc5b70 {
struct ObjectInterface_140bc5b70;

struct BString_140bc5b70 {
    char* data; 
    uint16_t length; 
};

struct Value_140bc5b70 {
    ObjectInterface_140bc5b70* object; 
    uint32_t type; 
    union {
        uint8_t releaseFlag; 
        void* releasePointer; 
    };
};

struct Menu_140bc5b70 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    ObjectInterface_140bc5b70* objectInterface; 
    uint32_t flags; 
    uint32_t unk2c; 
    void* context; 
    uint64_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint64_t unk50; 
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    uint64_t unk70; 
    uint64_t unk78; 
    uint64_t unk80; 
    uint64_t unk88; 
    uint64_t unk90; 
    uint64_t unk98; 
    uint64_t unka0; 
    uint64_t unka8; 
    uint64_t unkb0; 
    uint64_t unkb8; 
    uint64_t unkc0; 
    uint64_t unkc8; 
    uint64_t unkd0; 
    uint64_t unkd8; 
    uint64_t unke0; 
    uint64_t unke8; 
    uint64_t unkf0; 
    uint64_t unkf8; 
    uint64_t unk100; 
    uint64_t unk108; 
    uint64_t unk110; 
    uint64_t unk118; 
    uint8_t flag120; 
    uint8_t flag121; 
};

struct StreamUtility_140bc5b70 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual bool unk28();
};

struct Movie_140bc5b70 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint32_t state; 
};

struct MoviePlayer_140bc5b70 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    Movie_140bc5b70* currentMovie; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint8_t unk50; 
    uint8_t flag51; 
};

struct MessageData_140bc5b70 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct MessageResult_140bc5b70 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t flags;
};

extern uint8_t DAT_145a68bd0;
extern MoviePlayer_140bc5b70* DAT_146593be8;
extern const char* DAT_14378a840;
extern BString_140bc5b70 DAT_145a68c08;
extern uint16_t DAT_145a68c10;
extern BString_140bc5b70 DAT_145a68c18;
extern const char* DAT_1436d4b40;
extern const char* DAT_1430a2050[];
extern char DAT_142c5cf1c;
extern char DAT_142c4bb83;
extern void* DAT_1458d0ac8;

struct GameMenuBase {
    void AdvanceMovie(float elapsed, uint32_t counter);
};

void AdvanceMovie_140bc5b70(Menu_140bc5b70* menu, float elapsed, uint32_t counter)
{
    ((GameMenuBase*)menu)->AdvanceMovie(elapsed, counter);
}
void FUN_140bc6090(Menu_140bc5b70* menu, float elapsed);
StreamUtility_140bc5b70* FUN_14292d0e0();
void FUN_140d3c320();
void FUN_1424841c0(MoviePlayer_140bc5b70* player);
bool FUN_1420b1d20(ObjectInterface_140bc5b70* objectInterface, void* context, Value_140bc5b70* result, const char* name, const Value_140bc5b70* args, uint64_t count, bool flag);
void FUN_1420b9c80(ObjectInterface_140bc5b70* objectInterface, Value_140bc5b70* value, void* data);
bool FUN_140044040(BString_140bc5b70* string, const char* text, uint64_t length);
void FUN_1414813f0();
void FUN_14292cf20();
int FUN_14292cfc0(const char* languageName);
void FUN_14006e150(BString_140bc5b70* string, const char* suffix);
MessageResult_140bc5b70* FUN_142483730(MessageData_140bc5b70* data, const char* title, uint8_t flags, const char* message, uint32_t count);
void FUN_142484220(MoviePlayer_140bc5b70* player);
void FUN_142483f20(MoviePlayer_140bc5b70* player, const MessageResult_140bc5b70* result);
void* FUN_14204c4b0();
void FUN_14204cb90(void* target, void* value, uint32_t mode);
void FUN_1412a1d00();

void FUN_140bc5b70(Menu_140bc5b70* menu, float elapsed, uint32_t counter)
{
    AdvanceMovie_140bc5b70(menu, elapsed, counter);
    StreamUtility_140bc5b70* utility = FUN_14292d0e0();
    if (!utility->unk28() || DAT_145a68bd0 != 0)
        return FUN_140bc6090(menu, elapsed);

    if (menu->flag120 == 0)
    {
        FUN_140d3c320();
        if (DAT_146593be8)
            FUN_1424841c0(DAT_146593be8);

        FUN_1420b1d20(menu->objectInterface, menu->context, 0, "ShowBackground", 0, 0, (menu->flags & 0x8f) == 0xa);

        Value_140bc5b70 arg;
        arg.object = 0;
        arg.type = 2;
        arg.releaseFlag = 0;

        FUN_1420b1d20(menu->objectInterface, menu->context, 0, "SetProgressVisible", &arg, 1, (menu->flags & 0x8f) == 0xa);

        const bool release = ((arg.type >> 6) & 1) != 0;
        menu->flag120 = 1;
        if (release)
            FUN_1420b9c80(arg.object, &arg, arg.releasePointer);
        if (menu->flag120 == 0)
            return;
    }

    Movie_140bc5b70* movie = DAT_146593be8->currentMovie;
    bool finished;
    if (movie)
        finished = movie->state == 2;
    else
        finished = false;
    if (!finished)
    {
    if (menu->flag121 == 0)
    {
        FUN_140044040(&DAT_145a68c08, DAT_14378a840, 0);

        uint32_t textLength;
        if (DAT_145a68c10 == 0xffff)
        {
            char* text = DAT_145a68c08.data;
            textLength = (uint32_t)strlen(text);
        }
        else
        {
            textLength = DAT_145a68c10;
        }

        if (textLength != 0)
        {
            FUN_1414813f0();
            FUN_14292cf20();
            int language = FUN_14292cfc0(DAT_1436d4b40);
            FUN_140044040(&DAT_145a68c18, &DAT_142c5cf1c, 0);
            FUN_1414813f0();
            FUN_14292cf20();
            FUN_14006e150(&DAT_145a68c18, DAT_1430a2050[language]);

            MessageData_140bc5b70 options;
            MessageResult_140bc5b70* result = FUN_142483730(&options,
                DAT_145a68c08.data ? DAT_145a68c08.data : &DAT_142c4bb83,
                0x30,
                DAT_145a68c18.data ? DAT_145a68c18.data : &DAT_142c4bb83,
                1);

            MessageResult_140bc5b70 messageResult = *result;
            messageResult.flags |= 4;

            FUN_1420b1d20(menu->objectInterface, menu->context, 0, "HideBackground", 0, 0, (menu->flags & 0x8f) == 0xa);
            FUN_142484220(DAT_146593be8);
            FUN_142483f20(DAT_146593be8, &messageResult);
        }

        menu->flag121 = 1;
    }
    else
    {
        menu->flag120 = 0;
        DAT_146593be8->flag51 = 1;
        void* target = DAT_1458d0ac8;
        void* value = FUN_14204c4b0();
        FUN_14204cb90(target, value, 4);
        FUN_1412a1d00();
    }
    }
}
}   // namespace f4m_140bc5b70

// @f4 0x140bc5e90
namespace f4m_140bc5e90 {
void FUN_142110390(void* target, const char* name, int argument);

// Calls FUN_142110390 on target with the name "RequestRefreshInstallProgress" and 0.  src: STRING "RequestRefreshInstallProgress"
void CallRequestRefreshInstallProgress(void* target)
{
    FUN_142110390(target, "RequestRefreshInstallProgress", 0);
}
}   // namespace f4m_140bc5e90

// @f4 0x140bc5fb0
namespace f4m_140bc5fb0 {
extern void* DAT_1458d0ac8;

void* FUN_14204c4b0();
void FUN_14204cb90(void*, void*, int);

void FUN_140bc5fb0()
{
    void* value = DAT_1458d0ac8;
    FUN_14204cb90(value, FUN_14204c4b0(), 1);
}
}   // namespace f4m_140bc5fb0

// @f4 0x140bc5fe0
namespace f4m_140bc5fe0 {
struct BSGameStreamUtility; // src: PDB 1.10.155

struct BSGameStreamUtilityVtbl // src: reasoned
{
    void *pad[5];
    signed char (*doGetAllGameDataAvailable)(BSGameStreamUtility *);
};

struct BSGameStreamUtility // src: PDB 1.10.155
{
    BSGameStreamUtilityVtbl *vtbl;
};

extern BSGameStreamUtility* FUN_14292d0e0(void); // BSGameStreamUtility::QInstance // src: PDB 1.10.155
extern const void* FUN_14204c4b0(void); // InterfaceStrings::QStreamingInstallMenu // src: PDB 1.10.155
extern void FUN_14204f6a0(const void*, int, const void*); // BSUIMessageData::SendUIStringMessage // src: PDB 1.10.155
extern void FUN_1424841c0(void*); // MoviePlayer::Stop // src: PDB 1.10.155

// Globals from DECLS.txt
extern unsigned char DAT_145a68bd0; // StreamingInstallMenu::MovieIsPreLoading // src: PDB 1.10.155
extern unsigned char *DAT_145a68c28[]; // StreamingInstallMenu::MsgThreadHasFinishedPreLoadingVideo // src: PDB 1.10.155
extern void *DAT_146593be8; // StreamingInstallMenu::pMoviePlayer // src: PDB 1.10.155

// StreamingInstallMenu::OnThreadVideoLoaded // src: PDB 1.10.155
void __fastcall FUN_140bc5fe0(void)
{
    BSGameStreamUtility *pUtility = FUN_14292d0e0();
    if (pUtility->vtbl->doGetAllGameDataAvailable(pUtility))
    {
        DAT_145a68bd0 = 0;
        if (DAT_146593be8 != NULL)
            FUN_1424841c0(DAT_146593be8);
    }
    else
    {
        const void *pString = FUN_14204c4b0();
        FUN_14204f6a0(pString, 6, DAT_145a68c28);
    }
}
}   // namespace f4m_140bc5fe0
