// src/f4staging/f4blk_142b60000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x142b6a220
namespace f4m_142b6a220 {
extern const unsigned char DAT_142c884e8[];
extern unsigned __int64 DAT_1436ea190;

void __cdecl FUN_140151c30(unsigned __int8 flag);
void __fastcall FUN_140151af0(unsigned __int64* obj);

// Dynamic atexit destructor for sReferenceFactory // src: PDB 1.10.155
void __cdecl FUN_142b6a220(void)
{
	DAT_1436ea190 = (unsigned __int64)DAT_142c884e8;
	FUN_140151c30(0x40);
	FUN_140151af0(&DAT_1436ea190);
}
}   // namespace f4m_142b6a220

// @f4 0x142b6a250
namespace f4m_142b6a250 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed
struct Shared_142b6a250 {
    long references;  // 00
};
extern Shared_142b6a250* DAT_1459d7570;
void FUN_1401bdc10(Shared_142b6a250* object);

// Drops the reference held at 0x1459d7570; on the last one destroys the object (FUN_1401bdc10) and frees it on the engine heap.
void FUN_142b6a250()
{
    Shared_142b6a250* object = DAT_1459d7570;
    if (object && _InterlockedDecrement(&object->references) == 0) {
        FUN_1401bdc10(object);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
}
}   // namespace f4m_142b6a250

// @f4 0x142b6a2b0
namespace f4m_142b6a2b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7550;
void FUN_141b41e60(void *object);

void FUN_142b6a2b0() { FUN_141b41e60(&DAT_1459d7550); }
}   // namespace f4m_142b6a2b0

// @f4 0x142b6a2c0
namespace f4m_142b6a2c0 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "uiDefaultReferenceSoundFadeTimeMS:Audio".
extern SettingT<INISettingCollection> DAT_1436ea198;

// Exit-time destructor of the INI setting "uiDefaultReferenceSoundFadeTimeMS:Audio".  src: STRING "uiDefaultReferenceSoundFadeTimeMS:Audio" (the setting's key)
void DestroyINISetting_uiDefaultReferenceSoundFadeTimeMS_Audio()
{
    DAT_1436ea198.~SettingT();
}
}   // namespace f4m_142b6a2c0

// @f4 0x142b6a300
namespace f4m_142b6a300 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "uiParentedMarkerSoundFadeTimeMS:Audio".
extern SettingT<INISettingCollection> DAT_1436ea1b0;

// Exit-time destructor of the INI setting "uiParentedMarkerSoundFadeTimeMS:Audio".  src: STRING "uiParentedMarkerSoundFadeTimeMS:Audio" (the setting's key)
void DestroyINISetting_uiParentedMarkerSoundFadeTimeMS_Audio()
{
    DAT_1436ea1b0.~SettingT();
}
}   // namespace f4m_142b6a300

// @f4 0x142b6a340
namespace f4m_142b6a340 {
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
void DestroyNiPtrArray_142b6a340() {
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
}   // namespace f4m_142b6a340

// @f4 0x142b6a3a0
namespace f4m_142b6a3a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6a3a0()
{
}
}   // namespace f4m_142b6a3a0

// @f4 0x142b6a3b0
namespace f4m_142b6a3b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6a3b0()
{
}
}   // namespace f4m_142b6a3b0

// @f4 0x142b6a3c0
namespace f4m_142b6a3c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6a3c0()
{
}
}   // namespace f4m_142b6a3c0

// @f4 0x142b6a3d0
namespace f4m_142b6a3d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6a3d0()
{
}
}   // namespace f4m_142b6a3d0

// @f4 0x142b6a3e0
namespace f4m_142b6a3e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6a3e0()
{
}
}   // namespace f4m_142b6a3e0

// @f4 0x142b6a3f0
namespace f4m_142b6a3f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6a3f0()
{
}
}   // namespace f4m_142b6a3f0

// @f4 0x142b6a440
namespace f4m_142b6a440 {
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
void FUN_142b6a440()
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
}   // namespace f4m_142b6a440

// @f4 0x142b6a4a0
namespace f4m_142b6a4a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6a4a0()
{
}
}   // namespace f4m_142b6a4a0

// @f4 0x142b6a4b0
namespace f4m_142b6a4b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6a4b0()
{
}
}   // namespace f4m_142b6a4b0

// @f4 0x142b6a4c0
namespace f4m_142b6a4c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6a4c0()
{
}
}   // namespace f4m_142b6a4c0

// @f4 0x142b6a4d0
namespace f4m_142b6a4d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7660;
void FUN_14044afe0(void *object);

void FUN_142b6a4d0() { FUN_14044afe0(&DAT_1459d7660); }
}   // namespace f4m_142b6a4d0

// @f4 0x142b6a4e0
namespace f4m_142b6a4e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7ae0;
void FUN_14044b080(void *object);

void FUN_142b6a4e0() { FUN_14044b080(&DAT_1459d7ae0); }
}   // namespace f4m_142b6a4e0

// @f4 0x142b6a4f0
namespace f4m_142b6a4f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9220;
void FUN_14044b120(void *object);

void FUN_142b6a4f0() { FUN_14044b120(&DAT_1459d9220); }
}   // namespace f4m_142b6a4f0

// @f4 0x142b6a500
namespace f4m_142b6a500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9340;
void FUN_14044b1c0(void *object);

void FUN_142b6a500() { FUN_14044b1c0(&DAT_1459d9340); }
}   // namespace f4m_142b6a500

// @f4 0x142b6a510
namespace f4m_142b6a510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d94c0;
void FUN_14044b260(void *object);

void FUN_142b6a510() { FUN_14044b260(&DAT_1459d94c0); }
}   // namespace f4m_142b6a510

// @f4 0x142b6a520
namespace f4m_142b6a520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9280;
void FUN_14044b300(void *object);

void FUN_142b6a520() { FUN_14044b300(&DAT_1459d9280); }
}   // namespace f4m_142b6a520

// @f4 0x142b6a530
namespace f4m_142b6a530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9400;
void FUN_14044b3a0(void *object);

void FUN_142b6a530() { FUN_14044b3a0(&DAT_1459d9400); }
}   // namespace f4m_142b6a530

// @f4 0x142b6a540
namespace f4m_142b6a540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d91c0;
void FUN_14044b440(void *object);

void FUN_142b6a540() { FUN_14044b440(&DAT_1459d91c0); }
}   // namespace f4m_142b6a540

// @f4 0x142b6a550
namespace f4m_142b6a550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d92e0;
void FUN_14044b4e0(void *object);

void FUN_142b6a550() { FUN_14044b4e0(&DAT_1459d92e0); }
}   // namespace f4m_142b6a550

// @f4 0x142b6a560
namespace f4m_142b6a560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d93a0;
void FUN_14044b580(void *object);

void FUN_142b6a560() { FUN_14044b580(&DAT_1459d93a0); }
}   // namespace f4m_142b6a560

// @f4 0x142b6a570
namespace f4m_142b6a570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9460;
void FUN_14044b620(void *object);

void FUN_142b6a570() { FUN_14044b620(&DAT_1459d9460); }
}   // namespace f4m_142b6a570

// @f4 0x142b6a580
namespace f4m_142b6a580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9520;
void FUN_14044b6c0(void *object);

void FUN_142b6a580() { FUN_14044b6c0(&DAT_1459d9520); }
}   // namespace f4m_142b6a580

// @f4 0x142b6a590
namespace f4m_142b6a590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9580;
void FUN_14044b760(void *object);

void FUN_142b6a590() { FUN_14044b760(&DAT_1459d9580); }
}   // namespace f4m_142b6a590

// @f4 0x142b6a5a0
namespace f4m_142b6a5a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9160;
void FUN_14044b800(void *object);

void FUN_142b6a5a0() { FUN_14044b800(&DAT_1459d9160); }
}   // namespace f4m_142b6a5a0

// @f4 0x142b6a5b0
namespace f4m_142b6a5b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d81a0;
void FUN_14044b8a0(void *object);

void FUN_142b6a5b0() { FUN_14044b8a0(&DAT_1459d81a0); }
}   // namespace f4m_142b6a5b0

// @f4 0x142b6a5c0
namespace f4m_142b6a5c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8200;
void FUN_14044b940(void *object);

void FUN_142b6a5c0() { FUN_14044b940(&DAT_1459d8200); }
}   // namespace f4m_142b6a5c0

// @f4 0x142b6a5d0
namespace f4m_142b6a5d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7720;
void FUN_14044b9e0(void *object);

void FUN_142b6a5d0() { FUN_14044b9e0(&DAT_1459d7720); }
}   // namespace f4m_142b6a5d0

// @f4 0x142b6a5e0
namespace f4m_142b6a5e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d77e0;
void FUN_14044ba80(void *object);

void FUN_142b6a5e0() { FUN_14044ba80(&DAT_1459d77e0); }
}   // namespace f4m_142b6a5e0

// @f4 0x142b6a5f0
namespace f4m_142b6a5f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7840;
void FUN_14044bb20(void *object);

void FUN_142b6a5f0() { FUN_14044bb20(&DAT_1459d7840); }
}   // namespace f4m_142b6a5f0

// @f4 0x142b6a600
namespace f4m_142b6a600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d78a0;
void FUN_14044bbc0(void *object);

void FUN_142b6a600() { FUN_14044bbc0(&DAT_1459d78a0); }
}   // namespace f4m_142b6a600

// @f4 0x142b6a610
namespace f4m_142b6a610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7900;
void FUN_14044bc60(void *object);

void FUN_142b6a610() { FUN_14044bc60(&DAT_1459d7900); }
}   // namespace f4m_142b6a610

// @f4 0x142b6a620
namespace f4m_142b6a620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7960;
void FUN_14044bd00(void *object);

void FUN_142b6a620() { FUN_14044bd00(&DAT_1459d7960); }
}   // namespace f4m_142b6a620

// @f4 0x142b6a630
namespace f4m_142b6a630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d79c0;
void FUN_14044bda0(void *object);

void FUN_142b6a630() { FUN_14044bda0(&DAT_1459d79c0); }
}   // namespace f4m_142b6a630

// @f4 0x142b6a640
namespace f4m_142b6a640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7a20;
void FUN_14044be40(void *object);

void FUN_142b6a640() { FUN_14044be40(&DAT_1459d7a20); }
}   // namespace f4m_142b6a640

// @f4 0x142b6a650
namespace f4m_142b6a650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7de0;
void FUN_14044bee0(void *object);

void FUN_142b6a650() { FUN_14044bee0(&DAT_1459d7de0); }
}   // namespace f4m_142b6a650

// @f4 0x142b6a660
namespace f4m_142b6a660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7e40;
void FUN_14044bf80(void *object);

void FUN_142b6a660() { FUN_14044bf80(&DAT_1459d7e40); }
}   // namespace f4m_142b6a660

// @f4 0x142b6a670
namespace f4m_142b6a670 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7ea0;
void FUN_14044c020(void *object);

void FUN_142b6a670() { FUN_14044c020(&DAT_1459d7ea0); }
}   // namespace f4m_142b6a670

// @f4 0x142b6a680
namespace f4m_142b6a680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7f00;
void FUN_14044c0c0(void *object);

void FUN_142b6a680() { FUN_14044c0c0(&DAT_1459d7f00); }
}   // namespace f4m_142b6a680

// @f4 0x142b6a690
namespace f4m_142b6a690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8fe0;
void FUN_14044c160(void *object);

void FUN_142b6a690() { FUN_14044c160(&DAT_1459d8fe0); }
}   // namespace f4m_142b6a690

// @f4 0x142b6a6a0
namespace f4m_142b6a6a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7a80;
void FUN_14044c200(void *object);

void FUN_142b6a6a0() { FUN_14044c200(&DAT_1459d7a80); }
}   // namespace f4m_142b6a6a0

// @f4 0x142b6a6b0
namespace f4m_142b6a6b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7ba0;
void FUN_14044c2a0(void *object);

void FUN_142b6a6b0() { FUN_14044c2a0(&DAT_1459d7ba0); }
}   // namespace f4m_142b6a6b0

// @f4 0x142b6a6c0
namespace f4m_142b6a6c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7b40;
void FUN_14044c340(void *object);

void FUN_142b6a6c0() { FUN_14044c340(&DAT_1459d7b40); }
}   // namespace f4m_142b6a6c0

// @f4 0x142b6a6d0
namespace f4m_142b6a6d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7c00;
void FUN_14044c3e0(void *object);

void FUN_142b6a6d0() { FUN_14044c3e0(&DAT_1459d7c00); }
}   // namespace f4m_142b6a6d0

// @f4 0x142b6a6e0
namespace f4m_142b6a6e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7c60;
void FUN_14044c480(void *object);

void FUN_142b6a6e0() { FUN_14044c480(&DAT_1459d7c60); }
}   // namespace f4m_142b6a6e0

// @f4 0x142b6a6f0
namespace f4m_142b6a6f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7cc0;
void FUN_14044c520(void *object);

void FUN_142b6a6f0() { FUN_14044c520(&DAT_1459d7cc0); }
}   // namespace f4m_142b6a6f0

// @f4 0x142b6a700
namespace f4m_142b6a700 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7f60;
void FUN_14044c5c0(void *object);

void FUN_142b6a700() { FUN_14044c5c0(&DAT_1459d7f60); }
}   // namespace f4m_142b6a700

// @f4 0x142b6a710
namespace f4m_142b6a710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7d20;
void FUN_14044c660(void *object);

void FUN_142b6a710() { FUN_14044c660(&DAT_1459d7d20); }
}   // namespace f4m_142b6a710

// @f4 0x142b6a720
namespace f4m_142b6a720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7d80;
void FUN_14044c700(void *object);

void FUN_142b6a720() { FUN_14044c700(&DAT_1459d7d80); }
}   // namespace f4m_142b6a720

// @f4 0x142b6a730
namespace f4m_142b6a730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7780;
void FUN_14044c7a0(void *object);

void FUN_142b6a730() { FUN_14044c7a0(&DAT_1459d7780); }
}   // namespace f4m_142b6a730

// @f4 0x142b6a740
namespace f4m_142b6a740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7fc0;
void FUN_14044c840(void *object);

void FUN_142b6a740() { FUN_14044c840(&DAT_1459d7fc0); }
}   // namespace f4m_142b6a740

// @f4 0x142b6a750
namespace f4m_142b6a750 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8020;
void FUN_14044c8e0(void *object);

void FUN_142b6a750() { FUN_14044c8e0(&DAT_1459d8020); }
}   // namespace f4m_142b6a750

// @f4 0x142b6a760
namespace f4m_142b6a760 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8080;
void FUN_14044c980(void *object);

void FUN_142b6a760() { FUN_14044c980(&DAT_1459d8080); }
}   // namespace f4m_142b6a760

// @f4 0x142b6a770
namespace f4m_142b6a770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d80e0;
void FUN_14044ca20(void *object);

void FUN_142b6a770() { FUN_14044ca20(&DAT_1459d80e0); }
}   // namespace f4m_142b6a770

// @f4 0x142b6a780
namespace f4m_142b6a780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d82c0;
void FUN_14044cac0(void *object);

void FUN_142b6a780() { FUN_14044cac0(&DAT_1459d82c0); }
}   // namespace f4m_142b6a780

// @f4 0x142b6a790
namespace f4m_142b6a790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9040;
void FUN_14044cb60(void *object);

void FUN_142b6a790() { FUN_14044cb60(&DAT_1459d9040); }
}   // namespace f4m_142b6a790

// @f4 0x142b6a7a0
namespace f4m_142b6a7a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d83e0;
void FUN_14044cc00(void *object);

void FUN_142b6a7a0() { FUN_14044cc00(&DAT_1459d83e0); }
}   // namespace f4m_142b6a7a0

// @f4 0x142b6a7b0
namespace f4m_142b6a7b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8320;
void FUN_14044cca0(void *object);

void FUN_142b6a7b0() { FUN_14044cca0(&DAT_1459d8320); }
}   // namespace f4m_142b6a7b0

// @f4 0x142b6a7c0
namespace f4m_142b6a7c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8380;
void FUN_14044cd40(void *object);

void FUN_142b6a7c0() { FUN_14044cd40(&DAT_1459d8380); }
}   // namespace f4m_142b6a7c0

// @f4 0x142b6a7d0
namespace f4m_142b6a7d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8440;
void FUN_14044cde0(void *object);

void FUN_142b6a7d0() { FUN_14044cde0(&DAT_1459d8440); }
}   // namespace f4m_142b6a7d0

// @f4 0x142b6a7e0
namespace f4m_142b6a7e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d84a0;
void FUN_14044ce80(void *object);

void FUN_142b6a7e0() { FUN_14044ce80(&DAT_1459d84a0); }
}   // namespace f4m_142b6a7e0

// @f4 0x142b6a7f0
namespace f4m_142b6a7f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8500;
void FUN_14044cf20(void *object);

void FUN_142b6a7f0() { FUN_14044cf20(&DAT_1459d8500); }
}   // namespace f4m_142b6a7f0

// @f4 0x142b6a800
namespace f4m_142b6a800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8c80;
void FUN_14044cfc0(void *object);

void FUN_142b6a800() { FUN_14044cfc0(&DAT_1459d8c80); }
}   // namespace f4m_142b6a800

// @f4 0x142b6a810
namespace f4m_142b6a810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9100;
void FUN_14044d060(void *object);

void FUN_142b6a810() { FUN_14044d060(&DAT_1459d9100); }
}   // namespace f4m_142b6a810

// @f4 0x142b6a820
namespace f4m_142b6a820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8560;
void FUN_14044d100(void *object);

void FUN_142b6a820() { FUN_14044d100(&DAT_1459d8560); }
}   // namespace f4m_142b6a820

// @f4 0x142b6a830
namespace f4m_142b6a830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d85c0;
void FUN_14044d1a0(void *object);

void FUN_142b6a830() { FUN_14044d1a0(&DAT_1459d85c0); }
}   // namespace f4m_142b6a830

// @f4 0x142b6a840
namespace f4m_142b6a840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8620;
void FUN_14044d240(void *object);

void FUN_142b6a840() { FUN_14044d240(&DAT_1459d8620); }
}   // namespace f4m_142b6a840

// @f4 0x142b6a850
namespace f4m_142b6a850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d90a0;
void FUN_14044d2e0(void *object);

void FUN_142b6a850() { FUN_14044d2e0(&DAT_1459d90a0); }
}   // namespace f4m_142b6a850

// @f4 0x142b6a860
namespace f4m_142b6a860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8680;
void FUN_14044d380(void *object);

void FUN_142b6a860() { FUN_14044d380(&DAT_1459d8680); }
}   // namespace f4m_142b6a860

// @f4 0x142b6a870
namespace f4m_142b6a870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d86e0;
void FUN_14044d420(void *object);

void FUN_142b6a870() { FUN_14044d420(&DAT_1459d86e0); }
}   // namespace f4m_142b6a870

// @f4 0x142b6a880
namespace f4m_142b6a880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8740;
void FUN_14044d4c0(void *object);

void FUN_142b6a880() { FUN_14044d4c0(&DAT_1459d8740); }
}   // namespace f4m_142b6a880

// @f4 0x142b6a890
namespace f4m_142b6a890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d87a0;
void FUN_14044d560(void *object);

void FUN_142b6a890() { FUN_14044d560(&DAT_1459d87a0); }
}   // namespace f4m_142b6a890

// @f4 0x142b6a8a0
namespace f4m_142b6a8a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8800;
void FUN_14044d600(void *object);

void FUN_142b6a8a0() { FUN_14044d600(&DAT_1459d8800); }
}   // namespace f4m_142b6a8a0

// @f4 0x142b6a8b0
namespace f4m_142b6a8b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8860;
void FUN_14044d6a0(void *object);

void FUN_142b6a8b0() { FUN_14044d6a0(&DAT_1459d8860); }
}   // namespace f4m_142b6a8b0

// @f4 0x142b6a8c0
namespace f4m_142b6a8c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d88c0;
void FUN_14044d740(void *object);

void FUN_142b6a8c0() { FUN_14044d740(&DAT_1459d88c0); }
}   // namespace f4m_142b6a8c0

// @f4 0x142b6a8d0
namespace f4m_142b6a8d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8980;
void FUN_14044d7e0(void *object);

void FUN_142b6a8d0() { FUN_14044d7e0(&DAT_1459d8980); }
}   // namespace f4m_142b6a8d0

// @f4 0x142b6a8e0
namespace f4m_142b6a8e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8920;
void FUN_14044d880(void *object);

void FUN_142b6a8e0() { FUN_14044d880(&DAT_1459d8920); }
}   // namespace f4m_142b6a8e0

// @f4 0x142b6a8f0
namespace f4m_142b6a8f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d89e0;
void FUN_14044d920(void *object);

void FUN_142b6a8f0() { FUN_14044d920(&DAT_1459d89e0); }
}   // namespace f4m_142b6a8f0

// @f4 0x142b6a900
namespace f4m_142b6a900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8a40;
void FUN_14044d9c0(void *object);

void FUN_142b6a900() { FUN_14044d9c0(&DAT_1459d8a40); }
}   // namespace f4m_142b6a900

// @f4 0x142b6a910
namespace f4m_142b6a910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8aa0;
void FUN_14044da60(void *object);

void FUN_142b6a910() { FUN_14044da60(&DAT_1459d8aa0); }
}   // namespace f4m_142b6a910

// @f4 0x142b6a920
namespace f4m_142b6a920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8b00;
void FUN_14044db00(void *object);

void FUN_142b6a920() { FUN_14044db00(&DAT_1459d8b00); }
}   // namespace f4m_142b6a920

// @f4 0x142b6a930
namespace f4m_142b6a930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8b60;
void FUN_14044dba0(void *object);

void FUN_142b6a930() { FUN_14044dba0(&DAT_1459d8b60); }
}   // namespace f4m_142b6a930

// @f4 0x142b6a940
namespace f4m_142b6a940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8f80;
void FUN_14044dc40(void *object);

void FUN_142b6a940() { FUN_14044dc40(&DAT_1459d8f80); }
}   // namespace f4m_142b6a940

// @f4 0x142b6a950
namespace f4m_142b6a950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8bc0;
void FUN_14044dce0(void *object);

void FUN_142b6a950() { FUN_14044dce0(&DAT_1459d8bc0); }
}   // namespace f4m_142b6a950

// @f4 0x142b6a960
namespace f4m_142b6a960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8c20;
void FUN_14044dd80(void *object);

void FUN_142b6a960() { FUN_14044dd80(&DAT_1459d8c20); }
}   // namespace f4m_142b6a960

// @f4 0x142b6a970
namespace f4m_142b6a970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8ce0;
void FUN_14044de20(void *object);

void FUN_142b6a970() { FUN_14044de20(&DAT_1459d8ce0); }
}   // namespace f4m_142b6a970

// @f4 0x142b6a980
namespace f4m_142b6a980 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8da0;
void FUN_14044dec0(void *object);

void FUN_142b6a980() { FUN_14044dec0(&DAT_1459d8da0); }
}   // namespace f4m_142b6a980

// @f4 0x142b6a990
namespace f4m_142b6a990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8d40;
void FUN_14044df60(void *object);

void FUN_142b6a990() { FUN_14044df60(&DAT_1459d8d40); }
}   // namespace f4m_142b6a990

// @f4 0x142b6a9a0
namespace f4m_142b6a9a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8e00;
void FUN_14044e000(void *object);

void FUN_142b6a9a0() { FUN_14044e000(&DAT_1459d8e00); }
}   // namespace f4m_142b6a9a0

// @f4 0x142b6a9b0
namespace f4m_142b6a9b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8e60;
void FUN_14044e0a0(void *object);

void FUN_142b6a9b0() { FUN_14044e0a0(&DAT_1459d8e60); }
}   // namespace f4m_142b6a9b0

// @f4 0x142b6a9c0
namespace f4m_142b6a9c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8ec0;
void FUN_14044e140(void *object);

void FUN_142b6a9c0() { FUN_14044e140(&DAT_1459d8ec0); }
}   // namespace f4m_142b6a9c0

// @f4 0x142b6a9d0
namespace f4m_142b6a9d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8f20;
void FUN_14044e1e0(void *object);

void FUN_142b6a9d0() { FUN_14044e1e0(&DAT_1459d8f20); }
}   // namespace f4m_142b6a9d0

// @f4 0x142b6a9e0
namespace f4m_142b6a9e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d76c0;
void FUN_14044e280(void *object);

void FUN_142b6a9e0() { FUN_14044e280(&DAT_1459d76c0); }
}   // namespace f4m_142b6a9e0

// @f4 0x142b6a9f0
namespace f4m_142b6a9f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8260;
void FUN_14044e320(void *object);

void FUN_142b6a9f0() { FUN_14044e320(&DAT_1459d8260); }
}   // namespace f4m_142b6a9f0

// @f4 0x142b6aa00
namespace f4m_142b6aa00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8140;
void FUN_14044e3c0(void *object);

void FUN_142b6aa00() { FUN_14044e3c0(&DAT_1459d8140); }
}   // namespace f4m_142b6aa00

// @f4 0x142b6aa10
namespace f4m_142b6aa10 {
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
void DestroyNiPtrArray_142b6aa10() {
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
}   // namespace f4m_142b6aa10

// @f4 0x142b6aa70
namespace f4m_142b6aa70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6aa70()
{
}
}   // namespace f4m_142b6aa70

// @f4 0x142b6aa80
namespace f4m_142b6aa80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6aa80()
{
}
}   // namespace f4m_142b6aa80

// @f4 0x142b6aa90
namespace f4m_142b6aa90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6aa90()
{
}
}   // namespace f4m_142b6aa90

// @f4 0x142b6aaa0
namespace f4m_142b6aaa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6aaa0()
{
}
}   // namespace f4m_142b6aaa0

// @f4 0x142b6aab0
namespace f4m_142b6aab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6aab0()
{
}
}   // namespace f4m_142b6aab0

// @f4 0x142b6aac0
namespace f4m_142b6aac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6aac0()
{
}
}   // namespace f4m_142b6aac0

// @f4 0x142b6aad0
namespace f4m_142b6aad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9608;
void FUN_141b41e60(void *object);

void FUN_142b6aad0() { FUN_141b41e60(&DAT_1459d9608); }
}   // namespace f4m_142b6aad0

// @f4 0x142b6ab60
namespace f4m_142b6ab60 {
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
void DestroyNiPtrArray_142b6ab60() {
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
}   // namespace f4m_142b6ab60

// @f4 0x142b6abc0
namespace f4m_142b6abc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6abc0()
{
}
}   // namespace f4m_142b6abc0

// @f4 0x142b6abd0
namespace f4m_142b6abd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6abd0()
{
}
}   // namespace f4m_142b6abd0

// @f4 0x142b6abe0
namespace f4m_142b6abe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6abe0()
{
}
}   // namespace f4m_142b6abe0

// @f4 0x142b6abf0
namespace f4m_142b6abf0 {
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
void DestroyNiPtrArray_142b6abf0() {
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
}   // namespace f4m_142b6abf0

// @f4 0x142b6ac50
namespace f4m_142b6ac50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6ac50()
{
}
}   // namespace f4m_142b6ac50

// @f4 0x142b6ac60
namespace f4m_142b6ac60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6ac60()
{
}
}   // namespace f4m_142b6ac60

// @f4 0x142b6ac70
namespace f4m_142b6ac70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b6ac70()
{
}
}   // namespace f4m_142b6ac70

// @f4 0x142b6ac80
namespace f4m_142b6ac80 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "iWaterNoiseResolution:Water".
extern SettingT<INISettingCollection> DAT_1436eaf70;

// Exit-time destructor of the INI setting "iWaterNoiseResolution:Water".  src: STRING "iWaterNoiseResolution:Water" (the setting's key)
void DestroyINISetting_iWaterNoiseResolution_Water()
{
    DAT_1436eaf70.~SettingT();
}
}   // namespace f4m_142b6ac80

// @f4 0x142b6ad10
namespace f4m_142b6ad10 {
class Object_142b6ad10
{
public:
    virtual void unk00();
    virtual void unk08();

    long refCount;             
};

struct FixedStringHandle_142b6ad10
{
    uint64_t unk00;            
};

void FUN_141b41e60(FixedStringHandle_142b6ad10* str);

extern Object_142b6ad10* DAT_1459d9760;
extern FixedStringHandle_142b6ad10 DAT_1459d9730;

void FUN_142b6ad10()
{
    int total = 3;
    int index = total;
    Object_142b6ad10** handle = &DAT_1459d9760;
    do
    {
        --handle;
        Object_142b6ad10* object = *handle;
        if (object != 0)
        {
            long count0 = _InterlockedDecrement(&object->refCount);
            if (count0 == 0)
                object->unk08();
        }
        --index;
    } while (index >= 0);

    FixedStringHandle_142b6ad10* string = &DAT_1459d9730;
    do
    {
        --string;
        FUN_141b41e60(string);
        --total;
    } while (total >= 0);
}
}   // namespace f4m_142b6ad10

// @f4 0x142b6ad80
namespace f4m_142b6ad80 {
extern const unsigned char DAT_142c8a688[];
extern unsigned __int64 DAT_1436eb070;

__int64 FUN_140151af0(__int64);  // IFormFactory::~IFormFactory
void FUN_140151c30(char);  // IFormFactory::UnregisterFormFactory

// Dynamic atexit destructor for the file-static TESWeather form factory
// (sWeatherFactory) // src: PDB 1.10.155: restores the base IFormFactory
// vtable, unregisters the factory by its id (57), and destroys it.
void FUN_142b6ad80()
{
	DAT_1436eb070 = (unsigned __int64)DAT_142c8a688;
	FUN_140151c30('\x39');
	FUN_140151af0((__int64)&DAT_1436eb070);
}
}   // namespace f4m_142b6ad80

// @f4 0x142b6adb0
namespace f4m_142b6adb0 {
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
void DestroyNiPtrArray_142b6adb0() {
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
}   // namespace f4m_142b6adb0

// @f4 0x142b6ae80
namespace f4m_142b6ae80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d97a0;
void FUN_1402d1cf0(void *object);

void FUN_142b6ae80() { FUN_1402d1cf0(&DAT_1459d97a0); }
}   // namespace f4m_142b6ae80

// @f4 0x142b6ae90
namespace f4m_142b6ae90 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "bCheckCellOffsetsOnInit:General".
extern SettingT<INISettingCollection> DAT_1436eb298;

// Exit-time destructor of the INI setting "bCheckCellOffsetsOnInit:General".  src: STRING "bCheckCellOffsetsOnInit:General" (the setting's key)
void DestroyINISetting_bCheckCellOffsetsOnInit_General()
{
    DAT_1436eb298.~SettingT();
}
}   // namespace f4m_142b6ae90

// @f4 0x142b6aed0
namespace f4m_142b6aed0 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "bDisableLargeRefs:General".
extern SettingT<INISettingCollection> DAT_1436eb250;

// Exit-time destructor of the INI setting "bDisableLargeRefs:General".  src: STRING "bDisableLargeRefs:General" (the setting's key)
void DestroyINISetting_bDisableLargeRefs_General()
{
    DAT_1436eb250.~SettingT();
}
}   // namespace f4m_142b6aed0

// @f4 0x142b6af10
namespace f4m_142b6af10 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "bExternalLODDataFiles:General".
extern SettingT<INISettingCollection> DAT_1436eb268;

// Exit-time destructor of the INI setting "bExternalLODDataFiles:General".  src: STRING "bExternalLODDataFiles:General" (the setting's key)
void DestroyINISetting_bExternalLODDataFiles_General()
{
    DAT_1436eb268.~SettingT();
}
}   // namespace f4m_142b6af10

// @f4 0x142b6afd0
namespace f4m_142b6afd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9820;
void FUN_141b427e0(void *object);

void FUN_142b6afd0() { FUN_141b427e0(&DAT_1459d9820); }
}   // namespace f4m_142b6afd0

// @f4 0x142b6afe0
namespace f4m_142b6afe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d97f0;
void FUN_141b41e60(void *object);

void FUN_142b6afe0() { FUN_141b41e60(&DAT_1459d97f0); }
}   // namespace f4m_142b6afe0

// @f4 0x142b6aff0
namespace f4m_142b6aff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d97e8;
void FUN_141b41e60(void *object);

void FUN_142b6aff0() { FUN_141b41e60(&DAT_1459d97e8); }
}   // namespace f4m_142b6aff0
