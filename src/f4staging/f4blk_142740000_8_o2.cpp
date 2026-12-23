// src/f4staging/f4blk_142740000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142748860
namespace f4m_142748860 {
extern "C" {
extern char DAT_142d8dce0;
}

struct BSFixedString {
    void* data;
    ~BSFixedString();
};

extern "C" BSFixedString* FUN_141b41ca0(BSFixedString* str);
extern "C" void FUN_14270a120(void* message);
extern "C" void FUN_14270a140(void* message);
extern "C" int FUN_14275e940(void* context, void* element);

struct ScriptVm {
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual void slot21() = 0;
    virtual void slot22() = 0;
    virtual void slot23() = 0;
    virtual void slot24() = 0;
    virtual void slot25() = 0;
    virtual void slot26() = 0;
    virtual void slot27() = 0;
    virtual void slot28() = 0;
    virtual void slot29() = 0;
    virtual void slot30() = 0;
    virtual void slot31() = 0;
    virtual void slot32() = 0;
    virtual void slot33() = 0;
    virtual void slot34() = 0;
    virtual void slot35() = 0;
    virtual void slot36() = 0;
    virtual void slot37() = 0;
    virtual void slot38() = 0;
    virtual void slot39() = 0;
    virtual void slot40() = 0;
    virtual void slot41() = 0;
    virtual void slot42() = 0;
    virtual void slot43() = 0;
    virtual void slot44() = 0;
    virtual void slot45() = 0;
    virtual void slot46() = 0;
    virtual void slot47() = 0;
    virtual void slot48() = 0;
    virtual void slot49() = 0;
    virtual void slot50() = 0;
    virtual void slot51() = 0;
    virtual void slot52() = 0;
    virtual void slot53() = 0;
    virtual void slot54() = 0;
    virtual void slot55() = 0;
    virtual void slot56() = 0;
    virtual void slot57() = 0;
    virtual void slot58() = 0;
    virtual void slot59() = 0;
    virtual void slot60() = 0;
    virtual void postError(void* message, int severity) = 0;
};

struct PendingArrays {
    void** data;
    char pad[0xbea0 - 0xbe98];
    uint32_t count;

    void** begin() const { void** p = nullptr; if (count) p = data; return p; }
    void** end() const { void** p = nullptr; if (count) p = data + count; return p; }
};

struct SaveData {
    char pad0[0x18];
    void* context;
    char pad1[0xbe90 - 0x20];
    PendingArrays pending;
};

struct WriteContext {
    void* first;
    void* second;
    void* vm;
    bool success;
};

bool FUN_142748860(SaveData* self, void* arg2) {
    WriteContext ctx;
    uintptr_t p = self ? reinterpret_cast<uintptr_t>(&self->context) : 0;
    ctx.second = reinterpret_cast<void*>(p);
    uint32_t count = self->pending.count;
    ctx.first = arg2;
    ctx.vm = self;
    ctx.success = true;

    void** it = self->pending.begin();
    void** end = self->pending.end();
    if (it != end) {
        do {
            if (FUN_14275e940(&ctx, it) != 1)
                break;
            ++it;
        } while (it != end);

        bool result = ctx.success;
        if (!result) {
            FUN_14270a120(&ctx);
            ctx.first = &DAT_142d8dce0;
            BSFixedString* text = reinterpret_cast<BSFixedString*>(&ctx.vm);
            ctx.second = const_cast<char*>("Unable to write arrays to save game");
            FUN_141b41ca0(text);
            reinterpret_cast<ScriptVm*>(self)->postError(&ctx, 2);
            text->~BSFixedString();
            FUN_14270a140(&ctx);
        }
        return result;
    }
    return true;
}
}   // namespace f4m_142748860
