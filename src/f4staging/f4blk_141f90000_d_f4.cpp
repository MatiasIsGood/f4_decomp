// src/f4staging/f4blk_141f90000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f9dbb0
namespace f4m_141f9dbb0 {
// src: PC_PDB_2019 0x141f9dbb0
extern unsigned long DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); virtual void* blockAlloc(int); };
struct hkMemoryRouter { char state[0x58]; hkMemoryAllocator* heap; };
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void getClass();
    virtual void getStatistics();
    virtual void deleteThis();
    union { volatile long references; struct { unsigned short count, allocatedSize; }; };
    void removeReference() {
        if (!allocatedSize) return;
        long before,after;
        do {
            before=references;
            union PackedCount { long word; struct { unsigned count : 16; unsigned allocation : 16; }; } next;
            next.word = before;
            --next.count;
            after = next.word;
        } while (_InterlockedCompareExchange(&references,after,before)!=before);
        if (!static_cast<unsigned short>(after)) deleteThis();
    }
};
class hkaAnimatedReferenceFrame : public hkReferencedObject {
public: enum hkaReferenceFrameTypeEnum { Default=1,Angular=2 };
};
class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame {
    char frameState[80];
public:
    struct MotionExtractionOptions {
        const void* transforms; int transformCount; float duration;
        int samples; bool allowUpDown,allowFrontBack,allowRightLeft,allowTurning;
        __m128 up,forward;
    };
    hkaDefaultAnimatedReferenceFrame(const MotionExtractionOptions&,hkaReferenceFrameTypeEnum);
};
class hkaAngularReferenceFrame : public hkaDefaultAnimatedReferenceFrame {
    float topAngle,radius;
    void initialize(const hkaDefaultAnimatedReferenceFrame*);
public:
    hkaAngularReferenceFrame(const MotionExtractionOptions&);
};
hkaAngularReferenceFrame::hkaAngularReferenceFrame(const MotionExtractionOptions& options)
    : hkaDefaultAnimatedReferenceFrame(options,Angular) {
    MotionExtractionOptions angular = options;
    angular.allowTurning = true;
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    void* memory = router->heap->blockAlloc(sizeof(hkaDefaultAnimatedReferenceFrame));
    hkaDefaultAnimatedReferenceFrame* frame = new(memory) hkaDefaultAnimatedReferenceFrame(angular,Default);
    initialize(frame);
    frame->removeReference();
}
}   // namespace f4m_141f9dbb0

// @f4 0x141f9dfd0
namespace f4m_141f9dfd0 {
class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    enum hkaReferenceFrameTypeEnum
    {
        REFERENCE_FRAME_DEFAULT = 1,
        REFERENCE_FRAME_PARAMETRIC = 2,
    };

    explicit hkaAnimatedReferenceFrame(hkaReferenceFrameTypeEnum type) : m_frameType(type) {}

    virtual void getReferenceFrame(float time, hkQsTransformf& frame) const = 0;
    virtual void getDeltaReferenceFrame(float time, float nextTime, int loops, hkQsTransformf& delta,
        float cropStart, float cropEnd) const = 0;
    virtual float getDuration() const = 0;

protected:
    hkEnum<hkaReferenceFrameTypeEnum, hkUint8> m_frameType;
};

class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame
{
public:
    hkaDefaultAnimatedReferenceFrame() : hkaAnimatedReferenceFrame(REFERENCE_FRAME_DEFAULT) {}
    hkaDefaultAnimatedReferenceFrame& operator=(const hkaDefaultAnimatedReferenceFrame& other);

    virtual void getReferenceFrame(float time, hkQsTransformf& frame) const;
    virtual void getDeltaReferenceFrame(float time, float nextTime, int loops, hkQsTransformf& delta,
        float cropStart, float cropEnd) const;
    virtual float getDuration() const;

protected:
    hkVector4f m_up;
    hkVector4f m_forward;
    float m_duration;
    hkArray<hkVector4f> m_referenceFrameSamples;
};

class hkaParameterizedReferenceFrame : public hkaDefaultAnimatedReferenceFrame
{
public:
    explicit hkaParameterizedReferenceFrame(const hkaDefaultAnimatedReferenceFrame* other);
    virtual ~hkaParameterizedReferenceFrame();
};

// src: PC_PDB_2019 0x141f9dfd0
hkaParameterizedReferenceFrame::hkaParameterizedReferenceFrame(const hkaDefaultAnimatedReferenceFrame* other)
{
    hkaDefaultAnimatedReferenceFrame::operator=(*other);
    m_frameType = REFERENCE_FRAME_PARAMETRIC;
}
}   // namespace f4m_141f9dfd0
