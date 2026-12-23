// src/f4staging/f4blk_140120000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x140121000
namespace f4m_140121000 {
class TESForm;

void FUN_140152bc0(TESForm* form);

class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : static_cast<TESForm**>(data); }
    TESForm** end() const { return empty() ? 0 : static_cast<TESForm**>(data) + size; }
};

class TESDataHandler {
public:
    void ForEachFormOfType(int32_t formType);

    uint64_t unk00;
    uint64_t unk08;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t unk60;
    BSTFormArray formArrays[159];
};

void TESDataHandler::ForEachFormOfType(int32_t formType)
{
    BSTFormArray& forms = formArrays[formType];
    for (TESForm* form : forms) {
        if (form) {
            FUN_140152bc0(form);
        }
    }
}
}   // namespace f4m_140121000

// @f4 0x140121060
namespace f4m_140121060 {
class TESForm;

int FUN_14011e970(void* visitor, TESForm* form);

// An engine array of form pointers: the heap block, then the element count.  src: modding community (layout)
class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : static_cast<TESForm**>(data); }
    TESForm** end() const { return empty() ? 0 : static_cast<TESForm**>(data) + size; }
};

// The game's form tables, one array per form type from offset 0x68.  src: modding community (layout)
class TESDataHandler {
public:
    void ForEachFormOfType(int32_t formType, void* visitor);

    uint64_t unk00;
    uint64_t unk08;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t unk60;
    BSTFormArray formArrays[159];
};

// Hands every form of one type to the visitor until it returns 0.  src: reasoned name
void TESDataHandler::ForEachFormOfType(int32_t formType, void* visitor)
{
    BSTFormArray& forms = formArrays[formType];
    for (TESForm* form : forms) {
        if (form && !FUN_14011e970(visitor, form)) {
            break;
        }
    }
}
}   // namespace f4m_140121060

// @f4 0x1401210d0
namespace f4m_1401210d0 {
class TESForm;

void FUN_14058ca40(TESForm* form);

class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : static_cast<TESForm**>(data); }
    TESForm** end() const { return empty() ? 0 : static_cast<TESForm**>(data) + size; }
};

class TESDataHandler {
public:
    void FUN_1401210d0(int32_t formType);

    uint64_t unk00;
    uint64_t unk08;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t unk60;
    BSTFormArray formArrays[159];
};

void TESDataHandler::FUN_1401210d0(int32_t formType)
{
    BSTFormArray& forms = formArrays[formType];
    for (TESForm* form : forms) {
        if (form) {
            FUN_14058ca40(form);
        }
    }
}
}   // namespace f4m_1401210d0

// @f4 0x140121130
namespace f4m_140121130 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI; layout src: modding community (TESForm, form type at +0x1a)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
};

// A race.  src: RTTI
class TESRace : public TESForm {
public:
    // TESRace::InitializeRootBehaviorGraphNames  // src: modding community (Buffout 4 PDB)
    void FUN_140603780();
};

// Form types.  src: modding community (CommonLibF4 ENUM_FORM_ID values)
enum ENUM_FORM_ID {
    kRACE = 0x11
};

// The game's form tables.  src: RTTI; layout src: reasoned (one array of forms per form type at +0x68)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfType<_lambda_b0b98d4494840ff10f6dcd650f0df788_>  // src: modding community
    // (Buffout 4 PDB)
    template <class F>
    void FUN_140121130(ENUM_FORM_ID type, F& functor);

    uint8_t pad00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> formArrays[0x9f];
};

// _lambda_b0b98d4494840ff10f6dcd650f0df788_: sets up the behavior graph names of each race (its type has no name in
// C++).
struct InitRacesB0b98d44 {
    BSContainer::ForEachResult operator()(TESForm* form)
    {
        if (form && form->formType == kRACE) {
            static_cast<TESRace*>(form)->FUN_140603780();
        }
        return BSContainer::kContinue;
    }
};

// Calls the lambda on each form of one type until it says to stop.
template <>
void TESDataHandler::FUN_140121130<InitRacesB0b98d44>(ENUM_FORM_ID type, InitRacesB0b98d44& functor)
{
    for (TESForm*& form : formArrays[type]) {
        if (functor(form) != BSContainer::kContinue) {
            break;
        }
    }
}
}   // namespace f4m_140121130

// @f4 0x140121190
namespace f4m_140121190 {
class TESForm;

void FUN_1405e07d0(TESForm* form);

class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : static_cast<TESForm**>(data); }
    TESForm** end() const { return empty() ? 0 : static_cast<TESForm**>(data) + size; }
};

class TESDataHandler {
public:
    void FUN_140121190(int32_t formType);

    uint64_t unk00;
    uint64_t unk08;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t unk60;
    BSTFormArray formArrays[159];
};

void TESDataHandler::FUN_140121190(int32_t formType)
{
    BSTFormArray& forms = formArrays[formType];
    for (TESForm* form : forms) {
        if (form) {
            FUN_1405e07d0(form);
        }
    }
}
}   // namespace f4m_140121190

// @f4 0x1401211f0
namespace f4m_1401211f0 {
struct QueuedItem;
struct ItemList;
struct EventSource;
struct EventManager;

// BSSpinLock (public modding-community layout).
struct SpinLock
{
    uint32_t owningThread;
    uint32_t lockCount;
};

// Shared pending-item storage guarded by its own lock.
struct PendingData
{
    uint8_t headerData[0x58];
    uint8_t list[0x20];  // 0x58
    SpinLock lock;       // 0x78
};

struct PendingOwner
{
    uint8_t headerData[0xf8];
    PendingData* pending;  // 0xf8
};

// The event handed to the manager when there is no pending storage.
struct ItemEvent
{
    EventSource* source;
    QueuedItem* item;
};

void FUN_141b10930(SpinLock* lock);
void FUN_141b10bf0(SpinLock* lock);
void FUN_140120680(ItemList* list, QueuedItem* item);
EventManager* FUN_1404011f0();
EventSource* FUN_1401a5f80();
void FUN_140120d30(EventManager* manager, ItemEvent* event);

// Queues item on the owner's pending storage, or reports it to the event manager when there is none.
void FUN_1401211f0(PendingOwner* owner, QueuedItem* item, bool silent)
{
    PendingData* pending = owner->pending;
    if (pending)
    {
        SpinLock* lock = &pending->lock;
        FUN_141b10930(lock);
        FUN_140120680(reinterpret_cast<ItemList*>(pending->list), item);
        if (lock)  // auto-lock release: unlocks only a lock it holds
            FUN_141b10bf0(lock);
    }
    else if (!silent)
    {
        EventManager* manager = FUN_1404011f0();
        if (manager)
        {
            ItemEvent event = { FUN_1401a5f80(), item };
            FUN_140120d30(manager, &event);
        }
    }
}
}   // namespace f4m_1401211f0

// @f4 0x140121280
namespace f4m_140121280 {
// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, layouts)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (the virtual destructor)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (base, the cell states, cCellState, GetAttached, AddObstaclesAndDoors); a private stand-in until
// include/ has it
class TESObjectCELL : public TESForm
{
public:
    enum CELL_STATE
    {
        CS_NOTLOADED = 0,
        CS_UNLOADING = 1,
        CS_LOADINGDATA = 2,
        CS_LOADING = 3,
        CS_LOADED = 4,
        CS_DETACHING = 5,
        CS_ATTACHQUEUED = 6,
        CS_ATTACHING = 7,
        CS_ATTACHED = 8
    };

    bool GetAttached() const { return cCellState == CS_ATTACHED; }
    void AddObstaclesAndDoors();

private:
    uint8_t unknown020[0x24];
    unsigned char cCellState;
};

namespace
{
// src: PDB 1.10.155 (the call operator with its parameter): adds the obstacles and doors of every loaded cell
struct ObstacleAdder
{
    BSContainer::ForEachResult operator()(TESObjectCELL& arCell) const
    {
        arCell.AddObstaclesAndDoors();
        return BSContainer::Continue;
    }
};
}

// src: PDB 1.10.155; ForEachAttachedCell's instance over ObstacleAdder has no map name and is declared under its
// placeholder
class GridCellArray
{
public:
    // GridCellArray::ForEachAttachedCell<ObstacleAdder> (src: PDB 1.10.155)
    BSContainer::ForEachResult FUN_1401207a0(const ObstacleAdder& arFunctor, TESObjectCELL* apStartCell);
};

// src: PDB 1.10.155 (the virtual destructor)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

namespace BSResource
{
namespace Archive2
{
struct StreamOpenedEvent;
}
}

class PositionPlayerEvent;

// src: PDB 1.10.155 (bases, pGridCellA, pInteriorCell, GetSkyCell, GetInterior, ForEachLoadedCell with its
// parameters); a private stand-in until include/ has it
class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent>
{
public:
    TESObjectCELL* GetSkyCell() const;
    TESObjectCELL* GetInterior() const { return pInteriorCell; }

    template <class Func>
    BSContainer::ForEachResult ForEachLoadedCell(const Func& arFunc, TESObjectCELL* apStartCell) const;

private:
    uint8_t unknown010[0x8];
    GridCellArray* pGridCellA;
    uint8_t unknown020[0x38];
    TESObjectCELL* pInteriorCell;
    uint8_t unknown060[0xD8];
};

// tes (src: PDB 1.10.155), the game's TES instance: a global the shared map does not name, read through its
// placeholder
extern TES* DAT_145aa4288;

// The instance is written as its explicit specialization; the body is the template's: the interior cell when one is
// loaded, else every attached cell of the grid and then the sky cell when it is attached, passed to the functor while
// it answers Continue.
template <>
BSContainer::ForEachResult TES::ForEachLoadedCell<ObstacleAdder>(const ObstacleAdder& arFunc,
                                                                  TESObjectCELL* apStartCell) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pinterior = DAT_145aa4288->GetInterior();
    if (pinterior)
    {
        result = arFunc(*pinterior);
    }
    else
    {
        result = pGridCellA->FUN_1401207a0(arFunc, apStartCell);
        if (result == BSContainer::Continue)
        {
            TESObjectCELL* psky = GetSkyCell();
            if (psky && psky->GetAttached())
                result = arFunc(*psky);
        }
    }
    return result;
}
}   // namespace f4m_140121280

// @f4 0x140121300
namespace f4m_140121300 {
// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, layouts)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (the virtual destructor)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (base, the cell states, cCellState, GetAttached, RemoveObstaclesAndDoors); a private stand-in until
// include/ has it
class TESObjectCELL : public TESForm
{
public:
    enum CELL_STATE
    {
        CS_NOTLOADED = 0,
        CS_UNLOADING = 1,
        CS_LOADINGDATA = 2,
        CS_LOADING = 3,
        CS_LOADED = 4,
        CS_DETACHING = 5,
        CS_ATTACHQUEUED = 6,
        CS_ATTACHING = 7,
        CS_ATTACHED = 8
    };

    bool GetAttached() const { return cCellState == CS_ATTACHED; }
    void RemoveObstaclesAndDoors();

private:
    uint8_t unknown020[0x24];
    unsigned char cCellState;
};

namespace
{
// src: PDB 1.10.155 (the call operator with its parameter): removes the obstacles and doors of every loaded cell
struct ObstacleRemover
{
    BSContainer::ForEachResult operator()(TESObjectCELL& arCell) const
    {
        arCell.RemoveObstaclesAndDoors();
        return BSContainer::Continue;
    }
};
}

// src: PDB 1.10.155; ForEachAttachedCell's instance over ObstacleRemover has no map name and is declared under its
// placeholder
class GridCellArray
{
public:
    // GridCellArray::ForEachAttachedCell<ObstacleRemover> (src: PDB 1.10.155)
    BSContainer::ForEachResult FUN_140120830(const ObstacleRemover& arFunctor, TESObjectCELL* apStartCell);
};

// src: PDB 1.10.155 (the virtual destructor)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

namespace BSResource
{
namespace Archive2
{
struct StreamOpenedEvent;
}
}

class PositionPlayerEvent;

// src: PDB 1.10.155 (bases, pGridCellA, pInteriorCell, GetSkyCell, GetInterior, ForEachLoadedCell with its
// parameters); a private stand-in until include/ has it
class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent>
{
public:
    TESObjectCELL* GetSkyCell() const;
    TESObjectCELL* GetInterior() const { return pInteriorCell; }

    template <class Func>
    BSContainer::ForEachResult ForEachLoadedCell(const Func& arFunc, TESObjectCELL* apStartCell) const;

private:
    uint8_t unknown010[0x8];
    GridCellArray* pGridCellA;
    uint8_t unknown020[0x38];
    TESObjectCELL* pInteriorCell;
    uint8_t unknown060[0xD8];
};

// tes (src: PDB 1.10.155), the game's TES instance: a global the shared map does not name, read through its
// placeholder
extern TES* DAT_145aa4288;

// The instance is written as its explicit specialization; the body is the template's: the interior cell when one is
// loaded, else every attached cell of the grid and then the sky cell when it is attached, passed to the functor while
// it answers Continue.
template <>
BSContainer::ForEachResult TES::ForEachLoadedCell<ObstacleRemover>(const ObstacleRemover& arFunc,
                                                                    TESObjectCELL* apStartCell) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pinterior = DAT_145aa4288->GetInterior();
    if (pinterior)
    {
        result = arFunc(*pinterior);
    }
    else
    {
        result = pGridCellA->FUN_140120830(arFunc, apStartCell);
        if (result == BSContainer::Continue)
        {
            TESObjectCELL* psky = GetSkyCell();
            if (psky && psky->GetAttached())
                result = arFunc(*psky);
        }
    }
    return result;
}
}   // namespace f4m_140121300

// @f4 0x140121380
namespace f4m_140121380 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class TESObjectCELL;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
class Lambda48af346b { public: BSContainer::ForEachResult FUN_14011ec40(TESObjectCELL* apCell) const; };
typedef Lambda48af346b LoadedRefFunc;
using BSContainer::ForEachResult;
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult FUN_1401208c0(LoadedRefFunc const& arFunc);
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    void FUN_1403b1af0(NiNode* apRoot);
    void FUN_1403b99d0(bool abArg);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedCell(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* DAT_145aa4288;

static __forceinline ForEachResult VisitCell(TESObjectCELL* apCell)
{
    apCell->FUN_1403b1af0(DAT_145aa4288->pObjRoot);
    apCell->FUN_1403b99d0(true);
    return BSContainer::kContinue;
}

// src: PC_PDB_2019 0x140121380
template<> ForEachResult TES::ForEachLoadedCell(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    if (TESObjectCELL* interior = DAT_145aa4288->pInteriorCell) {
        result = VisitCell(interior);
    } else {
        ForEachResult r = pGridCellA->FUN_1401208c0(arFunc);
        result = r;
        if (r == BSContainer::kContinue) {
            TESObjectCELL* sky = GetSkyCell();
            if (sky && sky->cCellState == 8) {
                result = arFunc.FUN_14011ec40(sky);
            }
        }
    }
    return result;
}
}   // namespace f4m_140121380

// @f4 0x140121430
namespace f4m_140121430 {
// addr: 0x1401214e0

namespace BSContainer
{
enum ForEachResult_1401214e0 { kStop = 0, kContinue = 1 };
}

class TESObjectCELL_1401214e0
{
public:
    void FUN_1403bfe60(bool abFull, bool abQueued);
    void FUN_1403b8ee0();
    void FUN_1403b8fb0();
    void FUN_1403b3110();
    bool IsAttached() const { return cCellState == 8; }

    char pad00[0x44];
    uint8_t cCellState;
};

struct LoadedCellLambda_1401214e0
{
    BSContainer::ForEachResult_1401214e0 operator()(TESObjectCELL_1401214e0* apCell) const
    {
        apCell->FUN_1403bfe60(true, false);   // Detach
        apCell->FUN_1403b8ee0();   // ClearWaterObjects
        apCell->FUN_1403b8fb0();   // ClearReference3D
        apCell->FUN_1403b3110();   // Clear3D
        return BSContainer::kContinue;
    }
};

class GridCellArray_1401214e0;
BSContainer::ForEachResult_1401214e0 FUN_140120980(GridCellArray_1401214e0* apGrid, const LoadedCellLambda_1401214e0& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult_1401214e0 FUN_14011eb20(const LoadedCellLambda_1401214e0& arFunc, TESObjectCELL_1401214e0* apCell);   // lambda call operator

class TES_1401214e0
{
public:
    TESObjectCELL_1401214e0* FUN_1400f5350() const;   // GetSkyCell
    BSContainer::ForEachResult_1401214e0 FUN_140121430(const LoadedCellLambda_1401214e0& arFunc, TESObjectCELL_1401214e0* apStartCell) const;

    char pad00[0x18];
    GridCellArray_1401214e0* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL_1401214e0* pInteriorCell;
};

extern TES_1401214e0* DAT_145aa4288;

// src: public PC_PDB_2019 0x1401214e0 TES::ForEachLoadedCell
BSContainer::ForEachResult_1401214e0 TES_1401214e0::FUN_140121430(const LoadedCellLambda_1401214e0& arFunc, TESObjectCELL_1401214e0* apStartCell) const
{
    BSContainer::ForEachResult_1401214e0 result;
    TESObjectCELL_1401214e0* cell = DAT_145aa4288->pInteriorCell;
    if (cell)
        result = arFunc(cell);
    else
    {
        result = FUN_140120980(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = FUN_1400f5350();
            if (cell && cell->IsAttached())
                result = FUN_14011eb20(arFunc, cell);
        }
    }
    return result;
}
}   // namespace f4m_140121430

// @f4 0x1401214e0
namespace f4m_1401214e0 {
// addr: 0x1401214e0

namespace BSContainer
{
enum ForEachResult_1401214e0 { kStop = 0, kContinue = 1 };
}

class TESObjectCELL_1401214e0
{
public:
    void FUN_1403bfe60(bool abFull, bool abQueued);
    void FUN_1403b8ee0();
    void FUN_1403b8fb0();
    void FUN_1403b3110();
    bool IsAttached() const { return cCellState == 8; }

    char pad00[0x44];
    uint8_t cCellState;
};

struct LoadedCellLambda_1401214e0
{
    BSContainer::ForEachResult_1401214e0 operator()(TESObjectCELL_1401214e0* apCell) const
    {
        apCell->FUN_1403bfe60(true, false);   // Detach
        apCell->FUN_1403b8ee0();   // ClearWaterObjects
        apCell->FUN_1403b8fb0();   // ClearReference3D
        apCell->FUN_1403b3110();   // Clear3D
        return BSContainer::kContinue;
    }
};

class GridCellArray_1401214e0;
BSContainer::ForEachResult_1401214e0 FUN_140120a40(GridCellArray_1401214e0* apGrid, const LoadedCellLambda_1401214e0& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult_1401214e0 FUN_14011ebb0(const LoadedCellLambda_1401214e0& arFunc, TESObjectCELL_1401214e0* apCell);   // lambda call operator

class TES_1401214e0
{
public:
    TESObjectCELL_1401214e0* FUN_1400f5350() const;   // GetSkyCell
    BSContainer::ForEachResult_1401214e0 FUN_1401214e0(const LoadedCellLambda_1401214e0& arFunc, TESObjectCELL_1401214e0* apStartCell) const;

    char pad00[0x18];
    GridCellArray_1401214e0* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL_1401214e0* pInteriorCell;
};

extern TES_1401214e0* DAT_145aa4288;

// src: public PC_PDB_2019 0x1401214e0 TES::ForEachLoadedCell
BSContainer::ForEachResult_1401214e0 TES_1401214e0::FUN_1401214e0(const LoadedCellLambda_1401214e0& arFunc, TESObjectCELL_1401214e0* apStartCell) const
{
    BSContainer::ForEachResult_1401214e0 result;
    TESObjectCELL_1401214e0* cell = DAT_145aa4288->pInteriorCell;
    if (cell)
        result = arFunc(cell);
    else
    {
        result = FUN_140120a40(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = FUN_1400f5350();
            if (cell && cell->IsAttached())
                result = FUN_14011ebb0(arFunc, cell);
        }
    }
    return result;
}
}   // namespace f4m_1401214e0

// @f4 0x1401215b0
namespace f4m_1401215b0 {
struct RegisteredObject;

struct RegisteredObjects
{
    RegisteredObject** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    RegisteredObject** GetIterator(uint32_t index) const
    {
        RegisteredObject** entry = 0;
        if (count)
        {
            entry = entries + index;
        }
        return entry;
    }
};

void FUN_140133420(RegisteredObject* object);
void FUN_140130530(RegisteredObject* object);

uint32_t FUN_1401215b0(const RegisteredObjects* objects)
{
    RegisteredObject** current = objects->GetIterator(0);
    RegisteredObject** end = objects->GetIterator(objects->count);
    for (; current != end; ++current)
    {
        if (RegisteredObject* object = *current)
        {
            FUN_140133420(object);
            FUN_140130530(object);
        }
    }
    return 1;
}
}   // namespace f4m_1401215b0

// @f4 0x140121620
namespace f4m_140121620 {
// BGSBodyPartData::ForEachPart functor walks the 26 body parts and invokes a
// callback on every form in the matching weapon-form array.  // src: PC_PDB_2019 0x140121620

struct BGSBodyPart {
    char reserved[0x100];
    void* pData;
};

struct BGSBodyPartData {
    char reserved[0x58];
    BGSBodyPart* pPartArray[26];
};

struct BodyPartFunctor {
    const char* psearch;
    void* allmatchA;
    unsigned __int64 pneededweap;
    int* eresult;
    void** dataHandlerRef;
};

struct FormArray {
    void* pBuffer;
    char reserved[8];
    unsigned int iSize;

    void** data() const { return (void**)pBuffer; }
    unsigned int size() const { return iSize; }
};

struct TESDataHandler {
    char reserved[0xc08];
    FormArray forms;
};

struct StackForm {
    void* vftable;
    void* sourceFiles;
    unsigned __int64 formFlags;
    unsigned __int64 inGameFlags;
};

extern "C" {
const char* FUN_141b41fe0(void* part);
char* FUN_140053f30(const char* text, const char* substr);
int FUN_14011e970(StackForm* form, void* match);
}

void FUN_140121620(BGSBodyPartData* thisPtr, const BodyPartFunctor& arFunctor)
{
    bool keepGoing = true;
    unsigned int index = 0;
    BGSBodyPart** partCursor = &thisPtr->pPartArray[0];

    do
    {
        if (!keepGoing)
            break;

        BGSBodyPart* part = *partCursor;
        if (part != nullptr)
        {
            if (FUN_141b41fe0(part) != nullptr)
            {
                if (FUN_140053f30(FUN_141b41fe0(part), arFunctor.psearch) != nullptr &&
                    part->pData != nullptr)
                {
                    void* allmatchA = arFunctor.allmatchA;
                    StackForm form;
                    form.vftable = part;
                    form.sourceFiles = allmatchA;
                    form.formFlags = arFunctor.pneededweap;
                    form.inGameFlags = (unsigned __int64)arFunctor.eresult;

                    TESDataHandler* handler = *(TESDataHandler**)arFunctor.dataHandlerRef;
                    unsigned int count = handler->forms.size();
                    void** buffer = count == 0 ? nullptr : handler->forms.data();
                    void** end = count == 0 ? nullptr : handler->forms.data() + count;
                    for (void** it = buffer; it != end; ++it)
                    {
                        if (*it != nullptr && FUN_14011e970(&form, *it) == 0)
                            break;
                    }
                }
            }
            keepGoing = *arFunctor.eresult == 1;
        }
        ++index;
        ++partCursor;
    } while (index < 26);
}
}   // namespace f4m_140121620

// @f4 0x140121740
namespace f4m_140121740 {
// addr: 0x140121740
// src: public symbol PC_PDB_2019 0x140121740
// TESObjectCELL::ForEachReference instantiated for a lambda in TESDataHandler.cpp: walks the references
// backwards under the cell lock, recording whether a door leads to an attached cell.

class TESObjectCELL_140121740;
struct DoorLambda_140121740;

class DoorTeleportData_140121740
{
public:
    TESObjectCELL_140121740* FUN_1400dffb0() throw();   // DoorTeleportData::GetTeleportCell
};

class TESObjectREFR_140121740
{
public:
    DoorTeleportData_140121740* FUN_14047fc20() const throw();   // TESObjectREFR::GetTeleport
};

template <class T>
struct ReferenceArray_140121740
{
    T* pData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;
};

namespace BSContainer
{
    enum ForEachResult_140121740
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESObjectCELL_140121740
{
public:
    bool IsAttached() const { return cCellState == 8; }

    BSContainer::ForEachResult_140121740 FUN_140121740(const DoorLambda_140121740& aFunc);

    char pad00[0x44];
    unsigned char cCellState;
    char pad45[0x70 - 0x45];
    ReferenceArray_140121740<TESObjectREFR_140121740*> references;
    char pad88[0xC0 - 0x88];
    BSSpinLock spinLock;
};

struct DoorLambda_140121740
{
    bool& rbFound;

    BSContainer::ForEachResult_140121740 operator()(TESObjectREFR_140121740* apRef) const
    {
        if (apRef)
        {
            DoorTeleportData_140121740* pTeleport = apRef->FUN_14047fc20();
            if (pTeleport)
            {
                rbFound = pTeleport->FUN_1400dffb0() && pTeleport->FUN_1400dffb0()->IsAttached();
            }
        }
        return rbFound == false ? BSContainer::kContinue : BSContainer::kStop;
    }
};

BSContainer::ForEachResult_140121740 TESObjectCELL_140121740::FUN_140121740(const DoorLambda_140121740& aFunc)
{
    BSAutoLock<BSSpinLock> kLock(spinLock);
    BSContainer::ForEachResult_140121740 eResult = BSContainer::kContinue;
    for (int i = (int)references.uiSize - 1; i >= 0 && eResult == BSContainer::kContinue; --i)
        eResult = aFunc(references.pData[i]);
    return eResult;
}
}   // namespace f4m_140121740

// @f4 0x140121860
namespace f4m_140121860 {
// addr: 0x140121860
// src: reasoned from BSTArray layout and callee signatures

extern "C" void FUN_140133420(void* file);
extern "C" void FUN_140130530(void* file);

struct PtrArray_140121860
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    bool empty() const { return base.size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

struct Collection_140121860
{
    PtrArray_140121860 normalFiles;
    PtrArray_140121860 smallFiles;

    int FUN_140121860() const;
};

int Collection_140121860::FUN_140121860() const
{
    void** it = smallFiles.begin();
    void** end = smallFiles.end();
    for (; it != end; ++it)
    {
        void* file = *it;
        if (file)
        {
            FUN_140133420(file);
            FUN_140130530(file);
        }
    }
    return 1;
}
}   // namespace f4m_140121860

// @f4 0x1401218d0
namespace f4m_1401218d0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_1401218d0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_1401218d0

// @f4 0x140121940
namespace f4m_140121940 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_140121940(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140121940

// @f4 0x140121a00
namespace f4m_140121a00 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_140121a00
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_140121a00(HashTableHeader_140121a00* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140121a00

// @f4 0x140121a70
namespace f4m_140121a70 {
struct HeapPointerArray_140121a70 : BSTArrayHeapAllocator {
    BSTArrayBase count;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool FUN_140121a70(HeapPointerArray_140121a70* array, uint32_t position, void* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    bool ok = FUN_141b10e10(&array->count, allocator, static_cast<void**>(array->data), array->capacity, position, sizeof(void*));
    if (ok) {
        void** target = static_cast<void**>(array->data) + position;
        if (target != 0)
            *target = value;
    }
    return ok;
}
}   // namespace f4m_140121a70

// @f4 0x140121ae0
namespace f4m_140121ae0 {
struct PtrArray_140121ae0 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;          // 0x10
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_140121ae0(PtrArray_140121ae0* array, uint32_t index, void* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    bool inserted = FUN_141b10e10(&array->base, functor, array->data, array->capacity, index, sizeof(void*));
    if (inserted)
        new (&((void**)array->data)[index]) (void*)(value);
    return inserted;
}
}   // namespace f4m_140121ae0

// @f4 0x140121b50
namespace f4m_140121b50 {
struct BSTEventSinkBGSHotloadCompletedEvent;  // BSTEventSink<BGSHotloadCompletedEvent>

// BSTArray<BSTEventSink<BGSHotloadCompletedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSHotloadCompletedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSHotloadCompletedEvent>*, BSTEventSink<BGSHotloadCompletedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSHotloadCompletedEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSHotloadCompletedEvent* a, const BSTEventSinkBGSHotloadCompletedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140121b50(BSTEventSinkBGSHotloadCompletedEventPtrArray& array, BSTEventSinkBGSHotloadCompletedEvent*& key, BSTEventSinkBGSHotloadCompletedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSHotloadCompletedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140121b50

// @f4 0x140121bb0
namespace f4m_140121bb0 {
struct BSTEventSinkBGSHotloadCompletedEvent;  // BSTEventSink<BGSHotloadCompletedEvent>

// BSTArray<BSTEventSink<BGSHotloadCompletedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSHotloadCompletedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140121bb0(BSTEventSinkBGSHotloadCompletedEventPtrArray& array, BSTEventSinkBGSHotloadCompletedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSHotloadCompletedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140121bb0

// @f4 0x140121c10
namespace f4m_140121c10 {
struct BSTEventSinkTESDataHandlerPostBuildFileListEvent;  // BSTEventSink<TESDataHandlerPostBuildFileListEvent>

// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTEventSink<TESDataHandlerPostBuildFileListEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESDataHandlerPostBuildFileListEventEqualFunctor {
    bool operator()(const BSTEventSinkTESDataHandlerPostBuildFileListEvent* a, const BSTEventSinkTESDataHandlerPostBuildFileListEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140121c10(BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray& array, BSTEventSinkTESDataHandlerPostBuildFileListEvent*& key, BSTEventSinkTESDataHandlerPostBuildFileListEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESDataHandlerPostBuildFileListEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140121c10

// @f4 0x140121c70
namespace f4m_140121c70 {
struct BSTEventSinkTESDataHandlerPostBuildFileListEvent;  // BSTEventSink<TESDataHandlerPostBuildFileListEvent>

// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140121c70(BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray& array, BSTEventSinkTESDataHandlerPostBuildFileListEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESDataHandlerPostBuildFileListEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140121c70

// @f4 0x140121cd0
namespace f4m_140121cd0 {
struct TESFile;  // TESFile

// BSTArray<TESFile*, BSTArrayHeapAllocator>
struct TESFilePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESFile*, TESFile*>: tells whether two items are the same.
struct TESFileEqualFunctor {
    bool operator()(const TESFile* a, const TESFile* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140121cd0(TESFilePtrArray& array, TESFile*& key, TESFileEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<TESFile**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140121cd0

// @f4 0x140121d30
namespace f4m_140121d30 {
struct TESFile;  // TESFile

// BSTArray<TESFile*, BSTArrayHeapAllocator>
struct TESFilePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140121d30(TESFilePtrArray& array, TESFile*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESFile**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140121d30

// @f4 0x140121d90
namespace f4m_140121d90 {
struct SearchArray
{
    uint8_t unknown000[0x8];
    void** entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

bool FUN_140121d90(SearchArray* array, SearchValue* target)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found != -1;
}
}   // namespace f4m_140121d90

// @f4 0x140121df0
namespace f4m_140121df0 {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool Contains(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder::Contains(void* const& item)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140121df0

// @f4 0x140121e50
namespace f4m_140121e50 {
// FUN_140121e50: reports whether a pointer array contains a_item.

struct PointerArray
{
    bool FUN_140121e50(void* const& a_item) const;

    void** data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};

bool PointerArray::FUN_140121e50(void* const& a_item) const
{
    unsigned int count = size;
    int found = -1;
    for (unsigned int i = 0; i < count && found == -1; ++i) {
        if (data[i] == a_item) {
            found = i;
        }
    }
    return found != -1;
}
}   // namespace f4m_140121e50

// @f4 0x140121eb0
namespace f4m_140121eb0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140121eb0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140121eb0

// @f4 0x140121f10
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140121f10 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_140121f10(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140121f10
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140121fd0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140121fd0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_140121fd0(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 16) {
            void*& next = *reinterpret_cast<void**>(entry + 8);
            if (next) {
                destroy(entry, entry + 4);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140121fd0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")
