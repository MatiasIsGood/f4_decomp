// src/f4staging/f4blk_140b90000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include <new>

// @f4 0x140b94080
namespace f4m_140b94080 {
// FUN_140b94080: PipboyMenu, virtual slot 1 (src: RTTI). The movie's call handler:
// one case per registered callback id.

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();
    void* data;
};

struct MenuModeEvent {
    MenuModeEvent(const BSFixedString& text) : name(text), arg(0) {}
    BSFixedString name;
    void* arg;
};

struct MovieInterface;
struct MovieValue;
void FUN_1420d05e0(MovieInterface*, void*, const char*, const MovieValue*, bool) throw();
bool FUN_1420b1d20(MovieInterface*, void*, MovieValue*, const char*, const MovieValue*, size_t, bool) throw();
void FUN_1420b9c80(MovieInterface*, MovieValue*, void*) throw();
void FUN_1420b9c30(MovieInterface*, MovieValue*, void*) throw();

struct MovieValue {
    MovieInterface* objectInterface;
    enum Type { Undefined, Boolean = 2, Int = 3, UInt = 4, Number = 5, String = 6, Array = 9, Display = 10, Mask = 0x8f } type;
    union { uint32_t integer; int32_t sinteger; double floating; void* object; bool boolean; const char* text; const char** managedText; } data;
    void* aux;
    MovieValue() : objectInterface(0), type(Undefined) {}
    explicit MovieValue(uint32_t value) : objectInterface(0), type(UInt) { data.integer = value; }
    MovieValue(const MovieValue& src) : objectInterface(0), type(src.type), data(src.data), aux(src.aux) {
        if (src.IsManaged()) {
            objectInterface = src.objectInterface;
            FUN_1420b9c30(objectInterface, this, data.object);
        }
    }
    ~MovieValue() {
        if (IsManaged()) {
            FUN_1420b9c80(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    bool IsManaged() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    void Clear() {
        if (IsManaged()) {
            FUN_1420b9c80(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    Type GetType() const { return static_cast<Type>(type & Mask); }
    bool IsString() const { return (type & Mask) == String; }
    const char* GetString() const {
        if (IsManaged())
            return *data.managedText;
        return data.text;
    }
    void SetBoolean(bool v) {
        if (IsManaged()) {
            FUN_1420b9c80(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Boolean;
        data.boolean = v;
    }
    void Set(const char* name, const MovieValue& value) {
        FUN_1420d05e0(objectInterface, data.object, name, &value, (type & Mask) == Display);
    }
    bool Invoke(const char* name, MovieValue* result, const MovieValue* args, size_t count) {
        return FUN_1420b1d20(objectInterface, data.object, result, name, args, count, (type & Mask) == Display);
    }
};

struct CallParams {
    MovieValue* retVal;
    void* movie;
    MovieValue* thisPtr;
    MovieValue* argsWithThis;
    MovieValue* args;
    uint32_t argCount;
    uint32_t unk2C;
    int32_t userData;
};

struct QuestPage { uint8_t unk00[0x50]; };
struct InventoryPage { uint8_t unk00[0x18]; };
struct RadioPage { uint8_t unk00[0x48]; };
struct MapPage { uint8_t unk00[0x50]; };
struct WorkshopPage { uint8_t unk00[0x3a]; };

struct PipboyMenu {
    void* vtable;
    uint8_t unk08[0x18];
    MovieValue menuObject;
    uint8_t unk40[0xb0];
    MovieValue dataObject;
    QuestPage quest;
    InventoryPage inventory;
    RadioPage radio;
    MapPage map;
    uint32_t unk210;
    uint32_t unk214;
    uint64_t unk218;
    WorkshopPage workshop;
    bool favorites;
};

struct MarkerHandle {
    MarkerHandle() {}
    uint32_t id;
};

struct MapData {
    MarkerHandle FUN_140c236d0(uint32_t index) throw();
};

struct PipDataManager { uint8_t unk00[0x7f0]; MapData map; };

struct PipManager {
    uint8_t unk00[0x1a8];
    uint32_t unk1A8;
    float unk1AC;
    uint8_t unk1B0[8];
    MarkerHandle marker;
};

struct Interface {
    uint8_t unk00[0x120];
    uint8_t eventSource[0xe0];
    uint32_t unk200;
};

struct ItemSelection {
    ItemSelection() {}
    uint64_t unk[4];
};

extern PipManager* DAT_1459d9dd0;
extern uint32_t DAT_145a68260;
extern uint32_t DAT_145a68268[5];
extern void* DAT_1459da218;
extern void* DAT_1459da210;
extern PipDataManager* DAT_1458d0af0;
extern void* DAT_1458d0ac8;
extern Interface* DAT_1458d0898;

void FUN_1412be2b0(const char* sound) throw();
void FUN_1412be320(const char* sound) throw();
void FUN_140c20720(PipManager* manager, uint32_t value) throw();
void FUN_140c1f810(PipManager* manager, uint32_t value) throw();
void FUN_140a01aa0(MovieValue* dst, const MovieValue* src) throw();
void FUN_140b8e890(InventoryPage* page) throw();
void FUN_140b8e9e0(InventoryPage* page) throw();
void FUN_140b95b10(PipboyMenu* menu, uint32_t page) throw();
void FUN_140b95ca0(PipboyMenu* menu, uint32_t page) throw();
void FUN_140b95a30(PipboyMenu* menu) throw();
void FUN_140f42fe0(void* a, uint32_t b, uint32_t c) throw();
void FUN_140b8e920(InventoryPage* page, uint32_t tab) throw();
void FUN_140b960f0(uint32_t a) throw();
void FUN_140b9f8c0(QuestPage* page) throw();
void FUN_140b9f970(QuestPage* page) throw();
void FUN_140b9fa80(QuestPage* page) throw();
void FUN_140b9fa00(QuestPage* page, uint32_t a) throw();
void FUN_141b285a0(void* a, uint32_t b) throw();
void FUN_141b28690(void* a, uint32_t b) throw();
void FUN_140b8e470(InventoryPage* page, int32_t a) throw();
void FUN_140b8e200(InventoryPage* page, int32_t a, MovieValue* b, MovieValue* c, MovieValue* d) throw();
void FUN_140b8e390(InventoryPage* page, int32_t a) throw();
void FUN_140b8ef30(InventoryPage* page, int32_t a, uint32_t b) throw();
void FUN_140b8e5e0(InventoryPage* page, int32_t a, uint32_t b) throw();
ItemSelection FUN_140a220e0(const MovieValue* a) throw();
void FUN_140b8eb40(InventoryPage* page, const ItemSelection& a) throw();
void FUN_140b8e4b0(InventoryPage* page, int32_t a) throw();
void FUN_140b8e950(InventoryPage* page) throw();
void FUN_140b8e980(InventoryPage* page) throw();
void FUN_140b8f140(uint32_t a) throw();
void FUN_140b99880(RadioPage* page, MovieValue* a) throw();
void FUN_140b99680(RadioPage* page, MovieValue* a, MovieValue* b, MovieValue* c) throw();
void FUN_140b95ed0(PipboyMenu* menu, bool a) throw();
void FUN_140b85d60(MapPage* page, MovieValue* a) throw();
void FUN_140b85e00(MapPage* page) throw();
bool FUN_140b969b0(uint32_t a) throw();
void FUN_140b94e10(PipboyMenu* menu, uint32_t a) throw();
bool FUN_140b85e40(MapPage* page, uint32_t a) throw();
void* FUN_14204bd30() throw();
void FUN_14204cb90(void* queue, void* name, uint32_t type) throw();
void FUN_140b85f30(MapPage* page) throw();
void FUN_140b88120(MapPage* page, float x, float y) throw();
void FUN_140b88100(MapPage* page) throw();
void FUN_140b87be0(MapPage* page, bool a) throw();
void FUN_140b958d0(PipboyMenu* menu) throw();
bool FUN_140cc1cf0() throw();
float FUN_140cc1a60() throw();
void FUN_140cc1b90(bool a, bool b) throw();
static inline bool IsCurrentRate(double rate) { return FUN_140cc1a60() == (float)rate; }
void FUN_140b9b250(WorkshopPage* page) throw();
void FUN_140b14510(void* source, MenuModeEvent* event) throw();

void FUN_140b94080(PipboyMenu* menu, CallParams* params)
{
    switch (params->userData) {
    case 0:
        if (params->argCount == 1 && params->args->IsString())
            FUN_1412be2b0(params->args->GetString());
        break;

    case 1:
        FUN_140c20720(DAT_1459d9dd0, 3);
        FUN_1412be320("UIMenuPopUpGeneric");
        break;

    case 2:
        if (params->argCount == 1) {
            MovieValue* data = &menu->dataObject;
            FUN_140a01aa0(data, params->args);
            data->Set("CurrentPage", MovieValue(DAT_145a68260));
            data->Set("CurrentTab", MovieValue(DAT_145a68268[DAT_145a68260]));
            FUN_140c20720(DAT_1459d9dd0, 0);
            FUN_140b8e890(&menu->inventory);
            FUN_140b8e9e0(&menu->inventory);
            FUN_140b95ca0(menu, DAT_145a68260);
            FUN_140b95a30(menu);
        }
        break;

    case 3:
        if (params->argCount == 1) {
            MovieValue* arg = params->args;
            if (arg->GetType() == MovieValue::UInt) {
                if (DAT_145a68260 != arg->data.integer) {
                    FUN_140b95b10(menu, DAT_145a68260);
                    if (DAT_145a68260 < params->args->data.integer)
                        FUN_1412be2b0("UIPipBoyRotaryVerticalDown");
                    else
                        FUN_1412be2b0("UIPipBoyRotaryVerticalUp");
                    FUN_140c20720(DAT_1459d9dd0, 2);
                    DAT_145a68260 = params->args->data.integer;
                    menu->dataObject.Set("CurrentPage", MovieValue(params->args->data.integer));
                    menu->dataObject.Set("CurrentTab", MovieValue(DAT_145a68268[DAT_145a68260]));
                    FUN_140b95ca0(menu, DAT_145a68260);
                    FUN_140b95a30(menu);
                }
            }
        }
        break;

    case 4:
        if (params->argCount == 1) {
            MovieValue* arg = params->args;
            if (arg->GetType() == MovieValue::UInt) {
                const char* sound;
                if (DAT_145a68268[DAT_145a68260] < arg->data.integer) {
                    FUN_140f42fe0(DAT_1459da218, 0x82, 2);
                    sound = "UIPipBoyRotaryHorizontalRight";
                } else {
                    FUN_140f42fe0(DAT_1459da218, 0x83, 2);
                    sound = "UIPipBoyRotaryHorizontalLeft";
                }
                FUN_1412be2b0(sound);
                FUN_140c20720(DAT_1459d9dd0, 1);
                DAT_145a68268[DAT_145a68260] = params->args->data.integer;
                menu->dataObject.Set("CurrentTab", MovieValue(params->args->data.integer));
                switch (DAT_145a68260) {
                case 1:
                    FUN_140b8e920(&menu->inventory, DAT_145a68268[1]);
                    break;
                }
                FUN_140b960f0(5);
                FUN_140b95a30(menu);
            }
        }
        break;

    case 5:
        FUN_140b9f8c0(&menu->quest);
        break;

    case 6:
        FUN_140b9f970(&menu->quest);
        break;

    case 7:
        FUN_140c1f810(DAT_1459d9dd0, 2);
        FUN_140b9fa80(&menu->quest);
        FUN_1412be320("UIMenuOK");
        break;

    case 8:
        if (params->argCount == 1) {
            MovieValue* arg = params->args;
            if (arg->GetType() == MovieValue::UInt) {
                if (DAT_1459d9dd0->unk1A8 == 0)
                    FUN_140b9fa00(&menu->quest, arg->data.integer);
            }
        }
        break;

    case 9:
        FUN_140b9fa80(&menu->quest);
        break;

    case 10:
        FUN_141b285a0(DAT_1459da210, 0x17);
        break;

    case 11:
        FUN_141b28690(DAT_1459da210, 0x17);
        break;

    case 12:
        if (params->argCount == 1) {
            MovieValue* arg = params->args;
            if (arg->GetType() == MovieValue::Int)
                FUN_140b8e470(&menu->inventory, arg->data.sinteger);
        }
        break;

    case 13:
        if (params->argCount == 4) {
            MovieValue* arg = params->args;
            if (arg[0].GetType() == MovieValue::Int && arg[1].GetType() == MovieValue::Array && arg[2].GetType() == MovieValue::Array)
                FUN_140b8e200(&menu->inventory, arg[0].data.sinteger, &arg[1], &arg[2], &arg[3]);
        }
        break;

    case 14:
        if (params->argCount == 1) {
            MovieValue* arg = params->args;
            if (arg->GetType() == MovieValue::Int)
                FUN_140b8e390(&menu->inventory, arg->data.sinteger);
        }
        break;

    case 15:
        if (params->argCount == 2) {
            MovieValue* arg = params->args;
            if (arg[0].GetType() == MovieValue::Int && arg[1].GetType() == MovieValue::UInt)
                FUN_140b8ef30(&menu->inventory, arg[0].data.sinteger, arg[1].data.integer);
        }
        break;

    case 16:
        if (params->argCount == 2) {
            MovieValue* arg = params->args;
            if (arg[0].GetType() == MovieValue::Int && arg[1].GetType() == MovieValue::UInt)
                FUN_140b8e5e0(&menu->inventory, arg[0].data.sinteger, arg[1].data.integer);
        }
        break;

    case 17:
        if (params->argCount == 1)
            FUN_140b8eb40(&menu->inventory, FUN_140a220e0(params->args));
        break;

    case 18:
        if (params->argCount == 1) {
            MovieValue* arg = params->args;
            if (arg->GetType() == MovieValue::Int)
                FUN_140b8e4b0(&menu->inventory, arg->data.sinteger);
        }
        break;

    case 19:
        if (params->argCount == 1) {
            MovieValue* arg = params->args;
            if (arg->GetType() == MovieValue::Boolean) {
                if (arg->data.boolean)
                    FUN_140b8e950(&menu->inventory);
                else
                    FUN_140b8e980(&menu->inventory);
                FUN_140c20720(DAT_1459d9dd0, 3);
            }
        }
        break;

    case 20:
        if (params->argCount == 1) {
            MovieValue* arg = params->args;
            if (arg->GetType() == MovieValue::UInt)
                FUN_140b8f140(arg->data.integer);
        }
        break;

    case 21:
        if (params->argCount == 1)
            FUN_140b99880(&menu->radio, params->args);
        break;

    case 22:
        if (params->argCount == 3) {
            MovieValue* arg = params->args;
            if (arg->GetType() == MovieValue::Array)
                FUN_140b99680(&menu->radio, &arg[0], &arg[1], &arg[2]);
        }
        break;

    case 23:
        if (params->argCount == 1) {
            MovieValue* arg = params->args;
            if (arg->GetType() == MovieValue::UInt) {
                menu->unk210 = arg->data.integer;
                FUN_140b95ed0(menu, true);
                MovieValue page(3u);
                menu->menuObject.Invoke("TryToSetPage", 0, &page, 1);
            }
        }
        break;

    case 24:
        if (params->argCount == 1) {
            MovieValue* arg = params->args;
            if (arg->GetType() == MovieValue::UInt) {
                menu->unk214 = arg->data.integer;
                FUN_140b95ed0(menu, true);
                MovieValue page(3u);
                menu->menuObject.Invoke("TryToSetPage", 0, &page, 1);
            }
        }
        break;

    case 25:
        if (params->argCount == 1)
            FUN_140b85d60(&menu->map, params->args);
        break;

    case 26:
        FUN_140b85e00(&menu->map);
        break;

    case 30:
        params->retVal->SetBoolean(FUN_140b969b0(params->args->data.integer));
        break;

    case 31:
        FUN_140b94e10(menu, params->args->data.integer);
        break;

    case 29:
        if (params->argCount == 1) {
            MovieValue* arg = params->args;
            if (arg->GetType() == MovieValue::UInt) {
                if (FUN_140b85e40(&menu->map, arg->data.integer)) {
                    MarkerHandle marker = DAT_1458d0af0->map.FUN_140c236d0(params->args->data.integer);
                    DAT_1459d9dd0->marker = marker;
                    void* queue = DAT_1458d0ac8;
                    FUN_14204cb90(queue, FUN_14204bd30(), 3);
                }
            }
        }
        break;

    case 32:
        FUN_140b85f30(&menu->map);
        break;

    case 33:
        if (params->argCount == 2) {
            MovieValue* arg = params->args;
            if (arg[0].GetType() == MovieValue::Number && arg[1].GetType() == MovieValue::Number) {
                FUN_140b88120(&menu->map, (float)arg[0].data.floating, (float)arg[1].data.floating);
                FUN_140b95a30(menu);
            }
        }
        break;

    case 34:
        FUN_140b88100(&menu->map);
        FUN_140b95a30(menu);
        break;

    case 35:
        FUN_140c20720(DAT_1459d9dd0, 4);
        FUN_140b95ed0(menu, DAT_145a68268[3] == 1);
        FUN_140b95a30(menu);
        break;

    case 36:
        if (params->argCount == 1) {
            MovieValue* arg = params->args;
            if (arg->GetType() == MovieValue::Boolean)
                FUN_140b87be0(&menu->map, arg->data.boolean);
        }
        break;

    case 37:
        if (params->argCount == 1) {
            MovieValue* arg = params->args;
            if (arg->GetType() == MovieValue::Boolean) {
                menu->favorites = arg->data.boolean;
                FUN_140b958d0(menu);
                FUN_140c20720(DAT_1459d9dd0, 3);
            }
        }
        break;

    case 38:
        if (params->argCount == 1) {
            MovieValue value(params->args[0]);
            if (FUN_140cc1cf0() && IsCurrentRate(value.data.floating)) {
                FUN_140b9b250(&menu->workshop);
                FUN_140cc1b90(false, true);
            } else {
                FUN_140cc1b90(true, true);
                DAT_1459d9dd0->unk1AC = (float)value.data.floating;
            }
        }
        break;

    case 39:
        if (params->argCount == 1) {
            MovieValue* arg = params->args;
            if (arg->GetType() == MovieValue::Boolean) {
                if (arg->data.boolean) {
                    menu->favorites = true;
                    FUN_140b958d0(menu);
                    FUN_140c20720(DAT_1459d9dd0, 3);
                    FUN_1412be2b0("UIPipBoyFavoriteMenuUp");
                    FUN_140b14510(DAT_1458d0898->eventSource, &MenuModeEvent(BSFixedString("OnEnterPipBoyFavorites")));
                } else {
                    menu->favorites = false;
                    FUN_140b958d0(menu);
                    FUN_140c20720(DAT_1459d9dd0, 3);
                    FUN_1412be2b0("UIPipBoyFavoriteMenuDown");
                    FUN_140b14510(DAT_1458d0898->eventSource, &MenuModeEvent(BSFixedString("OnExitPipBoyFavorites")));
                }
            }
        }
        break;

    case 40:
        if (params->argCount == 1) {
            MovieValue* arg = params->args;
            if (arg->GetType() == MovieValue::Boolean) {
                if (arg->data.boolean) {
                    DAT_1458d0898->unk200++;
                } else if (DAT_1458d0898->unk200 != 0) {
                    DAT_1458d0898->unk200--;
                }
            }
        }
        break;
    }
}
}   // namespace f4m_140b94080

// @f4 0x140b94eb0
namespace f4m_140b94eb0 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    BSFixedString(const BSFixedString& arString) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& arString) throw();
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

enum INPUT_DEVICE
{
    INPUT_DEVICE_NONE = -1,
    INPUT_DEVICE_KEYBOARD = 0,
    INPUT_DEVICE_MOUSE = 1,
    INPUT_DEVICE_GAMEPAD = 2
};

enum INPUT_EVENT_TYPE
{
    INPUT_EVENT_TYPE_BUTTON = 0,
    INPUT_EVENT_TYPE_NONE = 7
};

enum HANDLED_RESULT
{
    HANDLED_RESULT_UNHANDLED = 0,
    HANDLED_RESULT_CONTINUE = 1,
    HANDLED_RESULT_STOP = 2
};

// src: PC_PDB_2019 (InputEvent)
class InputEvent
{
public:
    InputEvent() : eDevice(INPUT_DEVICE_NONE), iDeviceID(0), eEventType(INPUT_EVENT_TYPE_NONE), pNext(0), uiTimeCode(0xFFFFFFFF), eHandled(HANDLED_RESULT_UNHANDLED) {}
    virtual ~InputEvent() {}
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    INPUT_DEVICE eDevice;
    int iDeviceID;
    INPUT_EVENT_TYPE eEventType;
    InputEvent* pNext;
    unsigned int uiTimeCode;
    mutable HANDLED_RESULT eHandled;
};

// src: PC_PDB_2019 (IDEvent)
class IDEvent : public InputEvent
{
public:
    IDEvent() : strUserEvent(BSShaderDataEmptyPath()), iIDCode(-1), bDisabled(false) {}

    BSFixedString strUserEvent;
    int iIDCode;
    bool bDisabled;
};

// src: PC_PDB_2019 (ButtonEvent)
class ButtonEvent : public IDEvent
{
public:
    ButtonEvent() : fValue(0.0f), fHeldDownSecs(0.0f) { eEventType = INPUT_EVENT_TYPE_BUTTON; }

    void Init(INPUT_DEVICE aeDevice, int aiDeviceID, int aiIDCode, float afValue, float afHeldDownSecs) throw();
    bool QJustPressed() const { return fValue != 0.0f && fHeldDownSecs == 0.0f; }
    bool QReleased() const { return fValue == 0.0f && fHeldDownSecs >= 0.0f; }

    float fValue;
    float fHeldDownSecs;
};

namespace UserEvents
{
const BSFixedString& QL3() throw();
const BSFixedString& QZoomOut();
} // namespace UserEvents

// src: PC_PDB_2019 (BSInputEventUser)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void HandleEvent(const ButtonEvent* apEvent);

    bool bInputEventHandlingEnabled;
};

// src: PC_PDB_2019 (IMenu)
class IMenu : public BSInputEventUser
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent) throw();
};

// IMenu::ShouldHandleEvent(const ButtonEvent*): its symbol spells ButtonEvent as a struct.
bool FUN_14210f6f0(IMenu* apMenu, const ButtonEvent* apEvent);

// src: PC_PDB_2019 (GameMenuBase)
class GameMenuBase : public IMenu
{
};

// src: PC_PDB_2019 (PipboyMenu)
class PipboyMenu : public GameMenuBase
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);
};

// src: PC_PDB_2019 (BSInputEventReceiver)
class PipboyManagerSink
{
public:
    virtual ~PipboyManagerSink();
};

// src: PC_PDB_2019 (PipboyManager)
class PipboyManager : public PipboyManagerSink, public BSInputEventUser
{
public:
    void StartExamineMode();
    void StopExamineMode();
};

// src: PC_PDB_2019 (BSInputEnableLayer)
class BSInputEnableLayer
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    unsigned int DecRef();

    unsigned int uiLayerID;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    __forceinline void Release()
    {
        T* pOld = 0;
        if (pObject)
        {
            pOld = pObject;
            pObject = 0;
        }
        if (pOld && pOld->DecRef() == 0)
            MemoryManager::Instance().Deallocate(pOld, false);
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace UserEvents
{
enum SENDER_ID
{
    SENDER_ID_NONE = 0,
    SENDER_ID_MENU = 1,
    SENDER_ID_PIPBOY = 2
};
} // namespace UserEvents

// src: PC_PDB_2019 (BSInputEnableManager)
class BSInputEnableManager
{
    friend class PipboyMenu;

public:
    bool AllocateNewLayer(BSTSmartPointer<BSInputEnableLayer>& arspLayer, const char* apDebugName);

private:
    void EnableOtherEvent(unsigned int auiLayerID, unsigned int auiFlags, bool abEnable, UserEvents::SENDER_ID aeSender);
};

// src: PC_PDB_2019 (BSPCGamepadDeviceHandler)
class BSPCGamepadDeviceHandler
{
public:
    virtual ~BSPCGamepadDeviceHandler();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual bool IsEnabled() const;
};

class BSInputDeviceManager;

// BSInputDeviceManager: the gamepad handler getter.
BSPCGamepadDeviceHandler* FUN_141b2bfd0(BSInputDeviceManager* apManager);

extern BSInputDeviceManager* DAT_145a5f668;
extern PipboyManager* DAT_1459d9dd0;
extern BSInputEnableManager* DAT_1458d0780;
extern BSTSmartPointer<BSInputEnableLayer> DAT_145a682a0;

// The function-local strings "Select" and "ZoomIn", their guards and their atexit destructors.
extern BSFixedString DAT_145a68320;
extern unsigned int DAT_145a68328;
void FUN_142bcf1c0();
extern BSFixedString DAT_145a673a0;
extern unsigned int DAT_145a673a8;
void FUN_142bcc7f0();

// src: PC_PDB_2019 0x140b94eb0
void PipboyMenu::HandleEvent(const ButtonEvent* apEvent)
{
    bool bGamepad = FUN_141b2bfd0(DAT_145a5f668) && FUN_141b2bfd0(DAT_145a5f668)->IsEnabled();
    if (!(DAT_145a68328 & 1))
    {
        DAT_145a68328 |= 1;
        new (&DAT_145a68320) BSFixedString("Select");
        atexit(FUN_142bcf1c0);
    }
    if (apEvent->QUserEvent() == DAT_145a68320)
    {
        if (apEvent->QJustPressed() && !bGamepad)
        {
            DAT_1459d9dd0->StartExamineMode();
            DAT_1458d0780->AllocateNewLayer(DAT_145a682a0, "Pipboy Examine Mode Input Layer");
            DAT_1458d0780->EnableOtherEvent(DAT_145a682a0->uiLayerID, 0x200, false, UserEvents::SENDER_ID_PIPBOY);
        }
        else if (apEvent->QReleased())
        {
            if (bGamepad)
            {
                ButtonEvent tempEvent;
                tempEvent.Init(INPUT_DEVICE_GAMEPAD, 0, 0, 0.0f, 0.0f);
                tempEvent.strUserEvent = UserEvents::QL3();
                IMenu::HandleEvent(&tempEvent);
            }
            else
            {
                DAT_1459d9dd0->StopExamineMode();
                DAT_145a682a0.Release();
            }
        }
        apEvent->eHandled = HANDLED_RESULT_STOP;
    }
    if (DAT_1459d9dd0->ShouldHandleEvent(apEvent))
        DAT_1459d9dd0->HandleEvent(apEvent);
    if (FUN_14210f6f0(this, apEvent))
        IMenu::HandleEvent(apEvent);
    if (apEvent->eHandled != HANDLED_RESULT_STOP)
    {
        if (!(DAT_145a673a8 & 1))
        {
            DAT_145a673a8 |= 1;
            new (&DAT_145a673a0) BSFixedString("ZoomIn");
            atexit(FUN_142bcc7f0);
        }
        if (apEvent->QUserEvent() == DAT_145a673a0 || apEvent->QUserEvent() == UserEvents::QZoomOut())
            apEvent->eHandled = HANDLED_RESULT_STOP;
    }
}
}   // namespace f4m_140b94eb0
