// src/f4staging/f4blk_142130000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x142135640
namespace f4m_142135640 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* ptr); // +0x60
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

class String {
public:
    struct DataDesc {
        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];

        void Release() {
            if (_InterlockedDecrement(&RefCount) == 0)
                DAT_146577eb0->Free(this);
        }
    };

    union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    ~String() {
        DataDesc* d = reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(3));
        d->Release();
    }
};

class StringDH : public String {
private:
    void CopyConstructHelper(const String& src, MemoryHeap* pheap);

public:
    MemoryHeap* pHeap;

    StringDH(const String& src, MemoryHeap* pheap) {
        CopyConstructHelper(src, pheap);
    }

    StringDH(const StringDH& src) {
        CopyConstructHelper(src, src.pHeap);
    }
};

template <class T, int SID>
struct AllocatorDH {};

struct ArrayDefaultPolicy {};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
    const void* pHeap;

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

    void PushBack(const T& val) {
        ResizeNoConstruct(pHeap, Size + 1);
        new (Data + Size - 1) T(val);
    }
};

namespace GFx {

class MovieDataDef {
public:
    struct FrameLabelInfo {
        StringDH Name;
        unsigned int Frame;

        FrameLabelInfo(const String& name, MemoryHeap* pheap, unsigned int frame)
            : Name(name, pheap), Frame(frame) {}
    };

    char pad00[8];
    MemoryHeap* pHeap; // +8
    char pad10[8];
    ArrayDataBase<FrameLabelInfo, AllocatorDH<FrameLabelInfo, 2>, ArrayDefaultPolicy> Labels; // +0x18

    void AddFrameName_142135640(const String& name, unsigned int frame);
};

void MovieDataDef::AddFrameName_142135640(const String& name, unsigned int frame) {
    FrameLabelInfo info(name, pHeap, frame);
    Labels.PushBack(info);
}

}
}
}   // namespace f4m_142135640
