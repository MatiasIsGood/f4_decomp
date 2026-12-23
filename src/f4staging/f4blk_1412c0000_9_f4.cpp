// src/f4staging/f4blk_1412c0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "Setting.h"
#include "BSTArray.h"

// @f4 0x1412c9190
namespace f4m_1412c9190 {
struct BSIntrusiveRefCounted {
    mutable long refCount;
};

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

namespace BSStorageDefs {
    enum ErrorCode { kSuccess };
    enum SeekMode { kBegin, kCurrent, kEnd };
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const = 0;
    virtual size_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode origin) const = 0;
    virtual BSStorageDefs::ErrorCode Read(size_t bytes, unsigned char* buffer) const = 0;

    template <class T>
    T ReadValue(bool& success) const
    {
        T value;
        T result = T();
        const BSStorageDefs::ErrorCode error = Read(sizeof(T), reinterpret_cast<unsigned char*>(&value));
        if (error == BSStorageDefs::kSuccess)
            result = value;
        success = error == BSStorageDefs::kSuccess;
        return result;
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& source) : pointer(nullptr)
    {
        if (source.pointer) {
            pointer = source.pointer;
            pointer->IncRef();
        }
    }

    ~BSTSmartPointer()
    {
        if (pointer)
            pointer->DecRef();
    }

    T* operator->() const { return pointer; }

private:
    T* pointer;
};

namespace BSScript {
class Object;
class TypeInfo;
struct IHandleReaderWriter;

class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
    virtual bool SaveGame(BSStorage&, const IHandleReaderWriter&, bool) = 0;
    virtual bool LoadGame(const BSStorage&, const IHandleReaderWriter&, bool&, bool&) = 0;
    virtual void SaveVersionMismatch(BSStorage&) = 0;
    virtual unsigned short GetLoadVersion() const = 0;
    virtual void CleanupSave() = 0;
    virtual void CleanupLoad() = 0;
    virtual void DropAllRunningData() = 0;
    virtual uint64_t GetSaveHandleForObject(const Object*) const = 0;
    virtual uint64_t GetSaveHandleForArray() const = 0;
    virtual bool GetObjectBySaveHandle(uint64_t, BSTSmartPointer<Object>&) const = 0;
    virtual bool GetObjectBySaveHandle(uint64_t, const TypeInfo&, BSTSmartPointer<Object>&) const = 0;
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetMessage(BSFixedString&) const = 0;
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(T text) : message(text) {}
    virtual void GetMessage(BSFixedString&) const;

private:
    T message;
    mutable BSFixedString cachedMessage;
};
}

class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError };
};

class IVirtualMachine {
public:
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            vtable->Destroy(this, 1);
    }

    void PostCachedErrorToLogger(const ICachedErrorMessage& message, ErrorLogger::Severity severity) const
    {
        vtable->PostCachedErrorToLogger(this, message, severity);
    }

private:
    struct VTable {
        void* (*Destroy)(IVirtualMachine*, unsigned int);
        const void* precedingMethods[60];
        void (*PostCachedErrorToLogger)(const IVirtualMachine*, const ICachedErrorMessage&, ErrorLogger::Severity);
    };

    const VTable* vtable;
    mutable long refCount;
};
}

class GameVM {
public:
    typedef BSTSmartPointer<BSScript::IVirtualMachine> VMPtr;
    const VMPtr& GetVM() const { return pVM; }

private:
    unsigned char eventState[0xb0];
    VMPtr pVM;
};

extern GameVM* DAT_1458d3308;
extern "C" const char DAT_142d8e030[];
int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

namespace GameScript {
namespace Internal {
class AnimationEventCallback : public BSIntrusiveRefCounted {
public:
    bool Load(const BSScript::IVMSaveLoadInterface&, const BSStorage&, bool&);

private:
    BSTSmartPointer<BSScript::Object> pTargetObj;
    unsigned int uiSenderFormID;
    BSFixedString sEventName;
};

// src: PC_PDB_2019 0x1412c9190
bool AnimationEventCallback::Load(const BSScript::IVMSaveLoadInterface& saveLoad, const BSStorage& storage,
    bool& keepRegistration)
{
    bool readSucceeded;
    const uint64_t id = storage.ReadValue<uint64_t>(readSucceeded);
    if (readSucceeded && !saveLoad.GetObjectBySaveHandle(id, pTargetObj)) {
        keepRegistration = false;
        char message[1024];
        FormatTextBuffer(message, sizeof(message), DAT_142d8e030, id);
        const GameVM::VMPtr vm = DAT_1458d3308->GetVM();
        const BSScript::Internal::CachedErrorMessageImpl<char*> error(message);
        vm->PostCachedErrorToLogger(error, BSScript::ErrorLogger::kError);
    }
    return readSucceeded;
}
}
}
}   // namespace f4m_1412c9190

// @f4 0x1412c9510
namespace f4m_1412c9510 {
// Releases every pending call record (finishing the ones nobody waits on any more), then empties the
// table of named script entries.

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Returns a block to the engine heap, setting the heap up first if needed.
inline void FreeToEngineHeap(void* block)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(block, false);
}

// Files the thread's allocations under another memory context while it lives.
struct ContextScope_1412c9510 {
    ContextScope_1412c9510(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope_1412c9510() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

namespace BSScript
{
    struct TypeInfo
    {
        enum RawType
        {
            kNone = 0,
            kBool = 5  // src: reasoned name
        };

        union
        {
            uint32_t rawType;
            uint64_t data;
        };

        explicit TypeInfo(uint32_t type)
        {
            data = 0;
            rawType = type;
        }
        TypeInfo(const TypeInfo& other) { data = other.data; }
    };

    class Variable;
}

void FUN_1426f0960(BSScript::Variable* var);

namespace BSScript
{
    class Variable
    {
    public:
        Variable() : type(TypeInfo::kNone), value(0) {}
        ~Variable() { FUN_1426f0960(this); }

        TypeInfo type;
        uint64_t value;
    };
}

// The script machine a call record reports back to; the class is not identified yet.
class Unknown1412c9510VM
{
public:
    virtual ~Unknown1412c9510VM();
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31(uint32_t stackID, const BSScript::Variable* result) = 0;

    long refCount;
    uint32_t pad0C;
};

// A pending call: the machine to answer and how many waiters are left.
struct Unknown1412c9510Call
{
    ~Unknown1412c9510Call()
    {
        Unknown1412c9510VM* held = vm;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    long refCount;
    uint32_t waiters;
    uint32_t stackID;
    uint32_t pad0C;
    Unknown1412c9510VM* vm;
};

// A counted pointer to a pending call.
struct Unknown1412c9510CallPtr
{
    ~Unknown1412c9510CallPtr()
    {
        Unknown1412c9510Call* held = call;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->~Unknown1412c9510Call();
            FreeToEngineHeap(held);
        }
    }

    Unknown1412c9510Call* call;
};

// A reference-counted object; the class is not identified yet.
class Unknown1412c9510Object;

int FUN_1426ed210(Unknown1412c9510Object* object);
void FUN_1426ebfa0(Unknown1412c9510Object* object);

// Holds a reference to an Unknown1412c9510Object.
class Unknown1412c9510Ref {
public:
    ~Unknown1412c9510Ref()
    {
        Unknown1412c9510Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            FreeToEngineHeap(held);
        }
    }

    Unknown1412c9510Object* object;
};

// A named table value holding an object reference.
struct Unknown1412c9510Value
{
    long refCount;
    uint32_t pad04;
    Unknown1412c9510Ref object;
    uint64_t unk10;
    BSFixedString name;
};

struct Unknown1412c9510Entry
{
    uint32_t key;
    uint32_t pad04;
    Unknown1412c9510Value* value;
    Unknown1412c9510Entry* next;
};

class Unknown1412c9510Table
{
public:
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t unk18;
    Unknown1412c9510Entry* entries;
};

int FUN_1412cc1d0(uint32_t key, Unknown1412c9510Value** value);
void FUN_1412cdab0(Unknown1412c9510Table* table, int (*visit)(uint32_t key, Unknown1412c9510Value** value));
void FUN_1412d2ce0(Unknown1412c9510Entry* entry, Unknown1412c9510Value** value);

struct Unknown1412c9510Owner
{
    uint64_t unk00;
    uint64_t unk08;
    BSTArrayHeapAllocator calls;
    BSTArrayBase callCount;
    uint32_t pad24;
    uint64_t unk28;
    Unknown1412c9510Table table;
};

void FUN_1412c9510(Unknown1412c9510Owner* owner)
{
    ContextScope_1412c9510 context(18);
    for (uint32_t i = 0; i < owner->callCount.size; ++i) {
        Unknown1412c9510Call* call = static_cast<Unknown1412c9510Call**>(owner->calls.data)[i];
        if (call->waiters) {
            --call->waiters;
        }
        if (call->waiters == 0) {
            BSScript::Variable result; result.type = BSScript::TypeInfo(BSScript::TypeInfo::kBool);
            call->vm->Unk31(call->stackID, &result);
        }
    }
    Unknown1412c9510CallPtr* items = static_cast<Unknown1412c9510CallPtr*>(owner->calls.data);
    if (items) {
        uint32_t count = owner->callCount.size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~Unknown1412c9510CallPtr();
        }
        owner->calls.Deallocate();
        owner->callCount.size = 0;
    }
    Unknown1412c9510Table* table = &owner->table;
    FUN_1412cdab0(table, FUN_1412cc1d0);
    Unknown1412c9510Entry* entry = table->entries;
    if (entry) {
        uint32_t i = table->capacity;
        while (i) {
            --i;
            if (entry->next) {
                FUN_1412d2ce0(entry, &entry->value);
                Unknown1412c9510Value* held = entry->value;
                entry->next = 0;
                if (held && _InterlockedDecrement(&held->refCount) == 0) {
                    held->~Unknown1412c9510Value();
                    FreeToEngineHeap(held);
                }
            }
            ++entry;
        }
    } else {
        table->capacity = 0;
    }
    table->free = table->capacity;
    table->lastFree = table->capacity;
}
}   // namespace f4m_1412c9510

// @f4 0x1412c9fa0
namespace f4m_1412c9fa0 {
class BSFixedString;
class TESForm;
class BSAnimationGraphManager;
struct BSAnimationGraphEvent;
template <class Event> class BSTEventSource;

namespace GameScript { namespace Internal { class CallbackList; } }

enum BSEventNotifyControl { BSEventNotifyControl_Continue, BSEventNotifyControl_Stop };

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

// Reference-counted object whose deleting destructor is the first virtual.
class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    operator T*() const { return pObject; }

    T* pObject;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool flag);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& manager) const;
};

class TESForm {
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Unk08(); virtual void Unk09(); virtual void Unk0A(); virtual void Unk0B();
    virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13();
    virtual void Unk14(); virtual void Unk15(); virtual void Unk16(); virtual void Unk17();
    virtual void Unk18(); virtual void Unk19(); virtual void Unk1A(); virtual void Unk1B();
    virtual void Unk1C(); virtual void Unk1D(); virtual void Unk1E(); virtual void Unk1F();
    virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23();
    virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27();
    virtual void Unk28(); virtual void Unk29(); virtual void Unk2A(); virtual void Unk2B();
    virtual void Unk2C(); virtual void Unk2D(); virtual void Unk2E(); virtual void Unk2F();
    virtual void Unk30(); virtual void Unk31(); virtual void Unk32();
    virtual void* Unk33() const;

    uint8_t pad08[0x40];
};

class TESObjectREFR : public TESForm {
public:
    IAnimationGraphManagerHolder kAnimGraphHolder;
};

TESForm* FUN_140152c90(uint32_t formID);
void FUN_14041d820(BSAnimationGraphManager* manager, void* functor);
void FUN_140433d30(BSTEventSource<BSAnimationGraphEvent>* source, BSTEventSink<BSAnimationGraphEvent>* sink);
void FUN_1412d2cf0(const BSFixedString& key, const BSTSmartPointer<GameScript::Internal::CallbackList>& value);
void FUN_1412ce6c0(void* table, void (&func)(const BSFixedString&, const BSTSmartPointer<GameScript::Internal::CallbackList>&), bool freeMemory);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b114b0(void* allocator);

class ScrapHeap;

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pAllocator(0), data(0), capacity(0) {}

    ScrapHeap* pAllocator;
    void* data;
    uint32_t capacity;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() { FUN_141b10d00(this); }
    ~BSScrapArray() { Free(); FUN_141b10fc0(this); }
    void Free()
    {
        if (data) {
            FUN_141b114b0(static_cast<BSScrapArrayAllocator*>(this));
            size = 0;
        }
    }
    T* begin() { return size == 0 ? 0 : (T*)data; }
    T* end() { T* e = 0; if (size) e = (T*)data + size; return e; }
};

namespace AnimationSystemUtils {
    template <class Event>
    struct GetEventSourcePointersFunctor {
        GetEventSourcePointersFunctor(BSScrapArray<BSTEventSource<Event>*>& sources, bool flag) : rSources(sources), bFlag(flag) {}
        BSScrapArray<BSTEventSource<Event>*>& rSources;
        bool bFlag;
    };
}

class CallbackTable {
public:
    ~CallbackTable() { FUN_1412ce6c0(&uiPad08, FUN_1412d2cf0, true); }

    uint64_t uiPad00;
    uint64_t uiPad08;
    uint8_t pad10[0x20];
};

namespace GameScript { namespace Internal {

class AnimationCallbacks : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    virtual ~AnimationCallbacks();
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent& event, BSTEventSource<BSAnimationGraphEvent>* source);

    unsigned int uiFormID;
    CallbackTable kCallbackList;
};

// src: PC_PDB_2019 0x1412c9fa0
AnimationCallbacks::~AnimationCallbacks()
{
    BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*> sourcesA;
    const unsigned int formID = uiFormID;
    sourcesA.Free();
    TESForm* form = FUN_140152c90(formID);
    if (form && form->Unk33()) {
        BSTSmartPointer<BSAnimationGraphManager> manager;
        static_cast<TESObjectREFR*>(form)->kAnimGraphHolder.GetAnimationGraphManagerImpl(manager);
        if (manager) {
            AnimationSystemUtils::GetEventSourcePointersFunctor<BSAnimationGraphEvent> functor(sourcesA, false);
            FUN_14041d820(manager, &functor);
        }
    }
    for (BSTEventSource<BSAnimationGraphEvent>* source : sourcesA) {
        if (source)
            FUN_140433d30(source, this);
    }
}

} }
}   // namespace f4m_1412c9fa0
