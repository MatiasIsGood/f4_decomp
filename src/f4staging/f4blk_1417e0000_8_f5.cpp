// src/f4staging/f4blk_1417e0000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1417e82c0
namespace f4m_1417e82c0 {
class hkTypeManager
{
public:
    struct Type
    {
        int kind; // descriptive name
    };
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

    void addExternalReference() const
    {
        ++externalRefCount;
        ++refCount;
    }

    void removeExternalReference() const
    {
        --externalRefCount;
        if (--refCount == 0)
            delete this;
    }

    mutable unsigned short externalRefCount;
    mutable int refCount;
};

class hkDataObjectImpl : public hkDataRefCounted {};
class hkDataClassImpl;
class hkDataWorld;
struct hkResult;
struct hkStridedBasicArray;

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual const hkTypeManager::Type* getType() const;
    virtual void clear();
    virtual void reserve(int);
    virtual void setSize(int);
    virtual int getSize() const;
    virtual const hkDataClassImpl* getClass() const;
    virtual hkDataWorld* getWorld() const;
    virtual hkResult asStridedBasicArray(hkStridedBasicArray&);
    virtual int getUnderlyingIntegerSize() const;
    virtual hkDataArrayImpl* swizzleObjectMember(const char*) const;
    virtual const float* asVec(int) const;
    virtual void setVec(int, const float*);
    virtual const char* asString(int) const;
    virtual void setString(int, const char*);
    virtual float asReal(int) const;
    virtual void setReal(int, float);
    virtual int asInt(int) const;
    virtual void setInt(int, int);
    virtual __int64 asInt64(int) const;
    virtual void setInt64(int, __int64);
    virtual hkDataObjectImpl* asObject(int) const;
    virtual void setObject(int, hkDataObjectImpl*);
    virtual hkDataArrayImpl* asArray(int) const;
};

class hkDataObject
{
public:
    explicit hkDataObject(hkDataObjectImpl* impl) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }

    ~hkDataObject()
    {
        if (m_impl)
            m_impl->removeExternalReference();
    }

    bool isNull() const { return m_impl == 0; }

private:
    hkDataObjectImpl* m_impl;
};

class hkDataArray
{
public:
    explicit hkDataArray(hkDataArrayImpl* impl) : m_impl(impl)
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

private:
    hkDataArrayImpl* m_impl;
};

class hkDataArray_Value
{
public:
    const hkTypeManager::Type* getType() const { return m_impl->getType(); }
    __int64 asInt64() const { return m_impl->asInt64(m_index); }
    float asReal() const { return m_impl->asReal(m_index); }
    const char* asString() const { return m_impl->asString(m_index); }
    hkDataObject asObject() const { return hkDataObject(m_impl->asObject(m_index)); }
    hkDataArray asArray() const { return hkDataArray(m_impl->asArray(m_index)); }

private:
    hkDataArrayImpl* m_impl;
    int m_index;
};

namespace
{
class Writer
{
public:
    template<class Value>
    unsigned int worthWriting(const Value& value);
};

// src: PC_PDB_2019 0x1417e82c0
template<class Value>
unsigned int Writer::worthWriting(const Value& value)
{
    switch (value.getType()->kind)
    {
    case 2:
    case 4:
        return value.asInt64() != 0;
    case 3:
        return value.asReal() != 0.0f;
    case 9:
        return 1;
    case 6:
    case 7:
        return !value.asObject().isNull();
    case 8:
        return value.asArray().getSize() != 0;
    case 5:
        return value.asString() != 0;
    case 1:
        return 0;
    }
    return 0;
}

template unsigned int Writer::worthWriting(const hkDataArray_Value&);
}
}   // namespace f4m_1417e82c0

// @f4 0x1417e8440
namespace f4m_1417e8440 {
class hkTypeManager
{
public:
    struct Type
    {
        int kind; // descriptive name
    };
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

    void addExternalReference() const
    {
        ++externalRefCount;
        ++refCount;
    }

    void removeExternalReference() const
    {
        --externalRefCount;
        if (--refCount == 0)
            delete this;
    }

    mutable unsigned short externalRefCount;
    mutable int refCount;
};

class hkDataClassImpl;
class hkDataWorld;
class hkDataObject_Value;
struct _hkDataObject_MemberHandle;
struct hkResult;
struct hkStridedBasicArray;

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual const hkTypeManager::Type* getType() const;
    virtual void clear();
    virtual void reserve(int);
    virtual void setSize(int);
    virtual int getSize() const;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual void UnknownVirtual08(); // placeholder: slot not used here
    virtual const hkDataClassImpl* getClass() const;
    virtual hkDataObject_Value accessByName(const char*);
    virtual unsigned int hasMember(const char*) const;
    virtual int getMemberIterator() const;
    virtual unsigned int isValid(int) const;
    virtual int getNextMember(int) const;
    virtual const char* getMemberName(int) const;
    virtual const hkDataObject_Value getMemberValue(int) const;
    virtual hkDataArrayImpl* asArray(const _hkDataObject_MemberHandle*);
    virtual const char* asString(const _hkDataObject_MemberHandle*);
    virtual __int64 asInt(const _hkDataObject_MemberHandle*);
    virtual hkDataObjectImpl* asObject(const _hkDataObject_MemberHandle*);
    virtual const float* asVec(const _hkDataObject_MemberHandle*, int);
    virtual float asReal(const _hkDataObject_MemberHandle*);
};

class hkDataObject
{
public:
    explicit hkDataObject(hkDataObjectImpl* impl) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }

    ~hkDataObject()
    {
        if (m_impl)
            m_impl->removeExternalReference();
    }

    bool isNull() const { return m_impl == 0; }

private:
    hkDataObjectImpl* m_impl;
};

class hkDataArray
{
public:
    explicit hkDataArray(hkDataArrayImpl* impl) : m_impl(impl)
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

private:
    hkDataArrayImpl* m_impl;
};

class hkDataObject_Value
{
public:
    hkTypeManager::Type* getType() const;
    __int64 asInt() const { return m_impl->asInt(m_handle); }
    float asReal() const { return m_impl->asReal(m_handle); }
    const char* asString() const { return m_impl->asString(m_handle); }
    hkDataObject asObject() const { return hkDataObject(m_impl->asObject(m_handle)); }
    hkDataArray asArray() const { return hkDataArray(m_impl->asArray(m_handle)); }

private:
    hkDataObjectImpl* m_impl;
    const _hkDataObject_MemberHandle* m_handle;
};

namespace
{
class Writer
{
public:
    template<class Value>
    unsigned int worthWriting(const Value& value);
};

// src: PC_PDB_2019 0x1417e8440
template<class Value>
unsigned int Writer::worthWriting(const Value& value)
{
    switch (value.getType()->kind)
    {
    case 2:
    case 4:
        return value.asInt() != 0;
    case 3:
        return value.asReal() != 0.0f;
    case 9:
        return 1;
    case 6:
    case 7:
        return !value.asObject().isNull();
    case 8:
        return value.asArray().getSize() != 0;
    case 5:
        return value.asString() != 0;
    case 1:
        return 0;
    }
    return 0;
}

template unsigned int Writer::worthWriting(const hkDataObject_Value&);
}
}   // namespace f4m_1417e8440
