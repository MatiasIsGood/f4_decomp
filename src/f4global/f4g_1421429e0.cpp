#include "f4_common.h"

// Render::D3D1x::TextureManager vftables (RefCountBase part, ImageUpdateSync part)
extern const void* const DAT_142ebb860[];
extern const void* const DAT_142ebb938[];

struct ID3D11SamplerState;
struct ID3D11Resource;
struct ID3D11View;
struct ID3D11DeviceContext;

struct D3D11_SAMPLER_DESC
{
    int Filter;
    int AddressU;
    int AddressV;
    int AddressW;
    float MipLODBias;
    unsigned MaxAnisotropy;
    int ComparisonFunc;
    float BorderColor[4];
    float MinLOD;
    float MaxLOD;
};

// stand-in: only the slot at 0xb8 is reached here
struct ID3D11Device
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void vf68();
    virtual void vf70();
    virtual void vf78();
    virtual void vf80();
    virtual void vf88();
    virtual void vf90();
    virtual void vf98();
    virtual void vfa0();
    virtual void vfa8();
    virtual void vfb0();
    virtual long __stdcall CreateSamplerState(const D3D11_SAMPLER_DESC* pSamplerDesc, ID3D11SamplerState** ppSamplerState);
};

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned char UByte;

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    template <int A, int B, int C>
    struct ArrayConstPolicy
    {
        ArrayConstPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID, class SizePolicy>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    namespace Render
    {
        class ThreadCommandQueue;
        class TextureCache;
        class Texture;
        class Palette;

        enum ImageFormat
        {
            Image_None
        };

        struct ImagePlane
        {
            ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}

            unsigned long Width;
            unsigned long Height;
            UPInt Pitch;
            UPInt DataSize;
            UByte* pData;
        };

        class ImageData
        {
        public:
            ImageData() : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1), pPlanes(&Plane0) {}

            ImageFormat Format;
            unsigned Use;
            UByte Flags;
            UByte LevelCount;
            unsigned short RawPlaneCount;
            ImagePlane* pPlanes;
            Ptr<Palette> pPalette;
            ImagePlane Plane0;
        };

        class MappedTextureBase
        {
        public:
            MappedTextureBase() : pTexture(0), StartMipLevel(0), LevelCount(0) {}
            virtual ~MappedTextureBase();

            Texture* pTexture;
            unsigned StartMipLevel;
            unsigned LevelCount;
            ImageData Data;
            ImagePlane Planes[4];
        };

        // stand-in without virtuals: the game's TextureManager vftables have no symbol-map names,
        // so the D3D1x ctor stores them by hand.
        class TextureManager
        {
        public:
            TextureManager(void* renderThreadId, ThreadCommandQueue* commandQueue, TextureCache* texCache);

            const void* const* vfptr;
            void* unk08;
            const void* const* vfptr10;
            void* unk18[19];
        };

        namespace D3D1x
        {
            class MappedTexture : public MappedTextureBase
            {
            public:
                virtual ~MappedTexture();
            };

            class TextureManager : public Render::TextureManager
            {
            public:
                TextureManager(ID3D11Device* pdevice, ID3D11DeviceContext* pcontext, void* renderThreadId, ThreadCommandQueue* commandQueue, TextureCache* texCache);

            private:
                void initTextureFormats();

            public:
                ID3D11Device* pDevice;
                ID3D11DeviceContext* pDeviceContext;
                MappedTexture MappedTexture0;
                ArrayLH<ID3D11Resource*, 72, ArrayConstPolicy<8, 8, 0> > D3DTextureKillList;
                ArrayLH<ID3D11View*, 72, ArrayConstPolicy<8, 8, 0> > D3DTexViewKillList;
                ID3D11SamplerState* SamplerStates[4];
                ID3D11SamplerState* CurrentSamplers[4];
                ID3D11View* CurrentTextures[4];
            };

            // src: PC_PDB_2019 0x1421429e0
            TextureManager::TextureManager(ID3D11Device* pdevice, ID3D11DeviceContext* pcontext, void* renderThreadId, ThreadCommandQueue* commandQueue, TextureCache* texCache)
                : Render::TextureManager(renderThreadId, commandQueue, texCache), pDevice(pdevice), pDeviceContext((vfptr = DAT_142ebb860, vfptr10 = DAT_142ebb938, pcontext))
            {
                initTextureFormats();
                memset(SamplerStates, 0, sizeof(SamplerStates));
                for (unsigned wrapMode = 0; wrapMode < 2; wrapMode++)
                {
                    for (unsigned sampleMode = 0; sampleMode < 2; sampleMode++)
                    {
                        D3D11_SAMPLER_DESC sdesc;
                        memset(&sdesc, 0, sizeof(sdesc));
                        sdesc.Filter = ((sampleMode & 0x7FFFFFFF) != 1) ? 0 : 0x15;
                        if (wrapMode)
                            sdesc.AddressU = sdesc.AddressV = 3;
                        else
                            sdesc.AddressU = sdesc.AddressV = 1;
                        sdesc.AddressW = 3;
                        sdesc.ComparisonFunc = 8;
                        sdesc.MaxLOD = 3.402823466e+38F;
                        sdesc.MipLODBias = -0.75f;
                        sdesc.MaxAnisotropy = 1;
                        pDevice->CreateSamplerState(&sdesc, &SamplerStates[(UByte)(UByte(sampleMode << 1) | UByte(wrapMode))]);
                    }
                }
            }
        }
    }
}
