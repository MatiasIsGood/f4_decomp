// src/f4staging/f4blk_140130000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "Setting.h"

// @f4 0x14013d180
namespace f4m_14013d180 {
class BSHandleRefObject : public NiRefObject {
public:
    enum { kRefCountMask = 0x3FF };

    virtual ~BSHandleRefObject();

    uint32_t QRefCount() const { return m_uiRefCount & kRefCountMask; }
};

template <uint32_t T_BITS, uint32_t T_AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t m_uiHandle;
};

class TESObjectREFR;
extern "C" uint32_t DAT_1438cce04;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) {
        m_kHandle.m_uiHandle = arOther.m_kHandle.m_uiHandle;
    }
    explicit BSPointerHandle(uint32_t auiHandle) {
        m_kHandle.m_uiHandle = auiHandle;
    }

    Handle m_kHandle;
};

class HandleManager {};

template <class ObjectType, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<ObjectType, BSUntypedPointerHandle<21, 5> > CreateHandle(ObjectType* apObject);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    __forceinline BSPointerHandle<TESObjectREFR> GetHandle() {
        if (this && QRefCount() == 0) {
            return BSPointerHandle<TESObjectREFR>(DAT_1438cce04);
        }
        BSPointerHandle<TESObjectREFR> tmp = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
        return BSPointerHandle<TESObjectREFR>(tmp.m_kHandle.m_uiHandle);
    }

    void* refrState[28];
};

template <class T1, class T2>
class NiTMapItem {};

template <class T>
class DFALL {};

template <class Allocator, class Key, class Value>
class NiTMapBase {
public:
    virtual ~NiTMapBase();
    bool RemoveAt(Key aKey);
    void SetAt(Key aKey, Value aVal);
};

template <class Key, class Value>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<Key, Value> >, Key, Value> {};

namespace Destructible {
    NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int>& QDestructibleObjects();
}

enum MEM_CONTEXT : int32_t {
    kMemContextDestructible = 0x56
};

class AutoMemContext {
public:
    __forceinline explicit AutoMemContext(uint32_t aeContext)
        : m_uiPrevContext(DAT_146a8c9c0) {
        DAT_146a8c9c0 = aeContext;
    }
    __forceinline ~AutoMemContext() {
        DAT_146a8c9c0 = m_uiPrevContext;
    }

    uint32_t m_uiPrevContext;
};

class DestructibleObjectData;

class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    DestructibleObjectData* pData;

    static void SetSelfDamage(TESObjectREFR* apRef, unsigned int aiSelfDamage);
};

// src: PC_PDB_2019 0x14013d180
void BGSDestructibleObjectForm::SetSelfDamage(TESObjectREFR* apRef, unsigned int aiSelfDamage) {
    AutoMemContext context(kMemContextDestructible);
    BSPointerHandle<TESObjectREFR> href = apRef->GetHandle();
    if (aiSelfDamage == 0) {
        Destructible::QDestructibleObjects().RemoveAt(href);
    } else {
        Destructible::QDestructibleObjects().SetAt(href, aiSelfDamage);
    }
}
}   // namespace f4m_14013d180
