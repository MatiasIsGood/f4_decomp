// src/f4staging/f4blk_1425f0000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1425f8900
namespace f4m_1425f8900 {
// src: MSVC 2012 <thread> std::this_thread::sleep_until

struct xtime {
    long long sec;
    long nsec;
};

extern "C" {
__declspec(dllimport) int __cdecl xtime_get(xtime*, int);
__declspec(dllimport) long __cdecl _Xtime_diff_to_millis2(const xtime*, const xtime*);
__declspec(dllimport) void __cdecl _Thrd_sleep(const xtime*);
}

namespace Concurrency {
namespace details {
struct _CurrentScheduler {
    __declspec(dllimport) static unsigned int __cdecl _Id();
};
}
__declspec(dllimport) void __cdecl wait(unsigned int);
}

void FUN_1425f8900(const xtime* abs_time) {
    if (Concurrency::details::_CurrentScheduler::_Id() != (unsigned int)-1) {
        xtime now;
        xtime_get(&now, 1);
        Concurrency::wait(_Xtime_diff_to_millis2(abs_time, &now));
        return;
    }
    _Thrd_sleep(abs_time);
}
}   // namespace f4m_1425f8900
