// src/f4staging/f4blk_140240000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140248020
namespace f4m_140248020 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

class TESForm;
class BGSKeyword;
class TESObjectREFR;

// A reference's extra data.  src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword, bool abCheckForTemplatedRef) const;
};

// The reference-counted part of a reference.  src: PC_PDB_2019 BSHandleRefObject (base NiRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed object.  src: PC_PDB_2019 TESObjectREFR (BSHandleRefObject at 0x20, data.pObjectReference at 0xe0, pExtraList at 0x100)
class TESObjectREFR {
public:
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    BSHandleRefObject kRefObject;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* pParentCell;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    TESForm* pObjectReference;
    void* unke8;
    void* unkf0;
    void* unkf8;
    ExtraDataList* pExtraList;
};

// Holds a reference to a TESObjectREFR.  src: PC_PDB_2019 NiPointer<TESObjectREFR>
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject) {
            m_pObject->kRefObject.IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->kRefObject.DecRefCount();
        }
    }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// Sent when a reference's destruction stage changes.  src: PC_PDB_2019 (TESDestructionStageChangedEvent)
struct TESDestructionStageChangedEvent {
    NiPointer<TESObjectREFR> hObject;
    uint32_t uiStartingStage;
    uint32_t uiEndingStage;
};

// Sent when a reference is opened or closed.  src: PC_PDB_2019 (TESOpenCloseEvent)
struct TESOpenCloseEvent;
struct TESHarvestEvent {
    struct ItemHarvested;
};
namespace LocationLinked {
struct Event;
}
namespace Bleedout {
struct Event;
}

// The game's task queue.  src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface {
public:
    void QueueProcessWorkshopDestructionEvent(TESObjectREFR& arWorkshop, TESObjectREFR& arItem, bool abNeedsRepair, bool abDestroyed);
};

// The task queue singleton.
extern TaskQueueInterface* DAT_145ac64f0;

// The keyword linking a workshop item to its workshop.
extern BGSKeyword* DAT_1458dff40;

namespace Workshop {

bool ItemNeedsRepair(const TESObjectREFR* apRef);

// Forwards reference events to the workshop of the reference.  src: PC_PDB_2019 (Workshop::WorkshopReferenceEventSink)
class WorkshopReferenceEventSink : public BSTEventSink<TESOpenCloseEvent>,
                                   public BSTEventSink<TESDestructionStageChangedEvent>,
                                   public BSTEventSink<TESHarvestEvent::ItemHarvested>,
                                   public BSTEventSink<LocationLinked::Event>,
                                   public BSTEventSink<Bleedout::Event> {
public:
    virtual BSEventNotifyControl ProcessEvent(const TESDestructionStageChangedEvent& arEvt, BSTEventSource<TESDestructionStageChangedEvent>*);
};

// Queues a destruction event for the workshop when a linked item is destroyed or needs repair.
// src: PC_PDB_2019 0x140248020
BSEventNotifyControl WorkshopReferenceEventSink::ProcessEvent(const TESDestructionStageChangedEvent& arEvt, BSTEventSource<TESDestructionStageChangedEvent>*)
{
    NiPointer<TESObjectREFR> spRef(arEvt.hObject);
    if (spRef) {
        TESObjectREFR* pWorkshop = spRef->pExtraList->GetLinkedRef(DAT_1458dff40, true);
        if (pWorkshop) {
            bool bNeedsRepair = ItemNeedsRepair(spRef);
            bool bDestroyed = arEvt.uiEndingStage == 0 && arEvt.uiStartingStage > 0;
            if (bNeedsRepair || bDestroyed) {
                DAT_145ac64f0->QueueProcessWorkshopDestructionEvent(*pWorkshop, *spRef, bNeedsRepair, bDestroyed);
            }
        }
    }
    return BSEventNotify_Continue;
}

}
}   // namespace f4m_140248020

// @f4 0x1402480d0
namespace f4m_1402480d0 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

class TESForm;
class BGSKeyword;
class TESObjectREFR;

// A reference's extra data.  src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword, bool abCheckForTemplatedRef) const;
};

// The reference-counted part of a reference.  src: PC_PDB_2019 BSHandleRefObject (base NiRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed object.  src: PC_PDB_2019 TESObjectREFR (BSHandleRefObject at 0x20, data.pObjectReference at 0xe0, pExtraList at 0x100)
class TESObjectREFR {
public:
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    BSHandleRefObject kRefObject;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* pParentCell;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    TESForm* pObjectReference;
    void* unke8;
    void* unkf0;
    void* unkf8;
    ExtraDataList* pExtraList;
};

// Holds a reference to a TESObjectREFR.  src: PC_PDB_2019 NiPointer<TESObjectREFR>
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject) {
            m_pObject->kRefObject.IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->kRefObject.DecRefCount();
        }
    }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

struct TESDestructionStageChangedEvent;

// Sent when a reference is opened or closed.  src: PC_PDB_2019 (TESOpenCloseEvent)
struct TESOpenCloseEvent {
    NiPointer<TESObjectREFR> pRef;
    NiPointer<TESObjectREFR> pActiveRef;
    bool bOpened;
};

struct TESHarvestEvent {
    struct ItemHarvested;
};
namespace LocationLinked {
struct Event;
}
namespace Bleedout {
struct Event;
}

// An activator form.  src: PC_PDB_2019 (TESObjectACTI)
class TESObjectACTI {
public:
    static bool IsSwitch(const TESForm* apForm);
};

// The game's task queue.  src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface {
public:
    void QueueProcessWorkshopSwitchEvent(TESObjectREFR& arWorkshop, TESObjectREFR& arSwitch, bool abOpened);
};

// The task queue singleton.
extern TaskQueueInterface* DAT_145ac64f0;

// The keyword linking a workshop item to its workshop.
extern BGSKeyword* DAT_1458dff40;

namespace Workshop {

bool ItemNeedsRepair(const TESObjectREFR* apRef);

// Forwards reference events to the workshop of the reference.  src: PC_PDB_2019 (Workshop::WorkshopReferenceEventSink)
class WorkshopReferenceEventSink : public BSTEventSink<TESOpenCloseEvent>,
                                   public BSTEventSink<TESDestructionStageChangedEvent>,
                                   public BSTEventSink<TESHarvestEvent::ItemHarvested>,
                                   public BSTEventSink<LocationLinked::Event>,
                                   public BSTEventSink<Bleedout::Event> {
public:
    virtual BSEventNotifyControl ProcessEvent(const TESOpenCloseEvent& arEvt, BSTEventSource<TESOpenCloseEvent>*);
};

// Queues a switch event for the workshop when a linked switch that needs no repair is opened or closed.
// src: PC_PDB_2019 0x1402480d0
BSEventNotifyControl WorkshopReferenceEventSink::ProcessEvent(const TESOpenCloseEvent& arEvt, BSTEventSource<TESOpenCloseEvent>*)
{
    NiPointer<TESObjectREFR> spRef(arEvt.pRef);
    if (arEvt.pRef) {
        TESObjectREFR* pWorkshop = arEvt.pRef->pExtraList->GetLinkedRef(DAT_1458dff40, true);
        if (pWorkshop && TESObjectACTI::IsSwitch(arEvt.pRef->pObjectReference) && !ItemNeedsRepair(arEvt.pRef)) {
            DAT_145ac64f0->QueueProcessWorkshopSwitchEvent(*pWorkshop, *spRef, arEvt.bOpened);
        }
    }
    return BSEventNotify_Continue;
}

}
}   // namespace f4m_1402480d0
