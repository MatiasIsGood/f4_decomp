// src/f4staging/f4blk_1402b0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <math.h>
#include <intrin.h>

// @f4 0x1402b20e0
namespace f4m_1402b20e0 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
extern void* FUN_141b0efd0(MemoryManager* self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();

class NiCloningProcess {};
class BSCloningProcess : public NiCloningProcess {};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();
    long m_uiRefCount;
};
class NiObject : public NiRefObject {
public:
    NiObject* Clone(NiCloningProcess& kCloning) throw();
};
class NiObjectNET;
extern void FUN_141b97810(NiObjectNET* self, const BSFixedString& amName) throw();
class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    char pad18[0x30 - 0x18];
    void SetName(const BSFixedString& amName) throw() { FUN_141b97810(this, amName); }
};
template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer& operator=(T* apObject) throw() {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->m_uiRefCount);
            m_pObject = apObject;
            if (pOld) {
                unsigned int newRefCount = _InterlockedDecrement(&pOld->m_uiRefCount);
                if (newRefCount == 0)
                    pOld->DeleteThis();
            }
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};
class NiPoint4 {
public:
    float x, y, z, w;
    NiPoint4& operator=(const NiPoint4& p) throw() { float fw = p.w, fz = p.z, fy = p.y, fx = p.x; x = fx; y = fy; z = fz; w = fw; return *this; }
};
class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
class NiAVObject;
class NiCollisionObject : public NiObject {
public:
    NiAVObject* m_pSceneObject;
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void SetSceneObject(NiAVObject* apSceneObject) throw();
};
class NiAVObject : public NiObjectNET {
public:
    NiTransform m_kLocal;
    char pad70[0x100 - 0x70];
    NiPointer<NiCollisionObject> m_spCollisionObject;
    void SetCollisionObject(NiCollisionObject* apCollisionObject) throw() {
        m_spCollisionObject = apCollisionObject;
        if (m_spCollisionObject && m_spCollisionObject->m_pSceneObject != this)
            m_spCollisionObject->SetSceneObject(this);
    }
};
class NiNode : public NiAVObject {
public:
    NiNode(unsigned int uiChildArraySize) throw();
    char pad108[0x140 - 0x108];
    static void* operator new(unsigned __int64 aSize) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), aSize, 0x10, true);
    }
    static void operator delete(void*) throw();
};

namespace BSDismember {
// src: PC_PDB_2019 0x1402b20e0
NiNode* CloneBone(NiNode* apBone, BSCloningProcess& arCProc, bool abCollisionNeeded)
{
    NiNode* pClone = new NiNode(0);
    pClone->SetName(apBone->m_kName);
    pClone->m_kLocal.m_Translate = apBone->m_kLocal.m_Translate;
    pClone->m_kLocal.m_Rotate = apBone->m_kLocal.m_Rotate;
    pClone->m_kLocal.m_fScale = fabsf(apBone->m_kLocal.m_fScale);
    if (abCollisionNeeded && apBone->m_spCollisionObject)
        pClone->SetCollisionObject(static_cast<NiCollisionObject*>(apBone->m_spCollisionObject->Clone(arCProc)));
    return pClone;
}
}
}   // namespace f4m_1402b20e0
