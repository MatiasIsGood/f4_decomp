// src/f4staging/f4blk_142140000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142145180
namespace f4m_142145180 {
// src: PC_PDB_2019 0x142145180 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots)
// src: Microsoft Direct3D 11 API (public: ID3D11Resource, ID3D11Texture2D, ID3D11DeviceContext::Unmap and
//      CopySubresourceRegion, IUnknown::AddRef and Release)
struct D3D11_BOX;

struct ID3D11Resource
{
};

struct ID3D11Texture2D : public ID3D11Resource
{
};

// the device context: only the reference count, Unmap and CopySubresourceRegion are used here; the other slots
// are named by their vtable offset
struct ID3D11DeviceContext
{
    virtual long QueryInterface(const struct _GUID& riid, void** object);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void Unmap(ID3D11Resource* resource, unsigned int subresource);
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void CopySubresourceRegion(ID3D11Resource* destination, unsigned int destinationSubresource,
                                       unsigned int x, unsigned int y, unsigned int z, ID3D11Resource* source,
                                       unsigned int sourceSubresource, const D3D11_BOX* sourceBox);
};

namespace Scaleform
{
    // src: PDB 1.10.155 (member, constructor, destructor, operator->)
    template <class T>
    class Ptr
    {
    public:
        Ptr(T* object) : pObject(object)
        {
            if (object)
            {
                object->AddRef();
            }
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        class Texture;

        // src: PDB 1.10.155 (members)
        template <class T>
        class Size
        {
        public:
            T Width;
            T Height;
        };

        // src: PDB 1.10.155 (members, constructor)
        struct ImagePlane
        {
            ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}

            unsigned long Width;
            unsigned long Height;
            unsigned __int64 Pitch;
            unsigned __int64 DataSize;
            unsigned char* pData;
        };

        // src: PDB 1.10.155 (GetPlane, layout)
        class ImageData
        {
        public:
            void GetPlane(unsigned int index, ImagePlane* plane) const;

            uint8_t unknown000[0x40];
        };

        // src: PDB 1.10.155 (slots, members)
        class MappedTextureBase
        {
        public:
            virtual ~MappedTextureBase();
            virtual bool Map(Texture* target, unsigned int firstLevel, unsigned int levels) = 0;
            virtual void Unmap(bool applyUpdate);

            Texture* pTexture;
            unsigned int StartMipLevel;
            int LevelCount;
            ImageData Data;
            ImagePlane Planes[4];
        };

        // src: PDB 1.10.155 (slot 0, size)
        class TextureManager
        {
        public:
            virtual ~TextureManager();

            uint8_t unknown008[0xa8];
        };

        // src: PDB 1.10.155 (members)
        class TextureManagerLocks
        {
        public:
            uint8_t unknown000[0x10];
            TextureManager* pManager;
        };

        // src: PDB 1.10.155 (slot 0, members)
        class Texture
        {
        public:
            virtual ~Texture();

            uint8_t unknown008[0x18];
            Ptr<TextureManagerLocks> pManagerLocks;
            uint8_t unknown028[0x15];
            unsigned char TextureCount;
            uint8_t unknown03e[0xa];
            MappedTextureBase* pMap;
            uint8_t unknown050[0x8];
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (base, members, GetDeviceContext)
            class TextureManager : public Render::TextureManager
            {
            public:
                ID3D11DeviceContext* GetDeviceContext() const { return pDeviceContext; }

                void* pDevice;
                ID3D11DeviceContext* pDeviceContext;
            };

            // src: PDB 1.10.155 (base, members, HWTextureDesc, GetManager)
            class Texture : public Render::Texture
            {
            public:
                // src: PDB 1.10.155 (members)
                struct HWTextureDesc
                {
                    Size<unsigned long> Size;
                    ID3D11Texture2D* pTexture;
                    void* pView;
                    ID3D11Texture2D* pStagingTexture;
                };

                TextureManager* GetManager() const { return static_cast<TextureManager*>(pManagerLocks->pManager); }

                HWTextureDesc* pTextures;
            };

            // src: PDB 1.10.155 (base, Map, Unmap)
            class MappedTexture : public MappedTextureBase
            {
            public:
                virtual bool Map(Render::Texture* target, unsigned int firstLevel, unsigned int levels);
                virtual void Unmap(bool applyUpdate);
            };

            void MappedTexture::Unmap(bool applyUpdate)
            {
                Texture* texture = static_cast<Texture*>(pTexture);
                Ptr<ID3D11DeviceContext> context = texture->GetManager()->GetDeviceContext();

                unsigned int count = pTexture->TextureCount;
                for (unsigned int index = 0; index < count; index++)
                {
                    Texture::HWTextureDesc& desc = texture->pTextures[index];
                    ImagePlane plane;

                    // release every mapped level of the staging copy
                    for (int mip = 0; mip < LevelCount; mip++)
                    {
                        context->Unmap(desc.pStagingTexture, mip);
                    }

                    if (applyUpdate)
                    {
                        // copy the levels that were mapped back into the real texture
                        for (int mip = 0; mip < LevelCount; mip++)
                        {
                            Data.GetPlane(mip * count + index, &plane);
                            if (plane.pData)
                            {
                                context->CopySubresourceRegion(desc.pTexture, mip + StartMipLevel, 0, 0, 0,
                                                               desc.pStagingTexture, mip, 0);
                                plane.pData = 0;
                            }
                        }
                    }
                }

                pTexture->pMap = 0;
                pTexture = 0;
                StartMipLevel = 0;
                LevelCount = 0;
            }
        }
    }
}
}   // namespace f4m_142145180
