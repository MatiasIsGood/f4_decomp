// src/f4staging/f4blk_1427f0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427f6360
namespace f4m_1427f6360 {
extern const char DAT_143095048[], DAT_143095058[], DAT_143095080[], DAT_143095090[], DAT_14309509c[], DAT_1430950a8[], DAT_143086e44[];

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



class BSImagespaceShaderRainSplashDraw : public BSImagespaceShader_FUN_1428c8150 { // src: named vtables
public:
    BSImagespaceShaderRainSplashDraw() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void FUN_142805d00(ImageSpaceParameters*, uint32_t) throw();
void FUN_1428c8fb0(BSImagespaceShader_FUN_1428c8150*) throw();

BSImagespaceShaderRainSplashDraw::BSImagespaceShaderRainSplashDraw() throw()
    : BSImagespaceShader_FUN_1428c8150(DAT_143095048)
{
    FUN_142805d00(&vertexParameters, 2);
    FUN_142805d00(&pixelParameters, 2);
    pixelProgram = DAT_143095048;
    vertexProgram = DAT_143095058;
    ShaderParameterNames& pixelNames = pixelConstants;
    {
        uint32_t requested = pixelConstants.entries.size;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&pixelNames.allocator);
        const uint32_t capacity = pixelConstants.allocator.capacity;
        if (capacity > requested)
            requested = capacity;
        FUN_141b10f40(&pixelNames.entries, reserve, pixelNames.allocator.capacity, requested, sizeof(const char*));
    }
    ShaderParameterNames& vertexNames = vertexConstants;
    {
        uint32_t requested = vertexConstants.entries.size;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&vertexNames.allocator);
        const uint32_t capacity = vertexConstants.allocator.capacity;
        requested += 2;
        if (capacity > requested)
            requested = capacity;
        FUN_141b10f40(&vertexNames.entries, reserve, vertexNames.allocator.capacity, requested, sizeof(const char*));
    }
    vertexNames.Add(DAT_143095080);
    vertexNames.Add(DAT_143095090);
    vertexSamplers.Add(DAT_14309509c);
    vertexSamplers.Add(DAT_1430950a8);
    pixelSamplers.Add(DAT_143086e44);
    shaderVariant = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f6360

// @f4 0x1427f6900
namespace f4m_1427f6900 {
struct StringArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct SubObject {
    uint64_t field_00;
};

struct ShaderObject {
    void* vtable;
    uint64_t field_08;
    void* vtable_10;
    uint8_t field_18[0x100];
    void* vtable_118;
    uint8_t field_120[0x38];
    SubObject field_158;
    uint8_t field_160[0x68];
    const char* name;
    const char* typeName;
    uint32_t mode;
    uint8_t kind;
    uint8_t field_1dd[0x1b];
    StringArray first;
    StringArray second;
};

extern char DAT_143092e78;
extern char DAT_143092f10;
extern char DAT_143092f28;

void FUN_1428c8150(ShaderObject* object, const char* name);
void FUN_142805d00(SubObject* object, int value);
void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity, uint32_t minimum, uint32_t itemSize);
void FUN_1428c8fb0(ShaderObject* object);

static inline void AppendString(StringArray* array, const char* text)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        const char** slot = static_cast<const char**>(array->allocator.data) + index;
        if (slot)
            *slot = text;
    }
}

static inline void Reserve(StringArray* array, uint32_t minimum)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    FUN_141b10f40(&array->base, &functor, array->allocator.capacity, minimum, 8);
}

// Constructs an effect object: base constructor, vtables, names and two string arrays.
ShaderObject* FUN_1427f6900(ShaderObject* object)
{
    FUN_1428c8150(object, "ISSAOBlurH");
    object->vtable = &DAT_143092e78;
    object->vtable_10 = &DAT_143092f10;
    object->vtable_118 = &DAT_143092f28;
    FUN_142805d00(&object->field_158, 2);
    object->name = "BSImagespaceShaderSAOBlurH";
    object->typeName = "ISSAOBlur";
    uint32_t minimum = object->first.base.size + 1;
    if (object->first.allocator.capacity > minimum)
        minimum = object->first.allocator.capacity;
    Reserve(&object->first, minimum);

    AppendString(&object->first, "g_ScreenInfos");
    AppendString(&object->second, "source");
    object->kind = 4;
    object->mode = 1;
    FUN_1428c8fb0(object);
    return object;
}
}   // namespace f4m_1427f6900
