// src/f4staging/f4blk_1417e0000_4_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417e47f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417e47f0 {
// src: Havok 2013.2 Common/Serialize/Tagfile/Binary/hkBinaryTagfileReader.cpp:317 + Havok 2014.1.0 Common/Serialize/Data/hkDataObject.h, hkDataObject.inl, hkDataObjectImpl.h, hkDataObjectDeclarations.h, TypeManager/hkTypeManager.h, Base/Container/LocalArray/hkLocalArray.h, Base/System/Io/IArchive/hkIArchive.inl + PC_PDB_2019 0x1417e47f0
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkStreamReader;
class hkDataObjectImpl;
class hkDataClassImpl;
class hkDataWorld;
class hkOstreamLogger;

// src: Havok 2013.2 Common/Base/System/Io/IArchive/hkIArchive.h + Havok 2014.1.0 hkIArchive.inl
class hkIArchive : public hkReferencedObject
{
public:
	virtual ~hkIArchive();

	__forceinline hkUchar read8u()
	{
		hkUchar t;
		readArrayGeneric(&t, sizeof(hkUchar), 1);
		return t;
	}

	__forceinline void readArray8u(hkUint8* buf, int nelem)
	{
		readArrayGeneric(buf, sizeof(hkUint8), nelem);
	}

	__forceinline void readArrayFloat32(hkFloat32* buf, int nelem)
	{
		readArrayGeneric(buf, sizeof(hkFloat32), nelem);
	}

	void readArrayGeneric(void* buf, int sizeelem, int nelem);

protected:
	hkRefPtr<hkStreamReader> m_streamReader;   // 0x10
	hkBool m_byteSwap;                         // 0x18
};

// src: Havok 2014.1.0 Common/Base/Container/LocalArray/hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
	__forceinline hkLocalArray(int capacity)
		: m_initialCapacity(capacity)
	{
		this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
		this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}

	__forceinline hkBool wasReallocated() const
	{
		return m_localMemory != this->m_data;
	}

	__forceinline ~hkLocalArray()
	{
		if (wasReallocated() != true)
		{
			hkArray<T>::clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}

	T* m_localMemory;
	int m_initialCapacity;
};

// src: Havok 2014.1.0 Common/Serialize/TypeManager/hkTypeManager.h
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
		__forceinline hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
		__forceinline hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
		__forceinline hkBool isVec() const
		{
			return (isTuple() &&
					m_parent->isReal() &&
					(m_size == 4 ||
					 m_size == 8 ||
					 m_size == 12 ||
					 m_size == 16));
		}
		__forceinline int getTupleSize() const;
		__forceinline SubType getSubType() const { return m_subType; }

		SubType m_subType;   // 0x0
		Type* m_parent;      // 0x8
		int m_size;          // 0x10 (tuple size in hkTypeManager::Type::m_extra)
	};
};

extern "C" int __cdecl FUN_141935b60(const hkTypeManager::Type*); // src: PC_PDB_1.10.155 0x141935b60 (hkTypeManager::Type::getTupleSize, out of line)
__forceinline int hkTypeManager::Type::getTupleSize() const { return FUN_141935b60(this); }

// src: Havok 2013.2 Common/Base/Reflection/Util/hkVariantDataUtil.h
struct hkStridedBasicArray
{
	hkClassMember::Type m_type;
	int m_tupleSize;
	void* m_data;
	int m_size;
	int m_stride;
};

// src: Havok 2014.1.0 Common/Serialize/Data/hkDataObjectDeclarations.h
typedef hkTypeManager::Type* hkDataObject_Type;

struct hkDataClass_MemberInfo
{
	hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
	const char* m_name;
	const hkDataClassImpl* m_owner;
	hkTypeManager::Type* m_type;
	const void* m_valuePtr;
};

// src: Havok 2014.1.0 Common/Serialize/Data/hkDataObjectImpl.h
class hkDataRefCounted
{
public:
	virtual ~hkDataRefCounted();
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
	mutable hkUint32 m_memSizeAndExternalCount;   // 0x8
	mutable hkInt32 m_count;                      // 0xc
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
	typedef hkDataObject_Type Type;

	virtual Type getType() const = 0;
	virtual void clear() = 0;
	virtual void reserve(int n) = 0;
	virtual void setSize(int size) = 0;
	virtual int getSize() const = 0;
	virtual const hkDataClassImpl* getClass() const = 0;
	virtual hkDataWorld* getWorld() const = 0;
	virtual hkResult asStridedBasicArray(hkStridedBasicArray& arrOut) = 0;
	virtual int getUnderlyingIntegerSize() const;
	virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const;
	virtual const hkReal* asVec(int index) const;
	virtual void setVec(int index, const hkReal* val);
	virtual const char* asString(int index) const;
	virtual void setString(int index, const char* val);
	virtual hkReal asReal(int index) const;
	virtual void setReal(int index, hkReal val);
	virtual int asInt(int index) const;
	virtual void setInt(int index, int val);
	virtual hkInt64 asInt64(int index) const;
	virtual void setInt64(int index, hkInt64 val);
	virtual hkDataObjectImpl* asObject(int index) const;
	virtual void setObject(int index, hkDataObjectImpl* val);
	virtual hkDataArrayImpl* asArray(int index) const;
	virtual void setArray(int index, hkDataArrayImpl* val);
	virtual hkHalf asHalf(int index) const;
	virtual void setHalf(int index, hkHalf val);
	virtual void setAll(const hkBool*, int n);
	virtual void setAll(const char*, int n);
	virtual void setAll(const hkInt8*, int n);
	virtual void setAll(const hkUint8*, int n);
	virtual void setAll(const hkInt16*, int n);
	virtual void setAll(const hkUint16*, int n);
	virtual void setAll(const hkInt32*, int n);
	virtual void setAll(const hkUint32*, int n);
	virtual void setAll(const hkInt64*, int n);
	virtual void setAll(const hkUint64*, int n);
	virtual void setAll(const hkReal*, int n);
	virtual void setAll(const hkHalf*, int n);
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

// src: Havok 2014.1.0 Common/Serialize/Data/hkDataObject.h + hkDataObject.inl
class hkDataClass
{
public:
	typedef hkDataClass_MemberInfo MemberInfo;

	__forceinline hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}
	__forceinline ~hkDataClass() {}

	__forceinline int getNumMembers() const { return m_impl->getNumMembers(); }
	__forceinline void getAllMemberInfo(hkArrayBase<MemberInfo>& members) const { m_impl->getAllMemberInfo(members); }

private:
	hkDataClassImpl* m_impl;
};

class hkDataArray;

class hkDataArray_Value
{
public:
	typedef hkDataObject_Type Type;

	__forceinline hkDataArray asArray() const;
	__forceinline void setVec(const hkReal* ra, int nreal)
	{
		m_impl->setVec(m_index, ra);
	}
	__forceinline void operator=(hkInt64 i)
	{
		m_impl->setInt64(m_index, i);
	}
	__forceinline void operator=(const char* s)
	{
		m_impl->setString(m_index, s);
	}

private:
	friend class hkDataArray;
	hkDataArray_Value(hkDataArrayImpl* impl, int idx) : m_impl(impl), m_index(idx) {}
	hkDataArrayImpl* m_impl;
	int m_index;
};

class hkDataArray
{
public:
	typedef hkDataObject_Type Type;
	typedef hkDataArray_Value Value;

	__forceinline hkDataArray(hkDataArrayImpl* i) : m_impl(i)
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

	__forceinline Value operator[](int i)
	{
		return Value(m_impl, i);
	}
	__forceinline void setSize(int n)
	{
		m_impl->setSize(n);
	}
	__forceinline Type getType() const
	{
		return m_impl->getType();
	}
	__forceinline hkDataClass getClass() const
	{
		return const_cast<hkDataClassImpl*>(m_impl->getClass());
	}
	__forceinline void setAll(const hkUint8* t, int n)
	{
		m_impl->setAll(t, n);
	}
	__forceinline void setAll(const hkReal* t, int n)
	{
		m_impl->setAll(t, n);
	}
	__forceinline hkDataArray swizzleObjectMember(const char* name) const
	{
		return hkDataArray(m_impl->swizzleObjectMember(name));
	}
	__forceinline hkResult asStridedBasicArray(hkStridedBasicArray& arrOut) const
	{
		return m_impl->asStridedBasicArray(arrOut);
	}

private:
	hkDataArrayImpl* m_impl;
};

__forceinline hkDataArray hkDataArray_Value::asArray() const
{
	return hkDataArray(const_cast<hkDataArrayImpl*>(m_impl->asArray(m_index)));
}

namespace
{
	// src: Havok 2013.2 Common/Serialize/Tagfile/Binary/hkBinaryTagfileReader.cpp:120
	struct Reader
	{
		typedef hkDataObjectImpl ObjectImpl;
		typedef hkDataClassImpl ClassImpl;
		typedef hkArray<ClassImpl*> ReadClasses;

		__forceinline hkUint64 readInt64()
		{
			hkUint64 b = m_ia.read8u();
			hkUint64 u = (b & ~0x80) >> 1;
			hkBool32 neg = unsigned(b) & 1;
			unsigned shift = 6;
			while (b & 0x80)
			{
				b = m_ia.read8u();
				u |= (b & ~0x80) << shift;
				shift += 7;
			}
			return neg ? -hkInt64(u) : hkInt64(u);
		}

		template<typename T>
		__forceinline T readInt()
		{
			hkUint32 b = m_ia.read8u();
			hkUint32 u = (b & ~0x80) >> 1;
			hkBool32 neg = unsigned(b) & 1;
			unsigned shift = 6;
			while (b & 0x80)
			{
				b = m_ia.read8u();
				u |= (b & ~0x80) << shift;
				shift += 7;
			}
			hkInt32 s = neg ? -hkInt32(u) : hkInt32(u);
			return T(s);
		}

		const char* readString();
		void readBitfield(int numMembers, hkLocalArray<hkUint8>& bout);
		void _readArrayInts(hkDataArray& arr, int size);
		void _readArrayItems(hkDataArray& arr, int nelem);
		template<typename Value>
		void readObjectIntoValue(Value value);

		int m_tagfileVersion;                           // 0x00
		hkIArchive m_ia;                                // 0x08
		hkDataWorld* m_world;                           // 0x28
		hkOstreamLogger* m_log;                         // 0x30
		ReadClasses m_classes;                          // 0x38
		hkArray<char*> m_prevStrings;                   // 0x48
		int m_numPrevStringsStatic;                     // 0x58
		hkArray<hkDataObjectImpl*> m_rememberedObjects; // 0x60
	};

	// src: Havok 2013.2 Common/Serialize/Tagfile/Binary/hkBinaryTagfileReader.cpp:317 + PC_PDB_2019 0x1417e47f0
	void Reader::_readArrayItems(hkDataArray& arr, int nelem)
	{
		hkDataObject_Type type = arr.getType();
		switch (type->getSubType())
		{
			case hkTypeManager::SUB_TYPE_BYTE:
			{
				hkArray<hkUint8>::Temp buf(nelem); buf.reserve(nelem);
				m_ia.readArray8u(buf.begin(), nelem);
				arr.setAll(buf.begin(), nelem);
				break;
			}
			case hkTypeManager::SUB_TYPE_INT:
			{
				int sizeHint = int(sizeof(hkInt32));
				if (m_tagfileVersion >= 3)
				{
					sizeHint = readInt<int>();
				}

				if (sizeHint == int(sizeof(hkInt32)))
				{
					_readArrayInts(arr, nelem);
				}
				else
				{
					for (int i = 0; i < nelem; ++i)
					{
						hkInt64 val = readInt64();
						arr[i] = val;
					}
				}
				break;
			}
			case hkTypeManager::SUB_TYPE_REAL:
			{
				hkArray<hkReal>::Temp tmp(nelem); tmp.setSize(nelem);
				m_ia.readArrayFloat32(tmp.begin(), tmp.getSize());
				arr.setAll(tmp.begin(), tmp.getSize());
				break;
			}
			case hkTypeManager::SUB_TYPE_TUPLE:
			{
				if (type->isVec())
				{
					hkStridedBasicArray stridedArray;
					hkBool canfastRead = (arr.asStridedBasicArray(stridedArray) == HK_SUCCESS);

					if (canfastRead)
					{
						const int numReal = type->getTupleSize();

						int numReadReal = numReal;
						if (numReal == 4)
						{
							numReadReal = readInt<int>();
						}

						hkArray<hkReal>::Temp buffer;
						buffer.setSize(nelem * numReal);
						m_ia.readArrayFloat32(buffer.begin(), nelem * numReadReal);

						if (numReal != numReadReal)
						{
							const hkReal* src = buffer.begin() + (numReadReal * (nelem - 1));
							hkReal* dst = buffer.begin() + (numReal * (nelem - 1));
							for (int i = 0; i < nelem; i++)
							{
								dst[3] = 0.0f;
								dst[2] = src[2];
								dst[1] = src[1];
								dst[0] = src[0];

								src -= 3;
								dst -= 4;
							}
						}
						arr.setAll(buffer.begin(), nelem);
					}
					else
					{
						const int numReal = type->getTupleSize();
						hkReal r[16];

						int numReadReal = numReal;
						if (numReal == 4)
						{
							r[3] = 0.0f;
							numReadReal = readInt<int>();
						}

						for (int item = 0; item < nelem; ++item)
						{
							m_ia.readArrayFloat32(r, numReadReal);
							arr[item].setVec(r, numReal);
						}
					}
					break;
				}
				break;
			}
			case hkTypeManager::SUB_TYPE_POINTER:
			{
				for (int i = 0; i < nelem; ++i)
				{
					readObjectIntoValue(arr[i]);
				}
				break;
			}
			case hkTypeManager::SUB_TYPE_CSTRING:
			{
				for (int i = 0; i < nelem; ++i)
				{
					const char* s = readString();
					arr[i] = s;
				}
				break;
			}
			case hkTypeManager::SUB_TYPE_CLASS:
			{
				arr.setSize(nelem);
				hkDataClass sclass = arr.getClass();
				int numMembers = sclass.getNumMembers();
				hkLocalArray<hkUint8> membersPresent(128);
				readBitfield(numMembers, membersPresent);
				hkLocalArray<hkDataClass::MemberInfo> minfos(numMembers); minfos.setSizeUnchecked(numMembers);
				sclass.getAllMemberInfo(minfos);

				for (int memberIndex = 0; memberIndex < numMembers; ++memberIndex)
				{
					const hkDataClass::MemberInfo& mi = minfos[memberIndex];
					if (membersPresent[memberIndex])
					{
						hkDataArray d = arr.swizzleObjectMember(mi.m_name);
						hkDataObject_Type memType = mi.m_type;

						if (memType->isTuple() && !memType->isVec())
						{
							for (int i = 0; i < nelem; ++i)
							{
								hkDataArray t = d[i].asArray();
								_readArrayItems(t, memType->getTupleSize());
							}
						}
						else
						{
							_readArrayItems(d, nelem);
						}
					}
				}
				break;
			}
			case hkTypeManager::SUB_TYPE_ARRAY:
			{
				arr.setSize(nelem);

				for (int i = 0; i < nelem; i++)
				{
					const int childSize = readInt<int>();

					hkDataArray childArr = arr[i].asArray();
					childArr.setSize(childSize);

					_readArrayItems(childArr, childSize);
				}

				break;
			}
			default:
			{
			}
		}
	}
}
}   // namespace f4m_1417e47f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
