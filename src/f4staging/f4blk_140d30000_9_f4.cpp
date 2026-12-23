// src/f4staging/f4blk_140d30000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d39a60
namespace f4m_140d39a60 {
class NiFrustum {
public:
    float left;
};

class NiCamera {
public:
    uint64_t fields00[44];
    NiFrustum frustum;
};

class NiCullingProcess {
public:
    uint64_t fields00[3];
    NiCamera* pCamera;

    void SetFrustum(const NiFrustum& frustum);
};

class BSCullingProcess : public NiCullingProcess {
};

class TES {
public:
    void ResetAllMultiBoundNodes(BSCullingProcess* apCuller, bool abResetVisible, bool abResetFrustum);
    void UpdateMultiBoundVisibility(BSCullingProcess* apCuller);
};

class ShadowSceneNode {
public:
    void UpdateOcclusionPlaneVisibility(NiCamera* apCamera);
};

struct SceneGraphRoot {
    uint64_t fields00[40];
    NiCamera* pCamera;
};

extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern SceneGraphRoot* DAT_145aa4358;
    extern TES* DAT_145aa4288;
    extern bool DAT_145aa425c;
    extern ShadowSceneNode* DAT_146721b70;
    extern bool DAT_14609a270;
    BSCullingProcess* FUN_142857740();
}

class Main {
public:
    void OnIdle_MultiBoundCulling();
};

struct ScopedContextGuard {
    uint32_t oldContext;
    ScopedContextGuard(uint32_t newContext) : oldContext(DAT_146a8c9c0) {
        DAT_146a8c9c0 = newContext;
    }
    ~ScopedContextGuard() {
        DAT_146a8c9c0 = oldContext;
    }
};

// src: PC_PDB_2019 0x140d39a60
void Main::OnIdle_MultiBoundCulling() {
    ScopedContextGuard guard(30);
    NiCamera* camera = DAT_145aa4358->pCamera;
    BSCullingProcess* culler = FUN_142857740();
    DAT_145aa4288->ResetAllMultiBoundNodes(culler, true, true);
    if (DAT_145aa425c) {
        DAT_146721b70->UpdateOcclusionPlaneVisibility(camera);
        culler->pCamera = camera;
        culler->SetFrustum(camera->frustum);
        DAT_14609a270 = true;
        DAT_145aa4288->UpdateMultiBoundVisibility(culler);
        DAT_14609a270 = false;
    }
}
}   // namespace f4m_140d39a60
