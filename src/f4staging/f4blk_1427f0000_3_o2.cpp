// src/f4staging/f4blk_1427f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427f3f90
namespace f4m_1427f3f90 {
// Grows the array's block to hold at least desired names.
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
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
struct ShaderBindings
{
    bool initialized;                // 0x00
    const char* typeName;            // 0x08
    const char* entryName;           // 0x10
    uint32_t inputCount;             // 0x18
    uint8_t passFlags;               // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The non-HDR blur image space shader (eleven taps).
struct BSImagespaceShaderNonHDRBlur11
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

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143088238[];
extern void* DAT_1430882d0[];
extern void* DAT_1430882e8[];

void FUN_1428c8150(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void FUN_142805d00(PassArray* passes, uint16_t count);
void FUN_1428c8fb0(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the non-HDR blur image space shader: its vtables, its two
// passes, and the constant and texture names it binds.
BSImagespaceShaderNonHDRBlur11* FUN_1427f3f90(BSImagespaceShaderNonHDRBlur11* shader)
{
    FUN_1428c8150(shader, "ISNonHDRBlur11");
    shader->primaryVtable = DAT_143088238;
    shader->shaderVtable = DAT_1430882d0;
    shader->EffectVtable() = DAT_1430882e8;
    FUN_142805d00(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 12;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImageSpaceShaderNonHDRBlur11";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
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

    bindings.inputCount = 5;
    FUN_1428c8fb0(shader);
    return shader;
}
}   // namespace f4m_1427f3f90
