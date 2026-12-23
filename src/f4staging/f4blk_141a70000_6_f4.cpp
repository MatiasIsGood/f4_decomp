// src/f4staging/f4blk_141a70000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a766e0
namespace f4m_141a766e0 {
struct hkArrayBase {
    __forceinline hkArrayBase() : data(0), size(0), capacityAndFlags(0x80000000) {}

    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct hknpWorld;
struct hknpRagdoll;
struct ControllerSetup;
class hknpRagdollController;
void FUN_141a74e20(hknpRagdollController* controller, hknpWorld* world, bool active);
class hknpRagdollKeyFrameHierarchyController;
void FUN_141a76b90(hknpRagdollKeyFrameHierarchyController* controller, hknpWorld* world, hknpRagdoll* ragdoll, bool reset);
void FUN_141a768f0(hknpRagdollKeyFrameHierarchyController* controller, ControllerSetup* setup);

class __declspec(novtable) hknpRagdollController {
public:
    __forceinline hknpRagdollController(hknpWorld* world) {
        FUN_141a74e20(this, world, true);
    }
    virtual ~hknpRagdollController();

    uint8_t unk08[0x38];
};

class hknpRagdollKeyFrameHierarchyController : public hknpRagdollController {
public:
    __forceinline hknpRagdollKeyFrameHierarchyController(hknpWorld* world, hknpRagdoll* ragdoll, ControllerSetup* setup)
        : hknpRagdollController(world), unk68(0), unk70(0) {
        FUN_141a76b90(this, world, ragdoll, true);
        FUN_141a768f0(this, setup);
    }
    virtual ~hknpRagdollKeyFrameHierarchyController();

    hkArrayBase unk40;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint8_t unk78[0x48];
    hkArrayBase unkc0;
    hkArrayBase unkd0;
};

// src: RTTI (hknpRagdollKeyFrameHierarchyController ctor)
hknpRagdollKeyFrameHierarchyController FUN_141a766e0(hknpWorld* world, hknpRagdoll* ragdoll, ControllerSetup* setup) {
    return hknpRagdollKeyFrameHierarchyController(world, ragdoll, setup);
}
}   // namespace f4m_141a766e0
