// src/f4staging/f4blk_140280000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14028fc50
namespace f4m_14028fc50 {
class BGSMusicType;
class TESForm;
enum REGION_DATA_ID { kSound = 7 };

class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual bool UnknownVirtual08(const void*);
    virtual void InitItem(TESForm*);
    virtual REGION_DATA_ID GetDataType() const; // name inferred from the sound type identifier

    virtual TESRegionData* UnknownVirtual20() const;
    virtual TESRegionData* UnknownVirtual28(const TESRegionData*) const;
    virtual void BlendInto(const TESRegionData*, unsigned int);

    bool SetPriority(unsigned char priority);
    bool bOverride;
    bool bIgnore;
    unsigned char cPriority;
};

class TESRegionDataSound : public TESRegionData
{
public:
    virtual void BlendInto(const TESRegionData* apRegionData, unsigned int aiTotalBlending);
    BGSMusicType* pMusicType;
};

// src: PC_PDB_2019 0x14028fc50
void TESRegionDataSound::BlendInto(const TESRegionData* apRegionData, unsigned int aiTotalBlending)
{
    if (!apRegionData || apRegionData->GetDataType() != kSound || !aiTotalBlending)
        return;

    const TESRegionDataSound* other = static_cast<const TESRegionDataSound*>(apRegionData);
    if (bIgnore)
    {
        bOverride = other->bOverride;
        SetPriority(other->cPriority);
        if (other->pMusicType != pMusicType)
            pMusicType = other->pMusicType;
    }
    else if (!other->bIgnore)
    {
        if (bOverride)
        {
            if (other->bOverride && other->cPriority > cPriority)
            {
                bOverride = other->bOverride;
                SetPriority(other->cPriority);
                if (other->pMusicType != pMusicType)
                    pMusicType = other->pMusicType;
            }
        }
        else if (other->bOverride)
        {
            bOverride = other->bOverride;
            SetPriority(other->cPriority);
            if (other->pMusicType != pMusicType)
                pMusicType = other->pMusicType;
        }
        else
        {
            if (other->cPriority > cPriority && other->pMusicType != pMusicType)
                pMusicType = other->pMusicType;

            const int priority = cPriority;
            float current = static_cast<float>(priority * priority + (100 - priority) * other->cPriority);
            float incoming = static_cast<float>(other->cPriority * other->cPriority + (100 - other->cPriority) * priority);
            SetPriority(static_cast<unsigned char>(floor((current + incoming) * 0.005f)));
        }
    }
}
}   // namespace f4m_14028fc50
