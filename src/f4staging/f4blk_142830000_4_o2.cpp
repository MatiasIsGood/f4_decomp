// src/f4staging/f4blk_142830000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <math.h>

// @f4 0x142834060
namespace f4m_142834060 {
class ImageSpaceEffectVatsTarget {
public:
    virtual void ReturnTextures();
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectVatsTarget::ReturnTextures()
{
}
}   // namespace f4m_142834060

// @f4 0x142834070
namespace f4m_142834070 {
extern "C" float powf(float, float);

class NiColor {
public:
    float r, g, b;
};

class ImageSpaceEffectVatsTarget {
public:
    static void SetVatsEffectColor(const NiColor& arColor);
};

extern NiColor DAT_1438c8338;

// src: PC_PDB_2019 0x142834070
void ImageSpaceEffectVatsTarget::SetVatsEffectColor(const NiColor& arColor) {
    const NiColor linear = { powf(arColor.r, 2.2f), powf(arColor.g, 2.2f), powf(arColor.b, 2.2f) };
    DAT_1438c8338 = linear;
}
}   // namespace f4m_142834070

// @f4 0x1428340f0
namespace f4m_1428340f0 {
extern "C" float FUN_142936d92(float x, float y);
extern "C" float DAT_1467230d8;
extern "C" float DAT_1467230dc;
extern "C" float DAT_1467230e0;
extern "C" uint8_t DAT_1467230d4;

extern "C" void FUN_1428340f0(float a, float b, float c)
{
    float p0 = FUN_142936d92(a, 2.2f);
    float p1 = FUN_142936d92(b, 2.2f);
    float p2 = FUN_142936d92(c, 2.2f);
    DAT_1467230d8 = p0;
    DAT_1467230dc = p1;
    DAT_1467230d4 = 1;
    DAT_1467230e0 = p2;
}
}   // namespace f4m_1428340f0

// @f4 0x142834180
namespace f4m_142834180 {
extern uint8_t DAT_1467230d4;

void FUN_142834180()
{
    DAT_1467230d4 = 0;
}
}   // namespace f4m_142834180

// @f4 0x142834190
namespace f4m_142834190 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_142834190(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_142834190

// @f4 0x1428341a0
namespace f4m_1428341a0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1428341a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428341a0

// @f4 0x142834230
namespace f4m_142834230 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_142834230(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142834230

// @f4 0x142834250
namespace f4m_142834250 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_142834250(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142834250

// @f4 0x142834280
namespace f4m_142834280 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142833a80(void*, int);

void* FUN_142834280(void* apArg1, int apArg2)
{
    FUN_142833a80(apArg1, apArg2);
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
}   // namespace f4m_142834280

// @f4 0x1428343b0
namespace f4m_1428343b0 {
class ImageSpaceEffectVatsTarget {
public:
    virtual void Shutdown();
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectVatsTarget::Shutdown()
{
}
}   // namespace f4m_1428343b0

// @f4 0x1428343c0
namespace f4m_1428343c0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates aligned memory from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocateAligned(size_t size, uint32_t alignment)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, alignment, true);
}

class DebrisInstanceNode;
struct NodeSource;

DebrisInstanceNode* FUN_1428349f0(void* memory);

class DebrisInstanceNode
{
public:
    DebrisInstanceNode* FUN_1428343c0(NodeSource* source);
    void FUN_142834450(DebrisInstanceNode* clone, NodeSource* source);
};

// Creates a 16-byte aligned copy of this node and fills it from the source.
DebrisInstanceNode* DebrisInstanceNode::FUN_1428343c0(NodeSource* source)
{
    void* memory = GameHeapAllocateAligned(0x1f0, 0x10);
    DebrisInstanceNode* clone = memory ? FUN_1428349f0(memory) : 0;
    FUN_142834450(clone, source);
    return clone;
}
}   // namespace f4m_1428343c0

// @f4 0x142834450
namespace f4m_142834450 {
// A reference-counted engine object: the vtable comes first and the reference
// count is the second word; the second virtual entry deletes the object.
// src: Fallout 3 / New Vegas twin (Gamebryo NiRefObject)
struct NiRefObject {
    void** vtbl;    // 0x00
    long refCount;  // 0x08
};

// A smart pointer to a reference-counted object.  Copying one takes a
// reference on the new object and releases the old one.  src: Fallout 3 /
// New Vegas twin (Gamebryo NiPointer)
struct NiPointer {
    NiRefObject* object;  // 0x00

    NiPointer& operator=(const NiPointer& other)
    {
        NiRefObject* old = object;
        NiRefObject* src = other.object;
        if (old != src) {
            if (src != 0) {
                _InterlockedIncrement(&src->refCount);
            }
            object = src;
            if (old != 0) {
                long refs = _InterlockedDecrement(&old->refCount);
                if (refs == 0) {
                    void** vtbl = old->vtbl;
                    reinterpret_cast<void(__fastcall*)(NiRefObject*)>(vtbl[1])(old);
                }
            }
        }
        return *this;
    }
};

// The simulation state a debris instance carries.  src: reasoned name (the
// four trailing pointers are cleared by the node's constructor)
struct __declspec(align(16)) DebrisInstanceState {
    uint8_t unknown000[0x70];  // 0x00
    void* unknown070;          // 0x70
    void* unknown078;          // 0x78
    void* unknown080;          // 0x80
    void* unknown088;          // 0x88
};

// A Flex debris instance node.  src: RTTI (??_7DebrisInstanceNode@NVFlex@@6B@)
struct DebrisInstanceNode {
    uint8_t base000[0x140];      // 0x000  the node part the base copy routine owns
    uint64_t unknown140;         // 0x140
    NiPointer pointer148;        // 0x148
    DebrisInstanceState state;   // 0x150
    uint8_t unknown1E0[0x10];    // 0x1E0

    void CopyTo(DebrisInstanceNode* dest) const;
};

// Copy the node part shared with the base class from src into dest.
// src: reasoned name
extern "C" void FUN_141cd4700(const DebrisInstanceNode* src, DebrisInstanceNode* dest);

void DebrisInstanceNode::CopyTo(DebrisInstanceNode* dest) const
{
    FUN_141cd4700(this, dest);
    dest->unknown140 = unknown140;
    dest->pointer148 = pointer148;
    dest->state = state;
}
}   // namespace f4m_142834450

// @f4 0x1428345d0
namespace f4m_1428345d0 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	char pad08[0x140];
	NiRefObject* p148;
};
extern void* DAT_1430970e8[];
void FUN_141cd4a20(Object* apThis);

void FUN_1428345d0(Object* apThis)
{
	apThis->pVtable = DAT_1430970e8;
	if (NiRefObject* p148 = apThis->p148)
	{
		if (_InterlockedDecrement(&p148->m_uiRefCount) == 0)
			p148->DeleteThis();
	}
	FUN_141cd4a20(apThis);
}
}   // namespace f4m_1428345d0

// @f4 0x142834880
namespace f4m_142834880 {
struct RenderUpdate
{
    unsigned char updateContext[0x10];
    uint8_t flags;
};

struct RenderState
{
    unsigned char sceneState[0x108];
    uint64_t flags;

    bool NeedsRefresh() const
    {
        return (static_cast<uint8_t>(flags >> 46) & 1) != 0;
    }
};

struct RenderObject
{
    unsigned char objectState[0x148];
    RenderState* state;

    void FUN_142834880(RenderUpdate* update, uint32_t phase);
};

void FUN_141b99210(RenderObject* object, RenderUpdate* update, uint32_t phase);
void FUN_142834b30(RenderObject* object);

void RenderObject::FUN_142834880(RenderUpdate* update, uint32_t phase)
{
    FUN_141b99210(this, update, phase);
    if ((update->flags & 1) && state->NeedsRefresh())
        FUN_142834b30(this);
}
}   // namespace f4m_142834880

// @f4 0x1428348d0
namespace f4m_1428348d0 {
class NiUpdateData {
public:
    float fTime;
    uint32_t pad04;
    void* pCamera;
    uint32_t Flags;
    uint32_t RenderObjects;
    uint32_t FadeNodeDepth;
    uint32_t pad1C;
};

class BSGeometry {
public:
    uint64_t unk00[33];
    uint64_t m_uFlags;
};

class NiNode {
public:
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t flags);
    void FUN_141b99400(NiUpdateData& data, uint32_t flags);

    uint64_t unk08[32];
    uint64_t m_uFlags;
    uint64_t unk110[7];
};

namespace NVFlex {

class DebrisInstanceNode : public NiNode {
public:
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t flags);

private:
    void CacheProperties();

public:
    BSGeometry* m_geom;
};

// src: PC_PDB_2019 0x1428348d0
void DebrisInstanceNode::UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t flags) {
    FUN_141b99400(data, flags);
    if ((static_cast<uint8_t>(m_uFlags >> 3) & 1) != 0 &&
        (static_cast<uint8_t>(m_geom->m_uFlags >> 46) & 1) != 0) {
        CacheProperties();
    }
}

}
}   // namespace f4m_1428348d0

// @f4 0x142834920
namespace f4m_142834920 {
class NiUpdateData
{
public:
    float fTime;
    void* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class BSNiNode
{
public:
    virtual ~BSNiNode();
};

void FUN_141b997a0(BSNiNode* node, NiUpdateData& data, unsigned int flags);
void FUN_142834b30(BSNiNode* node);

class NVFlexDebrisInstanceNode_142834920 : public BSNiNode
{
public:
    uint8_t pad008[0x100];
    unsigned __int64 m_flags;
    uint8_t pad110[0x38];
    void* m_geom;
};

// src: PC_PDB_2019 0x142834920
void UpdateRigidDownwardPass(NVFlexDebrisInstanceNode_142834920* node, NiUpdateData& data, unsigned int flags)
{
    FUN_141b997a0(node, data, flags);
    if (((uint8_t)(node->m_flags >> 3) & 1) != 0) {
        unsigned __int64* geomFlags = (unsigned __int64*)node->m_geom;
        if (((uint8_t)(geomFlags[0x108 / 8] >> 0x2e) & 1) != 0) {
            FUN_142834b30(node);
        }
    }
}
}   // namespace f4m_142834920

// @f4 0x142834970
namespace f4m_142834970 {
struct AffineTransform
{
    union
    {
        float rows[3][4];
        uint64_t packedRows[6];
    };
};

struct TransformTracker
{
    uint8_t trackingState[0x150];
    AffineTransform current;
    AffineTransform previous;

    void FUN_142834970();
};

void FUN_141ba40f0(TransformTracker* tracker);
void FUN_142834fa0(TransformTracker* tracker);

void TransformTracker::FUN_142834970()
{
    FUN_141ba40f0(this);
    previous = current;
    FUN_142834fa0(this);
}
}   // namespace f4m_142834970

// @f4 0x1428349f0
namespace f4m_1428349f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x140];
    void* m148; // +0x148
    uint8_t pad150[0x70];
    void* m1c0; // +0x1c0
    void* m1c8; // +0x1c8
    void* m1d0; // +0x1d0
    void* m1d8; // +0x1d8
};

extern unsigned char DAT_1430970e8[];
void* FUN_141b41d40(void*, const char*);
void FUN_141b41e60(void*);
void FUN_141b97820(void*, void*);
void FUN_141cd4710(void*);

void* FUN_1428349f0(Object* apArg1)
{
    __int64 tmp;
    FUN_141cd4710(apArg1);
    apArg1->m0 = DAT_1430970e8;
    apArg1->m1c0 = 0;
    (&apArg1->m1c8)[0] = 0;
    apArg1->m1d0 = 0;
    apArg1->m1d8 = 0;
    apArg1->m148 = 0;
    void* result2 = FUN_141b41d40(&tmp, "FLEX");
    FUN_141b97820(apArg1, result2);
    FUN_141b41e60(&tmp);
    return apArg1;
}
}   // namespace f4m_1428349f0

// @f4 0x142834a70
namespace f4m_142834a70 {
extern uint8_t DAT_142c677cc[];
extern uint8_t DAT_1430970e8[];
void FUN_141cd4710();
uint64_t FUN_141b41d40(uint64_t, uint64_t);
void FUN_141b97820(uint64_t, uint64_t);
void FUN_141b41e60(uint64_t);
void FUN_142834b30(uint64_t);
void FUN_142834ed0(uint64_t);
void FUN_142834fa0(uint64_t);

uint64_t * FUN_142834a70(uint64_t *argument1,uint64_t argument2,int64_t argument3)

{
  uint64_t value1;
  uint8_t auStackX_8 [8];
  
  FUN_141cd4710();
  argument1[0x28] = argument2;
  *argument1 = (uint64_t)DAT_1430970e8;
  argument1[0x29] = argument3;
  if (argument3 != 0) {
        _InterlockedIncrement((long *)((int *)(argument3 + 8)));
  }
  argument1[0x38] = 0;
  argument1[0x39] = 0;
  argument1[0x3a] = 0;
  argument1[0x3b] = 0;
  value1 = FUN_141b41d40((uint64_t)(auStackX_8),(uint64_t)((uint64_t)DAT_142c677cc));
  FUN_141b97820((uint64_t)(argument1),(uint64_t)(value1));
  FUN_141b41e60((uint64_t)(auStackX_8));
  FUN_142834b30((uint64_t)(argument1));
  FUN_142834ed0((uint64_t)(argument1));
  FUN_142834fa0((uint64_t)(argument1));
  return argument1;
}
}   // namespace f4m_142834a70

// @f4 0x142834b30
namespace f4m_142834b30 {
struct NiPoint2
{
    float x;
    float y;
};

struct NiColor
{
    float r;
    float g;
    float b;
};

struct NiColorA
{
    float r;
    float g;
    float b;
    float a;

    NiColorA() {}
    NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class NiProperty
{
public:
    char unknown_00[0x28];
};

// Alpha property flags word; bit 9 enables the alpha test.
class NiAlphaProperty : public NiProperty
{
public:
    uint16_t m_uFlags;

    bool GetAlphaTesting() const { return (m_uFlags >> 9) & 1; }
    uint8_t m_ucAlphaTestRef;   // +0x2a
};

// Material parameter block of the lighting shader.
class BSLightingShaderMaterialBase
{
public:
    char unknown_00[0x0c];
    NiPoint2 m_texCoordOffset[2];   // +0x0c
    NiPoint2 m_texCoordScale[2];    // +0x1c
    char unknown_2c[0x5c];
    float m_specularR;              // +0x88
    float m_specularG;              // +0x8c
    char unknown_90[0x1c];
    float m_specularA;              // +0xac
    char unknown_b0[4];
    float m_specularB;              // +0xb4
};

class BSLightingShaderProperty : public NiProperty
{
public:
    char unknown_28[0x08];
    uint64_t ulFlags;                               // +0x30
    char unknown_38[0x20];
    BSLightingShaderMaterialBase* pMaterial;        // +0x58
    char unknown_60[0x58];
    NiColor* pEmitColor;                            // +0xb8
    char unknown_c0[0x08];
    float fEmitColorScale;                          // +0xc8

    NiColor GetEmitColor() const { return *pEmitColor; }
};

class BSGeometry
{
public:
    char unknown_00[0x130];
    NiPointer<NiProperty> spProperties[2];   // +0x130 alpha, +0x138 shader
};

namespace NVFlex
{
    struct DebrisData
    {
        float transform[12];
        float previousTransform[12];
        NiPoint2 uvOffset;      // +0x60
        NiPoint2 uvScale;       // +0x68
        NiColorA specular;      // +0x70
        NiColorA emissive;      // +0x80
    };

    class DebrisInstanceNode
    {
    public:
        char unknown_00[0x140];
        uint64_t m_key;                 // +0x140
        NiPointer<BSGeometry> m_geom;   // +0x148
        DebrisData m_data;              // +0x150
        bool m_initialUpdate;           // +0x1e0

    private:
        void CacheProperties();
    };
}

extern const float DAT_142c5fdb4;
extern const float DAT_142c5b73c;
extern const float DAT_142e36090;
extern uint32_t DAT_146721cc4;

// Converts a gamma-space color to linear space; alpha is kept.
inline NiColorA ToLinear(const NiColorA& color)
{
    return NiColorA(powf(color.r, DAT_142c5fdb4), powf(color.g, DAT_142c5fdb4), powf(color.b, DAT_142c5fdb4),
        color.a);
}

// src: PC_PDB_2019 0x142834b30
void NVFlex::DebrisInstanceNode::CacheProperties()
{
    BSGeometry* pGeometry = m_geom;
    BSLightingShaderProperty* pProperty = (BSLightingShaderProperty*)(NiProperty*)pGeometry->spProperties[1];
    BSLightingShaderMaterialBase* pMaterial = pProperty->pMaterial;

    m_data.uvOffset = pMaterial->m_texCoordOffset[DAT_146721cc4];
    m_data.uvScale = pMaterial->m_texCoordScale[DAT_146721cc4];
    m_data.specular.b = pMaterial->m_specularB;
    m_data.specular.a = pMaterial->m_specularA;
    m_data.specular.r = pMaterial->m_specularR;
    m_data.specular.g = (pProperty->ulFlags & 1) > 0 ? pMaterial->m_specularG : 0.0f;

    m_data.emissive.r = pProperty->GetEmitColor().r * pProperty->fEmitColorScale;
    m_data.emissive.g = pProperty->GetEmitColor().g * pProperty->fEmitColorScale;
    m_data.emissive.b = pProperty->GetEmitColor().b * pProperty->fEmitColorScale;
    m_data.emissive.a = 1.0f;

    m_data.emissive = ToLinear(m_data.emissive);

    NiAlphaProperty* pAlpha = (NiAlphaProperty*)(NiProperty*)pGeometry->spProperties[0];
    if (pAlpha != nullptr && pAlpha->GetAlphaTesting())
    {
        const float kAlphaScale = DAT_142c5b73c;
        m_data.emissive.a = pAlpha->m_ucAlphaTestRef * kAlphaScale + DAT_142e36090;
        if (pAlpha->m_ucAlphaTestRef == 4)
        {
            m_data.emissive.a += kAlphaScale;
        }
    }
}
}   // namespace f4m_142834b30

// @f4 0x142834d50
namespace f4m_142834d50 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_142834d50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_142834d50

// @f4 0x142834de0
namespace f4m_142834de0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_142834de0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142834de0

// @f4 0x142834e00
namespace f4m_142834e00 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_142834e00(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142834e00

// @f4 0x142834e50
namespace f4m_142834e50 {
struct RefCountedObject
{
    virtual ~RefCountedObject();
    virtual void DeleteThis();

    volatile long references;
};

struct SceneNode
{
    const void* dispatch;
    uint8_t sceneNodeState[0x140];
};

namespace NVFlex
{
    struct DebrisInstanceNode : SceneNode
    {
        RefCountedObject* instanceData;
    };
}

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_1430970e8[];

void FUN_141cd4a20(SceneNode* node);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

NVFlex::DebrisInstanceNode* FUN_142834e50(NVFlex::DebrisInstanceNode* node, uint32_t flags)
{
    node->dispatch = DAT_1430970e8;
    RefCountedObject* instance = node->instanceData;
    if (instance && !_InterlockedDecrement(&instance->references))
        instance->DeleteThis();

    FUN_141cd4a20(node);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, node, true);
    }
    return node;
}
}   // namespace f4m_142834e50
