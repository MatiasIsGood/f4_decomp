// src/f4staging/f4blk_1428d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1428d1350
namespace f4m_1428d1350 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48;
    uint8_t pad50[0x2];
    uint16_t m52;
    uint16_t m54;
    uint8_t pad56[0x62];
    Object3* mb8;
    uint8_t padb9[0xf];
    uint8_t mc8;
    uint8_t padc9[0x27];
    uint8_t mf0;
    uint8_t padf1[0x27];
    uint8_t m118;
    uint8_t pad119[0x27];
    uint8_t m140;
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};

struct Object3
{
    uint8_t pad0[0x3];
    uint8_t m3;
};

extern "C" void FUN_1428cd920(void*, int);
extern "C" void FUN_1428cd940(void*, int);

void FUN_1428d1350(Object* param)
{
    Object* value = param;
    Object* tex1 = (Object*)((uint8_t*)value + 0xf0);
    FUN_1428cd920(tex1, 0x46);
    uint16_t index1 = 2;
    uint16_t next1 = (uint16_t)(index1 + 1);
    uint16_t minus1 = (uint16_t)-1;
    if (index1 >= value->m52)
    {
        value->m52 = next1;
        if (tex1 != 0)
        {
            value->m54++;
        }
    }
    else
    {
        Object2* obj = value->m48;
        if (tex1 != 0)
        {
            if (obj->m10 == 0)
            {
                value->m54++;
            }
        }
        else if (obj->m10 != 0)
        {
            value->m54 = (uint16_t)(value->m54 + minus1);
        }
    }
    (&value->m48->m10)[0] = tex1;
    Object* tex2 = (Object*)((uint8_t*)value + 0x118);
    FUN_1428cd920(tex2, 0x44);
    uint16_t index2 = 4;
    if (next1 >= value->m52)
    {
        value->m52 = index2;
        if (tex2 != 0)
        {
            value->m54++;
        }
    }
    else
    {
        Object2* obj = value->m48;
        if (tex2 != 0)
        {
            if (obj->m18 == 0)
            {
                value->m54++;
            }
        }
        else if (obj->m18 != 0)
        {
            value->m54 = (uint16_t)(value->m54 + minus1);
        }
    }
    (&value->m48->m18)[0] = tex2;
    uint16_t index3 = 5;
    if (value->mb8->m3 != 0)
    {
        Object* tex3 = (Object*)((uint8_t*)value + 0xc8);
        if (index3 >= value->m52)
        {
            value->m52 = 6;
            if (tex3 != 0)
            {
                value->m54++;
            }
        }
        else
        {
            Object2* obj = value->m48;
            if (tex3 != 0)
            {
                if (obj->m28 == 0)
                {
                    value->m54++;
                }
            }
            else if (obj->m28 != 0)
            {
                value->m54 = (uint16_t)(value->m54 + minus1);
            }
        }
        (&value->m48->m28)[0] = tex3;
    }
    else
    {
        if (index3 >= value->m52)
        {
            value->m52 = 6;
        }
        else if (value->m48->m28 != 0)
        {
            value->m54 = (uint16_t)(value->m54 + minus1);
        }
        (&value->m48->m28)[0] = 0;
    }
    Object* tex4 = (Object*)((uint8_t*)value + 0x140);
    FUN_1428cd940(tex4, 1);
    if (index2 >= value->m52)
    {
        value->m52 = index3;
        if (tex4 != 0)
        {
            value->m54++;
        }
    }
    else
    {
        Object2* obj = value->m48;
        if (tex4 != 0)
        {
            if (obj->m20 == 0)
            {
                value->m54++;
            }
        }
        else if (obj->m20 != 0)
        {
            value->m54 = (uint16_t)(value->m54 + minus1);
        }
    }
    (&value->m48->m20)[0] = tex4;
}
}   // namespace f4m_1428d1350

// @f4 0x1428d1530
namespace f4m_1428d1530 {
// src: PC_PDB_2019 (ImageSpaceTexture)
class ImageSpaceTexture
{
public:
    void ClearTexture();
};

// src: Gamebryo (NiTArray<T>: m_pBase, m_usMaxSize, m_usSize, m_usESize (count of non-null slots), m_usGrowBy)
template <class T>
class NiTPrimitiveArray
{
public:
    virtual ~NiTPrimitiveArray();

    T GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void SetAt(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_usSize)
        {
            m_usSize = (unsigned short)(uiIndex + 1);
            if (element != T(0))
                m_usESize++;
        }
        else
        {
            if (element != T(0))
            {
                if (m_pBase[uiIndex] == T(0))
                    m_usESize++;
            }
            else
            {
                if (m_pBase[uiIndex] != T(0))
                    m_usESize--;
            }
        }
        m_pBase[uiIndex] = element;
    }

    T* m_pBase;                 // 08
    unsigned short m_usMaxSize; // 10
    unsigned short m_usSize;    // 12
    unsigned short m_usESize;   // 14
    unsigned short m_usGrowBy;  // 16
};

// src: PC_PDB_2019 (ImageSpaceEffect, reduced)
class ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffect();

    bool bIsActive;                                     // 08
    bool bParamsChanged;                                // 09
    void* pEffectList;                                  // 10
    uint64_t uiEffectListCapacity;                      // 18
    uint64_t uiEffectListSize;                          // 20
    void* pParent;                                      // 28
    void* pShaderInfo;                                  // 30
    void* pEffectParamList;                             // 38
    NiTPrimitiveArray<ImageSpaceTexture*> TextureA;     // 40
};

// src: PC_PDB_2019 (ImageSpaceEffectOption)
class ImageSpaceEffectOption : public ImageSpaceEffect
{
};

// src: PC_PDB_2019 0x1428d1530
class ImageSpaceEffectDepthOfField : public ImageSpaceEffectOption
{
public:
    virtual void ReturnTextures();
};

// src: PC_PDB_2019 0x1428d1530
void ImageSpaceEffectDepthOfField::ReturnTextures()
{
    TextureA.SetAt(2, 0);
    TextureA.SetAt(3, 0);
    TextureA.GetAt(4)->ClearTexture();
    TextureA.SetAt(4, 0);
    if (TextureA.GetAt(5))
        TextureA.SetAt(5, 0);
}
}   // namespace f4m_1428d1530

// @f4 0x1428d1620
namespace f4m_1428d1620 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428d0890(void*, int);

void* FUN_1428d1620(void* apArg1, int apArg2)
{
    FUN_1428d0890(apArg1, apArg2);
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
}   // namespace f4m_1428d1620

// @f4 0x1428d1810
namespace f4m_1428d1810 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* m0;
    uint8_t pad8[0x28];
    Object2* m30;
    uint8_t pad38[0x2];
    unsigned short m3a;
    unsigned short m3c;
    uint8_t pad3e[0x72];
    void* mb0;
    void* mb8;
    uint8_t padc0[0x8];
    unsigned char mc8;
    uint8_t padc9[0xc7];
    unsigned char m190;
    uint8_t pad191[0x27];
    unsigned char m1b8;
};

struct Object2
{
    Object7* m0;
    Object5* m8;
    Object6* m10;
    Object3* m18;
    Object4* m20;
};

struct Object3
{
    virtual void vf0(int);
};

struct Object4
{
    virtual void vf0(int);
};

struct Object5
{
    virtual void vf0(int);
};

struct Object6
{
    virtual void vf0(int);
};

struct Object7
{
    virtual void vf0(int);
};

extern unsigned char DAT_143098c78[];
extern unsigned char DAT_14309df48[];
void FUN_141b3d920(void*);
void FUN_1428cd910(void*);
void FUN_1428ce190(void*);

void FUN_1428d1810(Object* apArg1)
{
    apArg1->m0 = DAT_14309df48;
    if (apArg1->m30->m18 != 0)
    {
        apArg1->m30->m18->vf0(4 - 3);
        if (((unsigned short)(4 - 1)) >= apArg1->m3a)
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
    if (apArg1->m30->m20 != 0)
    {
        apArg1->m30->m20->vf0(4 - 3);
        if (4 >= apArg1->m3a)
        {
            apArg1->m3a = 5;
        }
        else
        {
            if (apArg1->m30->m20 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m20 = 0;
    }
    if (apArg1->m30->m8 != 0)
    {
        apArg1->m30->m8->vf0(4 - 3);
        if (((unsigned short)(4 - 3)) >= apArg1->m3a)
        {
            apArg1->m3a = 2;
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
    if (apArg1->m30->m10 != 0)
    {
        apArg1->m30->m10->vf0(4 - 3);
        if (2 >= apArg1->m3a)
        {
            apArg1->m3a = 4 - 1;
        }
        else
        {
            if (apArg1->m30->m10 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m10 = 0;
    }
    if (apArg1->m30->m0 != 0)
    {
        apArg1->m30->m0->vf0(4 - 3);
        if (0 >= apArg1->m3a)
        {
            apArg1->m3a = 4 - 3;
        }
        else
        {
            if (apArg1->m30->m0 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m0 = 0;
    }
    void* cur = &apArg1->m1b8;
    int cur2 = 4;
    do
    {
        cur = (uint8_t*)cur - 0x28;
        FUN_1428cd910(cur);
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    FUN_1428cd910(&apArg1->mc8);
    void* value13 = apArg1->mb8;
    apArg1->mb0 = DAT_143098c78;
    FUN_141b3d920(value13);
    FUN_1428ce190(apArg1);
}
}   // namespace f4m_1428d1810

// @f4 0x1428d19f0
namespace f4m_1428d19f0 {
struct ImageEffectBase;
struct ShaderPass {
    struct Stencil { bool enabled; unsigned mode, mask; };
    Stencil& StencilState() { return *reinterpret_cast<Stencil*>(reinterpret_cast<char*>(this) + 0x20); }
};
struct ShaderBase {
    char shaderState[0x118];
};
struct ImageEffectBase { const void* dispatch; };
struct ImageShader : ShaderBase, ImageEffectBase {
    bool enabled;
    char textureState[0xcf];
    unsigned textureCount;
    char targetState[0x14];
    unsigned targetCount;
};
struct ImageManager {
    char managerState[0x18];
    ImageEffectBase** effects;
};
struct PassArray {
    ShaderPass** entries;
    unsigned short capacity, size, occupied, growBy;
    void SetAt(unsigned short index, ShaderPass* pass) {
        if (index >= size) {
            size = index + 1;
            if (pass) ++occupied;
        } else if (pass) { if (!entries[index]) ++occupied; }
        else if (entries[index]) --occupied;
        entries[index] = pass;
    }
};
struct ImageEffect {
    PassArray& Passes() { return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x30); }
};
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern float DAT_1438c9640[];
void FUN_141b0f450(MemoryManager*, int*);
void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);
ShaderPass* FUN_14282c200(void*);
void FUN_14282c4d0(ShaderPass*);
void FUN_14282c4a0(ShaderPass*,unsigned,const float*,unsigned);
void FUN_1401e0c80(ShaderPass*,unsigned,unsigned);
void FUN_1428ce7e0(ImageEffect*,unsigned);
void FUN_1428ce830(ImageEffect*,unsigned,ImageEffectBase&,ShaderPass*,unsigned);
void FUN_1428cedd0(ImageEffect*,unsigned,unsigned,unsigned);
void FUN_1428cee80(ImageEffect*,unsigned,unsigned,unsigned,unsigned,unsigned);
void FUN_1428cef40(ImageEffect*,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned);
static inline ShaderPass* NewPass() {
    if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980,0x90,0,false);
    return storage ? FUN_14282c200(storage) : 0;
}
void FUN_1428d19f0(ImageEffect* effect, ImageManager* manager) {
    FUN_1428ce7e0(effect,7);
    {
        ShaderPass* pass=NewPass();
        FUN_14282c4d0(pass);
        ImageShader* shader=static_cast<ImageShader*>(manager->effects[102]);
        FUN_1401e0c80(pass,shader->textureCount-1,shader->targetCount);
        FUN_14282c4a0(pass,2,DAT_1438c9640,64);
        FUN_1428ce830(effect,0,*shader,pass,2);
        effect->Passes().SetAt(0,pass);
        FUN_1428cedd0(effect,0,1,1);
    }
    {
        ShaderPass* pass=NewPass();
        effect->Passes().SetAt(1,pass);
        FUN_1428cee80(effect,1,2,5,0,0);
        FUN_1428ce830(effect,1,*manager->effects[25],pass,3);
    }
    {
        ShaderPass* pass=NewPass();
        effect->Passes().SetAt(2,pass);
        FUN_1428cee80(effect,2,2,5,0,0);
        FUN_1428ce830(effect,2,*manager->effects[25],pass,4);
    }
    {
        ShaderPass* pass=NewPass();
        ImageShader* shader=static_cast<ImageShader*>(manager->effects[86]);
        FUN_1401e0c80(pass,shader->textureCount-1,shader->targetCount);
        pass->StencilState().enabled=true;
        pass->StencilState().mask=255;
        pass->StencilState().mode=21;
        effect->Passes().SetAt(3,pass);
        FUN_1428cef40(effect,3,1,3,6,3,1,0);
        FUN_1428ce830(effect,3,*shader,pass,0);
        effect->Passes().SetAt(5,pass);
        FUN_1428cedd0(effect,5,1,0);
        FUN_1428ce830(effect,5,*manager->effects[72],pass,0);
    }
    {
        ShaderPass* pass=NewPass();
        ImageShader* shader=static_cast<ImageShader*>(manager->effects[87]);
        FUN_1401e0c80(pass,shader->textureCount-1,shader->targetCount);
        pass->StencilState().enabled=true;
        pass->StencilState().mode=21;
        pass->StencilState().mask=0;
        effect->Passes().SetAt(4,pass);
        FUN_1428cef40(effect,4,1,4,6,3,1,0);
        FUN_1428ce830(effect,4,*shader,pass,0);
        effect->Passes().SetAt(6,pass);
        FUN_1428cedd0(effect,6,1,0);
        FUN_1428ce830(effect,6,*manager->effects[72],pass,0);
    }
}
}   // namespace f4m_1428d19f0
