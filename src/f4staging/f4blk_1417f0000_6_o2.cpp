// src/f4staging/f4blk_1417f0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417f6150
namespace f4m_1417f6150 {
// src: PC_PDB_2019 0x1417f6150

// Only the declarations needed in this unit; the game's implementations are linked elsewhere.
struct hkStringMapOperations {};

template <class Operations, class Allocator>
class hkCachedHashMap
{
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    void* m_cachedIterator;

    hkCachedHashMap(Operations operations) throw();
    ~hkCachedHashMap();
};

class hkVersionPatchManager : public hkReferencedObject
{
public:
    struct PatchInfo
    {
        unsigned int m_version;   // +0x00
        char const* m_name;       // +0x08
    };

    class UidFromClassVersion
    {
    public:
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_byName;  // +0x00
        hkArray<PatchInfo const*, hkContainerHeapAllocator> m_infos;                // +0x18
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_byUid;   // +0x28

        __forceinline void* operator new(hk_size_t size)
        {
            return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
        }
        __forceinline void operator delete(void* p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(sizeof(UidFromClassVersion)));
        }
        __forceinline void* operator new(hk_size_t, void* p) { return p; }
        __forceinline void operator delete(void*, void*) {}

        UidFromClassVersion()
            : m_byName(hkStringMapOperations()), m_infos(), m_byUid(hkStringMapOperations()) {}
        ~UidFromClassVersion();
    };

    UidFromClassVersion* m_uidFromClassVersion;                                       // +0x10
    hkArray<PatchInfo const*, hkContainerHeapAllocator> m_patchInfos;                  // +0x18
    hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> m_patchIndexFromUid; // +0x28
    char m_section[0x28];                                                             // +0x38

    void clearProductPatches(char const* productPrefix);
};

void hkVersionPatchManager::clearProductPatches(char const* productPrefix)
{
    int prefixLength = hkString::strLen(productPrefix);
    for (int i = m_patchInfos.getSize() - 1; i >= 0; --i)
    {
        PatchInfo const* info = m_patchInfos[i];
        if (info->m_name && hkString::strNcmp(productPrefix, info->m_name, prefixLength) == 0)
        {
            m_patchInfos.removeAt(i);
        }
    }

    m_patchIndexFromUid.clear();

    delete m_uidFromClassVersion;

    void* memory = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(UidFromClassVersion));
    if (memory != 0)
        m_uidFromClassVersion = new (memory) UidFromClassVersion();
    else
        m_uidFromClassVersion = 0;
}
}   // namespace f4m_1417f6150

// @f4 0x1417f6390
namespace f4m_1417f6390 {
typedef unsigned __int64 hkUlong;
typedef unsigned __int64 hkUint64;

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// src: Havok (hkArray layout and flags)
template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkStringMapOperations;

// src: Havok (hkCachedHashMap<Operations, Allocator>)
template <class Operations, class Allocator>
class hkCachedHashMap
{
public:
    hkUlong getOrInsert(hkUlong key, hkUlong def);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
    char unk10[0x18 - 0x10];
};

// src: Havok (hkStringMap<V, Allocator>: string keys over hkCachedHashMap)
template <class V, class Allocator>
class hkStringMap
{
public:
    V getOrInsert(const char* key, V def) { return (V)m_map.getOrInsert(hkUlong(key), hkUlong(def)); }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: PC_PDB_2019 (class hkVersionPatchManager)
class hkVersionPatchManager
{
public:
    // src: PC_PDB_2019 (class hkVersionPatchManager::UidFromClassVersion, 64 bytes)
    class UidFromClassVersion
    {
    public:
        hkUint64 get(const char* name, int ver) const;

    private:
        const char* cache(const char* name) const;

        mutable hkStringMap<int, hkContainerHeapAllocator> m_indexFromName;    // 00
        mutable hkArray<const char*, hkContainerHeapAllocator> m_names;        // 18
        mutable hkStringMap<char*, hkContainerHeapAllocator> m_cachedNames;    // 28
    };
};

// src: PC_PDB_2019 0x1417f6390
hkUint64 hkVersionPatchManager::UidFromClassVersion::get(const char* name, int ver) const
{
    const char* cachedName = cache(name);
    int idx = m_indexFromName.getOrInsert(cachedName, m_names.getSize());
    if (idx == m_names.getSize()) {
        m_names.pushBack(cachedName);
    }
    return (hkUint64(ver) << 32) | unsigned(idx);
}
}   // namespace f4m_1417f6390

// @f4 0x1417f6430
namespace f4m_1417f6430 {
struct TableHolder_1417f6430
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    void** items;        
};

void* FUN_1417f6430(TableHolder_1417f6430* holder, int index)
{
    return holder->items[index];
}
}   // namespace f4m_1417f6430

// @f4 0x1417f6450
namespace f4m_1417f6450 {
class hkVersionPatchManager { public: class UidFromClassVersion { public: int getVersion(unsigned __int64 uid) const; }; };
// src: PC_PDB_2019 0x1417f6450
int hkVersionPatchManager::UidFromClassVersion::getVersion(unsigned __int64 uid) const { return static_cast<int>(uid >> 32); }
}   // namespace f4m_1417f6450

// @f4 0x1417f6460
namespace f4m_1417f6460 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void* FUN_141654fb0(void*);
void* FUN_1417c8e30(void*, void*, int);
void FUN_1417c8ee0(void*, void*, void*);

void* FUN_1417f6460(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* result = FUN_1417c8e30(&apArg1->m28, apArg2, 0);
        void* value4 = result;
        if (result == 0)
        {
            void* result2 = FUN_141654fb0(apArg2);
            FUN_1417c8ee0(&apArg1->m28, result2, result2);
            value4 = result2;
        }
        return value4;
    }
    return 0;
}
}   // namespace f4m_1417f6460

// @f4 0x1417f6ff0
namespace f4m_1417f6ff0 {
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkTypeManager;
struct hkDataClass_MemberInfo;
struct hkDataObject_Handle;

// Havok 2014.1 hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;

// Havok 2014.1 hkDataObject.h
class hkDataClass
{
	public:
		typedef hkDataClass_MemberInfo MemberInfo;
		struct Cinfo;
};

// Havok 2014.1 hkDataObject.h
class hkDataObject
{
	public:
		typedef hkDataObject_MemberHandle MemberHandle;
		typedef hkDataObject_Handle Handle;
};

// Havok 2014.1 hkDataObject.h
class hkDataWorld : public hkReferencedObject
{
	public:
		virtual hkDataClassImpl* newClass(const hkDataClass::Cinfo& cinfo) = 0;
		virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching = false) const = 0;
		virtual hkDataArrayImpl* newArray(hkDataObject& obj, hkDataObject::MemberHandle handle, const hkDataClass::MemberInfo& minfo) const = 0;

		enum DataWorldType
		{
			TYPE_NATIVE,
			TYPE_DICTIONARY
		};

		virtual hkEnum<DataWorldType, hkInt32> getType() const = 0;
		virtual hkDataObject getContents() const = 0;
		virtual void findAllClasses(hkArray<hkDataClassImpl*>::Temp& classesOut) const = 0;
		virtual hkDataClassImpl* findClass(const char* name) const = 0;
		virtual hkDataObject findObject(const hkDataObject::Handle& handle) const = 0;
		virtual hkTypeManager& getTypeManager() = 0;
};

// Havok 2014.1 hkDataObjectDict.h
class hkDataWorldDict : public hkDataWorld
{
	public:
		hkDataClassImpl* wrapClass(const hkClass& klass);
};

// Havok 2014.1 hkClassNameRegistry.h
class hkClassNameRegistry : public hkReferencedObject
{
	public:
		virtual const char* getName() const = 0;
		virtual const hkClass* getClassByName(const char* className) const = 0;
};

// Havok 2014.1 hkVersionPatchManager.h
class hkVersionPatchManager
{
	public:
		class ClassWrapper : public hkReferencedObject
		{
			public:
				virtual hkDataClassImpl* wrapClass(hkDataWorld* world, const char* typeName) = 0;
		};
};

// Havok 2014.1 hkVersionPatchManager.h
class hkDefaultClassWrapper : public hkVersionPatchManager::ClassWrapper
{
	public:
		virtual hkDataClassImpl* wrapClass(hkDataWorld* world, const char* typeName);

	protected:
		hkRefPtr<const hkClassNameRegistry> m_nameReg;
};

// src: PC_PDB_2019 0x1417f6ff0
hkDataClassImpl* hkDefaultClassWrapper::wrapClass(hkDataWorld* world, const char* typeName)
{
	hkDataClassImpl* clsImpl = world->findClass(typeName);
	if (clsImpl)
	{
		return clsImpl;
	}
	const hkClass* klass = m_nameReg->getClassByName(typeName);
	if (!klass)
	{
		return 0;
	}
	if (world->getType() == hkDataWorld::TYPE_DICTIONARY)
	{
		return static_cast<hkDataWorldDict*>(world)->wrapClass(*klass);
	}
	return 0;
}
}   // namespace f4m_1417f6ff0
