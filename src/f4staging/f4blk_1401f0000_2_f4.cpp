// src/f4staging/f4blk_1401f0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1401f2d20
namespace f4m_1401f2d20 {
class BGSKeyword;
class ExtraDataList;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
    volatile long m_uiRefCount;  // 08
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class TESObjectREFR;

class ObjectRefHandle {
public:
    ObjectRefHandle() : uiHandle(0) {}
    ObjectRefHandle(const ObjectRefHandle& aRhs) : uiHandle(aRhs.uiHandle) {}
    uint32_t uiHandle;
};

struct OBJ_REFR {
    float fAngle[3];          // 00
    float fLocation[3];       // 0c
    void* pPad18;             // 18
    TESForm* pObjectReference;  // 20
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    ObjectRefHandle FUN_140411410();              // GetHandle
    TESObjectREFR* FUN_140481000(BGSKeyword* apKeyword);  // GetLinkedRef

    char unk30[0xc0 - 0x30];
    OBJ_REFR data;                 // c0
    char unkE8[0x100 - 0xe8];
    ExtraDataList* spExtraList;    // 100
};

bool FUN_14000ac90(const ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arSmartPointer);  // GetSmartPointer

struct CopyLinkedContainerFunctor {
    NiPointer<TESObjectREFR>* pContainer;
};

class ExtraDataList {
public:
    void FUN_1402262b0(const CopyLinkedContainerFunctor& arFunctor, BGSKeyword* apKeyword);  // ForEachLinkedRefChild
};

extern BGSKeyword* DAT_1458dffe8;
extern BGSKeyword* DAT_1458dff40;

namespace Workshop {
void CopyLinkedContainerContents(TESObjectREFR& arRefr);
}

// src: PC_PDB_2019 0x1401f2d20
void Workshop::CopyLinkedContainerContents(TESObjectREFR& arRefr)
{
    NiPointer<TESObjectREFR> spcont;
    if (arRefr.data.pObjectReference->cFormType == 0x1f)
        FUN_14000ac90(arRefr.FUN_140411410(), spcont);
    else
        spcont = arRefr.FUN_140481000(DAT_1458dffe8);

    CopyLinkedContainerFunctor functor = { &spcont };
    arRefr.spExtraList->FUN_1402262b0(functor, DAT_1458dff40);
}
}   // namespace f4m_1401f2d20

// @f4 0x1401f2f60
namespace f4m_1401f2f60 {
struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockCount;
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        FUN_141b10930(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            FUN_141b10bf0(m_lock);
        }
    }
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj1f2f60 {
    uint8_t unk00[0x100];
    Inner100* inner100;
};

extern void* DAT_1458dff40;
extern Obj1f2f60* FUN_14008dc80(Inner100* inner, void* key, uint8_t flag);
extern void* FUN_140080680(void* sub, uint8_t key);
extern bool FUN_1401f7840(void* e, Obj1f2f60* self);

// src: PC_PDB_2019 0x1401f2f60
bool fn_1401f2f60(Obj1f2f60* self) {
    Obj1f2f60* other = FUN_14008dc80(self->inner100, DAT_1458dff40, 1);
    if (other) {
        Inner100* inner = other->inner100;
        void* e;
        {
            ScopedReadLock guard(&inner->lock20);
            e = FUN_140080680(inner->sub8, 0xbf);
        }
        if (e && FUN_1401f7840(e, self)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1401f2f60
