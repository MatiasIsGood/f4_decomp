// src/f4staging/f4blk_141610000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <algorithm>

// @f4 0x14161e410
namespace f4m_14161e410 {
class hkaSkeleton;
class hkbGeneratorOutput { public: char* m_tracks; bool m_deleteTracks;
    int boneCount() const { return *(int*)(m_tracks+4)>2 && !(m_tracks[0x3c]&16) ? *(short*)(m_tracks+0x32) : 0; }
    hkQsTransformf* pose() const { return (hkQsTransformf*)(m_tracks+*(short*)(m_tracks+0x34)); }
};
class hkaSkeletonUtils { public: static void blendPoses(unsigned,const hkQsTransformf* __restrict,const hkQsTransformf*,float,hkQsTransformf*); };
class hkbGeneratorOutputUtils { public: static void blendOutputs(const hkaSkeleton*,const hkbGeneratorOutput&,const hkbGeneratorOutput&,float,hkbGeneratorOutput&); };
void FUN_141627e00(hkbGeneratorOutput&,unsigned,const hkaSkeleton*);
class BShkbAnimationGraph { unsigned short BlendPoses(float,hkbGeneratorOutput&,unsigned short) const;
    const hkaSkeleton* skeleton() const { return *(const hkaSkeleton**)(*(char**)((char*)this+0x240)+0x20); }
    hkbGeneratorOutput& previous() const { return **(hkbGeneratorOutput**)((char*)this+0x398); }
    hkbGeneratorOutput& current() const { return **(hkbGeneratorOutput**)((char*)this+0x390); }
};
// src: PC_PDB_2019 0x14161e410
unsigned short BShkbAnimationGraph::BlendPoses(float afPercent,hkbGeneratorOutput& arBlendedOutput,unsigned short ausNumBones) const {
    int oldCount=previous().boneCount();
    int newCount=current().boneCount();
    unsigned short available=(unsigned short)(newCount<oldCount?newCount:oldCount);
    unsigned short count=ausNumBones<available?ausNumBones:available;
    FUN_141627e00(arBlendedOutput,0,skeleton());
    hkbGeneratorOutputUtils::blendOutputs(skeleton(),previous(),current(),afPercent,arBlendedOutput);
    hkaSkeletonUtils::blendPoses(count,previous().pose(),current().pose(),afPercent,arBlendedOutput.pose());
    FUN_141627e00(arBlendedOutput,count,skeleton());
    *(float*)(arBlendedOutput.m_tracks+0x38)=1.0f;
    float* weights=(float*)(arBlendedOutput.pose()+*(short*)(arBlendedOutput.m_tracks+0x32));
    for(int i=0;i<count+1;++i) weights[i]=1.0f;
    return count;
}
}   // namespace f4m_14161e410

// @f4 0x14161eb00
namespace f4m_14161eb00 {
struct Inner_14161eb00
{
    char pad00[0x20];
    void* handle;                     // 0x20
};

struct Owner_14161eb00
{
    char pad00[0x240];
    Inner_14161eb00* inner;           // 0x240
    char pad248[0x350 - 0x248];
    float minX;                       // 0x350
    float minY;                       // 0x354
    char pad358[0x390 - 0x358];
    void* first;                      // 0x390
    void* second;                     // 0x398
    char pad3a0[0x3ac - 0x3a0];
    uint32_t cleared[2];               // 0x3ac

    void FUN_14161eb00();
};

void FUN_141627e00(void* object, void* arg, void* handle);

void Owner_14161eb00::FUN_14161eb00()
{
    cleared[0] = cleared[1] = 0;
    minX = -3.402823466e+38f;
    minY = -3.402823466e+38f;
    if (first)
        FUN_141627e00(first, 0, inner->handle);
    if (second)
        FUN_141627e00(second, 0, inner->handle);
}
}   // namespace f4m_14161eb00
