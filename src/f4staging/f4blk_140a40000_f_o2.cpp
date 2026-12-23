// src/f4staging/f4blk_140a40000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>

// @f4 0x140a4f4a0
namespace f4m_140a4f4a0 {
class BSFixedString
{
public:
    BSFixedString(char const* text);
};

class HUDModeType
{
public:
    BSFixedString ModeString;
};

extern HUDModeType DAT_145a623f0;
extern unsigned int DAT_145a623f8;
extern void* DAT_142bc9850;

namespace HUDMode
{
    HUDModeType const& QCharGen_Init();
    HUDModeType const& QCharGen_WalkingToVault();
    HUDModeType const& QEndingVideo();
}

namespace nsHUDModes
{
    HUDModeType const& GetCharGenHUDMode(unsigned int aModeIndex);
}

// src: PC_PDB_2019 0x140a4f4a0
HUDModeType const& nsHUDModes::GetCharGenHUDMode(unsigned int aModeIndex)
{
    unsigned int state = DAT_145a623f8;
    if (!(state & 1u)) {
        DAT_145a623f8 = state | 1u;
        DAT_145a623f0.ModeString.BSFixedString::BSFixedString("Invalid");
        atexit((void (*)(void))&DAT_142bc9850);
    }

    HUDModeType const* mode = &DAT_145a623f0;
    switch (aModeIndex) {
    case 1:
        mode = &HUDMode::QCharGen_Init();
        break;
    case 2:
        mode = &HUDMode::QCharGen_WalkingToVault();
        break;
    case 3:
        mode = &HUDMode::QEndingVideo();
        break;
    }
    return *mode;
}
}   // namespace f4m_140a4f4a0

// @f4 0x140a4f520
namespace f4m_140a4f520 {
extern int DAT_145a62da8;
extern int DAT_145a62dac;
extern int DAT_145a62db0;
extern unsigned char DAT_145a624b0[];
extern void* DAT_145a62da0;

void* FUN_140a4f520()
{
    if ((DAT_145a62db0 & 1) == 0)
    {
        DAT_145a62da8 = 8;
        DAT_145a62dac = 2;
        DAT_145a62db0 = DAT_145a62db0 | 1;
        DAT_145a62da0 = DAT_145a624b0;
    }
    return &DAT_145a62da0;
}
}   // namespace f4m_140a4f520

// @f4 0x140a4f570
namespace f4m_140a4f570 {
extern int DAT_145a62c58;
extern int DAT_145a62c5c;
extern int DAT_145a62c60;
extern unsigned char DAT_145a62638[];
extern void* DAT_145a62c50;

void* FUN_140a4f570()
{
    if ((DAT_145a62c60 & 1) == 0)
    {
        DAT_145a62c58 = 7;
        DAT_145a62c5c = 2;
        DAT_145a62c60 = DAT_145a62c60 | 1;
        DAT_145a62c50 = DAT_145a62638;
    }
    return &DAT_145a62c50;
}
}   // namespace f4m_140a4f570

// @f4 0x140a4f5c0
namespace f4m_140a4f5c0 {
extern unsigned char DAT_145a62950[];
extern void* DAT_145a62c68;
extern uint64_t DAT_145a62c70;
extern uint32_t DAT_145a62c78;

void* FUN_140a4f5c0()
{
    if ((DAT_145a62c78 & 1) == 0) {
        DAT_145a62c70 = 9;
        DAT_145a62c78 |= 1;
        DAT_145a62c68 = DAT_145a62950;
    }
    return &DAT_145a62c68;
}
}   // namespace f4m_140a4f5c0

// @f4 0x140a4f600
namespace f4m_140a4f600 {
extern int DAT_145a62c88;
extern int DAT_145a62c8c;
extern int DAT_145a62c90;
extern unsigned char DAT_145a629c0[];
extern void* DAT_145a62c80;

void* FUN_140a4f600()
{
    if ((DAT_145a62c90 & 1) == 0)
    {
        DAT_145a62c88 = 8;
        DAT_145a62c8c = 2;
        DAT_145a62c90 = DAT_145a62c90 | 1;
        DAT_145a62c80 = DAT_145a629c0;
    }
    return &DAT_145a62c80;
}
}   // namespace f4m_140a4f600

// @f4 0x140a4f650
namespace f4m_140a4f650 {
extern int DAT_145a62ca0;
extern int DAT_145a62ca4;
extern int DAT_145a62ca8;
extern unsigned char DAT_145a627a0[];
extern void* DAT_145a62c98;

void* FUN_140a4f650()
{
    if ((DAT_145a62ca8 & 1) == 0)
    {
        DAT_145a62ca0 = 4;
        DAT_145a62ca4 = 2;
        DAT_145a62ca8 = DAT_145a62ca8 | 1;
        DAT_145a62c98 = DAT_145a627a0;
    }
    return &DAT_145a62c98;
}
}   // namespace f4m_140a4f650

// @f4 0x140a4f6a0
namespace f4m_140a4f6a0 {
extern unsigned char DAT_145a626e8[];
extern void* DAT_145a62cb0;
extern uint64_t DAT_145a62cb8;
extern uint32_t DAT_145a62cc0;

void* FUN_140a4f6a0()
{
    if ((DAT_145a62cc0 & 1) == 0) {
        DAT_145a62cb8 = 3;
        DAT_145a62cc0 |= 1;
        DAT_145a62cb0 = DAT_145a626e8;
    }
    return &DAT_145a62cb0;
}
}   // namespace f4m_140a4f6a0

// @f4 0x140a4f6e0
namespace f4m_140a4f6e0 {
// src: reasoned name. A table and its entry count, built once.
struct StaticTableView {
    const void* table;  // 00
    uint64_t count;     // 08
};

extern uint32_t DAT_145a62cd8;          // initialization flags of the view below (bit 0 once built)
extern StaticTableView DAT_145a62cc8;   // the view
extern const char DAT_145a62540[];      // the table (0xa  entries)

// src: reasoned name (one instance of a function-local static). Returns the view of the table, building it the
// first time.
StaticTableView* FUN_140a4f6e0()
{
    if (!(DAT_145a62cd8 & 1)) {
        DAT_145a62cd8 |= 1;
        DAT_145a62cc8.table = DAT_145a62540;
        DAT_145a62cc8.count = 0xa ;
    }
    return &DAT_145a62cc8;
}
}   // namespace f4m_140a4f6e0

// @f4 0x140a4f720
namespace f4m_140a4f720 {
// src: reasoned name. A table and its entry count, built once.
struct StaticTableView {
    const void* table;  // 00
    uint64_t count;     // 08
};

extern uint32_t DAT_145a62cf0;          // initialization flags of the view below (bit 0 once built)
extern StaticTableView DAT_145a62ce0;   // the view
extern const char DAT_145a62400[];      // the table (0x1  entries)

// src: reasoned name (one instance of a function-local static). Returns the view of the table, building it the
// first time.
StaticTableView* FUN_140a4f720()
{
    if (!(DAT_145a62cf0 & 1)) {
        DAT_145a62cf0 |= 1;
        DAT_145a62ce0.table = DAT_145a62400;
        DAT_145a62ce0.count = 0x1 ;
    }
    return &DAT_145a62ce0;
}
}   // namespace f4m_140a4f720

// @f4 0x140a4f760
namespace f4m_140a4f760 {
// src: reasoned name. A table and its entry count, built once.
struct StaticTableView {
    const void* table;  // 00
    uint64_t count;     // 08
};

extern uint32_t DAT_145a62d08;          // initialization flags of the view below (bit 0 once built)
extern StaticTableView DAT_145a62cf8;   // the view
extern const char DAT_145a62a48[];      // the table (0x5  entries)

// src: reasoned name (one instance of a function-local static). Returns the view of the table, building it the
// first time.
StaticTableView* FUN_140a4f760()
{
    if (!(DAT_145a62d08 & 1)) {
        DAT_145a62d08 |= 1;
        DAT_145a62cf8.table = DAT_145a62a48;
        DAT_145a62cf8.count = 0x5 ;
    }
    return &DAT_145a62cf8;
}
}   // namespace f4m_140a4f760

// @f4 0x140a4f7a0
namespace f4m_140a4f7a0 {
// src: reasoned name. A table and its entry count, built once.
struct StaticTableView {
    const void* table;  // 00
    uint64_t count;     // 08
};

extern uint32_t DAT_145a62d20;          // initialization flags of the view below (bit 0 once built)
extern StaticTableView DAT_145a62d10;   // the view
extern const char DAT_145a624f0[];      // the table (0xa  entries)

// src: reasoned name (one instance of a function-local static). Returns the view of the table, building it the
// first time.
StaticTableView* FUN_140a4f7a0()
{
    if (!(DAT_145a62d20 & 1)) {
        DAT_145a62d20 |= 1;
        DAT_145a62d10.table = DAT_145a624f0;
        DAT_145a62d10.count = 0xa
;
    }
    return &DAT_145a62d10;
}
}   // namespace f4m_140a4f7a0

// @f4 0x140a4f7e0
namespace f4m_140a4f7e0 {
extern unsigned char DAT_145a62be0[];
extern void* DAT_145a62d28;
extern uint64_t DAT_145a62d30;
extern uint32_t DAT_145a62d38;

void* FUN_140a4f7e0()
{
    if ((DAT_145a62d38 & 1) == 0) {
        DAT_145a62d30 = 14;
        DAT_145a62d38 |= 1;
        DAT_145a62d28 = DAT_145a62be0;
    }
    return &DAT_145a62d28;
}
}   // namespace f4m_140a4f7e0

// @f4 0x140a4f820
namespace f4m_140a4f820 {
// src: reasoned name. A table and its entry count, built once.
struct StaticTableView {
    const void* table;  // 00
    uint64_t count;     // 08
};

extern uint32_t DAT_145a62d50;          // initialization flags of the view below (bit 0 once built)
extern StaticTableView DAT_145a62d40;   // the view
extern const char DAT_145a62998[];      // the table (0x5  entries)

// src: reasoned name (one instance of a function-local static). Returns the view of the table, building it the
// first time.
StaticTableView* FUN_140a4f820()
{
    if (!(DAT_145a62d50 & 1)) {
        DAT_145a62d50 |= 1;
        DAT_145a62d40.table = DAT_145a62998;
        DAT_145a62d40.count = 0x5
;
    }
    return &DAT_145a62d40;
}
}   // namespace f4m_140a4f820

// @f4 0x140a4f860
namespace f4m_140a4f860 {
extern unsigned char DAT_145a62a00[];
extern void* DAT_145a62d58;
extern uint64_t DAT_145a62d60;
extern uint32_t DAT_145a62d68;

void* FUN_140a4f860()
{
    if ((DAT_145a62d68 & 1) == 0) {
        DAT_145a62d60 = 9;
        DAT_145a62d68 |= 1;
        DAT_145a62d58 = DAT_145a62a00;
    }
    return &DAT_145a62d58;
}
}   // namespace f4m_140a4f860

// @f4 0x140a4f8a0
namespace f4m_140a4f8a0 {
// src: reasoned name. A table and its entry count, built once.
struct StaticTableView {
    const void* table;  // 00
    uint64_t count;     // 08
};

extern uint32_t DAT_145a62d80;          // initialization flags of the view below (bit 0 once built)
extern StaticTableView DAT_145a62d70;   // the view
extern const char DAT_145a627c0[];      // the table (0xa  entries)

// src: reasoned name (one instance of a function-local static). Returns the view of the table, building it the
// first time.
StaticTableView* FUN_140a4f8a0()
{
    if (!(DAT_145a62d80 & 1)) {
        DAT_145a62d80 |= 1;
        DAT_145a62d70.table = DAT_145a627c0;
        DAT_145a62d70.count = 0xa
;
    }
    return &DAT_145a62d70;
}
}   // namespace f4m_140a4f8a0

// @f4 0x140a4f8e0
namespace f4m_140a4f8e0 {
extern int DAT_145a62d90;
extern int DAT_145a62d94;
extern int DAT_145a62d98;
extern unsigned char DAT_145a62a70[];
extern void* DAT_145a62d88;

void* FUN_140a4f8e0()
{
    if ((DAT_145a62d98 & 1) == 0)
    {
        DAT_145a62d90 = 8;
        DAT_145a62d94 = 2;
        DAT_145a62d98 = DAT_145a62d98 | 1;
        DAT_145a62d88 = DAT_145a62a70;
    }
    return &DAT_145a62d88;
}
}   // namespace f4m_140a4f8e0

// @f4 0x140a4f930
namespace f4m_140a4f930 {
extern unsigned char DAT_145a62780[];
extern void* DAT_145a62db8;
extern uint64_t DAT_145a62dc0;
extern uint32_t DAT_145a62dc8;

void* FUN_140a4f930()
{
    if ((DAT_145a62dc8 & 1) == 0) {
        DAT_145a62dc0 = 4;
        DAT_145a62dc8 |= 1;
        DAT_145a62db8 = DAT_145a62780;
    }
    return &DAT_145a62db8;
}
}   // namespace f4m_140a4f930

// @f4 0x140a4f970
namespace f4m_140a4f970 {
extern unsigned char DAT_145a62478[];
extern void* DAT_145a62dd0;
extern uint64_t DAT_145a62dd8;
extern uint32_t DAT_145a62de0;

void* FUN_140a4f970()
{
    if ((DAT_145a62de0 & 1) == 0) {
        DAT_145a62dd8 = 7;
        DAT_145a62de0 |= 1;
        DAT_145a62dd0 = DAT_145a62478;
    }
    return &DAT_145a62dd0;
}
}   // namespace f4m_140a4f970

// @f4 0x140a4f9b0
namespace f4m_140a4f9b0 {
extern unsigned char DAT_145a62590[];
extern void* DAT_145a62de8;
extern uint64_t DAT_145a62df0;
extern uint32_t DAT_145a62df8;

void* FUN_140a4f9b0()
{
    if ((DAT_145a62df8 & 1) == 0) {
        DAT_145a62df0 = 21;
        DAT_145a62df8 |= 1;
        DAT_145a62de8 = DAT_145a62590;
    }
    return &DAT_145a62de8;
}
}   // namespace f4m_140a4f9b0

// @f4 0x140a4f9f0
namespace f4m_140a4f9f0 {
extern int DAT_145a62e08;
extern int DAT_145a62e0c;
extern int DAT_145a62e10;
extern unsigned char DAT_145a62430[];
extern void* DAT_145a62e00;

void* FUN_140a4f9f0()
{
    if ((DAT_145a62e10 & 1) == 0)
    {
        DAT_145a62e08 = 9;
        DAT_145a62e0c = 1;
        DAT_145a62e10 = DAT_145a62e10 | 1;
        DAT_145a62e00 = DAT_145a62430;
    }
    return &DAT_145a62e00;
}
}   // namespace f4m_140a4f9f0

// @f4 0x140a4fa40
namespace f4m_140a4fa40 {
extern unsigned char DAT_145a628b0[];
extern void* DAT_145a62e30;
extern uint64_t DAT_145a62e38;
extern uint32_t DAT_145a62e40;

void* FUN_140a4fa40()
{
    if ((DAT_145a62e40 & 1) == 0) {
        DAT_145a62e38 = 20;
        DAT_145a62e40 |= 1;
        DAT_145a62e30 = DAT_145a628b0;
    }
    return &DAT_145a62e30;
}
}   // namespace f4m_140a4fa40

// @f4 0x140a4fa80
namespace f4m_140a4fa80 {
extern unsigned char DAT_145a62810[];
extern void* DAT_145a62e18;
extern uint64_t DAT_145a62e20;
extern uint32_t DAT_145a62e28;

void* FUN_140a4fa80()
{
    if ((DAT_145a62e28 & 1) == 0) {
        DAT_145a62e20 = 20;
        DAT_145a62e28 |= 1;
        DAT_145a62e18 = DAT_145a62810;
    }
    return &DAT_145a62e18;
}
}   // namespace f4m_140a4fa80

// @f4 0x140a4fac0
namespace f4m_140a4fac0 {
extern int DAT_145a62e50;
extern int DAT_145a62e54;
extern int DAT_145a62e58;
extern unsigned char DAT_145a62b90[];
extern void* DAT_145a62e48;

void* FUN_140a4fac0()
{
    if ((DAT_145a62e58 & 1) == 0)
    {
        DAT_145a62e50 = 0xa;
        DAT_145a62e54 = 2;
        DAT_145a62e58 = DAT_145a62e58 | 1;
        DAT_145a62e48 = DAT_145a62b90;
    }
    return &DAT_145a62e48;
}
}   // namespace f4m_140a4fac0

// @f4 0x140a4fb10
namespace f4m_140a4fb10 {
// Returns the static ten-entry table descriptor, filling it on first use.
// src: reasoned name unknown; kept as the placeholder.

struct TableView140a4fb10 {
    void* entries;
    uint64_t count;
};

extern uint32_t DAT_145a62e70;              // first-use guard
extern TableView140a4fb10 DAT_145a62e60;    // the descriptor
extern uint8_t DAT_145a62700[];             // the table

TableView140a4fb10* FUN_140a4fb10()
{
    if (!(DAT_145a62e70 & 1)) {
        DAT_145a62e70 |= 1;
        DAT_145a62e60.count = 10;
        DAT_145a62e60.entries = DAT_145a62700;
    }
    return &DAT_145a62e60;
}
}   // namespace f4m_140a4fb10

// @f4 0x140a4fb50
namespace f4m_140a4fb50 {
// src: reasoned name. A table and its entry count, built once.
struct StaticTableView {
    const void* table;  // 00
    uint64_t count;     // 08
};

extern uint32_t DAT_145a62e88;          // initialization flags of the view below (bit 0 once built)
extern StaticTableView DAT_145a62e78;   // the view
extern const char DAT_145a62408[];      // the table (0x5  entries)

// src: reasoned name (one instance of a function-local static). Returns the view of the table, building it the
// first time.
StaticTableView* FUN_140a4fb50()
{
    if (!(DAT_145a62e88 & 1)) {
        DAT_145a62e88 |= 1;
        DAT_145a62e78.table = DAT_145a62408;
        DAT_145a62e78.count = 0x5
;
    }
    return &DAT_145a62e78;
}
}   // namespace f4m_140a4fb50

// @f4 0x140a4fb90
namespace f4m_140a4fb90 {
extern unsigned char DAT_145a62670[];
extern void* DAT_145a62e90;
extern uint64_t DAT_145a62e98;
extern uint32_t DAT_145a62ea0;

void* FUN_140a4fb90()
{
    if ((DAT_145a62ea0 & 1) == 0) {
        DAT_145a62e98 = 15;
        DAT_145a62ea0 |= 1;
        DAT_145a62e90 = DAT_145a62670;
    }
    return &DAT_145a62e90;
}
}   // namespace f4m_140a4fb90

// @f4 0x140a4fbd0
namespace f4m_140a4fbd0 {
extern unsigned char DAT_145a62ab0[];
extern void* DAT_145a62ea8;
extern uint64_t DAT_145a62eb0;
extern uint32_t DAT_145a62eb8;

void* FUN_140a4fbd0()
{
    if ((DAT_145a62eb8 & 1) == 0) {
        DAT_145a62eb0 = 21;
        DAT_145a62eb8 |= 1;
        DAT_145a62ea8 = DAT_145a62ab0;
    }
    return &DAT_145a62ea8;
}
}   // namespace f4m_140a4fbd0

// @f4 0x140a4fc10
namespace f4m_140a4fc10 {
extern int DAT_145a62ec8;
extern int DAT_145a62ecc;
extern int DAT_145a62ed0;
extern unsigned char DAT_145a62b58[];
extern void* DAT_145a62ec0;

void* FUN_140a4fc10()
{
    if ((DAT_145a62ed0 & 1) == 0)
    {
        DAT_145a62ec8 = 6;
        DAT_145a62ecc = 2;
        DAT_145a62ed0 = DAT_145a62ed0 | 1;
        DAT_145a62ec0 = DAT_145a62b58;
    }
    return &DAT_145a62ec0;
}
}   // namespace f4m_140a4fc10

// @f4 0x140a4fc60
namespace f4m_140a4fc60 {
extern int DAT_145a621c8;
extern unsigned char DAT_145a621c0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9760();

void* FUN_140a4fc60()
{
    if ((DAT_145a621c8 & 1) == 0)
    {
        DAT_145a621c8 = DAT_145a621c8 | 1;
        FUN_141b41d40(DAT_145a621c0, "ActivateTypeMode");
        FUN_142936bcc(FUN_142bc9760);
    }
    return DAT_145a621c0;
}
}   // namespace f4m_140a4fc60

// @f4 0x140a4fcc0
namespace f4m_140a4fcc0 {
extern int DAT_145a621d8;
extern unsigned char DAT_145a621d0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9770();

void* FUN_140a4fcc0()
{
    if ((DAT_145a621d8 & 1) == 0)
    {
        DAT_145a621d8 = DAT_145a621d8 | 1;
        FUN_141b41d40(DAT_145a621d0, "All");
        FUN_142936bcc(FUN_142bc9770);
    }
    return DAT_145a621d0;
}
}   // namespace f4m_140a4fcc0

// @f4 0x140a4fd20
namespace f4m_140a4fd20 {
extern int DAT_145a621e8;
extern unsigned char DAT_145a621e0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9780();

void* FUN_140a4fd20()
{
    if ((DAT_145a621e8 & 1) == 0)
    {
        DAT_145a621e8 = DAT_145a621e8 | 1;
        FUN_141b41d40(DAT_145a621e0, "AutoVanity");
        FUN_142936bcc(FUN_142bc9780);
    }
    return DAT_145a621e0;
}
}   // namespace f4m_140a4fd20

// @f4 0x140a4fd80
namespace f4m_140a4fd80 {
extern int DAT_145a621f8;
extern unsigned char DAT_145a621f0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9790();

void* FUN_140a4fd80()
{
    if ((DAT_145a621f8 & 1) == 0)
    {
        DAT_145a621f8 = DAT_145a621f8 | 1;
        FUN_141b41d40(DAT_145a621f0, "BookMode");
        FUN_142936bcc(FUN_142bc9790);
    }
    return DAT_145a621f0;
}
}   // namespace f4m_140a4fd80

// @f4 0x140a4fde0
namespace f4m_140a4fde0 {
extern int DAT_145a62208;
extern unsigned char DAT_145a62200[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc97a0();

void* FUN_140a4fde0()
{
    if ((DAT_145a62208 & 1) == 0)
    {
        DAT_145a62208 = DAT_145a62208 | 1;
        FUN_141b41d40(DAT_145a62200, "CharGen_Init");
        FUN_142936bcc(FUN_142bc97a0);
    }
    return DAT_145a62200;
}
}   // namespace f4m_140a4fde0

// @f4 0x140a4fe40
namespace f4m_140a4fe40 {
extern int DAT_145a62218;
extern unsigned char DAT_145a62210[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc97b0();

void* FUN_140a4fe40()
{
    if ((DAT_145a62218 & 1) == 0)
    {
        DAT_145a62218 = DAT_145a62218 | 1;
        FUN_141b41d40(DAT_145a62210, "CharGen_WalkingToVault");
        FUN_142936bcc(FUN_142bc97b0);
    }
    return DAT_145a62210;
}
}   // namespace f4m_140a4fe40

// @f4 0x140a4fea0
namespace f4m_140a4fea0 {
extern int DAT_145a62228;
extern unsigned char DAT_145a62220[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc97c0();

void* FUN_140a4fea0()
{
    if ((DAT_145a62228 & 1) == 0)
    {
        DAT_145a62228 = DAT_145a62228 | 1;
        FUN_141b41d40(DAT_145a62220, "ContainerMode");
        FUN_142936bcc(FUN_142bc97c0);
    }
    return DAT_145a62220;
}
}   // namespace f4m_140a4fea0

// @f4 0x140a4ff00
namespace f4m_140a4ff00 {
extern int DAT_145a62238;
extern unsigned char DAT_145a62230[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc97d0();

void* FUN_140a4ff00()
{
    if ((DAT_145a62238 & 1) == 0)
    {
        DAT_145a62238 = DAT_145a62238 | 1;
        FUN_141b41d40(DAT_145a62230, "DialogueCameraMode");
        FUN_142936bcc(FUN_142bc97d0);
    }
    return DAT_145a62230;
}
}   // namespace f4m_140a4ff00

// @f4 0x140a4ff60
namespace f4m_140a4ff60 {
extern int DAT_145a62248;
extern unsigned char DAT_145a62240[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc97e0();

void* FUN_140a4ff60()
{
    if ((DAT_145a62248 & 1) == 0)
    {
        DAT_145a62248 = DAT_145a62248 | 1;
        FUN_141b41d40(DAT_145a62240, "DialogueMode");
        FUN_142936bcc(FUN_142bc97e0);
    }
    return DAT_145a62240;
}
}   // namespace f4m_140a4ff60

// @f4 0x140a4ffc0
namespace f4m_140a4ffc0 {
extern int DAT_145a62258;
extern unsigned char DAT_145a62250[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9800();

void* FUN_140a4ffc0()
{
    if ((DAT_145a62258 & 1) == 0)
    {
        DAT_145a62258 = DAT_145a62258 | 1;
        FUN_141b41d40(DAT_145a62250, "Favor");
        FUN_142936bcc(FUN_142bc9800);
    }
    return DAT_145a62250;
}
}   // namespace f4m_140a4ffc0
