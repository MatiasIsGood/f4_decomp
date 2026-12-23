// src/f4staging/f4blk_142830000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x14283a3c0
namespace f4m_14283a3c0 {
class NiExtraData
{
    unsigned int m_uiRefCount, m_flags;
    BSFixedString m_kName;
public:
    NiExtraData();
    virtual ~NiExtraData();
};
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b966c0(NiExtraData*, const BSFixedString&);
extern BSFixedString DAT_146723118;
namespace BSDismember
{
struct Blade;
struct ConstructedHeapAllocator : BSTArrayHeapAllocator
{
    ConstructedHeapAllocator() { FUN_141b10fd0(this); }
};
struct ConstructedArrayBase : BSTArrayBase
{
    ConstructedArrayBase() { FUN_141b10d00(this); }
};
struct HitDataArray : ConstructedHeapAllocator, ConstructedArrayBase {};
class BSShaderDismembermentExtraData : public NiExtraData
{
    HitDataArray kHitData;
    bool bSeveredLimb;
public:
    BSShaderDismembermentExtraData(bool abSeveredLimb);
    virtual ~BSShaderDismembermentExtraData();
};
// src: PC_PDB_2019 0x14283a3c0
BSShaderDismembermentExtraData::BSShaderDismembermentExtraData(bool abSeveredLimb) : bSeveredLimb(abSeveredLimb)
{
    FUN_141b966c0(this, DAT_146723118);
}
}
}   // namespace f4m_14283a3c0
