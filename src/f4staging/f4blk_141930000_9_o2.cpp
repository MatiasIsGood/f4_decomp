// src/f4staging/f4blk_141930000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141939870
namespace f4m_141939870 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkClass;

class hkDataObjectImpl
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual const hkClass* unknown010();
};

class hkDataObject
{
public:
    hkDataObjectImpl* unknown000;
};

class hkClass
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual const char* unknown010() const;
};

class hkClassNameRegistry
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual const hkClass* unknown028(const char* name) const;
};

class hkDataObjectToNative
{
public:
    const hkClassNameRegistry* classReg;
    uint32_t allocatedOnHeap;
    uint8_t unknown00c[0x4];

    const hkClass* findClassOf(const hkDataObject& obj);
};

const hkClass* FUN_141939870(hkDataObjectToNative* object, const hkDataObject& obj)
{
    const hkClass* dataClass = obj.unknown000->unknown010();
    const char* className = dataClass->unknown010();
    return object->classReg->unknown028(className);
}
}   // namespace f4m_141939870
