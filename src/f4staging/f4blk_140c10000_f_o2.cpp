// src/f4staging/f4blk_140c10000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include <stdlib.h>
#include <type_traits>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <cstdint>

// @f4 0x140c1f010
namespace f4m_140c1f010 {
void FUN_141b41d40(char*, const char*);
void FUN_142936bcc(char*);
void FUN_141b41ed0(char*, char*);
void FUN_14124a8a0(char*, uint32_t);
void FUN_140c21710(char*);
void FUN_140d5e550(char*, uint32_t);
extern char DAT_142bd3620[];
extern char DAT_145a69610[];
extern char* DAT_1458ceb28;
extern char* DAT_145ac64f0;
extern uint32_t DAT_145a69618;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c1f010(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_145a69618;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        DAT_145a69618 = value2;
        FUN_141b41d40(DAT_145a69610, "pipboyOpened");
        FUN_142936bcc(DAT_142bd3620);
    }
    uint8_t value6 = *reinterpret_cast<uint8_t*>((arg0 + 0x1C6));
    if (value6 == 0) {
        *reinterpret_cast<uint8_t*>((arg0 + 0x1C6)) = 1;
        FUN_141b41ed0((arg0 + 0x190), arg1);
        char* value8 = DAT_1458ceb28;
        FUN_14124a8a0(value8, 0);
        FUN_141b41ed0((arg0 + 0x198), DAT_145a69610);
        FUN_140c21710(arg0);
        char* value12 = DAT_145ac64f0;
        FUN_140d5e550(value12, 0x7B);
    }
}
}   // namespace f4m_140c1f010

// @f4 0x140c1f0c0
namespace f4m_140c1f0c0 {
// Stand-in for the object that owns the stored slot at offset 0x188.
struct OwnerType {
    void* unused;
};

// Helpers bound by address in the shared symbol map.
void* FUN_14204c570(OwnerType* owner, void* arg);
void* FUN_140c1f010(OwnerType* owner, void* value);

// Store the argument in the owner's slot, then chain through the two helpers.
void* FUN_140c1f0c0(OwnerType* owner, void* arg) {
    *(void**)((char*)owner + 0x188) = arg;
    void* value = FUN_14204c570(owner, arg);
    return FUN_140c1f010(owner, value);
}
}   // namespace f4m_140c1f0c0

// @f4 0x140c1f0f0
namespace f4m_140c1f0f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x180];
    void* m180; // +0x180
    uint8_t pad188[0x8];
    unsigned char m190; // +0x190
    uint8_t pad191[0x7];
    unsigned char m198; // +0x198
    uint8_t pad199[0x2d];
    unsigned char m1c6; // +0x1c6
};

struct Object2
{
    void* m0; // +0x0
};

extern int DAT_1458d4178;
extern int DAT_145a69628;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145a69620[];
extern void* DAT_1458ceb28;
extern void* DAT_1458d0ac8;
extern void* DAT_1458d4170;
extern void* DAT_145ac64f0;
void* FUN_140053f30(void*, const char*);
void* FUN_140158810();
Object2* FUN_14056ea90(void*);
void* FUN_14056eb10(void*);
void* FUN_140c1f390(void*);
void* FUN_140c21710(void*);
void FUN_140d5e550(void*, int);
void* FUN_14124a8a0(void*, int);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41ed0(void*, void*);
void* FUN_141b41fe0(Object2*);
void* FUN_14204bcd0();
void* FUN_14204c270();
void* FUN_14204c570();
void* FUN_14204c990();
void* FUN_14204cb90(void*, void*, int);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();
void FUN_142bd3600();

void FUN_140c1f0f0(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    void* result;
    void* result2;
    void* result3;
    void* result4;
    Object2* result5;
    Object2* result6;
    void* result7;
    void* result8;
    void* result9;
    void* result10;
    void* result11;
    void* result12;
    void* result13;
    void* result14;
    void* value17;
    void* result15;
    void* result16;
    void* result17;
    void* result18;
    void* result19;
    void* result20;
    void* result21;
    if ((DAT_145a69628 & 1) == 0)
    {
        DAT_145a69628 = DAT_145a69628 | 1;
        result = FUN_141b41d40(DAT_145a69620, "holotapeLoaded");
        result2 = FUN_142936bcc(FUN_142bd3600);
    }
    if (apArg1->m1c6 == 0)
    {
        apArg1->m1c6 = (apArg3 == 0);
    }
    apArg1->m180 = apArg2;
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        result3 = FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        result4 = FUN_142936bcc(FUN_142b57d10);
    }
    result5 = (Object2*)FUN_14056ea90(apArg2);
    void* value14;
    if ((void*)result5->m0 != (void*)DAT_1458d4170)
    {
        result6 = (Object2*)FUN_14056ea90(apArg2);
        result7 = FUN_141b41fe0(result6);
        result8 = FUN_140053f30(result7, ".swf");
        if (result8 == 0)
        {
            goto L_fd;
        }
        result9 = FUN_14204bcd0();
        value14 = result9;
    }
    else
    {
        result10 = FUN_14056eb10(apArg2);
        void* value13;
        if (result10 != 0)
        {
            result11 = FUN_14204c570();
            value13 = result11;
        }
        else
        {
            result12 = FUN_14204c990();
            value13 = result12;
        }
        value14 = value13;
    }
    result13 = FUN_141b41ed0(&apArg1->m190, value14);
    L_fd: ;
    result14 = FUN_14124a8a0(DAT_1458ceb28, 0);
    value17 = DAT_1458d0ac8;
    result15 = FUN_14204c270();
    result16 = FUN_14204cb90(value17, result15, 0);
    if (apArg3 == 0)
    {
        result17 = FUN_141b41ed0(&apArg1->m198, DAT_145a69620);
        result18 = FUN_140c21710(apArg1);
        FUN_140d5e550(DAT_145ac64f0, 0x87);
        return;
    }
    if (apArg1->m1c6 == 0)
    {
        result19 = FUN_140158810();
        result20 = FUN_141b41ed0(&apArg1->m198, result19);
        result21 = FUN_140c1f390(apArg1);
    }
}
}   // namespace f4m_140c1f0f0

// @f4 0x140c1f290
namespace f4m_140c1f290 {
struct Object_140c1f290
{
    uint8_t unk000[0x190];       
    uint8_t unk190[0x08];        
    uint8_t unk198[0x08];        
    uint8_t unk1A0[0x26];        
    uint8_t initialized;         
};

struct Object2_140c1f290
{
    uint64_t unk00;              
};

struct Dispatch_140c1f290
{
    virtual void unk00() {}              
    virtual void unk08(void* value) {}   
};

struct GlobalState_140c1f290
{
    uint8_t unk000[0x48];        
    Dispatch_140c1f290 unk48;    
};

struct Registry_140c1f290
{
    uint64_t unk00;              
};

extern "C" {

extern Object2_140c1f290 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern Registry_140c1f290 DAT_142b57d10;
extern void* DAT_1458ceb28;
extern GlobalState_140c1f290* DAT_145aa4388;

bool FUN_1409cc980(void* object);
void FUN_141b41ed0(void* target, void* value);
void FUN_141b41d40(Object2_140c1f290* string, const char* text);
void FUN_142936bcc(Registry_140c1f290* registry);
void FUN_14124a8a0(void* object, int flags);
void FUN_140c21710(Object_140c1f290* object);
void FUN_140c1f390(Object_140c1f290* object);

}

void FUN_140c1f290(Object_140c1f290* object, void* value, void* arg, bool force)
{
    bool enabled = force || FUN_1409cc980(DAT_145aa4388) != 0;
    if (object->initialized == 0)
    {
        object->initialized = !enabled;
        FUN_141b41ed0(&object->unk190, value);

        uint32_t flags = DAT_1458d4178;
        if ((flags & 1) == 0)
        {
            DAT_1458d4178 = flags | 1;
            FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
            FUN_142936bcc(&DAT_142b57d10);
        }

        FUN_141b41ed0(&object->unk198, &DAT_1458d4170);
        FUN_14124a8a0(DAT_1458ceb28, 0);
        FUN_140c21710(object);

        if (!enabled)
            DAT_145aa4388->unk48.unk08(arg);

        FUN_140c1f390(object);
    }
}
}   // namespace f4m_140c1f290

// @f4 0x140c1f390
namespace f4m_140c1f390 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x190];
    unsigned char m190; // +0x190
    uint8_t pad191[0x7];
    void* m198; // +0x198
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d0ac8;
extern void* DAT_1458d4170;
void* FUN_140c1f590(void*);
void* FUN_140c20b00(void*);
void* FUN_141b41d40(void*, void*);
Object2* FUN_14204bd30();
void* FUN_14204cb90(void*, Object3*, int);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void* FUN_140c1f390(Object* apArg1)
{
    FUN_140c20b00(apArg1);
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if ((void*)apArg1->m198 == (void*)DAT_1458d4170)
    {
        FUN_140c1f590(apArg1);
    }
    Object2* result5 = (Object2*)FUN_14204bd30();
    Object3* sub = (Object3*)&apArg1->m190;
    if ((void*)sub->m0 == (void*)result5->m0)
    {
        return FUN_14204cb90(DAT_1458d0ac8, sub, 1);
    }
    return result5->m0;
}
}   // namespace f4m_140c1f390

// @f4 0x140c1f420
namespace f4m_140c1f420 {
// src: PC_PDB_2019 0x140158810 (QEmptyString)
class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& other) throw();
    static const BSFixedString& QEmptyString() throw();

private:
    const char* data;
};

extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
void DAT_142b57d10();

inline const BSFixedString& BSFixedString::QEmptyString() throw() {
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString("");
        atexit(DAT_142b57d10);
    }
    return DAT_1458d4170;
}

// src: PC_PDB_2019 0x14124a980
class PlayerCamera {
public:
    void StopPipboyMode() throw();
};

extern PlayerCamera* DAT_1458ceb28;

class PipboyManager;

// src: PC_PDB_2019 0x140c220c0
struct PipboyListeningFunctor {
    PipboyManager* manager;
    bool startListening;
    bool firstPerson;
};

// src: PC_PDB_2019 0x141607c90
class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager() throw();

    void FUN_140c220c0(PipboyListeningFunctor& listener) throw();

    long refCount;
};

// src: PC_PDB_2019 0x1400d9800
class AnimationGraphManagerPtr {
public:
    AnimationGraphManagerPtr() throw() : manager(0) {}

    void Release() {
        BSAnimationGraphManager* object = manager;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }

    BSAnimationGraphManager* manager;
};

struct BSAnimationGraphEvent;
struct BSActiveGraphIfInactiveEvent;

namespace BGSInventoryListEvent {
struct Event;
}

template <class Event>
class BSTEventSource;

enum class BSEventNotifyControl;

// src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source);
};

// src: PC_PDB_2019 0x14081d480
class IAnimationGraphManagerHolder {
public:
    struct Dispatch {
        void (*destroy)(IAnimationGraphManagerHolder*, unsigned int);
        bool (*notifyAnimationGraph)(IAnimationGraphManagerHolder*, const BSFixedString&);
        void (*getAnimationGraphProjectName)(const IAnimationGraphManagerHolder*, BSFixedString&);
        bool (*setAnimationGraphManager)(IAnimationGraphManagerHolder*, const AnimationGraphManagerPtr&);
        bool (*getAnimationGraphManager)(const IAnimationGraphManagerHolder*, AnimationGraphManagerPtr*);
    };

    const Dispatch* vtable;
};

class TESFile;

// src: RTTI
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

private:
    uint32_t refCount;
};

// src: RTTI
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event> {
public:
    IAnimationGraphManagerHolder animationGraphHolder;
};

// src: RTTI
class PlayerCharacter : public TESObjectREFR {};

extern PlayerCharacter* DAT_145aa4388;

// src: RTTI and PC_PDB_2019 0x140c1f420
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();

private:
    bool inputEventHandlingEnabled;
};

// src: PC_PDB_2019 0x140c1f420
struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Storage>
class BSTSingletonSDM : private Storage {
private:
    bool singletonInitialized;
};

// src: PC_PDB_2019 0x140c1f420
struct BSSoundHandle {
    uint32_t soundID;
    uint32_t state;
};

// src: PC_PDB_2019 0x140c1f420
template <class T>
struct BSTPointDefaultOps {};

// src: PC_PDB_2019 0x140c1f420
template <class T, class Ops = BSTPointDefaultOps<T>>
struct BSTPoint2 {
    T x;
    T y;
};

// src: PC_PDB_2019 0x140c1f420
template <class T>
class NiPointer {
private:
    T* object;
};

class BSTriShape;
class BGSNote;
class BGSTerminal;
class TESBoundObject;

// src: PC_PDB_2019 0x140c1f420
struct PipboyRadioController {
    bool enabled;
};

// src: PC_PDB_2019 0x140c1f420
template <unsigned int IndexBits, unsigned int AgeBits>
struct BSUntypedPointerHandle {
    uint32_t handle;
};

// src: PC_PDB_2019 0x140c1f420
template <class T, class Handle>
struct BSPointerHandle {
    Handle handle;
};

// src: PC_PDB_2019 0x140c1f420
namespace InventoryInterface {
struct Handle {
    uint32_t handle;
};
}

// src: PC_PDB_2019 0x140c1f420
class PipboyManager : public BSTEventSink<BSAnimationGraphEvent>,
                      public BSInputEventUser,
                      public BSTSingletonSDM<PipboyManager, BSTSingletonSDMOpStaticBuffer> {
public:
    void OnPipboyOpenAnimFailed();

private:
    BSSoundHandle hPipboyHumSound;
    BSTPoint2<float> InputVector;
    BSTPoint2<float> NewInput;
    NiPointer<BSTriShape> spDebugModeGeom;
    std::aligned_storage<0x140, 8>::type _3DModelManager; // src: PC_PDB_2019 0x140c1f420 (member extent)
    BGSNote* pHolotapeToLoad;
    BGSTerminal* pTerminalToLoad;
    BSFixedString strMenuToOpen;
    BSFixedString strOpenAnimEvent;
    BSFixedString strCloseAnimEvent;
    enum LOWER_REASON { kNone } eLoweringReason;
    PipboyRadioController RadioController;
    TESBoundObject* pItemAnimOnClose;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> FastTravelLocation;
    InventoryInterface::Handle hInspectRequestItem;
    unsigned int InspectRequestStack;
    bool bPipboyExamineMode;
    bool bPipboyExamineDirtyFlag;
    bool bPipboyOpening;
    bool bPipboyClosing;
};

// src: PC_PDB_2019 0x140c1f420
void PipboyManager::OnPipboyOpenAnimFailed() {
    DAT_1458ceb28->StopPipboyMode();

    {
        PlayerCharacter& player = *DAT_145aa4388;
        AnimationGraphManagerPtr graphManager;
        const IAnimationGraphManagerHolder::Dispatch* dispatch = player.animationGraphHolder.vtable;
        const IAnimationGraphManagerHolder& holder = player.animationGraphHolder;
        PipboyListeningFunctor listener = {this, false, true};
        if (dispatch->getAnimationGraphManager(&holder, &graphManager)) {
            graphManager.manager->FUN_140c220c0(listener);
        }
        graphManager.Release();
    }

    pHolotapeToLoad = 0;
    pTerminalToLoad = 0;
    strMenuToOpen = BSFixedString::QEmptyString();
    strOpenAnimEvent = BSFixedString::QEmptyString();
    strCloseAnimEvent = BSFixedString::QEmptyString();
    bPipboyOpening = bPipboyClosing = false;
}
}   // namespace f4m_140c1f420

// @f4 0x140c1f590
namespace f4m_140c1f590 {
class BSFixedString {
public:
    static const BSFixedString& QEmptyString();
    bool operator==(const BSFixedString& other) const { return entry == other.entry; }
    bool operator!=(const BSFixedString& other) const { return entry != other.entry; }

private:
    const void* entry;
};

namespace InterfaceStrings {
const BSFixedString& QVoiceHolotape();
const BSFixedString& QPipboyMenu();
const BSFixedString& QPipboyHolotapeMenu();
const BSFixedString& QTerminalMenu();
const BSFixedString& QOnPipboyOpening();
}

class BGSNote {
public:
    const BSFixedString& GetNoteProgram() const;
};

class TESObjectREFR;
class BGSTerminal {
public:
    void Show(TESObjectREFR*);
};

class UI {
public:
    bool GetMenuOpen(const BSFixedString&);
};

enum UI_MESSAGE_TYPE { kUpdate, kShow };

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString&, UI_MESSAGE_TYPE);
};

class BSUIMessageData {
public:
    static void SendUIStringMessage(const BSFixedString&, UI_MESSAGE_TYPE, const BSFixedString&);
};

class PlayerCharacter {
public:
    void PlayHolotape(BGSNote*);
};

class BSGamepadDevice {
public:
    virtual ~BSGamepadDevice();
    virtual void Initialize();
    virtual void Poll(float);
    virtual void Release();
    virtual void Reset();
    virtual void ReadButton();
    virtual void ReadButtonName();
    virtual void ReadButtonID();
    virtual void ReadKeyCode();
    virtual void SetLightState();
    virtual void ProcessEnabledChange();
    virtual bool IsEnabled() const;
};

class BSInputDeviceManager {
public:
    BSGamepadDevice* FUN_141b2bfd0();  // QGamepad
};

enum DEFAULT_OBJECT { kActionPipboyOpen = 0x7d };
namespace ActionInput {
enum ACTIONPRIORITY { kActionPriorityTry = 1 };
}

class PlayerControls {
public:
    bool DoAction(DEFAULT_OBJECT, ActionInput::ACTIONPRIORITY);
};

extern UI* DAT_1458d0898;
extern UIMessageQueue* DAT_1458d0ac8;
extern PlayerCharacter* DAT_145aa4388;
extern BSInputDeviceManager* DAT_145a5f668;
extern PlayerControls* DAT_1459da218;
extern bool DAT_145a69558;  // Whether the Pip-Boy opening action was started.
void FUN_140b831d0(const BSFixedString& program);  // Request the program holotape menu.

class PipboyManager {
public:
    void OnPipboyOpened();
    void PlayPipboyCloseAnim(bool);

private:
    void* managerStorage[0x180 / sizeof(void*)];
    BGSNote* pendingHolotape;
    BGSTerminal* pendingTerminal;
    BSFixedString pendingMenu;
    BSFixedString pendingAnimationEvent;
    unsigned char pendingActionStorage[0x26];
    bool loadingHolotape;
};

// src: PC_PDB_2019 0x140c1f590
void PipboyManager::OnPipboyOpened()
{
    loadingHolotape = false;
    if (pendingMenu == InterfaceStrings::QVoiceHolotape()) {
        UI* const ui = DAT_1458d0898;
        if (!ui->GetMenuOpen(InterfaceStrings::QPipboyMenu())) {
            PlayPipboyCloseAnim(false);
        } else if (pendingAnimationEvent == BSFixedString::QEmptyString()) {
            DAT_145aa4388->PlayHolotape(pendingHolotape);
        }
    } else if (pendingMenu == InterfaceStrings::QPipboyHolotapeMenu()) {
        FUN_140b831d0(pendingHolotape->GetNoteProgram());
    } else if (pendingMenu == InterfaceStrings::QTerminalMenu() && pendingTerminal) {
        pendingTerminal->Show(nullptr);
    } else if (pendingMenu != InterfaceStrings::QPipboyMenu()) {
        DAT_1458d0ac8->AddMessage(pendingMenu, kShow);
    } else {
        BSUIMessageData::SendUIStringMessage(pendingMenu, kUpdate, InterfaceStrings::QOnPipboyOpening());
    }

    if (DAT_145a5f668->FUN_141b2bfd0() && DAT_145a5f668->FUN_141b2bfd0()->IsEnabled() && !DAT_145a69558) {
        DAT_145a69558 = DAT_1459da218->DoAction(kActionPipboyOpen, ActionInput::kActionPriorityTry) && !DAT_145a69558;
    }
}
}   // namespace f4m_140c1f590

// @f4 0x140c1f700
namespace f4m_140c1f700 {
// An object with two single-byte fields that belong together at +0x1C4, and a count at +0x128.
struct Block
{
    uint8_t pad[0x128];
    unsigned char counter;
    uint8_t gap[0x9B];
    unsigned char low;
    unsigned char high;
};

// FUN_140c1f700  // src: unknown
//
// Gives the pair of bytes at +0x1C4 the value one: the byte there is set to one and the byte after it
// cleared, so the pair read together holds 1 rather than one plus whatever the high byte happened to
// hold. Then it counts one more use of whatever that pair qualifies, by raising the byte at +0x128;
// the count is eight bits wide, so it returns to zero after its top value instead of growing. Neither
// the pair nor the count is read back here, and the value is written before the count is raised.
void FUN_140c1f700(Block* block)
{
    unsigned char& low = block->low;
    unsigned char& high = block->high;
    low = 1;
    high = 0;
    block->counter++;
}
}   // namespace f4m_140c1f700

// @f4 0x140c1f720
namespace f4m_140c1f720 {
struct Mgr_140c1f720 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10();
    virtual bool Query();
};

extern void* DAT_145a5f668;
extern void* DAT_1459da218;
extern bool DAT_145a69558;
Mgr_140c1f720* FUN_141b2bfd0(void* p);
void FUN_140f42fe0(void* p, int a, int b);

struct Inventory3DManager_140c1f720 {
    char pad[0xe8];
    unsigned char ucDisableCount;   // 0xe8
    void Enable() { if (ucDisableCount) --ucDisableCount; }
};

struct Obj_140c1f720 {
    char pad[0x40];
    Inventory3DManager_140c1f720 _3DModelManager;   // 0x40
    char pad2[0x1c4 - 0x129];
    bool bPipboyExamineMode;        // 0x1c4
    bool bPipboyExamineDirtyFlag;   // 0x1c5
    void FUN_140c1f720();
};

// src: PC_PDB_2019 0x140c1f720 (PipboyManager::StopExamineMode)
void Obj_140c1f720::FUN_140c1f720()
{
    if (!bPipboyExamineDirtyFlag) {
        if (!FUN_141b2bfd0(DAT_145a5f668) || !FUN_141b2bfd0(DAT_145a5f668)->Query()) {
            FUN_140f42fe0(DAT_1459da218, 0x7d, 2);
            DAT_145a69558 = !DAT_145a69558;
        }
    }
    bPipboyExamineMode = false;
    bPipboyExamineDirtyFlag = false;
    _3DModelManager.Enable();
}
}   // namespace f4m_140c1f720

// @f4 0x140c1f7b0
namespace f4m_140c1f7b0 {
const BSFixedString& FUN_14204bd30();                                // PipboyMenu's MENU_NAME ("PipboyMenu")
void FUN_141b41ed0(BSFixedString* a_this, const BSFixedString& a_rhs);  // BSFixedString assignment
bool FUN_1409cc980(void* a_actor);                                  // state test on the actor below
extern void* DAT_145aa4388;                                         // the player character

// The object being pointed at the Pip-Boy menu; only what this function needs.
class PipboyMenuTarget
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void SetSource(const void* a_source);   // slot 18

    char pad08[0x40];
    BSFixedString menuName;                         // 48
};

class PipboyMenuTargetHelper
{
public:
    void Setup(PipboyMenuTarget* a_target, const void* a_source, const void* a_altSource);
};

// src: reasoned name; points the target at the Pip-Boy menu and hands it the source matching the player's state
void PipboyMenuTargetHelper::Setup(PipboyMenuTarget* a_target, const void* a_source, const void* a_altSource)
{
    FUN_141b41ed0(&a_target->menuName, FUN_14204bd30());
    const void* source = FUN_1409cc980(DAT_145aa4388) ? a_altSource : a_source;
    a_target->SetSource(source);
}
}   // namespace f4m_140c1f7b0

// @f4 0x140c1f810
namespace f4m_140c1f810 {
struct PipboyManager;
struct Object2;

struct PipboyManager
{
    uint8_t pad0[0x1a8];
    int eLoweringReason;
    uint8_t pad1ac[0x10];
    unsigned int hInspectRequestItem;
    unsigned int InspectRequestStack;
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned int m8;
    uint8_t padc[0xc];
    unsigned int m18;
    unsigned char m1c;
};

extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[];
extern "C" void* DAT_1459da218;
extern "C" void* DAT_145a67210;
extern "C" void* DAT_145aa4388;
extern "C" void FUN_1401a34e0(void*, void*);
extern "C" bool FUN_1409cc980(void*);
extern "C" Object2* FUN_140bea090(void*);
extern "C" void FUN_140c214c0(PipboyManager*);
extern "C" void FUN_140c21630(PipboyManager*, bool);
extern "C" bool FUN_140f42fe0(void*, int, int);
extern "C" void* FUN_141b0efd0(void*, int, int, int);
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void* FUN_14204b130();
extern "C" void FUN_14204fc80(void*, int, Object2*);
extern "C" void FUN_142113e30(void*);

void FUN_140c1f810(PipboyManager* apThis, int aeReason)
{
    if (apThis->eLoweringReason == 0)
    {
        apThis->eLoweringReason = aeReason;
        FUN_142113e30(DAT_145a67210);
        bool bResult = true;
        if (apThis->eLoweringReason != 2 && !FUN_1409cc980(DAT_145aa4388))
        {
            bResult = FUN_140f42fe0(DAT_1459da218, 0x88, 2);
        }
        else
        {
            FUN_140c214c0(apThis);
        }
        if (aeReason == 3)
        {
            if (bResult)
            {
                if (DAT_1438cce00 != 2)
                {
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }
                void* result6 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x28, 0, 0);
                Object2* pParams;
                if (result6 != 0)
                {
                    pParams = FUN_140bea090(result6);
                }
                else
                {
                    pParams = 0;
                }
                FUN_1401a34e0(&pParams->m8, &apThis->hInspectRequestItem);
                unsigned int value13 = apThis->InspectRequestStack;
                pParams->m1c = 1;
                pParams->m18 = value13;
                FUN_14204fc80(FUN_14204b130(), 1, pParams);
            }
            else
            {
                apThis->eLoweringReason = 0;
                FUN_140c21630(apThis, true);
            }
        }
    }
}
}   // namespace f4m_140c1f810

// @f4 0x140c1f950
namespace f4m_140c1f950 {
extern void* DAT_145a5f668;
extern void* DAT_145aa4388;
extern void* DAT_145a67210;
extern void* DAT_1459da218;
// Two sets of four integer settings passed to FUN_142113d70.
extern int DAT_143784bb0;
extern int DAT_143784bc8;
extern int DAT_143784be0;
extern int DAT_143784bf8;
extern int DAT_143784b50;
extern int DAT_143784b68;
extern int DAT_143784b80;
extern int DAT_143784b98;

void* FUN_14204bd30();
void* FUN_140ae5ca0(void* owner);
void FUN_140ae5bc0(void* obj, int arg);
bool FUN_141b2bf40(void* obj);
bool FUN_1409cc980(void* obj);
void FUN_142113d70(void* obj, int a, int b, int c, int d);
void FUN_142113e30(void* obj);
void FUN_140f42fe0(void* obj, int id, int arg);

struct Owner140c1f950 {
    char pad0[0x1a8];
    int state;
    char pad1ac[0x1e3 - 0x1ac];
    bool busy;

    void FUN_140c1f950();
};

// Finishes a pending state: resets the object from FUN_140ae5ca0, applies one of two
// setting sets (or the default) to DAT_145a67210, then either clears the state or
// posts message 0x7b.
void Owner140c1f950::FUN_140c1f950()
{
    if (state == 0)
        return;
    busy = true;
    void* obj = FUN_140ae5ca0(FUN_14204bd30());
    if (obj)
        FUN_140ae5bc0(obj, 0);
    if (FUN_141b2bf40(DAT_145a5f668)) {
        if (FUN_1409cc980(DAT_145aa4388))
            FUN_142113d70(DAT_145a67210, DAT_143784bb0, DAT_143784bc8, DAT_143784be0, DAT_143784bf8);
        else
            FUN_142113d70(DAT_145a67210, DAT_143784b50, DAT_143784b68, DAT_143784b80, DAT_143784b98);
    } else {
        FUN_142113e30(DAT_145a67210);
    }
    if (state != 2 && !FUN_1409cc980(DAT_145aa4388)) {
        FUN_140f42fe0(DAT_1459da218, 0x7b, 2);
        return;
    }
    state = 0;
    busy = false;
}
}   // namespace f4m_140c1f950

// @f4 0x140c1fa60
namespace f4m_140c1fa60 {
extern "C" {
extern const char DAT_142d2b438[];       // "pipboyClosed"
extern unsigned __int64 DAT_145a69640;   // the interned "pipboyClosed" handle
extern unsigned DAT_145a69648;           // its one-time-initialization guard
extern unsigned __int64 DAT_145a695e0;   // "forceClose" handle  // src: PDB 1.10.155
extern unsigned __int64 DAT_145a695e8;   // "powerArmorClose" handle  // src: PDB 1.10.155
extern unsigned __int64 DAT_145aa4388;   // the player actor
extern unsigned __int64 DAT_145ac64f0;   // task queue instance

void FUN_141b41d40(unsigned __int64 self, unsigned __int64 text);   // BSFixedString::BSFixedString  // src: PDB 1.10.155
void FUN_141b41ed0(unsigned __int64 dest, unsigned __int64 source); // BSFixedString::operator=  // src: PDB 1.10.155
void FUN_142936bcc(unsigned __int64 callback);                     // atexit
void FUN_142bd3610();                                              // dynamic atexit destructor for "pipboyClosed"  // src: PDB 1.10.155
bool FUN_1409cc980(unsigned __int64 player);                       // PowerArmor::QActorInPowerArmor  // src: PDB 1.10.155
bool FUN_140c1ffd0(unsigned __int64 self);                         // PipboyManager::QPipboyActive  // src: PDB 1.10.155
void FUN_140c1fb30(unsigned __int64 self);                         // PipboyManager::OnPipboyCloseAnim  // src: PDB 1.10.155
void FUN_140d5e610(unsigned __int64 queue);                        // TaskQueueInterface::QueueClosePipboy  // src: PDB 1.10.155
}

// PipboyManager::PlayPipboyCloseAnim  // src: PDB 1.10.155
struct PipboyManager
{
	char pad0[0x1a0];
	unsigned __int64 strCloseAnimEvent;   // 0x1a0
	char pad1[0x1f];
	bool bPipboyClosing;                 // 0x1c7
};

void FUN_140c1fa60(PipboyManager* self, bool abNoAnim)
{
	if ((DAT_145a69648 & 1) == 0)
	{
		DAT_145a69648 |= 1;
		FUN_141b41d40((unsigned __int64)&DAT_145a69640, (unsigned __int64)DAT_142d2b438);
		FUN_142936bcc((unsigned __int64)&FUN_142bd3610);
	}
	if (!self->bPipboyClosing && FUN_140c1ffd0((unsigned __int64)self))
	{
		self->bPipboyClosing = true;
		if (abNoAnim)
		{
			FUN_141b41ed0((unsigned __int64)&self->strCloseAnimEvent, (unsigned __int64)&DAT_145a695e0);
			FUN_140c1fb30((unsigned __int64)self);
		}
		else
		{
			if (FUN_1409cc980(DAT_145aa4388))
				FUN_141b41ed0((unsigned __int64)&self->strCloseAnimEvent, (unsigned __int64)&DAT_145a695e8);
			else
				FUN_141b41ed0((unsigned __int64)&self->strCloseAnimEvent, (unsigned __int64)&DAT_145a69640);
		}
		FUN_140d5e610(DAT_145ac64f0);
	}
}
}   // namespace f4m_140c1fa60

// @f4 0x140c1fb30
namespace f4m_140c1fb30 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct GlobalAA4388_C1FB30 {
    void** vtbl;
};

struct Sub50_C1FB30 {
    uint64_t pad00;
    uint8_t m08;
};

struct Sub18_C1FB30 {
    uint64_t pad00[0x50 / 8];
    Sub50_C1FB30* m50;
};

struct Global67220E8 {
    uint64_t pad00[3];
    Sub18_C1FB30* m18; // +0x18
    uint64_t pad20[(0x1b0 - 0x20) / 8];
    uint32_t m1b0;     // +0x1b0
};

struct Target0C1FB30 {
    uint64_t pad00[0x40 / 8];
    uint64_t m40[(0x1a0 - 0x40) / 8]; // +0x40
    uint64_t m1a0;      // +0x1a0
    uint64_t pad1a8;
    uint64_t m1b0;      // +0x1b0
    uint32_t m1b8;      // +0x1b8
    uint32_t pad1bc;
    uint64_t pad1c0[2];
    uint8_t m1d0;       // +0x1d0
    uint8_t pad1d1;
    uint16_t pad1d2;
    BSSpinLock lock1d4; // +0x1d4
    uint32_t pad1dc;
    uint8_t pad1e0;
    uint8_t m1e1;       // +0x1e1
    uint8_t m1e2;       // +0x1e2
    uint8_t pad1e3;
    uint8_t m1e4;       // +0x1e4
    uint8_t m1e5;       // +0x1e5
};

extern "C" {
    void* FUN_14204bd30();
    bool FUN_142042160(void* g, void* p);
    void FUN_140eb9410(GlobalAA4388_C1FB30* g, uint8_t b, uint32_t u);
    void FUN_142113e30(void* p);
    void FUN_14128a6a0(void* p);
    void FUN_14081d410(void* p1, void* p2, float f);
    void FUN_140396df0(void* p);
    void FUN_141d31e20(void* p, uint8_t b);
    uint32_t FUN_140eb06b0(GlobalAA4388_C1FB30* g);
    void FUN_140c1fd20(Target0C1FB30* self);
    extern void* DAT_1458d0898;
    extern GlobalAA4388_C1FB30* DAT_145aa4388;
    extern void* DAT_145a67210;
    extern uint8_t DAT_145a695a8[];
    extern uint8_t DAT_145a695d8[];
    extern uint8_t DAT_14384fd30[];
    extern uint8_t DAT_146732e56;
    extern uint8_t DAT_146733078;
    extern uint8_t DAT_14673305c;
    extern uint32_t DAT_146732944;
    extern Global67220E8* DAT_1467220e8;
    extern uint8_t DAT_143782610;
    extern uint32_t DAT_1438cce04;
    extern uint64_t DAT_145b5b6d8;
    extern uint64_t DAT_145a69550;
    extern float DAT_142d2b484;
    extern float DAT_143789d08;
    extern uint64_t DAT_145a695e0;
    extern uint64_t DAT_145a695e8;
}

void match_140c1fb30(Target0C1FB30* self) {
    void* g = DAT_1458d0898;
    if (FUN_142042160(g, FUN_14204bd30())) {
        self->m1e2 = 1;
    }
    uint8_t flag;
    {
        LockGuard guard(&self->lock1d4);
        flag = self->m1d0;
    }
    if (flag) {
        if (self->m1e5) {
            FUN_140eb9410(DAT_145aa4388, 1, 0);
            self->m1e5 = 0;
        }
        FUN_142113e30(DAT_145a67210);
        FUN_14128a6a0(self->m40);
        FUN_14081d410((char*)DAT_145aa4388 + 0x48, DAT_145a695a8, 0.0f);
        FUN_140396df0(DAT_145a695d8);
        DAT_146732e56 = 0;
        DAT_146733078 = 0;
        DAT_14673305c = 0;
        DAT_146732944 = 0;
        FUN_141d31e20(DAT_14384fd30, 1);
        DAT_1467220e8->m1b0--;
        DAT_1467220e8->m18->m50->m08 = self->m1e4;
        self->m1e4 = 0;
    }
    typedef bool (*VFn7F0)(GlobalAA4388_C1FB30*);
    if (!((VFn7F0)DAT_145aa4388->vtbl[0x7f0 / 8])(DAT_145aa4388) &&
        DAT_143782610 != 0 &&
        self->m1b8 == DAT_1438cce04) {
        uint64_t diff = DAT_145b5b6d8 - DAT_145a69550;
        if ((float)diff * DAT_142d2b484 > DAT_143789d08 && FUN_140eb06b0(DAT_145aa4388) != 6) {
            self->m1e1 = 1;
        }
    }
    if (self->m1a0 == DAT_145a695e0) {
        self->m1e1 = 0;
        self->m1b0 = 0;
        self->m1b8 = DAT_1438cce04;
        FUN_140c1fd20(self);
    } else if (self->m1a0 == DAT_145a695e8) {
        FUN_140c1fd20(self);
    }
}
}   // namespace f4m_140c1fb30

// @f4 0x140c1fed0
namespace f4m_140c1fed0 {
struct Object;

struct Object
{
    uint8_t pad0[0x180];
    void* m180; // +0x180
    void* m188; // +0x188
    unsigned char m190; // +0x190
    uint8_t pad191[0x7];
    unsigned char m198; // +0x198
    uint8_t pad199[0x7];
    unsigned char m1a0; // +0x1a0
    uint8_t pad1a1[0x25];
    uint8_t m1c6;
    uint8_t m1c6_hi; // +0x1c6
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* FUN_141b41d40(void*, void*);
void* FUN_141b41ed0(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_140c1fed0(Object* apArg1)
{
    apArg1->m180 = 0;
    apArg1->m188 = 0;
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b41ed0(&apArg1->m190, DAT_1458d4170);
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b41ed0(&apArg1->m198, DAT_1458d4170);
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b41ed0(&apArg1->m1a0, DAT_1458d4170);
    apArg1->m1c6 = 0x0; apArg1->m1c6_hi = 0x0;
}
}   // namespace f4m_140c1fed0

// @f4 0x140c1ffd0
namespace f4m_140c1ffd0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_140c1ffd0 {
    uint8_t unk00[0x1d0];
    bool flag1d0;
    uint8_t unk1d1[3];
    BSSpinLock lock;
};

bool FUN_140c1ffd0(Obj_140c1ffd0* self) {
    LockGuard guard(&self->lock);
    return self->flag1d0;
}
}   // namespace f4m_140c1ffd0
