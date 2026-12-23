// src/f4staging/f4blk_142040000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1420437b0
namespace f4m_1420437b0 {
struct Menu;
struct MenuRenderer;

struct InterfaceManager
{
    void* vtable;
    void* inputManager;
    void* menuStack;
    MenuRenderer* renderer;
};

struct MenuRefreshVisitor
{
};

extern InterfaceManager* DAT_1458de410;
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_14204d890(MenuRenderer* renderer);
void FUN_142044c80(Menu* menu);
void FUN_142045cc0(Menu* menu, const MenuRefreshVisitor& visitor);

void FUN_1420437b0(Menu* menu)
{
    int32_t* context = &DAT_146a8c9c0;
    const int32_t previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x42;

    FUN_14204d890(DAT_1458de410->renderer);
    FUN_142044c80(menu);
    const MenuRefreshVisitor visitor;
    FUN_142045cc0(menu, visitor);

    *context = previous;
}
}   // namespace f4m_1420437b0

// @f4 0x142043830
namespace f4m_142043830 {
void FUN_142046050(void* object, void** data);

bool FUN_142043830(void* object, void* source)
{
    bool result;
    void* data[2];
    data[0] = &result;
    data[1] = source;
    result = false;
    FUN_142046050(object, data);
    return result;
}
}   // namespace f4m_142043830

// @f4 0x142043870
namespace f4m_142043870 {
void FUN_142045f80(void* object, void** data);

bool FUN_142043870(void* object, void* source)
{
    bool result;
    void* data[2];
    data[0] = &result;
    data[1] = source;
    result = false;
    FUN_142045f80(object, data);
    return result;
}
}   // namespace f4m_142043870

// @f4 0x1420438b0
namespace f4m_1420438b0 {
void FUN_142046110(void* object, void** data);

bool FUN_1420438b0(void* object, void* source)
{
    bool result;
    void* data[2];
    data[0] = &result;
    data[1] = source;
    result = false;
    FUN_142046110(object, data);
    return result;
}
}   // namespace f4m_1420438b0

// @f4 0x1420438f0
namespace f4m_1420438f0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct Manager_1420438f0 { char pad[0x18]; void* inner; };
extern Manager_1420438f0* DAT_1458de410;

void FUN_14204da70(void* inner) throw();

struct Capture_1420438f0
{
    bool* result;
    bool* flag;
    void* arg;
};

void FUN_142045e70(void* self, Capture_1420438f0* capture) throw();

struct Owner_1420438f0
{
    bool FUN_1420438f0(void* arg, bool flag);
};

bool Owner_1420438f0::FUN_1420438f0(void* arg, bool flag)
{
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x45;
    FUN_14204da70(DAT_1458de410->inner);
    bool result = false;
    Capture_1420438f0 capture = { &result, &flag, arg };
    FUN_142045e70(this, &capture);
    bool r = result;
    DAT_146a8c9c0 = saved;
    return r;
}
}   // namespace f4m_1420438f0

// @f4 0x142043980
namespace f4m_142043980 {
namespace BSGraphics {
// src: PC_PDB_2019 0x141d0b770
class Renderer {
public:
    void ResetState();
    void SetClearColor(float red, float green, float blue, float alpha);
    void Flush();
};

// src: Reasoned names for render target setup arguments.
enum SetRenderTargetMode {
    PreserveTarget = 0,
    ClearTarget = 3
};

// src: PC_PDB_2019 0x141d318b0
class RenderTargetManager {
public:
    void SetCurrentDepthStencilTarget(int target, SetRenderTargetMode mode, int slice, bool readOnly);
    int QCurrentRenderTarget() const;
    void SetCurrentRenderTarget(int slot, int target, SetRenderTargetMode mode);
    void SetCurrentViewportForceToRenderTargetDimensions();
};

// src: Reasoned names from the change to the cached blend state.
struct RendererShadowState {
    enum DirtyFlag {
        AlphaBlendDirty = 4
    };

    unsigned int dirtyFlags;
    std::aligned_storage<0xa4, 4>::type otherState;
    unsigned int alphaBlendMode;

    // src: Reasoned name for the cached blend mode update.
    void SetAlphaBlendMode(unsigned int mode)
    {
        if (alphaBlendMode != mode) {
            dirtyFlags |= AlphaBlendDirty;
            alphaBlendMode = mode;
        }
    }
};

// src: Reasoned layout of the per-thread render context.
class Context {
public:
    std::aligned_storage<0x1b70, 16>::type contextData;
    RendererShadowState shadowState;
};
}

// src: Reasoned name for the availability check when picking the default target.
struct ScreenTargetState {
    std::aligned_storage<0x68, 8>::type screenData;
    void* alternateTarget;
};

// src: PC_PDB_2019 0x14204da70
class BSScaleformRenderer {
public:
    void SetCurrentRenderTarget();
};

// src: PC_PDB_2019 0x142110430
class BSScaleformManager {
public:
    std::aligned_storage<0x18, 8>::type managerData;
    BSScaleformRenderer* renderer;
};

extern BSGraphics::Renderer DAT_1461e0900;
extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern BSGraphics::Context* DAT_1461ddc68;
extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;
extern ScreenTargetState* DAT_1467220e8;
extern BSScaleformManager* DAT_1458de410;

// src: PC_PDB_2019 0x142043980
class UI {
public:
    void ScreenSpace_SetRenderTarget();
};

// src: PC_PDB_2019 0x142043980
void UI::ScreenSpace_SetRenderTarget()
{
    DAT_1461e0900.ResetState();
    DAT_1461e0900.SetClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    BSGraphics::Context* context = DAT_146a8cb20;
    BSGraphics::RendererShadowState& state =
        context ? context->shadowState : DAT_1461ddc68->shadowState;
    state.SetAlphaBlendMode(0);

    DAT_14384fd30.SetCurrentDepthStencilTarget(0, BSGraphics::ClearTarget, 0, false);
    if (DAT_14384fd30.QCurrentRenderTarget() == -1) {
        if (DAT_1467220e8->alternateTarget)
            DAT_14384fd30.SetCurrentRenderTarget(0, 1, BSGraphics::PreserveTarget);
        else
            DAT_14384fd30.SetCurrentRenderTarget(0, 0, BSGraphics::PreserveTarget);
    }
    DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();

    DAT_1461e0900.Flush();
    DAT_1458de410->renderer->SetCurrentRenderTarget();
}
}   // namespace f4m_142043980

// @f4 0x142043a80
namespace f4m_142043a80 {
struct MenuManager;
struct MenuRefreshVisitor {};

extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_142043980(MenuManager* manager);
void FUN_142045c00(MenuManager* manager, MenuRefreshVisitor* visitor);
void FUN_14211b9b0();

struct AllocationContextScope
{
    int32_t* slot;
    int32_t previous;

    void Enter(int32_t context)
    {
        slot = &DAT_146a8c9c0;
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() { *slot = previous; }
};

void FUN_142043a80(MenuManager* manager)
{
    AllocationContextScope scope;
    scope.Enter(0x42);

    FUN_142043980(manager);
    MenuRefreshVisitor visitor;
    FUN_142045c00(manager, &visitor);
    FUN_14211b9b0();

    scope.Leave();
}
}   // namespace f4m_142043a80

// @f4 0x142043af0
namespace f4m_142043af0 {
struct Local10;
struct Type_1458de410;

struct Local10
{
	char pad00[0x8];
};

struct Type_1458de410
{
	char pad00[0x18];
	unsigned __int64 u18;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern Type_1458de410* DAT_1458de410;
void FUN_1420461d0(unsigned __int64, void*);
void FUN_1420462d0(unsigned __int64, void*);
void FUN_14204d8e0(unsigned __int64);

void FUN_142043af0(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x42;
	FUN_1420461d0(auiArg0, &kLocal10);
	FUN_1420462d0(auiArg0, &kLocal10);
	FUN_14204d8e0(DAT_1458de410->u18);
	DAT_146a8c9c0 = v0;
}
}   // namespace f4m_142043af0

// @f4 0x142043b70
namespace f4m_142043b70 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

class IMenu
{
public:
    void SetCaptureThreadID();
};

struct BSReadWriteLock
{
    void LockForRead();
    void UnlockRead();
    uint32_t m_state[2];
};

struct MenuMapEntry
{
    uint64_t m_key;
    IMenu* m_menu;
    uint64_t m_pad10[2];
    MenuMapEntry* m_next;
};

static bool IsEmptySlot(const MenuMapEntry* cur, const MenuMapEntry* last)
{
    return cur < last && cur->m_next == 0;
}

class MenuMapIterator
{
public:
    MenuMapIterator(MenuMapEntry* cur, MenuMapEntry* last) : m_cur(cur), m_last(last) {}
    bool operator!=(const MenuMapIterator& other) const { return m_cur != other.m_cur; }
    MenuMapEntry& operator*() const { return *m_cur; }
    MenuMapIterator& operator++()
    {
        do
        {
            ++m_cur;
        } while (m_cur < m_last && m_cur->m_next == 0);
        return *this;
    }

    MenuMapEntry* m_cur;
    MenuMapEntry* m_last;
};

struct MenuMap
{
    uint8_t m_pad00[0xc];
    uint32_t m_capacity;
    uint8_t m_pad10[0x18];
    MenuMapEntry* m_entries;

    MenuMapIterator begin()
    {
        MenuMapEntry* first = 0;
        MenuMapEntry* last = 0;
        if (m_entries)
        {
            first = m_entries;
            last = m_entries + m_capacity;
            while (IsEmptySlot(first, last))
                ++first;
        }
        return MenuMapIterator(first, last);
    }

    MenuMapIterator end()
    {
        MenuMapEntry* last = 0;
        if (m_entries)
            last = m_entries + m_capacity;
        return MenuMapIterator(last, last);
    }
};

class UI
{
public:
    void BeginMenuStateChange();

    uint8_t m_pad00[0x1a8];
    MenuMap MenuMap;
};

extern BSReadWriteLock DAT_1465774b8;
extern BSSpinLock DAT_1465774c0;
extern uint32_t DAT_1465774c8;

// src: PC_PDB_2019 0x142043b70
void UI::BeginMenuStateChange()
{
    unsigned long threadId = GetCurrentThreadId();
    if (DAT_1465774c0.owningThread == threadId)
    {
        _InterlockedIncrement((long*)&DAT_1465774c0.lockCount);
    }
    else
    {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange((long*)&DAT_1465774c0.lockCount, 1, 0) != 0)
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        DAT_1465774c0.owningThread = threadId;
        _mm_mfence();
    }

    if (DAT_1465774c8 != GetCurrentThreadId())
    {
        DAT_1465774b8.LockForRead();

        for (MenuMapEntry& entry : MenuMap)
        {
            if (entry.m_menu)
                entry.m_menu->SetCaptureThreadID();
        }

        DAT_1465774c8 = GetCurrentThreadId();
        DAT_1465774b8.UnlockRead();
    }
}
}   // namespace f4m_142043b70

// @f4 0x142043cc0
namespace f4m_142043cc0 {
extern "C" volatile long DAT_1465774c4;
extern "C" uint32_t DAT_1465774c0;

// Releases one reference and clears the owner when it is the last one.
extern "C" void FUN_142043cc0()
{
    long count = DAT_1465774c4;
    long next = count - 1;
    if (next == 0)
    {
        DAT_1465774c0 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_1465774c4, next, count);
    }
    else
    {
        _InterlockedDecrement(&DAT_1465774c4);
    }
}
}   // namespace f4m_142043cc0

// @f4 0x142043e20
namespace f4m_142043e20 {
// src: PC_PDB_2019 0x142043e20
// bool UI::IsMenuRegistered(const BSFixedString& aMenuName) (BSMenu/UI.cpp): looks the name up in the menu map
// under the map's read lock.

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed);
}

namespace Scaleform {

class RefCountVImpl;
void FUN_14210ebf0(RefCountVImpl* object);   // reference count increment
void FUN_14210ec90(RefCountVImpl* object);   // reference count decrement

// src: Scaleform SDK (RefCountVImpl)
class RefCountVImpl
{
public:
    void AddRef() { FUN_14210ebf0(this); }
    void Release() { FUN_14210ec90(this); }
};

// src: Scaleform SDK (Ptr<C>)
template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    Ptr& operator=(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }

    C* pObject;
};

}

// src: PC_PDB_2019 (IMenu, reduced)
class IMenu : public Scaleform::RefCountVImpl
{
};

// src: PC_PDB_2019 (UIMenuEntry, reduced)
struct UIMenuEntry
{
    Scaleform::Ptr<IMenu> menu;
    void* create;
    void* unk10;

    UIMenuEntry() : create(0), unk10(0) {}
};

// src: PC_PDB_2019 (BSTScatterTableEntry<BSFixedString, UIMenuEntry>)
struct MenuMapEntry
{
    BSFixedString key;      // 00
    UIMenuEntry value;      // 08
    MenuMapEntry* next;     // 20
};

// src: PC_PDB_2019 (BSTHashMap<BSFixedString, UIMenuEntry, BSTDefaultScatterTable>, reduced)
struct MenuMap
{
    __forceinline MenuMapEntry* find(const BSFixedString& key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, (unsigned __int64)key.pData, 0);
        MenuMapEntry* pResult = 0;
        if (entries) {
            MenuMapEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key.pData == key.pData) {
                        pResult = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return pResult;
    }

    __forceinline bool GetAt(const BSFixedString& key, UIMenuEntry& arEntry) const
    {
        MenuMapEntry* pEntry = find(key);
        bool bFound = pEntry != 0;
        if (bFound)
            arEntry.menu = pEntry->value.menu;
        return bFound;
    }

    char unk00[0xc];
    unsigned int capacity;       // 0c
    char unk10[0x8];
    MenuMapEntry* sentinel;      // 18
    char unk20[0x8];
    MenuMapEntry* entries;       // 28
};

extern BSReadWriteLock DAT_1465774b8;   // the menu map's lock

// src: PC_PDB_2019 (UI, reduced)
class UI
{
public:
    bool IsMenuRegistered(const BSFixedString& aMenuName) throw();

    char unk000[0x1a8];
    MenuMap MenuMap;             // 1a8
};

bool UI::IsMenuRegistered(const BSFixedString& aMenuName) throw()
{
    UIMenuEntry entry;
    bool bRegistered;
    {
        BSAutoReadLock lock(DAT_1465774b8);
        bRegistered = MenuMap.GetAt(aMenuName, entry);
    }
    return bRegistered;
}
}   // namespace f4m_142043e20

// @f4 0x142043f00
namespace f4m_142043f00 {
class BSFixedString;
class UIMessageQueue;

// The kinds of message a menu can get.  src: modding community (CommonLibF4 UI_MESSAGE_TYPE)
enum UI_MESSAGE_TYPE {
    kUpdate,
    kShow,
    kReshow,
    kHide,
    kForceHide,
    kScaleformEvent,
    kUserEvent,
    kInventoryUpdate,
    kUserProfileChange,
    kMUStatusChange,
    kResumeCaching,
    kUpdateController
};

extern UIMessageQueue* DAT_1458d0ac8;

const BSFixedString& FUN_14204c750();
void FUN_14204cb90(UIMessageQueue* queue, const BSFixedString& menu, UI_MESSAGE_TYPE type);

// The menu manager.  src: modding community (CommonLibF4 UI)
class UI {
public:
    void UpdateControllerType();
};

// Tells the menu that the controller type changed.  src: modding community (CommonLibF4 + Address Library)
void UI::UpdateControllerType()
{
    UIMessageQueue* queue = DAT_1458d0ac8;
    FUN_14204cb90(queue, FUN_14204c750(), kUpdateController);
}
}   // namespace f4m_142043f00

// @f4 0x142043f30
namespace f4m_142043f30 {
struct BSReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};

extern void* DAT_1458d0ac8;
extern BSReadWriteLock DAT_1465774b0;
extern BSReadWriteLock DAT_1465774b8;

void FUN_141b10930(BSReadWriteLock* lock);
void FUN_141b10bf0(BSReadWriteLock* lock);
const BSFixedString& FUN_14204a950();
const BSFixedString& FUN_14204aa70();
const BSFixedString& FUN_14204ad70();
const BSFixedString& FUN_14204add0();
const BSFixedString& FUN_14204b4f0();
const BSFixedString& FUN_14204be50();
bool FUN_14204cc90(void* queue, const BSFixedString& menuName, int32_t messageType);
void FUN_14204f6a0(const BSFixedString& menuName, int32_t messageType, const BSFixedString& messageData);

struct UIMenuEntry {
    BSFixedString key;
    void* menu;
    void* createFn;
    void* unk18;
    UIMenuEntry* next;
};

struct UIMenuMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    void* sentinel;
    uint64_t allocator;
    UIMenuEntry* entries;
};

template <class T>
struct UIMenuArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Find(const T& value) const {
        uint32_t result = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < size && result == 0xFFFFFFFFu; ++i) {
            if (static_cast<const T*>(data)[i] == value) {
                result = i;
            }
        }
        return result;
    }
};

class UI {
public:
    void CloseAllMenus();

    uint64_t base00[50];
    UIMenuArray<void*> menuStack;
    UIMenuMap menuMap;
    BSSpinLock processMessagesLock;
    uint32_t menuMode;
    uint32_t itemMenuMode;
    uint32_t pauseMenuDisableCount;
    uint32_t freezeFrameMenuBG;
    uint32_t freezeFramePause;
    uint32_t savingDisabled;
    uint32_t disablesCompanion;
    uint32_t largeCacheRenderModeCount;
    uint32_t movementToDirectionalCount;
    uint64_t uiTimer[8];
    bool menuSystemVisible;
    bool closingAllMenus;
    bool freezeFrameScreenshotReady;
};

static inline bool IsEmptySlot(const UIMenuEntry* entry, const UIMenuEntry* end) {
    return entry < end && entry->next == nullptr;
}

// src: PC_PDB_2019 0x142043f30
void UI::CloseAllMenus() {
    FUN_141b10930(&DAT_1465774b0);
    closingAllMenus = true;
    FUN_141b10930(&DAT_1465774b8);

    UIMenuEntry* entry = nullptr;
    UIMenuEntry* afterLast = nullptr;
    if (menuMap.entries != nullptr) {
        entry = menuMap.entries;
        afterLast = menuMap.entries + menuMap.capacity;
        while (IsEmptySlot(entry, afterLast)) {
            ++entry;
        }
    }

    UIMenuEntry* end = menuMap.entries != nullptr ? (menuMap.entries + menuMap.capacity) : nullptr;
    while (entry != end) {
        if (entry->key.pData != FUN_14204b4f0().pData
            && entry->key.pData != FUN_14204be50().pData
            && entry->key.pData != FUN_14204add0().pData
            && entry->key.pData != FUN_14204ad70().pData
            && entry->key.pData != FUN_14204a950().pData) {
            if (menuStack.Find(entry->menu) != 0xFFFFFFFFu
                || FUN_14204cc90(DAT_1458d0ac8, entry->key, 1)) {
                const BSFixedString& closing = FUN_14204aa70();
                FUN_14204f6a0(entry->key, 3, closing);
            }
        }

        do {
            ++entry;
        } while (entry < afterLast && entry->next == nullptr);
    }

    FUN_141b10bf0(&DAT_1465774b8);
    FUN_141b10bf0(&DAT_1465774b0);
}
}   // namespace f4m_142043f30
