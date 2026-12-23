// src/f4staging/f4blk_1427e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1427e2740
namespace f4m_1427e2740 {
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
    unsigned char storage[0x70];
};

class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {};

class __declspec(novtable) BSImagespaceShader_FUN_1428c8150 : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader_FUN_1428c8150(const char* name) throw();

protected:
    ImageSpaceParameters parameters;
    const char* vertexProgram;
    const char* pixelProgram;
    uint32_t shaderVariant;
    unsigned char effectVariant;
    unsigned char shaderMetadata[0x1b];
    ShaderParameterNames constants;
    ShaderParameterNames samplers;
};

// src: RTTI and the ISAO program name.
class BSImagespaceShaderAmbientOcclusion : public BSImagespaceShader_FUN_1428c8150 {
public:
    BSImagespaceShaderAmbientOcclusion() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void FUN_142805d00(ImageSpaceParameters*, uint32_t) throw();
void FUN_1428c8fb0(BSImagespaceShader_FUN_1428c8150*) throw();

BSImagespaceShaderAmbientOcclusion::BSImagespaceShaderAmbientOcclusion() throw()
    : BSImagespaceShader_FUN_1428c8150("ISAO")
{
    FUN_142805d00(&parameters, 4);
    uint32_t requested = constants.entries.size;
    pixelProgram = "ISAO";
    ShaderParameterNames& names = constants;
    vertexProgram = "BSImagespaceShaderAmbientOcclusion";
    const uint32_t capacity = constants.allocator.capacity;
    requested += 3;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        FUN_141b10f40(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add("TexelSize");
    names.Add("CameraParams");
    names.Add("AOParams");
    samplers.Add("Image");
    samplers.Add("Depth");
    samplers.Add("Normals");
    shaderVariant = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427e2740

// @f4 0x1427e29b0
namespace f4m_1427e29b0 {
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

    void Reserve(uint32_t capacity, uint32_t requested) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        uint32_t desiredCapacity = requested;
        if (capacity > requested)
            desiredCapacity = capacity;
        FUN_141b10f40(&entries, allocate, capacity, desiredCapacity, sizeof(const char*));
    }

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
    unsigned char storage[0x70];
};

class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {};

class __declspec(novtable) BSImagespaceShader_FUN_1428c8150 : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader_FUN_1428c8150(const char* name) throw();

protected:
    ImageSpaceParameters parameters;
    const char* vertexProgram;
    const char* pixelProgram;
    uint32_t shaderVariant;
    unsigned char effectVariant;
    unsigned char shaderMetadata[0x1b];
    ShaderParameterNames constants;
    ShaderParameterNames samplers;
};


// src: RTTI and the ISAOGauss program name.
class BSImagespaceShaderAmbientOcclusionBlur : public BSImagespaceShader_FUN_1428c8150 {
public:
    BSImagespaceShaderAmbientOcclusionBlur() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void FUN_142805d00(ImageSpaceParameters*, uint32_t) throw();
void FUN_1428c8fb0(BSImagespaceShader_FUN_1428c8150*) throw();
extern const char DAT_142c5f3dc[];
extern const char DAT_1430927c8[];
extern const char DAT_1430927d8[];

BSImagespaceShaderAmbientOcclusionBlur::BSImagespaceShaderAmbientOcclusionBlur() throw()
    : BSImagespaceShader_FUN_1428c8150("ISAOGauss")
{
    FUN_142805d00(&parameters, 4);
    uint32_t requested = constants.entries.size;
    pixelProgram = "ISAOGauss";
    ShaderParameterNames& names = constants;
    vertexProgram = "BSImagespaceShaderAmbientOcclusionBlur";
    const uint32_t capacity = constants.allocator.capacity;
    requested += 8;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        FUN_141b10f40(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add("TexelSize");
    names.Add("CameraParams");
    names.Add("Direction");
    names.Add("Samples");
    names.Add("SampleWeights");
    names.Add("SampleWeights0");
    names.Add("SampleWeights1");
    names.Add("SampleWeights2");
    samplers.Add(DAT_142c5f3dc);
    samplers.Add("Depth");
    samplers.Add("Normals");
    shaderVariant = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427e29b0

// @f4 0x1427e2d40
namespace f4m_1427e2d40 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t FUN_141b10d80(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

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
        const uint32_t index = FUN_141b10d80(&base, &allocator, heap.capacity, sizeof(const char*));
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

struct BSImagespaceShaderBlur11
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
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

extern void* DAT_1430878a8[];
extern void* DAT_143087940[];
extern void* DAT_143087958[];

void FUN_1428c8150(BSImagespaceShaderBlur11* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBlur11* shader);

inline void ConstructShader(BSImagespaceShaderBlur11* shader, const char* name, const char* typeName)
{
    FUN_1428c8150(shader, name);
    shader->primaryVtable = DAT_1430878a8;
    shader->shaderVtable = DAT_143087940;
    shader->EffectVtable() = DAT_143087958;
    FUN_142805d00(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderBlur11* FUN_1427e2d40(BSImagespaceShaderBlur11* shader)
{
    ConstructShader(shader, "ISBlur11", "BSImagespaceShaderBlur11");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 12;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 5;
    FUN_1428c8fb0(shader);
    return shader;
}
}   // namespace f4m_1427e2d40
