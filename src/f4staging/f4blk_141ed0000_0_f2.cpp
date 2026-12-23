// src/f4staging/f4blk_141ed0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141ed0150
namespace f4m_141ed0150 {
class hkbBehaviorGraph;
class hkbClipGenerator;
class hkbContext;
class hkbDockingGenerator;
class hkbNode;
class hkbBehaviorGraph {
public:
    hkbNode * getNodeClone(hkbNode *) const;
};
class hkbClipGenerator {
public:
    float getDurationLocalTime() const;
};
class hkbDockingGenerator {
protected:
    void intializeDockingInterval(hkbContext const & context);
    hkbClipGenerator * findFirstLeafWardClip(hkbContext const &, hkbNode *) const;
};

extern float DAT_143863e84;

// src: PC_PDB_2019 0x141ed0150
void hkbDockingGenerator::intializeDockingInterval(hkbContext const & context)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&context;
    int64_t v1;
    int64_t v2;
    uint8_t *this_00;
    uint8_t *v3;
    int64_t v4;
    uint8_t *this_01;
    int v5;
    float v6;
    float v7;

    *(float *)(self + 0xd0) = DAT_143863e84;
    *(float *)(self + 0xd4) = DAT_143863e84;
    if (!((*(int *)(self + 0xc0) == -1) || (*(int *)(self + 0xc4) == -1))) {
        this_00 = ((uint8_t *)(((hkbDockingGenerator *)(self))->findFirstLeafWardClip(*(hkbContext const *)(a1), (hkbNode *)(*(uint8_t **)(self + 0xb8)))));
        if ((this_00 != (uint8_t *)0x0) && (v1 = *(int64_t *)(this_00 + 0x98), v1 != 0)) {
            v6 = ((hkbClipGenerator *)(this_00))->getDurationLocalTime();
            v5 = 0;
            if (0 < *(int *)(v1 + 0x18)) {
                v4 = 0;
                do {
                    v2 = *(int64_t *)(v1 + 0x10);
                    if (*(int *)(v2 + 8 + v4) == *(int *)(self + 0xc0)) {
                        if (*(char *)(v2 + 0x19 + v4) != '\0') {
                            v7 = *(float *)(v2 + v4);
                        }
                        else {
                            if (*(char *)(v2 + 0x18 + v4) != '\0') {
                                v7 = v6 + *(float *)(v2 + v4);
                            }
                            else {
                                v7 = *(float *)(v2 + v4);
                            }
                            if (!(0.0f <= v7)) {
                                v7 = 0.0f;
                            }
                            if (v7 > v6) {
                                v7 = v6;
                            }
                        }
                        *(float *)(self + 0xd0) = v7;
                        if (0.0f < *(float *)(self + 0xd4)) break;
                    }
                    v2 = *(int64_t *)(v1 + 0x10);
                    if (*(int *)(v2 + 8 + v4) == *(int *)(self + 0xc4)) {
                        if (*(char *)(v2 + 0x19 + v4) != '\0') {
                            v7 = *(float *)(v2 + v4);
                        }
                        else {
                            if (*(char *)(v2 + 0x18 + v4) != '\0') {
                                v7 = v6 + *(float *)(v2 + v4);
                            }
                            else {
                                v7 = *(float *)(v2 + v4);
                            }
                            if (!(0.0f <= v7)) {
                                v7 = 0.0f;
                            }
                            if (v7 > v6) {
                                v7 = v6;
                            }
                        }
                        *(float *)(self + 0xd4) = v7;
                        if (0.0f < *(float *)(self + 0xd0)) break;
                    }
                    v5 = v5 + 1;
                    v4 = v4 + 0x20;
                } while (v5 < *(int *)(v1 + 0x18));
            }
            if ((DAT_143863e84 == *(float *)(self + 0xd0)) || (DAT_143863e84 == *(float *)(self + 0xd4))) {
                *(float *)(self + 0xd0) = DAT_143863e84;
                *(float *)(self + 0xd4) = DAT_143863e84;
            }
        }
    }
    else {
        this_01 = *(uint8_t **)(a1 + 8);
        if (this_01 == (uint8_t *)0x0) {
            this_01 = *(uint8_t **)(*(int64_t *)a1 + 0x80);
        }
        v3 = ((uint8_t *)(((hkbBehaviorGraph *)(this_01))->getNodeClone((hkbNode *)(*(uint8_t **)(self + 0xb8)))));
        v1 = *(int64_t *)(v3 + 0x78);
        if (*(float *)(v1 + 0x80) != 0.0f) {
            *(uint32_t *)(self + 0xd0) = 0;
            *(uint32_t *)(self + 0xd4) = *(uint32_t *)(v1 + 0x80);
            return;
        }
    }
    return;
}
}   // namespace f4m_141ed0150
