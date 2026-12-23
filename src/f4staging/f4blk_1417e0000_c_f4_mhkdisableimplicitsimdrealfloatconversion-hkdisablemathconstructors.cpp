// src/f4staging/f4blk_1417e0000_c_f4_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417ec160
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417ec160 {
// `anonymous namespace'::Writer::writeBinaryValue  // src: PC_PDB_2019 0x1417ec160
// Written after the Havok 2014.1.0 SDK: hkDataObject_Value, hkDataArray, hkDataClass and hkDataWorld are in Common/Serialize/Data/
// (hkDataObject.h, hkDataObject.inl, hkDataObjectImpl.h), hkTypeManager is in Common/Serialize/TypeManager/; the writer class lives in
// hkBinaryTagfileWriter.cpp, which is not shipped, so the body follows the SDK's own compiled hkSerialize.lib (statement order and
// variable names of its debug build).
// Writes the value of one member in the tag file's binary form: a tuple that is not a vector, and an array, go through
// _writeArrayItems (an array first writes its size and, for an array of classes with an unnamed element type, the index of the
// element class); every other value is written by its type: a byte, an integer, a real, a vector of reals, an object reference,
// a struct or a string.

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Private stand-ins until include/ has the classes (layouts from the game's offsets; the SDK's headers, trimmed to the members used).
// src: Havok 2014.1.0 SDK, Common/Serialize/TypeManager/hkTypeManager.h (the members used)
class hkTypeManager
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
			hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
			hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
			hkBool isVec() const
			{
				return ( isTuple() &&
				         m_parent->isReal() &&
				         ( m_size == 4 ||
				           m_size == 8 ||
				           m_size == 12 ||
				           m_size == 16 ) );
			}
			hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
			hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
			hkBool isVoid() const { return m_subType == SUB_TYPE_VOID; }
			Type* getParent() const { return m_parent; }
			SubType getSubType() const { return m_subType; }

			SubType m_subType;
			Type* m_parent;
			int m_size; // shares its place with the type name in the SDK (a union)
		};
};

// Callees the shared map has no name for (the PDB calls them hkTypeManager::Type::getTupleSize and hkOArchive's write8u,
// writeFloat32 and writeArrayFloat32).
int FUN_141935b60(const hkTypeManager::Type* type);
const char* FUN_141935b80(const hkTypeManager::Type* type);

class hkOArchive;
int FUN_141655100(const void* buf1, const void* buf2, int n); // hkString::memCmp (the prelude declares hkString as a namespace)
void FUN_1417c5950(hkOArchive* archive, hkUchar u);
void FUN_1417c5aa0(hkOArchive* archive, float f);
void FUN_1417c5c00(hkOArchive* archive, const float* buf, int nelem);

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObjectImpl.h (the members used)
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

class hkDataWorld;
class hkDataClassImpl;
class hkDataArrayImpl;
class hkDataClass;
struct hkStridedBasicArray;

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObjectDeclarations.h
struct hkDataClass_MemberInfo
{
	hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
	const char* m_name;
	const hkDataClassImpl* m_owner;
	hkTypeManager::Type* m_type;
	const void *m_valuePtr;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObjectImpl.h (the members used)
class hkDataClassImpl : public hkDataRefCounted
{
	public:

		virtual const hkDataWorld* getWorld() const = 0;
		virtual const char* getName() const = 0;
		virtual int getVersion() const = 0;
		virtual hkDataClassImpl* getParent() const = 0;
		virtual hkBool isSuperClass(const hkDataClassImpl* k) const = 0;
		virtual int getNumDeclaredMembers() const = 0;
		virtual void getDeclaredMemberInfo(int i, hkDataClass_MemberInfo& info) const = 0;
		virtual int getDeclaredMemberIndexByName(const char* name) const = 0;
		virtual int getNumMembers() const = 0;
		virtual void getMemberInfo(int i, hkDataClass_MemberInfo& info) const = 0;
		virtual int getMemberIndexByName(const char* name) const = 0;
		virtual void getAllMemberInfo(hkArrayBase<hkDataClass_MemberInfo>& infos) const = 0;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h (the members used)
class hkDataWorld : public hkReferencedObject
{
	public:

		virtual hkDataClassImpl* newClass() = 0;
		virtual hkDataClassImpl* newObject() const = 0;
		virtual hkDataClassImpl* newArray() const = 0;
		virtual int getType() const = 0;
		virtual hkDataClassImpl* getContents() const = 0;
		virtual void findAllClasses() const = 0;
		virtual hkDataClassImpl* findClass(const char* name) const = 0;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObjectDeclarations.h
struct hkDataObject_Handle
{
	void* p0;
	void* p1;
};

struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef int hkDataObject_Iterator;
class hkDataObject_Value;

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObjectImpl.h (getHandle, its first virtual function)
class hkDataObjectImpl : public hkDataRefCounted
{
	public:

		virtual hkDataObject_Handle getHandle() const = 0;
		virtual const hkDataClassImpl* getClass() const = 0;
		virtual hkDataObject_Value accessByName(const char* name) = 0;
		virtual hkBool32 hasMember(const char* name) const = 0;
		virtual hkDataObject_Iterator getMemberIterator() const = 0;
		virtual hkBool32 isValid(hkDataObject_Iterator it) const = 0;
		virtual hkDataObject_Iterator getNextMember(hkDataObject_Iterator it) const = 0;
		virtual const char* getMemberName(hkDataObject_Iterator it) const = 0;
		virtual const hkDataObject_Value getMemberValue(hkDataObject_Iterator it) const = 0;
		virtual hkDataArrayImpl* asArray(hkDataObject_MemberHandle handle) = 0;
		virtual const char* asString(hkDataObject_MemberHandle handle) = 0;
		virtual hkInt64 asInt(hkDataObject_MemberHandle handle) = 0;
		virtual hkDataObjectImpl* asObject(hkDataObject_MemberHandle handle) = 0;
		virtual const hkReal* asVec(hkDataObject_MemberHandle handle, int nreal) = 0;
		virtual hkReal asReal(hkDataObject_MemberHandle handle) = 0;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h and hkDataObject.inl (the members used)
class hkDataObject
{
	public:

		hkDataObject( hkDataObjectImpl* i ) : m_impl(i)
		{
			if (m_impl)
			{
				m_impl->addExternalReference();
			}
		}
		hkDataObject( const hkDataObject& o ) : m_impl(o.m_impl)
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

		hkDataObject_Handle getHandle() const
		{
			hkDataObject_Handle h = {0,0};
			return m_impl ? m_impl->getHandle() : h;
		}
		hkDataObjectImpl* getImplementation() { return m_impl; }
		hkBool32 isNull() const { return m_impl == 0; }

	private:

		hkDataObjectImpl* m_impl;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObjectImpl.h (the members used)
class hkDataArrayImpl : public hkDataRefCounted
{
	public:

		virtual hkTypeManager::Type* getType() const = 0;
		virtual void clear() = 0;
		virtual void reserve( int n ) = 0;
		virtual void setSize(int size) = 0;
		virtual int getSize() const = 0;
		virtual const hkDataClassImpl* getClass() const = 0;
		virtual hkDataWorld* getWorld() const = 0;
		virtual hkResult asStridedBasicArray(hkStridedBasicArray& arrOut) = 0;
		virtual int getUnderlyingIntegerSize() const = 0;
		virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const = 0;
		virtual const hkReal* asVec(int index) const = 0;
		virtual void setVec(int index, const hkReal* val) = 0;
		virtual const char* asString(int index) const = 0;
		virtual void setString(int index, const char* val) = 0;
		virtual hkReal asReal(int index) const = 0;
		virtual void setReal(int index, hkReal val) = 0;
		virtual int asInt(int index) const = 0;
		virtual void setInt(int index, int val) = 0;
		virtual hkInt64 asInt64(int index) const = 0;
		virtual void setInt64(int index, hkInt64 val) = 0;
		virtual hkDataObjectImpl* asObject(int index) const = 0;
		virtual void setObject(int index, hkDataObjectImpl* val) = 0;
		virtual hkDataArrayImpl* asArray(int index) const = 0;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h and hkDataObject.inl (the members used)
class hkDataArray_Value;

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h and hkDataObject.inl (the members used)
class hkDataArray
{
	public:

		hkDataArray( hkDataArrayImpl* i ) : m_impl(i)
		{
			if (m_impl)
			{
				m_impl->addExternalReference();
			}
		}
		~hkDataArray()
		{
			if (m_impl)
			{
				m_impl->removeExternalReference();
			}
		}

		inline const hkDataArray_Value operator[](int i) const;
		hkTypeManager::Type* getType() const
		{
			return m_impl->getType();
		}
		int getSize() const
		{
			return m_impl->getSize();
		}
		int getUnderlyingIntegerSize() const
		{
			return m_impl->getUnderlyingIntegerSize();
		}
		inline hkDataClass getClass() const;
		hkDataArray swizzleObjectMember(const char* name) const
		{
			return hkDataArray( m_impl->swizzleObjectMember( name ) );
		}

		hkDataArrayImpl* m_impl;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h and hkDataObject.inl (the members used)
class hkDataArray_Value
{
	public:

		hkDataArray_Value(hkDataArrayImpl* impl, int idx) : m_impl(impl), m_index(idx) {}

		int asInt() const
		{
			return m_impl->asInt(m_index);
		}
		hkInt64 asInt64() const
		{
			return m_impl->asInt64(m_index);
		}
		hkReal asReal() const
		{
			return m_impl->asReal(m_index);
		}
		const char* asString() const
		{
			return m_impl->asString(m_index);
		}
		hkDataArray asArray() const
		{
			return hkDataArray(m_impl->asArray(m_index));
		}
		hkDataObject asObject() const
		{
			return hkDataObject( m_impl->asObject(m_index) );
		}
		const hkReal* asVec(int nreal) const
		{
			return m_impl->asVec(m_index);
		}

		hkDataArrayImpl* m_impl;
		int m_index;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.inl
inline const hkDataArray_Value hkDataArray::operator[](int i) const
{
	return hkDataArray_Value( m_impl, i );
}

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h (the members used)
class hkDataClass
{
	public:

		hkDataClass( hkDataClassImpl* impl ) : m_impl(impl) {}
		~hkDataClass() {}

		const char* getName() const { return m_impl->getName(); }
		int getNumMembers() const { return m_impl->getNumMembers(); }
		void getAllMemberInfo( hkArrayBase<hkDataClass_MemberInfo>& members ) const { m_impl->getAllMemberInfo(members); }

	private:

		hkDataClassImpl* m_impl;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h and hkDataObject.inl (the members used)
class hkDataObject_Value
{
	public:

		hkTypeManager::Type* getType() const;

		int asInt() const
		{
			return (int)asInt64();
		}
		hkInt64 asInt64() const
		{
			return m_impl->asInt(m_handle);
		}
		hkReal asReal() const
		{
			return m_impl->asReal(m_handle);
		}
		const char* asString() const
		{
			return m_impl->asString(m_handle);
		}
		hkDataArray asArray() const
		{
			return hkDataArray(m_impl->asArray(m_handle));
		}
		hkDataObject asObject() const
		{
			return hkDataObject( m_impl->asObject(m_handle) );
		}
		const hkReal* asVec(int n) const
		{
			return m_impl->asVec(m_handle, n);
		}

		hkDataObjectImpl* m_impl;
		hkDataObject_MemberHandle m_handle;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.inl (its const_cast is the SDK's own)
inline hkDataClass hkDataArray::getClass() const
{
	return const_cast<hkDataClassImpl*>(m_impl->getClass());
}

// src: Havok 2014.1.0 SDK, Common/Base/System/Io/OArchive/hkOArchive.h (the members used)
class hkOArchive : public hkReferencedObject
{
	public:

		int writeRaw(const void* buf, int nbytes);

	protected:

		void* m_writer;
		hkBool m_byteSwap;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/StringMap/hkCachedHashMap.h and hkStringMap.h (the members used)
struct hkStringMapOperations
{
};

template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
	public:

		hkUlong getWithDefault( hkUlong key, hkUlong def ) const;

		void* m_elem;
		int m_numElems;
		int m_hashMod;
		OPS m_ops;
};

template <typename MapValue, typename ALLOC=hkContainerHeapAllocator>
class hkStringMap
{
	public:

		MapValue getWithDefault( const char* key, MapValue def ) const
		{
			return (MapValue)m_map.getWithDefault( hkUlong(key), hkUlong(def) );
		}

		hkCachedHashMap<hkStringMapOperations, ALLOC> m_map;
};

namespace
{
	// src: Havok 2014.1.0 SDK, Common/Serialize/Tagfile/Binary/hkBinaryTagfileWriter.cpp (not shipped; the local names of the
	// function are from the compiled debug library, the member names are ours)
	struct Writer : public hkOArchive
	{
		struct MemberWriteFlags
		{
			MemberWriteFlags(int numMembers);

			hkUint8& memberInteresting(int idx)
			{
				return m_flags[idx];
			}
			int getNumBytes() const
			{
				return ((m_flags.getSize() + 7) & ~7) / 8;
			}
			void toBytes(hkUint8* out);

			hkArray<hkUint8, hkContainerTempAllocator> m_flags;
		};

		struct HandleOps
		{
		};

		struct ObjectDetails
		{
			char unknown0[0x14];
			hkInt32 m_objectRememberTag;
		};

		struct ListenerCache
		{
			hkDataObject getCachedDataObject(const hkDataObject& object)
			{
				if (m_listener && !object.isNull())
				{
					hkDataObject_Handle h = object.getHandle();
					int index = m_handleToIndex.getWithDefault(h, -1);
					if (index != -1)
					{
						return hkDataObject(m_objects[index]->getImplementation());
					}
				}
				return hkDataObject(object);
			}

			void* m_listener;
			hkMapBase<hkDataObject_Handle, int, HandleOps> m_handleToIndex;
			hkArrayBase<hkDataObject*> m_objects;
		};

		void writeInt(hkInt64 value);
		void writeString(const char* s);
		template <typename WrittenType>
		hkUint32 worthWriting(const WrittenType& value);
		void _writeArrayItems(const hkDataArray& arr, int asize);
		void _writeMembersCommon(const hkDataObject& obj, const ObjectDetails& details);
		void writeBinaryValue(const hkDataObject_Value& value, const hkDataClass_MemberInfo& minfo);

		void writeFloat(hkReal r)
		{
			FUN_1417c5aa0(this, r);
		}
		void writeFloatArray(const hkReal* r, int n)
		{
			FUN_1417c5c00(this, r, n);
		}

		hkStringMap<int, hkContainerHeapAllocator> m_stringMap;
		hkStringMap<int, hkContainerHeapAllocator> m_classMap;
		char unknown50[0x8];
		hkMapBase<hkDataObject_Handle, int, HandleOps> m_objectToDetail;
		char unknown68[0x10];
		hkArrayBase<ObjectDetails> m_details;
		ListenerCache m_listenerCache;
	};
}

// src: Havok 2014.1.0 SDK, hkSerialize.lib (hkBinaryTagfileWriter.obj; its symbol records): the writer's reference writer, kept at its
// own address in the game; the body is the one proven at 0x1417eca80
// @f4-second-body 0x1417eca80
void FUN_1417eca80(Writer* writer, const hkDataObject& obj)
{
	hkDataObject objToSave = writer->m_listenerCache.getCachedDataObject(obj);
	int detailIndex = writer->m_objectToDetail.getWithDefault(objToSave.getHandle(), -1);
	hkInt32 objectRememberTag = writer->m_details[detailIndex].m_objectRememberTag;
	writer->writeInt(objectRememberTag);
}

// src: Havok 2014.1.0 SDK, hkSerialize.lib (hkBinaryTagfileWriter.obj; its symbol records): the writer's struct writer, kept at its
// own address in the game; the body is the one proven at 0x1417ecd30
// @f4-second-body 0x1417ecd30
void FUN_1417ecd30(Writer* writer, const hkDataObject& obj)
{
	int detailIndex = writer->m_objectToDetail.getWithDefault(obj.getHandle(), -1);
	const Writer::ObjectDetails& details = writer->m_details[detailIndex];
	writer->_writeMembersCommon(obj, details);
}

// src: Havok 2014.1.0 SDK, hkSerialize.lib (hkBinaryTagfileWriter.obj; its symbol records): the writer's array writer, kept at its
// own address in the game; the body is the one proven at 0x1417e9460
// @f4-second-body 0x1417e9460
void Writer::_writeArrayItems(const hkDataArray& arr, int asize)
{
	hkTypeManager::Type* type = arr.getType();

	if (type->isTuple() && !type->isVec())
	{
		for (int i = 0; i < asize; i++)
		{
			hkDataArray a = arr[i].asArray();
			_writeArrayItems(a, a.getSize());
		}
		return;
	}

	switch (type->getSubType())
	{
		case hkTypeManager::SUB_TYPE_VOID:
		{
			return;
		}
		case hkTypeManager::SUB_TYPE_BYTE:
		{
			for (int i = 0; i < asize; i++)
			{
				FUN_1417c5950(this, (hkUchar)arr[i].asInt());
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_INT:
		{
			if (arr.getUnderlyingIntegerSize() == 4)
			{
				FUN_1417c5950(this, 8);
				for (int i = 0; i < asize; i++)
				{
					writeInt(arr[i].asInt());
				}
			}
			else
			{
				FUN_1417c5950(this, 0x10);
				for (int i = 0; i < asize; i++)
				{
					writeInt(arr[i].asInt64());
				}
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_REAL:
		{
			for (int i = 0; i < asize; i++)
			{
				writeFloat(arr[i].asReal());
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_TUPLE:
		{
			if (type->isVec())
			{
				int numReal = FUN_141935b60(type);
				int numRealOut = numReal;

				if (numReal == 4)
				{
					numRealOut = 3;
					const hkReal realZero = 0.0f;
					for (int i = 0; i < asize; i++)
					{
						const hkReal* r = arr[i].asVec(numReal);
						if (FUN_141655100(r + 3, &realZero, 4) != 0)
						{
							numRealOut = 4;
							break;
						}
					}
					writeInt(numRealOut);
				}
				for (int i = 0; i < asize; i++)
				{
					const hkReal* r = arr[i].asVec(numReal);
					writeFloatArray(r, numRealOut);
				}
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_CLASS:
		{
			int numMembers = arr.getClass().getNumMembers();
			hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator> minfos(numMembers);
			arr.getClass().getAllMemberInfo(minfos);

			MemberWriteFlags flags(numMembers);

			for (int memberIndex = 0; memberIndex < numMembers; memberIndex++)
			{
				const hkDataClass_MemberInfo& minfo = minfos[memberIndex];
				if (minfo.m_type->isVoid())
				{
					continue;
				}
				hkDataArray m = arr.swizzleObjectMember(minfo.m_name);
				for (int i = 0; i < m.getSize(); i++)
				{
					if (worthWriting(m[i]))
					{
						flags.memberInteresting(memberIndex) = 1;
						break;
					}
				}
			}
			{
				hkArray<hkUint8, hkContainerTempAllocator> buf;
				buf.setSize(flags.getNumBytes());
				flags.toBytes(buf.begin());
				writeRaw(buf.begin(), buf.getSize());
			}
			for (int memberIndex = 0; memberIndex < numMembers; memberIndex++)
			{
				if (flags.memberInteresting(memberIndex))
				{
					const hkDataClass_MemberInfo& minfo = minfos[memberIndex];
					hkDataArray m = arr.swizzleObjectMember(minfo.m_name);
					_writeArrayItems(m, asize);
				}
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_POINTER:
		{
			for (int i = 0; i < asize; i++)
			{
				FUN_1417eca80(this, arr[i].asObject());
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_CSTRING:
		{
			for (int i = 0; i < asize; i++)
			{
				const char* s = arr[i].asString();
				writeString(s);
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_ARRAY:
		{
			for (int i = 0; i < asize; i++)
			{
				hkDataArray childArr = arr[i].asArray();
				int childSize = childArr.getSize();
				writeInt(childSize);
				_writeArrayItems(childArr, childSize);
			}
			break;
		}
		default:
			break;
	}
}

void Writer::writeBinaryValue(const hkDataObject_Value& value, const hkDataClass_MemberInfo& minfo)
{
	hkTypeManager::Type* type = value.getType();

	if (type->isTuple() && !type->isVec())
	{
		hkDataArray a = value.asArray();
		_writeArrayItems(a, a.getSize());
	}
	else if (type->isArray())
	{
		hkDataArray a = value.asArray();
		int asize = a.getSize();
		writeInt(asize);

		hkTypeManager::Type* memParentType = minfo.m_type->getParent();
		if (memParentType->isClass() && FUN_141935b80(memParentType) == 0)
		{
			hkTypeManager::Type* arrParentType = type->getParent();
			const hkDataWorld* world = value.m_impl->getClass()->getWorld();
			hkDataClassImpl* clsImpl = world->findClass(FUN_141935b80(arrParentType));
			hkDataClass k(clsImpl);
			int clsId = m_classMap.getWithDefault(k.getName(), 0);
			writeInt(clsId);
		}
		_writeArrayItems(a, asize);
	}
	else
	{
		switch (type->getSubType())
		{
			case hkTypeManager::SUB_TYPE_BYTE:
			{
				hkUchar v = (hkUchar)value.asInt();
				FUN_1417c5950(this, v);
				break;
			}
			case hkTypeManager::SUB_TYPE_INT:
			{
				hkInt64 v = value.asInt64();
				writeInt(v);
				break;
			}
			case hkTypeManager::SUB_TYPE_REAL:
			{
				hkReal r = value.asReal();
				writeFloat(r);
				break;
			}
			case hkTypeManager::SUB_TYPE_TUPLE:
			{
				if (type->isVec())
				{
					int numReal = FUN_141935b60(type);
					writeFloatArray(value.asVec(numReal), numReal);
				}
				break;
			}
			case hkTypeManager::SUB_TYPE_POINTER:
			{
				FUN_1417eca80(this, value.asObject());
				break;
			}
			case hkTypeManager::SUB_TYPE_CLASS:
			{
				FUN_1417ecd30(this, value.asObject());
				break;
			}
			case hkTypeManager::SUB_TYPE_CSTRING:
			{
				writeString(value.asString());
				break;
			}
			default:
				break;
		}
	}
}
}   // namespace f4m_1417ec160
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417ec490
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417ec490 {
// `anonymous namespace'::Writer::writeClass  // src: PC_PDB_2019 0x1417ec490
// Written after the Havok 2014.1.0 SDK: hkDataClass, hkDataClassImpl and hkDataWorld are in Common/Serialize/Data/
// (hkDataObject.h, hkDataObjectImpl.h), hkStringMap in Common/Base/Container/StringMap/, hkTypeManager in
// Common/Serialize/TypeManager/; the writer class lives in hkBinaryTagfileWriter.cpp, which is not shipped, so the body
// follows the SDK's own compiled hkSerialize.lib (statement order and variable names of its debug build).
// Writes the description of a class into the tag file once: the parent class first, then the class name, version,
// parent index and member count, then every declared member (name, legacy type, tuple size, class name), and finally
// the classes the members refer to. A class that was written before is only looked up and its index returned.

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Private stand-ins until include/ has the classes (layouts from the game's offsets; the SDK's headers, trimmed to the members used).
// src: Havok 2014.1.0 SDK, Common/Serialize/TypeManager/hkTypeManager.h (the members used)
struct hkLegacyType
{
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
		TYPE_TUPLE = 0x20
	};
};

// src: Havok 2014.1.0 SDK, Common/Serialize/TypeManager/hkTypeManager.h (the members used)
class hkTypeManager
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
			hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
			Type* findTerminal();

			SubType m_subType;
		};

		static hkLegacyType::Type getLegacyType(Type* type, const char** className, int& numTupleOut);
};

class hkDataClassImpl;

// Callees the shared map has no name for (the PDB calls them hkTypeManager::Type::getTypeName and hkOArchive::write8u).
const char* FUN_141935b80(const hkTypeManager::Type* type);

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObjectDeclarations.h
struct hkDataClass_MemberInfo
{
	hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
	const char* m_name;
	const hkDataClassImpl* m_owner;
	hkTypeManager::Type* m_type;
	const void *m_valuePtr;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObjectImpl.h (the members used)
class hkDataRefCounted
{
	public:

		virtual ~hkDataRefCounted() {}

		mutable hkUint32 m_memSizeAndExternalCount;
		mutable hkInt32 m_count;
};

class hkDataWorld;

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObjectImpl.h (the members used)
class hkDataClassImpl : public hkDataRefCounted
{
	public:

		virtual const hkDataWorld* getWorld() const = 0;
		virtual const char* getName() const = 0;
		virtual int getVersion() const = 0;
		virtual hkDataClassImpl* getParent() const = 0;
		virtual hkBool isSuperClass(const hkDataClassImpl* k) const = 0;
		virtual int getNumDeclaredMembers() const = 0;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h (the members used)
class hkDataWorld : public hkReferencedObject
{
	public:

		virtual hkDataClassImpl* newClass() = 0;
		virtual hkDataClassImpl* newObject() const = 0;
		virtual hkDataClassImpl* newArray() const = 0;
		virtual int getType() const = 0;
		virtual hkDataClassImpl* getContents() const = 0;
		virtual void findAllClasses() const = 0;
		virtual hkDataClassImpl* findClass(const char* name) const = 0;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h (the members used)
class hkDataClass
{
	public:

		typedef hkDataClass_MemberInfo MemberInfo;

		hkDataClass( hkDataClassImpl* impl ) : m_impl(impl) {}
		~hkDataClass() {}

		const char* getName() const { return m_impl->getName(); }
		int getVersion() const { return m_impl->getVersion(); }
		hkDataClass getParent() const { return hkDataClass(m_impl->getParent()); }
		const hkDataWorld* getWorld() const { return m_impl->getWorld(); }
		int getNumDeclaredMembers() const { return m_impl->getNumDeclaredMembers(); }
		void getAllDeclaredMemberInfo( hkArrayBase<MemberInfo>& minfo ) const;
		const hkDataClassImpl* getImplementation() const { return m_impl; }

	private:

		hkDataClassImpl* m_impl;
};

// src: Havok 2014.1.0 SDK, Common/Base/System/Io/OArchive/hkOArchive.h (the members used)
class hkOArchive;
void FUN_1417c5950(hkOArchive* archive, hkUchar u);

// src: Havok 2014.1.0 SDK, Common/Base/System/Io/OArchive/hkOArchive.h (the members used)
class hkOArchive : public hkReferencedObject
{
	public:

	protected:

		void* m_writer;
		hkBool m_byteSwap;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/StringMap/hkCachedHashMap.h and hkStringMap.h (the members used)
struct hkStringMapOperations
{
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/StringMap/hkCachedHashMap.h (the members used)
template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
	public:

		void insert( hkUlong key, hkUlong val );
		hkUlong getWithDefault( hkUlong key, hkUlong def ) const;
		int getSize() const { return m_numElems; }

		void* m_elem;
		int m_numElems;
		int m_hashMod;
		OPS m_ops;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/StringMap/hkStringMap.h (the members used)
template <typename MapValue, typename ALLOC=hkContainerHeapAllocator>
class hkStringMap
{
	public:

		void insert( const char* key, MapValue val )
		{
			m_map.insert( hkUlong(key), hkUlong(val) );
		}
		MapValue getWithDefault( const char* key, MapValue def ) const
		{
			return (MapValue)m_map.getWithDefault( hkUlong(key), hkUlong(def) );
		}
		int getSize() const
		{
			return m_map.getSize();
		}

		hkCachedHashMap<hkStringMapOperations, ALLOC> m_map;
};

namespace
{
	// src: Havok 2014.1.0 SDK, Common/Serialize/Tagfile/Binary/hkBinaryTagfileWriter.cpp (not shipped; the local names of the
	// function are from the compiled debug library, the member names are ours)
	struct Writer : public hkOArchive
	{
		void writeInt(hkInt64 value);
		void writeString(const char* s);
		int writeClass(const hkDataClass& klass);

		hkStringMap<int, hkContainerHeapAllocator> m_stringMap;
		hkStringMap<int, hkContainerHeapAllocator> m_classMap;
	};
}

int Writer::writeClass(const hkDataClass& klass)
{
	if (klass.getImplementation() == 0)
	{
		return 0;
	}

	int clsId = m_classMap.getWithDefault(klass.getName(), -1);
	if (clsId >= 0)
	{
		return clsId;
	}

	int parId = writeClass(klass.getParent());

	clsId = m_classMap.getWithDefault(klass.getName(), -1);
	if (clsId == -1)
	{
		clsId = m_classMap.getSize();
		m_classMap.insert(klass.getName(), clsId);

		int numMembers = klass.getNumDeclaredMembers();
		hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator> minfos(numMembers);
		klass.getAllDeclaredMemberInfo(minfos);

		FUN_1417c5950(this, 4);
		writeString(klass.getName());
		writeInt(klass.getVersion());
		if (klass.getVersion() < 0)
		{
			// the SDK warns here in its debug build (hkBinaryTagfileWriter.cpp line 260); the call stays in the game (kept for the bytes:
			// without this test the function differs)
		}
		writeInt(parId);
		writeInt(numMembers);

		for (int memberIndex = 0; memberIndex < numMembers; memberIndex++)
		{
			const hkDataClass_MemberInfo& mi = minfos[memberIndex];
			writeString(mi.m_name);

			const char* className;
			int tupleCount;
			hkLegacyType::Type type = hkTypeManager::getLegacyType(mi.m_type, &className, tupleCount);
			writeInt(type);
			if (type & hkLegacyType::TYPE_TUPLE)
			{
				writeInt(tupleCount);
			}

			int bt = type & hkLegacyType::TYPE_MASK_BASIC_TYPES;
			if (bt == hkLegacyType::TYPE_STRUCT || bt == hkLegacyType::TYPE_OBJECT)
			{
				if (className)
				{
					hkDataClassImpl* clsImpl = klass.getWorld()->findClass(className);
					hkDataClass cls(clsImpl);
					writeString(cls.getName());
				}
				else
				{
					FUN_1417c5950(this, 3);
				}
			}
		}

		for (int memberIndex = 0; memberIndex < numMembers; memberIndex++)
		{
			hkTypeManager::Type* term = minfos[memberIndex].m_type->findTerminal();
			if (term->isClass())
			{
				hkDataClassImpl* clsImpl = klass.getWorld()->findClass(FUN_141935b80(term));
				hkDataClass cls(clsImpl);
				writeClass(cls);
			}
		}
	}
	return clsId;
}
}   // namespace f4m_1417ec490
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417eca80
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417eca80 {
// `anonymous namespace'::Writer::writeObjectReference  // src: PC_PDB_2019 0x1417eca80
// Written after the Havok 2014.1.0 SDK: hkDataObject and hkDataObjectImpl are in Common/Serialize/Data/ (hkDataObject.h,
// .inl, hkDataObjectImpl.h); the writer class lives in hkBinaryTagfileWriter.cpp, which is not shipped, so the body
// follows the SDK's own compiled hkSerialize.lib (statement order and variable names of its debug build).
// Writes a reference to an object as the index it was remembered under: the object is first replaced by its cached
// stand-in when the listener cache knows it, then looked up in the handle map, and the remembered tag of that entry is
// written as an integer.

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Private stand-ins until include/ has the classes (layouts from the PDB; the SDK's headers, trimmed to the members used).
// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObjectDeclarations.h
struct hkDataObject_Handle
{
	void* p0;
	void* p1;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObjectImpl.h (the members used)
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

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObjectImpl.h (getHandle, its first virtual function)
class hkDataObjectImpl : public hkDataRefCounted
{
	public:

		virtual hkDataObject_Handle getHandle() const = 0;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h and hkDataObject.inl (the members used)
class hkDataObject
{
	public:

		hkDataObject( hkDataObjectImpl* i ) : m_impl(i)
		{
			if (m_impl)
			{
				m_impl->addExternalReference();
			}
		}
		hkDataObject( const hkDataObject& o ) : m_impl(o.m_impl)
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

		hkDataObject_Handle getHandle() const
		{
			hkDataObject_Handle h = {0,0};
			return m_impl ? m_impl->getHandle() : h;
		}
		hkDataObjectImpl* getImplementation() { return m_impl; }
		hkBool32 isNull() const { return m_impl == 0; }

	private:

		hkDataObjectImpl* m_impl;
};

namespace
{
	// src: Havok 2014.1.0 SDK, Common/Serialize/Tagfile/Binary/hkBinaryTagfileWriter.cpp (not shipped; the local names of the
	// function are from the compiled debug library, the member names are ours)
	struct Writer
	{
		struct HandleOps
		{
		};

		// src: Havok 2014.1.0 SDK, hkBinaryTagfileWriter.cpp (not shipped; the member name is ours)
		struct ObjectDetails
		{
			char unknown0[0x14];
			hkInt32 m_objectRememberTag;
		};

		void writeInt(hkInt64 value);
		void writeObjectReference(const hkDataObject& obj);

		struct ListenerCache
		{
			hkDataObject getCachedDataObject(const hkDataObject& object)
			{
				if (m_listener && !object.isNull())
				{
					hkDataObject_Handle h = object.getHandle();
					int index = m_handleToIndex.getWithDefault(h, -1);
					if (index != -1)
					{
						return hkDataObject(m_objects[index]->getImplementation());
					}
				}
				return hkDataObject(object);
			}

			void* m_listener;
			hkMapBase<hkDataObject_Handle, int, HandleOps> m_handleToIndex;
			hkArrayBase<hkDataObject*> m_objects;
		};

		char unknown0[0x58];
		hkMapBase<hkDataObject_Handle, int, HandleOps> m_objectToDetail;
		char unknown68[0x10];
		hkArrayBase<ObjectDetails> m_details;
		ListenerCache m_listenerCache;
	};
}

void Writer::writeObjectReference(const hkDataObject& obj)
{
	hkDataObject objToSave = m_listenerCache.getCachedDataObject(obj);
	int detailIndex = m_objectToDetail.getWithDefault(objToSave.getHandle(), -1);
	hkInt32 objectRememberTag = m_details[detailIndex].m_objectRememberTag;
	writeInt(objectRememberTag);
}
}   // namespace f4m_1417eca80
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
