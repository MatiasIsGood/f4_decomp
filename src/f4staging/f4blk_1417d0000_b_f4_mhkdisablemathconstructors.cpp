// src/f4staging/f4blk_1417d0000_b_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417dbe90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417dbe90 {
// src: Havok 2014 SDK Common/Serialize/Data/Util/hkDataObjectUtil.h (declaration), hkDataObject.inl, hkDataObjectImpl.h, hkBaseDefs.h:372 (HK_NEXT_MULTIPLE_OF), hkRelArrayUtil.h:42; shape and class layouts from PDB (PC_PDB_2019 1.10.155)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataObject_Value;
class hkDataArray;


class hkClass
{
public:
    int getNumMembers() const;
    const hkClassMember& getMember(int i) const;
};

// hkDataObjectImpl.h:23-52
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    void addReference() const { ++m_count; }
    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }
    void addExternalReference() const
    {
        m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) + 1) & 0xFFFF);
        addReference();
    }
    void removeExternalReference() const
    {
        m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) - 1) & 0xFFFF);
        removeReference();
    }
    mutable unsigned int m_memSizeAndExternalCount;   // 0x8
    mutable int m_count;                              // 0xc
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual void* getType() const = 0;                // slot 1
    virtual void clear() = 0;                         // slot 2
    virtual void reserve(int n) = 0;                  // slot 3
    virtual void setSize(int size) = 0;               // slot 4
    virtual int getSize() const = 0;                  // slot 5 (+0x28)
};

// hkDataObject.h: hkDataObject_Value
class hkDataObject_Value
{
public:
    hkDataArray asArray() const;
    hkDataObjectImpl* m_impl;
    hkDataObject_MemberHandle m_handle;
};

class hkDataArray
{
public:
    explicit hkDataArray(hkDataArrayImpl* i) : m_impl(i)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    ~hkDataArray()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }
    int getSize() const { return m_impl->getSize(); }
    hkDataArrayImpl* m_impl;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual void v1();
    virtual void v2();
    virtual hkDataObject_Value accessByName(const char* name) = 0;   // slot 3 (+0x18)
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual hkDataArrayImpl* asArray(hkDataObject_MemberHandle handle) = 0;   // slot 10 (+0x50)
};

inline hkDataArray hkDataObject_Value::asArray() const
{
    return hkDataArray(m_impl->asArray(m_handle));
}

class hkDataObject
{
public:
    hkDataObject_Value operator[](const char* name) const { return m_impl->accessByName(name); }
    hkDataObjectImpl* m_impl;
};

// HK_NEXT_MULTIPLE_OF (hkBaseDefs.h:372) written out at its one use below

namespace hkRelArrayUtil { enum { RELARRAY_ALIGNMENT = 16 }; }   // hkRelArrayUtil.h:42 (HK_REAL_ALIGNMENT)

namespace hkDataObjectUtil
{
    int getExtraStorageSize(const hkClass* klass, const hkDataObject& obj);
}

int hkDataObjectUtil::getExtraStorageSize(const hkClass* klass, const hkDataObject& obj)
{
    int totalReturn = 0;
    for (int i = 0; i < klass->getNumMembers(); i++)
    {
        const hkClassMember& member = klass->getMember(i);
        if (member.getType() == hkClassMember::TYPE_RELARRAY)
        {
            hkDataArray objArray(obj[member.getName()].asArray());
            totalReturn += ( ((objArray.getSize() * member.getArrayMemberSize()) + ((hkRelArrayUtil::RELARRAY_ALIGNMENT)-1)) & (~((hkRelArrayUtil::RELARRAY_ALIGNMENT)+(objArray.getSize() * member.getArrayMemberSize())*0-1)) );
        }
    }
    return totalReturn;
}
}   // namespace f4m_1417dbe90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
