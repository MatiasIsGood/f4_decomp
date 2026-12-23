// src/f4staging/f4blk_1400f0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1400f4420
namespace f4m_1400f4420 {
class TESObjectLAND;
class IOTask;
class IOManager;
class TESObjectCELL;
class AddCellGrassTask;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { T* p = m_pObject; if (p && _InterlockedDecrement((long*)&p->m_uiRefCount) == 0) delete p; }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject) _InterlockedIncrement((long*)&apObject->m_uiRefCount);
            m_pObject = apObject;
            if (pOld && pOld->DecRef() == 0) delete pOld;
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class ExtraDataList
{
public:
    void GetAddGrassTask(NiPointer<AddCellGrassTask>& arspTask);
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class TESObjectCELL
{
public:
    char _pad00[0x48];
    BSTSmartPointer<ExtraDataList> spExtraList; // +0x48
    char _pad50[0xf0 - 0x50];

    void GetDataXandY(int& arX, int& arY) const;
    TESObjectLAND* GetLand();
    void SetAddGrassTask(AddCellGrassTask* apTask);
};

class TESObjectLAND
{
public:
    void PreloadGrassData(class QueuedFile* apTask);
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_4 = 4 };

class IOTask
{
public:
    virtual ~IOTask();
    char _pad08[0x28];
    void IncRef() { _InterlockedIncrement((long*)&m_uiRefCount); }
    unsigned int DecRef() { unsigned int uiCount = _InterlockedDecrement((long*)&m_uiRefCount); return uiCount; }
    unsigned int m_uiRefCount; // +0x30
    char _pad34[0x4];
};

class QueuedFile : public IOTask
{
public:
    QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFlag);
    char _pad38[0x60 - 0x38];
};

class IOManager
{
public:
    bool AddTask(IOTask* apTask);
};

extern IOManager* DAT_145fff088;

struct MemoryContextScope
{
    MemoryContextScope(uint32_t c) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

class AddCellGrassTask : public QueuedFile
{
public:
    AddCellGrassTask(TESObjectCELL& arCell) : QueuedFile(IO_TASK_PRIORITY_4, 0, true), rCell(arCell), bCancel(false)
    {
        arCell.GetDataXandY(x, y);
    }
    void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

    // src: PC_PDB_2019 0x1400f4420
    static void CreateGrassLoadTaskForCell(TESObjectCELL& arCell);

    TESObjectCELL& rCell; // +0x60
    int x;                // +0x68
    int y;                // +0x6C
    bool bCancel;         // +0x70
};

// src: PC_PDB_2019 0x1400f4420
void AddCellGrassTask::CreateGrassLoadTaskForCell(TESObjectCELL& arCell)
{
    NiPointer<AddCellGrassTask> sptask;
    arCell.spExtraList->GetAddGrassTask(sptask);
    if (!sptask)
    {
        MemoryContextScope kScope(0x20);
        sptask = new AddCellGrassTask(arCell);
        arCell.SetAddGrassTask(sptask);
        arCell.GetLand()->PreloadGrassData(sptask);
        DAT_145fff088->AddTask(sptask);
    }
}
}   // namespace f4m_1400f4420

// @f4 0x1400f4670
namespace f4m_1400f4670 {
// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink;

// Sends events of one type to its sinks.  src: RTTI
template <class Event>
class BSTEventSource;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace LoadingStatusChanged {
// class key unknown (no RTTI)
class Event;
}

// src: RTTI
template <>
class BSTEventSource<LoadingStatusChanged::Event> {
public:
    // BSTEventSource<LoadingStatusChanged::Event>::RegisterSink  // src: modding community (Buffout 4 PDB)
    void FUN_14010bfa0(BSTEventSink<LoadingStatusChanged::Event>* sink);
};

// LoadingStatusChanged::QEventSource: the event source.  src: modding community (Buffout 4 PDB)
BSTEventSource<LoadingStatusChanged::Event>* FUN_140100e90();

namespace LoadingStatusChanged {

// Adds a sink to the event source.  src: modding community (Buffout 4 PDB)
void RegisterForEvent(BSTEventSink<LoadingStatusChanged::Event>* sink)
{
    MemoryContextScope context(7);
    FUN_140100e90()->FUN_14010bfa0(sink);
}

}
}   // namespace f4m_1400f4670

// @f4 0x1400f4cc0
namespace f4m_1400f4cc0 {
// TES::~TES: shuts down the world state (cells, sky, water, loaded areas) and frees the members.

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* initState);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10fc0(void* base);
void FUN_141b11250(void* allocator);

static inline void HeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
struct PositionPlayerEvent;

template <class Event> class BSTEventSource;
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Reference count at +0x30, deleting destructor in slot 0.
struct SharedObject_FUN_1400f4cc0 {
    virtual void DeleteSelf(uint32_t flags);
    void* unk08[5];
    uint32_t refCount;
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&refCount) == 0)
            DeleteSelf(1);
    }
};

struct SharedPtr_FUN_1400f4cc0 {
    SharedObject_FUN_1400f4cc0* ptr;
    ~SharedPtr_FUN_1400f4cc0()
    {
        SharedObject_FUN_1400f4cc0* p = ptr;
        if (p)
            p->DecRef();
    }
    void Reset()
    {
        SharedObject_FUN_1400f4cc0* p = ptr;
        if (p) {
            ptr = 0;
            p->DecRef();
        }
    }
};

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    uint32_t DecRefCount()
    {
        uint32_t count = _InterlockedDecrement((long*)&refCount);
        if (count == 0)
            DeleteThis();
        return count;
    }
    uint32_t refCount;
};

struct NiPtr_FUN_1400f4cc0 {
    NiRefObject* ptr;
    NiPtr_FUN_1400f4cc0() : ptr(0) {}
    NiPtr_FUN_1400f4cc0& operator=(const NiPtr_FUN_1400f4cc0& other)
    {
        if (ptr != other.ptr) {
            NiRefObject* old = ptr;
            ptr = other.ptr;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    ~NiPtr_FUN_1400f4cc0()
    {
        NiRefObject* p = ptr;
        if (p)
            p->DecRefCount();
    }
    void Reset()
    {
        NiRefObject* p = ptr;
        if (p) {
            ptr = 0;
            p->DecRefCount();
        }
    }
};

struct List_FUN_140106170 {
    ~List_FUN_140106170();
    NiPtr_FUN_1400f4cc0 item;
    List_FUN_140106170* next;
};

static inline void FreeNode(List_FUN_140106170*& node)
{
    if (node) {
        node->~List_FUN_140106170();
        HeapFree(node);
    }
}

struct Array_FUN_1400f4cc0 : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    ~Array_FUN_1400f4cc0()
    {
        Clear();
        FUN_141b10fc0(static_cast<BSTArrayBase*>(this));
        FUN_141b11250(static_cast<BSTArrayHeapAllocator*>(this));
    }
};

struct Owned_FUN_1400f4cc0 {
    virtual void DeleteSelf(uint32_t flags);
    virtual void Detach();
};

struct Renderer_FUN_145aa4388 {
    struct VTable {
        void* unk[0x88];
        void (*SetState)(Renderer_FUN_145aa4388* self, int a, bool b);
    }* vtbl;
};

struct Main_FUN_1458cf080 {
    uint8_t unk0000[0x100d];
    bool resetPending;
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    virtual ~TES();
    virtual int ProcessEvent(const BSResource::Archive2::StreamOpenedEvent& event, BSTEventSource<BSResource::Archive2::StreamOpenedEvent>* source);
    virtual int ProcessEvent(const PositionPlayerEvent& event, BSTEventSource<PositionPlayerEvent>* source);

    void* pGridDistantA;                    // 010
    Owned_FUN_1400f4cc0* pGridCellA;        // 018
    void* pObjRoot;                         // 020
    void* pLODLandRoot;                     // 028
    void* pObjLODWaterRoot;                 // 030
    void* pObjLight;                        // 038
    void* pObjFog;                          // 040
    int32_t iCurrentGridX;                  // 048
    int32_t iCurrentGridY;                  // 04C
    int32_t iCurrentQueuedX;                // 050
    int32_t iCurrentQueuedY;                // 054
    void* pInteriorCell;                    // 058
    void** pInteriorBuffer;                 // 060
    void** pExteriorBuffer;                 // 068
    uint32_t iTempInteriorBufferSize;       // 070
    uint32_t iTempExteriorBufferSize;       // 074
    int32_t iSaveGridX;                     // 078
    int32_t iSaveGridY;                     // 07C
    void* pfnTACCallbackFunc;               // 080
    void* pTACCallbackData;                 // 088
    void* pTACRegionFilter;                 // 090
    void* pSky;                             // 098
    List_FUN_140106170 listActiveImageSpaceModifiers;   // 0A0
    uint32_t iTotalToLoad;                  // 0B0
    uint32_t iLoaded;                       // 0B4
    uint64_t CellCaptureStartTime;          // 0B8
    bool bDisablePercentageUpdate;          // 0C0
    bool bShowLANDborders;                  // 0C1
    bool bFadeWhenLoading;                  // 0C2
    bool bForceUpdateMultiBoundExterior;    // 0C3
    bool bCollisionBoxes;                   // 0C4
    bool bRunningCellTests;                 // 0C5
    bool bRunningCellTests2;                // 0C6
    bool bRunningGraphicsTests;             // 0C7
    bool bRunningCellListGraphicsTests;     // 0C8
    bool bRunningSubmergedObjectTest;       // 0C9
    bool bAllowUnusedPurge;                 // 0CA
    float fCell_delta_x;                    // 0CC
    float fCell_delta_y;                    // 0D0
    void* pWorldSpace;                      // 0D8
    Array_FUN_1400f4cc0 DeadCount;          // 0E0
    SharedPtr_FUN_1400f4cc0 spPreloadedAddonNodes;      // 0F8
    NiPtr_FUN_1400f4cc0 BloodDecalPreload1;             // 100
    SharedPtr_FUN_1400f4cc0 spPreloadedForms;           // 108
    SharedPtr_FUN_1400f4cc0 spPreloadedDefaultModels;   // 110
    void* pParticleCacheHead;               // 118
    uint32_t iPlaceableWaterCount;          // 120
    void* pNavMeshInfoMap;                  // 128
    NiPtr_FUN_1400f4cc0 spLoadedAreaBound;  // 130
};

extern Main_FUN_1458cf080* DAT_1458cf080;
extern void* DAT_146098c90;
extern Renderer_FUN_145aa4388* DAT_145aa4388;
extern void* DAT_1458cee98;
extern uint32_t DAT_1436d4870;
extern void* DAT_1458d0880;
extern void* DAT_1458d0890;
extern void* DAT_146721b70[5];
extern void* DAT_1458d0ab0;
extern void* DAT_1458d0ab8;
extern Owned_FUN_1400f4cc0* DAT_145fff088;
extern void* DAT_1458cee90;
extern Array_FUN_1400f4cc0* DAT_1458e2e78;

void FUN_1403c95c0();
void FUN_140391b00();
void FUN_140f0ec80(void* a);
void FUN_1407d6c80(void* a);
void FUN_140494d50(void* a);
void FUN_1401d38a0(Owned_FUN_1400f4cc0* a, bool b);
void FUN_1403a8010();
void FUN_1401008b0(TES* tes, void* a, void* b);
bool FUN_140100450(TES* tes, void* cell);
void FUN_140113b30(Main_FUN_1458cf080* m, void* cell);
bool FUN_1403c1ff0(void* cell);
void FUN_140678a70(void* a);
void FUN_140695940(void* a);
void FUN_1400fdd90(TES* tes);
void FUN_142810740(void* a);
void FUN_1428101e0(void* a, void* b);
void FUN_1407e0260(void* a, bool b, bool c);
void FUN_140d245f0(void* a);
void FUN_140d245d0();
void FUN_141ba5b50(void* a);
void FUN_1401170b0(Main_FUN_1458cf080* m);
void FUN_1407dd080(void* a);
void FUN_1407d1250(void* a);
void FUN_141ca40a0(void* a);
void FUN_1400e3a00(void* a);
void FUN_140cdbcd0();
void FUN_140ceca80();
void FUN_1403c3160();
void FUN_1405d4b30();
void FUN_14010e450(Main_FUN_1458cf080* m);
void FUN_1405c0690();
void FUN_141b71520(BSTEventSink<BSResource::Archive2::StreamOpenedEvent>* sink);

// Switches the thread's memory context and remembers the previous one.
struct ContextSave_FUN_1400f4cc0 {
    uint32_t old;
    explicit ContextSave_FUN_1400f4cc0(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
};


// src: PC_PDB_2019 0x1400f4cc0
TES::~TES()
{
    uint32_t i;
    {
    ContextSave_FUN_1400f4cc0 outer(0x56);
    FUN_1403c95c0();
    DAT_146098c90 = 0;
    DAT_1458cf080->resetPending = true;
    {
        ContextSave_FUN_1400f4cc0 saved(0xe);
        FUN_140391b00();
        saved.Restore();
    }
    DAT_145aa4388->vtbl->SetState(DAT_145aa4388, 0, true);
    pObjFog = 0;
    pObjLight = 0;
    pSky = 0;
    FUN_140f0ec80(DAT_1458cee98);
    FUN_1407d6c80(0);
    if (pWorldSpace)
        FUN_140494d50(pWorldSpace);
    if (DAT_1458cf080) {
        Owned_FUN_1400f4cc0* cells = pGridCellA;
        FUN_1401d38a0(cells, false);
        pGridCellA->Detach();
        FUN_1403a8010();
        FUN_1401d38a0(cells, true);
    }
    FUN_1401008b0(this, 0, 0);
    void* cell = pInteriorCell;
    if (cell && !FUN_140100450(this, cell))
        FUN_140113b30(DAT_1458cf080, cell);
    for (i = 0; i < DAT_1436d4870; ++i) {
        if (pInteriorBuffer[i] && !FUN_1403c1ff0(pInteriorBuffer[i])) {
            FUN_140113b30(DAT_1458cf080, pInteriorBuffer[i]);
            pInteriorBuffer[i] = 0;
        }
    }
    pInteriorCell = 0;
    bFadeWhenLoading = true;
    {
        ContextSave_FUN_1400f4cc0 saved(0x57);
        DeadCount.Clear();
        saved.Restore();
    }
    FUN_140678a70(DAT_1458d0880);
    FUN_140695940(DAT_1458d0890);
    FUN_1400fdd90(this);
    spPreloadedDefaultModels.Reset();
    BloodDecalPreload1.Reset();
    spPreloadedAddonNodes.Reset();
    spPreloadedForms.Reset();
    DAT_1458cf080->resetPending = true;
    void** entry = DAT_146721b70;
    for (size_t n = 5; n; --n) {
        if (*entry) {
            FUN_142810740(*entry);
            FUN_1428101e0(*entry, 0);
        }
        ++entry;
    }
    FUN_1407e0260(DAT_1458d0ab0, true, true);
    FUN_140d245f0(0);
    FUN_140d245d0();
    FUN_141ba5b50(0);
    FUN_1401170b0(DAT_1458cf080);
    {
        ContextSave_FUN_1400f4cc0 saved(0x22);
        if (DAT_1458d0ab0) {
            FUN_1407dd080(DAT_1458d0ab0);
            DAT_1458d0ab0 = 0;
        }
        if (DAT_1458d0ab8) {
            FUN_1407d1250(DAT_1458d0ab8);
            DAT_1458d0ab8 = 0;
        }
        saved.Restore();
    }
    FUN_141ca40a0(DAT_145fff088);
    {
        ContextSave_FUN_1400f4cc0 saved(0xe);
        if (DAT_1458cee90) {
            FUN_1400e3a00(DAT_1458cee90);
            DAT_1458cee90 = 0;
        }
        if (DAT_145fff088)
            DAT_145fff088->DeleteSelf(1);
        DAT_145fff088 = 0;
        saved.Restore();
    }
    if (pGridCellA)
        pGridCellA->DeleteSelf(1);
    FUN_140cdbcd0();
    FUN_140ceca80();
    spLoadedAreaBound.Reset();
    Array_FUN_1400f4cc0* worldArray = DAT_1458e2e78;
    if (worldArray) {
        worldArray->~Array_FUN_1400f4cc0();
        HeapFree(worldArray);
        DAT_1458e2e78 = 0;
    }
    FUN_1403c3160();
    FUN_1405d4b30();
    if (DAT_1458cf080) {
        FUN_14010e450(DAT_1458cf080);
        DAT_1458cf080 = 0;
    }
    HeapFree(pInteriorBuffer);
    HeapFree(pExteriorBuffer);
    List_FUN_140106170* head = &listActiveImageSpaceModifiers;
    while (head->next) {
        List_FUN_140106170* next = head->next->next;
        head->next->next = 0;
        List_FUN_140106170* node = head->next;
        FreeNode(node);
        head->next = next;
    }
    head->item.Reset();
    FUN_1405c0690();
    FUN_141b71520(this);
    outer.Restore();
    }
}
}   // namespace f4m_1400f4cc0
