#include "f4_common.h"
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x1419cb360 (hkClass methods are declared here only as far as this unit needs them)
class hkClass
{
public:
	int getNumMembers() const;
	const hkClassMember& getMember(int i) const;
	hkResult getDefault(int memberIndex, hkStreamWriter* writer) const;
};

int objectCopier_calcCArraySize(const hkClassMember* member);

// src: PC_PDB_2019 0x1419cb360
hkResult applyDefaultsFor(const hkClass& klass, const hkClassMember& member, int memberIndex, hkStreamWriter* writer)
{
	hkResult result = klass.getDefault(memberIndex, writer);
	if (member.getType() == hkClassMember::TYPE_STRUCT)
	{
		const hkClass* structClass = member.getClass();
		if (structClass)
		{
			int arraySize = objectCopier_calcCArraySize(&member);
			for (int i = 0; i < arraySize; ++i)
			{
				for (int j = 0; j < structClass->getNumMembers(); ++j)
				{
					if (applyDefaultsFor(*structClass, structClass->getMember(j), j, writer) == HK_SUCCESS)
					{
						result = HK_SUCCESS;
					}
				}
			}
		}
	}
	return result;
}
