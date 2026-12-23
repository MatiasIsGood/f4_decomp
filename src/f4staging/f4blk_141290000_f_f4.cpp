// src/f4staging/f4blk_141290000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14129f5f0
namespace f4m_14129f5f0 {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* DAT_146577eb0;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// A menu.  src: RTTI (class key)
class IMenu {
};

// src: RTTI (class key)
class LockpickingMenu : public IMenu {
public:
    // LockpickingMenu::LockpickingMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    LockpickingMenu* FUN_14129c0b0(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pLockpickingMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a LockpickingMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<LockpickingMenu, &g_pLockpickingMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0x1C0);  // sizeof(LockpickingMenu)
    if (memory) {
        return static_cast<LockpickingMenu*>(memory)->FUN_14129c0b0(message);
    }
    return 0;
}
}   // namespace f4m_14129f5f0

// @f4 0x14129ff30
namespace f4m_14129ff30 {
// Supporting layout and member names: src: PDB 1.10.155
class UIMessage;
struct MenuOpenCloseEvent;
struct NiTexture;
struct UI;
struct BackgroundScreenModel;
struct MoviePlayer;
struct MemoryManager;

namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface;
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_DisplayObject = 10,
        VTC_Managed = 0x40,
        VTC_TypeMask = 0x8f
    };
    union ValueUnion {
        bool BValue;
        void* pData;
    };

    Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    Value(bool value);
    Value(const Value& rhs);
    ~Value();
    Value& operator=(const Value& rhs);
    void Invoke(const char* name, const Value* args = nullptr, size_t count = 0) const;
    bool IsManaged() const { return (Type & VTC_Managed) != 0; }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}
}

using Scaleform::GFx::Value;

struct DynamicString {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

struct FixedString260 {
    char pMemberString[260];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

struct VideoList : BSTArrayHeapAllocator, BSTArrayBase {
    VideoList();
    ~VideoList();
};

namespace BSTextureDB {
struct NameContext {
    char cBuff[260];
    const char* pName;
    explicit NameContext(const char* name);
    ~NameContext();
};
}

struct PlaybackSettings {
    unsigned PreferredAudioTrack;
    const char* pFilename;
    const char* pSuffix;
    unsigned char Options;
    enum {
        PRELOAD = 4,
        MUTE_GAME_AUDIO = 16,
        PAUSE_GAME_MUSIC = 32
    };
};

struct BSSystemUtility {
    unsigned char state[0xe4];
    bool UserEngaged;
};

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;

    uint32_t DecRefCount()
    {
        uint32_t newRefCount = static_cast<uint32_t>(_InterlockedDecrement(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
        return newRefCount;
    }
};

struct NiTexture : NiRefObject {};

struct TexturePtr {
    NiTexture* m_pObject;
    TexturePtr() : m_pObject(nullptr) {}
    ~TexturePtr()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

struct BSScaleformExternalTexture {
    NiTexture* spGamebryoTexture;
    unsigned uiRenderTarget;
    const void* TexturePath;
};

struct StartMenuBase {
    StartMenuBase();

    const void* swfHandlerTable;
    unsigned swfRefCount;
    const void* inputEventUserTable;
    bool inputEventEnabled;
    Value MenuObj;
    void* pUIMovie;
    const void* CustomRendererName;
    const void* MenuName;
    unsigned uiMenuFlags;
    unsigned AdvanceWithoutRenderCount;
    bool bPassesTopMenuTest;
    bool bMenuCanBeVisible;
    bool bHasQuadsForCumstomRenderer;
    bool bHasDoneFirstAdvanceMovie;
    unsigned char ucDepthPriority;
    unsigned eInputContext;
    unsigned char menuState[0x1bc];
};

template <class Event>
struct BSTEventSink {
    const void* eventTable;
};

template <class Event>
struct BSTEventSource {
    const void* eventQueue;
};

struct UI {
    unsigned char inputReceiver[0x18];
    BSTEventSource<MenuOpenCloseEvent> openCloseEvents;
};

struct DLCSet {
    unsigned char tablePolicy[12];
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    const void* pTerminator;
    unsigned char allocatorPolicy[8];
    void* pTable;

    void Initialize(const void* terminator)
    {
        uiLastFree = uiFree = uiSize = 0;
        pTable = nullptr;
        pTerminator = terminator;
    }
};

class MainMenu : public StartMenuBase, public BSTEventSink<MenuOpenCloseEvent> {
public:
    explicit MainMenu(const UIMessage&);
    enum {
        MMEC_NO_EXIT = 0,
        kDisablePauseMenu = 0x80,
        kUpdateUsesCursor = 0x400,
        ICI_MAINMENU = 0x18,
        kDLCCount = 7
    };
    unsigned eMainMenuExitCondition;
    DLCSet OwnedDLC;
    uint64_t CreationTime;
    int iQueuedLoadIndex;
    bool bChoseContinue;
    bool bQueueStartNewGame;
    bool bQueueContinueGame;
    bool bCreditScreen;
    bool UserEngaged;
    bool bMainBinkShown;
    bool bAllowSkip;
    bool DebounceMainListPress;
    bool NativeConsolePanelIsOpen;
    bool ShouldDebounceMainListPress;
    BSScaleformExternalTexture GamerIconTexture;
    BSScaleformExternalTexture DLCImageTextures[kDLCCount * 2];
};

extern "C" {
extern const char DAT_142c4bb83[];
extern const char DAT_142c5cf1c[];
extern const char DAT_142d26914[];
extern const unsigned char DAT_142d8ad48[];
extern const unsigned char DAT_142d8ae18[];
extern const unsigned char DAT_142d8ae68[];
extern const char DAT_142d8b160[];
extern const char DAT_142d8b1e0[];
extern const char DAT_142d8b1f4[];
extern const char DAT_142d8b200[];
extern const char* const DAT_1430a2050[];
extern unsigned char DAT_1436d13e4[];
extern const char* DAT_1436d4b40;
extern const char* DAT_143782878;
extern const char* DAT_14378a840;
extern float DAT_14378a870;
extern bool DAT_143808990;
extern bool DAT_143808991;
extern bool DAT_143808992;
extern bool DAT_143808993;
extern const char* DAT_143808a30;
extern unsigned short DAT_143808a60;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern UI* DAT_1458d0898;
extern BackgroundScreenModel* DAT_145a5f890;
extern unsigned DAT_145a68afc;
extern bool DAT_145adbf97;
extern unsigned short DAT_145adbf98;
extern bool DAT_145adbfa4;
extern bool DAT_145adbfa5;
extern FixedString260 DAT_145adbff0;
extern Value DAT_145adc108;
extern MoviePlayer* DAT_146593be8;

void FUN_1400395c0(FixedString260*, const char*);
void FUN_14003b0a0(FixedString260*, const char*, uint32_t);
int FUN_1400431d0(char*, size_t, const char*, ...);
void FUN_140044040(DynamicString*, const char*, uint32_t);
void FUN_1405d12a0(BSTEventSource<MenuOpenCloseEvent>*, BSTEventSink<MenuOpenCloseEvent>*);
void FUN_1409e5b20(BackgroundScreenModel*, bool, bool);
void FUN_140b5a940(VideoList*);
void FUN_140bbd520(StartMenuBase*);
void FUN_1412a2a70(MainMenu*);
void FUN_1412a2b20(MainMenu*);
void FUN_1412a5600(const char*, const char*, VideoList&, bool);
BSSystemUtility* FUN_1414813f0();
void FUN_141b0f2e0(MemoryManager*, void*, bool);
void FUN_141b0f450(MemoryManager*, unsigned*);
void FUN_141b10d00(BSTArrayBase*);
void FUN_141b10fd0(BSTArrayHeapAllocator*);
unsigned FUN_141b12c80(unsigned);
float FUN_141b12ec0();
int FUN_141c963b0(const char*, TexturePtr&, bool, bool, unsigned, bool, bool, bool);
bool FUN_1420b1d20(Value::ObjectInterface*, void*, Value*, const char*, const Value*, size_t, bool);
void FUN_1420b9c30(Value::ObjectInterface*, Value*, void*);
void FUN_1420b9c80(Value::ObjectInterface*, Value*, void*);
void FUN_142114320(BSScaleformExternalTexture*);
void FUN_142114450(BSScaleformExternalTexture*, NiTexture*);
PlaybackSettings* FUN_142483730(PlaybackSettings*, const char*, unsigned char, const char*, unsigned);
void FUN_142483f20(MoviePlayer*, const PlaybackSettings&);
void FUN_14292cf20();
int FUN_14292cfc0(const char*);
unsigned FUN_14292d030(int);
}

inline Value::Value(bool value) : pObjectInterface(nullptr), Type(VT_Boolean)
{
    mValue.BValue = value;
}

inline Value::Value(const Value& rhs) : pObjectInterface(nullptr), Type(rhs.Type), mValue(rhs.mValue), DataAux(rhs.DataAux)
{
    if (rhs.IsManaged()) {
        pObjectInterface = rhs.pObjectInterface;
        FUN_1420b9c30(pObjectInterface, this, mValue.pData);
    }
}

inline Value::~Value()
{
    if (IsManaged()) {
        FUN_1420b9c80(pObjectInterface, this, mValue.pData);
        pObjectInterface = nullptr;
    }
    Type = VT_Undefined;
}

inline Value& Value::operator=(const Value& rhs)
{
    if (this != &rhs) {
        if (IsManaged()) {
            FUN_1420b9c80(pObjectInterface, this, mValue.pData);
            pObjectInterface = nullptr;
        }
        Type = rhs.Type;
        mValue = rhs.mValue;
        DataAux = rhs.DataAux;
        if (rhs.IsManaged()) {
            pObjectInterface = rhs.pObjectInterface;
            FUN_1420b9c30(pObjectInterface, this, mValue.pData);
        }
    }
    return *this;
}

inline void Value::Invoke(const char* name, const Value* args, size_t count) const
{
    FUN_1420b1d20(pObjectInterface, mValue.pData, nullptr, name, args, count,
        (Type & VTC_TypeMask) == VT_DisplayObject);
}

inline VideoList::VideoList()
{
    FUN_141b10fd0(this);
    FUN_141b10d00(this);
}

inline VideoList::~VideoList()
{
    FUN_140b5a940(this);
}

// src: PC_PDB_2019 0x14129ff30
MainMenu::MainMenu(const UIMessage&)
{
    eMainMenuExitCondition = MMEC_NO_EXIT;
    swfHandlerTable = DAT_142d8ad48;
    inputEventUserTable = DAT_142d8ae18;
    BSTEventSink<MenuOpenCloseEvent>* sink = this;
    sink->eventTable = DAT_142d8ae68;
    OwnedDLC.Initialize(DAT_1436d13e4);
    CreationTime = 0;
    iQueuedLoadIndex = -1;
    bChoseContinue = false;
    bQueueStartNewGame = false;
    bQueueContinueGame = false;
    bCreditScreen = false;
    UserEngaged = false;
    bMainBinkShown = false;
    bAllowSkip = false;
    DebounceMainListPress = false;
    NativeConsolePanelIsOpen = false;
    ShouldDebounceMainListPress = true;
    BSScaleformExternalTexture* gamerIcon = &GamerIconTexture;
    FUN_142114320(gamerIcon);
    BSScaleformExternalTexture* banner = DLCImageTextures;
    for (int remaining = kDLCCount * 2 - 1; remaining >= 0; --remaining)
        FUN_142114320(banner++);

    DAT_145adbfa4 = false;
    DAT_145adbfa5 = true;
    DAT_145adbf97 = false;
    FUN_14003b0a0(&DAT_145adbff0, DAT_143808a30, 0);
    DAT_145adbf98 = DAT_143808a60;
    uiMenuFlags |= kDisablePauseMenu;
    ucDepthPriority = 14;
    eInputContext = ICI_MAINMENU;
    if (!DAT_143808992)
        uiMenuFlags |= kUpdateUsesCursor;
    bAllowSkip = !(DAT_143808992 && DAT_143808993 && DAT_143808992);
    FUN_140bbd520(this);

    Value& menu = MenuObj;
    DAT_145adc108 = menu;
    Value args[2];
    args[0] = Value(false);
    args[1] = Value(false);
    DAT_145adc108.Invoke(DAT_142d8b160, args, 2);
    DAT_143808990 = true;
    DAT_143808991 = true;
    if (FUN_1414813f0()->UserEngaged)
        FUN_1412a2b20(this);
    else if (!DAT_143808992)
        FUN_1412a2a70(this);
    else
        menu.Invoke(DAT_142d8b1e0);

    if (DAT_143808993 && DAT_143808992) {
        DynamicString videoToPlay;
        videoToPlay.pString = nullptr;
        videoToPlay.sLen = 0;
        videoToPlay.sMaxLen = 0;
        FUN_140044040(&videoToPlay, DAT_14378a840, 0);
        const float alternateIntroChance = DAT_14378a870;
        if (!(FUN_141b12ec0() >= alternateIntroChance)) {
            VideoList alternateVideoA;
            FUN_1412a5600(DAT_143782878, DAT_142d26914, alternateVideoA, false);
            if (alternateVideoA.size) {
                size_t index = FUN_141b12c80(alternateVideoA.size);
                const char* path = "";
                const DynamicString* pick = reinterpret_cast<const DynamicString*>(
                    static_cast<const char*>(alternateVideoA.data) + index * sizeof(DynamicString));
                if (pick->pString)
                    path = pick->pString;
                FUN_140044040(&videoToPlay, path, 0);
            }
        }

        char* videoPath = videoToPlay.pString;
        const uint16_t storedLength = videoToPlay.sLen;
        unsigned length = storedLength == static_cast<uint16_t>(-1)
            ? static_cast<unsigned>(strlen(videoPath))
            : storedLength;
        if (length) {
            FUN_1414813f0();
            FUN_14292cf20();
            int language = FUN_14292cfc0(DAT_1436d4b40);
            FixedString260 suffix;
            suffix.pString = nullptr;
            suffix.sLen = 0;
            suffix.sMaxLen = 0;
            FUN_14003b0a0(&suffix, DAT_142c5cf1c, 0);
            FUN_1414813f0();
            FUN_14292cf20();
            FUN_1400395c0(&suffix, DAT_1430a2050[language]);
            FUN_1414813f0();
            FUN_14292cf20();
            const char* languageSuffix = suffix.pString ? suffix.pString : "";
            const char* filename = videoPath ? videoPath : DAT_142c4bb83;
            unsigned audioTrack = FUN_14292d030(language);
            PlaybackSettings defaults;
            PlaybackSettings settings = *FUN_142483730(&defaults, filename,
                PlaybackSettings::PAUSE_GAME_MUSIC | PlaybackSettings::MUTE_GAME_AUDIO, languageSuffix, audioTrack);
            settings.Options |= PlaybackSettings::PRELOAD;
            FUN_142483f20(DAT_146593be8, settings);
        }
        DAT_143808993 = false;
        if (videoPath) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, videoPath, false);
        }
    }

    FUN_1409e5b20(DAT_145a5f890, true, false);
    FUN_142114450(gamerIcon, nullptr);
    if (DAT_145a68afc >= 4) {
        TexturePtr sptexture;
        for (unsigned index = 0; index < kDLCCount * 2; ++index) {
            char filename[260];
            unsigned dlc = index % kDLCCount + 1;
            FUN_1400431d0(filename, sizeof(filename), DAT_142d8b200, dlc,
                index > dlc ? DAT_142d8b1f4 : "");
            BSTextureDB::NameContext ctx(filename);
            if (FUN_141c963b0(ctx.pName, sptexture, true, false, 0, false, false, true) == 0)
                FUN_142114450(&DLCImageTextures[index], sptexture.m_pObject);
        }
    }
    FUN_1405d12a0(&DAT_1458d0898->openCloseEvents, sink);
}
}   // namespace f4m_14129ff30
