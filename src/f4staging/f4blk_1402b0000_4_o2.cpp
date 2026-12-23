// src/f4staging/f4blk_1402b0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"

// @f4 0x1402b4090
namespace f4m_1402b4090 {
struct Object_1402b4090;
struct Object2_1402b4090;
struct Object3_1402b4090;
struct Object4_1402b4090;
struct Object5_1402b4090;
struct Object6_1402b4090;
struct Object7_1402b4090;
struct Object8_1402b4090;

struct Object_1402b4090
{
    Object2_1402b4090* m0;
    uint8_t pad8[0x8];
    Object3_1402b4090* m10;
    void* m18;
    void* m20;
};

struct Object2_1402b4090
{
    unsigned char m0;
};

struct Object3_1402b4090
{
    uint8_t pad0[0x40];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > m40;
    uint8_t pad44[0xc];
    Object5_1402b4090* m50;
};

struct Object4_1402b4090
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object5_1402b4090
{
    virtual void unk0();
    virtual void* unk8();
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <class Handle>
class BSPointerHandleManager
{
public:
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

struct StackObj28_1402b4090
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
};

extern float DAT_142c48d68;
extern "C" void* FUN_14000ac90(void*, void*);
extern "C" void* FUN_140299250(void*, void*, void*);
extern "C" void* FUN_1402b85f0(void*, void*);

int FUN_1402b4090(Object_1402b4090* apArg1, Object4_1402b4090* apArg2)
{
    StackObj28_1402b4090 tmp;
    void* tmp2;
    float tmp3;
    unsigned char tmp4;
    tmp.m0 = apArg1->m10;
    tmp3 = DAT_142c48d68;
    tmp.m8 = &tmp2;
    void* value = apArg1->m18;
    tmp.m10 = apArg1->m20;
    tmp2 = apArg2;
    tmp.m18 = &tmp3;
    tmp.m20 = &tmp4;
    tmp4 = 0;
    FUN_1402b85f0(value, &tmp);
    apArg1->m0->m0 = tmp4;
    if (apArg1->m0->m0 != 0)
    {
        if ((void*)apArg1->m10->m50 != (void*)apArg2)
        {
            Object3_1402b4090* value6 = apArg1->m10;
            Object5_1402b4090* value7 = apArg1->m10->m50;
            if (apArg2 != 0)
            {
                void* value4 = apArg1->m10;
                void* value5 = apArg1->m10->m50;
                _InterlockedIncrement((long*)&apArg2->m8);
                value6 = (Object3_1402b4090*)value4;
                value7 = (Object5_1402b4090*)value5;
            }
            value6->m50 = (Object5_1402b4090*)apArg2;
            if (value7 != 0)
            {
                if (_InterlockedDecrement((long*)&value7->m8) == 0)
                {
                    value7->unk8();
                }
            }
        }
        const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorHandle = apArg1->m10->m40;
        NiPointer<TESObjectREFR> spactorhandle;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorHandle, spactorhandle);
        FUN_140299250((spactorhandle->cFormType == 0x41 ? (void*)spactorhandle.m_pObject : 0), &apArg1->m10->m50->m10, apArg1->m10);
        BSHandleRefObject* sub = static_cast<BSHandleRefObject*>(spactorhandle.m_pObject);
        sub->DecRefCount();
        return 1;
    }
    return 0;
}
}   // namespace f4m_1402b4090

// @f4 0x1402b4a20
namespace f4m_1402b4a20 {
extern "C" unsigned char DAT_1461e0900[];

extern "C" void FUN_141d0e530(void* __restrict a, void* b, void* c, uint32_t d, uint32_t e);
extern "C" void FUN_1402ad390(void* __restrict p);
extern "C" uint32_t FUN_141b9d810(void* p, uint32_t a);
extern "C" void FUN_141b9d510(void* p, uint32_t a, uint32_t b, bool c);

int FUN_1402b4a20(uint64_t* __restrict a1, intptr_t a2)
{
    int ret_p2;
    uint32_t n;
    FUN_141d0e530(DAT_1461e0900, *(void**)(a2 + 0x100), (void*)(0x60 + a2), 0x70, 1u);
    *(uint32_t*)(a2 + 0xf8) = *(uint32_t*)(a2 + 0xc0);
    FUN_1402ad390((void*)a2);
    int32_t v = *(uint32_t*)(0x9c + a2);
    if (v != 255)
        *(uint32_t*)*a1 = v;
    void* p = *(void**)(a2 + 0x1f0);
    void* geom;
    geom = ((void* (*)(void*))(*(void***)p)[0x1d8 / 8])(p);

    auto t1 = *(1 + a1);
    n = FUN_141b9d810(geom, *(uint32_t*)(t1 + 0x94));
    if (n != 0) {
        uint32_t i = 0;
        uint32_t mask = i + 1;
        for (; i < n; ) {
            if (*(uint32_t*)(a2 + 0x98) & mask)
                FUN_141b9d510(geom, *(uint32_t*)(*(a1 + 1u) + 0x94), i, false);
            mask = (mask << 1) | (mask >> 31);
            i++;
            if (i >= n) break;
        }
        { ret_p2 = 1; goto exit_p2; }
    }
    if (*(uint32_t*)(a2 + 0x98) > 0)
          FUN_141b9d510(geom, *(uint32_t*)(*(1 + a1) + 0x94), 0xff, false);
      ret_p2 = 1;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_1402b4a20
