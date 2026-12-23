// src/f4staging/f4blk_140710000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14071c730
namespace f4m_14071c730 {
struct Info {
    int FUN_140729520();
    int FUN_1407295d0();
};
struct Pkg {
    char pad[0x40]; Info* info; char pad2[0x78]; int type;
    int FUN_14071c730();
};
int Pkg::FUN_14071c730() {
    Info* i = info;
    if (!i) return 0;
    if (i->FUN_140729520() == 0 || i->FUN_140729520() == 3 || i->FUN_140729520() == 6) return 1;
    int n = i->FUN_1407295d0();
    if (n > 0) return n;
    if (type == 0x1a) return 1;
    if (type == 2 || type == 3 || type == 0x18) return 0x7fffffff;
    return 0;
}
}   // namespace f4m_14071c730

// @f4 0x14071c7d0
namespace f4m_14071c7d0 {
// A package's data block.  src: reasoned name
struct PACKAGE_DATA {
    uint8_t m_pad000[4];
    int8_t type;   // +0x04
};

// A package (an AI behaviour).  src: PC_PDB_2019 0x14071c7d0
class TESPackage {
public:
    // Whether this package interrupts the current one.  src: PC_PDB_2019 0x14071c7d0
    bool IsInterruptPackage();

    uint8_t m_pad000[0x20];
    PACKAGE_DATA PackData;   // +0x20
};

// Every package type in the interrupt range is an interrupt package except 26
// and 30.
bool TESPackage::IsInterruptPackage()
{
    bool result = false;

    switch (PackData.type)
    {
    case 20: case 21: case 22: case 23: case 24: case 25:
    case 27: case 28: case 29:
    case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 38:
        result = true;
        break;
    case 26:
    case 30:
        break;
    }

    return result;
}
}   // namespace f4m_14071c7d0

// @f4 0x14071c830
namespace f4m_14071c830 {
// src: TESPackage::CalculateProcedureType, reasoned from the New Vegas twin (same switch on package type)

enum
{
    kACTI = 0x1B,
    kCONT = 0x1F,
    kDOOR = 0x20,
    kSTAT = 0x24,
    kSCOL = 0x25,
    kTREE = 0x28,
    kFLOR = 0x29,
    kFURN = 0x2A,
    kNPC_ = 0x2D,
    kTERM = 0x37
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* initState);
void* AllocateDefaultAlignedBytes(size_t size);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern "C" const char DAT_142cfbfe0[];

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    uint32_t refCount;        // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement((long*)&refCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    void* unk30; void* unk38; void* unk40; void* unk48; void* unk50; void* unk58;
    void* unk60; void* unk68; void* unk70; void* unk78; void* unk80; void* unk88;
    void* unk90; void* unk98; void* unkA0; void* unkA8; void* unkB0; void* unkB8;
    void* unkC0; void* unkC8; void* unkD0; void* unkD8;
    TESForm* baseForm;        // E0
};

class RefPointer
{
public:
    RefPointer() : ptr(0) {}
    void Release() { static_cast<BSHandleRefObject*>(ptr)->DecRefHandle(); }
    TESObjectREFR* ptr;
};

class ObjectRefHandle;
void FUN_14000ac90(const ObjectRefHandle& handle, RefPointer& out);
static inline RefPointer LookupRef(const ObjectRefHandle& handle)
{
    RefPointer ref;
    FUN_14000ac90(handle, ref);
    return ref;
}

class ObjectRefHandle
{
public:
    ObjectRefHandle(uint32_t h) : handle(h) {}
    uint32_t handle;
};

void FUN_14000ac90(const ObjectRefHandle& handle, RefPointer& out);

class PackageLocation
{
public:
    int FUN_140729520();
    TESForm* FUN_140729530();
    int FUN_140729550();
    ObjectRefHandle FUN_14072a210();
};
void FUN_1407293e0(PackageLocation* loc);

class PackageTarget
{
public:
    uint64_t unk00;
    uint32_t unk08;
    int32_t unk0C;
};
PackageTarget* FUN_1407264f0(void* mem);

class PackageData
{
public:
    virtual ~PackageData();
};

class PackageProcedure;
int FUN_140726610(PackageProcedure* p);
void* FUN_140726700(PackageProcedure* p);
void* FUN_1407267b0(PackageProcedure* p);
int FUN_140726810(PackageProcedure* p);

class TESPackage
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID();

    void* sourceFiles;        // 08
    uint32_t flags;           // 10
    uint32_t formID;          // 14
    uint16_t inGameFormFlags; // 18
    uint8_t formType;         // 1A
    uint8_t unk1B;            // 1B
    uint32_t unk1C;           // 1C
    uint32_t packFlags;       // 20
    int8_t type;              // 24
    uint8_t interruptOverride;// 25
    uint8_t preferredSpeed;   // 26
    uint16_t foBehaviorFlags; // 28
    uint16_t typeSpecificFlags; // 2A
    PackageData* data;        // 30
    PackageTarget* target;    // 38
    PackageLocation* location;// 40
    void* unk48; void* unk50; void* unk58; void* unk60; void* unk68; void* unk70;
    void* unk78; void* unk80; void* unk88; void* unk90; void* unk98; void* unkA0;
    void* unkA8; void* unkB0; void* unkB8;
    int32_t procedureType;    // C0

    PackageProcedure* FUN_140717ee0();
    void FUN_14071c830(TESObjectREFR* actor);
};

static inline void FreeHeap(void* p)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(p, false);
}

void TESPackage::FUN_14071c830(TESObjectREFR* actor)
{
    switch (type)
    {
    case 18:
    case 19:
        procedureType = 0x2E;
        break;
    case 5:
        procedureType = 1;
        break;
    case 6:
        procedureType = 0;
        break;
    case 0:
        if (!location)
        {
            PackageTarget* t = target;
            if (t && t->unk0C != 0)
                procedureType = 1;
            else
                procedureType = 0;
            break;
        }
        else
        {
            bool isObject = false;
            if (location->FUN_14072a210().handle == 0 && !location->FUN_140729530() && !location->FUN_140729550())
                break;
            switch (location->FUN_140729520())
            {
            case 0:
                {
                    RefPointer ref = LookupRef(location->FUN_14072a210());
                    if (ref.ptr)
                    {
                        switch (ref.ptr->baseForm->cFormType)
                        {
                        case kNPC_:
                            procedureType = 0x14;
                            ref.Release();
                            return;
                        case kACTI: case kCONT: case kDOOR: case kSTAT: case kSCOL:
                        case kTREE: case kFLOR: case kFURN: case kTERM:
                            isObject = true;
                            break;
                        }
                        ref.Release();
                    }
                }
                break;
            case 3:
                if (actor)
                {
                    switch (actor->baseForm->cFormType)
                    {
                    case kNPC_:
                        procedureType = 0x14;
                        return;
                    case kACTI: case kCONT: case kDOOR: case kSTAT: case kSCOL:
                    case kTREE: case kFLOR: case kFURN: case kTERM:
                        isObject = true;
                        break;
                    }
                }
                break;
            case 1:
                switch (location->FUN_140729530()->cFormType)
                {
                default:
                    procedureType = 0x18;
                    return;
                case kNPC_:
                    procedureType = 0x14;
                    return;
                case kACTI: case kDOOR: case kSTAT: case kSCOL:
                case kTREE: case kFLOR: case kFURN: case kTERM:
                    isObject = true;
                    break;
                }
                break;
            case 2:
                switch (location->FUN_140729550())
                {
                case 25:
                    procedureType = 0x14;
                    return;
                case 1: case 5: case 9: case 10: case 26: case 27:
                    isObject = true;
                    break;
                default:
                    procedureType = 0x18;
                    return;
                }
                break;
            }
            if (isObject)
                procedureType = 2;
            else
                procedureType = 3;
        }
        break;
    case 3:
        procedureType = 5;
        break;
    case 4:
        procedureType = 4;
        break;
    case 1:
        if (location)
        {
            PackageProcedure* p = FUN_140717ee0();
            if (p && (FUN_140726610(p) == 6 || FUN_140726700(p) || FUN_1407267b0(p) || FUN_140726810(p)))
                procedureType = 7;
            else
                procedureType = 0x2B;
        }
        else
            procedureType = -1;
        break;
    case 15:
    case 28:
        procedureType = 0xA;
        break;
    case 2:
        {
            bool isNPC = false;
            if (location)
            {
                switch (location->FUN_140729520())
                {
                case 0:
                    {
                        RefPointer ref = LookupRef(location->FUN_14072a210());
                        if (ref.ptr)
                        {
                            TESForm* base = ref.ptr->baseForm;
                            if (base && base->cFormType == kNPC_)
                                isNPC = true;
                            ref.Release();
                        }
                    }
                    break;
                case 1:
                    if (location->FUN_140729530() && location->FUN_140729530()->cFormType == kNPC_)
                        isNPC = true;
                    break;
                case 2:
                    if (location->FUN_140729550() == 25)
                        isNPC = true;
                    break;
                case 3:
                    if (actor && actor->baseForm && actor->baseForm->cFormType == kNPC_)
                        isNPC = true;
                    break;
                }
                if (isNPC)
                    procedureType = 8;
                else
                    procedureType = 9;
            }
            else
                procedureType = -1;
        }
        break;
    case 20: procedureType = 0xC; break;
    case 21: procedureType = 0xB; break;
    case 23: procedureType = 0x12; break;
    case 26: procedureType = 0x13; break;
    case 27: procedureType = 0x17; break;
    case 7: procedureType = 0x19; break;
    case 8: procedureType = 0x1A; break;
    case 16: procedureType = 0x2A; break;
    case 9: procedureType = 0x1C; break;
    case 29: procedureType = 0x1D; break;
    case 22: procedureType = 0x11; break;
    case 10: procedureType = 0x1E; break;
    case 24: procedureType = 0xE; break;
    case 30: procedureType = 0x1F; break;
    case 31: procedureType = 0x22; break;
    case 12: procedureType = 0x23; break;
    case 13: procedureType = 0x24; break;
    case 32: procedureType = 0x25; break;
    case 33: procedureType = 0x26; break;
    case 14: procedureType = 0x27; break;
    case 34: procedureType = 0x28; break;
    case 35: procedureType = 0x29; break;
    case 36: procedureType = 0x2C; break;
    case 39: procedureType = 0x2F; break;
    case 41: procedureType = 0x15; break;
    case 42: procedureType = 0x16; break;
    case 43: procedureType = 0x20; break;
    case 44: procedureType = 0x33; break;
    default:
        procedureType = -1;
        break;
    }

    if (procedureType == -1)
    {
        char buffer[260];
        FormatTextBuffer(buffer, sizeof(buffer), DAT_142cfbfe0, GetFormEditorID());
        procedureType = 0;
        if (type != 6)
        {
            delete data;
            data = 0;
            PackageLocation* loc = location;
            if (loc)
            {
                FUN_1407293e0(loc);
                FreeHeap(loc);
            }
            location = 0;
            if (!target)
            {
                void* mem = AllocateDefaultAlignedBytes(0x20);
                target = mem ? FUN_1407264f0(mem) : 0;
            }
            typeSpecificFlags = 0;
            type = 6;
        }
    }
}
}   // namespace f4m_14071c830
