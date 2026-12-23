// src/f4staging/f4blk_1417f0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkMultiMap.h"

// @f4 0x1417f6080
namespace f4m_1417f6080 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    char m_pad[0x58];
    hkMemoryAllocator* m_heap;

    static hkMemoryRouter& getInstance() {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    }

    hkMemoryAllocator& heap() {
        return *m_heap;
    }
};

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <class Operations, class Allocator>
class hkCachedHashMap {
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    void* m_pad10;

    hkCachedHashMap(Operations ops = Operations());
};

template <class K, class V, class Operations>
class hkMapBase {
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;

    void clear();
};

template <class K>
struct hkMapOperations {};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    void clear() {
        m_size = 0;
    }
};

class hkReferencedObject {
public:
    void* m_vtable;
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
    uint32_t m_pad0C;
};

class hkVersionPatchManager : public hkReferencedObject {
public:
    class UidFromClassVersion {
    public:
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map0;
        hkArrayBase<void*> m_array;
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map1;

        UidFromClassVersion() : m_map0(), m_array(), m_map1() {}
        ~UidFromClassVersion();

        void* operator new(size_t n) {
            return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(n));
        }

        void operator delete(void* p) {
            if (p) {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(UidFromClassVersion));
            }
        }
    };

    UidFromClassVersion* m_uidFromClassVersion;
    hkArrayBase<const void*> m_patchInfos;
    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_patchIndexFromUid;

    void clearPatches();
};

// src: PC_PDB_2019 0x1417f6080
void hkVersionPatchManager::clearPatches() {
    m_patchInfos.clear();
    m_patchIndexFromUid.clear();
    delete m_uidFromClassVersion;
    m_uidFromClassVersion = new UidFromClassVersion();
}
}   // namespace f4m_1417f6080

// @f4 0x1417f6290
namespace f4m_1417f6290 {
// src: PC_PDB_2019 0x1417f6290 (symbol map: hkVersionPatchManager::UidFromClassVersion::~UidFromClassVersion();
//      hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> getIterator, isValid, getNext, getValue and
//      destructor, hkMemoryRouter::easyFree; Havok 2014.1 hkStringMap and hkDeallocate)

class Dummy;
struct hkStringMapOperations;

template <typename Operations, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    ~hkCachedHashMap();

    Iterator getIterator() const;
    hkUlong getValue(Iterator it) const;
    Iterator getNext(Iterator it) const;
    hkBool isValid(Iterator it) const;

    void* m_elem;      // 00
    int m_numElems;    // 08
    int m_hashMod;     // 0c
    hkUlong unk10;
};

template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

    Iterator getIterator() const { return m_map.getIterator(); }
    V getValue(Iterator it) const { return (V)m_map.getValue(it); }
    Iterator getNext(Iterator it) const { return m_map.getNext(it); }
    hkBool isValid(Iterator it) const { return m_map.isValid(it); }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

class hkVersionPatchManager
{
public:
    // src: PC_PDB_2019 0x1417f6290
    class UidFromClassVersion
    {
    public:
        ~UidFromClassVersion();

        hkStringMap<int> m_indexFromName;     // 00
        hkArray<const char*> m_names;         // 18
        hkStringMap<char*> m_cachedNames;     // 28
    };
};

hkVersionPatchManager::UidFromClassVersion::~UidFromClassVersion()
{
    for (hkStringMap<char*>::Iterator it = m_cachedNames.getIterator(); m_cachedNames.isValid(it);
         it = m_cachedNames.getNext(it)) {
        hkDeallocate<char>(m_cachedNames.getValue(it));
    }
}
}   // namespace f4m_1417f6290

// @f4 0x1417f64d0
namespace f4m_1417f64d0 {
// src: Havok 2013.2 Common/Serialize/Version/hkVersionPatchManager.cpp:736 (preparePatches)
// src: PC_PDB_2019 0x1417f64d0

// src: Havok 2013.2 Common/Base/Container/StringMap/hkCachedHashMap.h
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
	public:
		typedef class Dummy* Iterator;

		hkCachedHashMap(Operations ops = Operations());
		~hkCachedHashMap();

		Iterator getIterator() const;
		hkUlong getKey( Iterator i ) const;
		hkUlong getValue( Iterator i ) const;
		Iterator getNext( Iterator i ) const;
		hkBool isValid( Iterator i ) const;
		void insert( hkUlong key, hkUlong val );
		Iterator findKey( hkUlong key ) const;
		hkBool hasKey( hkUlong key ) const { return isValid(findKey(key)); }
		hkUlong getWithDefault( hkUlong key, hkUlong def ) const;
		hkResult remove( hkUlong key );
		void clear();

	protected:
		struct Elem
		{
			hkUlong hash;
			hkUlong key;
			hkUlong value;
		};
		Elem* m_elem;
		int m_numElems;
		int m_hashMod;
		Operations m_ops;
};

// src: Havok 2013.2 Common/Base/Container/StringMap/hkStringMap.h
struct hkStringMapOperations
{
};

template <typename V, typename Allocator=hkContainerHeapAllocator>
class hkStringMap
{
	public:
		typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

		hkStringMap()
		{
		}
		__forceinline void insert( const char* key, V val )
		{
			m_map.insert( hkUlong(key), hkUlong(val) );
		}
		__forceinline V getWithDefault( const char* key, V def ) const
		{
			return (V)m_map.getWithDefault( hkUlong(key), hkUlong(def) );
		}
		__forceinline hkResult remove( const char* key )
		{
			return m_map.remove( hkUlong(key) );
		}
		__forceinline Iterator getIterator() const
		{
			return m_map.getIterator();
		}
		__forceinline V getValue( Iterator i ) const
		{
			return (V)m_map.getValue(i);
		}
		__forceinline Iterator getNext( Iterator i ) const
		{
			return m_map.getNext(i);
		}
		__forceinline hkBool isValid( Iterator i ) const
		{
			return m_map.isValid(i);
		}

	protected:
		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: Havok 2013.2 Common/Base/Container/StringMap/hkStorageStringMap.h
template <typename V, typename Allocator=hkContainerHeapAllocator>
class hkStorageStringMap : public hkStringMap<V, Allocator>
{
};

// src: Havok 2013.2 Common/Base/Memory/Allocator/FreeList/hkFreeList.h
class hkFreeList
{
	protected:
		void* m_free;
		hk_size_t m_elementSize;
		void* m_lastIncrementalBlock;
		void* m_activeBlocks;
		void* m_freeBlocks;
		hk_size_t m_blockSize;
		hk_size_t m_align;
		hk_size_t m_numBlockElements;
		hkUint8* m_top;
		hkUint8* m_blockEnd;
		hkMemoryAllocator* m_elementAllocator;
		hkMemoryAllocator* m_blockAllocator;
		hk_size_t m_totalNumElements;
	public:
		hk_size_t m_numFreeElements;
};

// src: Havok 2013.2 Common/Serialize/TypeManager/hkTypeManager.h
struct hkLegacyType
{
	public:
		enum Type
		{
			TYPE_VOID = 0,
			TYPE_BYTE,
			TYPE_INT,
			TYPE_REAL,
			TYPE_VEC_4,
			TYPE_VEC_8,
			TYPE_VEC_12,
			TYPE_VEC_16,
			TYPE_OBJECT,
			TYPE_STRUCT,
			TYPE_CSTRING,
			TYPE_NUM_BASIC_TYPES,
			TYPE_MASK_BASIC_TYPES = 0xf,
			TYPE_ARRAY = 0x10,
			TYPE_TUPLE = 0x20
		};
};

class hkTypeManager : public hkReferencedObject
{
	public:
		enum SubType
		{
			SUB_TYPE_INVALID,
			SUB_TYPE_VOID,
			SUB_TYPE_BYTE,
			SUB_TYPE_REAL,
			SUB_TYPE_INT,
			SUB_TYPE_CSTRING,
			SUB_TYPE_CLASS,
			SUB_TYPE_POINTER,
			SUB_TYPE_ARRAY,
			SUB_TYPE_TUPLE,
			SUB_TYPE_COUNT_OF
		};
		struct Type
		{
			SubType m_subType;
			Type* m_parent;
			union
			{
				const char* m_name;
				int m_size;
			} m_extra;
		};
		Type* getType(hkLegacyType::Type type, const char* className, int numTupleSize);

		Type* m_homogenousClass;
		Type* m_builtInTypes[SUB_TYPE_COUNT_OF];
		hkStorageStringMap<Type*> m_classMap;
		hkPointerMultiMap<hkUint32, Type*> m_typeMultiMap;
		hkFreeList m_typeFreeList;
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObjectDeclarations.h
class hkDataObject;
class hkDataArray;
class hkDataClass;
class hkDataWorld;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef int hkDataObject_Iterator;
typedef hkTypeManager::Type* hkDataObject_Type;
struct hkDataObject_Handle
{
	void* p0;
	void* p1;
};
struct hkDataClass_MemberInfo
{
	const char* m_name;
	const hkDataClassImpl* m_owner;
	hkTypeManager::Type* m_type;
	const void* m_valuePtr;
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObjectImpl.h
class hkDataRefCounted
{
	public:
		virtual ~hkDataRefCounted() {}
		mutable hkUint16 m_memSize;
		mutable hkInt16 m_externalCount;
		mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
	public:
		virtual const hkDataWorld* getWorld() const = 0;
		virtual const char* getName() const = 0;
		virtual int getVersion() const = 0;
		virtual hkDataClassImpl* getParent() const = 0;
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObject.h
class hkDataClass
{
	public:
		typedef hkDataClass_MemberInfo MemberInfo;
		struct Cinfo
		{
			struct Member
			{
				const char* name;
				hkDataObject_Type type;
				const void* valuePtr;
			};
			const char* name;
			int version;
			const char* parent;
			hkArray<Member> members;
		};

		__forceinline hkDataClass( hkDataClassImpl* impl ) : m_impl(impl) {}
		__forceinline ~hkDataClass() {}
		__forceinline hkBool32 isNull() const { return m_impl == 0; }
		__forceinline const char* getName() const { return m_impl->getName(); }
		__forceinline int getVersion() const { return m_impl->getVersion(); }
		__forceinline hkDataClassImpl* getImplementation() { return m_impl; }
		__forceinline const hkDataClassImpl* getImplementation() const { return m_impl; }

	private:
		hkDataClassImpl* m_impl;
};

class hkDataObject
{
	public:
		typedef hkDataObject_Type Type;
		typedef hkDataObject_MemberHandle MemberHandle;
		typedef hkDataObject_Iterator Iterator;
		typedef hkDataObject_Handle Handle;
};

class hkDataWorld : public hkReferencedObject
{
	public:
		enum DataWorldType
		{
			TYPE_NATIVE,
			TYPE_DICTIONARY
		};

		virtual hkDataClassImpl* newClass(const hkDataClass::Cinfo& cinfo) = 0;
		virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching = false) const = 0;
		virtual hkDataArrayImpl* newArray(hkDataObject& obj, hkDataObject::MemberHandle handle, const hkDataClass::MemberInfo& minfo) const = 0;
		virtual hkEnum<DataWorldType, hkInt32> getType() const = 0;
		virtual hkDataObject getContents() const = 0;
		virtual void findAllClasses(hkArray<hkDataClassImpl*>::Temp& classesOut) const = 0;
		virtual hkDataClassImpl* findClass(const char* name) const = 0;
		virtual hkDataObject findObject(const hkDataObject::Handle& handle) const = 0;
		virtual hkTypeManager& getTypeManager() = 0;
		virtual void renameClass(hkDataClass& klass, const char* newName);
		virtual void removeClass(hkDataClass& klass);
		virtual void setClassVersion(hkDataClass& klass, int newVersion);
		virtual void setClassParent(hkDataClass& klass, hkDataClass& parent);
		virtual void addClassMember(hkDataClass& klass, const char* name, hkDataObject::Type type, const void* valuePtr);
		virtual void setClassMemberDefault(hkDataClass& klass, const char* name, const void* valuePtr);
		virtual void renameClassMember(hkDataClass& klass, const char* oldName, const char* newName);
		virtual void removeClassMember(hkDataClass& klass, const char* name);
		virtual void findObjectsByBaseClass(const char* baseClassName, hkArray<hkDataObjectImpl*>::Temp& objectsOut) const;
		virtual void findObjectsByExactClass(const char* className, hkArray<hkDataObjectImpl*>::Temp& objectsOut) const;
		virtual void castObject(hkDataObject& obj, const hkDataClass& newClass);
		virtual hkDataClassImpl* copyClassFromWorld(const char* name, const hkDataWorld& worldFrom);
};

// src: Havok 2013.2 Common/Serialize/Data/Dict/hkDataObjectDict.h
class hkDataWorldDict : public hkDataWorld
{
	public:
		hkDataWorldDict();
		~hkDataWorldDict();
		virtual hkDataObject getContents() const;
		virtual hkDataClassImpl* newClass(const hkDataClass::Cinfo& cinfo);
		virtual hkDataArrayImpl* newArray(hkDataObject& obj, hkDataObject::MemberHandle handle, const hkDataClass::MemberInfo& minfo) const;
		virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching = false) const;
		virtual hkEnum<hkDataWorld::DataWorldType, hkInt32> getType() const;
		virtual void findAllClasses(hkArray<hkDataClassImpl*>::Temp& classesOut) const;
		virtual hkDataClassImpl* findClass(const char* name) const;
		virtual hkDataObject findObject(const hkDataObject::Handle& handle) const;
		virtual hkDataClassImpl* copyClassFromWorld(const char* name, const hkDataWorld& worldFrom);
		virtual void renameClass(hkDataClass& klass, const char* newName);
		virtual void removeClass(hkDataClass& klass);
		virtual void setClassVersion(hkDataClass& klass, int newVersion);
		virtual void setClassParent(hkDataClass& klass, hkDataClass& parent);
		virtual void addClassMember(hkDataClass& klass, const char* name, hkDataObject::Type type, const void* valuePtr);
		virtual void setClassMemberDefault(hkDataClass& klass, const char* name, const void* valuePtr);
		virtual void renameClassMember(hkDataClass& klass, const char* oldName, const char* newName);
		virtual void removeClassMember(hkDataClass& klass, const char* name);
		virtual void findObjectsByBaseClass(const char* baseClassName, hkArray<hkDataObjectImpl*>::Temp& objectsOut) const;
		virtual void findObjectsByExactClass(const char* className, hkArray<hkDataObjectImpl*>::Temp& objectsOut) const;
		virtual void castObject(hkDataObject& obj, const hkDataClass& newClass);

		hkTypeManager& getTypeManager() { return m_typeManager; }

		class ObjectTracker;
		ObjectTracker* m_tracker;
		hkMemoryAllocator* m_allocator;
		hkTypeManager m_typeManager;
};

// src: Havok 2013.2 Common/Serialize/Version/hkVersionPatchManager.h
class hkVersionPatchManager : public hkReferencedObject
{
	public:
		enum PatchType
		{
			PATCH_INVALID,
			PATCH_MEMBER_ADDED,
			PATCH_MEMBER_REMOVED,
			PATCH_MEMBER_RENAMED,
			PATCH_MEMBER_DEFAULT_SET,
			PATCH_FUNCTION,
			PATCH_CAST,
			PATCH_DEPENDS,
			PATCH_PARENT_SET,
			PATCH_END
		};
		struct PatchInfo
		{
			struct Component
			{
				PatchType type;
				const void* patch;
			};
			const char* oldName;
			const char* newName;
			hkInt32 oldVersion;
			hkInt32 newVersion;
			const Component* component;
			hkInt32 numComponent;
		};
		struct DependsPatch
		{
			const char* name;
			hkInt32 version;
		};
		struct MemberRenamedPatch
		{
			const char* oldName;
			const char* newName;
		};
		struct MemberRemovedPatch
		{
			const char* name;
			hkLegacyType::Type type;
			const char* typeName;
			hkInt32 tuples;
		};
		struct MemberAddedPatch
		{
			const char* name;
			hkLegacyType::Type type;
			const char* typeName;
			hkInt32 tuples;
			const void* defaultPtr;
		};
		struct SetParentPatch
		{
			const char* oldParent;
			const char* newParent;
		};

		class ClassWrapper : public hkReferencedObject
		{
			public:
				virtual hkDataClassImpl* wrapClass(hkDataWorld* world, const char* typeName) = 0;
		};

		const char* getClassName( hkUint64 uid ) const;
		__forceinline const PatchInfo* getPatch( hkInt32 patchIndex ) const { return m_patchInfos[patchIndex]; }

		class UidFromClassVersion
		{
			public:
				hkUint64 get( const char* name, int ver ) const;
		};

		UidFromClassVersion* m_uidFromClassVersion;
		mutable hkArray<const PatchInfo*> m_patchInfos;
		mutable hkPointerMap<hkUint64, hkInt32> m_patchIndexFromUid;

	private:
		hkResult preparePatches(hkDataWorld& worldToUpdate, ClassWrapper* wrapper, hkArray<const PatchInfo*>& patchInfosOut) const;
};

// src: Havok 2013.2 Common/Serialize/Version/hkVersionPatchManager.cpp
namespace
{
	struct ClassVersion
	{
		const char* name;
		int version;
	};
}

template <typename Elem>
class HeapArray
{
	public:
		const Elem& top() const
		{
			return m_elems[0];
		}
		int getSize() const
		{
			return m_elems.getSize();
		}
		void popTop()
		{
			m_elems.removeAtAndCopy(0);
		}
		hkArray<Elem> m_elems;
};

struct UidItem
{
	hkUint64 uid;
	int patchIndex;
};

hkBool32 isValidPatch(const hkVersionPatchManager::PatchInfo* patch);
void setAllDependeciesToDo(HeapArray<UidItem>& todo, const char* classname, int version,
	const hkDataWorld& worldToUpdate, const hkVersionPatchManager& man, const hkPointerMap<hkUint64, hkInt32>& idxNewSrcFromUid,
	const hkPointerMap<hkUint64, hkInt32>& patchesDone);

int FUN_1417f5fb0(const hkVersionPatchManager* self, hkUint64 uid); // src: PC_PDB_2019 0x1417f5fb0 hkVersionPatchManager::getClassVersion
int FUN_1416ddfb0(int id, const char* description, const char* file, int line); // src: PC_PDB_2019 0x1416ddfb0 hkError::messageWarning

hkResult hkVersionPatchManager::preparePatches(hkDataWorld& worldToUpdate, ClassWrapper* wrapper, hkArray<const hkVersionPatchManager::PatchInfo*>& patchInfosOut) const
{
	hkArray<hkDataClassImpl*>::Temp originalClasses;
	worldToUpdate.findAllClasses(originalClasses);

	hkArray<ClassVersion> classes;
	classes.reserveExactly(originalClasses.getSize());
	for( int i = 0; i < originalClasses.getSize(); ++i )
	{
		const hkDataClassImpl* c = originalClasses[i];
		if( c->getVersion() >= 0 )
		{
			ClassVersion info = {c->getName(), c->getVersion()};
			classes.pushBackUnchecked(info);
		}
	}

	hkDataWorldDict localWorld;
	hkPointerMap<hkUint64, hkInt32> idxNewSrcFromUid;
	for( int i = 0; i < m_patchInfos.getSize(); ++i )
	{
		const PatchInfo* p = m_patchInfos[i];
		if( !isValidPatch(p) )
		{
			return HK_FAILURE;
		}
		if( p->oldVersion == -1 )
		{
			hkUint64 uid = m_uidFromClassVersion->get(p->newName, p->newVersion);
			if( idxNewSrcFromUid.hasKey(uid) == false )
			{
				idxNewSrcFromUid.insert( uid, i );
			}
			else
			{
				return HK_FAILURE;
			}
		}
	}

	hkPointerMap<hkUint64, hkInt32> patchesDone;
	patchInfosOut.clear();
	{
		HeapArray<UidItem> todo;
		for( int versionIndex = 0; versionIndex < classes.getSize(); ++versionIndex )
		{
			const ClassVersion& ver = classes[versionIndex];
			setAllDependeciesToDo(todo, ver.name, ver.version, worldToUpdate, *this, idxNewSrcFromUid, patchesDone);
		}

		while( todo.getSize() )
		{
			const UidItem top = todo.top();
			todo.popTop();
			if( top.patchIndex != -1 && m_patchInfos[top.patchIndex]->oldVersion == -1 )
			{
				patchesDone.insert(top.uid, 1);
			}
			else
			{
				patchesDone.insert(top.uid, 2);
			}
			if( top.patchIndex >= 0 )
			{
				patchInfosOut.pushBack( getPatch(top.patchIndex) );
				const hkVersionPatchManager::PatchInfo* pinfo = getPatch(top.patchIndex);
				const char* newName = pinfo->newName ? pinfo->newName : pinfo->oldName;
				setAllDependeciesToDo(todo, newName, pinfo->newVersion, worldToUpdate, *this, idxNewSrcFromUid, patchesDone);
			}
			else
			{
				const char* name = getClassName(top.uid);
				int version = FUN_1417f5fb0(this, top.uid);
				if( version == -1 )
				{
				}
				else
				{
					hkDataClass klass = wrapper->wrapClass(&localWorld, name);

					if (klass.getImplementation() == 0)
					{
						{
							char assertBuf[512];
							hkErrStream ostr(assertBuf, sizeof(assertBuf));
							ostr << "Class " << name << " is not registered. If this is a Havok class, make sure the class's product reflection is enabled near where hkProductFeatures.cxx is included. Otherwise, check your own class registration.";
							FUN_1416ddfb0(0x3f79ddb0, assertBuf, "Version\\hkVersionPatchManager.cpp", 0x346);
						}
						return HK_FAILURE;
					}
					if( klass.getVersion() != version )
					{
						{
							char assertBuf[512];
							hkErrStream ostr(assertBuf, sizeof(assertBuf));
							ostr << "Source contains " << name << " version " << version
								<< ", but  " << klass.getVersion() << " is the current version.\n"
								<< "Make sure required patches are registered to update this class.";
							FUN_1416ddfb0(0x3f79ddb1, assertBuf, "Version\\hkVersionPatchManager.cpp", 0x34d);
						}
						return HK_FAILURE;
					}
				}
			}
		}
	}

	for( int patchIndex = patchInfosOut.getSize()-1; patchIndex >= 0; --patchIndex )
	{
		const hkVersionPatchManager::PatchInfo* pinfo = patchInfosOut[patchIndex];
		const char* oldClassName = pinfo->oldName;
		const char* newClassName = pinfo->newName ? pinfo->newName : pinfo->oldName;
		hkDataClassImpl* klassImpl = localWorld.findClass( newClassName );
		hkDataClass klass( klassImpl );
		if( klass.isNull() )
		{
			hkDataClass::Cinfo cinfo;
			cinfo.name = newClassName;
			cinfo.version = pinfo->oldVersion;
			cinfo.parent = 0;
			klass = localWorld.newClass(cinfo);
		}

		for( int componentIndex = pinfo->numComponent - 1; componentIndex >= 0 ; --componentIndex )
		{
			const hkVersionPatchManager::PatchInfo::Component& pc = pinfo->component[componentIndex];
			switch( pc.type )
			{
				case hkVersionPatchManager::PATCH_MEMBER_RENAMED:
				{
					const hkVersionPatchManager::MemberRenamedPatch* mem = reinterpret_cast<const hkVersionPatchManager::MemberRenamedPatch*>(pc.patch);
					localWorld.renameClassMember(klass, mem->newName, mem->oldName);
					break;
				}
				case hkVersionPatchManager::PATCH_MEMBER_REMOVED:
				{
					const hkVersionPatchManager::MemberRemovedPatch* mem = reinterpret_cast<const hkVersionPatchManager::MemberRemovedPatch*>(pc.patch);
					hkDataObject::Type type = localWorld.getTypeManager().getType(mem->type, mem->typeName, mem->tuples);

					localWorld.addClassMember(klass, mem->name, type, 0);
					break;
				}
				case hkVersionPatchManager::PATCH_MEMBER_ADDED:
				{
					const hkVersionPatchManager::MemberAddedPatch* mem = reinterpret_cast<const hkVersionPatchManager::MemberAddedPatch*>(pc.patch);
					localWorld.removeClassMember(klass, mem->name);
					break;
				}
				case hkVersionPatchManager::PATCH_FUNCTION:
				{
					break;
				}
				case hkVersionPatchManager::PATCH_MEMBER_DEFAULT_SET:
				{
					break;
				}
				case hkVersionPatchManager::PATCH_DEPENDS:
				{
					const hkVersionPatchManager::DependsPatch* dp = reinterpret_cast<const hkVersionPatchManager::DependsPatch*>(pc.patch);
					hkDataClass k( localWorld.findClass( dp->name ) );
					break;
				}
				case hkVersionPatchManager::PATCH_CAST:
				{
					break;
				}
				case hkVersionPatchManager::PATCH_PARENT_SET:
				{
					const hkVersionPatchManager::SetParentPatch* spp = reinterpret_cast<const hkVersionPatchManager::SetParentPatch*>(pc.patch);
					if( spp->oldParent )
					{
						hkDataClass oldP( localWorld.findClass( spp->oldParent ) );
						localWorld.setClassParent(klass, oldP);
					}
					else
					{
						hkDataClass oldP( 0 );
						localWorld.setClassParent(klass, oldP);
					}
					break;
				}
				default:
				{
					break;
				}
			}
		}
		if( pinfo->oldVersion == -1 )
		{
			localWorld.removeClass(klass);
		}
		else
		{
			if( (newClassName != oldClassName) && hkString::strCmp(newClassName,oldClassName) )
			{
				localWorld.renameClass(klass, oldClassName);
			}
			localWorld.setClassVersion(klass, pinfo->oldVersion);
		}
	}

	{
		hkArray<hkDataClassImpl*>::Temp calculatedClasses;
		localWorld.findAllClasses(calculatedClasses);

		hkStringMap<hkDataClassImpl*> calcClassFromName;
		hkStringMap<int> doneClasses;
		for( int i = 0; i < calculatedClasses.getSize(); ++i )
		{
			calcClassFromName.insert(calculatedClasses[i]->getName(), calculatedClasses[i]);
		}
		for( int i = 0; i < originalClasses.getSize(); ++i )
		{
			hkDataClassImpl* origClass = originalClasses[i];
			hkDataClassImpl* calcClass = calcClassFromName.getWithDefault(origClass->getName(), 0);
			if( !calcClass )
			{
				if( origClass->getVersion() >= 0 )
				{
				}
				continue;
			}
			calcClassFromName.remove(origClass->getName());
		}
		for( hkStringMap<hkDataClassImpl*>::Iterator it = calcClassFromName.getIterator(); calcClassFromName.isValid(it); it = calcClassFromName.getNext(it) )
		{
			worldToUpdate.copyClassFromWorld(calcClassFromName.getValue(it)->getName(), localWorld);
		}
	}
	return HK_SUCCESS;
}
}   // namespace f4m_1417f64d0
