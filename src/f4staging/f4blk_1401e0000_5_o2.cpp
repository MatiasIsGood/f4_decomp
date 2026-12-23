// src/f4staging/f4blk_1401e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1401e51c0
namespace f4m_1401e51c0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

struct NiNode : NiRefObject {
    void DetachAllChildren();
};

class ScreenSplatterTextureManager {
public:
    void ReleaseAll();
};
template <class T> struct BSTSingletonImplicit { static T& QInstance(); };

extern bool DAT_1458def50;
extern NiNode* DAT_1458def90;
extern NiRefObject* DAT_1458def88;
extern NiRefObject* DAT_1458def70[3];

struct ScreenSplatter { static void Shutdown(); };

// src: PC_PDB_2019 0x1401e51c0
void ScreenSplatter::Shutdown()
{
    BSTSingletonImplicit<ScreenSplatterTextureManager>::QInstance().ReleaseAll();
    if (DAT_1458def50) {
        DAT_1458def90->DetachAllChildren();
        NiNode* node = DAT_1458def90;
        if (node) {
            DAT_1458def90 = 0;
            if (AtomicDecrement(&node->refCount) == 0)
                node->DeleteThis();
        }
        NiRefObject* obj = DAT_1458def88;
        if (obj) {
            DAT_1458def88 = 0;
            if (AtomicDecrement(&obj->refCount) == 0)
                obj->DeleteThis();
        }
    }
    DAT_1458def50 = false;
    for (int i = 0; i < 3; i++) {
        NiRefObject* obj = DAT_1458def70[i];
        if (obj) {
            DAT_1458def70[i] = 0;
            if (AtomicDecrement(&obj->refCount) == 0)
                obj->DeleteThis();
        }
    }
}
}   // namespace f4m_1401e51c0
