// src/f4staging/f4blk_141dc0000_a_f4_mhkmasktocmpfdat142e44090-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142e44090
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3.h"
#include "BSTEventSource.h"
extern "C" __declspec(align(16)) const int DAT_142e44090[16 * 4];

// @f4 0x141dca1a0
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141dca1a0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142e44090
   // the float comparison mask table

extern unsigned long DAT_145b02f18;   // hkMonitorStream's thread-local slot
extern const char DAT_142c630d0[];    // the timer end command
extern int DAT_146542c34;
extern const float DAT_143855238;       // fHk2BSScaleSC

// src: hk2014 monitor stream layout (as in other matched units)
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// An array whose first elements live in a stack buffer, the rest on the heap.  // src: reasoned (hk2014 hkLocalArray)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = hkAllocateStack<T>(capacity);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (!wasReallocated())
            this->clear();
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    bool wasReallocated() const { return m_localMemory != this->m_data; }

    T* m_localMemory;
    int m_initialCapacity;
};

class hknpSolverData;
class bhkNPCollisionObject;
template <class T> class NiPointer;

// src: reasoned (64-byte contact record)
class hknpCharacterRigidBody
{
public:
    struct ContactPointInfo
    {
        hkVector4f m_position;           // 00
        hkVector4f m_normal;             // 10
        hkVector4f m_velocity;           // 20
        hkVector4f m_bodyInfo;           // 30
    };

    hkUint8 m_unk00[0x98];
    int m_numContacts;                   // 98  src: reasoned
};

class bhkCharacterRigidBody
{
public:
    void* m_vtable;                                       // 00
    void* m_owner;                                        // 08
    hknpCharacterRigidBody* m_characterRigidBody;         // 10  src: reasoned
};

// src: reasoned (the event carries the controller's position in game units)
class bhkCharacterMoveFinishEvent
{
public:
    NiPoint3 kPosition;
};

template <>
class BSTEventSource<bhkCharacterMoveFinishEvent>
{
public:
    void Notify(const bhkCharacterMoveFinishEvent& arEvent);

    BSSpinLock mLock;
    BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

class bhkCharacterController
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void GetPositionImpl(hkVector4f& arPos, bool abApplyCenterOffset) const;   // 1a8

    bool CalculatePitchAndRoll();

    hkUint8 m_unk08[0x28];
    BSTEventSource<bhkCharacterMoveFinishEvent> kMoveFinishEventSource;   // 30  src: reasoned
    hkUint8 m_unk88[0x108];
    hkVector4f kVelocityMod;                                             // 190 src: reasoned
    hkUint8 m_unk1a0[0x160];
    hkUint32 uiFlags;                                                    // 300 src: reasoned
    hkUint8 m_unk304[0x14c];
};

class hknpCharacterRigidBodyListener
{
public:
    virtual ~hknpCharacterRigidBodyListener();
    hkUint8 m_unk08[0x8];
};

bool FUN_141d80ff0(bhkCharacterController* apController);   // bhkNPCollisionObject::IsPendingAddToWorld (folded body)

class bhkCharRigidBodyController : public bhkCharacterController, public hknpCharacterRigidBodyListener
{
public:
    void AfterWholePhysicsUpdate(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>* apDeferredReleaseColObjs);

private:
    void PostCollide(hknpCharacterRigidBody* apCharRigidBody, hknpSolverData* apSolverData,
                     hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator>& arContacts,
                     BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>* apDeferredReleaseColObjs);
    void CheckStickyCollisions();

public:
    bhkCharacterRigidBody CharRigidBody;   // 460
};

// src: PC_PDB_2019 0x141dca1a0
void bhkCharRigidBodyController::AfterWholePhysicsUpdate(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>* apDeferredReleaseColObjs)
{
    hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = "TtRB-FinishPhysicsStep";
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }

    if (DAT_146542c34 == 0 && !FUN_141d80ff0(this))
    {
        hkLocalArray<hknpCharacterRigidBody::ContactPointInfo> tempContactA(10);
        PostCollide(CharRigidBody.m_characterRigidBody, 0, tempContactA, apDeferredReleaseColObjs);
    }

    hkVector4f posHK;
    GetPositionImpl(posHK, true);
    const bool bSkipMoveFinishEvent = (uiFlags >> 17) & 1;
    NiPoint3 kPosition;
    kPosition.x = posHK.getComponent(0).getReal() * DAT_143855238;
    kPosition.y = posHK.getComponent(1).getReal() * DAT_143855238;
    kPosition.z = posHK.getComponent(2).getReal() * DAT_143855238;
    if (!bSkipMoveFinishEvent)
    {
        bhkCharacterMoveFinishEvent kEvent;
        kEvent.kPosition = kPosition;
        kMoveFinishEventSource.Notify(kEvent);
    }

    CheckStickyCollisions();
    kVelocityMod.setZero();
    if (CharRigidBody.m_characterRigidBody)
        CharRigidBody.m_characterRigidBody->m_numContacts = 0;
    const bool bSkipPitchAndRoll = (uiFlags >> 22) & 1;
    if (!bSkipPitchAndRoll)
        CalculatePitchAndRoll();

    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = DAT_142c630d0;
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }
}
}   // namespace f4m_141dca1a0
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
