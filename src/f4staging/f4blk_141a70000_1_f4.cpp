// src/f4staging/f4blk_141a70000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x141a71380
namespace f4m_141a71380 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int) = 0;
    virtual void blockFree(void*, int) = 0;
    virtual void* bufAlloc(int&) = 0;
    virtual void bufFree(void*, int) = 0;
};
struct hkContainerHeapAllocator
{
    struct Allocator;
    static __forceinline hkMemoryAllocator& get(const void*);
};
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;
__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return *reinterpret_cast<hkMemoryAllocator*>(&DAT_14382a4d0);
}

class hkBool
{
public:
    unsigned char m_bool;
    __forceinline hkBool() {}
    __forceinline hkBool(bool value) : m_bool(value) {}
    __forceinline hkBool(const hkBool& other) : m_bool(other.m_bool) {}
    __forceinline void operator=(bool value) { m_bool = value; }
    __forceinline void operator=(const hkBool& other) { m_bool = other.m_bool; }
    __forceinline operator bool() const { return m_bool != 0; }
};

enum hkResultEnum { HK_SUCCESS, HK_FAILURE };

struct hkResult
{
    __forceinline hkResult() {}
    __forceinline hkResult(hkResultEnum result) : m_enum(result) {}
    int m_enum;
};

namespace hkTrait
{
    template<bool Value> struct TraitBool {};
}

template<class T> struct hkIsPodType
{
    typedef hkTrait::TraitBool<false> type;
};
template<> struct hkIsPodType<short>
{
    typedef hkTrait::TraitBool<true> type;
};
class hkMatrix4f;
template<> struct hkIsPodType<hkMatrix4f>
{
    typedef hkTrait::TraitBool<true> type;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator&, void*, int, int);
    static void _reserveMore(hkMemoryAllocator&, void*, int);
    template<class T> static __forceinline void destruct(T*, int, hkTrait::TraitBool<true>) {}
    template<class T> static __forceinline void construct(T*, int, hkTrait::TraitBool<true>) {}
    template<class T> static __forceinline void destruct(T* data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = count - 1; index >= 0; --index)
            data[index].~T();
    }
    template<class T> static __forceinline void construct(T* data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (data + index) T;
    }
    template<class T> static __forceinline void constructWithArray(T* destination, int count, const T* source, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (destination + index) T(source[index]);
    }
};

class hkBaseObject
{
public:
    __forceinline virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__();
};
class hkClass;

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    __forceinline virtual ~hkReferencedObject() {}
    virtual const hkClass* getClassType() const;
protected:
    virtual void deleteThisReferencedObject() const;
public:
    union
    {
        mutable long m_memSizeAndRefCount;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };

    __forceinline hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    __forceinline void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                unsigned int updated = (previous & 0xffff0000u) | ((previous + 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) == static_cast<long>(previous))
                    break;
            }
        }
    }

    __forceinline void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            unsigned int updated;
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                updated = (previous & 0xffff0000u) | ((previous - 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) == static_cast<long>(previous))
                    break;
            }
            if ((updated & 0xffffu) == 0)
                deleteThisReferencedObject();
        }
    }

};

template<class T>
class hkRefPtr
{
public:
    T* m_ptr;
    __forceinline hkRefPtr() : m_ptr(0) {}
    __forceinline hkRefPtr(const hkRefPtr& other)
    {
        if (other.m_ptr) other.m_ptr->addReference();
        m_ptr = other.m_ptr;
    }
    __forceinline ~hkRefPtr()
    {
        if (m_ptr) m_ptr->removeReference();
        m_ptr = 0;
    }
    __forceinline T* operator->() const { return m_ptr; }
    __forceinline T* val() const { return m_ptr; }

    __forceinline void operator=(const hkRefPtr& other)
    {
        if (other.m_ptr) other.m_ptr->addReference();
        if (m_ptr) m_ptr->removeReference();
        m_ptr = other.m_ptr;
    }
    __forceinline void operator=(T* pointer)
    {
        if (pointer) pointer->addReference();
        if (m_ptr) m_ptr->removeReference();
        m_ptr = pointer;
    }
};


template<class T, class Allocator = hkContainerHeapAllocator> class hkArray
{
public:
 T* m_data; int m_size, m_capacityAndFlags;
 __forceinline hkArray() : m_data(0),m_size(0),m_capacityAndFlags(0x80000000) {}
 ~hkArray();
};
class hkStringPtr { public: const char* m_stringAndFlag; hkStringPtr(); hkStringPtr(const hkStringPtr&); ~hkStringPtr(); };
template<class E,class S> class hkEnum { public: S m_storage; __forceinline operator E() const { return static_cast<E>(m_storage); } };
template<class E,class S> class hkFlags { public: S m_storage; };
class hkVector4f { public: __m128 m_quad; __forceinline hkVector4f() {} __forceinline void operator=(const hkVector4f& other) { m_quad=other.m_quad; } };
class hkQuaternionf { public: hkVector4f m_vec; };
extern const float DAT_142c73628;
class hkHalf {
public:
 short m_value;
 template<bool Round> __forceinline void setReal(float value) { float rounded=Round?value*1.00390625f:value; m_value=static_cast<short>(*reinterpret_cast<int*>(&rounded)>>16); }
 __forceinline void operator=(float value) { setReal<true>(value); }
};
struct hknpBodyId { unsigned int m_value; __forceinline hknpBodyId() {} __forceinline hknpBodyId(unsigned int v):m_value(v) {} };
struct hknpMotionId { unsigned int m_value; __forceinline hknpMotionId() {} __forceinline hknpMotionId(unsigned int v):m_value(v) {} };
struct hknpMaterialId { unsigned short m_value; __forceinline hknpMaterialId() {} __forceinline hknpMaterialId(unsigned short v):m_value(v) {} };
class hknpShape : public hkReferencedObject {};
class hkLocalFrame : public hkReferencedObject {};
class hknpSurfaceVelocity;
class hknpMaterial {
public:
 enum CombinePolicy { COMBINE_AVG,COMBINE_MIN,COMBINE_MAX };
 enum MassChangerCategory { MASS_CHANGER_IGNORE,MASS_CHANGER_DEBRIS,MASS_CHANGER_HEAVY };
 hkStringPtr m_name; unsigned int m_isExclusive; int m_flags;
 unsigned char m_triggerType,m_triggerManifoldTolerance;
 hkHalf m_dynamicFriction,m_staticFriction,m_restitution;
 hkEnum<CombinePolicy,unsigned char> m_frictionCombinePolicy,m_restitutionCombinePolicy;
 hkHalf m_weldingTolerance;
 float m_maxContactImpulse,m_fractionOfClippedImpulseToApply;
 hkEnum<MassChangerCategory,unsigned char> m_massChangerCategory;
 hkHalf m_massChangerHeavyObjectFactor,m_softContactForceFactor,m_softContactDampFactor;
 unsigned char m_softContactSeperationVelocity;
 hknpSurfaceVelocity* m_surfaceVelocity;
 hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
 unsigned __int64 m_userData; hkBool m_isShared;
 hknpMaterial();
};
struct hknpBodyCinfo {
 const hknpShape* m_shape; hknpBodyId m_reservedBodyId; hknpMotionId m_motionId;
 unsigned char m_qualityId; hknpMaterialId m_materialId; unsigned int m_collisionFilterInfo,m_flags;
 float m_collisionLookAheadDistance; hkStringPtr m_name; unsigned __int64 m_userData;
 hkVector4f m_position; hkQuaternionf m_orientation; unsigned char m_spuFlags; hkRefPtr<hkLocalFrame> m_localFrame;
 hknpBodyCinfo();
};
struct hknpMotionCinfo {
 unsigned short m_motionPropertiesId; hkBool m_enableDeactivation;
 float m_inverseMass,m_massFactor,m_maxLinearAccelerationDistancePerStep,m_maxRotationToPreventTunneling;
 hkVector4f m_inverseInertiaLocal,m_centerOfMassWorld; hkQuaternionf m_orientation;
 hkVector4f m_linearVelocity,m_angularVelocity;
 hknpMotionCinfo(); void initializeWithMass(const hknpBodyCinfo*,int,float);
};
class hknpMaterialLibrary : public hkReferencedObject { public: hknpMaterialId addEntry(const hknpMaterial&); };
class hknpThreadSafetyCheck { public: void acquireWriteAccess();void acquireReadAccess();void releaseReadAccess();void releaseWriteAccess(); };
class hknpWriteAccessScope { hknpThreadSafetyCheck& m_check; public: __forceinline hknpWriteAccessScope(hknpThreadSafetyCheck& check):m_check(check) {m_check.acquireWriteAccess();} __forceinline ~hknpWriteAccessScope() {m_check.releaseWriteAccess();} };
struct hknpEventHandlerInput; struct hknpEvent; struct hknpStepInput; class hknpSolverData;
template<class A,class B> class hkSignal2 { public: struct Slot; template<class O,class M> Slot* subscribe(O*,M,const char*); };
template<class A> class hkSignal1 { public: struct Slot; template<class O,class M> Slot* subscribe(O*,M,const char*); };
struct hknpEventSignal : public hkSignal2<const hknpEventHandlerInput&,const hknpEvent&> {};
struct hknpEventType { enum Enum { MANIFOLD_PROCESSED=2 }; };
class hknpWorld : public hkReferencedObject {
public:
 enum AdditionMode { ADD_BODY_NOW,ADD_BODY_LATER };
 enum AdditionFlagsEnum { NO_ADDITION_FLAGS=0 };
 hknpMotionId createMotion(const hknpMotionCinfo&);
 hknpBodyId createBody(const hknpBodyCinfo&,AdditionMode,hkFlags<AdditionFlagsEnum,unsigned char>);
 hknpEventSignal& getEventSignal(hknpEventType::Enum,hknpBodyId);
 __forceinline hknpThreadSafetyCheck& getThreadSafetyCheck() {return *reinterpret_cast<hknpThreadSafetyCheck*>(reinterpret_cast<char*>(this)+1680);}
 __forceinline hknpMaterialLibrary* getMaterialLibrary() {
  getThreadSafetyCheck().acquireReadAccess();
  getThreadSafetyCheck().releaseReadAccess();return *reinterpret_cast<hknpMaterialLibrary**>(reinterpret_cast<char*>(this)+1480);
 }
 __forceinline hknpMaterialLibrary* accessMaterialLibrary() {
  hknpThreadSafetyCheck& check=getThreadSafetyCheck();hknpWriteAccessScope scope(check);
  return getMaterialLibrary();
 }
 __forceinline void checkReadAccess() {getThreadSafetyCheck().acquireReadAccess();getThreadSafetyCheck().releaseReadAccess();}
 __forceinline hknpBodyId createDynamicBody(const hknpBodyCinfo& info,const hknpMotionCinfo& motion,AdditionMode mode,hkFlags<AdditionFlagsEnum,unsigned char> flags) {
  hknpWriteAccessScope scope(getThreadSafetyCheck());checkReadAccess();
  hknpBodyCinfo copy(info);copy.m_motionId=createMotion(motion);return createBody(copy,mode,flags);
 }
 __forceinline hkSignal2<hknpWorld*,const hknpStepInput&>& preCollideSignal() {return *reinterpret_cast<hkSignal2<hknpWorld*,const hknpStepInput&>*>(reinterpret_cast<char*>(this)+1400);}
 __forceinline hkSignal2<hknpWorld*,hknpSolverData*>& postCollideSignal() {return *reinterpret_cast<hkSignal2<hknpWorld*,hknpSolverData*>*>(reinterpret_cast<char*>(this)+1408);}
 __forceinline hkSignal1<hknpWorld*>& postSolveSignal() {return *reinterpret_cast<hkSignal1<hknpWorld*>*>(reinterpret_cast<char*>(this)+1424);}
};
struct hknpCharacterRigidBodyCinfo : public hkReferencedObject {
 unsigned int m_collisionFilterInfo;const hknpShape* m_shape;hknpWorld* m_world;
 hkVector4f m_position;hkQuaternionf m_orientation;
 float m_mass,m_dynamicFriction,m_staticFriction,m_weldingTolerance;
 hknpBodyId m_reservedBodyId;hkEnum<hknpWorld::AdditionMode,unsigned char> m_additionMode;hkFlags<hknpWorld::AdditionFlagsEnum,unsigned char> m_additionFlags;
 hkVector4f m_up;float m_maxSlope,m_maxForce,m_maxSpeedForSimplexSolver,m_supportDistance,m_hardSupportDistance;
};
class hknpCharacterRigidBodyListener : public hkReferencedObject {};
extern const __m128i DAT_142db9ec0;
extern const __m128 DAT_142db9e00,DAT_142db9e40,DAT_142db9e50,DAT_142db9e60,DAT_142db9e70,DAT_142db9e80,DAT_142db9eb0;
extern const __m128 DAT_142db9dd0,DAT_142db9de0,DAT_142db9df0,DAT_142db9da0,DAT_142db9db0,DAT_142db9dc0;
__forceinline float cosineApproximation(float angle) {
 __m128 x=_mm_load_ss(&angle);
 __m128 absolute=_mm_andnot_ps(DAT_142db9e00,x);
 __m128i ones=DAT_142db9ec0;
 __m128 y=_mm_mul_ps(absolute,DAT_142db9e40);
 __m128i twos=_mm_add_epi32(ones,ones);
 __m128i quadrant=_mm_cvttps_epi32(y);
 quadrant=_mm_add_epi32(quadrant,ones);
 quadrant=_mm_andnot_si128(ones,quadrant);
 y=_mm_cvtepi32_ps(quadrant);
 quadrant=_mm_sub_epi32(quadrant,twos);
 __m128i selector=_mm_and_si128(quadrant,twos);
 __m128i sign=_mm_slli_epi32(_mm_andnot_si128(quadrant,_mm_add_epi32(twos,twos)),29);
 __m128 reduced=_mm_add_ps(absolute,_mm_mul_ps(y,DAT_142db9e50));
 reduced=_mm_add_ps(reduced,_mm_mul_ps(y,DAT_142db9e60));
 reduced=_mm_add_ps(reduced,_mm_mul_ps(y,DAT_142db9e70));
 __m128 mask=_mm_castsi128_ps(_mm_cmpeq_epi32(selector,_mm_setzero_si128()));
 __m128 z=_mm_mul_ps(reduced,reduced);
 __m128 c=_mm_mul_ps(z,DAT_142db9dd0);
 c=_mm_add_ps(c,DAT_142db9de0);c=_mm_mul_ps(c,z);
 c=_mm_add_ps(c,DAT_142db9df0);c=_mm_mul_ps(c,z);c=_mm_mul_ps(c,z);
 c=_mm_sub_ps(c,_mm_mul_ps(z,DAT_142db9eb0));c=_mm_add_ps(c,DAT_142db9e80);
 __m128 s=_mm_mul_ps(z,DAT_142db9da0);
 s=_mm_add_ps(s,DAT_142db9db0);s=_mm_mul_ps(s,z);s=_mm_add_ps(s,DAT_142db9dc0);
 s=_mm_mul_ps(s,z);s=_mm_mul_ps(s,reduced);s=_mm_add_ps(s,reduced);
 __m128 result=_mm_or_ps(_mm_andnot_ps(mask,c),_mm_and_ps(mask,s));
 result=_mm_min_ps(result,DAT_142db9e80); result=_mm_xor_ps(result,_mm_castsi128_ps(sign));
 return _mm_cvtss_f32(result);
}
class hknpCharacterRigidBody : public hkReferencedObject {
public:
 struct ContactPointInfo;
 hknpBodyId m_bodyId;const hknpShape* m_shape;hknpWorld* m_world;hkRefPtr<hknpCharacterRigidBodyListener> m_listener;
 hkVector4f m_up;float m_maxSlopeCosine,m_maxSpeedForSimplexSolver,m_supportDistance,m_hardSupportDistance;
 hkVector4f m_acceleration;float m_maxForce;hkArray<ContactPointInfo> m_manifold;
 hknpCharacterRigidBody(const hknpCharacterRigidBodyCinfo&);
 void FUN_141a728b0(const hknpEventHandlerInput&,const hknpEvent&);
 void FUN_141a725c0(hknpWorld*,const hknpStepInput&);
 void onPostCollideSignal(hknpWorld*,hknpSolverData*);
 void FUN_141a72890(hknpWorld*);
};
static_assert(sizeof(hknpCharacterRigidBody)==128,"character size");
static_assert(sizeof(hknpCharacterRigidBodyCinfo)==160,"configuration size");
static_assert(sizeof(hknpMaterial)==80,"material size");
static_assert(sizeof(hknpBodyCinfo)==96,"body configuration size");
static_assert(sizeof(hknpMotionCinfo)==112,"motion configuration size");
// src: PC_PDB_2019 0x141a71380
hknpCharacterRigidBody::hknpCharacterRigidBody(const hknpCharacterRigidBodyCinfo& info) {
 m_world=info.m_world;m_listener=static_cast<hknpCharacterRigidBodyListener*>(0);
 if(m_world) {
  hknpMaterial material;
  material.m_isExclusive=0;
  material.m_frictionCombinePolicy.m_storage=1;
  material.m_dynamicFriction=info.m_dynamicFriction;
  material.m_staticFriction=info.m_staticFriction;
  material.m_restitution.setReal<false>(0.0f);
  material.m_massChangerCategory.m_storage=2;
  material.m_weldingTolerance=info.m_weldingTolerance;
  material.m_massChangerHeavyObjectFactor.m_value=0x3f80;
  hknpBodyCinfo bodyCinfo;
  bodyCinfo.m_shape=info.m_shape;
  bodyCinfo.m_materialId=m_world->accessMaterialLibrary()->addEntry(material);
  bodyCinfo.m_position=info.m_position;
  bodyCinfo.m_orientation=info.m_orientation;
  bodyCinfo.m_collisionFilterInfo=info.m_collisionFilterInfo;
  bodyCinfo.m_flags|=0x40;
  bodyCinfo.m_qualityId=9;
  bodyCinfo.m_reservedBodyId=info.m_reservedBodyId;
  hknpMotionCinfo motionCinfo;
  motionCinfo.initializeWithMass(&bodyCinfo,1,info.m_mass);
  motionCinfo.m_inverseInertiaLocal.m_quad=_mm_setzero_ps();
  motionCinfo.m_motionPropertiesId=2;
  m_bodyId=m_world->createDynamicBody(bodyCinfo,motionCinfo,info.m_additionMode,info.m_additionFlags);
  m_shape=bodyCinfo.m_shape;m_shape->addReference();
  m_world->getEventSignal(hknpEventType::MANIFOLD_PROCESSED,m_bodyId).subscribe(this,&hknpCharacterRigidBody::FUN_141a728b0,"hknpCharacterRigidBody manifold processed");
  m_world->preCollideSignal().subscribe(this,&hknpCharacterRigidBody::FUN_141a725c0,"hknpCharacterRigidBody");
  m_world->postCollideSignal().subscribe(this,&hknpCharacterRigidBody::onPostCollideSignal,"hknpCharacterRigidBody");
  m_world->postSolveSignal().subscribe(this,&hknpCharacterRigidBody::FUN_141a72890,"hknpCharacterRigidBody");
 } else m_bodyId=hknpBodyId(0x7fffffff);
 m_shape=info.m_shape;m_shape->addReference();m_up=info.m_up;
 m_maxSlopeCosine=cosineApproximation(info.m_maxSlope);
 m_supportDistance=info.m_supportDistance;m_hardSupportDistance=info.m_hardSupportDistance;
 m_maxSpeedForSimplexSolver=info.m_maxSpeedForSimplexSolver;m_acceleration.m_quad=_mm_setzero_ps();m_maxForce=info.m_maxForce;
 // ContactPointInfo is opaque here; the owned-image array reservation establishes its 64-byte stride.
 int capacity=m_manifold.m_capacityAndFlags&0x3fffffff;
 if(capacity<4) hkArrayUtil::_reserve(hkContainerHeapAllocator::get(&m_manifold),&m_manifold,capacity*2>4?capacity*2:4,64);
}
}   // namespace f4m_141a71380

// @f4 0x141a71a40
namespace f4m_141a71a40 {
// src: PC_PDB_2019 0x141a71a40
union PackedReferenceCount{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;};
struct HavokReference{virtual void Delete(unsigned);virtual void slot1();virtual void slot2();virtual void DeleteThis();PackedReferenceCount count;void Drop(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);if((unsigned short)after==0)DeleteThis();}}};
struct World{void*f0;void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8;void*fc0;void*fc8;void*fd0;void*fd8;void*fe0;void*fe8;void*ff0;void*ff8;void*f100;void*f108;void*f110;void*f118;void*f120;void*f128;void*f130;void*f138;void*f140;void*f148;void*f150;void*f158;void*f160;void*f168;void*f170;void*f178;void*f180;void*f188;void*f190;void*f198;void*f1a0;void*f1a8;void*f1b0;void*f1b8;void*f1c0;void*f1c8;void*f1d0;void*f1d8;void*f1e0;void*f1e8;void*f1f0;void*f1f8;void*f200;void*f208;void*f210;void*f218;void*f220;void*f228;void*f230;void*f238;void*f240;void*f248;void*f250;void*f258;void*f260;void*f268;void*f270;void*f278;void*f280;void*f288;void*f290;void*f298;void*f2a0;void*f2a8;void*f2b0;void*f2b8;void*f2c0;void*f2c8;void*f2d0;void*f2d8;void*f2e0;void*f2e8;void*f2f0;void*f2f8;void*f300;void*f308;void*f310;void*f318;void*f320;void*f328;void*f330;void*f338;void*f340;void*f348;void*f350;void*f358;void*f360;void*f368;void*f370;void*f378;void*f380;void*f388;void*f390;void*f398;void*f3a0;void*f3a8;void*f3b0;void*f3b8;void*f3c0;void*f3c8;void*f3d0;void*f3d8;void*f3e0;void*f3e8;void*f3f0;void*f3f8;void*f400;void*f408;void*f410;void*f418;void*f420;void*f428;void*f430;void*f438;void*f440;void*f448;void*f450;void*f458;void*f460;void*f468;void*f470;void*f478;void*f480;void*f488;void*f490;void*f498;void*f4a0;void*f4a8;void*f4b0;void*f4b8;void*f4c0;void*f4c8;void*f4d0;void*f4d8;void*f4e0;void*f4e8;void*f4f0;void*f4f8;void*f500;void*f508;void*f510;void*f518;void*f520;void*f528;void*f530;void*f538;void*f540;void*f548;void*f550;void*f558;void*f560;void*f568;void*f570; void*signal578;void*signal580;void*field588;void*signal590;};
struct hknpBodyId{unsigned value;hknpBodyId(unsigned v):value(v){}bool isValid()const{return value!=0x7fffffff;}};
void FUN_1416a5250(void*,void*);void*FUN_1414c1bb0(World*,unsigned,hknpBodyId);void FUN_1414be860(World*,hknpBodyId*,unsigned,unsigned);
struct Allocator{struct VTable{void*slot0;void*slot1;void*slot2;void*slot3;void(*Free)(Allocator*,void*,int);}*vtable;};extern Allocator DAT_14382a4d0;
extern void*DAT_142e00168[];extern void*DAT_142c4a7c0[];
struct ManifoldArray{void*data;unsigned size;int capacity;void Clear(){size=0;if(capacity>=0)DAT_14382a4d0.vtable->Free(&DAT_14382a4d0,data,(capacity&0x3fffffff)*64);data=0;capacity=(int)0x80000000;}};
class hkBaseObject{public:virtual~hkBaseObject(){}};
template<class T>class hkRefPtr{public:T*p;~hkRefPtr(){if(p)p->Drop();p=0;}};
class hknpCharacterRigidBody:public hkBaseObject{public:void*field8;hknpBodyId m_bodyId;unsigned field14;HavokReference*m_shape;World*m_world;hkRefPtr<HavokReference>m_listener;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;ManifoldArray manifold;virtual~hknpCharacterRigidBody();};
hknpCharacterRigidBody::~hknpCharacterRigidBody(){if(m_world){FUN_1416a5250(&m_world->signal578,this);FUN_1416a5250(&m_world->signal580,this);FUN_1416a5250(&m_world->signal590,this);if(m_bodyId.isValid()){FUN_1416a5250(FUN_1414c1bb0(m_world,2,m_bodyId),this);FUN_1414be860(m_world,&m_bodyId,1,1);}}m_shape->Drop();manifold.Clear();}
}   // namespace f4m_141a71a40
