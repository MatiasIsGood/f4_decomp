// src/f4staging/f4blk_140bf0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include <intrin.h>

// @f4 0x140bf2130
namespace f4m_140bf2130 {
class Actor;
class HandleManager;

// src: PC_PDB_2019 NiPointer (reference-counted smart pointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    // Q14: no destructor declared; CheckAndSetItemForPlacement releases its reference explicitly.
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& arHandle, NiPointer<T>& arSmartPointer);
};

class WorkshopMenu
{
public:
    void CheckAndSetItemForPlacement();
};

namespace Workshop
{
    // src: PC_PDB_2019 Workshop::WorkshopMenuNode
    class WorkshopMenuNode
    {
    public:
        char pad00[0x28];
        TESForm* pForm;   // +0x28
    };

    // src: PC_PDB_2019 Workshop::ContextData
    struct ContextData
    {
        ContextData(const Actor& arActor);
        char pad00[0x30];
    };

    WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int& auiColumn);
    bool HasActiveEditItem();
    bool CanScrapPlacementRef(bool abFlag);
    float GetBudgetFraction();
    bool GetAvailableCount(unsigned int& auiCount, unsigned int auiRow, unsigned int auiColumn);
    void ToggleEditMode(const ContextData& arContext);
}

extern unsigned short DAT_1458df5dc;
extern Actor* DAT_145aa4388;
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > DAT_1458df96c;
extern bool DAT_1436dba81;
extern const float DAT_142c48d60;

// src: PC_PDB_2019 0x140bf2130
void WorkshopMenu::CheckAndSetItemForPlacement()
{
    unsigned int uicolumn = 0;
    Workshop::WorkshopMenuNode* pNode = Workshop::GetSelectedWorkshopMenuNode(DAT_1458df5dc, uicolumn);
    if (Workshop::HasActiveEditItem() && !Workshop::CanScrapPlacementRef(true))
        return;
    if (pNode && pNode->pForm && !(Workshop::GetBudgetFraction() >= DAT_142c48d60))
    {
        Workshop::ContextData workshopContext(*DAT_145aa4388);
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458df96c, spref);
        unsigned int uiCount;
        unsigned int uiAvailable = !Workshop::GetAvailableCount(uiCount, DAT_1458df5dc, uicolumn) ? 0 : uiCount;
        // Q14: the reference is released by hand from a register copy. The game keeps the pointer in a
        // nonvolatile register across the calls and never reloads spref (likely whole-program knowledge
        // that the callees do not write it); an inline NiPointer destructor here reloads it from the stack.
        TESObjectREFR* pRef = spref;
        bool bKeep = uiAvailable ? (pRef && Workshop::HasActiveEditItem()) : DAT_1436dba81;
        if (!bKeep)
            Workshop::ToggleEditMode(workshopContext);
        if (pRef)
            pRef->DecRefCount();
    }
}
}   // namespace f4m_140bf2130

// @f4 0x140bf2f50
namespace f4m_140bf2f50 {
class WorkshopMenu;

int FUN_140bf2f50(const WorkshopMenu*)
{
    return 0;
}
}   // namespace f4m_140bf2f50

// @f4 0x140bf2f60
namespace f4m_140bf2f60 {
class Actor;
class TESForm {
protected:
    const void* vtable;
    const void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
protected:
    void DeleteThis() { vtable->deleteThis(this); }

    struct VTable {
        void* destructor;
        void (*deleteThis)(NiRefObject*);
    };
    const VTable* vtable;
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    const Actor* AsActor() const;
    bool IsDead(bool includeDying) const { return static_cast<const VTable*>(TESForm::vtable)->isDead(this, includeDying); }
    bool IsSpline() const;

private:
    struct VTable {
        void* precedingMethods[0x600 / sizeof(void*)];
        bool (*isDead)(const TESObjectREFR*, bool);
    };
};

class Actor : public TESObjectREFR {};
inline const Actor* TESObjectREFR::AsActor() const
{
    return formType == 0x41 ? static_cast<const Actor*>(this) : nullptr;
}

template <class T> class NiPointer {
public:
    NiPointer() : pointer(nullptr) {}
    T* get() const { return pointer; }

private:
    T* pointer;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
    uint32_t value;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& result);
};

struct PickRefUpdateEvent {
    ObjectRefHandle pickedRef;
    bool referenceChanged;
    bool pickupRangeChanged;
    bool placementReferenceChanged;
};

enum BSEventNotifyControl { kContinue };
template <class T> class BSTEventSource;
template <class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T&, BSTEventSource<T>*) = 0;
};

class GameMenuBase {
public:
    virtual ~GameMenuBase();

private:
    char menuState[0xe8];
};

class WorkshopMenu : public GameMenuBase, public BSTEventSink<PickRefUpdateEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const PickRefUpdateEvent& event, BSTEventSource<PickRefUpdateEvent>* source);

private:
    char workshopState[0x42f - 0xf8];
    bool powerConnectionContext;
};

class BSFixedString;
enum UI_MESSAGE_TYPE { kUpdate = 6 };
class BSUIMessageData {
public:
    static void SendUIStringMessage(const BSFixedString& menuName, UI_MESSAGE_TYPE message, const BSFixedString& data);
};

namespace InterfaceStrings {
const BSFixedString& QWorkshopMenu();
}
namespace PowerUtils {
bool ItemIsPowerConnection(const TESObjectREFR& reference);
}
namespace Workshop {
const Actor* IsTurret(const TESObjectREFR* reference);
}
namespace UserEvents {
enum INPUT_CONTEXT_ID { kWorkshopPower = 0x14 };
}
class ControlMap {
public:
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID context);
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID context);
};

extern "C" ObjectRefHandle DAT_1458df96c;
extern "C" BSFixedString DAT_145a69158; // src: STRING "Update Buttons"
extern "C" ControlMap* DAT_1459da210;

// src: PC_PDB_2019 0x140bf2f60
BSEventNotifyControl WorkshopMenu::ProcessEvent(const PickRefUpdateEvent& event, BSTEventSource<PickRefUpdateEvent>*)
{
    NiPointer<TESObjectREFR> pickedRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458df96c, pickedRef);
    TESObjectREFR* reference = pickedRef.get();
    if (event.referenceChanged || event.pickupRangeChanged || event.placementReferenceChanged) {
        if (!reference || !reference->AsActor() || !reference->IsDead(false) || Workshop::IsTurret(reference))
            BSUIMessageData::SendUIStringMessage(InterfaceStrings::QWorkshopMenu(), kUpdate, DAT_145a69158);
    }

    const bool powerConnection = reference && (PowerUtils::ItemIsPowerConnection(*reference) || reference->IsSpline());
    if (event.referenceChanged && powerConnectionContext != powerConnection) {
        DAT_1459da210->PopInputContext(UserEvents::kWorkshopPower);
        if (powerConnection)
            DAT_1459da210->PushInputContext(UserEvents::kWorkshopPower);
        powerConnectionContext = powerConnection;
    }
    if (reference)
        reference->DecRefCount();
    return kContinue;
}
}   // namespace f4m_140bf2f60
