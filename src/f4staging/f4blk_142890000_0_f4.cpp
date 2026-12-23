// src/f4staging/f4blk_142890000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <string.h>

// @f4 0x142890fe0
namespace f4m_142890fe0 {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct ID3D11Buffer;

struct D3D11_MAPPED_SUBRESOURCE {
    void* pData;
    unsigned int RowPitch;
    unsigned int DepthPitch;
};

struct ID3D11DeviceContext {
    virtual long QueryInterface(void* riid, void** ppv);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void GetDevice(void** ppDevice);
    virtual long GetPrivateData(void* guid, unsigned int* pSize, void* pData);
    virtual long SetPrivateData(void* guid, unsigned int uiSize, const void* pData);
    virtual long SetPrivateDataInterface(void* guid, void* pData);
    virtual void VSSetConstantBuffers(unsigned int StartSlot, unsigned int NumBuffers, ID3D11Buffer* const* ppConstantBuffers);
    virtual void PSSetShaderResources(unsigned int, unsigned int, void* const*);
    virtual void PSSetShader(void*, void* const*, unsigned int);
    virtual void PSSetSamplers(unsigned int, unsigned int, void* const*);
    virtual void VSSetShader(void*, void* const*, unsigned int);
    virtual void DrawIndexed(unsigned int, unsigned int, int);
    virtual void Draw(unsigned int, unsigned int);
    virtual long Map(ID3D11Buffer* pResource, unsigned int Subresource, int MapType, unsigned int MapFlags, D3D11_MAPPED_SUBRESOURCE* pMappedResource);
    virtual void Unmap(ID3D11Buffer* pResource, unsigned int Subresource);
};

namespace BSGraphics {
    void CheckCurrentThread();

    struct RendererContext {
        unsigned char pad000[8];
        ID3D11Buffer* pConstantBuffers[(0x1b50 - 8) / 8];   // 0x8, one per size in 16-byte rows
        ID3D11Buffer* pCurrentConstantBuffer;              // 0x1b50
    };
}

extern __declspec(thread) BSGraphics::RendererContext* DAT_146a8cb20;
extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;

namespace BSSkin {
    class Instance : public NiRefObject {
    public:
        unsigned char pad010[0x38 - 0x10];
        unsigned int uiBoneCount;           // 0x38
        unsigned char pad03c[0x58 - 0x3c];
        BSSpinLock kLock;                   // 0x58
        unsigned char pad060[0xa0 - 0x60];
        const void* pBoneMatrices;          // 0xa0
        const void* pPrevBoneMatrices;      // 0xa8
    };
}

class NiAVObject : public NiRefObject {
public:
    unsigned char pad010[0x120 - 0x10];
};

class BSGeometry : public NiAVObject {
public:
    unsigned char kModelBound[0x10];             // 0x120
    void* spProperties[2];                       // 0x130
    NiPointer<BSSkin::Instance> spSkinInstance;  // 0x140
};

class BSShader : public NiRefObject {
public:
    void FlushBoneMatrices(const BSGeometry& arGeometry);
};

// The renderer's constant-group steps, inline in the game (each checks the render thread first); names after the
// community's BSGraphics::Renderer names (GetShaderConstantGroup, FlushConstantGroup, ApplyConstantGroupVS).
namespace {
// One mapped constant buffer of the renderer context: the context's current-buffer slot and the mapped data.
struct ConstantGroup
{
    ID3D11Buffer** ppBuffer;
    void* pData;
};

inline ConstantGroup GetConstantGroup(unsigned int auiRows)
{
    BSGraphics::CheckCurrentThread();
    BSGraphics::RendererContext* pContext = DAT_146a8cb20;
    ConstantGroup kGroup;
    kGroup.ppBuffer = &pContext->pCurrentConstantBuffer;
    *kGroup.ppBuffer = pContext->pConstantBuffers[auiRows];
    D3D11_MAPPED_SUBRESOURCE kMapped;
    DAT_146a8cb18->Map(*kGroup.ppBuffer, 0, 4, 0, &kMapped);
    kGroup.pData = kMapped.pData;
    return kGroup;
}

inline void FlushConstantGroup(const ConstantGroup& arGroup)
{
    BSGraphics::CheckCurrentThread();
    if (*arGroup.ppBuffer)
        DAT_146a8cb18->Unmap(*arGroup.ppBuffer, 0);
}

inline void ApplyConstantGroupVS(const ConstantGroup& arGroup, unsigned int auiSlot)
{
    BSGraphics::CheckCurrentThread();
    DAT_146a8cb18->VSSetConstantBuffers(auiSlot, 1, arGroup.ppBuffer);
}
}

// src: PC_PDB_2019 0x142890fe0
void BSShader::FlushBoneMatrices(const BSGeometry& arGeometry)
{
    MemoryContextScope kContext(0x18);
    BSSkin::Instance* pSkin = arGeometry.spSkinInstance;
    unsigned int uiBones = pSkin->uiBoneCount;
    if (uiBones) {
        BSAutoLock<BSSpinLock>(pSkin->kLock);   // a temporary: the game takes the lock and lets it go at once
        ConstantGroup kBones = GetConstantGroup(uiBones * 3);
        memcpy_s(kBones.pData, uiBones * 3 * sizeof(float[4]), pSkin->pBoneMatrices, uiBones * 3 * sizeof(float[4]));
        FlushConstantGroup(kBones);
        ApplyConstantGroupVS(kBones, 10);
        ConstantGroup kPrevBones = GetConstantGroup(uiBones * 3 + 1);
        memcpy_s(kPrevBones.pData, uiBones * 3 * sizeof(float[4]), pSkin->pPrevBoneMatrices, uiBones * 3 * sizeof(float[4]));
        FlushConstantGroup(kPrevBones);
        ApplyConstantGroupVS(kPrevBones, 9);
    }
}
}   // namespace f4m_142890fe0
