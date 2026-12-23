// src/f4staging/f4blk_142870000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142871280
namespace f4m_142871280 {
class ImageSpaceEffectParam {};
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
    void SetPixelConstant(int aiIndex, float afVal0, float afVal1, float afVal2, float afVal3);
};

class ImageSpaceTexture {
public:
    void SetClampMode(int aeMode);
    int GetStencilBuffer() const;
};

template <class T>
class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    bool bIsActive, bParamsChanged;
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures;
};

class ImageSpaceEffectSunbeams : public ImageSpaceEffect {
public:
    virtual bool UpdateParams(ImageSpaceEffectParam*);
};

extern void FUN_1428cdab0(ImageSpaceTexture* self, int aiMode);
extern void FUN_14282c460(ImageSpaceShaderParam* self, int aiIndex, float afVal0, float afVal1, float afVal2, float afVal3);
extern int FUN_1428cda60(const ImageSpaceTexture* self);

struct CameraState {
    char unk000[0x170];
    float fNear;
    float fFar;
};
struct Target {
    unsigned width, height;
    char properties[24];
};
struct NiPoint2 {
    float x, y;
};
struct NiColor {
    float r, g, b;
};

extern CameraState* DAT_146721ae0;
extern const Target DAT_14384fd30[];
extern const float DAT_143850cb8, DAT_143850cbc;
extern float DAT_146732910;
extern NiPoint2 DAT_146732918;
extern NiColor DAT_146732920;

// src: PC_PDB_2019 0x142871280
bool ImageSpaceEffectSunbeams::UpdateParams(ImageSpaceEffectParam*)
{
    FUN_1428cdab0(pTextures.m_pBase[1], 1);
    float fNear = DAT_146721ae0->fNear;
    float fFar = DAT_146721ae0->fFar;
    ImageSpaceShaderParam* pparam = static_cast<ImageSpaceShaderParam*>(pEffectParamList.m_pBase[1]);
    FUN_14282c460(pparam, 1, -100000000.0f, fNear, fFar - fNear, fFar * fNear);
    int target = FUN_1428cda60(pTextures.m_pBase[0]);
    float fWidth = static_cast<float>(static_cast<unsigned>(DAT_14384fd30[target].width * DAT_143850cb8));
    float fHeight = static_cast<float>(static_cast<unsigned>(DAT_14384fd30[target].height * DAT_143850cbc));
    NiPoint2 kInvSize = { 1.0f / fWidth, 1.0f / fHeight };
    FUN_14282c460(pparam, 0, kInvSize.x, kInvSize.y, fWidth, fHeight);
    FUN_14282c460(pparam, 2, DAT_146732918.x, DAT_146732918.y, DAT_146732910, 0.0f);
    FUN_14282c460(pparam, 3, DAT_146732920.r, DAT_146732920.g, DAT_146732920.b, 0.0f);
    FUN_1428cdab0(pTextures.m_pBase[3], 1);
    return true;
}
}   // namespace f4m_142871280

// @f4 0x142871410
namespace f4m_142871410 {
class ImageSpaceEffectSunbeams {
public:
    virtual void ReturnTextures();
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectSunbeams::ReturnTextures()
{
}
}   // namespace f4m_142871410

// @f4 0x142871420
namespace f4m_142871420 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_142871420(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_142871420

// @f4 0x142871430
namespace f4m_142871430 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void FUN_14010d0b0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_142871430(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_142871430

// @f4 0x1428714c0
namespace f4m_1428714c0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1428714c0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428714c0

// @f4 0x1428714e0
namespace f4m_1428714e0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1428714e0(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428714e0

// @f4 0x142871510
namespace f4m_142871510 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142870e90(void*, int);

void* FUN_142871510(void* apArg1, int apArg2)
{
    FUN_142870e90(apArg1, apArg2);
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
}   // namespace f4m_142871510

// @f4 0x142871570
namespace f4m_142871570 {
extern bool DAT_146732914;
struct Object_142871570 {
    char pad00[8];
    bool enabled;  // 08
};

// True when both the object's flag and the global flag at 0x146732914 are set.
bool FUN_142871570(Object_142871570* object)
{
    return object->enabled && DAT_146732914;
}
}   // namespace f4m_142871570

// @f4 0x142871590
namespace f4m_142871590 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned char u8;
};

extern float DAT_146732930;
extern void* DAT_143098a28[];
void FUN_1428ce0b0();

Object* FUN_142871590(Object* apThis)
{
	FUN_1428ce0b0();
	apThis->u8 = 1;
	apThis->pVtable = DAT_143098a28;
	DAT_146732930 = 70.0f;
	return apThis;
}
}   // namespace f4m_142871590

// @f4 0x1428715d0
namespace f4m_1428715d0 {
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

// ImageSpaceEffectMotionBlur over its ImageSpaceEffect base.  src: RTTI
struct ImageSpaceEffectMotionBlur_Object {
    const void* const* vtable;
    uint8_t base[0x20];
    ImageSpaceEffectItemArray items;
};

// vtable of ImageSpaceEffectMotionBlur (src: RTTI)
extern const void* const DAT_143098a28[];
// ImageSpaceEffect destructor
void FUN_1428ce190(void* effect);

// src: RTTI (ImageSpaceEffectMotionBlur vtable): its destructor
void DestroyImageSpaceEffectMotionBlur(ImageSpaceEffectMotionBlur_Object* effect)
{
    effect->vtable = DAT_143098a28;
    if (ImageSpaceEffectItem* item = effect->items.m_pBase[0]) {
        delete item;
        effect->items.SetAt(0, nullptr);
    }
    FUN_1428ce190(effect);
}
}   // namespace f4m_1428715d0

// @f4 0x142871820
namespace f4m_142871820 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x124];
    float m124; // +0x124
    uint8_t pad128[0x84];
    float m1ac; // +0x1ac
};

extern Object3* DAT_1467220e8;
extern float DAT_143850cb8;
extern float DAT_143850cbc;
extern float DAT_145b5b6d4;
extern float DAT_146732930;
extern int DAT_14384fd50;
extern int DAT_14384fd54;
void FUN_14282c460(void*, int, float, float, float, float);

bool FUN_142871820(Object* apArg1)
{
    void* value = apArg1->m30->m0;
    FUN_14282c460(apArg1->m30->m0, 0, (DAT_1467220e8->m124 * 0.001f) * (1.0f / DAT_145b5b6d4), DAT_1467220e8->m1ac, DAT_146732930, 0.0f);
    FUN_14282c460(value, 1, DAT_143850cb8, DAT_143850cbc, ((float)((__int64)((unsigned int)(((int)((__int64)(((float)((__int64)((unsigned int)DAT_14384fd50))) * DAT_143850cb8))) - 1)))) / ((float)((__int64)((unsigned int)DAT_14384fd50))), ((float)((__int64)((unsigned int)(((int)((__int64)(((float)((__int64)((unsigned int)DAT_14384fd54))) * DAT_143850cbc))) - 1)))) / ((float)((__int64)((unsigned int)DAT_14384fd54))));
    return true;
}
}   // namespace f4m_142871820

// @f4 0x142871910
namespace f4m_142871910 {
extern bool DAT_1438c9ad8;
struct Object_142871910 {
    char pad00[8];
    bool enabled;  // 08
};

// True when both the global flag at 0x1438c9ad8 and the object's flag are set.
bool FUN_142871910(Object_142871910* object)
{
    return DAT_1438c9ad8 && object->enabled;
}
}   // namespace f4m_142871910

// @f4 0x142871930
namespace f4m_142871930 {
class ImageSpaceEffectMotionBlur;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_1428715d0(ImageSpaceEffectMotionBlur* effect);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

class ImageSpaceEffectMotionBlur
{
public:
    // Releases the base-class state and, when the delete flag is set, the object's memory. Returns this.
    ImageSpaceEffectMotionBlur* FUN_142871930(uint32_t deleteFlags);
};

ImageSpaceEffectMotionBlur* ImageSpaceEffectMotionBlur::FUN_142871930(uint32_t deleteFlags)
{
    FUN_1428715d0(this);
    if (deleteFlags & 1)
    {
        ReleaseMemory(this);
    }
    return this;
}
}   // namespace f4m_142871930

// @f4 0x1428719a0
namespace f4m_1428719a0 {
struct Object
{
	void** pVtable;
	unsigned char u8;
	char pad09[0xa7];
	unsigned int ub0;
	unsigned char ub4;
};
extern void* DAT_143098ab8[];
void FUN_1428ce0b0(Object* apThis);

Object* FUN_1428719a0(Object* apThis)
{
	FUN_1428ce0b0(apThis);
	apThis->pVtable = DAT_143098ab8;
	apThis->u8 = 0;
	apThis->ub4 = 0;
	apThis->ub0 = 0;
	return apThis;
}
}   // namespace f4m_1428719a0

// @f4 0x1428719e0
namespace f4m_1428719e0 {
struct ImageSpaceEffectParam {
    virtual ~ImageSpaceEffectParam();
};

template <class T>
struct EffectPassArray {
    void* vtable;
    T** data;
    unsigned short capacity, extent, occupied, growBy;


    void setAt(unsigned short index, T* value) {
        if (index >= extent) {
            extent = index + 1;
            if (value) ++occupied;
        } else if (data[index]) {
            if (!value) --occupied;
        } else if (value) {
            ++occupied;
        }
        data[index] = value;
    }

};

struct ImageSpaceEffect;
struct ImageSpaceEffectScalableAmbientObscurance;
extern void FUN_1428ce190(ImageSpaceEffectScalableAmbientObscurance*);

struct ImageSpaceEffectScalableAmbientObscurance {
    virtual ~ImageSpaceEffectScalableAmbientObscurance();
    bool isActive;
    bool paramsChanged;
    EffectPassArray<ImageSpaceEffect> effectList;
    EffectPassArray<ImageSpaceEffectParam> effectParamList;
};


// src: RTTI. Each owned pass releases its parameter block before the base effect is destroyed.
ImageSpaceEffectScalableAmbientObscurance::~ImageSpaceEffectScalableAmbientObscurance() {
    if (effectParamList.data[0]) {
        delete effectParamList.data[0];
        effectParamList.setAt(0, 0);
    }
    if (effectParamList.data[1]) {
        delete effectParamList.data[1];
        effectParamList.setAt(1, 0);
    }
    if (effectParamList.data[2]) {
        delete effectParamList.data[2];
        effectParamList.setAt(2, 0);
    }
    if (effectParamList.data[3]) {
        delete effectParamList.data[3];
        effectParamList.setAt(3, 0);
    }
    if (effectParamList.data[4]) {
        delete effectParamList.data[4];
        effectParamList.setAt(4, 0);
    }
    if (effectParamList.data[5]) {
        delete effectParamList.data[5];
        effectParamList.setAt(5, 0);
    }
    if (effectParamList.data[7]) {
        delete effectParamList.data[7];
        effectParamList.setAt(7, 0);
    }
    if (effectParamList.data[8]) {
        delete effectParamList.data[8];
        effectParamList.setAt(8, 0);
    }
    if (effectParamList.data[9]) {
        delete effectParamList.data[9];
        effectParamList.setAt(9, 0);
    }
    FUN_1428ce190(this);
}
}   // namespace f4m_1428719e0

// @f4 0x142871c70
namespace f4m_142871c70 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int* state);
void* FUN_141b0efd0(MemoryManager*, size_t size, unsigned alignment, bool aligned);

struct ShaderPass;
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
        } else if (pass) {
            if (!entries[index]) ++occupied;
        } else if (entries[index]) {
            --occupied;
        }
        entries[index] = pass;
    }
};
struct RenderTarget;
struct RenderTargets {
    const void* dispatch;
    RenderTarget** entries;
    unsigned short capacity, size, occupied, growBy;
};
struct ImageEffect {
    char effectState[0x30];
    PassArray passes;
    RenderTargets targets;
};

ShaderPass* FUN_14282c200(void* storage);
void FUN_1401e0c80(ShaderPass*, unsigned textures, unsigned targets);

void FUN_1428ce7e0(ImageEffect*, unsigned passCount);
void FUN_142805d00(RenderTargets*, unsigned count);
void FUN_1428ce830(ImageEffect*, unsigned index, ImageEffectBase& shader, ShaderPass* pass, unsigned flags);


static inline ShaderPass* NewShaderPass() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, 0x90, 0, false);
    return storage ? FUN_14282c200(storage) : 0;
}


struct RenderTarget {
    bool active;
    void* texture;
    int colorTarget, depthTarget, cubeTarget;
    unsigned filter, addressMode;
    bool external;
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980,size,0,false);
    }
    RenderTarget() : active(false), texture(0), colorTarget(-1), depthTarget(-1), cubeTarget(-1),
                     filter(0), addressMode(0), external(false) {}
};
void FUN_1428cf2d0(ImageEffect*,unsigned,RenderTarget*,unsigned);
void FUN_1428cd920(RenderTarget*,int);
void FUN_1428cd940(RenderTarget*,int);
void FUN_1428cdac0(RenderTarget*,unsigned);
void FUN_1428cdab0(RenderTarget*,unsigned);
void FUN_1428cedd0(ImageEffect*,unsigned,unsigned,unsigned);
void FUN_1428cf010(ImageEffect*,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned);
extern float DAT_1438c9b40,DAT_1438c9b58,DAT_1438c9b70;
extern float DAT_146732938,DAT_146732934,DAT_14673293c;
// Configure the render targets and connect the image-processing passes.
void FUN_142871c70(ImageEffect* effect, ImageManager* manager) {
    DAT_146732938 = DAT_1438c9b40;
    DAT_146732934 = DAT_1438c9b58;
    DAT_14673293c = DAT_1438c9b70;
    FUN_1428ce7e0(effect,10);
    FUN_142805d00(&effect->targets,14);
    {
        FUN_1428cf2d0(effect,5,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[5];
        FUN_1428cd920(target,40);
        FUN_1428cdac0(target,0);
        FUN_1428cdab0(target,0);
    }
    {
        FUN_1428cf2d0(effect,6,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[6];
        FUN_1428cd920(target,41);
        FUN_1428cdac0(target,0);
        FUN_1428cdab0(target,0);
    }
    {
        FUN_1428cf2d0(effect,7,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[7];
        FUN_1428cd920(target,42);
        FUN_1428cdac0(target,0);
        FUN_1428cdab0(target,0);
    }
    {
        FUN_1428cf2d0(effect,8,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[8];
        FUN_1428cd920(target,43);
        FUN_1428cdac0(target,0);
        FUN_1428cdab0(target,0);
    }
    {
        FUN_1428cf2d0(effect,9,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[9];
        FUN_1428cd920(target,44);
        FUN_1428cdac0(target,0);
        FUN_1428cdab0(target,0);
    }
    {
        FUN_1428cf2d0(effect,10,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[10];
        FUN_1428cd920(target,45);
        FUN_1428cdac0(target,0);
        FUN_1428cdab0(target,0);
    }
    {
        FUN_1428cf2d0(effect,11,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[11];
        FUN_1428cd920(target,52);
        FUN_1428cdac0(target,0);
        FUN_1428cdab0(target,0);
    }
    {
        FUN_1428cf2d0(effect,12,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[12];
        FUN_1428cd920(target,53);
        FUN_1428cdac0(target,0);
        FUN_1428cdab0(target,0);
    }
    {
        FUN_1428cf2d0(effect,13,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[13];
        FUN_1428cd920(target,54);
        FUN_1428cdac0(target,0);
        FUN_1428cdab0(target,0);
    }
    {
        FUN_1428cf2d0(effect,2,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[2];
        FUN_1428cd940(target,1);
        FUN_1428cdac0(target,0);
    }
    {
        FUN_1428cf2d0(effect,3,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[3];
        FUN_1428cd920(target,27);
        FUN_1428cdac0(target,0);
    }
    {
        FUN_1428cf2d0(effect,4,new RenderTarget,0);
        RenderTarget* target = effect->targets.entries[4];
        FUN_1428cd920(target,32);
        FUN_1428cdac0(target,0);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[176]);
        shader->enabled = true;
        FUN_1401e0c80(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(0,pass);
        FUN_1428cedd0(effect,0,2,0);
        FUN_1428ce830(effect,0,*shader,pass,5);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[177]);
        shader->enabled = true;
        FUN_1401e0c80(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(1,pass);
        FUN_1428cedd0(effect,1,6,0);
        FUN_1428ce830(effect,1,*shader,pass,7);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[177]);
        shader->enabled = true;
        FUN_1401e0c80(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(2,pass);
        FUN_1428cedd0(effect,2,7,0);
        FUN_1428ce830(effect,2,*shader,pass,8);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[177]);
        shader->enabled = true;
        FUN_1401e0c80(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(3,pass);
        FUN_1428cedd0(effect,3,8,0);
        FUN_1428ce830(effect,3,*shader,pass,9);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[177]);
        shader->enabled = true;
        FUN_1401e0c80(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(4,pass);
        FUN_1428cedd0(effect,4,9,0);
        FUN_1428ce830(effect,4,*shader,pass,10);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[178]);
        shader->enabled = true;
        FUN_1401e0c80(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(5,pass);
        FUN_1428cf010(effect,5,5,3,12,4,2,0,0,0);
        FUN_1428ce830(effect,5,*shader,pass,11);
        shader->enabled = true;
        FUN_1401e0c80(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(6,pass);
        FUN_1428cf010(effect,6,5,3,11,4,2,0,0,0);
        FUN_1428ce830(effect,6,*shader,pass,12);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[179]);
        shader->enabled = true;
        FUN_1401e0c80(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(7,pass);
        FUN_1428cedd0(effect,7,11,0);
        FUN_1428ce830(effect,7,*shader,pass,13);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[179]);
        shader->enabled = true;
        FUN_1401e0c80(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(8,pass);
        FUN_1428cedd0(effect,8,12,0);
        FUN_1428ce830(effect,8,*shader,pass,13);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[180]);
        shader->enabled = true;
        FUN_1401e0c80(pass,shader->textureCount-1,shader->targetCount);
        effect->passes.SetAt(9,pass);
        FUN_1428cedd0(effect,9,13,0);
        FUN_1428ce830(effect,9,*shader,pass,0);
    }
}
}   // namespace f4m_142871c70
