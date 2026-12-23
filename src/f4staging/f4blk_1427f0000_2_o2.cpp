// src/f4staging/f4blk_1427f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <type_traits>

// @f4 0x1427f2900
namespace f4m_1427f2900 {
extern void* DAT_1430910f8[]; // ??_7BSImagespaceShaderHUDGlassClear@@6B@
extern void* DAT_143091190[]; // ??_7BSImagespaceShaderHUDGlassClear@@6BBSReloadShaderI@@@
extern void* DAT_1430911a8[]; // ??_7BSImagespaceShaderHUDGlassClear@@6BImageSpaceEffect@@@
extern const char DAT_143091208[]; // "ISHUDGlassClear"
extern const char DAT_143091218[]; // "BSImagespaceShaderHUDGlasslear" (sic)
extern const char DAT_143090b58[]; // "ISHUDGlass"

struct BSImagespaceShaderHUDGlassClear_Member
{
    void FUN_142805d00(int count); // constructor
    uint8_t unk00[0x70];
};

// src: RTTI
class BSImagespaceShaderHUDGlassClear
{
public:
    BSImagespaceShaderHUDGlassClear* FUN_1427f2900();
    void FUN_1428c8150(const char* name); // BSImagespaceShader constructor
    void FUN_1428c8fb0();                 // registers the shader

    void**   vtable;            // 0x000
    uint64_t unk008;
    void**   reloadVtable;      // 0x010, the BSReloadShaderI part
    uint8_t  unk018[0x100];
    void**   imageSpaceVtable;  // 0x118, the ImageSpaceEffect part
    uint8_t  unk120[0x38];
    BSImagespaceShaderHUDGlassClear_Member member; // 0x158
    const char* className;      // 0x1c8
    const char* shaderName;     // 0x1d0
    uint32_t    unk1D8;
};

// Constructor.
BSImagespaceShaderHUDGlassClear* BSImagespaceShaderHUDGlassClear::FUN_1427f2900()
{
    FUN_1428c8150(DAT_143091208);
    vtable = DAT_1430910f8;
    reloadVtable = DAT_143091190;
    imageSpaceVtable = DAT_1430911a8;
    member.FUN_142805d00(1);
    className = DAT_143091218;
    shaderName = DAT_143090b58;
    unk1D8 = 0;
    FUN_1428c8fb0();
    return this;
}
}   // namespace f4m_1427f2900

// @f4 0x1427f2ba0
namespace f4m_1427f2ba0 {
// src: RTTI
class BSReloadShaderI {
public:
    const void* reloadInterface;
};

// src: RTTI
class BSShader {
protected:
    const void* shaderInterface;
    uint64_t referenceCount;
    BSReloadShaderI reloadShader;
    std::aligned_storage<0x100, 8>::type shaderState;
};

// src: reasoned name, the effect allocates two entries during initialization.
class ImageSpacePassList {
private:
    std::aligned_storage<0x20, 8>::type passListState;
};

// src: RTTI
class ImageSpaceEffect {
protected:
    const void* effectInterface;
    std::aligned_storage<0x38, 8>::type effectState;
    ImageSpacePassList passes;
    std::aligned_storage<0x50, 8>::type renderState;
};

// src: reasoned name, these arrays store shader binding names.
struct ShaderBindingNames {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Reserve(uint32_t count);
    void Add(const char* name);
};

void FUN_141b10f40(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t, uint32_t);

inline void ShaderBindingNames::Reserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> resize(&allocator);
    FUN_141b10f40(&entries, resize, allocator.capacity, count, sizeof(const char*));
}

inline void ShaderBindingNames::Add(const char* name)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> resize(&allocator);
    const uint32_t index = entries.AddUninitialized(resize, allocator.capacity, sizeof(const char*));
    if (index != UINT32_MAX) {
        const char** entry = static_cast<const char**>(allocator.data) + index;
        if (entry) {
            *entry = name;
        }
    }
}

// src: RTTI
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
protected:
    const char* shaderName;
    const char* shaderFile;
    uint32_t techniqueIndex;
    std::aligned_storage<0x18, 8>::type techniqueState;
    ShaderBindingNames constantNames;
    ShaderBindingNames textureNames;
    ShaderBindingNames samplerNames;
};

void FUN_1428c8150(BSImagespaceShader*, const char*);
void FUN_142805d00(ImageSpacePassList*, uint32_t);
void FUN_1428c8fb0(BSImagespaceShader*);

// src: RTTI and the shader's name string.
class BSImagespaceShaderHUDGlassMarkers : public BSImagespaceShader {
public:
    BSImagespaceShaderHUDGlassMarkers* Initialize();

private:
    struct Geometry {
        void* object;
        void* data;

        void Reset()
        {
            object = nullptr;
            data = nullptr;
        }
    };
    Geometry markers;
    Geometry glass;
};

extern const struct ShaderVirtualTable DAT_143090f98;
extern const struct ShaderVirtualTable DAT_143091030;
extern const struct ShaderVirtualTable DAT_143091048;

BSImagespaceShaderHUDGlassMarkers* BSImagespaceShaderHUDGlassMarkers::Initialize()
{
    FUN_1428c8150(this, "ISHUDGlassMarkers");
    shaderInterface = &DAT_143090f98;
    markers.Reset();
    reloadShader.reloadInterface = &DAT_143091030;
    effectInterface = &DAT_143091048;
    glass.Reset();

    FUN_142805d00(&passes, 2);
    shaderName = "BSImagespaceShaderHUDGlassMarkers";
    shaderFile = "ISHUDGlass";
    constantNames.Reserve(constantNames.entries.size + 1);
    constantNames.Add("Color");
    textureNames.Add("Image");
    techniqueIndex = 0;
    FUN_1428c8fb0(this);
    return this;
}
}   // namespace f4m_1427f2ba0
