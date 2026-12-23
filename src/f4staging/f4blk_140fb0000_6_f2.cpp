// src/f4staging/f4blk_140fb0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140fb6f60
namespace f4m_140fb6f60 {
class NiRTTI {
public:
	const char* m_pcName;
	const NiRTTI* m_pkBaseRTTI;
};

extern NiRTTI DAT_145c0be48;
extern NiRTTI DAT_145c0be60;

class NiNode;

class NiObject {
public:
	virtual void v00();
	virtual void v08();
	virtual const NiRTTI* GetRTTI() const;
	virtual void v18();
	virtual NiNode* IsNode();

	bool IsKindOf(const NiRTTI* apRTTI) const
	{
		for (const NiRTTI* pkRTTI = GetRTTI(); pkRTTI; pkRTTI = pkRTTI->m_pkBaseRTTI) {
			if (pkRTTI == apRTTI)
				return true;
		}
		return false;
	}
};

class NiPSysModifier : public NiObject {
public:
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	float fDeclination;
};

template <class T> struct NiTListItem {
	NiTListItem* m_pkNext;
	NiTListItem* m_pkPrev;
	T m_element;
};

template <class T> class NiTPointerList {
public:
	NiTListItem<T>* m_pkHead;
	NiTListItem<T>* m_pkTail;
	uint32_t m_uiCount;

	NiTListItem<T>* GetHeadPos() const { return m_pkHead; }
	const T& GetNext(NiTListItem<T>*& arPos) const
	{
		const T& element = arPos->m_element;
		arPos = arPos->m_pkNext;
		return element;
	}
	T GetAt(uint32_t auiIndex) const;
};

class NiAVObject : public NiObject {
public:
};

class NiParticleSystem : public NiAVObject {
public:
	char unk008[0x168];
	NiTPointerList<NiPSysModifier*> m_kModifierList;
};

class NiNode : public NiAVObject {
public:
	char unk008[0x120];
	NiAVObject** m_pBase;
	uint16_t m_usCapacity;
	uint16_t m_usSize;

	uint16_t GetArrayCount() const { return m_usSize; }
	NiAVObject* GetAt(uint32_t auiIndex) const { return m_pBase[auiIndex]; }
};

template <class T> inline T NiTPointerList<T>::GetAt(uint32_t auiIndex) const
{
	uint32_t i = 0;
	NiTListItem<T>* pos = GetHeadPos();
	while (pos) {
		T element = GetNext(pos);
		if (i++ == auiIndex)
			return element;
	}
	return 0;
}

class FlameProjectile {
public:
	static float FindFlameConeAngle(NiAVObject* apObject);
};

// src: PC_PDB_2019 0x140fb6f60
float FlameProjectile::FindFlameConeAngle(NiAVObject* apObject)
{
	float fAngle = 0.0f;
	if (apObject) {
		if (apObject->IsKindOf(&DAT_145c0be48)) {
			NiParticleSystem* pSystem = (NiParticleSystem*)apObject;
			for (uint32_t i = 0; fAngle == 0.0f && i < pSystem->m_kModifierList.m_uiCount; ++i) {
				NiPSysModifier* pModifier = pSystem->m_kModifierList.GetAt(i);
				if (pModifier && pModifier->IsKindOf(&DAT_145c0be60))
					fAngle = pModifier->fDeclination;
			}
		}
		NiNode* pNode = apObject->IsNode();
		if (pNode) {
			for (uint32_t i = 0; i < pNode->GetArrayCount(); ++i) {
				float fChild = FindFlameConeAngle(pNode->GetAt(i));
				if (fChild > fAngle)
					fAngle = fChild;
			}
		}
	}
	return fAngle;
}
}   // namespace f4m_140fb6f60
