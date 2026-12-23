// src/f4staging/f4blk_140ae0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140ae6290
namespace f4m_140ae6290 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x59];
    unsigned char m59; // +0x59
    uint8_t pad5a[0x16e];
    Object2* m1c8; // +0x1c8
    uint8_t pad1d0[0x8];
    int m1d8; // +0x1d8
    int8_t pad1dc[0x5c];
    void* __restrict m238; // +0x238
};

struct Object2
{
    char pad0[0x18];
    uint8_t m18; // +0x18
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
    uint32_t m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void FUN_141b111f0(void*);
void FUN_1428101e0(void*, uint64_t);
void FUN_142810740(void*);

void FUN_140ae6290(Object* apArg1)
{
    Object3* value11;
    value11 = (Object3*)apArg1->m1c8;
    if (apArg1->m1c8)
    {
        Object3* value9 = (Object3*)apArg1->m1c8;
        if (apArg1->m1d8 != 0)
        {
            void* value;
            Object3* cur;
            value = &apArg1->m1c8->m18;
            auto t2 = apArg1->m1d8;
            unsigned __int64 cur2 = (unsigned int)(t2);
            cur = (Object3*)value;
            do
            {
                if (0 != cur->m8)
                {
                    Object4* __restrict value5 = (&cur->m8)[0];
                    int count0 = _InterlockedDecrement((long*)&cur->m8->m8);
                    if (0 == count0)
                    {
                        value5->vf1();
                    }
                }
                if (cur->m0 != 0)
                {
                    Object5* __restrict value7;
                    value7 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m8) == 0)
                    {
                        value7->vf1();
                    }
                }
                cur2 = cur2 - 1;
                cur = (Object3*)((((uint8_t*)cur)) + 0x28);
            } while (0 != (cur2));
            value9 = cur;
            value11 = value9;
        }
        FUN_141b111f0(&apArg1->m1c8);
        apArg1->m1d8 = 0;
    }
    if (apArg1->m238)
    {
        auto t3 = apArg1->m238;
        FUN_142810740(t3);
        FUN_1428101e0((&apArg1->m238)[0], 0);
    }
    apArg1->m59 = 1;
}
}   // namespace f4m_140ae6290

// @f4 0x140ae6350
namespace f4m_140ae6350 {
// src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString& FUN_141b41e70(const char* text);  // assigns from text

    void* data;
};

// src: reasoned name. An object with two names at +0x220 and +0x228.
class NamedPair {
public:
    void FUN_140ae6350(const char* first, const char* second);

    char unk000[0x220];
    BSFixedString first;   // 220
    BSFixedString second;  // 228
};

// Sets both names.
void NamedPair::FUN_140ae6350(const char* firstText, const char* secondText)
{
    first.FUN_141b41e70(firstText);
    second.FUN_141b41e70(secondText);
}
}   // namespace f4m_140ae6350

// @f4 0x140ae6390
namespace f4m_140ae6390 {
// True when either of the two entries at +0x220 and +0x228 passes FUN_141b42170.
struct Entry
{
	void* unk00;
};

int FUN_141b42170(Entry* a_entry);

struct EntryPair
{
	void* unk000;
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
	void* unk090;
	void* unk098;
	void* unk0A0;
	void* unk0A8;
	void* unk0B0;
	void* unk0B8;
	void* unk0C0;
	void* unk0C8;
	void* unk0D0;
	void* unk0D8;
	void* unk0E0;
	void* unk0E8;
	void* unk0F0;
	void* unk0F8;
	void* unk100;
	void* unk108;
	void* unk110;
	void* unk118;
	void* unk120;
	void* unk128;
	void* unk130;
	void* unk138;
	void* unk140;
	void* unk148;
	void* unk150;
	void* unk158;
	void* unk160;
	void* unk168;
	void* unk170;
	void* unk178;
	void* unk180;
	void* unk188;
	void* unk190;
	void* unk198;
	void* unk1A0;
	void* unk1A8;
	void* unk1B0;
	void* unk1B8;
	void* unk1C0;
	void* unk1C8;
	void* unk1D0;
	void* unk1D8;
	void* unk1E0;
	void* unk1E8;
	void* unk1F0;
	void* unk1F8;
	void* unk200;
	void* unk208;
	void* unk210;
	void* unk218;
	Entry first;
	Entry second;

	bool FUN_140ae6390();
};

bool EntryPair::FUN_140ae6390()
{
	return FUN_141b42170(&first) || FUN_141b42170(&second);
}
}   // namespace f4m_140ae6390

// @f4 0x140ae63d0
namespace f4m_140ae63d0 {
// src: reasoned name. An object with a uint32_t field at +0x68.
struct FieldHolder_u32_68 {
    char unk00[0x68];
    uint32_t field;  // 68
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void FUN_140ae63d0(FieldHolder_u32_68* holder, uint32_t value)
{
    holder->field = value;
}
}   // namespace f4m_140ae63d0

// @f4 0x140ae63e0
namespace f4m_140ae63e0 {
// src: reasoned name. An object with a 32-bit selector at +0x68.
struct SelectorAt68 {
    char unk00[0x68];
    uint32_t selector;  // 68
};

extern uint32_t DAT_146541f70;  // the value used when the selector is set
extern uint32_t DAT_1438ca508;  // the value used when it is clear

// src: reasoned name (one instance of a template). Picks one of two global values by the selector.
uint32_t FUN_140ae63e0(const SelectorAt68* object)
{
    return object->selector == 0 ? DAT_1438ca508 : DAT_146541f70;
}
}   // namespace f4m_140ae63e0

// @f4 0x140ae6400
namespace f4m_140ae6400 {
// src: reasoned name. An object with a 32-bit selector at +0x68.
struct SelectorAt68 {
    char unk00[0x68];
    uint32_t selector;  // 68
};

extern uint32_t DAT_146541f74;  // the value used when the selector is set
extern uint32_t DAT_1438ca520;  // the value used when it is clear

// src: reasoned name (one instance of a template). Picks one of two global values by the selector.
uint32_t FUN_140ae6400(const SelectorAt68* object)
{
    return object->selector == 0 ? DAT_1438ca520 : DAT_146541f74;
}
}   // namespace f4m_140ae6400

// @f4 0x140ae6420
namespace f4m_140ae6420 {
// src: reasoned name. An object with an id at +0x6c and two strings at +0x210 and +0x218.
struct TwoTextsWithId {
    char unk000[0x6c];
    uint32_t id;       // 06C
    char unk070[0x1a0];
    void* first;       // 210
    void* second;      // 218
};

void FUN_141b41e70(void* string, const void* text);  // assigns the string

// src: reasoned name. Stores the id and assigns both strings.
void FUN_140ae6420(TwoTextsWithId* object, uint32_t id, const void* first, const void* second)
{
    object->id = id;
    FUN_141b41e70(&object->first, first);
    FUN_141b41e70(&object->second, second);
}
}   // namespace f4m_140ae6420

// @f4 0x140ae6470
namespace f4m_140ae6470 {
// src: reasoned name. An object with a uint32_t field at +0x60.
struct FieldHolder_u32_60 {
    char unk00[0x60];
    uint32_t field;  // 60
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void FUN_140ae6470(FieldHolder_u32_60* holder, uint32_t value)
{
    holder->field = value;
}
}   // namespace f4m_140ae6470

// @f4 0x140ae6480
namespace f4m_140ae6480 {
// addr: 0x140ae6480
// src: PC_PDB_2019 0x140ae6480
// src: public symbol name, PC_PDB_2019 0x140ae6480
// Interface3D::Renderer::Offscreen_Set3D

// NiAVObject (reference counted)
struct NiAVObject_140ae6480 {
    virtual void unk00() = 0;
    virtual void DeleteThis() = 0;
    long refCount;
};

// Interface3D::Renderer
struct Renderer_140ae6480 {
    uint8_t pad00[0x5a];
    uint8_t offscreen3DDirty;
    uint8_t pad5b[0x2d];
    NiAVObject_140ae6480* offscreen3D;
};

// one byte option block, value initialized by the caller
struct UpdateOptions_140ae6480 {
    uint8_t value;
};

// VatsEffectControl::ClearTargets
void FUN_1401e8650();
void FUN_140aeb4f0(NiAVObject_140ae6480* object, UpdateOptions_140ae6480* options);

void FUN_140ae6480(Renderer_140ae6480* renderer, NiAVObject_140ae6480* ap3D)
{
    FUN_1401e8650();

    NiAVObject_140ae6480* previous = renderer->offscreen3D;
    if (previous != ap3D)
    {
        if (ap3D != 0)
            _InterlockedIncrement(&ap3D->refCount);

        renderer->offscreen3D = ap3D;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->DeleteThis();
    }

    UpdateOptions_140ae6480 options = UpdateOptions_140ae6480();
    FUN_140aeb4f0(ap3D, &options);

    renderer->offscreen3DDirty = 1;
}
}   // namespace f4m_140ae6480

// @f4 0x140ae64f0
namespace f4m_140ae64f0 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CountedObject_140ae64f0 {
public:
    virtual ~CountedObject_140ae64f0();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. An object holding a counted reference at +0x88.
struct HolderAt88_140ae64f0 {
    char unk00[0x88];
    CountedObject_140ae64f0* object;  // 88
};

// src: reasoned name (a reset, written out). Forgets the reference at +0x88 and releases it.
void FUN_140ae64f0(HolderAt88_140ae64f0* holder)
{
    CountedObject_140ae64f0* held = holder->object;
    if (held) {
        holder->object = 0;
        if (_InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }
}
}   // namespace f4m_140ae64f0

// @f4 0x140ae6960
namespace f4m_140ae6960 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x5a];
    bool m5a; // +0x5a
    uint8_t pad5b[0x185];
    Object2* m1e0; // +0x1e0
    uint8_t pad1e8[0x8];
    int m1f0; // +0x1f0
    int8_t pad1f4[0x4c];
    void* m240; // +0x240
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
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


void FUN_141b111f0(void*);
void FUN_1428101e0(void*, int);
void FUN_142810740(void*);

void FUN_140ae6960(Object* apArg1)
{
    Object3* value11 = (Object3*)apArg1->m1e0;
    if (apArg1->m1e0 != 0)
    {
        Object3* value9 = (Object3*)apArg1->m1e0;
        if (apArg1->m1f0 != 0)
        {
            int value2 = apArg1->m1f0;
            Object3* cur = (Object3*)(&apArg1->m1e0->m18);
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m8 != 0)
                {
                    Object4* value5 = cur->m8;
                    long count0 = _InterlockedDecrement((long*)&cur->m8->m8);
                    if (!count0)
                    {
                        value5->vf1();
                    }
                }
                if (cur->m0 != 0)
                {
                    Object5* value7 = cur->m0;
                    if (0 == _InterlockedDecrement((long*)&cur->m0->m8))
                    {
                        value7->vf1();
                    }
                }
                cur2 = cur2 - 1;
                cur = (Object3*)(((uint8_t*)cur) + 0x28);
            } while ((cur2) != 0);
            value9 = cur;
        }
        FUN_141b111f0(&apArg1->m1e0);
        apArg1->m1f0 = 0;
        value11 = value9;
    }
    if (apArg1->m240 != 0)
    {
        FUN_142810740((&apArg1->m240)[0]);
        FUN_1428101e0(apArg1->m240, 0);
    }
    apArg1->m5a = 1;
}
}   // namespace f4m_140ae6960

// @f4 0x140ae6a40
namespace f4m_140ae6a40 {
// src: reasoned name. An owner with an embedded member at +0xbc.
struct MemberOwnerbc {
    char unk00[0xbc];
    char member[1];  // bc
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_140ae6a40(MemberOwnerbc* owner)
{
    return owner->member;
}
}   // namespace f4m_140ae6a40

// @f4 0x140ae6a50
namespace f4m_140ae6a50 {
struct Renderer;
struct VatsEffectTarget;

struct Renderer
{
    uint8_t pad0[0x64];
    int highlightfx;
    uint8_t pad68[0x48];
    void* pHighlightedElement;
    bool bHighlightOffscreen;
};

struct VatsEffectTarget
{
    long refCount;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_1401e8650(void);
void* FUN_1401e8220(int, int);
void FUN_1401e83e0(void**);
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0efd0(void*, int, int, int);
VatsEffectTarget* FUN_1401e7d70(VatsEffectTarget*, void*);
void FUN_1401e7e60(VatsEffectTarget*);

static __forceinline void Help_1(VatsEffectTarget*& old)
{
        if (_InterlockedDecrement(&old->refCount) == 0)
        {
            FUN_1401e7e60(old);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, old, 0);
        }
    }
void FUN_140ae6a50(Renderer* apThis, void* ap3D, bool abOffscreen)
{
    void* highlightedElement = ap3D;
    (&apThis->pHighlightedElement)[0] = ap3D;
    (&apThis->bHighlightOffscreen)[0] = abOffscreen;
    if ((&apThis->highlightfx)[0] != 1 || !abOffscreen)
        return;

    FUN_1401e8650();
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    VatsEffectTarget* target = (VatsEffectTarget*)FUN_141b0efd0(DAT_1438cc980, 0xa8, 0, 0);
    if (nullptr != target)
        target = FUN_1401e7d70(target, highlightedElement);

    {
      VatsEffectTarget* local = target;
      if (local != nullptr)
          _InterlockedIncrement(&local->refCount);

      FUN_1401e83e0((void **)(&local));

      {
        VatsEffectTarget* old = local;
        if (old != nullptr)
        {
            Help_1(old);
        }
      }
    }
    FUN_1401e8220(0, 0);
}
}   // namespace f4m_140ae6a50

// @f4 0x140ae6b50
namespace f4m_140ae6b50 {
extern void* DAT_145a66b48;

bool FUN_140ae6b50()
{
    return DAT_145a66b48 != 0;
}
}   // namespace f4m_140ae6b50

// @f4 0x140ae6b70
namespace f4m_140ae6b70 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 0x08
};

class BSTriShape : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class ImageSpaceManager
{
public:
    BSTriShape* CreatePartialScreenGeometry(unsigned int auiWidth, unsigned int auiHeight);
};

namespace BSGraphics
{
    struct RenderTargetProperties
    {
        unsigned int uiWidth;    // 0x00
        unsigned int uiHeight;   // 0x04
        uint64_t unk08;          // 0x08
        uint64_t unk10;          // 0x10
        uint64_t unk18;          // 0x18
    };

    class RenderTargetManager
    {
    public:
        void SetRenderTargetPersistency(int aiTarget, bool abPersistent);

        unsigned int GetWidth(int aiTarget) const { return pRenderTargetDataA[aiTarget].uiWidth; }
        unsigned int GetHeight(int aiTarget) const { return pRenderTargetDataA[aiTarget].uiHeight; }

        RenderTargetProperties pRenderTargetDataA[100];   // 0x000
    };
}

extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern ImageSpaceManager* DAT_1467220e8;
extern NiPointer<BSTriShape> DAT_145a66b48;
extern unsigned int DAT_145a66b44;

namespace Interface3D
{
    class Renderer
    {
    public:
        static void Offscreen_SetDebugMode(bool abOn, bool abSmall, unsigned int auiTarget);
    };

    // Shows a render target in a partial-screen debug quad (half size when small), or hides it again.
    // src: PC_PDB_2019 0x140ae6b70
    void Renderer::Offscreen_SetDebugMode(bool abOn, bool abSmall, unsigned int auiTarget)
    {
        int iTarget = auiTarget;
        if (abOn && auiTarget < 100)
        {
            BSGraphics::RenderTargetManager& rManager = DAT_14384fd30;
            unsigned int uiWidth = rManager.GetWidth(iTarget);
            unsigned int uiHeight = rManager.GetHeight(iTarget);
            if (abSmall)
            {
                uiWidth >>= 1;
                uiHeight >>= 1;
            }
            DAT_145a66b48 = DAT_1467220e8->CreatePartialScreenGeometry(uiWidth, uiHeight);
            DAT_145a66b44 = auiTarget;
            rManager.SetRenderTargetPersistency(iTarget, true);
        }
        else if (DAT_145a66b48)
        {
            DAT_14384fd30.SetRenderTargetPersistency(DAT_145a66b44, false);
            DAT_145a66b48 = 0;
        }
    }
}
}   // namespace f4m_140ae6b70

// @f4 0x140ae6c60
namespace f4m_140ae6c60 {
struct UnkSwitchTarget;

void FUN_140ae7fb0(UnkSwitchTarget* target, uint32_t mode);

// Hands the target on with the default mode.
void FUN_140ae6c60(UnkSwitchTarget* target)
{
    FUN_140ae7fb0(target, 0);
}
}   // namespace f4m_140ae6c60

// @f4 0x140ae6c70
namespace f4m_140ae6c70 {
extern void FUN_140ae7fb0(void* context, bool flag);
void FUN_140ae6c70(void* context)
{
    FUN_140ae7fb0(context, true);
}
}   // namespace f4m_140ae6c70

// @f4 0x140ae6c80
namespace f4m_140ae6c80 {
struct TargetSize {
    uint32_t width;
    uint32_t height;
    uint8_t unk08[0x18];
};

extern TargetSize DAT_14384fd30[];

struct ViewportDesc {
    uint32_t targetWidth;
    uint32_t targetHeight;
    int32_t left;
    int32_t top;
    int32_t width;
    int32_t height;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    float scaleX;
    float scaleY;
};

class RenderContext {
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
    virtual void SetViewport(ViewportDesc* desc);
};

struct ViewRect {
    float left;
    float right;
    float top;
    float bottom;
};

class RenderTarget;
int32_t FUN_140ae9d00(RenderTarget* target);

// Sets the context's viewport to rect, given as fractions of the target's size.
void FUN_140ae6c80(RenderTarget* target, RenderContext* context, const ViewRect* rect) {
    int32_t index = FUN_140ae9d00(target);
    uint32_t targetWidth = DAT_14384fd30[index].width;
    uint32_t targetHeight = DAT_14384fd30[index].height;
    ViewportDesc desc;
    desc.targetWidth = targetWidth;
    desc.targetHeight = targetHeight;
    desc.left = static_cast<int32_t>(rect->left * static_cast<float>(targetWidth));
    desc.top = static_cast<int32_t>(rect->top * static_cast<float>(targetHeight));
    desc.width = static_cast<int32_t>((rect->right - rect->left) * static_cast<float>(targetWidth));
    desc.height = static_cast<int32_t>((rect->bottom - rect->top) * static_cast<float>(targetHeight));
    desc.scaleY = 1.0f;
    desc.scaleX = 1.0f;
    desc.unk28 = 0;
    desc.unk24 = 0;
    desc.unk20 = 0;
    desc.unk1c = 0;
    desc.unk18 = 0;
    context->SetViewport(&desc);
}
}   // namespace f4m_140ae6c80

// @f4 0x140ae6e60
namespace f4m_140ae6e60 {
class NiPoint2
{
public:
    float x;
    float y;
};

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator*(float afScalar) const
    {
        return NiPoint3(x * afScalar, y * afScalar, z * afScalar);
    }
};

inline NiPoint3 operator*(float afScalar, const NiPoint3& arPt)
{
    return NiPoint3(afScalar * arPt.x, afScalar * arPt.y, afScalar * arPt.z);
}

class NiCamera
{
public:
    bool WindowPointToRay(long lWx, long lWy, NiPoint3& kOrigin, NiPoint3& kDir, float fWindowWidth, float fWindowHeight) const;
};

class NiAVObject;
class BSShaderAccumulator;

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

extern uint32_t DAT_146541f70;
extern uint32_t DAT_146541f74;
extern uint32_t DAT_1438ca508;
extern uint32_t DAT_1438ca520;

struct RendererArrayStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct OldScreenEffectControlStorage
{
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
    uint32_t field1c;
    uint32_t field20;
    uint32_t field24;
    uint32_t field28;
    uint32_t field2c;
    uint32_t field30;
    uint32_t field34;
    uint32_t field38;
    uint32_t field3c;
    uint32_t field40;
    uint32_t field44;
    uint32_t field48;
    uint32_t field4c;
    uint32_t field50;
    uint32_t field54;
    uint32_t field58;
    uint32_t field5c;
    uint32_t field60;
    uint32_t field64;
    uint32_t field68;
    uint32_t field6c;
};

namespace Interface3D
{
    enum BackgroundMode { BM_NONE = 0 };
    enum PostEffect { PE_NONE = 0 };
    enum HighlightEffect { HE_NONE = 0 };
    enum OffscreenMenuSize { OMS_FULLSCREEN = 0 };
    enum ScreenMode { SM_NONE = 0 };
    enum OffscreenMenuBlendMode { OMBM_NONE = 0 };

    class Renderer
    {
    public:
        void GetWorldPointFromScreenPoint(NiPoint3& arWorldPoint, NiPoint2& arScreenPoint, float afDistance, bool abAdjustForAspectRatio);

    private:
        unsigned int InitialOffscreenTarget();

    public:
        RendererArrayStorage ColorFXInfosA;
        RendererArrayStorage BackgroundFXInfosA;
        uint64_t CachedQuadsLock;
        float ClearColorR;
        float ClearColorG;
        float ClearColorB;
        float ClearColorA;
        float OpacityAlpha;
        bool bEnabled;
        bool _Offscreen3DEnabled;
        bool bHideScreenWhenDisabled;
        bool bUsePremultAlpha;
        bool bClearRenderTarget;
        bool bClearDepthStencilMainScreen;
        bool bClearDepthStencilOffscreen;
        bool bPostAA;
        bool bUseFullPremultAlpha;
        bool AlwaysRenderWhenEnabled;
        bool bDefRenderMainScreen;
        bool EnableAO;
        bool UseLongRangeCamera;
        bool NeedsLightSetup;
        bool NeedsLightSetupOffscreen;
        uint8_t pad5B;
        BackgroundMode bgmode;
        PostEffect postfx;
        HighlightEffect highlightfx;
        OffscreenMenuSize omsize;
        ScreenMode screenmode;
        OffscreenMenuBlendMode eMenuBlend;
        uint32_t eDepth;
        NiPointer<NiAVObject> spWorldAttachedElementRoot;
        NiPointer<NiAVObject> spScreenAttachedElementRoot;
        NiPointer<NiAVObject> spOffscreenElement;
        RendererArrayStorage spDisplayGeometryA;
        NiAVObject* pElementRequiringFullVieport;
        NiAVObject* pHighlightedElement;
        bool bHighlightOffscreen;
        uint8_t padB9;
        uint16_t padBA;
        OldScreenEffectControlStorage pipfx;
        OldScreenEffectControlStorage vatsfx;
        uint32_t pad19C;
        NiPointer<BSShaderAccumulator> spAccum;
        NiPointer<NiCamera> spCamera_PipboyAspect;
        NiPointer<NiCamera> spCamera_NativeAspect;
        NiPointer<NiCamera> spCamera_NativeAspect_LongRange;
    };

    // src: PC_PDB_2019 0x140ae6e60
    void Renderer::GetWorldPointFromScreenPoint(NiPoint3& arWorldPoint, NiPoint2& arScreenPoint, float afDistance, bool abAdjustForAspectRatio)
    {
        unsigned int uiTarget = InitialOffscreenTarget();
        NiCamera* pCamera;
        if (uiTarget == 60 || uiTarget == 61)
        {
            pCamera = spCamera_PipboyAspect;
        }
        else
        {
            pCamera = UseLongRangeCamera ? spCamera_NativeAspect_LongRange : spCamera_NativeAspect;
        }

        float fWidth = static_cast<float>(omsize == OMS_FULLSCREEN ? DAT_1438ca508 : DAT_146541f70);
        float fHeight = static_cast<float>(omsize == OMS_FULLSCREEN ? DAT_1438ca520 : DAT_146541f74);

        NiPoint3 arOrig;
        NiPoint3 arDir;
        pCamera->WindowPointToRay(static_cast<long>(arScreenPoint.x), static_cast<long>(arScreenPoint.y), arOrig, arDir, fWidth, fHeight);

        arWorldPoint = (abAdjustForAspectRatio ? fWidth / fHeight : 1.0f) * (arDir * afDistance);
    }
}
}   // namespace f4m_140ae6e60

// @f4 0x140ae6fa0
namespace f4m_140ae6fa0 {
class NiRefObject_140ae6fa0
{
public:
    virtual void v00();
    virtual void DeleteThis();      // 0x08
    volatile long refCount;         // 0x08
};

template <class T>
struct NiPointer_140ae6fa0
{
    NiPointer_140ae6fa0& operator=(T* p)
    {
        T* old = object;
        if (old != p)
        {
            if (p)
                _InterlockedIncrement(&p->refCount);
            object = p;
            if (old)
            {
                long count = _InterlockedDecrement(&old->refCount);
                if (count == 0)
                    old->DeleteThis();
            }
        }
        return *this;
    }
    T* object;
};

struct HitPoint_140ae6fa0
{
    float x;
    float y;
};

#pragma pack(push, 4)
struct PickResult_140ae6fa0
{
    char pad00[0x24];
    HitPoint_140ae6fa0 point;       // 0x24
};
#pragma pack(pop)

struct PickData_140ae6fa0
{
    uint64_t mode;                                  // 0x00
    uint32_t maxResults;                            // 0x08
    uint32_t pad0c;
    bool flags[2];                                  // 0x10
    char pad12[0x18 - 0x12];
    NiPointer_140ae6fa0<NiRefObject_140ae6fa0> root;    // 0x18
    char pad20[0x28 - 0x20];
    PickResult_140ae6fa0** results;                 // 0x28
    char pad30[0x38 - 0x30];
    uint32_t resultCount;                           // 0x38
    char pad3c[0x48 - 0x3c];
    bool options[3];                                // 0x48
    bool sortResults;                               // 0x4b
};

struct Vector3_140ae6fa0
{
    float x, y, z, w;
};

class NiCamera_140ae6fa0;

void FUN_141bdb810(PickData_140ae6fa0* pick, uint32_t a, uint32_t b);
void FUN_141bdb8c0(PickData_140ae6fa0* pick);
void FUN_141bdb900(PickData_140ae6fa0* pick, Vector3_140ae6fa0* origin, Vector3_140ae6fa0* direction, bool append);
void FUN_141bacba0(NiCamera_140ae6fa0* camera, int x, int y, Vector3_140ae6fa0* origin, Vector3_140ae6fa0* direction,
                   float width, float height);

extern uint32_t DAT_146541f70;
extern uint32_t DAT_146541f74;
extern uint32_t DAT_1438ca508;
extern uint32_t DAT_1438ca520;

class PickHelper_140ae6fa0
{
public:
    bool FUN_140ae6fa0(HitPoint_140ae6fa0* hit, const float* screenPos, NiRefObject_140ae6fa0* root);
    int FUN_140ae9d00();

    char pad000[0x58];
    uint8_t useAltCamera;               // 0x58
    char pad059[0x68 - 0x59];
    uint32_t windowed;                  // 0x68
    char pad06c[0x80 - 0x6c];
    NiRefObject_140ae6fa0* scene;       // 0x80
    char pad088[0x1a8 - 0x88];
    NiCamera_140ae6fa0* menuCamera;     // 0x1a8
    NiCamera_140ae6fa0* camera;         // 0x1b0
    NiCamera_140ae6fa0* altCamera;      // 0x1b8
};

bool PickHelper_140ae6fa0::FUN_140ae6fa0(HitPoint_140ae6fa0* hit, const float* screenPos, NiRefObject_140ae6fa0* root)
{
    bool found = false;
    PickData_140ae6fa0 pick;
    FUN_141bdb810(&pick, 0, 8);
    pick.mode = 1;
    pick.maxResults = 1;
    pick.flags[0] = true;
    pick.flags[1] = true;
    pick.options[0] = true;
    pick.options[1] = false;
    pick.sortResults = false;
    if (!root)
        root = scene;
    pick.root = root;
    NiCamera_140ae6fa0* cam;
    int menuMode = FUN_140ae9d00();
    if (menuMode == 0x3c || menuMode == 0x3d)
        cam = menuCamera;
    else
        cam = *(useAltCamera ? &altCamera : &camera);
    float size[2];
    size[0] = (float)(!windowed ? DAT_1438ca508 : DAT_146541f70);
    size[1] = (float)(!windowed ? DAT_1438ca520 : DAT_146541f74);
    Vector3_140ae6fa0 origin;
    Vector3_140ae6fa0 direction;
    FUN_141bacba0(cam, (int)screenPos[0], (int)screenPos[1], &origin, &direction, size[0], size[1]);
    FUN_141bdb900(&pick, &origin, &direction, false);
    if (pick.resultCount)
    {
        found = true;
        *hit = (*pick.results)->point;
    }
    FUN_141bdb8c0(&pick);
    return found;
}
}   // namespace f4m_140ae6fa0
