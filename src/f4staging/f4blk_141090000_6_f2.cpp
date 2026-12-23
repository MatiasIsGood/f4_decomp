// src/f4staging/f4blk_141090000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>

// @f4 0x1410963f0
namespace f4m_1410963f0 {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float Length() const { return sqrtf(x * x + y * y + z * z); }
    NiPoint3 operator+(const NiPoint3& o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
};

struct SoundRequest
{
    NiPoint3 position;
    NiPoint3 unk0C;
    float radius;
    float volume;
    uint32_t type;
};

struct Listener
{
    uint32_t GetID() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x140); }
    void FUN_1411edb70(SoundRequest* request);
};

struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t ownerID;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    NiPoint3 offset;
};

struct Anchor
{
    const NiPoint3& GetPosition() const { return *reinterpret_cast<const NiPoint3*>(reinterpret_cast<const uint8_t*>(this) + 0x54); }
};

struct AnchorHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Anchor* anchor;
};

struct SourceEvent
{
    uint32_t unk00;
    float scale;
    uint64_t unk08;
    Source* source;
};

extern const float DAT_142c52e94;
extern const float DAT_142c4b1a0;
extern const float DAT_142c48d60;

struct NoiseVisitor
{
    Listener** listener;
    AnchorHolder* holder;
    int FUN_1410963f0(SourceEvent& event);
};

int NoiseVisitor::FUN_1410963f0(SourceEvent& event)
{
    Source* source = event.source;
    if (source && source->ownerID != (*listener)->GetID())
    {
        Listener* target = *listener;
        const NiPoint3& offset = source->offset;
        float length = offset.Length();
        const Anchor* anchor = holder->anchor;
        float x = anchor->GetPosition().x + source->offset.x;
        float y = anchor->GetPosition().y + source->offset.y;
        float z = anchor->GetPosition().z + source->offset.z;
        float radius = length * event.scale * DAT_142c4b1a0;
        if (radius <= DAT_142c52e94)
            radius = DAT_142c52e94;
        SoundRequest request;
        request.position.x = x;
        request.position.y = y;
        request.position.z = z;
        request.radius = radius;
        request.volume = DAT_142c48d60;
        request.type = 3;
        target->FUN_1411edb70(&request);
    }
    return 1;
}
}   // namespace f4m_1410963f0

// @f4 0x141096b30
namespace f4m_141096b30 {
extern const float DAT_145ad85c4;

static float wrapAngle(float angle);

struct Sector {
    float center, width, start, end;
    void* occupant;
    Sector(float mid, float span)
        : center(mid), width(span), start(wrapAngle(mid - span * 0.5f)),
          end(wrapAngle(span * 0.5f + mid)), occupant(0) {}

};

struct SectorList {
    void* context;
    Sector* sectors;
    unsigned capacity;
    unsigned storage;
    unsigned count;
    void FUN_1410a1160(unsigned first, unsigned amount);
};

static float wrapAngle(float angle) {
    float result = fmodf(angle, DAT_145ad85c4);
    if (result < 0.0f)
        result += DAT_145ad85c4;
    return result;
}

void FUN_141096b30(SectorList* list, unsigned index) {
    if (list->count <= 2) {
        if (list->sectors)
            list->count = 0;
        return;
    }
    unsigned previous = index ? index - 1 : list->count - 1;
    unsigned next = index < list->count - 1 ? index + 1 : 0;
    Sector* sectors = list->sectors;
    bool mergePrevious = sectors[previous].occupant == 0;
    bool mergeNext = sectors[next].occupant == 0;
    float start = mergePrevious ? sectors[previous].start : sectors[index].start;
    float end = mergeNext ? sectors[next].end : sectors[index].end;
    float width = wrapAngle(end - start);
    float halfWidth = 0.5f * width;
    float center = wrapAngle(start + halfWidth);
    Sector merged(center, width);
    sectors[index] = merged;
    if (mergePrevious && mergeNext && previous > next) {
        unsigned swap = next;
        next = previous;
        previous = swap;
    }
    if (mergeNext)
        list->FUN_1410a1160(next, 1);
    if (mergePrevious)
        list->FUN_1410a1160(previous, 1);
}
}   // namespace f4m_141096b30

// @f4 0x141096d70
namespace f4m_141096d70 {
extern const float DAT_145ad85c4;

static float wrapAngle(float angle);

struct Sector {
    float center, width, start, end;
    void* occupant;
    Sector(float mid, float span)
        : center(mid), width(span), start(wrapAngle(mid - span * 0.5f)),
          end(wrapAngle(span * 0.5f + mid)), occupant(0) {}

};

struct SectorArray {
    Sector* sectors;
    unsigned capacity;
    unsigned storage;
    unsigned count;
    void FUN_1410a11d0(unsigned first, unsigned amount);
};

static float wrapAngle(float angle) {
    float result = fmodf(angle, DAT_145ad85c4);
    if (result < 0.0f)
        result += DAT_145ad85c4;
    return result;
}

void FUN_141096d70(SectorArray* list, unsigned index) {
    if (list->count <= 2) {
        if (list->sectors)
            list->count = 0;
        return;
    }
    unsigned previous = index ? index - 1 : list->count - 1;
    unsigned next = index < list->count - 1 ? index + 1 : 0;
    Sector* sectors = list->sectors;
    bool mergePrevious = sectors[previous].occupant == 0;
    bool mergeNext = sectors[next].occupant == 0;
    float start = mergePrevious ? sectors[previous].start : sectors[index].start;
    float end = mergeNext ? sectors[next].end : sectors[index].end;
    float width = wrapAngle(end - start);
    float halfWidth = 0.5f * width;
    float center = wrapAngle(start + halfWidth);
    Sector merged(center, width);
    sectors[index] = merged;
    if (mergePrevious && mergeNext && previous > next) {
        unsigned swap = next;
        next = previous;
        previous = swap;
    }
    if (mergeNext)
        list->FUN_1410a11d0(next, 1);
    if (mergePrevious)
        list->FUN_1410a11d0(previous, 1);
}
}   // namespace f4m_141096d70
