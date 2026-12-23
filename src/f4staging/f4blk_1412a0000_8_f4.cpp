// src/f4staging/f4blk_1412a0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1412a80f0
namespace f4m_1412a80f0 {
// src: PC_PDB_2019 0x1412a80f0

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);
};

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline void push_back(T aItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != (uint32_t)-1)
            new (&static_cast<T*>(this->data)[index]) T(aItem);
    }
};

class BSInputEventUser {
public:
    BSInputEventUser() : inputEventHandlingEnabled(true) {}
    virtual ~BSInputEventUser();
    void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    void operator delete(void*) {}

    bool inputEventHandlingEnabled;
};

class GFxConvertHandler : public BSInputEventUser { public: virtual ~GFxConvertHandler(); };
class DisconnectHandler : public BSInputEventUser { public: virtual ~DisconnectHandler(); };
class ClickHandler : public BSInputEventUser { public: virtual ~ClickHandler(); };
class QuickSaveLoadHandler : public BSInputEventUser { public: virtual ~QuickSaveLoadHandler(); };
class MenuOpenHandler : public BSInputEventUser { public: virtual ~MenuOpenHandler(); };
class ScreenshotHandler : public BSInputEventUser {
public:
    ScreenshotHandler() : screenshotQueued(0) {}
    virtual ~ScreenshotHandler();
    uint16_t screenshotQueued;
};
class CameraZoomHandler : public BSInputEventUser {
public:
    CameraZoomHandler() : fZoomDelta(0.0f), pCamera(0) {}
    virtual ~CameraZoomHandler();
    float fZoomDelta;
    void* pCamera;
};

class BlockPipboyOpeningEvent;
template <class T>
class BSTValueEventSink {
public:
    BSTValueEventSink();
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
};

class PipboyHandler : public BSInputEventUser {
public:
    PipboyHandler() : pipboyState(0) {}
    virtual ~PipboyHandler();
    uint16_t pipboyState;
    BSTValueEventSink<BlockPipboyOpeningEvent> blockSink;
};

class BSInputEventReceiver {
public:
    virtual ~BSInputEventReceiver();
    uint64_t unk08;
};

class MenuControls : public BSInputEventReceiver {
public:
    void RegisterHandlers();

    __forceinline void AddHandler(BSInputEventUser* apHandler)
    {
        if (apHandler) {
            apHandler->inputEventHandlingEnabled = true;
            HandlersA.push_back(apHandler);
        }
    }

    void* singletonPad;
    BSTArray<BSInputEventUser*, BSTArrayHeapAllocator> HandlersA;
    GFxConvertHandler* pConvertHandler;
    DisconnectHandler* pDisconnectHandler;
    ClickHandler* pClickHandler;
    QuickSaveLoadHandler* pQuickSaveLoadHandler;
    MenuOpenHandler* pMenuOpenHandler;
    ScreenshotHandler* pScreenshotHandler;
    CameraZoomHandler* pCameraZoomHandler;
    PipboyHandler* pPipboyHandler;
};

void MenuControls::RegisterHandlers()
{
    MemoryContextScope scope(0x42);
    pConvertHandler = new GFxConvertHandler;
    pDisconnectHandler = new DisconnectHandler;
    pClickHandler = new ClickHandler;
    pQuickSaveLoadHandler = new QuickSaveLoadHandler;
    pMenuOpenHandler = new MenuOpenHandler;
    pScreenshotHandler = new ScreenshotHandler;
    pCameraZoomHandler = new CameraZoomHandler;
    pPipboyHandler = new PipboyHandler;
    AddHandler(pConvertHandler);
    AddHandler(pDisconnectHandler);
    AddHandler(pClickHandler);
    AddHandler(pQuickSaveLoadHandler);
    AddHandler(pMenuOpenHandler);
    AddHandler(pScreenshotHandler);
    AddHandler(pCameraZoomHandler);
    AddHandler(pPipboyHandler);
}
}   // namespace f4m_1412a80f0
