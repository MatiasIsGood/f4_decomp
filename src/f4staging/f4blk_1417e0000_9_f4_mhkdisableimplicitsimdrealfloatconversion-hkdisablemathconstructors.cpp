// src/f4staging/f4blk_1417e0000_9_f4_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417e9460
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417e9460 {
// `anonymous namespace'::Writer::_writeArrayItems  // src: PC_PDB_2019 0x1417e9460
// Written after the Havok 2014.1.0 SDK: hkDataArray, hkDataArray_Value, hkDataClass and hkDataArrayImpl are in Common/Serialize/Data/
// (hkDataObject.h, hkDataObject.inl, hkDataObjectImpl.h), hkTypeManager is in Common/Serialize/TypeManager/; the writer class lives in
// hkBinaryTagfileWriter.cpp, which is not shipped, so the body follows the SDK's own compiled hkSerialize.lib (statement order and
// variable names of its debug build).
// Writes the items of an array in the tag file's binary form, chosen by the array's type: an array of arrays or non-vector tuples
// writes each item through itself, a byte array writes bytes, an integer array writes its width marker and then integers, a real
// array writes floats, a vector tuple writes its real count (3 when every fourth component is zero) and the vectors, an array of
// structs first writes a bit mask of the members worth writing and then each such member's items, an array of pointers writes
// object references, an array of strings writes strings, and an array of arrays writes each child's size and items.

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
			hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
			hkBool isVoid() const { return m_subType == SUB_TYPE_VOID; }
			SubType getSubType() const { return m_subType; }

			SubType m_subType;
			Type* m_parent;
			int m_size; // shares its place with the type name in the SDK (a union)
		};
};

// Callees the shared map has no name for (the PDB calls them hkTypeManager::Type::getTupleSize and hkOArchive's write8u,
// writeFloat32 and writeArrayFloat32).
int FUN_141935b60(const hkTypeManager::Type* type);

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
// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObjectDeclarations.h
struct hkDataObject_Handle
{
	void* p0;
	void* p1;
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

		int getNumMembers() const { return m_impl->getNumMembers(); }
		void getAllMemberInfo( hkArrayBase<hkDataClass_MemberInfo>& members ) const { m_impl->getAllMemberInfo(members); }

	private:

		hkDataClassImpl* m_impl;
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

		void writeFloat(hkReal r)
		{
			FUN_1417c5aa0(this, r);
		}
		void writeFloatArray(const hkReal* r, int n)
		{
			FUN_1417c5c00(this, r, n);
		}

		char unknown20[0x38];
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
}   // namespace f4m_1417e9460
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
