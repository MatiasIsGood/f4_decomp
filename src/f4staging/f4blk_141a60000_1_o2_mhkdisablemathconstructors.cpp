// src/f4staging/f4blk_141a60000_1_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a613a0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141a613a0 {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkaAnimatedReferenceFrame;
class hkaAnimation;
class hkaAnnotationTrack;
class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType {};   // enumerators are not in the PDB facts
    virtual unsigned int getNumAnnotations(float startTimeR, float deltaTime) const;   // the target
    hkEnum<hkaAnimation::AnimationType,int> m_type;   // 0x10
    float m_duration;   // 0x14
    int m_numberOfTransformTracks;   // 0x18
    int m_numberOfFloatTracks;   // 0x1c
    hkRefPtr<hkaAnimatedReferenceFrame const > m_extractedMotion;   // 0x20
    hkArray<hkaAnnotationTrack,hkContainerHeapAllocator> m_annotationTracks;   // 0x28
};
class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    enum hkaReferenceFrameTypeEnum {};   // enumerators are not in the PDB facts
    hkEnum<hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum,signed char> m_frameType;   // 0x10
};
class hkaAnnotationTrack
{
public:
    struct Annotation;
    // havok/source/animation/animation/animation/hkaannotationtrack.h:32  (size 0x10)
    struct Annotation
    {
        float m_time;   // 0x0
        hkStringPtr m_text;   // 0x8
    };
    hkStringPtr m_trackName;   // 0x0
    hkArray<hkaAnnotationTrack::Annotation,hkContainerHeapAllocator> m_annotations;   // 0x8
};

typedef hkaAnimation hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 56 ? 1 : -1];
typedef char hkl_off0_m_type[offsetof(hkl_t0, m_type) == 16 ? 1 : -1];
typedef char hkl_off0_m_duration[offsetof(hkl_t0, m_duration) == 20 ? 1 : -1];
typedef char hkl_off0_m_numberOfTransformTracks[offsetof(hkl_t0, m_numberOfTransformTracks) == 24 ? 1 : -1];
typedef char hkl_off0_m_numberOfFloatTracks[offsetof(hkl_t0, m_numberOfFloatTracks) == 28 ? 1 : -1];
typedef char hkl_off0_m_extractedMotion[offsetof(hkl_t0, m_extractedMotion) == 32 ? 1 : -1];
typedef char hkl_off0_m_annotationTracks[offsetof(hkl_t0, m_annotationTracks) == 40 ? 1 : -1];
typedef hkaAnimatedReferenceFrame hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 24 ? 1 : -1];
typedef char hkl_off1_m_frameType[offsetof(hkl_t1, m_frameType) == 16 ? 1 : -1];
typedef hkaAnnotationTrack hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 24 ? 1 : -1];
typedef char hkl_off2_m_trackName[offsetof(hkl_t2, m_trackName) == 0 ? 1 : -1];
typedef char hkl_off2_m_annotations[offsetof(hkl_t2, m_annotations) == 8 ? 1 : -1];
typedef hkaAnnotationTrack::Annotation hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 16 ? 1 : -1];
typedef char hkl_off3_m_time[offsetof(hkl_t3, m_time) == 0 ? 1 : -1];
typedef char hkl_off3_m_text[offsetof(hkl_t3, m_text) == 8 ? 1 : -1];
unsigned int hkaAnimation::getNumAnnotations(float startTimeR, float deltaTime) const
{
	hkSimdReal startTime = hkSimdReal::fromFloat(startTimeR);
	hkSimdReal endTime = startTime + hkSimdReal::fromFloat(deltaTime);
	hkSimdReal duration = hkSimdReal::fromFloat(m_duration);
	hkSimdReal wrapEnd;
	wrapEnd.setSelect(duration.less(endTime), endTime - duration, hkSimdReal::getConstant<HK_QUADREAL_MINUS_MAX>());
	unsigned int numAnnotations = 0;
	for (int t = 0; t < m_annotationTracks.getSize(); t++)
	{
		const hkaAnnotationTrack& track = m_annotationTracks[t];
		for (int a = 0; a < track.m_annotations.getSize(); a++)
		{
			hkSimdReal time = hkSimdReal::fromFloat(track.m_annotations[a].m_time);
			hkVector4fComparison c0 = startTime.lessEqual(time);
			c0.setAnd(c0, time.less(endTime));
			c0.setOr(c0, time.less(wrapEnd));
			if (c0.anyIsSet())
			{
				numAnnotations++;
			}
		}
	}
	return numAnnotations;
}
}   // namespace f4m_141a613a0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
