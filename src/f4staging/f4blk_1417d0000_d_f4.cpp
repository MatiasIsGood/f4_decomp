// src/f4staging/f4blk_1417d0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417dd550
namespace f4m_1417dd550 {
struct hkDataObject_Handle {
    void *p0, *p1;
    hkDataObject_Handle() : p0(0), p1(0) {}
};
class hkDataWorld;
class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted();
    unsigned short m_externalCount, m_memSize;
    int m_count;
    void removeExternalReference() {
        --m_externalCount;
        if (!--m_count) delete this;
    }
};
class hkDataClassImpl : public hkDataRefCounted {
public:
    virtual const hkDataWorld *getWorld() const = 0;
};
class hkDataObjectImpl : public hkDataRefCounted {
public:
    virtual hkDataObject_Handle getHandle() const = 0;
    virtual const hkDataClassImpl *getClass() const = 0;
    virtual void member3() = 0;
    virtual void member4() = 0;
    virtual void member5() = 0;
    virtual void member6() = 0;
    virtual void member7() = 0;
    virtual void member8() = 0;
    virtual void member9() = 0;
    virtual void member10() = 0;
    virtual void member11() = 0;
    virtual void member12() = 0;
    virtual void member13() = 0;
    virtual void member14() = 0;
    virtual void member15() = 0;
    virtual void member16() = 0;
    virtual void member17() = 0;
    virtual void member18() = 0;
    virtual void member19() = 0;
    virtual void member20() = 0;
    virtual void member21() = 0;
    virtual void member22() = 0;
    virtual void member23() = 0;
    virtual void member24() = 0;
    virtual void member25() = 0;
    virtual void member26() = 0;
    virtual void member27() = 0;
    virtual void destroyMembers() = 0;
};
class hkDataObject {
public:
    hkDataObjectImpl *m_impl;
    ~hkDataObject() { if (m_impl) m_impl->removeExternalReference(); }
    hkDataObject_Handle getHandle() const {
        hkDataObject_Handle none;
        return m_impl ? m_impl->getHandle() : none;
    }
};
class hkDataWorld : public hkReferencedObject {
public:
    virtual void newClass() = 0;
    virtual void newObject() = 0;
    virtual void newArray() = 0;
    virtual void getType() = 0;
    virtual void getContents() = 0;
    virtual void findAllClasses() = 0;
    virtual void findClass() = 0;
    virtual hkDataObject findObject(const hkDataObject_Handle &) const = 0;
};

class hkDataObjectToNative {
public:
    struct CopyInfoOut {
        struct Patch { hkDataObject_Handle handle; void* addr; hkBool isVariant, isOwning; };
        struct Allocation { void* m_object; int m_size; };
        hkArray<Patch, hkContainerTempAllocator> m_patches;
        hkArray<Allocation, hkContainerTempAllocator> m_allocations;
    };
    hkDataObjectToNative(void* classReg, int flags) : m_classReg(classReg), m_flags(flags) {}
    hkVariant allocateObject(const hkDataObject& obj, CopyInfoOut& info);
    hkResult fillNativeMembers(void* dst, const hkDataObject& src, CopyInfoOut& info);
private:
    void* m_classReg;
    int m_flags;
};

extern void FUN_1417dd290(void *self);
extern void FUN_1417dd260(void *self);

struct Copier {
    struct PointerPatch { void* m_addr; hkBool m_isVariant, m_isOwning; };
    struct LiveObjectInfo { hkVariant m_variant; int m_refCount, m_size; };
    struct Pending { PointerPatch value; int next; };
    struct LivePair { hkDataObject_Handle key; LiveObjectInfo value; };
    hkArray<hkDataObject_Handle> m_todos;
    struct { Pending* nodes; char index[32]; } m_pointerPatchesFromHandle;
    struct { LivePair* entries; int size, mask; } m_liveInfoFromHandle;
    hkArray<hkDataObject_Handle> m_copyStack;
    hkArray<hkVariant> m_postFinishObjects;
    void* m_classReg;
    void* m_trackedData;
    unsigned m_allocatedOnHeap, m_destroyOnCopy;
    hkResult resolvePointer(const PointerPatch& patch, const hkDataObject_Handle& handle);
    void markAsDone(const hkDataObject_Handle& handle, hkVariant& v, int objectSize);
    hkResult processPointersAndAllocations(const hkDataObjectToNative::CopyInfoOut& info);
    hkVariant deepCopyToNative(const hkDataObject& obj);
};

// src: PC_PDB_2019 0x1417dd550
hkVariant Copier::deepCopyToNative(const hkDataObject& obj) {
    const hkDataWorld* world = obj.m_impl->getClass()->getWorld();
    hkDataObjectToNative::CopyInfoOut info;
    hkDataObjectToNative toNative(m_classReg, m_allocatedOnHeap);
    info.m_patches.reserve(32);
    hkVariant result = {0, 0};
    {
        PointerPatch patch = {&result, true, true};
        resolvePointer(patch, obj.getHandle());
    }
    while (m_todos.getSize()) {
        hkDataObject_Handle handle = m_todos.back();
        if (!handle.p0) {
            m_todos.popBack();
            m_copyStack.popBack();
            continue;
        }
        m_copyStack.pushBack(handle);
        m_todos.back() = hkDataObject_Handle();
        hkDataObject object = world->findObject(handle);
        hkVariant v = toNative.allocateObject(object, info);
        if (!v.m_object) {
            FUN_1417dd290(&m_pointerPatchesFromHandle);
            m_todos.clear();
            FUN_1417dd260(&m_liveInfoFromHandle);
            hkVariant none = {0, 0};
            return none;
        }
        int size = -1;
        hkDataObjectToNative::CopyInfoOut::Allocation& last = info.m_allocations[info.m_allocations.getSize() - 1];
        if (last.m_object == v.m_object) size = last.m_size;
        markAsDone(handle, v, size);
        toNative.fillNativeMembers(v.m_object, object, info);
        if (processPointersAndAllocations(info) != HK_SUCCESS) {
            FUN_1417dd290(&m_pointerPatchesFromHandle);
            m_todos.clear();
            FUN_1417dd260(&m_liveInfoFromHandle);
            hkVariant none = {0, 0};
            return none;
        }
        info.m_allocations.clear();
        info.m_patches.clear();
        if (m_destroyOnCopy) object.m_impl->destroyMembers();
    }
    return result;
}
}   // namespace f4m_1417dd550
