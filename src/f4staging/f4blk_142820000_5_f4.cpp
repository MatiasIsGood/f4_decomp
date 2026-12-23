// src/f4staging/f4blk_142820000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"

// @f4 0x1428254a0
namespace f4m_1428254a0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kGrass = 0x1c
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory);
};

class NiCloningProcess;

class BSLightingShaderProperty : public NiObject
{
public:
    void CopyMembers(BSLightingShaderProperty* clone, NiCloningProcess& kCloning);

protected:
    unsigned char m_padding[232 - 16];
};

class BSGrassShaderProperty : public BSLightingShaderProperty
{
public:
    __declspec(nothrow) BSGrassShaderProperty();
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

private:
    void* TextureFilename;
    int TextureClampMode;
    float fWavePeriod;
    float fPreviousTimer;
    unsigned char m_pad0[4];
    void* pDepthRenderPass;
    unsigned char m_pad1[48];
};

static_assert(sizeof(BSGrassShaderProperty) == 312, "layout");

// src: PC_PDB_2019 0x1428254a0
NiObject* BSGrassShaderProperty::CreateClone(NiCloningProcess& arCloneData)
{
    AutoMemContext context(kGrass);
    BSGrassShaderProperty* clone = new BSGrassShaderProperty;
    BSLightingShaderProperty::CopyMembers(clone, arCloneData);
    clone->TextureClampMode = TextureClampMode;
    clone->fWavePeriod = fWavePeriod;
    return clone;
}
}   // namespace f4m_1428254a0

// @f4 0x1428256b0
namespace f4m_1428256b0 {
// src: PC_PDB_2019 0x1428256b0

extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Switches the thread's memory context for the lifetime of the scope.
struct MemoryContextScope
{
    MemoryContextScope(const uint32_t& context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

class BSShaderMaterial;
class BSRenderPass;

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString {
public:
    BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (BSShaderProperty)
class BSShaderProperty {
public:
    virtual ~BSShaderProperty();

    void SetMaterial(BSShaderMaterial* material, bool unique) throw();

    uint8_t baseData[0x50];
    BSShaderMaterial* pMaterial;    // 58
    uint8_t propertyData[0x88];
};

// src: PC_PDB_2019 (BSLightingShaderProperty)
class BSLightingShaderProperty : public BSShaderProperty {
public:
    BSLightingShaderProperty();
};

// src: PC_PDB_2019 (BSShaderPropertyLightData)
struct BSShaderPropertyLightData {
    BSShaderPropertyLightData() : iLightListFence(-1), uiShadowAccumFlags(0), uiLightListChangedFrame(0)
    {
        FUN_141b10fd0(&kLightAllocator);
        FUN_141b10d00(&kLightList);
    }

    int32_t iLightListFence;
    uint32_t uiShadowAccumFlags;
    uint32_t uiLightListChangedFrame;
    BSTArrayHeapAllocator kLightAllocator;
    BSTArrayBase kLightList;
};

// src: PC_PDB_2019 (BSShaderProperty::RenderPassArray)
struct RenderPassArray {
    RenderPassArray() : pPassList(0) {}

    BSRenderPass* pPassList;
};

// src: PC_PDB_2019
class BSGrassShaderProperty : public BSLightingShaderProperty {
public:
    BSGrassShaderProperty();

    BSFixedString TextureFilename;              // e8
    uint32_t TextureClampMode;                  // f0
    float fWavePeriod;                          // f4
    float fPreviousTimer;                       // f8
    BSRenderPass* pDepthRenderPass;             // 100
    BSShaderPropertyLightData kLightData;       // 108
    RenderPassArray kDepthRenderPassList;       // 130
};

// src: PC_PDB_2019 0x1428256b0
BSGrassShaderProperty::BSGrassShaderProperty()
{
    MemoryContextScope scope(0x1c);
    SetMaterial(pMaterial, true);
    pDepthRenderPass = 0;
    fWavePeriod = 0.0f;
    fPreviousTimer = 0.0f;
}
}   // namespace f4m_1428256b0
