// src/f4staging/f4blk_1417d0000_9_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417d9e00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417d9e00 {
// src: rebuilt from the listing and PDB layouts; hkDataRefCounted from Havok 2014 SDK Common/Serialize/Data/hkDataObjectImpl.h:23-71 (fields/ctor); asArray(int) virtual name from the ARRAY macro at hkDataObjectImpl.h:105; calcElementSize signature from Common/Base/Reflection/Util/hkVariantDataUtil.h:132
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkClass
{
public:
    const hkClassMember* getMemberByName(const char* name) const;
    int getObjectSize() const throw();
};
class hkVariantDataUtil { public: static hk_size_t calcElementSize(hkClassMember::Type type, hkClassMember::Type subType, const hkClass* klass, int tupleSize) throw(); };
class hkDataClassImpl;
class hkDataObjectImpl;
class hkDataClass;
class hkDataObject;
class hkDataWorld;
class hkDataWorldNative;

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}
    hkDataRefCounted() : m_memSizeAndExternalCount(0xffff0000), m_count(0) {}
    mutable hkUint32 m_memSizeAndExternalCount;
    mutable hkInt32 m_count;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const { return 0; }
    virtual hkDataArrayImpl* asArray(int index) const { return 0; }
};

class hkDataWorld : public hkReferencedObject
{
public:
    virtual void newClass() = 0;
    virtual void newObject() const = 0;
    virtual void newArray() const = 0;
    virtual void getType() const = 0;
    virtual void getContents() const = 0;
    virtual void findAllClasses() const = 0;
    virtual void findClass() const = 0;
    virtual void findObject() const = 0;
    virtual void getTypeManager() = 0;
    virtual void renameClass();
    virtual void removeClass();
    virtual void setClassVersion();
    virtual void setClassParent();
    virtual void addClassMember();
    virtual void setClassMemberDefault();
    virtual void renameClassMember();
    virtual void removeClassMember();
    virtual void findObjectsByBaseClass() const;
    virtual void findObjectsByExactClass() const;
    virtual void castObject();
    virtual void copyClassFromWorld();
};

class hkDataWorldNative : public hkDataWorld
{
public:
    virtual void* getTypeFromMemberType(hkClassMember::Type mtype, hkClassMember::Type stype, const hkClass* klass, int count) throw();
};

class hkDataArrayNative : public hkDataArrayImpl
{
public:
    hkDataArrayNative(hkDataWorldNative* world, void* address, int arraySize, int elementStride,
                      hkClassMember::Type type, hkClassMember::Type subType, const hkClass* klass, int tupleCount) throw()
        : m_world(world), m_address(address), m_arraySize(arraySize), m_elementStride(elementStride),
          m_nativeType(type), m_nativeSubType(subType), m_class(klass), m_tupleCount(tupleCount), m_arrayObject(0)
    {
        m_dataType = (hkTypeManager_Type*)world->getTypeFromMemberType(type, subType, klass, tupleCount);
    }
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const;
    virtual hkDataArrayImpl* asArray(int index) const;

    typedef void hkTypeManager_Type;
    hkDataWorldNative* m_world;   // 0x10
    void* m_address;   // 0x18
    int m_arraySize;   // 0x20
    int m_elementStride;   // 0x24
    hkClassMember::Type m_nativeType;   // 0x28
    hkClassMember::Type m_nativeSubType;   // 0x2c
    const hkClass* m_class;   // 0x30
    hkTypeManager_Type* m_dataType;   // 0x38
    int m_tupleCount;   // 0x40
    void* m_arrayObject;   // 0x48
    void* operator new(size_t n) throw() { return hkMemoryRouter::getInstance().heap().blockAlloc((int)n); }
};

hkDataArrayImpl* hkDataArrayNative::asArray(int index) const
{
    void* addr = (char*)m_address + index * m_elementStride;
    if (m_tupleCount)
    {
        int size;
        if (m_nativeType == 0x19) size = m_class->getObjectSize();
        else size = hkClassMember::getClassMemberTypeProperties(m_nativeType).m_size;
        return new hkDataArrayNative(m_world, addr, m_tupleCount, size, m_nativeType, m_nativeSubType, m_class, 0);
    }
    else if (m_nativeType == 0x16)
    {
        struct Array { void* p; int s; };
        const Array* a = (Array*)addr;
        int size = (int)hkVariantDataUtil::calcElementSize(m_nativeSubType, (hkClassMember::Type)0, m_class, 0);
        return new hkDataArrayNative(m_world, a->p, a->s, size, m_nativeSubType, (hkClassMember::Type)0, m_class, 0);
    }
    return 0;
}
}   // namespace f4m_1417d9e00
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
