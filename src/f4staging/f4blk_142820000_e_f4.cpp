// src/f4staging/f4blk_142820000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14282ebb0
namespace f4m_14282ebb0 {
class BSBatchRenderer;
class BSGeometry;
class BSRenderPass;
class BSShaderAccumulator;
class NiCamera;
namespace BSGraphics {
class OcclusionQuery;
class Renderer;
class State;
}
namespace BSGraphics {
class Renderer {
public:
    BSGraphics::OcclusionQuery * CreateOcclusionQuery();
};
class State {
public:
    void SetCameraData(NiCamera const *, bool, float, float);
};
}
class BSBatchRenderer {
public:
    static bool RenderPassImmediately(BSRenderPass *, unsigned int, bool);
    static void EndPass();
};
class BSShaderAccumulator {
public:
    void DoSunOcclusionQueury(BSGeometry * apSunGeometry, unsigned int aiTestNumber, NiCamera * apCamera);
};

extern uint8_t DAT_1461e0900;
extern uint8_t DAT_146541ef0;
extern uint8_t * DAT_1467329c0;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint8_t FUN_141d11c70(uint8_t *, uint8_t *);
uint8_t FUN_141d11ca0(uint8_t *, uint8_t *);

uint8_t FUN_14287d2e0(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint32_t, uint8_t, uint8_t * *);
void FUN_14287d350(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x14282ebb0
void BSShaderAccumulator::DoSunOcclusionQueury(BSGeometry * apSunGeometry, unsigned int aiTestNumber, NiCamera * apCamera)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apSunGeometry;
    uint8_t * a3 = (uint8_t *)apCamera;
    uint8_t *v3;
    uint64_t v4;
    uint8_t s88[96];

    MemoryContextScope ctx0(0x5a);
    if ((self[0x5c] != (uint8_t)0x0) || (3 <= aiTestNumber)) {
        return;
    }
    v4 = (uint64_t)aiTestNumber;
    if (self[v4 * 0x18 + 0x7c] != (uint8_t)0x0) {
        return;
    }
    v3 = *(uint8_t **)(self + v4 * 0x18 + 0x68);
    if (v3 == (uint8_t *)0x0) {
        v3 = ((uint8_t *)(((BSGraphics::Renderer *)((uint8_t *)&DAT_1461e0900))->CreateOcclusionQuery()));
        *(uint8_t **)(self + v4 * 0x18 + 0x68) = v3;
        if (v3 == (uint8_t *)0x0) {
            *(bool *)(self + v4 * 0x18 + 0x7c) = false;
            *(uint32_t *)(self + v4 * 0x18 + 0x78) = 0;
            *(uint32_t *)(self + v4 * 0x18 + 0x70) = 0;
            goto LAB_14282ec57;
        }
    }
    FUN_141d11c70(&DAT_1461e0900,v3);
    ((BSGraphics::State *)((uint8_t *)&DAT_146541ef0))->SetCameraData((NiCamera const *)(a3), false, 0.0f, 1.0f);
    FUN_14287d2e0(s88,DAT_1467329c0,*(uint8_t **)(a1 + 0x138),a1,0,'\0', (uint8_t **)0x0);
    BSBatchRenderer::RenderPassImmediately((BSRenderPass *)(s88), 0, false);
    BSBatchRenderer::EndPass();
    FUN_141d11ca0(&DAT_1461e0900,v3);
    *(uint32_t *)(self + v4 * 0x18 + 0x78) = 0;
    self[v4 * 0x18 + 0x7c] = (uint8_t)0x1;
    FUN_14287d350(s88);
LAB_14282ec57:
    ;
    return;
}
}   // namespace f4m_14282ebb0
