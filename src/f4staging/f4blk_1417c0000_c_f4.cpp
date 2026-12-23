// src/f4staging/f4blk_1417c0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417cc040
namespace f4m_1417cc040 {
// src: PC_PDB_2019 0x1417cc040
// Written after the Havok 2013.2.0 SDK source (Common/Serialize/Data/Dict/hkDataObjectDict.cpp) and the
// Havok 2014.1.0 SDK headers for the container, memory and ref-counted layouts.

class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataClassDict;
class hkDataWorld;

struct hkStringMapOperations
{
};

// hkCachedHashMap.h (the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
	typedef class Dummy* Iterator;

	~hkCachedHashMap();

	Iterator getIterator() const;
	hkBool isValid(Iterator i) const;
	hkUlong getValue(Iterator i) const;
	Iterator getNext(Iterator i) const;

	int getSize() const { return m_numElems; }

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
	MapOps m_ops;
};

// hkStringMap.h
template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
public:
	typedef typename hkCachedHashMap<hkStringMapOperations, MapAlloc>::Iterator Iterator;

	Iterator getIterator() const { return m_map.getIterator(); }
	hkBool isValid(Iterator i) const { return m_map.isValid(i); }
	StoredData getValue(Iterator i) const { return (StoredData)m_map.getValue(i); }
	Iterator getNext(Iterator i) const { return m_map.getNext(i); }
	int getSize() const { return m_map.getSize(); }

private:
	hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkSerializeMultiMap.h
template <typename KeyType, typename ItemType, typename IndexMapType = hkPointerMap<KeyType, int> >
class hkSerializeMultiMap
{
public:
	struct Value
	{
		ItemType value;
		int next;
	};

	void clear();
	int getFirstIndex(KeyType k) const;
	const ItemType& getValue(int i) const { return m_valueChain[i].value; }
	int getNextIndex(int i) const { return m_valueChain[i].next; }
	void removeKey(KeyType k);

	hkArray<Value> m_valueChain;
	IndexMapType m_indexMap;
	int m_freeChainStart;
};

// hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
	hkLocalArray(int capacity)
		: m_initialCapacity(capacity)
	{
		this->m_data = (capacity ? hkAllocateStack<T>(capacity) : (T*)0);
		this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}

	bool wasReallocated() const { return m_localMemory != this->m_data; }

	~hkLocalArray()
	{
		if (!wasReallocated())
		{
			hkArray<T>::clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}

	T* m_localMemory;
	int m_initialCapacity;
};

// hkDataObjectImpl.h
class hkDataRefCounted
{
public:
	virtual ~hkDataRefCounted();

	void removeReference() const
	{
		if (--m_count == 0)
		{
			delete this;
		}
	}

	int getExternalReferenceCount() const { return m_memSizeAndExternalCount & 0xFFFF; }

	mutable hkUint32 m_memSizeAndExternalCount;
	mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
	virtual const hkDataWorld* getWorld() const = 0;
	virtual const char* getName() const = 0;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
	virtual hkUint64 getHandle() const = 0;
	virtual const hkDataClassImpl* getClass() const = 0;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
	void selfDestruct();
};

class hkDataClassDict : public hkDataClassImpl
{
};

namespace
{
	class InternedStringRefCounted : public hkReferencedObject
	{
	public:
		const char* m_cachedString;
	};
}

class hkDataWorldDict
{
public:
	class ObjectTracker
	{
	public:
		~ObjectTracker();

	private:
		typedef hkPointerMap<hkDataArrayImpl*, int, hkContainerHeapAllocator> ArrayMap;
		typedef hkPointerMap<hkDataClassDict*, ArrayMap*, hkContainerHeapAllocator> ClassToArraysMap;

		hkMemoryAllocator* m_allocator;
		hkStringMap<hkDataClassDict*> m_classes;
		hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_derivedFromParent;
		hkDataObjectDict* m_topLevelObject;
		hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_objectsFromClass;
		hkStringMap<char*> m_interns;
		hkStringMap<InternedStringRefCounted*> m_internedClassNames;
		ClassToArraysMap m_arraysFromClass;
	};
};

// hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*>::getFirstIndex (the shared map has no name at this address).
int FUN_1417d4150(const hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> >* map, hkDataClassDict* k);

// hkError::messageWarning (the shared map has no name at this address).
int FUN_1416ddfb0(int id, const char* text, const char* file, int line);

// hkString::strFree (the shared map has no name at this address).
void FUN_141654f80(char* s);

hkDataWorldDict::ObjectTracker::~ObjectTracker()
{
	hkLocalArray<hkDataObjectDict*> objs(m_objectsFromClass.m_valueChain.getSize());
	hkLocalArray<hkDataClassDict*> classes(m_classes.getSize());
	m_derivedFromParent.clear();
	m_topLevelObject = 0;

	for (hkStringMap<hkDataClassDict*>::Iterator it = m_classes.getIterator(); m_classes.isValid(it); it = m_classes.getNext(it))
	{
		hkDataClassDict* c = m_classes.getValue(it);
		classes.pushBackUnchecked(c);
		int i = FUN_1417d4150(&m_objectsFromClass, c);
		if (i != -1)
		{
			for (; i != -1; i = m_objectsFromClass.getNextIndex(i))
			{
				hkDataObjectDict* obj = m_objectsFromClass.getValue(i);
				objs.pushBack(obj);
			}
			m_objectsFromClass.removeKey(c);
		}
	}
	for (int i = 0; i < objs.getSize(); ++i)
	{
		hkDataObjectDict* obj = objs[i];

		if (obj->getExternalReferenceCount() > 0)
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "The object of class " << obj->getClass()->getName() << " is about to be removed and all references to it will be invalid.\nHowever, the object is referenced (" << obj->getExternalReferenceCount() << ") from outside the world and it will lead to unexpected behavior or crash.";
			FUN_1416ddfb0(0x760d3795, assertBuf, "Data\\Dict\\hkDataObjectDict.cpp", 0xafd);
		}

		obj->selfDestruct();
	}
	for (int i = 0; i < objs.getSize(); ++i)
	{
		objs[i]->removeReference();
	}

	for (int i = 0; i < classes.getSize(); ++i)
	{
		classes[i]->removeReference();
	}

	for (hkStringMap<InternedStringRefCounted*>::Iterator it = m_internedClassNames.getIterator(); m_internedClassNames.isValid(it); it = m_internedClassNames.getNext(it))
	{
		m_internedClassNames.getValue(it)->removeReference();
	}

	for (hkStringMap<char*>::Iterator it = m_interns.getIterator(); m_interns.isValid(it); it = m_interns.getNext(it))
	{
		FUN_141654f80(m_interns.getValue(it));
	}

	{
		ClassToArraysMap::Iterator iter = m_arraysFromClass.getIterator();
		for (; m_arraysFromClass.isValid(iter); iter = m_arraysFromClass.getNext(iter))
		{
			ArrayMap* map = m_arraysFromClass.getValue(iter);
			delete map;
		}
	}
}
}   // namespace f4m_1417cc040
