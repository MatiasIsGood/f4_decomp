// src/f4staging/f4blk_140b70000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140b7a8a0
namespace f4m_140b7a8a0 {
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
protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void FUN_141b10d00(BSTArrayBase* array);

// The count of an object that is shared.  src: PC_PDB_2019 (struct name)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    long uiRefCount;
};
// A counted pointer.  src: PC_PDB_2019 (class name); layout src: reasoned
template <class T>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject) {
            _InterlockedIncrement(&pObject->uiRefCount);
        }
    }
    T* pObject;
};
// A dynamic array on the heap.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray {
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    // Adds an element made from a value.  src: reasoned
    template <class V>
    void PushBack(V aValue)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t uiIndex = base.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (uiIndex != uint32_t(-1)) {
            new (static_cast<T*>(allocator.data) + uiIndex) T(aValue);
        }
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A dynamic array with room for N elements in place.  src: PC_PDB_2019 (class name); layout src: reasoned
template <class T, unsigned int N>
class BSTSmallArray {
public:
    BSTSmallArray() : uiCapacityAndLocal(0x80000000) { FUN_141b10d00(&base); }
    uint32_t uiCapacityAndLocal;
    uint32_t uiPad04;
    union {
        T* pData;
        uint8_t kLocal[N * sizeof(T)];
    };
    BSTArrayBase base;
};

// Something the multi-activate prompt asks about.  src: PC_PDB_2019 (class name and bases)
class IMultiActivateUser : public BSIntrusiveRefCounted {
public:
    virtual ~IMultiActivateUser() {}
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
};
// The listener for the activate choices.  src: PC_PDB_2019 (class name and bases); layout src: reasoned
class ActivateChoiceListener : public IMultiActivateUser {
public:
    ActivateChoiceListener() : uiChoice(0) {}
    virtual ~ActivateChoiceListener();
    BSTSmallArray<uint32_t, 8> kChoices;   // +10
    uint32_t uiChoice;                     // +40
};
// The listener for the companion choices.  src: PC_PDB_2019 (class name and bases); layout src: reasoned
class CompanionListener : public IMultiActivateUser {
public:
    // src: PC_PDB_2019 (bound name)
    CompanionListener();
    uint8_t pad10[0x20];
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    void RegisterSink(BSTEventSink<Event>* sink);
};
class MenuOpenCloseEvent;
struct PickRefUpdateEvent;
class MultiActivateUseRolloverEvent;
// The menus.  src: PC_PDB_2019 (class name); layout src: reasoned
class UI {
public:
    uint8_t pad00[0x18];
    BSTEventSource<MenuOpenCloseEvent> kMenuOpenCloseSource;   // +18
};
extern UI* DAT_1458d0898;
// Keeps the latest value of an event and sends it to whoever asks.  src: PC_PDB_2019 (class name)
template <class T>
class BSTValueEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSource();
    uint64_t pad00[3];
};

// A lock that many readers or one writer can hold.  src: PC_PDB_2019 (class name); layout src: reasoned
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound name)
    BSReadWriteLock();
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// The singleton base that keeps its instance in a static.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSingletonSDM {
public:
    BSTSingletonSDM() { DAT_145a65b00 = static_cast<T*>(this); }
    // src: reasoned
    bool bUnk00;
    // The instance.  src: reasoned
    static T* DAT_145a65b00;
};

// Asks the listeners when one activation can do several things.  src: PC_PDB_2019 (class name, bases, field names
// and types)
class MultiActivateManager : public BSTSingletonSDM<MultiActivateManager>, public BSTEventSink<MenuOpenCloseEvent>,
    public BSTEventSink<PickRefUpdateEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    MultiActivateManager();

    // One button of the prompt.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct ButtonInfo {
        uint64_t pad00[4];
    };

    BSReadWriteLock RWLock;                                                // +14
    BSTArray<BSTSmartPointer<IMultiActivateUser> > UsersList;             // +20
    BSTSmallArray<ButtonInfo, 4> ButtonsDataA;                             // +38
    BSTValueEventSource<MultiActivateUseRolloverEvent> UseRollover;       // +C8
    bool ButtonsActive;                                                    // +E0
    bool ButtonsDirty;                                                     // +E1
};

// Registers for menu events and adds the activate-choice and companion listeners.  src: PC_PDB_2019 0x140b7a8a0
MultiActivateManager::MultiActivateManager() : ButtonsActive(false), ButtonsDirty(false)
{
    DAT_1458d0898->kMenuOpenCloseSource.RegisterSink(this);
    UsersList.PushBack(static_cast<IMultiActivateUser*>(new ActivateChoiceListener));
    UsersList.PushBack(static_cast<IMultiActivateUser*>(new CompanionListener));
}
}   // namespace f4m_140b7a8a0

// @f4 0x140b7aaa0
namespace f4m_140b7aaa0 {
void FUN_141b10fc0(BSTArrayBase* pBase);

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t capacityAndFlags;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetData()
    {
        return (capacityAndFlags & 0x80000000) ? (void*)local : heap;
    }

    union
    {
        void* heap;
        char local[N];
    };
};

template <class T, class Allocator>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.GetData())
        {
            DestructItems(0, base.size);
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    __forceinline void clear()
    {
        T* pItems = (T*)allocator.data;
        if (pItems)
        {
            uint32_t uiCount = base.size;
            for (uint32_t i = 0; i < uiCount; i++)
                pItems[i].~T();
            allocator.Deallocate();
            base.size = 0;
        }
    }

    Allocator allocator;
    BSTArrayBase base;

private:
    void DestructItems(uint32_t uiStart, uint32_t uiCount);
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> >
{
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pTemp = pPtr;
        if (pTemp)
        {
            if (pTemp->DecRef() == 0)
                delete pTemp;
        }
    }

    T* pPtr;
};

class IMultiActivateUser
{
public:
    virtual ~IMultiActivateUser();

    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

typedef BSTSmartPointer<IMultiActivateUser, BSTSmartPointerIntrusiveRefCount> MultiActivateUserPtr;

template <>
BSTArray<MultiActivateUserPtr, BSTArrayHeapAllocator>::~BSTArray();

template <class Event>
class BSTEventSource;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource) = 0;
};

template <class Event>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* apSink);

    char sourceState[0x58];
};

class MenuOpenCloseEvent;
struct PickRefUpdateEvent;

class UI
{
public:
    char uiState[0x18];
    BSTEventSource<MenuOpenCloseEvent> MenuOpenCloseSource;
};

class PickRefEventOwner
{
public:
    char ownerState[0x5d0];
    BSTEventSource<PickRefUpdateEvent> PickRefUpdateSource;
};

extern UI* DAT_1458d0898;
extern PickRefEventOwner* DAT_145aa4388;

class EventSource_140b7cc40
{
public:
    ~EventSource_140b7cc40();

    char sourceState[0x18];
};

struct BSReadWriteLock
{
    uint32_t writerThread;
    uint32_t lock;
};

class MultiActivateManager;
extern MultiActivateManager* DAT_145a65b00;

struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T>
struct BSTSingletonSDMBase
{
};

template <class T, class Op>
class BSTSingletonSDM : public BSTSingletonSDMBase<T>, public Op
{
public:
    ~BSTSingletonSDM() { DAT_145a65b00 = 0; }
};

class MultiActivateManager :
    public BSTSingletonSDM<MultiActivateManager, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSink<MenuOpenCloseEvent>,
    public BSTEventSink<PickRefUpdateEvent>
{
public:
    struct ButtonInfo
    {
        char buttonState[0x20];
    };

    virtual ~MultiActivateManager();
    virtual int ProcessEvent(const MenuOpenCloseEvent& arEvent, BSTEventSource<MenuOpenCloseEvent>* apSource);
    virtual int ProcessEvent(const PickRefUpdateEvent& arEvent, BSTEventSource<PickRefUpdateEvent>* apSource);

    BSReadWriteLock RWLock;
    BSTArray<MultiActivateUserPtr, BSTArrayHeapAllocator> UsersList;
    BSTSmallArray<ButtonInfo, 4> ButtonsDataA;
    EventSource_140b7cc40 UseRollover;
    bool ButtonsActive;
    bool ButtonsDirty;
};

// src: PC_PDB_2019 0x140b7aaa0
MultiActivateManager::~MultiActivateManager()
{
    UsersList.clear();

    UI* pUI = DAT_1458d0898;
    if (pUI)
        pUI->MenuOpenCloseSource.UnregisterSink(this);

    PickRefEventOwner* pOwner = DAT_145aa4388;
    if (pOwner)
        pOwner->PickRefUpdateSource.UnregisterSink(this);
}
}   // namespace f4m_140b7aaa0
