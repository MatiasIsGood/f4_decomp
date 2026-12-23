// src/f4staging/f4blk_1401c0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1401cfac0
namespace f4m_1401cfac0 {
extern float DAT_142c86928;
extern float DAT_1436d4068;
extern float DAT_1436d4080;
extern float DAT_1438c4fa8;

class NiPoint3 {
public:
    NiPoint3() {}
    float x;
    float y;
    float z;
};

class NiAVObject {
public:
    char cPad00[0xBC];
    float fWorldBoundRadius;
    char cPadC0[0x5C];
    unsigned char cFadeType;
};

class BSFadeNode : public NiAVObject {
public:
    void SetRange(float afNearDist, float afFarDist);
};

class TESObjectREFR {
public:
    static NiPoint3 GetBoundMax(NiAVObject* apObject);
};

// src: PC_PDB_2019 0x1401cfac0
void ConfigureFadeNodeRange(BSFadeNode& arFadeNode, float afCellWidthMultiplier, bool abMaxRange) {
    if (arFadeNode.cFadeType == 10) {
        arFadeNode.SetRange(DAT_1438c4fa8 * DAT_1436d4080, DAT_1438c4fa8);
        return;
    }
    float fRadius = arFadeNode.fWorldBoundRadius;
    if (fRadius < 0.001f) {
        fRadius = TESObjectREFR::GetBoundMax(&arFadeNode).z * 0.5f;
    }
    float fCellWidth = DAT_142c86928;
    float fFarDist = (fCellWidth * afCellWidthMultiplier) * 0.5f - (fCellWidth * 0.5f + fRadius);
    if (!abMaxRange) {
        float fMax = fRadius * DAT_1436d4068;
        if (fRadius != 0.0f && fMax < fFarDist) {
            fFarDist = fMax;
        }
    }
    arFadeNode.SetRange(fFarDist * DAT_1436d4080, fFarDist);
}
}   // namespace f4m_1401cfac0

// @f4 0x1401cfdf0
namespace f4m_1401cfdf0 {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

struct SourceData
{
    void* vtable;
    void* owner;
    const void* type;
    void* context;
    void* payload;
    uint32_t flags;
    Vector4 value;
};

struct SourceObject;
struct SourceObjectVTable
{
    void* inheritedMethods[59];
    bool (*HasValue)(SourceObject* object);
};

struct SourceObject
{
    const SourceObjectVTable* vtable;
    uint64_t objectState[9];
    const SourceData* data;
};

struct ValueRequest
{
    uint64_t requestState[39];
    SourceObject* source;
};

struct ValueOutput
{
    Vector4* value;
};

extern const void* DAT_146541fb0;

int32_t FUN_1401cfdf0(ValueOutput* output, const ValueRequest& request)
{
    SourceObject* source = request.source;
    if (source && source->vtable->HasValue(source))
    {
        const SourceData* data = source->data;
        if (data && data->type == DAT_146541fb0)
        {
            Vector4* value = output->value;
            value->x = data->value.x;
            value->y = data->value.y;
            value->z = data->value.z;
            value->w = data->value.w;
        }
    }
    return output->value->w > 0.0f;
}
}   // namespace f4m_1401cfdf0
