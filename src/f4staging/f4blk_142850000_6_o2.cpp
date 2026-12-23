// src/f4staging/f4blk_142850000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1428568b0
namespace f4m_1428568b0 {
struct Point3 {
    float x, y, z;

    Point3& operator=(const Point3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct CameraParent {
    uint8_t unknown00[0x60];
    Point3 position;
};

struct Camera {
    uint8_t unknown00[0x28];
    CameraParent* parent;
};

struct RenderPass {
    uint8_t unknown00[0x10];
    Camera* camera;
};

struct RenderTargets;
struct Renderer;
extern RenderTargets DAT_14384fd30;
extern Renderer DAT_146541ef0;
extern Camera* DAT_146721ae0;
extern Camera* DAT_146723238;
extern Camera* DAT_1467232f8;
extern RenderPass* DAT_146723350;
extern RenderPass* DAT_146723358;
extern uint32_t DAT_146721ccc;
extern Point3 DAT_146721d00;
extern const Point3 DAT_145c08da0;
extern float DAT_1438c9378, DAT_1438c937c;
extern float DAT_1467231b8, DAT_1467231bc;

void FUN_141d318b0(RenderTargets*, uint32_t slot, int target, uint32_t mode);
void FUN_141d31940(RenderTargets*, uint32_t buffer, uint32_t mode, uint32_t slice, bool readOnly);
void FUN_14282f1a0(RenderPass*);
void FUN_14282f2e0(RenderPass*);
void FUN_141d215c0(Renderer*, Camera*, bool useCamera, float horizontalScale, float verticalScale);
void FUN_14282f110(RenderPass*, uint32_t group, bool enabled);
void FUN_14282de60(RenderPass*);

// src: the renderer binds six color slots, selects a depth buffer, and switches between two pass cameras.
void ConfigureRenderPassCameras()
{
    DAT_146721ae0 = DAT_146723238;
    // Keep target 1 in the first slot and unbind the other five.
    FUN_141d318b0(&DAT_14384fd30, 0, 1, 3);
    FUN_141d318b0(&DAT_14384fd30, 1, -1, 3);
    FUN_141d318b0(&DAT_14384fd30, 2, -1, 3);
    FUN_141d318b0(&DAT_14384fd30, 3, -1, 3);
    FUN_141d318b0(&DAT_14384fd30, 4, -1, 3);
    FUN_141d318b0(&DAT_14384fd30, 5, -1, 3);
    FUN_141d31940(&DAT_14384fd30, 1, 3, 0, false);
    FUN_14282f1a0(DAT_146723350);
    DAT_146723358->camera = DAT_1467232f8;

    if (DAT_146721ccc == 3) {
        FUN_14282f2e0(DAT_146723350);
        FUN_141d215c0(&DAT_146541ef0, DAT_1467232f8, true, DAT_1467231b8, DAT_1438c9378);
        DAT_146721d00 = DAT_146723238->parent->position;
        FUN_14282f2e0(DAT_146723358);
        DAT_146721d00 = DAT_145c08da0;
        FUN_141d215c0(&DAT_146541ef0, DAT_146723238, true, DAT_1467231bc, DAT_1438c937c);
    }
    FUN_14282f110(DAT_146723350, 8, false);
    FUN_14282de60(DAT_146723350);
    if (DAT_146721ccc != 3) {
        FUN_141d215c0(&DAT_146541ef0, DAT_1467232f8, true, DAT_1467231b8, DAT_1438c9378);
        DAT_146721d00 = DAT_146723238->parent->position;
        FUN_14282f2e0(DAT_146723358);
        DAT_146721d00 = DAT_145c08da0;
        FUN_141d215c0(&DAT_146541ef0, DAT_146723238, true, DAT_1467231bc, DAT_1438c937c);
    }
}
}   // namespace f4m_1428568b0

// @f4 0x142856b70
namespace f4m_142856b70 {
// The renderer's cached pipeline state: what is bound, and which parts changed.
struct ShadowState_142856b70
{
    uint32_t dirtyFlags;           // 0x00
    uint32_t unk04[4];                   // 0x04
    uint32_t textureChangedMask;      // 0x14
    uint8_t unk18[0xb8 - 0x18];
    uint32_t unkb8;                      // 0xb8, depth-stencil group (flag 8)
    uint32_t unkbc;                      // 0xbc
    uint32_t unkc0;                      // 0xc0, depth-stencil group (flag 8)
    uint8_t unkc4[0xd0 - 0xc4];
    uint32_t unkd0;                      // 0xd0, rasterizer group (flag 0x10)
    uint8_t unkd4[0x3e0 - 0xd4];
    void* textures[16];             // 0x3e0
};

// Per-context renderer data; the shadow state sits 0x1b70 bytes in.
struct RenderContext_142856b70
{
    uint8_t unk0000[0x1b70];
    ShadowState_142856b70 stateBlock;     // 0x1b70
};

// The layer count of a render target's surface.
struct RenderTargetSurface
{
    uint8_t unk00[0x1c];
    int32_t unk1c;                       // 0x1c
};

// The camera a pass renders from; its position sits in the node at 0x28.
struct RenderCameraNode
{
    uint8_t unk00[0x60];
    float x;                             // 0x60
    float y;                             // 0x64
    float z;                             // 0x68
};

struct RenderCamera
{
    uint8_t unk00[0x28];
    RenderCameraNode* node;              // 0x28
};

// A render target the pass draws into.
struct Target_142856b70
{
    uint8_t unk000[0x498];
    RenderTargetSurface* surface;        // 0x498
    uint8_t unk4a0[0x560 - 0x4a0];
    uint32_t unk560;                     // 0x560
};

// Renderer settings: whether the pass runs.
struct RenderPassSettings
{
    uint8_t unk000[0x226];
    bool unk226;                         // 0x226
    bool enabled;                        // 0x227
};

extern __declspec(thread) RenderContext_142856b70* DAT_146a8cb20;
extern RenderContext_142856b70* DAT_1461ddc68;

extern RenderPassSettings* DAT_1467231b0;
extern float DAT_1467231b8;
extern float DAT_1467231bc;
extern const float DAT_1438c9378;
extern const float DAT_1438c937c;
extern Target_142856b70* DAT_146723350;
extern Target_142856b70* DAT_146723358;
extern void* DAT_1467232f8;
extern RenderCamera* DAT_146723238;
extern void* DAT_146721ae0;
extern void* DAT_1467232d0;
extern void* DAT_1467232d8;
extern bool DAT_146721bc6;
extern uint8_t DAT_146541ef0;
extern uint8_t DAT_14384fd30;
extern uint8_t DAT_1467236a0;
extern RenderPassSettings* DAT_146721b70;
extern float DAT_146721d00;
extern float DAT_146721d04;
extern float DAT_146721d08;
extern const float DAT_145c08da0;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;
extern void* DAT_1467220e8;
extern void (*DAT_1467232b8)(RenderCamera* camera);

void FUN_14282e190(Target_142856b70* target);
void FUN_14282e300(Target_142856b70* target);
void FUN_14282ef70(Target_142856b70* target, int mode, bool enable, int reference);
void FUN_14282f110(Target_142856b70* target, int mode, int value);
void FUN_14282ead0(Target_142856b70* target, int slot, int value);
void FUN_14282f080(Target_142856b70* target, bool enable);
void FUN_141d215c0(void* camera, void* source, bool apply, float near, float far);
void FUN_141d318b0(void* bindings, int index, int slot, int flags);
void FUN_141d31940(void* bindings, int index, int slot, int flags, bool apply);
void FUN_141d31ac0(void* bindings);
void FUN_142977ee0(void* pass, Target_142856b70* target);
void FUN_141ccd520(void* accumulator, Target_142856b70* target);
bool FUN_14282f1c0(Target_142856b70* target, int mode, bool enable, int reference);
void FUN_14282f020(Target_142856b70* target, int mode, bool enable);
void FUN_1428568b0();
void FUN_1427da0d0(void* pool, int size, int count, int flags, void* owner);

static inline ShadowState_142856b70* GetShadowState()
{
    RenderContext_142856b70* context = DAT_146a8cb20;
    return context != NULL ? &context->stateBlock : &DAT_1461ddc68->stateBlock;
}

static inline void SetShadowStateC0(uint32_t mode)
{
    ShadowState_142856b70* state = GetShadowState();
    if (state->unkc0 != mode)
    {
        state->dirtyFlags |= 8;
        state->unkc0 = mode;
    }
}

static inline void SetShadowStateB8(uint32_t mode)
{
    ShadowState_142856b70* state = GetShadowState();
    if (state->unkb8 != mode)
    {
        state->dirtyFlags |= 8;
        state->unkb8 = mode;
    }
}

static inline void SetShadowStateD0(uint32_t mode)
{
    ShadowState_142856b70* state = GetShadowState();
    if (state->unkd0 != mode)
    {
        state->dirtyFlags |= 0x10;
        state->unkd0 = mode;
    }
}

// Renders the pass for both targets from the scene camera, then restores
// the shader bindings and the cached depth and rasterizer state.
void FUN_142856b70()
{
    SetShadowStateD0(1);
    if (DAT_146721b70->unk226)
        SetShadowStateB8(1);
    FUN_141d215c0(&DAT_146541ef0, DAT_146723238, true, DAT_1467231bc, DAT_1438c937c);

    if (FUN_14282f1c0(DAT_146723350, 0, false, -1) || FUN_14282f1c0(DAT_146723358, 0, false, -1))
    {
        FUN_14282ef70(DAT_146723350, 0, false, -1);
        FUN_141d215c0(&DAT_146541ef0, DAT_1467232f8, true, DAT_1467231b8, DAT_1438c9378);
        RenderCameraNode* node = DAT_146723238->node;
        DAT_146721d00 = node->x;
        DAT_146721d04 = node->y;
        DAT_146721d08 = node->z;
        FUN_14282ef70(DAT_146723358, 0, false, -1);
        DAT_146721d00 = DAT_145c08da0;
        DAT_146721d04 = DAT_145c08da4;
        DAT_146721d08 = DAT_145c08da8;
        FUN_141d215c0(&DAT_146541ef0, DAT_146723238, true, DAT_1467231bc, DAT_1438c937c);
    }

    FUN_14282f110(DAT_146723350, 8, 0);
    FUN_14282ef70(DAT_146723350, 8, false, -1);
    FUN_141d215c0(&DAT_146541ef0, DAT_1467232f8, true, DAT_1467231b8, DAT_1438c9378);
    FUN_14282f110(DAT_146723358, 8, 0);
    FUN_14282ef70(DAT_146723358, 8, false, -1);
    FUN_141d215c0(&DAT_146541ef0, DAT_146723238, true, DAT_1467231bc, DAT_1438c937c);

    FUN_141d318b0(&DAT_14384fd30, 1, 32, 3);
    FUN_14282f020(DAT_146723350, 7, true);
    FUN_14282f110(DAT_146723350, 14, 0);
    FUN_141d318b0(&DAT_14384fd30, 1, -1, 3);
    FUN_1428568b0();
    DAT_1467232b8(DAT_146723238);

    SetShadowStateB8(0);
    SetShadowStateD0(1);
    SetShadowStateC0(0);

    if (DAT_146723350->surface->unk1c > 0)
    {
        FUN_1427da0d0(DAT_1467220e8, 0x48, 1, 2, NULL);
        FUN_141d318b0(&DAT_14384fd30, 0, 1, 3);
        FUN_141d31940(&DAT_14384fd30, 1, 3, 0, false);
        FUN_141d31ac0(&DAT_14384fd30);
        FUN_14282f110(DAT_146723350, 15, 0);
    }
}
}   // namespace f4m_142856b70

// @f4 0x142856fa0
namespace f4m_142856fa0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45(unsigned char);
};

extern Object* DAT_1467231e8;
extern float DAT_1438c9378;
extern float DAT_1438c937c;
extern float DAT_1467231b8;
extern float DAT_1467231bc;
extern void* DAT_146723238;
extern void* DAT_1467232f8;
extern void* DAT_146723350;
extern void* DAT_146723358;
int FUN_14282e800(void*);
void FUN_14282e820(void*, void*, float, float, float, float);
void FUN_14282ead0(void*, int, int);
void FUN_14282ebb0(void*, void*, int, void*);

void FUN_142856fa0()
{
    if (FUN_14282e800(DAT_146723350) != 0)
    {
        FUN_14282e820(DAT_146723350, DAT_1467232f8, DAT_1467231b8, DAT_1438c9378, DAT_1467231bc, DAT_1438c937c);
    }
    else
    {
        FUN_14282ead0(DAT_146723350, 0 + 6, 0);
        FUN_14282ead0(DAT_146723350, 0 + 5, 0);
    }
    if (FUN_14282e800(DAT_146723358) != 0)
    {
        FUN_14282e820(DAT_146723358, DAT_1467232f8, DAT_1467231b8, DAT_1438c9378, DAT_1467231b8, DAT_1438c9378);
    }
    else
    {
        FUN_14282ead0(DAT_146723358, 0 + 6, 0);
        FUN_14282ead0(DAT_146723358, 0 + 5, 0);
    }
    if (DAT_1467231e8 != 0)
    {
        DAT_1467231e8->vf45(0);
        FUN_14282ebb0(DAT_146723350, DAT_1467231e8, 1, DAT_146723238);
        DAT_1467231e8->vf45(1);
        return;
    }
}
}   // namespace f4m_142856fa0
