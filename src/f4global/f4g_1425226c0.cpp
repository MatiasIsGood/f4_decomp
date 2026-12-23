#include "f4_common.h"
#include "BSTArray.h"
// src: symbol map
struct BSTArrayBase;

extern const uint8_t DAT_142c49db8[];
extern const char DAT_1430316a0[];
extern const char DAT_1430316f0[];

struct ScrapAllocator_1425226c0 {
    void* unk00;
    void* data;
    uint32_t capacity;
    uint32_t unk14;
};

struct SegmentArray_1425226c0 {
    ScrapAllocator_1425226c0 allocator;
    BSTArrayBase base;
};

struct Functor_1425226c0 {
    const void* unk00;
    ScrapAllocator_1425226c0* allocator;
};

struct Tracker_1425226c0 {
};

struct PathRequest_1425226c0 {
    uint8_t unk00[0xba];
    uint8_t flagBA;
    uint8_t unkBB[0x45];
};

struct Waypoint_1425226c0 {
    uint8_t unk00[0xa0];
    uint32_t count;
    uint8_t unkA4[8];
    uint8_t flag;
};

struct Builder_1425226c0 {
    uint8_t unk00[0x38];
    PathRequest_1425226c0* request;
    Waypoint_1425226c0* waypoint;
};

struct VirtualNodeSegment_1425226c0 {
    uint32_t start;
    uint32_t end;
    uint8_t flag;
    uint8_t unk09[3];
};
void* FUN_141b10d00(BSTArrayBase*);
void FUN_141b10fc0(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, const Functor_1425226c0& functor, uint32_t count, uint32_t itemSize);
void FUN_141b114b0(ScrapAllocator_1425226c0* allocator);

bool FUN_142522880(Builder_1425226c0* builder, SegmentArray_1425226c0* segments);
Tracker_1425226c0* FUN_1424c2a60(PathRequest_1425226c0* request);
Tracker_1425226c0* FUN_1424c3d40();
void FUN_142520480(Tracker_1425226c0* tracker, const char* message, uint32_t first, uint32_t second);
void FUN_1425204b0(Tracker_1425226c0* tracker, const char* message, uint32_t first, uint32_t second);
bool FUN_142522d10(Builder_1425226c0* builder, uint32_t first, uint32_t second);
bool FUN_1425244a0(Builder_1425226c0* builder, uint32_t first, uint32_t second);

static inline Tracker_1425226c0* GetTracker_1425226c0(Builder_1425226c0* builder)
{
    return builder->request ? FUN_1424c2a60(builder->request) : FUN_1424c3d40();
}

bool FUN_1425226c0(Builder_1425226c0* builder)
{
    Functor_1425226c0 functor;
    SegmentArray_1425226c0 array;

    array.allocator.unk00 = 0;
    array.allocator.data = 0;
    array.allocator.capacity = 0;
    FUN_141b10d00(&array.base);
    functor.unk00 = DAT_142c49db8;
    ScrapAllocator_1425226c0* allocatorSlot = &array.allocator;
    array.base.size = 0;
    functor.allocator = allocatorSlot;
    FUN_141b10d50(&array.base, functor, 0, 12);

    bool result;
    if (!FUN_142522880(builder, &array))
        goto failure;

    {
        bool detailed = (builder->request->flagBA >> 1) & 1;
        for (uint32_t index = 0; index < array.base.size; ++index)
        {
            VirtualNodeSegment_1425226c0* data = static_cast<VirtualNodeSegment_1425226c0*>(array.allocator.data);
            VirtualNodeSegment_1425226c0* segment = &data[index];
            if (segment->flag == 0)
                goto straightPath;
            if (index == 0)
                goto navMeshPath;
            if (data[index - 1].flag == 0)
                goto navMeshPath;
            if (!detailed)
                goto setWaypointFlag;
        navMeshPath:
            {
                Tracker_1425226c0* tracker = GetTracker_1425226c0(builder);
                FUN_142520480(tracker, DAT_1430316a0, segment->start, segment->end);
                if (FUN_142522d10(builder, segment->start, segment->end))
                    continue;
                if (!detailed)
                    goto failure;
            }
        straightPath:
            {
                Tracker_1425226c0* tracker = GetTracker_1425226c0(builder);
                FUN_1425204b0(tracker, DAT_1430316f0, segment->start, segment->end);
                if (!FUN_1425244a0(builder, segment->start, segment->end))
                    goto failure;
            }
        }
        result = true;
        goto cleanup;
    }

setWaypointFlag:
    {
        Waypoint_1425226c0* waypoint = builder->waypoint;
        waypoint->flag = waypoint->count > 1;
    }

failure:
    result = false;

cleanup:
    if (array.allocator.data)
    {
        FUN_141b114b0(&array.allocator);
        array.base.size = 0;
    }
    FUN_141b10fc0(&array.base);
    return result;
}
