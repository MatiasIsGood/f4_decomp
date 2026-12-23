// src/f4staging/f4blk_142a60000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x142a65100
namespace f4m_142a65100 {
extern float DAT_145a05ff4;
extern float DAT_145a06000;

void FUN_142a65100()
{
    DAT_145a06000 = DAT_145a05ff4;
}
}   // namespace f4m_142a65100

// @f4 0x142a65120
namespace f4m_142a65120 {
extern float DAT_145a05ff4;
extern float DAT_145a06004;

void FUN_142a65120()
{
    DAT_145a06004 = DAT_145a05ff4;
}
}   // namespace f4m_142a65120

// @f4 0x142a65140
namespace f4m_142a65140 {
extern float DAT_145a05ff0;
extern float DAT_145a06060;
extern float DAT_145a06064;
extern float DAT_145a06068;

// Fills three global settings from one at startup.
void FUN_142a65140()
{
    DAT_145a06060 = DAT_145a05ff0;
    DAT_145a06064 = DAT_145a05ff0;
    DAT_145a06068 = DAT_145a05ff0;
}
}   // namespace f4m_142a65140

// @f4 0x142a65170
namespace f4m_142a65170 {
extern float DAT_14374425c;
extern float DAT_145a06050;
extern float DAT_145a06054;
extern float DAT_145a06058;

// Fills three global settings from one at startup.
void FUN_142a65170()
{
    DAT_145a06050 = DAT_14374425c;
    DAT_145a06054 = DAT_14374425c;
    DAT_145a06058 = DAT_14374425c;
}
}   // namespace f4m_142a65170

// @f4 0x142a651a0
namespace f4m_142a651a0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbdeb0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a651a0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbdeb0);
}
}   // namespace f4m_142a651a0

// @f4 0x142a651d0
namespace f4m_142a651d0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a651d0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a651d0

// @f4 0x142a651e0
namespace f4m_142a651e0 {
void FUN_142bbdf10();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a651e0()
{
    FUN_142936bcc(FUN_142bbdf10);
}
}   // namespace f4m_142a651e0

// @f4 0x142a651f0
namespace f4m_142a651f0 {
void FUN_142bbdf20();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a651f0()
{
    FUN_142936bcc(FUN_142bbdf20);
}
}   // namespace f4m_142a651f0

// @f4 0x142a65200
namespace f4m_142a65200 {
void FUN_142bbdf30();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a65200()
{
    FUN_142936bcc(FUN_142bbdf30);
}
}   // namespace f4m_142a65200

// @f4 0x142a65210
namespace f4m_142a65210 {
void FUN_142bbdf40();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a65210()
{
    FUN_142936bcc(FUN_142bbdf40);
}
}   // namespace f4m_142a65210

// @f4 0x142a65220
namespace f4m_142a65220 {
void FUN_142bbdf50();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a65220()
{
    FUN_142936bcc(FUN_142bbdf50);
}
}   // namespace f4m_142a65220

// @f4 0x142a65230
namespace f4m_142a65230 {
extern unsigned char DAT_145a06078[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a65230()
{
	FUN_1414a5bf0(DAT_145a06078, 0);
}
}   // namespace f4m_142a65230

// @f4 0x142a65240
namespace f4m_142a65240 {
extern float DAT_1437444b0;
extern float DAT_145a06070;

// Derives one global setting from another at startup.
void FUN_142a65240()
{
    DAT_145a06070 = 1.0f / DAT_1437444b0;
}
}   // namespace f4m_142a65240

// @f4 0x142a65260
namespace f4m_142a65260 {
extern float DAT_145a06070;
extern float DAT_145a06090;
extern float DAT_145a06094;
extern float DAT_145a06098;

// Fills three global settings from one at startup.
void FUN_142a65260()
{
    DAT_145a06090 = DAT_145a06070;
    DAT_145a06094 = DAT_145a06070;
    DAT_145a06098 = DAT_145a06070;
}
}   // namespace f4m_142a65260

// @f4 0x142a65290
namespace f4m_142a65290 {
extern float DAT_1437444b0;
extern float DAT_145a06080;
extern float DAT_145a06084;
extern float DAT_145a06088;

void FUN_142a65290()
{
    const float initialValue = DAT_1437444b0;
    DAT_145a06080 = initialValue;
    DAT_145a06084 = initialValue;
    DAT_145a06088 = initialValue;
}
}   // namespace f4m_142a65290

// @f4 0x142a652c0
namespace f4m_142a652c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbdf60();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a652c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbdf60);
}
}   // namespace f4m_142a652c0

// @f4 0x142a652f0
namespace f4m_142a652f0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a652f0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a652f0

// @f4 0x142a65300
namespace f4m_142a65300 {
extern char DAT_142bbdfc0;
void FUN_142936bcc(void *object);

void FUN_142a65300() { FUN_142936bcc(&DAT_142bbdfc0); }
}   // namespace f4m_142a65300

// @f4 0x142a65310
namespace f4m_142a65310 {
void FUN_142bbdfd0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a65310()
{
    FUN_142936bcc(FUN_142bbdfd0);
}
}   // namespace f4m_142a65310

// @f4 0x142a65320
namespace f4m_142a65320 {
void FUN_142bbdfe0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a65320()
{
    FUN_142936bcc(FUN_142bbdfe0);
}
}   // namespace f4m_142a65320

// @f4 0x142a65330
namespace f4m_142a65330 {
void FUN_142bbdff0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a65330()
{
    FUN_142936bcc(FUN_142bbdff0);
}
}   // namespace f4m_142a65330

// @f4 0x142a65340
namespace f4m_142a65340 {
void FUN_142bbe000();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a65340()
{
    FUN_142936bcc(FUN_142bbe000);
}
}   // namespace f4m_142a65340

// @f4 0x142a65350
namespace f4m_142a65350 {
void FUN_142bbe010();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a65350()
{
    FUN_142936bcc(FUN_142bbe010);
}
}   // namespace f4m_142a65350

// @f4 0x142a65360
namespace f4m_142a65360 {
extern float DAT_145a060a8;
extern float DAT_145a060b4;

// Derives one global setting from another at startup.
void FUN_142a65360()
{
    DAT_145a060b4 = DAT_145a060a8 * 15.0f;
}
}   // namespace f4m_142a65360

// @f4 0x142a65380
namespace f4m_142a65380 {
extern float DAT_143744514;
extern float DAT_145a060a8;

void FUN_142a65380()
{
    DAT_145a060a8 = DAT_143744514;
}
}   // namespace f4m_142a65380

// @f4 0x142a653a0
namespace f4m_142a653a0 {
extern unsigned char DAT_145a060a0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a653a0()
{
	FUN_1414a5bf0(DAT_145a060a0, 0);
}
}   // namespace f4m_142a653a0

// @f4 0x142a653b0
namespace f4m_142a653b0 {
extern float DAT_143744550;
extern float DAT_145a060bc;

// Derives one global setting from another at startup.
void FUN_142a653b0()
{
    DAT_145a060bc = 1.0f / DAT_143744550;
}
}   // namespace f4m_142a653b0

// @f4 0x142a653d0
namespace f4m_142a653d0 {
extern float DAT_145a060b4;
extern float DAT_145a060b8;

void FUN_142a653d0()
{
    DAT_145a060b8 = DAT_145a060b4;
}
}   // namespace f4m_142a653d0

// @f4 0x142a653f0
namespace f4m_142a653f0 {
extern float DAT_145a060a8;
extern float DAT_145a060ac;

void FUN_142a653f0()
{
    DAT_145a060ac = DAT_145a060a8;
}
}   // namespace f4m_142a653f0

// @f4 0x142a65410
namespace f4m_142a65410 {
extern float DAT_145a060a8;
extern float DAT_145a060b0;

void FUN_142a65410()
{
    DAT_145a060b0 = DAT_145a060a8;
}
}   // namespace f4m_142a65410

// @f4 0x142a65430
namespace f4m_142a65430 {
extern float DAT_145a060bc;
extern float DAT_145a060d0;
extern float DAT_145a060d4;
extern float DAT_145a060d8;

// Fills three global settings from one at startup.
void FUN_142a65430()
{
    DAT_145a060d0 = DAT_145a060bc;
    DAT_145a060d4 = DAT_145a060bc;
    DAT_145a060d8 = DAT_145a060bc;
}
}   // namespace f4m_142a65430

// @f4 0x142a65460
namespace f4m_142a65460 {
extern float DAT_143744550;
extern float DAT_145a060c0;
extern float DAT_145a060c4;
extern float DAT_145a060c8;

// Fills three global settings from one at startup.
void FUN_142a65460()
{
    DAT_145a060c0 = DAT_143744550;
    DAT_145a060c4 = DAT_143744550;
    DAT_145a060c8 = DAT_143744550;
}
}   // namespace f4m_142a65460

// @f4 0x142a65490
namespace f4m_142a65490 {
void FUN_142bbe020();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a65490()
{
    FUN_142936bcc(FUN_142bbe020);
}
}   // namespace f4m_142a65490

// @f4 0x142a654a0
namespace f4m_142a654a0 {
void FUN_142bbe030();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a654a0()
{
    FUN_142936bcc(FUN_142bbe030);
}
}   // namespace f4m_142a654a0

// @f4 0x142a654b0
namespace f4m_142a654b0 {
void FUN_142bbe040();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a654b0()
{
    FUN_142936bcc(FUN_142bbe040);
}
}   // namespace f4m_142a654b0

// @f4 0x142a654c0
namespace f4m_142a654c0 {
// src: PC_PDB_2019 0x142a654c0

struct BSTScatterTable_142a654c0 {
    uint8_t pad[0x618];
    void* entries;
};

struct BSTFactoryManager_142a654c0 {
    uint64_t pad;
    BSTScatterTable_142a654c0 table;
};

struct NoOpPreviousValueFunctor_142a654c0 {};

extern "C" {
    extern uint32_t DAT_145a060f8;
    extern void* DAT_145a060f0;
    extern const void* DAT_142cff910[];
    extern const void* DAT_142cff930[];
    extern const void* DAT_142bbe060;
    int FUN_142936bcc(const void* func);
    void FUN_141b10470(uint32_t* outId, const char* name, int a, int b);
    BSTFactoryManager_142a654c0& FUN_140777450();
    void FUN_141b107a0(uint32_t& outHash, uint32_t key, uint32_t seed);
    bool FUN_140776a60(BSTScatterTable_142a654c0* tbl, void* entries, uint32_t hash, const uint32_t& key, void* const& val, NoOpPreviousValueFunctor_142a654c0& functor);
    void FUN_1407775d0(BSTScatterTable_142a654c0* tbl);
}

static inline void InsertEntry_142a654c0(BSTScatterTable_142a654c0* table, const uint32_t& key, void* const& value) {
    uint32_t hash;
    FUN_141b107a0(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_142a654c0 functor;
    if (!FUN_140776a60(table, table->entries, hh, key, value, functor)) {
        do {
            FUN_1407775d0(table);
        } while (!FUN_140776a60(table, table->entries, hh, key, value, functor));
    }
}

int FUN_142a654c0() {
    {
        if (DAT_145a060f8 == 0) {
            FUN_141b10470(&DAT_145a060f8, "PathingCell", 0, 0);
        }
        uint32_t key = DAT_145a060f8;
        DAT_145a060f0 = const_cast<void*>(static_cast<const void*>(DAT_142cff910));
        void* creator = &DAT_145a060f0;
        BSTFactoryManager_142a654c0& mgr = FUN_140777450();
        InsertEntry_142a654c0(&mgr.table, key, creator);
        DAT_145a060f0 = const_cast<void*>(static_cast<const void*>(DAT_142cff930));
    }
    return FUN_142936bcc(&DAT_142bbe060);
}
}   // namespace f4m_142a654c0

// @f4 0x142a65630
namespace f4m_142a65630 {
extern unsigned char DAT_145a06730[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a65630()
{
	FUN_1414a5bf0(DAT_145a06730, 0);
}
}   // namespace f4m_142a65630

// @f4 0x142a65640
namespace f4m_142a65640 {
extern unsigned char DAT_145a06740[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bbe100();

void FUN_142a65640()
{
    FUN_1402d1b70(DAT_145a06740, "ExpensivePathingDoor_DO", 4, "Keyword that marks a door as expensive to path through");
    FUN_142936bcc(FUN_142bbe100);
}
}   // namespace f4m_142a65640

// @f4 0x142a656f0
namespace f4m_142a656f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x618];
    void* m618; // +0x618
};

extern unsigned char DAT_142cffb08[];
extern unsigned char DAT_142cffb28[];
extern void* DAT_145a06738;
unsigned char FUN_140778d60(Object2*, void*, int, void*, void*, void*);
Object* FUN_140779780();
void* FUN_1407798d0(Object2*);
void* FUN_141b10470(void*, const char*, int, int);
void* FUN_141b107a0(void*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142bbe160();

void FUN_142a656f0()
{
    {
        int tmp;
        int tmp2;
        void* tmp3;
        int tmp4;
        FUN_141b10470(&tmp, "PathingDoor", 0, 0);
        tmp2 = tmp;
        DAT_145a06738 = DAT_142cffb08;
        tmp3 = &DAT_145a06738;
        Object* __restrict result2 = (Object*)FUN_140779780();
        Object2* sub = (Object2*)&result2->m8;
        FUN_141b107a0(&tmp4, tmp2, 0);
        int value5;
        value5 = tmp4;
        unsigned char result4;
        result4 = FUN_140778d60(sub, sub->m618, tmp4, &tmp2, &tmp3, &tmp);
        if (0 == result4)
        {
            uint8_t result6;
            do
            {
                FUN_1407798d0(sub);
                result6 = FUN_140778d60(sub, sub->m618, value5, &tmp2, &tmp3, &tmp);
            } while (!result6);
        }
    }
    DAT_145a06738 = DAT_142cffb28;
    FUN_142936bcc(FUN_142bbe160);
}
}   // namespace f4m_142a656f0

// @f4 0x142a65860
namespace f4m_142a65860 {
extern float DAT_145a06db8;
extern float DAT_145a06dc4;

// Derives one global setting from another at startup.
void FUN_142a65860()
{
    DAT_145a06dc4 = DAT_145a06db8 * 15.0f;
}
}   // namespace f4m_142a65860

// @f4 0x142a65880
namespace f4m_142a65880 {
extern float DAT_143744f38;
extern float DAT_145a06db8;

void FUN_142a65880()
{
    DAT_145a06db8 = DAT_143744f38;
}
}   // namespace f4m_142a65880

// @f4 0x142a658a0
namespace f4m_142a658a0 {
extern unsigned char DAT_145a06db0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a658a0()
{
	FUN_1414a5bf0(DAT_145a06db0, 0);
}
}   // namespace f4m_142a658a0

// @f4 0x142a658b0
namespace f4m_142a658b0 {
extern float DAT_143744f74;
extern float DAT_145a06dcc;

// Derives one global setting from another at startup.
void FUN_142a658b0()
{
    DAT_145a06dcc = 1.0f / DAT_143744f74;
}
}   // namespace f4m_142a658b0

// @f4 0x142a658d0
namespace f4m_142a658d0 {
extern float DAT_145a06dc4;
extern float DAT_145a06dc8;

void FUN_142a658d0()
{
    DAT_145a06dc8 = DAT_145a06dc4;
}
}   // namespace f4m_142a658d0

// @f4 0x142a658f0
namespace f4m_142a658f0 {
extern float DAT_145a06db8;
extern float DAT_145a06dbc;

void FUN_142a658f0()
{
    DAT_145a06dbc = DAT_145a06db8;
}
}   // namespace f4m_142a658f0

// @f4 0x142a65910
namespace f4m_142a65910 {
extern float DAT_145a06db8;
extern float DAT_145a06dc0;

void FUN_142a65910()
{
    DAT_145a06dc0 = DAT_145a06db8;
}
}   // namespace f4m_142a65910

// @f4 0x142a65930
namespace f4m_142a65930 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x618];
    void* m618; // +0x618
};

extern unsigned char DAT_142cffe00[];
extern unsigned char DAT_142cffe20[];
extern void* DAT_145a06dd0;
unsigned char FUN_14077a5c0(Object2*, void*, int, void*, void*, void*);
Object* FUN_14077afb0();
void* FUN_14077b100(Object2*);
void* FUN_141b10470(void*, const char*, int, int);
void* FUN_141b107a0(void*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142bbe220();

void FUN_142a65930()
{
    {
        int tmp;
        int tmp2;
        void* tmp3;
        int tmp4;
        FUN_141b10470(&tmp, "PathingLockData", 0, 0);
        tmp2 = tmp;
        DAT_145a06dd0 = DAT_142cffe00;
        tmp3 = &DAT_145a06dd0;
        Object* result2 = (Object*)FUN_14077afb0();
        Object2* __restrict sub = (Object2*)&result2->m8;
        FUN_141b107a0(&tmp4, tmp2, 0);
        int value5 = tmp4;
        unsigned char result4 = FUN_14077a5c0(sub, (&sub->m618)[0], tmp4, &tmp2, &tmp3, &tmp);
        if (result4 == 0)
        {
            unsigned char result6;
            do
            {
                FUN_14077b100(sub);
                result6 = FUN_14077a5c0(sub, sub->m618, value5, &tmp2, &tmp3, &tmp);
            } while (result6 == 0);
        }
    }
    DAT_145a06dd0 = DAT_142cffe20;
    FUN_142936bcc(FUN_142bbe220);
}
}   // namespace f4m_142a65930

// @f4 0x142a65a20
namespace f4m_142a65a20 {
extern float DAT_145a06dcc;
extern float DAT_145a06df0;
extern float DAT_145a06df4;
extern float DAT_145a06df8;

void FUN_142a65a20()
{
    const float defaultValue = DAT_145a06dcc;
    DAT_145a06df0 = defaultValue;
    DAT_145a06df4 = defaultValue;
    DAT_145a06df8 = defaultValue;
}
}   // namespace f4m_142a65a20

// @f4 0x142a65a50
namespace f4m_142a65a50 {
extern float DAT_143744f74;
extern float DAT_145a06de0;
extern float DAT_145a06de4;
extern float DAT_145a06de8;

// Fills three global settings from one at startup.
void FUN_142a65a50()
{
    DAT_145a06de0 = DAT_143744f74;
    DAT_145a06de4 = DAT_143744f74;
    DAT_145a06de8 = DAT_143744f74;
}
}   // namespace f4m_142a65a50

// @f4 0x142a65a80
namespace f4m_142a65a80 {
struct PathingTypeRegistration;

extern uint32_t DAT_145a07448;
extern PathingTypeRegistration DAT_145a07440;
void FUN_141b10470(uint32_t* hash, const char* name, uint32_t length, uint32_t seed);
void FUN_14077b740(PathingTypeRegistration* registration, uint32_t typeHash);
void FUN_142bbe230();
int FUN_142936bcc(void (*cleanup)());

void FUN_142a65a80()
{
    if (DAT_145a07448 == 0)
        FUN_141b10470(&DAT_145a07448, "PathingRequest", 0, 0);

    FUN_14077b740(&DAT_145a07440, DAT_145a07448);
    FUN_142936bcc(FUN_142bbe230);
}
}   // namespace f4m_142a65a80

// @f4 0x142a65b90
namespace f4m_142a65b90 {
extern unsigned char DAT_145a07458[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a65b90()
{
	FUN_1414a5bf0(DAT_145a07458, 0);
}
}   // namespace f4m_142a65b90

// @f4 0x142a65ba0
namespace f4m_142a65ba0 {
void FUN_142bbe320();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a65ba0()
{
    FUN_142936bcc(FUN_142bbe320);
}
}   // namespace f4m_142a65ba0

// @f4 0x142a65bb0
namespace f4m_142a65bb0 {
void FUN_142bbe330();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a65bb0()
{
    FUN_142936bcc(FUN_142bbe330);
}
}   // namespace f4m_142a65bb0

// @f4 0x142a65bc0
namespace f4m_142a65bc0 {
extern unsigned char DAT_145a07460[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a65bc0()
{
	FUN_1414a5bf0(DAT_145a07460, 0);
}
}   // namespace f4m_142a65bc0

// @f4 0x142a65bd0
namespace f4m_142a65bd0 {
extern float DAT_145a07468;
extern float DAT_145a07474;

// Derives one global setting from another at startup.
void FUN_142a65bd0()
{
    DAT_145a07474 = DAT_145a07468 * 15.0f;
}
}   // namespace f4m_142a65bd0

// @f4 0x142a65bf0
namespace f4m_142a65bf0 {
extern float DAT_14374554c;
extern float DAT_145a07468;

void FUN_142a65bf0()
{
    DAT_145a07468 = DAT_14374554c;
}
}   // namespace f4m_142a65bf0

// @f4 0x142a65c10
namespace f4m_142a65c10 {
extern float DAT_145a07474;
extern float DAT_145a07478;

void FUN_142a65c10()
{
    DAT_145a07478 = DAT_145a07474;
}
}   // namespace f4m_142a65c10

// @f4 0x142a65c30
namespace f4m_142a65c30 {
extern float DAT_145a07468;
extern float DAT_145a0746c;

void FUN_142a65c30()
{
    DAT_145a0746c = DAT_145a07468;
}
}   // namespace f4m_142a65c30

// @f4 0x142a65c50
namespace f4m_142a65c50 {
extern float DAT_145a07468;
extern float DAT_145a07470;

void FUN_142a65c50()
{
    DAT_145a07470 = DAT_145a07468;
}
}   // namespace f4m_142a65c50

// @f4 0x142a65c70
namespace f4m_142a65c70 {
extern float DAT_145a0747c;
extern float DAT_145a07488;

// Derives one global setting from another at startup.
void FUN_142a65c70()
{
    DAT_145a07488 = DAT_145a0747c * 15.0f;
}
}   // namespace f4m_142a65c70

// @f4 0x142a65c90
namespace f4m_142a65c90 {
extern float DAT_14374570c;
extern float DAT_145a0747c;

void FUN_142a65c90()
{
    DAT_145a0747c = DAT_14374570c;
}
}   // namespace f4m_142a65c90

// @f4 0x142a65cb0
namespace f4m_142a65cb0 {
extern float DAT_145a07488;
extern float DAT_145a0748c;

void FUN_142a65cb0()
{
    DAT_145a0748c = DAT_145a07488;
}
}   // namespace f4m_142a65cb0

// @f4 0x142a65cd0
namespace f4m_142a65cd0 {
extern float DAT_145a0747c;
extern float DAT_145a07480;

void FUN_142a65cd0()
{
    DAT_145a07480 = DAT_145a0747c;
}
}   // namespace f4m_142a65cd0

// @f4 0x142a65cf0
namespace f4m_142a65cf0 {
extern float DAT_145a0747c;
extern float DAT_145a07484;

void FUN_142a65cf0()
{
    DAT_145a07484 = DAT_145a0747c;
}
}   // namespace f4m_142a65cf0

// @f4 0x142a65d10
namespace f4m_142a65d10 {
extern float DAT_145a07490;
extern float DAT_145a0749c;

// Derives one global setting from another at startup.
void FUN_142a65d10()
{
    DAT_145a0749c = DAT_145a07490 * 15.0f;
}
}   // namespace f4m_142a65d10

// @f4 0x142a65d30
namespace f4m_142a65d30 {
extern float DAT_143745774;
extern float DAT_145a07490;

void FUN_142a65d30()
{
    DAT_145a07490 = DAT_143745774;
}
}   // namespace f4m_142a65d30

// @f4 0x142a65d50
namespace f4m_142a65d50 {
extern float DAT_145a0749c;
extern float DAT_145a074a0;

void FUN_142a65d50()
{
    DAT_145a074a0 = DAT_145a0749c;
}
}   // namespace f4m_142a65d50

// @f4 0x142a65d70
namespace f4m_142a65d70 {
extern float DAT_145a07490;
extern float DAT_145a07494;

void FUN_142a65d70()
{
    DAT_145a07494 = DAT_145a07490;
}
}   // namespace f4m_142a65d70

// @f4 0x142a65d90
namespace f4m_142a65d90 {
extern float DAT_145a07490;
extern float DAT_145a07498;

void FUN_142a65d90()
{
    DAT_145a07498 = DAT_145a07490;
}
}   // namespace f4m_142a65d90

// @f4 0x142a65db0
namespace f4m_142a65db0 {
extern float DAT_145a074a4;
extern float DAT_145a074b0;

// Derives one global setting from another at startup.
void FUN_142a65db0()
{
    DAT_145a074b0 = DAT_145a074a4 * 15.0f;
}
}   // namespace f4m_142a65db0

// @f4 0x142a65dd0
namespace f4m_142a65dd0 {
extern float DAT_143745894;
extern float DAT_145a074a4;

void FUN_142a65dd0()
{
    DAT_145a074a4 = DAT_143745894;
}
}   // namespace f4m_142a65dd0

// @f4 0x142a65df0
namespace f4m_142a65df0 {
extern float DAT_145a074b0;
extern float DAT_145a074b4;

void FUN_142a65df0()
{
    DAT_145a074b4 = DAT_145a074b0;
}
}   // namespace f4m_142a65df0

// @f4 0x142a65e10
namespace f4m_142a65e10 {
extern float DAT_145a074a4;
extern float DAT_145a074a8;

void FUN_142a65e10()
{
    DAT_145a074a8 = DAT_145a074a4;
}
}   // namespace f4m_142a65e10

// @f4 0x142a65e30
namespace f4m_142a65e30 {
extern float DAT_145a074a4;
extern float DAT_145a074ac;

void FUN_142a65e30()
{
    DAT_145a074ac = DAT_145a074a4;
}
}   // namespace f4m_142a65e30

// @f4 0x142a65e50
namespace f4m_142a65e50 {
extern int DAT_145a074c0;
extern unsigned char DAT_145a074b8[];
void FUN_14078ea80(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142bbe340();

void FUN_142a65e50()
{
    if (DAT_145a074c0 == 0)
    {
        FUN_141b10470(&DAT_145a074c0, "PathingRequestClosePoint", 0, 0);
    }
    FUN_14078ea80(DAT_145a074b8, DAT_145a074c0);
    FUN_142936bcc(FUN_142bbe340);
}
}   // namespace f4m_142a65e50

// @f4 0x142a65ea0
namespace f4m_142a65ea0 {
extern float DAT_145a074c8;
extern float DAT_145a074d4;

// Derives one global setting from another at startup.
void FUN_142a65ea0()
{
    DAT_145a074d4 = DAT_145a074c8 * 15.0f;
}
}   // namespace f4m_142a65ea0

// @f4 0x142a65ec0
namespace f4m_142a65ec0 {
extern float DAT_143745c24;
extern float DAT_145a074c8;

void FUN_142a65ec0()
{
    DAT_145a074c8 = DAT_143745c24;
}
}   // namespace f4m_142a65ec0

// @f4 0x142a65ee0
namespace f4m_142a65ee0 {
extern int DAT_145a074f0;
extern unsigned char DAT_145a074e8[];
void FUN_14078fb80(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142bbe350();

void FUN_142a65ee0()
{
    if (DAT_145a074f0 == 0)
    {
        FUN_141b10470(&DAT_145a074f0, "PathingRequestClosestGoal", 0, 0);
    }
    FUN_14078fb80(DAT_145a074e8, DAT_145a074f0);
    FUN_142936bcc(FUN_142bbe350);
}
}   // namespace f4m_142a65ee0

// @f4 0x142a65f30
namespace f4m_142a65f30 {
extern int DAT_145a074f0;
extern unsigned char DAT_145a074e0[];
void FUN_14078fc40(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142bbe360();

void FUN_142a65f30()
{
    if (DAT_145a074f0 == 0)
    {
        FUN_141b10470(&DAT_145a074f0, "PathingRequestClosestGoal", 0, 0);
    }
    FUN_14078fc40(DAT_145a074e0, DAT_145a074f0);
    FUN_142936bcc(FUN_142bbe360);
}
}   // namespace f4m_142a65f30

// @f4 0x142a65f80
namespace f4m_142a65f80 {
extern float DAT_145a074d4;
extern float DAT_145a074d8;

void FUN_142a65f80()
{
    DAT_145a074d8 = DAT_145a074d4;
}
}   // namespace f4m_142a65f80

// @f4 0x142a65fa0
namespace f4m_142a65fa0 {
extern float DAT_145a074c8;
extern float DAT_145a074cc;

void FUN_142a65fa0()
{
    DAT_145a074cc = DAT_145a074c8;
}
}   // namespace f4m_142a65fa0

// @f4 0x142a65fc0
namespace f4m_142a65fc0 {
extern float DAT_145a074c8;
extern float DAT_145a074d0;

void FUN_142a65fc0()
{
    DAT_145a074d0 = DAT_145a074c8;
}
}   // namespace f4m_142a65fc0

// @f4 0x142a65fe0
namespace f4m_142a65fe0 {
void FUN_142bbe370();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a65fe0()
{
    FUN_142936bcc(FUN_142bbe370);
}
}   // namespace f4m_142a65fe0

// @f4 0x142a65ff0
namespace f4m_142a65ff0 {
void FUN_142bbe380();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a65ff0()
{
    FUN_142936bcc(FUN_142bbe380);
}
}   // namespace f4m_142a65ff0
