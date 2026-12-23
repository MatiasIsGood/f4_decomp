// src/f4staging/f4blk_141400000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"

// @f4 0x14140a380
namespace f4m_14140a380 {
class BGSKeyword;
class BGSLocation;
class BGSListForm;
template <int HandleType, int HandleBits>
class BSUntypedPointerHandle {};
template <class T, class Handle>
class BSPointerHandle {
public:
    uint64_t value;
};

class TESForm {
public:
    uint64_t formIdentity;
    uint64_t formFlags;
    uint64_t formIdAndType;
    uint64_t formData;
};

class TESFullName {
public:
    void** vtable;
};

class BGSMessage : public TESForm, public TESFullName {};

namespace BSScript {
class IVirtualMachine;
struct Variable {
    union {
        uint64_t value;
        struct {
            uint32_t type;
            uint32_t padding;
        };
    };
    uint64_t data;
};
}

namespace BSScript {
class IVirtualMachine {
public:
    void** vtable;
};
}

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetHandle();
};

struct WorkshopMenuText {
    char* data;
    uint32_t length;
};

extern "C" bool FUN_140044040(WorkshopMenuText*, const char*, size_t);
extern "C" bool FUN_140c01480(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>&, const BGSKeyword*, const WorkshopMenuText&, const BGSLocation*, const BGSListForm*, const BGSListForm*, bool, bool, bool, bool, bool, BSScript::IVirtualMachine*, unsigned int);
extern "C" void FUN_141b0f2e0(void*, void*, bool);
extern "C" void FUN_141b0f450(char*, unsigned int*);
extern "C" void FUN_142936bcc(void (*)());
extern "C" void FUN_142bd23c0();

extern char DAT_142c4bb83[];
extern BSScript::Variable DAT_145a69250;
extern unsigned int DAT_145a69260;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

namespace GameScript {
namespace {
bool latentMem_ObjectReference_OpenWorkshopSettlementMenu(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, BGSKeyword* arg1, BGSMessage* arg2, BGSLocation* arg3) { // src: PC_PDB_2019 0x14140a380
    WorkshopMenuText text;
    text.data = 0;
    text.length = 0;
    const char* messageText;
    if (arg2 != 0) {
        messageText = reinterpret_cast<const char* (*)(TESFullName*)>(arg2->TESFullName::vtable[8])(static_cast<TESFullName*>(arg2));
    } else {
        messageText = DAT_142c4bb83;
    }
    FUN_140044040(&text, messageText, 0);

    bool shown = FUN_140c01480(apSelf->GetHandle(), arg1, text, arg3, 0, 0, false, true, false, false, false, apVM, auiStackID);

    if (!shown) {
        if ((DAT_145a69260 & 1) == 0) {
            DAT_145a69260 |= 1;
            DAT_145a69250.value = 0;
            DAT_145a69250.type = 0;
            DAT_145a69250.data = 0;
            FUN_142936bcc(FUN_142bd23c0);
        }
        reinterpret_cast<void (*)(BSScript::IVirtualMachine*, unsigned int, BSScript::Variable*)>(apVM->vtable[49])(apVM, auiStackID, &DAT_145a69250);
    }

    char* textBuffer = text.data;
    if (textBuffer != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, textBuffer, false);
    }
    return true;
}
}
}
}   // namespace f4m_14140a380

// @f4 0x14140a6b0
namespace f4m_14140a6b0 {
typedef uint64_t vfunc_t(...);

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
bool FUN_140044040(uint8_t *, char *, uint64_t);
void FUN_14014faf0(uint8_t *, uint8_t *, uint8_t *);
struct Handle_14140a6b0 { uint32_t handle; };
struct Owner_14140a6b0 { Handle_14140a6b0 FUN_140411410(); };
uint32_t FUN_140c01630(const Handle_14140a6b0 &, uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, bool, bool, bool, bool, bool, uint8_t *, uint32_t);
void FUN_141b0f2e0(uint8_t *, uint8_t *, bool);
void FUN_141b0f450(char *, uint32_t *);

uint32_t FUN_14140a6b0(uint8_t *a1,uint32_t a2,Owner_14140a6b0 *a3,uint8_t *a4, int64_t a5,uint8_t *a6,uint8_t *a7,uint8_t *a8, bool a9,bool a10,bool a11,bool a12,bool a13)
{
    uint8_t *v1;
    uint32_t v2;
    char *v3;
    struct { uint8_t *f0; uint32_t f1; } m_s18;

    m_s18.f0 = (uint8_t *)0x0;
    m_s18.f1 = 0;
    FUN_140044040((uint8_t *)&m_s18.f0,"",0);
    if (a5 != 0) {
        v3 = (char *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(a5 + 0x20) + 0x40)))(a5 + 0x20);
        FUN_140044040((uint8_t *)&m_s18.f0,v3,0);
        if ((short)m_s18.f1 == 0) {
            FUN_14014faf0((uint8_t *)(a5 + 0x30),(uint8_t *)&m_s18.f0,(uint8_t *)0x0);
        }
    }
    v2 = FUN_140c01630(a3->FUN_140411410(),a4,(uint8_t *)&m_s18.f0, a6,a7,a8,a9,a10,a11,a12,a13,a1, a2);
    v1 = m_s18.f0;
    if (m_s18.f0 != (uint8_t *)0x0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450((char *)(&DAT_1438cc980),(uint32_t *)&DAT_1438cce00);
        }
        FUN_141b0f2e0((uint8_t *)&DAT_1438cc980,v1,false);
    }
    return v2;
}
}   // namespace f4m_14140a6b0
