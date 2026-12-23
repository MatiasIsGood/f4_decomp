#include "f4_common.h"
#include "BSScrapArray.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

namespace BSStringPool { struct Entry; }
class BSFixedString {
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    const char* QString() const throw();
private:
    BSStringPool::Entry* pData;
};

struct SubgraphIdentifier {
    unsigned __int64 value;
};

void FUN_1414a5bd0(SubgraphIdentifier* identifier) throw();

class hkbCharacter;
class hkbBehaviorGraph;

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
};

struct hkbNodeInfo {
    unsigned char m_nodeState[16];
    hkbBehaviorGraph* m_behavior;
};

class hkbBindable : public hkReferencedObject {
    unsigned char m_bindingState[32];
};

class hkbNode : public hkbBindable {
public:
    enum { kClipGenerator = 4 };

    uint64_t m_userData;
    uintptr_t m_name;
    unsigned short m_id;
    signed char m_cloneState;
    unsigned char m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkaAnimationControl : public hkReferencedObject {
public:
    float m_localTime;
};

class hkbClipGenerator : public hkbNode {
public:
    unsigned char m_generatorState[64];
    uintptr_t m_animationName;
    unsigned char m_clipState[56];
    hkaAnimationControl* m_animationControl;
};

class ClipGeneratorData;
class BoundAnimationData;
class AnimationClipDataSingleton {
public:
    class AnimationClipData {
    public:
        AnimationClipData() throw() : pClipData(nullptr)
        {
            // Q14: Clear the second pointer's representation one byte at a time.
            unsigned char* animationBytes = reinterpret_cast<unsigned char*>(&pAnimData);
            animationBytes[0] = 0;
            animationBytes[1] = 0;
            animationBytes[2] = 0;
            animationBytes[3] = 0;
            animationBytes[4] = 0;
            animationBytes[5] = 0;
            animationBytes[6] = 0;
            animationBytes[7] = 0;
        }

        const ClipGeneratorData* pClipData;
        const BoundAnimationData* pAnimData;
    };
    bool GetClipInformation(const SubgraphIdentifier&, const BSFixedString&, AnimationClipData&) const throw();
};

extern "C" AnimationClipDataSingleton* DAT_1458d0770;

namespace AnimationSystemUtils {
struct UtilsClipData {
    const ClipGeneratorData* pClipData;
    const BoundAnimationData* pAnimData;
    float fPlaybackSpeed;
    float fMotionWeight;
    float fCurrentTime;
};
}

namespace BSBehaviorGraphSwapUtils {
bool GetIDForContext(const hkbContext&, SubgraphIdentifier&) throw();
}

const char* BSstristr(const char*, const char*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template<class A, class B, class C, class D, class E>
    unsigned int Add(A, B, C, D, E) throw();
};

namespace BSAnimGraphVisit {
enum BSVisitControl { kContinue = 0, kStop = 1 };
class BShkbVisitor {
public:
    virtual ~BShkbVisitor();
    virtual BSVisitControl TraverseAnimationGraphNodes(hkbNode* apNode);
    virtual BSVisitControl Visit(hkbNode* apNode) = 0;
    unsigned char graphVisitState[16];
};
}

namespace {
const char* GetStringBytes(uintptr_t taggedString)
{
    return reinterpret_cast<const char*>(taggedString & ~uintptr_t(1));
}

class ClipTimeVisitor : public BSAnimGraphVisit::BShkbVisitor {
public:
    // src: PC_PDB_2019 0x14081bea0
    virtual BSAnimGraphVisit::BSVisitControl Visit(hkbNode* apNode) throw();

    const BSFixedString* pClipName;
    hkbContext* pContext;
    BSTArray<AnimationSystemUtils::UtilsClipData, BSScrapArrayAllocator>* pClipDataA;
};

BSAnimGraphVisit::BSVisitControl ClipTimeVisitor::Visit(hkbNode* apNode) throw()
{
    if (apNode->m_type == hkbNode::kClipGenerator) {
        hkbClipGenerator* pClip = static_cast<hkbClipGenerator*>(apNode);
        const char* pAnimName = GetStringBytes(pClip->m_animationName);
        if (BSstristr(pAnimName, pClipName->QString())) {
            if (pClip->m_animationControl) {
                pContext->m_behavior = apNode->m_nodeInfo->m_behavior;
                SubgraphIdentifier identifier;
                FUN_1414a5bd0(&identifier);
                BSBehaviorGraphSwapUtils::GetIDForContext(*pContext, identifier);
                AnimationClipDataSingleton::AnimationClipData clipData;
                AnimationClipDataSingleton* pSingleton = DAT_1458d0770;
                if (pSingleton->GetClipInformation(identifier,
                        BSFixedString(GetStringBytes(apNode->m_name)), clipData))
                    pClipDataA->Add(clipData.pClipData, clipData.pAnimData, 1.0f, 1.0f,
                                    pClip->m_animationControl->m_localTime);
            }
            return BSAnimGraphVisit::kStop;
        }
        return BSAnimGraphVisit::kContinue;
    }
    return BSAnimGraphVisit::kContinue;
}
}

