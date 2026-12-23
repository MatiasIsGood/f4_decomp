// src/f4staging/f4blk_140980000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1409860b0
namespace f4m_1409860b0 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfd0;
extern unsigned int DAT_145a5cfe8;
extern unsigned int DAT_145a5d000;

extern void DAT_1409b2290();
extern void DAT_1409b2180();
extern void DAT_1409b2110();
extern void DAT_14099dc00();
extern void DAT_14099dab0();
extern void DAT_14099da40();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_1409860b0()
{
    DAT_145a5cf50[DAT_145a5cfb4][DAT_145a5cfd0] = DAT_1409b2290;
    DAT_145a5cf50[DAT_145a5cfb4][DAT_145a5cfe8] = DAT_1409b2180;
    DAT_145a5cf50[DAT_145a5cfb4][DAT_145a5d000] = DAT_1409b2110;
    DAT_145a5cf58[DAT_145a5cfb4][DAT_145a5cfd0] = DAT_14099dc00;
    DAT_145a5cf58[DAT_145a5cfb4][DAT_145a5cfe8] = DAT_14099dab0;
    DAT_145a5cf58[DAT_145a5cfb4][DAT_145a5d000] = DAT_14099da40;
}
}   // namespace f4m_1409860b0

// @f4 0x140986180
namespace f4m_140986180 {
typedef void (*DispatchEntry)();

extern DispatchEntry** DAT_145a5cf50;
extern DispatchEntry** DAT_145a5cf58;
extern unsigned int DAT_145a5cfb4;
extern unsigned int DAT_145a5cfb0;
extern unsigned int DAT_145a5cfe0;
extern unsigned int DAT_145a5cfec;

extern void DAT_1409b22d0();
extern void DAT_1409b2190();
extern void DAT_1409b2120();
extern void DAT_14099dc50();
extern void DAT_14099dac0();
extern void DAT_14099da50();

// Registers the handlers for the three type pairs in both dispatch tables.
void FUN_140986180()
{
    DAT_145a5cf50[DAT_145a5cfb4][DAT_145a5cfb0] = DAT_1409b22d0;
    DAT_145a5cf50[DAT_145a5cfb4][DAT_145a5cfe0] = DAT_1409b2190;
    DAT_145a5cf50[DAT_145a5cfb4][DAT_145a5cfec] = DAT_1409b2120;
    DAT_145a5cf58[DAT_145a5cfb4][DAT_145a5cfb0] = DAT_14099dc50;
    DAT_145a5cf58[DAT_145a5cfb4][DAT_145a5cfe0] = DAT_14099dac0;
    DAT_145a5cf58[DAT_145a5cfb4][DAT_145a5cfec] = DAT_14099da50;
}
}   // namespace f4m_140986180

// @f4 0x140986250
namespace f4m_140986250 {
struct TableEntry {
    void* field_00;
    void* callback_08;
    void* callback_10;
    void* callback_18;
    void* callback_20;
    void* callback_28;
    void* callback_30;
    void* field_38;
};

extern void FUN_14097e990();
extern void FUN_14097ea70();
extern void FUN_14097eb40();
extern void FUN_14097ec10();
extern void FUN_14097ece0();
extern void FUN_14097edb0();
extern void FUN_14097ee80();
extern void FUN_141b10470(TableEntry* entry, void* arg, int flag1, int flag2);
extern void FUN_140988040();
extern char DAT_14097e660;
extern char DAT_140988430;
extern char DAT_14091ce80;
extern char DAT_14091d0f0;
extern char DAT_140987c20;
extern unsigned int DAT_145a5cffc;
extern TableEntry* DAT_145a5cf48;

// Registers a new table entry after running the setup callees.
void FUN_140986250(void* arg)
{
    FUN_14097edb0();
    FUN_14097ee80();
    FUN_14097eb40();
    FUN_14097ec10();
    FUN_14097e990();
    FUN_14097ea70();
    FUN_14097ece0();
    TableEntry* entry = DAT_145a5cf48 + DAT_145a5cffc;
    FUN_141b10470(entry, arg, 0, 0);
    entry->callback_08 = &DAT_14097e660;
    entry->callback_10 = &DAT_140988430;
    entry->callback_18 = &DAT_14091ce80;
    entry->callback_20 = &DAT_14091d0f0;
    entry->callback_28 = &FUN_140988040;
    entry->callback_30 = &DAT_140987c20;
}
}   // namespace f4m_140986250

// @f4 0x1409862f0
namespace f4m_1409862f0 {
struct TableEntry {
    void* field_00;
    void* callback_08;
    void* callback_10;
    void* callback_18;
    void* callback_20;
    void* callback_28;
    void* callback_30;
    void* field_38;
};

extern void FUN_14097ef50();
extern void FUN_14097f020();
extern void FUN_14097f100();
extern void FUN_14097f1d0();
extern void FUN_14097f2a0();
extern void FUN_14097f370();
extern void FUN_14097f440();
extern void FUN_141b10470(TableEntry* entry, void* arg, int flag1, int flag2);
extern void FUN_140988070();
extern char DAT_14097e6b0;
extern char DAT_1409884b0;
extern char DAT_14091cea0;
extern char DAT_14091d110;
extern char DAT_140987c40;
extern unsigned int DAT_145a5cfd4;
extern TableEntry* DAT_145a5cf48;

// Registers a new table entry after running the setup callees.
void FUN_1409862f0(void* arg)
{
    FUN_14097f370();
    FUN_14097f440();
    FUN_14097f100();
    FUN_14097f1d0();
    FUN_14097ef50();
    FUN_14097f020();
    FUN_14097f2a0();
    TableEntry* entry = DAT_145a5cf48 + DAT_145a5cfd4;
    FUN_141b10470(entry, arg, 0, 0);
    entry->callback_08 = &DAT_14097e6b0;
    entry->callback_10 = &DAT_1409884b0;
    entry->callback_18 = &DAT_14091cea0;
    entry->callback_20 = &DAT_14091d110;
    entry->callback_28 = &FUN_140988070;
    entry->callback_30 = &DAT_140987c40;
}
}   // namespace f4m_1409862f0

// @f4 0x140986390
namespace f4m_140986390 {
struct TableEntry {
    void* field_00;
    void* callback_08;
    void* callback_10;
    void* callback_18;
    void* callback_20;
    void* callback_28;
    void* callback_30;
    void* field_38;
};

extern void FUN_14097f510();
extern void FUN_14097f5e0();
extern void FUN_14097f6b0();
extern void FUN_14097f790();
extern void FUN_14097f860();
extern void FUN_14097f930();
extern void FUN_14097fa00();
extern void FUN_141b10470(TableEntry* entry, void* arg, int flag1, int flag2);
extern void FUN_1409880a0();
extern char DAT_14097e6d0;
extern char DAT_1409884d0;
extern char DAT_14091cec0;
extern char DAT_14091d130;
extern char DAT_140987c60;
extern unsigned int DAT_145a5cff4;
extern TableEntry* DAT_145a5cf48;

// Registers a new table entry after running the setup callees.
void FUN_140986390(void* arg)
{
    FUN_14097f930();
    FUN_14097fa00();
    FUN_14097f6b0();
    FUN_14097f790();
    FUN_14097f510();
    FUN_14097f5e0();
    FUN_14097f860();
    TableEntry* entry = DAT_145a5cf48 + DAT_145a5cff4;
    FUN_141b10470(entry, arg, 0, 0);
    entry->callback_08 = &DAT_14097e6d0;
    entry->callback_10 = &DAT_1409884d0;
    entry->callback_18 = &DAT_14091cec0;
    entry->callback_20 = &DAT_14091d130;
    entry->callback_28 = &FUN_1409880a0;
    entry->callback_30 = &DAT_140987c60;
}
}   // namespace f4m_140986390

// @f4 0x140986430
namespace f4m_140986430 {
struct TableEntry {
    void* field_00;
    void* callback_08;
    void* callback_10;
    void* callback_18;
    void* callback_20;
    void* callback_28;
    void* callback_30;
    void* field_38;
};

extern void FUN_14097fad0();
extern void FUN_14097fba0();
extern void FUN_14097fc70();
extern void FUN_14097fd40();
extern void FUN_14097fe20();
extern void FUN_14097fef0();
extern void FUN_14097ffc0();
extern void FUN_141b10470(TableEntry* entry, void* arg, int flag1, int flag2);
extern void FUN_1409880d0();
extern char DAT_14097e6f0;
extern char DAT_1409884f0;
extern char DAT_14091cee0;
extern char DAT_14091d150;
extern char DAT_140987c80;
extern unsigned int DAT_145a5cff8;
extern TableEntry* DAT_145a5cf48;

// Registers a new table entry after running the setup callees.
void FUN_140986430(void* arg)
{
    FUN_14097fef0();
    FUN_14097ffc0();
    FUN_14097fc70();
    FUN_14097fd40();
    FUN_14097fad0();
    FUN_14097fba0();
    FUN_14097fe20();
    TableEntry* entry = DAT_145a5cf48 + DAT_145a5cff8;
    FUN_141b10470(entry, arg, 0, 0);
    entry->callback_08 = &DAT_14097e6f0;
    entry->callback_10 = &DAT_1409884f0;
    entry->callback_18 = &DAT_14091cee0;
    entry->callback_20 = &DAT_14091d150;
    entry->callback_28 = &FUN_1409880d0;
    entry->callback_30 = &DAT_140987c80;
}
}   // namespace f4m_140986430

// @f4 0x1409864d0
namespace f4m_1409864d0 {
struct TableEntry {
    void* field_00;
    void* callback_08;
    void* callback_10;
    void* callback_18;
    void* callback_20;
    void* callback_28;
    void* callback_30;
    void* field_38;
};

extern void FUN_140980090();
extern void FUN_140980160();
extern void FUN_140980230();
extern void FUN_140980300();
extern void FUN_1409803d0();
extern void FUN_1409804b0();
extern void FUN_140980580();
extern void FUN_141b10470(TableEntry* entry, void* arg, int flag1, int flag2);
extern void FUN_140988100();
extern char DAT_14097e710;
extern char DAT_140988510;
extern char DAT_14091cf00;
extern char DAT_14091d170;
extern char DAT_140987ca0;
extern unsigned int DAT_145a5d000;
extern TableEntry* DAT_145a5cf48;

// Registers a new table entry after running the setup callees.
void FUN_1409864d0(void* arg)
{
    FUN_1409804b0();
    FUN_140980580();
    FUN_140980230();
    FUN_140980300();
    FUN_140980090();
    FUN_140980160();
    FUN_1409803d0();
    TableEntry* entry = DAT_145a5cf48 + DAT_145a5d000;
    FUN_141b10470(entry, arg, 0, 0);
    entry->callback_08 = &DAT_14097e710;
    entry->callback_10 = &DAT_140988510;
    entry->callback_18 = &DAT_14091cf00;
    entry->callback_20 = &DAT_14091d170;
    entry->callback_28 = &FUN_140988100;
    entry->callback_30 = &DAT_140987ca0;
}
}   // namespace f4m_1409864d0

// @f4 0x140986570
namespace f4m_140986570 {
struct TableEntry {
    void* field_00;
    void* callback_08;
    void* callback_10;
    void* callback_18;
    void* callback_20;
    void* callback_28;
    void* callback_30;
    void* field_38;
};

extern void FUN_140980650();
extern void FUN_140980720();
extern void FUN_1409807f0();
extern void FUN_1409808c0();
extern void FUN_140980990();
extern void FUN_140980a60();
extern void FUN_140980b40();
extern void FUN_141b10470(TableEntry* entry, void* arg, int flag1, int flag2);
extern void FUN_140988130();
extern char DAT_14097e730;
extern char DAT_140988550;
extern char DAT_14091cf20;
extern char DAT_14091d190;
extern char DAT_140987cc0;
extern unsigned int DAT_145a5cfec;
extern TableEntry* DAT_145a5cf48;

// Registers a new table entry after running the setup callees.
void FUN_140986570(void* arg)
{
    FUN_140980a60();
    FUN_140980b40();
    FUN_1409807f0();
    FUN_1409808c0();
    FUN_140980650();
    FUN_140980720();
    FUN_140980990();
    TableEntry* entry = DAT_145a5cf48 + DAT_145a5cfec;
    FUN_141b10470(entry, arg, 0, 0);
    entry->callback_08 = &DAT_14097e730;
    entry->callback_10 = &DAT_140988550;
    entry->callback_18 = &DAT_14091cf20;
    entry->callback_20 = &DAT_14091d190;
    entry->callback_28 = &FUN_140988130;
    entry->callback_30 = &DAT_140987cc0;
}
}   // namespace f4m_140986570

// @f4 0x140986610
namespace f4m_140986610 {
struct TableEntry {
    void* field_00;
    void* callback_08;
    void* callback_10;
    void* callback_18;
    void* callback_20;
    void* callback_28;
    void* callback_30;
    void* field_38;
};

extern void FUN_140980c10();
extern void FUN_140980ce0();
extern void FUN_140980db0();
extern void FUN_140980e80();
extern void FUN_140980f50();
extern void FUN_140981020();
extern void FUN_1409810f0();
extern void FUN_141b10470(TableEntry* entry, void* arg, int flag1, int flag2);
extern void FUN_140988160();
extern char DAT_14097e750;
extern char DAT_140988570;
extern char DAT_14091cf40;
extern char DAT_14091d1b0;
extern char DAT_140987ce0;
extern unsigned int DAT_145a5cff0;
extern TableEntry* DAT_145a5cf48;

// Registers a new table entry after running the setup callees.
void FUN_140986610(void* arg)
{
    FUN_140981020();
    FUN_1409810f0();
    FUN_140980db0();
    FUN_140980e80();
    FUN_140980c10();
    FUN_140980ce0();
    FUN_140980f50();
    TableEntry* entry = DAT_145a5cf48 + DAT_145a5cff0;
    FUN_141b10470(entry, arg, 0, 0);
    entry->callback_08 = &DAT_14097e750;
    entry->callback_10 = &DAT_140988570;
    entry->callback_18 = &DAT_14091cf40;
    entry->callback_20 = &DAT_14091d1b0;
    entry->callback_28 = &FUN_140988160;
    entry->callback_30 = &DAT_140987ce0;
}
}   // namespace f4m_140986610

// @f4 0x1409866b0
namespace f4m_1409866b0 {
// src: reasoned name unknown; kept as the placeholder.

void InstallHandlers();
void FUN_1409816c0();
void FUN_140981380();
void FUN_140981450();
void FUN_1409811d0();
void FUN_1409812b0();
void FUN_140981520();
void FUN_140988190();

extern char DAT_14097e770;
extern char DAT_140988590;
extern char DAT_14091cf60;
extern char DAT_14091d1d0;
extern char DAT_140987d00;

// A 64-byte entry: a header initialised by FUN_141b10470 followed by callback slots.
struct Entry1409866b0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

void FUN_141b10470(Entry1409866b0* entry, void* owner, void* a3, void* a4);

extern Entry1409866b0* DAT_145a5cf48;
extern uint32_t DAT_145a5cfe4;

// Registers all handler groups, then initialises the current entry and fills its callbacks.
void FUN_1409866b0(void* owner)
{
    InstallHandlers();
    FUN_1409816c0();
    FUN_140981380();
    FUN_140981450();
    FUN_1409811d0();
    FUN_1409812b0();
    FUN_140981520();
    Entry1409866b0* entry = &DAT_145a5cf48[DAT_145a5cfe4];
    FUN_141b10470(entry, owner, 0, 0);
    entry->unk08 = &DAT_14097e770;
    entry->unk10 = &DAT_140988590;
    entry->unk18 = &DAT_14091cf60;
    entry->unk20 = &DAT_14091d1d0;
    entry->unk28 = (void*)&FUN_140988190;
    entry->unk30 = &DAT_140987d00;
}
}   // namespace f4m_1409866b0

// @f4 0x140986750
namespace f4m_140986750 {
struct TableEntry {
    void* field_00;
    void* callback_08;
    void* callback_10;
    void* callback_18;
    void* callback_20;
    void* callback_28;
    void* callback_30;
    void* field_38;
};

extern void FUN_140981790();
extern void FUN_140981860();
extern void FUN_140981940();
extern void FUN_140981a10();
extern void FUN_140981ae0();
extern void FUN_140981bb0();
extern void FUN_140981c80();
extern void FUN_141b10470(TableEntry* entry, void* arg, int flag1, int flag2);
extern void FUN_1409881c0();
extern char DAT_14097e7c0;
extern char DAT_140988610;
extern char DAT_14091cf80;
extern char DAT_14091d1f0;
extern char DAT_140987d20;
extern unsigned int DAT_145a5cfd8;
extern TableEntry* DAT_145a5cf48;

// Registers a new table entry after running the setup callees.
void FUN_140986750(void* arg)
{
    FUN_140981bb0();
    FUN_140981c80();
    FUN_140981940();
    FUN_140981a10();
    FUN_140981790();
    FUN_140981860();
    FUN_140981ae0();
    TableEntry* entry = DAT_145a5cf48 + DAT_145a5cfd8;
    FUN_141b10470(entry, arg, 0, 0);
    entry->callback_08 = &DAT_14097e7c0;
    entry->callback_10 = &DAT_140988610;
    entry->callback_18 = &DAT_14091cf80;
    entry->callback_20 = &DAT_14091d1f0;
    entry->callback_28 = &FUN_1409881c0;
    entry->callback_30 = &DAT_140987d20;
}
}   // namespace f4m_140986750

// @f4 0x1409867f0
namespace f4m_1409867f0 {
struct TableEntry {
    void* field_00;
    void* callback_08;
    void* callback_10;
    void* callback_18;
    void* callback_20;
    void* callback_28;
    void* callback_30;
    void* field_38;
};

extern void FUN_140981d50();
extern void FUN_140981e20();
extern void FUN_140981ef0();
extern void FUN_140981fd0();
extern void FUN_1409820a0();
extern void FUN_140982170();
extern void FUN_140982240();
extern void FUN_141b10470(TableEntry* entry, void* arg, int flag1, int flag2);
extern void FUN_1409881f0();
extern char DAT_14097e7e0;
extern char DAT_140988630;
extern char DAT_14091cfa0;
extern char DAT_14091d210;
extern char DAT_140987d40;
extern unsigned int DAT_145a5cfdc;
extern TableEntry* DAT_145a5cf48;

// Registers a new table entry after running the setup callees.
void FUN_1409867f0(void* arg)
{
    FUN_140982170();
    FUN_140982240();
    FUN_140981ef0();
    FUN_140981fd0();
    FUN_140981d50();
    FUN_140981e20();
    FUN_1409820a0();
    TableEntry* entry = DAT_145a5cf48 + DAT_145a5cfdc;
    FUN_141b10470(entry, arg, 0, 0);
    entry->callback_08 = &DAT_14097e7e0;
    entry->callback_10 = &DAT_140988630;
    entry->callback_18 = &DAT_14091cfa0;
    entry->callback_20 = &DAT_14091d210;
    entry->callback_28 = &FUN_1409881f0;
    entry->callback_30 = &DAT_140987d40;
}
}   // namespace f4m_1409867f0

// @f4 0x140986890
namespace f4m_140986890 {
struct TableEntry {
    void* field_00;
    void* callback_08;
    void* callback_10;
    void* callback_18;
    void* callback_20;
    void* callback_28;
    void* callback_30;
    void* field_38;
};

extern void FUN_140982310();
extern void FUN_1409823e0();
extern void FUN_1409824b0();
extern void FUN_140982580();
extern void FUN_140982660();
extern void FUN_140982730();
extern void FUN_140982800();
extern void FUN_141b10470(TableEntry* entry, void* arg, int flag1, int flag2);
extern void FUN_140988220();
extern char DAT_14097e800;
extern char DAT_140988650;
extern char DAT_14091cfc0;
extern char DAT_14091d230;
extern char DAT_140987d60;
extern unsigned int DAT_145a5cfc4;
extern TableEntry* DAT_145a5cf48;

// Registers a new table entry after running the setup callees.
void FUN_140986890(void* arg)
{
    FUN_140982730();
    FUN_140982800();
    FUN_1409824b0();
    FUN_140982580();
    FUN_140982310();
    FUN_1409823e0();
    FUN_140982660();
    TableEntry* entry = DAT_145a5cf48 + DAT_145a5cfc4;
    FUN_141b10470(entry, arg, 0, 0);
    entry->callback_08 = &DAT_14097e800;
    entry->callback_10 = &DAT_140988650;
    entry->callback_18 = &DAT_14091cfc0;
    entry->callback_20 = &DAT_14091d230;
    entry->callback_28 = &FUN_140988220;
    entry->callback_30 = &DAT_140987d60;
}
}   // namespace f4m_140986890

// @f4 0x140986930
namespace f4m_140986930 {
struct TableEntry {
    void* field_00;
    void* callback_08;
    void* callback_10;
    void* callback_18;
    void* callback_20;
    void* callback_28;
    void* callback_30;
    void* field_38;
};

extern void FUN_1409828d0();
extern void FUN_1409829a0();
extern void FUN_140982a70();
extern void FUN_140982b40();
extern void FUN_140982c10();
extern void FUN_140982cf0();
extern void FUN_140982dc0();
extern void FUN_141b10470(TableEntry* entry, void* arg, int flag1, int flag2);
extern void FUN_140988250();
extern char DAT_14097e820;
extern char DAT_140988670;
extern char DAT_14091cfe0;
extern char DAT_14091d250;
extern char DAT_140987d80;
extern unsigned int DAT_145a5cfe8;
extern TableEntry* DAT_145a5cf48;

// Registers a new table entry after running the setup callees.
void FUN_140986930(void* arg)
{
    FUN_140982cf0();
    FUN_140982dc0();
    FUN_140982a70();
    FUN_140982b40();
    FUN_1409828d0();
    FUN_1409829a0();
    FUN_140982c10();
    TableEntry* entry = DAT_145a5cf48 + DAT_145a5cfe8;
    FUN_141b10470(entry, arg, 0, 0);
    entry->callback_08 = &DAT_14097e820;
    entry->callback_10 = &DAT_140988670;
    entry->callback_18 = &DAT_14091cfe0;
    entry->callback_20 = &DAT_14091d250;
    entry->callback_28 = &FUN_140988250;
    entry->callback_30 = &DAT_140987d80;
}
}   // namespace f4m_140986930

// @f4 0x1409869d0
namespace f4m_1409869d0 {
struct TableEntry {
    void* field_00;
    void* callback_08;
    void* callback_10;
    void* callback_18;
    void* callback_20;
    void* callback_28;
    void* callback_30;
    void* field_38;
};

extern void FUN_140982e90();
extern void FUN_140982f60();
extern void FUN_140983030();
extern void FUN_140983100();
extern void FUN_1409831d0();
extern void FUN_1409832a0();
extern void FUN_140983380();
extern void FUN_141b10470(TableEntry* entry, void* arg, int flag1, int flag2);
extern void FUN_140988280();
extern char DAT_14097e840;
extern char DAT_1409886b0;
extern char DAT_14091d000;
extern char DAT_14091d270;
extern char DAT_140987da0;
extern unsigned int DAT_145a5cfe0;
extern TableEntry* DAT_145a5cf48;

// Registers a new table entry after running the setup callees.
void FUN_1409869d0(void* arg)
{
    FUN_1409832a0();
    FUN_140983380();
    FUN_140983030();
    FUN_140983100();
    FUN_140982e90();
    FUN_140982f60();
    FUN_1409831d0();
    TableEntry* entry = DAT_145a5cf48 + DAT_145a5cfe0;
    FUN_141b10470(entry, arg, 0, 0);
    entry->callback_08 = &DAT_14097e840;
    entry->callback_10 = &DAT_1409886b0;
    entry->callback_18 = &DAT_14091d000;
    entry->callback_20 = &DAT_14091d270;
    entry->callback_28 = &FUN_140988280;
    entry->callback_30 = &DAT_140987da0;
}
}   // namespace f4m_1409869d0

// @f4 0x140986a70
namespace f4m_140986a70 {
struct TableEntry {
    void* field_00;
    void* callback_08;
    void* callback_10;
    void* callback_18;
    void* callback_20;
    void* callback_28;
    void* callback_30;
    void* field_38;
};

extern void FUN_140983450();
extern void FUN_140983520();
extern void FUN_1409835f0();
extern void FUN_1409836c0();
extern void FUN_140983790();
extern void FUN_140983860();
extern void FUN_140983930();
extern void FUN_141b10470(TableEntry* entry, void* arg, int flag1, int flag2);
extern void FUN_1409882b0();
extern char DAT_14097e860;
extern char DAT_1409886d0;
extern char DAT_14091d020;
extern char DAT_14091d290;
extern char DAT_140987dc0;
extern unsigned int DAT_145a5cfbc;
extern TableEntry* DAT_145a5cf48;

// Registers a new table entry after running the setup callees.
void FUN_140986a70(void* arg)
{
    FUN_140983860();
    FUN_140983930();
    FUN_1409835f0();
    FUN_1409836c0();
    FUN_140983450();
    FUN_140983520();
    FUN_140983790();
    TableEntry* entry = DAT_145a5cf48 + DAT_145a5cfbc;
    FUN_141b10470(entry, arg, 0, 0);
    entry->callback_08 = &DAT_14097e860;
    entry->callback_10 = &DAT_1409886d0;
    entry->callback_18 = &DAT_14091d020;
    entry->callback_20 = &DAT_14091d290;
    entry->callback_28 = &FUN_1409882b0;
    entry->callback_30 = &DAT_140987dc0;
}
}   // namespace f4m_140986a70

// @f4 0x140986b10
namespace f4m_140986b10 {
struct TableEntry {
    void* field_00;
    void* callback_08;
    void* callback_10;
    void* callback_18;
    void* callback_20;
    void* callback_28;
    void* callback_30;
    void* field_38;
};

extern void FUN_140983a10();
extern void FUN_140983af0();
extern void FUN_140983bc0();
extern void FUN_140983c90();
extern void FUN_140983d60();
extern void FUN_140983e30();
extern void FUN_140983f00();
extern void FUN_141b10470(TableEntry* entry, void* arg, int flag1, int flag2);
extern void FUN_1409882e0();
extern char DAT_14097e880;
extern char DAT_1409886f0;
extern char DAT_14091d040;
extern char DAT_14091d2b0;
extern char DAT_140987de0;
extern unsigned int DAT_145a5cfc8;
extern TableEntry* DAT_145a5cf48;

// Registers a new table entry after running the setup callees.
void FUN_140986b10(void* arg)
{
    FUN_140983e30();
    FUN_140983f00();
    FUN_140983bc0();
    FUN_140983c90();
    FUN_140983a10();
    FUN_140983af0();
    FUN_140983d60();
    TableEntry* entry = DAT_145a5cf48 + DAT_145a5cfc8;
    FUN_141b10470(entry, arg, 0, 0);
    entry->callback_08 = &DAT_14097e880;
    entry->callback_10 = &DAT_1409886f0;
    entry->callback_18 = &DAT_14091d040;
    entry->callback_20 = &DAT_14091d2b0;
    entry->callback_28 = &FUN_1409882e0;
    entry->callback_30 = &DAT_140987de0;
}
}   // namespace f4m_140986b10

// @f4 0x140986bb0
namespace f4m_140986bb0 {
struct TableEntry {
    void* field_00;
    void* callback_08;
    void* callback_10;
    void* callback_18;
    void* callback_20;
    void* callback_28;
    void* callback_30;
    void* field_38;
};

extern void FUN_1409840b0();
extern void FUN_140983fd0();
extern void FUN_140984180();
extern void FUN_140984250();
extern void FUN_140984320();
extern void FUN_1409843f0();
extern void FUN_1409844c0();
extern void FUN_141b10470(TableEntry* entry, void* arg, int flag1, int flag2);
extern void FUN_140988310();
extern char DAT_14097e8d0;
extern char DAT_140988770;
extern char DAT_14091d060;
extern char DAT_14091d2d0;
extern char DAT_140987e00;
extern unsigned int DAT_145a5cfcc;
extern TableEntry* DAT_145a5cf48;

// Registers a new table entry after running the setup callees.
void FUN_140986bb0(void* arg)
{
    FUN_1409843f0();
    FUN_1409844c0();
    FUN_140984180();
    FUN_140984250();
    FUN_1409840b0();
    FUN_140983fd0();
    FUN_140984320();
    TableEntry* entry = DAT_145a5cf48 + DAT_145a5cfcc;
    FUN_141b10470(entry, arg, 0, 0);
    entry->callback_08 = &DAT_14097e8d0;
    entry->callback_10 = &DAT_140988770;
    entry->callback_18 = &DAT_14091d060;
    entry->callback_20 = &DAT_14091d2d0;
    entry->callback_28 = &FUN_140988310;
    entry->callback_30 = &DAT_140987e00;
}
}   // namespace f4m_140986bb0

// @f4 0x140986c50
namespace f4m_140986c50 {
struct TableEntry {
    void* field_00;
    void* callback_08;
    void* callback_10;
    void* callback_18;
    void* callback_20;
    void* callback_28;
    void* callback_30;
    void* field_38;
};

extern void FUN_140984670();
extern void FUN_140984740();
extern void FUN_140984590();
extern void FUN_140984810();
extern void FUN_1409848e0();
extern void FUN_1409849b0();
extern void FUN_140984a80();
extern void FUN_141b10470(TableEntry* entry, void* arg, int flag1, int flag2);
extern void FUN_140988340();
extern char DAT_14097e8f0;
extern char DAT_140988790;
extern char DAT_14091d070;
extern char DAT_14091d2e0;
extern char DAT_140987e20;
extern unsigned int DAT_145a5cfb8;
extern TableEntry* DAT_145a5cf48;

// Registers a new table entry after running the setup callees.
void FUN_140986c50(void* arg)
{
    FUN_1409849b0();
    FUN_140984a80();
    FUN_140984590();
    FUN_140984810();
    FUN_140984670();
    FUN_140984740();
    FUN_1409848e0();
    TableEntry* entry = DAT_145a5cf48 + DAT_145a5cfb8;
    FUN_141b10470(entry, arg, 0, 0);
    entry->callback_08 = &DAT_14097e8f0;
    entry->callback_10 = &DAT_140988790;
    entry->callback_18 = &DAT_14091d070;
    entry->callback_20 = &DAT_14091d2e0;
    entry->callback_28 = &FUN_140988340;
    entry->callback_30 = &DAT_140987e20;
}
}   // namespace f4m_140986c50

// @f4 0x140986cf0
namespace f4m_140986cf0 {
struct TableEntry {
    void* field_00;
    void* callback_08;
    void* callback_10;
    void* callback_18;
    void* callback_20;
    void* callback_28;
    void* callback_30;
    void* field_38;
};

extern void FUN_140984c30();
extern void FUN_140984d00();
extern void FUN_140984dd0();
extern void FUN_140984b50();
extern void FUN_140984ea0();
extern void FUN_140984f70();
extern void FUN_140985040();
extern void FUN_141b10470(TableEntry* entry, void* arg, int flag1, int flag2);
extern void FUN_140988370();
extern char DAT_14097e910;
extern char DAT_1409887b0;
extern char DAT_14091d090;
extern char DAT_14091d300;
extern char DAT_140987e40;
extern unsigned int DAT_145a5cfc0;
extern TableEntry* DAT_145a5cf48;

// Registers a new table entry after running the setup callees.
void FUN_140986cf0(void* arg)
{
    FUN_140984f70();
    FUN_140985040();
    FUN_140984dd0();
    FUN_140984b50();
    FUN_140984c30();
    FUN_140984d00();
    FUN_140984ea0();
    TableEntry* entry = DAT_145a5cf48 + DAT_145a5cfc0;
    FUN_141b10470(entry, arg, 0, 0);
    entry->callback_08 = &DAT_14097e910;
    entry->callback_10 = &DAT_1409887b0;
    entry->callback_18 = &DAT_14091d090;
    entry->callback_20 = &DAT_14091d300;
    entry->callback_28 = &FUN_140988370;
    entry->callback_30 = &DAT_140987e40;
}
}   // namespace f4m_140986cf0

// @f4 0x140986d90
namespace f4m_140986d90 {
// Builds a dispatch table for a staged loader object.
extern unsigned int DAT_145a5cfd0;
extern void* DAT_145a5cf48;

extern void FUN_140985530();
extern void FUN_140985600();
extern void FUN_140985390();
extern void FUN_140985460();
extern void FUN_1409851f0();
extern void FUN_1409852c0();
extern void FUN_140985110();
extern void FUN_141b10470(void* target, void* source, int a3, int a4);

extern char DAT_14097e930;
extern char DAT_1409887d0;
extern char DAT_14091d0b0;
extern char DAT_14091d320;
extern void FUN_1409883a0();
extern char DAT_140987e60;

struct DispatchTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

void FUN_140986d90(void* source)
{
    FUN_140985530();
    FUN_140985600();
    FUN_140985390();
    FUN_140985460();
    FUN_1409851f0();
    FUN_1409852c0();
    FUN_140985110();

    DispatchTable* table = (DispatchTable*)((char*)DAT_145a5cf48 + DAT_145a5cfd0 * sizeof(DispatchTable));
    FUN_141b10470(table, source, 0, 0);

    table->unk08 = &DAT_14097e930;
    table->unk10 = &DAT_1409887d0;
    table->unk18 = &DAT_14091d0b0;
    table->unk20 = &DAT_14091d320;
    table->unk28 = &FUN_1409883a0;
    table->unk30 = &DAT_140987e60;
}
}   // namespace f4m_140986d90

// @f4 0x140986e30
namespace f4m_140986e30 {
struct TableEntry {
    void* field_00;
    void* callback_08;
    void* callback_10;
    void* callback_18;
    void* callback_20;
    void* callback_28;
    void* callback_30;
    void* field_38;
};

extern void FUN_1409857b0();
extern void FUN_140985880();
extern void FUN_140985950();
extern void FUN_140985a20();
extern void FUN_140985af0();
extern void FUN_1409856d0();
extern void FUN_140985bc0();
extern void FUN_141b10470(TableEntry* entry, void* arg, int flag1, int flag2);
extern void FUN_1409883d0();
extern char DAT_14097e950;
extern char DAT_140988810;
extern char DAT_14091d0c0;
extern char DAT_14091d330;
extern char DAT_140987e80;
extern unsigned int DAT_145a5cfb0;
extern TableEntry* DAT_145a5cf48;

// Registers a new table entry after running the setup callees.
void FUN_140986e30(void* arg)
{
    FUN_1409856d0();
    FUN_140985bc0();
    FUN_140985950();
    FUN_140985a20();
    FUN_1409857b0();
    FUN_140985880();
    FUN_140985af0();
    TableEntry* entry = DAT_145a5cf48 + DAT_145a5cfb0;
    FUN_141b10470(entry, arg, 0, 0);
    entry->callback_08 = &DAT_14097e950;
    entry->callback_10 = &DAT_140988810;
    entry->callback_18 = &DAT_14091d0c0;
    entry->callback_20 = &DAT_14091d330;
    entry->callback_28 = &FUN_1409883d0;
    entry->callback_30 = &DAT_140987e80;
}
}   // namespace f4m_140986e30

// @f4 0x140986ed0
namespace f4m_140986ed0 {
struct TableEntry {
    void* field_00;
    void* callback_08;
    void* callback_10;
    void* callback_18;
    void* callback_20;
    void* callback_28;
    void* callback_30;
    void* field_38;
};

extern void FUN_140985d70();
extern void FUN_140985e40();
extern void FUN_140985f10();
extern void FUN_140985fe0();
extern void FUN_1409860b0();
extern void FUN_140986180();
extern void FUN_140985c90();
extern void FUN_141b10470(TableEntry* entry, void* arg, int flag1, int flag2);
extern void FUN_140988400();
extern char DAT_14097e970;
extern char DAT_140988830;
extern char DAT_14091d0e0;
extern char DAT_14091d350;
extern char DAT_140987ea0;
extern unsigned int DAT_145a5cfb4;
extern TableEntry* DAT_145a5cf48;

// Registers a new table entry after running the setup callees.
void FUN_140986ed0(void* arg)
{
    FUN_140986180();
    FUN_140985c90();
    FUN_140985f10();
    FUN_140985fe0();
    FUN_140985d70();
    FUN_140985e40();
    FUN_1409860b0();
    TableEntry* entry = DAT_145a5cf48 + DAT_145a5cfb4;
    FUN_141b10470(entry, arg, 0, 0);
    entry->callback_08 = &DAT_14097e970;
    entry->callback_10 = &DAT_140988830;
    entry->callback_18 = &DAT_14091d0e0;
    entry->callback_20 = &DAT_14091d350;
    entry->callback_28 = &FUN_140988400;
    entry->callback_30 = &DAT_140987ea0;
}
}   // namespace f4m_140986ed0

// @f4 0x140986f70
namespace f4m_140986f70 {
// One registered technique: its name record and six callbacks.
struct TechniqueEntry_140986f70
{
    void* unk00;                     // 0x00
    const void* unk08;               // 0x08
    const void* unk10;               // 0x10
    const void* unk18;               // 0x18
    const void* unk20;               // 0x20
    const void* unk28;               // 0x28
    const void* unk30;               // 0x30
    void* unk38;                     // 0x38
};

extern TechniqueEntry_140986f70* DAT_145a5cf48;
extern uint32_t DAT_145a5cfe4;
extern uint32_t DAT_145a5cffc;

extern uint8_t DAT_14097e770[];
extern uint8_t DAT_140988590[];
extern uint8_t DAT_14091cf60[];
extern uint8_t DAT_14091d1d0[];
extern uint8_t DAT_140987d00[];
extern uint8_t DAT_14097e660[];
extern uint8_t DAT_140988430[];
extern uint8_t DAT_14091ce80[];
extern uint8_t DAT_14091d0f0[];
extern uint8_t DAT_140987c20[];

void FUN_140988190();
void FUN_140988040();

void FUN_140986b10(const char* suffix);
void FUN_1409815f0();
void FUN_1409816c0();
void FUN_140981380();
void FUN_140981450();
void FUN_1409811d0();
void FUN_1409812b0();
void FUN_140981520();
void FUN_14097edb0();
void FUN_14097ee80();
void FUN_14097eb40();
void FUN_14097ec10();
void FUN_14097e990();
void FUN_14097ea70();
void FUN_14097ece0();
void FUN_141b10470(TechniqueEntry_140986f70* entry, const char* name, int arg3, int arg4);

// Registers the swept and double-swept variants of a technique under names built from the suffix.
void FUN_140986f70(const char* suffix)
{
    FUN_140986b10(suffix);

    char sweptName[260] = "Swept ";
    strcat_s(sweptName, 260, suffix);
    FUN_1409815f0();
    FUN_1409816c0();
    FUN_140981380();
    FUN_140981450();
    FUN_1409811d0();
    FUN_1409812b0();
    FUN_140981520();

    TechniqueEntry_140986f70* swept = &DAT_145a5cf48[DAT_145a5cfe4];
    FUN_141b10470(swept, sweptName, 0, 0);
    swept->unk08 = DAT_14097e770;
    swept->unk10 = DAT_140988590;
    swept->unk18 = DAT_14091cf60;
    swept->unk20 = DAT_14091d1d0;
    swept->unk28 = (const void*)FUN_140988190;
    swept->unk30 = DAT_140987d00;

    char swept2xName[260] = "Swept2x ";
    strcat_s(swept2xName, 260, suffix);
    FUN_14097edb0();
    FUN_14097ee80();
    FUN_14097eb40();
    FUN_14097ec10();
    FUN_14097e990();
    FUN_14097ea70();
    FUN_14097ece0();

    TechniqueEntry_140986f70* swept2x = &DAT_145a5cf48[DAT_145a5cffc];
    FUN_141b10470(swept2x, swept2xName, 0, 0);
    swept2x->unk08 = DAT_14097e660;
    swept2x->unk10 = DAT_140988430;
    swept2x->unk18 = DAT_14091ce80;
    swept2x->unk20 = DAT_14091d0f0;
    swept2x->unk28 = (const void*)FUN_140988040;
    swept2x->unk30 = DAT_140987c20;
}
}   // namespace f4m_140986f70
