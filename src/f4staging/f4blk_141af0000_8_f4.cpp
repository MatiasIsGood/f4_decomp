// src/f4staging/f4blk_141af0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141af8b10
namespace f4m_141af8b10 {
namespace BSResource {
class StreamBase {
public:
    virtual ~StreamBase();

    void DecRef()
    {
        const long referenceStep = 0x1000;
        long observed = flags;
        long previous;
        long remaining;
        do {
            previous = observed;
            remaining = previous - referenceStep;
            observed = _InterlockedCompareExchange(&flags, remaining, previous);
        } while (observed != previous);
        if ((remaining & ~(referenceStep - 1)) == 0)
            delete this;
    }

private:
    unsigned int totalSize;
    volatile long flags;
};

class AsyncStream : public StreamBase {};
}

struct BSTSmartPointerIntrusiveRefCount {
    static void Release(BSResource::StreamBase* stream) { stream->DecRef(); }
};

template <class T, class RefCountPolicy> class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (pointer)
            RefCountPolicy::Release(pointer);
    }

private:
    T* pointer;
};

class BSAudioDataSrcBase {
public:
    virtual ~BSAudioDataSrcBase() {}
    virtual unsigned int GetDurationMS() const = 0;
    virtual unsigned int GetDecayMS() const = 0;
    virtual bool IsStreaming() const = 0;

private:
    unsigned char state[8];
};

class BSXAudio2DataSrc;

template <class T> class BSAudioDataSrc : public BSAudioDataSrcBase {
public:
    virtual ~BSAudioDataSrc();

private:
    BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> stream;
};

// src: PC_PDB_2019 0x141af8b10
template <> BSAudioDataSrc<BSXAudio2DataSrc>::~BSAudioDataSrc() {}
}   // namespace f4m_141af8b10
