// src/f4staging/f4blk_140010000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <new>

// @f4 0x140018920
namespace f4m_140018920 {
extern float DAT_142c4b198;

struct Element {
    uint32_t f0;
    uint32_t f4;
    float x;
    float y;
    float z;
    uint16_t key;
    uint16_t pad;
    uint32_t f18;
};

struct Query {
    float x;
    float y;
    float z;
    uint16_t key;
};

struct Container {
    char pad[0x60];
    Element* items;
    uint64_t pad68;
    uint32_t count;
};

struct KeyView {
    float f0;
    float f1;
    uint16_t key;
};

bool FUN_140018920(Container* self, Query* q)
{
    Element* begin;
    if (self->count == 0)
        begin = 0;
    else
        begin = self->items;
    Element* end;
    if (self->count == 0)
        end = 0;
    else
        end = self->items + self->count;
    if (begin == end)
        return false;

    uint16_t wanted = q->key;
    float limit = DAT_142c4b198;
    float* f = &begin->y;
    do {
        KeyView* kv = reinterpret_cast<KeyView*>(f);
        if (kv->key == wanted) {
            float dx = f[-1] - q->x;
            float dy = f[0] - q->y;
            float dz = f[1] - q->z;
            float d2 = dy * dy + dx * dx + dz * dz;
            if (d2 < limit)
                return true;
        }
        f += 7;
    } while (reinterpret_cast<Element*>(f - 3) != end);
    return false;
}
}   // namespace f4m_140018920

// @f4 0x140018da0
namespace f4m_140018da0 {

// A point in space.  src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& arPt) : x(arPt.x), y(arPt.y), z(arPt.z) {}

    float x;
    float y;
    float z;
};

// A point on a navmesh.  src: PC_PDB_2019 BSNavmeshWaypoint
struct BSNavmeshWaypoint {
    NiPoint3 Position;
    uint16_t usTriangleIndex;
    uint32_t uiFlags;
};

// A BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>.
class Unknown140018da0WaypointArray {
public:
    const BSNavmeshWaypoint* begin() const
    {
        const BSNavmeshWaypoint* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const BSNavmeshWaypoint*>(allocator.data);
        }
        return first;
    }
    const BSNavmeshWaypoint* end() const
    {
        const BSNavmeshWaypoint* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const BSNavmeshWaypoint*>(allocator.data) + base.size;
        }
        return last;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A navmesh; only its waypoints are used here.  src: PC_PDB_2019 BSNavmesh (WaypointsA at 0x1f0)
class BSNavmesh {
public:
    const void* const* vtable;
    uint64_t unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068,
        unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0,
        unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138,
        unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0,
        unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;
    void* spParentCell;
    void* pNavmeshInfo;
    Unknown140018da0WaypointArray WaypointsA;
};

// BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>.  src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* get() const { return pObject; }

    T* pObject;
};

class ScrapHeap;

// The scrap-heap allocator of an object arena.  src: PC_PDB_2019 BSTObjectArenaScrapAllocBase
class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();

    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
};

// Objects kept in pages of PageSize.  src: PC_PDB_2019 BSTObjectArena
template <class T, class Allocator, uint32_t PageSize>
class BSTObjectArena : public Allocator {
public:
    // src: PC_PDB_2019 BSTObjectArena<...>::Page
    struct Page {
        char cBuffer[PageSize * sizeof(T)];
        Page* pNext;
    };

    // A position in the arena: the item and its page.
    class const_iterator {
    public:
        const_iterator(char* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        const T& operator*() const { return *reinterpret_cast<const T*>(pPos); }
        const_iterator& operator++()
        {
            char* pEnd = pPage->cBuffer + PageSize * sizeof(T);
            pPos += sizeof(T);
            if (pPos >= pEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return pPos != other.pPos; }

        char* pPos;
        Page* pPage;
    };

    BSTObjectArena() : pHead(nullptr), ppTail(&pHead), pCurr(nullptr), pAvail(nullptr), pCurrAddPos(nullptr), pCurrHeadPos(nullptr), Size(0) {}

    const_iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->cBuffer + PageSize * sizeof(T)) {
            Page* pNext = pCurr->pNext;
            if (pNext) {
                pPos = pNext->cBuffer;
            }
        }
        return const_iterator(pPos, nullptr);
    }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : nullptr, pHead);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

typedef BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> Unknown140018da0NavmeshArena;

// The holder of the loaded navmeshes.
class Unknown140018da0NavmeshManager {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void GetLoadedNavmeshes(Unknown140018da0NavmeshArena& arNavmeshes);
};

extern Unknown140018da0NavmeshManager* DAT_1458cd038;

// The navmesh arena's destructor.  src: f4decomp_symbols.json (BSTObjectArena<BSTSmartPointer<BSNavmesh>,...>::~BSTObjectArena)
void FUN_14001fe60(Unknown140018da0NavmeshArena* apArena) throw();
extern uint64_t DAT_145b5b6d8;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140018da0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Actor;

// The running state of a range procedure.  src: PC_PDB_2019 BGSProcedureRangeExecState
class BGSProcedureRangeExecState {
public:
    // A waypoint with its score.  src: PC_PDB_2019 BGSProcedureRangeExecState::WaypointRecord
    struct WaypointRecord {
        float fHeuristicScore;
        float fTime;
        BSNavmeshWaypoint Waypoint;
    };

    // A BSTArray<WaypointRecord, BSTArrayHeapAllocator>.
    struct WaypointRecordArray {
        void Clear()
        {
            if (allocator.data) {
                allocator.Deallocate();
                base.size = 0;
            }
        }
        void Add(const WaypointRecord& arRecord)
        {
            Unknown140018da0Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &allocator;
            uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(WaypointRecord));
            functor.vtable = DAT_142c496c8;
            if (index != (uint32_t)-1) {
                new (static_cast<WaypointRecord*>(allocator.data) + index) WaypointRecord(arRecord);
            }
        }

        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    };

    bool IsWaypointInvalid(const BSNavmeshWaypoint& arWaypoint) const;

protected:
    float EvalWaypointForActor(const Actor* const apActor, const BSNavmeshWaypoint& arWaypoint) const;
    void EnumerateWaypointsWithinCylinderForActor(const Actor* const apActor, const NiPoint3& arCylinderCenter, float afCylinderRadius, float afCylinderHeight);

public:
    const void* const* vtable;
    const void* const* sinkVtable;
    void* spWaypointGeometry;
    uint64_t CurrentTargetLocation00;
    uint64_t CurrentTargetLocation08;
    uint64_t CurrentTargetLocation10;
    uint64_t CurrentTargetLocation18;
    uint64_t CurrentTargetLocation20;
    uint64_t CurrentTargetLocation28;
    WaypointRecordArray ValidWaypoints;
};

// src: PC_PDB_2019 0x140018da0
void BGSProcedureRangeExecState::EnumerateWaypointsWithinCylinderForActor(const Actor* const apActor, const NiPoint3& arCylinderCenter, float afCylinderRadius, float afCylinderHeight)
{
    ValidWaypoints.Clear();
    Unknown140018da0NavmeshArena loadedNavmeshes;
    DAT_1458cd038->GetLoadedNavmeshes(loadedNavmeshes);
    float fTime = static_cast<float>(DAT_145b5b6d8) * 0.001f;
    for (Unknown140018da0NavmeshArena::const_iterator it = loadedNavmeshes.begin(), last = loadedNavmeshes.end(); it != last; ++it) {
        BSNavmesh* navmesh = (*it).get();
        if (navmesh) {
            for (const BSNavmeshWaypoint* waypoint = navmesh->WaypointsA.begin(), *wend = navmesh->WaypointsA.end(); waypoint != wend; ++waypoint) {
                float dx = waypoint->Position.x - arCylinderCenter.x;
                float dy = waypoint->Position.y - arCylinderCenter.y;
                if (fabsf(waypoint->Position.z - arCylinderCenter.z) <= afCylinderHeight && dy * dy + dx * dx <= afCylinderRadius * afCylinderRadius && !IsWaypointInvalid(*waypoint)) {
                    float fScore = EvalWaypointForActor(apActor, *waypoint);
                    if (fScore > 0.0f) {
                        WaypointRecord record = { fScore, fTime, *waypoint };
                        ValidWaypoints.Add(record);
                    }
                }
            }
        }
    }
    FUN_14001fe60(&loadedNavmeshes);
}
}   // namespace f4m_140018da0
