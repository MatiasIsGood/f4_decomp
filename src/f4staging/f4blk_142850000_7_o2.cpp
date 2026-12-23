// src/f4staging/f4blk_142850000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1428570d0
namespace f4m_1428570d0 {
extern uint8_t DAT_1438c9388;
extern uint32_t DAT_14672326c;
extern uint32_t DAT_146723270;
extern uint32_t DAT_146723274;

void FUN_141b63170(uint32_t);

void FUN_1428570d0()
{
    FUN_141b63170(DAT_146723274);
    FUN_141b63170(DAT_146723270);
    if (DAT_1438c9388 == 0) {
        FUN_141b63170(DAT_14672326c);
    }
}
}   // namespace f4m_1428570d0

// @f4 0x142857300
namespace f4m_142857300 {
// src: PC_PDB_2019 0x142857300
// void DrawWorld::InvalidatePreviousFrameCameraData() (BSShader/DrawWorld.cpp): resets the renderer's previous-frame
// camera data, then makes the previous camera direction and position the current ones and reads the current ones
// from the camera's world transform.

// src: modding community (NiPoint3)
struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3& operator=(const NiPoint3& arPt)
    {
        x = arPt.x;
        y = arPt.y;
        z = arPt.z;
        return *this;
    }

    float x, y, z;
};

// src: modding community (NiMatrix3: three rows padded to 16 bytes)
struct NiMatrix3
{
    float entry[3][4];
};

// src: modding community (NiTransform)
struct NiTransform
{
    NiMatrix3 m_Rotate;     // 00
    NiPoint3 m_Translate;   // 30
    float m_fScale;         // 3c
};

// src: modding community (NiCamera, reduced to its world transform)
class NiCamera
{
public:
    char unk00[0x70];
    NiTransform m_kWorld;   // 70
};

namespace BSGraphics
{
// src: PC_PDB_2019 (BSGraphics::State)
class State
{
public:
    void UpdateAllPreviousFrameCameraData();
};
}

extern BSGraphics::State DAT_146541ef0;   // the renderer state
extern NiCamera* DAT_146723238;           // DrawWorld's camera
extern NiPoint3 DAT_146723300;            // current camera position
extern NiPoint3 DAT_146723310;            // current camera direction
extern NiPoint3 DAT_146723320;            // previous camera position
extern NiPoint3 DAT_146723330;            // previous camera direction

// src: PC_PDB_2019 (DrawWorld)
class DrawWorld
{
public:
    static void InvalidatePreviousFrameCameraData();
};

void DrawWorld::InvalidatePreviousFrameCameraData()
{
    DAT_146541ef0.UpdateAllPreviousFrameCameraData();
    if (DAT_146723238)
    {
        DAT_146723330 = DAT_146723310;
        DAT_146723320 = DAT_146723300;
        const NiTransform& rWorld = DAT_146723238->m_kWorld;
        DAT_146723310 = NiPoint3(rWorld.m_Rotate.entry[0][0], rWorld.m_Rotate.entry[0][1], rWorld.m_Rotate.entry[0][2]);
        DAT_146723300 = rWorld.m_Translate;
    }
}
}   // namespace f4m_142857300

// @f4 0x1428573f0
namespace f4m_1428573f0 {
extern bool DAT_1438c4e44;
extern bool DAT_1438c4e45;
extern int32_t DAT_1467219a4;
extern uint8_t DAT_146721acb;
extern void* DAT_146723350;
extern void* DAT_146723358;
extern void* DAT_146723378;

void FUN_142809a90();
void FUN_14282eeb0(void*);
void FUN_14282f080(void*, int);
void FUN_142869a30();
void FUN_14287fbb0();

void FUN_1428573f0()
{
    FUN_14282f080(DAT_146723350, 0);
    FUN_14282f080(DAT_146723358, 0);
    FUN_14282eeb0(DAT_146723378);
    if (DAT_146721acb != 0) {
        FUN_142869a30();
    }
    FUN_14287fbb0();
    if (!DAT_1438c4e44) {
        DAT_1467219a4++;
        if (DAT_1467219a4 > 20) {
            DAT_1438c4e44 = true;
            DAT_1438c4e45 = true;
            DAT_1467219a4 = 0;
        }
    }
    FUN_142809a90();
}
}   // namespace f4m_1428573f0

// @f4 0x142857700
namespace f4m_142857700 {
void FUN_142857110();

void FUN_142857700(void)
{
    FUN_142857110();
    return;
}
}   // namespace f4m_142857700

// @f4 0x142857710
namespace f4m_142857710 {
void FUN_1428573f0();

void FUN_142857710(void)
{
    FUN_1428573f0();
    return;
}
}   // namespace f4m_142857710

// @f4 0x142857720
namespace f4m_142857720 {
// A global singleton pointer.
extern void* DAT_146723350;

// Returns the singleton stored at DAT_146723350.
void* FUN_142857720()
{
    return DAT_146723350;
}
}   // namespace f4m_142857720

// @f4 0x142857730
namespace f4m_142857730 {
extern void* DAT_146723358;

void* FUN_142857730()
{
    return DAT_146723358;
}
}   // namespace f4m_142857730

// @f4 0x142857740
namespace f4m_142857740 {
extern void* DAT_1467232d0;

void* FUN_142857740()
{
    return DAT_1467232d0;
}
}   // namespace f4m_142857740

// @f4 0x142857750
namespace f4m_142857750 {
extern void* DAT_1467232f8;

void* FUN_142857750()
{
    return DAT_1467232f8;
}
}   // namespace f4m_142857750

// @f4 0x142857760
namespace f4m_142857760 {
extern float DAT_1467232e0;
extern float DAT_1467232e4;
extern float DAT_1467232e8;

// Stores the three floats into the globals at 0x1467232e0.
void FUN_142857760(const float* value)
{
    DAT_1467232e0 = value[0];
    DAT_1467232e4 = value[1];
    DAT_1467232e8 = value[2];
}
}   // namespace f4m_142857760

// @f4 0x142857790
namespace f4m_142857790 {
extern void* DAT_1467231d8;

void FUN_142857790(void* rcx)
{
    DAT_1467231d8 = rcx;
}
}   // namespace f4m_142857790

// @f4 0x1428577a0
namespace f4m_1428577a0 {
extern void* DAT_1467231e0;

void FUN_1428577a0(void* rcx)
{
    DAT_1467231e0 = rcx;
}
}   // namespace f4m_1428577a0

// @f4 0x1428577b0
namespace f4m_1428577b0 {
extern void* DAT_1467231e8;

void FUN_1428577b0(void* rcx)
{
    DAT_1467231e8 = rcx;
}
}   // namespace f4m_1428577b0

// @f4 0x1428577c0
namespace f4m_1428577c0 {
extern void* DAT_1467231f0;

void FUN_1428577c0(void* rcx)
{
    DAT_1467231f0 = rcx;
}
}   // namespace f4m_1428577c0

// @f4 0x1428577d0
namespace f4m_1428577d0 {
extern void* DAT_1467231f8;

void FUN_1428577d0(void* rcx)
{
    DAT_1467231f8 = rcx;
}
}   // namespace f4m_1428577d0

// @f4 0x1428577e0
namespace f4m_1428577e0 {
extern void* DAT_146723200;

void FUN_1428577e0(void* rcx)
{
    DAT_146723200 = rcx;
}
}   // namespace f4m_1428577e0

// @f4 0x1428577f0
namespace f4m_1428577f0 {
extern void* DAT_146723208;

void FUN_1428577f0(void* rcx)
{
    DAT_146723208 = rcx;
}
}   // namespace f4m_1428577f0

// @f4 0x142857800
namespace f4m_142857800 {
extern void* DAT_146723210;

void FUN_142857800(void* rcx)
{
    DAT_146723210 = rcx;
}
}   // namespace f4m_142857800

// @f4 0x142857810
namespace f4m_142857810 {
extern void* DAT_146723220;

void FUN_142857810(void* rcx)
{
    DAT_146723220 = rcx;
}
}   // namespace f4m_142857810

// @f4 0x142857820
namespace f4m_142857820 {
extern void* DAT_146723228;

void FUN_142857820(void* rcx)
{
    DAT_146723228 = rcx;
}
}   // namespace f4m_142857820

// @f4 0x142857830
namespace f4m_142857830 {
extern void* DAT_146723218;

void FUN_142857830(void* rcx)
{
    DAT_146723218 = rcx;
}
}   // namespace f4m_142857830

// @f4 0x142857840
namespace f4m_142857840 {
extern void* DAT_146723230;

void FUN_142857840(void* rcx)
{
    DAT_146723230 = rcx;
}
}   // namespace f4m_142857840

// @f4 0x142857850
namespace f4m_142857850 {
extern void* DAT_146723238;

void FUN_142857850(void* rcx)
{
    DAT_146723238 = rcx;
}
}   // namespace f4m_142857850

// @f4 0x142857860
namespace f4m_142857860 {
extern void* DAT_146723248;

void FUN_142857860(void* rcx)
{
    DAT_146723248 = rcx;
}
}   // namespace f4m_142857860

// @f4 0x142857870
namespace f4m_142857870 {
extern void* DAT_146723250;

void FUN_142857870(void* rcx)
{
    DAT_146723250 = rcx;
}
}   // namespace f4m_142857870

// @f4 0x142857880
namespace f4m_142857880 {
extern float DAT_1438c9380;

void FUN_142857880(float value)
{
    DAT_1438c9380 = value;
}
}   // namespace f4m_142857880

// @f4 0x142857890
namespace f4m_142857890 {
extern float DAT_1438c9384;

void FUN_142857890(float value)
{
    DAT_1438c9384 = value;
}
}   // namespace f4m_142857890

// @f4 0x1428578a0
namespace f4m_1428578a0 {
extern float DAT_146723258;

void FUN_1428578a0(float value)
{
    DAT_146723258 = value;
}
}   // namespace f4m_1428578a0

// @f4 0x1428578b0
namespace f4m_1428578b0 {
extern float DAT_146723260;

void FUN_1428578b0(float value)
{
    DAT_146723260 = value;
}
}   // namespace f4m_1428578b0

// @f4 0x1428578c0
namespace f4m_1428578c0 {
extern float DAT_146723264;

void FUN_1428578c0(float value)
{
    DAT_146723264 = value;
}
}   // namespace f4m_1428578c0

// @f4 0x1428578d0
namespace f4m_1428578d0 {
extern float DAT_14672325c;

void FUN_1428578d0(float value)
{
    DAT_14672325c = value;
}
}   // namespace f4m_1428578d0

// @f4 0x1428578e0
namespace f4m_1428578e0 {
// FUN_1428578e0: stores the given 32-bit value in the global DAT_146723268.
// src: reasoned (name unknown)
extern uint32_t DAT_146723268;

void FUN_1428578e0(uint32_t a_value)
{
    DAT_146723268 = a_value;
}
}   // namespace f4m_1428578e0

// @f4 0x1428578f0
namespace f4m_1428578f0 {
// FUN_1428578f0: stores the given 32-bit value in the global DAT_14672326c.
// src: reasoned (name unknown)
extern uint32_t DAT_14672326c;

void FUN_1428578f0(uint32_t a_value)
{
    DAT_14672326c = a_value;
}
}   // namespace f4m_1428578f0

// @f4 0x142857900
namespace f4m_142857900 {
// FUN_142857900: stores the given 32-bit value in the global DAT_146723270.
// src: reasoned (name unknown)
extern uint32_t DAT_146723270;

void FUN_142857900(uint32_t a_value)
{
    DAT_146723270 = a_value;
}
}   // namespace f4m_142857900

// @f4 0x142857910
namespace f4m_142857910 {
// FUN_142857910: stores the given 32-bit value in the global DAT_146723274.
// src: reasoned (name unknown)
extern uint32_t DAT_146723274;

void FUN_142857910(uint32_t a_value)
{
    DAT_146723274 = a_value;
}
}   // namespace f4m_142857910

// @f4 0x142857920
namespace f4m_142857920 {
extern bool DAT_1438c9388;

void FUN_142857920(bool value)
{
    DAT_1438c9388 = value;
}
}   // namespace f4m_142857920

// @f4 0x142857930
namespace f4m_142857930 {
// mov byte ptr [rip -> DAT_146723278], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_146723278; }

void FUN_142857930(char v)
{
    DAT_146723278 = v;
}
}   // namespace f4m_142857930

// @f4 0x142857940
namespace f4m_142857940 {
// mov byte ptr [rip -> DAT_1438c9389], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_1438c9389; }

void FUN_142857940(char v)
{
    DAT_1438c9389 = v;
}
}   // namespace f4m_142857940

// @f4 0x142857950
namespace f4m_142857950 {
// mov byte ptr [rip -> DAT_146723279], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_146723279; }

void FUN_142857950(char v)
{
    DAT_146723279 = v;
}
}   // namespace f4m_142857950

// @f4 0x142857960
namespace f4m_142857960 {
// mov byte ptr [rip -> DAT_1438c938b], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_1438c938b; }

void FUN_142857960(char v)
{
    DAT_1438c938b = v;
}
}   // namespace f4m_142857960

// @f4 0x142857970
namespace f4m_142857970 {
// mov byte ptr [rip -> DAT_14672327a], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_14672327a; }

void FUN_142857970(char v)
{
    DAT_14672327a = v;
}
}   // namespace f4m_142857970

// @f4 0x142857980
namespace f4m_142857980 {
// mov byte ptr [rip -> DAT_1438c938c], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_1438c938c; }

void FUN_142857980(char v)
{
    DAT_1438c938c = v;
}
}   // namespace f4m_142857980

// @f4 0x142857990
namespace f4m_142857990 {
// mov byte ptr [rip -> DAT_14672327b], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_14672327b; }

void FUN_142857990(char v)
{
    DAT_14672327b = v;
}
}   // namespace f4m_142857990

// @f4 0x1428579a0
namespace f4m_1428579a0 {
extern void* DAT_146723280;

void FUN_1428579a0(void* rcx)
{
    DAT_146723280 = rcx;
}
}   // namespace f4m_1428579a0

// @f4 0x1428579b0
namespace f4m_1428579b0 {
extern void* DAT_146723288;

void FUN_1428579b0(void* rcx)
{
    DAT_146723288 = rcx;
}
}   // namespace f4m_1428579b0

// @f4 0x1428579c0
namespace f4m_1428579c0 {
extern void* DAT_146723290;

void FUN_1428579c0(void* rcx)
{
    DAT_146723290 = rcx;
}
}   // namespace f4m_1428579c0

// @f4 0x1428579d0
namespace f4m_1428579d0 {
extern void* DAT_146723298;

void FUN_1428579d0(void* rcx)
{
    DAT_146723298 = rcx;
}
}   // namespace f4m_1428579d0

// @f4 0x1428579e0
namespace f4m_1428579e0 {
extern void* DAT_1467232a0;

void FUN_1428579e0(void* rcx)
{
    DAT_1467232a0 = rcx;
}
}   // namespace f4m_1428579e0

// @f4 0x1428579f0
namespace f4m_1428579f0 {
extern void* DAT_1467232a8;

void FUN_1428579f0(void* rcx)
{
    DAT_1467232a8 = rcx;
}
}   // namespace f4m_1428579f0

// @f4 0x142857a00
namespace f4m_142857a00 {
extern void* DAT_1467232b0;

void FUN_142857a00(void* rcx)
{
    DAT_1467232b0 = rcx;
}
}   // namespace f4m_142857a00

// @f4 0x142857a10
namespace f4m_142857a10 {
extern void* DAT_1467232b8;

void FUN_142857a10(void* rcx)
{
    DAT_1467232b8 = rcx;
}
}   // namespace f4m_142857a10

// @f4 0x142857a20
namespace f4m_142857a20 {
extern void* DAT_1467232c0;

void FUN_142857a20(void* rcx)
{
    DAT_1467232c0 = rcx;
}
}   // namespace f4m_142857a20

// @f4 0x142857a30
namespace f4m_142857a30 {
// mov byte ptr [rip -> DAT_14672327f], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_14672327f; }

void FUN_142857a30(char v)
{
    DAT_14672327f = v;
}
}   // namespace f4m_142857a30

// @f4 0x142857a40
namespace f4m_142857a40 {
extern float DAT_146723340;
extern float DAT_146723344;
extern float DAT_146723348;

// Stores the three floats into the globals at 0x146723340.
void FUN_142857a40(const float* value)
{
    DAT_146723340 = value[0];
    DAT_146723344 = value[1];
    DAT_146723348 = value[2];
}
}   // namespace f4m_142857a40

// @f4 0x142857a70
namespace f4m_142857a70 {
extern float DAT_1467231d4;

// Stores the float in the global at 0x1467231d4.
void FUN_142857a70(const float* value)
{
    DAT_1467231d4 = *value;
}
}   // namespace f4m_142857a70

// @f4 0x142857a90
namespace f4m_142857a90 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);
extern "C" void* DAT_1467239e0;
extern "C" void* DAT_1467232c8;

extern "C" int FUN_142857a90(void* src, void* src2)
{
    memcpy_s(&DAT_1467239e0, 0x2C, src, 0x2C);
    return memcpy_s(&DAT_1467232c8, 4, src2, 4);
}
}   // namespace f4m_142857a90

// @f4 0x142857ae0
namespace f4m_142857ae0 {
struct Tex { char pad[0x108]; unsigned long long flags; };
struct Slot { char pad[0x208]; Tex* bound; };
extern Slot** DAT_1467231c0;
extern unsigned int DAT_1467231c8;
extern unsigned int DAT_1467231cc;
extern unsigned int DAT_1467231d0;
bool FUN_142857ae0(Tex* tex, bool alt) {
    if (DAT_1467231d0 < (alt ? DAT_1467231cc : DAT_1467231c8)) {
        Slot** slots = DAT_1467231c0;
        unsigned int i;
        for (i = 0; i < DAT_1467231d0; ++i) {
            if (slots[i]->bound == tex) goto done;
        }
        {
            unsigned int idx = DAT_1467231d0++;
            Slot* s = slots[idx];
            Tex* old = s->bound;
            if (old && old != tex) old->flags &= 0xfffffeffffffffffULL;
            s->bound = tex;
            if (tex) tex->flags |= 0x10000000000ULL;
        }
    }
done:
    return DAT_1467231d0 < (alt ? DAT_1467231cc : DAT_1467231c8);
}
}   // namespace f4m_142857ae0

// @f4 0x142857bc0
namespace f4m_142857bc0 {
extern void** DAT_1467231c0;
extern uint32_t DAT_1467231d0;

struct Object_142857bc0
{
    uint8_t unk000[0x108];
    uint64_t flags;              
    uint8_t unk110[0x208 - 0x110];
    void* linked;                
};

void FUN_142857bc0()
{
    for (uint32_t i = 0; i < DAT_1467231d0; ++i)
    {
        Object_142857bc0* object = (Object_142857bc0*)DAT_1467231c0[i];
        void* linked = object->linked;
        if (linked != 0)
            *(uint64_t*)((uint8_t*)linked + 0x108) &= 0xfffffeffffffffffULL;
        object->linked = 0;
    }
    DAT_1467231d0 = 0;
}
}   // namespace f4m_142857bc0

// @f4 0x142857c20
namespace f4m_142857c20 {
// mov byte ptr [rip -> DAT_14672327c], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_14672327c; }

void FUN_142857c20(char v)
{
    DAT_14672327c = v;
}
}   // namespace f4m_142857c20

// @f4 0x142857c30
namespace f4m_142857c30 {
extern uint8_t DAT_14672327c;

uint32_t FUN_142857c30()
{
    return DAT_14672327c;
}
}   // namespace f4m_142857c30

// @f4 0x142857c40
namespace f4m_142857c40 {
// mov byte ptr [rip -> DAT_14672327e], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_14672327e; }

void FUN_142857c40(char v)
{
    DAT_14672327e = v;
}
}   // namespace f4m_142857c40

// @f4 0x142857c50
namespace f4m_142857c50 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_142857c50(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_142857c50

// @f4 0x142857c60
namespace f4m_142857c60 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void FUN_14010d0b0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_142857c60(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_142857c60

// @f4 0x142857ce0
namespace f4m_142857ce0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_142857ce0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_142857ce0

// @f4 0x142857d70
namespace f4m_142857d70 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_142857d70(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142857d70

// @f4 0x142857d90
namespace f4m_142857d90 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_142857d90(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142857d90

// @f4 0x142857de0
namespace f4m_142857de0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry142857de0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager142857de0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager142857de0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry142857de0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_142857de0(void* context, Entry142857de0** item)
{
    EntryManager142857de0* manager = DAT_1458cd0a0;
    Entry142857de0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_142857de0

// @f4 0x142857e30
namespace f4m_142857e30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_142857e30(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_142857e30

// @f4 0x142857ec0
namespace f4m_142857ec0 {
class BSDeferredDecal { public: class BSDFDecal; };
class BSScrapArrayAllocator
{
public:
    void* m_scrapHeap;
    void* data;
    unsigned int capacity;
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int i) const { return static_cast<const T*>(this->data)[i]; }
};
template<class T, class Compare, class Allocator, class Value>
unsigned int FindFirstGreaterThanSorted(const BSTArray<T, Allocator>&, const Value&, Compare&);
// src: PC_PDB_2019 0x142857ec0
template<>
unsigned int FindFirstGreaterThanSorted<BSDeferredDecal::BSDFDecal*, int(BSDeferredDecal::BSDFDecal*, BSDeferredDecal::BSDFDecal*), BSScrapArrayAllocator, BSDeferredDecal::BSDFDecal*>(const BSTArray<BSDeferredDecal::BSDFDecal*, BSScrapArrayAllocator>& arArray, BSDeferredDecal::BSDFDecal* const& arValue, int(&arFunctor)(BSDeferredDecal::BSDFDecal*, BSDeferredDecal::BSDFDecal*))
{
    unsigned int end = arArray.size;
    if (end)
    {
        unsigned int start = 0;
        --end;
        while (start != end)
        {
            unsigned int middle = start + ((end - start) >> 1);
            if (arFunctor(arValue, arArray[middle]) < 0)
            {
                if (middle <= start)
                    break;
                end = middle - 1;
            }
            else
                start = middle + 1;
        }
        if (arFunctor(arValue, arArray[start]) < 0)
            return start;
        if (start == arArray.size - 1)
            return ~0u;
        return start + 1;
}
    return ~0u;
}
}   // namespace f4m_142857ec0

// @f4 0x142857f70
namespace f4m_142857f70 {
struct Item;
struct Context;

uint32_t FUN_1428527c0(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_142857f70(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_1428527c0(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_142857f70

// @f4 0x142857fe0
namespace f4m_142857fe0 {
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

// src: PC_PDB_2019 (NiBound)
class NiBound
{
public:
    float fCenter[3];
    float fRadius;
};

// src: PC_PDB_2019 (NiAVObject, reduced)
class NiAVObject
{
public:
    const NiBound& GetWorldBound() const { return kWorldBound; }

    char cUnknown000[0xb0];
    NiBound kWorldBound;    // b0
};

// src: PC_PDB_2019 (BSCullingGroup, reduced)
class BSCullingGroup
{
public:
    void Add(NiAVObject* apObject, const NiBound& arBound, unsigned int auiFlags);
};

// src: PC_PDB_2019 (NiPointer<T>, reduced)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (NiTObjectArray<T>, reduced)
template <class T>
class NiTObjectArray
{
public:
    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void* __vftable;            // 00
    T* m_pBase;                 // 08
    unsigned short m_usMaxSize; // 10
    unsigned short m_usSize;    // 12
    unsigned short m_usESize;   // 14
    unsigned short m_usGrowBy;  // 16
};

// The DrawWorld lambda: adds each child with its world bound to the captured culling group.
struct AddChildToCullingGroup
{
    BSCullingGroup* pCullingGroup;

    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        pCullingGroup->Add(apChild, apChild->GetWorldBound(), 0);
        return BSContainer::FER_CONTINUE;
    }
};

// src: PC_PDB_2019 (NiNode, reduced)
class NiNode : public NiAVObject
{
public:
    BSContainer::ForEachResult FUN_142857fe0(const AddChildToCullingGroup& aFunctor) const;

    char cUnknown0c0[0x120 - 0xc0];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // 120
};

// src: PC_PDB_2019 0x142857fe0
// NiNode::ForEachChild<lambda> (BSShader/DrawWorld.cpp), instantiated for the culling-group lambda.
BSContainer::ForEachResult NiNode::FUN_142857fe0(const AddChildToCullingGroup& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    for (unsigned int i = 0; eResult == BSContainer::FER_CONTINUE && i < m_kChildren.GetSize(); ++i)
    {
        NiAVObject* pChild = m_kChildren.GetAt(i);
        if (pChild)
            eResult = aFunctor(pChild);
    }
    return eResult;
}
}   // namespace f4m_142857fe0
