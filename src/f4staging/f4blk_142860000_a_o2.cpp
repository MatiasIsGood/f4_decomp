// src/f4staging/f4blk_142860000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14286a720
namespace f4m_14286a720 {
struct Camera {
    char transformAndFrustum[0x170];
    float nearPlane, farPlane;
};
struct TargetInfo {
    uint32_t width, height;
    uint32_t renderProperties[6];
};
struct TextureBinding;
struct ConstantBuffer;
struct ImageSpaceFilter {
    char effectState[0x30];
    ConstantBuffer** passes;
    void* resources;
    void* renderTargets;
    TextureBinding** textures;
};
extern Camera* DAT_146721ae0;
extern bool DAT_1438c98a8;
extern TargetInfo DAT_14384fd30[];
extern float DAT_143850cb8, DAT_143850cbc;
extern uint32_t DAT_1438501f0, DAT_1438501f4;
extern float DAT_146723bbc;
extern uint32_t DAT_146723bd8;
extern const float* DAT_146723bc8;
void FUN_1428cdab0(TextureBinding* texture, uint32_t mode);
int32_t FUN_1428cda60(TextureBinding* texture);
void FUN_14282c460(ConstantBuffer* constants, uint32_t slot, float x, float y, float z, float w);
void FUN_14282c4a0(ConstantBuffer* constants, uint32_t slot, const float* data, uint32_t size);

bool FUN_14286a720(ImageSpaceFilter* effect) {
    const float nearPlane = DAT_146721ae0->nearPlane;
    const float farPlane = DAT_146721ae0->farPlane;
    const float depthRange = farPlane - nearPlane;
    const float depthProduct = farPlane * nearPlane;
    FUN_1428cdab0(effect->textures[3], DAT_1438c98a8 ? 1 : 0);
    FUN_1428cdab0(effect->textures[4], DAT_1438c98a8 ? 1 : 0);
    FUN_1428cdab0(effect->textures[5], DAT_1438c98a8 ? 1 : 0);
    FUN_14282c460(effect->passes[0], 1, -100000000.0f, nearPlane, depthRange, depthProduct);

    ConstantBuffer* pass = effect->passes[0];
    const int32_t targetIndex = FUN_1428cda60(effect->textures[0]);
    const float width = static_cast<float>(static_cast<uint32_t>(DAT_14384fd30[targetIndex].width * DAT_143850cb8));
    const float height = static_cast<float>(static_cast<uint32_t>(DAT_14384fd30[targetIndex].height * DAT_143850cbc));
    const float texelWidth = 1.0f / width, texelHeight = 1.0f / height;
    FUN_14282c460(pass, 0, texelWidth, texelHeight, width, height);
    FUN_14282c460(pass, 2, DAT_146723bbc, 0, 0, 0);
    const float inverseWidth = 1.0f / DAT_1438501f0;
    const float inverseHeight = 1.0f / DAT_1438501f4;
    float unitWeight = 1.0f;
    pass = effect->passes[2];
    FUN_14282c460(pass, 0, texelWidth, texelHeight, inverseWidth, inverseHeight);
    FUN_14282c460(pass, 1, -100000000.0f, nearPlane, depthRange, depthProduct);
    FUN_14282c460(pass, 2, 1, 0, 0, 0);
    FUN_14282c460(pass, 3, static_cast<float>(DAT_146723bd8), 0, 0, 0);
    FUN_14282c4a0(pass, 4, DAT_146723bc8, DAT_146723bd8 * sizeof(float));
    if (DAT_1438c98a8) {
        FUN_14282c460(pass, 3, static_cast<float>(DAT_146723bd8), 0, 0, 0);
        FUN_14282c4a0(pass, 4, DAT_146723bc8, DAT_146723bd8 * sizeof(float));
    } else {
        FUN_14282c460(pass, 3, 1, 0, 0, 0);
        FUN_14282c4a0(pass, 4, &unitWeight, sizeof(unitWeight));
    }
    pass = effect->passes[3];
    FUN_14282c460(pass, 0, texelWidth, texelHeight, inverseWidth, inverseHeight);
    FUN_14282c460(pass, 1, -100000000.0f, nearPlane, depthRange, depthProduct);
    FUN_14282c460(pass, 2, 0, 1, 0, 0);
    if (DAT_1438c98a8) {
        FUN_14282c460(pass, 3, static_cast<float>(DAT_146723bd8), 0, 0, 0);
        FUN_14282c4a0(pass, 4, DAT_146723bc8, DAT_146723bd8 * sizeof(float));
    } else {
        FUN_14282c460(pass, 3, 1, 0, 0, 0);
        FUN_14282c4a0(pass, 4, &unitWeight, sizeof(unitWeight));
    }
    return true;
}
}   // namespace f4m_14286a720

// @f4 0x14286ab50
namespace f4m_14286ab50 {
extern "C" bool FUN_14286ac00();
extern "C" float DAT_146723bc0;

extern "C" bool FUN_14286ab50(float value)
{
    float saved = DAT_146723bc0;
    DAT_146723bc0 = value;
    if (!FUN_14286ac00()) {
        DAT_146723bc0 = saved;
        return false;
    }
    return true;
}
}   // namespace f4m_14286ab50

// @f4 0x14286aee0
namespace f4m_14286aee0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void FUN_14010d0b0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_14286aee0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_14286aee0

// @f4 0x14286af70
namespace f4m_14286af70 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_14286af70(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14286af70

// @f4 0x14286af90
namespace f4m_14286af90 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_14286af90(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14286af90

// @f4 0x14286afc0
namespace f4m_14286afc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142869f20(void*, int);

void* FUN_14286afc0(void* apArg1, int apArg2)
{
    FUN_142869f20(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14286afc0
