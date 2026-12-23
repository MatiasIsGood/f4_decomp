// src/f4staging/f4blk_1418a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include "havok_base.h"

// @f4 0x1418a8360
namespace f4m_1418a8360 {
// src: PC_PDB_2019 0x1418a8360
void* FUN_GetBones(void*); void FUN_1418a8d30(void*,void*,int,void*,float);
void FUN(void* physics, void* ragdoll, void* out, int outSize, float t);
void FUN(void* physics, void* ragdoll, void* out, int outSize, float t)
{
    void** vt=*(void***)ragdoll; void* sk=((void*(*)(void*))vt[10])(ragdoll); short n=*(short*)((char*)sk+0x30);
    for(int i=0;i<n;i++){ FUN_1418a8d30(physics,ragdoll,i,(char*)out+i*0x30,t); }
}
}   // namespace f4m_1418a8360

// @f4 0x1418a83f0
namespace f4m_1418a83f0 {
struct Target_1418a83f0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* arg, float f);
    virtual void unk28();
    virtual void unk30();
};

struct Source_1418a83f0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual Target_1418a83f0* unk30();
};

struct Context_1418a83f0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

void FUN_1418a83f0(Source_1418a83f0* source, void* arg2, void* arg3, Context_1418a83f0* context,
                   uint8_t flag, uint64_t a6, uint64_t a7, float f, uint64_t a9, uint64_t a10,
                   uint64_t a11, Target_1418a83f0** out)
{
    if (flag)
        *out = source->unk30();

    if (*out != 0)
    {
        context->unk18 = a6;
        context->unk20 = a9;
        context->unk28 = a11;
        (*out)->unk20(context, f);
    }
}
}   // namespace f4m_1418a83f0

// @f4 0x1418a8460
namespace f4m_1418a8460 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint32_t m_memSizeAndRefCount;
    uint32_t pad0c;
};

class hkpRigidBody;
class hkQsTransformf;

class hkVector4f
{
public:
    void setZero() { m_quad = _mm_setzero_ps(); }
    void setTransformedPos(const hkQsTransformf& t, const hkVector4f& v);

    __m128 m_quad;
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkVector4f m_rotation;
    hkVector4f m_scale;
};

class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6();
    virtual hkpRigidBody* getRigidBodyOfBone(int boneIndex);    // 0x38
};

class hkbPhysicsInterface : public hkReferencedObject
{
public:
    virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
    virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8();
    virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void getRigidBodyCenterOfMass(hkpRigidBody* rigidBody, hkVector4f& com);    // 0x60
};

class hkbRagdollUtils
{
public:
    static void computeRagdollBoneCenterOfMassFromModelPose(int boneIndex, hkbPhysicsInterface* physicsInterface, const hkbRagdollInterface* ragdollInterface, const hkQsTransformf* modelPose, const hkQsTransformf& worldFromModel, hkVector4f& com);
};

// src: PC_PDB_2019 0x1418a8460
void hkbRagdollUtils::computeRagdollBoneCenterOfMassFromModelPose(int boneIndex, hkbPhysicsInterface* physicsInterface, const hkbRagdollInterface* ragdollInterface, const hkQsTransformf* modelPose, const hkQsTransformf& worldFromModel, hkVector4f& com)
{
    if (ragdollInterface && physicsInterface)
    {
        hkVector4f localCom;
        hkVector4f modelCom;
        hkpRigidBody* body = const_cast<hkbRagdollInterface*>(ragdollInterface)->getRigidBodyOfBone(boneIndex);
        if (!body)
            localCom.setZero();
        else
            physicsInterface->getRigidBodyCenterOfMass(body, localCom);
        modelCom.setTransformedPos(modelPose[boneIndex], localCom);
        com.setTransformedPos(worldFromModel, modelCom);
    }
    else
    {
        com.setZero();
    }
}
}   // namespace f4m_1418a8460

// @f4 0x1418a87f0
namespace f4m_1418a87f0 {
// src: PC_PDB_2019 0x1418a87f0
// Havok/Behavior/Utilities/Physics/hkbRagdollUtils.cpp: adds the mass-weighted world-space center of mass of one
// ragdoll bone's rigid body (placed by the model pose) to the running center-of-mass and mass sums.

class hkQsTransformf;
typedef void* hkbRigidBodyHandle;

// src: PC_PDB_2019 (hkSimdFloat32)
class hkSimdFloat32
{
public:
    void setFromFloat(const float& x) { m_real = _mm_set1_ps(x); }

    __m128 m_real;
};

// src: PC_PDB_2019 (hkVector4f)
class hkVector4f
{
public:
    void setTransformedPos(const hkQsTransformf& a, const hkVector4f& b);
    void mul(const hkSimdFloat32& r) { m_quad = _mm_mul_ps(m_quad, r.m_real); }
    void add(const hkVector4f& a) { m_quad = _mm_add_ps(m_quad, a.m_quad); }

    __m128 m_quad;
};

// src: PC_PDB_2019 (hkQsTransformf)
class hkQsTransformf
{
public:
    hkVector4f m_translation;   // 00
    hkVector4f m_rotation;      // 10 hkQuaternionf
    hkVector4f m_scale;         // 20
};

// src: Havok (hkbPropertyValue): an 8-byte property value
class hkbPropertyValue
{
public:
    hkbPropertyValue() {}
    float getReal() const
    {
        union
        {
            unsigned int m_bits;
            float m_real;
        } value;
        value.m_bits = (unsigned int)m_value;
        return value.m_real;
    }

    unsigned __int64 m_value;
};

// src: PC_PDB_2019 (hkbRagdollInterface)
class hkbRagdollInterface
{
public:
    virtual ~hkbRagdollInterface();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual hkbRigidBodyHandle getRigidBodyOfBone(int boneIndex) const;   // 38
};

// src: PC_PDB_2019 (hkbPhysicsInterface)
class hkbPhysicsInterface
{
public:
    // The property id of a rigid body's mass.
    enum { MASS_PROPERTY = 0x1403 };

    virtual ~hkbPhysicsInterface();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void getRigidBodyCenterOfMassLocal(hkbRigidBodyHandle body, hkVector4f& centerOfMassOut);    // 60
    virtual void vf68();
    virtual void vf70();
    virtual void vf78();
    virtual void vf80();
    virtual void vf88();
    virtual void vf90();
    virtual void vf98();
    virtual void vfa0();
    virtual void vfa8();
    virtual void vfb0();
    virtual void vfb8();
    virtual void vfc0();
    virtual void vfc8();
    virtual hkbPropertyValue getRigidBodyProperty(hkbRigidBodyHandle body, unsigned int propertyId);     // d0
};

// src: PC_PDB_2019 (hkbRagdollUtils)
class hkbRagdollUtils
{
public:
    static void accumulateRagdollBoneCenterOfMassFromModelPose(int boneIndex, hkbPhysicsInterface& physicsInterface, const hkbRagdollInterface& ragdollInterface, const hkQsTransformf* modelPose, const hkQsTransformf& worldFromModel, hkVector4f& comAccumulator, float& massAccumulator);
};

void hkbRagdollUtils::accumulateRagdollBoneCenterOfMassFromModelPose(int boneIndex, hkbPhysicsInterface& physicsInterface, const hkbRagdollInterface& ragdollInterface, const hkQsTransformf* modelPose, const hkQsTransformf& worldFromModel, hkVector4f& comAccumulator, float& massAccumulator)
{
    hkbRigidBodyHandle body = ragdollInterface.getRigidBodyOfBone(boneIndex);
    if (body)
    {
        hkbPropertyValue mass = physicsInterface.getRigidBodyProperty(body, hkbPhysicsInterface::MASS_PROPERTY);

        hkVector4f comLocal;
        physicsInterface.getRigidBodyCenterOfMassLocal(body, comLocal);

        hkVector4f comModel;
        comModel.setTransformedPos(modelPose[boneIndex], comLocal);
        hkVector4f comWorld;
        comWorld.setTransformedPos(worldFromModel, comModel);

        hkSimdFloat32 massSr;
        massSr.setFromFloat(mass.getReal());
        comWorld.mul(massSr);
        comAccumulator.add(comWorld);
        massAccumulator += mass.getReal();
    }
}
}   // namespace f4m_1418a87f0

// @f4 0x1418a8a60
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1418a8a60 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?getRagdollRigidBodySpeedSum@hkbRagdollUtils@@SAMPEAVhkbPhysicsInterface@@PEBVhkbRagdollInterface@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Utilities/hkbUtilities.h -Gd -TP
// source: Havok/Behavior/Utilities/Physics/hkbRagdollUtils.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
class hkaRaycastInterface;
class hkbPhysicsInterface;
class hkbRagdollInterface;
class hkbRagdollUtils;
class hkbSpatialQueryInterface;
class hkbRagdollUtils
{
public:
	static float getRagdollRigidBodySpeedSum(hkbPhysicsInterface * physicsInterface, hkbRagdollInterface const * ragdollInterface);
};
class hkaRaycastInterface
{
public:
	virtual ~hkaRaycastInterface();
};
class hkbSpatialQueryInterface : public hkaRaycastInterface
{
public:
};
class hkbCharacterSetup;
class hkRootLevelContainer;
class hkbCharacterController;
struct hkbCharacterControllerSetup;
struct hkbCharacterControllerInstanceSetup;
class hkbRagdollController;
struct hkbRagdollControllerSetup;
struct hkbRagdollControllerInstanceSetup;
class hkLocalFrame;
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface
{
public:
	virtual hkbRagdollInterface* createRagdollInterface(const hkbCharacterSetup* a, const hkRootLevelContainer& b) const;
	virtual hkbCharacterController* createCharacterController(const hkbCharacterControllerSetup& a, const hkbCharacterControllerInstanceSetup& b) const;
	virtual hkbRagdollController* createRagdollController(const hkbRagdollControllerSetup& a, const hkbRagdollControllerInstanceSetup& b) const;
	virtual hkBool isRigidBodyInWorld(hkReferencedObject* rb) const;
	virtual hkBool isCollisionEnabled(unsigned int a, unsigned int b) const;
	virtual void getGravity(hkVector4f& g) const;
	virtual void step(float dt);
	virtual void endFrame();
	virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject* rb, hkVector4f& out) const;
	virtual void setRigidBodyTransformImpl(hkReferencedObject* rb, const hkQsTransformf& t) const;
	virtual void getRigidBodyTransformImpl(hkReferencedObject* rb, hkQsTransformf& t) const;
	virtual void getRigidBodyFutureTransformImpl(hkReferencedObject* rb, float dt, hkQsTransformf& t) const;
	virtual const hkLocalFrame* getRigidBodyLocalFrameImpl(hkReferencedObject* rb) const;
	virtual void setRigidBodyLinearVelocityImpl(hkReferencedObject* rb, const hkVector4f& v) const;
	virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject* rb, hkVector4f& v) const;
	virtual void setRigidBodyAngularVelocityImpl(hkReferencedObject* rb, const hkVector4f& v) const;
	virtual void getRigidBodyAngularVelocityImpl(hkReferencedObject* rb, hkVector4f& v) const;
};

class hkaBone;
class hkaSkeleton : public hkReferencedObject
{
public:
	hkStringPtr m_name;
	hkArray<short,hkContainerHeapAllocator> m_parentIndices;
	hkArray<hkaBone,hkContainerHeapAllocator> m_bones;
};
class hkbRagdollInterface : public hkReferencedObject
{
public:
	virtual bool isInWorld() const;
	virtual hkbRagdollInterface* clone() const;
	virtual void scaleBy(float f);
	virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const;
	virtual hkReferencedObject* getConstraintOfBone(int boneIndex) const;
	virtual void updateConstraints();
	virtual const hkaSkeleton* getSkeleton() const;
};

float hkbRagdollUtils::getRagdollRigidBodySpeedSum(hkbPhysicsInterface* physicsInterface, const hkbRagdollInterface* ragdollInterface)
{
	if (ragdollInterface == 0 || physicsInterface == 0)
	{
		return 0.0f;
	}
	float sum = 0.0f;
	for (int i = 0; i < (short)ragdollInterface->getSkeleton()->m_bones.getSize(); i++)
	{
		hkReferencedObject* rb = ragdollInterface->getRigidBodyOfBone(i);
		if (rb)
		{
			hkVector4f angularVelocity;
			hkVector4f linearVelocity;
			physicsInterface->getRigidBodyLinearVelocityImpl(rb, linearVelocity);
			physicsInterface->getRigidBodyAngularVelocityImpl(rb, angularVelocity);
			hkSimdFloat32 a = angularVelocity.length<3>();
			hkSimdFloat32 l = linearVelocity.length<3>();
			l.add(a);
			sum += l.getReal();
		}
	}
	return sum;
}
}   // namespace f4m_1418a8a60
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418a8c10
namespace f4m_1418a8c10 {
struct hkLifoAllocator_1418a8c10;
void* FUN_141506f20(hkLifoAllocator_1418a8c10* self, int numBytes);
void FUN_141507190(hkLifoAllocator_1418a8c10* self, void* p, int numBytes);

struct hkLifoAllocator_1418a8c10 {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

    void* fastBlockAlloc(int numBytes) {
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return FUN_141506f20(this, numBytes);
    }
    void fastBlockFree(char* p, int numBytes) {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && p + rounded == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
            return;
        }
        FUN_141507190(this, p, rounded);
    }
};

extern DWORD DAT_145b02960;

struct hkQsTransformf_x { char d[0x30]; };
struct hkaSkeleton_x {
    char pad0[0x18];
    const short* parentIndices;
    char pad1[0x30 - 0x20];
    int numBones;
    char pad2[0x38 - 0x34];
    const hkQsTransformf_x* referencePose;
};
struct hkaSkeletonMapper_x {
    char pad0[0x10];
    hkaSkeleton_x* skeletonA;
    hkaSkeleton_x* skeletonB;
};

void FUN_1418853a0(int n, const short* parents, const hkQsTransformf_x* local, hkQsTransformf_x* out);
void FUN_1418733e0(const hkaSkeletonMapper_x* mapper, const hkQsTransformf_x* a, const hkQsTransformf_x* b, hkQsTransformf_x* out, int constraint);

// src: PC_PDB_2019 0x1418a8c10
void FUN_1418a8c10(const hkQsTransformf_x* animPoseLocal, const hkaSkeletonMapper_x* animToRagdollMapper, hkQsTransformf_x* ragdollPoseModel)
{
    const hkaSkeleton_x* skelB = animToRagdollMapper->skeletonB;
    const hkaSkeleton_x* skelA = animToRagdollMapper->skeletonA;
    int n = skelA->numBones;
    hkLifoAllocator_1418a8c10* stack = (hkLifoAllocator_1418a8c10*)TlsGetValue(DAT_145b02960);
    int bytes = (n * (int)sizeof(hkQsTransformf_x) + 127) & ~127;
    hkQsTransformf_x* tmp = (hkQsTransformf_x*)stack->fastBlockAlloc(bytes);
    FUN_1418853a0(skelA->numBones, skelA->parentIndices, animPoseLocal, tmp);
    FUN_1418853a0(skelB->numBones, skelB->parentIndices, skelB->referencePose, ragdollPoseModel);
    FUN_1418733e0(animToRagdollMapper, tmp, skelB->referencePose, ragdollPoseModel, 2);
    stack = (hkLifoAllocator_1418a8c10*)TlsGetValue(DAT_145b02960);
    stack->fastBlockFree((char*)tmp, bytes);
}
}   // namespace f4m_1418a8c10

// @f4 0x1418a8d30
#pragma push_macro("g_vectorfConstants")
namespace f4m_1418a8d30 {
#define g_vectorfConstants DAT_143828450

class hkaSkeleton
{
public:
    char m_pad0[0x18];
    hkArray<short> m_parentIndices;
    char m_pad1[0x38 - 0x28];
    hkArray<hkQsTransformf> m_referencePose;
};

class hkaSkeletonUtils
{
public:
    static void getModelSpaceScale(const hkaSkeleton& skeleton, const hkQsTransformf* poseLocal, int boneId, hkVector4f& scaleOut);
};

class hkbPhysicsInterface
{
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void p6();
    virtual void p7();
    virtual void p8();
    virtual void p9();
    virtual void p10();
    virtual void p11();
    virtual void p12();
    virtual void p13();
    virtual void p14();
    virtual void getRigidBodyFutureTransform(hkReferencedObject* rb, float timestep, hkQsTransformf& futureTransformOut) const;
};

class hkbRagdollInterface
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual hkReferencedObject* getRigidBodyOfBone(int index) const;
    virtual void v8();
    virtual void v9();
    virtual const hkaSkeleton* getSkeleton() const;
};

class hkbRagdollUtils
{
public:
protected:
    static void getApproxCurrentPoseWorldSpaceInternal(hkbPhysicsInterface* physicsInterface, hkbRagdollInterface* ragdollInterface, int i, hkQsTransformf& boneWorldSpaceOut, float timestep);
};

// src: PC_PDB_2019 0x1418a8d30
void hkbRagdollUtils::getApproxCurrentPoseWorldSpaceInternal(hkbPhysicsInterface* physicsInterface, hkbRagdollInterface* ragdollInterface, int i, hkQsTransformf& boneWorldSpaceOut, float timestep)
{
    const hkaSkeleton* skeleton = ragdollInterface->getSkeleton();
    hkReferencedObject* rigidBody = ragdollInterface->getRigidBodyOfBone(i);
    if (rigidBody)
    {
        physicsInterface->getRigidBodyFutureTransform(rigidBody, timestep, boneWorldSpaceOut);
        hkaSkeletonUtils::getModelSpaceScale(*skeleton, skeleton->m_referencePose.begin(), i, boneWorldSpaceOut.m_scale);
    }
    else
    {
        hkQsTransformf parentWorld;
        const int parentIndex = skeleton->m_parentIndices[i];
        if (parentIndex >= 0)
        {
            getApproxCurrentPoseWorldSpaceInternal(physicsInterface, ragdollInterface, parentIndex, parentWorld, timestep);
        }
        else
        {
            parentWorld.setIdentity();
        }
        boneWorldSpaceOut.setMul(parentWorld, skeleton->m_referencePose[i]);
    }
}
}   // namespace f4m_1418a8d30
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1418a8f60
namespace f4m_1418a8f60 {
extern void* (__stdcall *DAT_142c175d0)(unsigned long idx);   // TlsGetValue import slot
extern unsigned long DAT_145b02960;                          // hkMemoryRouter TLS index

class hkLifoAllocator
{
protected:
    void* allocateFromNewSlab(int size) throw();

public:
    char pad00[0x10];
    int m_slabSize;             // 0x10
    char* m_cur;                // 0x18
    char* m_end;                // 0x20

    void* fastBlockAlloc(int numBytes) throw()
    {
        numBytes = (numBytes + 0x7f) & ~0x7f;
        char* p = m_cur;
        char* next = p + numBytes;
        if (numBytes <= m_slabSize && next <= m_end)
        {
            m_cur = next;
            return p;
        }
        return allocateFromNewSlab(numBytes);
    }
};

inline hkLifoAllocator& getLifoAllocator()
{
    return *(hkLifoAllocator*)DAT_142c175d0(DAT_145b02960);
}

class hkBool
{
public:
    char m_bool;
};

template <class T>
class hkFixedArray
{
public:
    T* m_data;
    int m_size;
};

template <class T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};

// src: PC_PDB_2019 0x1418a8f60
template <class T>
hkLocalBuffer<T>::hkLocalBuffer(int capacity, const char* what)
{
    int bytes = capacity * (int)sizeof(T);
    this->m_data = (T*)getLifoAllocator().fastBlockAlloc(bytes);
    this->m_size = capacity;
}

template hkLocalBuffer<hkBool>::hkLocalBuffer(int, const char*);
}   // namespace f4m_1418a8f60

// @f4 0x1418a8fe0
namespace f4m_1418a8fe0 {
// Release the buffer held by a hkLocalBuffer back to the per-thread LIFO allocator. The
// allocator's fast path is inlined here: a block that exactly completes the region already
// marked as freed, and that is not the block still handed out, simply becomes the new tail of
// the freed region; every other block goes to the out-of-line slow path.
// src: PC_PDB_2019 0x1418a8fe0

class hkBool {
public:
    char m_bool;
};

template<class T>
class hkFixedArray {
public:
    T* m_data;
    int m_size;
};

class hkLifoAllocator {
public:
    void* vtbl;
    void* unk08;
    int m_maxSize;
    void* m_lastFreedBlock;
    void* unk20;
    void* m_lastAllocedBlock;
};

// hkLifoAllocator::slowBlockFree is protected, so this toolchain mangles it under a name the
// symbol map does not bind; it is called through its placeholder name.
extern void FUN_141507190(hkLifoAllocator* pAllocator, void* pBlock, unsigned int iSize);

extern unsigned int DAT_145b02960;

template<class T>
class hkLocalBuffer : public hkFixedArray<T> {
};

extern "C" void FUN_1418a8fe0(hkLocalBuffer<hkBool>* pBuffer) {
    hkBool* pData = pBuffer->m_data;
    const int iSize = (pBuffer->m_size + 0x7F) & ~0x7F;
    hkLifoAllocator* pAllocator = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    const int iAligned = (iSize + 0x0F) & ~0x0F;

    if (iSize <= pAllocator->m_maxSize &&
        reinterpret_cast<char*>(pData) + iAligned == pAllocator->m_lastFreedBlock &&
        pAllocator->m_lastAllocedBlock != pData) {
        pAllocator->m_lastFreedBlock = pData;
    } else {
        FUN_141507190(pAllocator, pData, iAligned);
    }
}
}   // namespace f4m_1418a8fe0
