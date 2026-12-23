// src/f4staging/f4blk_1428b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1428bd020
namespace f4m_1428bd020 {
void FUN_141bb6510();

void FUN_1428bd020(void)
{
    FUN_141bb6510();
    return;
}
}   // namespace f4m_1428bd020

// @f4 0x1428bd030
namespace f4m_1428bd030 {
class NiObject;

class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state) throw();

static inline void* HeapAllocate(size_t size, uint32_t alignment) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, alignment, true);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ContextSave() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct BSMeshLODTriShapeData {
    void* vftable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    uint64_t flags108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    uint8_t type158;
    uint8_t unk159;
    uint16_t unk15a;
    uint32_t unk15c;
    void* unk160;
    void* unk168;
    uint32_t uiNumPrimitivesA[3];
};

extern const unsigned char DAT_14309bb68[];
void FUN_141bb6640(void* object) throw();

class BSMeshLODTriShape {
public:
    // src: PC_PDB_2019 0x1428bd030
    static NiObject* CreateObject();
};

NiObject* BSMeshLODTriShape::CreateObject()
{
    ContextSave context(0x3b);
    BSMeshLODTriShapeData* mesh = (BSMeshLODTriShapeData*)HeapAllocate(0x180, 0x10);
    if (mesh != nullptr) {
        FUN_141bb6640(mesh);
        void** vtableSlot = &mesh->vftable;
        mesh->type158 = 5;
        *vtableSlot = (void*)DAT_14309bb68;
        mesh->flags108 |= 0x1000;
        uint32_t* counts = mesh->uiNumPrimitivesA;
        for (int i = 3; i != 0; --i)
            *counts++ = 0;
        return (NiObject*)mesh;
    }
    return nullptr;
}
}   // namespace f4m_1428bd030

// @f4 0x1428bd110
namespace f4m_1428bd110 {
extern const void* DAT_14309bb68[];

// BSTriShape -> BSGeometry -> NiAVObject -> NiObjectNET -> NiObject -> NiRefObject (RTTI); only the fields this
// constructor touches are declared.
class BSMeshLODTriShape {
public:
    BSMeshLODTriShape();

    const void* const* vtable;  // 000
};

void FUN_141bb6640(BSMeshLODTriShape* shape);

// src: RTTI (default constructor: stores the BSMeshLODTriShape vtable after the BSTriShape base constructor)
BSMeshLODTriShape::BSMeshLODTriShape()
{
    FUN_141bb6640(this);
    uint8_t* object = reinterpret_cast<uint8_t*>(this);
    uint8_t& geometryType = *(object + 0x158);
    geometryType = 5;
    vtable = DAT_14309bb68;
    uint64_t& objectFlags = *reinterpret_cast<uint64_t*>(object + 0x108);
    objectFlags |= 0x1000;
    *reinterpret_cast<void**>(object + 0x170) = 0;
    *reinterpret_cast<uint32_t*>(object + 0x178) = 0;
}
}   // namespace f4m_1428bd110

// @f4 0x1428bd160
namespace f4m_1428bd160 {
class BSMeshLODTriShape {
public:
    unsigned int GetStartIndex(unsigned int aLodLevel) const;

    char pad[0x170];
    unsigned int uiNumPrimitivesA[3];   // 0x170
};

// src: PC_PDB_2019 0x1428bd160
unsigned int BSMeshLODTriShape::GetStartIndex(unsigned int aLodLevel) const
{
    unsigned int start = 0;
    if ((aLodLevel & 0x80) > 0) {
        aLodLevel &= ~0x80;
        for (unsigned int i = 0; i < aLodLevel; ++i)
            start += uiNumPrimitivesA[i];
    }
    return start * 3;
}
}   // namespace f4m_1428bd160

// @f4 0x1428bd1f0
namespace f4m_1428bd1f0 {
void FUN_1428bd270();

void FUN_1428bd1f0(void)
{
    FUN_1428bd270();
    return;
}
}   // namespace f4m_1428bd1f0

// @f4 0x1428bd200
namespace f4m_1428bd200 {
// A triangle shape whose index buffer holds several levels of detail.  src: RTTI
class BSMeshLODTriShape {
public:
    bool GetRenderable(uint32_t auiLODMode, uint32_t auiFadeLOD, bool abMeshLODFade);
    uint32_t GetNumPrimitivesAtLodMode(uint32_t auiLODMode) const;
};

// Whether the shape has triangles at its level of detail (or at the one it fades to).  src: PC_PDB_2019 0x1428bd200
bool BSMeshLODTriShape::GetRenderable(uint32_t auiLODMode, uint32_t auiFadeLOD, bool abMeshLODFade)
{
    bool bRenderable = GetNumPrimitivesAtLodMode(auiLODMode) != 0;
    if (abMeshLODFade)
        abMeshLODFade = GetNumPrimitivesAtLodMode(auiFadeLOD) != 0;
    return bRenderable || abMeshLODFade;
}
}   // namespace f4m_1428bd200

// @f4 0x1428bd270
namespace f4m_1428bd270 {
class BSMeshLODTriShape {
public:
    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const;
    unsigned char unk000[0x170];
    unsigned int uiNumPrimitivesA[3];
};

// src: PC_PDB_2019 0x1428bd270
unsigned int BSMeshLODTriShape::GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const
{
    unsigned int count = 0;
    if ((auiLODMode & 0x80u) > 0) {
        count = uiNumPrimitivesA[auiLODMode & ~0x80u];
    } else {
        for (unsigned int i = 0; i < auiLODMode; ++i)
            count += uiNumPrimitivesA[i];
    }
    return count;
}
}   // namespace f4m_1428bd270

// @f4 0x1428bd3d0
namespace f4m_1428bd3d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1428bd030();

void FUN_1428bd3d0(void)
{
    FUN_1428bd030();
    return;
}
}   // namespace f4m_1428bd3d0

// @f4 0x1428bd3f0
namespace f4m_1428bd3f0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

struct BSMeshLODTriShape;  // src: PDB 1.10.155

void FUN_141bb6680(BSMeshLODTriShape* self);                   // BSTriShape::~BSTriShape  // src: PDB 1.10.155
void FUN_141b0f2e0(void* cbuffer, void* ptr, bool shouldFree); // MemoryManager::Deallocate  // src: PDB 1.10.155
void FUN_141b0f450(void* cbuffer, unsigned* fence);            // MemoryManager::UpdateInitState  // src: PDB 1.10.155

// BSMeshLODTriShape::`scalar deleting destructor' (virtual slot 0)  // src: PDB 1.10.155
BSMeshLODTriShape* FUN_1428bd3f0(BSMeshLODTriShape* self, int flags)
{
    FUN_141bb6680(self);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, true);
    }
    return self;
}
}   // namespace f4m_1428bd3f0

// @f4 0x1428bd450
namespace f4m_1428bd450 {
class NiRTTI;
class BSMeshLODTriShape;
extern const NiRTTI DAT_1467331c0;

// src: RTTI identifies the receiver of FUN_1428bd450. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSMeshLODTriShape_GetRTTI(const BSMeshLODTriShape*)
{
    return &DAT_1467331c0;
}
}   // namespace f4m_1428bd450

// @f4 0x1428bd460
namespace f4m_1428bd460 {
extern "C" const char DAT_14309be70[];

extern "C" const char* FUN_1428bd460(uint32_t index)
{
    switch (index) {
    case 0: return "WorldViewProj";
    case 1: return "World";
    case 2: return "Bones";
    case 3: return "EyePosition";
    case 4: return "LandBlendParams";
    case 5: return "TexcoordOffset";
    case 6: return "TreeParams";
    case 7: return "IndexScale";
    case 8: return "HighDetailRange";
    case 9: return "TextureProj";
    case 10: return "LeftEyeCenter";
    case 11: return "RightEyeCenter";
    case 12: return "WorldMapOverlayParameters";
    default: return DAT_14309be70;
    }
}
}   // namespace f4m_1428bd460

// @f4 0x1428bd530
namespace f4m_1428bd530 {
// Maps a kind to a value (0 -> 4; 1,9 -> 3; 3,4,6 -> 1; anything else -> 0). Real names unknown.

int32_t FUN_1428bd530(uint32_t kind)
{
    switch (kind) {
    case 0:
        return 4;
    case 1:
        return 3;
    case 9:
        return 3;
    case 3:
        return 1;
    case 4:
        return 1;
    case 6:
        return 1;
    case 2:
        return 0;
    case 5:
        return 0;
    case 7:
        return 0;
    case 8:
        return 0;
    case 10:
        return 0;
    case 11:
        return 0;
    case 12:
        return 0;
    default:
        return 0;
    }
}
}   // namespace f4m_1428bd530

// @f4 0x1428bd5a0
namespace f4m_1428bd5a0 {
extern const char DAT_14309beb8[];  // "PointLightPosition"
extern const char DAT_14309bed0[];  // "PointLightColor"
extern const char DAT_143095968[];  // "DirLightDirection"
extern const char DAT_143095980[];  // "DirLightColor"
extern const char DAT_14309bee0[];  // "DirectionalAmbient"
extern const char DAT_14309bef8[];  // "AmbientSpecularTintAndFresnelPower"
extern const char DAT_14309bf20[];  // "MaterialData"
extern const char DAT_14309bf30[];  // "SpecularParam"
extern const char DAT_14309bf40[];  // "ShadowSampleParam"
extern const char DAT_14309bf58[];  // "ShadowLightCounts"
extern const char DAT_14309bf70[];  // "DirShadowMapProj"
extern const char DAT_14309bf88[];  // "SplitDistances"
extern const char DAT_143095990[];  // "AmbientColor"
extern const char DAT_14309bf98[];  // "EmitColor"
extern const char DAT_14309bfa8[];  // "SpecularColor"
extern const char DAT_14309bfb8[];  // "EnvmapData"
extern const char DAT_14309bfc8[];  // "ParallaxOccData"
extern const char DAT_14309bfd8[];  // "LODTexParams"
extern const char DAT_14309bfe8[];  // "MultiLayerParallaxData"
extern const char DAT_14309c000[];  // "LightingEffectParams"
extern const char DAT_14309c018[];  // "MenuScreenParams"
extern const char DAT_143095a90[];  // "AlphaTestRef"
extern const char DAT_143095aa0[];  // "VPOSOffset"
extern const char DAT_14309c030[];  // "ProjectedUVParams"
extern const char DAT_14309c048[];  // "ProjectedUVParams2"
extern const char DAT_14309c060[];  // "TintColor"
extern const char DAT_14309c070[];  // "WorldWetnessLevel"
extern const char DAT_14309c088[];  // "WorldRainLevel"
extern const char DAT_14309c098[];  // "SplitDistance"
extern const char DAT_14309c0b0[];  // "Add-your-constant-to-BSLightingShaderPixelConstants::GetString"

namespace BSLightingShaderPixelConstants {

const char* GetString(unsigned int auiIndex)  // src: PC_PDB_2019 0x1428bd5a0
{
    switch (auiIndex)
    {
    case 0:  return DAT_14309beb8;   // PointLightPosition
    case 1:  return DAT_14309bed0;   // PointLightColor
    case 2:  return DAT_143095968;   // DirLightDirection
    case 3:  return DAT_143095980;   // DirLightColor
    case 4:  return DAT_14309bee0;   // DirectionalAmbient
    case 5:  return DAT_14309bef8;   // AmbientSpecularTintAndFresnelPower
    case 6:  return DAT_14309bf20;   // MaterialData
    case 14: return DAT_14309bf30;   // SpecularParam
    case 15: return DAT_14309bf40;   // ShadowSampleParam
    case 13: return DAT_14309bf58;   // ShadowLightCounts
    case 16: return DAT_14309bf70;   // DirShadowMapProj
    case 17: return DAT_14309bf88;   // SplitDistances
    case 18: return DAT_143095990;   // AmbientColor
    case 7:  return DAT_14309bf98;   // EmitColor
    case 25: return DAT_14309bfa8;   // SpecularColor
    case 19: return DAT_14309bfb8;   // EnvmapData
    case 20: return DAT_14309bfc8;   // ParallaxOccData
    case 24: return DAT_14309bfd8;   // LODTexParams
    case 26: return DAT_14309bfe8;   // MultiLayerParallaxData
    case 27: return DAT_14309c000;   // LightingEffectParams
    case 28: return DAT_14309c018;   // MenuScreenParams
    case 8:  return DAT_143095a90;   // AlphaTestRef
    case 9:  return DAT_143095aa0;   // VPOSOffset
    case 10: return DAT_14309c030;   // ProjectedUVParams
    case 11: return DAT_14309c048;   // ProjectedUVParams2
    case 21: return DAT_14309c060;   // TintColor
    case 22: return DAT_14309c070;   // WorldWetnessLevel
    case 23: return DAT_14309c088;   // WorldRainLevel
    case 12: return DAT_14309c098;   // SplitDistance
    default: return DAT_14309c0b0;   // Add-your-constant...
    }
}

}  // namespace BSLightingShaderPixelConstants
}   // namespace f4m_1428bd5a0

// @f4 0x1428bd730
namespace f4m_1428bd730 {
namespace BSLightingShaderPixelConstants {
    unsigned int GetSize(unsigned int auiIndex, unsigned int auiTechnique);
}

// src: PC_PDB_2019 0x1428bd730
unsigned int BSLightingShaderPixelConstants::GetSize(unsigned int auiIndex, unsigned int auiTechnique)
{
    switch (auiIndex) {
    case 4:
        return 3;
    case 0:
        return 6;
    case 1:
        return 6;
    case 16:
        return 12;
    case 5:
        return 0;
    case 18:
        return 0;
    case 19:
        return 0;
    case 20:
        return 0;
    case 21:
        return 0;
    case 24:
        return 0;
    case 25:
        return 0;
    case 26:
        return 0;
    case 27:
        return 0;
    case 28:
        return 0;
    default:
        return 1;
    }
}
}   // namespace f4m_1428bd730

// @f4 0x1428bd7f0
namespace f4m_1428bd7f0 {
struct ShaderMacro {
    const char* name;
    const char* definition;
};

ShaderMacro* FUN_1428bd7f0(unsigned flags, ShaderMacro* macros)
{
    unsigned count = 0;
    if (flags & 0x1) {
        ShaderMacro& macro = macros[count++];
        macro.name = "VC";
        macro.definition = "";
    }
    if (flags & 0x2) {
        ShaderMacro& macro = macros[count++];
        macro.name = "SKINNED";
        macro.definition = "";
    }
    if (flags & 0x4) {
        ShaderMacro& macro = macros[count++];
        macro.name = "MODELSPACENORMALS";
        macro.definition = "";
    }
    if (flags & 0x8) {
        ShaderMacro& macro = macros[count++];
        macro.name = "PROJECTED_UV";
        macro.definition = "";
    }
    if (flags & 0x10) {
        ShaderMacro& macro = macros[count++];
        macro.name = "ANISO_LIGHTING";
        macro.definition = "";
    }
    if (flags & 0x20) {
        ShaderMacro& macro = macros[count++];
        macro.name = "PIPBOY_SCREEN";
        macro.definition = "";
    }
    if (flags & 0x80) {
        ShaderMacro& macro = macros[count++];
        macro.name = "MENU_SCREEN";
        macro.definition = "";
    }
    if (flags & 0x40) {
        ShaderMacro& macro = macros[count++];
        macro.name = "GRADIENT_REMAP";
        macro.definition = "";
    }
    switch ((flags >> 8) & 0x3f) {
    case 1: {
        ShaderMacro& macro = macros[count++];
        macro.name = "ENVMAP";
        macro.definition = "";
        break;
    }
    case 2: {
        ShaderMacro& macro = macros[count++];
        macro.name = "GLOWMAP";
        macro.definition = "";
        break;
    }
    case 3: {
        ShaderMacro& macro = macros[count++];
        macro.name = "PARALLAX";
        macro.definition = "";
        break;
    }
    case 4: {
        ShaderMacro& macro = macros[count++];
        macro.name = "FACE";
        macro.definition = "";
        break;
    }
    case 5: {
        ShaderMacro& macro = macros[count++];
        macro.name = "SKIN_TINT";
        macro.definition = "";
        break;
    }
    case 6: {
        ShaderMacro& macro = macros[count++];
        macro.name = "HAIR";
        macro.definition = "";
        break;
    }
    case 7: {
        ShaderMacro& macro = macros[count++];
        macro.name = "PARALLAX_OCC";
        macro.definition = "";
        break;
    }
    case 14: {
        ShaderMacro& macro = macros[count++];
        macro.name = "MULTI_INDEX";
        macro.definition = "";
        ShaderMacro& extraMacro = macros[count++];
        extraMacro.name = "SPARKLE";
        extraMacro.definition = "";
        break;
    }
    case 9: {
        ShaderMacro& macro = macros[count++];
        macro.name = "LODLANDSCAPE";
        macro.definition = "";
        break;
    }
    case 18: {
        ShaderMacro& macro = macros[count++];
        macro.name = "LODLANDSCAPE";
        macro.definition = "";
        ShaderMacro& extraMacro = macros[count++];
        extraMacro.name = "LODLANDNOISE";
        extraMacro.definition = "";
        break;
    }
    case 13: {
        ShaderMacro& macro = macros[count++];
        macro.name = "LODOBJECTS";
        macro.definition = "";
        break;
    }
    case 15: {
        ShaderMacro& macro = macros[count++];
        macro.name = "LODOBJECTSHD";
        macro.definition = "";
        break;
    }
    case 11: {
        ShaderMacro& macro = macros[count++];
        macro.name = "MULTI_LAYER_PARALLAX";
        macro.definition = "";
        ShaderMacro& extraMacro = macros[count++];
        extraMacro.name = "ENVMAP";
        extraMacro.definition = "";
        break;
    }
    case 12: {
        ShaderMacro& macro = macros[count++];
        macro.name = "TREE_ANIM";
        macro.definition = "";
        break;
    }
    case 16: {
        ShaderMacro& macro = macros[count++];
        macro.name = "EYE";
        macro.definition = "";
        break;
    }
    case 17: {
        ShaderMacro& macro = macros[count++];
        macro.name = "CLOUD";
        macro.definition = "";
        ShaderMacro& extraMacro = macros[count++];
        extraMacro.name = "INSTANCED";
        extraMacro.definition = "";
        break;
    }
    }
    macros[count].name = "DIRSPLITS";
    macros[count++].definition = "2";
    ShaderMacro& end = macros[count++];
    end.name = 0;
    end.definition = 0;
    return macros;
}
}   // namespace f4m_1428bd7f0

// @f4 0x1428bda90
namespace f4m_1428bda90 {
uint32_t FUN_1428bda90(uint32_t value)
{
    return value & 0x3f0f;
}
}   // namespace f4m_1428bda90

// @f4 0x1428bdaa0
namespace f4m_1428bdaa0 {
uint32_t FUN_1428bdaa0(uint32_t value)
{
    return value;
}
}   // namespace f4m_1428bdaa0

// @f4 0x1428bdab0
namespace f4m_1428bdab0 {
int FUN_1428bdab0(int value)
{
    return value;
}
}   // namespace f4m_1428bdab0

// @f4 0x1428bdac0
namespace f4m_1428bdac0 {
// Reasoned: sets flag 1, and clears flag 2 unless flag 4 is set.
uint32_t FUN_1428bdac0(uint32_t flags)
{
    if (!(flags & 4))
        flags &= ~2u;
    flags |= 1;
    return flags;
}
}   // namespace f4m_1428bdac0

// @f4 0x1428bdae0
namespace f4m_1428bdae0 {
uint32_t FUN_1428bdae0(uint32_t value)
{
    return value;
}
}   // namespace f4m_1428bdae0

// @f4 0x1428bdaf0
namespace f4m_1428bdaf0 {
char* FUN_1428bdaf0(unsigned flags, char* name, unsigned capacity)
{
    name[0] = '\0';
    if (flags == 0xffffffffu) {
        strcat_s(name, capacity, "Required ");
        return name;
    }

    switch ((flags >> 8) & 0x3f) {
    case 0:
        strcat_s(name, capacity, "None ");
        break;
    case 1:
        strcat_s(name, capacity, "EnvMap ");
        break;
    case 2:
        strcat_s(name, capacity, "Glowmap ");
        break;
    case 3:
        strcat_s(name, capacity, "Parallax ");
        break;
    case 4:
        strcat_s(name, capacity, "Face ");
        break;
    case 5:
        strcat_s(name, capacity, "SkinTint");
        break;
    case 6:
        strcat_s(name, capacity, "HairTint ");
        break;
    case 7:
        strcat_s(name, capacity, "ParallaxOcc ");
        break;
    case 9:
        strcat_s(name, capacity, "LODLand ");
        break;
    case 18:
        strcat_s(name, capacity, "LODLandNoise ");
        break;
    case 15:
        strcat_s(name, capacity, "LODObjectsHD ");
        break;
    case 11:
        strcat_s(name, capacity, "MultiLayerParallax ");
        break;
    case 14:
        strcat_s(name, capacity, "MultiIndexTriShapeSnow ");
        break;
    case 12:
        strcat_s(name, capacity, "TreeAnim ");
        break;
    case 16:
        strcat_s(name, capacity, "Eye ");
        break;
    case 17:
        strcat_s(name, capacity, "Cloud");
        break;
    case 20:
        strcat_s(name, capacity, "Dismember");
        break;
    default:
        strcat_s(name, capacity, "UNKNOWN ");
        break;
    }
    strcat_s(name, capacity, " - ");
    if (flags & 0x4)
        strcat_s(name, capacity, "Msn ");
    if (flags & 0x8)
        strcat_s(name, capacity, "Projuv ");
    if (flags & 0x10)
        strcat_s(name, capacity, "Aniso ");
    if (flags & 0x40)
        strcat_s(name, capacity, "GradientRemap ");
    return name;
}
}   // namespace f4m_1428bdaf0

// @f4 0x1428bde10
namespace f4m_1428bde10 {
struct Obj_1428bde10;
struct Pool_1428bde10;
extern Pool_1428bde10 DAT_1461e0900;

void FUN_141bb6090(Obj_1428bde10* self, Obj_1428bde10* dest);
void FUN_141d0d910(Pool_1428bde10* pool, void* handle);
void FUN_141d0d920(Pool_1428bde10* pool, void* handle);

struct Obj_1428bde10
{
    char pad00[0x170];
    void* handle;               // 0x170
    char pad178[0x54];
    uint32_t v1cc;
    uint32_t v1d0;
    uint32_t v1d4;
    uint32_t v1d8;

    void FUN_1428bde10(Obj_1428bde10* dest);
};

void Obj_1428bde10::FUN_1428bde10(Obj_1428bde10* dest)
{
    FUN_141bb6090(this, dest);
    if (dest->handle)
        FUN_141d0d920(&DAT_1461e0900, dest->handle);
    if (handle)
        FUN_141d0d910(&DAT_1461e0900, handle);
    dest->handle = handle;
    dest->v1cc = v1cc;
    dest->v1d0 = v1d0;
    dest->v1d4 = v1d4;
    dest->v1d8 = v1d8;
}
}   // namespace f4m_1428bde10
