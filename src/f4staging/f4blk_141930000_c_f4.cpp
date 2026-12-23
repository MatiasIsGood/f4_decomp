// src/f4staging/f4blk_141930000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14193ce00
namespace f4m_14193ce00 {
class hkDataWorld;
class hkDataClassImpl;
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

// hkTypeManager::Type::getTupleSize (not in the shared map)
extern "C" int FUN_141935b60(const hkTypeManager::Type* type);

// Havok 2014.1 hkDataObjectDeclarations.h
typedef hkTypeManager::Type* hkDataObject_Type;

struct hkDataClass_MemberInfo
{
	hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
	const char* m_name;
	const hkDataClassImpl* m_owner;
	hkTypeManager::Type* m_type;
	const void *m_valuePtr;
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
};

class hkDataArrayImpl : public hkDataRefCounted
{
	public:
		typedef hkDataObject_Type Type;

		virtual Type getType() const = 0;
		virtual void clear() = 0;
		virtual void reserve( int n ) = 0;
		virtual void setSize(int size) = 0;
		virtual int getSize() const = 0;
		virtual const hkDataClassImpl* getClass() const = 0;
		virtual hkDataWorld* getWorld() const = 0;
		virtual hkResult asStridedBasicArray(hkStridedBasicArray& arrOut) = 0;
		virtual int getUnderlyingIntegerSize() const { return 0; }
		virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const { return 0; }
		virtual const hkReal* asVec(int index) const { return 0; }
		virtual void setVec(int index, const hkReal* val) {}
		virtual const char* asString(int index) const { return 0; }
		virtual void setString(int index, const char* val) {}
		virtual hkReal asReal(int index) const { return 0; }
		virtual void setReal(int index, hkReal val) {}
		virtual int asInt(int index) const { return 0; }
		virtual void setInt(int index, int val) {}
		virtual hkInt64 asInt64(int index) const { return 0; }
		virtual void setInt64(int index, hkInt64 val) {}
		virtual hkDataObjectImpl* asObject(int index) const { return 0; }
		virtual void setObject(int index, hkDataObjectImpl* val) {}
		virtual hkDataArrayImpl* asArray(int index) const { return 0; }
		virtual void setArray(int index, hkDataArrayImpl* val) {}
};

class hkDataClassImpl : public hkDataRefCounted
{
	public:
		typedef hkDataClass_MemberInfo MemberInfo;

		virtual const hkDataWorld* getWorld() const = 0;
		virtual const char* getName() const = 0;
		virtual int getVersion() const = 0;
		virtual hkDataClassImpl* getParent() const = 0;
		virtual hkBool isSuperClass(const hkDataClassImpl* k) const = 0;
		virtual int getNumDeclaredMembers() const = 0;
		virtual void getDeclaredMemberInfo(int i, MemberInfo& info) const = 0;
		virtual int getDeclaredMemberIndexByName(const char* name) const = 0;
		virtual int getNumMembers() const = 0;
		virtual void getMemberInfo(int i, MemberInfo& info) const = 0;
		virtual int getMemberIndexByName(const char* name) const = 0;
		virtual void getAllMemberInfo(hkArrayBase<MemberInfo>& infos) const = 0;
};

// Havok 2014.1 hkDataObject.h, hkDataObject.inl
class hkDataClass
{
	public:
		typedef hkDataClass_MemberInfo MemberInfo;

		__forceinline hkDataClass( hkDataClassImpl* impl ) : m_impl(impl) {}
		__forceinline ~hkDataClass() {}
		__forceinline int getNumMembers() const { return m_impl->getNumMembers(); }
		__forceinline void getAllMemberInfo(hkArrayBase<MemberInfo>& members) const { m_impl->getAllMemberInfo(members); }

	protected:
		hkDataClassImpl* m_impl;
};

class hkDataObject
{
	public:
		typedef hkDataObject_Type Type;

		__forceinline explicit hkDataObject(hkDataObjectImpl* i) : m_impl(i)
		{
			if( m_impl )
			{
				m_impl->addExternalReference();
			}
		}
		__forceinline hkDataObject(const hkDataObject& o) : m_impl(o.m_impl)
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
		const hkDataObjectImpl* getImplementation() const { return m_impl; }

	protected:
		hkDataObjectImpl* m_impl;
};

class hkDataArray;

class hkDataArray_Value
{
	public:
		typedef hkDataObject_Type Type;

		__forceinline void operator=(int i) { m_impl->setInt(m_index, i); }
		__forceinline void operator=(hkReal r) { m_impl->setReal(m_index, r); }
		__forceinline void operator=(const hkDataObject& obj) { m_impl->setObject(m_index, const_cast<hkDataObjectImpl*>(obj.getImplementation()) ); }
		__forceinline void operator=(const char* s) { m_impl->setString(m_index, s); }

		__forceinline int asInt() const { return (int)m_impl->asInt(m_index); }
		__forceinline hkReal asReal() const { return m_impl->asReal(m_index); }
		__forceinline hkDataObject asObject() const { return hkDataObject( const_cast<hkDataObjectImpl*>(m_impl->asObject(m_index)) ); }
		__forceinline hkDataArray asArray() const;
		__forceinline const char* asString() const { return m_impl->asString(m_index); }
		__forceinline const hkReal* asVec(int nreal) const { return m_impl->asVec(m_index); }
		__forceinline void setVec(const hkReal* ra, int nreal) { m_impl->setVec(m_index, ra); }

	private:
		friend class hkDataArray;
		hkDataArray_Value(hkDataArrayImpl* impl, int idx) : m_impl(impl), m_index(idx) {}
		hkDataArrayImpl* m_impl;
		int m_index;
};

class hkDataArray
{
	public:
		typedef hkDataObject::Type Type;
		typedef hkDataArray_Value Value;

		__forceinline explicit hkDataArray( hkDataArrayImpl* i ) : m_impl(i)
		{
			if( m_impl )
			{
				m_impl->addExternalReference();
			}
		}
		__forceinline ~hkDataArray()
		{
			if( m_impl )
			{
				m_impl->removeExternalReference();
			}
		}
		__forceinline int getSize() const { return m_impl->getSize(); }
		__forceinline void setSize(int n) { m_impl->setSize(n); }
		__forceinline Value operator[](int i) { return Value( m_impl, i ); }
		__forceinline const Value operator[](int i) const { return Value( m_impl, i ); }
		__forceinline Type getType() const { return m_impl->getType(); }
		__forceinline hkDataClass getClass() const { return const_cast<hkDataClassImpl*>(m_impl->getClass()); }
		__forceinline hkDataArray swizzleObjectMember(const char* name) const { return hkDataArray( m_impl->swizzleObjectMember( name ) ); }

	private:
		hkDataArrayImpl* m_impl;
};

__forceinline hkDataArray hkDataArray_Value::asArray() const
{
	return hkDataArray( const_cast<hkDataArrayImpl*>(m_impl->asArray(m_index)) );
}

struct hkDataObject_Handle
{
	void* p0;
	void* p1;
};

// Havok 2014.1 hkDataWorldCloner.h
class hkDataWorldCloner
{
	protected:
		template<typename Value>
		void copySimpleValue(Value dst, const Value& src );
		void copyArray( hkDataArray& dst, const hkDataArray& src, int arraySize);
		hkDataObject copyObject( const hkDataObject& srcObject );

	protected:
		typedef hkMap<hkDataObject_Handle, hkDataObject_Handle> Map;

		hkDataWorld& m_dstWorld;
		const hkDataWorld& m_srcWorld;
		Map m_copied;
};

// src: PC_PDB_2019 0x14193ce00
void hkDataWorldCloner::copyArray( hkDataArray& dst, const hkDataArray& src, int arraySize)
{
	hkDataObject::Type dstType = dst.getType();
	switch( dstType->getSubType() )
	{
		case hkTypeManager::SUB_TYPE_BYTE:
		case hkTypeManager::SUB_TYPE_INT:
		{
			for( int i = 0; i < arraySize; ++i )
			{
				dst[i] = src[i].asInt();
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_REAL:
		{
			for( int i = 0; i < arraySize; ++i )
			{
				dst[i] = src[i].asReal();
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_TUPLE:
		{
			int tupleSize = FUN_141935b60(dstType);
			if( dstType->getParent()->getSubType() == hkTypeManager::SUB_TYPE_REAL )
			{
				for( int i = 0; i < arraySize; ++i )
				{
					dst[i].setVec( src[i].asVec(tupleSize), tupleSize );
				}
			}
			else
			{
				dst.setSize(arraySize);
				for( int i = 0; i < arraySize; ++i )
				{
					hkDataArray srcChild = src[i].asArray();
					hkDataArray dstChild = dst[i].asArray();
					dstChild.setSize(tupleSize);
					copyArray(dstChild, srcChild, tupleSize);
				}
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_ARRAY:
		{
			dst.setSize(arraySize);
			for( int i = 0; i < arraySize; ++i )
			{
				hkDataArray dstChild = dst[i].asArray();
				hkDataArray srcChild = src[i].asArray();
				dstChild.setSize(srcChild.getSize());
				copyArray(dstChild, srcChild, srcChild.getSize());
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_POINTER:
		{
			dst.setSize(arraySize);
			for( int i = 0; i < arraySize; ++i )
			{
				dst[i] = copyObject(src[i].asObject());
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_CLASS:
		{
			dst.setSize(arraySize);
			hkDataClass srcClass = src.getClass();
			int numMembers = srcClass.getNumMembers();
			hkArray<hkDataClass::MemberInfo>::Temp minfos(numMembers);
			minfos.setSizeUnchecked(numMembers);
			srcClass.getAllMemberInfo(minfos);
			for( int memberIndex = 0; memberIndex < numMembers; ++memberIndex )
			{
				const hkDataClass::MemberInfo& mi = minfos[memberIndex];
				hkTypeManager::Type* mtype = mi.m_type;
				if( mtype->getSubType() == hkTypeManager::SUB_TYPE_ARRAY ||
					(mtype->getSubType() == hkTypeManager::SUB_TYPE_TUPLE && mtype->getParent()->getSubType() != hkTypeManager::SUB_TYPE_REAL) )
				{
					hkDataArray dstChild = dst.swizzleObjectMember(mi.m_name);
					hkDataArray srcChild = src.swizzleObjectMember(mi.m_name);
					dstChild.setSize(srcChild.getSize());
					copyArray(dstChild, srcChild, srcChild.getSize());
				}
				else if( mtype->getSubType() != hkTypeManager::SUB_TYPE_VOID )
				{
					hkDataArray dstChild = dst.swizzleObjectMember(mi.m_name);
					hkDataArray srcChild = src.swizzleObjectMember(mi.m_name);
					for( int i = 0; i < arraySize; ++i )
					{
						copySimpleValue(dstChild[i], srcChild[i]);
					}
				}
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_CSTRING:
		{
			for( int i = 0; i < arraySize; ++i )
			{
				dst[i] = src[i].asString();
			}
			break;
		}
		default:
		{
			break;
		}
	}
}
}   // namespace f4m_14193ce00
