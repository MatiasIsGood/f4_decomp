// src/f4staging/f4blk_142810000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>

// @f4 0x1428192e0
namespace f4m_1428192e0 {
class NiPoint2 {
public:
    float x;
    float y;
};

class NiColorA {
public:
    float r;
    float g;
    float b;
    float a;
};

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (lCount == 0) {
            DeleteThis();
        }
    }

    uint32_t m_uiRefCount;
};

// src: RTTI (BSTriShape)
class BSTriShape : public NiRefObject {
};

// A smart pointer that holds a reference.
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

namespace BSGraphics {
    namespace Utility {
        BSTriShape* CreateTriShape(unsigned int auiNumTris, uint16_t* apIndices, unsigned int auiNumVerts,
            NiPoint3* apPos, NiPoint2* apTexCoord0, NiColorA* apColor, NiPoint3* apNormal, NiPoint3* apTangent,
            NiPoint3* apBitangent, NiColorA* apA, NiColorA* apB, uint8_t* apC, NiColorA* apD, NiColorA* apE,
            float* apF, bool abG);
    }
}

// The thread's memory context id.
extern __declspec(thread) unsigned int DAT_146a8c9c0;

// The lens flare quad.
extern NiPointer<BSTriShape> DAT_146722c18;

// Sets the thread's memory context id for the scope and restores it after.
class MemoryContextScope {
public:
    MemoryContextScope(unsigned int auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiSaved; }

    unsigned int uiSaved;
};

class BSImagespaceShaderLensFlare {
public:
    static void InitLensFlare();
};

// Builds the full-screen quad the lens flare is drawn on.
// src: PC_PDB_2019 0x1428192e0
void BSImagespaceShaderLensFlare::InitLensFlare()
{
    MemoryContextScope scope(0x1f);
    NiPoint3 pos[4] = {
        { -1.0f, 1.0f, 0.0f },
        { 1.0f, 1.0f, 0.0f },
        { 1.0f, -1.0f, 0.0f },
        { -1.0f, -1.0f, 0.0f },
    };
    NiPoint2 texcoord0[4] = {
        { 0.0f, 0.0f },
        { 1.0f, 0.0f },
        { 1.0f, 1.0f },
        { 0.0f, 1.0f },
    };
    uint16_t pindices[6] = { 0, 1, 2, 0, 2, 3 };
    DAT_146722c18 = BSGraphics::Utility::CreateTriShape(2, pindices, 4, pos, texcoord0, nullptr, nullptr, nullptr,
        nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, false);
}
}   // namespace f4m_1428192e0

// @f4 0x142819b10
namespace f4m_142819b10 {
struct FlareTexture {
  virtual ~FlareTexture();
  virtual void DeleteThis();
  long references;
};
struct TextureRef {
  FlareTexture *texture;
  TextureRef(const TextureRef &other) : texture(other.texture) {
    if (texture)
      _InterlockedIncrement(&texture->references);
  }
  ~TextureRef() {
    FlareTexture *held = texture;
    if (held) {
      long count = _InterlockedDecrement(&held->references);
      if (!count)
        held->DeleteThis();
    }
  }
};
struct FlareSprite {
  float red, green, blue, width, height, position, falloff, brightness;
  unsigned flags;
};
struct ShaderTextureSlot {
  FlareTexture *texture;
};
struct ShaderInputs {
  char bindings[0x240 - 0x118];
};
struct ShaderConstants {
  char values[0x30];
};
struct FlareDepth {
  float parameters[7], bias;
};
struct LensFlareShader {
  char shader[0x118];
  ShaderInputs inputs;
  ShaderConstants constants;
  FlareDepth *depth;
  char state[0x2f8 - 0x278];
  ShaderTextureSlot slot;
  char flareState[0x348 - 0x300];
  float rotation, visibility;
};
struct FlareVector {
  float x, y, z, w;
};
extern void FUN_1428cd980(ShaderTextureSlot *, FlareTexture *);
extern void FUN_1428cf2d0(ShaderInputs *, unsigned, ShaderTextureSlot *,
                          unsigned);
extern void FUN_14282c3e0(ShaderConstants *, unsigned, float, float, float,
                          float);
extern void FUN_14282c460(ShaderConstants *, unsigned, float, float, float,
                          float);
extern void FUN_14282c420(ShaderConstants *, unsigned, const FlareVector &);
extern unsigned DAT_146541f68, DAT_146541f6c, DAT_146722be8;
extern float DAT_146722d30, DAT_146722d34, DAT_146722d38;
extern float DAT_146722d40, DAT_146722d44, DAT_146722d48, DAT_1438c7a14;
extern FlareVector DAT_1438c7a20[4][4];

void FUN_142819b10(LensFlareShader *shader, const FlareSprite &sprite,
                   TextureRef texture, bool tinted, int element,
                   unsigned mode) {
  FUN_1428cd980(&shader->slot, texture.texture);
  FUN_1428cf2d0(&shader->inputs, 1, &shader->slot, 2);
  shader->depth->bias = 1.0f - sprite.position * 2.0f;
  float angle = sprite.flags & 1 ? shader->rotation : 0.0f;
  float sine = sinf(angle), cosine = cosf(angle);
  float w = sprite.width, h = sprite.height;
  float inverse = 1.0f / (float(DAT_146541f68) / float(DAT_146541f6c));
  FlareVector transform;
  transform.x = w * cosine;
  transform.y = w * sine;
  transform.z = h * sine;
  transform.w = h * cosine;
  transform.x *= inverse;
  transform.z = -(transform.z * inverse);
  FUN_14282c3e0(&shader->constants, 0, transform.x, transform.y, transform.z,
                transform.w);
  float gain = powf(shader->visibility, powf(255.0f, sprite.falloff) - 1.0f);
  float red, green, blue;
  if (tinted) {
    blue = DAT_146722d38;
    green = DAT_146722d34;
    red = DAT_146722d30;
  } else {
    blue = 1.0f;
    green = 1.0f;
    red = 1.0f;
  }
  float redOut = sprite.brightness * sprite.red * gain * DAT_1438c7a14 * red *
                 DAT_146722d40;
  float greenOut = sprite.brightness * sprite.green * gain * DAT_1438c7a14 *
                   green * DAT_146722d44;
  float blueOut = sprite.brightness * sprite.blue * gain * DAT_1438c7a14 *
                  blue * DAT_146722d48;
  FUN_14282c460(&shader->constants, 0, redOut, greenOut, blueOut,
                sprite.flags & 2 ? 1.0f : 0.0f);
  FUN_14282c460(&shader->constants, 1, float(mode), 0, 0, 0);
  int level = element - 1;
  int upper = level < 3 ? level : 3;
  int index = upper < 0 ? 0 : upper;
  FUN_14282c420(&shader->constants, 2, DAT_1438c7a20[index][DAT_146722be8]);
}
}   // namespace f4m_142819b10
