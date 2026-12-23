#include "f4_common.h"

void operator delete(void*, void*) throw();

extern void* (*DAT_1465a34b8)(size_t size);

struct RequestTag {
    uint8_t unused;
};

struct Source {
    void* pVtable;
};

struct Handle {
    void* pSource;
    void* pReserved;
    void* pState;
    void* pCallback;

    Handle(Source* apSource);
    ~Handle();
};

struct JobBase {
    uint64_t m_field00;
    uint64_t m_field08;
    uint64_t m_field10;
    uint64_t m_field18;
    uint64_t m_field20;
    uint64_t m_field28;
    uint64_t m_field30;
    uint64_t m_field38;
    uint64_t m_field40;
    uint64_t m_field48;
    uint64_t m_field50;
    uint64_t m_field58;
    uint64_t m_field60;
    uint64_t m_field68;
    uint64_t m_field70;
    uint64_t m_field78;
    uint64_t m_field80;
    uint64_t m_field88;
    uint64_t m_field90;
    uint64_t m_field98;
    uint64_t m_fieldA0;
    uint64_t m_fieldA8;
    uint64_t m_fieldB0;
    uint64_t m_fieldB8;
    uint64_t m_fieldC0;
    uint64_t m_fieldC8;
    uint64_t m_fieldD0;
    uint64_t m_fieldD8;
    uint64_t m_fieldE0;
    uint64_t m_fieldE8;
    uint64_t m_fieldF0;
    uint64_t m_fieldF8;
    uint64_t m_field100;
    uint64_t m_field108;
    uint64_t m_field110;
    uint64_t m_field118;
};

namespace bnet {
    struct SessionContext { uint32_t uiValue; };
    struct Completion;
    class UnlinkAccountFlow : public JobBase, public Source {
    public:
        static void* operator new(size_t, void* apMem) {
            return apMem;
        }

        UnlinkAccountFlow(
            const SessionContext& arContext,
            const void* apUser,
            const uint32_t& arId,
            uint32_t auiFlags,
            const char* apName,
            const void* const& arpOwner,
            const Completion& arDone);

        uint64_t m_flowField128;
        uint64_t m_flowField130;
        uint64_t m_flowField138;
        uint64_t m_flowField140;
        uint64_t m_flowField148;
        uint64_t m_flowField150;
        uint64_t m_flowField158;
        uint64_t m_flowField160;
        uint64_t m_flowField168;
    };
}

class JobRunner;
namespace FUN_1425aed20 {
    struct JobPtr {
        void* pObj;
        void (*pDeleter)(void*);

        explicit JobPtr(bnet::UnlinkAccountFlow* apFlow);
        void Enqueue(::JobRunner& arRunner) const;
    };
}

class JobRunner {
public:
    virtual void Submit(const FUN_1425aed20::JobPtr& arJob);
};

inline void FUN_1425aed20::JobPtr::Enqueue(JobRunner& arRunner) const {
    arRunner.Submit(*this);
}

struct RuntimeBlock {
    uint64_t m_q0;
    uint64_t m_q1;
    uint64_t m_q2;
    uint64_t m_q3;
    uint64_t m_q4;
    uint64_t m_q5;
    uint64_t m_q6;
    uint64_t m_q7;
};

struct BNetClient {
    uint64_t m_header0;
    uint64_t m_header8;
    JobRunner m_runner;
    uint64_t m_after18;
    RuntimeBlock m_blk0;
    RuntimeBlock m_blk1;
    RuntimeBlock m_blk2;
    RuntimeBlock m_blk3;
    RuntimeBlock m_blk4;
    RuntimeBlock m_blk5;
    RuntimeBlock m_blk6;
    RuntimeBlock m_blk7;
    RuntimeBlock m_blk8;
    RuntimeBlock m_blk9;
    RuntimeBlock m_blk10;
    RuntimeBlock m_blk11;
    RuntimeBlock m_blk12;
    uint64_t m_tail0;
    uint64_t m_tail1;
    uint64_t m_tail2;
    uint64_t m_tail3;
    uint64_t m_tail4;
    uint64_t m_tail5;
    uint64_t m_tail6;
    uint64_t m_tail7;
    uint64_t m_tail8;
    uint64_t m_tail9;
    void* pTargetSlot;
};

extern BNetClient* DAT_1466a3978;

// src: PC_PDB_2019 0x1426057d0
Handle FUN_1426057d0(const void* apUser, const uint32_t& arId, uint32_t auiFlags, const char* apName, const bnet::Completion& arDone) {
    bnet::SessionContext kContext;
    const void* pTargetSlot = &DAT_1466a3978->pTargetSlot;
    void* pMem = DAT_1465a34b8(sizeof(bnet::UnlinkAccountFlow));
    bnet::UnlinkAccountFlow* pFlow =
        new (pMem) bnet::UnlinkAccountFlow(kContext, apUser, arId, auiFlags, apName, pTargetSlot, arDone);
    BNetClient* pClient = DAT_1466a3978;
    FUN_1425aed20::JobPtr(pFlow).Enqueue(pClient->m_runner);
    return Handle(pFlow);
}
