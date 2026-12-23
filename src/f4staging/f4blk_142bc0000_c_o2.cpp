// src/f4staging/f4blk_142bc0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSTArray.h"

// @f4 0x142bcc070
namespace f4m_142bcc070 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c5fba8;
extern void* DAT_14377d758;

void FUN_142bcc070()
{
    DAT_14377d758 = &DAT_142c5fba8;
}
}   // namespace f4m_142bcc070

// @f4 0x142bcc380
namespace f4m_142bcc380 {
struct HandleObject
{
    virtual void Destroy(uint32_t flags);
    virtual void ReleaseHandle();
    long referenceState;
};

struct HandleEntry
{
    HandleObject* object;
    uint64_t handleState;
};

static const int32_t handleCount = 0x200000;
extern HandleEntry DAT_1438cd038[handleCount];

void FUN_142bcc380()
{
    int32_t remaining = handleCount - 1;
    HandleEntry* cursor = DAT_1438cd038 + handleCount;
    do
    {
        HandleObject* object = (--cursor)->object;
        if (object && ((_InterlockedExchangeAdd(&object->referenceState, -1) - 1) & 0x3ff) == 0)
            object->ReleaseHandle();
    }
    while (--remaining >= 0);
}
}   // namespace f4m_142bcc380

// @f4 0x142bcc430
namespace f4m_142bcc430 {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> DAT_145a67250;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void FUN_142bcc430()
{
    DAT_145a67250.~NiPointer<ReferenceObject>();
}
}   // namespace f4m_142bcc430

// @f4 0x142bcc460
namespace f4m_142bcc460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67260;
void FUN_141b41e60(void *object);

void FUN_142bcc460() { FUN_141b41e60(&DAT_145a67260); }
}   // namespace f4m_142bcc460

// @f4 0x142bcc470
namespace f4m_142bcc470 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67268;
void FUN_141b41e60(void *object);

void FUN_142bcc470() { FUN_141b41e60(&DAT_145a67268); }
}   // namespace f4m_142bcc470

// @f4 0x142bcc480
namespace f4m_142bcc480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67258;
void FUN_141b41e60(void *object);

void FUN_142bcc480() { FUN_141b41e60(&DAT_145a67258); }
}   // namespace f4m_142bcc480

// @f4 0x142bcc490
namespace f4m_142bcc490 {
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
void FUN_142bcc490()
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
}   // namespace f4m_142bcc490

// @f4 0x142bcc4f0
namespace f4m_142bcc4f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcc4f0()
{
}
}   // namespace f4m_142bcc4f0

// @f4 0x142bcc500
namespace f4m_142bcc500 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcc500()
{
}
}   // namespace f4m_142bcc500

// @f4 0x142bcc510
namespace f4m_142bcc510 {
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

// The INI setting "fExplosiveIndicatorScreenRadius:Interface".
extern SettingT<INISettingCollection> DAT_14377dd00;

// Exit-time destructor of the INI setting "fExplosiveIndicatorScreenRadius:Interface".  src: STRING "fExplosiveIndicatorScreenRadius:Interface" (the setting's key)
void DestroyINISetting_fExplosiveIndicatorScreenRadius_Interface()
{
    DAT_14377dd00.~SettingT();
}
}   // namespace f4m_142bcc510

// @f4 0x142bcc550
namespace f4m_142bcc550 {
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

// The INI setting "iMaxDirectionalHitIndicators:Interface".
extern SettingT<INISettingCollection> DAT_14377dd18;

// Exit-time destructor of the INI setting "iMaxDirectionalHitIndicators:Interface".  src: STRING "iMaxDirectionalHitIndicators:Interface" (the setting's key)
void DestroyINISetting_iMaxDirectionalHitIndicators_Interface()
{
    DAT_14377dd18.~SettingT();
}
}   // namespace f4m_142bcc550

// @f4 0x142bcc590
namespace f4m_142bcc590 {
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

// The INI setting "iMaxExplosiveIndicators:Interface".
extern SettingT<INISettingCollection> DAT_14377dcd0;

// Exit-time destructor of the INI setting "iMaxExplosiveIndicators:Interface".  src: STRING "iMaxExplosiveIndicators:Interface" (the setting's key)
void DestroyINISetting_iMaxExplosiveIndicators_Interface()
{
    DAT_14377dcd0.~SettingT();
}
}   // namespace f4m_142bcc590

// @f4 0x142bcc610
namespace f4m_142bcc610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a672a8;
void FUN_141b41e60(void *object);

void FUN_142bcc610() { FUN_141b41e60(&DAT_145a672a8); }
}   // namespace f4m_142bcc610

// @f4 0x142bcc620
namespace f4m_142bcc620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67308;
void FUN_141b41e60(void *object);

void FUN_142bcc620() { FUN_141b41e60(&DAT_145a67308); }
}   // namespace f4m_142bcc620

// @f4 0x142bcc630
namespace f4m_142bcc630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67310;
void FUN_141b41e60(void *object);

void FUN_142bcc630() { FUN_141b41e60(&DAT_145a67310); }
}   // namespace f4m_142bcc630

// @f4 0x142bcc640
namespace f4m_142bcc640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67320;
void FUN_141b41e60(void *object);

void FUN_142bcc640() { FUN_141b41e60(&DAT_145a67320); }
}   // namespace f4m_142bcc640

// @f4 0x142bcc650
namespace f4m_142bcc650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67318;
void FUN_141b41e60(void *object);

void FUN_142bcc650() { FUN_141b41e60(&DAT_145a67318); }
}   // namespace f4m_142bcc650

// @f4 0x142bcc660
namespace f4m_142bcc660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67328;
void FUN_141b41e60(void *object);

void FUN_142bcc660() { FUN_141b41e60(&DAT_145a67328); }
}   // namespace f4m_142bcc660

// @f4 0x142bcc670
namespace f4m_142bcc670 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a672e0;
void FUN_141b41e60(void *object);

void FUN_142bcc670() { FUN_141b41e60(&DAT_145a672e0); }
}   // namespace f4m_142bcc670

// @f4 0x142bcc680
namespace f4m_142bcc680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a672c8;
void FUN_141b41e60(void *object);

void FUN_142bcc680() { FUN_141b41e60(&DAT_145a672c8); }
}   // namespace f4m_142bcc680

// @f4 0x142bcc690
namespace f4m_142bcc690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a672d0;
void FUN_141b41e60(void *object);

void FUN_142bcc690() { FUN_141b41e60(&DAT_145a672d0); }
}   // namespace f4m_142bcc690

// @f4 0x142bcc6a0
namespace f4m_142bcc6a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67300;
void FUN_141b41e60(void *object);

void FUN_142bcc6a0() { FUN_141b41e60(&DAT_145a67300); }
}   // namespace f4m_142bcc6a0

// @f4 0x142bcc6b0
namespace f4m_142bcc6b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a672e8;
void FUN_141b41e60(void *object);

void FUN_142bcc6b0() { FUN_141b41e60(&DAT_145a672e8); }
}   // namespace f4m_142bcc6b0

// @f4 0x142bcc6c0
namespace f4m_142bcc6c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a672f0;
void FUN_141b41e60(void *object);

void FUN_142bcc6c0() { FUN_141b41e60(&DAT_145a672f0); }
}   // namespace f4m_142bcc6c0

// @f4 0x142bcc6d0
namespace f4m_142bcc6d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a672f8;
void FUN_141b41e60(void *object);

void FUN_142bcc6d0() { FUN_141b41e60(&DAT_145a672f8); }
}   // namespace f4m_142bcc6d0

// @f4 0x142bcc6e0
namespace f4m_142bcc6e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a672d8;
void FUN_141b41e60(void *object);

void FUN_142bcc6e0() { FUN_141b41e60(&DAT_145a672d8); }
}   // namespace f4m_142bcc6e0

// @f4 0x142bcc6f0
namespace f4m_142bcc6f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a672c0;
void FUN_141b41e60(void *object);

void FUN_142bcc6f0() { FUN_141b41e60(&DAT_145a672c0); }
}   // namespace f4m_142bcc6f0

// @f4 0x142bcc700
namespace f4m_142bcc700 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a672a0;
void FUN_141b41e60(void *object);

void FUN_142bcc700() { FUN_141b41e60(&DAT_145a672a0); }
}   // namespace f4m_142bcc700

// @f4 0x142bcc710
namespace f4m_142bcc710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a672b0;
void FUN_141b41e60(void *object);

void FUN_142bcc710() { FUN_141b41e60(&DAT_145a672b0); }
}   // namespace f4m_142bcc710

// @f4 0x142bcc720
namespace f4m_142bcc720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a672b8;
void FUN_141b41e60(void *object);

void FUN_142bcc720() { FUN_141b41e60(&DAT_145a672b8); }
}   // namespace f4m_142bcc720

// @f4 0x142bcc730
namespace f4m_142bcc730 {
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
void FUN_142bcc730()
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
}   // namespace f4m_142bcc730

// @f4 0x142bcc7e0
namespace f4m_142bcc7e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67390;
void FUN_141b41e60(void *object);

void FUN_142bcc7e0() { FUN_141b41e60(&DAT_145a67390); }
}   // namespace f4m_142bcc7e0

// @f4 0x142bcc7f0
namespace f4m_142bcc7f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a673a0;
void FUN_141b41e60(void *object);

void FUN_142bcc7f0() { FUN_141b41e60(&DAT_145a673a0); }
}   // namespace f4m_142bcc7f0

// @f4 0x142bcc800
namespace f4m_142bcc800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a673b0;
void FUN_141b41e60(void *object);

void FUN_142bcc800() { FUN_141b41e60(&DAT_145a673b0); }
}   // namespace f4m_142bcc800

// @f4 0x142bcc850
namespace f4m_142bcc850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a673d0;
void FUN_141b41e60(void *object);

void FUN_142bcc850() { FUN_141b41e60(&DAT_145a673d0); }
}   // namespace f4m_142bcc850

// @f4 0x142bcc920
namespace f4m_142bcc920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a673e0;
void FUN_141b41e60(void *object);

void FUN_142bcc920() { FUN_141b41e60(&DAT_145a673e0); }
}   // namespace f4m_142bcc920

// @f4 0x142bcc930
namespace f4m_142bcc930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a673d8;
void FUN_141b41e60(void *object);

void FUN_142bcc930() { FUN_141b41e60(&DAT_145a673d8); }
}   // namespace f4m_142bcc930

// @f4 0x142bcc940
namespace f4m_142bcc940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a673e8;
void FUN_141b41e60(void *object);

void FUN_142bcc940() { FUN_141b41e60(&DAT_145a673e8); }
}   // namespace f4m_142bcc940

// @f4 0x142bcc950
namespace f4m_142bcc950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a673c0;
void FUN_141b41e60(void *object);

void FUN_142bcc950() { FUN_141b41e60(&DAT_145a673c0); }
}   // namespace f4m_142bcc950

// @f4 0x142bcc960
namespace f4m_142bcc960 {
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
void DestroyNiPtrArray_142bcc960() {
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
}   // namespace f4m_142bcc960

// @f4 0x142bcc9c0
namespace f4m_142bcc9c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcc9c0()
{
}
}   // namespace f4m_142bcc9c0

// @f4 0x142bcc9d0
namespace f4m_142bcc9d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcc9d0()
{
}
}   // namespace f4m_142bcc9d0

// @f4 0x142bcc9e0
namespace f4m_142bcc9e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcc9e0()
{
}
}   // namespace f4m_142bcc9e0

// @f4 0x142bcc9f0
namespace f4m_142bcc9f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcc9f0()
{
}
}   // namespace f4m_142bcc9f0

// @f4 0x142bcca00
namespace f4m_142bcca00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcca00()
{
}
}   // namespace f4m_142bcca00

// @f4 0x142bcca10
namespace f4m_142bcca10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcca10()
{
}
}   // namespace f4m_142bcca10

// @f4 0x142bcca20
namespace f4m_142bcca20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a674e8;
void FUN_141b41e60(void *object);

void FUN_142bcca20() { FUN_141b41e60(&DAT_145a674e8); }
}   // namespace f4m_142bcca20

// @f4 0x142bcca30
namespace f4m_142bcca30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a674e0;
void FUN_141b41e60(void *object);

void FUN_142bcca30() { FUN_141b41e60(&DAT_145a674e0); }
}   // namespace f4m_142bcca30

// @f4 0x142bcca40
namespace f4m_142bcca40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67520;
void FUN_141b41e60(void *object);

void FUN_142bcca40() { FUN_141b41e60(&DAT_145a67520); }
}   // namespace f4m_142bcca40

// @f4 0x142bcca50
namespace f4m_142bcca50 {
struct ArrayObject_142bcca50
{
    BSTArrayHeapAllocator allocator;    
    BSTArrayBase base;                  
    uint32_t unk14;                     
};

extern ArrayObject_142bcca50 DAT_145a674e0;

void FUN_140b44ca0(ArrayObject_142bcca50* object, uint32_t flags, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

void FUN_142bcca50()
{
    ArrayObject_142bcca50* object = &DAT_145a674e0;
    int i = 1;
    do
    {
        --object;
        if (object->allocator.data != 0)
        {
            FUN_140b44ca0(object, 0, object->base.size);
            object->allocator.Deallocate();
            object->base.size = 0;
        }
        FUN_141b10fc0(&object->base);
        FUN_141b11250(&object->allocator);
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142bcca50

// @f4 0x142bccac0
namespace f4m_142bccac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67560;
void FUN_141b41e60(void *object);

void FUN_142bccac0() { FUN_141b41e60(&DAT_145a67560); }
}   // namespace f4m_142bccac0

// @f4 0x142bccad0
namespace f4m_142bccad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67570;
void FUN_141b41e60(void *object);

void FUN_142bccad0() { FUN_141b41e60(&DAT_145a67570); }
}   // namespace f4m_142bccad0

// @f4 0x142bccae0
namespace f4m_142bccae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67580;
void FUN_141b41e60(void *object);

void FUN_142bccae0() { FUN_141b41e60(&DAT_145a67580); }
}   // namespace f4m_142bccae0

// @f4 0x142bccaf0
namespace f4m_142bccaf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67590;
void FUN_141b41e60(void *object);

void FUN_142bccaf0() { FUN_141b41e60(&DAT_145a67590); }
}   // namespace f4m_142bccaf0

// @f4 0x142bccb00
namespace f4m_142bccb00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67530;
void FUN_141b41e60(void *object);

void FUN_142bccb00() { FUN_141b41e60(&DAT_145a67530); }
}   // namespace f4m_142bccb00

// @f4 0x142bccb10
namespace f4m_142bccb10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67540;
void FUN_141b41e60(void *object);

void FUN_142bccb10() { FUN_141b41e60(&DAT_145a67540); }
}   // namespace f4m_142bccb10

// @f4 0x142bccb20
namespace f4m_142bccb20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67550;
void FUN_141b41e60(void *object);

void FUN_142bccb20() { FUN_141b41e60(&DAT_145a67550); }
}   // namespace f4m_142bccb20

// @f4 0x142bccfb0
namespace f4m_142bccfb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a674a0;
void FUN_141b41e60(void *object);

void FUN_142bccfb0() { FUN_141b41e60(&DAT_145a674a0); }
}   // namespace f4m_142bccfb0

// @f4 0x142bccfc0
namespace f4m_142bccfc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67480;
void FUN_141b41e60(void *object);

void FUN_142bccfc0() { FUN_141b41e60(&DAT_145a67480); }
}   // namespace f4m_142bccfc0
