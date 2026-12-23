// src/f4staging/f4blk_140ba0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "BSSpinLock.h"
#include <new>
#include "BSFixedString.h"
#include <intrin.h>
#include <memory>
#include "BSTArray.h"

// @f4 0x140ba91f0
namespace f4m_140ba91f0 {
namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* data);
    };

    ObjectInterface* objectInterface;
    uint32_t type;
    union {
        const char* str;
        const char** managedStr;
        void* data;
    };

    bool IsManaged() const {
        return ((type >> 6) & 1) != 0;
    }

    const char* GetString() const {
        if (IsManaged()) {
            return *managedStr;
        }
        return str;
    }

    __forceinline void SetString(const char* s) {
        if (IsManaged()) {
            objectInterface->ObjectRelease(this, data);
            objectInterface = nullptr;
        }
        type = 6;
        str = s;
    }
};

struct Params {
    Value* retVal;
    uint8_t pad08[0x18];
    Value* args;
    uint32_t argCount;
    uint32_t pad2C;
    uint32_t userData;
};
}
}

class BSFixedStringCS {
public:
    const char* data;
    BSFixedStringCS(const char* s);
    ~BSFixedStringCS();
};

class DynamicMemoryManagementPol {
public:
    char* data;
    uint16_t size;
    uint16_t capacity;
    DynamicMemoryManagementPol() : data(nullptr), size(0), capacity(0) {}
    ~DynamicMemoryManagementPol();
};

template <class CharT, int N, class Policy>
class BSStringT : public Policy {
public:
    const char* c_str() const {
        return this->data ? this->data : "";
    }
};

namespace UIUtils {
bool GetButtonHTMLFromUserEvent(const BSFixedStringCS& eventName, BSStringT<char, -1, DynamicMemoryManagementPol>& outHTML, uint32_t device);
}

extern "C" uint32_t DAT_145a68740;
extern "C" BSStringT<char, -1, DynamicMemoryManagementPol> DAT_145a68730;
extern "C" void FUN_142bcfcc0();
extern "C" int atexit(void (*func)());

void FUN_140ba91f0(void* self, Scaleform::GFx::Params& params) {
    if (params.userData == 0 && params.argCount == 1 && (params.args[0].type & 0x8F) == 6) {
        if ((DAT_145a68740 & 1) == 0) {
            DAT_145a68740 |= 1;
            DAT_145a68730.data = nullptr;
            DAT_145a68730.size = 0;
            DAT_145a68730.capacity = 0;
            atexit(FUN_142bcfcc0);
        }
        BSFixedStringCS eventName(params.args[0].GetString());
        UIUtils::GetButtonHTMLFromUserEvent(eventName, DAT_145a68730, 0);
        params.retVal->SetString(DAT_145a68730.c_str());
    }
}
}   // namespace f4m_140ba91f0

// @f4 0x140ba93f0
namespace f4m_140ba93f0 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

class RefHandle
{
public:
    RefHandle(const RefHandle& other)
    {
        FUN_141b42770(other);
    }
    ~RefHandle()
    {
        FUN_141b427e0();
    }

    void FUN_141b42770(const RefHandle& other);
    void FUN_141b427e0();

    void* ptr;
};

struct PendingRequest
{
    RefHandle target;
    BSFixedString name;
};

template <class T>
struct Optional
{
    Optional(const Optional& other) :
        engaged(false)
    {
        if (other.engaged) {
            new (storage) T(other.Get());
            engaged = true;
        }
    }
    ~Optional()
    {
        if (engaged) {
            Get().~T();
        }
    }

    T& Get() { return *reinterpret_cast<T*>(storage); }
    const T& Get() const { return *reinterpret_cast<const T*>(storage); }

    union {
        char storage[sizeof(T)];
        void* alignment;
    };
    bool engaged;
};

struct RequestState
{
    Optional<PendingRequest> request;
    bool flag;
};

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock& a_lock) :
        lock(&a_lock)
    {
        lock->Lock();
    }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

bool FUN_142042250(void* manager, void* key);
extern void* DAT_1458d0898;

class Owner
{
public:
    void FUN_14210f6c0(bool idle);
    void FUN_140ba93f0();

    RequestState GetRequestState()
    {
        BSAutoLock guard(lock);
        return state;
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t keyE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    RequestState state;
    BSSpinLock lock;
};

void Owner::FUN_140ba93f0()
{
    const bool idle = !FUN_142042250(DAT_1458d0898, &keyE8) && !GetRequestState().request.engaged;
    FUN_14210f6c0(idle);
}
}   // namespace f4m_140ba93f0

// @f4 0x140ba9540
namespace f4m_140ba9540 {
extern char DAT_1438cc980[];        // memory manager storage
extern uint32_t DAT_1438cce00;      // memory manager init fence

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t auiBytes, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

namespace InterfaceStrings {
const BSFixedString& QPromptMenu();
}

enum UI_MESSAGE_TYPE {
    UI_MESSAGE_UPDATE = 0,
    UI_MESSAGE_SHOW = 1
};

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class IPromptMenuRequest {
public:
    virtual ~IPromptMenuRequest();

    BSIntrusiveRefCounted refCounted;   // 0x08
    BSFixedString strPromptInput;       // 0x10
    BSFixedString strPromptMessage;     // 0x18
    float MessageDurationSecs;          // 0x20
    bool bUseHeldInput;                 // 0x24
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->refCounted.uiRefCount));
    }

    T* pPtr;
};

class UIMessage {
protected:
    UIMessage();

public:
    virtual ~UIMessage();

    BSFixedString strMenu;              // 0x08
    UI_MESSAGE_TYPE eType;              // 0x10
};

class PromptMenuData : public UIMessage {
public:
    PromptMenuData(IPromptMenuRequest* apRequest) : spRequest(apRequest) {}
    virtual ~PromptMenuData();

    static void* operator new(size_t auiBytes) { return MemoryManager::GetSingleton().Allocate(auiBytes, 0, false); }
    static void operator delete(void* apMemory);

    BSTSmartPointer<IPromptMenuRequest> spRequest;  // 0x18
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& arpData);
};

extern UIMessageQueue* DAT_1458d0ac8;

namespace nsPromptMenu {

// src: PC_PDB_2019 0x140ba9540
void ShowMenu(IPromptMenuRequest* apRequestObj)
{
    if (apRequestObj) {
        std::unique_ptr<UIMessage> pdata(new PromptMenuData(apRequestObj));
        UIMessageQueue* queue = DAT_1458d0ac8;
        queue->AddMessage(InterfaceStrings::QPromptMenu(), UI_MESSAGE_SHOW, pdata);
    }
}

}
}   // namespace f4m_140ba9540

// @f4 0x140ba9840
namespace f4m_140ba9840 {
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
void FUN_140ba9840(Container* self, void* source, int count, Object** objectSlot)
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
}   // namespace f4m_140ba9840

// @f4 0x140ba9db0
namespace f4m_140ba9db0 {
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
class PromptMenu : public IMenu {
public:
    // PromptMenu::PromptMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    PromptMenu* FUN_140ba8b40(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pPromptMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a PromptMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<PromptMenu, &g_pPromptMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0x148);  // sizeof(PromptMenu)
    if (memory) {
        return static_cast<PromptMenu*>(memory)->FUN_140ba8b40(message);
    }
    return 0;
}
}   // namespace f4m_140ba9db0
