#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};
// The game's array allocation goes to its heap.  src: reasoned
inline void* operator new[](size_t size)
{
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
}

// Loading of sound data from outside the engine's archives.  src: PC_PDB_2019 (namespace name)
namespace BSExternalAudioIO {
    // A voice file being read.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct ExternalLoad {
        ExternalLoad() : pFile(0), pBuffer(0), pCallback(0) {}
        void* pFile;
        void* pBuffer;
        void* pCallback;
    };
}

// The lip movement of one line of dialogue: the weight of every phoneme target in every frame.
// src: PC_PDB_2019 (class name, field names and types)
class LipSynchAnim {
public:
    // src: PC_PDB_2019 0x1401d5260
    LipSynchAnim(unsigned int aiNumFrames, int aiStartingFrame, unsigned int auiNumPhonemeTargets, bool abHasGestures);

    unsigned int iNumFrames;                    // +00
    int iStartingFrame;                         // +04
    unsigned int uiNumPhonemeTargets;           // +08
    float** ppPhonemes;                         // +10
    float** ppModifiers;                        // +18
    float* pPhonemes;                           // +20
    bool bHasGestures;                          // +28
    unsigned int uiVersionNumber;               // +2C
    BSExternalAudioIO::ExternalLoad VoiceData;  // +30
};

// Allocates one block for all frames and points each frame's rows into it.
// src: PC_PDB_2019 0x1401d5260
LipSynchAnim::LipSynchAnim(unsigned int aiNumFrames, int aiStartingFrame, unsigned int auiNumPhonemeTargets, bool abHasGestures) :
    uiNumPhonemeTargets(auiNumPhonemeTargets), pPhonemes(0), bHasGestures(abHasGestures)
{
    iNumFrames = aiNumFrames;
    iStartingFrame = aiStartingFrame;
    ppPhonemes = 0;
    ppModifiers = 0;
    if (iNumFrames) {
        ppPhonemes = new float*[iNumFrames];
        if (abHasGestures)
            ppModifiers = new float*[iNumFrames];
        unsigned int uiRowSize = auiNumPhonemeTargets + (abHasGestures ? 17 : 0);
        float* pData = new float[iNumFrames * uiRowSize];
        memset(pData, 0, sizeof(float) * iNumFrames * uiRowSize);
        for (unsigned int i = 0; i < iNumFrames; ++i) {
            ppPhonemes[i] = pData;
            pData += auiNumPhonemeTargets;
            if (abHasGestures) {
                ppModifiers[i] = pData;
                pData += 17;
            }
        }
    }
}
