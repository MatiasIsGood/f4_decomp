// src/f4staging/f4blk_141c50000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c56f90
namespace f4m_141c56f90 {
class NiCloningProcess;
class BSPointerAllocator;

class NiObject {
public:
    virtual ~NiObject() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    void Destroy() throw() { DeleteThis(); }
    void DecRefCount() throw() {
        unsigned count = _InterlockedDecrement(&m_uiRefCount);
        if (!count) Destroy();
    }
    NiObject *CreateClone(NiCloningProcess &kCloning) throw() {
        struct Dispatch { void *methods[26]; NiObject *(*clone)(NiObject *, NiCloningProcess &) throw(); };
        return (*reinterpret_cast<Dispatch **>(this))->clone(this, kCloning);
    }
    void SlotForty(int arg) throw() {
        struct Dispatch { void *methods[40]; void (*fn)(NiObject *, int) throw(); };
        (*reinterpret_cast<Dispatch **>(this))->fn(this, arg);
    }
};

class NiObjectPtr {
public:
    NiObject *m_pObject;
    NiObjectPtr(NiObject *p) throw() : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    NiObjectPtr(const NiObjectPtr &o) throw() : m_pObject(o.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiObjectPtr &operator=(NiObject *p) throw() {
        NiObject *old = m_pObject;
        if (old != p) {
            if (p) p->IncRefCount();
            m_pObject = p;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    ~NiObjectPtr() throw() { if (m_pObject) m_pObject->DecRefCount(); }
    NiObjectPtr &operator=(const NiObjectPtr &o) throw() {
        NiObject *old = m_pObject;
        if (old != o.m_pObject) {
            if (o.m_pObject) o.m_pObject->IncRefCount();
            m_pObject = o.m_pObject;
            if (old) old->DecRefCount();
        }
        return *this;
    }
};

struct ModifierItem {
    ModifierItem *m_pkNext;
    ModifierItem *m_pkPrev;
    NiObjectPtr m_element;
};

class NiTransform {
public:
    void MakeIdentity() throw();
};

struct NiPoint3 { float x, y, z; NiPoint3 &operator=(const NiPoint3 &o) throw() { x = o.x; y = o.y; z = o.z; return *this; } };
extern const NiPoint3 DAT_145c08da0;

struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
    NiBound() throw();
    NiBound(const NiPoint3 &c, const float &r) throw() { m_kCenter = c; m_fRadius = r; }
    NiBound &operator=(const NiBound &o) throw() { m_kCenter = o.m_kCenter; m_fRadius = o.m_fRadius; return *this; }
};

// The game zeroes the radius as a 32-bit integer store and reloads it as a float.
inline NiBound::NiBound() throw() { m_kCenter = DAT_145c08da0; *reinterpret_cast<unsigned *>(&m_fRadius) = 0; }

class NiParticles {
public:
    virtual void CopyMembers(NiParticles *pDest, NiCloningProcess &kCloning);
    char pad0[0x68];
    NiTransform m_kWorld;
    char pad2[0x120 - 0x71];
    NiBound m_kBound;
    char pad3[0x160 - 0x130];
    NiObjectPtr m_spData;
    char pad4[0x170 - 0x168];
};

extern void FUN_141bb6a10(NiParticles *self, NiParticles *pDest, NiCloningProcess &kCloning) throw();
extern void *FUN_141bb7450(BSPointerAllocator *self) throw();

class NiParticleSystem : public NiParticles {
public:
    ModifierItem *m_pkHead;
    ModifierItem *m_pkTail;
    unsigned m_uiCount;
    char pad[0x198 - 0x184];
    float m_fLastTime;
    char m_bResetSystem;
    char m_bDynamicBounds;
    char m_bWorldSpace;

    ModifierItem *NewItem() {
        return static_cast<ModifierItem *>(FUN_141bb7450(reinterpret_cast<BSPointerAllocator *>(&m_uiCount)));
    }
    __forceinline void AddTail(const NiObjectPtr &element) {
        ModifierItem *pkNode = NewItem();
        pkNode->m_element = element;
        pkNode->m_pkNext = 0;
        pkNode->m_pkPrev = m_pkTail;
        if (m_pkTail) m_pkTail->m_pkNext = pkNode;
        else m_pkHead = pkNode;
        m_pkTail = pkNode;
        m_uiCount++;
    }
    virtual void CopyMembers(NiParticleSystem *pDest, NiCloningProcess &kCloning);
};

// src: PC_PDB_2019 0x141c56f90
void NiParticleSystem::CopyMembers(NiParticleSystem *pkDest, NiCloningProcess &kCloning)
{
    FUN_141bb6a10(this, pkDest, kCloning);
    pkDest->m_bWorldSpace = m_bWorldSpace;
    if (m_bWorldSpace)
        m_kWorld.MakeIdentity();
    ModifierItem *pos = m_pkHead;
    while (pos) {
        NiObjectPtr &rkElement = pos->m_element;
        pos = pos->m_pkNext;
        NiObjectPtr spClone(rkElement.m_pObject->CreateClone(kCloning));
        pkDest->AddTail(spClone);
    }
    pkDest->m_fLastTime = m_fLastTime;
    pkDest->m_bDynamicBounds = m_bDynamicBounds;
    pkDest->m_spData = m_spData.m_pObject->CreateClone(kCloning);
    pkDest->m_spData.m_pObject->SlotForty(0);
    if (m_bDynamicBounds) {
        NiBound kzerobound;
        pkDest->m_kBound.m_kCenter = kzerobound.m_kCenter;
        pkDest->m_kBound.m_fRadius = kzerobound.m_fRadius;
    }
}
}   // namespace f4m_141c56f90
