// src/f4staging/f4blk_141f50000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f59fe0
namespace f4m_141f59fe0 {
// src: PC_PDB_2019 0x141f59fe0
// Havok/Common/GeometryUtilities/Mesh/Memory/hkMemoryMeshMaterial.cpp

class hkMeshTexture : public hkReferencedObject
{
public:
    enum Format { };
    enum FilterMode { };
    enum TextureUsageType { };
    class Sampler;

    virtual void getData(hkUint8*& data, int& size, Format& format) = 0;
    virtual void setData(hkUint8* data, int size, Format format) = 0;
    virtual Sampler* createSampler() const = 0;
    virtual Format getFormat() const = 0;
    virtual const char* getFilename() const = 0;
    virtual void setFilename(const char* filename) = 0;
    virtual bool getHasMipMaps() const = 0;
    virtual void setHasMipMaps(bool hasMipMaps) = 0;
    virtual FilterMode getFilterMode() const = 0;
    virtual void setFilterMode(FilterMode filterMode) = 0;
    virtual TextureUsageType getUsageHint() const = 0;
    virtual void setUsageHint(TextureUsageType usageHint) = 0;
    virtual int getTextureCoordChannel() const = 0;
    virtual void setTextureCoordChannel(int channelIndex) = 0;
    virtual bool isReadOnly() const = 0;
    virtual bool equals(const hkMeshTexture* other) const = 0;
};

class hkMeshMaterial : public hkReferencedObject
{
};

class hkMemoryMeshMaterial : public hkMeshMaterial
{
public:
    int reserveTextureSlot(hkMeshTexture* newTex);

    hkStringPtr m_materialName;
    hkArray<hkRefPtr<hkMeshTexture> > m_textures;
    hkVector4f m_diffuseColor;
    hkVector4f m_ambientColor;
    hkVector4f m_specularColor;
    hkVector4f m_emissiveColor;
    hkUlong m_userData;
    hkReal m_tesselationFactor;
    hkReal m_displacementAmount;
};

int hkMemoryMeshMaterial::reserveTextureSlot(hkMeshTexture* newTex)
{
    // Textures are kept sorted by usage; find the first one that sorts after the new texture.
    const hkMeshTexture::TextureUsageType usage = newTex->getUsageHint();
    const int numTextures = m_textures.getSize();

    int i;
    for (i = 0; i < numTextures; i++)
    {
        if (m_textures[i]->getUsageHint() > usage)
            break;
    }

    if (i >= numTextures)
    {
        m_textures.setSize(i + 1);
    }
    else
    {
        m_textures.insertAt(i, hkRefPtr<hkMeshTexture>(0));
    }
    return i;
}
}   // namespace f4m_141f59fe0
