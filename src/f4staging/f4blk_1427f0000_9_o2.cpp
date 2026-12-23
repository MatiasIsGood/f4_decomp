// src/f4staging/f4blk_1427f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1427f90c0
namespace f4m_1427f90c0 {
// src: Reasoned from the heap allocator, size, and string entries.
class ShaderNameArray {
public:
    BSTArrayHeapAllocator heap;
    BSTArrayBase entries;

    void Reserve(uint32_t count);
    void PushBack(const char* const& name);
};

void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);

inline void ShaderNameArray::Reserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&heap);
    FUN_141b10f40(entries, allocator, heap.capacity, count, sizeof(const char*));
}

inline void ShaderNameArray::PushBack(const char* const& name)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&heap);
    uint32_t index = entries.AddUninitialized(allocator, heap.capacity, sizeof(const char*));
    if (index != UINT32_MAX) {
        new (static_cast<const char**>(heap.data) + index) const char*(name);
    }
}

// src: RTTI
class BSImagespaceShaderTemporalAAPowerArmorPipboy {
public:
    BSImagespaceShaderTemporalAAPowerArmorPipboy* FUN_1427f90c0();

    const void* shaderVtable;
    uint32_t unknown008;
    uint32_t unknown00C;
    const void* reloadShaderVtable;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0A0;
    uint64_t unknown0A8;
    uint64_t unknown0B0;
    uint64_t unknown0B8;
    uint64_t unknown0C0;
    uint64_t unknown0C8;
    uint64_t unknown0D0;
    uint64_t unknown0D8;
    uint64_t unknown0E0;
    uint64_t unknown0E8;
    uint64_t unknown0F0;
    uint64_t unknown0F8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    const void* effectVtable;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t effectInputs;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1A0;
    uint64_t unknown1A8;
    uint64_t unknown1B0;
    uint64_t unknown1B8;
    uint64_t unknown1C0;

    // src: Reasoned from the shader identifiers and the constant and texture names.
    const char* className;
    const char* techniqueName;
    uint32_t passCount;
    uint8_t shaderVariant;
    uint64_t unknown1E0;
    uint64_t unknown1E8;
    uint64_t unknown1F0;
    ShaderNameArray constantNames;
    ShaderNameArray textureNames;
};

extern const void* const DAT_14308d158[];
extern const void* const DAT_14308d1f0[];
extern const void* const DAT_14308d208[];

void FUN_1428c8150(BSImagespaceShaderTemporalAAPowerArmorPipboy* shader, const char* name);
void FUN_142805d00(uint64_t* effectInputs, uint32_t count);
void FUN_1428c8fb0(BSImagespaceShaderTemporalAAPowerArmorPipboy* shader);

// src: RTTI and the shader identifiers initialized by the constructor.
BSImagespaceShaderTemporalAAPowerArmorPipboy* BSImagespaceShaderTemporalAAPowerArmorPipboy::FUN_1427f90c0()
{
    FUN_1428c8150(this, "ISTemporalAAPowerArmorPipboy");
    shaderVtable = DAT_14308d158;
    reloadShaderVtable = DAT_14308d1f0;
    effectVtable = DAT_14308d208;
    FUN_142805d00(&effectInputs, 7);

    className = "BSImagespaceShaderTemporalAAPowerArmorPipboy";
    techniqueName = "ISTemporalAA";
    uint32_t constantCount = constantNames.entries.size + 7;
    uint32_t constantCapacity = constantNames.heap.capacity;
    constantNames.Reserve(constantCapacity > constantCount ? constantCapacity : constantCount);
    constantNames.PushBack("InverseSize_MaxUV");
    constantNames.PushBack("UVOffset_SampleWeight8_Zero");
    constantNames.PushBack("SampleWeights0123");
    constantNames.PushBack("SampleWeights4567");
    constantNames.PushBack("LowFrequency_HighFrequency_Sharpen_Overlay");
    constantNames.PushBack("PreviousInverseSize_PreviousMaxUV");

    textureNames.PushBack("source");
    textureNames.PushBack("accumulationBuffer");
    textureNames.PushBack("motionBuffer");
    textureNames.PushBack("depthBuffer");
    textureNames.PushBack("effectMask");

    shaderVariant = 4;
    passCount = 1;
    FUN_1428c8fb0(this);
    return this;
}
}   // namespace f4m_1427f90c0

// @f4 0x1427f9750
namespace f4m_1427f9750 {
extern const char DAT_1430920b8[], DAT_1430920d0[], DAT_143091664[], DAT_143091990[], DAT_1430920f8[], DAT_143092108[], DAT_143086e44[], DAT_143092118[], DAT_143084c60[];

// The shader class and secondary interfaces are named by RTTI.
class __declspec(novtable) NiRefObject {
public:
    virtual void ApplyShader();

private:
    void* identity;
};

class __declspec(novtable) BSReloadShaderI {
public:
    virtual void Reload();

private:
    unsigned char storage[0x100];
};

class __declspec(novtable) ImageSpaceEffect {
public:
    virtual void ApplyEffect();

private:
    unsigned char storage[0x38];
};

void FUN_141b10f40(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t,
                   uint32_t, uint32_t) throw();

struct ShaderParameterNames {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(const char* name) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(const char*));
        if (index == uint32_t(-1)) {
            return;
        }
        const char** slot = static_cast<const char**>(allocator.data) + index;
        if (slot) {
            *slot = name;
        }
    }
};

struct ImageSpaceParameters {
    unsigned char storage[0x18];
};

class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {};

class __declspec(novtable) BSImagespaceShader_FUN_1428c8150 : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader_FUN_1428c8150(const char* name) throw();

protected:
    ImageSpaceParameters vertexParameters;
    ImageSpaceParameters pixelParameters;
    unsigned char parameterState[0x40];
    const char* vertexProgram;
    const char* pixelProgram;
    uint32_t shaderVariant;
    unsigned char shaderMetadata[4];
    ShaderParameterNames vertexConstants;
    ShaderParameterNames pixelConstants;
    ShaderParameterNames pixelSamplers;
    ShaderParameterNames vertexSamplers;
};



class BSImagespaceShaderVLSApplication : public BSImagespaceShader_FUN_1428c8150 { // src: named vtables
public:
    BSImagespaceShaderVLSApplication() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void FUN_142805d00(ImageSpaceParameters*, uint32_t) throw();
void FUN_1428c8fb0(BSImagespaceShader_FUN_1428c8150*) throw();

BSImagespaceShaderVLSApplication::BSImagespaceShaderVLSApplication() throw()
    : BSImagespaceShader_FUN_1428c8150(DAT_1430920b8)
{
    FUN_142805d00(&vertexParameters, 4);
    uint32_t requested = pixelConstants.entries.size + 3;
    ShaderParameterNames& names = pixelConstants;
    vertexProgram = DAT_1430920d0;
    pixelProgram = DAT_143091664;
    const uint32_t capacity = pixelConstants.allocator.capacity;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        FUN_141b10f40(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add(DAT_143091990);
    names.Add(DAT_1430920f8);
    names.Add(DAT_143092108);
    pixelSamplers.Add(DAT_143086e44);
    pixelSamplers.Add(DAT_143092118);
    pixelSamplers.Add(DAT_143084c60);
    shaderVariant = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f9750

// @f4 0x1427f9b70
namespace f4m_1427f9b70 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        FUN_141b10f40(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = base.AddUninitialized(allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderVLSScatterAccum
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    void*& SliceState()
    {
        return *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x240);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143091ca8[];
extern void* DAT_143091d40[];
extern void* DAT_143091d58[];

void FUN_1428c8150(BSImagespaceShaderVLSScatterAccum* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderVLSScatterAccum* shader);

inline void ConstructShader(BSImagespaceShaderVLSScatterAccum* shader, const char* name, const char* typeName)
{
    FUN_1428c8150(shader, name);
    shader->primaryVtable = DAT_143091ca8;
    shader->shaderVtable = DAT_143091d40;
    shader->EffectVtable() = DAT_143091d58;
    shader->SliceState() = 0;
    FUN_142805d00(&shader->Passes(), 6);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISVLS_ScatterAccum";
}

BSImagespaceShaderVLSScatterAccum* FUN_1427f9b70(BSImagespaceShaderVLSScatterAccum* shader)
{
    ConstructShader(shader, "ISVLSScatterAccum", "BSImagespaceShaderVLSScatterAccum");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 16;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("lightcenter");
    constants.Append("lightposition");
    constants.Append("globalvieworigin");
    constants.Append("lightrightdir");
    constants.Append("lightspecularscale");
    constants.Append("lightspotdir");
    constants.Append("vls_numsamples_zfar_znear_zscale");
    constants.Append("localtolights");
    constants.Append("localtolightt");
    constants.Append("localtolightr");
    constants.Append("localtolightq");
    constants.Append("vlsattenuationscaleunknown");
    constants.Append("worldtolights");
    constants.Append("worldtolightt");
    constants.Append("worldtolightr");
    constants.Append("worldtolightq");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("ShadowMap");
    textures.Append("Depth");
    textures.Append("scatter");
    textures.Append("scatter_z");

    shader->Bindings().inputCount = 1;
    FUN_1428c8fb0(shader);
    return shader;
}
}   // namespace f4m_1427f9b70
