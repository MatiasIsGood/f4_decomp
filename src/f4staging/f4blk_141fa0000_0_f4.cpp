// src/f4staging/f4blk_141fa0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fa0240
namespace f4m_141fa0240 {
class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    uint64_t unk08;
};

class hkaFootstepAnalysisInfo : public hkReferencedObject {
public:
    virtual ~hkaFootstepAnalysisInfo();

    hkPodArray<char> m_name;
    hkPodArray<char> m_nameStrike;
    hkPodArray<char> m_nameLift;
    hkPodArray<char> m_nameLock;
    hkPodArray<char> m_nameUnlock;
    hkPodArray<float> m_minPos;
    hkPodArray<float> m_maxPos;
    hkPodArray<float> m_minVel;
    hkPodArray<float> m_maxVel;
    hkPodArray<float> m_allBonesDown;
    hkPodArray<float> m_anyBonesDown;
};

// src: PC_PDB_2019 0x141fa0240
hkaFootstepAnalysisInfo::~hkaFootstepAnalysisInfo() {
}
}   // namespace f4m_141fa0240

// @f4 0x141fa0850
namespace f4m_141fa0850 {
class hkaFootstepAnalysisInfo : public hkReferencedObject
{
public:
    hkaFootstepAnalysisInfo(int numFrames, float duration, float posTol, float velTol, char const* name,
                            char const* nameStrike, char const* nameLift, char const* nameLock,
                            char const* nameUnlock);

    hkArray<char, hkContainerHeapAllocator> m_name;
    hkArray<char, hkContainerHeapAllocator> m_nameStrike;
    hkArray<char, hkContainerHeapAllocator> m_nameLift;
    hkArray<char, hkContainerHeapAllocator> m_nameLock;
    hkArray<char, hkContainerHeapAllocator> m_nameUnlock;
    hkArray<float, hkContainerHeapAllocator> m_minPos;
    hkArray<float, hkContainerHeapAllocator> m_maxPos;
    hkArray<float, hkContainerHeapAllocator> m_minVel;
    hkArray<float, hkContainerHeapAllocator> m_maxVel;
    hkArray<float, hkContainerHeapAllocator> m_allBonesDown;
    hkArray<float, hkContainerHeapAllocator> m_anyBonesDown;
    float m_posTol;
    float m_velTol;
    float m_duration;
};

class hkaFootstepAnalysisInfoContainer : public hkReferencedObject
{
public:
    hkaFootstepAnalysisInfo* newPreviewInfo(int numFrames, float duration, float posTol, float velTol,
                                            char const* name, char const* nameStrike, char const* nameLift,
                                            char const* nameLock, char const* nameUnlock);

    hkArray<hkRefPtr<hkaFootstepAnalysisInfo>, hkContainerHeapAllocator> m_previewInfo;
};

// src: PC_PDB_2019 0x141fa0850
hkaFootstepAnalysisInfo* hkaFootstepAnalysisInfoContainer::newPreviewInfo(
    int numFrames, float duration, float posTol, float velTol, char const* name, char const* nameStrike,
    char const* nameLift, char const* nameLock, char const* nameUnlock)
{
    hkRefPtr<hkaFootstepAnalysisInfo> info = new hkaFootstepAnalysisInfo(
        numFrames, duration, posTol, velTol, name, nameStrike, nameLift, nameLock, nameUnlock);
    m_previewInfo.pushBack(info);
    info->removeReference();
    return m_previewInfo[m_previewInfo.getSize() - 1];
}
}   // namespace f4m_141fa0850
