// src/f4staging/f4blk_1417f0000_1_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1417f1080
namespace f4m_1417f1080 {
typedef int hkBool32;
typedef float hkReal;
typedef int64_t hkInt64;

// src: Havok SDK (hkTypeManager)
class hkTypeManager {
public:
    enum SubType {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_POINTER,
        SUB_TYPE_CLASS,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
    };

    struct Type {
        SubType getSubType() const { return m_subType; }
        Type* getParent() const { return m_parent; }
        int getTupleSize() const { return m_extra.m_size; }
        bool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        bool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        bool isReal() const { return m_subType == SUB_TYPE_REAL; }

        SubType m_subType;
        Type* m_parent;
        union {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// src: Havok SDK (hkDataObjectImpl.h): the reference counts of the tagfile data objects
class hkDataRefCounted {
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
        ++m_externalCount;
        addReference();
    }
    void removeExternalReference() const
    {
        --m_externalCount;
        removeReference();
    }

    mutable uint16_t m_externalCount;
    uint16_t m_memSize;
    mutable int m_count;
};

class hkDataArrayImpl;
class hkDataObjectImpl;
typedef const void* hkDataMemberHandle;

// src: Havok SDK (hkDataObject.h)
class hkDataArrayImpl : public hkDataRefCounted {
public:
    virtual hkTypeManager::Type* getType() const = 0;
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual int getSize() const = 0;
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Unknown0C();
    virtual const char* asString(int index) = 0;
    virtual void Unknown0E();
    virtual hkReal asReal(int index) = 0;
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual hkInt64 asInt(int index) = 0;
    virtual void Unknown14();
    virtual hkDataObjectImpl* asObject(int index) = 0;
    virtual void Unknown16();
    virtual hkDataArrayImpl* asArray(int index) = 0;
};

class hkDataObjectImpl : public hkDataRefCounted {
public:
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual hkDataArrayImpl* asArray(hkDataMemberHandle handle) = 0;
    virtual const char* asString(hkDataMemberHandle handle) = 0;
    virtual hkInt64 asInt(hkDataMemberHandle handle) = 0;
    virtual hkDataObjectImpl* asObject(hkDataMemberHandle handle) = 0;
    virtual const hkReal* asVec(hkDataMemberHandle handle, int nreal) = 0;
    virtual hkReal asReal(hkDataMemberHandle handle) = 0;
};

class hkDataArray_Value {
public:
    hkTypeManager::Type* getType() const { return m_impl->getType(); }
    inline class hkDataArray asArray() const;
    const char* asString() const { return m_impl->asString(m_index); }
    hkInt64 asInt() const { return m_impl->asInt(m_index); }
    inline class hkDataObject asObject() const;
    hkReal asReal() const { return m_impl->asReal(m_index); }

    hkDataArrayImpl* m_impl;
    int m_index;
};

class hkDataArray {
public:
    hkDataArray(hkDataArrayImpl* impl) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }
    ~hkDataArray()
    {
        if (m_impl)
            m_impl->removeExternalReference();
    }
    int getSize() const { return m_impl->getSize(); }
    hkDataArray_Value operator[](int index) const
    {
        hkDataArray_Value value = { m_impl, index };
        return value;
    }

    hkDataArrayImpl* m_impl;
};

class hkDataObject {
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
    hkBool32 isNull() const { return m_impl == 0; }

    hkDataObjectImpl* m_impl;
};

hkDataArray hkDataArray_Value::asArray() const { return m_impl->asArray(m_index); }
hkDataObject hkDataArray_Value::asObject() const { return m_impl->asObject(m_index); }

class hkDataObject_Value {
public:
    hkTypeManager::Type* getType() const;
    hkDataArray asArray() const { return m_impl->asArray(m_handle); }
    const char* asString() const { return m_impl->asString(m_handle); }
    hkInt64 asInt() const { return m_impl->asInt(m_handle); }
    hkDataObject asObject() const { return m_impl->asObject(m_handle); }
    hkReal asReal() const { return m_impl->asReal(m_handle); }

    hkDataObjectImpl* m_impl;
    hkDataMemberHandle m_handle;
};

namespace {

// Whether a member's value differs from its default and so is written to the XML tagfile.
// src: PC_PDB_2019 0x1417f1080
template <typename Value>
hkBool32 worthPrinting(const Value& value)
{
    hkTypeManager::Type* type = value.getType();
    if (type->isArray()) {
        hkDataArray a = value.asArray();
        return a.getSize();
    }
    if (type->isTuple()) {
        if (type->getParent()->isReal()) {
            if (type->getTupleSize() == 4 || type->getTupleSize() == 8 || type->getTupleSize() == 12 || type->getTupleSize() == 16)
                return true;
        }
        hkDataArray a = value.asArray();
        int n = a.getSize();
        hkBool32 worth = false;
        for (int i = 0; i < n; ++i) {
            if (worthPrinting(a[i])) {
                worth = true;
                break;
            }
        }
        return worth;
    }
    switch (type->getSubType()) {
    case hkTypeManager::SUB_TYPE_VOID:
        return false;
    case hkTypeManager::SUB_TYPE_BYTE:
    case hkTypeManager::SUB_TYPE_INT:
        return value.asInt() != 0;
    case hkTypeManager::SUB_TYPE_REAL:
        return value.asReal() != 0.0f;
    case hkTypeManager::SUB_TYPE_POINTER:
    case hkTypeManager::SUB_TYPE_CLASS: {
        hkDataObject o = value.asObject();
        return !o.isNull();
    }
    case hkTypeManager::SUB_TYPE_CSTRING:
        return value.asString() != 0;
    default:
        return false;
    }
}

template hkBool32 worthPrinting<hkDataArray_Value>(const hkDataArray_Value& value);

}  // namespace
}   // namespace f4m_1417f1080
