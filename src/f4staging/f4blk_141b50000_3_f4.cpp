// src/f4staging/f4blk_141b50000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x141b53f00
namespace f4m_141b53f00 {
extern void (*DAT_145be80a8)(); // the per-thread start callback, if any

class BSEventFlag
{
public:
	BSEventFlag() { hEvent = CreateEventA(NULL, FALSE, FALSE, NULL); }
	~BSEventFlag() { CloseHandle(hEvent); }

	HANDLE hEvent;
};

class BSSemaphore
{
public:
	void Wait() { WaitForSingleObject(hSemaphore, INFINITE); }

	HANDLE hSemaphore;
};

namespace BSSystemFileStreamer
{
	BSEventFlag* SetThreadEventFlag(BSEventFlag* apFlag);
	void WaitInactive(unsigned int auiTimeout);
}

class BSThread
{
public:
	virtual ~BSThread();
	virtual unsigned int ThreadProc() = 0;

	char pad08[0x50 - 0x8];
};

namespace BSJobs
{
	class JobThread : public BSThread
	{
	private:
		virtual unsigned int ThreadProc();
		void RunJob();

		char pad050[0xa50 - 0x50];
		BSSemaphore* pSemaphore;
		char pada58[0xa74 - 0xa58];
		volatile bool bShutDown;
	};

	// src: PC_PDB_2019 0x141b53f00 (BSSystem/BSJobs.cpp)
	unsigned int JobThread::ThreadProc()
	{
		if (DAT_145be80a8)
			DAT_145be80a8();
		BSEventFlag ioEventFlag;
		BSSystemFileStreamer::SetThreadEventFlag(&ioEventFlag);
		while (!bShutDown)
		{
			pSemaphore->Wait();
			if (!bShutDown)
				RunJob();
		}
		BSSystemFileStreamer::WaitInactive(0xffffffff);
		return 0;
	}
}
}   // namespace f4m_141b53f00
