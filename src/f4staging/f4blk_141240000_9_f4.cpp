// src/f4staging/f4blk_141240000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141249d70
namespace f4m_141249d70 {
// src: PC_PDB_2019 0x141249d70 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, virtual slots)


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (members, constructors, the copy constructor and assignment it declares, operator+=, operator*)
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

    NiPoint3& operator+=(const NiPoint3& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }

    NiPoint3 operator*(float fScalar) const { return NiPoint3(x * fScalar, y * fScalar, z * fScalar); }

    float x;
    float y;
    float z;
};

// NiPoint3::UNIT_Z (src: PDB 1.10.155), a static member the shared map does not name
extern NiPoint3 DAT_1438487c0;

// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator+); a point held in one SSE register,
// 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(*this, pt)); }
};

// src: PDB 1.10.155 (member)
class NiPoint4
{
public:
    float m_pt[4];
};

// src: PDB 1.10.155 (member)
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;    // 00
    NiPoint3 m_Translate;  // 30
    float m_fScale;        // 3C
};

// src: PDB 1.10.155 (member, GetWorldTranslate)
class NiAVObject : public NiRefObject
{
public:
    const NiPoint3& GetWorldTranslate() const { return m_kWorld.m_Translate; }

    uint8_t unknown010[0x60];
    NiTransform m_kWorld;  // 70
};

// src: PDB 1.10.155 (base)
class NiNode : public NiAVObject
{
};

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator=, Acquire, Release and their parameter, the
// conversion, operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* previous = m_pObject;
            m_pObject = Acquire(apObject);
            Release(previous);
        }
        return *this;
    }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, GetPtr, operator== with a pointer)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }

    bool operator==(const T* apPtr) const { return pPtr == apPtr; }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (base)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class HandleManager;

// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (GetSmartPointer and its parameters); a header template member the game keeps out of line
// (its copy for actors is 0x140023870, where this body is exact)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted, or none when its entry is free, of another age or of another object
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (members)
struct OBJ_REFR
{
    NiPoint3A Angle;     // 00
    NiPoint3A Location;  // 10
    uint8_t unknown020[0x10];
};

// src: PDB 1.10.155 (bases, member; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0x90];
    OBJ_REFR data;  // C0
    uint8_t unknown0F0[0x20];
};

// TESObjectREFR::pPlayerRefr (src: PDB 1.10.155), a static member the shared map does not name
extern TESObjectREFR* DAT_1459d6fd0;

// src: PDB 1.10.155 (the virtual destructor; the size, 0x18)
class MagicTarget
{
public:
    virtual ~MagicTarget();

private:
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (enumerator)
enum SIT_SLEEP_STATE
{
    SIT_SLEEP_NORMAL = 0
};

// src: PDB 1.10.155 (the destructor in slot 0, DoGetSitSleepState in slot 36, GetSitSleepState); the other slots by
// their offset
class ActorState
{
public:
    virtual ~ActorState();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const = 0;

    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }
};

// src: PDB 1.10.155 (bases, GetEyeLevel)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    float GetEyeLevel() const;
};

// src: PDB 1.10.155 (base)
class PlayerCharacter : public Actor
{
};

// pPlayer (src: PDB 1.10.155), the player character, a global the shared map does not name
extern NiPointer<PlayerCharacter> DAT_145aa4388;

class TESCameraState;

// src: PDB 1.10.155 (members; the size, 0x38)
class TESCamera
{
public:
    virtual ~TESCamera();

    uint8_t unknown008[0x18];
    NiPointer<NiNode> spCameraRoot;                                                  // 20
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spCurrentState;  // 28
    uint8_t unknown030[0x8];
};

// src: PDB 1.10.155 (base, members, GetCameraPosition, Get1stPersonCameraPosition, QIsIn1stPerson, QCameraEquals)
class PlayerCamera : public TESCamera
{
public:
    bool GetCameraPosition(NiPoint3& arPosition, bool abAddPlayerPos);
    void Get1stPersonCameraPosition(NiPoint3& arPosition);

    bool QIsIn1stPerson() const { return QCameraEquals(0); }

    uint8_t unknown038[0x2C];
    BSPointerHandle<Actor> hCameraTarget;  // 64
    uint8_t unknown068[0x78];
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> CameraStatesA[13];  // E0
    uint8_t unknown148[0x40];
    NiPoint3 bufferedCameraPos;  // 188
    uint8_t unknown194[0x13];
    bool bCameraPosBuffered;  // 1A7

private:
    bool QCameraEquals(unsigned int auiState) const;
};

// The player camera's instance: the pinstanceS of BSTSingletonSDMBase<BSTSDMTraits<PlayerCamera,
// BSTSingletonSDMOpStaticBuffer<PlayerCamera> > >::QInstancePtr (src: PDB 1.10.155), not named in the shared map
extern PlayerCamera* DAT_1458ceb28;

// src: PC_PDB_2019 0x14124e7f0 (function name, parameter name)
// Whether the camera is in the given state. A function of this unit (its own copy is at 0x14124e7f0, where this text
// is exact), defined here, written inline only so the checker accepts a second definition: the original unit defined
// it beside this function, and the compiler inlines it here, as in the game.
inline bool PlayerCamera::QCameraEquals(unsigned int auiState) const
{
    return spCurrentState.GetPtr() && spCurrentState == CameraStatesA[auiState].GetPtr();
}

// The camera's position, worked out once and kept until the buffer is cleared: for the player in first person (not
// sitting or sleeping), the first-person camera position (moved by the player's position when asked); else the camera
// root's world position; else the target's eye level above its position. Only the first two count as found.
bool PlayerCamera::GetCameraPosition(NiPoint3& arPosition, bool abAddPlayerPos)
{
    bool bfound = false;
    NiPointer<Actor> sptarget;
    if (bCameraPosBuffered)
    {
        arPosition = bufferedCameraPos;
        return true;
    }

    if (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCameraTarget, sptarget))
    {
        if (sptarget == DAT_1459d6fd0 && DAT_1458ceb28->QIsIn1stPerson() &&
            sptarget->GetSitSleepState() == SIT_SLEEP_NORMAL)
        {
            Get1stPersonCameraPosition(arPosition);
            if (abAddPlayerPos)
                arPosition += DAT_145aa4388->data.Location;
            bfound = true;
        }
        else if (spCameraRoot)
        {
            arPosition = spCameraRoot->GetWorldTranslate();
            bfound = true;
        }
        else
        {
            arPosition = sptarget->data.Location + DAT_1438487c0 * sptarget->GetEyeLevel();
        }
        bCameraPosBuffered = true;
        bufferedCameraPos = arPosition;
    }
    return bfound;
}
}   // namespace f4m_141249d70
