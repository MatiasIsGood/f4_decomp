// src/f4staging/f4blk_141930000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141938370
namespace f4m_141938370 {
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataObject_Value;

// Havok 2014.1 hkTypeManager.h, only what this function uses.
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
			__forceinline hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }

			protected:
			SubType m_subType;
			Type* m_parent;
		};
};

// hkTypeManager::Type::getTupleSize (name missing from the shared map)
int FUN_141935b60(const hkTypeManager::Type* type);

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
		virtual hkDataArrayImpl* asArray( MemberHandle handle ) = 0;
		virtual const char* asString( MemberHandle handle ) = 0;
		virtual hkInt64 asInt( MemberHandle handle ) = 0;
		virtual hkDataObjectImpl* asObject( MemberHandle handle ) = 0;
		virtual const hkReal* asVec( MemberHandle handle, int nreal ) = 0;
		virtual hkReal asReal( MemberHandle handle ) = 0;
		virtual void assign( MemberHandle handle, const Value& valueIn ) = 0;
		virtual void assign( MemberHandle handle, hkDataObjectImpl* value ) = 0;
		virtual void assign( MemberHandle handle, hkDataArrayImpl* value ) = 0;
		virtual void assign( MemberHandle handle, const char* value ) = 0;
		virtual void assign( MemberHandle handle, hkReal r ) = 0;
		virtual void assign( MemberHandle handle, hkHalf r ) = 0;
		virtual void assign( MemberHandle handle, const hkReal* r, int nreal ) = 0;
		virtual void assign( MemberHandle handle, int valueIn ) = 0;
		virtual void assign( MemberHandle handle, hkInt64 valueIn ) = 0;
		virtual void getMemberInfo(MemberHandle handle, hkDataClass_MemberInfo& infoOut) = 0;
		virtual hkBool32 isSet(MemberHandle handle) = 0;
		virtual hkBool32 createdDuringPatching() const = 0;
		virtual void destroy() = 0;
		virtual void destroyMember( const char* name ) = 0;
		virtual void getAllMemberHandles(hkArrayBase<MemberHandle>& handles) const = 0;

		static void __cdecl assignValueImpl( hkDataObjectImpl* dstObj, MemberHandle handle, const Value& valueIn );
};

// Havok 2014.1 hkDataObject.h, hkDataObject.inl, only what this function uses.
class hkDataObject
{
	public:
		__forceinline hkDataObject(hkDataObjectImpl* i)
			: m_impl(i)
		{
			if( m_impl )
			{
				m_impl->addExternalReference();
			}
		}

		__forceinline ~hkDataObject()
		{
			if( m_impl )
			{
				m_impl->removeExternalReference();
			}
		}

		hkDataObjectImpl* getImplementation() { return m_impl; }

	protected:
		hkDataObjectImpl* m_impl;
};

class hkDataObject_Value
{
	public:
		typedef hkDataObject_MemberHandle MemberHandle;
		typedef hkDataObject_Type Type;

		Type getType() const;

		__forceinline hkInt64 asInt64() const
		{
			return m_impl->asInt(m_handle);
		}

		__forceinline int asInt() const
		{
			return (int)asInt64();
		}

		__forceinline const hkReal* asVec(int n) const
		{
			return m_impl->asVec(m_handle, n);
		}

		__forceinline const char* asString() const
		{
			return m_impl->asString(m_handle);
		}

		__forceinline hkDataObject asObject() const
		{
			return hkDataObject( m_impl->asObject(m_handle) );
		}

		__forceinline hkReal asReal() const
		{
			return m_impl->asReal(m_handle);
		}

		hkDataObjectImpl* m_impl;
		MemberHandle m_handle;
};

// src: PC_PDB_2019 0x141938370
void hkDataObjectImpl::assignValueImpl( hkDataObjectImpl* dstObj, MemberHandle handle, const Value& valueIn )
{
	hkDataObject_Type type = valueIn.getType();
	switch( type->getSubType() )
	{
		case hkTypeManager::SUB_TYPE_CLASS:
		case hkTypeManager::SUB_TYPE_POINTER:
		{
			dstObj->assign( handle, valueIn.asObject().getImplementation() );
			break;
		}
		case hkTypeManager::SUB_TYPE_BYTE:
		case hkTypeManager::SUB_TYPE_INT:
		{
			dstObj->assign( handle, valueIn.asInt() );
			break;
		}
		case hkTypeManager::SUB_TYPE_REAL:
		{
			dstObj->assign( handle, valueIn.asReal() );
			break;
		}
		case hkTypeManager::SUB_TYPE_TUPLE:
		{
			if( type->getParent()->isReal() )
			{
				const int numReals = FUN_141935b60(type);
				dstObj->assign( handle, valueIn.asVec(numReals), numReals );
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_CSTRING:
		{
			dstObj->assign( handle, valueIn.asString() );
			break;
		}
		case hkTypeManager::SUB_TYPE_ARRAY:
		default:
		{
			break;
		}
	}
}
}   // namespace f4m_141938370

// @f4 0x1419387c0
namespace f4m_1419387c0 {
// Havok data world: adds a class member whose type is given as a type expression.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4c8;

// src: Havok (class name)
struct hkContainerTempAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};

// src: Havok (class name)
template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,          // src: Havok
        DONT_DEALLOCATE_FLAG = 0x80000000    // src: Havok
    };

    ~hkArray() { clearAndDeallocate(); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void releaseMemory()
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
    }

    void clearAndDeallocate()
    {
        m_size = 0;
        releaseMemory();
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <class T, unsigned N, class Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    hkInplaceArray()
    {
        this->m_data = m_storage;
        this->m_size = 0;
        this->m_capacityAndFlags = N | hkArray<T, Allocator>::DONT_DEALLOCATE_FLAG;
    }

    T m_storage[N];
};

// src: Havok (class name)
class hkStringBuf {
public:
    hkStringBuf()
    {
        m_string.m_size = 1;
        m_string.m_data[0] = 0;
    }

    const char* cString() const { return m_string.m_data; }

    // src: PC_PDB_2019 0x14175c850
    void append(const char* s, int len = -1);

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;  // src: Havok
};

// src: Havok (class name)
class hkTypeManager {
public:
    // src: Havok (class name)
    struct Type;

    // src: PC_PDB_2019 0x141936b50
    Type* parseTypeExpression(const char* expr);
};

// src: Havok (class name)
class hkDataClass;

extern const char DAT_142dbf4ac[];  // "{"
extern const char DAT_142d26914[];  // "}"

// src: Havok (class name)
class hkDataWorld {
public:
    virtual ~hkDataWorld();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual hkTypeManager& getTypeManager();  // src: Havok
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    // src: PC_PDB_2019 0x141938720
    virtual void addClassMember(hkDataClass& klass, const char* name, hkTypeManager::Type* type, const void* valuePtr);

    // src: PC_PDB_2019 0x1419387c0
    void addClassMemberTypeExpression(hkDataClass& klass, const char* name, const char* expr, const char* className, const void* valuePtr);
};

// src: PC_PDB_2019 0x1419387c0
void hkDataWorld::addClassMemberTypeExpression(hkDataClass& klass, const char* name, const char* expr, const char* className, const void* valuePtr)
{
    hkTypeManager& typeManager = getTypeManager();
    hkTypeManager::Type* type;
    if (className) {
        hkStringBuf buf;
        buf.append(expr);
        buf.append(DAT_142dbf4ac);
        buf.append(className);
        buf.append(DAT_142d26914);
        type = typeManager.parseTypeExpression(buf.cString());
    } else {
        type = typeManager.parseTypeExpression(expr);
    }
    if (type) {
        addClassMember(klass, name, type, valuePtr);
    }
}
}   // namespace f4m_1419387c0
