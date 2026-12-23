// src/f4staging/f4blk_142330000_9_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <malloc.h>
#include <d3d11.h>

// @f4 0x142339580
namespace f4m_142339580 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ID3D11Device
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual int32_t unknown018(void* desc, void* initialData, void** buffer);
};

struct BufferDesc
{
    uint32_t ByteWidth;
    uint32_t Usage;
    uint32_t BindFlags;
    uint32_t CPUAccessFlags;
    uint32_t MiscFlags;
    uint32_t StructureByteStride;
};

struct IndexBuffer
{
    uint8_t unknown000[0x20];
    uint32_t count;
    uint8_t unknown024[0x1c];
    void* buffer;
};

bool FUN_142339580(IndexBuffer* object, ID3D11Device* device)
{
    _alloca(0);
    BufferDesc desc;
    desc.ByteWidth = object->count;
    desc.Usage = 2;
    desc.BindFlags = 2;
    desc.CPUAccessFlags = 0x10000;
    desc.MiscFlags = 0;
    desc.StructureByteStride = 0;
    return device->unknown018(&desc, 0, &object->buffer) >= 0;
}
}   // namespace f4m_142339580

// @f4 0x142339850
namespace f4m_142339850 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ID3D11Device
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual int32_t unknown018(void* desc, void* initialData, void* buffer);
};

struct VertexBuffer
{
    uint8_t unknown000[0x20];
    uint32_t size;
    uint8_t unknown024[0x1c];
    uint8_t unknown040;
};

bool FUN_142339850(VertexBuffer* object, ID3D11Device* device)
{
    struct Data
    {
        uint32_t byteWidth;
        uint32_t usage;
        uint32_t bindFlags;
        uint32_t accessFlags[2];
        uint32_t stride;
    };

    Data data;
    data.byteWidth = object->size;
    data.usage = 2;
    data.bindFlags = 1;
    data.accessFlags[0] = 0x10000;
    data.accessFlags[1] = 0;
    data.stride = 0;
    return device->unknown018(&data, 0, &object->unknown040) >= 0;
}
}   // namespace f4m_142339850

// @f4 0x142339a30
namespace f4m_142339a30 {
namespace Scaleform {
namespace Render {

struct VertexXY16fAlpha {
    float x;
    float y;
    uint8_t alpha[4];
};

class MeshCache {
protected:
    template <class Vertex>
    static void fillMaskEraseVertexBuffer(Vertex* vertices, unsigned batchCount)
    {
        Vertex* quad = vertices;
        for (unsigned batch = 0; batch < batchCount; ++batch, quad += 6) {
            const unsigned first = batch * 6;
            for (uint8_t corner = 0; corner < 6; ++corner) {
                Vertex& vertex = vertices[first + corner];
                vertex.alpha[0] = static_cast<uint8_t>(batch);
                vertex.alpha[1] = static_cast<uint8_t>(batch);
                vertex.alpha[2] = static_cast<uint8_t>(batch);
                vertex.alpha[3] = static_cast<uint8_t>(batch);
            }
            quad[0].x = 0.0f;
            quad[0].y = 1.0f;
            quad[1].x = quad[1].y = 0.0f;
            quad[2].x = 1.0f;
            quad[2].y = 0.0f;
            quad[3].x = 0.0f;
            quad[3].y = 1.0f;
            quad[4].x = 1.0f;
            quad[4].y = 0.0f;
            quad[5].x = 1.0f;
            quad[5].y = 1.0f;
        }
    }
};

namespace D3D1x {

class MeshCache : public Render::MeshCache {
    bool createMaskEraseBatchVertexBuffer(ID3D11Device* device);

    uint8_t cacheState[0x218];
    ID3D11Buffer* pMaskEraseBatchVertexBuffer;
};

// src: PC_PDB_2019 0x142339a30
bool MeshCache::createMaskEraseBatchVertexBuffer(ID3D11Device* device)
{
    const unsigned batchCount = 24;
    VertexXY16fAlpha vertices[batchCount * 6];
    D3D11_BUFFER_DESC desc = {sizeof(vertices), D3D11_USAGE_IMMUTABLE, D3D11_BIND_VERTEX_BUFFER, 0, 0, 0};
    fillMaskEraseVertexBuffer(vertices, batchCount);

    D3D11_SUBRESOURCE_DATA data = {vertices, 0, 0};
    return SUCCEEDED(device->CreateBuffer(&desc, &data, &pMaskEraseBatchVertexBuffer));
}

} // namespace D3D1x
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142339a30
