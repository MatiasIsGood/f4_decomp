// src/f4staging/f4blk_142330000_a_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <d3d11.h>

// @f4 0x14233aa30
namespace f4m_14233aa30 {
namespace Scaleform {

class RefCountImplCore {
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();

private:
    volatile int RefCount;
};

namespace Render {

class SystemVertexFormat : public RefCountImplCore {
public:
    virtual ~SystemVertexFormat();
};

struct VertexElement {
    unsigned Offset;
    unsigned Attribute;
};

struct VertexFormat {
    unsigned Size;
    VertexElement* pElements;
    SystemVertexFormat* pSysFormat;
};

namespace D3D1x {

struct UniformVar;
struct BatchVar;

struct VertexShaderDesc {
    // src: reasoned names for the attribute metadata and input semantic
    struct VertexAttrDesc {
        const char* Name;
        unsigned Attribute;
        unsigned Offset;
        const char* SemanticName;
        unsigned SemanticIndex;
        DXGI_FORMAT Format;
    };

    unsigned Type;
    unsigned Version;
    unsigned Flags;
    const unsigned char* pBinary;
    int BinarySize;
    const UniformVar* Uniforms;
    const BatchVar* BatchUniforms;
    char NumAttribs;
    VertexAttrDesc Attributes[4];
};

extern void* DAT_142eeb748[];

class SysVertexFormat : public SystemVertexFormat {
public:
    SysVertexFormat(ID3D11Device* pdevice, const VertexFormat* vf, const VertexShaderDesc* pvdesc);

private:
    __declspec(nothrow) void Initialize(ID3D11Device* pdevice, const VertexFormat* vf,
                                        const VertexShaderDesc* pvdesc);
    ID3D11InputLayout* pVDecl;
    D3D11_INPUT_ELEMENT_DESC VertexElements[8];
    unsigned VertexElementCount;
};

// src: reasoned name for the temporary input layout
struct InputLayoutBuilder {
    D3D11_INPUT_ELEMENT_DESC Elements[8];
    unsigned short Count;
};

// src: PC_PDB_2019 0x14233aa30
SysVertexFormat::SysVertexFormat(ID3D11Device* pdevice, const VertexFormat* vf, const VertexShaderDesc* pvdesc)
    : pVDecl(0)
{
    *(void**)this = (void*)DAT_142eeb748;
    Initialize(pdevice, vf, pvdesc);
}

__forceinline void SysVertexFormat::Initialize(ID3D11Device* pdevice, const VertexFormat* vf,
                                        const VertexShaderDesc* pvdesc)
{
    const VertexElement* element = vf->pElements;
    while (element->Attribute && (element->Attribute & 0xf00) != 0x100)
        ++element;

    InputLayoutBuilder builder;
    builder.Count = 0;
    for (int i = 0; i < pvdesc->NumAttribs; ++i) {
        const VertexShaderDesc::VertexAttrDesc& attribute = pvdesc->Attributes[i];
        D3D11_INPUT_ELEMENT_DESC& desc = builder.Elements[builder.Count++];
        desc.SemanticName = attribute.SemanticName;
        desc.SemanticIndex = attribute.SemanticIndex;
        desc.Format = attribute.Format;
        desc.InputSlot = 0;
        desc.AlignedByteOffset = D3D11_APPEND_ALIGNED_ELEMENT;
        desc.InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        desc.InstanceDataStepRate = 0;
    }

    memcpy(VertexElements, builder.Elements, builder.Count * sizeof(*VertexElements));
    VertexElementCount = builder.Count;
    if (FAILED(pdevice->CreateInputLayout(builder.Elements, builder.Count, pvdesc->pBinary,
                                          pvdesc->BinarySize, &pVDecl))) {
        if (pVDecl)
            pVDecl->Release();
        pVDecl = 0;
    }
    memcpy(VertexElements, builder.Elements, sizeof(VertexElements));
}

} // namespace D3D1x
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14233aa30
