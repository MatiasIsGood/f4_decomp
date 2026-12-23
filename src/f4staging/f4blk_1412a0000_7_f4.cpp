// src/f4staging/f4blk_1412a0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1412a7b90
namespace f4m_1412a7b90 {
// src: PC_PDB_2019 0x1412a7b90
// MenuControls::~MenuControls() (Game/Interface/MenuControls.cpp): unregisters the input handlers, frees their list
// and clears the singleton instance.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    FUN_141b11250(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

class BSInputEventUser;
class MenuControls;

extern MenuControls* DAT_1458d0ad8;   // MenuControls::pinstanceS

// src: PC_PDB_2019 (BSInputEventReceiver, reduced)
class BSInputEventReceiver
{
public:
    virtual void PerformInputProcessing(const void* apQueueHead);

    uint32_t uiCurrInputTimeCount;   // 08
};

// src: PC_PDB_2019 (BSTSingletonSDM<T, BSTSingletonSDMOpStaticBuffer>: forgets the instance when destroyed)
struct MenuControlsSingleton1412a7b90
{
    ~MenuControlsSingleton1412a7b90() { DAT_1458d0ad8 = 0; }

    void* pSingletonSDM;   // 10
};

// src: PC_PDB_2019 (MenuControls)
class MenuControls : public BSInputEventReceiver, public MenuControlsSingleton1412a7b90
{
public:
    ~MenuControls();

    BSTArray<BSInputEventUser*, BSTArrayHeapAllocator> HandlersA;   // 18
    void* pConvertHandler;          // 30
    void* pDisconnectHandler;       // 38
    void* pClickHandler;            // 40
    void* pQuickSaveLoadHandler;    // 48
    void* pMenuOpenHandler;         // 50
    void* pScreenshotHandler;       // 58
    void* pCameraZoomHandler;       // 60
    void* pPipboyHandler;           // 68

private:
    void UnregisterHandlers();
};

MenuControls::~MenuControls()
{
    UnregisterHandlers();
}
}   // namespace f4m_1412a7b90

// @f4 0x1412a7e40
namespace f4m_1412a7e40 {
struct BGSAppPausedEvent;

// src: Bethesda's BSTGlobalEvent::EventSource<T> (constructor is a named function)
class BSTGlobalEvent
{
public:
    template <class T> class EventSource
    {
    public:
        EventSource(void* owner);
        uint8_t unk00[0x10];
        uint8_t sinks[8]; // 0x10
    };
};

typedef BSTGlobalEvent::EventSource<BGSAppPausedEvent> PausedSource_1412a7e40;

extern PausedSource_1412a7e40* DAT_145adc2e0; // the source, created on demand
extern uint8_t                 DAT_145adc2f0[]; // its storage
extern uint8_t*                DAT_1458cec18;   // the global event manager

void FUN_1412aba50(void* sinks, bool* paused);

void FUN_1412a7e40(void* unused)
{
    PausedSource_1412a7e40* source = DAT_145adc2e0;
    bool paused = false;
    if (!source)
    {
        source = new (DAT_145adc2f0) PausedSource_1412a7e40(DAT_1458cec18 + 0x10);
        DAT_145adc2e0 = source;
    }
    FUN_1412aba50(source->sinks, &paused);
}
}   // namespace f4m_1412a7e40

// @f4 0x1412a7e90
namespace f4m_1412a7e90 {
class BSInputEventUser;
class CameraZoomHandler;

class InputEvent {
public:
    enum HANDLED_RESULT {
        kHandled_Continue = 0,
        kHandled_Continue2 = 1,
        kHandled_Stop = 2
    };

    virtual ~InputEvent();

    int eDevice;
    int _DeviceID;
    int eEventType;
    InputEvent* pNext;
    unsigned int uiTimeCode;
    HANDLED_RESULT eHandled;
};

class BSInputEventUser {
public:
    void HandleInputEvent(const InputEvent* apEvent) throw();
};

class CameraZoomHandler {
public:
    void UpdateTimer() throw();
};

class BSInputEventReceiver {
public:
    virtual void PerformInputProcessing(const InputEvent* apQueueHead) = 0;
};

class BSInputEventQueue {
public:
    void StartInputProcessing(BSInputEventReceiver& arReceiver) throw();
};

class FavoritesManager : public BSInputEventReceiver {
};

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apEntry) throw() : pEntry(apEntry) {}
    ~BSTArrayIterator() throw() {}

    T& operator*() const throw() { return *pEntry; }
    BSTArrayIterator& operator++() throw() { ++pEntry; return *this; }
    bool operator!=(const BSTArrayIterator& arRhs) const throw() { return pEntry != arRhs.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    __forceinline iterator begin() throw()
    {
        T* first;
        if (!size)
            first = 0;
        else
            first = static_cast<T*>(this->data);
        return iterator(first);
    }

    __forceinline iterator end() throw()
    {
        T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<T*>(this->data) + size;
        return iterator(last);
    }
};

struct InputModeState {
    char pad00[0x30];
    int iMode;
};

struct InputModeOwner {
    char pad00[0x18];
    InputModeState* pState;

    bool IsActive() const throw()
    {
        bool bActive = false;
        if (pState)
            bActive = pState->iMode != 0;
        return bActive;
    }
};

extern InputModeOwner* DAT_146593be8;
extern bool DAT_145adc1e0;
extern BSInputEventQueue* DAT_145a5fa60;
extern FavoritesManager* DAT_145a5fc90;

class MenuControls : public BSInputEventReceiver {
public:
    void PerformInputProcessing(const InputEvent* apQueueHead) throw();

    void* pReceiverPad;
    void* pSingletonPad;
    BSTArray<BSInputEventUser*, BSTArrayHeapAllocator> HandlersA;
    void* pConvertHandler;
    void* pDisconnectHandler;
    void* pClickHandler;
    void* pQuickSaveLoadHandler;
    void* pMenuOpenHandler;
    void* pScreenshotHandler;
    CameraZoomHandler* pCameraZoomHandler;
    void* pPipboyHandler;
};

// src: PC_PDB_2019 0x1412a7e90
void MenuControls::PerformInputProcessing(const InputEvent* apQueueHead) throw()
{
    DAT_145adc1e0 = false;
    InputModeOwner* pOwner = DAT_146593be8;
    bool bProcess = true;
    if (pOwner && pOwner->IsActive() && pOwner->pState->iMode != 2)
        bProcess = false;
    if (bProcess) {
        for (const InputEvent* pEvent = apQueueHead; pEvent; pEvent = pEvent->pNext) {
            for (BSTArray<BSInputEventUser*, BSTArrayHeapAllocator>::iterator it = HandlersA.begin();
                 pEvent->eHandled != InputEvent::kHandled_Stop && it != HandlersA.end(); ++it)
                (*it)->HandleInputEvent(pEvent);
        }
        if (DAT_145a5fc90)
            DAT_145a5fa60->StartInputProcessing(*DAT_145a5fc90);
    }
    if (pCameraZoomHandler)
        pCameraZoomHandler->UpdateTimer();
}
}   // namespace f4m_1412a7e90
