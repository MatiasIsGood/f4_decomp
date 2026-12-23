// src/f4staging/f4blk_141410000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14141f1b0
namespace f4m_14141f1b0 {
struct ScriptErrorContext;
struct CachedErrorMessage;
struct ScriptMachine;

struct ErrorText
{
    void* buffer;
    void* allocator;
};

extern const void* DAT_142db0e50;
void FUN_14270a120(CachedErrorMessage* message);
void FUN_14270a140(CachedErrorMessage* message);
void FUN_141b41ca0(ErrorText* text);
void FUN_141b41e60(ErrorText* text);

struct CachedErrorMessage
{
    const void* dispatch;
    const ScriptErrorContext* context;
    ErrorText text;

    __forceinline CachedErrorMessage(const ScriptErrorContext* source)
    {
        FUN_14270a120(this);
        context = source;
        dispatch = &DAT_142db0e50;
        FUN_141b41ca0(&text);
    }

    void Release()
    {
        FUN_141b41e60(&text);
        FUN_14270a140(this);
    }
};

typedef void (*ReportError)(ScriptMachine*, CachedErrorMessage*, uint32_t, uint32_t);

struct ScriptMachine
{
    ReportError* dispatch;
};

void FUN_14141f1b0(ScriptMachine* machine, const ScriptErrorContext* context, uint32_t stackId, uint32_t severity)
{
    CachedErrorMessage error(context);
    machine->dispatch[60](machine, &error, stackId, severity);
    error.Release();
}
}   // namespace f4m_14141f1b0

// @f4 0x14141f240
namespace f4m_14141f240 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14141f240(char* arg0, char* arg1)
{
    float out1;
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint32_t result2 = (*reinterpret_cast<uint32_t (***)(char*, uint32_t, float*)>(arg0))[4](arg0, 4, &out1);
    if (result2 == 0) {
        float value3 = out1;
        *reinterpret_cast<float*>(arg1) = value3;
    }
}
}   // namespace f4m_14141f240

// @f4 0x14141f270
namespace f4m_14141f270 {
struct DataObject_14141f270;

struct SubObject_14141f270 {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38; 
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78; 
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8; 
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8; 
    void* unk100;                                                    
};

struct MidObject_14141f270 {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38; 
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78; 
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8; 
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0;         
    DataObject_14141f270* unkf8;                                     
};

struct Group58_14141f270 {
    uint64_t unk00, unk08, unk10, unk18;  
};

struct Group78_14141f270 {
    uint64_t unk00, unk08, unk10, unk18;  
};

struct DataObject_14141f270 {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38; 
    uint64_t unk40, unk48, unk50;                                    
    Group58_14141f270 unk58;                                         
    Group78_14141f270 unk78;                                         
};

struct SourceObject_14141f270 {
    SubObject_14141f270* unk00;   
    MidObject_14141f270* unk08;   
    uint16_t unk10;               
};

struct OutSlot_14141f270 {
    void** unk00;                 
};

struct LocalA_14141f270 {
    uint16_t unk00;               
    OutSlot_14141f270** unk08;    
};

struct LocalB_14141f270 {
    void* unk00;                  
    LocalA_14141f270* unk08;      
};

extern "C" {
void* FUN_14008b090(void* object);
void FUN_141b10930(Group78_14141f270* context);
void FUN_14141c650(Group58_14141f270* group, LocalA_14141f270* state);
void FUN_141b10bf0(Group78_14141f270* context);
void* FUN_1404011f0(MidObject_14141f270* context);
void* FUN_1401a5f80();
void FUN_14141d290(void* object, LocalB_14141f270* state);
}

void FUN_14141f270(SourceObject_14141f270* source, OutSlot_14141f270* out)
{
    SubObject_14141f270* sub = source->unk00;
    if (sub != 0) {
        void* result = FUN_14008b090(sub->unk100);
        *out->unk00 = result;
        return;
    }

    uint16_t code = source->unk10;
    OutSlot_14141f270* outCopy = out;
    MidObject_14141f270* context = source->unk08;
    DataObject_14141f270* data = context->unkf8;

    LocalA_14141f270 local;
    local.unk00 = code;
    local.unk08 = &outCopy;

    if (data != 0) {
        Group78_14141f270* lock = &data->unk78;
        FUN_141b10930(lock);
        FUN_14141c650(&data->unk58, &local);
        if (lock != 0)
            FUN_141b10bf0(lock);
    } else {
        void* created = FUN_1404011f0(context);
        if (created != 0) {
            void* extra = FUN_1401a5f80();
            LocalB_14141f270 info;
            info.unk00 = extra;
            info.unk08 = &local;
            FUN_14141d290(created, &info);
        }
    }
}
}   // namespace f4m_14141f270

// @f4 0x14141f340
namespace f4m_14141f340 {
struct ObjA {
    uint8_t pad0[0x100];
    void* target;
};

struct ObjB {
    uint8_t pad0[0xf8];
    void* inner;
};

struct Obj {
    ObjA* a;
    ObjB* b;
    uint16_t val;
};

struct Out {
    uint8_t* ptr;
};

struct Pair {
    uint16_t val;
    uint8_t pad2[0x6];
    Out** out;
};

struct Pair2 {
    void* x;
    Pair* pair;
};

uint8_t FUN_14008b0d0(void* p) throw();
void FUN_141b10930(void* lock) throw();
void FUN_141b10bf0(void* lock) throw();
void FUN_14141c900(void* a, Pair* b) throw();
void* FUN_1404011f0(ObjB* b) throw();
void* FUN_1401a5f80() throw();
void FUN_14141d0e0(void* mgr, Pair2* p) throw();

struct AutoLock {
    void* lock;
    AutoLock(void* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~AutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

void FUN_14141f340(Obj* obj, Out* out)
{
    if (obj->a) {
        *out->ptr = FUN_14008b0d0(obj->a->target);
        return;
    }

    uint16_t v = obj->val;
    Out* localOut = out;
    ObjB* b = obj->b;
    void* inner = b->inner;

    Pair pair;
    pair.val = v;
    pair.out = &localOut;

    if (inner) {
        AutoLock lock((uint8_t*)inner + 0x78);
        FUN_14141c900((uint8_t*)inner + 0x58, &pair);
    } else {
        void* mgr = FUN_1404011f0(b);
        if (mgr) {
            Pair2 pair2;
            pair2.x = FUN_1401a5f80();
            pair2.pair = &pair;
            FUN_14141d0e0(mgr, &pair2);
        }
    }
}
}   // namespace f4m_14141f340

// @f4 0x14141f4e0
namespace f4m_14141f4e0 {
struct ExtraDataList;

struct TESObjectREFR
{
    void* __vftable;                  // 0x00
    char pad[0x100 - 0x08];
    ExtraDataList* spExtraList;       // 0x100
};

struct TESFaction
{
    char pad[0x1a];
    unsigned char cFormType;          // 0x1a
};

struct RefrOrInventoryObj
{
    TESObjectREFR* pRef;              // 0x00
    void* pContainer;                 // 0x08
    unsigned short usUniqueID;        // 0x10
};

// src: PDB 1.10.155 -- ExtraDataList::GetOwner
TESFaction* FUN_14008afa0(ExtraDataList* aExtraList);

// src: PDB 1.10.155 -- GameScript::ReadInventoryObj<lambda>
void FUN_14141f5a0(void* aContainer, unsigned short aUniqueID, const RefrOrInventoryObj** aFunctor);

// Reads extra data from a reference, or falls back to reading an inventory object.
// src: PDB 1.10.155 -- GameScript::`anonymous namespace'::ReadExtraData<lambda>
void FUN_14141f4e0(const RefrOrInventoryObj* aObj, const RefrOrInventoryObj* aFunctor)
{
    if (aObj->pRef != nullptr)
    {
        TESFaction* owner = FUN_14008afa0(aObj->pRef->spExtraList);
        if (owner != nullptr && owner->cFormType == 14)
            aFunctor->pRef->__vftable = owner;
    }
    else
    {
        const RefrOrInventoryObj* aObja = aFunctor;
        FUN_14141f5a0(aObj->pContainer, aObj->usUniqueID, &aObja);
    }
}
}   // namespace f4m_14141f4e0

// @f4 0x14141f540
namespace f4m_14141f540 {
uint64_t FUN_14141fa50(uint64_t, uint32_t, uint64_t);
uint64_t FUN_14008afa0(uint64_t);

void FUN_14141f540(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x100);
        const uint64_t callResult1 = FUN_14008afa0(value2);
        if (!(callResult1 == 0)) {
            const uint8_t value4 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x1a);
            if (!(value4 != 0x2d)) {
                const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
                *reinterpret_cast<uint64_t*>(value5) = callResult1;
                return;
            }
            return;
        }
        return;
    }
    outputValue1 = arg2;
    const uint16_t value3 = *reinterpret_cast<const uint16_t*>(arg1 + 0x10);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t callResult1 = FUN_14141fa50(value4, static_cast<uint32_t>(value3), reinterpret_cast<uintptr_t>(&outputValue1));
    return;
}
}   // namespace f4m_14141f540

// @f4 0x14141f720
namespace f4m_14141f720 {
uint64_t FUN_1404011f0();
uint64_t FUN_1401a5f80();
uint64_t FUN_14141d320(uint64_t, uint64_t);
uint64_t FUN_141b10930(uint64_t);
uint64_t FUN_14141cbb0(uint64_t, uint64_t);
uint64_t FUN_141b10bf0(uint64_t);

void FUN_14141f720(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint16_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState2 localState2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xf8);
    localState1.value1 = static_cast<uint16_t>(arg2);
    localState1.value2 = arg3;
    if (!(value1 == 0)) {
        const uint64_t callResult1 = FUN_141b10930(value1 + 0x78);
        const uint64_t callResult2 = FUN_14141cbb0(value1 + 0x58, reinterpret_cast<uintptr_t>(&localState1));
        if (!(value1 + 0x78 == 0)) {
            const uint64_t callResult3 = FUN_141b10bf0(value1 + 0x78);
            return;
        }
        return;
    }
    const uint64_t callResult1 = FUN_1404011f0();
    if (!(callResult1 == 0)) {
        const uint64_t callResult2 = FUN_1401a5f80();
        localState2.value1 = callResult2;
        localState2.value2 = reinterpret_cast<uintptr_t>(&localState1);
        const uint64_t callResult3 = FUN_14141d320(callResult1, reinterpret_cast<uintptr_t>(&localState2));
        return;
    }
    return;
}
}   // namespace f4m_14141f720

// @f4 0x14141f930
namespace f4m_14141f930 {
uint64_t FUN_1404011f0();
uint64_t FUN_1401a5f80();
uint64_t FUN_14141d0e0(uint64_t, uint64_t);
uint64_t FUN_141b10930(uint64_t);
uint64_t FUN_14141c900(uint64_t, uint64_t);
uint64_t FUN_141b10bf0(uint64_t);

void FUN_14141f930(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint16_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState2 localState2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xf8);
    localState1.value1 = static_cast<uint16_t>(arg2);
    localState1.value2 = arg3;
    if (!(value1 == 0)) {
        const uint64_t callResult1 = FUN_141b10930(value1 + 0x78);
        const uint64_t callResult2 = FUN_14141c900(value1 + 0x58, reinterpret_cast<uintptr_t>(&localState1));
        if (!(value1 + 0x78 == 0)) {
            const uint64_t callResult3 = FUN_141b10bf0(value1 + 0x78);
            return;
        }
        return;
    }
    const uint64_t callResult1 = FUN_1404011f0();
    if (!(callResult1 == 0)) {
        const uint64_t callResult2 = FUN_1401a5f80();
        localState2.value1 = callResult2;
        localState2.value2 = reinterpret_cast<uintptr_t>(&localState1);
        const uint64_t callResult3 = FUN_14141d0e0(callResult1, reinterpret_cast<uintptr_t>(&localState2));
        return;
    }
    return;
}
}   // namespace f4m_14141f930

// @f4 0x14141f9c0
namespace f4m_14141f9c0 {
uint64_t FUN_1404011f0();
uint64_t FUN_1401a5f80();
uint64_t FUN_14141d4d0(uint64_t, uint64_t);
uint64_t FUN_141b10930(uint64_t);
uint64_t FUN_14141ca60(uint64_t, uint64_t);
uint64_t FUN_141b10bf0(uint64_t);

void FUN_14141f9c0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint16_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState2 localState2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xf8);
    localState1.value1 = static_cast<uint16_t>(arg2);
    localState1.value2 = arg3;
    if (!(value1 == 0)) {
        const uint64_t callResult1 = FUN_141b10930(value1 + 0x78);
        const uint64_t callResult2 = FUN_14141ca60(value1 + 0x58, reinterpret_cast<uintptr_t>(&localState1));
        if (!(value1 + 0x78 == 0)) {
            const uint64_t callResult3 = FUN_141b10bf0(value1 + 0x78);
            return;
        }
        return;
    }
    const uint64_t callResult1 = FUN_1404011f0();
    if (!(callResult1 == 0)) {
        const uint64_t callResult2 = FUN_1401a5f80();
        localState2.value1 = callResult2;
        localState2.value2 = reinterpret_cast<uintptr_t>(&localState1);
        const uint64_t callResult3 = FUN_14141d4d0(callResult1, reinterpret_cast<uintptr_t>(&localState2));
        return;
    }
    return;
}
}   // namespace f4m_14141f9c0

// @f4 0x14141fbd0
namespace f4m_14141fbd0 {
uint64_t FUN_1404011f0();
uint64_t FUN_1401a5f80();
uint64_t FUN_14141d290(uint64_t, uint64_t);
uint64_t FUN_141b10930(uint64_t);
uint64_t FUN_14141c650(uint64_t, uint64_t);
uint64_t FUN_141b10bf0(uint64_t);

void FUN_14141fbd0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint16_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState2 localState2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xf8);
    localState1.value1 = static_cast<uint16_t>(arg2);
    localState1.value2 = arg3;
    if (!(value1 == 0)) {
        const uint64_t callResult1 = FUN_141b10930(value1 + 0x78);
        const uint64_t callResult2 = FUN_14141c650(value1 + 0x58, reinterpret_cast<uintptr_t>(&localState1));
        if (!(value1 + 0x78 == 0)) {
            const uint64_t callResult3 = FUN_141b10bf0(value1 + 0x78);
            return;
        }
        return;
    }
    const uint64_t callResult1 = FUN_1404011f0();
    if (!(callResult1 == 0)) {
        const uint64_t callResult2 = FUN_1401a5f80();
        localState2.value1 = callResult2;
        localState2.value2 = reinterpret_cast<uintptr_t>(&localState1);
        const uint64_t callResult3 = FUN_14141d290(callResult1, reinterpret_cast<uintptr_t>(&localState2));
        return;
    }
    return;
}
}   // namespace f4m_14141fbd0
