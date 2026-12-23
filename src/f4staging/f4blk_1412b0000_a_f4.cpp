// src/f4staging/f4blk_1412b0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x1412ba0f0
namespace f4m_1412ba0f0 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);

private:
    const char* entry;
};

enum UI_MESSAGE_TYPE { kDialogueUpdate = 6 };
enum MEM_CONTEXT { kUIContext = 0x42 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    MEM_CONTEXT previous;
};

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

class UIMessage {
protected:
    UIMessage();

public:
    virtual ~UIMessage();

private:
    BSFixedString menu;
    UI_MESSAGE_TYPE type;
};

class IUIMessageData : public UIMessage {
public:
    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    static void operator delete(void* storage);
};

class DynamicMemoryManagementPol;

template <class Char, int BufferSize, class MemoryPolicy>
class BSStringT {
public:
    BSStringT() : data(nullptr), length(0), capacity(0) {}
    ~BSStringT();

private:
    Char* data;
    uint16_t length;
    uint16_t capacity;
};

namespace DialogueMenuUtils {
class DialogueMessageData : public IUIMessageData {
public:
    DialogueMessageData() : buttonIndex(0), buttonType(0), enabled(false) {}
    virtual ~DialogueMessageData();

    unsigned char buttonIndex;
    BSStringT<char, -1, DynamicMemoryManagementPol> buttonText;
    BSFixedString command;
    unsigned char buttonType;
    bool enabled;
};

void ShowButtons();
}

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, std::unique_ptr<T>& data);
};

extern "C" UIMessageQueue* DAT_1458d0ac8;

namespace InterfaceStrings {
const BSFixedString& QDialogueShowButtons();
const BSFixedString& QDialogueMenu();
}

// src: PC_PDB_2019 0x1412ba0f0
void DialogueMenuUtils::ShowButtons()
{
    AutoMemContext context(kUIContext);
    std::unique_ptr<DialogueMessageData> pdata(new DialogueMessageData);
    pdata->command = InterfaceStrings::QDialogueShowButtons();
    UIMessageQueue* queue = DAT_1458d0ac8;
    const BSFixedString& menu = InterfaceStrings::QDialogueMenu();
    queue->AddMessage(menu, kDialogueUpdate, pdata);
}
}   // namespace f4m_1412ba0f0

// @f4 0x1412ba200
namespace f4m_1412ba200 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);

private:
    const char* entry;
};

enum UI_MESSAGE_TYPE { kDialogueUpdate = 6 };
enum MEM_CONTEXT { kUIContext = 0x42 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    MEM_CONTEXT previous;
};

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

class UIMessage {
protected:
    UIMessage();

public:
    virtual ~UIMessage();

private:
    BSFixedString menu;
    UI_MESSAGE_TYPE type;
};

class IUIMessageData : public UIMessage {
public:
    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    static void operator delete(void* storage);
};

class DynamicMemoryManagementPol;

template <class Char, int BufferSize, class MemoryPolicy>
class BSStringT {
public:
    BSStringT() : data(nullptr), length(0), capacity(0) {}
    ~BSStringT();

private:
    Char* data;
    uint16_t length;
    uint16_t capacity;
};

namespace DialogueMenuUtils {
class DialogueMessageData : public IUIMessageData {
public:
    DialogueMessageData() : buttonIndex(0), buttonType(0), enabled(false) {}
    virtual ~DialogueMessageData();

    unsigned char buttonIndex;
    BSStringT<char, -1, DynamicMemoryManagementPol> buttonText;
    BSFixedString command;
    unsigned char buttonType;
    bool enabled;
};

void HideButtons();
}

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, std::unique_ptr<T>& data);
};

extern "C" UIMessageQueue* DAT_1458d0ac8;

namespace InterfaceStrings {
const BSFixedString& QDialogueHideButtons();
const BSFixedString& QDialogueMenu();
}

// src: PC_PDB_2019 0x1412ba200
void DialogueMenuUtils::HideButtons()
{
    AutoMemContext context(kUIContext);
    std::unique_ptr<DialogueMessageData> pdata(new DialogueMessageData);
    pdata->command = InterfaceStrings::QDialogueHideButtons();
    UIMessageQueue* queue = DAT_1458d0ac8;
    const BSFixedString& menu = InterfaceStrings::QDialogueMenu();
    queue->AddMessage(menu, kDialogueUpdate, pdata);
}
}   // namespace f4m_1412ba200

// @f4 0x1412ba310
namespace f4m_1412ba310 {
// The engine's interned string.  src: PC_PDB_2019
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

// The memory context of the calling thread: allocations are tagged with it.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

// The Vault-Boy animation the HUD plays.  src: PC_PDB_2019
struct HUDPerkVaultBoyData {
    HUDPerkVaultBoyData() : pSoundForm(0), VATSCritAppliedAnim(false), VATSCritFilledAnim(false), DialogueSpeechChallengeAnim(false) {}

    BSFixedString SwfName;              // 00
    const void* pSoundForm;             // 08
    bool VATSCritAppliedAnim;           // 10
    bool VATSCritFilledAnim;            // 11
    bool DialogueSpeechChallengeAnim;   // 12
};

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
};

// The list every global event source registers in.  src: PC_PDB_2019
class BSTGlobalEvent {
public:
    template <class Event>
    class EventSource {
    public:
        EventSource(void* apList);

        uint64_t unk00;
        uint64_t unk08;
        BSTEventSource<Event> Source;   // 10
    };

    uint64_t unk00;
    uint64_t unk08;
    char EventSourceList[0x10];   // 10
};

extern BSTGlobalEvent* DAT_1458cec18;                                       // BSTGlobalEvent::pinstanceS
extern BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>* DAT_145a65370;    // the event's source, once made
extern char DAT_145a653a0[];                                                // its storage

namespace DialogueMenuUtils {

// src: PC_PDB_2019 0x1412ba310
void ShowSpeechChallengeAnim()
{
    MemoryContextScope context(0x42);
    HUDPerkVaultBoyData perkVBData;
    perkVBData.DialogueSpeechChallengeAnim = true;
    if (!DAT_145a65370)
        DAT_145a65370 = new (DAT_145a653a0) BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>(DAT_1458cec18->EventSourceList);
    DAT_145a65370->Source.Notify(perkVBData);
}

}
}   // namespace f4m_1412ba310

// @f4 0x1412baa10
namespace f4m_1412baa10 {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapData;
        char localData[Size];
    };
};

struct Object {
    virtual ~Object();
};

struct SmallArray {
    BSTSmallArrayHeapAllocator<512> allocator;
    BSTArrayBase base;
};

struct Container {
    char field_000[8];
    SmallArray array;
    BSSpinLock lock;
};

void FUN_1400244d0(BSSpinLock* lock, int spin);
void FUN_142050280(Object* object, void* source, int count);

struct SpinLockGuard {
    BSSpinLock* lock;
    SpinLockGuard(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Hands an object to a helper, then appends it to the container's array under the lock.
void FUN_1412baa10(Container* self, void* source, int count, Object** objectSlot)
{
    SpinLockGuard guard(&self->lock);
    FUN_142050280(*objectSlot, source, count);
    Object* object = *objectSlot;
    *objectSlot = 0;
    SmallArray* array = &self->array;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity & 0x7fffffff, 8);
    Object** data = (array->allocator.capacity & 0x80000000) ? reinterpret_cast<Object**>(&array->allocator.localData) : static_cast<Object**>(array->allocator.heapData);
    Object** slot = &data[index];
    if (slot)
        *slot = object;
    else if (object)
        delete object;
}
}   // namespace f4m_1412baa10

// @f4 0x1412bab00
namespace f4m_1412bab00 {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapData;
        char localData[Size];
    };
};

struct Object {
    virtual ~Object();
};

struct SmallArray {
    BSTSmallArrayHeapAllocator<512> allocator;
    BSTArrayBase base;
};

struct Container {
    char field_000[8];
    SmallArray array;
    BSSpinLock lock;
};

void FUN_1400244d0(BSSpinLock* lock, int spin);
void FUN_142050280(Object* object, void* source, int count);

struct SpinLockGuard {
    BSSpinLock* lock;
    SpinLockGuard(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Hands an object to a helper, then appends it to the container's array under the lock.
void FUN_1412bab00(Container* self, void* source, int count, Object** objectSlot)
{
    SpinLockGuard guard(&self->lock);
    FUN_142050280(*objectSlot, source, count);
    Object* object = *objectSlot;
    *objectSlot = 0;
    SmallArray* array = &self->array;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity & 0x7fffffff, 8);
    Object** data = (array->allocator.capacity & 0x80000000) ? reinterpret_cast<Object**>(&array->allocator.localData) : static_cast<Object**>(array->allocator.heapData);
    Object** slot = &data[index];
    if (slot)
        *slot = object;
    else if (object)
        delete object;
}
}   // namespace f4m_1412bab00

// @f4 0x1412babf0
namespace f4m_1412babf0 {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapData;
        char localData[Size];
    };
};

struct Object {
    virtual ~Object();
};

struct SmallArray {
    BSTSmallArrayHeapAllocator<512> allocator;
    BSTArrayBase base;
};

struct Container {
    char field_000[8];
    SmallArray array;
    BSSpinLock lock;
};

void FUN_1400244d0(BSSpinLock* lock, int spin);
void FUN_142050280(Object* object, void* source, int count);

struct SpinLockGuard {
    BSSpinLock* lock;
    SpinLockGuard(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Hands an object to a helper, then appends it to the container's array under the lock.
void FUN_1412babf0(Container* self, void* source, int count, Object** objectSlot)
{
    SpinLockGuard guard(&self->lock);
    FUN_142050280(*objectSlot, source, count);
    Object* object = *objectSlot;
    *objectSlot = 0;
    SmallArray* array = &self->array;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity & 0x7fffffff, 8);
    Object** data = (array->allocator.capacity & 0x80000000) ? reinterpret_cast<Object**>(&array->allocator.localData) : static_cast<Object**>(array->allocator.heapData);
    Object** slot = &data[index];
    if (slot)
        *slot = object;
    else if (object)
        delete object;
}
}   // namespace f4m_1412babf0

// @f4 0x1412bace0
namespace f4m_1412bace0 {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapData;
        char localData[Size];
    };
};

struct Object {
    virtual ~Object();
};

struct SmallArray {
    BSTSmallArrayHeapAllocator<512> allocator;
    BSTArrayBase base;
};

struct Container {
    char field_000[8];
    SmallArray array;
    BSSpinLock lock;
};

void FUN_1400244d0(BSSpinLock* lock, int spin);
void FUN_142050280(Object* object, void* source, int count);

struct SpinLockGuard {
    BSSpinLock* lock;
    SpinLockGuard(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Hands an object to a helper, then appends it to the container's array under the lock.
void FUN_1412bace0(Container* self, void* source, int count, Object** objectSlot)
{
    SpinLockGuard guard(&self->lock);
    FUN_142050280(*objectSlot, source, count);
    Object* object = *objectSlot;
    *objectSlot = 0;
    SmallArray* array = &self->array;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity & 0x7fffffff, 8);
    Object** data = (array->allocator.capacity & 0x80000000) ? reinterpret_cast<Object**>(&array->allocator.localData) : static_cast<Object**>(array->allocator.heapData);
    Object** slot = &data[index];
    if (slot)
        *slot = object;
    else if (object)
        delete object;
}
}   // namespace f4m_1412bace0

// @f4 0x1412badd0
namespace f4m_1412badd0 {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapData;
        char localData[Size];
    };
};

struct Object {
    virtual ~Object();
};

struct SmallArray {
    BSTSmallArrayHeapAllocator<512> allocator;
    BSTArrayBase base;
};

struct Container {
    char field_000[8];
    SmallArray array;
    BSSpinLock lock;
};

void FUN_1400244d0(BSSpinLock* lock, int spin);
void FUN_142050280(Object* object, void* source, int count);

struct SpinLockGuard {
    BSSpinLock* lock;
    SpinLockGuard(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Hands an object to a helper, then appends it to the container's array under the lock.
void FUN_1412badd0(Container* self, void* source, int count, Object** objectSlot)
{
    SpinLockGuard guard(&self->lock);
    FUN_142050280(*objectSlot, source, count);
    Object* object = *objectSlot;
    *objectSlot = 0;
    SmallArray* array = &self->array;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity & 0x7fffffff, 8);
    Object** data = (array->allocator.capacity & 0x80000000) ? reinterpret_cast<Object**>(&array->allocator.localData) : static_cast<Object**>(array->allocator.heapData);
    Object** slot = &data[index];
    if (slot)
        *slot = object;
    else if (object)
        delete object;
}
}   // namespace f4m_1412badd0

// @f4 0x1412baf60
namespace f4m_1412baf60 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const void* DAT_142d8d4e8[];

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_1420502b0(void* message);
void FUN_141b41ca0(void* string);

struct UIMessageBase {
    const void* const* vtable;
    BSFixedString menu;
    uint32_t type;

    UIMessageBase() { FUN_1420502b0(this); }
};

struct MessageFlag {
    bool value;

    MessageFlag() : value(false) {}
};

struct UIMessageDataBase : UIMessageBase {
    MessageFlag unk18;
};

// src: RTTI (DialogueMenuUtils::DialogueMessageData)
struct DialogueMessageData : UIMessageDataBase {
    void* unk20;
    uint32_t unk28;
    BSFixedString text;
    uint8_t unk38;
    uint8_t unk39;

    DialogueMessageData()
    {
        vtable = DAT_142d8d4e8;
        unk20 = 0;
        unk28 = 0;
        FUN_141b41ca0(&text);
        unk38 = 0;
        unk39 = 0;
    }
};

struct DialogueMessagePtr {
    DialogueMessageData* object;

    DialogueMessagePtr(DialogueMessageData* data) : object(data) {}
};

// Creates an empty dialogue message on the default heap.
DialogueMessagePtr FUN_1412baf60()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = DAT_1438cc980.Allocate(sizeof(DialogueMessageData), 0, false);
    return DialogueMessagePtr(memory ? new (memory) DialogueMessageData() : 0);
}
}   // namespace f4m_1412baf60
