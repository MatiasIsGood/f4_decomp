// src/f4staging/f4blk_140260000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdio.h>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140267d70
namespace f4m_140267d70 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

class MemoryManager {
public:
    void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);

static __forceinline void *HeapAllocate(unsigned __int64 aSize) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager *>(DAT_1438cc980)->Allocate(aSize, 0, false);
}

class BSThread {
public:
    enum StackSize { kStackSize16K = 0x4000 };
    bool Initialize(StackSize aeStackSize, const char *apName);
    void SetThreadPriority(int aiPriority);
};

extern "C" int flexInit(int version, void (*errorFunc)(int, const char *, const char *, int), int deviceIndex);
extern void FUN_140274780(int, const char *, const char *, int);
extern const char DAT_142c67ab0[];

namespace NVFlex {
class DebrisInstanceManager;
template <class T> class SingletonSDMOpShared {
public:
    static T *Create();
};

class Simulation {
public:
    static void *operator new(size_t aSize) { return HeapAllocate(aSize); }
    static void operator delete(void *) {}
    Simulation();
    char data[0x748];
};

class FlexThread : public BSThread {
public:
    static void *operator new(size_t aSize) { return HeapAllocate(aSize); }
    static void operator delete(void *) {}
    FlexThread();
    char data[0x68];
};

void InitDebris();
void Initialize();
}

struct SimulationArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern bool DAT_1436de368;
extern bool DAT_1458e11dd;
extern char DAT_1458e1298[];
extern NVFlex::DebrisInstanceManager *DAT_1458e1160;
extern NVFlex::FlexThread *DAT_1458e11e0;
extern SimulationArray DAT_1458e1238;

namespace NVFlex {
// src: PC_PDB_2019 0x140267d70
void Initialize() {
    if (DAT_1436de368 == true) {
        EnterCriticalSection(DAT_1458e1298);
        int result = flexInit(90, FUN_140274780, -1);
        if (result) {
            printf(DAT_142c67ab0, result);
            DAT_1458e11dd = true;
        } else {
            if (!DAT_1458e1160)
                DAT_1458e1160 = SingletonSDMOpShared<DebrisInstanceManager>::Create();
            DAT_1458e11dd = false;
            Simulation *pSimulation = new Simulation();
            uint32_t uiCapacity = DAT_1458e1238.allocator.capacity;
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_1458e1238.allocator);
            uint32_t index = DAT_1458e1238.base.AddUninitialized(functor, uiCapacity, sizeof(Simulation *));
            new (static_cast<Simulation **>(DAT_1458e1238.allocator.data) + index) Simulation *(pSimulation);
            InitDebris();
            DAT_1458e11e0 = new FlexThread();
            DAT_1458e11e0->Initialize(BSThread::kStackSize16K, 0);
            DAT_1458e11e0->SetThreadPriority(0);
        }
        LeaveCriticalSection(DAT_1458e1298);
    }
}
}
}   // namespace f4m_140267d70

// @f4 0x140267f30
namespace f4m_140267f30 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void *, long, long *);
extern "C" void flexShutdown();

class FlexSimulation {
public:
    static void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    ~FlexSimulation();
};

namespace NVFlex {
class DebrisInstanceManager {
public:
    virtual ~DebrisInstanceManager();
    virtual void DeleteThis();
    long refCount;
};

class FlexThread {
public:
    virtual ~FlexThread();
    char threadState[0x48];
    bool bShutdown;
    char threadState2[0x7];
    void *hSemaphore;
};

void ShutdownDebris();
void Shutdown();
}

struct IteratorBase {
    ~IteratorBase() {}
};
struct SimulationIterator : IteratorBase {
    FlexSimulation **current;
    explicit SimulationIterator(FlexSimulation **p) : current(p) {}
    FlexSimulation *&operator*() const { return *current; }
    SimulationIterator &operator++() {
        ++current;
        return *this;
    }
    bool operator!=(const SimulationIterator &other) const { return current != other.current; }
};
struct SimulationArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    SimulationIterator begin() {
        FlexSimulation **first;
        if (!base.size)
            first = 0;
        else
            first = static_cast<FlexSimulation **>(allocator.data);
        return SimulationIterator(first);
    }
    SimulationIterator end() {
        FlexSimulation **last;
        if (!base.size)
            last = 0;
        else
            last = static_cast<FlexSimulation **>(allocator.data) + base.size;
        return SimulationIterator(last);
    }
};

extern bool DAT_1436de368;
extern bool DAT_1458e11dd;
extern char DAT_1458e1298[];
extern NVFlex::DebrisInstanceManager *DAT_1458e1160;
extern NVFlex::DebrisInstanceManager *DAT_1458e1310;
extern NVFlex::FlexThread *DAT_1458e11e0;
extern SimulationArray DAT_1458e1238;

namespace NVFlex {
// src: PC_PDB_2019 0x140267f30
void Shutdown() {
    if (DAT_1436de368 && !DAT_1458e11dd) {
        EnterCriticalSection(DAT_1458e1298);
        DAT_1458e11e0->bShutdown = true;
        ReleaseSemaphore(DAT_1458e11e0->hSemaphore, 1, 0);
        delete DAT_1458e11e0;
        DAT_1458e11e0 = 0;
        ShutdownDebris();
        for (FlexSimulation *pSimulation : DAT_1458e1238)
            delete pSimulation;
        flexShutdown();
        if (DAT_1458e1160) {
            DebrisInstanceManager *pInstance = DAT_1458e1310;
            if (pInstance == DAT_1458e1160 && pInstance) {
                DAT_1458e1310 = 0;
                if (!_InterlockedDecrement(&pInstance->refCount))
                    pInstance->DeleteThis();
            }
            DAT_1458e1160 = 0;
        }
        LeaveCriticalSection(DAT_1458e1298);
    }
}
}
}   // namespace f4m_140267f30
