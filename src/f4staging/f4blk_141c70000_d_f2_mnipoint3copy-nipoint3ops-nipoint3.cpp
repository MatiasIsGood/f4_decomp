// src/f4staging/f4blk_141c70000_d_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141c7d930
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c7d930 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const float DAT_142c97370;
class NiColorA {
  public:
    float r, g, b, a;
};
class NiParticleInfo {
  public:
    NiPoint3 m_kVelocity;
    float m_fAge, m_fLifeSpan;
    char particleState[12];
};
class NiPSysData {
  public:
    char particleData[0x48];
    float *m_pfRadii, *m_pfSizes;
    char rotationData[0x38];
    NiParticleInfo *m_pkParticleInfo;
    char particleUpdates[0x18];
};
extern bool PackParticleStripUtil_GetVerts(const NiPoint3 **const previousDir, const NiPoint3 *point,
                                           const NiPoint3 *nextPoint, float size, NiPoint3 *const outPoint,
                                           NiPoint3 *const outNormal, NiPoint3 &outDir);

class BSStripPSysData : public NiPSysData {
  public:
    struct StripPoint {
        // The second half keeps the four vertices before age clipping.
        NiPoint3 position, vertices[8], direction, normals[3];
        NiColorA color;
        float size, radius, time;
    };
    struct StripData {
        StripPoint *points;
        int count, peakCount, capacity, first, end;
        float stripAge, lastTime;
        int Wrap(int index) const { return WrapIndex(index, capacity); }
        static int WrapIndex(int index, int capacity) {
            int rem = index % capacity;
            return rem < 0 ? rem + capacity : rem;
        }
    };
    StripData *pStripList;
    float fStartCapSize, fEndCapSize, fPointAge;
    unsigned short usMaxPointCount;
    bool bDoZPrePass;
    void UpdatePoints(unsigned short ausParticle, float afTime, NiPoint3 *apPositions, NiColorA *apColors);
};

// src: PC_PDB_2019 0x141c7d930
void BSStripPSysData::UpdatePoints(unsigned short ausParticle, float afTime, NiPoint3 *apPositions,
                                   NiColorA *apColors) {
    StripData &strip = pStripList[ausParticle];
    StripPoint *points = strip.points;
    const NiParticleInfo &particle = m_pkParticleInfo[ausParticle];
    if (particle.m_fAge <= particle.m_fLifeSpan) {
        if ((afTime - strip.lastTime > DAT_142c97370 || strip.count < 2) && strip.count < usMaxPointCount - 1)
            strip.lastTime = afTime;
        else {
            strip.end = strip.Wrap(strip.end - 1);
            --strip.count;
        }
        const NiPoint3 *pprevDir[3];
        pprevDir[0] = 0;
        pprevDir[1] = 0;
        pprevDir[2] = 0;
        int last = strip.Wrap(strip.end - 1);
        if (strip.count > 0) {
            if (strip.count > 1) {
                const StripPoint &before = points[strip.Wrap(last - 1)];
                pprevDir[0] = &before.direction;
                pprevDir[1] = &before.normals[0];
                pprevDir[2] = &before.normals[1];
            }

            PackParticleStripUtil_GetVerts(pprevDir, &points[last].position, &apPositions[ausParticle],
                                           points[last].size * points[last].radius, points[last].vertices,
                                           points[last].normals, points[last].direction);
            for (int i = 4; i < 8; ++i)
                points[last].vertices[i] = points[last].vertices[i - 4];
        } else
            pStripList[ausParticle].first = 0;
        int index = strip.end;
        if (strip.count > 0) {
            const StripPoint &before = points[strip.Wrap(index - 1)];
            pprevDir[0] = &before.direction;
            pprevDir[1] = &before.normals[0];
            pprevDir[2] = &before.normals[1];
        } else {
            pprevDir[0] = 0;
            pprevDir[1] = 0;
            pprevDir[2] = 0;
        }
        StripPoint &p = points[index];
        p.time = afTime;
        p.position = apPositions[ausParticle];
        p.size = m_pfSizes[ausParticle];
        p.radius = m_pfRadii[ausParticle];
        if (apColors)
            p.color = apColors[ausParticle];
        StripPoint &current = strip.points[index];
        PackParticleStripUtil_GetVerts(pprevDir, &current.position, 0, current.size * current.radius,
                                       current.vertices, current.normals, current.direction);
        ++strip.count;
        strip.end = strip.Wrap(strip.end + 1);
        if (strip.peakCount < strip.count)
            ++strip.peakCount;
    }
    int i = strip.first;
    while (i != strip.end) {

        const float maxAge = fPointAge;
        if (!(afTime - points[i].time > maxAge))
            break;
        const int capacity = strip.capacity;
        if (strip.count < 2) {
            strip.first = StripData::WrapIndex(strip.first + 1, capacity);
            --strip.count;
            i = strip.first;
        } else {
            const int nextIndex = StripData::WrapIndex(i + 1, capacity);
            const float nextTime = points[nextIndex].time;
            if (afTime - nextTime > maxAge) {
                strip.first = StripData::WrapIndex(strip.first + 1, capacity);
                --strip.count;
                i = strip.first;
            } else {
                float interval = (nextTime - points[i].time);
                float elapsed = (afTime - maxAge - points[i].time);
                float t = elapsed / interval;
                StripPoint &point = points[i];
                const StripPoint &next = points[nextIndex];
                for (unsigned j = 0; j < 4; ++j)
                    point.vertices[j] = point.vertices[j + 4] + (next.vertices[j] - point.vertices[j + 4]) * t;
                i = nextIndex;
            }
        }
    }
}
}   // namespace f4m_141c7d930
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
