// src/f4staging/f4blk_140bc0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140bc66d0
namespace f4m_140bc66d0 {
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char*, size_t, const char*);

extern unsigned char DAT_142c4a948[];
extern uint8_t DAT_142c496c8;

class SplitArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct BSString
{
    char* pData;        // +0x0
    uint16_t length;    // +0x8
    uint16_t capacity;  // +0xa
};

struct AllocatorFunctor
{
    void* vtable;                    // +0x0
    BSTArrayHeapAllocator* allocator; // +0x8
};

char* FUN_140127220(char* apString, const char* apSubString);
void FUN_140044040(BSString* apString, const char* apText, uint64_t aLength);

static inline void FreeStringMemory(void* memory)
{
    MemoryManager::Instance().Deallocate(memory, false);
}

void FUN_140bc66d0(const char* apString, const char* apSubString, SplitArray& arSplitStrings, bool abAllowEmptyFields)
{
    uint32_t stringSize = (uint32_t)strlen(apString) + 1;
    MemoryManager::AutoScrapBuffer buff(stringSize, 8);
    char* buffer = (char*)buff.pPtr;
    strcpy_s(buffer, stringSize, apString);

    if (arSplitStrings.data != 0)
    {
        if (arSplitStrings.size != 0)
        {
            uint64_t count = arSplitStrings.size;
            BSString* item = (BSString*)arSplitStrings.data;
            do
            {
                if (item->pData != 0)
                {
                    FreeStringMemory(item->pData);
                    item->pData = 0;
                }
                ++item;
                --count;
            } while (count != 0);
        }
        arSplitStrings.Deallocate();
        arSplitStrings.size = 0;
    }

    uint32_t subStringLength = (uint32_t)strlen(apSubString);
    char* segment = buffer;
    char* match = FUN_140127220(segment, apSubString);

    while (match != 0)
    {
        *match = 0;
        if (abAllowEmptyFields || *segment != 0)
        {
            BSString temp;
            temp.pData = 0;
            temp.length = 0;
            temp.capacity = 0;
            FUN_140044040(&temp, segment, 0);

            {
                AllocatorFunctor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &arSplitStrings;
                uint32_t index = arSplitStrings.AddUninitialized(
                    *(BSTArrayBase::IAllocatorFunctor*)&functor, arSplitStrings.capacity, 0x10);
                functor.vtable = &DAT_142c496c8;

                BSString* dest = (BSString*)((uint8_t*)arSplitStrings.data + (uint64_t)index * 0x10);
                if (dest != 0)
                {
                    dest->length = temp.length;
                    uint16_t capacity = temp.capacity;
                    temp.length = 0;
                    temp.capacity = 0;
                    dest->capacity = capacity;
                    char* data = temp.pData;
                    temp.pData = 0;
                    dest->pData = data;
                }
                else if (temp.pData != 0)
                {
                    FreeStringMemory(temp.pData);
                    temp.pData = 0;
                }
            }
        }
        segment = match + subStringLength;
        match = FUN_140127220(segment, apSubString);
    }

    if (abAllowEmptyFields || *segment != 0)
    {
        BSString temp;
        temp.pData = 0;
        temp.length = 0;
        temp.capacity = 0;
        FUN_140044040(&temp, segment, 0);

        AllocatorFunctor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &arSplitStrings;
        uint32_t index = arSplitStrings.AddUninitialized(
            *(BSTArrayBase::IAllocatorFunctor*)&functor, arSplitStrings.capacity, 0x10);

        BSString* dest = (BSString*)((uint8_t*)arSplitStrings.data + (uint64_t)index * 0x10);
        if (dest != 0)
        {
            dest->length = temp.length;
            dest->capacity = temp.capacity;
            dest->pData = temp.pData;
        }
        else if (temp.pData != 0)
        {
            FreeStringMemory(temp.pData);
        }
    }
}
}   // namespace f4m_140bc66d0

// @f4 0x140bc6b80
namespace f4m_140bc6b80 {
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
class StreamingInstallMenu : public IMenu {
public:
    // StreamingInstallMenu::StreamingInstallMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    StreamingInstallMenu* FUN_140bc5530(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pStreamingInstallMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a StreamingInstallMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<StreamingInstallMenu, &g_pStreamingInstallMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0x140);  // sizeof(StreamingInstallMenu)
    if (memory) {
        return static_cast<StreamingInstallMenu*>(memory)->FUN_140bc5530(message);
    }
    return 0;
}
}   // namespace f4m_140bc6b80

// @f4 0x140bc6dd0
namespace f4m_140bc6dd0 {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(void* base);

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&static_cast<BSTArrayHeapAllocator&>(*this));
        FUN_141b10d00(&size);
    }
};

class BSFixedString
{
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& rhs);

    const char* data;
};

namespace InterfaceStrings
{
const BSFixedString& QTerminalMenu();
}

class HUDModeType;

namespace HUDMode
{
const HUDModeType& QTerminalMode();
}

void FUN_140ae1ff0(const HUDModeType& mode);

namespace UIUtils
{
void KillScreenEffects();
}

namespace UserEvents
{
enum INPUT_CONTEXT_ID
{
    ICID_TERMINAL = 3,
};
}

class ControlMap
{
public:
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID context);
};

extern ControlMap* DAT_1459da210;

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_SHOW = 1,
    UI_MESSAGE_HIDE = 3,
};

class UIMessageQueue
{
public:
    static UIMessageQueue* GetSingleton() { return DAT_1458d0ac8; }

    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);

    static UIMessageQueue* DAT_1458d0ac8;
};

class UIMessage;

namespace Scaleform
{
template <class C>
class Ptr
{
public:
    Ptr& operator=(C* p)
    {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
    }

    C* pObject;
};

namespace GFx
{
class Movie
{
public:
    enum ScaleModeType
    {
        SM_NoScale,
        SM_ShowAll,
        SM_ExactFit,
        SM_NoBorder,
    };

    void AddRef();
    void Release();
};

class Value
{
public:
    Value() : pObjectInterface(nullptr), Type(0) {}

    void* pObjectInterface;  // 00
    uint32_t Type;           // 08
    void* mValue;            // 10
    uint64_t DataAux;        // 18
};
}  // namespace GFx
}  // namespace Scaleform

extern Scaleform::Ptr<Scaleform::GFx::Movie> DAT_145a68e48;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern const char DAT_1437829e4[];

class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void RegisterFunctions();

    char pad08[0x10 - 0x08];
};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const void* event);

    bool inputEventHandlingEnabled;  // 08
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    char pad20[0x40 - 0x20];
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;  // 40
    BSFixedString customRendererName;               // 48
    BSFixedString menuName;                         // 50
    uint32_t menuFlags;                             // 58
    char pad5C[0x64 - 0x5C];
    uint8_t depthPriority;  // 64
    char pad65[0x70 - 0x65];
};

class GameMenuBase : public IMenu
{
protected:
    GameMenuBase();

    char pad70[0xE0 - 0x70];
};

class BSScaleformManager
{
public:
    static BSScaleformManager* GetSingleton() { return DAT_1458de410; }

    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* fileName, const char* menuObjectPath,
                   Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);

    static BSScaleformManager* DAT_1458de410;
};

class BSScaleformExternalTexture
{
public:
    BSScaleformExternalTexture();
    ~BSScaleformExternalTexture();

    char pad00[0x18];
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : refCount(0) {}

    long refCount;  // 08
};

class IStackCallbackFunctor : public BSIntrusiveRefCounted
{
public:
    virtual ~IStackCallbackFunctor();
};

class TerminalRunResultsCallback : public IStackCallbackFunctor
{
public:
    TerminalRunResultsCallback() : terminalHandle(0xFFFFFFFF), menu(nullptr) {}
    virtual ~TerminalRunResultsCallback();

    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    uint32_t terminalHandle;  // 10
    void* menu;               // 18
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(nullptr) {}

    BSTSmartPointer& operator=(T* rhs)
    {
        T* oldPtr = ptr;
        if (rhs != oldPtr) {
            if (rhs) {
                _InterlockedIncrement(&rhs->refCount);
            }
            ptr = rhs;
            if (oldPtr && _InterlockedDecrement(&oldPtr->refCount) == 0) {
                delete oldPtr;
            }
        }
        return *this;
    }

    T* ptr;
};

class TLSValueScope
{
public:
    TLSValueScope(uint32_t value) : oldValue(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~TLSValueScope() { DAT_146a8c9c0 = oldValue; }

    uint32_t oldValue;
};

class TerminalMenu : public GameMenuBase
{
public:
    TerminalMenu(const UIMessage& message);

    Scaleform::GFx::Value terminalBase;      // E0
    Scaleform::GFx::Value headerText;        // 100
    Scaleform::GFx::Value bodyText;          // 120
    Scaleform::GFx::Value menuList;          // 140
    Scaleform::GFx::Value imageHolder;       // 160
    Scaleform::GFx::Value buttonHintBar;     // 180
    BSTArray<void*> menuItems;               // 1A0
    BSTArray<void*> bodyItems;               // 1B8
    BSTArray<void*> holotapes;               // 1D0
    char pad1E8[0x1F4 - 0x1E8];
    uint32_t value1F4;                       // 1F4
    uint32_t value1F8;                       // 1F8
    uint32_t value1FC;                       // 1FC
    const char* pageText;                    // 200
    char pad208[0x210 - 0x208];
    void* value210;                          // 210
    BSTSmartPointer<TerminalRunResultsCallback> spRunResultsCallback;  // 218
    BSScaleformExternalTexture imageTexture;  // 220
    uint32_t value238;                       // 238
    uint16_t value23C;                       // 23C
    uint32_t value240;                       // 240
    void* value248;                          // 248
    void* value250;                          // 250
    void* value258;                          // 258
    uint16_t value260;                       // 260
    uint8_t value262;                        // 262
};

// src: PC_PDB_2019 0x140bc6dd0
TerminalMenu::TerminalMenu(const UIMessage&)
    : value1F4(0), value1F8(0), value1FC(0), pageText(DAT_1437829e4), value210(nullptr), value238(0xFFFFFFFF), value23C(0), value240(0), value248(nullptr),
      value250(nullptr), value258(nullptr), value260(0), value262(0)
{
    customRendererName = InterfaceStrings::QTerminalMenu();
    spRunResultsCallback = new TerminalRunResultsCallback();
    DAT_145a68e48 = nullptr;
    menuFlags |= 0x8008409;
    DAT_1459da210->PushInputContext(UserEvents::ICID_TERMINAL);
    if (BSScaleformManager::GetSingleton()->LoadMovie(*this, uiMovie, "TerminalMenu", "root1.TerminalBase_mc", Scaleform::GFx::Movie::SM_ExactFit, 0.0f)) {
        depthPriority = 9;
        FUN_140ae1ff0(HUDMode::QTerminalMode());
    } else {
        TLSValueScope scope(0x42);
        UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QTerminalMenu(), UI_MESSAGE_HIDE);
    }
    UIUtils::KillScreenEffects();
    UIMessageQueue::GetSingleton()->AddMessage(BSFixedString("TerminalMenuButtons"), UI_MESSAGE_SHOW);
}
}   // namespace f4m_140bc6dd0
