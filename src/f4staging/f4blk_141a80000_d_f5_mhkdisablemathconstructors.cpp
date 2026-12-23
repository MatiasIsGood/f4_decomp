// src/f4staging/f4blk_141a80000_d_f5_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a8d430
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141a8d430 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkSurfaceConstraintInfo {
    hkVector4f m_plane, m_velocity;
    float m_staticFriction, m_extraUpStaticFriction, m_extraDownStaticFriction, m_dynamicFriction;
    int m_priority;
};
struct hkSurfaceConstraintInteraction {
    unsigned char m_touched, m_stopped;
    float m_surfaceTime, m_penaltyDistance;
    int m_status;
};
struct hkSimplexSolverInput {
    hkVector4f m_position, m_velocity, m_maxSurfaceVelocity, m_upVector;
};
struct hkSimplexSolverOutput {
    hkVector4f m_position, m_velocity;
};
struct hkSimplexSolverInfo {
    struct SupportPlane {
        int m_index;
        const hkSurfaceConstraintInfo* m_constraint;
        hkSurfaceConstraintInteraction* m_interaction;
    } m_supportPlanes[4];
    int m_numSupportPlanes;
    hkSimdFloat32 m_currentTime;
    const hkSimplexSolverInput* m_input;
    hkSimplexSolverOutput* m_output;
};
extern void hkSimplexSolverSortInfo(hkSimplexSolverInfo&);
extern void hkSimplexSolverSolve3d(hkSimplexSolverInfo&, const hkSurfaceConstraintInfo&,
    const hkSurfaceConstraintInfo&, const hkSurfaceConstraintInfo&, unsigned, const hkVector4f&, hkVector4f&);
// @f4-second-body 0x141a8c970
static int FUN_141a8c970(const hkSurfaceConstraintInfo& surface, const hkVector4f& velocity) {
    hkVector4f relative;
    relative.setSub(velocity, surface.m_velocity);
    hkSimdFloat32 speed = relative.dot<3>(surface.m_plane);
    return speed < hkSimdFloat32::fromFloat(-0.001f);
}
extern void FUN_141a8c9d0(const hkSimplexSolverInfo&, const hkSurfaceConstraintInfo&,
    const hkVector4f&, hkVector4f&);
extern void FUN_141a8cd10(hkSimplexSolverInfo&, const hkSurfaceConstraintInfo&,
    const hkSurfaceConstraintInfo&, const hkVector4f&, hkVector4f&);

void FUN_141a8d430(hkSimplexSolverInfo& info) {
    hkSimplexSolverInfo::SupportPlane* planes = info.m_supportPlanes;
    for (;;) {
        switch (info.m_numSupportPlanes) {
        case 1:
            FUN_141a8c9d0(info, *planes[0].m_constraint, info.m_input->m_velocity, info.m_output->m_velocity);
            return;
        case 2: {
            hkVector4f velocity;
            FUN_141a8c9d0(info, *planes[1].m_constraint, info.m_input->m_velocity, velocity);
            if (!FUN_141a8c970(*planes[0].m_constraint, velocity)) {
                info.m_output->m_velocity = velocity;
                planes[0] = planes[1];
                info.m_numSupportPlanes = 1;
            } else {
                FUN_141a8cd10(info, *planes[0].m_constraint, *planes[1].m_constraint, info.m_input->m_velocity, info.m_output->m_velocity);
            }
            return;
        }
        case 3: {
            hkVector4f velocity;
            FUN_141a8c9d0(info, *planes[2].m_constraint, info.m_input->m_velocity, velocity);
            if (!FUN_141a8c970(*planes[0].m_constraint, velocity) &&
                !FUN_141a8c970(*planes[1].m_constraint, velocity)) {
                info.m_output->m_velocity = velocity;
                planes[0] = planes[2];
                info.m_numSupportPlanes = 1;
                continue;
            }
            int i;
            for (i = 0; i < 2; ++i) {
                hkVector4f pairVelocity;
                FUN_141a8cd10(info, *planes[i].m_constraint, *planes[2].m_constraint, info.m_input->m_velocity, pairVelocity);
                if (!FUN_141a8c970(*planes[1-i].m_constraint, pairVelocity)) break;
            }
            if (i < 2) {
                planes[0] = planes[i];
                planes[1] = planes[2];
                --info.m_numSupportPlanes;
                continue;
            }
            hkSimplexSolverSolve3d(info, *planes[0].m_constraint, *planes[1].m_constraint, *planes[2].m_constraint,
                                  1, info.m_input->m_velocity, info.m_output->m_velocity);
            return;
        }
        case 4: {
            hkSimplexSolverSortInfo(info);
            int i;
            for (i = 0; i < 3; ++i) {
                hkVector4f tripleVelocity;
                hkSimplexSolverSolve3d(info, *planes[(i+1)%3].m_constraint, *planes[(i+2)%3].m_constraint,
                                       *planes[3].m_constraint, 0, info.m_input->m_velocity, tripleVelocity);
                if (!FUN_141a8c970(*planes[i].m_constraint, tripleVelocity)) {
                    // A failed plane test jumps directly to the shared three-plane retry.
                    goto reduceFour;
                }
            }

            {
                hkVector4f velocity = info.m_input->m_velocity;
                const hkSurfaceConstraintInfo& a = *planes[0].m_constraint;
                const hkSurfaceConstraintInfo& b = *planes[1].m_constraint;
                const hkSurfaceConstraintInfo& c = *planes[2].m_constraint;
                const hkSurfaceConstraintInfo& d = *planes[3].m_constraint;
                int count = info.m_numSupportPlanes;
                hkSimplexSolverSolve3d(info, a, b, c, 0, velocity, velocity);
                if (count == info.m_numSupportPlanes) hkSimplexSolverSolve3d(info, a, b, d, 0, velocity, velocity);
                if (count == info.m_numSupportPlanes) hkSimplexSolverSolve3d(info, a, c, d, 0, velocity, velocity);
                if (count == info.m_numSupportPlanes) hkSimplexSolverSolve3d(info, b, c, d, 0, velocity, velocity);
                info.m_output->m_velocity = velocity;
                int worst = 0;
                for (int j = 0; j < 4; ++j) worst = hkMath::max2(worst, planes[j].m_interaction->m_status);
                for (int j = 0; j < 4; ++j) {
                    if (worst == planes[j].m_interaction->m_status) {
                        planes[j] = planes[3];
                        break;
                    }
                }
                --info.m_numSupportPlanes;
                for (int j = 0; j < 3; ++j) planes[j].m_interaction->m_status = 0;
                continue;
            }
        reduceFour:
            planes[i] = planes[2];
            planes[2] = planes[3];
            info.m_numSupportPlanes = 3;
            continue;
        }
        default: return;
        }
    }
}
}   // namespace f4m_141a8d430
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
