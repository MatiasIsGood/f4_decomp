// src/f4staging/f4blk_1417f0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417f7140
namespace f4m_1417f7140 {
extern uint32_t DAT_145b02960;

void FUN_1417f4ea0(void* object);

struct ThreadState_1417f7140
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* currentObject;
};

struct Provider_1417f7140
{
    virtual void unk00();
    virtual void* unk08(uint32_t index);
};

void FUN_1417f7140()
{
    ThreadState_1417f7140* state = (ThreadState_1417f7140*)TlsGetValue(DAT_145b02960);
    Provider_1417f7140* provider = *(Provider_1417f7140**)((uint8_t*)state + 0x58);
    void* object = provider->unk08(0x60);
    if (object != 0)
        FUN_1417f4ea0(object);
}
}   // namespace f4m_1417f7140

// @f4 0x1417f7180
namespace f4m_1417f7180 {
template <typename K, typename V, typename A> class hkPointerMap;

template <typename K, typename V, typename Map>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V m_value;
        int m_next;
    };

    int getFirstIndex(K key) const;
    hkArray<Value> m_values; // Member names inferred from traversal.
};

class hkVersionPatchManager
{
public:
    struct PatchInfo;
};

typedef hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator> > DependencyMap;

// src: PC_PDB_2019 0x1417f7180
int walkDependencies(int curIndex, hkArray<int>& order, const DependencyMap& incoming,
                     int counter, hkArray<int>& pending,
                     const hkArray<const hkVersionPatchManager::PatchInfo*>& patchInfos)
{
    if (order[curIndex] == -1)
    {
        order[curIndex] = -2;
        pending.pushBack(curIndex);
        for (int i = incoming.getFirstIndex(curIndex); i != -1; i = incoming.m_values[i].m_next)
        {
            int dependency = incoming.m_values[i].m_value;
            switch (order[dependency])
            {
            case -1:
                counter = walkDependencies(dependency, order, incoming, counter, pending, patchInfos);
                break;
            case -2: // a cycle: the dependency is still on the pending stack
                pending.pushBack(dependency);
                pending.popBack();
                break;
            }
        }

        pending.popBack();
        order[curIndex] = counter;
        ++counter;
    }
    return counter;
}
}   // namespace f4m_1417f7180

// @f4 0x1417f72f0
namespace f4m_1417f72f0 {
struct TwoArrays {
    void* firstData;
    void* secondData;
    int32_t firstCount;
    int32_t secondCount;
};

int FUN_1417f72f0(TwoArrays* arrays)
{
    if (arrays->firstCount == -1) {
        if (arrays->firstData != nullptr) return 0;
        if (arrays->secondCount == -1) return 0;
        if (arrays->secondData != nullptr) goto succ;
        return 0;
    }
    if (arrays->secondCount == -1) {
        if (arrays->firstData == nullptr) return 0;
        if (arrays->secondData == nullptr) goto succ;
        return 0;
    }
    if (arrays->firstData == nullptr) return 0;
    goto succ;
succ:
    return 1;
}
}   // namespace f4m_1417f72f0

// @f4 0x1417f7340
namespace f4m_1417f7340 {
class hkMemoryAllocator { public: virtual void v0(); };
struct hkContainerHeapAllocator : hkMemoryAllocator {};
extern hkContainerHeapAllocator DAT_14382a4d0;

class Dummy;

template <class T> struct hkMapOperations {};

template <class K, class V, class Ops>
class hkMapBase
{
public:
    Dummy* findKey(K key) const;
    unsigned int insert(hkMemoryAllocator& alloc, K key, V value);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class K, class V, class A>
class hkPointerMap
{
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class K, class V, class M>
class hkSerializeMultiMap
{
public:
    struct Item { int m_value; int m_next; };
    Item* m_items;
    int m_numItems;
    int m_capacity;
    M m_indexMap;

    int getFirstIndex(int key) const;
    int getNextIndex(int index) const { return m_items[index].m_next; }
};

typedef hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator> > hkIntMultiMap;
typedef hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > hkUint64Map;

// src: PC_PDB_2019 0x1417f7340
int findPatchIndexInDependencies(int indexToFind, int startIndex, const hkIntMultiMap& incoming, hkUint64Map& done)
{
    if ((int)(__int64)done.findKey(startIndex) > done.m_hashMod)
    {
        done.insert(DAT_14382a4d0, startIndex, 0);
        for (int i = incoming.getFirstIndex(startIndex); i != -1; i = incoming.getNextIndex(i))
        {
            int dep = incoming.m_items[i].m_value;
            if (indexToFind == dep || findPatchIndexInDependencies(indexToFind, dep, incoming, done))
                return 1;
        }
    }
    return 0;
}
}   // namespace f4m_1417f7340

// @f4 0x1417f7400
namespace f4m_1417f7400 {
extern "C" unsigned __int64 FUN_1417f5f90(const void* manager, const char* classname, int version);

class hkDataWorld;
class hkDataClass { public: struct Cinfo; };
class hkDataObject;
class hkDataObjectImpl;
class hkDataArrayImpl;
struct _hkDataObject_MemberHandle;
struct hkDataClass_MemberInfo;

class hkDataClassImpl
{
public:
    virtual ~hkDataClassImpl();
    virtual const hkDataWorld* getWorld() const = 0; // inferred
    virtual const char* getName() const = 0;
    virtual int getVersion() const = 0;
};

class hkDataWorld : public hkReferencedObject
{
public:
    enum DataWorldType;
    virtual hkDataClassImpl* newClass(const hkDataClass::Cinfo&) = 0;
    virtual hkDataObjectImpl* newObject(const hkDataClass&, bool) const = 0;
    virtual hkDataArrayImpl* newArray(hkDataObject&, const _hkDataObject_MemberHandle*,
                                     const hkDataClass_MemberInfo&) const = 0;
    virtual hkEnum<DataWorldType, int> getType() const = 0;
    virtual hkDataObject getContents() const = 0;
    virtual void findAllClasses(hkArray<hkDataClassImpl*>::Temp&) const = 0;
    virtual hkDataClassImpl* findClass(const char*) const = 0;
};

struct UidItem
{
    hkUint64 uid;
    int index;
    bool operator==(UidItem rhs) const { return uid == rhs.uid; }
};

template<class T>
class HeapArray
{
public:
    hkArray<T> m_items; // inferred
    void insert(const T&);
};

typedef hkPointerMap<hkUint64, int> UidMap;

class hkVersionPatchManager : public hkReferencedObject
{
public:
    class UidFromClassVersion;
    enum PatchType { PATCH_DEPENDS = 7 };
    struct DependsPatch { const char* name; int version; };
    struct ComponentPatch { PatchType type; const void* data; };
    struct PatchInfo
    {
        const char* oldName;
        const char* newName;
        int oldVersion;
        int newVersion;
        const ComponentPatch* component;
        int numComponent;
    };

    hkUint64 getClassVersion(const char*, int) const;
    UidFromClassVersion* m_uidFromClassVersion;
    hkArray<const PatchInfo*> m_patches;
    UidMap m_patchIndexFromUid; // inferred
};

// src: PC_PDB_2019 0x1417f7400
void setAllDependeciesToDo(HeapArray<UidItem>& todo, const char* classname, int version,
                           const hkDataWorld& worldToUpdate, const hkVersionPatchManager& man,
                           const UidMap& idxNewSrcFromUid, const UidMap& patchesDone)
{
    const hkUint64 uid = FUN_1417f5f90(&man, classname, version);
    const hkDataClassImpl* cls = worldToUpdate.findClass(classname);
    int index = -1;
    if (!cls || cls->getVersion() != version)
        index = idxNewSrcFromUid.getWithDefault(uid, -1);
    int state = patchesDone.getWithDefault(uid, 0);
    if (index == -1 || state == 1)
        index = man.m_patchIndexFromUid.getWithDefault(uid, -1);

    {
        UidItem item = { uid, index };
        if (state != 2)
        {
            bool found = false;
            for (int i = 0; i < todo.m_items.getSize(); ++i)
            {
                if (item == todo.m_items[i])
                {
                    found = true;
                    break;
                }
            }
            if (!found)
                todo.insert(item);
        }
    }
    if (index >= 0)
    {
        const hkVersionPatchManager::PatchInfo* p = man.m_patches[index];
        for (int i = p->numComponent - 1; i >= 0; --i)
        {
            const hkVersionPatchManager::ComponentPatch& component = p->component[i];
            if (component.type == hkVersionPatchManager::PATCH_DEPENDS)
            {
                const hkVersionPatchManager::DependsPatch* dep =
                    static_cast<const hkVersionPatchManager::DependsPatch*>(component.data);
                setAllDependeciesToDo(todo, dep->name, dep->version, worldToUpdate, man,
                                     idxNewSrcFromUid, patchesDone);
            }
        }
    }
}
}   // namespace f4m_1417f7400
