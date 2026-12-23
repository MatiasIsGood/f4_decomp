#include "f4_common.h"
#include <stdlib.h>
#include <new>
// src: PC_PDB_2019 0x142a9cfd0
class BSFixedString { public: BSFixedString(const char*) throw(); ~BSFixedString() throw(); };
class BSEventFlag;
namespace BSJobs { class JobList { public:
  JobList(const BSFixedString&, unsigned char, unsigned int, unsigned int, unsigned int, bool, ::BSEventFlag*, bool) throw();
  ~JobList() throw(); }; }
extern "C" char DAT_145a73618[];
extern "C" void DAT_142bd84c0(void);

void FUN_142a9cfd0(void)
{
    BSJobs::JobList* p = (BSJobs::JobList*)DAT_145a73618;
    p->BSJobs::JobList::JobList(BSFixedString("LoadGameJobList"), (unsigned char)1, 1u, 1u, 0u, false, (::BSEventFlag*)0, false);
    atexit(DAT_142bd84c0);
}
