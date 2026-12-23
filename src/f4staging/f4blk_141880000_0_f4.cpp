// src/f4staging/f4blk_141880000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141880380
namespace f4m_141880380 {
class hkStringPtr
{
public:
    ~hkStringPtr();     // hkStringPtr::~hkStringPtr
    const char* m_stringAndFlag;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
};

class hkRefVariant
{
public:
    ~hkRefVariant()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    hkReferencedObject* m_pntr;
};

struct __declspec(align(16)) hkMatrix4f
{
    float m_col[16];
};

class __declspec(novtable) hkaBoneAttachment : public hkReferencedObject
{
public:
    virtual ~hkaBoneAttachment();

    hkStringPtr m_originalSkeletonName;     // 0x10
    hkMatrix4f m_boneFromAttachment;        // 0x20
    hkRefVariant m_attachment;              // 0x60
    hkStringPtr m_name;                     // 0x68
    short m_boneIndex;                      // 0x70
};

// src: PC_PDB_2019 0x141880380
hkaBoneAttachment::~hkaBoneAttachment()
{
}
}   // namespace f4m_141880380
