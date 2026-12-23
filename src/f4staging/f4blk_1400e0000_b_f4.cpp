// src/f4staging/f4blk_1400e0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1400ebb00
namespace f4m_1400ebb00 {
class HandleManager;
class TESObjectCELL;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool Is3DCritical() const;              // src: PC_PDB_2019 0x1403f6d20

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0   // src: reasoned name (the value given to references whose 3D is critical)
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    // src: PC_PDB_2019 0x1400f8b00
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPoint);
};

// The game's TES singleton.
extern TES* DAT_145aa4288;     // src: reasoned name (the TES singleton)

// src: RTTI (QueuedReference; its IOTask base, which owns the virtual functions, the count and the priority, is
// folded in)
// src: reasoned name (the priority is a byte at 0f, changed through virtual slot 7)
class QueuedReference
{
public:
    virtual ~QueuedReference();                             // 00
    virtual void Unk01();                                   // 01
    virtual void Unk02();                                   // 02
    virtual void Unk03();                                   // 03
    virtual void Unk04();                                   // 04
    virtual void Unk05();                                   // 05
    virtual void Unk06();                                   // 06
    virtual void SetPriority(IO_TASK_PRIORITY aePriority);  // 07

    long m_uiRefCount;          // 08
    uint8_t state;              // 0c
    uint8_t unk0d;              // 0d
    uint8_t unk0e;              // 0e
    uint8_t priority;           // 0f
};

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
enum ForEachResult
{
    Continue = 1                // src: reasoned name (go on with the next element)
};
}

namespace
{
// src: PC_PDB_2019 (`anonymous namespace'::PriorityUpdater: holds the cell whose references are critical)
struct PriorityUpdater
{
    const TESObjectCELL* pCell;     // 00

    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& ahRef,
                                          const NiPointer<QueuedReference>& aspQueuedRef) const;
};
}

// src: PC_PDB_2019 0x1400ebb00
BSContainer::ForEachResult PriorityUpdater::operator()(const BSPointerHandle<TESObjectREFR>& ahRef,
                                                       const NiPointer<QueuedReference>& aspQueuedRef) const
{
    // Q14: the result is declared and set to the top priority before the lookup; declared after the cell is
    // read (or inside the branch) the zero and the cell trade their saved registers.
    IO_TASK_PRIORITY ePriority = IO_TASK_PRIORITY_CRITICAL;
    // Look the queued reference up by its handle.
    // Q14: the lookup fills a plain pointer and a second holder takes over the release; the cell is read from
    // the plain pointer before that holder is declared. With the holder declared first (or one holder handed
    // straight to the lookup) the null reference skips straight to the end, and the code differs from the game's.
    NiPointer<TESObjectREFR> pref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, pref);
    TESObjectCELL* pRefCell = pref ? pref->parentCell : 0;
    BSScopedHandleRef<TESObjectREFR> spref(pref);
    if (pRefCell) {
        IO_TASK_PRIORITY eOldPriority = (IO_TASK_PRIORITY)aspQueuedRef->priority;
        // A reference in the updater's cell whose 3D is critical keeps the top priority; any other one gets
        // the priority of its cell.
        if (pRefCell != pCell || !spref->Is3DCritical())
            ePriority = DAT_145aa4288->GetCellPriority(pRefCell, 0);
        // Requeue the entry only when its priority changes.
        if (eOldPriority != ePriority)
            aspQueuedRef->SetPriority(ePriority);
    }
    return BSContainer::Continue;
}
}   // namespace f4m_1400ebb00
