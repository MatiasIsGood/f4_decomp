#include "f4_common.h"
inline void* operator new(size_t, void* aPlace) { return aPlace; }
inline void operator delete(void*, void*) {}

// Lazily-named animation event.  src: string "IMovementSetSprinting"
struct BSFixedString {
    __declspec(nothrow) BSFixedString(const char* text);
};

extern "C" {
extern BSFixedString DAT_145ad3030;
extern int DAT_145ad3038;
extern char DAT_142be5170;
__declspec(nothrow) void FUN_142936bcc(char* aRegistry);
}

struct MovementListener {
    virtual void onUnused0() = 0;
    virtual void onUnused1() = 0;
    virtual void onEvent(BSFixedString& aName) = 0;
};

void FUN_140f2c5d0(MovementListener* self)
{
    const int guard = DAT_145ad3038;
    if ((guard & 1) == 0) {
        DAT_145ad3038 = guard | 1;
        new (&DAT_145ad3030) BSFixedString("IMovementSetSprinting");
        FUN_142936bcc(&DAT_142be5170);
    }
    self->onEvent(DAT_145ad3030);
}