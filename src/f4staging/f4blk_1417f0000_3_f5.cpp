// src/f4staging/f4blk_1417f0000_3_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417f3690
namespace f4m_1417f3690 {
// src: Havok SDK (hkDataObject.h): identifies a data object
struct hkDataObject_Handle
{
    void* p0;
    void* p1;

    bool operator==(const hkDataObject_Handle& o) const { return p0 == o.p0 && p1 == o.p1; }
    bool operator!=(const hkDataObject_Handle& o) const { return !(*this == o); }
};

class hkDataClassImpl;

class hkDataClass
{
public:
    hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}

    hkDataClassImpl* m_impl;
};

// src: Havok SDK (hkDataObjectImpl.h)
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
        ++m_externalCount;
        addReference();
    }
    void removeExternalReference() const
    {
        --m_externalCount;
        removeReference();
    }

    mutable hkUint16 m_externalCount;
    hkUint16 m_memSize;
    mutable int m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkDataObject_Handle getHandle() const = 0;
    virtual hkDataClassImpl* getClass() const = 0;
};

// src: Havok SDK (hkDataObject.h): a counted handle to an object of a data world; it may be null
class hkDataObject
{
public:
    typedef hkDataObject_Handle Handle;

    hkDataObject(const hkDataObject& o) : m_impl(o.m_impl)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }
    hkBool32 isNull() const { return m_impl == 0; }
    Handle getHandle() const
    {
        Handle h;
        h.p0 = 0;
        h.p1 = 0;
        return m_impl ? m_impl->getHandle() : h;
    }
    const hkDataClass getClass() const { return m_impl->getClass(); }

    hkDataObjectImpl* m_impl;
};

namespace
{
struct HandleOps;

// Collects every object reachable from the root, with its index, before the XML is written.
class SeenObjects
{
public:
    void scanObject(const hkDataObject& objIn);
    void addClass(const hkDataClass& klass);
    hkDataObject FUN_1417f27a0(const hkDataObject& object); // callListenerAndCache
    void FUN_1417f38b0(const hkDataObject& object);         // scanObjectMembers

    hkMap<hkDataObject::Handle, int, HandleOps> m_indexFromHandle;
    hkArray<hkDataObject::Handle> m_objects;
};

// Q14: the two bodies below are stand-ins, not the game's code. In the game's file callListenerAndCache and
// scanObjectMembers are defined next to scanObject, and the compiler used what it saw in them: neither keeps a pointer
// to obj, so scanObject holds obj's implementation in a register across its calls and drops the null tests after the
// first use. With only their declarations it reloads obj from the stack each time. The unit's own definitions of these
// two functions replace the stand-ins.

// Stand-in for callListenerAndCache: its path without a listener, which hands back the object it was given.
hkDataObject SeenObjects::FUN_1417f27a0(const hkDataObject& object)
{
    return object;
}

// Stand-in for scanObjectMembers: it only reads the object; the game walks the object's members here.
void SeenObjects::FUN_1417f38b0(const hkDataObject& object)
{
    addClass(object.getClass());
}

// src: PC_PDB_2019 0x1417f3690
void SeenObjects::scanObject(const hkDataObject& objIn)
{
    if (objIn.isNull())
    {
        return;
    }
    if (m_indexFromHandle.getWithDefault(objIn.getHandle(), -1) == -1)
    {
        hkDataObject obj = FUN_1417f27a0(objIn);
        if (objIn.isNull())
        {
            return;
        }
        addClass(obj.getClass());
        int index = m_objects.getSize();
        m_objects.pushBack(obj.getHandle());
        m_indexFromHandle.insert(objIn.getHandle(), index);
        if (obj.getHandle() != objIn.getHandle())
        {
            m_indexFromHandle.insert(obj.getHandle(), index);
        }
        FUN_1417f38b0(obj);
    }
}
}
}   // namespace f4m_1417f3690
