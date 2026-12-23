#include "f4_common.h"
#include "hkPlanarPrelude.h"

// Havok 2014.1 hkClass.h
class hkClass
{
	public:
		const char* getName() const;
		hkBool isSuperClass(const hkClass& other) const;
};

// hkClassMember::getAttribute(const char*) const (name missing from the shared map)
const hkVariant* FUN_1417c4d40(const hkClassMember* member, const char* id);

// the string "hk.DataObjectType" (missing from the shared map)
extern "C" const char DAT_142dc7990[];

// Havok 2014.1 hkAttributes.h
struct hkDataObjectTypeAttribute
{
	const char* m_typeName;
};

// Havok 2014.1 hkClassNameRegistry.h
class hkClassNameRegistry : public hkReferencedObject
{
	public:
		virtual const char* getName() const = 0;
		virtual const hkClass* getClassByName(const char* className) const = 0;
};

// Havok 2014.1 hkDataObjectImpl.h
class hkDataRefCounted
{
	public:
		virtual ~hkDataRefCounted() {}
		mutable int m_memSizeAndExternalCount;
		mutable int m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
	public:
		virtual const void* getWorld() const = 0;
		virtual const char* getName() const = 0;
};

struct hkDataObject_Handle
{
	void* p0;
	void* p1;
};

class hkDataObjectImpl : public hkDataRefCounted
{
	public:
		typedef hkDataObject_Handle Handle;
		virtual Handle getHandle() const = 0;
		virtual const hkDataClassImpl* getClass() const = 0;
};

// Havok 2014.1 hkDataObject.h
class hkDataClass
{
	public:
		__forceinline hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}
		__forceinline const char* getName() const { return m_impl->getName(); }
	protected:
		hkDataClassImpl* m_impl;
};

class hkDataObject
{
	public:
		__forceinline const hkDataClass getClass() const { return hkDataClass(const_cast<hkDataClassImpl*>(m_impl->getClass())); }
		__forceinline hkBool32 isNull() const { return m_impl == 0; }
	private:
		hkDataObjectImpl* m_impl;
};

// Havok 2014.1 hkDataObjectToNative.h
class hkDataObjectToNative
{
	protected:
		const hkClassNameRegistry* m_classReg;
		hkBool32 m_allocatedOnHeap;

		const hkClass* getMemberClassAndCheck(const hkClassMember& member, const hkDataObject& obj);
};

// src: PC_PDB_2019 0x14193b2f0
const hkClass* hkDataObjectToNative::getMemberClassAndCheck(const hkClassMember& member, const hkDataObject& obj)
{
	if (obj.isNull())
	{
		return 0;
	}
	const hkClass* memberClass = member.getClass();
	const char* objClassName = obj.getClass().getName();
	const hkClass* objClass = objClassName ? m_classReg->getClassByName(objClassName) : 0;
	if (!memberClass)
	{
		return objClass;
	}
	if (!objClass)
	{
		return 0;
	}
	if (hkString::strCmp(memberClass->getName(), objClassName) == 0)
	{
		return memberClass;
	}
	if (memberClass->isSuperClass(*objClass))
	{
		return objClass;
	}
	const hkVariant* attr = FUN_1417c4d40(&member, DAT_142dc7990);
	if (attr)
	{
		const char* typeName = reinterpret_cast<const hkDataObjectTypeAttribute*>(attr->m_object)->m_typeName;
		memberClass = m_classReg->getClassByName(typeName);
		if (memberClass->isSuperClass(*objClass))
		{
			return objClass;
		}
	}
	return memberClass;
}