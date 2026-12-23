// src/f4staging/f4blk_140a20000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140a27820
namespace f4m_140a27820 {
// addr: 0x140a27820
// src: reasoned name (PC_PDB_2019 0x140a27820, hit indicator lambda)

class NiPoint3_140a27820
{
public:
    float x;
    float y;
    float z;
};

struct Actor_140a27820;

struct HitIndicatorData_140a27820
{
    uint64_t uiTimestamp;
    float fAngle;
    float fAlpha;
};

struct ActorPtr_140a27820
{
    Actor_140a27820* pActor;
};

struct HitIndicatorLambda_140a27820
{
    const NiPoint3_140a27820* pPlayerPos;
    const float* pPlayerHeading;
};

const NiPoint3_140a27820& FUN_140d704e0(const Actor_140a27820* actor);

extern uint64_t DAT_145b5b6d8;
extern unsigned int DAT_143760738;
extern const float DAT_142c4b1a0;
extern const float DAT_142c4b7a8;
extern const float DAT_142c48d60;
extern const float DAT_142c4b1b4;

void FUN_140a27820(HitIndicatorLambda_140a27820* self, HitIndicatorData_140a27820* arHit, ActorPtr_140a27820* arspActor)
{
    float ratio = (float)(DAT_145b5b6d8 - arHit->uiTimestamp) / (float)DAT_143760738;
    float alpha;
    if (!(ratio >= DAT_142c4b1a0)) {
        alpha = DAT_142c4b7a8;
    } else {
        float t = ratio - DAT_142c4b1a0;
        alpha = (DAT_142c48d60 - t * t * DAT_142c4b1b4) * DAT_142c4b7a8;
    }
    arHit->fAlpha = alpha;

    const NiPoint3_140a27820* origin = self->pPlayerPos;
    const NiPoint3_140a27820& loc = FUN_140d704e0(arspActor->pActor);
    float dx = loc.x - origin->x;
    float dy = loc.y - origin->y;
    float dz = loc.z - origin->z;
    float lenSq = dx * dx + dy * dy + dz * dz;
    float angle = lenSq == 0.0f ? 0.0f : -atan2f(dy, dx) - *self->pPlayerHeading;
    arHit->fAngle = angle;
}
}   // namespace f4m_140a27820

// @f4 0x140a27b70
namespace f4m_140a27b70 {
struct WeightedEntry {
    void* item;
    float lower, upper;
    unsigned type;
    unsigned char flags;

    bool operator==(const WeightedEntry& other) const {
        return item == other.item && lower == other.lower && upper == other.upper &&
               type == other.type && flags == other.flags;
    }
};

struct WeightedEntries {
    WeightedEntry* entries;
    unsigned capacity;
    unsigned allocatorState;
    unsigned count;
};

bool FUN_140a27b70(const WeightedEntries& left, const WeightedEntries& right) {
    bool equal = false;
    if (right.count == left.count) {
        equal = true;
        for (unsigned i = 0; i < left.count && equal; ++i)
            equal = left.entries[i] == right.entries[i];
    }
    return equal;
}
}   // namespace f4m_140a27b70
