// src/f4staging/f4blk_141b80000_8_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTEventSource.h"
#include <Windows.h>
#include <cstring>

// @f4 0x141b88d20
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_141b88d20 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

template<class T, template<class> class RefCount> class BSTSmartPointer;
template<class T> struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
    struct Info
    {
        FILETIME ModifyTime;
        FILETIME CreateTime;
        uint64_t uiFileSize;
    };

    enum ErrorCode : int;
    class LocationTraverser;

    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual void UnknownVirtual08();
        virtual void UnknownVirtual10();
        virtual void UnknownVirtual18();
        virtual ErrorCode DoGetInfo(Info& arInfo);
    };

    class Stream : public StreamBase {};
    class AsyncStream : public StreamBase {};

    class Location
    {
    public:
        virtual ~Location();
        virtual void UnknownVirtual08();
        virtual void UnknownVirtual10();
        virtual void UnknownVirtual18();
        virtual void UnknownVirtual20();
        virtual void UnknownVirtual28();
        virtual void UnknownVirtual30();
        virtual ErrorCode DoGetInfo(const char* apPath, Info& arResult, LocationTraverser* apTraverser);
        virtual ErrorCode DoDelete(const char* apPath);

        bool bMounted;
    };

    class LooseFileLocation : public Location
    {
    public:
        BSFixedString Prefix;
        unsigned int uiMinimumAsyncPacketSize;
        bool bAsyncSupported;
    };

    class CacheEvent
    {
    public:
        unsigned int uiUnknown00;  // meaning unknown
        const BSFixedString* pUnknown08;  // meaning unknown
        float fUnknown10;  // meaning unknown
        const BSFixedString* pUnknown18;  // meaning unknown
    };

    class CacheDrive : public Location
    {
    public:
        static void VMessage(const char* apFormat, ...);

        class Op : public BSIntrusiveRefCounted
        {
        public:
            virtual ~Op();

            uint64_t uiUnknown10;  // meaning unknown
            BSFixedString sUnknown18;  // meaning unknown
            AsyncStream* pUnknown20;  // meaning unknown
            Stream* pUnknown28;  // meaning unknown
            Location& rUnknown30;  // meaning unknown
            StreamBase* pUnknown38;  // meaning unknown
            unsigned int uiUnknown40;  // meaning unknown
        };

        struct ValidateContext
        {
            uint64_t uiPartitionFreeSpace[2];  // Partition counters in the recorded layout.
            LooseFileLocation* pPartitionsA[2];
            CacheDrive& rCacheDrive;
            uint64_t uiTotalSize;
            uint64_t uiInitialTargetPriority;
            bool bFullyCached;
        };

        class Task;

        // Fields initialized by the CacheDrive constructor.
        uint64_t uiUnknown10;  // meaning unknown
        unsigned int uiUnknown18;  // meaning unknown
        LooseFileLocation* pUnknown20;  // meaning unknown
        unsigned int uiUnknown28;  // meaning unknown
    };
}

template<>
class BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSResource::CacheDrive::Op* pPtr;
};

typedef BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> CacheOpPointer;

template<>
class BSTArray<CacheOpPointer, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Remove(unsigned int auiIndex, unsigned int auiCount);
};

template<>
class BSTEventSource<BSResource::CacheEvent>
{
public:
    void Notify(const BSResource::CacheEvent& arEvent);
};

class BSResource::CacheDrive::Task : public BSIntrusiveRefCounted
{
public:
    virtual ~Task();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18(uint64_t auiTotal);

    bool ValidateFiles(ValidateContext& arCtx);

private:
    static bool InfoEqual(const Info& arCached, const Info& arSource);
    static void OnValid(const CacheOpPointer& arOp, CacheDrive& arDrive);
    BSTArray<CacheOpPointer, BSTArrayHeapAllocator> Ops;
};

extern "C" BSTEventSource<BSResource::CacheEvent> DAT_145c08c90;
extern "C" const char DAT_142e13f68[];
extern "C" const char DAT_142e13f98[];
extern "C" const char DAT_142e13fd8[];

extern "C" const char DAT_142c4bb83[];

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty(DAT_142c4bb83);
    return empty;
}

// src: PC_PDB_2019 0x141b88d20
bool BSResource::CacheDrive::Task::ValidateFiles(ValidateContext& arCtx)
{
    Info sourceInfo;
    sourceInfo.uiFileSize = 0;
    memset(&sourceInfo.ModifyTime, 0, sizeof(sourceInfo.ModifyTime));
    memset(&sourceInfo.CreateTime, 0, sizeof(sourceInfo.CreateTime));
    Info cachedInfo;
    cachedInfo.uiFileSize = 0;
    memset(&cachedInfo.ModifyTime, 0, sizeof(cachedInfo.ModifyTime));
    memset(&cachedInfo.CreateTime, 0, sizeof(cachedInfo.CreateTime));
    BSTArray<CacheOpPointer, BSTArrayHeapAllocator>& rOps = Ops;
    CacheOpPointer* pOp = rOps.size == 0 ? nullptr : static_cast<CacheOpPointer*>(rOps.data);
    uint64_t uiTotal = 0;
    arCtx.bFullyCached = false;
    bool bFoundCachedFile = false;

    while (pOp != (rOps.size == 0 ? nullptr : static_cast<CacheOpPointer*>(rOps.data) + rOps.size))
    {
        StreamBase* pStream = pOp->pPtr->pUnknown20;
        if (!pStream)
            pStream = pOp->pPtr->pUnknown28;

        if (pStream && pStream->DoGetInfo(sourceInfo) == 0)
        {
            bool bCached = false;
            const unsigned int uiCount = arCtx.rCacheDrive.uiUnknown28;
            for (unsigned int i = 0; i < uiCount; ++i)
            {
                LooseFileLocation* pPartition = i < arCtx.rCacheDrive.uiUnknown28 ? arCtx.rCacheDrive.pUnknown20 + i : nullptr;
                if (!bCached)
                {
                    const char* pCachePath = pOp->pPtr->sUnknown18.QString();
                    if (pPartition->DoGetInfo(pCachePath, cachedInfo, nullptr) == 0 &&
                        InfoEqual(cachedInfo, sourceInfo) && cachedInfo.uiFileSize == sourceInfo.uiFileSize)
                    {
                        VMessage(DAT_142e13f98, i, pOp->pPtr->sUnknown18.QString());
                        OnValid(*pOp, arCtx.rCacheDrive);

                        CacheEvent event;
                        event.uiUnknown00 = 3;
                        event.pUnknown08 = &pOp->pPtr->sUnknown18;
                        event.fUnknown10 = 100.0f;
                        event.pUnknown18 = &pPartition->Prefix;
                        DAT_145c08c90.Notify(event);
                        bCached = true;
                        bFoundCachedFile = true;
                        continue;
                    }
                }
                const char* pPath = pOp->pPtr->sUnknown18.QString();
                if (pPartition->DoDelete(pPath) == 0)
                    VMessage(DAT_142e13fd8, i, pOp->pPtr->sUnknown18.QString());
            }
            if (bCached)
            {
                const unsigned int uiIndex = static_cast<unsigned int>(pOp - static_cast<CacheOpPointer*>(rOps.data));
                rOps.Remove(uiIndex, 1);
                pOp = rOps.size == 0 ? nullptr : static_cast<CacheOpPointer*>(rOps.data) + uiIndex;
                arCtx.uiTotalSize -= sourceInfo.uiFileSize;
                continue;
            }
            if (pOp->pPtr->uiUnknown40 < arCtx.uiInitialTargetPriority)
                uiTotal += sourceInfo.uiFileSize;
            pOp->pPtr->uiUnknown10 = sourceInfo.uiFileSize;
            ++pOp;
        }
        else
        {
            VMessage(DAT_142e13f68, pOp->pPtr->sUnknown18.QString());
            const unsigned int uiCount = arCtx.rCacheDrive.uiUnknown28;
            for (unsigned int i = 0; i < uiCount; ++i)
            {
                const char* pPath = pOp->pPtr->sUnknown18.QString();
                LooseFileLocation* pPartition = i < arCtx.rCacheDrive.uiUnknown28 ? arCtx.rCacheDrive.pUnknown20 + i : nullptr;
                pPartition->DoDelete(pPath);
            }
            const unsigned int uiIndex = static_cast<unsigned int>(pOp - static_cast<CacheOpPointer*>(rOps.data));
            rOps.Remove(uiIndex, 1);
            pOp = rOps.size == 0 ? nullptr : static_cast<CacheOpPointer*>(rOps.data) + uiIndex;
            arCtx.uiTotalSize -= sourceInfo.uiFileSize;
        }
    }

    const bool bHasOps = Ops.size != 0;
    if (!bHasOps)
    {
        if (bFoundCachedFile)
            arCtx.bFullyCached = true;

        const BSFixedString& rPath = BSShaderDataEmptyPath();
        const BSFixedString& rPrefix = BSShaderDataEmptyPath();
        CacheEvent event;
        event.uiUnknown00 = 4;
        event.pUnknown08 = &rPath;
        event.fUnknown10 = 0.0f;
        event.pUnknown18 = &rPrefix;
        DAT_145c08c90.Notify(event);
    }
    UnknownVirtual18(uiTotal);
    return bHasOps;
}
}   // namespace f4m_141b88d20
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
