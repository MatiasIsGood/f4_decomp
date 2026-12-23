// src/f4staging/f4blk_142890000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

// @f4 0x142890030
namespace f4m_142890030 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_142890030(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_142890030(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 8);
}
}   // namespace f4m_142890030

// @f4 0x142890070
namespace f4m_142890070 {
class ImageSpaceEffectWaterDisplacement;

bool FUN_142890070(const ImageSpaceEffectWaterDisplacement*)
{
    return true;
}
}   // namespace f4m_142890070

// @f4 0x142890080
namespace f4m_142890080 {
class ImageSpaceEffectWaterDisplacement {
public:
    virtual void Shutdown();
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectWaterDisplacement::Shutdown()
{
}
}   // namespace f4m_142890080

// @f4 0x142890090
namespace f4m_142890090 {
struct Object
{
	void** pVtable;
	char pad08[0xa8];
	unsigned __int64 ub0;
	unsigned __int64 ub8;
};
extern void* DAT_143099f68[];
void FUN_1428ce0b0(Object* apThis);

Object* FUN_142890090(Object* apThis)
{
	FUN_1428ce0b0(apThis);
	apThis->pVtable = DAT_143099f68;
	apThis->ub0 = 0;
	apThis->ub8 = 0;
	return apThis;
}
}   // namespace f4m_142890090

// @f4 0x1428900d0
namespace f4m_1428900d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    Object2* m30; // +0x30
    uint8_t pad38[0x2];
    unsigned short m3a; // +0x3a
    unsigned short m3c; // +0x3c
    uint8_t pad3e[0x72];
    Object6* mb0; // +0xb0
    Object5* mb8; // +0xb8
};

struct Object2
{
    Object3* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object3
{
    virtual void* vf0(int);
};

struct Object4
{
    virtual void* vf0(int);
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char DAT_143099f68[];
void FUN_1428ce190(void*);

void FUN_1428900d0(Object* apArg1)
{
    apArg1->m0 = DAT_143099f68;
    if (apArg1->m30->m0 != 0)
    {
        apArg1->m30->m0->vf0(1);
        if (0 >= apArg1->m3a)
        {
            apArg1->m3a = 1;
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
    if (apArg1->m30->m0 != 0)
    {
        if (apArg1->m30->m8 != 0)
        {
            apArg1->m30->m8->vf0(1);
        }
        if (1 >= apArg1->m3a)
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
    if (apArg1->mb8 != 0)
    {
        Object5* value7 = apArg1->mb8;
        long count0 = _InterlockedDecrement((long*)&apArg1->mb8->m8);
        if (count0 == 0)
        {
            value7->vf1();
        }
    }
    if (apArg1->mb0 != 0)
    {
        Object6* value9 = apArg1->mb0;
        if (_InterlockedDecrement((long*)&apArg1->mb0->m8) == 0)
        {
            value9->vf1();
        }
    }
    FUN_1428ce190(apArg1);
}
}   // namespace f4m_1428900d0

// @f4 0x1428901d0
namespace f4m_1428901d0 {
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
void FUN_1428cf0e0(ImageEffect*, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
void FUN_1428cef40(ImageEffect*, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
void FUN_1428cee80(ImageEffect*, unsigned, unsigned, unsigned, unsigned, unsigned);
void FUN_1428901d0(ImageEffect* effect, ImageManager* manager) {
    FUN_1428ce7e0(effect, 2);
    FUN_142805d00(&effect->targets, 6);
    {
        FUN_1428cf2d0(effect, 2, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[2];
        FUN_1428cd920(target, 15);
        FUN_1428cdac0(target, 0);
    }
    {
        FUN_1428cf2d0(effect, 3, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[3];
        FUN_1428cd920(target, 27);
        FUN_1428cdac0(target, 0);
    }
    {
        FUN_1428cf2d0(effect, 4, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[4];
        FUN_1428cd920(target, 37);
        FUN_1428cdac0(target, 0);
    }
    {
        FUN_1428cf2d0(effect, 5, new RenderTarget, 0);
        RenderTarget* target = effect->targets.entries[5];
        FUN_1428cd920(target, 52);
        FUN_1428cdac0(target, 0);
        FUN_1428cdab0(target, 1);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[163]);
        shader->enabled = true;
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(0, pass);
        FUN_1428cf010(effect, 0, 1, 2, 3, 4, 0, 0, 0, 0);
        FUN_1428ce830(effect, 0, *shader, pass, 5);
    }
    {
        ShaderPass* pass = NewShaderPass();
        ImageShader* shader = static_cast<ImageShader*>(manager->effects[164]);
        shader->enabled = true;
        FUN_1401e0c80(pass, shader->textureCount - 1, shader->targetCount);
        effect->passes.SetAt(1, pass);
        FUN_1428cf0e0(effect, 1, 1, 2, 3, 4, 5, 0, 0, 0, 0, 0);
        FUN_1428ce830(effect, 1, *shader, pass, 0);
    }
}
}   // namespace f4m_1428901d0

// @f4 0x1428906b0
namespace f4m_1428906b0 {
struct Color {
  float r, g, b;
  Color(float r, float g, float b) : r(r), g(g), b(b) {}
};
struct Target {
  unsigned width, height;
  char properties[24];
};
struct Texture;
struct Shader;
struct ImageSpaceEffectModMenu {
  char setup[48];
  Shader **shaders;
  char parameters[16];
  Texture **textures;
};

extern int DAT_1438cb3e8;
extern const Target DAT_14384fd30[];
extern const float DAT_143850cb8, DAT_143850cbc;
extern bool DAT_146732e05, DAT_146732e04, DAT_146732e06, DAT_1438ca2a0,
    DAT_1438ca2a1;
extern float DAT_146732e00;
extern void FUN_1428cdab0(Texture *, unsigned);
extern int FUN_1428cda60(Texture *);
extern void FUN_14282c460(Shader *, unsigned, float, float, float, float);

extern float DAT_1438ca358, DAT_1438ca370, DAT_1438ca388;
extern float DAT_1438ca2c8, DAT_1438ca2e0, DAT_1438ca2f8;
extern float DAT_1438ca3a0, DAT_1438ca3b8, DAT_1438ca3d0;
extern float DAT_1438ca310, DAT_1438ca328, DAT_1438ca340;

bool FUN_1428906b0(ImageSpaceEffectModMenu *effect) {
  DAT_1438cb3e8 = 2;
  FUN_1428cdab0(effect->textures[1], 1);
  Shader *first = effect->shaders[0];
  int target = FUN_1428cda60(effect->textures[0]);
  bool alternate = DAT_146732e05;
  float dx =
      1.0f / static_cast<unsigned>(DAT_14384fd30[target].width * DAT_143850cb8);
  float dy = 1.0f / static_cast<unsigned>(DAT_14384fd30[target].height *
                                          DAT_143850cbc);
  const Color &foreground =
      alternate ? Color(powf(DAT_1438ca358, 2.2f), powf(DAT_1438ca370, 2.2f),
                        powf(DAT_1438ca388, 2.2f))
                : Color(powf(DAT_1438ca2c8, 2.2f), powf(DAT_1438ca2e0, 2.2f),
                        powf(DAT_1438ca2f8, 2.2f));
  const Color &background =
      alternate ? Color(powf(DAT_1438ca3a0, 2.2f), powf(DAT_1438ca3b8, 2.2f),
                        powf(DAT_1438ca3d0, 2.2f))
                : Color(powf(DAT_1438ca310, 2.2f), powf(DAT_1438ca328, 2.2f),
                        powf(DAT_1438ca340, 2.2f));
  FUN_14282c460(first, 0, foreground.r, foreground.g, foreground.b, 1.0f);
  FUN_14282c460(first, 1, background.r, background.g, background.b, 1.0f);
  FUN_14282c460(first, 2, DAT_146732e00, DAT_146732e04 ? 1.0f : 0.0f,
                DAT_1438ca2a0 ? 0.0f : 1.0f, 0.0f);
  FUN_14282c460(first, 3, dx, dy, 0.0f, 0.0f);
  Shader *second = effect->shaders[1];
  FUN_14282c460(second, 0, foreground.r, foreground.g, foreground.b, 1.0f);
  FUN_14282c460(second, 1, background.r, background.g, background.b, 1.0f);
  FUN_14282c460(second, 2, DAT_146732e00, DAT_146732e04 ? 1.0f : 0.0f,
                DAT_1438ca2a1 ? 0.0f : 1.0f, DAT_146732e06 ? 1.0f : 0.0f);
  FUN_14282c460(second, 3, dx, dy, 0.0f, 0.0f);
  return true;
}
}   // namespace f4m_1428906b0

// @f4 0x142890a80
namespace f4m_142890a80 {
class ImageSpaceEffectModMenu {
public:
    virtual void ReturnTextures();
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectModMenu::ReturnTextures()
{
}
}   // namespace f4m_142890a80

// @f4 0x142890a90
namespace f4m_142890a90 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_142890a90(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_142890a90

// @f4 0x142890aa0
namespace f4m_142890aa0 {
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
bool FUN_142890aa0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_142890aa0

// @f4 0x142890b30
namespace f4m_142890b30 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_142890b30(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142890b30

// @f4 0x142890b50
namespace f4m_142890b50 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_142890b50(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142890b50

// @f4 0x142890b80
namespace f4m_142890b80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428900d0(void*, int);

void* FUN_142890b80(void* apArg1, int apArg2)
{
    FUN_1428900d0(apArg1, apArg2);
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
}   // namespace f4m_142890b80

// @f4 0x142890be0
namespace f4m_142890be0 {
class BSShaderMaterial;

class BSImagespaceShaderVatsTargetDebug {
public:
    virtual void SetupMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderVatsTargetDebug::SetupMaterial(const BSShaderMaterial* material)
{
}
}   // namespace f4m_142890be0

// @f4 0x142890bf0
namespace f4m_142890bf0 {
class BSShaderMaterial;

class BSImagespaceShaderVatsTargetDebug {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderVatsTargetDebug::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace f4m_142890bf0

// @f4 0x142890c00
namespace f4m_142890c00 {
class BSShaderMaterial;

class BSImagespaceShaderVatsTargetDebug {
public:
    virtual void SetupMaterialSecondary(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderVatsTargetDebug::SetupMaterialSecondary(const BSShaderMaterial* material)
{
}
}   // namespace f4m_142890c00

// @f4 0x142890c10
namespace f4m_142890c10 {
// src: PC_PDB_2019 0x142890c10
// BSShader::BSShader(const char*) (BSShader/BSShader.cpp): empty technique -> shader maps, and the shader registers
// itself for reloading under its FXP file name.

extern volatile long DAT_145c08e70;   // NiRefObject live object count

// Scatter-table sentinels (0xdeadbeef), one per map instantiation
extern const unsigned int DAT_1438ca410;
extern const unsigned int DAT_1438ca414;
extern const unsigned int DAT_1438ca418;
extern const unsigned int DAT_1438ca41c;
extern const unsigned int DAT_1438ca420;

// src: RTTI (NiRefObject)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;   // 08
};

// src: RTTI (BSReloadShaderI)
class BSReloadShaderI
{
public:
    virtual void ReloadShaders(void* apStream) = 0;
};

namespace BSGraphics
{
    struct VertexShader;
    struct HullShader;
    struct DomainShader;
    struct PixelShader;
    struct ComputeShader;
}

namespace BSShaderTechniqueIDMap
{
    // src: PC_PDB_2019 (BSShaderTechniqueIDMap::MapType<T>, a BSTHashMap<unsigned int, T>; reduced)
    template <class T>
    struct MapType
    {
        explicit MapType(const unsigned int* apSentinel) :
            uiCapacity(0),
            uiFree(0),
            uiGood(0),
            pSentinel(apSentinel),
            pEntries(0)
        {
        }

        unsigned __int64 uiPad00;       // 00
        unsigned int uiPad08;           // 08
        unsigned int uiCapacity;        // 0C
        unsigned int uiFree;            // 10
        unsigned int uiGood;            // 14
        const unsigned int* pSentinel;  // 18
        void* pAllocatorPad;            // 20
        void* pEntries;                 // 28
    };
}

// src: PC_PDB_2019 (BSShaderManager, reduced)
class BSShaderManager
{
public:
    static void RegisterShaderLoader(const char* apName, BSReloadShaderI* apLoader) throw();
};

// src: PC_PDB_2019 (BSShader, reduced)
class BSShader : public NiRefObject, public BSReloadShaderI
{
public:
    BSShader(const char* apFXPFilename);
    virtual ~BSShader();
    virtual void ReloadShaders(void* apStream);

    int iShaderType;                                                                  // 18
    BSShaderTechniqueIDMap::MapType<BSGraphics::VertexShader*> VertexShaderMap;       // 20
    BSShaderTechniqueIDMap::MapType<BSGraphics::HullShader*> HullShaderMap;           // 50
    BSShaderTechniqueIDMap::MapType<BSGraphics::DomainShader*> DomainShaderMap;       // 80
    BSShaderTechniqueIDMap::MapType<BSGraphics::PixelShader*> PixelShaderMap;         // B0
    BSShaderTechniqueIDMap::MapType<BSGraphics::ComputeShader*> ComputeShaderMap;     // E0
    const char* pFXPFilename;                                                         // 110
};

BSShader::BSShader(const char* apFXPFilename) :
    VertexShaderMap(&DAT_1438ca410),
    HullShaderMap(&DAT_1438ca414),
    DomainShaderMap(&DAT_1438ca418),
    PixelShaderMap(&DAT_1438ca41c),
    ComputeShaderMap(&DAT_1438ca420),
    pFXPFilename(apFXPFilename)
{
    if (apFXPFilename)
    {
        BSShaderManager::RegisterShaderLoader(apFXPFilename, this);
    }
}
}   // namespace f4m_142890c10

// @f4 0x142890d10
namespace f4m_142890d10 {
uint64_t FUN_142891bf0(uint64_t);
uint64_t FUN_1428939d0(uint64_t);
uint64_t FUN_142893c00(uint64_t);
uint64_t FUN_142893a80(uint64_t);
uint64_t FUN_142893b40(uint64_t);
uint64_t FUN_142893cb0(uint64_t);
uint64_t FUN_1427d6ee0(uint64_t);

extern unsigned char DAT_14309a1c8[];
extern unsigned char DAT_14309a238[];
extern unsigned char DAT_142c4cc38[];
extern volatile long DAT_145c08e70;

uint64_t FUN_142890d10(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14309a1c8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_14309a238);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x110);
    if (value3 == 0) {
        const uint64_t callResult1 = FUN_142891bf0(arg1);
        const uint64_t callResult2 = FUN_1428939d0(arg1 + 0xe8);
        const uint64_t callResult3 = FUN_142893c00(arg1 + 0xb8);
        const uint64_t callResult4 = FUN_142893a80(arg1 + 0x88);
        const uint64_t callResult5 = FUN_142893b40(arg1 + 0x58);
        const uint64_t callResult6 = FUN_142893cb0(arg1 + 0x28);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
        _InterlockedDecrement(&DAT_145c08e70);
        return reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    }
    const uint64_t callResult1 = FUN_1427d6ee0(value3);
    const uint64_t callResult2 = FUN_142891bf0(arg1);
    const uint64_t callResult3 = FUN_1428939d0(arg1 + 0xe8);
    const uint64_t callResult4 = FUN_142893c00(arg1 + 0xb8);
    const uint64_t callResult5 = FUN_142893a80(arg1 + 0x88);
    const uint64_t callResult6 = FUN_142893b40(arg1 + 0x58);
    FUN_142893cb0(arg1 + 0x28);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    _InterlockedDecrement(&DAT_145c08e70);
    return reinterpret_cast<uintptr_t>(DAT_142c4cc38);
}
}   // namespace f4m_142890d10

// @f4 0x142890da0
namespace f4m_142890da0 {
class BSImagespaceShaderVatsTargetDebug {
public:
    virtual void RecreateRendererData();
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderVatsTargetDebug::RecreateRendererData()
{
}
}   // namespace f4m_142890da0

// @f4 0x142890db0
namespace f4m_142890db0 {
class NiAlphaProperty {
public:
    enum AlphaFunction { One, Zero, SrcColor, InvSrcColor, DestColor, InvDestColor,
        SrcAlpha, InvSrcAlpha, DestAlpha, InvDestAlpha };
    unsigned char unk000[0x28];
    unsigned short m_uFlags;
    bool Blends() const { return (m_uFlags & 1) != 0; }
    unsigned short Source() const { return (m_uFlags >> 1) & 15; }
    unsigned short Destination() const { return (m_uFlags >> 5) & 15; }
};
class BSShaderProperty {
public:
    unsigned char unk000[0x28];
    float fAlpha;
};
namespace BSGraphics {
    enum AlphaBlendMode { BlendDisabled, BlendStandard, BlendAdditive, BlendMultiply, BlendPremultiplied };
}
class BSShader {
public:
    BSGraphics::AlphaBlendMode GetAlphaBlendMode(const NiAlphaProperty* apAlpha, BSShaderProperty* apShaderProperty);
};

// src: PC_PDB_2019 0x142890db0
BSGraphics::AlphaBlendMode BSShader::GetAlphaBlendMode(const NiAlphaProperty* apAlpha, BSShaderProperty* apShaderProperty)
{
    using namespace BSGraphics;
    typedef NiAlphaProperty A;
    AlphaBlendMode mode = BlendDisabled;
    bool blending = false;
    bool hasFactors = false;
    if (apAlpha && apAlpha->Blends()) {
        blending = true;
        hasFactors = true;
    }
    if (apShaderProperty->fAlpha < 1.0f || blending) {
        if (hasFactors) {
            if (apAlpha->Source() == A::SrcAlpha && apAlpha->Destination() == A::InvSrcAlpha)
                mode = BlendStandard;
            else if ((apAlpha->Source() == A::SrcAlpha && apAlpha->Destination() == A::One) || (apAlpha->Source() == A::One && apAlpha->Destination() == A::One))
                mode = BlendAdditive;
            else if ((apAlpha->Source() == A::Zero && apAlpha->Destination() == A::SrcColor) || (apAlpha->Source() == A::DestColor && apAlpha->Destination() == A::Zero))
                mode = BlendMultiply;
            else if (apAlpha->Source() == A::SrcAlpha && apAlpha->Destination() == A::InvDestAlpha)
                mode = BlendAdditive;
            else if (apAlpha->Source() == A::One && apAlpha->Destination() == A::InvSrcAlpha)
                mode = BlendPremultiplied;
        } else {
            mode = BlendStandard;
        }
    }
    return mode;
}

}   // namespace f4m_142890db0

// @f4 0x142890eb0
namespace f4m_142890eb0 {
class NiAlphaProperty;
class BSShaderProperty;

namespace BSGraphics {
    enum AlphaBlendMode : int;
    struct RendererShadowState {
        unsigned int uiDirty;
        unsigned char unk004[0xc4];
        AlphaBlendMode eAlphaBlendMode;
    };
    class Context {
    public:
        unsigned char unk000[0x1b70];
        RendererShadowState shadowState;
    };
}

extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;
extern BSGraphics::Context* DAT_1461ddc68;

class BSShader {
public:
    BSGraphics::AlphaBlendMode GetAlphaBlendMode(const NiAlphaProperty*, BSShaderProperty*);
    void SetupGeometryAlphaBlending(const NiAlphaProperty* apAlpha, BSShaderProperty* apShaderProperty);
};

// src: PC_PDB_2019 0x142890eb0
void BSShader::SetupGeometryAlphaBlending(const NiAlphaProperty* apAlpha, BSShaderProperty* apShaderProperty)
{
    const BSGraphics::AlphaBlendMode mode = GetAlphaBlendMode(apAlpha, apShaderProperty);
    BSGraphics::RendererShadowState& state = DAT_146a8cb20 ? DAT_146a8cb20->shadowState : DAT_1461ddc68->shadowState;
    if (state.eAlphaBlendMode != mode) {
        state.uiDirty |= 0x10;
        state.eAlphaBlendMode = mode;
    }
}
}   // namespace f4m_142890eb0

// @f4 0x142890f10
namespace f4m_142890f10 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_142890f10
{
    explicit ScopedMemoryContext_142890f10(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_142890f10() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Buffers_142890f10
{
    char pad00[0x38];
    uint32_t count;             // 0x38
    char pad3c[0xa0 - 0x3c];
    void* first;                // 0xa0
    void* second;               // 0xa8
};

struct Owner_142890f10
{
    char pad00[0x140];
    Buffers_142890f10* buffers; // 0x140
};

void FUN_141d23a20(Owner_142890f10* owner) throw();

void FUN_142890f10(void* unused, Owner_142890f10* owner, void* dstFirst, void* dstSecond, uint32_t size)
{
    ScopedMemoryContext_142890f10 memoryContext(0x18);
    Buffers_142890f10* b = owner->buffers;
    if (b && b->count != 0)
    {
        FUN_141d23a20(owner);
        void* second = b->second;
        if (dstFirst)
        {
            memcpy_s(dstFirst, size, b->first, size);
            memcpy_s(dstSecond, size, second, size);
        }
    }
}
}   // namespace f4m_142890f10
