// src/f4staging/f4blk_141930000_d_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14193de20
#pragma push_macro("HK_ASSERT")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_NULL")
namespace f4m_14193de20 {
// src: Havok 2013.2 Common/Serialize/Data/Util/hkDataWorldCloner.cpp:326-346, hkDataWorldCloner.h:33-41; Common/Serialize/Data/hkDataObject.h:102-172,514-533, hkDataObject.inl:80-192, hkDataObjectImpl.h (2014.1 text for the combined refcount word), hkDataObjectDeclarations.h:47-56
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

#ifndef HK_NULL
#define HK_NULL 0
#endif
#ifndef HK_ASSERT
#define HK_ASSERT(...)   // release build: compiled out
#endif

struct _hkDataObject_MemberHandle;
class hkDataArrayImpl;
class hkDataObjectImpl;
class hkDataClassImpl;
class hkDataObject_Value;
class hkDataArray;
struct hkDataClass_MemberInfo;

// src: Havok 2013.2 Common/Serialize/TypeManager/hkTypeManager.h:124-180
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
        __forceinline hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        __forceinline hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        __forceinline hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        __forceinline hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        __forceinline Type* getParent() const { return m_parent; }
        Type* findTerminal();
        int getTupleSize() const;
        const char* getTypeName() const;
        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

struct hkDataClass_MemberInfo
{
    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
    const char* m_name;
    const hkDataClassImpl* m_owner;
    hkTypeManager::Type* m_type;
    const void* m_valuePtr;
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
    hkBool32 operator==(const hkDataObject_Handle& h) const { return p0 == h.p0 && p1 == h.p1; }
    hkBool32 operator!=(const hkDataObject_Handle& h) const { return p0 != h.p0 || p1 != h.p1; }
};

// src: Havok 2014.1 Common/Serialize/Data/hkDataObjectImpl.h:23-72 (hkDataRefCounted)
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}
    hkDataRefCounted() : m_memSizeAndExternalCount(0xffff0000), m_count(0) {}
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
    mutable hkUint32 m_memSizeAndExternalCount;   // 0x8
    mutable hkInt32 m_count;                       // 0xc
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObjectImpl.h:170-194
class hkDataClassImpl : public hkDataRefCounted
{
public:
    typedef hkDataClass_MemberInfo MemberInfo;
    virtual const class hkDataWorld* getWorld() const = 0;   // slot 1
    virtual const char* getName() const = 0;                  // slot 2 (+0x10)
    virtual int getVersion() const = 0;                       // slot 3
    virtual hkDataClassImpl* getParent() const = 0;
    virtual hkBool isSuperClass(const hkDataClassImpl* k) const = 0;
    virtual int getNumDeclaredMembers() const = 0;
    virtual void getDeclaredMemberInfo(int i, MemberInfo& info) const = 0;
    virtual int getDeclaredMemberIndexByName(const char* name) const = 0;
    virtual int getNumMembers() const = 0;                    // slot 9
    virtual void getMemberInfo(int i, MemberInfo& info) const = 0;
    virtual int getMemberIndexByName(const char* name) const = 0;
    virtual void getAllMemberInfo(hkArrayBase<MemberInfo>& infos) const = 0;   // slot 12
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObjectImpl.h:109-161 (first slots), :203-248 (first slots)
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    typedef hkTypeManager::Type* Type;
    virtual Type getType() const = 0;     // slot 1
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;   // slot 4
    virtual int getSize() const = 0;      // slot 5
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Handle Handle;
    typedef const _hkDataObject_MemberHandle* MemberHandle;
    typedef int Iterator;
    typedef hkDataObject_Value Value;
    virtual Handle getHandle() const = 0;                     // slot 1 (+0x8)
    virtual const hkDataClassImpl* getClass() const = 0;      // slot 2 (+0x10)
    virtual Value accessByName(const char* name) = 0;         // slot 3
    virtual hkBool32 hasMember(const char* name) const = 0;
    virtual Iterator getMemberIterator() const = 0;
    virtual hkBool32 isValid(Iterator it) const = 0;
    virtual Iterator getNextMember(Iterator it) const = 0;
    virtual const char* getMemberName(Iterator it) const = 0;
    virtual const Value getMemberValue(Iterator it) const = 0;
    virtual hkDataArrayImpl* asArray(MemberHandle handle) = 0;   // slot 10
};

class hkDataClass;

// src: Havok 2013.2 Common/Serialize/Data/hkDataObject.h:343-426 and hkDataObject.inl:9-75
class hkDataClass
{
public:
    struct Cinfo;
    typedef hkDataClass_MemberInfo MemberInfo;
    __forceinline hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}
    __forceinline ~hkDataClass() {}
    __forceinline hkBool32 isNull() const { return m_impl == HK_NULL; }
    __forceinline const char* getName() const { return m_impl->getName(); }
    __forceinline int getNumMembers() const { return m_impl->getNumMembers(); }
    __forceinline void getAllMemberInfo(hkArrayBase<MemberInfo>& minfo) const { m_impl->getAllMemberInfo(minfo); }

private:
    hkDataClassImpl* m_impl;
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObject.h:18-96 and hkDataObject.inl:232-236 (asArray)
class hkDataObject_Value
{
public:
    typedef const _hkDataObject_MemberHandle* MemberHandle;
    typedef hkTypeManager::Type* Type;
    hkDataObject_Value(hkDataObjectImpl* impl, MemberHandle handle) : m_impl(impl), m_handle(handle) {}
    hkDataArray asArray() const;
    hkDataObjectImpl* m_impl;
    MemberHandle m_handle;
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObject.h:258-339 and hkDataObject.inl:310-360
class hkDataArray
{
public:
    typedef hkTypeManager::Type* Type;
    __forceinline hkDataArray(hkDataArrayImpl* i) : m_impl(i)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    __forceinline ~hkDataArray()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }
    __forceinline void setSize(int n) { m_impl->setSize(n); }
    __forceinline int getSize() const { return m_impl->getSize(); }
    hkDataArrayImpl* getImplementation() { return m_impl; }

private:
    hkDataArrayImpl* m_impl;
};

__forceinline hkDataArray hkDataObject_Value::asArray() const
{
    return hkDataArray(m_impl->asArray(m_handle));
}

// src: Havok 2013.2 Common/Serialize/Data/hkDataObject.h:102-172 and hkDataObject.inl:80-192
class hkDataObject
{
public:
    typedef hkDataObject_Handle Handle;
    typedef const _hkDataObject_MemberHandle* MemberHandle;
    typedef hkDataObject_Value Value;
    typedef hkTypeManager::Type* Type;

    __forceinline hkDataObject() : m_impl(HK_NULL) {}
    __forceinline hkDataObject(hkDataObjectImpl* i) : m_impl(i)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    __forceinline hkDataObject(const hkDataObject& o) : m_impl(o.m_impl)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    __forceinline void operator=(const hkDataObject& o)
    {
        if (o.m_impl)
        {
            o.m_impl->addExternalReference();
        }
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
        m_impl = o.m_impl;
    }
    __forceinline ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }
    __forceinline Handle getHandle() const
    {
        Handle h = { 0, 0 };
        return m_impl ? m_impl->getHandle() : h;
    }
    __forceinline const hkDataClass getClass() const
    {
        return hkDataClass(const_cast<hkDataClassImpl*>(m_impl->getClass()));
    }
    __forceinline Value operator[](const char* name) { return m_impl->accessByName(name); }
    __forceinline const Value operator[](const char* name) const { return m_impl->accessByName(name); }
    __forceinline hkBool32 isNull() const { return m_impl == HK_NULL; }

private:
    hkDataObjectImpl* m_impl;
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObject.h:514-533
template <>
struct hkMapOperations<hkDataObject::Handle>
{
    inline static unsigned hash(const hkDataObject::Handle& key, unsigned mod)
    {
        return unsigned((hkUlong(key.p0) >> 4) * 2654435761U) & mod;
    }
    inline static void invalidate(hkDataObject::Handle& key)
    {
        key.p0 = (void*)hkUlong(-1);
    }
    inline static hkBool32 isValid(hkDataObject::Handle& key)
    {
        return key.p0 != (void*)hkUlong(-1);
    }
    inline static hkBool32 equal(const hkDataObject::Handle& key0, const hkDataObject::Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObject.h:432-512
class hkDataWorld : public hkReferencedObject
{
public:
    enum DataWorldType
    {
        TYPE_NATIVE,
        TYPE_DICTIONARY
    };
    virtual hkDataClassImpl* newClass(const hkDataClass::Cinfo& cinfo) = 0;                                  // slot 4
    virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching = false) const = 0;   // slot 5 (+0x28)
    virtual hkDataArrayImpl* newArray(hkDataObject& obj, hkDataObject::MemberHandle handle, const hkDataClass::MemberInfo& minfo) const = 0;
    virtual hkEnum<DataWorldType, hkInt32> getType() const = 0;
    virtual hkDataObject getContents() const = 0;
    virtual void findAllClasses(hkArray<hkDataClassImpl*>::Temp& classesOut) const = 0;
    virtual hkDataClassImpl* findClass(const char* name) const = 0;
    virtual hkDataObject findObject(const hkDataObject::Handle& handle) const = 0;   // slot 11 (+0x58)
    virtual hkTypeManager& getTypeManager() = 0;
};

// src: Havok 2013.2 Common/Serialize/Data/Util/hkDataWorldCloner.h:14-42
class hkDataWorldCloner
{
public:
    hkDataWorldCloner(hkDataWorld& dstWorld, const hkDataWorld& srcWorld);
    hkResult clone();

protected:
    template<typename Value>
    void copySimpleValue(Value dst, const Value& src);
    void copyArray(hkDataArray& dst, const hkDataArray& src, int arraySize);
    void copyValue(hkDataObject& dstObj, const hkDataObject& srcObj, const hkDataClass::MemberInfo& minfo);
    hkDataClassImpl* findDestClass(const char* classname);
    void getClassMemberInfos(hkArray<hkDataClass::MemberInfo>::Temp& dstInfos, const hkDataClass& dstClass, const hkDataClass& srcClass);
    void copyObjectMembers(hkDataObject& dstObject, const hkDataObject& srcObject);
    hkDataObject copyObject(const hkDataObject& srcObject);

protected:
    typedef hkMap<hkDataObject::Handle, hkDataObject::Handle> Map;

    hkDataWorld& m_dstWorld;
    const hkDataWorld& m_srcWorld;
    Map m_copied;
};

// src: Havok 2013.2 Common/Serialize/Data/Util/hkDataWorldCloner.cpp:294-313
void hkDataWorldCloner::getClassMemberInfos(hkArray<hkDataClass::MemberInfo>::Temp& dstInfos, const hkDataClass& dstClass, const hkDataClass& srcClass)
{
    HK_ASSERT(0x7d8b0fe4, srcClass.getNumMembers() == dstClass.getNumMembers());
    dstInfos.setSize(dstClass.getNumMembers());
    dstClass.getAllMemberInfo(dstInfos);

    hkArray<hkDataClass::MemberInfo>::Temp srcInfos;
    srcInfos.setSize(srcClass.getNumMembers());
    srcClass.getAllMemberInfo(srcInfos);

    for (int i = 0; i < srcClass.getNumMembers(); ++i)
    {
        hkDataObject::Type term = srcInfos[i].m_type->findTerminal();

        if (term->isClass())
        {
            findDestClass(term->getTypeName());
        }
    }
}

// src: Havok 2013.2 Common/Serialize/Data/Util/hkDataWorldCloner.cpp:211-233
void hkDataWorldCloner::copyValue(hkDataObject& dstObj, const hkDataObject& srcObj, const hkDataClass::MemberInfo& minfo)
{
    hkDataObject::Type type = minfo.m_type;
    if (type->isTuple() && !type->getParent()->isReal())
    {
        hkDataArray src = srcObj[minfo.m_name].asArray();
        hkDataArray dst = dstObj[minfo.m_name].asArray();
        dst.setSize(minfo.m_type->getTupleSize());
        copyArray(dst, src, minfo.m_type->getTupleSize());
    }
    else if (type->isArray())
    {
        hkDataArray src = srcObj[minfo.m_name].asArray();
        hkDataArray dst = dstObj[minfo.m_name].asArray();
        dst.setSize(src.getSize());
        copyArray(dst, src, src.getSize());
    }
    else
    {
        hkDataObject::Value d = dstObj[minfo.m_name];
        copySimpleValue(d, srcObj[minfo.m_name]);
    }
}

// src: Havok 2013.2 Common/Serialize/Data/Util/hkDataWorldCloner.cpp:315-324
void hkDataWorldCloner::copyObjectMembers(hkDataObject& dstObject, const hkDataObject& srcObject)
{
    hkDataClass dstClass = dstObject.getClass();
    hkArray<hkDataClass::MemberInfo>::Temp minfos;
    getClassMemberInfos(minfos, dstClass, srcObject.getClass());
    for (int memIndex = 0; memIndex < minfos.getSize(); ++memIndex)
    {
        copyValue(dstObject, srcObject, minfos[memIndex]);
    }
}

// src: Havok 2013.2 Common/Serialize/Data/Util/hkDataWorldCloner.cpp:326-346
hkDataObject hkDataWorldCloner::copyObject(const hkDataObject& srcObject)
{
    if (srcObject.isNull() == hkFalse32)
    {
        hkDataObject::Handle dstHandle;
        if (m_copied.get(srcObject.getHandle(), &dstHandle) == HK_SUCCESS)
        {
            return m_dstWorld.findObject(dstHandle);
        }
        else
        {
            hkDataClass dstClass = findDestClass(srcObject.getClass().getName());
            HK_ASSERT(0x2518e100, dstClass.isNull() == hkFalse32);
            hkDataObject dstObject = m_dstWorld.newObject(dstClass);
            m_copied.insert(srcObject.getHandle(), dstObject.getHandle());
            copyObjectMembers(dstObject, srcObject);
            return dstObject;
        }
    }
    return HK_NULL;
}
}   // namespace f4m_14193de20
#pragma pop_macro("HK_ASSERT")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_NULL")
