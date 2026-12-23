// src/f4staging/f4blk_140180000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x140182510
namespace f4m_140182510 {
struct FUN_140182510_Struct {
    uint64_t unk00;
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
};

extern "C" bool FUN_140182510(FUN_140182510_Struct* self)
{
    uint8_t result = reinterpret_cast<uint8_t (*)(FUN_140182510_Struct*)>(
        *reinterpret_cast<uint64_t*>(self->unk00 + 0x188))(self);
    bool flag = (result == 0);
    if (flag) {
        uint8_t* ptr = reinterpret_cast<uint8_t*>(self->unkE0);
        uint32_t value = ptr[0x1A];
        if (value == 0x2D || value == 0x33) {
            flag = false;
        }
    }
    return flag;
}
}   // namespace f4m_140182510

// @f4 0x140182560
namespace f4m_140182560 {
void* FUN_140182560(void* owner, void** list)
{
    return list[7];
}
}   // namespace f4m_140182560

// @f4 0x140182570
namespace f4m_140182570 {
struct Object;

struct Object
{
    virtual void vf0();
    int m8;
    virtual void* vf1();
};

__declspec(noalias) void* FUN_140182a40(void*, void*, int);
extern "C" __declspec(noalias) void* FUN_140182b50(void*, void*, int);

static __forceinline void Help_1(Object*& tmp)
{
    if (tmp != 0)
    {
        if ((_InterlockedDecrement((long*)&tmp->m8)) == 0)
        {
            tmp->vf1();
        }
    }
}

static __forceinline void Help_2(Object*& tmp)
{
    tmp = 0;
}

void FUN_140182570(void* __restrict apArg1, int apArg2, unsigned char apArg3)
{
    union { Object* tmp; unsigned char pad_1[8]; };
    Help_2(tmp);
    if ((uint8_t)apArg3 != 0)
    {
        FUN_140182b50(apArg1, &tmp, apArg2);
    }
    else
    {
        FUN_140182a40(apArg1, &tmp, apArg2);
    }
    Help_1(tmp);
}
}   // namespace f4m_140182570

// @f4 0x1401825f0
namespace f4m_1401825f0 {
class BGSDecalManager;
class BSTempEffect;
class BSTriShape;
class MemoryManager;
void FUN_1401825f0(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3);
class BGSDecalManager {
    friend void FUN_1401825f0(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3);
private:
    void QueueSkinnedDecal(BSTempEffect *, BSTriShape *);
};
class MemoryManager {
    friend void FUN_1401825f0(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern float DAT_1436d8640;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1458d4e78;

uint64_t FUN_140730720(uint8_t *, uint8_t *, float, uint8_t *);

uint8_t FUN_141b97810(uint64_t, uint64_t *);
uint64_t FUN_141b98920(uint8_t *, uint32_t);

inline uint32_t decref_43(int64_t * v2, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v2);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v3 + 8))(v3);
    }
    return count;
}

void FUN_1401825f0(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3)
{
    uint8_t *v1;
    int64_t *v2;
    int64_t *v3;
    uint8_t *this_00;
    uint8_t *v4;
    uint8_t *this_01;
    uint64_t v5;

    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0xd0, 0, false)));
    v5 = 0;
    if (this_00 != (uint8_t *)0x0) {
        v4 = (uint8_t *)FUN_140730720(this_00,a1,DAT_1436d8640,a3);
        if (v4 != (uint8_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v4 + 8));
        }
    }
    else {
        v4 = (uint8_t *)0x0;
    }
    if (*(int64_t *)(a1 + 0xa8) == 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        this_01 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x140, 0x10, true)));
        if (this_01 != (uint8_t *)0x0) {
            v5 = FUN_141b98920(this_01,0);
        }
        *(uint64_t *)(a1 + 0xa8) = v5;
        FUN_141b97810(v5,(uint64_t *)(&DAT_1458d4e78));
        (*(void (**)(uint8_t *, uint64_t, bool))(*(int64_t *)a2 + 0x1d0))(a2,*(uint64_t *)(a1 + 0xa8),true);
    }
    v2 = *(int64_t **)(a1 + 0xa8);
    v3 = *(int64_t **)(v4 + 0x60);
    if (v3 != v2) {
        if (v2 != (int64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v2 + 1));
        }
        *(int64_t **)(v4 + 0x60) = v2;
        if (v3 != (int64_t *)0x0) {
            v2 = v3 + 1;
            decref_43(v2, v3);
        }
    }
    ((BGSDecalManager *)(self))->QueueSkinnedDecal((BSTempEffect *)(v4), (BSTriShape *)(a3));
    v1 = v4 + 8;
    if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)v4 + 8))(v4);
    }
    return;
}
}   // namespace f4m_1401825f0

// @f4 0x140182760
namespace f4m_140182760 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual __int64 Unk_3B();
};
struct VObject3 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual __int64 Unk_3B();
};
struct VObject4 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
};
struct VObject5 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02(__int64);
};
struct VObject6 {
    virtual void Unk_00();
    virtual void Unk_01();
};
struct VObject7 {
    virtual void Unk_00();
    virtual void Unk_01();
};

void FUN_140182760(__int64 obj, __int64 obj2, __int64 obj3)
{
    struct Locals {
        __int64 first;
        __int64 second;
        int third;
        int unused;
    } locals;
    __int64 ptr2;
    __int64 value;
    __int64 ptr4;
    unsigned int value2;
    __int64 ptr5;
    __int64 ptr6;
    __int64 value3;
    __int64 ptr8;
    __int64 ptr9;
    __int64 ptr10;
    int value4;
    __int64 ptr11;
    int value5;
    __int64 ptr12;
    int value6;
    __int64 ptr = 0;
    locals.first = ptr;
    locals.second = ptr;
    if (obj2 != 0) {
        ptr8 = (__int64)(int*)((char*)obj2 + 8);
        _InterlockedIncrement((long*)ptr8);
        ptr = locals.second;
        locals.first = obj2;
    }
    if (ptr != obj3) {
        ptr2 = ptr;
        if (obj3 != 0) {
            ptr9 = (__int64)(int*)((char*)obj3 + 8);
            _InterlockedIncrement((long*)ptr9);
        }
        ptr = obj3;
        locals.second = obj3;
        if (ptr2 != 0) {
            ptr10 = (__int64)(int*)((char*)ptr2 + 8);
            value4 = _InterlockedDecrement((long*)ptr10);
            if (value4 == 0) {
                *(__int64*)ptr2;
                ((VObject*)ptr2)->Unk_01();
            }
            ptr = locals.second;
        }
    }
    if (obj2 != 0) {
        if (*(__int64*)((char*)obj2 + 0x60) != 0) {
            if (obj3 != 0) {
                if (*(__int64*)((char*)obj3 + 0x140) != 0) {
                    *(__int64*)obj3;
                    value = ((VObject2*)obj3)->Unk_3B();
                    if (value != 0) {
                        *(__int64*)obj3;
                        ptr4 = ((VObject3*)obj3)->Unk_3B();
                        value2 = *(int*)((char*)obj3 + 0x160);
                        if ((unsigned int)*(int*)((char*)ptr4 + 0x34) <= value2) {
                            ptr5 = locals.first;
                            *(__int64*)ptr5;
                            ((VObject4*)ptr5)->Unk_28();
                            ptr6 = obj + 128;
                            value3 = (__int64)&locals;
                            *(__int64*)ptr6;
                            locals.third = 2;
                            ((VObject5*)ptr6)->Unk_02(value3);
                        }
                    }
                    ptr = locals.second;
                }
            }
        }
    }
    if (ptr != 0) {
        ptr11 = (__int64)(int*)((char*)ptr + 8);
        value5 = _InterlockedDecrement((long*)ptr11);
        if (value5 == 0) {
            *(__int64*)ptr;
            ((VObject6*)ptr)->Unk_01();
        }
    }
    __int64 ptr7 = locals.first;
    if (ptr7 != 0) {
        ptr12 = (__int64)(int*)((char*)ptr7 + 8);
        value6 = _InterlockedDecrement((long*)ptr12);
        if (value6 == 0) {
            *(__int64*)ptr7;
            ((VObject7*)ptr7)->Unk_01();
        }
    }
}
}   // namespace f4m_140182760

// @f4 0x140182880
namespace f4m_140182880 {
class BGSDecalNode : public NiRefObject
{
public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* pParent;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(this->data)[auiIndex];
    }

    void EraseFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        uint32_t uiRemaining = this->size - auiIndex - auiCount;
        uint32_t uiMoveCount = (uiRemaining < auiCount) ? uiRemaining : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            (*this)[auiIndex + i].~T();
        this->MoveItems(this->data, auiIndex, this->size - uiMoveCount, uiMoveCount, sizeof(T));
        this->size -= auiCount;
    }
};

class BGSDecalManager
{
private:
    void UpdateDecalNodeA();

    uint8_t unk00[0x2198];
    BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator> DecalNodeA;
    uint32_t uiDecalNodeARemoveIter;
};

// src: PC_PDB_2019 0x140182880
void BGSDecalManager::UpdateDecalNodeA()
{
    uint32_t uiCount = DecalNodeA.size;
    if (uiCount)
    {
        uint32_t uiIndex = uiDecalNodeARemoveIter;
        uint32_t uiLimit = (uiCount > 16) ? 16 : uiCount;
        uint32_t uiLastIndex = uiCount - 1;
        uint32_t uiIter = 0;
        do
        {
            if (uiIndex > uiLastIndex)
                uiIndex = 0;

            if (!DecalNodeA[uiIndex]->pParent)
            {
                DecalNodeA.EraseFast(uiIndex, 1);
                --uiCount;
                --uiLastIndex;
                if (uiCount < uiLimit)
                    uiLimit = uiCount;
            }
            else
            {
                ++uiIndex;
            }
            ++uiIter;
        } while (uiIter < uiLimit);
        uiDecalNodeARemoveIter = uiIndex;
    }
}
}   // namespace f4m_140182880

// @f4 0x1401829a0
namespace f4m_1401829a0 {
// src: PC_PDB_2019 0x1401829a0

struct BSTempEffectD {
    virtual void Unk0();
    virtual void Destroy();
    volatile long refCount;
    uint8_t pad0[0x1c];
    uint32_t effectID;

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() {
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(&refCount);
        if (newRefCount == 0) Destroy();
    }
};

struct NiPointerD {
    BSTempEffectD* m_pObject;
    NiPointerD& operator=(BSTempEffectD* object) {
        BSTempEffectD* previous = m_pObject;
        if (previous != object) {
            if (object) object->IncRefCount();
            m_pObject = object;
            if (previous) previous->DecRefCount();
        }
        return *this;
    }
};

struct ArrayD {
    BSTempEffectD** data;
    uint8_t pad0[8];
    uint32_t count;
    uint8_t pad1[4];
};

struct BGSDecalManagerD {
    uint8_t pad0[0x21b8];
    ArrayD kDecalA;
    uint32_t uiNextDecalWriteIdx;
    uint8_t pad1[4];
    ArrayD kPermanentDecalA;
};

bool FindDecal(BGSDecalManagerD* self, NiPointerD& arTempEffect, unsigned int uiEffectID, bool abPermanent)
{
    ArrayD* arr = abPermanent ? &self->kPermanentDecalA : &self->kDecalA;
    uint32_t i = 0;
    bool found = false;
    for (; i < arr->count && !found; ++i) {
        BSTempEffectD* p = self->kPermanentDecalA.data[i];
        if (p->effectID == uiEffectID) {
            arTempEffect = p;
            found = true;
        }
    }
    return found;
}
}   // namespace f4m_1401829a0

// @f4 0x140182a40
namespace f4m_140182a40 {
class NiRTTI;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    long IncRefCount() { return _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&uiRefCount);
        if (lRefCount == 0)
            DeleteSelf();
        return lRefCount;
    }

    long uiRefCount;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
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

class TESObjectCELL;

// Field names are inferred from construction and update.
class BSTempEffect : public NiObject
{
public:
    float fLifetime;
    TESObjectCELL* pCell;
    float fAge;
    bool bInitialized;
    unsigned int uiEffectID;
};

namespace BSDeferredDecal
{
    // Only the field read here has a known place; the rest are not used here.
    class BSDFDecal : public NiRefObject
    {
    public:
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiUnknown30;   // meaning unknown
        uint64_t uiUnknown38;   // meaning unknown
        uint64_t uiUnknown40;   // meaning unknown
        uint64_t uiUnknown48;   // meaning unknown
        uint64_t uiUnknown50;   // meaning unknown
        uint64_t uiUnknown58;   // meaning unknown
        uint64_t uiUnknown60;   // meaning unknown
        uint64_t uiUnknown68;   // meaning unknown
        uint64_t uiUnknown70;   // meaning unknown
        uint64_t uiUnknown78;   // meaning unknown
        uint64_t uiUnknown80;   // meaning unknown
        uint64_t uiUnknown88;   // meaning unknown
        uint64_t uiUnknown90;   // meaning unknown
        uint64_t uiUnknown98;   // meaning unknown
        uint64_t uiUnknownA0;   // meaning unknown
        uint64_t uiUnknownA8;   // meaning unknown
        uint64_t uiUnknownB0;   // meaning unknown
        uint64_t uiUnknownB8;   // meaning unknown
        float fUnknownC0;          // meaning unknown (set to 1.0 by the constructor)
        unsigned short usUnknownC4; // meaning unknown (a constructor argument)
    };
}

extern NiRTTI DAT_1458d45f0;    // BSTempEffectScreenSpaceDecal::ms_RTTI (class in an anonymous namespace)

namespace
{
    class BSTempEffectScreenSpaceDecal : public BSTempEffect
    {
    public:
        bool bUnknown30;                               // meaning unknown
        NiPointer<BSDeferredDecal::BSDFDecal> spDecal;   // name is a guess
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    void Remove(uint32_t auiIndex, uint32_t auiCount);
};

class BGSDecalEmitter;
class BGSDecalNode;

template <class T, class Op>
class BSTSingletonSDM
{
public:
    unsigned int uiUnknown00;   // meaning unknown
};

class BSTSingletonSDMOpStaticBuffer;

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
};

template <class T, unsigned int N>
class BSTCommonStaticMessageQueue : public BSTMessageQueue<T>
{
public:
    // Storage the lockless queue object is constructed into (placement new in the manager's constructor).
    __declspec(align(128)) char cQueueBuffer[0x2000];
    void* pQueue;
};

class BGSDecalManager : public BSTSingletonSDM<BGSDecalManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    struct PendingSkinnedDecal;

private:
    bool RemoveDecal(NiPointer<BSTempEffect>& arTempEffect, unsigned int uiEffectID);

public:
    BSDeferredDecal::BSDFDecal* GetDecal(BSTempEffect* apEffect) const
    {
        return static_cast<BSTempEffectScreenSpaceDecal*>(apEffect)->spDecal;
    }

public:
    unsigned int uiDecalsThisFrame;
    unsigned int uiSkinnedDecalsThisFrame;
    unsigned int uiDecalCount;
    unsigned int uiSkinnedDecalCount;
    BSTCommonStaticMessageQueue<PendingSkinnedDecal, 128> PendingSkinnedDecalAttachQueue;
    BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator> DecalEmitterA;
    BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator> DecalNodeA;
    unsigned int uiDecalNodeARemoveIter;
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> kDecalA;
    unsigned int uiNextDecalWriteIdx;
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> kPermanentDecalA;
    unsigned int uiDynamicObjects[63];   // a real array in the class (252 bytes)
};

// src: PC_PDB_2019 0x140182a40
bool BGSDecalManager::RemoveDecal(NiPointer<BSTempEffect>& arTempEffect, unsigned int uiEffectID)
{
    bool bRemoved = false;
    for (uint32_t i = 0; i < kDecalA.size && !bRemoved; ++i)
    {
        BSTempEffect* pEffect = kDecalA[i];
        if (pEffect->uiEffectID == uiEffectID)
        {
            if (pEffect->GetRTTI() == &DAT_1458d45f0)
            {
                unsigned short usIndex = GetDecal(pEffect)->usUnknownC4;
                bool bCounted = GetDecal(pEffect) && usIndex != 0;
                if (bCounted && usIndex > 1)
                {
                    unsigned int uiIndex = (usIndex >> 1) - 1;
                    --uiDynamicObjects[uiIndex];
                }
            }
            arTempEffect = pEffect;
            kDecalA.Remove(i, 1);
            bRemoved = true;
        }
    }
    return bRemoved;
}
}   // namespace f4m_140182a40

// @f4 0x140182b50
namespace f4m_140182b50 {
class TESObjectCELL;

class BSTempEffect : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        long lCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (lCount == 0)
            DeleteThis();
    }

    float fLifetime;           // 0x10
    TESObjectCELL* pCell;      // 0x18
    float fAge;                // 0x20
    bool bInitialized;         // 0x24
    unsigned int uiEffectID;   // 0x28
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& ptr) { return operator=(ptr.m_pObject); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t uiIndex) { return static_cast<T*>(data)[uiIndex]; }
    uint32_t QSize() const { return size; }
    void Remove(uint32_t uiIndex, uint32_t uiCount);
};

struct PendingSkinnedDecalQueue
{
    char storage[0x2100];
};

class BGSDecalManager
{
public:
    unsigned int uiSingletonFlag;              // 0x0
    unsigned int uiDecalsThisFrame;            // 0x4
    unsigned int uiSkinnedDecalsThisFrame;     // 0x8
    unsigned int uiDecalCount;                 // 0xc
    unsigned int uiSkinnedDecalCount;          // 0x10
    char unk14[0x6c];                          // 0x14
    PendingSkinnedDecalQueue PendingSkinnedDecalAttachQueue;   // 0x80
    BSTArray<void*, BSTArrayHeapAllocator> DecalEmitterA;      // 0x2180
    BSTArray<void*, BSTArrayHeapAllocator> DecalNodeA;         // 0x2198
    unsigned int uiDecalNodeARemoveIter;                       // 0x21b0
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> kDecalA;            // 0x21b8
    unsigned int uiNextDecalWriteIdx;                                            // 0x21d0
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> kPermanentDecalA;   // 0x21d8
    unsigned int uiDynamicObjects[63];                                           // 0x21f0

private:
    bool RemovePermanentDecal(NiPointer<BSTempEffect>& arTempEffect, unsigned int uiEffectID);
};

// src: PC_PDB_2019 0x140182b50
bool BGSDecalManager::RemovePermanentDecal(NiPointer<BSTempEffect>& arTempEffect, unsigned int uiEffectID)
{
    bool bRemoved = false;
    for (unsigned int i = 0; i < kPermanentDecalA.QSize() && !bRemoved; ++i)
    {
        BSTempEffect* pEffect = kPermanentDecalA[i];
        if (pEffect->uiEffectID == uiEffectID)
        {
            arTempEffect = pEffect;
            kPermanentDecalA.Remove(i, 1);
            bRemoved = true;
        }
    }
    return bRemoved;
}
}   // namespace f4m_140182b50

// @f4 0x140182c10
namespace f4m_140182c10 {
// Picks a stencil reference for a dynamic object's decals (reusing the one already on its geometry, or the first
// free slot) and pushes it to every lighting shader in the object's scene graph.

class NiRTTI;
class NiNode;
class BSGeometry;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void Unk08();
    virtual const NiRTTI* GetRTTI() const;   // 0x10
    virtual void Unk18();
    virtual NiNode* IsNode();                // 0x20
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual BSGeometry* IsGeometry();        // 0x40
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T* m_pBase;                // 0x08
    unsigned short m_usMaxSize;
    unsigned short m_usSize;   // 0x12

    T& GetAt(unsigned int auiIndex) const { return m_pBase[auiIndex]; }
};

class NiNode : public NiAVObject
{
public:
    char pad008[0x118];
    NiTObjectArray<NiAVObject*> m_kChildren;   // 0x120
};

class BSShaderProperty
{
public:
    virtual ~BSShaderProperty();
    virtual void Unk08();
    virtual const NiRTTI* GetRTTI() const;   // 0x10
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    void UpdateStencilRef(unsigned short ausStencilRef);

    char pad008[0xda];
    unsigned short usStencilRef;   // 0xe2
};

extern const NiRTTI DAT_146721908;   // BSLightingShaderProperty's RTTI

class BSGeometry : public NiAVObject
{
public:
    char pad008[0x130];
    BSShaderProperty* spShaderProperty;   // 0x138
};

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

// The two scene-graph visitors (lambdas in the original).
struct FindStencilRef_
{
    unsigned short* pStencilRef;
    unsigned int* puiIndex;
};

struct SetStencilRef_
{
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry) const
    {
        BSShaderProperty* pProperty = apGeometry->spShaderProperty;
        bool bLighting = pProperty ? pProperty->GetRTTI() == &DAT_146721908 : false;
        if (bLighting)
        {
            BSLightingShaderProperty* pLighting = static_cast<BSLightingShaderProperty*>(pProperty);
            if (pLighting->usStencilRef != *pStencilRef)
            {
                pLighting->usStencilRef = *pStencilRef;
                pLighting->UpdateStencilRef(*pStencilRef);
            }
        }
        return BSVisit::BSVISIT_CONTINUE;
    }

    unsigned short* pStencilRef;
};

// BSVisit::TraverseScenegraphGeometries for each visitor.
BSVisit::BSVisitControl FUN_1401850e0(NiAVObject* apObject, FindStencilRef_& arFunctor);
BSVisit::BSVisitControl FUN_140185020(NiAVObject* apObject, SetStencilRef_& arFunctor);

inline BSVisit::BSVisitControl TraverseSetStencilRef_(NiAVObject* apObject, SetStencilRef_& arFunctor)
{
    BSVisit::BSVisitControl eResult = BSVisit::BSVISIT_CONTINUE;
    if (apObject)
    {
        BSGeometry* pGeometry = apObject->IsGeometry();
        if (pGeometry)
            return arFunctor(pGeometry);
        NiNode* pNode = apObject->IsNode();
        if (pNode)
        {
            unsigned int uiCount = pNode->m_kChildren.m_usSize;
            for (unsigned int i = 0; i < uiCount && eResult != BSVisit::BSVISIT_STOP; ++i)
                eResult = FUN_140185020(pNode->m_kChildren.GetAt(i), arFunctor);
        }
    }
    return eResult;
}

class BGSDecalManager
{
public:
    void UpdateDecalLighting(NiAVObject& arAVObject, unsigned short& arStencilRef);

    char pad0000[0x21f0];
    unsigned int uiDynamicObjects[63];   // 0x21f0
};

// src: PC_PDB_2019 0x140182c10
void BGSDecalManager::UpdateDecalLighting(NiAVObject& arAVObject, unsigned short& arStencilRef)
{
    arStencilRef = 1;
    unsigned int uiindex = 0xffffffff;
    FindStencilRef_ find = { &arStencilRef, &uiindex };
    FUN_1401850e0(&arAVObject, find);
    if (uiindex == 0xffffffff)
    {
        for (unsigned int i = 0; i < 63; ++i)
        {
            if (!uiDynamicObjects[i])
            {
                uiindex = i;
                arStencilRef = static_cast<unsigned short>(i * 2 + 3);
                break;
            }
        }
    }
    if (uiindex != 0xffffffff)
        ++uiDynamicObjects[uiindex];

    SetStencilRef_ set = { &arStencilRef };
    TraverseSetStencilRef_(&arAVObject, set);
}
}   // namespace f4m_140182c10

// @f4 0x140182d90
namespace f4m_140182d90 {
struct FUN_140182d90_Struct {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint16_t unk06;
    void* unk08;
    void* unk10;
};

extern "C" FUN_140182d90_Struct* FUN_140182d90(FUN_140182d90_Struct* self, void* src_ptr, void* r8_ptr, uint32_t r9_val)
{
    self->unk10 = nullptr;

    if (src_ptr != nullptr)
    {
        _InterlockedIncrement((long*)((uint8_t*)src_ptr + 8));
        self->unk10 = src_ptr;
    }

    self->unk08 = r8_ptr;
    self->unk00 = r9_val;
    self->unk04 = 0;

    return self;
}
}   // namespace f4m_140182d90

// @f4 0x140182dc0
namespace f4m_140182dc0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140182dc0_3c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface140182dc0_27 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_140182dc0(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value131 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = 0;
        const uint32_t atomicValue301 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue301 != 0)) {
            const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface140182dc0_27*>(value131)->Invoke();
        }
    }
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value421 == 0)) {
        const uint32_t atomicValue511 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value421)->value));
        if (!(atomicValue511 != 0)) {
            const uint64_t value571 = *reinterpret_cast<const uint64_t*>(value421);
            reinterpret_cast<DispatchInterface140182dc0_3c*>(value421)->Invoke();
        }
    }
}
}   // namespace f4m_140182dc0
