// src/f4staging/f4blk_142830000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"

// @f4 0x142832030
namespace f4m_142832030 {
// src: modding community (BSRenderPass: its pass-group byte at +0x4C)
struct BloodSplatterRenderPass {
    uint8_t unk00[0x4c];
    uint8_t passGroup;  // 4C
};

// src: modding community (BSShaderProperty::RenderPassArray, the property's render-pass list)
struct BloodSplatterPassList {
    void* head;  // 00
};

class BSShader;
extern BSShader* DAT_146732cf0;  // the water shader

void FUN_1427bba60(BloodSplatterPassList* list);  // RenderPassArray::Clear
BloodSplatterRenderPass* FUN_1427bbb70(BloodSplatterPassList* list, BSShader* shader, void* property, void* geometry,
                                       uint32_t technique, bool unk, void* light0, void* light1, void* light2, void* light3);  // RenderPassArray::EmplacePass

// src: reasoned layout from this function: a render pass, its technique at +0x48
struct WaterRenderPassView {
    uint8_t unk00[0x48];
    uint32_t technique;  // 48
};

extern bool DAT_1438c8270;  // water depth passes enabled

// src: RTTI (.?AVBSWaterShaderProperty@@, a BSShaderProperty); fields from this function
struct WaterShaderPropertyView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    BloodSplatterPassList depthPasses;  // 90
};

// src: modding community (BSShaderProperty::GetDepthPasses(geometry, renderMode, accumulator), slot 44) and RTTI.
// For render mode 14 (with water depth passes enabled) keeps one pass of technique 0x10800 for the water shader and
// returns the list; other modes have none.
BloodSplatterPassList* GetDepthPasses(WaterShaderPropertyView* property, void* geometry, uint32_t renderMode, void* accumulator)
{
    if (renderMode != 0xe || !DAT_1438c8270) {
        return 0;
    }
    WaterRenderPassView* first = static_cast<WaterRenderPassView*>(property->depthPasses.head);
    if (first && first->technique != 0x10800) {
        FUN_1427bba60(&property->depthPasses);
    }
    if (!property->depthPasses.head) {
        FUN_1427bbb70(&property->depthPasses, DAT_146732cf0, property, geometry, 0x10800, false, 0, 0, 0, 0);
    }
    return &property->depthPasses;
}
}   // namespace f4m_142832030

// @f4 0x1428320f0
namespace f4m_1428320f0 {
extern char DAT_1438c8270;
extern void* DAT_146732cf0;

struct Material_1428320f0
{
    char pad00[0x48];
    uint32_t key;               // 0x48
};

struct Geometry_1428320f0
{
    char pad00[0x150];
    uint64_t flags;             // 0x150
};

struct Property_1428320f0
{
    char pad00[0x88];
    Material_1428320f0* material;   // 0x88
};

void FUN_1427bba60(Material_1428320f0** slot, Geometry_1428320f0* geometry);
void FUN_1427bbb70(Material_1428320f0** slot, void* a, void* owner, Geometry_1428320f0* geometry, uint32_t key, bool b, void* c, void* d, void* e, void* f);

Material_1428320f0** FUN_1428320f0(Property_1428320f0* self, Geometry_1428320f0* geometry)
{
    if (!DAT_1438c8270)
        return 0;
    uint32_t key = 0;
    if ((uint8_t)(geometry->flags >> 22) & 0x3c)
        key = 1;
    key |= 0x10002;
    if (self->material && self->material->key != key)
        FUN_1427bba60(&self->material, geometry);
    if (!self->material)
        FUN_1427bbb70(&self->material, DAT_146732cf0, self, geometry, key, false, 0, 0, 0, 0);
    return &self->material;
}
}   // namespace f4m_1428320f0

// @f4 0x1428321d0
namespace f4m_1428321d0 {
// src: PC_PDB_2019 0x1428321d0

struct NiPoint4 { float x, y, z, w; };
struct NiMatrix3 { NiPoint4 m_pEntry[3]; };
struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount() {
        long c = _InterlockedDecrement(&m_uiRefCount);
        if (c == 0) DeleteThis();
        return c;
    }
};

struct TextureHeader {
    unsigned int uiBits0;
    unsigned int uiBits1;
};

struct BSGraphicsTexture {
    void* pSRView;
    void* pTexture2D;
    void* pUAView;
    void* pStreamData;
    void* pRequestEventToWait;
    TextureHeader Header;
    unsigned int PendingRequests;
    unsigned int uiRefCount;
    unsigned int uiCreationFrame;
    unsigned char uiMinLOD;
    unsigned char uiDegradeLevel;
};

class NiTexture : public NiRefObject {
public:
    void* m_kName;
    unsigned int uiFlags;
    NiTexture* m_pkPrev;
    NiTexture* m_pkNext;
    void* spStream;
    BSGraphicsTexture* pRendererTexture;
};

template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* p) : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* operator->() const { return m_pObject; }
};

class BSShader;
class BSLight;
class BSShaderProperty;

class NiObject : public NiRefObject {
};

class NiObjectNET : public NiObject {
public:
    void* m_kName;
    void* m_spControllers;
    void* pExtra;
};

class NiAVObject : public NiObjectNET {
public:
    void* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    void* m_spCollisionObject;
    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class BSGeometry : public NiAVObject {
public:
    NiBound kModelBound;
    void* spProperties[2];
    void* spSkinInstance;
    void* pRendererData;
    unsigned __int64 uiVertexDesc;
};

class BSRenderPass {
public:
    char* pCommandBuffer;
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
    void* pInstanceGroupPass;
    void* pDebrisInstanceGroupPass;
    BSLight** ppSceneLights;
    BSRenderPass* pNext;
    BSRenderPass* pPassGroupNext;
    unsigned int uiPassEnum;
    unsigned char eAccumulationHint;
    unsigned char ucExtraParam;
};

class BSShaderMaterial {
public:
    virtual ~BSShaderMaterial();
    unsigned int uiRefCount;
    float kTexCoordOffset[4];
    float kTexCoordScale[4];
    unsigned int uiHashKey;
    unsigned int uiUniqueCode;
};

class BSWaterShaderMaterial : public BSShaderMaterial {
public:
    NiTexture* spStaticReflectionMap;
    NiTexture* spNormalMap01;
};

class BSShaderProperty : public NiObjectNET {
public:
    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    class RenderPassArray {
    public:
        BSRenderPass* pPassList;
        BSRenderPass* Add(BSShader* apShader, BSShaderProperty* apProperty, BSGeometry* apGeom, unsigned int auiPassEnum, unsigned char aucExtra, BSLight* apLight0, BSLight* apLight1, BSLight* apLight2, BSLight* apLight3);
    };
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    void* pFadeNode;
    void* pEffectData;
    BSShaderMaterial* pMaterial;
    unsigned int uiLastAccumTime;
    float fLODFade;
    unsigned int ClearRenderPassesLock;
};

extern BSShader* DAT_1467331b0;
extern int DAT_146721c1c;

class BSWaterShaderProperty : public BSShaderProperty {
public:
    unsigned int uiWaterFlags;
    BSShaderProperty::RenderPassArray* GetDebugRenderPasses(BSGeometry* apGeom);
};

BSShaderProperty::RenderPassArray* BSWaterShaderProperty::GetDebugRenderPasses(BSGeometry* apGeom) {
    if ((uiWaterFlags & 2) > 0) {
        return 0;
    }
    unsigned int passEnum = 10;
    if ((uiWaterFlags & 0x100) > 0 || (uiWaterFlags & 0x200) > 0 || ((unsigned char)(apGeom->uiVertexDesc >> 22) & 0x3c) != 0) {
        passEnum = 11;
    }
    if (!kDebugRenderPassList.pPassList) {
        kDebugRenderPassList.Add(0, 0, 0, 0, 0, 0, 0, 0, 0);
    }
    BSRenderPass* pass = kDebugRenderPassList.pPassList;
    if (pass->pShader != DAT_1467331b0) {
        pass->pShader = DAT_1467331b0;
        pass->pShaderProperty = this;
        pass->uiPassEnum = passEnum | 0x20000;
        pass->pGeometry = apGeom;
        if (DAT_146721c1c == 7) {
            pass->ucExtraParam = 0xff;
            NiTexture* tex = ((BSWaterShaderMaterial*)pMaterial)->spNormalMap01;
            if (tex) {
                NiPointer<NiTexture> ref(tex);
                pass->ucExtraParam = (int)((float)ref->pRendererTexture->uiDegradeLevel * 0.5f * 255.0f);
            }
        } else {
            pass->ucExtraParam = 0x80;
        }
    }
    return &kDebugRenderPassList;
}
}   // namespace f4m_1428321d0

// @f4 0x142832300
namespace f4m_142832300 {
struct TextureResource;

template <class T>
struct Ptr_142832300 {
    T* object;
    operator T*() const { return object; }
    T* get() const { return object; }
};

class TextureVisitor {
public:
    virtual void UnusedSlot0();
    virtual int Visit(TextureResource* texture);
};

struct WaterTextureSet {
    char reserved[0x40];
    Ptr_142832300<TextureResource> textures[3];
    TextureResource* Get(int i) const { return textures[i]; }
};

struct BSWaterShaderProperty {
    char reserved[0x58];
    WaterTextureSet* textureSet;
    WaterTextureSet* GetTextureSet() const { return textureSet; }
};
int FUN_142832300(BSWaterShaderProperty* property, TextureVisitor* visitor)
{
    int result = 1;
    if (property->textureSet)
    {
        result = visitor->Visit(property->textureSet->textures[0]);
        if (result <= 0)
            return result;
        result = visitor->Visit(property->textureSet->textures[1]);
        if (result <= 0)
            return result;
        result = visitor->Visit(property->textureSet->textures[2]);
    }
    return result;
}
}   // namespace f4m_142832300

// @f4 0x142832370
namespace f4m_142832370 {
// BSWaterShaderProperty helper: builds the single simple water pass when the simple-water
// setting is on (tail callee of the slot 43 render pass builder).

struct BSRenderPass
{
    uint8_t pad00[0x48];
    uint32_t technique;  // 48
};

struct BSRenderPassList
{
    BSRenderPass* head;
};

struct WaterGeometry
{
    uint8_t pad000[0x150];
    uint64_t shaderFlags;  // 150
};

struct BSWaterShaderPropertySimple
{
    uint8_t pad00[0x70];
    uint32_t flags;               // 70
    uint8_t pad74[0x14];
    BSRenderPassList passes;      // 88
};

extern void* DAT_146732cf0;

void FUN_1427bba60(BSRenderPassList* list);
BSRenderPass* FUN_1427bbb70(BSRenderPassList* list, void* shader, BSWaterShaderPropertySimple* property, WaterGeometry* geometry,
    uint32_t technique, uint8_t a5, void* a6, void* a7, void* a8, void* a9);

BSRenderPassList* FUN_142832370(BSWaterShaderPropertySimple* self, WaterGeometry* geometry, int renderMode, void* accumulator)
{
    uint32_t technique = 0;
    if ((uint8_t)(geometry->shaderFlags >> 22) & 0x3c)
        technique = 1;
    technique |= 0x10002;
    uint32_t f = self->flags;
    if ((f & 0x40) > 0)
        technique |= 4;
    if ((f & 0x2000) > 0)
        technique |= 0x100;
    BSRenderPassList* list = &self->passes;
    BSRenderPass* head = list->head;
    if (head && head->technique != technique)
        FUN_1427bba60(list);
    if (!list->head)
        FUN_1427bbb70(list, DAT_146732cf0, self, geometry, technique, 0, 0, 0, 0, 0);
    return list;
}
}   // namespace f4m_142832370

// @f4 0x142832440
namespace f4m_142832440 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface142832440_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_142832440(uint64_t arg1)
{
    const uint8_t value101 = *reinterpret_cast<const uint8_t*>(arg1 + 0x70);
    const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    if (!((value101 & 0x40) > 0)) {
        const uint64_t value231 = *reinterpret_cast<const uint64_t*>(value141 + 0x38);
        if (!(value231 == 0)) {
            *reinterpret_cast<uint64_t*>(value141 + 0x38) = 0;
            const uint32_t atomicValue401 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value231)->value));
            if (!(atomicValue401 != 0)) {
                const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value231);
                reinterpret_cast<DispatchInterface142832440_31*>(value231)->Invoke();
            }
        }
    }
    const uint32_t value521 = *reinterpret_cast<const uint32_t*>(arg1 + 0x70);
    if (!((value521 & 0x1000) > 0)) {
        *reinterpret_cast<uint8_t*>(value141 + 0x160) = 0;
    }
}
}   // namespace f4m_142832440

// @f4 0x1428324c0
namespace f4m_1428324c0 {
struct Object;

struct Member88_Object
{
	char data[0x8];
};

struct Member90_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x88];
	Member88_Object k88;
	Member90_Object k90;
};

void FUN_1427bba60(void*);

void FUN_1428324c0(Object* apThis)
{
	FUN_1427bba60(&apThis->k88);
	FUN_1427bba60(&apThis->k90);
}
}   // namespace f4m_1428324c0

// @f4 0x1428324f0
namespace f4m_1428324f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_142831960();

void FUN_1428324f0(void)
{
    FUN_142831960();
    return;
}
}   // namespace f4m_1428324f0

// @f4 0x142832500
namespace f4m_142832500 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142831a80(void*, int);

void* FUN_142832500(void* apArg1, int apArg2)
{
    FUN_142831a80(apArg1, apArg2);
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
}   // namespace f4m_142832500

// @f4 0x142832560
namespace f4m_142832560 {
class BSWaterShaderProperty;

unsigned int FUN_142832560(const BSWaterShaderProperty*)
{
    return 3u;
}
}   // namespace f4m_142832560

// @f4 0x142832570
namespace f4m_142832570 {
// A level clamped to at most 7, shifted into bits 13-15.
unsigned int FUN_142832570(unsigned int a_level)
{
	if (a_level > 7)
		a_level = 7;
	return a_level << 13;
}
}   // namespace f4m_142832570

// @f4 0x142832580
namespace f4m_142832580 {
struct NiRTTI;
extern const NiRTTI DAT_146723080;

class BSWaterShaderProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSWaterShaderProperty::GetRTTI() const
{
    return &DAT_146723080;
}
}   // namespace f4m_142832580

// @f4 0x142832590
namespace f4m_142832590 {
// src: reasoned - transforms the argument
unsigned int FUN_142832590(unsigned int value)
{
    return value << 13;
}
}   // namespace f4m_142832590

// @f4 0x1428325a0
namespace f4m_1428325a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_1428325a0(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1428325a0

// @f4 0x1428325b0
namespace f4m_1428325b0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x162.  src: reasoned name
struct Part {
    char unknown000[0x162];
    bool flag;
};

// An object with an optional part at +0x58.  src: reasoned name
struct Owner {
    char unknown000[0x58];
    Part* part;

    bool FUN_1428325b0() const;
};

// The part's value, or the default when there is no part.
bool Owner::FUN_1428325b0() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_1428325b0

// @f4 0x1428325d0
namespace f4m_1428325d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void* FUN_1428325d0(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_1428325d0

// @f4 0x1428326d0
namespace f4m_1428326d0 {
class NiCloningProcess;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long lNewCount = _InterlockedDecrement(&m_uiRefCount);
        if (lNewCount == 0)
            DeleteThis();
    }
    long m_uiRefCount;
};

class NiSourceTexture : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pOld = m_pObject;
        T* pNew = arPointer.m_pObject;
        if (pOld != pNew) {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class BSShaderProperty {
public:
    void CopyMembers(BSShaderProperty* apDest, NiCloningProcess& arProcess);
    unsigned char pad00[0x70];
};

class BSBloodSplatterShaderProperty : public BSShaderProperty {
public:
    void CopyMembers(BSBloodSplatterShaderProperty* apDest, NiCloningProcess& arProcess);

    NiPointer<NiSourceTexture> spBloodTextures[3];
    uint32_t uiTextureType;
};

// src: PC_PDB_2019 0x1428326d0
void BSBloodSplatterShaderProperty::CopyMembers(BSBloodSplatterShaderProperty* apDest, NiCloningProcess& arProcess)
{
    BSShaderProperty::CopyMembers(apDest, arProcess);
    for (int i = 0; i < 3; ++i)
        apDest->spBloodTextures[i] = spBloodTextures[i];
    apDest->uiTextureType = uiTextureType;
}
}   // namespace f4m_1428326d0

// @f4 0x142832760
namespace f4m_142832760 {
struct Object
{
	void** pVtable;
	char pad08[0x68];
	unsigned __int64 u70;
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned int u88;
	char pad8c[0x4];
	unsigned __int64 u90;
};
extern void* DAT_143096ce8[];
void FUN_1427bb950(Object* apThis);

Object* FUN_142832760(Object* apThis)
{
	FUN_1427bb950(apThis);
	apThis->pVtable = DAT_143096ce8;
	apThis->u70 = 0;
	apThis->u78 = 0;
	apThis->u80 = 0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	return apThis;
}
}   // namespace f4m_142832760

// @f4 0x142832850
namespace f4m_142832850 {
class BSBloodSplatterShaderProperty;

unsigned int FUN_142832850(const BSBloodSplatterShaderProperty*)
{
    return 9u;
}
}   // namespace f4m_142832850

// @f4 0x142832860
namespace f4m_142832860 {
// src: modding community (BSRenderPass: its pass-group byte at +0x4C)
struct BloodSplatterRenderPass {
    uint8_t unk00[0x4c];
    uint8_t passGroup;  // 4C
};

// src: modding community (BSShaderProperty::RenderPassArray, the property's render-pass list)
struct BloodSplatterPassList {
    void* head;  // 00
};

class BSShader;
extern BSShader* DAT_1467230a0;  // the blood-splatter shader

void FUN_1427bba60(BloodSplatterPassList* list);  // RenderPassArray::Clear
BloodSplatterRenderPass* FUN_1427bbb70(BloodSplatterPassList* list, BSShader* shader, void* property, void* geometry,
                                       uint32_t technique, bool unk, void* light0, void* light1, void* light2, void* light3);  // RenderPassArray::EmplacePass

// src: RTTI (.?AVBSBloodSplatterShaderProperty@@, a BSShaderProperty); fields from this function
struct BloodSplatterShaderPropertyView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint32_t unk28;
    uint32_t lastRenderPassState;     // 2C
    void* unk30;
    BloodSplatterPassList renderPasses;  // 38
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;                      // 80 (when set, the pass uses technique 1)
};

// src: modding community (BSShaderProperty::GetRenderPasses(geometry, renderMode, accumulator), slot 43) and RTTI.
// Rebuilds the single blood-splatter pass when the render mode changed, then returns the pass list.
BloodSplatterPassList* GetRenderPasses(BloodSplatterShaderPropertyView* property, void* geometry, uint32_t renderMode, void* accumulator)
{
    uint32_t state = renderMode << 8;
    if (property->lastRenderPassState != state) {
        FUN_1427bba60(&property->renderPasses);
        BloodSplatterRenderPass* pass = FUN_1427bbb70(&property->renderPasses, DAT_1467230a0, property, geometry,
                                                      property->unk80 != 0, false, 0, 0, 0, 0);
        pass->passGroup = 0x13;
        property->lastRenderPassState = state;
    }
    return &property->renderPasses;
}
}   // namespace f4m_142832860

// @f4 0x142832910
namespace f4m_142832910 {
struct BloodSplatterTexture_142832910;

struct TextureVisitor_142832910 {
    virtual void Slot0();
    virtual int Visit(BloodSplatterTexture_142832910* texture);
};

struct BSBloodSplatterShaderProperty {
    char unknown[0x70];
    BloodSplatterTexture_142832910* textures[3];

    int FUN_142832910(TextureVisitor_142832910* visitor);
};

int BSBloodSplatterShaderProperty::FUN_142832910(TextureVisitor_142832910* visitor)
{
    unsigned index = 0;
    BloodSplatterTexture_142832910* const* texture = textures;
    int result;
    do {
        result = visitor->Visit(*texture);
        if (result <= 0) {
            break;
        }
        ++index;
        ++texture;
    } while (index < 3);
    return result;
}
}   // namespace f4m_142832910

// @f4 0x142832970
namespace f4m_142832970 {
uint64_t FUN_1427d61f0(uint64_t, uint8_t, uint64_t, uint32_t, uint8_t, uint8_t);

void FUN_142832970(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_1427d61f0(arg3, 1, (arg1 + 0x70) + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8), 0, 0, 0);
}
}   // namespace f4m_142832970

// @f4 0x1428329b0
namespace f4m_1428329b0 {
struct Type;extern Type DAT_146723090;struct Object;struct Node;
struct Property{virtual void slot0();virtual void slot1();virtual Type* GetType();unsigned long long unk008; unsigned long long unk010; unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088;void* value;};
struct Object{virtual void slot0();virtual void slot1();virtual Type* GetType();virtual void slot3();virtual Node* AsNode();virtual void slot5();virtual void slot6();virtual void slot7();virtual Object* AsGeometry();unsigned long long unk008; unsigned long long unk010; unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088; unsigned long long unk090; unsigned long long unk098; unsigned long long unk0a0; unsigned long long unk0a8; unsigned long long unk0b0; unsigned long long unk0b8; unsigned long long unk0c0; unsigned long long unk0c8; unsigned long long unk0d0; unsigned long long unk0d8; unsigned long long unk0e0; unsigned long long unk0e8; unsigned long long unk0f0; unsigned long long unk0f8; unsigned long long unk100; unsigned long long unk108; unsigned long long unk110; unsigned long long unk118; unsigned long long unk120; unsigned long long unk128; unsigned long long unk130;Property* property;};
struct Node{unsigned long long unk000; unsigned long long unk008; unsigned long long unk010; unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088; unsigned long long unk090; unsigned long long unk098; unsigned long long unk0a0; unsigned long long unk0a8; unsigned long long unk0b0; unsigned long long unk0b8; unsigned long long unk0c0; unsigned long long unk0c8; unsigned long long unk0d0; unsigned long long unk0d8; unsigned long long unk0e0; unsigned long long unk0e8; unsigned long long unk0f0; unsigned long long unk0f8; unsigned long long unk100; unsigned long long unk108; unsigned long long unk110; unsigned long long unk118; unsigned long long unk120;Object** children;unsigned short capacity,count;};
void FUN_1428329b0(Object* object,void* value){
 if(!object)return;
 if(object->AsGeometry()){
  Property* property=object->property;
  if(property&&property->GetType()==&DAT_146723090)property->value=value;
 }else{
  Node* node=object->AsNode();
  if(node){unsigned count=node->count;for(unsigned i=0;i<count;++i){Object* child=node->children[i];if(child)FUN_1428329b0(child,value);}}
 }
}
}   // namespace f4m_1428329b0

// @f4 0x142832a80
namespace f4m_142832a80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428327b0(void*, int);

void* FUN_142832a80(void* apArg1, int apArg2)
{
    FUN_1428327b0(apArg1, apArg2);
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
}   // namespace f4m_142832a80

// @f4 0x142832ae0
namespace f4m_142832ae0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    void* unk70;
};

void* FUN_142832ae0(UnkObject* self) {
    return self->unk70;
}
}   // namespace f4m_142832ae0

// @f4 0x142832af0
namespace f4m_142832af0 {
struct NiRTTI;
extern const NiRTTI DAT_146723090;

class BSBloodSplatterShaderProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSBloodSplatterShaderProperty::GetRTTI() const
{
    return &DAT_146723090;
}
}   // namespace f4m_142832af0

// @f4 0x142832b00
namespace f4m_142832b00 {
struct Object_142832b00
{
    void* FUN_142832b00(uint32_t index) const;

    uint8_t unk00[0x70];
    void* items[1]; // 0x70
};

// Returns the item at the index.
void* Object_142832b00::FUN_142832b00(uint32_t index) const
{
    return items[index];
}
}   // namespace f4m_142832b00

// @f4 0x142832b10
namespace f4m_142832b10 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void FUN_142832b10(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142832b10

// @f4 0x142832b20
namespace f4m_142832b20 {
// src: PC_PDB_2019 0x142832b20 (declaration types; members are read and written at byte offsets)
// BSBloodSplatterShader::BSBloodSplatterShader(void) (symbols file); callees BSShader::BSShader(char const *),
// BSShaderManager::GetTexture; the strings "BloodSplatter" and "Textures\Blood\FXBloodFlare.dds" in the executable

class NiTexture;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: RTTI
class BSReloadShaderI
{
public:
    virtual void ReloadShaders(void* a_stream) = 0;
};

// src: RTTI
class BSShader : public NiRefObject, public BSReloadShaderI
{
public:
    BSShader(const char* a_name);
    virtual ~BSShader();

    int32_t m_type;               // 18
};

class BSShaderManager
{
public:
    static void GetTexture(const char* a_path, bool a_demand, NiPointer<NiTexture>& a_texture, bool a_flag1, bool a_flag2, bool a_flag3) throw();
};

// src: RTTI
class BSBloodSplatterShader : public BSShader
{
public:
    BSBloodSplatterShader();
    virtual ~BSBloodSplatterShader();
};

extern BSBloodSplatterShader* DAT_1467230a0;      // the shader instance
extern NiPointer<NiTexture> DAT_1467230b8;        // the blood flare texture
extern float DAT_1467230c0;
extern float DAT_1467230c4;
extern float DAT_1467230c8;
extern float DAT_1467230cc;

BSBloodSplatterShader::BSBloodSplatterShader() : BSShader("BloodSplatter")
{
    m_type = 9;
    DAT_1467230c0 = 0.9f;
    DAT_1467230c4 = 0.9f;
    DAT_1467230c8 = 0.0f;
    DAT_1467230cc = 0.1f;
    BSShaderManager::GetTexture("Textures\\Blood\\FXBloodFlare.dds", true, DAT_1467230b8, false, false, false);
    DAT_1467230a0 = this;
}
}   // namespace f4m_142832b20

// @f4 0x142832bc0
namespace f4m_142832bc0 {
extern "C" void* DAT_143096f28;
extern "C" void* DAT_143096f98;
extern "C" void* DAT_1467230a0;
extern "C" void* DAT_1467230b8;
extern "C" void FUN_142890d10(void* self);

struct RefCounted_142832bc0 {
    void* vtable;
    volatile long refCount;
};

struct BSBloodSplatterShader_142832bc0 {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
};

extern "C" void FUN_142832bc0(BSBloodSplatterShader_142832bc0* self)
{
    self->vtable = &DAT_143096f28;
    self->vtable10 = &DAT_143096f98;
    RefCounted_142832bc0* p = static_cast<RefCounted_142832bc0*>(DAT_1467230b8);
    DAT_1467230a0 = nullptr;
    if (p != nullptr) {
        DAT_1467230b8 = nullptr;
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vt[1])(p);
        }
    }
    FUN_142890d10(self);
}
}   // namespace f4m_142832bc0

// @f4 0x142832c20
namespace f4m_142832c20 {
struct BloodSplatterShaderState_142832c20 {
    uint32_t dirtyFlags;
    char unknown0[0xa4];
    uint32_t renderMode;
    char unknown1[0x1c];
    uint32_t samplerMode;

    void SetSamplerMode(uint32_t mode)
    {
        if (samplerMode != mode) {
            dirtyFlags |= 0x10;
            samplerMode = mode;
        }
    }

    void SetRenderMode(uint32_t mode)
    {
        if (renderMode != mode) {
            dirtyFlags |= 4;
            renderMode = mode;
        }
    }
};

struct BloodSplatterShaderContext_142832c20 {
    char unknown[0x1b70];
    BloodSplatterShaderState_142832c20 state;
};

extern __declspec(thread) BloodSplatterShaderContext_142832c20* DAT_146a8cb20;
extern BloodSplatterShaderContext_142832c20* DAT_1461ddc68;

struct BSBloodSplatterShader {
    void FUN_142832c20();
};

void FUN_142892020(BSBloodSplatterShader* shader);

void BSBloodSplatterShader::FUN_142832c20()
{
    BloodSplatterShaderContext_142832c20* context = DAT_146a8cb20;
    BloodSplatterShaderState_142832c20& samplerState = context ? context->state : DAT_1461ddc68->state;
    samplerState.SetSamplerMode(0);

    context = DAT_146a8cb20;
    BloodSplatterShaderState_142832c20& renderState = context ? context->state : DAT_1461ddc68->state;
    renderState.SetRenderMode(3);

    FUN_142892020(this);
}
}   // namespace f4m_142832c20

// @f4 0x142832cb0
namespace f4m_142832cb0 {
struct Texture;

struct RendererState {
  unsigned int dirtyFlags;  // +0x00
  unsigned int reserved04[5];
  unsigned int dirtyFlags2;  // +0x18
  unsigned int reserved1c[35];
  unsigned int stateA8;  // +0xa8
  unsigned int reservedAc[7];
  unsigned int stateC8;  // +0xc8
  unsigned int reservedCc[168];
  unsigned int state36C;  // +0x36c
  unsigned int reserved370[15];
  unsigned int state3AC;  // +0x3ac
};

struct RendererGlobals {
  char reserved[0x1b70];
  RendererState state;
};

struct ThreadData {
  RendererGlobals* renderer;
};

extern __declspec(thread) ThreadData DAT_146a8cb20;

extern RendererGlobals* DAT_1461ddc68;
extern int DAT_1467230b0;
extern char DAT_14384fd30;
extern char DAT_1461e0900;
struct TexHolder {
  char reserved[0x38];
  Texture* texture;
};
extern TexHolder* DAT_146541fc0;

unsigned int FUN_1428dc170(unsigned int pass);
unsigned int FUN_1428dc180(unsigned int pass);
void FUN_140aec4b0(void* renderer, unsigned int slot, Texture* tex);
void FUN_141d31e50(void* mgr, unsigned int a, int b, bool c);

struct BSShader {
  virtual ~BSShader();
  virtual void Reserved1();
  virtual bool SetupTechnique(unsigned int auiCurrentPass);
  char reserved[0x118 - 8];
 protected:
  bool BeginTechnique(unsigned int a, unsigned int b, unsigned int c, unsigned int d);
};

struct BSBloodSplatterShader : BSShader {
  unsigned int uiCurrentTechniqueID;
  virtual bool SetupTechnique(unsigned int auiCurrentPass);
};

inline RendererState& GetState() {
  RendererGlobals* g = DAT_146a8cb20.renderer;
  if (g) return g->state;
  return DAT_1461ddc68->state;
}

// src: PC_PDB_2019 0x142832cb0
bool BSBloodSplatterShader::SetupTechnique(unsigned int auiCurrentPass) {
  unsigned int zero = 0;
  unsigned int vs = FUN_1428dc170(auiCurrentPass);
  unsigned int ps = FUN_1428dc180(auiCurrentPass);
  bool ok = BeginTechnique(vs, 0, 0, ps);
  if (ok) {
    if (auiCurrentPass == 0) {
      RendererState& s = GetState();
      if (s.stateC8 != 3) {
        s.dirtyFlags |= 0x10;
        s.stateC8 = 3;
      }
      RendererState& t = GetState();
      if (t.stateA8) {
        t.stateA8 = zero;
        t.dirtyFlags |= 4;
      }
    } else if (auiCurrentPass == 1) {
      int targetCount = DAT_1467230b0;
      if (targetCount > 0) {
        FUN_141d31e50(&DAT_14384fd30, auiCurrentPass + 2, targetCount, false);
      } else {
        Texture* tex = DAT_146541fc0 ? DAT_146541fc0->texture : 0;
        FUN_140aec4b0(&DAT_1461e0900, 3, tex);
      }
      RendererState& s = GetState();
      if (s.state36C != zero) {
        s.dirtyFlags2 |= 8;
        s.state36C = zero;
      }
      if (s.state3AC != 1) {
        s.dirtyFlags2 |= 8;
        s.state3AC = 1;
      }
      RendererState& u = GetState();
      if (u.stateC8 != 5) {
        u.dirtyFlags |= 0x10;
        u.stateC8 = 5;
      }
      RendererState& v = GetState();
      if (v.stateA8 != zero) {
        v.stateA8 = zero;
        v.dirtyFlags |= 4;
      }
    }
    uiCurrentTechniqueID = auiCurrentPass;
  }
  return ok;
}
}   // namespace f4m_142832cb0
