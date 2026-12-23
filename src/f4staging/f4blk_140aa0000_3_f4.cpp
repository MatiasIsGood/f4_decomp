// src/f4staging/f4blk_140aa0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <new>

// @f4 0x140aa3dc0
namespace f4m_140aa3dc0 {
extern "C" {
    void __fastcall FUN_141b41e60(void* s); // ??1BSFixedString@@QEAA@XZ
    void __fastcall FUN_141b427e0(void* s); // ??1BSFixedStringCS@@QEAA@XZ
    void __fastcall FUN_140a8c770(void* arr); // ?Clear_140a8c770@_SmallArr_140a8c770@@QEAAXXZ
}

struct SmallArr_140a8c770 {
    uint8_t data[0x90];
    inline ~SmallArr_140a8c770() { FUN_140a8c770(this); }
};

struct BSFixedString {
    const char* data;
    inline ~BSFixedString() { FUN_141b41e60(this); }
};

struct BSFixedStringCS {
    const char* data;
    inline ~BSFixedStringCS() { FUN_141b427e0(this); }
};

struct QuickContainerStateData {
    SmallArr_140a8c770 arr;
    BSFixedStringCS m_90;
    BSFixedString m_98;
    BSFixedStringCS m_a0;
    uint8_t unk1[0x10];

    QuickContainerStateData() {}
    QuickContainerStateData(const QuickContainerStateData& o);
};

struct OptionalStateData {
    uint8_t valBuf[sizeof(QuickContainerStateData)];
    bool bSet;
    uint8_t unk0[7];

    inline QuickContainerStateData* ptr() { return reinterpret_cast<QuickContainerStateData*>(valBuf); }
    inline ~OptionalStateData() {
        if (bSet) {
            ptr()->~QuickContainerStateData();
        }
    }
};

struct Sink {
    virtual void v0();
    virtual uint32_t ReceiveEvent(const void* ev, void* src);
};

struct QuickContainerSource_140aa3dc0 {
    uint64_t unk0;
    QuickContainerStateData m_08;
    uint8_t m_c0;
    uint8_t unk1[7];
    BSSpinLock m_c8;

    uint32_t ProcessEvent(Sink** ppSink);
};

// src: PC_PDB_2019 0x140aa3dc0
uint32_t QuickContainerSource_140aa3dc0::ProcessEvent(Sink** ppSink) {
    BSAutoLock<BSSpinLock> guard(m_c8);
    Sink* sink = *ppSink;
    if (m_c0) {
        OptionalStateData ev;
        ev.bSet = false;
        new (ev.ptr()) QuickContainerStateData(m_08);
        ev.bSet = true;
        sink->ReceiveEvent(&ev, nullptr);
    } else {
        OptionalStateData ev;
        ev.bSet = false;
        sink->ReceiveEvent(&ev, nullptr);
    }
    return 0;
}
}   // namespace f4m_140aa3dc0
