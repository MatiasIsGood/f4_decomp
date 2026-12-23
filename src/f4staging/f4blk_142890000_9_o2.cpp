// src/f4staging/f4blk_142890000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>

// @f4 0x142899170
namespace f4m_142899170 {
class ImageSpaceEffectParam;

class ImageSpaceTexture
{
public:
	char pad00[0x28];
};

void FUN_1428cd920(ImageSpaceTexture* apTexture, unsigned int auiTarget); // ImageSpaceTexture: borrow a render target

class ImageSpaceEffect
{
public:
	virtual ~ImageSpaceEffect();
	virtual void BorrowTextures(ImageSpaceEffectParam* apParam);

	void SetTexture(unsigned short ausIndex, ImageSpaceTexture* apTexture)
	{
		if (ausIndex >= usTextureCount)
		{
			usTextureCount = ausIndex + 1;
			if (apTexture)
				++usUsedTextures;
		}
		else if (apTexture)
		{
			if (!pTextures[ausIndex])
				++usUsedTextures;
		}
		else if (pTextures[ausIndex])
			--usUsedTextures;
		pTextures[ausIndex] = apTexture;
	}

	char pad08[0x48 - 0x8];
	ImageSpaceTexture** pTextures;
	char pad50[0x52 - 0x50];
	unsigned short usTextureCount;
	unsigned short usUsedTextures;
	char pad56[0xb0 - 0x56];
};

class ImageSpaceEffectFullScreenBlur : public ImageSpaceEffect
{
public:
	virtual void BorrowTextures(ImageSpaceEffectParam*);

	ImageSpaceTexture pBufferA[3];
};

// src: PC_PDB_2019 0x142899170 (BSShader/ImageSpaceEffectBlur.cpp)
void ImageSpaceEffectFullScreenBlur::BorrowTextures(ImageSpaceEffectParam*)
{
	FUN_1428cd920(&pBufferA[0], 0x18);
	SetTexture(2, &pBufferA[0]);
	FUN_1428cd920(&pBufferA[1], 0x19);
	SetTexture(3, &pBufferA[1]);
}
}   // namespace f4m_142899170

// @f4 0x142899260
namespace f4m_142899260 {
// Gamebryo NiTArray (src: Gamebryo SDK layout): sizes are 16-bit.
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    void SetAt(uint32_t index, const T& element)
    {
        if (index >= size)
        {
            size = (uint16_t)(index + 1);
            if (element != T(0))
                ++usedSize;
        }
        else if (element != T(0))
        {
            if (base[index] == T(0))
                ++usedSize;
        }
        else if (base[index] != T(0))
        {
            --usedSize;
        }
        base[index] = element;
    }

    T* base;            // 0x08
    uint16_t maxSize;   // 0x10
    uint16_t size;      // 0x12
    uint16_t usedSize;  // 0x14
    uint16_t growBy;    // 0x16
};

class ImageSpaceTexture;

// src: RTTI (class name)
class ImageSpaceEffectFullScreenBlur
{
public:
    void FUN_142899260();

    void* vtable;                                   // 0x00
    char pad08[0x40 - 0x8];
    NiTArray<ImageSpaceTexture*> textures;          // 0x40
};

// Virtual slot 6: clears texture slots 2 and 3.
void ImageSpaceEffectFullScreenBlur::FUN_142899260()
{
    textures.SetAt(2, 0);
    textures.SetAt(3, 0);
}
}   // namespace f4m_142899260

// @f4 0x1428992d0
namespace f4m_1428992d0 {
// src: PDB 1.10.155
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

struct NiMatrix3
{
    NiPoint4 m_pEntry[3];
};

struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct NiCamera
{
    char m_unk00[0x30];
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

inline NiPoint3 operator-(const NiPoint3& a, const NiPoint3& b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator/(const NiPoint3& a, const NiPoint3& b) { return NiPoint3(a.x / b.x, a.y / b.y, a.z / b.z); }

// Remembered camera state: the flag telling the blur that the camera moved, the
// remembered view direction and the remembered position.
extern unsigned char DAT_146732e54;
// NiPoint3::UNIT_ALL, the value both lists start from.
extern const NiPoint3 DAT_1438487d0;
extern NiPoint3 DAT_146733040;
extern NiPoint3 DAT_146733050;

class ImageSpaceEffectFullScreenBlur
{
public:
    static void CheckCamera(NiCamera* apCam);
};

// src: PC_PDB_2019 0x1428992d0
// Compares the camera's world position and view direction with the ones remembered
// from the previous frame; a change of more than one percent on any axis marks the
// camera as moving. The new transform is remembered for the next frame.
void ImageSpaceEffectFullScreenBlur::CheckCamera(NiCamera* apCam)
{
    if (apCam == nullptr)
    {
        DAT_146732e54 = 0;
        DAT_146733040 = DAT_1438487d0;
        return;
    }

    NiPoint3 kLoc = apCam->m_kWorld.m_Translate;   // where the camera looks from
    NiPoint3 kDir;
    kDir.x = apCam->m_kWorld.m_Rotate.m_pEntry[0].x;
    kDir.y = apCam->m_kWorld.m_Rotate.m_pEntry[0].y;
    kDir.z = apCam->m_kWorld.m_Rotate.m_pEntry[0].z;

    // relative move and turn since the remembered transform
    NiPoint3 kLocDiff = kLoc - DAT_146733050;
    NiPoint3 kDirDiff = kDir - DAT_146733040;
    NiPoint3 kLocDelta = kLocDiff / DAT_146733050;
    NiPoint3 kDirDelta = kDirDiff / DAT_146733040;

    if (kLocDelta.x > 0.01f || kLocDelta.y > 0.01f || kLocDelta.z > 0.01f
        || kDirDelta.x > 0.01f || kDirDelta.y > 0.01f || kDirDelta.z > 0.01f)
    {
        DAT_146732e54 = 1;
    }
    else
    {
        DAT_146732e54 = 0;
    }

    DAT_146733050 = kLoc;
    DAT_146733040 = kDir;
}
}   // namespace f4m_1428992d0

// @f4 0x1428994e0
namespace f4m_1428994e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142897780(void*, int);

void* FUN_1428994e0(void* apArg1, int apArg2)
{
    FUN_142897780(apArg1, apArg2);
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
}   // namespace f4m_1428994e0

// @f4 0x142899540
namespace f4m_142899540 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142898410(void*, int);

void* FUN_142899540(void* apArg1, int apArg2)
{
    FUN_142898410(apArg1, apArg2);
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
}   // namespace f4m_142899540

// @f4 0x1428995b0
namespace f4m_1428995b0 {
struct Obj {
    char m_pad_0x0[0xb4];
    unsigned char m_value;
};

void FUN_1428995b0(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1428995b0

// @f4 0x1428995c0
namespace f4m_1428995c0 {
struct Obj {
    char m_pad_0x0[0xb6];
    unsigned char m_value;
};

void FUN_1428995c0(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1428995c0

// @f4 0x1428995d0
namespace f4m_1428995d0 {
struct Object_1428995d0 {
    char pad00[0x80];
    uint32_t width;   // 80
    uint32_t height;  // 84
};

// Stores the two values at +0x80 and +0x84.
void FUN_1428995d0(Object_1428995d0* object, uint32_t width, uint32_t height)
{
    object->width = width;
    object->height = height;
}
}   // namespace f4m_1428995d0

// @f4 0x1428995e0
namespace f4m_1428995e0 {
struct Obj {
    char m_pad_0x0[0xb5];
    unsigned char m_value;
};

void FUN_1428995e0(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1428995e0

// @f4 0x1428995f0
namespace f4m_1428995f0 {
struct Obj {
    char m_pad_0x0[0xb0];
    int m_value;
};

void FUN_1428995f0(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1428995f0

// @f4 0x1428996a0
namespace f4m_1428996a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x28];
    Object3* m30;
    uint8_t pad38[0x2];
    unsigned short m3a;
    unsigned short m3c;
    uint8_t pad3e[0xa];
    Object2* m48;
    uint8_t pad50[0x2];
    unsigned short m52;
    unsigned short m54;
    uint8_t pad56[0xb2];
    unsigned char m108;
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
    void* m18;
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8;
    uint8_t pad10[0x8];
    Object5* m18;
};

struct Object4
{
    virtual void* vf0(int);
};

struct Object5
{
    virtual void* vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_14309a578[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_1428cd910(void*);
void FUN_1428ce190(void*);

void FUN_1428996a0(Object* apArg1)
{
    apArg1->m0 = DAT_14309a578;
    void* value7 = apArg1->m48->m10;
    if (apArg1->m48->m10 != 0)
    {
        void* value = apArg1->m48->m10;
        FUN_1428cd910(apArg1->m48->m10);
        if (DAT_1438cce00 != (0 + 2))
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value, 0);
        if (((unsigned short)(0 + 2)) >= apArg1->m52)
        {
            apArg1->m52 = 0 + 3;
        }
        else
        {
            if (apArg1->m48->m10 != 0)
            {
                apArg1->m54 += 0xffff;
            }
        }
        apArg1->m48->m10 = 0;
        value7 = value;
    }
    void* value14 = apArg1->m48->m18;
    if (apArg1->m48->m18 != 0)
    {
        void* value8 = apArg1->m48->m18;
        FUN_1428cd910(apArg1->m48->m18);
        if (DAT_1438cce00 != (0 + 2))
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value8, 0);
        if (((unsigned short)(0 + 3)) >= apArg1->m52)
        {
            apArg1->m52 = 4;
        }
        else
        {
            if (apArg1->m48->m18 != 0)
            {
                apArg1->m54 += 0xffff;
            }
        }
        apArg1->m48->m18 = 0;
        value14 = value8;
    }
    if (apArg1->m30->m8 != 0)
    {
        apArg1->m30->m8->vf0(1);
        if (1 >= apArg1->m3a)
        {
            apArg1->m3a = 0 + 2;
        }
        else
        {
            if (apArg1->m30->m8 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m8 = 0;
    }
    if (apArg1->m30->m18 != 0)
    {
        apArg1->m30->m18->vf0(1);
        if (((unsigned short)(0 + 3)) >= apArg1->m3a)
        {
            apArg1->m3a = 4;
        }
        else
        {
            if (apArg1->m30->m18 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m18 = 0;
    }
    void* cur = &apArg1->m108;
    int cur2 = 1;
    do
    {
        cur = (uint8_t*)cur - 0x28;
        FUN_1428cd910(cur);
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    FUN_1428ce190(apArg1);
}
}   // namespace f4m_1428996a0

// @f4 0x142899870
namespace f4m_142899870 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct InputSlots_142899870 {
    void* items[4];                      
};

struct TextureArray_142899870 {
    uint8_t unk00[0x10];                 
};

struct Effect_142899870 {
    uint8_t unk00[0x30];                 
    InputSlots_142899870* inputs;        
    uint8_t unk38[2];                    
    uint16_t slotCount;                  
    uint16_t activeCount;                
    uint8_t unk3e[2];                    
    TextureArray_142899870 textures;     
};

struct CameraPrefix_142899870 {
    uint8_t unk00[0x118];                
};

struct CameraBase_142899870 {
    uint8_t unk00[0x1f0];                
    uint32_t first;                      
    uint8_t unk1f4[0x14];                
    uint32_t second;                     
};

struct Manager_142899870 {
    uint8_t unk00[0xc0];                 
    void* effectC0;                      
    uint8_t unkC8[0x178];                
    void* effect240;                     
    uint8_t unk248[0x40];                
    CameraPrefix_142899870* camera;      
};

struct Param_142899870 {
    uint8_t unk00[0x18];                 
    Manager_142899870* manager;          
};

struct ShaderParam_142899870 {
    uint8_t unk00[0x90];                 
};

static inline void SetInput_142899870(Effect_142899870* effect, uint16_t index, void* value)
{
    if (index >= effect->slotCount) {
        effect->slotCount = index + 1;
        if (value)
            ++effect->activeCount;
    } else if (value) {
        if (!effect->inputs->items[index])
            ++effect->activeCount;
    } else if (effect->inputs->items[index]) {
        --effect->activeCount;
    }
    effect->inputs->items[index] = value;
}

void FUN_1428ce7e0(Effect_142899870* effect, int count);
void FUN_142805d00(TextureArray_142899870* array, uint32_t count);
void FUN_1428cedd0(Effect_142899870* effect, int slot, int input, uint32_t filter);
void FUN_1428ce830(Effect_142899870* effect, int slot, void* source, void* param, int filter);
void FUN_1428cee80(Effect_142899870* effect, int slot, int inputA, int inputB, uint32_t filterA, uint32_t filterB);
void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
ShaderParam_142899870* FUN_14282c200(ShaderParam_142899870* shader);
void FUN_1401e0c80(ShaderParam_142899870* shader, int countA, int countB);

void FUN_142899870(Effect_142899870* effect, Param_142899870* param)
{
    FUN_1428ce7e0(effect, 4);
    FUN_142805d00(&effect->textures, 4);

    SetInput_142899870(effect, 0, 0);
    FUN_1428cedd0(effect, 0, 1, 0);
    FUN_1428ce830(effect, 0, param->manager->effect240, 0, 2);

    SetInput_142899870(effect, 1, 0);
    FUN_1428cee80(effect, 1, 2, 3, 0, 0);
    FUN_1428ce830(effect, 1, param->manager->effectC0, 0, 2);

    SetInput_142899870(effect, 2, 0);
    FUN_1428cee80(effect, 2, 2, 3, 0, 0);
    FUN_1428ce830(effect, 2, param->manager->effectC0, 0, 2);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x90, 0, false);
    ShaderParam_142899870* shader;
    if (memory)
        shader = FUN_14282c200(static_cast<ShaderParam_142899870*>(memory));
    else
        shader = 0;

    CameraPrefix_142899870* camera = param->manager->camera;
    CameraBase_142899870* base = camera ? reinterpret_cast<CameraBase_142899870*>(camera - 1)
                                        : reinterpret_cast<CameraBase_142899870*>(0);
    uint32_t first = base->first;
    uint32_t second = base->second;

    FUN_1401e0c80(shader, static_cast<int>(first - 1), static_cast<int>(second));

    SetInput_142899870(effect, 3, shader);
    FUN_1428cee80(effect, 3, 1, 2, 0, 0);

    void* target = reinterpret_cast<CameraPrefix_142899870*>(base) + 1;
    FUN_1428ce830(effect, 3, target, shader, 0);
}
}   // namespace f4m_142899870

// @f4 0x142899ae0
namespace f4m_142899ae0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48;
    uint8_t pad50[0x2];
    unsigned short m52;
    unsigned short m54;
    uint8_t pad56[0x62];
    unsigned char mb8;
    uint8_t padb9[0x27];
    unsigned char me0;
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
    void* m18;
};

void FUN_1428cd920(void*, int);

void FUN_142899ae0(Object* apArg1)
{
    void* value;
    void* value2;
    void* value3;
    FUN_1428cd920(&apArg1->mb8, 0x46);
    if (2 >= apArg1->m52)
    {
        apArg1->m52 = 2 + 1;
        if (&apArg1->mb8 == 0)
        {
            goto L_6e;
        }
        ++apArg1->m54;
    }
    else
    {
        if (&apArg1->mb8 != 0)
        {
            if (apArg1->m48->m10 != 0)
            {
                goto L_6e;
            }
            value = apArg1->m48;
            ++apArg1->m54;
        }
        else
        {
            if (apArg1->m48->m10 != 0)
            {
                value2 = apArg1->m48;
                apArg1->m54 += 0xffff;
            }
        }
    }
    L_6e: ;
    value3 = apArg1->m48;
    (&apArg1->m48->m10)[0] = &apArg1->mb8;
    FUN_1428cd920(&apArg1->me0, 0x44);
    if (((unsigned short)(2 + 1)) >= apArg1->m52)
    {
        apArg1->m52 = 4;
        if (&apArg1->me0 == 0)
        {
            goto L_c5;
        }
        ++apArg1->m54;
        goto L_c5;
    }
    else
    {
        if (&apArg1->me0 != 0)
        {
            if (apArg1->m48->m18 != 0)
            {
                goto L_c5;
            }
            ++apArg1->m54;
            goto L_c5;
        }
        else
        {
            if (apArg1->m48->m18 != 0)
            {
                apArg1->m54 += 0xffff;
            }
        }
    }
    L_c5: ;
    (&apArg1->m48->m18)[0] = &apArg1->me0;
}
}   // namespace f4m_142899ae0

// @f4 0x142899bd0
namespace f4m_142899bd0 {
uint64_t FUN_142899bd0(uint64_t arg1)
{
    uint64_t result;
    const uint16_t value151 = *reinterpret_cast<const uint16_t*>(arg1 + 0x52);
    if (!(static_cast<uint16_t>(2) < value151)) {
        *reinterpret_cast<uint16_t*>(arg1 + 0x52) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint64_t>(2) + 0x1));
    } else {
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(value281 + 0x10);
        if (!(value321 == 0)) {
            *reinterpret_cast<uint16_t*>(arg1 + 0x54) = (*reinterpret_cast<const uint16_t*>(arg1 + 0x54) + static_cast<uint16_t>(0xffff));
        }
    }
    const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    *reinterpret_cast<uint64_t*>(value441 + 0x10) = static_cast<uint64_t>(0);
    const uint16_t value541 = *reinterpret_cast<const uint16_t*>(arg1 + 0x52);
    if (!(static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint64_t>(2) + 0x1)) < value541)) {
        *reinterpret_cast<uint16_t*>(arg1 + 0x52) = static_cast<uint16_t>(4);
        const uint64_t value701 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
        *reinterpret_cast<uint64_t*>(value701 + 0x18) = static_cast<uint64_t>(0);
        result = value701;
    } else {
        const uint64_t value791 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
        const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value791 + 0x18);
        if (!(value831 == static_cast<uint64_t>(0))) {
            *reinterpret_cast<uint16_t*>(arg1 + 0x54) = (*reinterpret_cast<const uint16_t*>(arg1 + 0x54) + static_cast<uint16_t>(0xffff));
        }
        *reinterpret_cast<uint64_t*>(value791 + 0x18) = static_cast<uint64_t>(0);
        result = value791;
    }
    return result;
}
}   // namespace f4m_142899bd0

// @f4 0x142899c70
namespace f4m_142899c70 {
// src: PC_PDB_2019 0x142899c70 (BSShader/ImageSpaceEffectGetHit.cpp)
// ImageSpaceEffectGetHit::UpdateParams: sets the blur strength constant, then the hit direction (an angle that
// turns once an hour of game time, scaled by the hit strength), and resets the blend factor to 2.

class ImageSpaceEffectParam;

// src: PC_PDB_2019 (ImageSpaceShaderParam, reduced)
class ImageSpaceShaderParam
{
public:
    void SetPixelConstant(int aiIndex, float afX, float afY, float afZ, float afW);
};

// The shader the effect drives, reduced to its parameter block (reasoned name).
struct ImageSpaceEffectShader
{
    void* pVTable;                          // 00
    void* pShader;                          // 08
    void* pTechnique;                       // 10
    ImageSpaceShaderParam* pShaderParam;    // 18
};

extern float DAT_146733060;           // blur scale
extern float DAT_14673306c;           // blur strength
extern float DAT_146721b98;           // game hour time
extern float DAT_146732e50;           // blend factor
extern char* DAT_1467220e8;           // the hit state object

// src: PC_PDB_2019 (ImageSpaceEffect, reduced)
class ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffect();

    bool bIsActive;                         // 08
    bool bParamsChanged;                    // 09
    void* pEffectList;                      // 10
    uint64_t uiEffectListCapacity;          // 18
    uint64_t uiEffectListSize;              // 20
    void* pParent;                          // 28
    ImageSpaceEffectShader* pShaderInfo;    // 30
};

// src: RTTI (ImageSpaceEffectGetHit)
class ImageSpaceEffectGetHit : public ImageSpaceEffect
{
public:
    virtual bool UpdateParams(ImageSpaceEffectParam*);
};

bool ImageSpaceEffectGetHit::UpdateParams(ImageSpaceEffectParam*)
{
    ImageSpaceShaderParam* pParam = pShaderInfo->pShaderParam;
    float fAngle = DAT_146721b98 * 0.00027777778f * 6.28318f;
    float fStrength = *(float*)(DAT_1467220e8 + 0xec);
    pParam->SetPixelConstant(0, 0.0f, 0.0f, DAT_146733060 * DAT_14673306c, DAT_14673306c);

    pParam->SetPixelConstant(1, sinf(fAngle) * fStrength, cosf(fAngle) * fStrength, 1.0f, 1.0f);

    DAT_146732e50 = 2.0f;
    return true;
}
}   // namespace f4m_142899c70

// @f4 0x142899d60
namespace f4m_142899d60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428996a0(void*, int);

void* FUN_142899d60(void* apArg1, int apArg2)
{
    FUN_1428996a0(apArg1, apArg2);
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
}   // namespace f4m_142899d60

// @f4 0x142899dc0
namespace f4m_142899dc0 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x38];
	Member40_Object k40;
};

extern void* DAT_14309a5e8[];
void FUN_1428ce0b0();
void FUN_142805d00(void*, unsigned int);

Object* FUN_142899dc0(Object* apThis)
{
	FUN_1428ce0b0();
	apThis->pVtable = DAT_14309a5e8;
	FUN_142805d00(&apThis->k40, 2);
	return apThis;
}
}   // namespace f4m_142899dc0

// @f4 0x142899e00
namespace f4m_142899e00 {
// An object held in an image space effect's array, deleted through its virtual destructor.  src: reasoned
class ImageSpaceEffectItem {
public:
    virtual ~ImageSpaceEffectItem();
};

// NiTArray<ImageSpaceEffectItem*> (Gamebryo array: base, max size, size, used size, grow-by).  src: reasoned (layout)
struct ImageSpaceEffectItemArray {
    void SetAt(uint16_t index, ImageSpaceEffectItem* element)
    {
        if (index >= m_usSize) {
            m_usSize = index + 1;
            if (element) ++m_usESize;
        } else if (element) {
            if (!m_pBase[index]) ++m_usESize;
        } else if (m_pBase[index]) {
            --m_usESize;
        }
        m_pBase[index] = element;
    }

    const void* const* vtable;
    ImageSpaceEffectItem** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// ImageSpaceEffectRadialBlur over its ImageSpaceEffect base.  src: RTTI
struct ImageSpaceEffectRadialBlur_Object {
    const void* const* vtable;
    uint8_t base[0x20];
    ImageSpaceEffectItemArray items;
};

// vtable of ImageSpaceEffectRadialBlur (src: RTTI)
extern const void* const DAT_14309a5e8[];
// ImageSpaceEffect destructor
void FUN_1428ce190(void* effect);

// src: RTTI (ImageSpaceEffectRadialBlur vtable): its destructor
void DestroyImageSpaceEffectRadialBlur(ImageSpaceEffectRadialBlur_Object* effect)
{
    effect->vtable = DAT_14309a5e8;
    if (ImageSpaceEffectItem* item = effect->items.m_pBase[0]) {
        delete item;
        effect->items.SetAt(0, nullptr);
    }
    FUN_1428ce190(effect);
}
}   // namespace f4m_142899e00

// @f4 0x142899ff0
namespace f4m_142899ff0 {
// src: reasoned layout from this function: the image-space parameters (the radial-blur block at +0xF0)
struct RadialBlurParameters {
    uint8_t unk000[0xf0];
    float constant0X;  // F0
    float constant0Y;  // F4
    float constant0Z;  // F8
    float constant0W;  // FC
    float constant1Z;  // 100
    float constant1X;  // 104
    float constant1Y;  // 108
};

extern RadialBlurParameters* DAT_1467220e8;  // the current image-space parameters
extern float DAT_143850cb8;                  // the fourth component of the second constant

// src: RTTI (.?AVImageSpaceEffectRadialBlur@@, an ImageSpaceEffect); fields from this function
struct ImageSpaceEffectRadialBlurView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void** shaders;  // 30 the effect's shader list (first entry used)
};

void FUN_14282c460(void* shader, int index, float x, float y, float z, float w);  // sets a four-float shader constant

// src: RTTI (slot 9 of ImageSpaceEffectRadialBlur's vtable); the function's name is not known. Copies the radial-blur
// parameters into the first shader's constants 0 and 1 and reports success.
bool FUN_142899ff0(ImageSpaceEffectRadialBlurView* effect, void* parameters)
{
    RadialBlurParameters* blur = DAT_1467220e8;
    void* shader = effect->shaders[0];
    float z = blur->constant1Z;
    float x = blur->constant1X;
    float y = blur->constant1Y;
    FUN_14282c460(shader, 0, blur->constant0X, blur->constant0Y, blur->constant0Z, blur->constant0W);
    FUN_14282c460(shader, 1, x, y, z, DAT_143850cb8);
    return true;
}
}   // namespace f4m_142899ff0
