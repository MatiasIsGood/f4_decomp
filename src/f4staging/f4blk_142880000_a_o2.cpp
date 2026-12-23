// src/f4staging/f4blk_142880000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x14288a3d0
namespace f4m_14288a3d0 {
// Gamebryo math types.
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& kOther)
    {
        x = kOther.x;
        y = kOther.y;
        z = kOther.z;
        return *this;
    }

    float x, y, z;
};

class NiColorA {
public:
    NiColorA(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f, float fA = 0.0f) : r(fR), g(fG), b(fB), a(fA) {}

    float r, g, b, a;
};

class NiPlane {
public:
    NiPlane();

    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiTexture;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& uiCRC, const void* __restrict pData, unsigned int uiSize, unsigned int uiSeed);
}

class BSShaderMaterial {
public:
    virtual ~BSShaderMaterial();
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool aCombining) const;

    char pad08[0x38 - 0x08];
};

class BSWaterShaderMaterial : public BSShaderMaterial {
public:
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool aCombining) const;

    NiPointer<NiTexture> spStaticReflectionMap;  // 38
    NiPointer<NiTexture> spNormalMap01;          // 40
    NiPointer<NiTexture> spNormalMap02;          // 48
    NiPointer<NiTexture> spNormalMap03;          // 50
    NiColorA kShallowColor;                      // 58
    NiColorA kDeepColor;                         // 68
    NiColorA kReflectionColor;                   // 78
    NiColorA kUnderwaterFogColor;                // 88
    NiColorA kLightSiltColor;                    // 98
    NiColorA kDarkSiltColor;                     // A8
    NiColorA kVarAmounts;                        // B8
    NiColorA kWaterParams;                       // C8
    NiColorA kWaterParams2;                      // D8
    NiColorA kWaterParams3;                      // E8
    NiColorA kWaterParams4;                      // F8
    NiColorA kNormalsScroll1;                    // 108
    NiColorA kNormalsScroll2;                    // 118
    NiColorA kNormalsScale;                      // 128
    NiColorA kNormalsAmplitude;                  // 138
    NiPlane kReflectPlane;                       // 148
    int uwTexOffsetX;                            // 158
    int uwTexOffsetY;                            // 15C
    bool bUpdateConstants;                       // 160
    bool bUseDefaultReflectionTexture;           // 161
    bool bUseSSR;                                // 162
};

// src: PC_PDB_2019 0x14288a3d0
unsigned int BSWaterShaderMaterial::ComputeCRC32(unsigned int auiUnique, bool aCombining) const
{
    // The values that make two water materials different, packed for hashing.
    struct CRCData {
        NiColorA kShallowColor;
        NiColorA kDeepColor;
        NiColorA kVarAmounts;
        NiColorA kWaterParams;
        NiColorA kWaterParams2;
        NiColorA kWaterParams3;
        NiColorA kWaterParams4;
        NiColorA kNormalsScroll1;
        NiColorA kNormalsScroll2;
        NiColorA kNormalsScale;
        NiColorA kNormalsAmplitude;
        NiPlane kReflectPlane;
        int uwTexOffsetX;
        int uwTexOffsetY;
        bool bUseSSR;
    } db;

    unsigned int uiBaseCRC = BSShaderMaterial::ComputeCRC32(auiUnique, aCombining);
    db.kShallowColor = kShallowColor;
    db.kDeepColor = kDeepColor;
    db.kVarAmounts = kVarAmounts;
    db.kWaterParams = kWaterParams;
    db.kWaterParams2 = kWaterParams2;
    db.kWaterParams3 = kWaterParams3;
    db.kWaterParams4 = kWaterParams4;
    db.kNormalsScroll1 = kNormalsScroll1;
    db.kNormalsScroll2 = kNormalsScroll2;
    db.kNormalsScale = kNormalsScale;
    db.kNormalsAmplitude = kNormalsAmplitude;
    db.kReflectPlane = kReflectPlane;
    db.uwTexOffsetX = uwTexOffsetX;
    db.uwTexOffsetY = uwTexOffsetY;
    db.bUseSSR = bUseSSR;

    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, &db, sizeof(db), uiBaseCRC);
    return uiCRC;
}
}   // namespace f4m_14288a3d0

// @f4 0x14288a540
namespace f4m_14288a540 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSWaterShaderMaterial_FUN_142889dc0 {
    char unknown[0x168];

public:
    BSWaterShaderMaterial_FUN_142889dc0() throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    BSWaterShaderMaterial_FUN_142889dc0* FUN_14288a540();
};

BSWaterShaderMaterial_FUN_142889dc0* BSWaterShaderMaterial_FUN_142889dc0::FUN_14288a540()
{
    return new BSWaterShaderMaterial_FUN_142889dc0;
}
}   // namespace f4m_14288a540

// @f4 0x14288a5a0
namespace f4m_14288a5a0 {
extern void* DAT_146732cd8;

void* FUN_14288a5a0()
{
    return DAT_146732cd8;
}
}   // namespace f4m_14288a5a0

// @f4 0x14288a5b0
namespace f4m_14288a5b0 {
class BSWaterShaderMaterial;

unsigned int FUN_14288a5b0(const BSWaterShaderMaterial*)
{
    return 3u;
}
}   // namespace f4m_14288a5b0

// @f4 0x14288a5c0
namespace f4m_14288a5c0 {
extern void* DAT_146732cd8;
extern void* DAT_1459d96a0;
struct Description_142884fd0 {
    char data[0xb8];
};
struct Description_14288a5c0 {
    char data[0x168];
};
void FUN_142889dc0(Description_14288a5c0* description);
void FUN_142889ef0(Description_14288a5c0* description);
void* FUN_14285fb00(void* factory, Description_142884fd0* description, void* a, void* b);

// Creates the object at 0x146732cd8 once, from a description built by FUN_142889dc0.
void FUN_14288a5c0()
{
    if (!DAT_146732cd8) {
        Description_14288a5c0 description;
        FUN_142889dc0(&description);
        DAT_146732cd8 = FUN_14285fb00(DAT_1459d96a0, reinterpret_cast<Description_142884fd0*>(&description), 0, 0);
        FUN_142889ef0(&description);
    }
}
}   // namespace f4m_14288a5c0

// @f4 0x14288a620
namespace f4m_14288a620 {
extern void* DAT_1459d96a0;
extern void* DAT_146732cd8;
void FUN_14285ffa0(void*, void*);

void FUN_14288a620()
{
    FUN_14285ffa0(DAT_1459d96a0, DAT_146732cd8);
    DAT_146732cd8 = 0;
}
}   // namespace f4m_14288a620

// @f4 0x14288aa50
namespace f4m_14288aa50 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void FUN_141b10740(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-204 handle for the object and value.
uint32_t FUN_14288aa50(Object* object, uint32_t value)
{
    Handle handle;
    FUN_141b10740(&handle, object, 204, value);
    return handle.value;
}
}   // namespace f4m_14288aa50

// @f4 0x14288aa80
namespace f4m_14288aa80 {
void FUN_141b10740(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0xCC-byte object, continuing from seed.
uint32_t FUN_14288aa80(const void* object, uint32_t seed, void* unused)
{
    uint32_t result;
    FUN_141b10740(&result, object, 0xCC, seed);
    return result;
}
}   // namespace f4m_14288aa80

// @f4 0x14288aab0
namespace f4m_14288aab0 {
struct Object;

struct Memberb0_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned __int64 u90;
	unsigned __int64 u98;
	unsigned __int64 ua0;
	unsigned __int64 ua8;
	Memberb0_Object kb0;
};

void FUN_141baac60(void*);

Object* FUN_14288aab0(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u60 = 0;
	apThis->u68 = 0;
	apThis->u70 = 0;
	apThis->u78 = 0;
	apThis->u80 = 0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	apThis->u98 = 0;
	apThis->ua0 = 0;
	apThis->ua8 = 0;
	FUN_141baac60(&apThis->kb0);
	return apThis;
}
}   // namespace f4m_14288aab0

// @f4 0x14288ab40
namespace f4m_14288ab40 {
struct MemoryManager;

extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

class BSWaterShaderMaterial {
public:
    BSWaterShaderMaterial* FUN_14288ab40(uint32_t destructionFlags);
};

void FUN_142889ef0(BSWaterShaderMaterial* material);

BSWaterShaderMaterial* BSWaterShaderMaterial::FUN_14288ab40(uint32_t destructionFlags)
{
    FUN_142889ef0(this);
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14288ab40

// @f4 0x14288ae20
namespace f4m_14288ae20 {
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

// src: RTTI (??_7BSCubeMapCamera@@6B@ at DAT_143099bd8, the vtable this teardown installs).
extern const void* DAT_143099bd8;

// The member at +0x1a0, torn down by FUN_140173900.
struct CubeMapCameraMember
{
	void* m_data;  // 00

	void FUN_140173900();
};

// A BSCubeMapCamera: the camera base part (torn down by FUN_141bac500) up to +0x1a0, then a member and three
// reference-counted pointers of its own.
struct BSCubeMapCamera
{
	const void* m_vtable;  // 000
	uint64_t unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040;  // 008-047
	uint64_t unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080;  // 048-087
	uint64_t unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8, unk0C0;  // 088-0C7
	uint64_t unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8, unk100;  // 0C8-107
	uint64_t unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140;  // 108-147
	uint64_t unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180;  // 148-187
	uint64_t unk188, unk190, unk198;                                          // 188-19F
	CubeMapCameraMember    m_member;      // 1A0
	uint64_t               unk1A8, unk1B0;  // 1A8-1B7
	NiPointer<NiRefObject> m_object1B8;   // 1B8
	NiPointer<NiRefObject> m_object1C0;   // 1C0
	NiPointer<NiRefObject> m_object1C8;   // 1C8

	void FUN_14288ae20();
	void FUN_141bac500();
};

// The destructor written out: installs the class's vtable, releases the pointers at +0x1c8, +0x1c0 and +0x1b8, tears
// down the member at +0x1a0, then the base part's teardown.
void BSCubeMapCamera::FUN_14288ae20()
{
	m_vtable = &DAT_143099bd8;
	m_object1C8.Release();
	m_object1C0.Release();
	m_object1B8.Release();
	m_member.FUN_140173900();
	FUN_141bac500();
}
}   // namespace f4m_14288ae20

// @f4 0x14288aeb0
namespace f4m_14288aeb0 {
void FUN_14288b290(void* a_1, void* a_2, void* a_3, void* a_4, bool a_5);

// Forwards all five arguments to FUN_14288b290.
void FUN_14288aeb0(void* a_1, void* a_2, void* a_3, void* a_4, bool a_5)
{
	FUN_14288b290(a_1, a_2, a_3, a_4, a_5);
}
}   // namespace f4m_14288aeb0

// @f4 0x14288aed0
namespace f4m_14288aed0 {
// src: PC_PDB_2019 0x14288aed0 (function name)
// src: PDB 1.10.155 (class, enum, enumerator, member, method, parameter and local names, layouts, virtual slots)
// Private stand-ins until include/ has these types.
class BSDynamicTriShape;
class BSFadeNode;
class BSFixedString;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiNode;
class NiCamera;

// src: PDB 1.10.155 (members, constructors, assignment, unary minus)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }

    float x;
    float y;
    float z;
};

// NiPoint3::UNIT_X, NiPoint3::UNIT_Y and NiPoint3::UNIT_Z (src: PDB 1.10.155), static members the shared map does
// not name
extern const NiPoint3 DAT_1438487a0;
extern const NiPoint3 DAT_1438487b0;
extern const NiPoint3 DAT_1438487c0;

// src: PDB 1.10.155 (members, X / Y / Z / W, Set, QXMVector, assignments); 16-byte aligned, as the game's layouts and
// aligned copies show
class __declspec(align(16)) NiPoint4
{
public:
    struct NiPoint4Struct
    {
        float x;
        float y;
        float z;
        float w;
    };

    const NiPoint4& operator=(const NiPoint4& pt)
    {
        Set(pt.X(), pt.Y(), pt.Z(), pt.W());
        return *this;
    }

    const NiPoint4& operator=(__m128 arVector)
    {
        _mm_store_ps(m_pt, arVector);
        return *this;
    }

    __m128 QXMVector() const { return _mm_load_ps(m_pt); }

    float X() const { return v.x; }
    float Y() const { return v.y; }
    float Z() const { return v.z; }
    float W() const { return v.w; }

    void Set(float fX, float fY, float fZ, float fW)
    {
        m_pt[0] = fX;
        m_pt[1] = fY;
        m_pt[2] = fZ;
        m_pt[3] = fW;
    }

    void Set(const NiPoint3& pt, float fW)
    {
        v.x = pt.x;
        v.y = pt.y;
        v.z = pt.z;
        v.w = fW;
    }

    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
};

// src: PDB 1.10.155 (member, the constructor from three vectors and the copy constructor with their parameters);
// column i is entry i, as the game's kept copies of the constructor and GetCol write and read it
class NiMatrix3
{
public:
    NiMatrix3(const NiPoint3& col0, const NiPoint3& col1, const NiPoint3& col2)
    {
        m_pEntry[0].Set(col0, 0.0f);
        m_pEntry[1].Set(col1, 0.0f);
        m_pEntry[2].Set(col2, 0.0f);
    }

    NiMatrix3(const NiMatrix3& aRhs)
    {
        m_pEntry[0] = aRhs.m_pEntry[0].QXMVector();
        m_pEntry[1] = aRhs.m_pEntry[1].QXMVector();
        m_pEntry[2] = aRhs.m_pEntry[2].QXMVector();
    }

    NiPoint4 m_pEntry[3];
};

// NiMatrix3::IDENTITY (src: PDB 1.10.155), a static member the shared map does not name
extern const NiMatrix3 DAT_143848810;

// src: PDB 1.10.155 (members, constructor and its parameters)
class NiUpdateData
{
public:
    NiUpdateData(float aTime, unsigned int aFlags)
        : fTime(aTime), pCamera(0), Flags(aFlags), RenderObjects(0), FadeNodeDepth(0)
    {
    }

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

// src: PDB 1.10.155 (members)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155 (virtual slots 0 to 52, members, SetRotate); the reference count, name, controllers and extra
// data in between are not touched here
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();  // slot 1
    virtual const NiRTTI* GetRTTI() const;  // slot 2
    virtual NiNode* IsNode();  // slot 4
    virtual const NiNode* IsNode() const;  // slot 3
    virtual NiSwitchNode* IsSwitchNode();  // slot 5
    virtual BSFadeNode* IsFadeNode();  // slot 6
    virtual BSMultiBoundNode* IsMultiBoundNode();  // slot 7
    virtual BSGeometry* IsGeometry();  // slot 8
    virtual NiTriStrips* IsTriStrips();  // slot 9
    virtual BSTriShape* IsTriShape();  // slot 10
    virtual BSDynamicTriShape* IsDynamicTriShape();  // slot 11
    virtual BSSegmentedTriShape* IsSegmentedTriShape();  // slot 12
    virtual BSSubIndexTriShape* IsSubIndexTriShape();  // slot 13
    virtual NiGeometry* IsNiGeometry();  // slot 14
    virtual NiTriBasedGeom* IsNiTriBasedGeom();  // slot 15
    virtual NiTriShape* IsNiTriShape();  // slot 16
    virtual NiParticles* IsParticlesGeom();  // slot 17
    virtual NiParticleSystem* IsParticleSystem();  // slot 18
    virtual BSLines* IsLinesGeom();  // slot 19
    virtual NiLight* IsLight();  // slot 20
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();  // slot 21
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();  // slot 22
    virtual bhkRigidBody* IsBhkRigidBody() const;  // slot 23
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();  // slot 24
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();  // slot 25
    virtual NiObject* CreateClone(NiCloningProcess&);  // slot 26
    virtual void LoadBinary(NiStream&);  // slot 27
    virtual void LinkObject(NiStream&);  // slot 28
    virtual bool RegisterStreamables(NiStream&);  // slot 29
    virtual void SaveBinary(NiStream&);  // slot 30
    virtual bool IsEqual(NiObject*);  // slot 31
    virtual void ProcessClone(NiCloningProcess&);  // slot 32
    virtual void PostLinkObject(NiStream&);  // slot 33
    virtual bool StreamCanSkip();  // slot 34
    virtual const NiRTTI* GetStreamableRTTI() const;  // slot 35
    virtual unsigned int GetBlockAllocationSize() const;  // slot 36
    virtual NiObjectGroup* GetGroup() const;  // slot 37
    virtual void SetGroup(NiObjectGroup*);  // slot 38
    virtual NiControllerManager* IsNiControllerManager();  // slot 39
    virtual void UpdateControllers(NiUpdateData&);  // slot 40
    virtual void PerformOp(PerformOpFunc&);  // slot 41
    virtual void AttachProperty(NiAlphaProperty*);  // slot 42
    virtual void SetMaterialNeedsUpdate(bool);  // slot 43
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);  // slot 44
    virtual void SetAppCulled(bool);  // slot 45
    virtual NiAVObject* GetObjectByName(const BSFixedString&);  // slot 46
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);  // slot 47
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);  // slot 48
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);  // slot 49
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);  // slot 50
    virtual void UpdateWorldBound();  // slot 51
    virtual void UpdateWorldData(NiUpdateData*);  // slot 52

    void SetRotate(const NiMatrix3& kRot) { m_kLocal.m_Rotate = kRot; }

protected:
    uint8_t unknown008[0x20];
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

// src: PDB 1.10.155 (base)
class NiCamera : public NiAVObject
{
};

// src: PDB 1.10.155 (base, face enum, SetupTransformation)
class BSCubeMapCamera : public NiCamera
{
public:
    enum etFace
    {
        FACE_POS_X = 0,
        FACE_NEG_X = 1,
        FACE_POS_Y = 2,
        FACE_NEG_Y = 3,
        FACE_POS_Z = 4,
        FACE_NEG_Z = 5,
        FACE_NUM = 6
    };

    void SetupTransformation(etFace aeFace);
};

// Turns the cube map camera to one face of the cube: the rotation's three vectors are the world axes (some reversed)
// that look out through that face. Then updates the camera's world transform and bound.
void BSCubeMapCamera::SetupTransformation(etFace aeFace)
{
    NiMatrix3 kRot = DAT_143848810;
    switch (aeFace)
    {
    case FACE_POS_X:
        kRot = NiMatrix3(DAT_1438487a0, DAT_1438487b0, -DAT_1438487c0);
        break;
    case FACE_NEG_X:
        kRot = NiMatrix3(-DAT_1438487a0, DAT_1438487b0, DAT_1438487c0);
        break;
    case FACE_POS_Y:
        kRot = NiMatrix3(DAT_1438487b0, -DAT_1438487c0, DAT_1438487a0);
        break;
    case FACE_NEG_Y:
        kRot = NiMatrix3(-DAT_1438487b0, DAT_1438487c0, DAT_1438487a0);
        break;
    case FACE_POS_Z:
        kRot = NiMatrix3(DAT_1438487c0, DAT_1438487b0, DAT_1438487a0);
        break;
    case FACE_NEG_Z:
        kRot = NiMatrix3(-DAT_1438487c0, DAT_1438487b0, -DAT_1438487a0);
        break;
    }
    SetRotate(kRot);
    NiUpdateData UpdateData(0.0f, 0);
    UpdateWorldData(&UpdateData);
    UpdateWorldBound();
}
}   // namespace f4m_14288aed0
