// src/f4staging/f4blk_142530000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1425315d0
namespace f4m_1425315d0 {
class MovementAvoidBoxResultSignal;

struct BSNavmeshInfo;
struct BSPathingCell;
struct BSPathingLocation;
void FUN_1424891c0(BSPathingLocation* location);
struct BSPathingLocation {
    float Location[3];
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    ~BSPathingLocation() { FUN_1424891c0(this); }
    BSPathingLocation(const BSPathingLocation& other);
};
void FUN_142488de0(BSPathingLocation* query, const BSPathingLocation& other);
inline BSPathingLocation::BSPathingLocation(const BSPathingLocation& other) {
    FUN_142488de0(this, other);
}
struct MovementAvoidBoxQuery {
    BSPathingLocation data;
    float x, y, z;
};
class MovementAvoidBoxOperation {
    unsigned int iSenderID;
    MovementAvoidBoxQuery Query;
    MovementAvoidBoxResultSignal* pResult;
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class Arg> void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, Arg aP0);
};

template <> template <>
// src: PC_PDB_2019 0x1425315d0
void BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::ConstructItems<const MovementAvoidBoxOperation&>(
    unsigned int aiStartIndex, unsigned int aiCount, const MovementAvoidBoxOperation& aP0)
{
    MovementAvoidBoxOperation* next = static_cast<MovementAvoidBoxOperation*>(data) + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            new (next) MovementAvoidBoxOperation(aP0);
            ++next;
        } while (--remaining);
    }
}
}   // namespace f4m_1425315d0

// @f4 0x142531df0
namespace f4m_142531df0 {
class NavmeshBoundsBuildObstacleOperation {
public:
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& a_other) : ptr(a_other.ptr)
    {
        if (a_other.ptr) {
            _InterlockedIncrement(&a_other.ptr->refCount);
        }
    }
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    T* ptr;
};

typedef BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, BSTSmartPointerIntrusiveRefCount> OperationPtr_142531df0;

struct PtrArray_142531df0 {
    void Push(const OperationPtr_142531df0& a_ptr)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        const uint32_t index = count.AddUninitialized(functor, allocator.capacity, 8);
        if (index != 0xffffffff) {
            new (static_cast<OperationPtr_142531df0*>(allocator.data) + index) OperationPtr_142531df0(a_ptr);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

class MovementNavmeshBoundsManager {
public:
    bool AddOperation(OperationPtr_142531df0& aspObstacleQuery);


    uint32_t unk00;
    BSSpinLock lock;            // +0x04
    uint32_t unk0c;
    PtrArray_142531df0 items;   // +0x10
};

// src: PC_PDB_2019 0x142531df0
// Appends a new reference to the obstacle operation, under the lock; always true.
bool MovementNavmeshBoundsManager::AddOperation(OperationPtr_142531df0& aspObstacleQuery)
{
    BSAutoLock<BSSpinLock> guard(lock);
    items.Push(aspObstacleQuery);
    return true;
}
}   // namespace f4m_142531df0

// @f4 0x142531fc0
namespace f4m_142531fc0 {
struct TriggerEnterEventSink;

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern uint32_t DAT_1438a7b28;

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t*,TriggerEnterEventSink*,int);

struct ObstacleArray_142531fc0 {
    uint8_t unk00[0x2b0];                 
};

struct PathingLocation_142531fc0 {
    uint32_t unk00;                      
    uint8_t unk04[0x2c];                 
};

struct BuildOperation_142531fc0 {
    long refCount;                       
    uint8_t unk04[4];                    
    ObstacleArray_142531fc0 obstacles;   
    uint32_t unk2b8;                     
    uint8_t unk2bc[4];                   
    PathingLocation_142531fc0 location;  
    float unk2f0;                        
    float unk2f4;                        
};

void FUN_1424891c0(PathingLocation_142531fc0* location);
void FUN_142532270(ObstacleArray_142531fc0* array);
bool FUN_1425643a0(PathingLocation_142531fc0& location, float first, float second,
                   ObstacleArray_142531fc0& array);
void FUN_1425328d0(void* array, uint32_t index, uint32_t count);

struct Manager_142531fc0 {
    uint32_t unk00;                       
    BSSpinLock lock;                      
    BSTArrayHeapAllocator allocator;      
    BSTArrayBase base;                    
};

struct AllocationContextScope_142531fc0 {
    int32_t previous;                     

    AllocationContextScope_142531fc0() : previous(DAT_146a8c9c0)
    {
    }
    ~AllocationContextScope_142531fc0()
    {
        DAT_146a8c9c0 = previous;
    }
};

static inline void EnsureMemoryManager_142531fc0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
}

void FUN_142531fc0(Manager_142531fc0* manager)
{
    AllocationContextScope_142531fc0 context;
    (&DAT_146a8c9c0)[0] = 0x47;
    uint32_t index = 0u;
    BSAutoLock<BSSpinLock> autoLock(manager->lock);

    while (manager->base.size != 0u)
    {
        if (index >= DAT_1438a7b28)
            break;

        BuildOperation_142531fc0* operation = *static_cast<BuildOperation_142531fc0**>(manager->allocator.data);
        if (operation)
            _InterlockedIncrement(&operation->refCount);

        ++index;
        FUN_1425643a0(operation->location, operation->unk2f0, operation->unk2f4,
                      operation->obstacles);
        operation->unk2b8 = 0u;
        FUN_1425328d0(&manager->allocator, 0, 1);

        if (_InterlockedDecrement(&operation->refCount) == 0)
        {
            FUN_1424891c0(&operation->location);
            FUN_142532270(&operation->obstacles);
            EnsureMemoryManager_142531fc0();
            FUN_141b0f2e0(&DAT_1438cc980, (TriggerEnterEventSink*)operation, false);
        }
    }
}
}   // namespace f4m_142531fc0
