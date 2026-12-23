// src/f4staging/f4blk_142820000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1428272e0
namespace f4m_1428272e0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1428272e0
{
    explicit ScopedMemoryContext_1428272e0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1428272e0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

class ShaderMaterialBase_FUN_142825a00
{
public:
    ShaderMaterialBase_FUN_142825a00() throw();
    virtual void Dummy();
    char data[0xB8];
};

class BSLightingShaderMaterial : public ShaderMaterialBase_FUN_142825a00
{
public:
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    BSLightingShaderMaterial() throw() {}
    virtual void Dummy() {}

    static BSLightingShaderMaterial* FUN_1428272e0();
};

BSLightingShaderMaterial* BSLightingShaderMaterial::FUN_1428272e0()
{
    ScopedMemoryContext_1428272e0 context(0x1A);
    return new BSLightingShaderMaterial();
}
}   // namespace f4m_1428272e0
