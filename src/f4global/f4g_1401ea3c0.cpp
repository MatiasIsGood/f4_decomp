#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiRefObject.h"

extern "C" const char DAT_1436dba00[];
extern "C" const BSFixedString DAT_145c08ef8;
extern "C" const BSFixedString DAT_145c08f00;

void FUN_141b41ca0(BSFixedString* string);
void FUN_141b41e60(BSFixedString* string);
bool operator!=(const BSFixedString& lhs, const char* rhs);

struct SegmentBoneNames;
void FUN_1401ec390(SegmentBoneNames* names);

struct SegmentBoneNames
{
    SegmentBoneNames() : size(0), freeCount(0), lastFree(0), terminator(DAT_1436dba00), entries(0) {}
    ~SegmentBoneNames() { FUN_1401ec390(this); }

    uint32_t allocatorData;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    const void* terminator;
    uint64_t allocatorState;
    void* entries;
};

struct SegmentBaseBone
{
    SegmentBaseBone() { FUN_141b41ca0(&name); }
    ~SegmentBaseBone() { FUN_141b41e60(&name); }

    BSFixedString name;
};

class BSGeometrySegmentData;

class BSGeometrySegmentFlagData
{
public:
    BSGeometrySegmentFlagData& operator=(const BSGeometrySegmentFlagData& rhs);
    void SetAllSegmentBoneNames(const BSFixedString& name);
    const char* GetSegmentBoneName(uint32_t segmentID) const;
    void SetSegmentBoneName(uint32_t segmentID, const BSFixedString& name);
    void ApplyTo(BSGeometrySegmentData& segmentData) const;

    uint64_t reserved;
    SegmentBoneNames segmentBones;
    SegmentBaseBone baseBone;
};

class BSGeometrySegmentData : public NiRefObject
{
public:
    bool GetSegmentEnabled(uint32_t segment, uint32_t subSegment) const;
    uint32_t GetSubSegmentCount(uint32_t segment) const;
    void StoreSegmentState(BSGeometrySegmentFlagData& flags);

    unsigned char pad10[0x18];
    uint32_t numDraws;
    uint32_t numSegments;
    uint32_t totalNumSegments;
    uint32_t totalNumPrimitives;
    unsigned char pad38[5];
    bool ignoreSegments;

    uint32_t GetSegmentCount() const { return ignoreSegments ? 1 : numSegments; }
    uint32_t GetDrawCount() const { return ignoreSegments && totalNumPrimitives > 0 ? 1 : numDraws; }
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& rhs)
    {
        T* incoming = rhs.object;
        T* previous = object;
        if (previous != incoming)
        {
            if (incoming)
                incoming->IncRefCount();
            object = incoming;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return object; }
    T& operator*() const { return *object; }

private:
    T* object;
};

class VatsEffectTarget
{
public:
    struct GeometrySegmentState
    {
        NiPointer<BSGeometrySegmentData> segment;
        BSGeometrySegmentFlagData flags;
    };

    unsigned char pad00[0x38];
    BSGeometrySegmentFlagData parts;
    unsigned char pad70[0x30];
    bool partiallyLit;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add();
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

struct SegmentLightingVisitor
{
    VatsEffectTarget* target;
    BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>* savedStates;
    uint32_t* drawCount;

    int FUN_1401ea3c0(const NiPointer<BSGeometrySegmentData>& aspSegment) const;
};

// src: PC_PDB_2019 0x1401ea3c0
int SegmentLightingVisitor::FUN_1401ea3c0(const NiPointer<BSGeometrySegmentData>& aspSegment) const
{
    if (target->partiallyLit)
    {
        const uint32_t stateIndex = savedStates->Add();
        (*savedStates)[stateIndex].segment = aspSegment;
        (*savedStates)[stateIndex].flags.SetAllSegmentBoneNames(DAT_145c08ef8);
        aspSegment->StoreSegmentState((*savedStates)[stateIndex].flags);

        const VatsEffectTarget* effectTarget = target;
        BSGeometrySegmentFlagData newMask;
        newMask = effectTarget->parts;

        const uint32_t segmentCount = aspSegment->GetSegmentCount();
        for (uint32_t segment = 0; segment < segmentCount; ++segment)
        {
            const uint8_t segmentByte = static_cast<uint8_t>(segment);
            const uint32_t segmentID = (uint32_t(segmentByte) << 16) | 0xff00;
            const uint32_t subSegmentCount = aspSegment->GetSubSegmentCount(segment);
            if (subSegmentCount != 0)
            {
                const bool restoreBone = DAT_145c08f00 != newMask.GetSegmentBoneName(segmentID);
                newMask.SetSegmentBoneName(segmentID, DAT_145c08f00);

                for (uint32_t subSegment = 0; subSegment < subSegmentCount; ++subSegment)
                {
                    const uint32_t subSegmentID =
                        ((uint32_t(segmentByte) << 8) | static_cast<uint8_t>(subSegment)) << 8;
                    const BSFixedString* boneName;
                    if (!aspSegment->GetSegmentEnabled(segment, subSegment))
                        boneName = &DAT_145c08f00;
                    else if (restoreBone)
                        boneName = &DAT_145c08ef8;
                    else
                        continue;
                    newMask.SetSegmentBoneName(subSegmentID, *boneName);
                }
            }
        }
        newMask.ApplyTo(*aspSegment);
    }

    *drawCount += aspSegment->GetDrawCount();
    return 1;
}
