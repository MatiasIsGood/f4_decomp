// src/f4staging/f4blk_1428c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1428c0130
namespace f4m_1428c0130 {
struct NiObject {
  virtual ~NiObject();
  virtual void DeleteThis();
  long references;

  unsigned retain() { return _InterlockedIncrement(&references); }
  unsigned release() {
    unsigned n = _InterlockedDecrement(&references);
    if (!n)
      DeleteThis();
    return n;
  }
};

struct GeometrySource {
  virtual ~GeometrySource();
  virtual void query1();
  virtual void query2();
  virtual void query3();
  virtual void query4();
  virtual void query5();
  virtual void query6();
  virtual void query7();
  virtual NiObject *getGeometry();
};
struct GeneratedMesh : NiObject {
  char sceneData[0x118];
  GeometrySource **sources;
};

struct GeometryPtr {
  NiObject *value;
  void operator=(NiObject *next) {
    NiObject *old = value;
    if (old != next) {
      if (next)
        next->retain();
      value = next;
      if (old)
        old->release();
    }
  }
};
struct BSDFLightShader {
  struct Header {
    void initialize();
    const void *methods;
    unsigned long long baseState;
    const void *interfaceMethods;
    unsigned type;
    char programState[0x104];
  } header;
  GeometryPtr quad, sphere, cone, lightVolume;
};
struct NiPoint2 {
  float u, v;
};
struct NiColorA {
  float r, g, b, a;
};
extern const unsigned char DAT_14309c8a8[], DAT_14309c918[];
extern BSDFLightShader *DAT_1467331f8;
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern unsigned DAT_1438cafc0, DAT_1438cafa8, DAT_1438caf98, DAT_1438caf9c;
extern const NiColorA DAT_143848cb0;
extern void FUN_142890c10(BSDFLightShader::Header *, const char *);
extern NiObject *FUN_141d26960(unsigned, const unsigned short *, unsigned,
                               const NiPoint3 *, const NiPoint2 *, void *,
                               void *, void *, void *, void *, void *, void *,
                               void *, void *, void *, bool);
extern GeneratedMesh *FUN_14281d300(float, NiColorA, NiColorA, unsigned,
                                    unsigned);
extern NiObject *FUN_14281e610(float, NiColorA);
extern NiObject *FUN_14281f9c0();

struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned c) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
  void restore() { DAT_146a8c9c0 = saved; }
};
inline void BSDFLightShader::Header::initialize() {
  FUN_142890c10(this, "DFLight");
  methods = DAT_14309c8a8;
  interfaceMethods = DAT_14309c918;
}
BSDFLightShader *FUN_1428c0130(BSDFLightShader *shader) {
  shader->header.initialize();
  shader->quad.value = 0;
  shader->sphere.value = 0;
  shader->cone.value = 0;
  shader->lightVolume.value = 0;
  MemoryContext context(26);
  shader->header.type = 4;
  DAT_1467331f8 = shader;
  NiPoint3 vertices[4] = {{-1, 1, 0}, {-1, -1, 0}, {1, -1, 0}, {1, 1, 0}};
  NiPoint2 uv[4] = {{0, 0}, {0, 1}, {1, 1}, {1, 0}};
  unsigned short indices[6] = {0, 1, 2, 0, 2, 3};
  shader->quad = FUN_141d26960(2, indices, 4, vertices, uv, 0, 0, 0, 0, 0, 0, 0,
                               0, 0, 0, false);
  GeneratedMesh *mesh =
      FUN_14281d300(1.22077f, DAT_143848cb0, DAT_143848cb0, 18, 18);
  if (mesh)
    mesh->retain();
  shader->sphere = (*mesh->sources)->getGeometry();
  mesh->release();
  shader->cone = FUN_14281e610(1.22077f, DAT_143848cb0);
  shader->lightVolume = FUN_14281f9c0();
  context.restore();
  DAT_1438caf98 = DAT_1438cafc0 < 5 ? DAT_1438cafc0 : 5;
  DAT_1438caf9c = DAT_1438cafa8 < 3 ? DAT_1438cafa8 : 3;
  return shader;
}
}   // namespace f4m_1428c0130

// @f4 0x1428c0430
namespace f4m_1428c0430 {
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

// src: RTTI (??_7BSDFLightShader@@6B@ at DAT_14309c8a8 and ??_7BSDFLightShader@@6BBSReloadShaderI@@@ at DAT_14309c918,
// the two vtables this teardown installs).
extern const void* DAT_14309c8a8;
extern const void* DAT_14309c918;

struct BSDFLightShader;

// The shader's single instance, cleared when it is torn down.
extern BSDFLightShader* DAT_1467331f8;

// A BSDFLightShader: the shader base part (torn down by FUN_142890d10) with the reload-shader interface's vtable at
// +0x10, up to +0x120, then four reference-counted pointers of its own.
struct BSDFLightShader
{
	const void* m_vtable;        // 000
	uint64_t    unk008;          // 008
	const void* m_reloadVtable;  // 010
	uint64_t unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050;  // 018-057
	uint64_t unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090;  // 058-097
	uint64_t unk098, unk0A0, unk0A8, unk0B0, unk0B8, unk0C0, unk0C8, unk0D0;  // 098-0D7
	uint64_t unk0D8, unk0E0, unk0E8, unk0F0, unk0F8, unk100, unk108, unk110;  // 0D8-117
	uint64_t unk118;                                                          // 118-11F
	NiPointer<NiRefObject> m_object120;  // 120
	NiPointer<NiRefObject> m_object128;  // 128
	NiPointer<NiRefObject> m_object130;  // 130
	NiPointer<NiRefObject> m_object138;  // 138

	void* FUN_1428c0430();
	void* FUN_142890d10();
};

// The destructor written out: installs the class's two vtables, clears the single instance, releases the pointers at
// +0x138, +0x130, +0x128 and +0x120, then the base part's teardown.
void* BSDFLightShader::FUN_1428c0430()
{
	m_vtable = &DAT_14309c8a8;
	m_reloadVtable = &DAT_14309c918;
	DAT_1467331f8 = 0;
	m_object138.Release();
	m_object130.Release();
	m_object128.Release();
	m_object120.Release();
	return FUN_142890d10();
}
}   // namespace f4m_1428c0430

// @f4 0x1428c04e0
namespace f4m_1428c04e0 {
// Shader virtual function slot 3: render state setup for a technique,
// then runs the shared technique setup.

struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

// Render state block of a renderer context; the word at +0 records which states changed.
struct RenderStateBlock {
    uint32_t& Dirty() { return RenderField<uint32_t>(this, 0); }
    uint32_t& DirtyViews() { return RenderField<uint32_t>(this, 0x14); }
    uint8_t& ViewSlotSet() { return RenderField<uint8_t>(this, 0x28); }
    uint8_t& AlphaToCoverage() { return RenderField<uint8_t>(this, 0x2a); }
    uint32_t& StencilMode() { return RenderField<uint32_t>(this, 0xc4); }
    uint32_t& DepthMode() { return RenderField<uint32_t>(this, 0xd0); }
    uint32_t& ModeC0() { return RenderField<uint32_t>(this, 0xc0); }
    uint32_t& ModeC8() { return RenderField<uint32_t>(this, 0xc8); }
    uint32_t& ModeBc() { return RenderField<uint32_t>(this, 0xbc); }
    uint32_t& BlendMode() { return RenderField<uint32_t>(this, 0xa8); }
    void*& View(uint32_t slot) { return RenderField<void*>(this, 0x3e0 + slot * sizeof(void*)); }

    void ClearView(uint32_t slot)
    {
        if (View(slot) != 0) {
            DirtyViews() |= 1u << slot;
            View(slot) = 0;
        }
    }

    void SetDepthMode(uint32_t mode)
    {
        if (DepthMode() != mode) {
            Dirty() |= 0x10;
            DepthMode() = mode;
        }
    }
};

extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;

static inline RenderStateBlock& StateOf(RenderContext* current)
{
    const size_t stateOffset = 0x1b70;
    if (current)
        return RenderField<RenderStateBlock>(current, stateOffset);
    return RenderField<RenderStateBlock>(DAT_1461ddc68, stateOffset);
}

struct BSDFLightShader {
    uint32_t& Flags() { return RenderField<uint32_t>(this, 0x118); }
    void FUN_1428c04e0(uint32_t technique);
};

void FUN_142892020(BSDFLightShader* shader);

void BSDFLightShader::FUN_1428c04e0(uint32_t technique)
{
    uint32_t flags = Flags();
    if (!((flags >> 8) & 1) && !(flags & 1) && !(flags & 2) && flags != 0x20000) {
        StateOf(DAT_146a8cb20).SetDepthMode(1);
        {
            RenderStateBlock& state = StateOf(DAT_146a8cb20);
            if (state.BlendMode() != 3) {
                state.Dirty() |= 4;
                state.BlendMode() = 3;
            }
        }
        {
            RenderStateBlock& state = StateOf(DAT_146a8cb20);
            if (state.ModeBc() != 1) {
                state.Dirty() |= 8;
                state.ModeBc() = 1;
            }
        }
    }
    StateOf(DAT_146a8cb20).ClearView(4);
    StateOf(DAT_146a8cb20).ClearView(0);
    StateOf(DAT_146a8cb20).ClearView(2);
    StateOf(DAT_146a8cb20).ClearView(1);
    StateOf(DAT_146a8cb20).ClearView(3);
    FUN_142892020(this);
}
}   // namespace f4m_1428c04e0

// @f4 0x1428c06a0
namespace f4m_1428c06a0 {
class BSDFLightShader {
public:
    bool SetupTechnique(uint32_t technique);
};

class RenderContext;

struct ActiveTechnique {
    uint32_t technique;
    uint32_t passIndex;
};

extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;

uint32_t FUN_1428dbfb0(uint32_t technique);
uint32_t FUN_1428dbfc0(uint32_t technique);
bool FUN_142891db0(BSDFLightShader* shader, uint32_t vertexTechnique, uint32_t geometryTechnique,
                   uint32_t hullTechnique, uint32_t pixelTechnique);

// src: RTTI (owning class); reasoned name from selecting shaders and recording the active technique.
bool BSDFLightShader::SetupTechnique(uint32_t technique)
{
    const uint32_t vertexTechnique = FUN_1428dbfb0(technique);
    const uint32_t pixelTechnique = FUN_1428dbfc0(technique);
    const bool configured = FUN_142891db0(this, vertexTechnique, 0, 0, pixelTechnique);
    if (configured) {
        ActiveTechnique* activeTechnique = reinterpret_cast<ActiveTechnique*>(
            reinterpret_cast<unsigned char*>(this) + 0x118);
        activeTechnique->technique = technique;
        activeTechnique->passIndex = 0;

        const uint32_t techniqueKeepsRenderMode = 1u << 8;
        if ((technique & techniqueKeepsRenderMode) == 0) {
            RenderContext* context = DAT_146a8cb20;
            unsigned char* state;
            if (context) {
                state = reinterpret_cast<unsigned char*>(context) + 0x1b70;
            } else {
                state = reinterpret_cast<unsigned char*>(DAT_1461ddc68) + 0x1b70;
            }
            uint32_t& dirtyFlags = *reinterpret_cast<uint32_t*>(state);
            uint32_t& renderMode = *reinterpret_cast<uint32_t*>(state + 0xd0);
            const uint32_t requiredRenderMode = 2;
            const uint32_t renderModeDirtyBit = 0x10;
            if (renderMode != requiredRenderMode) {
                dirtyFlags |= renderModeDirtyBit;
                renderMode = requiredRenderMode;
            }
        }
    }
    return configured;
}
}   // namespace f4m_1428c06a0

// @f4 0x1428c0760
namespace f4m_1428c0760 {
class BSShaderMaterial;

class BSDFLightShader {
public:
    virtual void SetupMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSDFLightShader::SetupMaterial(const BSShaderMaterial* material)
{
}
}   // namespace f4m_1428c0760

// @f4 0x1428c0770
namespace f4m_1428c0770 {
class BSShaderMaterial;

class BSDFLightShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSDFLightShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace f4m_1428c0770
