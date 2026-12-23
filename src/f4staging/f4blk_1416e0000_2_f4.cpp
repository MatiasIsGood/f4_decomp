// src/f4staging/f4blk_1416e0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1416e2b20
namespace f4m_1416e2b20 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long* refAndSize = (long*)&m_referenceCount;
            long expected;
            long updated;
            do
            {
                expected = *refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }
    short m_referenceCount;
    unsigned short m_memSizeAndFlags;
};

class hkSignal
{
public:
    void destroy();
    ~hkSignal() throw() { destroy(); }

    void* m_slots;
};

class hkSignal0 : public hkSignal
{
public:
    void fire();
};

struct hknpShapeSignals
{
    hkSignal m_shapeMutated;        // 0x00
    hkSignal0 m_shapeDestroyed;     // 0x08
};

class hknpShape_FUN_1414d8570 : public hkReferencedObject
{
public:
    ~hknpShape_FUN_1414d8570() throw();

    char pad10[0x20];
};

class hknpScaledConvexShapeBase : public hknpShape_FUN_1414d8570
{
public:
    hkReferencedObject* m_coreShape;    // 0x30
    char pad38[0x28];
};

class hknpScaledConvexShape : public hknpScaledConvexShapeBase
{
public:
    virtual ~hknpScaledConvexShape();

    hknpShapeSignals m_mutationSignals;     // 0x60
};

// src: PC_PDB_2019 0x1416e2b20
hknpScaledConvexShape::~hknpScaledConvexShape()
{
    m_mutationSignals.m_shapeDestroyed.fire();
    m_coreShape->removeReference();
}
}   // namespace f4m_1416e2b20
