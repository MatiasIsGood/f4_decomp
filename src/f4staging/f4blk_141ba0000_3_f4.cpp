// src/f4staging/f4blk_141ba0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141ba3b50
namespace f4m_141ba3b50 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    char pad08[0x100 - 8];
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
    void DecRefCount() { if (AtomicDecrement(&m_uiRefCount) == 0) DeleteThis(); }
};

class NiCollisionObject : public NiRefObject
{
public:
    virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8();
    virtual void Slot9(); virtual void Slot10(); virtual void Slot11(); virtual void Slot12();
    virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16();
    virtual void Slot17(); virtual void Slot18(); virtual void Slot19(); virtual void Slot20();
    virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28();
    virtual void Slot29(); virtual void Slot30(); virtual void Slot31(); virtual void Slot32();
    virtual void Slot33(); virtual void Slot34(); virtual void Slot35(); virtual void Slot36();
    virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void SetSceneGraphObject(class NiAVObject* apObject);
};

class NiAVObject : public NiObjectNET
{
public:
    virtual ~NiAVObject();
    NiCollisionObject* m_spCollisionObject;     // 0x100
};

// src: PC_PDB_2019 0x141ba3b50
NiAVObject::~NiAVObject()
{
    if (m_spCollisionObject)
        m_spCollisionObject->SetSceneGraphObject(0);
    NiCollisionObject* p = m_spCollisionObject;
    if (p) {
        m_spCollisionObject = 0;
        p->DecRefCount();
    }
    if (m_spCollisionObject)
        m_spCollisionObject->DecRefCount();
}
}   // namespace f4m_141ba3b50
