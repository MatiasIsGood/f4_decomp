#include "f4_common.h"
#include "hkPlanarPrelude.h"

// Havok serialization types not yet in the shared headers.
class hkClass
{
public:
    const char* getName() const;
    int getObjectSize() const;
    hkBool hasVtable() const;
    const hkVariant* getAttribute(const char* name) const;
};

// A live object whose reference count word is rewritten in place.
struct hkLiveObject
{
    virtual ~hkLiveObject() {}
    volatile long m_memSizeAndRefCount;
};

class hkTypeInfoRegistry
{
public:
    virtual ~hkTypeInfoRegistry();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void finishLoadedObject(void* object, const char* className) const;
};

struct hkDataObject_Handle
{
    __int64 m_p0;
    __int64 m_p1;
};

struct LiveObjectInfo
{
    hkLiveObject* m_object;
    const hkClass* m_class;
    short m_numRefs;
    int m_size;
};

struct LiveEntry
{
    __int64 m_key;
    __int64 m_handleExtra;
    LiveObjectInfo m_value;
};

struct LiveMap
{
    LiveEntry* m_elem;
    int m_numElems;
    int m_hashMod;

    int skipEmpty(int index) const
    {
        while (index <= m_hashMod && m_elem[index].m_key == -1)
            ++index;
        return index;
    }
};

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;
void FUN_1414d7200(hkMemoryAllocator& alloc, void* arr, int elemSize);

struct PostFinishArray
{
    hkVariant* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(void* object, const hkClass* klass)
    {
        if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
            FUN_1414d7200(DAT_14382a4d0, this, 16);
        hkVariant* slot = &m_data[m_size];
        if (slot) {
            slot->m_object = object;
            slot->m_class = klass;
        }
        ++m_size;
    }
};

struct Copier
{
    char m_todos[16];
    char m_patches[40];
    LiveMap m_liveInfoFromHandle;
    char m_copyStack[16];
    PostFinishArray m_postFinishObjects;
    void* m_classReg;
    void* m_trackedData;
    unsigned int m_allocatedOnHeap;
    unsigned int m_destroyOnCopy;

    void finishAndRefcountLiveObjects(const hkTypeInfoRegistry* typeReg);
};


// src: PC_PDB_2019 0x1417ddb60
void Copier::finishAndRefcountLiveObjects(const hkTypeInfoRegistry* typeReg)
{
    __int64 i = m_liveInfoFromHandle.skipEmpty(0);
    while (static_cast<int>(i) <= m_liveInfoFromHandle.m_hashMod) {
        LiveObjectInfo info = m_liveInfoFromHandle.m_elem[static_cast<int>(i)].m_value;
        if (info.m_class->getAttribute("hk.PostFinish")) {
            m_postFinishObjects.pushBack(info.m_object, info.m_class);
        }
        if (info.m_numRefs > 0) {
            int size = info.m_size;
            if (size <= -1)
                size = info.m_class->getObjectSize();
            long newVal = ((short)size << 16) | (unsigned short)info.m_numRefs;
            long old;
            do {
                old = info.m_object->m_memSizeAndRefCount;
            } while (_InterlockedCompareExchange(&info.m_object->m_memSizeAndRefCount, newVal, old) != old);
        }
        typeReg->finishLoadedObject(info.m_object, info.m_class->getName());
        info.m_class->hasVtable();
        i = m_liveInfoFromHandle.skipEmpty(static_cast<int>(i) + 1);
    }
}
