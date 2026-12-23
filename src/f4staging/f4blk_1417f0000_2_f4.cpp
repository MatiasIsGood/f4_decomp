// src/f4staging/f4blk_1417f0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x1417f2570
namespace f4m_1417f2570 {
struct hkStringMapOperations {};

template <typename Ops, typename Alloc = hkContainerHeapAllocator>
class hkCachedHashMap {
public:
    hkUint8 m_pad[0x18];
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
    void insert(hkUlong key, hkUlong val);
};

class hkTypeManager {
public:
    struct Type {
        int m_subType;
        Type* findTerminal();
    };
};

extern "C" const char* FUN_141935b80(hkTypeManager::Type* t);

struct hkDataClass_MemberInfo {
    const char* m_name;
    const char* m_owner;
    hkTypeManager::Type* m_type;
    const void* m_defaultVal;

    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_defaultVal(0) {}
};

class hkDataClassImpl;

class hkDataWorld {
public:
    virtual ~hkDataWorld();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual hkDataClassImpl* findClass(const char* name); // +0x50
};

class hkDataClassImpl {
public:
    virtual ~hkDataClassImpl();
    virtual hkDataWorld* getWorld() const;         // +0x08
    virtual const char* getName() const;           // +0x10
    virtual int getVersion() const;                // +0x18
    virtual hkDataClassImpl* getParent() const;    // +0x20
    virtual void v5();
    virtual int getNumDeclaredMembers() const;     // +0x30
};

class hkDataClass {
public:
    hkDataClassImpl* m_impl;
    hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}
    void getAllDeclaredMemberInfo(hkArrayBase<hkDataClass_MemberInfo>& out) const;
};

class TagfileCollector {
public:
    hkUint8 m_pad0[0x38];
    hkArray<hkDataClass> m_classes; // +0x38
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classMap; // +0x48

    void collectClass(const hkDataClass& klass);
};

void TagfileCollector::collectClass(const hkDataClass& klass) {
    if ((int)m_classMap.getWithDefault((hkUlong)klass.m_impl->getName(), (hkUlong)-1) != -1) {
        return;
    }

    if (klass.m_impl->getParent()) {
        hkDataClass parent(klass.m_impl->getParent());
        collectClass(parent);
    }

    m_classMap.insert((hkUlong)klass.m_impl->getName(), (hkUlong)m_classes.getSize());
    m_classes.pushBack(klass);

    hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator> members;
    members.setSize(klass.m_impl->getNumDeclaredMembers());
    klass.getAllDeclaredMemberInfo(members);

    for (int i = 0; i < members.getSize(); ++i) {
        hkTypeManager::Type* term = members[i].m_type->findTerminal();
        if (term->m_subType == 6) {
            hkDataClass sub(klass.m_impl->getWorld()->findClass(FUN_141935b80(term)));
            collectClass(sub);
        }
    }
}
}   // namespace f4m_1417f2570

// @f4 0x1417f27a0
namespace f4m_1417f27a0 {
// src: Havok SDK (hkDataObject.h): identifies a data object
struct hkDataObject_Handle {
    hkDataObject_Handle() : p0(0), p1(0) {}
    bool operator==(const hkDataObject_Handle& o) const { return o.p0 == p0 && o.p1 == p1; }
    bool operator!=(const hkDataObject_Handle& o) const { return !(*this == o); }

    void* p0;
    void* p1;
};

class hkDataClassImpl;

class hkDataClass {
public:
    hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}

    hkDataClassImpl* m_impl;
};

// src: Havok SDK (hkDataObjectImpl.h)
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

class hkDataObjectImpl : public hkDataRefCounted {
public:
    virtual hkDataObject_Handle getHandle() const = 0;
    virtual hkDataClassImpl* getClass() const = 0;
};

class hkDataObject {
public:
    hkDataObject(hkDataObjectImpl* impl = 0) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }
    hkDataObject(const hkDataObject& o) : m_impl(o.m_impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }
    ~hkDataObject()
    {
        if (m_impl)
            m_impl->removeExternalReference();
    }
    hkDataObject& operator=(const hkDataObject& o)
    {
        if (o.m_impl)
            o.m_impl->addExternalReference();
        if (m_impl)
            m_impl->removeExternalReference();
        m_impl = o.m_impl;
        return *this;
    }
    bool isNull() const { return m_impl == 0; }
    hkDataObject_Handle getHandle() const
    {
        hkDataObject_Handle h;
        return m_impl ? m_impl->getHandle() : h;
    }
    hkDataObjectImpl* getImplementation() const { return m_impl; }
    hkDataClass getClass() const { return m_impl->getClass(); }

    hkDataObjectImpl* m_impl;
};

namespace {

struct HandleOps;

// src: Havok SDK (hkMapBase<hkDataObject_Handle, int, HandleOps>), the members this function needs
class HandleIndexMap {
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

class SeenObjects;

}  // namespace

// src: Havok SDK (hkTagfileWriter::AddDataObjectListener): lets the caller replace objects as they are written
class AddDataObjectListener {
public:
    virtual ~AddDataObjectListener();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual hkDataObject addDataObjectCallback(const hkDataObject& object) = 0;
};

namespace {

// Collects every object reachable from the root, with its index, before the XML is written.
class SeenObjects {
public:
    hkDataObject callListenerAndCache(const hkDataObject& object);

    HandleIndexMap m_indexFromHandle;
    hkArray<hkDataObject_Handle> m_objects;
    AddDataObjectListener* m_listener;
    hkArray<hkDataObject> m_cachedObjects;
};

// Lets the listener replace an object; a replacement is kept alive in m_cachedObjects.
// src: PC_PDB_2019 0x1417f27a0
hkDataObject SeenObjects::callListenerAndCache(const hkDataObject& object)
{
    if (m_listener) {
        hkDataObject obj = m_listener->addDataObjectCallback(object);
        if (object.getHandle() != obj.getHandle()) {
            m_cachedObjects.expandOne() = obj;
            return obj;
        }
    }
    return object;
}

}  // namespace
}   // namespace f4m_1417f27a0
