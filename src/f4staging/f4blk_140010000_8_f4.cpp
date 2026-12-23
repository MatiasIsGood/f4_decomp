// src/f4staging/f4blk_140010000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1400189c0
namespace f4m_1400189c0 {
// A 3-float point with member-wise copy.  src: PC_PDB_2019 (NiPoint3)
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// A point on a navmesh.  src: PC_PDB_2019 (BSNavmeshWaypoint)
struct BSNavmeshWaypoint {
    NiPoint3 Position;
    uint16_t usTriangleIndex;
    uint32_t uiFlags;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1400189c0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown1400189c0Functor& functor, uint32_t count, uint32_t itemSize);

extern float DAT_142c494e8;

// src: PC_PDB_2019 0x1400189c0
class BGSProcedureRangeExecState {
public:
    // A waypoint and when it was found invalid.  src: PC_PDB_2019 (BGSProcedureRangeExecState::WaypointRecord)
    struct WaypointRecord {
        float fHeuristicScore;
        float fTime;
        BSNavmeshWaypoint Waypoint;
    };

    // A position in a waypoint array.
    class Iterator {
    public:
        explicit Iterator(WaypointRecord* item) : item(item) {}
        WaypointRecord& operator*() const { return *item; }
        Iterator& operator++()
        {
            ++item;
            return *this;
        }
        bool operator!=(const Iterator& other) const { return item != other.item; }

        WaypointRecord* item;
    };

    // A BSTArray<WaypointRecord>.
    struct WaypointArray {
        WaypointArray()
        {
            FUN_141b10fd0(&allocator);
            FUN_141b10d00(&base);
        }
        explicit WaypointArray(uint32_t count)
        {
            FUN_141b10fd0(&allocator);
            FUN_141b10d00(&base);
            Reserve(count);
        }
        ~WaypointArray()
        {
            if (allocator.data) {
                allocator.Deallocate();
                base.size = 0;
            }
            FUN_141b10fc0(&base);
            FUN_141b11250(&allocator);
        }

        WaypointRecord* Data() const { return static_cast<WaypointRecord*>(allocator.data); }

        Iterator begin() const
        {
            WaypointRecord* first;
            if (base.size == 0) {
                first = nullptr;
            } else {
                first = Data();
            }
            return Iterator(first);
        }
        Iterator end() const
        {
            WaypointRecord* last;
            if (base.size == 0) {
                last = nullptr;
            } else {
                last = Data() + base.size;
            }
            return Iterator(last);
        }

        void Reserve(uint32_t count)
        {
            Unknown1400189c0Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &allocator;
            FUN_141b10d50(&base, functor, count, sizeof(WaypointRecord));
        }

        void Add(const WaypointRecord& item)
        {
            Unknown1400189c0Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &allocator;
            uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(WaypointRecord));
            functor.vtable = DAT_142c496c8;
            if (index != 0xffffffff) {
                new (Data() + index) WaypointRecord(item);
            }
        }

        bool FUN_14001cd50(WaypointArray& arDestArray) const;

        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    };

    void UpdateInvalidWaypoints(float afCurrentTime);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t spWaypointGeometry;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    WaypointArray ValidWaypoints;
    WaypointArray InvalidWaypoints;
};

// Drops the invalid waypoints that have been invalid long enough to try again.
// src: PC_PDB_2019 0x1400189c0
void BGSProcedureRangeExecState::UpdateInvalidWaypoints(float afCurrentTime)
{
    WaypointArray stillInvalid(InvalidWaypoints.base.size);
    for (auto& record : InvalidWaypoints) {
        if (!(afCurrentTime - record.fTime >= DAT_142c494e8)) {
            stillInvalid.Add(record);
        }
    }
    stillInvalid.FUN_14001cd50(InvalidWaypoints);
}
}   // namespace f4m_1400189c0
