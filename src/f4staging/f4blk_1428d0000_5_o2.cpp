// src/f4staging/f4blk_1428d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdlib.h>

// @f4 0x1428d5050
namespace f4m_1428d5050 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428d4e30(void*, int);

void* FUN_1428d5050(void* apArg1, int apArg2)
{
    FUN_1428d4e30(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428d5050

// @f4 0x1428d50b0
namespace f4m_1428d50b0 {
class Target_1428d50b0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Run();  // slot 8
};
struct Object_1428d50b0 {
    char pad00[0x18];
    Target_1428d50b0** target;  // 18
};

// Calls slot 8 of the object behind the pointer at +0x18.
void FUN_1428d50b0(Object_1428d50b0* object)
{
    (*object->target)->Run();
}
}   // namespace f4m_1428d50b0

// @f4 0x1428d50c0
namespace f4m_1428d50c0 {
template <class T>
class NiTMallocInterface
{
public:
    static T* Allocate(unsigned int uiNumElements);
    static void Deallocate(T* pArray);
};

template <class T, class TAlloc>
class NiTArray
{
public:
    NiTArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
    {
        m_usMaxSize = (unsigned short)uiMaxSize;
        m_usGrowBy = (unsigned short)uiGrowBy;
        m_usSize = 0;
        m_usESize = 0;
        if (m_usMaxSize > 0)
            m_pBase = TAlloc::Allocate(m_usMaxSize);
        else
            m_pBase = 0;
    }
    virtual ~NiTArray();
    void SetSize(unsigned int uiSize);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
        : NiTArray<T, NiTMallocInterface<T> >(uiMaxSize, uiGrowBy)
    {
    }
};

class ImageSpaceTexture
{
public:
    ImageSpaceTexture()
        : bAcquiredTarget(false), pTexture(0), iRenderTarget(-1), iDepthTarget(-1), iStencilTarget(-1),
          eFilterMode(0), eClampMode(0), bIsRenderTarget(false)
    {
    }

    bool bAcquiredTarget;
    void* pTexture;
    int iRenderTarget;
    int iDepthTarget;
    int iStencilTarget;
    int eFilterMode;
    int eClampMode;
    bool bIsRenderTarget;
};

class ImageSpaceEffect
{
public:
    ImageSpaceEffect();
    virtual ~ImageSpaceEffect();

    char cUnk08[0x38];
    NiTPrimitiveArray<ImageSpaceTexture*> kTextures;   // +0x40
    char cUnk58[0x58];
};

class ImageSpaceEffectNoise : public ImageSpaceEffect
{
public:
    ImageSpaceEffectNoise();
    virtual ~ImageSpaceEffectNoise();

    ImageSpaceTexture pNoiseMap;              // +0xb0
    ImageSpaceTexture pTexBuffer;             // +0xd8
    ImageSpaceTexture pPermutedTex2D;         // +0x100
    ImageSpaceTexture pPermutedGradientTex;   // +0x128
    unsigned char p[512];                     // +0x150
    float fTexRatio0[4];                      // +0x350
    float fTexRatio1[4];                      // +0x360
    bool bIsLoaded;                           // +0x370
};

extern const unsigned char DAT_1438cb980[256];   // permutation
extern ImageSpaceEffectNoise* DAT_146733448;      // the effect instance
// noise offsets passed to the shader as pixel constants
extern NiPoint3 DAT_146733450;
extern NiPoint3 DAT_146733460;
extern NiPoint3 DAT_146733470;
extern NiPoint3 DAT_146733480;
extern NiPoint3 DAT_146733490;

// src: PC_PDB_2019 0x1428d50c0
ImageSpaceEffectNoise::ImageSpaceEffectNoise()
{
    fTexRatio0[0] = 0.0f;
    fTexRatio0[1] = 0.0f;
    fTexRatio0[2] = 0.0f;
    fTexRatio0[3] = 0.0f;
    fTexRatio1[0] = 0.0f;
    fTexRatio1[1] = 0.0f;
    fTexRatio1[2] = 0.0f;
    fTexRatio1[3] = 0.0f;
    DAT_146733448 = this;
    bIsLoaded = false;
    for (unsigned int i = 0; i < 256; i++)
        p[i] = p[256 + i] = DAT_1438cb980[i];
    DAT_146733450.x = 0.0f;
    DAT_146733450.y = 0.0f;
    DAT_146733450.z = 0.0f;
    DAT_146733460.x = 0.0f;
    DAT_146733460.y = 0.0f;
    DAT_146733460.z = 0.0f;
    DAT_146733470.x = 0.0f;
    DAT_146733470.y = 0.0f;
    DAT_146733470.z = 0.0f;
    DAT_146733480.x = 0.0f;
    DAT_146733480.y = 0.0f;
    DAT_146733480.z = 0.0f;
    DAT_146733490.x = 0.0f;
    DAT_146733490.y = 0.0f;
    DAT_146733490.z = 0.0f;
}
}   // namespace f4m_1428d50c0

// @f4 0x1428d5270
namespace f4m_1428d5270 {
struct Object;
struct Type1_30;
class Type2_0;
class Type3_8;

struct Memberb0_Object
{
	char data[0x28];
};

struct Memberd8_Object
{
	char data[0x28];
};

struct Member100_Object
{
	char data[0x28];
};

struct Member128_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	Type1_30* p30;
	char pad38[0x2];
	unsigned short u3a;
	unsigned short u3c;
	char pad3e[0x72];
	Memberb0_Object kb0;
	Memberd8_Object kd8;
	Member100_Object k100;
	Member128_Object k128;
};

struct Type1_30
{
	Type2_0* p0;
	Type3_8* p8;
};

class Type2_0
{

public:
	virtual void V0(unsigned int);
};

class Type3_8
{

public:
	virtual void V0(unsigned int);
};

extern void* DAT_14309e128[];
void FUN_1428cd910(void*);
void FUN_1428ce190(Object*);

void FUN_1428d5270(Object* apThis)
{
	apThis->pVtable = DAT_14309e128;
	Type2_0* v0 = apThis->p30->p0;
	if (v0)
	{
	v0->V0(1);
	if (0 >= apThis->u3a)
	{
	apThis->u3a = 1;
	}
	else
	{
	if (apThis->p30->p0)
	{
	apThis->u3c = apThis->u3c + 0xffff;
	}
	}
	apThis->p30->p0 = 0;
	}
	Type3_8* v1 = apThis->p30->p8;
	if (v1)
	{
	v1->V0(1);
	if (1 >= apThis->u3a)
	{
	apThis->u3a = 2;
	}
	else
	{
	if (apThis->p30->p8)
	{
	apThis->u3c = apThis->u3c + 0xffff;
	}
	}
	apThis->p30->p8 = 0;
	}
	FUN_1428cd910(&apThis->k128);
	FUN_1428cd910(&apThis->k100);
	FUN_1428cd910(&apThis->kd8);
	FUN_1428cd910(&apThis->kb0);
	FUN_1428ce190(apThis);
}
}   // namespace f4m_1428d5270

// @f4 0x1428d5590
namespace f4m_1428d5590 {
class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceManager;
struct EffectDesc;
class ImageSpaceTexture {
public:
    bool forceAniso;
    void* texture;
    int32_t renderTarget, depthBuffer, stencilBuffer;
    uint32_t filterMode, clampMode;
    bool acquiredTarget;
};

// src: CommonLibF4 ImageSpaceEffect interface and array layout.
template<class T>
struct EffectArray {
    void* vtable;
    T* data;
    uint16_t capacity, end, size, growBy;
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape*, ImageSpaceEffectParam*);
    virtual void Dispatch(ImageSpaceEffectParam*, bool, uint32_t, EffectDesc*);
    virtual void Setup(ImageSpaceManager*, ImageSpaceEffectParam*);
    virtual void Shutdown();
    virtual void BorrowTextures(ImageSpaceEffectParam*);
    virtual void ReturnTextures();
    virtual void UpdateComputeShaderParam(uint32_t);
    virtual bool IsActive();
    virtual bool UpdateParams(ImageSpaceEffectParam*);

    bool isActive, paramsChanged;
    EffectArray<ImageSpaceEffect*> effectList;
    EffectArray<ImageSpaceEffectParam*> effectParamList;
    EffectArray<ImageSpaceTexture*> textures;
    EffectArray<ImageSpaceTexture*> vsTextures;
    EffectArray<void*> effectInputs;
    EffectArray<int32_t*> effectOutput;
    bool isComputeShader;
    uint32_t nbOutput;
    bool useDynamicResolution;
};

class ImageSpaceEffectNoise : public ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* geometry, ImageSpaceEffectParam* param);
    uint8_t unknownB0[0x28];
    ImageSpaceTexture intermediate;
};

struct NoiseVector { float x, y, z, w; };
extern float DAT_146733440;
extern NoiseVector DAT_146733450, DAT_146733460, DAT_146733470, DAT_146733480, DAT_146733490;

void FUN_14282c460(ImageSpaceEffectParam*, int index, float x, float y, float z, float w);
void FUN_1428cf2d0(ImageSpaceEffect*, int slot, ImageSpaceTexture*, int filter);
void FUN_1428cdac0(ImageSpaceTexture*, int addressMode);

static_assert(sizeof(ImageSpaceEffect) == 0xb0, "effect layout");

// src: ImageSpaceEffectNoise RTTI, Render slot 1. The intermediate texture moves from slot 0 to slot 1 for the second pass.
void ImageSpaceEffectNoise::Render(BSTriShape* geometry, ImageSpaceEffectParam* param)
{
    if (paramsChanged)
        paramsChanged = UpdateParams(param);

    ImageSpaceEffect* pass = effectList.data[0];
    ImageSpaceEffectParam* constants = effectParamList.data[0];
    FUN_14282c460(constants, 0, DAT_146733450.x, DAT_146733450.y, 0, 0);
    FUN_14282c460(constants, 1, DAT_146733460.x, DAT_146733460.y, 0, 0);
    FUN_14282c460(constants, 2, DAT_146733470.x, DAT_146733470.y, 0, 0);
    FUN_14282c460(constants, 3, DAT_146733440, 0, 0, 0);
    FUN_14282c460(constants, 4, DAT_146733480.x, DAT_146733480.y, DAT_146733480.z, 0);
    FUN_14282c460(constants, 5, DAT_146733490.x, DAT_146733490.y, DAT_146733490.z, 0);
    FUN_1428cf2d0(pass, 0, &intermediate, 0);
    FUN_1428cf2d0(pass, 1, textures.data[1], 1);
    FUN_1428cdac0(textures.data[0], 3);
    FUN_1428cdac0(textures.data[1], 3);
    pass->Render(geometry, constants);

    pass = effectList.data[1];
    constants = effectParamList.data[1];
    FUN_14282c460(constants, 0, DAT_146733450.x, DAT_146733450.y, 0, 0);
    FUN_14282c460(constants, 1, DAT_146733460.x, DAT_146733460.y, 0, 0);
    FUN_14282c460(constants, 2, DAT_146733470.x, DAT_146733470.y, 0, 0);
    FUN_14282c460(constants, 3, DAT_146733440, 0, 0, 0);
    FUN_1428cf2d0(pass, 0, textures.data[0], 0);
    FUN_1428cf2d0(pass, 1, &intermediate, 0);
    FUN_1428cdac0(textures.data[0], 3);
    FUN_1428cdac0(textures.data[1], 3);
    pass->Render(geometry, constants);
}
}   // namespace f4m_1428d5590

// @f4 0x1428d5870
namespace f4m_1428d5870 {
extern float DAT_146721b9c;
extern const unsigned char DAT_1438cb980[256];

class ImageSpaceEffect
{
public:
    uint8_t unk00[0xB0];
};

struct ImageSpaceTexture
{
    uint8_t unk00[40];
};

class ImageSpaceEffectNoise : public ImageSpaceEffect
{
public:
    ImageSpaceTexture pNoiseMap;
    ImageSpaceTexture pTexBuffer;
    ImageSpaceTexture pPermutedTex2D;
    ImageSpaceTexture pPermutedGradientTex;
    unsigned char p[512];
    float fTexRatio0[4];
    float fTexRatio1[4];
    bool bIsLoaded;

    void InitializeUtilityBuffers();
};

// src: PC_PDB_2019 0x1428d5870
void ImageSpaceEffectNoise::InitializeUtilityBuffers()
{
    unsigned int uiOffset = ((unsigned int)DAT_146721b9c * 0x5391313du + 0x22fc2945u) >> 24;
    for (unsigned int i = 0; i < 256; ++i)
    {
        p[i] = p[256 + i] = DAT_1438cb980[(i + uiOffset) & 0xFF];
    }
    bIsLoaded = true;
}
}   // namespace f4m_1428d5870

// @f4 0x1428d59b0
namespace f4m_1428d59b0 {
struct Object;

struct Object
{
	char pad00[0x370];
	unsigned char u370;
};

void FUN_1428d5870();

unsigned char FUN_1428d59b0(Object* apThis)
{
	if (!apThis->u370)
	{
	FUN_1428d5870();
	}
	return 1;
}
}   // namespace f4m_1428d59b0

// @f4 0x1428d59d0
namespace f4m_1428d59d0 {
class ImageSpaceEffectNoise
{
    struct PassArray
    {
        void* vtable;
        void** entries;
        unsigned short capacity, extent, occupied, growBy;
    };

    struct TextureBinding
    {
        bool active;
        void* texture;
        int targetIndices[3];
        unsigned int samplerModes[2];
        bool bound;
    };

    void* vtable;
    unsigned short effectFlags;
    PassArray effects, parameters, inputTextures, outputTextures, inputs, indices;
    bool passFlag;
    unsigned int passCount;
    bool enabled;
    TextureBinding noiseTextures[4];
    unsigned char permutation[512];
public:
    float FUN_1428d59d0(float x, float y,
                              unsigned int width, unsigned int height,
                              bool repeatX, bool repeatY) const;
};

namespace {
inline float fade(float t)
{
    return t * t * t * (t * (6.0f * t - 15.0f) + 10.0f);
}

inline float interpolate(float t, float a, float b)
{
    return a + t * (b - a);
}

inline int nextCell(int cell, unsigned int period, bool repeat)
{
    int next = cell + 1;
    if (repeat)
        return next < 0 ? (abs(next) * (period - 1)) % period : next % period;
    return next;
}
}

// Interpolate gradients from the four corners of the noise cell.
float ImageSpaceEffectNoise::FUN_1428d59d0(float x, float y,
                    unsigned int width, unsigned int height,
                    bool repeatX, bool repeatY) const
{
    int ix = static_cast<int>(x - 0.5f);
    int iy = static_cast<int>(y - 0.5f);
    x -= ix;
    y -= iy;
    ix &= 255;
    iy &= 255;
    float u = fade(x), v = fade(y);
    int nx = nextCell(ix, width, repeatX);
    int ny = nextCell(iy, height, repeatY);
    int xy00 = permutation[ix] + iy, xy10 = permutation[nx] + iy;
    int xy01 = permutation[ix] + ny, xy11 = permutation[nx] + ny;
    const float farX = x - 1.0f, farY = y - 1.0f;
    float upperRight;
    switch (permutation[xy11] & 7) {
    case 0: upperRight = farX + farY; break;
    case 1: upperRight = farX - farY; break;
    case 2: upperRight = farY - farX; break;
    case 3: upperRight = -farX - farY; break;
    case 4: upperRight = farX; break;
    case 5: upperRight = -farX; break;
    case 6: upperRight = farY; break;
    default: upperRight = -farY; break;
    }
    float upperLeft;
    switch (permutation[xy01] & 7) {
    case 0: upperLeft = x + farY; break;
    case 1: upperLeft = x - farY; break;
    case 2: upperLeft = farY - x; break;
    case 3: upperLeft = -x - farY; break;
    case 4: upperLeft = x; break;
    case 5: upperLeft = -x; break;
    case 6: upperLeft = farY; break;
    default: upperLeft = -farY; break;
    }
    float lowerRight;
    switch (permutation[xy10] & 7) {
    case 0: lowerRight = farX + y; break;
    case 1: lowerRight = farX - y; break;
    case 2: lowerRight = y - farX; break;
    case 3: lowerRight = -farX - y; break;
    case 4: lowerRight = farX; break;
    case 5: lowerRight = -farX; break;
    case 6: lowerRight = y; break;
    default: lowerRight = -y; break;
    }
    float lowerLeft;
    switch (permutation[xy00] & 7) {
    case 0: lowerLeft = x + y; break;
    case 1: lowerLeft = x - y; break;
    case 2: lowerLeft = y - x; break;
    case 3: lowerLeft = -x - y; break;
    case 4: lowerLeft = x; break;
    case 5: lowerLeft = -x; break;
    case 6: lowerLeft = y; break;
    default: lowerLeft = -y; break;
    }
    return interpolate(v, interpolate(u, lowerLeft, lowerRight), interpolate(u, upperLeft, upperRight));
}
}   // namespace f4m_1428d59d0

// @f4 0x1428d5d30
namespace f4m_1428d5d30 {
class ImageSpaceEffectNoise
{
    struct PassArray
    {
        void* vtable;
        void** entries;
        unsigned short capacity, extent, occupied, growBy;
    };

    struct TextureBinding
    {
        bool active;
        void* texture;
        int targetIndices[3];
        unsigned int samplerModes[2];
        bool bound;
    };

    void* vtable;
    unsigned short effectFlags;
    PassArray effects, parameters, inputTextures, outputTextures, inputs, indices;
    bool passFlag;
    unsigned int passCount;
    bool enabled;
    TextureBinding noiseTextures[4];
    unsigned char permutation[512];
public:
    float FUN_1428d5d30(float x, float y, float z,
                              unsigned int width, unsigned int height, unsigned int depth,
                              bool repeatX, bool repeatY, bool repeatZ) const;
};

namespace {
inline float fade(float t)
{
    return t * t * t * (t * (6.0f * t - 15.0f) + 10.0f);
}

inline float interpolate(float t, float a, float b)
{
    return a + t * (b - a);
}

inline float gradient(int hash, float x, float y, float z)
{
    int direction = hash & 15;
    float u = direction < 8 ? x : y;
    float v = direction < 4 ? y : (direction == 12 || direction == 14 ? x : z);
    return ((direction & 1) ? -u : u) + ((direction & 2) ? -v : v);
}

inline int nextCell(int cell, unsigned int period, bool repeat)
{
    int next = cell + 1;
    if (repeat)
        return next < 0 ? (abs(next) * (period - 1)) % period : next % period;
    return next;
}
}

// Interpolate gradients from the eight corners of the noise cell.
float ImageSpaceEffectNoise::FUN_1428d5d30(float x, float y, float z,
                    unsigned int width, unsigned int height, unsigned int depth,
                    bool repeatX, bool repeatY, bool repeatZ) const
{
    int ix = static_cast<int>(x - 0.5f);
    int iy = static_cast<int>(y - 0.5f);
    int iz = static_cast<int>(z - 0.5f);
    x -= ix;
    y -= iy;
    z -= iz;
    ix &= 255;
    iy &= 255;
    iz &= 255;
    float u = fade(x), v = fade(y), w = fade(z);
    int nx = nextCell(ix, width, repeatX);
    int ny = nextCell(iy, height, repeatY);
    int nz = nextCell(iz, depth, repeatZ);
    int xy00 = permutation[ix] + iy, xy10 = permutation[nx] + iy;
    int xy01 = permutation[ix] + ny, xy11 = permutation[nx] + ny;
    int corner000 = permutation[xy00] + iz, corner100 = permutation[xy10] + iz;
    int corner010 = permutation[xy01] + iz, corner110 = permutation[xy11] + iz;
    int corner001 = permutation[xy00] + nz, corner101 = permutation[xy10] + nz;
    int corner011 = permutation[xy01] + nz, corner111 = permutation[xy11] + nz;
    const float farX = x - 1.0f, farY = y - 1.0f, farZ = z - 1.0f;
    return interpolate(w,
        interpolate(v,
            interpolate(u,
                gradient(permutation[corner000], x, y, z),
                gradient(permutation[corner100], farX, y, z)),
            interpolate(u,
                gradient(permutation[corner010], x, farY, z),
                gradient(permutation[corner110], farX, farY, z))),
        interpolate(v,
            interpolate(u,
                gradient(permutation[corner001], x, y, farZ),
                gradient(permutation[corner101], farX, y, farZ)),
            interpolate(u,
                gradient(permutation[corner011], x, farY, farZ),
                gradient(permutation[corner111], farX, farY, farZ))));
}
}   // namespace f4m_1428d5d30
