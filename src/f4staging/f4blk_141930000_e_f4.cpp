// src/f4staging/f4blk_141930000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14193e020
namespace f4m_14193e020 {
typedef float hkReal;

class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
        SUB_TYPE_COUNT_OF
    };

    struct Type
    {
        int FUN_141935b60() const;      // getTupleSize
        Type* getParent() const { return m_parent; }
        bool isReal() const { return m_subType == SUB_TYPE_REAL; }

        SubType m_subType;      // 0x00
        Type* m_parent;         // 0x08
        void* m_extra;          // 0x10
    };
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    void addReference() const { ++m_count; }
    void removeReference() const
    {
        if (--m_count == 0)
            delete this;
    }
    void addExternalReference() const
    {
        m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xffff0000) | ((m_memSizeAndExternalCount + 1) & 0xffff);
        addReference();
    }
    void removeExternalReference() const
    {
        m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xffff0000) | ((m_memSizeAndExternalCount - 1) & 0xffff);
        removeReference();
    }

    mutable unsigned int m_memSizeAndExternalCount;     // 0x08
    mutable int m_count;                                // 0x0c
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

class hkDataObject
{
public:
    hkDataObject(hkDataObjectImpl* impl) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }
    ~hkDataObject()
    {
        if (m_impl)
            m_impl->removeExternalReference();
    }

    hkDataObjectImpl* getImplementation() const { return m_impl; }

    hkDataObjectImpl* m_impl;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual const hkTypeManager::Type* getType() const = 0;        // 0x08
    virtual void clear() = 0;                                       // 0x10
    virtual void reserve(int n) = 0;                                // 0x18
    virtual void setSize(int size) = 0;                             // 0x20
    virtual int getSize() const = 0;                                // 0x28
    virtual void slot30();
    virtual void slot38();
    virtual void slot40();
    virtual void slot48();
    virtual void slot50();
    virtual const hkReal* asVec(int index) const;                   // 0x58
    virtual void setVec(int index, const hkReal* val);              // 0x60
    virtual const char* asString(int index) const;                  // 0x68
    virtual void setString(int index, const char* val);             // 0x70
    virtual hkReal asReal(int index) const;                         // 0x78
    virtual void setReal(int index, hkReal val);                    // 0x80
    virtual int asInt(int index) const;                             // 0x88
    virtual void setInt(int index, int val);                        // 0x90
    virtual void slot98();
    virtual void slotA0();
    virtual hkDataObjectImpl* asObject(int index) const;           // 0xa8
    virtual void setObject(int index, hkDataObjectImpl* val);      // 0xb0
};

class hkDataArray_Value
{
public:
    const hkTypeManager::Type* getType() const { return m_impl->getType(); }

    void operator=(int i) { m_impl->setInt(m_index, i); }
    void operator=(hkReal r) { m_impl->setReal(m_index, r); }
    void operator=(const char* s) { m_impl->setString(m_index, s); }
    void operator=(const hkDataObject& o) { m_impl->setObject(m_index, o.getImplementation()); }
    void setVec(const hkReal* v, int nreal) { m_impl->setVec(m_index, v); }

    int asInt() const { return m_impl->asInt(m_index); }
    hkReal asReal() const { return m_impl->asReal(m_index); }
    const char* asString() const { return m_impl->asString(m_index); }
    hkDataObject asObject() const { return hkDataObject(m_impl->asObject(m_index)); }
    const hkReal* asVec(int nreal) const { return m_impl->asVec(m_index); }

    hkDataArrayImpl* m_impl;    // 0x00
    int m_index;                // 0x08
};

class hkDataWorld;

class hkDataWorldCloner
{
protected:
    hkDataObject copyObject(const hkDataObject& obj);

    template <typename Value>
    void copySimpleValue(Value dst, const Value& src);

    hkDataWorld& m_dstWorld;            // 0x00
    const hkDataWorld& m_srcWorld;      // 0x08
};

// src: PC_PDB_2019 0x14193e020
template <>
void hkDataWorldCloner::copySimpleValue<hkDataArray_Value>(hkDataArray_Value dst, const hkDataArray_Value& src)
{
    const hkTypeManager::Type* type = src.getType();
    switch (type->m_subType)
    {
    case hkTypeManager::SUB_TYPE_BYTE:
    case hkTypeManager::SUB_TYPE_INT:
        dst = src.asInt();
        break;
    case hkTypeManager::SUB_TYPE_REAL:
        dst = src.asReal();
        break;
    case hkTypeManager::SUB_TYPE_TUPLE:
        if (type->getParent()->isReal())
        {
            const hkReal* v = src.asVec(type->FUN_141935b60());
            dst.setVec(v, type->FUN_141935b60());
        }
        break;
    case hkTypeManager::SUB_TYPE_CLASS:
    case hkTypeManager::SUB_TYPE_POINTER:
    {
        hkDataObject obj = src.asObject();
        dst = copyObject(obj);
        break;
    }
    case hkTypeManager::SUB_TYPE_CSTRING:
        dst = src.asString();
        break;
    default:
        break;
    }
}
}   // namespace f4m_14193e020
