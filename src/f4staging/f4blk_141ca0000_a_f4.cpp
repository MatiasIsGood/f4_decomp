// src/f4staging/f4blk_141ca0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x141caa510
namespace f4m_141caa510 {
class NiCloningProcess;

// Gamebryo's intrusive smart pointer.  src: PC_PDB_2019 (layout)
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* pObject)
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
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class key); virtual slots before CreateClone are placeholders
class NiObject : public NiRefObject {
protected:
    NiObject();                                                       // 0x141b94ee0
public:
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);    // slot 26 (+0xd0)

    void CopyMembers(NiObject* apDest, NiCloningProcess& arCloneData); // 0x141b949a0
    void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
};

class BSMultiBoundShape : public NiObject {
};

// src: PC_PDB_2019 (layout)
class BSMultiBound : public NiObject {
public:
    BSMultiBound() : spShape(0)
    {
        uiBoundFrameCount = 0;
        spShape = 0;
    }
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

    volatile unsigned int uiBoundFrameCount;                          // 0x10
    NiPointer<BSMultiBoundShape> spShape;                             // 0x18
};

// src: PC_PDB_2019 0x141caa510
NiObject* BSMultiBound::CreateClone(NiCloningProcess& arCloneData)
{
    BSMultiBound* pClone = new BSMultiBound;
    CopyMembers(pClone, arCloneData);
    pClone->spShape = static_cast<BSMultiBoundShape*>(spShape->CreateClone(arCloneData));
    return pClone;
}
}   // namespace f4m_141caa510

// @f4 0x141caa7e0
namespace f4m_141caa7e0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

class MultiBoundBase_FUN_141b94ee0 {
public:
    MultiBoundBase_FUN_141b94ee0() throw();
    virtual ~MultiBoundBase_FUN_141b94ee0();
    uint32_t refCount;
};

class BoundShape {
public:
    virtual ~BoundShape();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct ShapeRef {
    ShapeRef() : p(0) {}
    void Reset() {
        BoundShape* old = p;
        if (old) {
            p = 0;
            if (_InterlockedDecrement((long*)&old->refCount) == 0)
                old->DeleteThis();
        }
    }
    BoundShape* p;
};

class BSMultiBound : public MultiBoundBase_FUN_141b94ee0 {
public:
    BSMultiBound() { count = 0; shape.Reset(); }
    virtual ~BSMultiBound();
    uint32_t count;
    ShapeRef shape;
};

BSMultiBound* FUN_141caa7e0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(0x20, 0, false);
    if (memory)
        return new (memory) BSMultiBound;
    return 0;
}
}   // namespace f4m_141caa7e0
