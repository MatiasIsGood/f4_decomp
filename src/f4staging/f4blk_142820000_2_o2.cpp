// src/f4staging/f4blk_142820000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1428224b0
namespace f4m_1428224b0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class Ref_1428224b0
{
public:
    virtual void Dummy0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Ext_1428224b0
{
    char pad00[0x18];
    Ref_1428224b0* ref;         // 0x18
    int32_t value;              // 0x20
};

struct Obj_1428224b0
{
    char pad00[0x138];
    Ref_1428224b0* ref;         // 0x138
};

extern char DAT_146722d70;
Ext_1428224b0* FUN_141b97a10(Obj_1428224b0* obj, void* key);
void FUN_141b97a60(Obj_1428224b0* obj, void* key);

void FUN_1428224b0(Obj_1428224b0* obj, void* unused)
{
    if (!obj)
        return;
    Ext_1428224b0* ext = FUN_141b97a10(obj, &DAT_146722d70);
    if (!ext)
        return;
    Ref_1428224b0* incoming = ext->ref;
    Ref_1428224b0* old = obj->ref;
    if (old != incoming)
    {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        obj->ref = incoming;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->Destroy();
    }
    if (incoming && AtomicDecrement(&incoming->refCount) == 0)
        incoming->Destroy();
    ext->value = 0;
    ext->ref = 0;
    FUN_141b97a60(obj, &DAT_146722d70);
}
}   // namespace f4m_1428224b0

// @f4 0x142822640
namespace f4m_142822640 {
typedef __int64 (*Callback)(void);
typedef __int64 (*Callback2)(__int64);
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
void FUN_140196590(__int64, __int64);
__int64 FUN_141b0efd0(__int64, int, int, int);
void FUN_141b0f450(__int64, __int64);
void FUN_1427bc3e0(__int64, int, unsigned char);
__int64 FUN_1427caac0(__int64);
void FUN_142822640(__int64);

void FUN_142822640(__int64 obj)
{
    __int64 value2;
    __int64 value3;
    unsigned int index;
    __int64 value4;
    unsigned int value5;
    __int64 ptr = ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x40))();
    __int64 value = ptr;
    if (ptr != 0) {
        if (*(__int64*)((char*)ptr + 0x138) == 0) {
            if (*(int*)DAT_1438cce00 != 2) {
                FUN_141b0f450((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
            }
            value2 = FUN_141b0efd0((__int64)DAT_1438cc980, 136, 0, 0);
            if (value2 != 0) {
                value3 = FUN_1427caac0(value2);
            } else {
                value3 = 0;
            }
            FUN_1427bc3e0(value3, 48, 1);
            FUN_140196590(value, value3);
            return;
        }
    }
    __int64 ptr2 = ((Callback2)*(__int64*)((char*)*(__int64*)obj + 0x20))(obj);
    __int64 ptr3 = ptr2;
    if (ptr2 != 0) {
        if (*(int*)((char*)ptr2 + 0xbc) != 0) {
            index = 0;
            if ((unsigned short)index < *(unsigned short*)((char*)ptr2 + 0x132)) {
                do {
                    value4 = *(__int64*)((char*)*(__int64*)((char*)ptr3 + 0x128) + (__int64)index * 8);
                    if (value4 != 0) {
                        FUN_142822640(value4);
                    }
                    value5 = *(unsigned short*)((char*)ptr3 + 0x132);
                    ++index;
                } while (index < value5);
            }
        }
    }
}
}   // namespace f4m_142822640

// @f4 0x1428227c0
namespace f4m_1428227c0 {
class BSShaderMaterial
{
public:
	uint8_t unk00[0x30];
	uint32_t uiRefCount;  // 30
};

class BSShaderProperty
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void SetAlpha(float afAlpha);  // 190
	virtual float GetAlpha() const;        // 198

	void SetMaterial(BSShaderMaterial* apMaterial, bool abUnique);

	uint8_t unk08[0x50];
	BSShaderMaterial* pMaterial;  // 58
};

class BSGeometry
{
public:
	uint8_t unk00[0x138];
	BSShaderProperty* pShaderProperty;  // 138
};

// src: reasoned - geometry visitor that applies an alpha to each shader property (optionally only lowering it),
// re-setting the material as unique first when the count at material+0x30 is zero.
struct SetGeometryAlphaFunctor
{
	uint32_t FUN_1428227c0(BSGeometry* apGeometry);

	float fAlpha;          // 00
	bool bOnlyIfLower;     // 04
};

uint32_t SetGeometryAlphaFunctor::FUN_1428227c0(BSGeometry* apGeometry)
{
	BSShaderProperty* pProperty = apGeometry->pShaderProperty;
	if (pProperty && (!bOnlyIfLower || pProperty->GetAlpha() > fAlpha)) {
		if (pProperty->pMaterial->uiRefCount == 0)
			pProperty->SetMaterial(pProperty->pMaterial, true);
		pProperty->SetAlpha(fAlpha);
	}
	return 0;
}
}   // namespace f4m_1428227c0

// @f4 0x142822830
namespace f4m_142822830 {
struct AlphaPropertyData
{
    bool HasHighestFlag() const
    {
        const uint16_t highestFlag = flags >> 15;
        return (highestFlag & 1) != 0;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20;
    uint16_t flags;   // 0x28
};

struct GeometryProperties
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128;
    AlphaPropertyData* alphaProperty;   // 0x130
};

// Selects the geometry for BSShaderUtil::SetEditorAlphaTestRef: true when bit 15 of the alpha property's flags is set.
bool FUN_142822830(GeometryProperties* geometry)
{
    if (geometry->alphaProperty && geometry->alphaProperty->HasHighestFlag())
        return true;
    return false;
}
}   // namespace f4m_142822830

// @f4 0x142822860
namespace f4m_142822860 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142822860;
struct Object2_142822860;

struct Object_142822860
{
    uint8_t pad0[0x138];
    Object2_142822860* m138; // +0x138
};

struct Object2_142822860
{
    uint8_t pad0[0x30];
    int m30; // +0x30
};


bool FUN_142822860(Object_142822860* apArg1)
{
    if (apArg1->m138 != 0 && (unsigned __int64)(apArg1->m138->m30 & 0x4000000) > 0)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_142822860

// @f4 0x1428228b0
namespace f4m_1428228b0 {
struct Target_1428228b0 {
    char pad00[0x18];
    uint32_t flags;  // 18
};
struct Object_1428228b0 {
    char pad00[8];
    bool enabled;  // 08
};

// Copies the object's flag into bit 6 of the target's flags; answers 1.
uint32_t FUN_1428228b0(Object_1428228b0* object, Target_1428228b0* target)
{
    if (target) {
        if (object->enabled) {
            target->flags |= 0x40;
        } else {
            target->flags &= ~0x40u;
        }
    }
    return 1;
}
}   // namespace f4m_1428228b0

// @f4 0x1428228e0
namespace f4m_1428228e0 {
void* FUN_1428228e0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1428228e0

// @f4 0x1428228f0
namespace f4m_1428228f0 {
struct Interface
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060() = 0;
    virtual void unknown068() = 0;
    virtual void unknown070() = 0;
    virtual void unknown078() = 0;
    virtual void unknown080() = 0;
    virtual void unknown088() = 0;
    virtual void unknown090() = 0;
    virtual void unknown098() = 0;
    virtual void unknown0a0() = 0;
    virtual void unknown0a8() = 0;
    virtual void unknown0b0() = 0;
    virtual void unknown0b8() = 0;
    virtual void unknown0c0() = 0;
    virtual void unknown0c8() = 0;
    virtual void unknown0d0() = 0;
    virtual void unknown0d8() = 0;
    virtual void unknown0e0() = 0;
    virtual void unknown0e8() = 0;
    virtual void unknown0f0() = 0;
    virtual void unknown0f8() = 0;
    virtual void unknown100() = 0;
    virtual void unknown108() = 0;
    virtual void unknown110() = 0;
    virtual void unknown118() = 0;
    virtual void unknown120() = 0;
    virtual void unknown128() = 0;
    virtual void unknown130() = 0;
    virtual void unknown138() = 0;
    virtual void unknown140() = 0;
    virtual void unknown148() = 0;
    virtual void unknown150() = 0;
    virtual void unknown158() = 0;
    virtual void unknown160() = 0;
    virtual void unknown168() = 0;
    virtual void unknown170() = 0;
    virtual void unknown178() = 0;
    virtual void unknown180() = 0;
    virtual void unknown188() = 0;
    virtual void unknown190() = 0;
    virtual void unknown198() = 0;
    virtual void unknown1a0() = 0;
    virtual void unknown1a8(void* value) = 0;
};

struct Object
{
    uint8_t unknown000[0x138];
    Interface* target;
};

bool FUN_1428228f0(void* const& object, Object* source)
{
    Interface* target = source->target;
    if (target != NULL)
    {
        target->unknown1a8(object);
    }
    return true;
}
}   // namespace f4m_1428228f0

// @f4 0x142822930
namespace f4m_142822930 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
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
    virtual void unknown078();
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
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8(void* value);
};

struct Container
{
    uint8_t unknown000[0x138];
    Object* object;
};

struct Holder
{
    void* value;
};

int FUN_142822930(Holder* holder, Container* container)
{
    Object* object = container->object;
    if (object != NULL)
    {
        object->unknown1a8(holder->value);
    }
    return 0;
}
}   // namespace f4m_142822930

// @f4 0x142822960
namespace f4m_142822960 {
extern uint8_t DAT_146721908;
extern uint8_t DAT_146722d90;

// src: RTTI
struct BSShaderProperty
{
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();

    void SetFlag(uint32_t flag, bool enabled);
};

struct ShaderOwner_142822960
{
    uint8_t unk00[0x138];           
    BSShaderProperty* shader;       
};

int FUN_142822960(ShaderOwner_142822960* owner)
{
    if ((owner->shader != 0 && owner->shader->unk10() == &DAT_146721908) ||
        (owner->shader != 0 && owner->shader->unk10() == &DAT_146722d90))
    {
        BSShaderProperty* shader = owner->shader;
        if (shader != 0)
            shader->SetFlag(0x17, true);
    }
    return 0;
}
}   // namespace f4m_142822960

// @f4 0x1428229d0
namespace f4m_1428229d0 {
struct ShaderPropertyData
{
    uint64_t unk00, unk08, unk10, unk18, unk20;
    uint32_t unk28;
    int lastRenderPassState;   // 0x2c
};

struct GeometryProperties
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    ShaderPropertyData* shaderProperty;   // 0x138
};

enum VisitControl
{
    kVisit_Continue = 0
};

// Visitor of the geometry below an object: resets the render pass state kept in the shader property.
VisitControl FUN_1428229d0(GeometryProperties* geometry)
{
    if (geometry->shaderProperty)
        geometry->shaderProperty->lastRenderPassState = INT32_MAX;
    return kVisit_Continue;
}
}   // namespace f4m_1428229d0

// @f4 0x1428229f0
namespace f4m_1428229f0 {
struct Object_1428229f0 {
    char pad00[0x138];
    void* target;  // 138
};
void FUN_1427bc4c0(void* target);

// Runs FUN_1427bc4c0 on the target at +0x138 when there is one; answers 0.
uint32_t FUN_1428229f0(Object_1428229f0* object)
{
    void* target = object->target;
    if (target) {
        FUN_1427bc4c0(target);
    }
    return 0;
}
}   // namespace f4m_1428229f0

// @f4 0x142822a20
namespace f4m_142822a20 {
class Target_142822a20 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual int32_t GetKind();  // slot 54
};
struct Object_142822a20 {
    char pad00[0x138];
    Target_142822a20* target;  // 138
};

// True when the object exists and its target's kind (slot 54) is 8.
bool FUN_142822a20(Object_142822a20* object)
{
    if (!object) {
        return false;
    }
    return object->target->GetKind() == 8;
}
}   // namespace f4m_142822a20

// @f4 0x142822a60
namespace f4m_142822a60 {
namespace BSGraphics {
class Texture;
enum Format { FORMAT_UNKNOWN = 0 };

class Renderer {
public:
  void GetTextureDimensions(Texture *apTexture, unsigned int &arWidth,
                            unsigned int &arHeight);
  Format GetTextureFormat(Texture *apTexture);
};
}

extern BSGraphics::Renderer DAT_1461e0900;

class NiTexture {
public:
  char pad00[0x38];
  BSGraphics::Texture *pRendererTexture;
};

class BSShaderMaterial {
public:
  virtual ~BSShaderMaterial();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual int GetType() const;
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void *GetDetailTexture() const;
  char pad08[0x48 - 0x08];
  NiTexture *spDiffuseTexture;
  NiTexture *spNormalTexture;
  NiTexture *spRimSoftLightingTexture;
  NiTexture *spSmoothSpecTexture;
  char pad68[0xc0 - 0x68];
  NiTexture *spEnvironmentTexture;
};

class BSShaderProperty {
public:
  char pad00[0x30];
  unsigned __int64 uiFlags;
  char pad38[0x58 - 0x38];
  BSShaderMaterial *pMaterial;
  bool GetFlag(unsigned __int64 auiFlag) const {
    return (uiFlags & auiFlag) > 0;
  }
};

class BSGeometry {
public:
  char pad00[0x138];
  BSShaderProperty *spShaderProperty;
  unsigned __int64 GetVertexDesc() const;
};

class BSTriShape : public BSGeometry {};

namespace BSGraphics {
struct CanMergeStruct {
  unsigned int uiWidth[5];
  unsigned int uiHeight[5];
  Format eFormat[5];
  bool b3c;
  bool b3d;
  bool b3e;
  bool b3f;
  bool b40;
  bool b41;
  unsigned __int64 uiVertexDesc;
};

void FillCanMergeStruct(CanMergeStruct &arData, const BSTriShape &arGeom);
}

// src: PC_PDB_2019 0x142822a60
void BSGraphics::FillCanMergeStruct(CanMergeStruct &arData,
                                    const BSTriShape &arGeom) {
  BSShaderProperty *pShaderProp = arGeom.spShaderProperty;
  BSShaderMaterial *pMaterial = pShaderProp->pMaterial;
  NiTexture *pnitex[5] = {pMaterial->spDiffuseTexture,
                          pMaterial->spNormalTexture,
                          pMaterial->spSmoothSpecTexture, (NiTexture *)0};
  if (pMaterial->GetType() == 2)
    pnitex[3] = pMaterial->spEnvironmentTexture;
  for (unsigned int i = 0; i < 5; ++i) {
    if (pnitex[i]) {
      Texture *pTexture = pnitex[i]->pRendererTexture;
      DAT_1461e0900.GetTextureDimensions(pTexture, arData.uiWidth[i],
                                         arData.uiHeight[i]);
      arData.eFormat[i] = DAT_1461e0900.GetTextureFormat(pTexture);
    } else {
      arData.eFormat[i] = FORMAT_UNKNOWN;
      arData.uiHeight[i] = 0;
      arData.uiWidth[i] = 0;
    }
  }
  arData.b3c = pShaderProp->GetFlag(0x4000000);
  arData.b3d = pShaderProp->GetFlag(0x1000000000);
  arData.b3e = pShaderProp->GetFlag(0x4000000000) && pnitex[3];
  arData.b40 = pShaderProp->GetFlag(0x2000000000);
  arData.b41 = pShaderProp->GetFlag(0x10);
  arData.uiVertexDesc = arGeom.GetVertexDesc() & 0xf7fdfffff0ffff00;
  arData.b3f = pMaterial->GetDetailTexture() != 0;
}
}   // namespace f4m_142822a60

// @f4 0x142822bf0
namespace f4m_142822bf0 {
// Zeroes a 0x1000-byte block and the trailing qword after it.
void* FUN_142822bf0(void* self)
{
    memset(reinterpret_cast<char*>(self) + 0x1000, 0, 8);
    memset(self, 0, 0x1000);
    return self;
}
}   // namespace f4m_142822bf0

// @f4 0x142822ca0
namespace f4m_142822ca0 {
struct Buffer_142822ca0 {
    char data[0x1000];
    uint32_t used;  // 1000
};
struct Context_142822ca0 {
    void** target;  // 00
    uint8_t* flag;  // 08
};
void FUN_142820e60(void* target, Buffer_142822ca0* buffer, uint32_t used, uint8_t flag);

// Flushes the buffer to the target when it holds anything; answers 1.
uint32_t FUN_142822ca0(Context_142822ca0* context, Buffer_142822ca0* buffer)
{
    uint32_t used = buffer->used;
    if (used) {
        FUN_142820e60(*context->target, buffer, used, *context->flag);
    }
    return 1;
}
}   // namespace f4m_142822ca0

// @f4 0x142822d00
namespace f4m_142822d00 {
namespace BSGraphics
{
    class Texture;
    enum Format : int;

    class Renderer
    {
    public:
        void GetTextureDimensions(Texture* texture, unsigned int& width,
                                  unsigned int& height, unsigned int& arraySize);
        Format GetTextureFormat(Texture* texture);
        static bool IsFormatSRGB(unsigned int format);
    };
}

extern "C" BSGraphics::Renderer DAT_1461e0900;

namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;

        FileID() : uiFile(0), uiExt(0) {}
    };

    struct ID : public FileID
    {
        unsigned int uiDir;

        ID() : uiDir(0) {}
    };
}

namespace BSTextureArray
{
    namespace StaticTexture
    {
        struct LoadDesc
        {
            BSResource::ID ID;
            unsigned int uiIndex;
            unsigned int uiPriority;
            bool bSuccess;

            static void* operator new[](size_t size)
            {
                return MemoryManager::Instance().Allocate(size, 0, false);
            }
        };
    }
}

template <class T>
struct BSStaticArray
{
    T* pData;
    unsigned int uiSize;
};

namespace BSCombinedTriShape
{
    struct TextureArrayDescription
    {
        BSStaticArray<unsigned int> TexIndicesA;
        BSTextureArray::StaticTexture::LoadDesc* pLoadDescs;
        unsigned int uiDescCount;
        unsigned int uiMipCount;
        bool bIsSrgb;
    };
}

struct lambda_b27fa9bdf2ab79b38a35d3cda3a059c4
{
    BSCombinedTriShape::TextureArrayDescription* Descs;
    BSGraphics::Texture** textures;
    unsigned int uiDescCount;
    void operator()(unsigned int aeTexType) const;
};

// src: PC_PDB_2019 0x142822d00
void lambda_b27fa9bdf2ab79b38a35d3cda3a059c4::operator()(unsigned int aeTexType) const
{
    BSCombinedTriShape::TextureArrayDescription& desc = Descs[aeTexType];
    unsigned int uiarrayWidth = 0;
    unsigned int uiarrayHeight = 0;
    DAT_1461e0900.GetTextureDimensions(textures[aeTexType],
                                       uiarrayWidth, uiarrayHeight, desc.uiMipCount);
    desc.bIsSrgb = BSGraphics::Renderer::IsFormatSRGB(
        DAT_1461e0900.GetTextureFormat(textures[aeTexType]));
    desc.pLoadDescs = new BSTextureArray::StaticTexture::LoadDesc[uiDescCount];
    for (unsigned int i = 0; i < uiDescCount; ++i) {
        BSTextureArray::StaticTexture::LoadDesc& loadDesc = desc.pLoadDescs[i];
        loadDesc.uiIndex = 0;
        loadDesc.uiPriority = 0;
        loadDesc.bSuccess = false;
    }
}
}   // namespace f4m_142822d00

// @f4 0x142822e70
namespace f4m_142822e70 {
// Twelve-byte key: a 64-bit id kept as two 32-bit halves, plus a tag.
struct SplitKey {
    unsigned int low;
    unsigned int high;
    unsigned int tag;

    unsigned __int64 Id() const { return ((unsigned __int64)high << 32) | low; }
    void SetId(unsigned __int64 id)
    {
        low = (unsigned int)id;
        high = (unsigned int)(id >> 32);
    }
    bool operator==(const SplitKey& other) const
    {
        bool sameId = Id() == other.Id();
        bool sameTag = tag == other.tag;
        return sameId & sameTag;
    }
};

struct KeyEntry {
    SplitKey key;
    unsigned int index;
    unsigned int uses;
    unsigned int pad14;
};

struct KeyGroup {
    unsigned int* slots;
    void* pad08;
    KeyEntry* entries;
    unsigned int count;
    char pad1c[0xc];
};

void FUN_1427bcf70(void* context, unsigned int id, SplitKey* key);

struct KeyCollector {
    void* context;
    KeyGroup* groups;
    unsigned int* ids;
    void* pad18;
    unsigned int slot;

    void FUN_142822e70(unsigned int group);
};

// Reads the key for one group and stores its entry index in the group's current slot, adding a new entry when absent.
void KeyCollector::FUN_142822e70(unsigned int group)
{
    KeyGroup* target = &groups[group];
    SplitKey key;
    key.SetId(0);
    key.tag = 0;
    FUN_1427bcf70(context, ids[group], &key);
    unsigned int index = 0;
    for (; index < target->count; ++index) {
        if (key == target->entries[index].key) {
            break;
        }
    }
    target->slots[slot] = index;
    if (index == target->count) {
        KeyEntry* entry = &target->entries[index];
        entry->key.tag = key.tag;
        entry->key.SetId(key.Id());
        entry->index = index;
        entry->uses = 0;
        ++target->count;
    }
}
}   // namespace f4m_142822e70

// @f4 0x142822fe0
namespace f4m_142822fe0 {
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
bool FUN_142822fe0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_142822fe0
