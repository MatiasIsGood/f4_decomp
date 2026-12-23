// src/f4staging/f4blk_141700000_5_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"

// @f4 0x141705430
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_141705430 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 BShkbUtils::ConvertAnimationAnnotations 0x141705430 (BShkbUtils.obj)

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiHash, unsigned __int64 auiData, unsigned int auiSeed);
}

template <class Key, class Value>
struct BSTDefaultScatterTable
{
    struct Entry
    {
        Key key;
        Value value;
        Entry* pNext;
    };

    __forceinline bool GetAt(const Key& arKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        const Entry* pFound = 0;
        if (pEntries)
        {
            size_t uiIndex = static_cast<size_t>(uiCapacity - 1) & uiHash;
            const Entry* pEntry = &pEntries[uiIndex];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key.pData == arKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = (pFound != 0);
        if (bFound)
        {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pSentinel;
    uint64_t pad20;
    Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public Table<Key, Value>
{
};

class hkbEventPayload : public hkReferencedObject
{
public:
    virtual ~hkbEventPayload() {}

protected:
    hkbEventPayload() {}
};

class hkbStringEventPayload : public hkbEventPayload
{
public:
    hkbStringEventPayload() {}
    virtual ~hkbStringEventPayload();

    hkStringPtr m_data;
};

class hkbEventBase
{
public:
    __forceinline hkbEventBase()
        : m_id(-1)
        , m_payload(0)
    {
    }

    __forceinline hkbEventBase(int id, hkbEventPayload* payload = 0)
        : m_id(id)
        , m_payload(payload)
    {
    }

    int m_id;
    hkbEventPayload* m_payload;
};

class hkbEventProperty : public hkbEventBase
{
public:
    __forceinline hkbEventProperty()
        : hkbEventBase()
    {
    }

    __forceinline hkbEventProperty(int id)
        : hkbEventBase(id, 0)
    {
    }

    __forceinline hkbEventProperty(int id, hkbEventPayload* payload)
        : hkbEventBase(id, 0)
    {
        setPayload(payload);
    }

    __forceinline hkbEventProperty(const hkbEventProperty& other)
        : hkbEventBase(other.m_id, 0)
    {
        setPayload(other.m_payload);
    }

    __forceinline ~hkbEventProperty()
    {
        if (m_payload)
        {
            m_payload->removeReference();
        }
        m_payload = 0;
    }

    __forceinline void operator=(const hkbEventProperty& other)
    {
        m_id = other.m_id;
        setPayload(other.m_payload);
    }

    __forceinline void setPayload(hkbEventPayload* payload)
    {
        if (payload)
        {
            payload->addReference();
        }
        if (m_payload)
        {
            m_payload->removeReference();
        }
        m_payload = payload;
    }
};

class hkaAnimatedReferenceFrame : public hkReferencedObject
{
};

class hkaAnnotationTrack
{
public:
    struct Annotation
    {
        float m_time;
        hkStringPtr m_text;
    };

    hkStringPtr m_trackName;
    hkArray<Annotation, hkContainerHeapAllocator> m_annotations;
};

class hkaAnimation : public hkReferencedObject
{
public:
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    hkStringPtr m_originalSkeletonName;
    hkRefPtr<hkaAnimation> m_animation;
    hkArray<short, hkContainerHeapAllocator> m_transformTrackToBoneIndices;
    hkArray<short, hkContainerHeapAllocator> m_floatTrackToFloatSlotIndices;
    hkArray<short, hkContainerHeapAllocator> m_partitionIndices;
    signed char m_blendHint;
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject
{
public:
    struct Trigger
    {
        float m_time;
        hkbEventProperty m_event;
    };

    hkRefPtr<hkaAnimationBinding> m_binding;
    hkArray<Trigger, hkContainerHeapAllocator> m_triggers;
};

namespace BShkbUtils
{
    void ConvertAnimationAnnotations(
        const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>& arEventMap,
        hkbAnimationBindingWithTriggers& arBindingWithTriggers,
        const char*,
        const char*)
    {
        if (arBindingWithTriggers.m_binding)
        {
            const hkaAnimation* pAnimation = arBindingWithTriggers.m_binding->m_animation;
            if (pAnimation)
            {
                unsigned int uiTrackCount = static_cast<unsigned int>(pAnimation->m_annotationTracks.getSize());
                for (unsigned int uiTrack = 0; uiTrack < uiTrackCount; ++uiTrack)
                {
                    const hkaAnnotationTrack& rTrack = pAnimation->m_annotationTracks[uiTrack];
                    unsigned int uiAnnotationCount = static_cast<unsigned int>(rTrack.m_annotations.getSize());
                    for (unsigned int uiAnnotation = 0; uiAnnotation < uiAnnotationCount; ++uiAnnotation)
                    {
                        const hkaAnnotationTrack::Annotation& rAnnotation = rTrack.m_annotations[uiAnnotation];
                        BSFixedString kEventName(rAnnotation.m_text.cString());
                        int iEventId;
                        if (arEventMap.GetAt(kEventName, iEventId))
                        {
                            hkbAnimationBindingWithTriggers::Trigger kTrigger;
                            kTrigger.m_time = rAnnotation.m_time;
                            kTrigger.m_event = hkbEventProperty(iEventId);
                            arBindingWithTriggers.m_triggers.pushBack(kTrigger);
                        }
                        else
                        {
                            const char* pDot = strchr(rAnnotation.m_text.cString(), '.');
                            if (pDot)
                            {
                                char cBuffer[260];
                                strncpy_s(
                                    cBuffer,
                                    static_cast<size_t>(pDot - rAnnotation.m_text.cString()) + 1,
                                    rAnnotation.m_text.cString(),
                                    static_cast<size_t>(pDot - rAnnotation.m_text.cString()));
                                cBuffer[pDot - rAnnotation.m_text.cString()] = '\0';
                                BSFixedString kPrefixEventName(cBuffer);
                                if (arEventMap.GetAt(kPrefixEventName, iEventId))
                                {
                                    hkRefPtr<hkbStringEventPayload> spPayload;
                                    spPayload.setAndDontIncrementRefCount(new hkbStringEventPayload());
                                    spPayload->m_data = pDot + 1;
                                    hkbAnimationBindingWithTriggers::Trigger kTrigger;
                                    kTrigger.m_time = rAnnotation.m_time;
                                    kTrigger.m_event = hkbEventProperty(iEventId, spPayload);
                                    arBindingWithTriggers.m_triggers.pushBack(kTrigger);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_141705430
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
