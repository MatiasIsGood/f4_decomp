#include "f4_common.h"
#include <intrin.h>
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, size_t aSize, unsigned int auiAlignment, bool abAlignmentRequired);

class NiBlendTransformInterpolator {
    long m_uiRefCount;
    char interpolatorState[60];
public:
    NiBlendTransformInterpolator();
    virtual ~NiBlendTransformInterpolator();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
};
extern void FUN_140021bd0(void *apPtr);
inline void operator delete[](void *apPtr) { FUN_140021bd0(apPtr); }
inline void *operator new[](size_t size) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), size, 0, false);
}
class NiAVObject;
class NiInterpController {
    char controllerState[72];
};
class NiMultiTargetTransformController : public NiInterpController {
    NiBlendTransformInterpolator *m_pkBlendInterps;
    NiAVObject **m_ppkTargets;
    unsigned short m_usNumInterps;
public:
    void ClearInterpolators();
};

// src: PC_PDB_2019 0x141c1ca00
void NiMultiTargetTransformController::ClearInterpolators() {
    if (!m_usNumInterps || !m_pkBlendInterps)
        return;
    delete[] m_pkBlendInterps;
    m_pkBlendInterps = new NiBlendTransformInterpolator[m_usNumInterps];
    for (unsigned short us = 0; us < m_usNumInterps; ++us)
        m_pkBlendInterps[us].IncRefCount();
    memset(m_ppkTargets, 0, m_usNumInterps * sizeof(*m_ppkTargets));
}
