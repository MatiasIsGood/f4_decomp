// src/f4staging/f4blk_141ef0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141ef8250
namespace f4m_141ef8250 {
class hkResourceHandle : public hkReferencedObject {
public:
    virtual void clearExternalLinks() = 0;
};

class hkMemoryResourceHandle : public hkResourceHandle {
public:
    virtual void clearExternalLinks();

private:
    struct ExternalLink {
        hkStringPtr m_memberName;
        hkStringPtr m_externalId;
    };

    hkReferencedObject* m_object;
    hkStringPtr m_name;
    hkArray<ExternalLink> m_externalLinks;
};

// src: PC_PDB_2019 0x141ef8250
void hkMemoryResourceHandle::clearExternalLinks()
{
    m_externalLinks.clear();
}
}   // namespace f4m_141ef8250

// @f4 0x141ef8310
namespace f4m_141ef8310 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

private:
    const char* m_string;
};

class hkMemoryResourceContainer;

class hkResourceContainer
{
public:
    virtual ~hkResourceContainer();
    unsigned long long m_unknown08;
};

class hkMemoryResourceContainer : public hkResourceContainer
{
public:
    hkMemoryResourceContainer(hkFinishLoadedObjectFlag flag);

    hkStringPtr m_name;
    hkMemoryResourceContainer* m_parent;
    hkArray<unsigned long long> m_resourceHandles;
    hkArray<hkMemoryResourceContainer*> m_children;
};

// src: PC_PDB_2019 0x141ef8310
hkMemoryResourceContainer::hkMemoryResourceContainer(hkFinishLoadedObjectFlag flag)
    : m_name(flag)
{
    if (flag.m_finishing)
    {
        for (int i = 0; i < m_children.m_size; ++i)
        {
            m_children.m_data[i]->m_parent = this;
        }
    }
}
}   // namespace f4m_141ef8310

// @f4 0x141ef8370
namespace f4m_141ef8370 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() {
        return DAT_14382a4d0;
    }
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    ~hkStringPtr();
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    virtual void vfunc1() {}
    virtual void vfunc2() {}
    virtual void deleteThis() {}

    union {
        volatile long m_refCountAndFlags;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
    uint32_t pad0C;

    void removeReference() {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long newVal;
            do {
                oldVal = m_refCountAndFlags;
                newVal = (oldVal & ~0xffff) | ((oldVal - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refCountAndFlags, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
class hkRefPtr {
public:
    T* m_pntr;

    void release() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void deallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

class hkMemoryResourceHandle : public hkBaseObject {};

class hkMemoryResourceContainer : public hkBaseObject {
public:
    hkStringPtr m_name;
    hkMemoryResourceContainer* m_parent;
    hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator> m_resourceHandles;
    hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator> m_children;

    virtual ~hkMemoryResourceContainer();
};

// src: PC_PDB_2019 0x141ef8370
hkMemoryResourceContainer::~hkMemoryResourceContainer() {
    hkRefPtr<hkMemoryResourceContainer>* children = m_children.m_data;
    for (int i = m_children.m_size - 1; i >= 0; --i) {
        children[i].release();
    }
    m_children.deallocate();

    hkRefPtr<hkMemoryResourceHandle>* handles = m_resourceHandles.m_data;
    for (int i = m_resourceHandles.m_size - 1; i >= 0; --i) {
        handles[i].release();
    }
    m_resourceHandles.deallocate();
}
}   // namespace f4m_141ef8370

// @f4 0x141ef8500
namespace f4m_141ef8500 {
class hkClass;

class hkMemoryResourceHandle : public hkReferencedObject {
public:
    char pad[0x20];
    hkMemoryResourceHandle();
    virtual void vfn_20() {}
    virtual void vfn_28() {}
    virtual void setName(const char* name) {}
    virtual void vfn_38() {}
    virtual void vfn_40() {}
    virtual void setObject(void* obj, const hkClass* klass) {}
};

struct ResContainer_ef8500 {
    char pad_00[0x20];
    hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator> m_handles;

    hkMemoryResourceHandle* addObject(const char* name, void* obj, const hkClass* klass);
};

hkMemoryResourceHandle* ResContainer_ef8500::addObject(const char* name, void* obj, const hkClass* klass) {
    hkMemoryResourceHandle* h = new hkMemoryResourceHandle();
    h->setName(name);
    h->setObject(obj, klass);
    m_handles.pushBack(hkRefPtr<hkMemoryResourceHandle>(h));
    h->removeReference();
    return h;
}
}   // namespace f4m_141ef8500

// @f4 0x141ef8a20
namespace f4m_141ef8a20 {
// hkMemoryResourceContainer::createContainer
// src: PDB 1.10.155 0x141ef8a20


extern unsigned long DAT_145b02960;
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

class hkMemoryResourceContainer : public hkReferencedObject
{
    public:
        hkMemoryResourceContainer(const char* name);

        // The class vtable slots above the lookup used below.
        virtual void* getResource(const char* name);
        virtual void addResource(const char* name, void* resource);
        virtual void removeResource(const char* name);
        virtual int getResourceCount() const;
        virtual const char* getName() const;
        virtual void setName(const char* name);
        virtual void* getResourceByIndex(int index);
        virtual void clearResources();
        virtual hkReferencedObject* getParent() const;
        virtual void setParent(hkMemoryResourceContainer* parent);

        virtual hkMemoryResourceContainer* findChild(const char* name, int flags);

        hkMemoryResourceContainer* createContainer(const char* name);

        struct ChildList
        {
            hkRefPtr<hkMemoryResourceContainer>* m_data;
            int m_size;
            int m_capacityAndFlags;
        };

    protected:
        const char* m_name;                     // 0x10
        hkMemoryResourceContainer* m_parent;    // 0x18
        void* m_resource;                       // 0x20
        void* m_userData;                       // 0x28
        ChildList m_children;                   // 0x30
};

static __forceinline void appendChild(hkMemoryResourceContainer::ChildList& list,
                                      const hkRefPtr<hkMemoryResourceContainer>& ref)
{
    if (list.m_size == (list.m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, &list, sizeof(hkRefPtr<hkMemoryResourceContainer>));

    hkRefPtr<hkMemoryResourceContainer>* slot = list.m_data + list.m_size;
    if (slot)
        new (slot) hkRefPtr<hkMemoryResourceContainer>(ref);
    ++list.m_size;
}

hkMemoryResourceContainer* hkMemoryResourceContainer::createContainer(const char* name)
{
    hkMemoryResourceContainer* existing = findChild(name, 0);
    if (existing)
        return existing;

    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    void* memory = router->heap().blockAlloc(sizeof(hkMemoryResourceContainer));
    hkMemoryResourceContainer* container =
        memory ? new (memory) hkMemoryResourceContainer(name) : 0;

    appendChild(m_children, container);

    container->m_parent = this;
    container->removeReference();
    return container;
}
}   // namespace f4m_141ef8a20

// @f4 0x141ef8cd0
namespace f4m_141ef8cd0 {
// hkResourceBase, hkResourceContainer, hkMemoryResourceContainer: // src: PDB 1.10.155
class hkResourceHandle;
class hkResourceMap;

class hkResourceBase : public hkReferencedObject {
public:
    enum Type {
        TYPE_RESOURCE,
        TYPE_CONTAINER
    };

    virtual Type getType() const = 0;
    virtual const char* getName(hkStringBuf& buffer) const = 0;
};

class hkMemoryResourceHandle : public hkResourceBase {};

class hkResourceContainer : public hkResourceBase {
public:
    virtual hkResourceHandle* createResource(const char* name, void* object, const hkClass* klass) = 0;
    virtual void destroyResource(hkResourceHandle* handle) = 0;
    virtual int getNumResources() = 0;
    virtual hkResourceHandle* findResourceByName(const char* resourceName, const hkClass* klass = 0, const hkResourceHandle* prevObject = 0) const = 0;
    virtual hkResourceContainer* getParent() = 0;
    virtual hkResourceContainer* createContainer(const char* name) = 0;
    virtual void destroyContainer(hkResourceContainer* container) = 0;
    virtual int getNumContainers() = 0;
    virtual hkResourceContainer* findContainerByName(const char* containerName, const hkResourceContainer* prevContainer = 0) const = 0;
    virtual hkResult parentTo(hkResourceContainer* newParent) = 0;
    virtual void tryToResolveLinks(hkResourceMap& resourceMap) = 0;
};

class hkMemoryResourceContainer : public hkResourceContainer {
public:
    virtual hkResult parentTo(hkResourceContainer* newParent);

protected:
    hkStringPtr m_name;
    hkMemoryResourceContainer* m_parent;
    hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator> m_resourceHandles;
    hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator> m_children;
};

// hkError::messageWarning is not yet bound in the shared symbol map.
extern int __cdecl FUN_1416ddfb0(int id, const char* description, const char* file, int line);

// src: PC_PDB_2019 0x141ef8cd0
hkResult hkMemoryResourceContainer::parentTo(hkResourceContainer* newParent)
{
    for (hkResourceContainer* parent = newParent; parent != 0; parent = parent->getParent()) {
        if (parent == this) {
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Cannot parent '" << m_name << "' to '"
                     << static_cast<hkMemoryResourceContainer*>(newParent)->m_name
                     << "' as this would create a circular dependency ";
                FUN_1416ddfb0(0xabba4554, assertBuf, "ResourceDatabase\\hkResourceHandle.cpp", 408);
            }
            return HK_FAILURE;
        }
    }

    addReference();
    int childIdx = m_parent->m_children.indexOf(this);
    m_parent->m_children.removeAtAndCopy(childIdx);

    hkMemoryResourceContainer* newParentMem = static_cast<hkMemoryResourceContainer*>(newParent);
    newParentMem->m_children.pushBack(this);
    m_parent = newParentMem;
    removeReference();

    return HK_SUCCESS;
}
}   // namespace f4m_141ef8cd0
