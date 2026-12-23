// src/f4staging/f4blk_141780000_7_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"

// @f4 0x141787460
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141787460 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141787460
// hknpSignedDistanceFieldCollisionDetector::collideWithChildren: asks the signed distance field shape B for the
// contacts of the query body A (in B's space), then builds the jacobians from those contacts and the child caches.

class hkThreadLocalBlockStreamAllocator;
class hknpCollisionCacheStream;
class hknpCollisionCacheWriter;
struct hknpJacobianConsumer;
struct hknpCsContactJacInjector;

class hkBlockStreamBase
{
public:
    class Block;
    class Range;

    class Stream
    {
    public:
        Stream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks = false)
        {
            initBlockStream(tlAllocator, zeroNewBlocks);
        }

        void initBlockStream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks);
        void clear(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);

        hkThreadLocalBlockStreamAllocator* m_allocator;       // 00
        int m_numTotalElements;                               // 08
        Stream* m_blockStreamPpu;                             // 10
        hkBool m_partiallyFreed;                              // 18
        hkBool m_zeroNewBlocks;                               // 19
        hkBool m_isLocked;                                    // 1a
        hkBool m_spuWronglySentConsumedBlockStreamBack;       // 1b
        hkInplaceArrayAligned16<Block*, 24> m_blocks;         // 20
    };

    // src: reasoned (only m_blockStream at 00 is used here; the other fields are assumed)
    class Writer
    {
    public:
        Writer() : m_blockStream(0) {}

        void setToStartOfStream(hkThreadLocalBlockStreamAllocator* tlAllocator, Stream* blockStream);
        void finalize();

        Stream* m_blockStream;          // 00
        Block* m_currentBlock;          // 08
        int m_currentByteLocation;      // 10
        int m_currentBlockNumElems;     // 14
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;   // 18
        hkBool m_finalized;             // 20
    };

    class Reader
    {
    public:
        void setToStartOfStream(const Stream* stream);

        const Block* m_currentBlock;                // 00
        const char* m_currentByteLocation;          // 08
        int m_numElementsToReadInThisBlock;         // 10
        int m_numElementsToReadInOtherBlocks;       // 14
        const Stream* m_blockStream;                // 18
    };

    class Consumer : public Reader
    {
    public:
        void setToRange(hkThreadLocalBlockStreamAllocator* tlAllocator, Stream* stream, Stream* streamPpu,
                        const Range* range);

        Stream* m_consumedStream;                   // 20
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;   // 28
        int m_numElementsToFree;                    // 30
    };

    class Range
    {
    public:
        Block* m_startBlock;                // 00
        hkUint16 m_startByteOffset;         // 08
        hkUint16 m_startBlockNumElements;   // 0a
        int m_numElements;                  // 0c
    };
};

struct hknpBody
{
    hkTransformf m_transform;                 // 00
    hkUint8 m_pad40[0x36];                    // 40
    hkUint16 m_maxTimDistance;                // 76
};

struct hknpCdBody
{
    const hknpBody* m_body;                   // 00
    const void* m_rootShape;                  // 08
    const void* m_material;                   // 10
    const void* m_motion;                     // 18
    hkUint32 m_shapeKey;                      // 20
    hkUint32 m_shapeKeyPadding;               // 24
    const void* m_quality;                    // 28
    const class hknpShape* m_leafShape;       // 30
    const hkTransformf* m_transform;          // 38
};

class hknpShape : public hkReferencedObject
{
public:
    // src: reasoned
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    // src: reasoned (vtable slot 18 of the signed distance field shape)
    virtual int getSignedDistanceContacts(const hknpCdBody& queryBody, hkReal maxDistance, int vertexIdOffset,
                                          hkBlockStreamBase::Writer* contactWriter) const;
};

class hknpCollisionCacheStream : public hkBlockStreamBase::Stream {};

struct hknpCompositeCollisionCache
{
    hkUint8 m_pad00[0x20];
    hkBlockStreamBase::Range m_childCacheRange;     // 20
};

class hknpModifierManagerListener
{
public:
    // src: reasoned
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void onJacobiansBuilt(hknpCsContactJacInjector* jacInjector);
};

class hknpModifierManager
{
public:
    hkUint8 m_pad000[0x568];
    hknpModifierManagerListener* m_listener;   // 568
};

class hknpSimulationThreadContext
{
public:
    hkUint8 m_pad000[0x30];
    hknpModifierManager* m_modifierManager;              // 30
    hkUint8 m_pad038[0x270 - 0x38];
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;  // 270
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;  // 278
};

class hknpModifierSharedData
{
public:
    hkUint8 m_pad00[0x18];
    const hknpSolverInfo* m_solverInfo;                  // 18
};

class hknpInternalCollideSharedData : public hknpModifierSharedData {};

class hknpCollideTimers
{
public:
    // src: reasoned (16-byte timer records; collideWithChildren uses record 11)
    struct Timer
    {
        hkUint32 m_ticks;       // 00
        hkUint32 m_disabled;    // 04
        hkUint32 m_count;       // 08
        hkUint32 m_padding;     // 0c
    };

    Timer m_timers[12];
};

// src: reasoned (the PDB lists the scoped timer local _multiTimerHelper486; its type name is not known)
struct hknpMultiTimerHelper
{
    hknpMultiTimerHelper(hknpCollideTimers* timers, hkUlong timerIndex) : m_timers(timers), m_timerIndex(timerIndex)
    {
        if (!m_timers->m_timers[m_timerIndex].m_disabled)
        {
            m_start = (hkUint32)__rdtsc();
        }
    }

    ~hknpMultiTimerHelper()
    {
        hknpCollideTimers::Timer& timer = m_timers->m_timers[m_timerIndex];
        if (!timer.m_disabled)
        {
            hkUint32 now = (hkUint32)__rdtsc();
            hkUint32 ticks = (m_start > now) ? now - m_start - 1 : now - m_start;
            timer.m_ticks += ticks;
            timer.m_count++;
        }
    }

    hknpCollideTimers* m_timers;
    hkUlong m_timerIndex;
    hkUint32 m_start;
};

class hknpCompositeCollisionDetector
{
public:
    virtual void vf00();
};

class hknpSignedDistanceFieldCollisionDetector : public hknpCompositeCollisionDetector
{
public:
    virtual void collideWithChildren(const hknpSimulationThreadContext& tl,
                                     const hknpInternalCollideSharedData& sharedData, hknpCdBody* __restrict cdBodyA,
                                     const hknpShape* shapeA, hknpCdBody* __restrict cdBodyB,
                                     const hknpShape* shapeB, hknpCompositeCollisionCache* cdCache,
                                     hknpCollisionCacheStream* childCdCacheStream,
                                     hknpCollisionCacheStream* childCdCacheStreamPpu,
                                     hknpCollisionCacheWriter* childCdCacheWriter,
                                     hknpJacobianConsumer* __restrict jacobianConsumer,
                                     hknpCsContactJacInjector* __restrict jacInjector,
                                     hknpCollideTimers* __restrict collideTimers);
};

extern "C" hkSimdFloat32 DAT_143828610;

// buildSdfJacobians
void FUN_141787750(const hknpSimulationThreadContext& tl, const hknpInternalCollideSharedData& sharedData,
                       const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB, hkBlockStreamBase::Reader* contactReader,
                       hkBlockStreamBase::Consumer* cvxCachesReader, hknpCollisionCacheWriter* childCdCacheWriter,
                       hknpCsContactJacInjector* jacInjector);

void hknpSignedDistanceFieldCollisionDetector::collideWithChildren(const hknpSimulationThreadContext& tl,
    const hknpInternalCollideSharedData& sharedData, hknpCdBody* __restrict cdBodyA, const hknpShape* shapeA,
    hknpCdBody* __restrict cdBodyB, const hknpShape* shapeB, hknpCompositeCollisionCache* cdCache,
    hknpCollisionCacheStream* childCdCacheStream, hknpCollisionCacheStream* childCdCacheStreamPpu,
    hknpCollisionCacheWriter* childCdCacheWriter, hknpJacobianConsumer* __restrict jacobianConsumer,
    hknpCsContactJacInjector* __restrict jacInjector, hknpCollideTimers* __restrict collideTimers)
{
    hknpMultiTimerHelper _multiTimerHelper486(collideTimers, 11);

    cdBodyA->m_leafShape = shapeA;
    cdBodyB->m_leafShape = shapeB;

    hkBlockStreamBase::Stream contactStream(tl.m_tempAllocator);
    {
        hkBlockStreamBase::Writer contactWriter;
        contactWriter.setToStartOfStream(tl.m_tempAllocator, &contactStream);

        const hkSimdFloat32 linearTimToDistance = sharedData.m_solverInfo->m_linearTimToDistance;
        hkSimdFloat32 timA;
        timA.setFromUint16(cdBodyA->m_body->m_maxTimDistance);
        hkSimdFloat32 timB;
        timB.setFromUint16(cdBodyB->m_body->m_maxTimDistance);
        const hkSimdFloat32 tolerance = DAT_143828610;

        hkTransformf bTa;
        bTa.setMulInverseMul(cdBodyB->m_body->m_transform, cdBodyA->m_body->m_transform);

        hkSimdFloat32 maxDistanceSr = (timB + timA) * linearTimToDistance + tolerance;
        hkReal maxDistance;
        maxDistanceSr.store<1>(&maxDistance);

        hknpCdBody queryBody = *cdBodyA;
        queryBody.m_transform = &bTa;

        shapeB->getSignedDistanceContacts(queryBody, maxDistance, 0, &contactWriter);
        contactWriter.finalize();
    }

    {
        hkBlockStreamBase::Reader contactReader;
        contactReader.setToStartOfStream(&contactStream);

        hkBlockStreamBase::Consumer cvxCachesReader;
        cvxCachesReader.setToRange(tl.m_heapAllocator, childCdCacheStream, childCdCacheStreamPpu,
                                   &cdCache->m_childCacheRange);

        FUN_141787750(tl, sharedData, *cdBodyA, *cdBodyB, &contactReader, &cvxCachesReader, childCdCacheWriter,
                          jacInjector);
    }

    tl.m_modifierManager->m_listener->onJacobiansBuilt(jacInjector);

    contactStream.clear(tl.m_tempAllocator);
}
}   // namespace f4m_141787460
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
