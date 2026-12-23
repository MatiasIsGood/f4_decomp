// src/f4staging/f4blk_140d30000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x140d3f290
namespace f4m_140d3f290 {

class BSFixedString
{
public:
	const char* QString() const;

	void* pData;   // 00
};

class FixedLengthMemoryManagementPol;

// A string in a fixed buffer of N characters.
template <class T, unsigned int N, class Policy>
class BSStringT
{
public:
	BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

	bool Set(const T* apString, unsigned __int64 auiLength);
	void MakeLowerCase()
	{
		if (pString)
			_strlwr_s(pString, sLen + 1);
	}
	const T* c_str() const { return pString ? pString : ""; }

	T cBuffer[N];             // 000
	T* pString;               // 108
	unsigned short sLen;      // 110
	unsigned short sMaxLen;   // 112
};

namespace BSResource
{
	class Location;
	class ArchiveFoundStreamCB;

	void RegisterArchive(const char* apName, Location* apLocation, ArchiveFoundStreamCB* apCallback);
	void RegisterArchive2(const char* apName, Location* apLocation, ArchiveFoundStreamCB* apCallback);
	bool Exists(const char* apName, Location* apLocation);
	void RegisterPrefix(const char* apPrefix, const char* apPath, Location* apLocation);
	void RegisterPrefixList(const char* apPrefixList, const char* apPath, Location* apLocation);
}

namespace BSStaticTriShapeDB
{
	void RegisterList(const char* apList);
}

namespace BGSCombinedCellGeometryDB
{
	void RegisterResourceIndexList(const char* apList, unsigned __int64 auiUnknown);
}

namespace NVFlex
{
	bool IsEnabled();
}

void RegisterBSAsFromPluginFile();

class BSSystemUtility
{
public:
	static BSSystemUtility& QInstance();
};

class BSGameDataSystemUtility
{
public:
	static BSGameDataSystemUtility& QInstance();
	static unsigned int GetCCFileCount();
	static const char* GetCCFile(unsigned int auiIndex);

	unsigned char unk000[0x6b0];                                    // 000
	BSTArray<BSFixedString, BSTArrayHeapAllocator> ArchiveNamesA;   // 6B0
};

class TESDataHandler
{
public:
	static void RegisterBaseArchivesForFile(const char* apFileName);

	// Listens for archives being registered while the game registers its archives.
	struct ArchiveRegistrationListener
	{
		virtual int ProcessEvent(const void* apEvent, void* apSource);
	};
};

class BSThread
{
public:
	enum StackSize : int
	{
	};

	BSThread();
	virtual ~BSThread();
	virtual unsigned int ThreadProc();

	bool Initialize(StackSize aeStackSize, const char* apName);

	void* unk08;   // 08
	void* unk10;   // 10
	void* unk18;   // 18
	void* unk20;   // 20
	void* unk28;   // 28
	void* unk30;   // 30
	void* unk38;   // 38
	void* unk40;   // 40
	void* unk48;   // 48
};

namespace
{
	// The thread that starts the script virtual machine while the game loads.
	class VMInitThread : public BSThread
	{
	public:
		void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
		void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

		VMInitThread() { hDoneEvent = CreateEventA(0, FALSE, FALSE, 0); }
		virtual ~VMInitThread();
		virtual unsigned int ThreadProc();

		HANDLE hDoneEvent;   // 50
	};
}

extern SettingT<INISettingCollection> bInvalidateOlderFiles;
extern SettingT<INISettingCollection> sResourcePrefixList;

// archive and file list settings whose names are not in the symbol map (their string values)
extern const char* DAT_14378e6c0;
extern const char* DAT_14378e6f0;
extern const char* DAT_14378e708;
extern const char* DAT_14378e738;
extern const char* DAT_14378e750;
extern const char* DAT_14378e768;
extern const char* DAT_14378e780;

extern bool DAT_14378f310;              // the VM init thread still has to be started
extern VMInitThread* DAT_145aa4280;     // the VM init thread


inline BSFixedString* begin(BSTArray<BSFixedString, BSTArrayHeapAllocator>& arArray)
{
	BSFixedString* pItem = 0;
	if (arArray.size)
		pItem = static_cast<BSFixedString*>(arArray.data);
	return pItem;
}
inline BSFixedString* end(BSTArray<BSFixedString, BSTArrayHeapAllocator>& arArray)
{
	if (!arArray.size)
		return 0;
	return static_cast<BSFixedString*>(arArray.data) + arArray.size;
}

void FUN_141b7d9d0(const char* apList, void* apUnknown1, void* apUnknown2);
void FUN_141b7da00(const char* apList, void* apUnknown1, void* apUnknown2);
void FUN_141b714c0(TESDataHandler::ArchiveRegistrationListener* apListener);
void FUN_141b714e0(TESDataHandler::ArchiveRegistrationListener* apListener);
void FUN_141b0e360(MemoryManager* apManager, bool abUnknown);   // MemoryManager::CleanCompactingStore

namespace
{
	// src: PC_PDB_2019 0x140d3f290
	void Main_RegisterResourceArchives()
	{
		FUN_141b7d9d0(DAT_14378e6f0, 0, 0);
		FUN_141b7d9d0(DAT_14378e738, 0, 0);
		FUN_141b7da00(DAT_14378e6c0, 0, 0);
		FUN_141b7da00(DAT_14378e708, 0, 0);

		{
			TESDataHandler::ArchiveRegistrationListener registrationListener;
			FUN_141b714c0(&registrationListener);

			BSSystemUtility::QInstance();
			BSGameDataSystemUtility& rUtility = BSGameDataSystemUtility::QInstance();
			for (BSFixedString& rName : rUtility.ArchiveNamesA)
				BSResource::RegisterArchive2(rName.QString(), 0, 0);

			for (unsigned int i = 0; i < BSGameDataSystemUtility::GetCCFileCount(); ++i)
			{
				const char* pFile = BSGameDataSystemUtility::GetCCFile(i);
				BSStringT<char, 260, FixedLengthMemoryManagementPol> dataName;
				dataName.Set(pFile, 0);
				dataName.MakeLowerCase();
				if (BSResource::Exists(dataName.c_str(), 0))
					TESDataHandler::RegisterBaseArchivesForFile(pFile);
			}

			FUN_141b714e0(&registrationListener);
		}

		RegisterBSAsFromPluginFile();
		BSStaticTriShapeDB::RegisterList(DAT_14378e768);
		BGSCombinedCellGeometryDB::RegisterResourceIndexList(DAT_14378e780, 0);
		if (NVFlex::IsEnabled())
			BSResource::RegisterArchive("Fallout4 - Nvflex.ba2", 0, 0);

		if (bInvalidateOlderFiles.uValue.b)
		{
			const char* pPrefixList = sResourcePrefixList.uValue.str;
			if (pPrefixList && *pPrefixList)
				BSResource::RegisterPrefixList(pPrefixList, "data\\", 0);
			else
				BSResource::RegisterPrefix("data\\", "data\\", 0);
		}
		else
		{
			const char* pPrefixList = DAT_14378e750;
			if (pPrefixList && *pPrefixList)
				BSResource::RegisterPrefixList(pPrefixList, "data\\", 0);
		}

		if (DAT_14378f310)
		{
			DAT_145aa4280 = new VMInitThread;
			DAT_145aa4280->Initialize(static_cast<BSThread::StackSize>(0x10000), "VMInitThread");
			DAT_14378f310 = false;
		}

		FUN_141b0e360(&MemoryManager::Instance(), false);

	}
}
}   // namespace f4m_140d3f290
