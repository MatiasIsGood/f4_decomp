// src/f4staging/f4blk_142410000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdio.h>

// @f4 0x14241c060
namespace f4m_14241c060 {
extern "C" const void* const DAT_142d274a0[];
extern "C" const void* const DAT_142f1a690[];

namespace Scaleform {
class String {
    uintptr_t heapAndData;

public:
    explicit String(const char* value);
    ~String();
};

class RefCountImplCore {
protected:
    const void* const* vtable;
    volatile long refCount;

    explicit RefCountImplCore(const void* const* derivedDispatch) : vtable(DAT_142d274a0), refCount(1)
    {
        vtable = derivedDispatch;
    }
    ~RefCountImplCore();
};

class FILEFile : public RefCountImplCore {
    String fileName;
    bool opened;
    FILE* stream;
    int openFlags;
    int errorCode;
    int lastOperation;

    void init();

public:
    FILEFile(const char* path, int flags, int mode);
};

// src: reasoned; initializes the file object, copies the path, then opens the stream.
FILEFile::FILEFile(const char* path, int flags, int)
    : RefCountImplCore(DAT_142f1a690), fileName(path)
{
    openFlags = flags;
    init();
}
}
}   // namespace f4m_14241c060
