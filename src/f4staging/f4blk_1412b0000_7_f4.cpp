// src/f4staging/f4blk_1412b0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1412b7170
namespace f4m_1412b7170 {
// src: PC_PDB_2019 0x1412b7170

// The reference-counted head of every engine object: its virtual table, the
// destroy slot the counts reach through it, and the count itself.
class NiRefObject
{
public:
	virtual void Unk_00();
	virtual void DeleteThis();

	void IncRefCount()
	{
		_InterlockedIncrement(&m_uiRefCount);
	}

	void DecRefCount()
	{
		if (_InterlockedDecrement(&m_uiRefCount) == 0)
			DeleteThis();
	}

	volatile long m_uiRefCount;   // +0x8
};

class NiCamera : public NiRefObject
{
};

class BSShaderAccumulator;

// A counted pointer: holding one adds a reference, dropping it removes one.
template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}

	NiPointer(const NiPointer& aCopy)
	{
		T* pObject = aCopy.m_pObject;
		if (pObject)
			pObject->IncRefCount();
		m_pObject = pObject;
	}

	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}

	operator T*() const
	{
		return m_pObject;
	}

	T* m_pObject;
};

class VatsEffectControl
{
public:
	static void SetCustomCamera(NiCamera* apCamera);
};

// The singleton base: the static buffer the manager is allocated in.
class BSTSingletonSDMBase
{
public:
	void* m_pStaticBuffer;   // +0x0
};

// The manager that draws the interface: the culling process it owns, the
// accumulator it renders through and the camera that accumulator looks from.
class UI3DSceneManager : public BSTSingletonSDMBase
{
public:
	void SetVatsEffectCamera(bool abReset);

	void*                             m_p3dInterfaceCullingProcess;   // +0x8
	NiPointer<BSShaderAccumulator>    m_sp3dInterfaceAccum;          // +0x10
	NiPointer<NiCamera>               m_spUICamera;                  // +0x18
};

void UI3DSceneManager::SetVatsEffectCamera(bool abReset)
{
	VatsEffectControl::SetCustomCamera(abReset ? NiPointer<NiCamera>() : m_spUICamera);
}
}   // namespace f4m_1412b7170
