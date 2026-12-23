// src/f4staging/f4blk_141880000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <Windows.h>

// @f4 0x14188e630
namespace f4m_14188e630 {
class hkaSkeleton;
class hkbGeneratorPartitionInfo;

class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  };
  struct Tracks {
    int m_numBytes, m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  bool m_deleteTracks;

  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  struct Track {
    TrackHeader* m_header;
    char* m_data;
  };
  Track getTrack(int id) const {
    TrackHeader* header = &(m_tracks->m_trackHeaders[id]);
    char* data = reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[id].m_dataOffset;
    Track t = {header, data};
    return t;
  }
  int getNumPoseLocal() const {
    if (m_tracks->m_numTracks > 2) return m_tracks->m_trackHeaders[2].m_numData;
    return 0;
  }
  int getNumBoneWeights() const {
    if (m_tracks->m_numTracks > 2) return m_tracks->m_trackHeaders[2].m_numData + 1;
    return 0;
  }
  const hkQsTransformf* getPoseLocal() const { return reinterpret_cast<const hkQsTransformf*>(getTrack(2).m_data); }
  const float* getBoneWeights() const {
    return reinterpret_cast<const float*>(getPoseLocal() + m_tracks->m_trackHeaders[2].m_numData);
  }
  const hkbGeneratorPartitionInfo& getPartitionInfo() const {
    return *reinterpret_cast<const hkbGeneratorPartitionInfo*>(reinterpret_cast<const char*>(getPoseLocal()) + getTrack(2).m_header->m_numData * sizeof(hkQsTransformf) + ((getNumBoneWeights() + 3) & ~3) * sizeof(float));
  }
  hkQsTransformf* accessPoseLocal() { return reinterpret_cast<hkQsTransformf*>(getTrack(2).m_data); }
  float* accessBoneWeights() {
    Track t = getTrack(2);
    return reinterpret_cast<float*>(reinterpret_cast<hkQsTransformf*>(t.m_data) + t.m_header->m_numData);
  }
  hkbGeneratorPartitionInfo& accessPartitionInfo() {
    return *reinterpret_cast<hkbGeneratorPartitionInfo*>(reinterpret_cast<char*>(accessPoseLocal()) + ((getTrack(2).m_header->m_numData + 1 + 3) & ~3) * sizeof(float) + m_tracks->m_trackHeaders[2].m_numData * sizeof(hkQsTransformf));
  }
};

class hkbGeneratorOutputUtils {
public:
  static void blendPose(const hkaSkeleton* skeleton, const hkQsTransformf* childPose, const float* childBoneWeights,
                        const hkbGeneratorPartitionInfo& childPartitionInfo, int childNumPoseLocal, float weight,
                        hkQsTransformf* poseOut, float* boneWeights, const hkbGeneratorPartitionInfo& partitionInfoOut);
private:
  static void blendOutput(const hkaSkeleton* skeleton, const hkbGeneratorOutput& childOutput, float weight, hkbGeneratorOutput& output);
};

// src: PC_PDB_2019 0x14188e630
void hkbGeneratorOutputUtils::blendOutput(const hkaSkeleton* skeleton, const hkbGeneratorOutput& childOutput, float weight, hkbGeneratorOutput& output)
{
  if (childOutput.hasTrack(2) && output.hasTrack(2)) {
    blendPose(skeleton, childOutput.getPoseLocal(), childOutput.getBoneWeights(), childOutput.getPartitionInfo(),
              childOutput.getNumPoseLocal(), weight, output.accessPoseLocal(), output.accessBoneWeights(), output.accessPartitionInfo());
  }
}
}   // namespace f4m_14188e630

// @f4 0x14188e770
namespace f4m_14188e770 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_14188e770 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* FUN_141506f20(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return FUN_141506f20(numBytes);
    }
};

extern DWORD DAT_145b02960;  // TLS slot of the memory router  src: reasoned

void* FUN_14188e770(int count)
{
    hkLifoAllocator_14188e770* stack = (hkLifoAllocator_14188e770*)TlsGetValue(DAT_145b02960);
    return stack->fastBlockAlloc(count);
}
}   // namespace f4m_14188e770

// @f4 0x14188e7c0
namespace f4m_14188e7c0 {
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

template <typename T> void hkDeallocateStack(T* ptr, int n);

class hkLifoAllocator
{
public:
    char pad[0x10];
    int slabSize;               // 0x10
    int pad14;
    char* current;              // 0x18
    char* end;                  // 0x20
    char* firstNonLifoEnd;      // 0x28

    template <typename T> friend void hkDeallocateStack(T* ptr, int n);

protected:
    void slowBlockFree(void* block, int numBytes);
};

// src: PC_PDB_2019 0x14188e7c0
template <typename T> void hkDeallocateStack(T* ptr, int n)
{
    int bytes = (n * (int)sizeof(T) + 127) & 0xffffff80;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
    int aligned = (bytes + 15) & 0xfffffff0;
    if (bytes > allocator->slabSize || (char*)ptr + aligned != allocator->current || allocator->firstNonLifoEnd == (char*)ptr)
        allocator->slowBlockFree(ptr, aligned);
    else
        allocator->current = (char*)ptr;
}

template void hkDeallocateStack<signed char>(signed char* ptr, int n);
}   // namespace f4m_14188e7c0

// @f4 0x14188e8a0
namespace f4m_14188e8a0 {
extern DWORD DAT_145b02960;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }

};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};
// src: PC_PDB_2019 0x14188e8a0
template <>
hkLocalBuffer<signed char>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int numBytes = (capacity * static_cast<int>(sizeof(signed char)) + 127) & ~127;
    m_data = reinterpret_cast<signed char*>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace f4m_14188e8a0

// @f4 0x14188e910
namespace f4m_14188e910 {
// Release the buffer held by a hkLocalBuffer back to the per-thread LIFO allocator. The
// allocator's fast path is inlined here: a block that exactly completes the region already
// marked as freed, and that is not the block still handed out, simply becomes the new tail of
// the freed region; every other block goes to the out-of-line slow path.
// src: PC_PDB_2019 0x14188e910

template<class T>
class hkFixedArray {
public:
    T* m_data;
    int m_size;
};

class hkLifoAllocator {
public:
    void* vtbl;
    void* unk08;
    int m_maxSize;
    void* m_lastFreedBlock;
    void* unk20;
    void* m_lastAllocedBlock;
};

// hkLifoAllocator::slowBlockFree is protected, so this toolchain mangles it under a name the
// symbol map does not bind; it is called through its placeholder name.
extern void FUN_141507190(hkLifoAllocator* pAllocator, void* pBlock, unsigned int iSize);

extern unsigned int DAT_145b02960;

template<class T>
class hkLocalBuffer : public hkFixedArray<T> {
};

extern "C" void FUN_14188e910(hkLocalBuffer<signed char>* pBuffer) {
    signed char* pData = pBuffer->m_data;
    const int iSize = (pBuffer->m_size + 0x7F) & ~0x7F;
    hkLifoAllocator* pAllocator = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    const int iAligned = (iSize + 0x0F) & ~0x0F;

    if (iSize <= pAllocator->m_maxSize &&
        reinterpret_cast<char*>(pData) + iAligned == pAllocator->m_lastFreedBlock &&
        pAllocator->m_lastAllocedBlock != pData) {
        pAllocator->m_lastFreedBlock = pData;
    } else {
        FUN_141507190(pAllocator, pData, iAligned);
    }
}
}   // namespace f4m_14188e910
