// src/f4staging/f4blk_141c20000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include <atomic>

// @f4 0x141c21020
namespace f4m_141c21020 {
void FUN_141c2bd50();

void FUN_141c21020(void)
{
    FUN_141c2bd50();
    return;
}
}   // namespace f4m_141c21020

// @f4 0x141c21030
namespace f4m_141c21030 {
void FUN_141c2bd80();

void FUN_141c21030(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c21030

// @f4 0x141c21040
namespace f4m_141c21040 {
void FUN_141c2bd70();

void FUN_141c21040(void)
{
    FUN_141c2bd70();
    return;
}
}   // namespace f4m_141c21040

// @f4 0x141c21050
namespace f4m_141c21050 {
void FUN_141c2bd60();

void FUN_141c21050(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c21050

// @f4 0x141c21060
namespace f4m_141c21060 {
void FUN_141c2bd40();

void FUN_141c21060(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c21060

// @f4 0x141c21070
namespace f4m_141c21070 {
__declspec(thread) uint8_t tlsPad_141c21070[0x9c0];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern uint32_t DAT_1467347b4;
extern uint32_t DAT_145c0aa48;
extern uint32_t DAT_145c0aa4c;
extern uint32_t DAT_145c0aa50;
extern uint32_t DAT_145c0aa54;
extern float DAT_14384aa60;
extern float DAT_14384aa64;
extern float DAT_14384aa68;
extern __declspec(thread) int32_t DAT_146a8c9c0;

extern uint8_t DAT_142e1d968[];

void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
void FUN_141c2cc50(void* object);
void FUN_141c211e0(void* self, void* clone, void* process);

struct Interpolator_141c21070
{
    void* vptr;                  
    uint32_t unk08;              
    uint32_t unk0c;              
    uint32_t unk10;              
    uint32_t unk14;              
    uint16_t flags;              
    uint16_t unk1a;              
    uint32_t unk1c;              
    uint32_t unk20;              
    uint32_t unk24;              
    uint32_t unk28;              
    uint32_t unk2c;              
    uint32_t unk30;              
    uint32_t unk34;              
    uint32_t unk38;              
    uint32_t unk3c;              
    float unk40;                 
    uint32_t unk44;              
    uint32_t unk48;              
    uint16_t unk4c;              
    uint16_t unk4e;              
    uint32_t unk50;              
    uint32_t unk54;              
    uint32_t unk58;              
    uint32_t unk5c;              
    uint32_t unk60;              
    uint32_t unk64;              
    float unk68;                 
    float unk6c;                 
    float unk70;                 
    uint32_t unk74;              
};

struct AllocationContextScope_141c21070
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

// src: PC_PDB_2019 0x141c21070
Interpolator_141c21070* FUN_141c21070(Interpolator_141c21070* self, void* process)
{
    AllocationContextScope_141c21070 scope;
    scope.Enter(0x74);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    Interpolator_141c21070* clone = (Interpolator_141c21070*)FUN_141b0efd0(&DAT_1438cc980, 0x78, 0, false);
    if (clone != 0)
    {
        FUN_141c2cc50(clone);
        clone->vptr = DAT_142e1d968;
        (&clone->flags)[0] = 0;
        clone->unk28 = 0;
        clone->unk2c = 0;
        clone->unk30 = 0;
        clone->unk34 = 0;
        clone->unk58 = DAT_145c0aa48;
        clone->unk5c = DAT_145c0aa4c;
        clone->unk60 = DAT_145c0aa50;
        clone->unk64 = DAT_145c0aa54;
        clone->unk68 = DAT_14384aa60;
        clone->unk6c = DAT_14384aa64;
        clone->unk70 = DAT_14384aa68;
        (&clone->flags)[0] = 0;
        clone->unk1c = 0;
        clone->unk20 = 0;
        (&clone->flags)[0] &= 0xffcb;
        clone->unk44 = 0;
        clone->unk48 = 0;
        clone->unk54 = 1;
        clone->unk4c = 0;
        (&clone->flags)[0] &= 0xffbf;
        (&clone->flags)[0] |= 2;
        clone->unk50 = 0;
        *(uint64_t*)&clone->unk38 = 0;
        clone->unk40 = -1.0f;
        (&clone->flags)[0] |= 1;
        clone->unk74 = 0xff7fffff;
    }
    else
    {
        clone = 0;
    }
    FUN_141c211e0(self, clone, process);
    scope.Leave();
    return clone;
}
}   // namespace f4m_141c21070

// @f4 0x141c211e0
namespace f4m_141c211e0 {
// src: PC_PDB_2019 0x141c211e0

class NiCloningProcess;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

class NiObject : public NiRefObject {
protected:
    NiObject();
public:
    void CopyMembers(NiObject* dest, NiCloningProcess& data);
    virtual const class NiRTTI* GetRTTI() const;
    virtual class NiNode* IsNode();
    virtual const class NiNode* IsNode() const;
    virtual class NiSwitchNode* IsSwitchNode();
    virtual class BSFadeNode* IsFadeNode();
    virtual class BSMultiBoundNode* IsMultiBoundNode();
    virtual class BSGeometry* IsGeometry();
    virtual class NiTriStrips* IsTriStrips();
    virtual class BSTriShape* IsTriShape();
    virtual class BSDynamicTriShape* IsDynamicTriShape();
    virtual class BSSegmentedTriShape* IsSegmentedTriShape();
    virtual class BSSubIndexTriShape* IsSubIndexTriShape();
    virtual class NiGeometry* IsNiGeometry();
    virtual class NiTriBasedGeom* IsNiTriBasedGeom();
    virtual class NiTriShape* IsNiTriShape();
    virtual class NiParticles* IsParticlesGeom();
    virtual class NiParticleSystem* IsParticleSystem();
    virtual class BSLines* IsLinesGeom();
    virtual class NiLight* IsLight();
    virtual class bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual class bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual class bhkRigidBody* IsBhkRigidBody();
    virtual class bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual class bhkNPCollisionObject* IsBhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
};

template<class T> class NiPointer {
public:
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
    void operator=(T* value) {
        T* old = ptr;
        if (old != value) {
            if (value)
                _InterlockedIncrement(&value->refCount);
            ptr = value;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
    }
private:
    T* ptr;
};


class NiPosData : public NiObject
{
public:
    unsigned int keyCount;
};
class NiFloatData : public NiObject {};

struct NiQuaternion { float w, x, y, z; };
class NiInterpolator : public NiObject
{
protected:
    float lastInterpolationTime;
};

class NiKeyBasedInterpolator : public NiInterpolator
{
public:
    void CopyMembers(NiKeyBasedInterpolator* pkDest, NiCloningProcess& kCloning)
    {
        FUN_141c2c970(pkDest, kCloning);
    }
private:
    // This entry forwards to NiInterpolator::CopyMembers.
    void FUN_141c2c970(NiKeyBasedInterpolator*, NiCloningProcess&);
};

template<class T, class Owner> class NiTFlags
{
public:
    T bits;
    bool Get(unsigned int bit) const { return ((bits >> bit) & 1) != 0; }
    void Set(unsigned int bit, bool value)
    {
        T mask = static_cast<T>(1u << bit);
        if (value)
            bits |= mask;
        else
            bits &= ~mask;
    }
};

void* NiMalloc(size_t size);

class NiPathInterpolator : public NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiPathInterpolator* pkDest, NiCloningProcess& kCloning);
    float GetTotalPathLength() const;

private:
    void SetConstVelocity(bool value)
    {
        m_uFlags.Set(4, value);
        if (value && m_uFlags.Get(0))
        {
            m_fTotalLength = GetTotalPathLength();
            m_uFlags.Set(0, false);
        }
    }

    NiTFlags<unsigned short, NiPathInterpolator> m_uFlags;
    unsigned int m_uiLastPathIdx;
    unsigned int m_uiLastPctIdx;
    NiPointer<NiPosData> m_spPathData;
    NiPointer<NiFloatData> m_spPctData;
    float* m_pfPartialLength;
    float m_fTotalLength;
    float m_fMaxBankAngle;
    float m_fSmoothing;
    short m_sFollowAxis;
    float m_fMaxCurvature;
    int m_eBankDir;
    NiQuaternion m_kRotation;
    NiPoint3 m_kPosition;
    float m_fLastTime;
};

void NiPathInterpolator::CopyMembers(NiPathInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiKeyBasedInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_uFlags = m_uFlags;
    if (m_spPathData)
        pkDest->m_spPathData = static_cast<NiPosData*>(m_spPathData->CreateClone(kCloning));
    if (m_spPctData)
        pkDest->m_spPctData = static_cast<NiFloatData*>(m_spPctData->CreateClone(kCloning));

    pkDest->m_uFlags.Set(2, m_uFlags.Get(2));
    pkDest->m_uFlags.Set(3, m_uFlags.Get(3));
    pkDest->m_eBankDir = m_eBankDir;
    pkDest->SetConstVelocity(m_uFlags.Get(4));
    pkDest->m_uFlags.Set(5, m_uFlags.Get(5));
    pkDest->m_fMaxBankAngle = m_fMaxBankAngle;
    pkDest->m_fSmoothing = m_fSmoothing;
    pkDest->m_sFollowAxis = m_sFollowAxis;
    pkDest->m_uFlags.Set(6, m_uFlags.Get(6));
    pkDest->m_uFlags.Set(1, m_uFlags.Get(1));

    if (m_pfPartialLength)
    {
        unsigned int count = m_spPathData ? m_spPathData->keyCount : 0;
        size_t bytes = sizeof(float) * count;
        pkDest->m_pfPartialLength = static_cast<float*>(NiMalloc(bytes));
        memcpy_s(pkDest->m_pfPartialLength, count * static_cast<unsigned int>(sizeof(float)), m_pfPartialLength, bytes);
    }
    pkDest->m_fTotalLength = m_fTotalLength;
}
}   // namespace f4m_141c211e0

// @f4 0x141c213c0
namespace f4m_141c213c0 {
uint64_t FUN_141c2c980();
class DispatchInterface141c213c0_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c213c0_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c213c0_6d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c213c0_8b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c213c0_a9 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t FUN_141bb9fe0(uint64_t);

uint64_t FUN_141c213c0(uint64_t arg1, uint64_t arg2)
{
    FUN_141c2c980();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c213c0_31*>(value2)->Invoke(arg1 + 0x18, 2);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c213c0_4f*>(value6)->Invoke(arg1 + 0x54, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c213c0_6d*>(value10)->Invoke(arg1 + 0x44, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141c213c0_8b*>(value14)->Invoke(arg1 + 0x48, 4);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult5);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141c213c0_a9*>(value18)->Invoke(arg1 + 0x4c, 2);
    *reinterpret_cast<uint64_t*>(value18 + 0x8) = (*reinterpret_cast<const uint64_t*>(value18 + 0x8) + callResult6);
    FUN_141bb9fe0(arg2);
    return FUN_141bb9fe0(arg2);
}
}   // namespace f4m_141c213c0

// @f4 0x141c214a0
namespace f4m_141c214a0 {
struct SharedObject_141c214a0
{
    virtual void unk00();             
    virtual void unk08();           
    long refCount;                    
    uint32_t unk0c;                   
    int32_t unk10;                    
    uint32_t unk14;                   
    void* unk18;                      
    int32_t unk20;                    
};

struct TargetObject_141c214a0
{
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint16_t flags;                   
    uint16_t unk1a;                   
    uint32_t unk1c;                   
    uint64_t unk20;                   
    SharedObject_141c214a0* first;    
    SharedObject_141c214a0* second;   
    uint64_t unk38;                   
    float value40;                    
    uint32_t unk44;                   
    uint64_t unk48;                   
    float value50;                    
};

typedef float (*ValueFn_141c214a0)(void* context, int32_t arg);

extern void* DAT_145c0abb0;

void FUN_141c2c990(TargetObject_141c214a0* object, void* source);
SharedObject_141c214a0* FUN_141bba1a0(void* source);
float FUN_141c22060(TargetObject_141c214a0* object);

void FUN_141c214a0(TargetObject_141c214a0* object, void* source)
{
    FUN_141c2c990(object, source);

    SharedObject_141c214a0* first = FUN_141bba1a0(source);
    SharedObject_141c214a0* oldFirst = object->first;
    if (oldFirst != first)
    {
        if (first != 0)
            _InterlockedIncrement(&first->refCount);
        object->first = first;
        if (oldFirst != 0)
        {
            long remaining = _InterlockedDecrement(&oldFirst->refCount);
            if (remaining == 0)
                oldFirst->unk08();
        }
    }

    SharedObject_141c214a0* second = FUN_141bba1a0(source);
    SharedObject_141c214a0* oldSecond = object->second;
    if (oldSecond != second)
    {
        if (second != 0)
            _InterlockedIncrement(&second->refCount);
        object->second = second;
        if (oldSecond != 0)
        {
            long remaining = _InterlockedDecrement(&oldSecond->refCount);
            if (remaining == 0)
                oldSecond->unk08();
        }
    }

    object->flags |= 1;
    if (((uint8_t)(object->flags >> 4) & 1) != 0 && ((uint8_t)object->flags & 1) != 0)
    {
        float updated = FUN_141c22060(object);
        (&object->value40)[0] = updated;
        object->flags &= 0xfffe;
    }

    SharedObject_141c214a0* valueObject = object->first;
    if (valueObject != 0)
    {
        int32_t arg = valueObject->unk10;
        void* context = valueObject->unk18;
        if (arg != 0)
        {
            ValueFn_141c214a0 resolver = reinterpret_cast<ValueFn_141c214a0*>(&DAT_145c0abb0)[valueObject->unk20];
            object->value50 = resolver(context, arg);
        }
    }
}
}   // namespace f4m_141c214a0

// @f4 0x141c21590
namespace f4m_141c21590 {
// Registers the path interpolator with the stream: its base class's objects, then its position data and its
// float data when present.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// src: RTTI (NiKeyBasedInterpolator)
class NiKeyBasedInterpolator : public NiObject
{
public:
    bool FUN_141c2c9a0(NiStream& stream);   // NiKeyBasedInterpolator::RegisterStreamables, the base class's own
};

// src: RTTI (NiPosData, NiFloatData)
class NiPosData : public NiObject
{
};

class NiFloatData : public NiObject
{
};

// src: RTTI (NiPathInterpolator); its two data fields named by their RTTI types.
class NiPathInterpolator : public NiKeyBasedInterpolator
{
public:
    bool FUN_141c21590(NiStream& stream);

    unsigned char unknown010[0x18];
    NiPosData* posData;
    NiFloatData* floatData;
};

bool NiPathInterpolator::FUN_141c21590(NiStream& stream)
{
    if (!NiKeyBasedInterpolator::FUN_141c2c9a0(stream))
        return false;
    if (posData)
        posData->RegisterStreamables(stream);
    if (floatData)
        floatData->RegisterStreamables(stream);
    return true;
}
}   // namespace f4m_141c21590

// @f4 0x141c21600
namespace f4m_141c21600 {
uint64_t FUN_141c2c9b0();
class DispatchInterface141c21600_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c21600_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c21600_6d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c21600_8b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c21600_a9 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c21600_ba {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141c21600_d6 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t FUN_141c21600(uint64_t arg1, uint64_t arg2)
{
    FUN_141c2c9b0();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c21600_31*>(value2)->Invoke(arg1 + 0x18, 2);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c21600_4f*>(value6)->Invoke(arg1 + 0x54, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c21600_6d*>(value10)->Invoke(arg1 + 0x44, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141c21600_8b*>(value14)->Invoke(arg1 + 0x48, 4);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult5);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141c21600_a9*>(value18)->Invoke(arg1 + 0x4c, 2);
    *reinterpret_cast<uint64_t*>(value18 + 0x8) = (*reinterpret_cast<const uint64_t*>(value18 + 0x8) + callResult6);
    const uint64_t value23 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    reinterpret_cast<DispatchInterface141c21600_ba*>(arg2)->Invoke(value23);
    const uint64_t value26 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    return reinterpret_cast<DispatchInterface141c21600_d6*>(arg2)->Invoke(value26);
}
}   // namespace f4m_141c21600

// @f4 0x141c218b0
namespace f4m_141c218b0 {
extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;
extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    void FUN_141b0f450(void* manager, unsigned int* state);
    void* FUN_141b0efd0(void* manager, unsigned __int64 size, unsigned int alignment, bool inPlace);
    void FUN_141c2cc50(void* object);
}

struct NiTFlags_u16 {
    NiTFlags_u16() { m_uiFlags = 0; }
    unsigned short m_uiFlags;
};

// Field offsets follow the target disassembly exactly.
struct Interpolator {
    void** vtbl;
    unsigned char unk08[0x10];
    NiTFlags_u16 flags;      // +0x18
    unsigned char unk1a[2];  // +0x1a
    unsigned char unk1c[8];  // +0x1c..0x23
    unsigned long long unk28;// +0x28
    unsigned long long unk30;// +0x30
    unsigned long long unk38;// +0x38
    float unk40;             // +0x40
    unsigned char unk44[8];  // +0x44..0x4b
    unsigned short unk4c;    // +0x4c
    unsigned char unk4e[2];  // +0x4e
    unsigned int unk50;      // +0x50
    unsigned int unk54;      // +0x54
    unsigned int unk58;      // +0x58
    unsigned int unk5c;      // +0x5c
    unsigned int unk60;      // +0x60
    unsigned int unk64;      // +0x64
    float unk68;             // +0x68
    float unk6c;             // +0x6c
    float unk70;             // +0x70
    unsigned int unk74;      // +0x74
};

extern unsigned int DAT_145c0aa48;
extern unsigned int DAT_145c0aa4c;
extern unsigned int DAT_145c0aa50;
extern unsigned int DAT_145c0aa54;
extern float DAT_14384aa60;
extern float DAT_14384aa64;
extern float DAT_14384aa68;
extern void* DAT_142e1d968[];

struct AutoAllocContext {
    unsigned int prev;
    AutoAllocContext() { prev = DAT_146a8c9c0; DAT_146a8c9c0 = 0x74; }
    ~AutoAllocContext() { DAT_146a8c9c0 = prev; }
};

// src: PC_PDB_2019 0x141c218b0
Interpolator* NiPathInterpolator_CreateObject()
{
    AutoAllocContext ctx;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(DAT_1438cc980, 0x78, 0, false);
    Interpolator* object;
    if (storage) {
        FUN_141c2cc50(storage);
        unsigned long long zero = 0;
        object = (Interpolator*)storage;
        object->vtbl = DAT_142e1d968;
        unsigned short* pf = &object->flags.m_uiFlags;
        *pf = 0;
        object->unk28 = zero;
        object->unk30 = zero;
        object->unk58 = DAT_145c0aa48;
        object->unk5c = DAT_145c0aa4c;
        object->unk60 = DAT_145c0aa50;
        object->unk64 = DAT_145c0aa54;
        object->unk68 = DAT_14384aa60;
        object->unk6c = DAT_14384aa64;
        object->unk70 = DAT_14384aa68;
        *pf = 0;
        *(unsigned long long*)object->unk1c = zero;
        *pf &= 0xffcb;
        *(unsigned long long*)object->unk44 = zero;
        object->unk54 = 1;
        object->unk4c = 0;
        *pf &= 0xffbf;
        *pf |= 2;
        object->unk50 = 0;
        object->unk38 = zero;
        object->unk40 = -1.0f;
        *pf |= 1;
        object->unk74 = 0xff7fffff;
    } else {
        object = 0;
    }
    return object;
}
}   // namespace f4m_141c218b0

// @f4 0x141c21a00
namespace f4m_141c21a00 {
extern unsigned char DAT_142e1d968[];
extern unsigned char DAT_14384aa60[];
extern unsigned char DAT_14384aa64[];
extern unsigned char DAT_14384aa68[];
extern unsigned char DAT_145c0aa48[];
extern unsigned char DAT_145c0aa4c[];
extern unsigned char DAT_145c0aa50[];
extern unsigned char DAT_145c0aa54[];
void FUN_141c2cc50(__int64);

__int64 FUN_141c21a00(__int64 a0, __int64 a1, __int64 a2)
{
    unsigned short* vp9000;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1020;
    __int64 v1021;
    unsigned int v1022;
    unsigned int v1024;
    unsigned int v1025;
    unsigned int v1026;
    unsigned int v1027;
    float v1028;
    float v1029;
    float v1030;
    unsigned int v1031;
    __int64 v1032;
    __int64 t3;
    int t5;
    __int64 t7;
    int t9;
    v1004 = (__int64)((__int64)(a2));
    v1005 = (__int64)((__int64)(a1));
    v1006 = (__int64)((__int64)(a0));
    FUN_141c2cc50((__int64)((__int64)(a0)));
    v1020 = (unsigned int)((unsigned int)0);
    v1021 = (__int64)((__int64)DAT_142e1d968);
    *(__int64*)((char*)(v1006)) = (__int64)(v1021);
    vp9000 = (unsigned short*)((char*)(v1006) + 24);
    *vp9000 = (unsigned short)((unsigned short)(v1020));
    *(__int64*)((char*)(v1006) + 40) = (__int64)(v1005);
    if (v1005 != (__int64)0) {
        t3 = (__int64)((__int64)&*(int*)((char*)(v1005) + 8));
        t5 = (int)_InterlockedIncrement((long*)(t3));
    }
    *(__int64*)((char*)(v1006) + 48) = (__int64)(v1004);
    if (v1004 != (__int64)0) {
        t7 = (__int64)((__int64)&*(int*)((char*)(v1004) + 8));
        t9 = (int)_InterlockedIncrement((long*)(t7));
    }
    v1022 = (unsigned int)((int)(*(int*)DAT_145c0aa48));
    *(int*)((char*)(v1006) + 88) = (int)(v1022);
    v1024 = (unsigned int)((int)(*(int*)DAT_145c0aa4c));
    *(int*)((char*)(v1006) + 92) = (int)(v1024);
    v1025 = (unsigned int)((int)(*(int*)DAT_145c0aa50));
    *(int*)((char*)(v1006) + 96) = (int)(v1025);
    v1026 = (unsigned int)((int)(*(int*)DAT_145c0aa54));
    *(int*)((char*)(v1006) + 100) = (int)(v1026);
    v1027 = (unsigned int)((int)65483);
    v1028 = (float)((float)(*(float*)DAT_14384aa60));
    *(float*)((char*)(v1006) + 104) = (float)(v1028);
    v1029 = (float)((float)(*(float*)DAT_14384aa64));
    *(float*)((char*)(v1006) + 108) = (float)(v1029);
    v1030 = (float)((float)(*(float*)DAT_14384aa68));
    *(float*)((char*)(v1006) + 112) = (float)(v1030);
    *vp9000 = (unsigned short)((unsigned short)(v1020));
    *(__int64*)((char*)(v1006) + 28) = (__int64)(v1020);
    *vp9000 &= (unsigned short)(v1027);
    *(__int64*)((char*)(v1006) + 68) = (__int64)(v1020);
    *(int*)((char*)(v1006) + 84) = (int)((int)1);
    *(unsigned short*)((char*)(v1006) + 76) = (unsigned short)((unsigned short)(v1020));
    v1031 = (unsigned int)((int)65471);
    *vp9000 &= (unsigned short)(v1031);
    *vp9000 |= (unsigned short)2;
    *(int*)((char*)(v1006) + 80) = (int)((unsigned int)(v1020));
    *(__int64*)((char*)(v1006) + 56) = (__int64)(v1020);
    *(int*)((char*)(v1006) + 64) = (int)((int)(-1082130432));
    *vp9000 |= (unsigned short)1;
    *(int*)((char*)(v1006) + 116) = (int)((int)(-8388609));
    v1032 = (__int64)(v1006);
    return (__int64)(v1032);
}
}   // namespace f4m_141c21a00

// @f4 0x141c21b00
namespace f4m_141c21b00 {
// A reference-counted payload held by the intrusive pointers below.
// The second virtual slot frees the object when the count drops to zero.
// src: reasoned name (count at +0x08, release hook at vtable slot 1).
struct Counted {
    virtual void UnusedSlot() = 0;   // vtable slot 0
    virtual void Destroy() = 0;      // vtable slot 1
    volatile long count;             // +0x08
};

// Destroyed object: the vtable lives at +0x00, the intrusive pointers at
// +0x28 and +0x30, and a raw allocation at +0x38.  src: RTTI.
struct NiPathInterpolator {
    void* vtable;            // +0x00
    uint64_t unk08;          // +0x08
    uint64_t unk10;          // +0x10
    uint64_t unk18;          // +0x18
    uint64_t unk20;          // +0x20
    Counted* path;           // +0x28
    Counted* keys;           // +0x30
    void* buffer;            // +0x38
};

extern "C" {
extern unsigned char DAT_142e1d968[];                 // NiPathInterpolator vftable
void FUN_141b3d920(void* memory);                     // NiFree
void FUN_141c2c9d0(void* self);                       // base destructor
}

// Releases the payloads owned by an interpolator and hands it to its base
// destructor.  src: RTTI (NiPathInterpolator).
void NiPathInterpolator_Destroy(NiPathInterpolator* self)
{
    self->vtable = DAT_142e1d968;

    Counted* old = self->path;
    if (old)
    {
        self->path = nullptr;
        long remaining = _InterlockedDecrement(&old->count);
        if (remaining == 0)
            old->Destroy();
    }
    old = self->keys;
    if (old)
    {
        self->keys = nullptr;
        long remaining = _InterlockedDecrement(&old->count);
        if (remaining == 0)
            old->Destroy();
    }
    FUN_141b3d920(self->buffer);

    old = self->keys;
    if (old)
    {
        long remaining = _InterlockedDecrement(&old->count);
        if (remaining == 0)
            old->Destroy();
    }
    old = self->path;
    if (old)
    {
        long remaining = _InterlockedDecrement(&old->count);
        if (remaining == 0)
            old->Destroy();
    }

    FUN_141c2c9d0(self);
}
}   // namespace f4m_141c21b00

// @f4 0x141c21dd0
namespace f4m_141c21dd0 {
class NiPathInterpolator;

bool FUN_141c21dd0(const NiPathInterpolator*)
{
    return true;
}
}   // namespace f4m_141c21dd0

// @f4 0x141c21f70
namespace f4m_141c21f70 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    int m20; // +0x20
    uint8_t pad24[0xc];
    Object3* m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c85658[];
extern unsigned char DAT_1438cc980[];
Object2* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*, int, int);
void* FUN_141b94ee0(Object2*);
void* FUN_141c1d5a0(void*, void*, int, int);

void FUN_141c21f70(Object* apArg1, void* apArg2, int apArg3, int apArg4)
{
    if (apArg1->m30 == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00, apArg3, apArg4);
        }
        Object2* result2 = (Object2*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x28, 0, 0));
        Object2* value5;
        if (result2 != 0)
        {
            FUN_141b94ee0(result2);
            result2->m10 = 0;
            result2->m0 = DAT_142c85658;
            result2->m18 = 0;
            result2->m20 = 0;
            result2->m24 = 0;
            value5 = result2;
        }
        else
        {
            value5 = 0;
        }
        if ((void*)apArg1->m30 != (void*)value5)
        {
            Object3* value7 = apArg1->m30;
            if (value5 != 0)
            {
                void* value6 = apArg1->m30;
                _InterlockedIncrement((long*)&value5->m8);
                value7 = (Object3*)value6;
            }
            apArg1->m30 = (Object3*)value5;
            if (value7 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value7->m8);
                if (count0 == 0)
                {
                    value7->vf1();
                }
            }
        }
    }
    FUN_141c1d5a0(apArg1->m30, apArg2, apArg3, apArg4);
    apArg1->m20 = 0;
}
}   // namespace f4m_141c21f70
