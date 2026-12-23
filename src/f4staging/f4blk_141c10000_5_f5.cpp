// src/f4staging/f4blk_141c10000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x141c15860
namespace f4m_141c15860 {
// src: PC_PDB_2019 0x141c15860 (function name)
// src: PDB 1.10.155 (class, method and parameter names, layouts)

// src: PDB 1.10.155 (member, the constructor from a string and the destructor); a private stand-in until include/ has it
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

private:
    void* pData;
};

// src: PDB 1.10.155 (GetKeyTimeAt, both StartBlend overloads and their parameters)
class NiControllerSequence
{
public:
    float GetKeyTimeAt(const BSFixedString& kTextKey) const;

    bool StartBlend(NiControllerSequence* pkDestSequence, float fDuration, float fDestFrame, int iPriority,
                    float fSourceWeight, float fDestWeight, NiControllerSequence* pkTimeSyncSeq);
    bool StartBlend(NiControllerSequence* pkDestSequence, float fDuration, const char* pcDestTextKey, int iPriority,
                    float fSourceWeight, float fDestWeight, NiControllerSequence* pkTimeSyncSeq);
};

// Blends into pkDestSequence starting at the time of its text key pcDestTextKey; without a key, or when the
// destination has no such key (the time is -FLT_MAX), it starts at frame 0.
bool NiControllerSequence::StartBlend(NiControllerSequence* pkDestSequence, float fDuration, const char* pcDestTextKey,
                                      int iPriority, float fSourceWeight, float fDestWeight,
                                      NiControllerSequence* pkTimeSyncSeq)
{
    float destFrame = 0.0f;
    if (pcDestTextKey)
    {
        float keyTime = pkDestSequence->GetKeyTimeAt(BSFixedString(pcDestTextKey));
        if (keyTime != -FLT_MAX)
        {
            destFrame = keyTime;
        }
    }

    return StartBlend(pkDestSequence, fDuration, destFrame, iPriority, fSourceWeight, fDestWeight, pkTimeSyncSeq);
}
}   // namespace f4m_141c15860
