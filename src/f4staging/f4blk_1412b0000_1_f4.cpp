// src/f4staging/f4blk_1412b0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1412b1510
namespace f4m_1412b1510 {
class BSFixedString;
class TESObjectREFR;

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
private:
    Handle handle;
};

namespace InterfaceStrings {
const BSFixedString& QSleepWaitMenu();
const BSFixedString& QWorkshopMenu();
}

class UI {
public:
    bool GetMenuOpen(const BSFixedString& menu);
};

class PlayerCharacter {
public:
    bool CanPassTime(TESObjectREFR* furniture, bool showReason, bool isSleeping);
};

enum UI_MESSAGE_TYPE { kShow = 1, kHide = 3 };

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};

class BSUIMessageData {
public:
    static void SendUIPtrMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, void* data);
};

class MemoryManager {
public:
    static MemoryManager& GetSingleton();
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern UI* DAT_1458d0898;
extern UIMessageQueue* DAT_1458d0ac8;
extern PlayerCharacter* DAT_145aa4388;
extern __declspec(thread) unsigned int DAT_146a8c9c0;

inline MemoryManager& MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(unsigned int replacement) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = replacement;
    }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }
private:
    unsigned int previous;
};

struct SleepWaitRequest {
    BSPointerHandle<TESObjectREFR> furniture;
    bool sleeping;

    SleepWaitRequest(const BSPointerHandle<TESObjectREFR>& ref, bool sleep) : furniture(ref), sleeping(sleep) {}
    void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
};
static_assert(sizeof(SleepWaitRequest) == 8, "Sleep/wait message payload layout");

class SleepWaitMenu {
public:
    static void ToggleOpenSleepWaitMenu(BSPointerHandle<TESObjectREFR> furniture, bool sleeping);
};

// src: PC_PDB_2019 0x1412b1510
void SleepWaitMenu::ToggleOpenSleepWaitMenu(BSPointerHandle<TESObjectREFR> furniture, bool sleeping) {
    ScopedMemoryContext memoryContext(0x42);
    UI* ui = DAT_1458d0898;
    if (!ui->GetMenuOpen(InterfaceStrings::QSleepWaitMenu())) {
        if (DAT_145aa4388->CanPassTime(0, true, false)) {
            ui = DAT_1458d0898;
            if (!ui->GetMenuOpen(InterfaceStrings::QWorkshopMenu())) {
                SleepWaitRequest* request = new SleepWaitRequest(furniture, sleeping);
                BSUIMessageData::SendUIPtrMessage(InterfaceStrings::QSleepWaitMenu(), kShow, request);
            }
        }
    } else {
        UIMessageQueue* queue = DAT_1458d0ac8;
        queue->AddMessage(InterfaceStrings::QSleepWaitMenu(), kHide);
    }
}
}   // namespace f4m_1412b1510

// @f4 0x1412b1720
namespace f4m_1412b1720 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    Value() : objectInterface(nullptr), type(kUndefined) {}
    explicit Value(bool value) : objectInterface(nullptr), type(kBoolean) { data.boolean = value; }
    ~Value() {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
        type = kUndefined;
    }

    bool GetMember(const char* name, Value* result) const {
        return objectInterface->GetMember(data.object, name, result, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = nullptr, const Value* args = nullptr, size_t count = 0) {
        return objectInterface->Invoke(data.object, result, name, args, count, IsDisplayObject());
    }
    int GetInt() const { return data.integer; }

private:
    enum { kUndefined, kBoolean = 2, kDisplayObject = 10, kManagedBit = 6, kTypeMask = 0x8f };
    bool IsManagedValue() const { return ((type >> kManagedBit) & 1) != 0; }
    bool IsDisplayObject() const { return (type & kTypeMask) == kDisplayObject; }
    class ObjectInterface {
    public:
        bool GetMember(void*, const char*, Value*, bool) const;
        bool Invoke(void*, Value*, const char*, const Value*, size_t, bool);
        void ObjectRelease(Value*, void*);
    };

    ObjectInterface* objectInterface;
    unsigned int type;
    union {
        void* object;
        int integer;
        bool boolean;
    } data;
    void* auxiliaryData;
};
}
}

class TESObjectREFR;

template <unsigned IndexBits, unsigned GenerationBits>
class BSUntypedPointerHandle {
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

class AIProcess {
public:
    void SetPlayerBed(BSPointerHandle<TESObjectREFR> furniture);
};

class PlayerCharacter {
public:
    void Wait(int hours);
    void Sleep(int hours);

    char actorState[0x300];
    AIProcess* currentProcess;
};

extern PlayerCharacter* DAT_145aa4388;

class SleepWaitMenu {
    void OnAccept();

    char menuBase[0x20];
    Scaleform::GFx::Value menuObj;
    char menuState[0xa8];
    BSPointerHandle<TESObjectREFR> furniture;
    char timingState[0x14];
    unsigned int elapsedHours;
    bool sleeping;
    bool waiting;
};

// src: PC_PDB_2019 0x1412b1720
void SleepWaitMenu::OnAccept() {
    if (!waiting) {
        Scaleform::GFx::Value hours;
        menuObj.GetMember("hours", &hours);
        if (sleeping) {
            menuObj.Invoke("FadeInBackgroundRect");
            DAT_145aa4388->currentProcess->SetPlayerBed(furniture);
            DAT_145aa4388->Sleep(hours.GetInt());
        } else {
            DAT_145aa4388->Wait(hours.GetInt());
        }
        Scaleform::GFx::Value isWaiting(true);
        menuObj.Invoke("SetWaiting", nullptr, &isWaiting, 1);
        waiting = true;
        elapsedHours = 0;
    }
}
}   // namespace f4m_1412b1720
