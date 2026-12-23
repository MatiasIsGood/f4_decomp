// src/f4staging/f4blk_142bf0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142bfb000
namespace f4m_142bfb000 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf0e0;
void FUN_141b41e60(void *object);

void FUN_142bfb000() { FUN_141b41e60(&DAT_145adf0e0); }
}   // namespace f4m_142bfb000

// @f4 0x142bfb010
namespace f4m_142bfb010 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf0c0;
void FUN_141b41e60(void *object);

void FUN_142bfb010() { FUN_141b41e60(&DAT_145adf0c0); }
}   // namespace f4m_142bfb010

// @f4 0x142bfb020
namespace f4m_142bfb020 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf0d8;
void FUN_141b41e60(void *object);

void FUN_142bfb020() { FUN_141b41e60(&DAT_145adf0d8); }
}   // namespace f4m_142bfb020

// @f4 0x142bfb030
namespace f4m_142bfb030 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf0d0;
void FUN_141b41e60(void *object);

void FUN_142bfb030() { FUN_141b41e60(&DAT_145adf0d0); }
}   // namespace f4m_142bfb030

// @f4 0x142bfb040
namespace f4m_142bfb040 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf0c8;
void FUN_141b41e60(void *object);

void FUN_142bfb040() { FUN_141b41e60(&DAT_145adf0c8); }
}   // namespace f4m_142bfb040

// @f4 0x142bfb050
namespace f4m_142bfb050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf108;
void FUN_141b41e60(void *object);

void FUN_142bfb050() { FUN_141b41e60(&DAT_145adf108); }
}   // namespace f4m_142bfb050

// @f4 0x142bfb060
namespace f4m_142bfb060 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf0e8;
void FUN_141b41e60(void *object);

void FUN_142bfb060() { FUN_141b41e60(&DAT_145adf0e8); }
}   // namespace f4m_142bfb060

// @f4 0x142bfb070
namespace f4m_142bfb070 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf100;
void FUN_141b41e60(void *object);

void FUN_142bfb070() { FUN_141b41e60(&DAT_145adf100); }
}   // namespace f4m_142bfb070

// @f4 0x142bfb080
namespace f4m_142bfb080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf0f8;
void FUN_141b41e60(void *object);

void FUN_142bfb080() { FUN_141b41e60(&DAT_145adf0f8); }
}   // namespace f4m_142bfb080

// @f4 0x142bfb090
namespace f4m_142bfb090 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf0f0;
void FUN_141b41e60(void *object);

void FUN_142bfb090() { FUN_141b41e60(&DAT_145adf0f0); }
}   // namespace f4m_142bfb090

// @f4 0x142bfb0c0
namespace f4m_142bfb0c0 {
// Vftable of SettingT<INISettingCollection>.  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a930[];

struct Setting
{
    const unsigned char* vftable; // 0x00
};

// GameScript::anonymous namespace::bScriptSoundsEnabled  // src: PDB 1.10.155
extern Setting DAT_143822a68;

// SettingT<INISettingCollection>::InitCollection  // src: PDB 1.10.155
extern void FUN_140024120(void);
// Setting::~Setting  // src: PDB 1.10.155
extern void FUN_141c91ef0(Setting* setting);

struct Collection
{
    virtual void unk0() = 0;                   // 0x00
    virtual void unk1() = 0;                   // 0x08
    virtual void Remove(Setting* setting) = 0; // 0x10
};

// SettingT<INISettingCollection>::pCollection  // src: PDB 1.10.155
extern Collection* DAT_145edb528;

// GameScript::anonymous namespace::dynamic atexit destructor for
// 'bScriptSoundsEnabled'  // src: PDB 1.10.155
void FUN_142bfb0c0(void)
{
    DAT_143822a68.vftable = DAT_142c4a930;
    FUN_140024120();
    DAT_145edb528->Remove(&DAT_143822a68);
    FUN_141c91ef0(&DAT_143822a68);
}
}   // namespace f4m_142bfb0c0

// @f4 0x142bfb100
namespace f4m_142bfb100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf130;
void FUN_141b41e60(void *object);

void FUN_142bfb100() { FUN_141b41e60(&DAT_145adf130); }
}   // namespace f4m_142bfb100

// @f4 0x142bfb110
namespace f4m_142bfb110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf110;
void FUN_141b41e60(void *object);

void FUN_142bfb110() { FUN_141b41e60(&DAT_145adf110); }
}   // namespace f4m_142bfb110

// @f4 0x142bfb120
namespace f4m_142bfb120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf128;
void FUN_141b41e60(void *object);

void FUN_142bfb120() { FUN_141b41e60(&DAT_145adf128); }
}   // namespace f4m_142bfb120

// @f4 0x142bfb130
namespace f4m_142bfb130 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf120;
void FUN_141b41e60(void *object);

void FUN_142bfb130() { FUN_141b41e60(&DAT_145adf120); }
}   // namespace f4m_142bfb130

// @f4 0x142bfb140
namespace f4m_142bfb140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf118;
void FUN_141b41e60(void *object);

void FUN_142bfb140() { FUN_141b41e60(&DAT_145adf118); }
}   // namespace f4m_142bfb140

// @f4 0x142bfb150
namespace f4m_142bfb150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf1a8;
void FUN_141b41e60(void *object);

void FUN_142bfb150() { FUN_141b41e60(&DAT_145adf1a8); }
}   // namespace f4m_142bfb150

// @f4 0x142bfb160
namespace f4m_142bfb160 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf188;
void FUN_141b41e60(void *object);

void FUN_142bfb160() { FUN_141b41e60(&DAT_145adf188); }
}   // namespace f4m_142bfb160

// @f4 0x142bfb170
namespace f4m_142bfb170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf1a0;
void FUN_141b41e60(void *object);

void FUN_142bfb170() { FUN_141b41e60(&DAT_145adf1a0); }
}   // namespace f4m_142bfb170

// @f4 0x142bfb180
namespace f4m_142bfb180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf198;
void FUN_141b41e60(void *object);

void FUN_142bfb180() { FUN_141b41e60(&DAT_145adf198); }
}   // namespace f4m_142bfb180

// @f4 0x142bfb190
namespace f4m_142bfb190 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf190;
void FUN_141b41e60(void *object);

void FUN_142bfb190() { FUN_141b41e60(&DAT_145adf190); }
}   // namespace f4m_142bfb190

// @f4 0x142bfb1a0
namespace f4m_142bfb1a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf1d0;
void FUN_141b41e60(void *object);

void FUN_142bfb1a0() { FUN_141b41e60(&DAT_145adf1d0); }
}   // namespace f4m_142bfb1a0

// @f4 0x142bfb1b0
namespace f4m_142bfb1b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf1b0;
void FUN_141b41e60(void *object);

void FUN_142bfb1b0() { FUN_141b41e60(&DAT_145adf1b0); }
}   // namespace f4m_142bfb1b0

// @f4 0x142bfb1c0
namespace f4m_142bfb1c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf1c8;
void FUN_141b41e60(void *object);

void FUN_142bfb1c0() { FUN_141b41e60(&DAT_145adf1c8); }
}   // namespace f4m_142bfb1c0

// @f4 0x142bfb1d0
namespace f4m_142bfb1d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf1c0;
void FUN_141b41e60(void *object);

void FUN_142bfb1d0() { FUN_141b41e60(&DAT_145adf1c0); }
}   // namespace f4m_142bfb1d0

// @f4 0x142bfb1e0
namespace f4m_142bfb1e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf1b8;
void FUN_141b41e60(void *object);

void FUN_142bfb1e0() { FUN_141b41e60(&DAT_145adf1b8); }
}   // namespace f4m_142bfb1e0

// @f4 0x142bfb1f0
namespace f4m_142bfb1f0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bfb1f0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bfb1f0

// @f4 0x142bfb270
namespace f4m_142bfb270 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf1f8;
void FUN_141b41e60(void *object);

void FUN_142bfb270() { FUN_141b41e60(&DAT_145adf1f8); }
}   // namespace f4m_142bfb270

// @f4 0x142bfb280
namespace f4m_142bfb280 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf1d8;
void FUN_141b41e60(void *object);

void FUN_142bfb280() { FUN_141b41e60(&DAT_145adf1d8); }
}   // namespace f4m_142bfb280

// @f4 0x142bfb290
namespace f4m_142bfb290 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf1f0;
void FUN_141b41e60(void *object);

void FUN_142bfb290() { FUN_141b41e60(&DAT_145adf1f0); }
}   // namespace f4m_142bfb290

// @f4 0x142bfb2a0
namespace f4m_142bfb2a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf1e8;
void FUN_141b41e60(void *object);

void FUN_142bfb2a0() { FUN_141b41e60(&DAT_145adf1e8); }
}   // namespace f4m_142bfb2a0

// @f4 0x142bfb2b0
namespace f4m_142bfb2b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf1e0;
void FUN_141b41e60(void *object);

void FUN_142bfb2b0() { FUN_141b41e60(&DAT_145adf1e0); }
}   // namespace f4m_142bfb2b0

// @f4 0x142bfb2c0
namespace f4m_142bfb2c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf228;
void FUN_141b41e60(void *object);

void FUN_142bfb2c0() { FUN_141b41e60(&DAT_145adf228); }
}   // namespace f4m_142bfb2c0

// @f4 0x142bfb2d0
namespace f4m_142bfb2d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf208;
void FUN_141b41e60(void *object);

void FUN_142bfb2d0() { FUN_141b41e60(&DAT_145adf208); }
}   // namespace f4m_142bfb2d0

// @f4 0x142bfb2e0
namespace f4m_142bfb2e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf220;
void FUN_141b41e60(void *object);

void FUN_142bfb2e0() { FUN_141b41e60(&DAT_145adf220); }
}   // namespace f4m_142bfb2e0

// @f4 0x142bfb2f0
namespace f4m_142bfb2f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf218;
void FUN_141b41e60(void *object);

void FUN_142bfb2f0() { FUN_141b41e60(&DAT_145adf218); }
}   // namespace f4m_142bfb2f0

// @f4 0x142bfb300
namespace f4m_142bfb300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf210;
void FUN_141b41e60(void *object);

void FUN_142bfb300() { FUN_141b41e60(&DAT_145adf210); }
}   // namespace f4m_142bfb300

// @f4 0x142bfb340
namespace f4m_142bfb340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf250;
void FUN_141b41e60(void *object);

void FUN_142bfb340() { FUN_141b41e60(&DAT_145adf250); }
}   // namespace f4m_142bfb340

// @f4 0x142bfb350
namespace f4m_142bfb350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf230;
void FUN_141b41e60(void *object);

void FUN_142bfb350() { FUN_141b41e60(&DAT_145adf230); }
}   // namespace f4m_142bfb350

// @f4 0x142bfb360
namespace f4m_142bfb360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf248;
void FUN_141b41e60(void *object);

void FUN_142bfb360() { FUN_141b41e60(&DAT_145adf248); }
}   // namespace f4m_142bfb360

// @f4 0x142bfb370
namespace f4m_142bfb370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf240;
void FUN_141b41e60(void *object);

void FUN_142bfb370() { FUN_141b41e60(&DAT_145adf240); }
}   // namespace f4m_142bfb370

// @f4 0x142bfb380
namespace f4m_142bfb380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf238;
void FUN_141b41e60(void *object);

void FUN_142bfb380() { FUN_141b41e60(&DAT_145adf238); }
}   // namespace f4m_142bfb380

// @f4 0x142bfb390
namespace f4m_142bfb390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf278;
void FUN_141b41e60(void *object);

void FUN_142bfb390() { FUN_141b41e60(&DAT_145adf278); }
}   // namespace f4m_142bfb390

// @f4 0x142bfb3a0
namespace f4m_142bfb3a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf258;
void FUN_141b41e60(void *object);

void FUN_142bfb3a0() { FUN_141b41e60(&DAT_145adf258); }
}   // namespace f4m_142bfb3a0

// @f4 0x142bfb3b0
namespace f4m_142bfb3b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf270;
void FUN_141b41e60(void *object);

void FUN_142bfb3b0() { FUN_141b41e60(&DAT_145adf270); }
}   // namespace f4m_142bfb3b0

// @f4 0x142bfb3c0
namespace f4m_142bfb3c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf268;
void FUN_141b41e60(void *object);

void FUN_142bfb3c0() { FUN_141b41e60(&DAT_145adf268); }
}   // namespace f4m_142bfb3c0

// @f4 0x142bfb3d0
namespace f4m_142bfb3d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf260;
void FUN_141b41e60(void *object);

void FUN_142bfb3d0() { FUN_141b41e60(&DAT_145adf260); }
}   // namespace f4m_142bfb3d0

// @f4 0x142bfb3e0
namespace f4m_142bfb3e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf2a8;
void FUN_141b41e60(void *object);

void FUN_142bfb3e0() { FUN_141b41e60(&DAT_145adf2a8); }
}   // namespace f4m_142bfb3e0

// @f4 0x142bfb3f0
namespace f4m_142bfb3f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf288;
void FUN_141b41e60(void *object);

void FUN_142bfb3f0() { FUN_141b41e60(&DAT_145adf288); }
}   // namespace f4m_142bfb3f0

// @f4 0x142bfb400
namespace f4m_142bfb400 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf2a0;
void FUN_141b41e60(void *object);

void FUN_142bfb400() { FUN_141b41e60(&DAT_145adf2a0); }
}   // namespace f4m_142bfb400

// @f4 0x142bfb410
namespace f4m_142bfb410 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf298;
void FUN_141b41e60(void *object);

void FUN_142bfb410() { FUN_141b41e60(&DAT_145adf298); }
}   // namespace f4m_142bfb410

// @f4 0x142bfb420
namespace f4m_142bfb420 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf290;
void FUN_141b41e60(void *object);

void FUN_142bfb420() { FUN_141b41e60(&DAT_145adf290); }
}   // namespace f4m_142bfb420

// @f4 0x142bfb430
namespace f4m_142bfb430 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142bfb430()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bfb430

// @f4 0x142bfb4e0
namespace f4m_142bfb4e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf420;
void FUN_141b41e60(void *object);

void FUN_142bfb4e0() { FUN_141b41e60(&DAT_145adf420); }
}   // namespace f4m_142bfb4e0

// @f4 0x142bfb4f0
namespace f4m_142bfb4f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf2d0;
void FUN_141b41e60(void *object);

void FUN_142bfb4f0() { FUN_141b41e60(&DAT_145adf2d0); }
}   // namespace f4m_142bfb4f0

// @f4 0x142bfb500
namespace f4m_142bfb500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf2b0;
void FUN_141b41e60(void *object);

void FUN_142bfb500() { FUN_141b41e60(&DAT_145adf2b0); }
}   // namespace f4m_142bfb500

// @f4 0x142bfb510
namespace f4m_142bfb510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf300;
void FUN_141b41e60(void *object);

void FUN_142bfb510() { FUN_141b41e60(&DAT_145adf300); }
}   // namespace f4m_142bfb510

// @f4 0x142bfb520
namespace f4m_142bfb520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf308;
void FUN_141b41e60(void *object);

void FUN_142bfb520() { FUN_141b41e60(&DAT_145adf308); }
}   // namespace f4m_142bfb520

// @f4 0x142bfb530
namespace f4m_142bfb530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf310;
void FUN_141b41e60(void *object);

void FUN_142bfb530() { FUN_141b41e60(&DAT_145adf310); }
}   // namespace f4m_142bfb530

// @f4 0x142bfb540
namespace f4m_142bfb540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf318;
void FUN_141b41e60(void *object);

void FUN_142bfb540() { FUN_141b41e60(&DAT_145adf318); }
}   // namespace f4m_142bfb540

// @f4 0x142bfb550
namespace f4m_142bfb550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf320;
void FUN_141b41e60(void *object);

void FUN_142bfb550() { FUN_141b41e60(&DAT_145adf320); }
}   // namespace f4m_142bfb550

// @f4 0x142bfb560
namespace f4m_142bfb560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf328;
void FUN_141b41e60(void *object);

void FUN_142bfb560() { FUN_141b41e60(&DAT_145adf328); }
}   // namespace f4m_142bfb560

// @f4 0x142bfb570
namespace f4m_142bfb570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf330;
void FUN_141b41e60(void *object);

void FUN_142bfb570() { FUN_141b41e60(&DAT_145adf330); }
}   // namespace f4m_142bfb570

// @f4 0x142bfb580
namespace f4m_142bfb580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf338;
void FUN_141b41e60(void *object);

void FUN_142bfb580() { FUN_141b41e60(&DAT_145adf338); }
}   // namespace f4m_142bfb580

// @f4 0x142bfb590
namespace f4m_142bfb590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf340;
void FUN_141b41e60(void *object);

void FUN_142bfb590() { FUN_141b41e60(&DAT_145adf340); }
}   // namespace f4m_142bfb590

// @f4 0x142bfb5a0
namespace f4m_142bfb5a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf348;
void FUN_141b41e60(void *object);

void FUN_142bfb5a0() { FUN_141b41e60(&DAT_145adf348); }
}   // namespace f4m_142bfb5a0

// @f4 0x142bfb5b0
namespace f4m_142bfb5b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf350;
void FUN_141b41e60(void *object);

void FUN_142bfb5b0() { FUN_141b41e60(&DAT_145adf350); }
}   // namespace f4m_142bfb5b0

// @f4 0x142bfb5c0
namespace f4m_142bfb5c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf358;
void FUN_141b41e60(void *object);

void FUN_142bfb5c0() { FUN_141b41e60(&DAT_145adf358); }
}   // namespace f4m_142bfb5c0

// @f4 0x142bfb5d0
namespace f4m_142bfb5d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf440;
void FUN_141b41e60(void *object);

void FUN_142bfb5d0() { FUN_141b41e60(&DAT_145adf440); }
}   // namespace f4m_142bfb5d0

// @f4 0x142bfb5e0
namespace f4m_142bfb5e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf360;
void FUN_141b41e60(void *object);

void FUN_142bfb5e0() { FUN_141b41e60(&DAT_145adf360); }
}   // namespace f4m_142bfb5e0

// @f4 0x142bfb5f0
namespace f4m_142bfb5f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf368;
void FUN_141b41e60(void *object);

void FUN_142bfb5f0() { FUN_141b41e60(&DAT_145adf368); }
}   // namespace f4m_142bfb5f0

// @f4 0x142bfb600
namespace f4m_142bfb600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf370;
void FUN_141b41e60(void *object);

void FUN_142bfb600() { FUN_141b41e60(&DAT_145adf370); }
}   // namespace f4m_142bfb600

// @f4 0x142bfb610
namespace f4m_142bfb610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf378;
void FUN_141b41e60(void *object);

void FUN_142bfb610() { FUN_141b41e60(&DAT_145adf378); }
}   // namespace f4m_142bfb610

// @f4 0x142bfb620
namespace f4m_142bfb620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf380;
void FUN_141b41e60(void *object);

void FUN_142bfb620() { FUN_141b41e60(&DAT_145adf380); }
}   // namespace f4m_142bfb620

// @f4 0x142bfb630
namespace f4m_142bfb630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf388;
void FUN_141b41e60(void *object);

void FUN_142bfb630() { FUN_141b41e60(&DAT_145adf388); }
}   // namespace f4m_142bfb630

// @f4 0x142bfb640
namespace f4m_142bfb640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf390;
void FUN_141b41e60(void *object);

void FUN_142bfb640() { FUN_141b41e60(&DAT_145adf390); }
}   // namespace f4m_142bfb640

// @f4 0x142bfb650
namespace f4m_142bfb650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf3a0;
void FUN_141b41e60(void *object);

void FUN_142bfb650() { FUN_141b41e60(&DAT_145adf3a0); }
}   // namespace f4m_142bfb650

// @f4 0x142bfb660
namespace f4m_142bfb660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf398;
void FUN_141b41e60(void *object);

void FUN_142bfb660() { FUN_141b41e60(&DAT_145adf398); }
}   // namespace f4m_142bfb660

// @f4 0x142bfb670
namespace f4m_142bfb670 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf3a8;
void FUN_141b41e60(void *object);

void FUN_142bfb670() { FUN_141b41e60(&DAT_145adf3a8); }
}   // namespace f4m_142bfb670

// @f4 0x142bfb680
namespace f4m_142bfb680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf3b0;
void FUN_141b41e60(void *object);

void FUN_142bfb680() { FUN_141b41e60(&DAT_145adf3b0); }
}   // namespace f4m_142bfb680

// @f4 0x142bfb690
namespace f4m_142bfb690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf3b8;
void FUN_141b41e60(void *object);

void FUN_142bfb690() { FUN_141b41e60(&DAT_145adf3b8); }
}   // namespace f4m_142bfb690

// @f4 0x142bfb6a0
namespace f4m_142bfb6a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf3c0;
void FUN_141b41e60(void *object);

void FUN_142bfb6a0() { FUN_141b41e60(&DAT_145adf3c0); }
}   // namespace f4m_142bfb6a0

// @f4 0x142bfb6b0
namespace f4m_142bfb6b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf3c8;
void FUN_141b41e60(void *object);

void FUN_142bfb6b0() { FUN_141b41e60(&DAT_145adf3c8); }
}   // namespace f4m_142bfb6b0

// @f4 0x142bfb6c0
namespace f4m_142bfb6c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf3d0;
void FUN_141b41e60(void *object);

void FUN_142bfb6c0() { FUN_141b41e60(&DAT_145adf3d0); }
}   // namespace f4m_142bfb6c0

// @f4 0x142bfb6d0
namespace f4m_142bfb6d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf3d8;
void FUN_141b41e60(void *object);

void FUN_142bfb6d0() { FUN_141b41e60(&DAT_145adf3d8); }
}   // namespace f4m_142bfb6d0

// @f4 0x142bfb6e0
namespace f4m_142bfb6e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf3e0;
void FUN_141b41e60(void *object);

void FUN_142bfb6e0() { FUN_141b41e60(&DAT_145adf3e0); }
}   // namespace f4m_142bfb6e0

// @f4 0x142bfb6f0
namespace f4m_142bfb6f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf3e8;
void FUN_141b41e60(void *object);

void FUN_142bfb6f0() { FUN_141b41e60(&DAT_145adf3e8); }
}   // namespace f4m_142bfb6f0

// @f4 0x142bfb700
namespace f4m_142bfb700 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf3f0;
void FUN_141b41e60(void *object);

void FUN_142bfb700() { FUN_141b41e60(&DAT_145adf3f0); }
}   // namespace f4m_142bfb700

// @f4 0x142bfb710
namespace f4m_142bfb710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf3f8;
void FUN_141b41e60(void *object);

void FUN_142bfb710() { FUN_141b41e60(&DAT_145adf3f8); }
}   // namespace f4m_142bfb710

// @f4 0x142bfb720
namespace f4m_142bfb720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf400;
void FUN_141b41e60(void *object);

void FUN_142bfb720() { FUN_141b41e60(&DAT_145adf400); }
}   // namespace f4m_142bfb720

// @f4 0x142bfb730
namespace f4m_142bfb730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf408;
void FUN_141b41e60(void *object);

void FUN_142bfb730() { FUN_141b41e60(&DAT_145adf408); }
}   // namespace f4m_142bfb730

// @f4 0x142bfb740
namespace f4m_142bfb740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf410;
void FUN_141b41e60(void *object);

void FUN_142bfb740() { FUN_141b41e60(&DAT_145adf410); }
}   // namespace f4m_142bfb740

// @f4 0x142bfb750
namespace f4m_142bfb750 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf418;
void FUN_141b41e60(void *object);

void FUN_142bfb750() { FUN_141b41e60(&DAT_145adf418); }
}   // namespace f4m_142bfb750

// @f4 0x142bfb760
namespace f4m_142bfb760 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf428;
void FUN_141b41e60(void *object);

void FUN_142bfb760() { FUN_141b41e60(&DAT_145adf428); }
}   // namespace f4m_142bfb760

// @f4 0x142bfb770
namespace f4m_142bfb770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf430;
void FUN_141b41e60(void *object);

void FUN_142bfb770() { FUN_141b41e60(&DAT_145adf430); }
}   // namespace f4m_142bfb770

// @f4 0x142bfb780
namespace f4m_142bfb780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf438;
void FUN_141b41e60(void *object);

void FUN_142bfb780() { FUN_141b41e60(&DAT_145adf438); }
}   // namespace f4m_142bfb780

// @f4 0x142bfb790
namespace f4m_142bfb790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf448;
void FUN_141b41e60(void *object);

void FUN_142bfb790() { FUN_141b41e60(&DAT_145adf448); }
}   // namespace f4m_142bfb790

// @f4 0x142bfb7a0
namespace f4m_142bfb7a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf450;
void FUN_141b41e60(void *object);

void FUN_142bfb7a0() { FUN_141b41e60(&DAT_145adf450); }
}   // namespace f4m_142bfb7a0

// @f4 0x142bfb7b0
namespace f4m_142bfb7b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf458;
void FUN_141b41e60(void *object);

void FUN_142bfb7b0() { FUN_141b41e60(&DAT_145adf458); }
}   // namespace f4m_142bfb7b0

// @f4 0x142bfb7c0
namespace f4m_142bfb7c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf460;
void FUN_141b41e60(void *object);

void FUN_142bfb7c0() { FUN_141b41e60(&DAT_145adf460); }
}   // namespace f4m_142bfb7c0

// @f4 0x142bfb7d0
namespace f4m_142bfb7d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf468;
void FUN_141b41e60(void *object);

void FUN_142bfb7d0() { FUN_141b41e60(&DAT_145adf468); }
}   // namespace f4m_142bfb7d0

// @f4 0x142bfb7e0
namespace f4m_142bfb7e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf470;
void FUN_141b41e60(void *object);

void FUN_142bfb7e0() { FUN_141b41e60(&DAT_145adf470); }
}   // namespace f4m_142bfb7e0

// @f4 0x142bfb7f0
namespace f4m_142bfb7f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf478;
void FUN_141b41e60(void *object);

void FUN_142bfb7f0() { FUN_141b41e60(&DAT_145adf478); }
}   // namespace f4m_142bfb7f0

// @f4 0x142bfb800
namespace f4m_142bfb800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf480;
void FUN_141b41e60(void *object);

void FUN_142bfb800() { FUN_141b41e60(&DAT_145adf480); }
}   // namespace f4m_142bfb800

// @f4 0x142bfb810
namespace f4m_142bfb810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf488;
void FUN_141b41e60(void *object);

void FUN_142bfb810() { FUN_141b41e60(&DAT_145adf488); }
}   // namespace f4m_142bfb810

// @f4 0x142bfb820
namespace f4m_142bfb820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf490;
void FUN_141b41e60(void *object);

void FUN_142bfb820() { FUN_141b41e60(&DAT_145adf490); }
}   // namespace f4m_142bfb820

// @f4 0x142bfb830
namespace f4m_142bfb830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf498;
void FUN_141b41e60(void *object);

void FUN_142bfb830() { FUN_141b41e60(&DAT_145adf498); }
}   // namespace f4m_142bfb830

// @f4 0x142bfb840
namespace f4m_142bfb840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf4a0;
void FUN_141b41e60(void *object);

void FUN_142bfb840() { FUN_141b41e60(&DAT_145adf4a0); }
}   // namespace f4m_142bfb840

// @f4 0x142bfb850
namespace f4m_142bfb850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf4a8;
void FUN_141b41e60(void *object);

void FUN_142bfb850() { FUN_141b41e60(&DAT_145adf4a8); }
}   // namespace f4m_142bfb850

// @f4 0x142bfb860
namespace f4m_142bfb860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf4b0;
void FUN_141b41e60(void *object);

void FUN_142bfb860() { FUN_141b41e60(&DAT_145adf4b0); }
}   // namespace f4m_142bfb860

// @f4 0x142bfb870
namespace f4m_142bfb870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf4b8;
void FUN_141b41e60(void *object);

void FUN_142bfb870() { FUN_141b41e60(&DAT_145adf4b8); }
}   // namespace f4m_142bfb870

// @f4 0x142bfb880
namespace f4m_142bfb880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf4c0;
void FUN_141b41e60(void *object);

void FUN_142bfb880() { FUN_141b41e60(&DAT_145adf4c0); }
}   // namespace f4m_142bfb880

// @f4 0x142bfb890
namespace f4m_142bfb890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf4c8;
void FUN_141b41e60(void *object);

void FUN_142bfb890() { FUN_141b41e60(&DAT_145adf4c8); }
}   // namespace f4m_142bfb890

// @f4 0x142bfb8a0
namespace f4m_142bfb8a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf4d0;
void FUN_141b41e60(void *object);

void FUN_142bfb8a0() { FUN_141b41e60(&DAT_145adf4d0); }
}   // namespace f4m_142bfb8a0

// @f4 0x142bfb8b0
namespace f4m_142bfb8b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf4d8;
void FUN_141b41e60(void *object);

void FUN_142bfb8b0() { FUN_141b41e60(&DAT_145adf4d8); }
}   // namespace f4m_142bfb8b0

// @f4 0x142bfb8c0
namespace f4m_142bfb8c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf4e0;
void FUN_141b41e60(void *object);

void FUN_142bfb8c0() { FUN_141b41e60(&DAT_145adf4e0); }
}   // namespace f4m_142bfb8c0

// @f4 0x142bfb8d0
namespace f4m_142bfb8d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf4e8;
void FUN_141b41e60(void *object);

void FUN_142bfb8d0() { FUN_141b41e60(&DAT_145adf4e8); }
}   // namespace f4m_142bfb8d0

// @f4 0x142bfb8e0
namespace f4m_142bfb8e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf4f0;
void FUN_141b41e60(void *object);

void FUN_142bfb8e0() { FUN_141b41e60(&DAT_145adf4f0); }
}   // namespace f4m_142bfb8e0

// @f4 0x142bfb8f0
namespace f4m_142bfb8f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf4f8;
void FUN_141b41e60(void *object);

void FUN_142bfb8f0() { FUN_141b41e60(&DAT_145adf4f8); }
}   // namespace f4m_142bfb8f0

// @f4 0x142bfb900
namespace f4m_142bfb900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf500;
void FUN_141b41e60(void *object);

void FUN_142bfb900() { FUN_141b41e60(&DAT_145adf500); }
}   // namespace f4m_142bfb900

// @f4 0x142bfb910
namespace f4m_142bfb910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf508;
void FUN_141b41e60(void *object);

void FUN_142bfb910() { FUN_141b41e60(&DAT_145adf508); }
}   // namespace f4m_142bfb910

// @f4 0x142bfb920
namespace f4m_142bfb920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf510;
void FUN_141b41e60(void *object);

void FUN_142bfb920() { FUN_141b41e60(&DAT_145adf510); }
}   // namespace f4m_142bfb920

// @f4 0x142bfb930
namespace f4m_142bfb930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf518;
void FUN_141b41e60(void *object);

void FUN_142bfb930() { FUN_141b41e60(&DAT_145adf518); }
}   // namespace f4m_142bfb930

// @f4 0x142bfb940
namespace f4m_142bfb940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf520;
void FUN_141b41e60(void *object);

void FUN_142bfb940() { FUN_141b41e60(&DAT_145adf520); }
}   // namespace f4m_142bfb940

// @f4 0x142bfb950
namespace f4m_142bfb950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf558;
void FUN_141b41e60(void *object);

void FUN_142bfb950() { FUN_141b41e60(&DAT_145adf558); }
}   // namespace f4m_142bfb950

// @f4 0x142bfb960
namespace f4m_142bfb960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf550;
void FUN_141b41e60(void *object);

void FUN_142bfb960() { FUN_141b41e60(&DAT_145adf550); }
}   // namespace f4m_142bfb960

// @f4 0x142bfb970
namespace f4m_142bfb970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf528;
void FUN_141b41e60(void *object);

void FUN_142bfb970() { FUN_141b41e60(&DAT_145adf528); }
}   // namespace f4m_142bfb970

// @f4 0x142bfb980
namespace f4m_142bfb980 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf548;
void FUN_141b41e60(void *object);

void FUN_142bfb980() { FUN_141b41e60(&DAT_145adf548); }
}   // namespace f4m_142bfb980

// @f4 0x142bfb990
namespace f4m_142bfb990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf530;
void FUN_141b41e60(void *object);

void FUN_142bfb990() { FUN_141b41e60(&DAT_145adf530); }
}   // namespace f4m_142bfb990

// @f4 0x142bfb9a0
namespace f4m_142bfb9a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf538;
void FUN_141b41e60(void *object);

void FUN_142bfb9a0() { FUN_141b41e60(&DAT_145adf538); }
}   // namespace f4m_142bfb9a0

// @f4 0x142bfb9b0
namespace f4m_142bfb9b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf540;
void FUN_141b41e60(void *object);

void FUN_142bfb9b0() { FUN_141b41e60(&DAT_145adf540); }
}   // namespace f4m_142bfb9b0

// @f4 0x142bfb9c0
namespace f4m_142bfb9c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf2c8;
void FUN_141b41e60(void *object);

void FUN_142bfb9c0() { FUN_141b41e60(&DAT_145adf2c8); }
}   // namespace f4m_142bfb9c0

// @f4 0x142bfb9d0
namespace f4m_142bfb9d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf2c0;
void FUN_141b41e60(void *object);

void FUN_142bfb9d0() { FUN_141b41e60(&DAT_145adf2c0); }
}   // namespace f4m_142bfb9d0

// @f4 0x142bfb9e0
namespace f4m_142bfb9e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf2b8;
void FUN_141b41e60(void *object);

void FUN_142bfb9e0() { FUN_141b41e60(&DAT_145adf2b8); }
}   // namespace f4m_142bfb9e0

// @f4 0x142bfb9f0
namespace f4m_142bfb9f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf2f8;
void FUN_141b41e60(void *object);

void FUN_142bfb9f0() { FUN_141b41e60(&DAT_145adf2f8); }
}   // namespace f4m_142bfb9f0

// @f4 0x142bfba00
namespace f4m_142bfba00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf5b0;
void FUN_141b41e60(void *object);

void FUN_142bfba00() { FUN_141b41e60(&DAT_145adf5b0); }
}   // namespace f4m_142bfba00

// @f4 0x142bfba10
namespace f4m_142bfba10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf590;
void FUN_141b41e60(void *object);

void FUN_142bfba10() { FUN_141b41e60(&DAT_145adf590); }
}   // namespace f4m_142bfba10

// @f4 0x142bfba20
namespace f4m_142bfba20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf5b8;
void FUN_141b41e60(void *object);

void FUN_142bfba20() { FUN_141b41e60(&DAT_145adf5b8); }
}   // namespace f4m_142bfba20

// @f4 0x142bfba30
namespace f4m_142bfba30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf5a8;
void FUN_141b41e60(void *object);

void FUN_142bfba30() { FUN_141b41e60(&DAT_145adf5a8); }
}   // namespace f4m_142bfba30

// @f4 0x142bfba40
namespace f4m_142bfba40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf5a0;
void FUN_141b41e60(void *object);

void FUN_142bfba40() { FUN_141b41e60(&DAT_145adf5a0); }
}   // namespace f4m_142bfba40

// @f4 0x142bfba50
namespace f4m_142bfba50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf598;
void FUN_141b41e60(void *object);

void FUN_142bfba50() { FUN_141b41e60(&DAT_145adf598); }
}   // namespace f4m_142bfba50

// @f4 0x142bfba60
namespace f4m_142bfba60 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142bfba60()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bfba60

// @f4 0x142bfbaf0
namespace f4m_142bfbaf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf610;
void FUN_141b41e60(void *object);

void FUN_142bfbaf0() { FUN_141b41e60(&DAT_145adf610); }
}   // namespace f4m_142bfbaf0

// @f4 0x142bfbb00
namespace f4m_142bfbb00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf5f0;
void FUN_141b41e60(void *object);

void FUN_142bfbb00() { FUN_141b41e60(&DAT_145adf5f0); }
}   // namespace f4m_142bfbb00

// @f4 0x142bfbb10
namespace f4m_142bfbb10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf618;
void FUN_141b41e60(void *object);

void FUN_142bfbb10() { FUN_141b41e60(&DAT_145adf618); }
}   // namespace f4m_142bfbb10

// @f4 0x142bfbb20
namespace f4m_142bfbb20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf620;
void FUN_141b41e60(void *object);

void FUN_142bfbb20() { FUN_141b41e60(&DAT_145adf620); }
}   // namespace f4m_142bfbb20

// @f4 0x142bfbb30
namespace f4m_142bfbb30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf608;
void FUN_141b41e60(void *object);

void FUN_142bfbb30() { FUN_141b41e60(&DAT_145adf608); }
}   // namespace f4m_142bfbb30

// @f4 0x142bfbb40
namespace f4m_142bfbb40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf600;
void FUN_141b41e60(void *object);

void FUN_142bfbb40() { FUN_141b41e60(&DAT_145adf600); }
}   // namespace f4m_142bfbb40

// @f4 0x142bfbb50
namespace f4m_142bfbb50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf5f8;
void FUN_141b41e60(void *object);

void FUN_142bfbb50() { FUN_141b41e60(&DAT_145adf5f8); }
}   // namespace f4m_142bfbb50

// @f4 0x142bfbb60
namespace f4m_142bfbb60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfbb60()
{
}
}   // namespace f4m_142bfbb60

// @f4 0x142bfbb70
namespace f4m_142bfbb70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfbb70()
{
}
}   // namespace f4m_142bfbb70

// @f4 0x142bfbb80
namespace f4m_142bfbb80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf690;
void FUN_141b41e60(void *object);

void FUN_142bfbb80() { FUN_141b41e60(&DAT_145adf690); }
}   // namespace f4m_142bfbb80

// @f4 0x142bfbb90
namespace f4m_142bfbb90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf670;
void FUN_141b41e60(void *object);

void FUN_142bfbb90() { FUN_141b41e60(&DAT_145adf670); }
}   // namespace f4m_142bfbb90

// @f4 0x142bfbba0
namespace f4m_142bfbba0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf650;
void FUN_141b41e60(void *object);

void FUN_142bfbba0() { FUN_141b41e60(&DAT_145adf650); }
}   // namespace f4m_142bfbba0

// @f4 0x142bfbbb0
namespace f4m_142bfbbb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf668;
void FUN_141b41e60(void *object);

void FUN_142bfbbb0() { FUN_141b41e60(&DAT_145adf668); }
}   // namespace f4m_142bfbbb0

// @f4 0x142bfbbc0
namespace f4m_142bfbbc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf660;
void FUN_141b41e60(void *object);

void FUN_142bfbbc0() { FUN_141b41e60(&DAT_145adf660); }
}   // namespace f4m_142bfbbc0

// @f4 0x142bfbbd0
namespace f4m_142bfbbd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf658;
void FUN_141b41e60(void *object);

void FUN_142bfbbd0() { FUN_141b41e60(&DAT_145adf658); }
}   // namespace f4m_142bfbbd0

// @f4 0x142bfbbe0
namespace f4m_142bfbbe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf688;
void FUN_141b41e60(void *object);

void FUN_142bfbbe0() { FUN_141b41e60(&DAT_145adf688); }
}   // namespace f4m_142bfbbe0

// @f4 0x142bfbbf0
namespace f4m_142bfbbf0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142bfbbf0()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bfbbf0

// @f4 0x142bfbc50
namespace f4m_142bfbc50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfbc50()
{
}
}   // namespace f4m_142bfbc50

// @f4 0x142bfbc60
namespace f4m_142bfbc60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfbc60()
{
}
}   // namespace f4m_142bfbc60

// @f4 0x142bfbc70
namespace f4m_142bfbc70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf6e0;
void FUN_141b41e60(void *object);

void FUN_142bfbc70() { FUN_141b41e60(&DAT_145adf6e0); }
}   // namespace f4m_142bfbc70

// @f4 0x142bfbc80
namespace f4m_142bfbc80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf6c0;
void FUN_141b41e60(void *object);

void FUN_142bfbc80() { FUN_141b41e60(&DAT_145adf6c0); }
}   // namespace f4m_142bfbc80

// @f4 0x142bfbc90
namespace f4m_142bfbc90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf700;
void FUN_141b41e60(void *object);

void FUN_142bfbc90() { FUN_141b41e60(&DAT_145adf700); }
}   // namespace f4m_142bfbc90

// @f4 0x142bfbca0
namespace f4m_142bfbca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf6f8;
void FUN_141b41e60(void *object);

void FUN_142bfbca0() { FUN_141b41e60(&DAT_145adf6f8); }
}   // namespace f4m_142bfbca0

// @f4 0x142bfbcb0
namespace f4m_142bfbcb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf6d8;
void FUN_141b41e60(void *object);

void FUN_142bfbcb0() { FUN_141b41e60(&DAT_145adf6d8); }
}   // namespace f4m_142bfbcb0

// @f4 0x142bfbcc0
namespace f4m_142bfbcc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf6d0;
void FUN_141b41e60(void *object);

void FUN_142bfbcc0() { FUN_141b41e60(&DAT_145adf6d0); }
}   // namespace f4m_142bfbcc0

// @f4 0x142bfbcd0
namespace f4m_142bfbcd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf6c8;
void FUN_141b41e60(void *object);

void FUN_142bfbcd0() { FUN_141b41e60(&DAT_145adf6c8); }
}   // namespace f4m_142bfbcd0

// @f4 0x142bfbce0
namespace f4m_142bfbce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf6f0;
void FUN_141b41e60(void *object);

void FUN_142bfbce0() { FUN_141b41e60(&DAT_145adf6f0); }
}   // namespace f4m_142bfbce0

// @f4 0x142bfbd00
namespace f4m_142bfbd00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf730;
void FUN_141b41e60(void *object);

void FUN_142bfbd00() { FUN_141b41e60(&DAT_145adf730); }
}   // namespace f4m_142bfbd00

// @f4 0x142bfbd10
namespace f4m_142bfbd10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf710;
void FUN_141b41e60(void *object);

void FUN_142bfbd10() { FUN_141b41e60(&DAT_145adf710); }
}   // namespace f4m_142bfbd10

// @f4 0x142bfbd20
namespace f4m_142bfbd20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf728;
void FUN_141b41e60(void *object);

void FUN_142bfbd20() { FUN_141b41e60(&DAT_145adf728); }
}   // namespace f4m_142bfbd20

// @f4 0x142bfbd30
namespace f4m_142bfbd30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf720;
void FUN_141b41e60(void *object);

void FUN_142bfbd30() { FUN_141b41e60(&DAT_145adf720); }
}   // namespace f4m_142bfbd30

// @f4 0x142bfbd40
namespace f4m_142bfbd40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf718;
void FUN_141b41e60(void *object);

void FUN_142bfbd40() { FUN_141b41e60(&DAT_145adf718); }
}   // namespace f4m_142bfbd40

// @f4 0x142bfbd70
namespace f4m_142bfbd70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf760;
void FUN_141b41e60(void *object);

void FUN_142bfbd70() { FUN_141b41e60(&DAT_145adf760); }
}   // namespace f4m_142bfbd70

// @f4 0x142bfbd80
namespace f4m_142bfbd80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf740;
void FUN_141b41e60(void *object);

void FUN_142bfbd80() { FUN_141b41e60(&DAT_145adf740); }
}   // namespace f4m_142bfbd80

// @f4 0x142bfbd90
namespace f4m_142bfbd90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf778;
void FUN_141b41e60(void *object);

void FUN_142bfbd90() { FUN_141b41e60(&DAT_145adf778); }
}   // namespace f4m_142bfbd90

// @f4 0x142bfbda0
namespace f4m_142bfbda0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf780;
void FUN_141b41e60(void *object);

void FUN_142bfbda0() { FUN_141b41e60(&DAT_145adf780); }
}   // namespace f4m_142bfbda0

// @f4 0x142bfbdb0
namespace f4m_142bfbdb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf758;
void FUN_141b41e60(void *object);

void FUN_142bfbdb0() { FUN_141b41e60(&DAT_145adf758); }
}   // namespace f4m_142bfbdb0

// @f4 0x142bfbdc0
namespace f4m_142bfbdc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf750;
void FUN_141b41e60(void *object);

void FUN_142bfbdc0() { FUN_141b41e60(&DAT_145adf750); }
}   // namespace f4m_142bfbdc0

// @f4 0x142bfbdd0
namespace f4m_142bfbdd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf748;
void FUN_141b41e60(void *object);

void FUN_142bfbdd0() { FUN_141b41e60(&DAT_145adf748); }
}   // namespace f4m_142bfbdd0

// @f4 0x142bfbde0
namespace f4m_142bfbde0 {
extern unsigned char DAT_142db6238[];
extern unsigned char DAT_142db6258[];
extern unsigned char DAT_142db6278[];
extern unsigned char DAT_145adf7b0[];
extern unsigned char DAT_145adf8a0;
extern unsigned char DAT_145adf8c0;
extern void* DAT_145adf898;
extern void* DAT_145adf8b8;
extern void* DAT_145adf8e0;
extern void* DAT_145adf8f0;
void FUN_14292c470(void*);
extern "C" __declspec(dllimport) void __stdcall SteamAPI_UnregisterCallResult(void*, void*);
extern "C" __declspec(dllimport) void __stdcall SteamAPI_UnregisterCallback(void*);

void FUN_142bfbde0()
{
    DAT_145adf8e0 = DAT_142db6278;
    if (DAT_145adf8f0 != 0)
    {
        SteamAPI_UnregisterCallResult(&DAT_145adf8e0, DAT_145adf8f0);
        DAT_145adf8f0 = 0;
    }
    DAT_145adf8b8 = DAT_142db6258;
    if ((DAT_145adf8c0 & 1) != 0)
    {
        SteamAPI_UnregisterCallback(&DAT_145adf8b8);
    }
    DAT_145adf898 = DAT_142db6238;
    if ((DAT_145adf8a0 & 1) != 0)
    {
        SteamAPI_UnregisterCallback(&DAT_145adf898);
    }
    FUN_14292c470(DAT_145adf7b0);
}
}   // namespace f4m_142bfbde0

// @f4 0x142bfbe70
namespace f4m_142bfbe70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adf910;
void FUN_14292d1e0(void *object);

void FUN_142bfbe70() { FUN_14292d1e0(&DAT_145adf910); }
}   // namespace f4m_142bfbe70

// @f4 0x142bfbe80
namespace f4m_142bfbe80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142bfbe80()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142bfbe80

// @f4 0x142bfbe90
namespace f4m_142bfbe90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142bfbe90()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142bfbe90

// @f4 0x142bfbea0
namespace f4m_142bfbea0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142bfbea0()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142bfbea0

// @f4 0x142bfbeb0
namespace f4m_142bfbeb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142bfbeb0()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142bfbeb0

// @f4 0x142bfbec0
namespace f4m_142bfbec0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142bfbec0()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142bfbec0

// @f4 0x142bfbed0
namespace f4m_142bfbed0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142bfbed0()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142bfbed0

// @f4 0x142bfbee0
namespace f4m_142bfbee0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfbee0()
{
}
}   // namespace f4m_142bfbee0

// @f4 0x142bfbef0
namespace f4m_142bfbef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adfac8;
void FUN_141b41e60(void *object);

void FUN_142bfbef0() { FUN_141b41e60(&DAT_145adfac8); }
}   // namespace f4m_142bfbef0

// @f4 0x142bfbf00
namespace f4m_142bfbf00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adfac0;
void FUN_141b41e60(void *object);

void FUN_142bfbf00() { FUN_141b41e60(&DAT_145adfac0); }
}   // namespace f4m_142bfbf00

// @f4 0x142bfbf10
namespace f4m_142bfbf10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adfae0;
void FUN_141b41e60(void *object);

void FUN_142bfbf10() { FUN_141b41e60(&DAT_145adfae0); }
}   // namespace f4m_142bfbf10

// @f4 0x142bfbf20
namespace f4m_142bfbf20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adfad0;
void FUN_141b41e60(void *object);

void FUN_142bfbf20() { FUN_141b41e60(&DAT_145adfad0); }
}   // namespace f4m_142bfbf20

// @f4 0x142bfbf30
namespace f4m_142bfbf30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adfad8;
void FUN_141b41e60(void *object);

void FUN_142bfbf30() { FUN_141b41e60(&DAT_145adfad8); }
}   // namespace f4m_142bfbf30

// @f4 0x142bfbf40
namespace f4m_142bfbf40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adfb38;
void FUN_1414aa130(void *object);

void FUN_142bfbf40() { FUN_1414aa130(&DAT_145adfb38); }
}   // namespace f4m_142bfbf40

// @f4 0x142bfbf50
namespace f4m_142bfbf50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142db9b48;
extern void* DAT_143827b88;

void FUN_142bfbf50()
{
    DAT_143827b88 = &DAT_142db9b48;
}
}   // namespace f4m_142bfbf50

// @f4 0x142bfbf60
namespace f4m_142bfbf60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142db9b48;
extern void* DAT_143827b80;

void FUN_142bfbf60()
{
    DAT_143827b80 = &DAT_142db9b48;
}
}   // namespace f4m_142bfbf60

// @f4 0x142bfbfb0
namespace f4m_142bfbfb0 {
struct RouterCleanup : hkMemoryRouter
{
    static void ReleaseSlot()
    {
        s_memoryRouter.~hkThreadLocalData();
    }
};

void FUN_142bfbfb0()
{
    RouterCleanup::ReleaseSlot();
}
}   // namespace f4m_142bfbfb0

// @f4 0x142bfbfd0
namespace f4m_142bfbfd0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_143828f30;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "sAnimationArchiveName:Archive" (the key of the setting at DAT_143828f30)
void DestroyINISetting_sAnimationArchiveName_Archive()
{
	DAT_143828f30 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143828f30));
	FUN_141c91ef0(&DAT_143828f30);
}
}   // namespace f4m_142bfbfd0
