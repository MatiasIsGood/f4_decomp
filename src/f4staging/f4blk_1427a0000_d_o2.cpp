// src/f4staging/f4blk_1427a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x1427ad040
namespace f4m_1427ad040 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct Object_1427ad040 {
    char pad00[8];
    void* block;  // 08
};

// Frees the block at +8 on the engine heap and clears it.
void FUN_1427ad040(Object_1427ad040* object)
{
    if (object->block) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object->block, true);
        object->block = 0;
    }
}
}   // namespace f4m_1427ad040

// @f4 0x1427ad0a0
namespace f4m_1427ad0a0 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
unsigned int FUN_1428a4c60(unsigned __int64);

unsigned char FUN_1427ad0a0(Object* apThis, unsigned __int64 auiArg1)
{
	if (apThis->u8)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)(apThis->u8), true);
	apThis->u8 = 0;
	}
	if (auiArg1)
	{
	apThis->u8 = auiArg1;
	unsigned int r2 = FUN_1428a4c60(auiArg1);
	return !(unsigned int)r2;
	}
	return 0;
}
}   // namespace f4m_1427ad0a0

// @f4 0x1427ad340
namespace f4m_1427ad340 {
class MemoryManager;
void FUN_1427ad340(uint8_t *self);
class MemoryManager {
    friend void FUN_1427ad340(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b10fc0(uint8_t *);
void FUN_141b111f0(uint8_t *);
void FUN_141b11250(uint8_t *);
void FUN_1427b5400(uint8_t *, uint32_t, uint32_t);
void FUN_1428a31c0(uint8_t *);

void FUN_1427ad340(uint8_t *self)
{
    struct { uint32_t v; } w_v1;

    w_v1.v = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x27;
    FUN_1428a31c0(*(uint8_t **)(self + 8));
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(*(uint8_t **)(self + 8)), true);
    DAT_146a8c9c0 = w_v1.v;
    if (*(int64_t *)(self + 0x10) != 0) {
        FUN_1427b5400((uint8_t *)(self + 0x10),0,*(uint32_t *)(self + 0x20));
        FUN_141b111f0((uint8_t *)(self + 0x10));
        *(uint32_t *)(self + 0x20) = 0;
    }
    FUN_141b10fc0((uint8_t *)(self + 0x20));
    FUN_141b11250((uint8_t *)(self + 0x10));
    return;
}
}   // namespace f4m_1427ad340

// @f4 0x1427ad490
namespace f4m_1427ad490 {
// src: PC_PDB_2019 0x1427ad490
// The engine keeps the marker of the build pass that is running in a
// thread-local word; queries bump it while they touch the tables.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// One entry of the precomputed cell visibility table: the cell id sits after
// a pair of bookkeeping words the collection fills in for the Umbra query.
struct CellVisibilityDataRecord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t cellID;
    uint32_t unk0C;
};

// Holds the build marker for the length of one query and restores it after.
class ScopedBuildMarker
{
public:
    ScopedBuildMarker() : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x27; }
    ~ScopedBuildMarker() { DAT_146a8c9c0 = m_saved; }

    uint32_t m_saved;
};

class BSPrecomputedVisibility
{
public:
    class TomeCollection
    {
    public:
        bool UsesCellVisibilityData(uint32_t aCellID) const;

        uint32_t refCount;                       // 0x00
        void* pUmbraTomeCollection;              // 0x08
        BSTArrayHeapAllocator dataAllocator;     // 0x10
        BSTArrayBase dataSize;                   // 0x20
        uint32_t eBuildResult;                   // 0x28
    };
};

bool BSPrecomputedVisibility::TomeCollection::UsesCellVisibilityData(uint32_t aCellID) const
{
    ScopedBuildMarker marker;

    // Walk the stored records; the search starts on an empty range so that a
    // collection without records never enters the loop.
    const CellVisibilityDataRecord* pEnd = NULL;
    const CellVisibilityDataRecord* pRecord = pEnd;
    if (dataSize.size)
    {
        pRecord = reinterpret_cast<const CellVisibilityDataRecord*>(dataAllocator.data);
        pEnd = pRecord + dataSize.size;
    }
    bool bFound = false;
    for (; pRecord != pEnd; ++pRecord)
    {
        if (pRecord->cellID == aCellID)
        {
            bFound = true;
            break;
        }
    }
    return bFound;
}
}   // namespace f4m_1427ad490

// @f4 0x1427adbf0
namespace f4m_1427adbf0 {
// src: PC_PDB_2019 0x1427adbf0 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_1458d0aa8;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
extern "C" __declspec(dllimport) void __stdcall CloseHandle(uint64_t);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(uint8_t*);
void FUN_141b0f2e0(uint8_t*, uint8_t*, bool);
void FUN_141b0f450(uint8_t*, uint8_t*);
void FUN_141b10fc0(uint8_t*);
void FUN_141b111f0(uint8_t*);
void FUN_141b11250(uint8_t*);
void FUN_141b50370(uint8_t*);
void FUN_1427ad340(uint8_t*);
void FUN_1427adfb0(uint8_t*);
void FUN_1427b3c60(uint8_t*);
void FUN_1427b3d50(uint8_t*);
void FUN_1427b4500(uint64_t, uint32_t);
void FUN_1427b4660(uint64_t, uint32_t);
void FUN_1427b5400(uint8_t*, uint32_t, uint32_t);

void FUN_1427adbf0(uint64_t a0)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint64_t t5;
    int32_t r6;
    uint64_t t7;
    int32_t r8;
    uint64_t t9;
    int32_t r10;
    FUN_1427adfb0((uint8_t*)a0);
    t0 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x48);
    if ((t0 != (uint64_t)0)) {
        FUN_141b50370((uint8_t*)t0);
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)t0, false);
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x58);
    if ((t1 != (uint64_t)0)) {
        FUN_141b50370((uint8_t*)t1);
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)t1, false);
        v1 = t1;
    } else {
        v1 = (uint64_t)0;
    }
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0xf0);
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)t2, false);
    t3 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0xf8);
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)t3, false);
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x108) != (uint64_t)0)) {
        FUN_1427b4500(*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x108), 3);
    }
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x110) != (uint64_t)0)) {
        FUN_1427b4660(*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x110), 3);
    }
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x118);
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)t4, false);
    t5 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0xe8);
    if ((t5 != (uint64_t)0)) {
        r6 = _InterlockedDecrement((long*)(uint8_t*)t5);
        if ((r6 == 0)) {
            FUN_1427ad340((uint8_t*)t5);
            if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)t5, false);
        }
        v2 = t5;
    } else {
        v2 = (uint64_t)0;
    }
    t7 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0xe0);
    if ((t7 != (uint64_t)0)) {
        r8 = _InterlockedDecrement((long*)(uint8_t*)t7);
        if ((r8 == 0)) {
            FUN_1427ad340((uint8_t*)t7);
            if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)t7, false);
        }
        v3 = t7;
    } else {
        v3 = (uint64_t)0;
    }
    t9 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0xd0);
    if ((t9 != (uint64_t)0)) {
        r10 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t9 + 0x30));
        if ((r10 == 0)) {
            ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t9)))(t9, 1);
        }
    }
    FUN_1427b3c60((uint8_t*)(a0 + (uint64_t)0xb8));
    FUN_1427b3d50((uint8_t*)(a0 + (uint64_t)0x90));
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x70) != (uint64_t)0)) {
        FUN_1427b5400((uint8_t*)(a0 + (uint64_t)0x70), 0, *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x80));
        FUN_141b111f0((uint8_t*)(a0 + (uint64_t)0x70));
        *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x80) = 0;
    }
    FUN_141b10fc0((uint8_t*)(a0 + (uint64_t)0x80));
    FUN_141b11250((uint8_t*)(a0 + (uint64_t)0x70));
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x60) != (uint64_t)0)) {
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x60), true);
    }
    CloseHandle(*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x50));
    CloseHandle(*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x40));
    DeleteCriticalSection((uint8_t*)(a0 + (uint64_t)8));
    DAT_1458d0aa8 = (uint64_t)0;
}
}   // namespace f4m_1427adbf0

// @f4 0x1427adec0
namespace f4m_1427adec0 {
class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSJobs {
    class JobList {
    public:
        bool IsSubmitted() const;
        void FUN_141b50520();   // Reset
    };
}

// A manual-reset event the worker threads signal.
class BSEventFlag {
public:
    void Wait() { WaitForSingleObjectEx(hEvent, INFINITE, FALSE); }

    HANDLE hEvent;
};

namespace BSPrecomputedVisibility {
    class TomeCollection {
    public:
        ~TomeCollection();

        volatile long uiRefCount;
    };

    class VisDB;

    // The functor the entry queue runs on each processed entry.
    struct ProcessEntryFunctor {
        VisDB* pDB;
    };

    class EntryQueue {
    public:
        void FUN_1427b30f0(ProcessEntryFunctor& aFunctor);   // Process
    };

    class VisDB {
    public:
        void ProcessQueue()
        {
            ProcessEntryFunctor functor = { this };
            for (uint64_t i = 0; i < 32; ++i)
                kQueue.FUN_1427b30f0(functor);
        }

        char pad0[0x2600];
        EntryQueue kQueue;
    };

    struct VisDBOwner {
        char pad0[0x100];
        VisDB kDB;
    };
}

extern BSPrecomputedVisibility::VisDBOwner* DAT_145975e20;

template <class T>
class BSTSmartPointer {
public:
    void reset()
    {
        T* p = ptr;
        if (p)
        {
            ptr = 0;
            if (_InterlockedDecrement(&p->uiRefCount) == 0)
            {
                p->~T();
                MemoryManager::GetSingleton().Deallocate(p, false);
            }
        }
    }

    T* ptr;
};

namespace BSPrecomputedVisibility {
    class MultiCellVisibilityData {
    public:
        enum QueryMode { QM_NONE = 0 };

        void ClearCurrentVisibilityData();

        char pad0[0x40];
        BSEventFlag QueryDoneEvent;                           // 40
        BSJobs::JobList* pQueryJobList;                       // 48
        char pad50[0xe0 - 0x50];
        BSTSmartPointer<TomeCollection> spUmbraTomeCollection; // e0
        char pade8[0x100 - 0xe8];
        QueryMode CurrentQueryMode;                           // 100
        char pad104[0x120 - 0x104];
    };
}

// src: PC_PDB_2019 0x1427adec0
void BSPrecomputedVisibility::MultiCellVisibilityData::ClearCurrentVisibilityData()
{
    CurrentQueryMode = QM_NONE;
    spUmbraTomeCollection.reset();
    DAT_145975e20->kDB.ProcessQueue();
    if (pQueryJobList && pQueryJobList->IsSubmitted())
    {
        QueryDoneEvent.Wait();
        pQueryJobList->FUN_141b50520();
    }
}
}   // namespace f4m_1427adec0

// @f4 0x1427adfb0
namespace f4m_1427adfb0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x70];
    void* m70;
    uint8_t pad78[0x8];
    int m80;
    uint8_t pad84[0x10];
    int m94;
    void* m98;
    uint8_t pada0[0x10];
    void* mb0;
    void* mb8;
    uint8_t padc0[0x8];
    unsigned int mc8;
    uint8_t padcc[0x4];
    Object5* md0;
    uint8_t padd8[0x8];
    Object6* me0;
    Object7* me8;
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object3
{
    Object4* m0;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object5
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30;
};

struct Object6
{
    int m0;
};

struct Object7
{
    int m0;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern "C" void* FUN_141b0f2e0(void*, void*, int);
extern "C" void* FUN_141b0f450(void*, void*);
extern "C" void* FUN_141b111f0(void*);
extern "C" void* FUN_1427ad340(void*);
extern "C" void* FUN_1427b5400(void*, int, int);
extern "C" void* FUN_1427b5920(void*, void*);

void FUN_1427adfb0(Object* apArg1)
{
    if (apArg1->m70 != 0)
    {
        FUN_1427b5400(&apArg1->m70, 0, apArg1->m80);
        FUN_141b111f0(&apArg1->m70);
        (&apArg1->m80)[0] = 0;
    }
    void* value12 = apArg1->mb0;
    if (value12 != 0)
    {
        int value3 = apArg1->m94;
        Object2* cur = (Object2*)value12;
        int count = value3;
        while (count != 0)
        {
            count = count - 1;
            if (cur->m8 != 0)
            {
                FUN_1427b5920(cur, cur);
                (&cur->m8)[0] = 0;
            }
            cur = (Object2*)((uint8_t*)cur + 0x10);
        }
        void* value10 = apArg1->mb0;
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value10, 0);
        (&apArg1->mb0)[0] = 0;
    }
    (&apArg1->m94)[0] = 0;
    (&apArg1->m98)[0] = 0;
    Object3* value21 = (Object3*)apArg1->mb8;
    if (value21 != 0)
    {
        if (apArg1->mc8 != 0)
        {
            void* value13 = value21;
            uint64_t value14 = (uint64_t)apArg1->mc8;
            uint64_t cur3 = value14;
            Object3* cur4 = (Object3*)value13;
            while (cur3 != 0)
            {
                if (cur4->m0 != 0)
                {
                    Object4* value17 = cur4->m0;
                    if (_InterlockedDecrement((long*)&cur4->m0->m8) == 0)
                    {
                        value17->vf1();
                    }
                }
                cur4 = (Object3*)((uint8_t*)cur4 + 0x10);
                cur3--;
            }
        }
        FUN_141b111f0(&apArg1->mb8);
        (&apArg1->mc8)[0] = 0;
    }
    if (apArg1->md0 != 0)
    {
        Object5* value22 = apArg1->md0;
        (&apArg1->md0)[0] = 0;
        if (_InterlockedDecrement((long*)&value22->m30) == 0)
        {
            value22->vf0(1);
        }
    }
    void* value28 = apArg1->me0;
    if (value28 != 0)
    {
        Object6* value24 = (Object6*)value28;
        (&apArg1->me0)[0] = 0;
        if (_InterlockedDecrement((long*)&value24->m0) == 0)
        {
            FUN_1427ad340(value24);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value24, 0);
        }
    }
    void* value33 = apArg1->me8;
    if (value33 != 0)
    {
        Object7* value29 = (Object7*)value33;
        (&apArg1->me8)[0] = 0;
        long count3 = _InterlockedDecrement((long*)&value29->m0);
        if (count3 == 0)
        {
            FUN_1427ad340(value29);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value29, 0);
        }
    }
}
}   // namespace f4m_1427adfb0
