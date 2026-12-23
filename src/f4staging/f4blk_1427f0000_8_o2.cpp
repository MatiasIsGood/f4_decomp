// src/f4staging/f4blk_1427f0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427f8210
namespace f4m_1427f8210 {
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
    unsigned char effectVariant;
    unsigned char shaderMetadata[3];
    ShaderParameterNames vertexConstants;
    ShaderParameterNames pixelConstants;
    ShaderParameterNames pixelSamplers;
    ShaderParameterNames vertexSamplers;
};




class BSImagespaceShaderSSLRPrepass : public BSImagespaceShader_FUN_1428c8150 { // src: named vtables
public:
    BSImagespaceShaderSSLRPrepass() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void FUN_142805d00(ImageSpaceParameters*, uint32_t) throw();
void FUN_1428c8fb0(BSImagespaceShader_FUN_1428c8150*) throw();

BSImagespaceShaderSSLRPrepass::BSImagespaceShaderSSLRPrepass() throw()
    : BSImagespaceShader_FUN_1428c8150("ISSSLRPrepass")
{
    FUN_142805d00(&vertexParameters, 3);
    pixelProgram = "ISSSLRPrepass";
    vertexProgram = "BSImagespaceShaderSSLRPrepass";
    pixelSamplers.Add("DepthSampler");
    pixelSamplers.Add("NormalSampler");
    pixelSamplers.Add("SSRMaskR_CubeMapG_EnvMapScaleBSampler");
    ShaderParameterNames& names = pixelConstants;
    uint32_t requested = pixelConstants.entries.size;
    const uint32_t capacity = pixelConstants.allocator.capacity;
    requested += 3;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        FUN_141b10f40(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add("ViewportSize");
    names.Add("SSLRParams0");
    names.Add("SSLRParams1");
    shaderVariant = 0;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f8210

// @f4 0x1427f8480
namespace f4m_1427f8480 {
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
    unsigned char effectVariant;
    unsigned char shaderMetadata[3];
    ShaderParameterNames vertexConstants;
    ShaderParameterNames pixelConstants;
    ShaderParameterNames pixelSamplers;
    ShaderParameterNames vertexSamplers;
};




class BSImagespaceShaderSSLRRaytracing : public BSImagespaceShader_FUN_1428c8150 { // src: named vtables
public:
    BSImagespaceShaderSSLRRaytracing() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void FUN_142805d00(ImageSpaceParameters*, uint32_t) throw();
void FUN_1428c8fb0(BSImagespaceShader_FUN_1428c8150*) throw();

extern const char DAT_143093fc8[], DAT_143093fe0[];
extern const char DAT_143094008[], DAT_143094018[], DAT_143094028[], DAT_143094038[];
extern const char DAT_143093d50[], DAT_143094048[], DAT_143094058[];

BSImagespaceShaderSSLRRaytracing::BSImagespaceShaderSSLRRaytracing() throw()
    : BSImagespaceShader_FUN_1428c8150(DAT_143093fc8)
{
    FUN_142805d00(&vertexParameters, 4);
    pixelProgram = DAT_143093fc8;
    vertexProgram = DAT_143093fe0;
    pixelSamplers.Add(DAT_143094008);
    pixelSamplers.Add(DAT_143094018);
    pixelSamplers.Add(DAT_143094028);
    pixelSamplers.Add(DAT_143094038);
    ShaderParameterNames& names = pixelConstants;
    uint32_t requested = pixelConstants.entries.size;
    const uint32_t capacity = pixelConstants.allocator.capacity;
    requested += 3;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        FUN_141b10f40(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add(DAT_143093d50);
    names.Add(DAT_143094048);
    names.Add(DAT_143094058);
    shaderVariant = 0;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f8480

// @f4 0x1427f8720
namespace f4m_1427f8720 {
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
    unsigned char effectVariant;
    unsigned char shaderMetadata[3];
    ShaderParameterNames vertexConstants;
    ShaderParameterNames pixelConstants;
    ShaderParameterNames pixelSamplers;
    ShaderParameterNames vertexSamplers;
};




class BSImagespaceShaderSunbeams : public BSImagespaceShader_FUN_1428c8150 { // src: named vtables
public:
    BSImagespaceShaderSunbeams() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void FUN_142805d00(ImageSpaceParameters*, uint32_t) throw();
void FUN_1428c8fb0(BSImagespaceShader_FUN_1428c8150*) throw();

BSImagespaceShaderSunbeams::BSImagespaceShaderSunbeams() throw()
    : BSImagespaceShader_FUN_1428c8150("ISSunbeams")
{
    FUN_142805d00(&vertexParameters, 3);
    uint32_t requested = pixelConstants.entries.size;
    pixelProgram = "ISSunbeams";
    ShaderParameterNames& names = pixelConstants;
    vertexProgram = "BSImagespaceShaderSunbeams";
    const uint32_t capacity = pixelConstants.allocator.capacity;
    requested += 1;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        FUN_141b10f40(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add("TexelSize");
    names.Add("CameraParams");
    names.Add("SunParams");
    names.Add("GlareColor");
    pixelSamplers.Add("Image");
    pixelSamplers.Add("Normal");
    effectVariant = 5;
    shaderVariant = 0;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f8720

// @f4 0x1427f8990
namespace f4m_1427f8990 {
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


// src: RTTI and the ISTemporalAA program name.
class BSImagespaceShaderTemporalAA : public BSImagespaceShader_FUN_1428c8150 {
public:
    BSImagespaceShaderTemporalAA() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void FUN_142805d00(ImageSpaceParameters*, uint32_t) throw();
void FUN_1428c8fb0(BSImagespaceShader_FUN_1428c8150*) throw();

BSImagespaceShaderTemporalAA::BSImagespaceShaderTemporalAA() throw()
    : BSImagespaceShader_FUN_1428c8150("ISTemporalAA")
{
    FUN_142805d00(&parameters, 7);
    uint32_t requested = constants.entries.size;
    pixelProgram = "ISTemporalAA";
    ShaderParameterNames& names = constants;
    vertexProgram = "BSImagespaceShaderTemporalAA";
    const uint32_t capacity = constants.allocator.capacity;
    requested += 7;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        FUN_141b10f40(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add("InverseSize_MaxUV");
    names.Add("UVOffset_SampleWeight8_Zero");
    names.Add("SampleWeights0123");
    names.Add("SampleWeights4567");
    names.Add("LowFrequency_HighFrequency_Sharpen_Overlay");
    names.Add("PreviousInverseSize_PreviousMaxUV");
    samplers.Add("source");
    samplers.Add("accumulationBuffer");
    samplers.Add("motionBuffer");
    samplers.Add("depthBuffer");
    samplers.Add("effectMask");
    effectVariant = 4;
    shaderVariant = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f8990
