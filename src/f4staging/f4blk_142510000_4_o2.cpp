// src/f4staging/f4blk_142510000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x142514040
namespace f4m_142514040 {
extern "C" void* DAT_143030da8;
extern "C" void* DAT_145a05f90;

struct BSNavmeshInfoMap_142514040 {
    void* vtable;
};

extern "C" BSNavmeshInfoMap_142514040* FUN_142514040(BSNavmeshInfoMap_142514040* self)
{
    void* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        DAT_145a05f90 = reinterpret_cast<uint8_t*>(p) - 8;
    } else {
        DAT_145a05f90 = nullptr;
    }
    self->vtable = &DAT_143030da8;
    return self;
}
}   // namespace f4m_142514040

// @f4 0x142514090
namespace f4m_142514090 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_145a05f90;
extern void* DAT_143030da8[];

void FUN_142514090(Object* apThis)
{
	apThis->pVtable = DAT_143030da8;
	DAT_145a05f90 = 0;
}
}   // namespace f4m_142514090

// @f4 0x1425147a0
namespace f4m_1425147a0 {
struct NavMeshInfo;
struct NavMeshInfoMap;
struct NavMeshInfoList;
struct SearchOrigin;

// The virtual function table of the visitor below. The visitor is a class in an unnamed namespace
// (FindPreferredConnectedNavmeshInfosWithinRadiusVisitor), so its table is referred to by address here.
extern const void* const DAT_143030de0[];

// Collects the navmesh infos connected to a starting one that lie within a radius of the origin.
struct FindWithinRadiusVisitor {
    FindWithinRadiusVisitor(NavMeshInfoList* results, const SearchOrigin* origin, float radiusSquared)
        : vtable(DAT_143030de0), results(results), origin(origin), radiusSquared(radiusSquared)
    {
    }

    const void* const* vtable;
    NavMeshInfoList* results;
    const SearchOrigin* origin;
    float radiusSquared;
};

void FUN_142514830(NavMeshInfoList* list, NavMeshInfo** info);
void FUN_1425140b0(NavMeshInfoMap* map, NavMeshInfo* start, FindWithinRadiusVisitor* visitor);

// Puts the starting navmesh info into the results and then adds every connected one within the radius.
void FUN_1425147a0(NavMeshInfoMap* map, NavMeshInfo* start, const SearchOrigin* origin, float radius,
                   NavMeshInfoList* results)
{
    // The value is kept aside because the first call is given the parameter itself.
    NavMeshInfo* first = start;
    FUN_142514830(results, &start);
    FindWithinRadiusVisitor visitor(results, origin, radius * radius);
    FUN_1425140b0(map, first, &visitor);
}
}   // namespace f4m_1425147a0

// @f4 0x142514830
namespace f4m_142514830 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t FUN_142514830(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace f4m_142514830

// @f4 0x142514970
namespace f4m_142514970 {
extern "C" void FUN_142514ca0(void* self);
extern "C" void FUN_141b0f450(void* lock, void* owner);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void FUN_141b14580(void* heap, void* ptr);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void FUN_142514970(void* self)
{
    FUN_142514ca0(self);
    void* ptr = *reinterpret_cast<void**>(self);
    if (ptr != nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* heap = FUN_141b0e470(&DAT_1438cc980);
        FUN_141b14580(heap, ptr);
        *reinterpret_cast<void**>(self) = nullptr;
    }
}
}   // namespace f4m_142514970

// @f4 0x1425149d0
namespace f4m_1425149d0 {
extern "C" void FUN_142514ca0(void* self);
extern "C" void FUN_141b0f450(void* lock, void* owner);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void FUN_141b14580(void* heap, void* ptr);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void FUN_1425149d0(void* self)
{
    FUN_142514ca0(self);
    void* ptr = *reinterpret_cast<void**>(self);
    if (ptr != nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* heap = FUN_141b0e470(&DAT_1438cc980);
        FUN_141b14580(heap, ptr);
        *reinterpret_cast<void**>(self) = nullptr;
    }
}
}   // namespace f4m_1425149d0

// @f4 0x142514a70
namespace f4m_142514a70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern char DAT_143030da8[];
extern char* DAT_145a05f90;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_142514a70(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<char**>(arg0) = DAT_143030da8;
    DAT_145a05f90 = 0;
    if ((arg1 & 1) != 0) {
        int value1 = DAT_1438cce00;
        if (value1 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(arg0, false);
    }
    return arg0;
}
}   // namespace f4m_142514a70

// @f4 0x142514ad0
namespace f4m_142514ad0 {
// The event sink's virtual table.
extern const void* const DAT_143030d88[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* FUN_142514ad0(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_143030d88;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, sink, 0);
    }
    return sink;
}
}   // namespace f4m_142514ad0

// @f4 0x142514b20
namespace f4m_142514b20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143030d88[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142514b20(void** self, uint32_t flags) {
    *self = DAT_143030d88;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142514b20

// @f4 0x142514ba0
namespace f4m_142514ba0 {
// A list node is carved out of one scrap-heap block: the two link fields come
// first, the value the caller hands in goes at +0x10.
struct ListNode
{
    ListNode* next;
    ListNode* prev;
    void*     value;
};

class ScrapHeap;

struct MemoryManager
{
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern unsigned int  DAT_1438cce00;

extern void  FUN_141b0f450(MemoryManager* manager, unsigned int* state);
extern void* FUN_141b13f70(ScrapHeap* heap, unsigned __int64 size, unsigned __int64 alignment);
extern bool  FUN_142514d30(ListNode** slot);

// src: unnamed in the executable's symbol table, it reads no string, and its only
// cross-reference is the game's own function table, so it keeps its address name.
bool FUN_142514ba0(ListNode** slot, void* const* value)
{
    if (*slot == 0 && !FUN_142514d30(slot))
        return false;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* block = FUN_141b13f70(DAT_1438cc980.GetThreadScrapHeap(), sizeof(ListNode), __alignof(ListNode));
    if (block != 0)
    {
        unsigned char* bytes = static_cast<unsigned char*>(block);
        bytes += 0x10;
        if (bytes != 0)
            *reinterpret_cast<void**>(bytes) = *value;

        ListNode* node = static_cast<ListNode*>(block);
        node->next = *slot;
        node->prev = (*slot)->prev;
        (*slot)->prev->next = node;
        (*slot)->prev = node;

        return true;
    }

    return false;
}
}   // namespace f4m_142514ba0

// @f4 0x142514c50
namespace f4m_142514c50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_142514c50()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, 24, 8);
}
}   // namespace f4m_142514c50

// @f4 0x142514ca0
namespace f4m_142514ca0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void FUN_141b14580(void* heap, void* node);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct List_142514ca0 {
    void* head;
};

struct Node_142514ca0 {
    Node_142514ca0* next;
    Node_142514ca0* prev;
};

extern "C" void FUN_142514ca0(List_142514ca0* self)
{
    Node_142514ca0* node = static_cast<Node_142514ca0*>(self->head);
    if (node == nullptr) {
        return;
    }
    Node_142514ca0* cur = node->next;
    if (cur != node) {
        do {
            Node_142514ca0* next = cur->next;
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            void* heap = FUN_141b0e470(&DAT_1438cc980);
            FUN_141b14580(heap, cur);
            cur = next;
        } while (cur != self->head);
    }
    Node_142514ca0* head = static_cast<Node_142514ca0*>(self->head);
    head->prev = head;
    Node_142514ca0* head2 = static_cast<Node_142514ca0*>(self->head);
    head2->next = head2;
}
}   // namespace f4m_142514ca0

// @f4 0x142514d30
namespace f4m_142514d30 {
extern "C" void FUN_141b0f450(void* self, void* name);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void* FUN_141b13f70(void* heap, uint32_t size, uint32_t align);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct List_1403d9ca0 {
    void* head;
};

extern "C" bool FUN_142514d30(List_1403d9ca0* self)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = FUN_141b0e470(&DAT_1438cc980);
    void* node = FUN_141b13f70(heap, 0x18, 8);
    self->head = node;
    if (node != nullptr) {
        *(void**)node = node;
        void* head = self->head;
        *(void**)((uint8_t*)head + 8) = head;
    }
    return self->head != nullptr;
}
}   // namespace f4m_142514d30

// @f4 0x142514da0
namespace f4m_142514da0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);
void* FUN_141b13f70(void*, int, int);

void* FUN_142514da0(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = FUN_141b0e470(DAT_1438cc980);
    void* result = FUN_141b13f70(heap, 0x18, 0x8);
    if (result != 0)
    {
        void* ptr = (char*)result + 0x10;
        if (ptr != 0)
        {
            void* value = *reinterpret_cast<void**>(apArg2);
            *reinterpret_cast<void**>(ptr) = value;
        }
    }
    return result;
}
}   // namespace f4m_142514da0

// @f4 0x142514e00
namespace f4m_142514e00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_142514e00(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_142514e00

// @f4 0x142514e50
namespace f4m_142514e50 {
extern "C" void FUN_141b0f450(void* lock, void* name);
extern "C" void* FUN_141b0e470(void* memoryManager);
extern "C" void FUN_141b14580(void* scrapHeap, void* ptr);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

extern "C" void FUN_142514e50(void** self)
{
    void* ptr = *self;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* scrapHeap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(scrapHeap, ptr);
    *self = nullptr;
}
}   // namespace f4m_142514e50

// @f4 0x142514f10
namespace f4m_142514f10 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void FUN_141b14580(void* heap, void* ptr);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Node_142514f10 {
    Node_142514f10* next;
    Node_142514f10* prev;
};

struct List_142514f10 {
    Node_142514f10* head;
};

extern "C" void FUN_142514f10(List_142514f10* self)
{
    Node_142514f10* node = self->head->next;
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = nullptr;
    node->next = nullptr;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, node);
}
}   // namespace f4m_142514f10

// @f4 0x142514f80
namespace f4m_142514f80 {
// Returns a null value for this interface slot.
int FUN_142514f80()
{
    return 0;
}
}   // namespace f4m_142514f80

// @f4 0x142514f90
namespace f4m_142514f90 {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class BSNavmeshInfo {
public:
    uint32_t NavMeshID;
    NiPoint3 ApproxLocation;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t Find(const T& arValue) const {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiFound == 0xFFFFFFFF; ++i) {
            if (static_cast<const T*>(data)[i] == arValue) {
                uiFound = i;
            }
        }
        return uiFound;
    }

    void Add(const T& arValue) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        T* pSlot = static_cast<T*>(data) + uiIndex;
        if (pSlot) {
            new (pSlot) T(arValue);
        }
    }
};

static inline float SqrDistance(const NiPoint3& a, const NiPoint3& b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float fDist2D = dy * dy + dx * dx;
    float dz = a.z - b.z;
    return fDist2D + dz * dz;
}

namespace {

class FindPreferredConnectedNavmeshInfosWithinRadiusVisitor {
public:
    virtual ~FindPreferredConnectedNavmeshInfosWithinRadiusVisitor();
    virtual BSContainer::ForEachResult TraversePortal(const BSNavmeshInfo& arSourceInfo, const BSNavmeshInfo& arDestInfo, bool abIsPreferred);

    BSScrapArray<const BSNavmeshInfo*>* pResults;
    const NiPoint3* pCenter;
    float fRadiusSquared;
};

// src: PC_PDB_2019 0x142514f90
BSContainer::ForEachResult FindPreferredConnectedNavmeshInfosWithinRadiusVisitor::TraversePortal(const BSNavmeshInfo& arSourceInfo, const BSNavmeshInfo& arDestInfo, bool abIsPreferred)
{
    BSContainer::ForEachResult eResult = BSContainer::kStop;
    if (abIsPreferred) {
        if (pResults->Find(&arDestInfo) == 0xFFFFFFFF) {
            if (!(SqrDistance(arDestInfo.ApproxLocation, *pCenter) > fRadiusSquared)) {
                pResults->Add(&arDestInfo);
                eResult = BSContainer::kContinue;
            }
        }
    }
    return eResult;
}

} // namespace
}   // namespace f4m_142514f90
