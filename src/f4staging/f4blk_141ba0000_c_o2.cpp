// src/f4staging/f4blk_141ba0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x141bac020
namespace f4m_141bac020 {
void FUN_141ba39d0();

void FUN_141bac020(void)
{
    FUN_141ba39d0();
    return;
}
}   // namespace f4m_141bac020

// @f4 0x141bac030
namespace f4m_141bac030 {
struct BinaryOutput {
    struct Methods {
        void* unknown[6];
        size_t (*write)(BinaryOutput*, const void*, size_t);
    };

    const Methods* methods;
    size_t position;

    template<class T>
    void Write(const T& value) {
        position += methods->write(this, &value, sizeof(value));
    }
};

struct NiStream {
    struct Methods {
        void* unknown[11];
        void (*saveLink)(NiStream*, const void*);
    };

    const Methods* methods;
    uint8_t unknown08[0x398];
    BinaryOutput* output;
};

struct NiCamera {
    uint8_t unknown00[0x160];
    float left, right, top, bottom, nearPlane, farPlane;
    bool orthographic;
    uint8_t unknown179[11];
    float viewportLeft, viewportRight, viewportTop, viewportBottom;
    float lodAdjust;

    void SaveBinary(NiStream& stream);
};

void FUN_141ba3a20(NiCamera* camera, NiStream& stream);

// src: NiCamera RTTI and the serialized frustum and viewport fields.
void NiCamera::SaveBinary(NiStream& stream) {
    FUN_141ba3a20(this, stream);
    uint16_t reserved = 0;
    stream.output->Write(reserved);
    stream.output->Write(left);
    stream.output->Write(right);
    stream.output->Write(top);
    stream.output->Write(bottom);
    stream.output->Write(nearPlane);
    stream.output->Write(farPlane);
    uint8_t projection = orthographic;
    stream.output->Write(projection);
    stream.output->Write(viewportLeft);
    stream.output->Write(viewportRight);
    stream.output->Write(viewportTop);
    stream.output->Write(viewportBottom);
    stream.output->Write(lodAdjust);
    stream.methods->saveLink(&stream, 0);
    uint32_t count = 0;
    stream.output->Write(count);
    stream.output->Write(count);
}
}   // namespace f4m_141bac030

// @f4 0x141bac3f0
namespace f4m_141bac3f0 {
// src: PC_PDB_2019 0x141bac3f0

struct NiUpdateData
{
    NiUpdateData()
        : m_fTime(0.0f), m_pkObject(0), m_pkResetNode(0), m_uiFlags(0)
    {
    }

    float m_fTime;           // 0x00
    void* m_pkObject;        // 0x08
    void* m_pkResetNode;     // 0x10
    unsigned int m_uiFlags;  // 0x18
};

struct NiFrustum
{
    NiFrustum(bool bOrtho = false);

    float m_fLeft;    // 0x00
    float m_fRight;   // 0x04
    float m_fTop;     // 0x08
    float m_fBottom;  // 0x0c
    float m_fNear;    // 0x10
    float m_fFar;     // 0x14
    bool m_bOrtho;    // 0x18
};

struct NiRect
{
    NiRect(float fLeft = 0.0f, float fRight = 0.0f, float fTop = 0.0f, float fBottom = 0.0f)
        : m_fLeft(fLeft), m_fRight(fRight), m_fTop(fTop), m_fBottom(fBottom)
    {
    }

    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
};

class NiAVObject
{
public:
    virtual void Destroy();

    void UpdateWorldData(NiUpdateData* pkUpdateData);

protected:
    NiAVObject();

    unsigned char m_ucPadding[0x98];  // 0x08..0x9f

public:
    NiPoint3 m_kWorldTranslate;       // 0xa0
    unsigned char m_ucPad0ac[4];      // 0xac
    NiPoint3 m_kWorldBoundCenter;     // 0xb0
    float m_fWorldBoundRadius;        // 0xbc
    unsigned char m_ucPad0c0[0x60];   // 0xc0..0x11f
};

class NiCamera : public NiAVObject
{
public:
    NiCamera();
    virtual void Destroy();

    void WorldToCameraMatrix();

    float m_aafWorldToCam[16];    // 0x120
    NiFrustum m_kViewFrustum;     // 0x160
    float m_fMinNearPlaneDist;    // 0x17c
    float m_fMaxFarNearRatio;     // 0x180
    NiRect m_kPort;               // 0x184
    float m_fLODAdjust;           // 0x194
};

NiCamera::NiCamera()
{
    m_kViewFrustum.m_fNear = 1.0f;
    m_kViewFrustum.m_fFar = 2.0f;
    m_kViewFrustum.m_fTop = 0.5f;
    m_kViewFrustum.m_fBottom = -0.5f;
    m_kViewFrustum.m_fLeft = -0.5f;
    m_kViewFrustum.m_fRight = 0.5f;
    m_kViewFrustum.m_bOrtho = false;

    m_fMinNearPlaneDist = 0.1f;
    m_fMaxFarNearRatio = 10000.0f;

    m_kPort.m_fLeft = 0.0f;
    m_kPort.m_fTop = 1.0f;
    m_kPort.m_fBottom = 0.0f;
    m_kPort.m_fRight = 1.0f;

    m_fLODAdjust = 1.0f;

    NiUpdateData kUpdateData;
    UpdateWorldData(&kUpdateData);

    WorldToCameraMatrix();

    m_kWorldBoundCenter.x = m_kWorldTranslate.x;
    m_kWorldBoundCenter.y = m_kWorldTranslate.y;
    m_kWorldBoundCenter.z = m_kWorldTranslate.z;
}
}   // namespace f4m_141bac3f0

// @f4 0x141bac500
namespace f4m_141bac500 {
struct DispatchObject141bac500 { const void* dispatch; };
extern const char DAT_142e15e38[];
void FUN_141ba3b50(DispatchObject141bac500* self);

void FUN_141bac500(DispatchObject141bac500* self)
{
    self->dispatch = DAT_142e15e38;
    FUN_141ba3b50(self);
}
}   // namespace f4m_141bac500

// @f4 0x141bac520
namespace f4m_141bac520 {
uint32_t FUN_141bac520(uint64_t arg1, uint64_t arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg2 + 0x10);
    *reinterpret_cast<float*>(arg1 + 0x170) = value1;
    const float value131 = *reinterpret_cast<const float*>(arg2 + 0x14);
    const float value181 = *reinterpret_cast<const float*>(arg1 + 0x180);
    if (!(value1 >= (value131 / value181))) {
        *reinterpret_cast<float*>(arg1 + 0x170) = (value131 / value181);
    }
    const float value391 = *reinterpret_cast<const float*>(arg1 + 0x17c);
    const float value471 = *reinterpret_cast<const float*>(arg1 + 0x170);
    if (!(!(value391 > value471))) {
        *reinterpret_cast<float*>(arg1 + 0x170) = value391;
    }
    const uint32_t value641 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x160) = value641;
    const uint32_t value721 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x164) = value721;
    const uint32_t value811 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x168) = value811;
    const uint32_t value901 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0x16c) = value901;
    const uint32_t value991 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    *reinterpret_cast<uint32_t*>(arg1 + 0x174) = value991;
    const uint8_t value1081 = *reinterpret_cast<const uint8_t*>(arg2 + 0x18);
    *reinterpret_cast<uint8_t*>(arg1 + 0x178) = static_cast<uint8_t>(static_cast<uint32_t>(value1081));
    return static_cast<uint32_t>(value1081);
}
}   // namespace f4m_141bac520

// @f4 0x141bac5a0
namespace f4m_141bac5a0 {
struct Object;

struct Object
{
	char pad00[0x160];
	float f160;
	float f164;
	float f168;
	float f16c;
};



void FUN_141bac5a0(Object* apThis, float afArg1, unsigned char auiArg2)
{
	if ((unsigned char)auiArg2)
	{
	float v0 = ((apThis->f168 + apThis->f16c) * 0.5f) + (((apThis->f164 - apThis->f160) / afArg1) * 0.5f);
	apThis->f16c = ((apThis->f168 + apThis->f16c) * 0.5f) - (((apThis->f164 - apThis->f160) / afArg1) * 0.5f);
	apThis->f168 = v0;
	return;
	}
	float v1 = ((apThis->f160 + apThis->f164) * 0.5f) + (((apThis->f168 - apThis->f16c) * afArg1) * 0.5f);
	apThis->f160 = ((apThis->f160 + apThis->f164) * 0.5f) - (((apThis->f168 - apThis->f16c) * afArg1) * 0.5f);
	apThis->f164 = v1;
}
}   // namespace f4m_141bac5a0

// @f4 0x141bac650
namespace f4m_141bac650 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    NiPoint3& operator-=(const NiPoint3& pt) { x -= pt.x; y -= pt.y; z -= pt.z; return *this; }
    float Dot(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    float x;
    float y;
    float z;
};

class NiMatrix3 {
public:
    float m_pEntry[3][4];
};

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound {
public:
    const NiPoint3& GetCenter() const { return m_kCenter; }
    float GetRadius() const { return m_fRadius; }

    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiCamera;

class NiUpdateData {
public:
    NiUpdateData() : fTime(0.0f), pCamera(nullptr), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void SetAppCulled(bool bAppCulled);
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* pkData);

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    NiAVObject* m_pkParent;              // +0x28
    NiTransform m_kLocal;                // +0x30
    NiTransform m_kWorld;                // +0x70
    NiBound m_kWorldBound;               // +0xb0
    NiTransform m_kPreviousWorld;        // +0xc0
    void* m_spCollisionObject;           // +0x100
    unsigned __int64 m_uFlags;           // +0x108
    unsigned __int64 uiUserData;         // +0x110
    float fFadeAmount;                   // +0x118
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiFrustum {
public:
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

template <class T>
class NiRect {
public:
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};

template <class T>
inline T NiMax(T a, T b) { return a >= b ? a : b; }

class NiCamera : public NiAVObject {
public:
    bool FitNearAndFarToBound(const NiBound& kBound);

    const NiPoint3& GetWorldLocation() const { return m_kWorld.m_Translate; }
    NiPoint3 GetWorldDirection() const {
        return NiPoint3(m_kWorld.m_Rotate.m_pEntry[0][0], m_kWorld.m_Rotate.m_pEntry[0][1], m_kWorld.m_Rotate.m_pEntry[0][2]);
    }

    float m_aafWorldToCam[4][4];         // +0x120
    NiFrustum m_kViewFrustum;            // +0x160
    float m_fMinNearPlaneDist;           // +0x17c
    float m_fMaxFarNearRatio;            // +0x180
    NiRect<float> m_kPort;               // +0x184
    float m_fLODAdjust;                  // +0x194
    float fUnknown198;
    float fUnknown19C;
};

// src: PC_PDB_2019 0x141bac650
bool NiCamera::FitNearAndFarToBound(const NiBound& kBound)
{
    NiPoint3 kDiff = kBound.GetCenter();
    kDiff -= GetWorldLocation();
    float fDist = GetWorldDirection().Dot(kDiff);
    float fNear = fDist - kBound.GetRadius();
    float fFar = fDist + kBound.GetRadius();
    if (!(fFar > 0.0f)) {
        return false;
    }

    fNear = NiMax(fNear, fFar / m_fMaxFarNearRatio);
    fNear = NiMax(fNear, m_fMinNearPlaneDist);
    m_kViewFrustum.m_fNear = fNear;
    m_kViewFrustum.m_fFar = fFar;

    NiUpdateData UpdateData;
    UpdateWorldData(&UpdateData);
    UpdateWorldBound();
    return true;
}
}   // namespace f4m_141bac650

// @f4 0x141bacba0
namespace f4m_141bacba0 {
class NiCamera;
class NiPoint3;
class NiCamera {
public:
    bool WindowPointToRay(long lWx, long lWy, NiPoint3 & kOrigin, NiPoint3 & kDir, float afWindowWidth, float afWindowHeight) const;
    void ViewPointToRay(float, float, NiPoint3 &, NiPoint3 &) const;
};

// src: PC_PDB_2019 0x141bacba0
bool NiCamera::WindowPointToRay(long lWx, long lWy, NiPoint3 & kOrigin, NiPoint3 & kDir, float afWindowWidth, float afWindowHeight) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a3 = (uint8_t *)&kOrigin;
    uint8_t * a4 = (uint8_t *)&kDir;
    float v1;
    float v2;
    float v3;

    v3 = (float)lWx / afWindowWidth;
    v2 = 1.0f - (float)lWy / afWindowHeight;
    if (((!(v3 > *(float *)(self + 0x188)) && (v1 = *(float *)(self + 0x184), v1 <= v3)) && !(v2 > *(float *)(self + 0x18c))) && (*(float *)(self + 400) <= v2)) {
        ((NiCamera *)(self))->ViewPointToRay(((v3 - v1) / (*(float *)(self + 0x188) - v1)) * (*(float *)(self + 0x164) - *(float *)(self + 0x160)) + *(float *)(self + 0x160), ((v2 - *(float *)(self + 400)) / (*(float *)(self + 0x18c) - *(float *)(self + 400))) * (*(float *)(self + 0x168) - *(float *)(self + 0x16c)) + *(float *)(self + 0x16c), *(NiPoint3 *)(a3), *(NiPoint3 *)(a4));
        return true;
    }
    return false;
}
}   // namespace f4m_141bacba0

// @f4 0x141bacca0
namespace f4m_141bacca0 {
// src: PC_PDB_2019 0x141bacca0

class NiPoint3 {
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
	NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
	NiPoint3 operator*(float s) const
	{
		NiPoint3 r;
		r.x = x * s;
		r.y = y * s;
		r.z = z * s;
		return r;
	}
	NiPoint3 operator+(const NiPoint3& o) const
	{
		NiPoint3 r;
		r.x = x + o.x;
		r.y = y + o.y;
		r.z = z + o.z;
		return r;
	}
	NiPoint3& operator+=(const NiPoint3& o) { x += o.x; y += o.y; z += o.z; return *this; }
	void Unitize();
};

class NiPoint4 : public NiPoint3 {
public:
	float w;
};

class NiMatrix3 {
public:
	NiPoint4 m_pEntry[3];
};

class NiTransform {
public:
	NiMatrix3 m_Rotate;
	NiPoint3 m_Translate;
	float m_fScale;
};

class NiFrustum {
public:
	float m_fLeft;
	float m_fRight;
	float m_fTop;
	float m_fBottom;
	float m_fNear;
	float m_fFar;
	bool m_bOrtho;
};

class NiBound {
public:
	NiPoint3 m_kCenter;
	float m_fRadius;
};

class NiAVObject {
public:
	void* vtable;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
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

class NiCamera : public NiAVObject {
public:
	float m_aafWorldToCam[4][4];
	NiFrustum m_kViewFrustum;
	NiPoint3 GetWorldDirection() const
	{
		NiPoint3 r;
		r.x = m_kWorld.m_Rotate.m_pEntry[0].x;
		r.y = m_kWorld.m_Rotate.m_pEntry[0].y;
		r.z = m_kWorld.m_Rotate.m_pEntry[0].z;
		return r;
	}
	NiPoint3 GetWorldUpVector() const
	{
		NiPoint3 r;
		r.x = m_kWorld.m_Rotate.m_pEntry[1].x;
		r.y = m_kWorld.m_Rotate.m_pEntry[1].y;
		r.z = m_kWorld.m_Rotate.m_pEntry[1].z;
		return r;
	}
	NiPoint3 GetWorldRightVector() const
	{
		NiPoint3 r;
		r.x = m_kWorld.m_Rotate.m_pEntry[2].x;
		r.y = m_kWorld.m_Rotate.m_pEntry[2].y;
		r.z = m_kWorld.m_Rotate.m_pEntry[2].z;
		return r;
	}
	void ViewPointToRay(float fVx, float fVy, NiPoint3& kOrigin, NiPoint3& kDir) const;
};

void NiCamera::ViewPointToRay(float fVx, float fVy, NiPoint3& kOrigin, NiPoint3& kDir) const
{
	if (m_kViewFrustum.m_bOrtho) {
		kDir = GetWorldDirection();
		kDir.Unitize();
		kOrigin = GetWorldRightVector() * fVx + GetWorldUpVector() * fVy;
		kOrigin.x += m_kWorld.m_Translate.x;
		kOrigin.y += m_kWorld.m_Translate.y;
		kOrigin.z += m_kWorld.m_Translate.z;
	} else {
		kDir = GetWorldRightVector() * fVx + GetWorldUpVector() * fVy;
		kDir += GetWorldDirection();
		kDir.Unitize();
		kOrigin = m_kWorld.m_Translate;
	}
}
}   // namespace f4m_141bacca0
