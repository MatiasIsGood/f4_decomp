// src/f4staging/f4blk_140ae0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x140ae97e0
namespace f4m_140ae97e0 {
class NiCamera;
class ShadowSceneNode;
class BSShaderAccumulator;
class NiAVObject;

struct NiPoint3Raw
{
    float x, y, z;
};

struct BSGeometryPassEntry
{
    void* pad00;
    void* pad08;
    void* pPass;
    void* pad18;
};

class BSRenderPassOwner
{
public:
    uint8_t pad000[0x168];
    struct PassArray
    {
        BSGeometryPassEntry* data;
        uint32_t capacity;
        uint32_t pad;
        uint32_t size;
        BSGeometryPassEntry* begin() { return !size ? 0 : data; }
        BSGeometryPassEntry* end() { return !size ? 0 : data + size; }
    } Passes;
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void* GetRTTI();
    virtual void* IsNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual BSRenderPassOwner* IsGeometry();

    bool QAppCulledFlag() const { return (uint32_t)(m_uFlags >> 14) & 1; }

    uint8_t pad008[0x100];
    uint64_t m_uFlags;
};

class NiCamera
{
public:
    uint8_t pad000[0xa0];
    NiPoint3Raw m_kWorldTranslate;
};

class BSShaderAccumulator
{
public:
    uint8_t pad000[0x558];
    ShadowSceneNode* pActiveShadowSceneNode;
    uint32_t uiRenderMode;
    uint32_t pad564;
    uint8_t pad568[8];
    NiPoint3Raw kEyePosition;
};

template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

extern float DAT_142c48d60;
extern float DAT_146721cdc;
extern bool DAT_146721bc8;
extern float DAT_146721bcc;
extern uint8_t DAT_146541ef0;
extern uint8_t DAT_14384fd30;
extern uint8_t DAT_1461e0900;

void FUN_1427d6190(int index, ShadowSceneNode* node);
void FUN_141d215c0(void* state, const NiCamera* camera, bool immediate, float nearPlane, float farPlane);
void FUN_1427d7000(BSShaderAccumulator* accumulator);
void FUN_141d31940(void* manager, int target, int mode, int slice, bool clear);
void FUN_1428201d0(NiAVObject* object);
void FUN_141d11da0(void* context);

namespace Interface3D
{
    class Renderer;
}

struct DrawPassFunctor
{
    Interface3D::Renderer* pRenderer;
    bool operator()(void* pass) const;
};

__declspec(noalias) bool FUN_140aea750(const DrawPassFunctor* functor, void* pass);

inline bool DrawPassFunctor::operator()(void* pass) const
{
    return FUN_140aea750(this, pass);
}

namespace Interface3D
{
    class Renderer
    {
    public:
        void DrawModel(NiAVObject* apRoot, ShadowSceneNode* apSSN, NiCamera* apCamera, unsigned int auiTarget, bool a, bool b, bool c);
        void DrawModelForward(NiAVObject* apRoot, ShadowSceneNode* apSSN, NiCamera* apCamera, unsigned int auiTarget);

        uint8_t pad000[0x48];
        float OpacityAlpha;
        bool bEnabled;
        bool _Offscreen3DEnabled;
        bool bHideScreenWhenDisabled;
        bool bUsePremultAlpha;
        uint8_t pad050[0x18];
        uint32_t omsize;
        uint32_t screenmode;
        uint32_t eMenuBlend;
        uint8_t pad074[0x12c];
        NiPointer<BSShaderAccumulator> spAccum;
    };
}

// src: PC_PDB_2019 0x140ae97e0
void Interface3D::Renderer::DrawModelForward(NiAVObject* apRoot, ShadowSceneNode* apSSN, NiCamera* apCamera, unsigned int auiTarget)
{
    FUN_1427d6190(4, apSSN);

    BSRenderPassOwner* pGeom = 0;
    if (apRoot->QAppCulledFlag())
        pGeom = apRoot->IsGeometry();

    if (pGeom)
    {
        float fBlend = 0.0f;
        float fOne = DAT_142c48d60;
        FUN_141d215c0(&DAT_146541ef0, apCamera, false, fBlend, fOne);
        if (eMenuBlend != 0)
            fBlend = fOne;
        DAT_146721cdc = fBlend;
        DAT_146721bc8 = bUsePremultAlpha;
        DAT_146721bcc = OpacityAlpha;

        FUN_1427d7000(spAccum);
        DrawPassFunctor functor = { this };
        spAccum->pActiveShadowSceneNode = apSSN;
        spAccum->kEyePosition = apCamera->m_kWorldTranslate;
        spAccum->uiRenderMode = 0;

        for (BSGeometryPassEntry& entry : pGeom->Passes) { if (!functor(entry.pPass)) break; }


        if (omsize == 0)
            FUN_141d31940(&DAT_14384fd30, 3, 3, 0, false);
        FUN_1428201d0(apRoot);
        FUN_141d11da0(&DAT_1461e0900);
    }
    else
    {
        DrawModel(apRoot, apSSN, apCamera, auiTarget, true, true, false);
    }
}
}   // namespace f4m_140ae97e0

// @f4 0x140ae9b20
namespace f4m_140ae9b20 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, size_t aSize, unsigned auiAlignment, bool abAlignmentRequired);
extern const float DAT_14377c6f8;  // degrees to radians

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};
template <class T> struct NiRect {
  T left, right, top, bottom;
  NiRect() {}
  NiRect(T fLeft, T fRight, T fTop, T fBottom) : left(fLeft), right(fRight), top(fTop), bottom(fBottom) {}
};
class NiFrustum {
public:
  float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
  bool m_bOrtho;
};
extern void FUN_141bae200(NiFrustum *self, bool bOrtho);

class NiUpdateData {
public:
  float fTime;
  void *pCamera;
  unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
  NiUpdateData() : fTime(0), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
};

class NiAVObject {
public:
  virtual ~NiAVObject();
  static void *operator new(size_t size) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), size, 16, true);
  }
  char pad08[0x120 - 8];
};
extern void FUN_141ba3be0(NiAVObject *self, NiUpdateData &arData);

class NiCamera : public NiAVObject {
public:
  NiCamera() throw();
  float m_aafWorldToCam[4][4];
  NiFrustum m_kViewFrustum;
  float m_fMinNearPlaneDist;
  float m_fMaxFarNearRatio;
  NiRect<float> m_kPort;
  float m_fLODAdjust;
  void SetViewPort(const NiRect<float> &kPort) { m_kPort = kPort; }
  char pad198[0x1a0 - 0x198];
};
extern void FUN_141bac520(NiCamera *self, const NiFrustum &kFrustum);
extern bool FUN_141bac740(NiCamera *self, const NiPoint3 &kWorldPt, const NiPoint3 &kWorldUp);

namespace Interface3D {
class Renderer {
  NiCamera *SetupCamera(float afFOV, float afAspect, float aNear, float aFar);
};

// src: PC_PDB_2019 0x140ae9b20
NiCamera *Renderer::SetupCamera(float afFOV, float afAspect, float aNear, float aFar) {
  NiCamera *pCamera = new NiCamera;
  pCamera->SetViewPort(NiRect<float>(0.0f, 1.0f, 1.0f, 0.0f));
  NiFrustum fr;
  FUN_141bae200(&fr, false);
  fr.m_fNear = aNear;
  fr.m_fFar = aFar;
  pCamera->m_fMaxFarNearRatio = aFar / aNear;
  float u = tanf(DAT_14377c6f8 * afFOV * 0.15f);
  fr.m_bOrtho = false;
  fr.m_fLeft = -(u * afAspect);
  fr.m_fRight = u * afAspect;
  fr.m_fBottom = -u;
  fr.m_fTop = u;
  FUN_141bac520(pCamera, fr);
  FUN_141bac740(pCamera, NiPoint3(0.0f, 1.0f, 0.0f), NiPoint3(0.0f, 0.0f, 1.0f));
  pCamera->m_fMinNearPlaneDist = 1.0f;
  NiUpdateData kData;
  FUN_141ba3be0(pCamera, kData);
  pCamera->m_fLODAdjust = 0.0f;
  return pCamera;
}
}
}   // namespace f4m_140ae9b20

// @f4 0x140ae9cd0
namespace f4m_140ae9cd0 {
// An empty tag object.
struct Tag140ae9cd0 {
};
void FUN_140aeb4f0(void* b, const Tag140ae9cd0& tag);

void FUN_140ae9cd0(void* unused, void* b)
{
    FUN_140aeb4f0(b, Tag140ae9cd0());
}
}   // namespace f4m_140ae9cd0

// @f4 0x140ae9d00
namespace f4m_140ae9d00 {
struct ModeOwner
{
    const void* const* vtable;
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
    uint32_t state;
    uint32_t unk64;
    uint32_t kind;
    uint32_t unk6c;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    void* target;
    bool targetActive;
    uint8_t unkB9;
    uint16_t unkBA;
    uint32_t unkBC;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint32_t secondaryID;
    uint32_t primaryID;

    uint32_t SelectID(uint32_t id, uint32_t idleDefault) const
    {
        uint32_t result = id;
        if (result == 0xFFFFFFFF)
        {
            if (state - 2 <= 1)
                result = 0x3f;
            else
            {
                switch (kind)
                {
                case 0:
                    result = idleDefault;
                    break;
                case 1:
                    result = 0x3f;
                    break;
                case 2:
                    result = 0x40;
                    break;
                }
            }
        }
        return result;
    }

    uint32_t FUN_140ae9d00() const;
};

uint32_t ModeOwner::FUN_140ae9d00() const
{
    uint32_t result = primaryID;
    if (state == 0 || (target && targetActive))
        result = SelectID(secondaryID, 0x3c);
    else if (result == 0xFFFFFFFF)
    {
        if (state - 2 <= 1)
            result = 0x3f;
        else
        {
            switch (kind)
            {
            case 0:
                result = 0x3d;
                break;
            case 1:
                result = 0x3f;
                break;
            case 2:
                result = 0x40;
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_140ae9d00

// @f4 0x140ae9da0
namespace f4m_140ae9da0 {
// src: reasoned name. An object with a mode at +0x60, a style at +0x68 and an override at +0x1c0 (-1 for none).
struct ModeStyleChoice {
    char unk000[0x60];
    int32_t mode;      // 60
    char unk064[4];
    int32_t style;     // 68
    char unk06C[0x154];
    int32_t override;  // 1C0
};

// src: reasoned name. The override when set; else 0x3f for modes 2 and 3, else by style (0x3c, 0x3f, 0x40, or -1).
int32_t FUN_140ae9da0(const ModeStyleChoice* choice)
{
    int32_t result = choice->override;
    if (result == -1) {
        switch (choice->mode) {
        case 2:
        case 3:
            result = 0x3f;
            break;
        default:
            switch (choice->style) {
            case 0:
                result = 0x3c;
                break;
            case 1:
                result = 0x3f;
                break;
            case 2:
                result = 0x40;
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_140ae9da0

// @f4 0x140ae9de0
namespace f4m_140ae9de0 {
// src: reasoned name. An object with three candidates and a selector byte at +0x58.
struct ThreeWayChoice {
    char unk000[0x58];
    bool second;              // 58
    char unk059[0x14f];
    void* forSpecial;         // 1A8
    void* normal;             // 1B0
    void* alternate;          // 1B8
};

// src: reasoned name. The candidate for kinds 0x3c and 0x3d; otherwise the alternate when the selector is set, else
// the normal one.
void* FUN_140ae9de0(ThreeWayChoice* choice, int32_t kind)
{
    if ((uint32_t)(kind - 0x3c) > 1) {
        return *(choice->second ? &choice->alternate : &choice->normal);
    }
    return choice->forSpecial;
}
}   // namespace f4m_140ae9de0

// @f4 0x140ae9e10
namespace f4m_140ae9e10 {
struct Renderer;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Renderer
{
    uint8_t pad0[0x90];
    void* m90;
    uint8_t pad98[0x8];
    unsigned int ma0;
};

struct Object2
{
    uint8_t pad0[0x138];
    void* m138;
};

struct Object3
{
    void* m0;
    uint8_t pad8[0x8];
    int m10;
};

struct Object4
{
    Object5* m0;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

void FUN_141b111f0(Object3*);
void FUN_1427bc3e0(void*, int, int);
void FUN_1427bc4c0(void*);

void FUN_140ae9e10(Renderer* apThis)
{
    unsigned int i = 0;
    while (i < apThis->ma0)
    {
        Object2* sub = (Object2*)((void**)apThis->m90)[i];
        void* value3 = sub->m138;
        FUN_1427bc3e0(sub->m138, 0 + 0x3c, 0);
        FUN_1427bc3e0(value3, 0 + 0x37, 0);
        FUN_1427bc4c0(value3);
        i = i + 1;
    }
    Object3* sub2 = (Object3*)&apThis->m90;
    unsigned __int64 value13 = (unsigned __int64)apThis;
    Object4* value14 = (Object4*)sub2->m0;
    if (sub2->m0 != 0)
    {
        unsigned __int64 value11 = (unsigned __int64)apThis;
        Object4* value12 = (Object4*)sub2->m0;
        if (sub2->m10 != 0)
        {
            int value6 = sub2->m10;
            void* value7 = sub2->m0;
            Object4* cur2 = (Object4*)value7;
            unsigned __int64 cur3 = (unsigned int)value6;
            do
            {
                if (cur2->m0 != 0)
                {
                    Object5* value10 = cur2->m0;
                    long count0 = _InterlockedDecrement((long*)&cur2->m0->m8);
                    if (count0 == 0)
                    {
                        value10->vf1();
                    }
                }
                cur2 = (Object4*)((uint8_t*)cur2 + 0x8);
                cur3 = cur3 - 1;
            } while ((cur3) != 0);
            value11 = cur3;
            value12 = cur2;
        }
        FUN_141b111f0(sub2);
        sub2->m10 = 0;
        value13 = value11;
        value14 = value12;
    }
}
}   // namespace f4m_140ae9e10

// @f4 0x140ae9f00
namespace f4m_140ae9f00 {
void FUN_141b109b0(void* object);
void FUN_141b10c00(void* object);

struct ScopedLock_140ae9f00
{
    ScopedLock_140ae9f00(void* lock) : held(lock)
    {
        FUN_141b109b0(lock);
    }

    ~ScopedLock_140ae9f00()
    {
        if (held != 0)
            FUN_141b10c00(held);
    }

    void* held;
};

struct Owner_140ae9f00
{
    void* data;         
    void* unk08;        
    uint32_t count;     
    uint32_t unk14;     
    void* other;        
    void* unk20;        
    uint32_t otherCount;
    uint32_t unk2c;     
    void* unk30;        
};

void FUN_140ae9f00(Owner_140ae9f00* self)
{
    ScopedLock_140ae9f00 lock((void*)&self->unk30);

    if (self->data != 0)
        self->count = 0;
    if (self->other != 0)
        self->otherCount = 0;
}
}   // namespace f4m_140ae9f00

// @f4 0x140ae9f50
namespace f4m_140ae9f50 {
extern "C" void* DAT_145a66b48;
extern "C" uint32_t DAT_145a66b44;
extern "C" char DAT_14384fd30;
extern "C" void FUN_141d31540(void* self, uint32_t a, uint32_t b);

struct Cls_140ae9f50 {
    void** vtable;
    volatile long refCount;
};

extern "C" void FUN_140ae9f50()
{
    if (DAT_145a66b48 == nullptr) {
        return;
    }
    FUN_141d31540(&DAT_14384fd30, DAT_145a66b44, 0);
    Cls_140ae9f50* obj = static_cast<Cls_140ae9f50*>(DAT_145a66b48);
    if (obj == nullptr) {
        return;
    }
    DAT_145a66b48 = nullptr;
    if (_InterlockedDecrement(&obj->refCount) == 0) {
        void** vt = obj->vtable;
        typedef void (*Fn)(Cls_140ae9f50*);
        Fn fn = reinterpret_cast<Fn>(vt[1]);
        fn(obj);
    }
}
}   // namespace f4m_140ae9f50
