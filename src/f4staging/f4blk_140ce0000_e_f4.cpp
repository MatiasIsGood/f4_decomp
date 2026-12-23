// src/f4staging/f4blk_140ce0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140cee030
namespace f4m_140cee030 {
class MemoryManager
{
public:
	void Deallocate(void* apMemory, bool abAligned);
	static MemoryManager& GetSingleton();

protected:
	static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (DAT_1438cce00 != 2)
		UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
	return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T* begin() { return !size ? 0 : static_cast<T*>(this->data); }
	T* end() { return !size ? 0 : static_cast<T*>(this->data) + size; }
	T* rbegin() { return !size ? 0 : static_cast<T*>(this->data) + (size - 1); }
	T* rend() { return !size ? 0 : static_cast<T*>(this->data) - 1; }

	void clear()
	{
		if (this->data)
		{
			Allocator::Deallocate();
			size = 0;
		}
	}
};

class BGSSaveLoadFileEntry
{
public:
	~BGSSaveLoadFileEntry();
	bool IsQuicksave();

	static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

	char* pFileName;
};

namespace BSJobs
{
	class JobList
	{
	public:
		void AddJob(void (*apFunction)(void*), void* apData, const char* apName);
		void Submit(JobList* apParent, bool abWait);
		bool TryWait();
		void FUN_141b50560();
		void Reset() { FUN_141b50560(); }
	};
}

extern BSJobs::JobList DAT_145a73618;

class BGSSaveLoadManager;

namespace LoadGameJob
{
	void JobFn(void* apData);

	struct Data
	{
		Data(BGSSaveLoadManager* apManager, const char* apFileName) : pManager(apManager), pFileName(apFileName), iDeviceID(-1), uiFlags(0), bUnk38(false), bUnk39(true), bLoaded(false) {}

		BGSSaveLoadManager* pManager;
		const char* pFileName;
		int iDeviceID;
		unsigned int uiFlags;
		bool bUnk38;
		bool bUnk39;
		bool bLoaded;
	};
}

class Main
{
public:
	static void ProcessWindowsMessages();
};

class SaveLoadMessageTypeEvent
{
public:
	SaveLoadMessageTypeEvent(int aiType, bool abValue) : iType(aiType), bValue(abValue) {}

	int iType;
	bool bValue;
};

template <class Event>
class BSTEventSource
{
public:
	void Notify(const Event& arEvent);
};

class BSTGlobalEvent
{
public:
	template <class Event>
	class EventSource
	{
	public:
		EventSource(void* apList);

		uint64_t unk00;
		uint64_t unk08;
		BSTEventSource<Event> Source;
	};

	uint64_t unk00;
	uint64_t unk08;
	char EventSourceList[0x10];
};

extern BSTGlobalEvent* DAT_1458cec18;
extern BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>* DAT_145a642f0;
extern char DAT_145a64390[];

class BGSSaveLoadManager
{
public:
	virtual ~BGSSaveLoadManager();

	void BuildSaveGameList(unsigned __int64 auiPlayerID);
	bool Quickload();

	__forceinline bool LoadQuicksave()
	{
		for (BGSSaveLoadFileEntry** it = SaveGameListA.rbegin(); it != SaveGameListA.rend(); --it)
		{
			if ((*it)->IsQuicksave())
			{
				const char* fileName = (*it)->pFileName;
				if (fileName && *fileName)
				{
					LoadGameJob::Data job(this, fileName);
					DAT_145a73618.AddJob(LoadGameJob::JobFn, &job, 0);
					DAT_145a73618.Submit(0, false);
					while (!DAT_145a73618.TryWait())
						Main::ProcessWindowsMessages();
					DAT_145a73618.Reset();
					if (job.bLoaded)
						return true;
				}
				break;
			}
		}
		return false;
	}


	BSTArray<BGSSaveLoadFileEntry*> SaveGameListA;
	bool bIsSaveListBuilt;
	unsigned int iSaveGameCount;
	char pad28[0xa8];
	unsigned __int64 CurrentPlayerID;
};

// src: PC_PDB_2019 0x140cee030
bool BGSSaveLoadManager::Quickload()
{
	BuildSaveGameList(CurrentPlayerID);
	bool loaded = LoadQuicksave();
	if (!loaded)
	{
		SaveLoadMessageTypeEvent event(5, true);
		if (!DAT_145a642f0)
			DAT_145a642f0 = new (DAT_145a64390) BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>(DAT_1458cec18->EventSourceList);
		DAT_145a642f0->Source.Notify(event);
	}
	for (BGSSaveLoadFileEntry* entry : SaveGameListA)
		delete entry;
	SaveGameListA.clear();
	bIsSaveListBuilt = false;
	iSaveGameCount = 0;
	return loaded;
}
}   // namespace f4m_140cee030

// @f4 0x140cee660
namespace f4m_140cee660 {
typedef void *HANDLE;
static const unsigned MAX_PATH = 260;
struct FILETIME {
  unsigned long low, high;
};
struct WIN32_FIND_DATAA {
  unsigned long dwFileAttributes;
  FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime;
  unsigned long nFileSizeHigh, nFileSizeLow, dwReserved0, dwReserved1;
  char cFileName[260], cAlternateFileName[14];
};
extern "C" __declspec(dllimport) HANDLE __stdcall
FindFirstFileA(const char *, WIN32_FIND_DATAA *);
extern "C" __declspec(dllimport) int __stdcall FindClose(HANDLE);
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryA(const char *,
                                                                void *);
extern "C" __declspec(dllimport) int __stdcall
FindNextFileA(HANDLE, WIN32_FIND_DATAA *);
extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char *);

extern char DAT_145edb640[];
extern const char *DAT_1436d5168;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern unsigned DAT_142e0f0b0, DAT_142e0f0b4;
extern int FUN_1400431d0(char *, size_t, const char *, ...);
extern void FUN_141b0f450(char *, unsigned *);
class MemoryManager;
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
class MemoryManager {
public:
  static MemoryManager *GetSingleton() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
  }
};
class NiFile {
public:
  enum OpenMode { ReadOnly, WriteOnly };
};
class BSFile {
public:
  BSFile(const char *, NiFile::OpenMode, size_t, bool);
  virtual ~BSFile();
  virtual char *GetBuffer();
  virtual void SeekRelative(__int64);
  virtual size_t GetPosition() const;
  virtual void GetBufferInfo(void *);
  virtual size_t ReadData(void *, size_t);
  virtual size_t WriteData(const void *, size_t);
  virtual void Seek(__int64, int);
  virtual size_t GetFileSize() const;
  virtual bool Open(bool, bool);
  size_t position;
  char fileState[0x1a0];
  static void *operator new(size_t size) {
    return FUN_141b0efd0(MemoryManager::GetSingleton(), size, 0, false);
  }
  size_t Read(void *buffer, size_t size) {
    size_t n = ReadData(buffer, size);
    position += n;
    return n;
  }
  size_t Write(const void *buffer, size_t size) {
    size_t n = WriteData(buffer, size);
    position += n;
    return n;
  }
};
class BGSSaveLoadManager {
public:
  void ConvertSaveGames();
};

// src: PC_PDB_2019 0x140cee660
void BGSSaveLoadManager::ConvertSaveGames() {
  WIN32_FIND_DATAA data;
  char psavesDirectory[MAX_PATH], searchPath[MAX_PATH];
  strcpy_s(psavesDirectory, DAT_145edb640);
  strcat_s(psavesDirectory, DAT_1436d5168);
  CreateDirectoryA(psavesDirectory, 0);
  strcpy_s(searchPath, "XBoxSaves\\*");
  strcat_s(searchPath, ".fos");
  HANDLE files = FindFirstFileA(searchPath, &data);
  if (files != reinterpret_cast<HANDLE>(-1)) {
    do {
      if (data.nFileSizeLow) {
        char poldSavePath[MAX_PATH], pnewSavePath[MAX_PATH];
        FUN_1400431d0(poldSavePath, sizeof(poldSavePath), "XBoxSaves\\%s",
                      data.cFileName);
        BSFile *input =
            new BSFile(poldSavePath, NiFile::ReadOnly, 0x200000, false);
        input->Open(false, false);
        FUN_1400431d0(pnewSavePath, sizeof(pnewSavePath), "%s%s",
                      psavesDirectory, data.cFileName);
        size_t length = strlen(pnewSavePath);
        strcpy_s(pnewSavePath + length - 4, sizeof(pnewSavePath) + 4 - length,
                 ".fos");
        BSFile *output =
            new BSFile(pnewSavePath, NiFile::WriteOnly, 0x200000, false);
        output->Open(false, false);
        void *buffer =
            FUN_141b0efd0(MemoryManager::GetSingleton(), 0xaa000, 0, false);
        size_t remaining = data.nFileSizeLow;
        input->Seek(0xd000, DAT_142e0f0b0);
        remaining -= 0xd000;
        bool first = true;
        while (remaining) {
          unsigned bytes = 0xaa000;
          if (first)
            bytes -= 0x1000;
          size_t n = input->Read(buffer, bytes);
          if (n)
            output->Write(buffer, n);
          unsigned skip = first ? 0x4000 : 0x2000;
          input->Seek(skip, DAT_142e0f0b4);
          remaining -= n + skip;
          first = false;
        }
        delete output;
        delete input;
        FUN_141b0f2e0(MemoryManager::GetSingleton(), buffer, false);
        DeleteFileA(poldSavePath);
      }
    } while (FindNextFileA(files, &data));
    FindClose(files);
  }
}
}   // namespace f4m_140cee660
