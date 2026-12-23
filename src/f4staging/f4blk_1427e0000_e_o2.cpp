// src/f4staging/f4blk_1427e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427ee210
namespace f4m_1427ee210 {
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




class BSImagespaceShaderDownsampleDepth : public BSImagespaceShader_FUN_1428c8150 { // src: named vtables
public:
    BSImagespaceShaderDownsampleDepth() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void FUN_142805d00(ImageSpaceParameters*, uint32_t) throw();
void FUN_1428c8fb0(BSImagespaceShader_FUN_1428c8150*) throw();

// src: PC_PDB_2019 0x1427ee210
BSImagespaceShaderDownsampleDepth::BSImagespaceShaderDownsampleDepth() throw()
    : BSImagespaceShader_FUN_1428c8150("ISCopyDownsampleDepth")
{
    FUN_142805d00(&vertexParameters, 1);
    vertexProgram = "BSImagespaceShaderDownsampleDepth";
    pixelProgram = "ISCopy";
    pixelSamplers.Add("Depth");
    shaderVariant = 2;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427ee210

// @f4 0x1427ee2f0
namespace f4m_1427ee2f0 {
extern void* DAT_14308cc28;
extern void* DAT_14308ccc0;
extern void* DAT_14308ccd8;
extern void* DAT_142c4a948;
extern const char DAT_14308cd38;
extern const char DAT_14308cd40;
extern const char DAT_14308cd58;
extern const char DAT_14308cd68;
extern const char DAT_14308cd78;
extern const char DAT_14308cd88;

struct PointerArray_1427ee2f0
{
    BSTArrayHeapAllocator allocator;    
    BSTArrayBase base;                  
    uint8_t unk14[4];                   
};

struct ShaderFXAA_1427ee2f0
{
    void* unk00;                        
    uint8_t unk08[8];                   
    void* unk10;                        
    uint8_t unk18[0x100];               
    void* unk118;                       
    uint8_t enabled;                    
    uint8_t unk121[0x37];               
    uint8_t textureStorage[0x70];       
    const char* className;              
    const char* shaderName;             
    uint8_t unk1d8[0x20];               
    PointerArray_1427ee2f0 offsetArray; 
    PointerArray_1427ee2f0 sourceArray; 
    uint8_t unk228[0x18];               
    uint8_t paramStorage[1];            
};

struct AllocatorFunctor_1427ee2f0
{
    void* unk00;                        
    BSTArrayHeapAllocator* allocator;   
};

void FUN_1428c8150(void* shader, const char* name);
void FUN_14282c200(void* param);
void FUN_142805d00(void* textures, uint32_t count);
bool FUN_141b10f40(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t currentCapacity, uint32_t desiredCapacity, uint32_t itemSize);
void FUN_1401e0c80(void* param, int group, int count);
void FUN_1428c8fb0(void* shader);

static inline void ReserveStringArray_1427ee2f0(PointerArray_1427ee2f0* array,
                                                uint32_t capacityForCompare,
                                                uint32_t countBefore)
{
    uint32_t needed = countBefore + 1;
    uint32_t desired = needed;
    if (capacityForCompare > desired)
        desired = capacityForCompare;

    AllocatorFunctor_1427ee2f0 functor;
    functor.unk00 = &DAT_142c4a948;
    functor.allocator = &array->allocator;

    uint32_t capacityForCall = array->allocator.capacity;
    FUN_141b10f40(&array->base, reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                  capacityForCall, desired, sizeof(void*));
}

static inline void AddStringSlot_1427ee2f0(PointerArray_1427ee2f0* array, const char* value)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayBase* base = &array->base;
    uint32_t itemSize = sizeof(void*);

    AllocatorFunctor_1427ee2f0 functor;
    functor.unk00 = &DAT_142c4a948;
    functor.allocator = &array->allocator;

    uint32_t index = base->AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, itemSize);
    if (index == 0xffffffffu)
        return;

    const char** slots = reinterpret_cast<const char**>(array->allocator.data);
    const char** slot = slots + index;
    if (!slot)
        return;
    *slot = value;
}

ShaderFXAA_1427ee2f0* FUN_1427ee2f0(ShaderFXAA_1427ee2f0* shader)
{
    const char* shaderName = &DAT_14308cd38;

    FUN_1428c8150(shader, shaderName);

    shader->unk00 = &DAT_14308cc28;
    shader->unk10 = &DAT_14308ccc0;
    shader->unk118 = &DAT_14308ccd8;

    FUN_14282c200(&shader->paramStorage[0]);
    FUN_142805d00(shader->textureStorage, 4);

    uint32_t countBefore = shader->offsetArray.base.size;
    shader->className = &DAT_14308cd40;
    uint32_t capacityForCompare = shader->offsetArray.allocator.capacity;
    shader->shaderName = shaderName;

    PointerArray_1427ee2f0* array = &shader->offsetArray;
    ReserveStringArray_1427ee2f0(array, capacityForCompare, countBefore);

    AddStringSlot_1427ee2f0(array, &DAT_14308cd58);
    AddStringSlot_1427ee2f0(array, &DAT_14308cd68);
    AddStringSlot_1427ee2f0(array, &DAT_14308cd78);
    AddStringSlot_1427ee2f0(array, &DAT_14308cd88);

    int group = 0;
    FUN_1401e0c80(&shader->paramStorage[0], group, group + 4);

    PointerArray_1427ee2f0* sourceArray = &shader->sourceArray;
    AddStringSlot_1427ee2f0(sourceArray, "Src0");
    AddStringSlot_1427ee2f0(sourceArray, "Src1");
    AddStringSlot_1427ee2f0(sourceArray, "Src2");

    shader->enabled = 1;
    FUN_1428c8fb0(shader);
    return shader;
}
}   // namespace f4m_1427ee2f0

// @f4 0x1427eee10
namespace f4m_1427eee10 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427eee10 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        FUN_141b10f40(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427eee10
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427eee10 vertexConstants; // 0x20
    ShaderNameArray_1427eee10 pixelConstants;  // 0x38
    ShaderNameArray_1427eee10 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur15_1024CS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRBlurX15_1024CS@@6B@)
struct BSImagespaceShaderHDRBlurX15_1024CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427eee10& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427eee10*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_1430892b8[];
extern void* DAT_143089350[];
extern void* DAT_143089368[];

void FUN_1428d9170(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur15_1024CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRBlurX15_1024CS* FUN_1427eee10(BSImagespaceShaderHDRBlurX15_1024CS* shader)
{
    FUN_1428d9170(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur15_1024CS");
    shader->primaryVtable = DAT_1430892b8;
    shader->shaderVtable = DAT_143089350;
    shader->EffectVtable() = DAT_143089368;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427eee10& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 2;
    ShaderNameArray_1427eee10& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur15_1024CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");

    ShaderNameArray_1427eee10& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427eee10

// @f4 0x1427eefd0
namespace f4m_1427eefd0 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427eefd0 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        FUN_141b10f40(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427eefd0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427eefd0 vertexConstants; // 0x20
    ShaderNameArray_1427eefd0 pixelConstants;  // 0x38
    ShaderNameArray_1427eefd0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur15_320CS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRBlurX15_320CS@@6B@)
struct BSImagespaceShaderHDRBlurX15_320CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427eefd0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427eefd0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143088fe8[];
extern void* DAT_143089080[];
extern void* DAT_143089098[];

void FUN_1428d9170(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur15_320CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRBlurX15_320CS* FUN_1427eefd0(BSImagespaceShaderHDRBlurX15_320CS* shader)
{
    FUN_1428d9170(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur15_320CS");
    shader->primaryVtable = DAT_143088fe8;
    shader->shaderVtable = DAT_143089080;
    shader->EffectVtable() = DAT_143089098;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings_1427eefd0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 2;
    ShaderNameArray_1427eefd0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur15_320CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");

    ShaderNameArray_1427eefd0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427eefd0
