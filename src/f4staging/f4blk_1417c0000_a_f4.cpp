// src/f4staging/f4blk_1417c0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417ca5d0
namespace f4m_1417ca5d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

extern uint32_t DAT_145b02960;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
};

struct hkMemoryRouter {
    uint8_t pad[0x58];
    hkMemoryAllocator* m_heap;

    static hkMemoryRouter& getInstance() {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    }

    hkMemoryAllocator* heap() {
        return m_heap;
    }
};

class hkBaseObject {
public:
    virtual void vfn0();
};

class hkReferencedObject : public hkBaseObject {
public:
    uint32_t m_memSizeAndRefCount;

    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001u) {}
};

class hkDataWorld : public hkReferencedObject {
public:
    hkDataWorld() {}
};

class hkTypeManager {
public:
    hkTypeManager();
    uint8_t m_pad[0x100];
};

class hkDataWorldDict : public hkDataWorld {
public:
    class ObjectTracker {
    public:
        ObjectTracker(hkMemoryAllocator* allocator);
        uint8_t m_pad[0xb8];

        static void* operator new(size_t size) {
            return hkMemoryRouter::getInstance().heap()->blockAlloc(static_cast<int>(size));
        }
        static void operator delete(void*) {}
    };

    hkDataWorldDict();

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
    hkTypeManager m_typeManager;
};

// src: PC_PDB_2019 0x1417ca5d0
hkDataWorldDict::hkDataWorldDict() {
    m_allocator = hkMemoryRouter::getInstance().heap();
    m_tracker = new ObjectTracker(m_allocator);
}
}   // namespace f4m_1417ca5d0

// @f4 0x1417ca950
namespace f4m_1417ca950 {

class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataObject_Value;
struct hkStridedBasicArray;

// Havok 2014.1 hkTypeManager.h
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
			__forceinline Type* getParent() const { return m_parent; }
			__forceinline SubType getSubType() const { return m_subType; }

			protected:
			SubType m_subType;
			Type* m_parent;
		};
};

// Havok 2014.1 hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef int hkDataObject_Iterator;
typedef hkTypeManager::Type* hkDataObject_Type;

struct hkDataClass_MemberInfo
{
	const char* m_name;
	const hkDataClassImpl* m_owner;
	hkTypeManager::Type* m_type;
	const void* m_valuePtr;
};

struct hkDataObject_Handle
{
	void* p0;
	void* p1;
};

// Havok 2014.1 hkDataObjectImpl.h
class hkDataRefCounted
{
	public:
		virtual ~hkDataRefCounted() {}

		void addReference() const
		{
			++m_count;
		}

		void removeReference() const
		{
			if (--m_count == 0)
			{
				delete this;
			}
		}

		void addExternalReference() const
		{
			m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) + 1) & 0xFFFF);
			addReference();
		}

		void removeExternalReference() const
		{
			m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) - 1) & 0xFFFF);
			removeReference();
		}

		mutable hkUint32 m_memSizeAndExternalCount;
		mutable hkInt32 m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
	public:
		typedef hkDataObject_Iterator Iterator;
		typedef hkDataObject_MemberHandle MemberHandle;
		typedef hkDataObject_Handle Handle;
		typedef hkDataObject_Value Value;

		virtual Handle getHandle() const = 0;
		virtual const hkDataClassImpl* getClass() const = 0;
		virtual Value accessByName(const char* name) = 0;
		virtual hkBool32 hasMember(const char* name) const = 0;
		virtual Iterator getMemberIterator() const = 0;
		virtual hkBool32 isValid(Iterator it) const = 0;
		virtual Iterator getNextMember(Iterator it) const = 0;
		virtual const char* getMemberName(Iterator it) const = 0;
		virtual const Value getMemberValue(Iterator it) const = 0;
		virtual hkDataArrayImpl* asArray(MemberHandle handle) = 0;
		virtual const char* asString(MemberHandle handle) = 0;
		virtual hkInt64 asInt(MemberHandle handle) = 0;
		virtual hkDataObjectImpl* asObject(MemberHandle handle) = 0;
		virtual const hkReal* asVec(MemberHandle handle, int nreal) = 0;
		virtual hkReal asReal(MemberHandle handle) = 0;
		virtual void assign(MemberHandle handle, const Value& valueIn) = 0;
		virtual void assign(MemberHandle handle, hkDataObjectImpl* value) = 0;
		virtual void assign(MemberHandle handle, hkDataArrayImpl* value) = 0;
		virtual void assign(MemberHandle handle, const char* value) = 0;
		virtual void assign(MemberHandle handle, hkReal r) = 0;
		virtual void assign(MemberHandle handle, hkHalf r) = 0;
		virtual void assign(MemberHandle handle, const hkReal* r, int nreal) = 0;
		virtual void assign(MemberHandle handle, int valueIn) = 0;
		virtual void assign(MemberHandle handle, hkInt64 valueIn) = 0;
};

class hkDataArrayImpl : public hkDataRefCounted
{
};

// Havok 2014.1 hkDataObject.h
class hkDataObject
{
	public:
		typedef hkDataObject_MemberHandle MemberHandle;

		hkDataObjectImpl* getImplementation() { return m_impl; }

	protected:
		hkDataObjectImpl* m_impl;
};

class hkDataArray
{
	public:
		explicit __forceinline hkDataArray(hkDataArrayImpl* i) : m_impl(i)
		{
			if (m_impl)
			{
				m_impl->addExternalReference();
			}
		}

		__forceinline ~hkDataArray()
		{
			if (m_impl)
			{
				m_impl->removeExternalReference();
			}
		}

		hkDataArrayImpl* getImplementation() { return m_impl; }

	protected:
		hkDataArrayImpl* m_impl;
};

class hkDataWorld : public hkReferencedObject
{
};

// Havok 2014.1 hkDataObjectDict.h
class hkDataWorldDict : public hkDataWorld
{
	public:
		virtual hkDataArrayImpl* newArray(hkDataObject& obj, hkDataObject::MemberHandle handle, const hkDataClass_MemberInfo& minfo) const;
};

// hkTypeManager::Type::getTupleSize (name missing from the shared map)
int FUN_141935b60(const hkTypeManager::Type* type);
// static creator of the dict array impl in hkDataObjectDict.cpp (name missing from the shared map)
hkDataArrayImpl* FUN_1417cbb50(const hkDataWorldDict* world, const hkTypeManager::Type* type, int tupleCount);

// src: PC_PDB_2019 0x1417ca950
hkDataArrayImpl* hkDataWorldDict::newArray(hkDataObject& obj, hkDataObject::MemberHandle handle, const hkDataClass_MemberInfo& minfo) const
{
	hkTypeManager::Type* type = minfo.m_type;
	hkDataArrayImpl* a;
	if (type->getSubType() == hkTypeManager::SUB_TYPE_TUPLE)
	{
		int tupleSize = FUN_141935b60(type);
		a = FUN_1417cbb50(this, type->getParent(), tupleSize);
	}
	else
	{
		a = FUN_1417cbb50(this, type->getParent(), 0);
	}
	hkDataObjectImpl* impl = obj.getImplementation();
	hkDataArray arr(a);
	impl->assign(handle, arr.getImplementation());
	return a;
}
}   // namespace f4m_1417ca950
