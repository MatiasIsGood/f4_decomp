// src/f4staging/f4blk_140ec0000_5_o2_mnipoint3a-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "TESForm.h"

// @f4 0x140ec58c0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140ec58c0 {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiNode;
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const void *GetRTTI() const;
    virtual void *IsFadeNode();
    virtual NiNode *IsNode();
    char objectData[0x120 - 8];
};

template <class T> class NiPointer {
public:
    T *m_pObject;
    operator T *() const { return m_pObject; }
};

template <class T> struct NiTObjectArray {
    void *vtbl;
    T *m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
    unsigned short GetSize() const { return m_usSize; }
    T &GetAt(unsigned int i) { return m_pBase[i]; }
};

class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_children;
};

class BSISoundOutputModel {
public:
    virtual ~BSISoundOutputModel();
};

class BGSSoundOutput : public TESForm, public BSISoundOutputModel {};

namespace BGSAudio {
const BGSSoundOutput *QPlayer3rdOtherOutputModel();
}

class BSAudioManager {
public:
    void RegisterObjectOutputOverride(const NiAVObject *apObj, const BSISoundOutputModel *apAlternateOutput);
    void SetLocationOverride(const NiAVObject *apAVObj, const NiPoint3A &arLoc);
};
class BSAudio : public BSAudioManager {};

extern BSAudio &FUN_141ac9a70();  // BSAudioManager::QPlatformInstance
extern const BGSSoundOutput *FUN_14082fea0();
extern const BGSSoundOutput *FUN_14082fec0();
extern const BGSSoundOutput *FUN_14082fee0();

namespace {

inline NiAVObject *GetFirstChild(NiAVObject *apObj) {
    if (!apObj) return 0;
    NiNode* node = apObj->IsNode();
    if (!node || node->m_children.GetSize() <= 0) return 0;
    return node->m_children.GetAt(0);
}

// src: PC_PDB_2019 0x140ec58c0
void SetupPlayerAudioOverrides(NiAVObject *apFirst, NiAVObject *apThird, const NiPoint3 &arLoc) {
    const BGSSoundOutput *pFirstVoice = FUN_14082fea0();
    const BGSSoundOutput *pThirdVoice = FUN_14082fec0();
    const BGSSoundOutput *pFirstOther = FUN_14082fee0();
    const BGSSoundOutput *pThirdOther = BGSAudio::QPlayer3rdOtherOutputModel();
    if (!pFirstVoice)
        pFirstVoice = pThirdVoice;
    else if (!pThirdVoice)
        pThirdVoice = pFirstVoice;
    if (!pFirstOther)
        pFirstOther = pThirdOther;
    else if (!pThirdOther)
        pThirdOther = pFirstOther;

    NiAVObject *pFirstChild = GetFirstChild(apFirst);
    NiAVObject *pFirstHead = pFirstChild ? pFirstChild : apFirst;
    NiAVObject *pThirdChild = GetFirstChild(apThird);
    NiAVObject *pThirdHead = pThirdChild ? pThirdChild : apThird;

    if (pFirstVoice) {
        FUN_141ac9a70().RegisterObjectOutputOverride(pFirstHead, pFirstVoice);
        FUN_141ac9a70().RegisterObjectOutputOverride(apFirst, pThirdVoice);
    }
    if (pFirstOther) {
        FUN_141ac9a70().RegisterObjectOutputOverride(pThirdHead, pFirstOther);
        FUN_141ac9a70().RegisterObjectOutputOverride(apThird, pThirdOther);
    }
    FUN_141ac9a70().SetLocationOverride(pFirstHead, NiPoint3A(arLoc));
    FUN_141ac9a70().SetLocationOverride(apFirst, NiPoint3A(arLoc));
}

}  // namespace
}   // namespace f4m_140ec58c0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
