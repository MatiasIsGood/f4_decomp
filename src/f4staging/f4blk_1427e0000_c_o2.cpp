// src/f4staging/f4blk_1427e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1427ec030
namespace f4m_1427ec030 {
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

struct BSImagespaceShaderBrightPassBlurY9_270CS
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

extern void* DAT_14308afc8[];
extern void* DAT_14308b060[];
extern void* DAT_14308b078[];

void FUN_1428d9170(BSImagespaceShaderBrightPassBlurY9_270CS* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlurY9_270CS* shader);

inline void ConstructShader(BSImagespaceShaderBrightPassBlurY9_270CS* shader, const char* name, const char* typeName)
{
    FUN_1428d9170(shader, name);
    shader->primaryVtable = DAT_14308afc8;
    shader->shaderVtable = DAT_14308b060;
    shader->EffectVtable() = DAT_14308b078;
    FUN_142805d00(&shader->Passes(), 3);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlurCS";
}

BSImagespaceShaderBrightPassBlurY9_270CS* FUN_1427ec030(BSImagespaceShaderBrightPassBlurY9_270CS* shader)
{
    ConstructShader(shader, "ISBrightPassBlur9_Y_270_CS", "BSImagespaceShaderBrightPassBlur9_Y_270_CS");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 12;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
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

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    FUN_1428c8fb0(shader);
    return shader;
}
}   // namespace f4m_1427ec030

// @f4 0x1427ec480
namespace f4m_1427ec480 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427ec480 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427ec480
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427ec480 vertexConstants; // 0x20
    ShaderNameArray_1427ec480 pixelConstants;  // 0x38
    ShaderNameArray_1427ec480 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The bright-pass vertical fifteen-tap compute blur.  src: RTTI (??_7BSImagespaceShaderBrightPassHDRBlurY15_1024CS@@6B@)
struct BSImagespaceShaderBrightPassHDRBlurY15_1024CS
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

    ShaderBindings_1427ec480& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427ec480*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308aa28[];
extern void* DAT_14308aac0[];
extern void* DAT_14308aad8[];

void FUN_1428d9170(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the bright-pass vertical compute blur: its vtables, its passes, and the constant and
// texture names it binds.
BSImagespaceShaderBrightPassHDRBlurY15_1024CS* FUN_1427ec480(BSImagespaceShaderBrightPassHDRBlurY15_1024CS* shader)
{
    FUN_1428d9170(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlurY15_1024CS");
    shader->primaryVtable = DAT_14308aa28;
    shader->shaderVtable = DAT_14308aac0;
    shader->EffectVtable() = DAT_14308aad8;
    FUN_142805d00(&shader->Passes(), 3);

    ShaderBindings_1427ec480& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 3;
    ShaderNameArray_1427ec480& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlurY15_1024CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");

    ShaderNameArray_1427ec480& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427ec480

// @f4 0x1427ec6b0
namespace f4m_1427ec6b0 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427ec6b0 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427ec6b0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427ec6b0 vertexConstants; // 0x20
    ShaderNameArray_1427ec6b0 pixelConstants;  // 0x38
    ShaderNameArray_1427ec6b0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The bright-pass vertical fifteen-tap compute blur.  src: RTTI (??_7BSImagespaceShaderBrightPassHDRBlurY15_180CS@@6B@)
struct BSImagespaceShaderBrightPassHDRBlurY15_180CS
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

    ShaderBindings_1427ec6b0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427ec6b0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308a748[];
extern void* DAT_14308a7e0[];
extern void* DAT_14308a7f8[];

void FUN_1428d9170(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the bright-pass vertical compute blur: its vtables, its passes, and the constant and
// texture names it binds.
BSImagespaceShaderBrightPassHDRBlurY15_180CS* FUN_1427ec6b0(BSImagespaceShaderBrightPassHDRBlurY15_180CS* shader)
{
    FUN_1428d9170(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlurY15_180CS");
    shader->primaryVtable = DAT_14308a748;
    shader->shaderVtable = DAT_14308a7e0;
    shader->EffectVtable() = DAT_14308a7f8;
    FUN_142805d00(&shader->Passes(), 3);

    ShaderBindings_1427ec6b0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 3;
    ShaderNameArray_1427ec6b0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlurY15_180CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");

    ShaderNameArray_1427ec6b0& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427ec6b0

// @f4 0x1427ec8e0
namespace f4m_1427ec8e0 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427ec8e0 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427ec8e0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427ec8e0 vertexConstants; // 0x20
    ShaderNameArray_1427ec8e0 pixelConstants;  // 0x38
    ShaderNameArray_1427ec8e0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The bright-pass vertical fifteen-tap compute blur.  src: RTTI (??_7BSImagespaceShaderBrightPassHDRBlurY15_270CS@@6B@)
struct BSImagespaceShaderBrightPassHDRBlurY15_270CS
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

    ShaderBindings_1427ec8e0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427ec8e0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308a8b8[];
extern void* DAT_14308a950[];
extern void* DAT_14308a968[];

void FUN_1428d9170(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the bright-pass vertical compute blur: its vtables, its passes, and the constant and
// texture names it binds.
BSImagespaceShaderBrightPassHDRBlurY15_270CS* FUN_1427ec8e0(BSImagespaceShaderBrightPassHDRBlurY15_270CS* shader)
{
    FUN_1428d9170(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlurY15_270CS");
    shader->primaryVtable = DAT_14308a8b8;
    shader->shaderVtable = DAT_14308a950;
    shader->EffectVtable() = DAT_14308a968;
    FUN_142805d00(&shader->Passes(), 3);

    ShaderBindings_1427ec8e0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 3;
    ShaderNameArray_1427ec8e0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlurY15_270CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");

    ShaderNameArray_1427ec8e0& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    FUN_1428c8fb0(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427ec8e0

// @f4 0x1427ecb10
namespace f4m_1427ecb10 {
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




class BSImagespaceShaderCopy : public BSImagespaceShader_FUN_1428c8150 { // src: named vtables
public:
    BSImagespaceShaderCopy() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void FUN_142805d00(ImageSpaceParameters*, uint32_t) throw();
void FUN_1428c8fb0(BSImagespaceShader_FUN_1428c8150*) throw();

// src: PC_PDB_2019 0x1427ecb10
BSImagespaceShaderCopy::BSImagespaceShaderCopy() throw()
    : BSImagespaceShader_FUN_1428c8150("ISCopy")
{
    FUN_142805d00(&vertexParameters, 2);
    pixelProgram = "ISCopy";
    vertexProgram = "BSImagespaceShaderCopy";
    pixelSamplers.Add("Image");
    shaderVariant = 2;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427ecb10

// @f4 0x1427ecd20
namespace f4m_1427ecd20 {
extern char DAT_14308c0b8;
extern char DAT_14308c150;
extern char DAT_14308c168;
extern const char DAT_14308c1c8[];
extern const char DAT_14308c1e0[];
extern const char DAT_14308b698[];
extern const char DAT_143086e44[];
extern const char DAT_143084c60[];

struct NameList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Shader {
    void* vtable;
    uint8_t unk_08[8];
    void* vtable_10;
    uint8_t unk_18[0x100];
    void* vtable_118;
    uint8_t unk_120[0x38];
    uint8_t member_158[0x70];
    const char* name_1c8;
    const char* name_1d0;
    uint32_t count_1d8;
    uint8_t unk_1dc[0x34];
    NameList names;
};

void FUN_1428c8150(Shader* shader, const char* name);
void FUN_142805d00(void* member, int value);
void FUN_1428c8fb0(Shader* shader);

Shader* FUN_1427ecd20(Shader* shader) {
    FUN_1428c8150(shader, DAT_14308c1c8);
    shader->vtable = &DAT_14308c0b8;
    shader->vtable_10 = &DAT_14308c150;
    shader->vtable_118 = &DAT_14308c168;
    FUN_142805d00(shader->member_158, 2);
    NameList* names = &shader->names;
    shader->name_1c8 = DAT_14308c1e0;
    shader->name_1d0 = DAT_14308b698;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&names->allocator);
        uint32_t index = names->base.AddUninitialized(functor, names->allocator.capacity, 8);
        if (index != 0xffffffff) {
            const char** slot = &static_cast<const char**>(names->allocator.data)[index];
            if (slot)
                *slot = DAT_143086e44;
        }
    }
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&names->allocator);
        uint32_t index = names->base.AddUninitialized(functor, names->allocator.capacity, 8);
        if (index != 0xffffffff) {
            const char** slot = &static_cast<const char**>(names->allocator.data)[index];
            if (slot)
                *slot = DAT_143084c60;
        }
    }
    shader->count_1d8 = 2;
    FUN_1428c8fb0(shader);
    return shader;
}
}   // namespace f4m_1427ecd20

// @f4 0x1427ece50
namespace f4m_1427ece50 {
extern char DAT_14308bde8;
extern char DAT_14308be80;
extern char DAT_14308be98;
extern const char DAT_14308bef8[];
extern const char DAT_14308bf08[];
extern const char DAT_14308b698[];
extern const char DAT_143086e44[];
extern const char DAT_14308bf28[];

struct NameList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Shader {
    void* vtable;
    uint8_t unk_08[8];
    void* vtable_10;
    uint8_t unk_18[0x100];
    void* vtable_118;
    uint8_t unk_120[0x38];
    uint8_t member_158[0x70];
    const char* name_1c8;
    const char* name_1d0;
    uint32_t count_1d8;
    uint8_t unk_1dc[0x34];
    NameList names;
};

void FUN_1428c8150(Shader* shader, const char* name);
void FUN_142805d00(void* member, int value);
void FUN_1428c8fb0(Shader* shader);

Shader* FUN_1427ece50(Shader* shader) {
    FUN_1428c8150(shader, DAT_14308bef8);
    shader->vtable = &DAT_14308bde8;
    shader->vtable_10 = &DAT_14308be80;
    shader->vtable_118 = &DAT_14308be98;
    FUN_142805d00(shader->member_158, 2);
    NameList* names = &shader->names;
    shader->name_1c8 = DAT_14308bf08;
    shader->name_1d0 = DAT_14308b698;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&names->allocator);
        uint32_t index = names->base.AddUninitialized(functor, names->allocator.capacity, 8);
        if (index != 0xffffffff) {
            const char** slot = &static_cast<const char**>(names->allocator.data)[index];
            if (slot)
                *slot = DAT_143086e44;
        }
    }
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&names->allocator);
        uint32_t index = names->base.AddUninitialized(functor, names->allocator.capacity, 8);
        if (index != 0xffffffff) {
            const char** slot = &static_cast<const char**>(names->allocator.data)[index];
            if (slot)
                *slot = DAT_14308bf28;
        }
    }
    shader->count_1d8 = 2;
    FUN_1428c8fb0(shader);
    return shader;
}
}   // namespace f4m_1427ece50
