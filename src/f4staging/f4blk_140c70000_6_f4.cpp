// src/f4staging/f4blk_140c70000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140c76300
namespace f4m_140c76300 {
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCountAndHandle, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};

class TESForm {
public:
    enum FormType { kActor = 0x41 };
    uint8_t GetFormType() const { return formType; }

protected:
    virtual ~TESForm();

private:
    uint8_t precedingFields[0x12];
    uint8_t formType;
    uint8_t followingFields[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

extern "C" __declspec(thread) int DAT_146a8c9c0;

struct MemoryContextScope {
    explicit MemoryContextScope(int context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

private:
    int previous;
};

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState
extern "C" void FUN_141b0f450(char* manager, unsigned int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

private:
    const char* data;
};

extern "C" BSFixedString DAT_1458d5170;

struct BSIntrusiveRefCounted {
protected:
    BSIntrusiveRefCounted() : refCount(0) {}

private:
    uint32_t refCount;
};

class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    virtual ~BSAnimationGraphChannel();

    static void* operator new(size_t size)
    {
        return GetMemoryManager().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        GetMemoryManager().Deallocate(memory, false);
    }

protected:
    explicit BSAnimationGraphChannel(const BSFixedString& channelName)
        : name(channelName), valueBits(0) {}

private:
    BSFixedString name;

protected:
    union {
        uint32_t valueBits;
        float floatValue;
    };
};

template <class Object, class Value>
class ActorWardHealthChannel {
protected:
    Object* object;
};

template <class Object, class Value, template <class, class> class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel, private Channel<Object, Value> {
public:
    BSTAnimationGraphDataChannel(const BSFixedString& name, Object* target, const Value& initialValue)
        : BSAnimationGraphChannel(name)
    {
        this->object = target;
        floatValue = initialValue;
    }

    virtual ~BSTAnimationGraphDataChannel();
};

typedef BSTAnimationGraphDataChannel<Actor, float, ActorWardHealthChannel> WardHealthChannel;
static_assert(sizeof(WardHealthChannel) == 0x28, "Ward health channel layout");

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* object;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U>
    uint32_t Add(U value);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class ReferenceEffect {
public:
    virtual ~ReferenceEffect();

protected:
    uint8_t precedingFields[0x30];
    BSPointerHandle<TESObjectREFR> hTarget;
    uint8_t followingFields[0xc];
};

class SimpleAnimationGraphManagerHolder {
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel>>& arChannelA);
    uint8_t holderData[0x10];
};

class ModelReferenceEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder {
    bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel>>& arChannelA) override;
};

// src: PC_PDB_2019 0x140c76300
bool ModelReferenceEffect::CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel>>& arChannelA)
{
    MemoryContextScope context(0x5c);
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);

    if (TESObjectREFR* target = sptarget.get()) {
        Actor* actor = target->GetFormType() == TESForm::kActor ? static_cast<Actor*>(target) : nullptr;
        if (actor)
            arChannelA.Add(new WardHealthChannel(DAT_1458d5170, actor, 0.0f));
    }
    return true;
}
}   // namespace f4m_140c76300
