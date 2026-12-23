// src/f4staging/f4blk_141d80000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141d8e900
namespace f4m_141d8e900 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& p)
    {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};

struct __declspec(align(16)) NiRow {
    float x, y, z, w;
    void Set(float newX, float newY, float newZ, float newW)
    {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
};

class NiMatrix3 {
public:
    NiRow row[3];
    NiMatrix3& operator=(const NiMatrix3& other)
    {
        for (int i = 0; i < 3; ++i) {
            const NiRow& source = other.row[i];
            row[i].Set(source.x, source.y, source.z, source.w);
        }
        return *this;
    }
};

struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiNode;
class NiAVObject;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    NiPointer& operator=(T* const& pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
};

class NiObject : public NiRefObject {
public:
    virtual const void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual0A();
    virtual void Virtual0B();
    virtual void Virtual0C();
    virtual void Virtual0D();
    virtual void Virtual0E();
    virtual void Virtual0F();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void Virtual16();
    virtual void Virtual17();
    virtual void Virtual18();
    virtual void Virtual19();
    virtual void Virtual1A();
    virtual void Virtual1B();
    virtual void Virtual1C();
    virtual void Virtual1D();
    virtual void Virtual1E();
    virtual void Virtual1F();
    virtual void Virtual20();
    virtual void Virtual21();
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Virtual25();
    virtual void Virtual26();
    virtual void Virtual27();
};

class NiCollisionObject : public NiObject {
public:
    NiAVObject* m_pkSceneObject;
    NiAVObject* GetSceneGraphObject() const { return m_pkSceneObject; }
    virtual void SetSceneGraphObject(NiAVObject* pkSceneObject);
};

class NiAVObject : public NiObject {
public:
    char pad18[0x30 - 0x18];
    NiTransform m_kLocal;
    char pad70[0x100 - 0x70];
    NiPointer<NiCollisionObject> m_spCollisionObject;
    unsigned long long m_uFlags;
    void SetBit(bool bVal, unsigned long long uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }
    void SetCollisionObject(NiCollisionObject* pkCollisionObject);
};

class NiNode : public NiAVObject {
};

inline void NiAVObject::SetCollisionObject(NiCollisionObject* pkCollisionObject)
{
    m_spCollisionObject = pkCollisionObject;
    if (m_spCollisionObject && m_spCollisionObject->GetSceneGraphObject() != this)
        m_spCollisionObject->SetSceneGraphObject(this);
}

extern const NiPoint3 DAT_145c08da0;      // NiPoint3::ZERO
extern const NiMatrix3 DAT_143848810;     // NiMatrix3::IDENTITY

struct FindFirstCollisionObject {
    NiCollisionObject** ppCollisionObject;
};
extern void FUN_141d92a50(NiAVObject*, FindFirstCollisionObject&);

namespace bhkUtilFunctions {
// src: PC_PDB_2019 0x141d8e900
void MoveFirstCollisionObjectToRoot(NiAVObject& arRootObj, NiAVObject* apRootToProcessFrom)
{
    NiNode* pRoot = arRootObj.IsNode();
    if (pRoot) {
        if (!apRootToProcessFrom)
            apRootToProcessFrom = &arRootObj;
        NiCollisionObject* pCollisionObject = 0;
        FindFirstCollisionObject functor = { &pCollisionObject };
        FUN_141d92a50(apRootToProcessFrom, functor);
        NiAVObject* pOwner = pCollisionObject ? pCollisionObject->GetSceneGraphObject() : 0;
        if (pOwner && pCollisionObject->GetSceneGraphObject() != pRoot) {
            pRoot->m_spCollisionObject = pCollisionObject;
            if (pRoot->m_spCollisionObject && pRoot->m_spCollisionObject->GetSceneGraphObject() != pRoot)
                pRoot->m_spCollisionObject->SetSceneGraphObject(pRoot);
            pOwner->SetCollisionObject(0);
            pOwner->m_kLocal.rotate = DAT_143848810;
            pOwner->m_kLocal.translate = DAT_145c08da0;
            pOwner->SetBit(true, 2);
            pOwner->SetBit(true, 4);
            pOwner->SetBit(false, 0x10);
        }
    }
}
}
}   // namespace f4m_141d8e900
