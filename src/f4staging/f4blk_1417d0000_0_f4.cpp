// src/f4staging/f4blk_1417d0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417d0070
namespace f4m_1417d0070 {
class hkDataWorld;
class hkDataWorldDict;
class hkDataClassImpl;
class hkDataArrayImpl;
class hkDataObjectImpl;
class hkDataObject;
class hkDataClass;

// src: PC_PDB_2019 type symbols and member dispatch.
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_VOID = 1,
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL = 3,
        SUB_TYPE_INT = 4,
        SUB_TYPE_CSTRING = 5,
        SUB_TYPE_CLASS = 6,
        SUB_TYPE_TUPLE = 9
    };

    struct Type
    {
        SubType m_subType;
        Type* m_parent;

        Type* findTerminal();
    };
};

const char* FUN_141935b80(const hkTypeManager::Type* type);

// src: PC_PDB_2019 reference-counted data implementation symbols.
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

    void addReference() const { ++m_refCount; }

    void addExternalReference() const
    {
        ++m_externalRefCount;
        addReference();
    }

    void removeReference() const
    {
        if (--m_refCount == 0)
            delete this;
    }

    void removeExternalReference() const
    {
        --m_externalRefCount;
        removeReference();
    }

private:
    mutable unsigned short m_externalRefCount;
    mutable int m_refCount;
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

// src: PC_PDB_2019 array implementation symbols.
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual hkTypeManager::Type* getType() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
    virtual int getSize() const = 0;
    virtual void setSize(int size) = 0;
    virtual void reserve(int size) = 0;
    virtual void clear() = 0;
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const = 0;
    virtual hkDataArrayImpl* asArray(int index) const;
    virtual void setArray(int index, hkDataArrayImpl* array) = 0;
    virtual int getUnderlyingIntegerSize() const;
    virtual const float* asVec(int index) const;
    virtual void setVec(int index, const float* value);
    virtual const char* asString(int index) const;
    virtual void setString(int index, const char* value);
    virtual float asReal(int index) const;
    virtual void setReal(int index, float value);
    virtual int asInt(int index) const;
    virtual void setInt(int index, int value);
    virtual hkInt64 asInt64(int index) const;
    virtual void setInt64(int index, hkInt64 value);
    virtual hkDataObjectImpl* asObject(int index) const;
    virtual void setObject(int index, hkDataObjectImpl* value);
};

// src: Reasoned names for the data handles and their ownership.
class hkDataClass
{
public:
    explicit hkDataClass(const hkDataClassImpl* impl) : m_impl(impl) {}

private:
    const hkDataClassImpl* m_impl;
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

    hkDataObjectImpl* getImplementation() const { return m_impl; }

private:
    hkDataObjectImpl* m_impl;
};

struct hkStringMapOperations;
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    hkUlong getWithDefault(hkUlong key, hkUlong defaultValue) const;
};

// src: Reasoned layout from class lookup and allocation.
struct ClassTracker
{
    hkUlong m_worldId;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classes;

    hkDataClassImpl* findClass(const char* name) const
    {
        return name ? reinterpret_cast<hkDataClassImpl*>(
                          m_classes.getWithDefault(reinterpret_cast<hkUlong>(name), 0))
                    : 0;
    }
};

class hkDataWorld
{
public:
    virtual ~hkDataWorld();
    virtual int getType() const = 0;
    virtual hkDataObject getContents() const = 0;
    virtual hkDataClassImpl* newClass(const void* info) = 0;
    virtual hkDataArrayImpl* newArray(hkDataObject& object, const void* member,
                                      const void* info) const = 0;
    virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching) const = 0;
};

class hkDataWorldDict : public hkDataWorld
{
public:
    hkTypeManager* m_typeManager;
    ClassTracker* m_tracker;
    hkMemoryAllocator* m_allocator;

    hkDataClassImpl* findClass(const char* name) const { return m_tracker->findClass(name); }
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual const hkDataWorldDict* getWorld() const = 0;
};

// src: PC_PDB_2019 member information layout.
class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        const char* m_name;
        hkUint64 m_default;
        hkTypeManager::Type* m_type;
        const void* m_valuePtr;
    };

    const hkDataWorldDict* m_world;
};

hkDataArrayImpl* FUN_1417cbb50(hkDataWorldDict* world, hkTypeManager::Type* type, int tupleSize);

// src: PC_PDB_2019 array implementation layout.
struct StructArrayImplementation : public hkDataArrayImpl
{
    struct MemberData
    {
        MemberData() : m_name(0) {}

        const char* m_name;
        hkDataArrayImpl* m_array;
    };

    hkArrayBase<MemberData> m_memberData;
    hkRefPtr<const hkDataClassDict> m_class;
    hkTypeManager::Type* m_type;
    int m_size;
    hkDataWorldDict* m_world;

    int _addMember(const hkDataClassDict::MemberInfo& mi, int size);
};

// src: PC_PDB_2019 0x1417d0070
int StructArrayImplementation::_addMember(const hkDataClassDict::MemberInfo& mi, int size)
{
    if (mi.m_type->m_subType == hkTypeManager::SUB_TYPE_VOID)
        return -1;

    MemberData& member = m_memberData._expandOne(*m_world->m_allocator);
    member.m_name = mi.m_name;
    hkTypeManager::Type* type = mi.m_type;
    hkTypeManager::Type* terminal = type->findTerminal();
    if (terminal->m_subType == hkTypeManager::SUB_TYPE_CLASS)
        FUN_141935b80(terminal);

    member.m_array = FUN_1417cbb50(m_world, type, 0);
    member.m_array->addReference();
    member.m_array->setSize(size);

    if (mi.m_valuePtr || type->m_subType == hkTypeManager::SUB_TYPE_CLASS)
    {
        for (int i = 0; i < size; ++i)
        {
            if (type->m_subType == hkTypeManager::SUB_TYPE_BYTE ||
                type->m_subType == hkTypeManager::SUB_TYPE_INT)
            {
                member.m_array->setInt64(i, *static_cast<const hkInt64*>(mi.m_valuePtr));
            }
            else if (type->m_subType == hkTypeManager::SUB_TYPE_REAL)
            {
                member.m_array->setReal(i, *static_cast<const float*>(mi.m_valuePtr));
            }
            else if (type->m_subType == hkTypeManager::SUB_TYPE_TUPLE)
            {
                if (type->m_parent->m_subType == hkTypeManager::SUB_TYPE_REAL)
                    member.m_array->setVec(i, static_cast<const float*>(mi.m_valuePtr));
            }
            else if (type->m_subType == hkTypeManager::SUB_TYPE_CLASS)
            {
                hkDataClass klass(m_class->getWorld()->findClass(FUN_141935b80(type)));
                hkDataObject object(m_class->m_world->newObject(klass, false));
                member.m_array->setObject(i, object.getImplementation());
            }
            else if (type->m_subType == hkTypeManager::SUB_TYPE_CSTRING)
            {
                member.m_array->setString(i, static_cast<const char*>(mi.m_valuePtr));
            }
        }
    }

    return m_memberData.getSize() - 1;
}
}   // namespace f4m_1417d0070
