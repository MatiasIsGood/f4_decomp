#include "f4_common.h"

inline void* operator new(size_t, void* apMem)
{
    return apMem;
}
void operator delete(void*, void*);

extern void* (*DAT_1465a34b8)(size_t size);

struct Source
{
    void* pVtable;
    uint8_t m_sourceData[0x1f8 - 8];
};

struct Handle
{
    void* pSource;
    void* pReserved;
    void* pState;
    void* pCallback;

    Handle(Source* apSource);
    ~Handle();
};

struct JobBase
{
    uint8_t m_baseData[0x178];
};

struct __declspec(align(8)) OptionalPlatform
{
    int m_value;
    bool m_hasValue;

    OptionalPlatform(int aiValue, bool abHasValue)
    {
        m_hasValue = abHasValue;
        m_value = aiValue;
    }
};

struct SessionContext
{
    uint32_t uiValue;
};

struct _FUN_142616660 : public JobBase, public Source
{
    _FUN_142616660(
        const SessionContext& arContext,
        void* apUser,
        const void* apMeta,
        const OptionalPlatform& arPlatform,
        const void* apPayload,
        void* apStream,
        void* apTransferData,
        size_t auiSize,
        void* apUserContext,
        const void* const& arpUploader,
        void* apCallback);
};

class JobRunner;
namespace FUN_1425aed20
{
    struct JobPtr
    {
        void* pObj;
        void (*pDeleter)(void*);

        explicit JobPtr(_FUN_142616660* apFlow);
        void Enqueue(::JobRunner& arRunner) const;
    };
}

class JobRunner
{
public:
    virtual void Submit(const FUN_1425aed20::JobPtr& arJob);
};

inline void FUN_1425aed20::JobPtr::Enqueue(JobRunner& arRunner) const
{
    arRunner.Submit(*this);
}

struct BNetClient
{
    void* m_header[2];
    JobRunner m_runner;
    uint8_t m_clientState[0x3b0 - 0x18];
    void* pTargetSlot;
};

extern BNetClient* DAT_1466a3978;

namespace bnet
{
    struct Ugc
    {
        static Handle UploadContentByChunks(
            void* apUser,
            const void* apMeta,
            int aiPlatform,
            const void* apPayload,
            void* apStream,
            void* apTransferData,
            size_t auiSize,
            void* apUserContext,
            void* apCallback);
    };
}

// src: sibling overload of 0x1425e57f0 (bnet::Ugc::UploadContentByChunks)
Handle bnet::Ugc::UploadContentByChunks(
    void* apUser,
    const void* apMeta,
    int aiPlatform,
    const void* apPayload,
    void* apStream,
    void* apTransferData,
    size_t auiSize,
    void* apUserContext,
    void* apCallback)
{
    SessionContext kContext;
    const void* pTargetSlot = &DAT_1466a3978->pTargetSlot;
    void* pMem = DAT_1465a34b8(sizeof(_FUN_142616660));
    _FUN_142616660* pFlow =
        new (pMem) _FUN_142616660(kContext, apUser, apMeta, OptionalPlatform(aiPlatform, true),
                                  apPayload, apStream, apTransferData, auiSize, apUserContext, pTargetSlot, apCallback);
    BNetClient* pClient = DAT_1466a3978;
    FUN_1425aed20::JobPtr(pFlow).Enqueue(pClient->m_runner);
    return Handle(pFlow);
}