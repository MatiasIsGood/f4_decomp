// src/f4staging/f4blk_140be0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <new>
#include <memory>
#include "Setting.h"

// @f4 0x140be21c0
namespace f4m_140be21c0 {
// FUN_140be21c0: appends an item to up to three lists while holding the
// object's spin lock.

struct ItemList {
    void* data[3];
};

struct ItemContainer {
    void* vftable;
    ItemList list1;
    ItemList list2;
    ItemList list3;
    BSSpinLock lock;
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t flags);
void FUN_140be1ac0(ItemList* list, void** item);

struct LockGuard {
    BSSpinLock* lock;

    explicit LockGuard(BSSpinLock* value) : lock(value) {
        FUN_1400244d0(lock, 0);
    }

    ~LockGuard() {
        if (lock) {
            lock->Unlock();
        }
    }
};

void FUN_140be21c0(ItemContainer* self, void* item, bool flag1, bool flag2, bool flag3) {
    LockGuard guard(&self->lock);

    void* value = item;

    if (flag1) {
        FUN_140be1ac0(&self->list1, &value);
    }
    if (flag2) {
        FUN_140be1ac0(&self->list2, &value);
    }
    if (flag3) {
        FUN_140be1ac0(&self->list3, &value);
    }
}
}   // namespace f4m_140be21c0

// @f4 0x140be2260
namespace f4m_140be2260 {
// FUN_140be2260: appends an item to up to three lists while holding the
// object's spin lock.

struct ItemList {
    void* data[3];
};

struct ItemContainer {
    void* vftable;
    ItemList list1;
    ItemList list2;
    ItemList list3;
    BSSpinLock lock;
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t flags);
void FUN_140be1710(ItemList* list, void** item);

struct LockGuard {
    BSSpinLock* lock;

    explicit LockGuard(BSSpinLock* value) : lock(value) {
        FUN_1400244d0(lock, 0);
    }

    ~LockGuard() {
        if (lock) {
            lock->Unlock();
        }
    }
};

void FUN_140be2260(ItemContainer* self, void* item, bool flag1, bool flag2, bool flag3) {
    LockGuard guard(&self->lock);

    void* value = item;

    if (flag1) {
        FUN_140be1710(&self->list1, &value);
    }
    if (flag2) {
        FUN_140be1710(&self->list2, &value);
    }
    if (flag3) {
        FUN_140be1710(&self->list3, &value);
    }
}
}   // namespace f4m_140be2260

// @f4 0x140be2440
namespace f4m_140be2440 {
class HandleManager;

namespace ActorSounds {
    void StopAllLoopingFireSounds(const Actor& aActor);
}

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;


template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            if (apObject) apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

struct BSHandleEntry {
    unsigned int uiHandleInfo;
    unsigned int pad04;
    BSHandleRefObject* pObject;
};
extern BSHandleEntry DAT_1438cd030[];

// @f4-second-body 0x140023870
template <>
inline bool BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
    const ActorHandle& arHandle,
    NiPointer<Actor>& arSmartPointer)
{
    unsigned int uiHandle = arHandle.iBits;
    if (uiHandle != 0) {
        unsigned int uiIndex = uiHandle & 0x1fffff;
        unsigned int uiAge = uiHandle & 0x3e00000;
        BSHandleEntry* pEntry = &DAT_1438cd030[uiIndex];
        BSHandleRefObject* pRef = pEntry->pObject;
        Actor* pObj = pRef ? static_cast<Actor*>(pRef) : 0;
        arSmartPointer = pObj;
        unsigned int uiInfo = pEntry->uiHandleInfo;
        if (((uiInfo >> 26) & 1) == 0 || (uiInfo & 0x3e00000) != uiAge || (arSmartPointer->m_uiRefCount >> 11) != uiIndex) {
            arSmartPointer = 0;
        }
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}


class ProcessLists {
public:
    void ForHighProcessArray(struct lambda_ad3e34fb834fad1a6d9eb334b1bca9fe& aVisitor) const;

    void* unk00;
    void* unk08;
    void* unk10;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    ActorHandle hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    unsigned char pad039[3];
    float fSecondsPassedNoProcess;
    BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray;
};


struct lambda_ad3e34fb834fad1a6d9eb334b1bca9fe {
    bool operator()(const ActorHandle& arHandle) const {
        NiPointer<Actor> spActor; BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arHandle, spActor); if (spActor.m_pObject) { ActorSounds::StopAllLoopingFireSounds(*spActor.m_pObject); } return true;
    }
};


// src: PC_PDB_2019 0x140be2440
void ProcessLists::ForHighProcessArray(lambda_ad3e34fb834fad1a6d9eb334b1bca9fe& aVisitor) const {
    bool bContinue = true;
    for (uint32_t i = 0; i < HighActorHandleArray.size && bContinue; ++i) {
        bContinue = aVisitor(static_cast<const ActorHandle*>(HighActorHandleArray.data)[i]);
    }
}
}   // namespace f4m_140be2440

// @f4 0x140be29c0
namespace f4m_140be29c0 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

namespace Scaleform {
namespace GFx {

// A movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateString  src: PC_PDB_2019 (bound name)
    void CreateString(class Value* value, const char* string);
};

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VTC_ManagedBit = 0x40,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;

protected:
    // Leaves the value unset, for the game's GFxValue, whose constructor does not initialise it.  src: reasoned
    // (the game's code stores nothing before passing a new GFxValue to GetChildElement)
    struct NoInit {};
    Value(NoInit) {}
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() : Scaleform::GFx::Value(NoInit()) {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds (0x38 bytes: the value and its display data).  src: PC_PDB_2019 (class name);
// size src: reasoned (BSTSmallArrayHeapAllocator<0x118> holds five)
class BSGFxObject : public GFxValue {
public:
    // The game's heap for its movie objects.  src: reasoned (the allocation in make_unique_ptr)
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

    // Makes a T from the argument and gives it to the pointer.  src: PC_PDB_2019 (bound name)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);

    // BSGFxObject::BSGFxObject  // src: PC_PDB_2019 (bound name)
    BSGFxObject(const Scaleform::GFx::Value& value);
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
    // BSGFxObject::GetMemberFloat  // src: PC_PDB_2019 0x1420f1020
    float GetMemberFloat(const char* name) const;
    // BSGFxObject::GetParentMovie  // src: PC_PDB_2019 (bound name)
    Scaleform::GFx::Movie& GetParentMovie();
    // BSGFxObject::Invoke  src: PC_PDB_2019 (bound name)
    bool Invoke(const char* name, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, uint32_t argCount);

    uint8_t displayData[0x18];
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    // How a display object is created inside its parent.  src: PC_PDB_2019 (struct name); size src: reasoned
    struct DisplayObjectInit {
        uint8_t pad00[0x110];
    };

    // BSGFxDisplayObject::BSGFxDisplayObject  src: PC_PDB_2019 (bound name)
    BSGFxDisplayObject(const Scaleform::GFx::Value& value);
    virtual ~BSGFxDisplayObject();
    // BSGFxDisplayObject::SetText  src: PC_PDB_2019 (bound name)
    bool SetText(const char* text);
    uint8_t pad40[0x10];
};

struct ApplyColorUpdateEvent;
template <class Event> class BSTEventSource;
enum BSEventNotifyControl {
    kContinue = 0,
};

// A receiver of one event type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// The HUD colours.  src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kPlayerSetColor = 3,
    kPowerArmorColorOnly = 4,
    kWarningColor = 5,
    kAltWarningColor = 6,
    kCustomColor = 7,
};

enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
    uint32_t Add(T&& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(static_cast<T&&>(item));
        return index;
    }
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4: shaderFXObjects at +0x90)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    // BSGFxShaderFXTarget::BSGFxShaderFXTarget  // src: PC_PDB_2019 0x1420f1770
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    // src: PC_PDB_2019 (bound name)
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

namespace VATSMenuPrivate {
    // The VATS menu's movie root.  src: PC_PDB_2019 (class name); size src: reasoned (the allocation)
    class VatsMenuObj : public BSGFxShaderFXTarget {
    public:
        // src: PC_PDB_2019 (bound name)
        VatsMenuObj(Scaleform::GFx::Movie& movie);
        virtual ~VatsMenuObj();

        uint8_t padB0[0x1530];
    };
}

// src: PC_PDB_2019 0x140be29c0
template <>
void BSGFxObject::make_unique_ptr<VATSMenuPrivate::VatsMenuObj, Scaleform::GFx::Movie>(
    std::unique_ptr<VATSMenuPrivate::VatsMenuObj>& pointer, Scaleform::GFx::Movie& argument)
{
    pointer = std::unique_ptr<VATSMenuPrivate::VatsMenuObj>(new VATSMenuPrivate::VatsMenuObj(argument));
}
}   // namespace f4m_140be29c0
