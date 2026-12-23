// src/f4staging/f4blk_140110000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x14011b060
namespace f4m_14011b060 {
// True when the second argument is 0xFF000000 or above; the first argument is not read.
bool FUN_14011b060(void* a_unused, unsigned int a_value)
{
	return a_value >= 0xFF000000u;
}
}   // namespace f4m_14011b060

// @f4 0x14011b070
namespace f4m_14011b070 {
// FUN_14011b070: runs after all files are loaded: finishes every form, runs the init jobs per form type,
// sorts one form list and clears the load-time state.

struct Form {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t formType;
};

struct FormArray : BSTArrayHeapAllocator, BSTArrayBase {
    Form** begin() { return size == 0 ? 0 : (Form**)data; }
    Form** end() { return size == 0 ? 0 : (Form**)data + size; }
};

struct FormRange {
    FormRange(FormArray& forms) : first(forms.begin()), last(forms.end()) {}
    Form** first;
    Form** last;
};

struct DataHandler {
    uint8_t unk00[0x68];
    FormArray formArrays[0x9f];
};

struct Player {
    virtual void Unk000();
    uint8_t unk08[0xc8];
    void* unkD0;
    void* unkD8;
    void* unkE0;
};

struct Holder {
    uint8_t unk00[0x30];
    void* unk30;
};

struct Tag {
    uint8_t value;
};

typedef void JobFunction(void*);
typedef int FormCompare(Form**, Form**);

void FUN_140d3b7a0();
void FUN_140030760(void* a);
void FUN_140152bc0(Form* form);
Form* FUN_14006b2a0();
void* FUN_140d1d780(void* a);
Holder* FUN_1403a5f60();
void FUN_141ca3a10(void* a, int b);
void FUN_1405e07d0(Form* form);
void FUN_1401293d0(DataHandler* handler);
void FUN_141b503d0(void* jobs, JobFunction* function, int64_t arg, const char* name);
void FUN_141b50480(void* jobs, int mode);
void FUN_141b50500(void* jobs, int a, int b);
void FUN_141b50520(void* jobs);
void FUN_141b50370(void* jobs);
void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_1400fde70(void* a);
void FUN_1405aa3b0(void* a);
void FUN_1404a2010(void* a);
void ProcessRegisteredObjects();
void FUN_1405a6160();
void FUN_140563aa0();
Form* FUN_14012adf0();
Form* FUN_14012ad40();
uint32_t FUN_14011f850(FormArray* forms, FormCompare* compare, uint32_t low, uint32_t high);
void FUN_14011f940(FormArray* forms, FormCompare* compare, uint32_t low, uint32_t high);
void* FUN_140152c90(int type);
void FUN_1408035f0();
void FUN_140803440();
void* FUN_14002d460(void* a, void* b);
void* FUN_14002d510(void* a, void* b);
void FUN_140129c30(void* a, Tag* b);
void FUN_140129f30(void* a, Tag* b);
void FUN_140127750(void* a);
void FUN_1401223b0(void* a, void** b);
void FUN_140603780(Form* form);

void FUN_140128480(void*);
void FUN_140128380(void*);
void FUN_140128350(void*);
void FUN_140128290(void*);
void FUN_1401282f0(void*);
void FUN_1401284f0(void*);
int FUN_14011eec0(Form**, Form**);
extern "C" void DAT_140128370(void*);
extern "C" void DAT_140128640(void*);

extern void* DAT_1458ced70;
extern void* DAT_1458d0ac0;
extern uint8_t DAT_1458d3310;
extern void* DAT_145fff088;
extern void* DAT_1458d31b0;
extern void* DAT_145aa4288;
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_1458d0aa0;
extern void* DAT_1459d9850;
extern void* DAT_1458d3070;
extern void* DAT_1458cec80;
extern void* DAT_1458cec78;
extern uint8_t* DAT_1458cec18;
extern uint8_t DAT_1458ced00;
extern uint8_t DAT_1458cec90;
extern uint8_t* DAT_1438ccfd0;
extern __declspec(thread) uint8_t DAT_146a8c6f8;

static inline void HeapFree(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(block, false);
}

void FUN_14011b070(DataHandler* handler)
{
    FUN_140d3b7a0();
    FUN_140030760(DAT_1458ced70);

    {
        FormRange range(handler->formArrays[0x6f]);
        for (Form** it = range.first; it != range.last; ++it) {
            if (*it)
                FUN_140152bc0(*it);
        }
    }
    FUN_140152bc0(FUN_14006b2a0());
    {
        FormRange range(handler->formArrays[0x5e]);
        for (Form** it = range.first; it != range.last; ++it) {
            if (*it)
                FUN_140152bc0(*it);
        }
    }
    {
        FormRange range(handler->formArrays[0x80]);
        for (Form** it = range.first; it != range.last; ++it) {
            if (*it)
                FUN_140152bc0(*it);
        }
    }
    {
        FormRange range(handler->formArrays[0x90]);
        for (Form** it = range.first; it != range.last; ++it) {
            if (*it)
                FUN_140152bc0(*it);
        }
    }

    if (!DAT_1458d0ac0)
        DAT_1458d0ac0 = FUN_140d1d780(&DAT_1458d3310);
    if (FUN_1403a5f60()) {
        void* value = ((Player*)FUN_14006b2a0())->unkD0;
        FUN_1403a5f60()->unk30 = value;
    }
    FUN_141ca3a10(DAT_145fff088, 5);

    {
        FormRange range(handler->formArrays[0x50]);
        for (Form** it = range.first; it != range.last; ++it) {
            if (*it)
                FUN_1405e07d0(*it);
        }
    }
    FUN_1401293d0(handler);

    FUN_141b503d0(DAT_1458d31b0, FUN_140128480, 0x38, "InitsJob");
    FUN_141b50480(DAT_1458d31b0, 1);
    FUN_141b503d0(DAT_1458d31b0, FUN_140128480, 9, "InitsJob");
    FUN_141b503d0(DAT_1458d31b0, FUN_140128480, 0x11, "InitsJob");
    FUN_141b503d0(DAT_1458d31b0, FUN_140128480, 0x4e, "InitsJob");
    FUN_141b503d0(DAT_1458d31b0, FUN_140128380, 0, "InitStoryNodes");
    FUN_141b50480(DAT_1458d31b0, 2);
    FUN_141b50480(DAT_1458d31b0, 1);
    for (uint32_t type = 1; type < 0x9f; ++type) {
        switch (type) {
        case 0x09:
        case 0x11:
        case 0x16:
        case 0x17:
        case 0x1d:
        case 0x2d:
        case 0x38:
        case 0x4a:
        case 0x4e:
        case 0x50:
        case 0x5a:
        case 0x5e:
        case 0x68:
        case 0x69:
        case 0x6f:
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x7e:
        case 0x80:
        case 0x90:
            break;
        default:
            FUN_141b503d0(DAT_1458d31b0, FUN_140128480, (int)type, "InitsJob");
            break;
        }
    }
    FUN_141b50480(DAT_1458d31b0, 2);
    FUN_141b50480(DAT_1458d31b0, 1);
    FUN_141b503d0(DAT_1458d31b0, FUN_140128480, 0x17, "InitsJob");
    FUN_141b503d0(DAT_1458d31b0, FUN_140128480, 0x1d, "InitsJob");
    FUN_141b503d0(DAT_1458d31b0, FUN_140128480, 0x69, "InitsJob");
    FUN_141b503d0(DAT_1458d31b0, FUN_140128480, 0x7e, "InitsJob");
    FUN_141b503d0(DAT_1458d31b0, FUN_140128480, 0x5a, "InitsJob");
    FUN_141b503d0(DAT_1458d31b0, FUN_140128480, 0x2d, "InitsJob");
    FUN_141b50480(DAT_1458d31b0, 2);
    FUN_141b503d0(DAT_1458d31b0, FUN_140128480, 0x68, "InitsJob");
    FUN_141b50480(DAT_1458d31b0, 1);
    FUN_141b503d0(DAT_1458d31b0, DAT_140128370, 0, "InitAV");
    if (FUN_1400fde70(DAT_145aa4288))
        FUN_141b503d0(DAT_1458d31b0, FUN_140128350, 0, "GetNVInfoMap");
    FUN_141b50480(DAT_1458d31b0, 2);
    FUN_141b503d0(DAT_1458d31b0, DAT_140128640, 0, "TemplateActorBC");
    FUN_141b50480(DAT_1458d31b0, 1);
    FUN_141b503d0(DAT_1458d31b0, FUN_140128480, 0x50, "InitsJob");
    FUN_141b503d0(DAT_1458d31b0, FUN_140128290, 0, "CopyPhasesAndActions");
    FUN_141b50480(DAT_1458d31b0, 2);
    FUN_141b503d0(DAT_1458d31b0, FUN_1401282f0, 0, "ExtInit");
    FUN_141b503d0(DAT_1458d31b0, FUN_1401284f0, 0, "IntInit");
    FUN_141b50500(DAT_1458d31b0, 0, 0);
    FUN_141b50520(DAT_1458d31b0);

    void* jobs = DAT_1458d31b0;
    if (jobs) {
        FUN_141b50370(jobs);
        HeapFree(jobs);
        DAT_1458d31b0 = 0;
    }

    FUN_1405aa3b0(DAT_1458d0aa0);
    FUN_1404a2010(DAT_1459d9850);
    ProcessRegisteredObjects();
    FUN_1405a6160();
    FUN_140563aa0();
    FUN_140152bc0(FUN_14012adf0());
    FUN_140152bc0(FUN_14012ad40());

    FormArray* sorted = &handler->formArrays[0x11];
    if (sorted->size > 1) {
        uint32_t high = sorted->size - 1;
        if (0 < high) {
            uint32_t middle = FUN_14011f850(sorted, FUN_14011eec0, 0, high);
            if (0 < middle)
                FUN_14011f940(sorted, FUN_14011eec0, 0, middle - 1);
            if (middle < sorted->size - 1)
                FUN_14011f940(sorted, FUN_14011eec0, middle + 1, high);
        }
    }

    DAT_1458d3070 = 0;
    Player* object = (Player*)FUN_140152c90(0x14);
    (*(void (**)(Player*, void*))(*(uint8_t**)object + 0x550))(object, object->unkE0);

    if (!DAT_146a8c6f8) {
        FUN_1408035f0();
        {
            Tag unused = Tag();
            void* table = DAT_1458cec80;
            if (!table) {
                table = FUN_14002d460(&DAT_1458ced00, DAT_1458cec18 + 0x10);
                DAT_1458cec80 = table;
            }
            FUN_140129c30((uint8_t*)table + 0x10, &unused);
        }
        FUN_140127750(DAT_1438ccfd0 + 0x180);
        {
            void* source = DAT_1438ccfd0 + 0x100;
            void* target = (uint8_t*)source + 0x22600;
            for (size_t count = 0x20; count; --count)
                FUN_1401223b0(target, &source);
        }
        if (!DAT_146a8c6f8) {
            Tag unused = Tag();
            void* table = DAT_1458cec78;
            if (!table) {
                table = FUN_14002d510(&DAT_1458cec90, DAT_1458cec18 + 0x10);
                DAT_1458cec78 = table;
            }
            FUN_140129f30((uint8_t*)table + 0x10, &unused);
        }
    }

    {
        FormRange range(*sorted);
        for (Form** it = range.first; it != range.last; ++it) {
            Form* form = *it;
            if (form && form->formType == 0x11)
                FUN_140603780(form);
        }
    }
    FUN_140803440();
}
}   // namespace f4m_14011b070
