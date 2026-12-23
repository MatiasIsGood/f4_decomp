#include "f4_common.h"
inline void* operator new(size_t, void* aPlace) { return aPlace; }
inline void operator delete(void*, void*) {}

// Marker object created once and registered.  src: string "MinutemenMarker".
struct _FUN_141b42740 {
    __declspec(nothrow) _FUN_141b42740(const char* name);
    const char* name;
};

extern "C" {
extern _FUN_141b42740 DAT_145a61970;
extern int DAT_145a61978;
extern char DAT_142bc9190;
__declspec(nothrow) void FUN_142936bcc(char* aRegistry);
}

_FUN_141b42740& GetMinutemenMarker()
{
    const int guard = DAT_145a61978;
    if ((guard & 1) == 0) {
        DAT_145a61978 = guard | 1;
        new (&DAT_145a61970) _FUN_141b42740("MinutemenMarker");
        FUN_142936bcc(&DAT_142bc9190);
    }
    return DAT_145a61970;
}
