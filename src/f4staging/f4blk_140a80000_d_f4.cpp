// src/f4staging/f4blk_140a80000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include "BSSpinLock.h"
#include <new>
#include <type_traits>

// @f4 0x140a8d4c0
namespace f4m_140a8d4c0 {
// src: PC_PDB_2019 0x140a8d4c0
// Game/Interface/HUD/HUDQuickContainer.cpp: BSGFxObject::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    enum ValueTypeControl
    {
        VTC_ManagedBit = 0x40
    };

    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* val, void* pobj);
    };

    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = 0;
    }

    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    unsigned int Type;
    void* mValue;
    void* DataAux;
};
}
}

class BSGFxFunctionBase;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();
};

// Keeps the function handlers registered for a Scaleform object alive.
class UsesBSGFXFunctionHandler
{
public:
    BSTArray<std::unique_ptr<BSGFxFunctionBase>, BSTArrayHeapAllocator> kFunctionHandlers;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler
{
};

void* FUN_140a8d4c0(BSGFxObject* pObject, unsigned int uiFlags)
{
    pObject->~BSGFxObject();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pObject, false);
    return pObject;
}
}   // namespace f4m_140a8d4c0

// @f4 0x140a8dc10
namespace f4m_140a8dc10 {
template <class T>
class BSTOptional {
public:
    BSTOptional() : bHasValue(false) {}
    BSTOptional(const BSTOptional& arOther) : bHasValue(false)
    {
        if (arOther.bHasValue) {
            new (static_cast<void*>(acStorage)) T(arOther.Get());
            bHasValue = true;
        }
    }
    ~BSTOptional() { Reset(); }

    const T& Get() const { return *reinterpret_cast<const T*>(acStorage); }
    T& Get() { return *reinterpret_cast<T*>(acStorage); }
    void Reset()
    {
        if (bHasValue) {
            Get().~T();
            bHasValue = false;
        }
    }

    typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type acStorage[1];
    bool bHasValue;
};

void FUN_140a8c770(void* apArray);

class QuickContainerItemArray {
public:
    ~QuickContainerItemArray() { FUN_140a8c770(this); }

    uint64_t auiData[0x12];
};

class BSFixedString {
public:
    ~BSFixedString();

    void* pData;
};

class BSFixedStringCS {
public:
    ~BSFixedStringCS();

    void* pData;
};

struct CopyObject {
    CopyObject(const CopyObject& arOther);

    QuickContainerItemArray kItems;   // +0x00
    BSFixedStringCS kString90;
    BSFixedString kString98;
    BSFixedStringCS kStringA0;
    uint64_t uiDataA8;
    uint64_t uiDataB0;
};

class QuickContainerStateEvent {
public:
    CopyObject kData;
};

enum CopyEventDataAction {
    kCopyEventData_ClearChanged = 1,
    kCopyEventData_ClearEvent = 2
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    class BSTEventValueData {
    public:
        BSTEventValueData(const BSTOptional<Event>& arEvent, bool abChanged) : optEvent(arEvent), bChanged(abChanged) {}

        BSTOptional<Event> optEvent;
        bool bChanged;
    };

    BSTEventValueData CopyEventData(CopyEventDataAction aeAction);

    BSTEventValueData kEventData;
    BSSpinLock kLock;
};

// src: shared symbols (mangled name)
template <>
BSTValueEventSink<QuickContainerStateEvent>::BSTEventValueData BSTValueEventSink<QuickContainerStateEvent>::CopyEventData(CopyEventDataAction aeAction)
{
    BSAutoLock<BSSpinLock> kAutoLock(kLock);
    BSTEventValueData kData(kEventData);
    if (0 != (aeAction & kCopyEventData_ClearChanged))
        kEventData.bChanged = false;
    if (0 != (aeAction & kCopyEventData_ClearEvent))
        kEventData.optEvent.Reset();
    return kData;
}
}   // namespace f4m_140a8dc10
