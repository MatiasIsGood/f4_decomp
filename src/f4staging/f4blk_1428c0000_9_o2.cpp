// src/f4staging/f4blk_1428c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x1428c9000
namespace f4m_1428c9000 {
struct Object_1428c9000 {
    char pad00[0x68];
    uint8_t slots[1];  // 68
};

// True when the slot byte at +0x68+index is not 0xff.
bool FUN_1428c9000(void* context, Object_1428c9000* object, uint32_t index)
{
    return object->slots[index] != 0xFF;
}
}   // namespace f4m_1428c9000

// @f4 0x1428c900c
namespace f4m_1428c900c {
// src: RTTI BSReloadShaderI and BSShader
class BSReloadShaderI
{
public:
    virtual void ReloadShaders(bool reload) = 0;
};

// src: reasoned from the shader stages and the size of the BSShader base
template <class Shader>
struct ShaderTable
{
    size_t hashPolicy;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* sentinel;
    void* allocator;
    Shader** entries;
};

namespace BSGraphics
{
    class VertexShader;
    class PixelShader;
    class HullShader;
    class DomainShader;
    class ComputeShader;
}

class BSShader : public NiRefObject, public BSReloadShaderI
{
public:
    virtual ~BSShader();
    virtual void ReloadShaders(bool reload);

    unsigned int shaderType;
    const char* shaderName;
    ShaderTable<BSGraphics::VertexShader> vertexShaders;
    ShaderTable<BSGraphics::PixelShader> pixelShaders;
    ShaderTable<BSGraphics::HullShader> hullShaders;
    ShaderTable<BSGraphics::DomainShader> domainShaders;
    ShaderTable<BSGraphics::ComputeShader> computeShaders;
};

static_assert(sizeof(BSShader) == 0x118, "ImageSpaceEffect base offset");

// src: RTTI ImageSpaceEffect
class ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffect();
};

// src: RTTI BSImagespaceShader
// src: PC_PDB_2019 0x1428c8290
// The ImageSpaceEffect destructor entry forwards to the complete shader.
class BSImagespaceShader : public BSShader, public ImageSpaceEffect
{
public:
    virtual ~BSImagespaceShader();
};

// src: RTTI BSImagespaceShader, ImageSpaceEffect destructor entry
// Only the base adjustment is modeled here. The bases own their cleanup.
BSImagespaceShader::~BSImagespaceShader()
{
}
}   // namespace f4m_1428c900c

// @f4 0x1428c9020
namespace f4m_1428c9020 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_1428c9020(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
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
}   // namespace f4m_1428c9020

// @f4 0x1428c9080
namespace f4m_1428c9080 {
class Renderer_1428c9080 {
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
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk70();
    virtual void Draw(uint32_t pass, uint32_t count, void* item);  // slot 71
};
extern __declspec(thread) Renderer_1428c9080* DAT_146a8cb18;
void FUN_141d1ebb0(void* object, void* item);

// Prepares the item (FUN_141d1ebb0), then draws it once on this thread's renderer (slot 71).
void FUN_1428c9080(void* object, void* item, uint32_t pass)
{
    FUN_141d1ebb0(object, item);
    DAT_146a8cb18->Draw(pass, 1, item);
}
}   // namespace f4m_1428c9080

// @f4 0x1428c9120
namespace f4m_1428c9120 {
struct Result1;
struct Localm18;
class Type_146a8cb18;

struct Result1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Localm18
{
	unsigned __int64 u0;
	char pad08[0x8];
};

class Type_146a8cb18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
};

extern __declspec(thread) unsigned __int64 DAT_146a8cb20;
extern __declspec(thread) Type_146a8cb18* DAT_146a8cb18;
void FUN_141d1ebb0();
Result1* FUN_141d09c20(unsigned __int64, unsigned __int64, unsigned int);

Result1* FUN_1428c9120(void*, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	Localm18 kLocalm18;
	FUN_141d1ebb0();
	Result1* r1 = FUN_141d09c20(DAT_146a8cb20, auiArg1, (unsigned int)auiArg2);
	unsigned __int64 v0 = r1->u0;
	if (v0)
	{
	DAT_146a8cb18->V14(v0, 0, 4, 0, &kLocalm18);
	r1->u8 = kLocalm18.u0;
	}
	return r1;
}
}   // namespace f4m_1428c9120

// @f4 0x1428c9200
namespace f4m_1428c9200 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1428c9200 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1428c9200() throw() {}
};

extern float DAT_1438cb488;

class BSShadowLightBase_FUN_14285a930
{
public:
    BSShadowLightBase_FUN_14285a930() throw();
    virtual void Slot0();
    char pad08[0x190 - 0x8];
    uint32_t field190;                  // 0x190
};

#pragma pack(push, 1)
class BSShadowLight : public BSShadowLightBase_FUN_14285a930
{
public:
    BSShadowLight() throw();
    virtual void Slot0();

    BSTArray_1428c9200<void*> arrayA;   // 0x198
    uint32_t field1b0;                  // 0x1b0
    uint32_t field1b4;                  // 0x1b4
    BSTArray_1428c9200<void*> arrayB;   // 0x1b8
    float field1d0;                     // 0x1d0
    uint8_t field1d4;                   // 0x1d4
    char pad1d5[3];
    uint32_t field1d8;                  // 0x1d8
    uint8_t field1dc;                   // 0x1dc
    char pad1dd[3];
    float field1e0;                     // 0x1e0
    float field1e4;                     // 0x1e4
    uint32_t field1e8;                  // 0x1e8
    uint64_t field1ec;                  // 0x1ec
    uint64_t field1f4;                  // 0x1f4
};
#pragma pack(pop)

BSShadowLight::BSShadowLight() throw() : field1b4(0)
{
    field1d8 = 0;
    field1ec = 0;
    field1f4 = 0;
    field190 = 0;
    field1dc = 0;
    field1b0 = 0xff;
    field1e0 = 1.0f;
    field1e4 = -1.0f;
    field1e8 = 1;
    field1d0 = DAT_1438cb488;
    field1d4 = 0;
}
}   // namespace f4m_1428c9200

// @f4 0x1428c92e0
namespace f4m_1428c92e0 {
void FUN_141b10fc0(BSTArrayBase* base) throw();
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();

// An object shared through a reference count; the second virtual function destroys it.
class CountedObject {
public:
    virtual void Unk00() throw();
    virtual void DeleteThis() throw();

    void DecRef() throw()
    {
        long count = _InterlockedDecrement(&refCount);
        if (IsZero(count)) {
            DeleteThis();
        }
    }

    volatile long refCount;

private:
    static bool IsZero(const long& count) throw() { return count == 0; }
};

// Holds one reference to a counted object.
struct CountedPointer {
    ~CountedPointer() throw()
    {
        if (object) {
            object->DecRef();
        }
    }

    CountedObject* object;
};

struct HeapBlock : BSTArrayHeapAllocator {
    ~HeapBlock() throw() { FUN_141b11250(this); }
};

struct ElementCount : BSTArrayBase {
    ~ElementCount() throw() { FUN_141b10fc0(this); }
};

// An array of counted pointers that lets go of them when it is destroyed.
struct CountedPointerArray : HeapBlock, ElementCount {
    __forceinline ~CountedPointerArray() throw()
    {
        if (data) {
            CountedPointer* items = static_cast<CountedPointer*>(data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~CountedPointer();
            }
            Deallocate();
            size = 0;
        }
    }
};

struct ShadowData;
void FUN_1428c9c20(ShadowData* data) throw();

// Shadow bookkeeping that is torn down by the engine's own code.
struct ShadowData {
    ~ShadowData() throw() { FUN_1428c9c20(this); }

    uint64_t storage[4];
};

class BSLight;
void FUN_14285aac0(BSLight* light) throw();

// src: RTTI
class __declspec(novtable) BSLight {
public:
    virtual ~BSLight() throw() { FUN_14285aac0(this); }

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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
};

// src: RTTI
class BSShadowLight : public BSLight {
public:
    virtual ~BSShadowLight() throw();

    ShadowData shadowData;
    CountedPointerArray shadowMaps;
};

BSShadowLight::~BSShadowLight() throw()
{
}
}   // namespace f4m_1428c92e0

// @f4 0x1428c9390
namespace f4m_1428c9390 {
namespace DirectX {
struct __declspec(align(16)) XMFLOAT4X4A {float m[4][4];};
}
class NiPlane {public:NiPoint3 m_kNormal;float m_fConstant;NiPlane();};
class NiFrustumPlanes {
public:
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes,m_uiBasePlaneStates;
    unsigned int m_Pad[2];
    NiFrustumPlanes():m_uiActivePlanes(0x3f),m_uiBasePlaneStates(0x3f) {}
};
template<class T> class NiPointer {T* ptr;public:NiPointer():ptr(0) {}};
template<class T> class NiRect {public:T left,right,top,bottom;NiRect(T l,T r,T t,T b):left(l),right(r),top(t),bottom(b) {}};
class NiCamera;
class BSShaderAccumulator;
class BSCullingProcess;
namespace BSGraphics {class RenderTargetManager {public:unsigned int QShadowMapArrayDepthStencil();};}
extern BSGraphics::RenderTargetManager DAT_14384fd30;
class BSShadowLight {
public:
    struct ShadowMapData {
        DirectX::XMFLOAT4X4A kProjection;
        NiPointer<NiCamera> spCamera;
        NiPointer<BSShaderAccumulator> spAccumulator;
        int iShadowMap,iShadowMapIndex;
        NiFrustumPlanes kClipPlanes;
        float fUnitsPerTexel;
        int iUnitsPerTexel;
        NiRect<unsigned int> kShadowMapRect;
        BSCullingProcess* pCullingProcess;
        bool bVisible,bClearRenderTarget,bResolveRenderTarget;
        ShadowMapData();
    };
};
// src: PC_PDB_2019 0x1428c9390
BSShadowLight::ShadowMapData::ShadowMapData()
    :fUnitsPerTexel(0),iUnitsPerTexel(0),kShadowMapRect(0,0,0,0),pCullingProcess(0),bVisible(false),bClearRenderTarget(false),bResolveRenderTarget(false) {
    iShadowMap=DAT_14384fd30.QShadowMapArrayDepthStencil();
    iShadowMapIndex=0;
}
}   // namespace f4m_1428c9390

// @f4 0x1428c9460
namespace f4m_1428c9460 {
// src: PC_PDB_2019 0x1428c9460 (function name, parameter name)
// src: PDB 1.10.155 (class, member and method names, layouts)

// src: PDB 1.10.155 (members, virtual slots 0 and 1, DecRefCount); the decremented count in a named local; a private
// stand-in until include/ has it
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

protected:
    unsigned int m_uiRefCount;
};

class BSShaderAccumulator : public NiRefObject
{
};

class BSCullingProcess;

// src: PDB 1.10.155 (member, assignment and its parameter): takes a reference to the new object before it lets go of
// the old one
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* previous = m_pObject;
        if (previous != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: element access, SetSize)
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    bool SetSize(uint32_t auiSize);
};

// src: PDB 1.10.155 (base; the light's own members are not used here)
class BSLight : public NiRefObject
{
private:
    uint8_t unknown010[0x180];
};

// src: PDB 1.10.155 (members, slot 11 SetShadowMapCount and its parameter)
class BSShadowLight : public BSLight
{
public:
    struct ShadowMapData
    {
        uint8_t unknown000[0x48];
        NiPointer<BSShaderAccumulator> spAccumulator;
        uint8_t unknown050[0x78];
        float fUnitsPerTexel;
        uint8_t unknown0cc[0x14];
        BSCullingProcess* pCullingProcess;
        uint8_t unknown0e8[0x1];
        bool bClearRenderTarget;
        bool bResolveRenderTarget;
        uint8_t unknown0eb[0x5];
    };

    virtual void SetShadowMapCount(unsigned int auiMapCount);

protected:
    unsigned int uiShadowMapCount;
    BSTArray<ShadowMapData, BSTArrayHeapAllocator> lShadowMapData;
    uint8_t unknown1b0[0x50];
};

// Sets how many shadow maps the light keeps. Growing the array readies each new map: its texel size, both render
// target flags set, no accumulator and no culling process yet. Shrinking only sizes the array down.
void BSShadowLight::SetShadowMapCount(unsigned int auiMapCount)
{
    if (auiMapCount > uiShadowMapCount)
    {
        lShadowMapData.SetSize(auiMapCount);
        for (unsigned int i = uiShadowMapCount; i < auiMapCount; ++i)
        {
            lShadowMapData[i].fUnitsPerTexel = 0.01f;
            lShadowMapData[i].bClearRenderTarget = true;
            lShadowMapData[i].bResolveRenderTarget = true;
            lShadowMapData[i].spAccumulator = 0;
            lShadowMapData[i].pCullingProcess = 0;
        }
    }
    else if (auiMapCount < uiShadowMapCount)
    {
        lShadowMapData.SetSize(auiMapCount);
    }
    uiShadowMapCount = auiMapCount;
}
}   // namespace f4m_1428c9460

// @f4 0x1428c9800
namespace f4m_1428c9800 {
namespace DirectX {
struct __declspec(align(16)) XMFLOAT4X4A {
  float m[4][4];
};
} // namespace DirectX
class NiFrustum {
public:
  float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
  bool m_bOrtho;
};
class NiCamera {
public:
  char cameraAndTransform[0x160];
  NiFrustum m_kViewFrustum;
};
class NiAVObject : public NiRefObject {};
class NiAccumulator;
class NiLight;
class BSLight : public NiRefObject {
public:
  virtual void SetLight(NiLight *);
  virtual unsigned GetPassExtraParam(unsigned) const;
  virtual void GetProjection(unsigned, DirectX::XMFLOAT4X4A &) const;
  void ComputeProjection(DirectX::XMFLOAT4X4A &, const NiCamera *,
                         const NiFrustum &, bool) const;

private:
  char lightState[0x190 - sizeof(NiRefObject)];
};
class NiAccumulator {};
class BSShaderAccumulator : public NiAccumulator {
public:
  void SetShadowLight(BSLight *);
};
class BSCullingProcess {
public:
  void SetAccumulator(NiAccumulator *);
};
class BSShaderUtil {
public:
  static void RenderScene(NiCamera *, BSShaderAccumulator *, bool);
};
namespace BSGraphics {
enum SetRenderTargetMode { Clear = 0, Restore = 3 };
class Renderer {
public:
  void SetClearColor(float, float, float, float);
  void Flush();
  void RestorePreviousClearColor();
};
class State {
public:
  void SetCameraData(const NiCamera *, bool, float, float);
};
struct DepthStencilTargetProperties {
  unsigned uiWidth, uiHeight;
  char depthProperties[16];
};
struct RenderTargetProperties {
  char state[0x20];
};
class RenderTargetManager {
public:
  RenderTargetProperties pRenderTargetDataA[100];
  DepthStencilTargetProperties pDepthStencilTargetDataA[12];
  void SetCurrentRenderTarget(int, int, SetRenderTargetMode);
  void SetCurrentDepthStencilTarget(int, SetRenderTargetMode, int, bool);
  void SetCurrentViewportForceToRenderTargetDimensions();
};
} // namespace BSGraphics
extern BSGraphics::Renderer DAT_1461e0900;
extern BSGraphics::State DAT_146541ef0;
extern BSGraphics::RenderTargetManager DAT_14384fd30;
template <class T> struct NiRect {
  T m_left, m_right, m_top, m_bottom;
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void Clear() {
    T *entry = static_cast<T *>(data);
    if (entry) {
      unsigned n = size;
      if (n) {
        size_t count = n;
        do {
          entry->~T();
          ++entry;
        } while (--count);
      }
      size = 0;
    }
  }
};
class BSShadowLight : public BSLight {
public:
  virtual bool GetIsShadowLight() const;
  virtual bool GetIsFrustumLight() const;
  virtual bool GetIsParabolicLight() const;
  struct ShadowMapData {
    DirectX::XMFLOAT4X4A kProjection;
    NiCamera *spCamera;
    BSShaderAccumulator *spAccumulator;
    int iShadowMap, iShadowMapIndex;
    char kClipPlanes[0x70];
    float fUnitsPerTexel;
    int iUnitsPerTexel;
    NiRect<unsigned> kShadowMapRect;
    BSCullingProcess *pCullingProcess;
  };
  unsigned uiShadowMapCount;
  BSTArray<ShadowMapData> lShadowMapData;
  unsigned uiMaskIndex;
  unsigned uiAccumulationIndex;
  BSTArray<NiPointer<NiAVObject>> kSceneAccumA;
  void RenderShadowMap(ShadowMapData &aData);
};
// src: PC_PDB_2019 0x1428c9800
void BSShadowLight::RenderShadowMap(ShadowMapData &aData) {
  kSceneAccumA.Clear();
  DAT_1461e0900.SetClearColor(1, 1, 1, 1);
  DAT_146541ef0.SetCameraData(aData.spCamera, false, 0, 1);
  BSGraphics::RenderTargetManager &targets = DAT_14384fd30;
  targets.SetCurrentRenderTarget(0, -1, BSGraphics::Restore);
  targets.SetCurrentDepthStencilTarget(aData.iShadowMap, BSGraphics::Clear,
                                       aData.iShadowMapIndex, false);
  targets.SetCurrentViewportForceToRenderTargetDimensions();
  DAT_1461e0900.Flush();
  aData.pCullingProcess->SetAccumulator(aData.spAccumulator);
  BSShaderUtil::RenderScene(aData.spCamera, aData.spAccumulator, false);
  aData.spAccumulator->SetShadowLight(0);
  aData.pCullingProcess->SetAccumulator(0);
  DAT_1461e0900.RestorePreviousClearColor();
  NiCamera *camera = aData.spCamera;
  NiFrustum kfrustum = camera->m_kViewFrustum;
  if (!GetIsParabolicLight()) {
    const BSGraphics::DepthStencilTargetProperties &props =
        targets.pDepthStencilTargetDataA[aData.iShadowMap];
    const NiRect<unsigned> &rect = aData.kShadowMapRect;
    unsigned surfaceWidth = props.uiWidth;
    unsigned viewWidth = rect.m_right - rect.m_left;
    float surfaceHeight = float(props.uiHeight);
    float height = (surfaceHeight / float(rect.m_top - rect.m_bottom)) *
                   (kfrustum.m_fTop - kfrustum.m_fBottom);
    float originalWidth = kfrustum.m_fRight - kfrustum.m_fLeft;
    float bottom = kfrustum.m_fBottom - rect.m_bottom * height / surfaceHeight;
    float width = (float(surfaceWidth) / float(viewWidth)) * originalWidth;
    kfrustum.m_fBottom = bottom;
    kfrustum.m_fTop = bottom + height;
    kfrustum.m_fRight = kfrustum.m_fLeft + width;
  }
  ComputeProjection(aData.kProjection, camera, kfrustum, GetIsParabolicLight());
}
}   // namespace f4m_1428c9800

// @f4 0x1428c9a90
namespace f4m_1428c9a90 {
struct Obj {
    char m_pad_0x0[0x1dc];
    unsigned char m_value;
};

void FUN_1428c9a90(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1428c9a90

// @f4 0x1428c9aa0
namespace f4m_1428c9aa0 {
uint32_t FUN_1428c9aa0(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x1dc);
}
}   // namespace f4m_1428c9aa0

// @f4 0x1428c9ab0
namespace f4m_1428c9ab0 {
void FUN_1428c9ab0(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x1e0) = value;
}
}   // namespace f4m_1428c9ab0

// @f4 0x1428c9ac0
namespace f4m_1428c9ac0 {
float FUN_1428c9ac0(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x1e0);
}
}   // namespace f4m_1428c9ac0

// @f4 0x1428c9ad0
namespace f4m_1428c9ad0 {
void FUN_1428c9ad0(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x1e4) = value;
}
}   // namespace f4m_1428c9ad0

// @f4 0x1428c9ae0
namespace f4m_1428c9ae0 {
float FUN_1428c9ae0(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x1e4);
}
}   // namespace f4m_1428c9ae0

// @f4 0x1428c9af0
namespace f4m_1428c9af0 {
struct Obj {
    char m_pad_0x0[0x1e8];
    int m_value;
};

void FUN_1428c9af0(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1428c9af0

// @f4 0x1428c9b00
namespace f4m_1428c9b00 {
struct Obj {
    char m_pad_0x0[0x1e8];
    int m_value;
};

int FUN_1428c9b00(Obj* self) { return self->m_value; }
}   // namespace f4m_1428c9b00

// @f4 0x1428c9b10
namespace f4m_1428c9b10 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1428c9b10(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1428c9b10

// @f4 0x1428c9b20
namespace f4m_1428c9b20 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1428c9b20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428c9b20

// @f4 0x1428c9bb0
namespace f4m_1428c9bb0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1428c9bb0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428c9bb0

// @f4 0x1428c9bd0
namespace f4m_1428c9bd0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1428c9bd0(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428c9bd0

// @f4 0x1428c9c00
namespace f4m_1428c9c00 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1428c9c00(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1428c9c00

// @f4 0x1428c9c20
namespace f4m_1428c9c20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object3
{
    Object5* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void FUN_141b10fc0(void*);
void FUN_141b111f0(Object*);
void FUN_141b11250(Object*);

void FUN_1428c9c20(Object* apArg1)
{
    Object3* value11 = (Object3*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object3* value9 = (Object3*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = &apArg1->m0->m40;
            int value2 = apArg1->m10;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m8 != 0)
                {
                    Object4* value5 = cur->m8;
                    long count0 = _InterlockedDecrement((long*)&cur->m8->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                if (cur->m0 != 0)
                {
                    Object5* value7 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m8) == 0)
                    {
                        value7->vf1();
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0xf0);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value9 = cur;
        }
        FUN_141b111f0(apArg1);
        apArg1->m10 = 0;
        value11 = value9;
    }
    FUN_141b10fc0(&apArg1->m10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_1428c9c20

// @f4 0x1428c9cb0
namespace f4m_1428c9cb0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Owner of two reference-counted pointers at +0x40 and +0x48; what lies before them is not read here.
struct PairReleaseOwner
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	void* m_unk10;  // 10
	void* m_unk18;  // 18
	void* m_unk20;  // 20
	void* m_unk28;  // 28
	void* m_unk30;  // 30
	void* m_unk38;  // 38
	NiPointer<NiRefObject> m_object40;  // 40
	NiPointer<NiRefObject> m_object48;  // 48

	void FUN_1428c9cb0();
};

// Releases the pointers at +0x48 and +0x40, last to first: a teardown of the two members.
void PairReleaseOwner::FUN_1428c9cb0()
{
	m_object48.Release();
	m_object40.Release();
}
}   // namespace f4m_1428c9cb0

// @f4 0x1428c9d00
namespace f4m_1428c9d00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_1428c92e0(void*, int);

void* FUN_1428c9d00(void* apArg1, int apArg2)
{
    FUN_1428c92e0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_1428c9d00

// @f4 0x1428c9d60
namespace f4m_1428c9d60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x40];
    Object3* m40; // +0x40
    Object2* m48; // +0x48
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1428c9d60(Object* apArg1, int apArg2)
{
    if (apArg1->m48 != 0)
    {
        Object2* value = apArg1->m48;
        long count0 = _InterlockedDecrement((long*)&apArg1->m48->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m40 != 0)
    {
        Object3* value2 = apArg1->m40;
        if (_InterlockedDecrement((long*)&apArg1->m40->m8) == 0)
        {
            value2->vf1();
        }
    }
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
}   // namespace f4m_1428c9d60

// @f4 0x1428c9f70
namespace f4m_1428c9f70 {
class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
};

template<class T>
class NiPointer {
public:
    ~NiPointer() throw() {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis();
    }
private:
    T* ptr;
};

class BSShadowLight {
public:
    struct ShadowMapData {
        unsigned char beforeReferences[0x40];
        NiPointer<NiRefObject> firstReference;
        NiPointer<NiRefObject> secondReference;
        unsigned char afterReferences[0xa0];
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x1428c9f70
void BSTArray<BSShadowLight::ShadowMapData, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    BSShadowLight::ShadowMapData* next = static_cast<BSShadowLight::ShadowMapData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~ShadowMapData();
}
}   // namespace f4m_1428c9f70

// @f4 0x1428c9fe0
namespace f4m_1428c9fe0 {
class BSShadowLight;

bool FUN_1428c9fe0(const BSShadowLight*)
{
    return false;
}
}   // namespace f4m_1428c9fe0

// @f4 0x1428c9ff0
namespace f4m_1428c9ff0 {
class BSShadowLight;

bool FUN_1428c9ff0(const BSShadowLight*)
{
    return false;
}
}   // namespace f4m_1428c9ff0
