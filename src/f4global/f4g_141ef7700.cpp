#include "f4_common.h"
#include "hkPlanarPrelude.h"

// Havok 2014.1 hkClass.h
class hkClass
{
	public:
		const char* getName() const;
		hkBool isSuperClass(const hkClass& k) const;
};

// hkError::messageWarning (not in the shared symbol map)
extern "C" int FUN_1416ddfb0(int id, const char* description, const char* file, int line);

// Havok 2014.1 hkClassMemberAccessor.h
class hkClassMemberAccessor
{
	public:
		typedef void* Pointer;

		const hkClassMember& getClassMember() const;
		// hkClassMemberAccessor::asPointer (name not in the shared symbol map)
		Pointer& FUN_1419389e0(int index) const;

	protected:
		void* m_address;
		const hkClassMember* m_member;
};

class hkResourceMap;

// Havok 2014.1 hkResourceHandle.h
class hkResourceBase : public hkReferencedObject
{
	public:
		enum Type
		{
			TYPE_RESOURCE,
			TYPE_CONTAINER
		};

		virtual Type getType() const = 0;
		virtual const char* getName(hkStringBuf& buffer) const = 0;
};

class hkResourceHandle : public hkResourceBase
{
	public:
		virtual Type getType() const { return TYPE_RESOURCE; }

		struct Link
		{
			const char* m_memberName;
			const char* m_externalId;
			hkClassMemberAccessor m_memberAccessor;
		};

		virtual void setName(const char* name) = 0;
		virtual void* getObject() const = 0;
		virtual const hkClass* getClass() const = 0;
		virtual void setObject(void* object, const hkClass* klass) = 0;
		virtual void addExternalLink(const char* memberName, const char* m_externalId) = 0;
		virtual void removeExternalLink(const char* memberName) = 0;
		virtual void getExternalLinks(hkArray<Link>& linksOut) = 0;
		virtual void clearExternalLinks() = 0;
		virtual void tryToResolveLinks(hkResourceMap& map);
		virtual ~hkResourceHandle() {}
};

class hkResourceMap
{
	public:
		virtual void* findObjectByName(const char* objectName, const hkClass** klassOut = 0) const = 0;

	protected:
		virtual ~hkResourceMap() {}
};

// src: PC_PDB_2019 0x141ef7700
void hkResourceHandle::tryToResolveLinks(hkResourceMap& map)
{
	hkArray<Link> links;
	getExternalLinks(links);

	for (int i = links.getSize() - 1; i >= 0; i--)
	{
		Link& link = links[i];
		const hkClass* klass;
		void* object = map.findObjectByName(link.m_externalId, &klass);
		if (!object)
		{
			continue;
		}

		const hkClassMember& member = link.m_memberAccessor.getClassMember();
		const hkClass* memberClass = member.getClass();
		if (!memberClass->isSuperClass(*klass) && klass != memberClass)
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "Class mismatch, cannot resolve link: " << klass->getName() << " != " << memberClass->getName();
			FUN_1416ddfb0(0xf034ed21, assertBuf, "ResourceDatabase\\hkResourceHandle.cpp", 178);
			continue;
		}

		if (object == getObject())
		{
			break;
		}
		link.m_memberAccessor.FUN_1419389e0(0) = object;
		removeExternalLink(member.getName());
	}
}
