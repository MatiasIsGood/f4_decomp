// src/f4staging/f4blk_1427f0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427f7cc0
namespace f4m_1427f7cc0 {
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

// src: RTTI vtables for BSImagespaceShaderSAORawAOEditor.
class BSImagespaceShaderSAORawAOEditor : public BSImagespaceShader_FUN_1428c8150 {
public:
    BSImagespaceShaderSAORawAOEditor() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void FUN_142805d00(ImageSpaceParameters*, uint32_t) throw();
void FUN_1428c8fb0(BSImagespaceShader_FUN_1428c8150*) throw();

extern const char DAT_143093b98[];
extern const char DAT_143093bb0[];
extern const char DAT_143092dd8[];
extern const char DAT_143092e08[];
extern const char DAT_143092e18[];
extern const char DAT_143092b38[];
extern const char DAT_143092e28[];
extern const char DAT_143092e40[];
extern const char DAT_143086e58[];

BSImagespaceShaderSAORawAOEditor::BSImagespaceShaderSAORawAOEditor() throw()
    : BSImagespaceShader_FUN_1428c8150(DAT_143093b98)
{
    FUN_142805d00(&parameters, 3);
    uint32_t requested = constants.entries.size;
    vertexProgram = DAT_143093bb0;
    ShaderParameterNames& names = constants;
    pixelProgram = DAT_143092dd8;
    const uint32_t capacity = constants.allocator.capacity;
    requested += 4;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        FUN_141b10f40(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add(DAT_143092e08);
    names.Add(DAT_143092e18);
    names.Add(DAT_143092b38);
    names.Add(DAT_143092e28);
    samplers.Add(DAT_143092e40);
    samplers.Add(DAT_143086e58);
    shaderVariant = 1;
    FUN_1428c8fb0(this);
}
}   // namespace f4m_1427f7cc0
