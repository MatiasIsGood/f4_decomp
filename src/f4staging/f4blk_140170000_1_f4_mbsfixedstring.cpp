// src/f4staging/f4blk_140170000_1_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>

// @f4 0x140171780
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_140171780 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern BSFixedString DAT_1458d44a0;
extern BSFixedString DAT_1458d44a8;

class BSFadeNode;
class NiNode;
class NiRTTI;
class NiSwitchNode;
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual NiNode *IsNode();
    virtual const NiNode *IsNode() const;
    virtual NiSwitchNode *IsSwitchNode();
    virtual BSFadeNode *IsFadeNode();
};
class NiExtraData : public NiObject {
public:
    BSFixedString m_kName;
};
class NiStringsExtraData : public NiExtraData {
public:
    unsigned m_uiSize;
    char **m_ppcValue;
};
class NiObjectNET : public NiObject {
public:
    NiExtraData *GetExtraData(const BSFixedString &kKey) const;
    BSFixedString m_kName;
    void *m_spControllers;
    void *pExtra;
};
class NiAVObject : public NiObjectNET {
public:
    NiNode *m_pkParent;
    char transformsAndBound[0xd0];
    void *m_spCollisionObject;
    unsigned long long m_uFlags;

    bool TestFlag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
};
class NiNode : public NiAVObject {};
class BSFadeNode : public NiNode {
public:
    static BSFadeNode *FindParentFadeNode(NiAVObject *apObject);
};

class BGSKeywordForm {
public:
    template<class F> void ForEachKeyword(F &arFunc) const;
};
class TESRace : public TESForm {
public:
    char raceComponents[0x58];
    BGSKeywordForm keywords;
};

namespace BSAttachTechniques {
    class BSAttachTechnique;
    BSAttachTechnique *GetTechnique(BSFixedString &arTag);
    struct AttachTechniqueInput {
        virtual ~AttachTechniqueInput();
        NiNode *spRoot;
        NiAVObject *spAttaching;
        unsigned uiAttachPoint;
    };
}

class TESObjectREFR;
class bhkWorld;
struct RefAttachTechniqueInput : BSAttachTechniques::AttachTechniqueInput {
    TESObjectREFR *pObject;
    TESRace *pRace;
    bhkWorld *pHavokWorld;
    unsigned uiCollisionGroup;
    BSFixedString TechniqueSuffix;
};

namespace BGSAttachTechniquesUtil {
    struct ProcessTechniquesFunctor {
        virtual ~ProcessTechniquesFunctor();
        virtual bool operator()(RefAttachTechniqueInput& arData, BSAttachTechniques::BSAttachTechnique* apTechnique);
    };
    struct AttachTechniqueKeywordFinder {
        char pKeywordA[256];
        char* pResult;
        unsigned uiLen;
        AttachTechniqueKeywordFinder(const char* prefix) {
            strcpy_s(pKeywordA, prefix);
            uiLen = static_cast<unsigned>(strlen(pKeywordA));
            pKeywordA[uiLen++] = '_';
            pKeywordA[uiLen] = 0;
        }
        void Append(const char* technique) {
            strcat_s(pKeywordA, technique);
            uiLen = static_cast<unsigned>(strlen(pKeywordA));
            pResult = 0;
        }
    };
    bool ProcessAttachTechniques(RefAttachTechniqueInput& arData, ProcessTechniquesFunctor& arFunctor);
}

// src: PC_PDB_2019 0x140171780
bool BGSAttachTechniquesUtil::ProcessAttachTechniques(RefAttachTechniqueInput& arData, ProcessTechniquesFunctor& arFunctor) {
    bool result = false;
    NiStringsExtraData* extra = arData.spAttaching
        ? static_cast<NiStringsExtraData*>(arData.spAttaching->GetExtraData(DAT_1458d44a0))
        : 0;
    if (extra) {
        extra->IncRefCount();
        unsigned count = extra->m_uiSize;
        char** names = extra->m_ppcValue;

        AttachTechniqueKeywordFinder finder(DAT_1458d44a8.QString());
        char empty[256];
        empty[0] = 0;
        finder.Append(empty);
        for (unsigned i = 0; i < count; ++i, ++names) {
            char ctechniqueNameA[256];
            strcpy_s(ctechniqueNameA, *names);
            if (arData.pRace) {
                new (&finder) AttachTechniqueKeywordFinder(DAT_1458d44a8.QString());
                char encoded[256];
                size_t n = strlen(ctechniqueNameA);
                unsigned out = 0;
                for (unsigned j = 0; j < n; ++j) {
                    switch (ctechniqueNameA[j]) {
                    case ' ':
                        encoded[out++] = '%';
                        encoded[out++] = 'S';
                        encoded[out++] = 'P';
                        encoded[out++] = 'C';
                        break;
                    case '[':
                        encoded[out++] = '%';
                        encoded[out++] = 'L';
                        encoded[out++] = 'B';
                        encoded[out++] = 'R';
                        break;
                    case ']':
                        encoded[out++] = '%';
                        encoded[out++] = 'R';
                        encoded[out++] = 'B';
                        encoded[out++] = 'R';
                        break;
                    default:
                        encoded[out++] = ctechniqueNameA[j];
                        continue;
                    }
                    encoded[out++] = '%';
                }
                encoded[out] = 0;
                finder.Append(encoded);
                arData.pRace->keywords.ForEachKeyword(finder);
                if (finder.pResult)
                    strcpy_s(ctechniqueNameA, finder.pResult + (finder.uiLen + 1));
            }
            if (ctechniqueNameA[0]) {
                char* amp = strchr(ctechniqueNameA, '&');
                if (amp && strlen(amp) > 1) {
                    // Copy the suffix and release its temporary before splitting the name.
                    arData.TechniqueSuffix = static_cast<const BSFixedString&>(BSFixedString(amp + 1));
                    *amp = 0;
                }
            }
            BSFixedString technique(ctechniqueNameA);
            result |= arFunctor(arData, BSAttachTechniques::GetTechnique(technique));
        }
        if (count > 0) {
            BSFadeNode* fade = 0;
            if (arData.spRoot && arData.spRoot->TestFlag(14))
                fade = arData.spRoot->IsFadeNode();
            if (!fade)
                fade = BSFadeNode::FindParentFadeNode(arData.spAttaching);
            if (fade)
                fade->m_uFlags &= ~0x40000000ull;
        }
        extra->DecRefCount();
    } else {
        result = arFunctor(arData, 0);
    }
    return result;
}
}   // namespace f4m_140171780
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
