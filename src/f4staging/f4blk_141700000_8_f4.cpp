// src/f4staging/f4blk_141700000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141708280
namespace f4m_141708280 {
struct hkaAnnotationTrack
{
    struct Annotation
    {
        float m_time;
        hkStringPtr m_text;
    };

    hkStringPtr m_trackName;
    hkArray<Annotation, hkContainerHeapAllocator> m_annotations;
};

class hkaAnimatedReferenceFrame;

class hkaAnimation : public hkReferencedObject
{
public:
    int m_type;                       // 0x10 (hkEnum<AnimationType,int>)
    float m_duration;                 // 0x14
    int m_numberOfTransformTracks;    // 0x18
    int m_numberOfFloatTracks;        // 0x1c
    hkRefPtr<hkaAnimatedReferenceFrame> m_extractedMotion;                        // 0x20
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;    // 0x28
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    hkStringPtr m_originalSkeletonName;    // 0x10
    hkRefPtr<hkaAnimation> m_animation;    // 0x18
};

class hkaAnimationControl : public hkReferencedObject
{
public:
    float m_localTime;                                                          // 0x10
    float m_weight;                                                             // 0x14
    hkArray<unsigned char, hkContainerHeapAllocator> m_transformTrackWeights;   // 0x18
    hkArray<unsigned char, hkContainerHeapAllocator> m_floatTrackWeights;       // 0x28
    hkRefPtr<hkaAnimationBinding> m_binding;                                    // 0x38
};

class hkaDefaultAnimationControl : public hkaAnimationControl
{
};

class hkbEventPayload;

class hkbEventBase
{
public:
    int m_id;
    hkbEventPayload* m_payload;
};

class hkbClipTriggerArray;

// Stand-in: hkbGenerator's own and inherited (hkbNode, hkbBindable) members are not used here; the filler only
// places hkbClipGenerator's fields at their PC_PDB_2019 offsets (first one at 0x88).
class hkbGenerator : public hkReferencedObject
{
public:
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    unsigned __int64 uiUnknown28;
    unsigned __int64 uiUnknown30;
    unsigned __int64 uiUnknown38;
    unsigned __int64 uiUnknown40;
    unsigned __int64 uiUnknown48;
    unsigned __int64 uiUnknown50;
    unsigned __int64 uiUnknown58;
    unsigned __int64 uiUnknown60;
    unsigned __int64 uiUnknown68;
    unsigned __int64 uiUnknown70;
    unsigned __int64 uiUnknown78;
    unsigned __int64 uiUnknown80;
};

class hkbClipGenerator : public hkbGenerator
{
public:
    void addTrigger(float localTime, const hkbEventBase& event, bool relativeToEndOfClip, bool acyclic, bool isAnnotation);

    hkStringPtr m_animationBundleName;              // 0x88
    hkStringPtr m_animationName;                    // 0x90
    hkRefPtr<hkbClipTriggerArray> m_triggers;       // 0x98
    unsigned int m_userPartitionMask;               // 0xa0
    float m_cropStartAmountLocalTime;               // 0xa4
    float m_cropEndAmountLocalTime;                 // 0xa8
    float m_startTime;                              // 0xac
    float m_playbackSpeed;                          // 0xb0
    float m_enforcedDuration;                       // 0xb4
    float m_userControlledTimeFraction;             // 0xb8
    short m_animationBindingIndex;                  // 0xbc
    signed char m_mode;                             // 0xbe (hkEnum<PlaybackMode,signed char>)
    char m_flags;                                   // 0xbf
    unsigned __int64 uiUnknownC0;                   // m_animDatas (hkArray), not used here
    unsigned __int64 uiUnknownC8;
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;   // 0xd0
};

class hkbSymbolIdMap : public hkReferencedObject
{
public:
    // reasoned names: the slot at 0x28 maps the table's event id before it reaches addTrigger
    virtual int getExternal(int internal) const;   // 20
    virtual int getInternal(int external) const;   // 28
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& aCRC, unsigned __int64 aValue, unsigned int auiSeed);
}


namespace BSStringPool {
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;   // 0x0
};

struct BSTScatterTableEntry
{
    BSFixedString key;
    int value;
    BSTScatterTableEntry* pNext;
};

template<class K, class V, template<class, class> class Table>
class BSTHashMap;
template<class K, class V> class BSTDefaultScatterTable;

template<>
class BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>
{
public:
    unsigned int size() const { return uiSize - uiFree; }

    BSTScatterTableEntry* GetAtImpl(BSTScatterTableEntry* apTable, unsigned int auiHash, const BSFixedString& akKey) const
    {
        BSTScatterTableEntry* pResult = 0;
        if (apTable) {
            BSTScatterTableEntry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key.pData == akKey.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEOL);
            }
        }
        return pResult;
    }

    bool GetAt(const BSFixedString& akKey, int& aValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        BSTScatterTableEntry* pEntry = GetAtImpl(pTable, uiHash, akKey);
        bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->value;
        return bFound;
    }

    unsigned __int64 uiUnknown00;
    unsigned int uiUnknown08;
    unsigned int uiSize;             // 0x0c
    unsigned int uiFree;             // 0x10
    unsigned int uiLastFree;         // 0x14
    BSTScatterTableEntry* pEOL;      // 0x18
    unsigned __int64 uiAllocator;    // 0x20
    BSTScatterTableEntry* pTable;    // 0x28
};


namespace {

// src: PC_PDB_2019 0x141708280
void ConvertAnnotationsToTriggers(hkbClipGenerator& arClipGenerator,
    const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>& arAnnotationToEventIdMap,
    const hkbSymbolIdMap* apEventIdMap)
{
    if (arAnnotationToEventIdMap.size() == 0)
        return;

    hkaAnimation* pAnimation = (arClipGenerator.m_animationControl && arClipGenerator.m_animationControl->m_binding)
        ? arClipGenerator.m_animationControl->m_binding->m_animation : hkRefPtr<hkaAnimation>();

    const int iNumTracks = pAnimation ? pAnimation->m_annotationTracks.getSize() : 0;
    for (int i = 0; i < iNumTracks; ++i) {
        const hkaAnnotationTrack& track = pAnimation->m_annotationTracks[i];
        const int iNumAnnotations = track.m_annotations.getSize();
        for (int j = 0; j < iNumAnnotations; ++j) {
            const hkaAnnotationTrack::Annotation& annotation = track.m_annotations[j];
            BSFixedString eventName(annotation.m_text.cString());
            int eventId = -1;
            arAnnotationToEventIdMap.GetAt(eventName, eventId);
            if (eventId != -1) {
                if (apEventIdMap)
                    eventId = apEventIdMap->getInternal(eventId);
                if (eventId != -1) {
                    hkbEventBase event = { eventId, 0 };
                    arClipGenerator.addTrigger(annotation.m_time, event, false, false, true);
                }
            }
        }
    }
}

}
}   // namespace f4m_141708280

// @f4 0x141708a50
namespace f4m_141708a50 {
class BSFixedString {
public:
	BSFixedString(const char* apString);
	BSFixedString(const BSFixedString& aRhs);
	~BSFixedString();
	void* pData;
};

template <unsigned int N>
class BSStaticStringT {
public:
	BSStaticStringT() : pString(0), uiLength(0) {}
	const char* c_str() const { return pString ? pString : ""; }

	char acBuffer[N];
	char* pString;
	unsigned int uiLength;
};

namespace FilePathUtilities {
bool SplitExt(const char* apPath, BSStaticStringT<260>& arBase, BSStaticStringT<260>& arExt);
}


struct hkaDefaultAnimationControl {
	char unk00[0x10];
	float fLocalTime;
};

class hkbClipGenerator {
public:
	char unk00[0x30];
	uint64_t uiType;
	hkStringPtr m_name;
	char unk40[0x48];
	hkStringPtr m_animationBundleName;
	hkStringPtr m_animationName;
	char unk98[0x18];
	float m_playbackSpeed;
	char unkB4[8];
	short m_animationBindingIndex;
	signed char m_mode;
	char m_flags;
	char unkC0[0x10];
	hkaDefaultAnimationControl* m_animationControl;
};

class hkbContext;

struct SubgraphIdentifier {
	uint64_t uiID;
};

void FUN_1414a5bd0(SubgraphIdentifier* apID);

namespace BSBehaviorGraphSwapUtils {
bool GetIDForContext(const hkbContext& arContext, SubgraphIdentifier& arID);
}

namespace BShkbUtils {
struct RecursionParameters {
	float fBlendWeight;
	float fMotionWeight;
	unsigned short usUserData;
	unsigned char InactiveAndDepth;
	bool bUseNodeMap;
};
}

namespace AnimationGraphData {
struct WeightedClipData {
	WeightedClipData(uint64_t auiID, const char* apGraphName, const char* apClipName, float afSpeed, float afBlend, float afMotion, float afOffset, bool abA, short asIndex, bool abC)
		: uiID(auiID), GraphName(apGraphName), ClipName(apClipName), fSpeed(afSpeed), fBlend(afBlend), fMotion(afMotion), fOffset(afOffset), bA(abA), bB(asIndex == -1), bC(abC)
	{
	}

	uint64_t uiID;
	BSFixedString GraphName;
	BSFixedString ClipName;
	float fSpeed;
	float fBlend;
	float fMotion;
	float fOffset;
	bool bA;
	bool bB;
	bool bC;
};
}

class ClipArena {
public:
	void* FUN_14170ed70();
};

class ClipAddingFunctor {
public:
	virtual bool FUN_141708a50(const hkbContext& arContext, float afTimeOffset, hkbClipGenerator& arClipGenerator, BShkbUtils::RecursionParameters& arRecursionParams);

	ClipArena* pArena;
};


// src: PC_PDB_2019 0x141708a50
bool ClipAddingFunctor::FUN_141708a50(const hkbContext& arContext, float afTimeOffset, hkbClipGenerator& arClipGenerator, BShkbUtils::RecursionParameters& arRecursionParams)
{
	float fOffset = 0.0f;
	if (arClipGenerator.m_animationControl)
		fOffset = afTimeOffset + arClipGenerator.m_animationControl->fLocalTime;
	BSStaticStringT<260> animationName;
	BSStaticStringT<260> unused;
	FilePathUtilities::SplitExt(arClipGenerator.m_animationName.cString(), animationName, unused);
	SubgraphIdentifier identifier;
	FUN_1414a5bd0(&identifier);
	BSBehaviorGraphSwapUtils::GetIDForContext(arContext, identifier);
	short sIndex = arClipGenerator.m_animationBindingIndex;
	AnimationGraphData::WeightedClipData kData(identifier.uiID, arClipGenerator.m_name.cString(), animationName.c_str(), arClipGenerator.m_playbackSpeed, arRecursionParams.fBlendWeight, arRecursionParams.fMotionWeight, fOffset, (arClipGenerator.m_flags & 4) > 0, sIndex, arClipGenerator.uiType == 8);
	void* pMem = pArena->FUN_14170ed70();
	if (pMem)
		new (pMem) AnimationGraphData::WeightedClipData(kData);
	return true;
}
}   // namespace f4m_141708a50
