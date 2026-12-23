// src/f4staging/f4blk_1417e0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417ef4c0
namespace f4m_1417ef4c0 {
struct hkStringMapOperations;

// src: PC_PDB_2019 (hkCachedHashMap<OPS, Allocator>: string-keyed map with cached hashes)
template <typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
	typedef class Dummy* Iterator;

	Iterator getIterator() const;
	Iterator getNext(Iterator it) const;
	hkUlong getValue(Iterator it) const;
	hkBool isValid(Iterator it) const;
};

// src: Havok (hkStringMap<V>: typed wrapper over the cached hash map)
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
	typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

	Iterator getIterator() const { return m_map.getIterator(); }
	Iterator getNext(Iterator i) const { return m_map.getNext(i); }
	V getValue(Iterator i) const { return (V)m_map.getValue(i); }
	hkBool isValid(Iterator i) const { return m_map.isValid(i); }

	hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: Havok (hkDataRefCounted: external handle count and total count)
class hkDataRefCounted
{
public:
	virtual ~hkDataRefCounted();

	void addExternalReference()
	{
		++m_externalCount;
		++m_count;
	}

	void removeExternalReference()
	{
		--m_externalCount;
		if (--m_count == 0)
		{
			delete this;
		}
	}

	hkUint16 m_externalCount;  // 08
	int m_count;              // 0C
};

// src: Havok (hkDataObjectImpl; slot 22 assigns an object to a member)
class hkDataObjectImpl : public hkDataRefCounted
{
public:
		virtual void VirtualSlot01();
		virtual void VirtualSlot02();
		virtual void VirtualSlot03();
		virtual void VirtualSlot04();
		virtual void VirtualSlot05();
		virtual void VirtualSlot06();
		virtual void VirtualSlot07();
		virtual void VirtualSlot08();
		virtual void VirtualSlot09();
		virtual void VirtualSlot10();
		virtual void VirtualSlot11();
		virtual void VirtualSlot12();
		virtual void VirtualSlot13();
		virtual void VirtualSlot14();
		virtual void VirtualSlot15();
		virtual void VirtualSlot16();
		virtual void VirtualSlot17();
		virtual void VirtualSlot18();
		virtual void VirtualSlot19();
		virtual void VirtualSlot20();
		virtual void VirtualSlot21();
		virtual void assign(int aMember, hkDataObjectImpl* apValue);
};

// src: Havok (hkDataArrayImpl; slot 23 sets an object element)
class hkDataArrayImpl : public hkDataRefCounted
{
public:
		virtual void VirtualSlot01();
		virtual void VirtualSlot02();
		virtual void VirtualSlot03();
		virtual void VirtualSlot04();
		virtual void VirtualSlot05();
		virtual void VirtualSlot06();
		virtual void VirtualSlot07();
		virtual void VirtualSlot08();
		virtual void VirtualSlot09();
		virtual void VirtualSlot10();
		virtual void VirtualSlot11();
		virtual void VirtualSlot12();
		virtual void VirtualSlot13();
		virtual void VirtualSlot14();
		virtual void VirtualSlot15();
		virtual void VirtualSlot16();
		virtual void VirtualSlot17();
		virtual void VirtualSlot18();
		virtual void VirtualSlot19();
		virtual void VirtualSlot20();
		virtual void VirtualSlot21();
		virtual void VirtualSlot22();
		virtual void setObject(hkUlong aIndex, hkDataObjectImpl* apValue);
};

// src: Havok (hkDataObject: handle holding an external reference)
class hkDataObject
{
public:
	explicit hkDataObject(hkDataObjectImpl* apImpl) : m_impl(apImpl)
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

	hkDataObjectImpl* getImpl() const { return m_impl; }

	hkDataObjectImpl* m_impl;
};

namespace
{
	// src: Havok (hkXmlTagfileReader.cpp Reader: objects referenced by id before they were read)
	class Reader
	{
	public:
		struct MemberRef
		{
			hkDataObjectImpl* m_owner;  // 00
			int m_member;               // 08
		};

		struct ArrayRef
		{
			hkDataArrayImpl* m_array;  // 00
			hkUlong m_index;           // 08
		};

		struct Pending
		{
			hkDataObjectImpl* m_object;      // 00
			hkArray<MemberRef> m_memberRefs; // 08
			hkArray<ArrayRef> m_arrayRefs;   // 18
		};

		hkResult _fixUpReferences();

		char m_reader[0x110];
		hkStringMap<Pending*> m_pendingFromId;  // 110
	};

	// src: PC_PDB_2019 0x1417ef4c0
	hkResult Reader::_fixUpReferences()
	{
		for (hkStringMap<Pending*>::Iterator it = m_pendingFromId.getIterator();
			m_pendingFromId.isValid(it); it = m_pendingFromId.getNext(it))
		{
			Pending* pending = m_pendingFromId.getValue(it);
			if (!pending->m_object)
			{
				return HK_FAILURE;
			}
			for (int i = 0; i < pending->m_memberRefs.getSize(); ++i)
			{
				hkDataObject obj(pending->m_object);
				const MemberRef& ref = pending->m_memberRefs[i];
				ref.m_owner->assign(ref.m_member, obj.getImpl());
			}
			for (int i = 0; i < pending->m_arrayRefs.getSize(); ++i)
			{
				const ArrayRef& ref = pending->m_arrayRefs[i];
				ref.m_array->setObject(ref.m_index, pending->m_object);
			}
		}
		return HK_SUCCESS;
	}
}
}   // namespace f4m_1417ef4c0
