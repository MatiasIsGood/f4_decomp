// src/f4staging/f4blk_1412b0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <memory>
#include <intrin.h>
#include "Setting.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include <new>

// @f4 0x1412b9410
namespace f4m_1412b9410 {
enum UI_MESSAGE_TYPE { UI_MESSAGE_TYPE_SHOW = 1 };

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct ScopedMemoryContext {
    unsigned uiPrevious;
    explicit ScopedMemoryContext(unsigned auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }
};

class IFadeDoneCallback {
public:
    virtual ~IFadeDoneCallback();
    long uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() {
        if (!_InterlockedDecrement(&uiRefCount))
            delete this;
    }
};

struct CallbackPointer {
    IFadeDoneCallback *pObject;
    CallbackPointer(IFadeDoneCallback *apObject) : pObject(apObject) {}
    CallbackPointer &operator=(IFadeDoneCallback *apObject) {
        IFadeDoneCallback *old = pObject;
        if (apObject != old) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

class UIMessage {
public:
    void SetMenuAndType(const BSFixedString&, UI_MESSAGE_TYPE);
    virtual ~UIMessage();
protected:
    UIMessage();
public:
    static void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    BSFixedString menu;
    UI_MESSAGE_TYPE type;
};

struct FaderData : public UIMessage {
    FaderData() : spCallback(0), uiDataFlags(0), fMinSeconds(0.0f), fFadeDuration(1.0f),
        cFadeType(6), bFadeIn(true), bBlackFade(true), bRemainVisible(false),
        bReserved(false), bBlockPlayerInput(true) {}
    CallbackPointer spCallback;
    unsigned int uiDataFlags;
    float fMinSeconds;
    float fFadeDuration;
    char cFadeType;
    bool bFadeIn;
    bool bBlackFade;
    bool bRemainVisible;
    bool bReserved;
    bool bBlockPlayerInput;
};

// The queue uses the 512-byte specialization, with the high capacity bit selecting inline storage.
class MessageStorage {
public:
    unsigned capacity;
    union {
        __declspec(align(8)) unsigned char localBuffer[512];
        std::unique_ptr<UIMessage>* heap;
    };
};
typedef BSTSmallArrayHeapAllocator<512> MessageAllocator;
typedef BSTArray<std::unique_ptr<UIMessage>, MessageStorage> MessageQueueArray;
class UIMessageQueue {
public:
    void* singleton;
    MessageQueueArray queue;
    BSSpinLock lock;
};

// UIMessageQueue::AddMessage<FaderData> takes the queue first and releases the incoming message under its lock.
// @f4-second-body 0x1412baa10
void FUN_1412baa10(UIMessageQueue* self, const BSFixedString& menu, UI_MESSAGE_TYPE type,
                   std::unique_ptr<FaderData>& message) {
    BSAutoLock<BSSpinLock> guard(self->lock);
    message->SetMenuAndType(menu, type);
    std::unique_ptr<UIMessage> item(message.release());
    MessageQueueArray& queue = self->queue;
    MessageStorage* storage = &queue;
    BSTArrayAllocatorFunctor<MessageAllocator> allocator(reinterpret_cast<MessageAllocator*>(storage));
    unsigned index = queue.AddUninitialized(allocator, queue.capacity & 0x7fffffff, sizeof(std::unique_ptr<UIMessage>));
    std::unique_ptr<UIMessage>* data = (queue.capacity & 0x80000000)
        ? reinterpret_cast<std::unique_ptr<UIMessage>*>(queue.localBuffer) : queue.heap;
    new (data + index) std::unique_ptr<UIMessage>(std::move(item));
}

extern UIMessageQueue *DAT_1458d0ac8;
namespace InterfaceStrings { const BSFixedString& QFaderMenu(); }

namespace SendUIMessage {
// src: PC_PDB_2019 0x1412b9410
void ShowFaderMenu(bool abFadeOut, bool abBlackFade, float afFadeDuration, bool abRemainVisible,
                   float afMinSeconds, IFadeDoneCallback *apCallback, bool abBlockPlayerInput,
                   unsigned int aeDataFlags) {
    ScopedMemoryContext kContext(0x42);
    std::unique_ptr<FaderData> spMessage(new FaderData);
    FaderData *pdata = spMessage.get();
    bool& fadeIn = pdata->bFadeIn;
    bool& blackFade = pdata->bBlackFade;
    bool& remainVisible = pdata->bRemainVisible;
    fadeIn = !abFadeOut;
    blackFade = abBlackFade;
    remainVisible = abRemainVisible;
    pdata->fFadeDuration = afFadeDuration;
    pdata->fMinSeconds = afMinSeconds;
    pdata->spCallback = apCallback;
    pdata->bBlockPlayerInput = abBlockPlayerInput;
    pdata->uiDataFlags = aeDataFlags;
    UIMessageQueue *pQueue = DAT_1458d0ac8;
    FUN_1412baa10(pQueue, InterfaceStrings::QFaderMenu(), UI_MESSAGE_TYPE_SHOW, spMessage);
}
}
}   // namespace f4m_1412b9410

// @f4 0x1412b9820
namespace f4m_1412b9820 {
// Record allocations made in this scope under the UI memory context.
class MemoryContextScope
{
public:
    void Enter(uint32_t context) { uiPrevious = DAT_146a8c9c0; DAT_146a8c9c0 = context; }
    void Leave() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

struct HandleEntry
{
    uint32_t uiBits;             // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool IsValid(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& ahHandle)
    {
        uint32_t uiIndex = ahHandle.iBits & 0x1fffffu;
        HandleEntry& rEntry = DAT_1438cd030[uiIndex];
        if (!(rEntry.uiBits & (1u << 26)) || ((ahHandle.iBits ^ rEntry.uiBits) & (31u << 21)) != 0)
            return false;
        return (rEntry.pObject->m_uiRefCount >> 11) == uiIndex;
    }
};

class TESObjectREFR;
class TESBoundObject;
class HandleManager;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > ObjectRefHandle;

enum UI_MESSAGE_TYPE { kInventoryUpdate = 7 };
class UIMessage
{
public:
    virtual ~UIMessage();
    BSFixedString Menu;
    UI_MESSAGE_TYPE eType;
};

class InventoryUpdateData : public UIMessage
{
public:
    ObjectRefHandle hInventoryRef;   // name is a guess
    const TESBoundObject* pUpdateObj;   // name is a guess
};

class UIMessageDataFactory
{
public:
    template <class T> static std::unique_ptr<T> CreateT();
};

class UIMessageQueue
{
public:
    template <class T>
    void AddMessage(const BSFixedString&, UI_MESSAGE_TYPE, std::unique_ptr<T>&);
};

class UI
{
public:
    bool QItemMenuOpen() const;
};

namespace InterfaceStrings { const BSFixedString& QTopMenu(); }

class InventoryUpdateEvent
{
public:
    ObjectRefHandle hInventoryRef;    // name is a guess
    bool bUpdate;                     // name is a guess
};

// The shared layout does not yet declare the Notify method.
// src: PC_PDB_2019 0x1412bbb70
template<class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);

    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent, ::BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSTGlobalEvent();
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};
    KillSDMEventSource killSDMEventSource;

    template <class T>
    class EventSource : public BSTEventSink<KillSDMEvent>, public BSTSingletonSDM<EventSource<T>, ::BSTSingletonSDMOpStaticBuffer>
    {
    public:
        explicit EventSource(KillSDMEventSource*);
        BSTEventSource<T> source;
    };
};

typedef BSTGlobalEvent::EventSource<InventoryUpdateEvent> InventoryEventSource;
extern InventoryEventSource* DAT_145a66380;
extern InventoryEventSource DAT_145a66730;
extern BSTGlobalEvent* DAT_1458cec18;
extern UI* DAT_1458d0898;
extern UIMessageQueue* DAT_1458d0ac8;
extern bool DAT_145adc590;

namespace SendUIMessage
{
    // src: PC_PDB_2019 0x1412b9820
    void SendInventoryUpdateMessage(const ObjectRefHandle& ahInventoryRef, const TESBoundObject* apUpdateObj)
    {
        MemoryContextScope context;
        context.Enter(0x42);
        if (DAT_1458d0898->QItemMenuOpen() && !DAT_145adc590 &&
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(ahInventoryRef))
        {
            std::unique_ptr<InventoryUpdateData> pinvData = UIMessageDataFactory::CreateT<InventoryUpdateData>();
            ObjectRefHandle& ref = pinvData->hInventoryRef;
            const TESBoundObject*& obj = pinvData->pUpdateObj;
            ref = ahInventoryRef;
            obj = apUpdateObj;
            UIMessageQueue& queue = *DAT_1458d0ac8;
            queue.AddMessage(InterfaceStrings::QTopMenu(), kInventoryUpdate, pinvData);

            InventoryUpdateEvent event = { ahInventoryRef, true };
            if (!DAT_145a66380)
                DAT_145a66380 = new (&DAT_145a66730) InventoryEventSource(&DAT_1458cec18->killSDMEventSource);
            DAT_145a66380->source.Notify(event);
        }
        context.Leave();
    }
}
}   // namespace f4m_1412b9820

// @f4 0x1412b9970
namespace f4m_1412b9970 {
namespace BSStringPool { struct Entry; }

class TESObjectREFR;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

enum UI_MESSAGE_TYPE
{
    kUnknown = 0
};

extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t uiSize, uint32_t uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

class UIMessage
{
public:
    virtual ~UIMessage();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown

protected:
    UIMessage();
};

class RefHandleUIData : public UIMessage
{
public:
    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    static void operator delete(void* pMemory);

    RefHandleUIData() {}

    BSPointerHandle<TESObjectREFR> handle;
};

class UIMessageQueue
{
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& apData);
};

extern UIMessageQueue* DAT_1458d0ac8;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

// src: PC_PDB_2019 0x1412b9970
void SendUIRefHandleMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, BSPointerHandle<TESObjectREFR> ahRef)
{
    MemoryContextScope kContext(0x42);

    if (DAT_1458d0ac8)
    {
        RefHandleUIData* pRaw = new RefHandleUIData();
        pRaw->handle = ahRef;
        std::unique_ptr<RefHandleUIData> pdata(pRaw);
        DAT_1458d0ac8->AddMessage<RefHandleUIData>(arMenuName, aeType, pdata);
    }
}
}   // namespace f4m_1412b9970

// @f4 0x1412b9a70
namespace f4m_1412b9a70 {
enum UI_MESSAGE_TYPE {
    UI_MESSAGE_NONE = 0
};

class TESForm {
public:
    uint64_t fields[4];
};

class TESFormUIData;

class MemoryManager {
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
    friend class TESFormUIData;
};

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

class UIMessage {
public:
    virtual ~UIMessage();
    uint64_t fields08[2];
protected:
    UIMessage();
};

class TESFormUIData : public UIMessage {
public:
    TESForm* pForm;

    TESFormUIData() : UIMessage() {}
    virtual ~TESFormUIData();

    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(size, 0, false);
    }
    static void operator delete(void*) {}
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& arData);
};

extern "C" {
    extern UIMessageQueue* DAT_1458d0ac8;
}

struct ScopedContextGuard {
    uint32_t oldContext;
    ScopedContextGuard(uint32_t newContext) : oldContext(DAT_146a8c9c0) {
        DAT_146a8c9c0 = newContext;
    }
    ~ScopedContextGuard() {
        DAT_146a8c9c0 = oldContext;
    }
};

// src: PC_PDB_2019 0x1412b9a70
void SendUITESFormMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, TESForm* apForm) {
    ScopedContextGuard guard(0x42);
    if (DAT_1458d0ac8) {
        TESFormUIData* pdata = new TESFormUIData();
        pdata->pForm = apForm;
        std::unique_ptr<TESFormUIData> ptr(pdata);
        DAT_1458d0ac8->AddMessage<TESFormUIData>(arMenuName, aeType, ptr);
    }
}
}   // namespace f4m_1412b9a70

// @f4 0x1412b9d30
namespace f4m_1412b9d30 {
// A pooled, case-insensitive game string.  class key unknown (no RTTI)
class BSFixedString;

// What a UI message asks a menu to do.  src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kUpdate = 0,
    kShow = 1,
    kReshow = 2,
    kHide = 3,
    kForceHide = 4
};

// The queue of messages for the menus.  class key unknown (no RTTI)
class UIMessageQueue {
public:
    // UIMessageQueue::AddMessage  // src: modding community (Buffout 4 PDB)
    void FUN_14204cb90(BSFixedString& menu, UI_MESSAGE_TYPE type);
};

// The UIMessageQueue singleton.  src: reasoned
extern UIMessageQueue* DAT_1458d0ac8;

// The menus' names.  src: modding community (Buffout 4 PDB)
namespace InterfaceStrings {
    // InterfaceStrings::QDialogueMenu  // src: modding community (Buffout 4 PDB)
    BSFixedString& FUN_14204af50();
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace DialogueMenuUtils {

// Asks the Dialogue Menu to close.  src: modding community (Buffout 4 PDB)
void CloseMenu()
{
    MemoryContextScope context(66);
    UIMessageQueue* queue = DAT_1458d0ac8;
    queue->FUN_14204cb90(InterfaceStrings::FUN_14204af50(), kHide);
}
}
}   // namespace f4m_1412b9d30

// @f4 0x1412b9da0
namespace f4m_1412b9da0 {
// TLS index  // src: PDB 1.10.155
extern unsigned DAT_1467347b4;

// Thread-local memory context tag at .tls + 0x9c0  // src: PDB 1.10.155
extern __declspec(thread) int DAT_146a8c9c0;

// MemoryManager::Instance static buffer and init fence  // src: PC_PDB_2019 0x1412b9da0
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// UIMessageQueue singleton pointer  // src: PC_PDB_2019 0x1412b9da0
extern void* DAT_1458d0ac8;

// DialogueMenuUtils::DialogueMessageData vftable  // src: PDB 1.10.155
extern const void* DAT_142d8d4e8[];

struct BSFixedString;
struct UIMessage;

namespace DialogueMenuUtils {
struct DialogueMessageData;
}

extern void FUN_1420502b0(UIMessage* aThis);
extern void* FUN_141b0efd0(void* aBuffer, unsigned int aSize, unsigned int aAlign, bool aZeroInit);
extern void FUN_141b0f450(void* aBuffer, unsigned* aFence);
extern void FUN_141b41ca0(BSFixedString* aThis);
extern void FUN_141b41ed0(BSFixedString* aThis, const BSFixedString* aSrc);
extern const BSFixedString* FUN_14204aef0();
extern const BSFixedString* FUN_14204af50();
extern void FUN_1412bab00(void* aQueue, const BSFixedString* aMenuName, unsigned int aType,
                          std::unique_ptr<DialogueMenuUtils::DialogueMessageData>* aData);

// src: PDB 1.10.155
struct BSFixedString {
    const char* data;
    BSFixedString() { FUN_141b41ca0(this); }
};

// src: PDB 1.10.155
struct BSString {
    char* pData;
    uint16_t m_size;
    uint16_t m_bufLen;
    uint32_t pad_0c;
    BSString() : pData(nullptr), m_size(0), m_bufLen(0) {}
};

// src: PDB 1.10.155
struct UIMessage {
    UIMessage() {}
    virtual ~UIMessage();
    uint64_t pad_08;
    uint64_t pad_10;
};

// src: PDB 1.10.155
struct IUIMessageData : UIMessage {
};

namespace DialogueMenuUtils {
// src: PDB 1.10.155
struct DialogueMessageData : IUIMessageData {
    uint8_t byButtonID;
    BSString strInfoText;
    BSFixedString strAction;
    uint8_t byChallengeDifficulty;
    bool bFlag;

    __forceinline DialogueMessageData()
        : byButtonID(0), strInfoText(), strAction(), byChallengeDifficulty(0), bFlag(false) {}
};
}  // namespace DialogueMenuUtils

struct AutoAllocTag {
    int saved;
    AutoAllocTag(int aTag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = aTag; }
    ~AutoAllocTag() { DAT_146a8c9c0 = saved; }
};

// DialogueMenuUtils::SetLookingAtSpeaker  // src: PC_PDB_2019 0x1412b9da0
namespace DialogueMenuUtils {
void SetLookingAtSpeaker(bool aFlag) {
    AutoAllocTag allocTag(0x42);

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }

    DialogueMessageData* rawMsg = static_cast<DialogueMessageData*>(
        FUN_141b0efd0(DAT_1438cc980, 0x40, 0, false));
    if (rawMsg != nullptr) {
        FUN_1420502b0(rawMsg);
        new (rawMsg) DialogueMessageData();
    } else {
        rawMsg = nullptr;
    }

    std::unique_ptr<DialogueMessageData> pdata(rawMsg);
    FUN_141b41ed0(&rawMsg->strAction, FUN_14204aef0());
    rawMsg->bFlag = aFlag;

    void* queue = DAT_1458d0ac8;
    const BSFixedString* menuName = FUN_14204af50();
    FUN_1412bab00(queue, menuName, 6, &pdata);
}
}  // namespace DialogueMenuUtils
}   // namespace f4m_1412b9da0

// @f4 0x1412b9ec0
namespace f4m_1412b9ec0 {
// TLS index  // src: PDB 1.10.155
extern unsigned DAT_1467347b4;

// Thread-local memory context tag at .tls + 0x9c0  // src: PDB 1.10.155
extern __declspec(thread) int DAT_146a8c9c0;

// MemoryManager::Instance static buffer and init fence  // src: PC_PDB_2019 0x1412b9ec0
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// UIMessageQueue singleton pointer  // src: PC_PDB_2019 0x1412b9ec0
extern void* DAT_1458d0ac8;

// DialogueMenuUtils::DialogueMessageData vftable  // src: PDB 1.10.155
extern const void* DAT_142d8d4e8[];

struct BSFixedString;
struct UIMessage;

namespace DialogueMenuUtils {
struct DialogueMessageData;
}

extern void FUN_1420502b0(UIMessage* aThis);
extern void* FUN_141b0efd0(void* aBuffer, unsigned int aSize, unsigned int aAlign, bool aZeroInit);
extern void FUN_141b0f450(void* aBuffer, unsigned* aFence);
extern void FUN_141b41ca0(BSFixedString* aThis);
extern void FUN_141b41ed0(BSFixedString* aThis, const BSFixedString* aSrc);
extern const BSFixedString* FUN_14204ae90();
extern const BSFixedString* FUN_14204af50();
extern void FUN_1412bab00(void* aQueue, const BSFixedString* aMenuName, unsigned int aType,
                          std::unique_ptr<DialogueMenuUtils::DialogueMessageData>* aData);

// src: PDB 1.10.155
struct BSFixedString {
    const char* data;
    BSFixedString() { FUN_141b41ca0(this); }
};

// src: PDB 1.10.155
struct BSString {
    char* pData;
    uint16_t m_size;
    uint16_t m_bufLen;
    uint32_t pad_0c;
    BSString() : pData(nullptr), m_size(0), m_bufLen(0) {}
};

// src: PDB 1.10.155
struct UIMessage {
    UIMessage() {}
    virtual ~UIMessage();
    uint64_t pad_08;
    uint64_t pad_10;
};

// src: PDB 1.10.155
struct IUIMessageData : UIMessage {
};

namespace DialogueMenuUtils {
// src: PDB 1.10.155
struct DialogueMessageData : IUIMessageData {
    uint8_t byButtonID;
    BSString strInfoText;
    BSFixedString strAction;
    uint8_t byChallengeDifficulty;
    bool bFlag;

    __forceinline DialogueMessageData()
        : byButtonID(0), strInfoText(), strAction(), byChallengeDifficulty(0), bFlag(false) {}
};
}  // namespace DialogueMenuUtils

struct AutoAllocTag {
    int saved;
    AutoAllocTag(int aTag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = aTag; }
    ~AutoAllocTag() throw() { DAT_146a8c9c0 = saved; }
};

// DialogueMenuUtils::SetInDialogueCameraMode  // src: PC_PDB_2019 0x1412b9ec0
namespace DialogueMenuUtils {
void SetInDialogueCameraMode(bool aFlag) {
    AutoAllocTag allocTag(0x42);

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }

    DialogueMessageData* rawMsg = static_cast<DialogueMessageData*>(
        FUN_141b0efd0(DAT_1438cc980, 0x40, 0, false));
    if (rawMsg != nullptr) {
        FUN_1420502b0(rawMsg);
        new (rawMsg) DialogueMessageData();
    } else {
        rawMsg = nullptr;
    }

    std::unique_ptr<DialogueMessageData> pdata(rawMsg);
    FUN_141b41ed0(&rawMsg->strAction, FUN_14204ae90());
    rawMsg->bFlag = aFlag;

    void* queue = DAT_1458d0ac8;
    const BSFixedString* menuName = FUN_14204af50();
    FUN_1412bab00(queue, menuName, 6, &pdata);
}
}  // namespace DialogueMenuUtils
}   // namespace f4m_1412b9ec0

// @f4 0x1412b9fe0
namespace f4m_1412b9fe0 {
class BSFixedString;
class BSString_140044040;
namespace InterfaceStrings { BSFixedString const & QDialogueMenu(); }
namespace InterfaceStrings { BSFixedString const & QDialogueSetButtonText(); }
void FUN_1412b9fe0(uint8_t a1,uint8_t *a2,uint8_t a3, bool a4);
class BSString_140044040 {
public:
    bool Set(char const *, unsigned __int64);
};

extern uint8_t * DAT_1458d0ac8;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1412bab00(uint8_t *, uint8_t *, uint32_t, uint8_t *);
uint8_t * FUN_1412baf60(uint8_t *);
uint8_t * FUN_141b41ed0(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_1412b9fe0(uint8_t a1,uint8_t *a2,uint8_t a3, bool a4)
{
    struct { uint8_t *v; } w_self;
    uint64_t *v2;
    uint8_t *v3;
    char *v4;
    uint64_t *s28 [2];

    MemoryContextScope ctx0(0x42);
    if ((a1 < 4) && (a3 < 8)) {
        FUN_1412baf60 ((uint8_t *)s28);
        v2 = s28[0];
        v4 = "";
        if (*(char **)a2 != (char *)0x0) {
            v4 = *(char **)a2;
        }
        ((BSString_140044040 *)((uint8_t *)(s28[0] + 4)))->Set((char const *)(v4), 0);
        *(uint8_t *)(v2 + 3) = a1;
        v3 = ((uint8_t *)&(InterfaceStrings::QDialogueSetButtonText()));
        FUN_141b41ed0((uint8_t *)(v2 + 6),v3);
        *(uint8_t *)(v2 + 7) = a3;
        *(bool *)((int64_t)v2 + 0x39) = a4;
        w_self.v = DAT_1458d0ac8;
        v3 = ((uint8_t *)&(InterfaceStrings::QDialogueMenu()));
        FUN_1412bab00 (w_self.v,v3,6, (uint8_t *)s28);
        if (s28[0] != (uint64_t *)0x0) {
            (*(void (**)(uint64_t *, uint64_t))*s28[0])(s28[0],1);
        }
    }
    return;
}
}   // namespace f4m_1412b9fe0
