#include "f4_common.h"

// Placement new is used only to run a constructor on a pre-existing global object.
inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

// A BSFixedString is a single pointer to the interned, reference-counted text.
class BSFixedString {
public:
    const char* text;
    __declspec(nothrow) BSFixedString(const char* s);
    __declspec(nothrow) BSFixedString& operator=(const char* s);
};

int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

extern "C" {
extern BSFixedString DAT_1458d4170;
extern int DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern char DAT_142b57d10;
int FUN_142936bcc(char* registry);
BSFixedString& FUN_141b41ed0(BSFixedString& target, const BSFixedString& source);
}

// The argument supplied to the message generator: a pointer to a holder whose
// first field points at the structure holding the maximum chain length.
struct ChainSettings {
    unsigned int maxChainLength;
};
struct MessageFunctor {
    ChainSettings* settings;
};

// src: RTTI owner ?$CachedErrorMessageImpl@V<lambda_7e875a23bccc241edab49fff33e92007>@@@Internal@BSScript,
// virtual function slot 1 (GetErrorMessage).
namespace BSScript {
namespace Internal {

struct CachedErrorMessageImpl_lambda7e875a23 {
    void* vtable;
    MessageFunctor* functor;
    BSFixedString cachedMessage;

    BSFixedString& GetErrorMessage(BSFixedString& result);
};

BSFixedString& CachedErrorMessageImpl_lambda7e875a23::GetErrorMessage(BSFixedString& result)
{
    const int guard = DAT_1458d4178;
    if ((guard & 1) == 0) {
        DAT_1458d4178 = guard | 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }

    if (cachedMessage.text == DAT_1458d4170.text) {
        char formatted[1024];
        FormatTextBuffer(formatted, sizeof(formatted),
                         "Limiting max chain length to %u - %u is too large",
                         128u, functor->settings->maxChainLength);
        cachedMessage = formatted;
    }

    return FUN_141b41ed0(result, cachedMessage);
}

} // namespace Internal
} // namespace BSScript
