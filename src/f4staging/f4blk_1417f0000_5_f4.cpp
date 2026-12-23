// src/f4staging/f4blk_1417f0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417f5030
namespace f4m_1417f5030 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
	void* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
	public:
		inline void enter()
		{
			EnterCriticalSection(&m_section);
		}
		inline void leave()
		{
			LeaveCriticalSection(&m_section);
		}

	protected:
		_RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSectionLock
{
	public:
		inline hkCriticalSectionLock(hkCriticalSection* section)
		{
			m_section = section;
			section->enter();
		}
		inline ~hkCriticalSectionLock()
		{
			m_section->leave();
		}

	protected:
		hkCriticalSection* m_section;
};

class hkDataWorld;
class hkDataClassImpl;

// Havok 2014.1 hkClassNameRegistry.h
class hkClassNameRegistry : public hkReferencedObject
{
};

// Havok 2014.1 hkVersionPatchManager.h
class hkVersionPatchManager : public hkReferencedObject, public hkSingleton<hkVersionPatchManager>
{
	public:
		struct PatchInfo;

		class ClassWrapper : public hkReferencedObject
		{
			public:
				virtual hkDataClassImpl* wrapClass(hkDataWorld* world, const char* typeName) = 0;
		};

		hkResult applyPatches(hkDataWorld& world, ClassWrapper* wrapper = 0) const;

	private:
		class UidFromClassVersion;

		UidFromClassVersion* m_uidFromClassVersion;
		mutable hkArray<const PatchInfo*> m_patchInfos;
		mutable hkPointerMap<hkUint64, hkInt32> m_patchIndexFromUid;

		mutable hkCriticalSection m_section;

	private:
		hkResult preparePatches(hkDataWorld& worldToUpdate, ClassWrapper* wrapper, hkArray<const PatchInfo*>& patchInfosOut) const;
};

// Havok 2014.1 hkVersionPatchManager.h
class hkDefaultClassWrapper : public hkVersionPatchManager::ClassWrapper
{
	public:
		virtual hkDataClassImpl* wrapClass(hkDataWorld* world, const char* typeName);

		hkDefaultClassWrapper(const hkClassNameRegistry* nameReg = 0);

	protected:
		hkRefPtr<const hkClassNameRegistry> m_nameReg;
};

// patch application step in hkVersionPatchManager.cpp (not in the shared map)
hkResult FUN_1417f7590(hkDataWorld& world, hkArray<const hkVersionPatchManager::PatchInfo*>& patchInfos);

// src: PC_PDB_2019 0x1417f5030
hkResult hkVersionPatchManager::applyPatches(hkDataWorld& world, ClassWrapper* wrapper) const
{
	hkDefaultClassWrapper defaultWrapper;
	if( wrapper == 0 )
	{
		wrapper = &defaultWrapper;
	}
	hkArray<const PatchInfo*> patchInfos;
	hkResult res;
	hkCriticalSectionLock lock(&m_section);
	res = preparePatches(world, wrapper, patchInfos);
	if( res == HK_SUCCESS )
	{
		res = FUN_1417f7590(world, patchInfos);
	}
	return res;
}
}   // namespace f4m_1417f5030
