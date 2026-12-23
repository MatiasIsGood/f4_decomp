// src/f4staging/f4blk_141280000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include <utility>

// @f4 0x1412806d0
namespace f4m_1412806d0 {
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

    void* Allocate(size_t size, unsigned alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* memory, unsigned* state);
};

namespace Scaleform {
namespace GFx {
class Value {
    uintptr_t valueState[4];
};
}
}

class UsesBSGFXFunctionHandler {
    uintptr_t functionHandlerState[3];
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {};

class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject();
    const Scaleform::GFx::Value& GetDisplayObject() const { return flashObject; }

private:
    BSGFxObject flashObject;
    unsigned char displayObjectState[0x10];
};

struct ApplyColorUpdateEvent;
class UserEventEnabledEvent;
struct RequestHUDModesEvent;
class HUDDataBase;
enum BSEventNotifyControl { kContinue, kStop };

template <class Event> class BSTEventSource;
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent&, BSTEventSource<ApplyColorUpdateEvent>*);

private:
    unsigned char shaderState[0x58];
};

class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::GetSingleton().Deallocate(memory, false); }

protected:
    virtual bool ProcessHUDMessage(const HUDDataBase&);
    virtual void Update();
    virtual void UpdateDisplayObject();
    virtual void UpdateDisplayVisibility();
    virtual void UpdateDisplayColor();

private:
    unsigned char hudComponentState[0x48];
};

class FlashStealth : public HUDComponentBase {
public:
    FlashStealth(const Scaleform::GFx::Value& parent, const char* name);
    virtual ~FlashStealth();
};

class HUDStealthMeter : public FlashStealth {
public:
    HUDStealthMeter(const Scaleform::GFx::Value& parent, const char* name) : FlashStealth(parent, name), state(kHidden) {}
    virtual ~HUDStealthMeter();

private:
    virtual bool ProcessHUDMessage(const HUDDataBase&);
    enum State { kHidden = 0 };
    State state;
};

static_assert(sizeof(HUDStealthMeter) == 0x100, "stealth meter layout");

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    void* GetData() { return usesLocalStorage ? local : heap; }
    uint32_t GetCapacity() const { return capacity; }

private:
    uint32_t capacity : 31;
    uint32_t usesLocalStorage : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    void PushBack(T&& value)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const uint32_t index = AddUninitialized(allocator, this->GetCapacity(), sizeof(T));
        new (static_cast<T*>(this->GetData()) + index) T(std::move(value));
    }

    T& Back() { return static_cast<T*>(this->GetData())[size - 1]; }
};

template <class T> class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t index = AddUninitialized(allocator, capacity, sizeof(T));
        if (index != UINT32_MAX)
            new (static_cast<T*>(data) + index) T(value);
    }
};

class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();

private:
    unsigned char handlerState[8];
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();

private:
    unsigned char inputState[8];
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
    unsigned char beforeShaderTargets[0x50];

protected:
    BSTArray<BSGFxShaderFXTarget*> shaderFXTargets;
    BSGFxShaderFXTarget* filterHolder;

private:
    unsigned char menuState[0x20];
};

class GameMenuBase : public IMenu {
    unsigned char gameMenuState[0x30];
};

class HUDMenu : public GameMenuBase, public BSTEventSink<UserEventEnabledEvent>, public BSTEventSink<RequestHUDModesEvent> {
    template <class T> void AddHUDObject(const char* name);

    BSTArray<std::unique_ptr<HUDComponentBase>, BSTSmallArrayHeapAllocator<256> > hudObjects;
};

// src: PC_PDB_2019 0x1412806d0
template <> void HUDMenu::AddHUDObject<HUDStealthMeter>(const char* name)
{
    const Scaleform::GFx::Value& parent = filterHolder->GetDisplayObject();
    hudObjects.PushBack(std::unique_ptr<HUDComponentBase>(new HUDStealthMeter(parent, name)));
    shaderFXTargets.PushBack(hudObjects.Back().get());
}
}   // namespace f4m_1412806d0
