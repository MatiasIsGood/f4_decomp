// src/f4staging/f4blk_141260000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <memory>
#include <intrin.h>

// @f4 0x141263490
namespace f4m_141263490 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ScopedMemoryContext_141263490
{
    explicit ScopedMemoryContext_141263490(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141263490() throw() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class Allocator_141263490
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* Allocate(size_t size, uint32_t alignment) throw();
};
extern Allocator_141263490* DAT_146577eb0;

class __declspec(novtable) SWFToCodeFunctionHandler
{
public:
    virtual void Dummy0();
    uint64_t field08;
};

class __declspec(novtable) BSInputEventUser
{
public:
    virtual void Dummy1();
    uint64_t field18;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    uint8_t pad20[0x58 - 0x20];
    uint32_t menuFlags;             // 0x58
    uint8_t pad5c[0xe0 - 0x5c];
};

class GameMenuBase_FUN_140b324e0 : public IMenu
{
public:
    GameMenuBase_FUN_140b324e0() throw();
};

class ConsoleNativeUIMenu : public GameMenuBase_FUN_140b324e0
{
public:
    ConsoleNativeUIMenu() throw() : bFlag(false) { menuFlags |= 1; }
    static void* operator new(size_t size) throw() { return DAT_146577eb0->Allocate(size, 0); }
    virtual void Dummy2();

    bool bFlag;                     // 0xe0
};

struct UIMessage;
extern char* g_pConsoleNativeUIMenuNameA;

template <class T, char** Name>
struct TMenuFactory
{
    static IMenu* CreateMenu(const UIMessage& arMessage);
};

// src: PC_PDB_2019 0x141263490
template <class T, char** Name>
IMenu* TMenuFactory<T, Name>::CreateMenu(const UIMessage& arMessage)
{
    ScopedMemoryContext_141263490 scope(0x42);
    return new T();
}

template struct TMenuFactory<ConsoleNativeUIMenu, &g_pConsoleNativeUIMenuNameA>;
}   // namespace f4m_141263490

// @f4 0x141263750
namespace f4m_141263750 {
namespace Scaleform {
// A counted pointer of Scaleform.  src: PC_PDB_2019 (class name)
template <class C>
class Ptr {
public:
    C* pObject;
};
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie scales to the screen.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum ScaleModeType {
        SM_NoScale = 0,
        SM_ShowAll = 1,
    };
};
}  // namespace GFx
}  // namespace Scaleform

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
};

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the argument and gives it to the pointer.  src: PC_PDB_2019 (bound name)
    template <class T, class A, class B>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument1, B& argument2);
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
};

class UIMessage;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    uint8_t pad08[8];
};
// An object that takes input events.  src: PC_PDB_2019 (class name)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
};
// A menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value menuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;         // +40
    uint8_t pad48[0x10];
    unsigned int menuFlags;                                // +58
    uint8_t pad5C[0x14];
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:

public:
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> buttonHintBar;    // +88
    uint8_t pad90[0x50];
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
struct InvInterfaceStateChangeEvent;
class MenuOpenCloseEvent;

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and bases)
class ContainerMenuBase : public GameMenuBase, public BSTEventSink<InvInterfaceStateChangeEvent>,
    public BSTEventSink<MenuOpenCloseEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    ContainerMenuBase(const char* apMenuName);
    uint8_t padF0[0x340];
};

// A counter the container menu raises when it opens.  src: reasoned
struct ContainerMenuCounters {
    uint8_t pad000[0x1b0];
    unsigned int uiContainerMenusOpened;         // +1B0
};
extern ContainerMenuCounters* DAT_1467220e8;
// The alpha of the shaded objects.  src: reasoned
extern float DAT_142c48d60;

// The container menu.  src: PC_PDB_2019 (class name and field names)
class ContainerMenu : public ContainerMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    ContainerMenu(const UIMessage& arMessage);
    virtual ~ContainerMenu();

    std::unique_ptr<BSGFxShaderFXTarget> pPickpocketInfo_mc;   // +430
    unsigned int uiValueStolenFromContainer;                   // +438
    bool bContainerAccessed;                                   // +43C
    bool bAddedTempItems;                                      // +43D
    bool bPlantedExplosiveWeapon;                              // +43E
    bool ContainerIsAnimatingOpen;                             // +43F
};

// Builds the container menu: the pickpocket panel, shaded for the HUD, and counts the opening.
// src: PC_PDB_2019 0x141263750
ContainerMenu::ContainerMenu(const UIMessage&)
    : ContainerMenuBase("ContainerMenu"), uiValueStolenFromContainer(0), bContainerAccessed(false),
      bAddedTempItems(false), bPlantedExplosiveWeapon(false), ContainerIsAnimatingOpen(false)
{
    BSGFxObject::make_unique_ptr(pPickpocketInfo_mc, *uiMovie.pObject, "root1.FilterHolder_mc.Menu_mc.PickpocketInfo_mc");
    pPickpocketInfo_mc->CreateAndSetFiltersToHUD(kGameplayHUDColor, DAT_142c48d60);
    shaderFXObjects.push_back(pPickpocketInfo_mc.get());
    ++DAT_1467220e8->uiContainerMenusOpened;
}
}   // namespace f4m_141263750

// @f4 0x1412638c0
namespace f4m_1412638c0 {
// FUN_1412638c0: the container menu's message handler (open, close, item changes, updates).

class BSFixedString {
public:
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    void* data;
};

struct MenuModeEvent {
    MenuModeEvent(const BSFixedString& text) : name(text), arg(0) {}
    BSFixedString name;
    void* arg;
};

struct MovieValue;
struct MovieObjects;
bool FUN_1420b1d20(MovieObjects* objects, void* data, MovieValue* result, const char* name, const MovieValue* args, size_t count, bool isDisplay);
void FUN_1420b9c80(MovieObjects* objects, MovieValue* value, void* data);

struct MovieValue {
    MovieValue() : objects(0), type(0) {}
    MovieValue(const char* text) : objects(0), type(6) { value.text = text; }
    MovieValue(uint32_t number) : objects(0), type(4) { value.number = number; }
    ~MovieValue()
    {
        if ((bool)((type >> 6) & 1)) {
            FUN_1420b9c80(objects, this, value.data);
            objects = 0;
        }
        type = 0;
    }
    void SetString(const char* text) { type = 6; value.text = text; }
    void SetUInt(uint32_t number) { type = 4; value.number = number; }
    bool Invoke(const char* name, MovieValue* result, const MovieValue* args, size_t count)
    {
        return FUN_1420b1d20(objects, value.data, result, name, args, count, (type & 0x8f) == 10);
    }

    MovieObjects* objects;
    uint32_t type;
    union {
        const char* text;
        uint32_t number;
        void* data;
    } value;
    void* unk18;
};

struct HandleCount {
    virtual void Unk00();
    virtual void DeleteThis();
    long count;
};

struct KeywordList {
    virtual void Unk00();
    virtual bool HasKeyword(void* keyword, void* instance);
};

struct BaseForm {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t formType;
};

struct Reference {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t formType;
    uint8_t unk1B[5];
    HandleCount handleCount;
    uint8_t unk30[0x20];
    KeywordList keywords;
    uint8_t unk58[0x88];
    BaseForm* base;
    uint8_t unkE8[0x18];
    void* unk100;
};

struct ReferencePtr {
    ReferencePtr(Reference* object) : ref(object) {}
    ~ReferencePtr()
    {
        if (ref) {
            HandleCount* handle = &ref->handleCount;
            if ((_InterlockedDecrement(&handle->count) & 0x3ff) == 0)
                handle->DeleteThis();
        }
    }
    Reference* ref;
};

struct MenuMessage {
    virtual void Unk00();
    virtual void Unk01();
    virtual void* GetData();
    void* menuName;
    uint32_t type;
};

struct ObjectHandle {
    uint32_t id;
};

inline bool operator==(const ObjectHandle& left, const ObjectHandle& right)
{
    return left.id == right.id;
}

struct ItemMessageData {
    uint8_t unk00[0x18];
    ObjectHandle handle;
    uint32_t unk1C;
    void* item;
};

struct OpenMessageData {
    uint8_t unk00[0x18];
    uint32_t handle;
    uint32_t mode;
    bool flag;
};

struct PlayerObject {
    void* vtable;
    uint8_t unk08[0x2f8];
    void* unk300;
};

struct Interface {
    uint8_t unk00[0x120];
    uint8_t eventSource[0xc0];
    uint32_t unk1E0;
};

struct ItemSet {
    void* unk[3];
};

struct ContainerMenu {
    void* vtable;
    uint8_t unk08[0x18];
    MovieValue menuObject;
    uint8_t unk40[0x18];
    uint32_t flags;
    uint8_t unk5C[0x11c];
    void* unk178;
    uint8_t unk180[0x260];
    ItemSet playerItems;
    ItemSet containerItems;
    uint32_t mode;
    uint8_t unk414[0x14];
    ObjectHandle containerHandle;
    uint8_t unk42C;
    bool unk42D;
    uint8_t unk42E[0xa];
    uint32_t unk438;
    uint8_t unk43C[3];
    bool unk43F;
};

struct FadeParams {
    float unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

struct ContextSave {
    ContextSave(uint32_t context);
    void Restore();
    uint32_t saved;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

inline ContextSave::ContextSave(uint32_t context)
{
    saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = context;
}

inline void ContextSave::Restore()
{
    DAT_146a8c9c0 = saved;
}

uint32_t FUN_14210ee50(ContainerMenu* menu);
bool FUN_140b01750(ItemSet* set, void** item);
void FUN_140b01f50(ItemSet* set, void** item);
uint16_t FUN_140e749a0(void* a);
void FUN_140e3c9c0(void* a, PlayerObject* player, bool b);
void FUN_141266150(ContainerMenu* menu);
void FUN_14000ac90(const uint32_t* handle, Reference** out);
void* FUN_1401e29d0();
void FUN_140b14510(void* source, MenuModeEvent* event);
void FUN_141265c00(ContainerMenu* menu);
int FUN_1401439b0(Reference* ref);
void FUN_140142c10(Reference* ref, PlayerObject* player);
void* FUN_14047ed20(Reference* ref);
void FUN_140d828f0(PlayerObject* player, Reference* ref, int a, int b, uint32_t c, void* d, bool e);
void FUN_140eba8c0(PlayerObject* player);
void FUN_140b0b7a0(ContainerMenu* menu, uint32_t* handle);
void FUN_140b0b810(ContainerMenu* menu, uint32_t mode);
const char* FUN_1405b40b0(BaseForm* base);
const char* FUN_14040b760(Reference* ref);
void FUN_141265a80(ContainerMenu* menu);
bool FUN_1409cc980(Reference* actor);
void* FUN_1401e2a50();
bool FUN_140400050(Reference* ref, void* keyword);
BaseForm* FUN_140da8e60(Reference* actor);
uint8_t FUN_140099c90(void* a);
void FUN_141265b00(ContainerMenu* menu);
void FUN_1420f1d40(void* a, bool b);
void FUN_140b0c110(ContainerMenu* menu);
void* FUN_14204ab90();
void FUN_1420440d0(Interface* ui, void* a, bool b);
void FUN_141ba3c40(void* a, FadeParams* params);

extern ObjectHandle DAT_145aa4390;
extern PlayerObject* DAT_145aa4388;
extern void* DAT_145adb588;
extern Interface* DAT_1458d0898;

static inline void* GetInventory(PlayerObject* player)
{
    return player->unk300;
}

static inline Reference* Lookup(const uint32_t* handle)
{
    Reference* object = 0;
    FUN_14000ac90(handle, &object);
    return object;
}

static inline bool Contains(ItemSet* set, void* item)
{
    return FUN_140b01750(set, &item);
}

static inline void Insert(ItemSet* set, void* item)
{
    FUN_140b01f50(set, &item);
}

static inline void SetVisible(ContainerMenu* menu, bool value)
{
    (*(void (**)(ContainerMenu*, bool))(*(uint8_t**)menu + 0x100))(menu, value);
}

static inline void SetList(ContainerMenu* menu, bool value, int index)
{
    (*(void (**)(ContainerMenu*, bool, int))(*(uint8_t**)menu + 0xf0))(menu, value, index);
}

static inline void RefreshPlayer(ItemMessageData* data)
{
    if (data->handle == DAT_145aa4390) {
        if (FUN_140e749a0(GetInventory(DAT_145aa4388)))
            FUN_140e3c9c0(DAT_145aa4388->unk300, DAT_145aa4388, true);
    }
}

uint32_t FUN_1412638c0(ContainerMenu* menu, MenuMessage* message)
{
    uint32_t result = 0;
    uint32_t value; // one scratch number: the menu mode on close, the sender handle on item changes
    ContextSave context(0x42);

    switch (message->type) {
    case 0:
        if (menu->unk43F) {
            ReferencePtr container(Lookup(&menu->containerHandle.id));
            if (!container.ref || FUN_1401439b0(container.ref) != 2) {
                Interface* ui = DAT_1458d0898;
                FUN_1420440d0(ui, FUN_14204ab90(), true);
                menu->unk43F = false;
            }
        }
        if (!(DAT_1458d0898->unk1E0 > 0) && !menu->unk42D) {
            void* target = (*(void* (**)(PlayerObject*, bool))(*(uint8_t**)DAT_145aa4388 + 0x458))(DAT_145aa4388, true);
            if (target) {
                FadeParams params;
                params.unk08 = 0;
                params.unk10 = 0x200;
                params.unk18 = 0;
                params.unk00 = 0.0f;
                FUN_141ba3c40(target, &params);
            }
        }
        result = 2;
        break;

    case 1: {
        OpenMessageData* data = (OpenMessageData*)message->GetData();
        uint32_t handle = data->handle;
        FUN_140b0b7a0(menu, &handle);
        FUN_140b0b810(menu, data->mode);
        if (data->flag) {
            menu->flags &= ~1u;
            menu->unk43F = true;
        }
        ReferencePtr container(Lookup(&menu->containerHandle.id));
        if (container.ref && container.ref->keywords.HasKeyword(FUN_1401e29d0(), 0))
            FUN_140b14510(DAT_1458d0898->eventSource, &MenuModeEvent(BSFixedString("PowerArmorTransferEntered")));

        const char* title = "$CONTAINER";
        if (menu->mode == 5) {
            title = "$JUNK JET";
        } else if (menu->mode == 7) {
            title = "$SYRINGER";
        } else if (container.ref) {
            BaseForm* base = container.ref->base;
            if (!(base && base->formType == 0x2d) || ((title = FUN_1405b40b0(base)) != 0 && *title))
                title = FUN_14040b760(container.ref);
        }

        MovieValue args[2] = { MovieValue(title), MovieValue(menu->mode) };
        menu->menuObject.Invoke("SetContainerInfo", 0, args, 2);
        FUN_141265a80(menu);

        if (menu->mode == 2) {
            FUN_140b14510(DAT_1458d0898->eventSource, &MenuModeEvent(BSFixedString("PickpocketingEntered")));
            if (container.ref) {
                Reference* actor = container.ref->formType == 0x41 ? container.ref : 0;
                if (actor && FUN_1409cc980(actor) && !FUN_140400050(container.ref, FUN_1401e2a50())) {
                    if (!(FUN_140da8e60(actor) && FUN_140da8e60(actor)->unk08[0x1c] == 0x2c)) {
                        if (FUN_140099c90(actor->unk100) == 2)
                            FUN_141265b00(menu);
                    }
                }
            }
        }

        FUN_1420f1d40(menu->unk178, menu->mode - 1 <= 1);
        SetVisible(menu, false);
        SetVisible(menu, true);
        menu->menuObject.Invoke("InvalidateLists", 0, 0, 0);
        SetList(menu, false, 0);
        SetList(menu, true, 0);
        FUN_140b0c110(menu);
        break;
    }

    case 3: {
        ReferencePtr container(Lookup(&menu->containerHandle.id));
        if (container.ref && container.ref->keywords.HasKeyword(FUN_1401e29d0(), 0))
            FUN_140b14510(DAT_1458d0898->eventSource, &MenuModeEvent(BSFixedString("PowerArmorTransferExited")));
        if (menu->mode == 2)
            FUN_140b14510(DAT_1458d0898->eventSource, &MenuModeEvent(BSFixedString("PickpocketingExited")));
        FUN_141265c00(menu);
        if (container.ref) {
            if (FUN_1401439b0(container.ref) == 1)
                FUN_140142c10(container.ref, DAT_145aa4388);
            value = menu->mode;
            if ((value == 1 || value == 8) && menu->unk438 > 0) {
                PlayerObject* player = DAT_145aa4388;
                FUN_140d828f0(player, container.ref, 0, 0, menu->unk438, FUN_14047ed20(container.ref), true);
            } else if (value == 5 || value == 7) {
                FUN_140eba8c0(DAT_145aa4388);
            }
        }
        break;
    }

    case 6:
        if (message->GetData()) {
            ItemMessageData* data = (ItemMessageData*)message->GetData();
            if (data->item == DAT_145adb588)
                FUN_141266150(menu);
        }
        break;

    case 7:
        if (message->GetData()) {
            ItemMessageData* data = (ItemMessageData*)message->GetData();
            value = data->handle.id;
            if (value == DAT_145aa4390.id || value == menu->containerHandle.id) {
                void* item = data->item;
                if (item) {
                    if (value == DAT_145aa4390.id && !Contains(&menu->playerItems, item))
                        Insert(&menu->playerItems, item);
                    else if (value == menu->containerHandle.id && !Contains(&menu->containerItems, item))
                        Insert(&menu->containerItems, item);
                } else {
                    SetVisible(menu, value == menu->containerHandle.id);
                    menu->menuObject.Invoke("InvalidateLists", 0, 0, 0);
                    RefreshPlayer(data);
                }
            }
        }
        break;

    default:
        if (!menu->unk42D)
            result = FUN_14210ee50(menu);
        break;
    }

    context.Restore();
    return result;
}
}   // namespace f4m_1412638c0
