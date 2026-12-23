// src/f4staging/f4blk_140360000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140365610
namespace f4m_140365610 {
// addr: 0x140365610
// src: reasoned

void FUN_141b41e60(void* p);

class BSFixedString_140365610
{
public:
    ~BSFixedString_140365610() throw() { FUN_141b41e60(this); }
    const char* data;
};

struct LoadTask_140365610
{
    virtual ~LoadTask_140365610() throw() {}
    uint8_t pad08[0x28];
    volatile long refCount;
};

template <class T>
struct NiPointer_140365610
{
    T* m_pObject;

    ~NiPointer_140365610()
    {
        T* p = m_pObject;
        if (p)
        {
            long ref = _InterlockedDecrement(&p->refCount);
            if (ref == 0)
                delete p;
        }
    }
};

struct ArgsType_140365610
{
    uint64_t pad00[2];
    NiPointer_140365610<LoadTask_140365610> task;
};

struct CArgs_140365610
{
    ArgsType_140365610 args;
    BSFixedString_140365610 name;
};

struct Streamer_140365610
{
    uint8_t pad[0x70400];
    CArgs_140365610 entries[0x1000];
};

void FUN_140365610(Streamer_140365610* s)
{
    s->~Streamer_140365610();
}
}   // namespace f4m_140365610

// @f4 0x140365760
namespace f4m_140365760 {
extern void FUN_141b10fc0(BSTArrayBase* apBase) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator* apAllocator) throw();
extern void FUN_140364e60(void* apTable) throw();

class QueuedFile
{
public:
    virtual ~QueuedFile();
    uint8_t pad08[0x2c];
    int iState;
    uint8_t pad38[0x28];
};

namespace BSResource
{
class IEntryDB
{
public:
    class PostFlushNotify
    {
    public:
        virtual ~PostFlushNotify();
    };
};

struct EntryBase
{
    uint8_t pad00[0xc];
    volatile uint32_t Ctrl;
    uint8_t pad10[0x10];
    void* pData;
};

struct EntryQueue
{
    void* pHead;
    void** ppTail;
    uint8_t pad10[8];
};

struct EntryDBBaseUtil
{
    enum RequestAction {};
    static RequestAction DemandUserCreateAction(EntryBase* apEntry) throw();
    static void PostDemandEntryAction(EntryBase* apEntry) throw();
    static bool ReleaseEntryAction(EntryBase* apEntry) throw();
};
}

namespace BGSCombinedCellGeometryDB
{
class Data;

struct HandleArray
{
    uint8_t pad00[0x38];
    BSTArrayBase base;

    void FUN_1403684f0(bool abFreeMemory) throw();

    ~HandleArray() throw()
    {
        FUN_1403684f0(true);
        FUN_141b10fc0(&base);
    }
};

namespace ModelDB
{
class QueuedHandles
    : public QueuedFile
    , public BSResource::IEntryDB::PostFlushNotify
{
public:
    virtual ~QueuedHandles() {}

    uint8_t pad68[0x20];
    HandleArray Handles;
    uint8_t padc8[8];
};
}

struct VisQueue
{
    void FUN_140005320(BSResource::EntryBase* apEntry) throw();
    uint8_t pad00[0x18];
};

struct DataQueue
{
    void FUN_1400f0440(BSResource::EntryBase* apEntry) throw();
    uint8_t pad00[0x18];
};

struct VisDB
{
    uint8_t pad00[0x2700];
    struct
    {
        VisQueue Buckets[32];
        volatile uint32_t uiStep;
        void Push(BSResource::EntryBase* apEntry, uint32_t auiStepDelay) throw()
        {
            auiStepDelay += uiStep;
            auiStepDelay &= 31;
            Buckets[auiStepDelay].FUN_140005320(apEntry);
        }
    } ReleaseQueueData;
};

struct DataDB
{
    void FUN_1403683c0(void* arHandle) throw();

    uint8_t pad00[0x980];
    struct
    {
        DataQueue Buckets[128];
        volatile uint32_t uiStep;
        void Push(BSResource::EntryBase* apEntry, uint32_t auiStepDelay) throw()
        {
            auiStepDelay += uiStep;
            auiStepDelay &= 127;
            Buckets[auiStepDelay].FUN_1400f0440(apEntry);
        }
    } ReleaseQueueData;
};

extern VisDB* DAT_145975e20;
extern DataDB* DAT_1458e3f80;
extern bool DAT_1436e9c00;

struct VisHandle
{
    BSResource::EntryBase* pEntry;
    ~VisHandle() throw()
    {
        if (pEntry) {
            BSResource::EntryBase* released = pEntry;
            VisDB* db = DAT_145975e20;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(released))
                db->ReleaseQueueData.Push(released, 31);
        }
    }
};

struct DataHandle
{
    BSResource::EntryBase* pEntry;
    int DemandUserCreate() throw()
    {
        if (!pEntry)
            return 0;
        return BSResource::EntryDBBaseUtil::DemandUserCreateAction(pEntry);
    }
    ~DataHandle() throw()
    {
        if (pEntry) {
            BSResource::EntryBase* released = pEntry;
            DataDB* db = DAT_1458e3f80;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(released))
                db->ReleaseQueueData.Push(released, 127);
        }
    }
};

struct KeyArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ~KeyArray() throw()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

struct CloneMapType
{
    uint8_t pad00[8];
    struct Table
    {
        uint8_t pad00[0x28];
        ~Table() throw() { FUN_140364e60(this); }
    } table;
};

class LoadTask : public ModelDB::QueuedHandles
{
public:
    virtual ~LoadTask();

    Data* FUN_140369150() throw();
    void FUN_140369f00() throw();

    CloneMapType CloneMap;
    KeyArray KeyA;
    DataHandle hData;
    VisHandle hVis;
    uint32_t CloneMapLock;
    uint32_t QueuedTasks;
    uint32_t CompletedTasks;
    uint32_t CellID;
    uint32_t PhysicsHandleIndex;
};

// src: PC_PDB_2019 0x140365760
LoadTask::~LoadTask()
{
    if (iState == 5 && hData.pEntry) {
        uint32_t uiState = hData.pEntry->Ctrl & 0x70000000;
        if (uiState == 0x10000000 || uiState == 0x20000000) {
            if (DAT_1436e9c00 && !QueuedTasks && Handles.base.size) {
                if (hData.DemandUserCreate() == 1) {
                    hData.pEntry->pData = FUN_140369150();
                    BSResource::EntryDBBaseUtil::PostDemandEntryAction(hData.pEntry);
                }
            } else {
                DAT_1458e3f80->FUN_1403683c0(&hData);
            }
        }
    }
    FUN_140369f00();
}
}
}   // namespace f4m_140365760
