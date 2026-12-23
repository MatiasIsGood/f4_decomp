// src/f4staging/f4blk_140fe0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x140fe6220
namespace f4m_140fe6220 {
uint64_t FUN_140699520(uint32_t);
uint64_t FUN_140fbdf70(uint64_t);
uint64_t FUN_140699530(uint32_t);
uint64_t FUN_140fbe050(uint64_t, uint64_t);
uint64_t FUN_140dff920(uint64_t);
uint64_t FUN_1406a4a90(uint64_t, uint64_t);
uint64_t FUN_140fbfd70(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140fe6220_99 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t DAT_145aa4388;

void FUN_140fe6220(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value101 == 0)) {
        const uint32_t value281 = *reinterpret_cast<const uint32_t*>(value101 + 0x4);
        const uint64_t callResult311 = FUN_140699520(value281);
        if (!(static_cast<uint8_t>(callResult311) == 0)) {
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg2);
            FUN_140fbdf70((value441 + 0x20));
            const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint32_t value591 = *reinterpret_cast<const uint32_t*>(value561 + 0x4);
            const uint64_t callResult621 = FUN_140699530(value591);
            if (!(static_cast<uint8_t>(callResult621) == 0)) {
                const uint64_t value711 = *reinterpret_cast<const uint64_t*>(arg2);
                const uint8_t value741 = *reinterpret_cast<const uint8_t*>(value711 + 0x122);
                if (!((value741 & 2) == 0)) {
                    const uint64_t value831 = DAT_145aa4388;
                    outputValue1 = 0;
                    const uint64_t callResult991 = FUN_140dff920(value831);
                    const uint64_t value1091 = *reinterpret_cast<const uint64_t*>(callResult991);
                    FUN_1406a4a90(value1091, reinterpret_cast<uintptr_t>(&outputValue1));
                    const uint64_t value1171 = *reinterpret_cast<const uint64_t*>(arg2);
                    FUN_140fbfd70((value1171 + 0x20), reinterpret_cast<uintptr_t>(&outputValue1));
                    const uint64_t value1341 = outputValue1;
                    if (!(value1341 == 0)) {
                        const uint32_t atomicValue1441 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value1341)->value));
                        if (!(atomicValue1441 != 0)) {
                            const uint64_t value1501 = *reinterpret_cast<const uint64_t*>(value1341);
                            reinterpret_cast<DispatchInterface140fe6220_99*>(value1341)->Invoke();
                        }
                    }
                }
            }
            const uint64_t value1561 = *reinterpret_cast<const uint64_t*>(arg2);
            FUN_140fbe050((value1561 + 0x20), arg2);
            const uint64_t value1711 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint8_t value1741 = *reinterpret_cast<const uint8_t*>(value1711 + 0x121);
            if (!((value1741 & 1) == 0)) {
                *reinterpret_cast<uint32_t*>(value1711 + 0xe4) = (*reinterpret_cast<const uint32_t*>(value1711 + 0xe4) | 0x20);
            }
            *reinterpret_cast<uint32_t*>(arg1 + 0x68) = 0;
            *reinterpret_cast<uint8_t*>(arg1 + 0xc8) = 0;
        }
    }
}
}   // namespace f4m_140fe6220

// @f4 0x140fe64a0
namespace f4m_140fe64a0 {
uint64_t FUN_140024370(uint64_t);
uint64_t FUN_140d73a00(uint64_t);

extern uint8_t DAT_1437b30c0;
extern uint64_t DAT_145aa4388;

bool FUN_140fe64a0(uint64_t arg1)
{
    bool result;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x40);
    if (!(value61 != 0)) {
        const uint8_t value151 = DAT_1437b30c0;
        if (!(value151 != 0)) {
            const uint64_t value241 = DAT_145aa4388;
            const uint64_t callResult311 = FUN_140024370(value241);
            if (!(static_cast<uint8_t>(callResult311) != 0)) {
                const uint64_t value401 = DAT_145aa4388;
                const uint64_t callResult471 = FUN_140d73a00(value401);
                if (!(callResult471 == 0)) {
                    const uint32_t value571 = *reinterpret_cast<const uint32_t*>(callResult471 + 0x300);
                    if (!((static_cast<uint8_t>((value571 >> 8)) & 1) == 0)) {
                        const uint64_t value701 = *reinterpret_cast<const uint64_t*>(arg1 + 0xa8);
                        result = value701 == 0;
                    } else {
                        result = static_cast<bool>(0);
                    }
                } else {
                    result = static_cast<bool>(0);
                }
            } else {
                result = static_cast<bool>(0);
            }
        } else {
            result = static_cast<bool>(0);
        }
    } else {
        result = static_cast<bool>(0);
    }
    return result;
}
}   // namespace f4m_140fe64a0

// @f4 0x140fe6690
namespace f4m_140fe6690 {
struct ReferenceCount
{
    virtual void Destroy(uint32_t deleteFlags);
    virtual void DeleteThis();
    long count;
};

struct ObjectReference
{
    uint8_t formData[0x20];
    ReferenceCount references;
};
struct ReferenceOwner
{
    uint8_t ownerData[0xa8];
    ObjectReference* reference;
};

void FUN_140fcb600(ObjectReference* reference);
uint32_t* FUN_140411410(ObjectReference* reference, uint32_t* handle);
void FUN_140d241c0(const uint32_t* handle);

void FUN_140fe6690(ReferenceOwner* owner)
{
    if (owner->reference)
    {
        FUN_140fcb600(owner->reference);
        {
            uint32_t handle;
            FUN_140d241c0(FUN_140411410(owner->reference, &handle));
        }

        if (owner->reference)
        {
            ReferenceCount* references = &owner->reference->references;
            owner->reference = 0;
            if (!(_InterlockedDecrement(&references->count) & 0x3ff))
                return references->DeleteThis();
        }
    }
}
}   // namespace f4m_140fe6690

// @f4 0x140fe6710
namespace f4m_140fe6710 {
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& rhs) : handle(rhs.handle) {}
    bool operator==(const BSPointerHandle& rhs) const { return handle.iHandle == rhs.handle.iHandle; }
    Handle handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR {
public:
    bool GetEssential(bool abCheckProtected) const;
    float DifficultyLevelAdjustHealthModifier(float afHealthDamage);
    bool WouldKill(float afDamage);
};

class VATSCommand {
public:
    void* vtable;
    BSPointerHandle<TESObjectREFR> hTarget;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

class HitData {
public:
    static float PredictVATSCommandHealthDamage(const BSTSmartPointer<VATSCommand>& aspCommand);
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apPtr) : pPtr(apPtr) {}
    T& operator*() const { return *pPtr; }
    BSTArrayIterator& operator++()
    {
        ++pPtr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& rhs) const { return pPtr != rhs.pPtr; }
    T* pPtr;
};

struct VATSCommandArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSTSmartPointer<VATSCommand> T;
    BSTArrayIterator<T> begin()
    {
        T* first = 0;
        if (size) {
            first = (T*)data;
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (!size) {
            last = 0;
        } else {
            last = (T*)data + size;
        }
        return BSTArrayIterator<T>(last);
    }
};

class VATS {
public:
    bool CalculateProbableKillShot(Actor* apTarget);

    void* weaponFiredSink;
    void* projectileSink;
    void* hitSink;
    void* deathSink;
    void* singleton;
    VATSCommandArray CommandsA;
};

struct KillShotCalculator {
    Actor* pTarget;
    BSPointerHandle<TESObjectREFR> hTarget;
    float fDamage;
};

// src: PC_PDB_2019 0x140fe6710
bool VATS::CalculateProbableKillShot(Actor* apTarget)
{
    bool bResult = false;
    if (apTarget && !apTarget->GetEssential(false)) {
        uint32_t uiLifeState = (*(const uint32_t*)((const char*)apTarget + 0x130) >> 17) & 0xf;
        if (uiLifeState == 0 || uiLifeState == 3 || uiLifeState == 8) {
            KillShotCalculator calculator = { apTarget, apTarget->GetHandle(), 0.0f };
            for (BSTSmartPointer<VATSCommand>& spCommand : CommandsA) {
                VATSCommand* pCommand = spCommand.pObject;
                if (pCommand && pCommand->hTarget == calculator.hTarget) {
                    calculator.fDamage += calculator.pTarget->DifficultyLevelAdjustHealthModifier(
                        HitData::PredictVATSCommandHealthDamage(spCommand));
                }
            }
            if (apTarget->WouldKill(calculator.fDamage)) {
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_140fe6710

// @f4 0x140fe6aa0
namespace f4m_140fe6aa0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

// Reference count in the low ten bits, handle state above them.
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

class Projectile : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

class VATSCameraContext
{
public:
    void ClearContext();
};

class VATS
{
public:
    void ClearCurrentCamera();

    void* pEventSinks[4];
    void* pSingletonBuffer;
    BSTArray<void*> CommandsA;
    int eMode;
    VATSCameraContext* rCameraContext;
    float fCastingAfterKillDelay;
    NiPointer<Projectile> spFirstProjectile;
    NiPointer<Projectile> spLastProjectile;
    float fFakeShotCounter;
    void* pMeleeAttack;
    void* spVATSLight;
    int iKillCount;
    float fMagicTimeSlowdown;
    float fPlayerMagicTimeSlowdown;
    void* spVATSTarget;
    void* spVATSAttacker;
    void* spStranger;
    void* spPredictionProjectile;
    void* spReloadCommand;
    void* spSightedCommand;
    float fVATSPlaybackTimer;
    float fVATSCommandTimer;
};

// src: PC_PDB_2019 0x140fe6aa0
void VATS::ClearCurrentCamera()
{
    rCameraContext->ClearContext();
    spFirstProjectile = 0;
    spLastProjectile = 0;
    fVATSCommandTimer = 0.0f;
}
}   // namespace f4m_140fe6aa0

// @f4 0x140fe6f70
namespace f4m_140fe6f70 {
typedef unsigned char (*Callback)(__int64);
typedef void (*Callback2)(__int64, int, __int64, float);
unsigned char FUN_1400243e0(__int64);
unsigned char FUN_140699520(int);
unsigned char FUN_140699530(int);
int FUN_140daa580(__int64, __int64, int);
__int64 FUN_140df7770(__int64);
__int64 FUN_140fe7350();
void FUN_140feccf0(__int64, __int64);

void FUN_140fe6f70(__int64 obj, __int64 obj2, __int64 obj3, __int64 obj4)
{
    unsigned char flag;
    __int64 ptr;
    __int64 value;
    if (*(__int64*)((char*)obj4 + 0x18) != 0) {
        *(int*)((char*)obj4 + 0x58) = 2;
        *(unsigned char*)((char*)obj3 + 0x121) &= (unsigned char)247;
        flag = ((Callback)*(__int64*)((char*)*(__int64*)obj4 + 0x28))(obj4);
        *(unsigned char*)((char*)obj3 + 0x121) &= (unsigned char)239;
        *(unsigned char*)((char*)obj3 + 0x121) |= (unsigned char)((unsigned char)(flag & 1) << 4);
        if ((*(unsigned char*)((char*)obj3 + 0x121) & 16) != 0) {
            if (*(unsigned char*)((char*)obj + 0xca) == 0) {
                if (FUN_140699520((unsigned int)*(int*)((char*)obj3 + 4)) != 0) {
                    *(unsigned char*)((char*)obj + 0xca) = 1;
                    if (*(__int64*)((char*)obj + 0x90) != 0) {
                        if (FUN_140699530((unsigned int)*(int*)((char*)obj3 + 4)) != 0) {
                            if (FUN_1400243e0(obj2) != 0) {
                                ptr = *(__int64*)((char*)obj + 0x90);
                                value = *(unsigned char*)((char*)ptr + 0x1a) == 65 ? ptr : 0;
                                if (value != 0) {
                                    if ((int)(unsigned int)FUN_140daa580(value, obj2, 3) <= 0) {
                                        *(unsigned char*)((char*)obj3 + 0x122) |= (unsigned char)32;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            ((Callback2)*(__int64*)((char*)*(__int64*)((char*)obj2 + 0x58) + 0x30))(obj2 + 88, 2, FUN_140df7770(obj2), -*(float*)((char*)obj3 + 0x108));
            FUN_140feccf0(FUN_140fe7350(), obj3);
        }
    }
}
}   // namespace f4m_140fe6f70
