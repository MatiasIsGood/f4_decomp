// src: Havok 2014 SDK Common/Serialize/Data/Util/hkDataObjectToNative.h, hkDataObject.inl, hkDataObjectImpl.h; shape and layouts from PDB (PC_PDB_2019 1.10.155)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#include "f4_common.h"
#include "hkPlanarPrelude.h"

class hkDataObjectImpl;
class hkDataClassImpl;
class hkDataObjectToNative;

void FUN_1416550c0(void* dst, int c, int nbytes);   // hkString::memSet (0x1416550c0)

class hkClass
{
public:
    int getDescribedVersion() const;
    int getObjectSize() const;
};

class hkClassNameRegistry
{
public:
    virtual ~hkClassNameRegistry();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual const hkClass* getClassByName(const char* name) const = 0;   // slot 5 (+0x28)
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    mutable unsigned int m_memSizeAndExternalCount;   // 0x8
    mutable int m_count;                              // 0xc
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual const void* getWorld() const = 0;      // slot 1
    virtual const char* getName() const = 0;       // slot 2 (+0x10)
    virtual int getVersion() const = 0;            // slot 3 (+0x18)
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual void getHandle() const = 0;                       // slot 1
    virtual const hkDataClassImpl* getClass() const = 0;      // slot 2 (+0x10)
};

class hkDataClass
{
public:
    hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}
    ~hkDataClass() {}
    hkBool32 isNull() const { return m_impl == 0; }
    const char* getName() const { return m_impl->getName(); }
    int getVersion() const { return m_impl->getVersion(); }
    hkDataClassImpl* m_impl;
};

class hkDataObject
{
public:
    const hkDataClass getClass() const { return hkDataClass(const_cast<hkDataClassImpl*>(m_impl->getClass())); }
    hkDataObjectImpl* m_impl;
};

namespace hkDataObjectUtil
{
    int getExtraStorageSize(const hkClass* klass, const hkDataObject& obj);
}

class hkDataObjectToNative
{
public:
    struct CopyInfoOut
    {
        struct Alloc
        {
            void set(void* p, int s) { addr = p; size = s; }
            void* addr;
            int size;
        };
        unsigned char m_pad[0x10];
        hkArray<Alloc, hkContainerTempAllocator> allocs;   // 0x10
    };
    hkVariant allocateObject(const hkDataObject& obj, CopyInfoOut& infoOut);
    const hkClassNameRegistry* m_classReg;   // 0x0
};

hkVariant hkDataObjectToNative::allocateObject(const hkDataObject& obj, CopyInfoOut& infoOut)
{
    hkVariant vnull = { 0, 0 };
    if (obj.getClass().isNull() || obj.getClass().getName() == 0)
    {
        return vnull;
    }

    if (const hkClass* klass = m_classReg->getClassByName(obj.getClass().getName()))
    {
        if (klass->getDescribedVersion() != obj.getClass().getVersion())
        {
        }
        int objectSize = klass->getObjectSize();
        objectSize += hkDataObjectUtil::getExtraStorageSize(klass, obj);
        void* object = hkMemHeapBlockAlloc<char>(objectSize);
        infoOut.allocs.expandOne().set(object, objectSize);

        FUN_1416550c0(object, 0, objectSize);

        hkVariant ret = { object, klass };
        return ret;
    }

    return vnull;
}
