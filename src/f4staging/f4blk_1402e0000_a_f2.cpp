// src/f4staging/f4blk_1402e0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x1402eadf0
namespace f4m_1402eadf0 {
class TESObjectCELL;
class TESObjectREFR;
class NiAVObject;
class BSTempEffectParticle;
class BSTempEffectDebris;
class NiPoint3 {
public:
    float x, y, z;
    void Normalize() {
        float v = x*x + y*y + z*z;
        float length = sqrtf(v);
        if (length > 0.000001f) {
            float scale = 1.0f / length;
            x *= scale;
            y *= scale;
            z *= scale;
        } else {
            x = 0; y = 0; z = 0;
        }
    }
};
class NiMatrix3 {
public:
    __m128 rows[3];
};
struct BGSDebrisData {
    char modelData[72];
    const char *filename;
    char modelState, percentage;
    unsigned char flags;
};
class BGSDebris {
public:
    char formAndPreloadable[40];
    BSSimpleList<BGSDebrisData *> DataList;
    void SpawnDebris(TESObjectCELL *, const NiPoint3 &, unsigned, float, TESObjectREFR *) const;
};
class MemoryManager {
public:
    void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern const NiPoint3 DAT_145c08da0;
extern void FUN_141b0f450(MemoryManager *, unsigned *);
extern float FUN_141b12f80();
extern void FUN_141b92840(NiMatrix3 *, float, float, float);
extern void FUN_14072f230(void *, TESObjectCELL *, float, const char *, TESObjectREFR *,
    const NiPoint3 &, const NiMatrix3 &, const NiPoint3 &, const NiPoint3 &, float, bool, bool, bool);
extern float FUN_141b12e50(float, float);
extern BSTempEffectParticle *FUN_140734560(TESObjectCELL *, float, const char *, const NiPoint3 &,
    const NiPoint3 &, float, unsigned, NiAVObject *);

// src: PC_PDB_2019 0x1402eadf0
void BGSDebris::SpawnDebris(TESObjectCELL *apCell, const NiPoint3 &arLocation,
    unsigned auiNumParticles, float afScale, TESObjectREFR *apSourceRef) const
{
    if (!apCell)
        return;
    unsigned spawned = 0;
    for (const BSSimpleList<BGSDebrisData *> *node = &DataList; node; node = node->m_pkNext) {
        BGSDebrisData *data = node->m_item;
        if (!data || !data->filename || !data->percentage)
            continue;
        unsigned count = (data->percentage * auiNumParticles) / 100;
        if (!count) {
            if (spawned >= auiNumParticles)
                continue;
            count = 1;
        }
        for (unsigned i = 0; i < count; ++i) {
            if (data->flags & 1) {
                NiMatrix3 debrisRot;
                FUN_141b92840(&debrisRot, FUN_141b12f80(), FUN_141b12f80(), FUN_141b12f80());
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                void *storage = DAT_1438cc980.Allocate(72, 0, false);
                if (storage)
                    FUN_14072f230(storage, apCell, 90.0f, data->filename, apSourceRef, arLocation,
                        debrisRot, DAT_145c08da0, DAT_145c08da0, afScale, false, false, false);
            } else {
                NiPoint3 debrisVector;
                debrisVector.x = FUN_141b12e50(-1.0f, 1.0f);
                debrisVector.y = FUN_141b12e50(-1.0f, 1.0f);
                debrisVector.z = FUN_141b12e50(-1.0f, 1.0f);
                debrisVector.Normalize();
                FUN_140734560(apCell, 10.0f, data->filename, debrisVector, arLocation, 10.0f * afScale, 7, 0);
            }
            ++spawned;
        }
    }
}
}   // namespace f4m_1402eadf0
