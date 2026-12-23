// src/f4staging/f4blk_142bd0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include <intrin.h>

// @f4 0x142bd1030
namespace f4m_142bd1030 {
extern unsigned char DAT_142d26d30[];
extern void* DAT_145a68d90;

void FUN_140434490(void* object);
void FUN_140434360(void* object);

void FUN_142bd1030()
{
    DAT_145a68d90 = DAT_142d26d30;
    FUN_140434490(&DAT_145a68d90);
    FUN_140434360(&DAT_145a68d90);
}
}   // namespace f4m_142bd1030

// @f4 0x142bd1060
namespace f4m_142bd1060 {
struct BSTArray_DAT_145a68ec8 : BSTArrayHeapAllocator, BSTArrayBase {};

extern BSTArray_DAT_145a68ec8 DAT_145a68ec8;
void FUN_140035cb0(void* array, uint32_t index, uint32_t count);
void FUN_141b10fc0(void* base);
void FUN_141b11250(void* allocator);

// Exit-time destructor of a global BSTArray.
void FUN_142bd1060()
{
    if (DAT_145a68ec8.data) {
        FUN_140035cb0(&DAT_145a68ec8, 0, DAT_145a68ec8.size);
        DAT_145a68ec8.Deallocate();
        DAT_145a68ec8.size = 0;
    }
    FUN_141b10fc0(static_cast<BSTArrayBase*>(&DAT_145a68ec8));
    FUN_141b11250(static_cast<BSTArrayHeapAllocator*>(&DAT_145a68ec8));
}
}   // namespace f4m_142bd1060

// @f4 0x142bd10c0
namespace f4m_142bd10c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68e18;
void FUN_140307080(void *object);

void FUN_142bd10c0() { FUN_140307080(&DAT_145a68e18); }
}   // namespace f4m_142bd10c0

// @f4 0x142bd10d0
namespace f4m_142bd10d0 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_145a68e48;

void FUN_142107210(void* instance);

void FUN_142bd10d0()
{
    if (DAT_145a68e48) {
        FUN_142107210(DAT_145a68e48);
    }
}
}   // namespace f4m_142bd10d0

// @f4 0x142bd10f0
namespace f4m_142bd10f0 {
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
extern NiPointer<ReferenceObject> DAT_145a68e40;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void FUN_142bd10f0()
{
    DAT_145a68e40.~NiPointer<ReferenceObject>();
}
}   // namespace f4m_142bd10f0

// @f4 0x142bd1120
namespace f4m_142bd1120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68e50;
void FUN_141b41e60(void *object);

void FUN_142bd1120() { FUN_141b41e60(&DAT_145a68e50); }
}   // namespace f4m_142bd1120

// @f4 0x142bd1130
namespace f4m_142bd1130 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a68ee0;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142bd1130()
{
    void* rbx = DAT_145a68ee0;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
        DAT_145a68ee0 = 0;
    }
}
}   // namespace f4m_142bd1130

// @f4 0x142bd1190
namespace f4m_142bd1190 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68e58;
void FUN_141b41e60(void *object);

void FUN_142bd1190() { FUN_141b41e60(&DAT_145a68e58); }
}   // namespace f4m_142bd1190

// @f4 0x142bd11a0
namespace f4m_142bd11a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68f78;
void FUN_141b41e60(void *object);

void FUN_142bd11a0() { FUN_141b41e60(&DAT_145a68f78); }
}   // namespace f4m_142bd11a0

// @f4 0x142bd11b0
namespace f4m_142bd11b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68f68;
void FUN_141b41e60(void *object);

void FUN_142bd11b0() { FUN_141b41e60(&DAT_145a68f68); }
}   // namespace f4m_142bd11b0

// @f4 0x142bd11c0
namespace f4m_142bd11c0 {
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
void DestroyNiPtrArray_142bd11c0() {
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
}   // namespace f4m_142bd11c0

// @f4 0x142bd1220
namespace f4m_142bd1220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd1220()
{
}
}   // namespace f4m_142bd1220

// @f4 0x142bd1230
namespace f4m_142bd1230 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd1230()
{
}
}   // namespace f4m_142bd1230

// @f4 0x142bd1240
namespace f4m_142bd1240 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd1240()
{
}
}   // namespace f4m_142bd1240

// @f4 0x142bd1250
namespace f4m_142bd1250 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd1250()
{
}
}   // namespace f4m_142bd1250

// @f4 0x142bd1260
namespace f4m_142bd1260 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd1260()
{
}
}   // namespace f4m_142bd1260

// @f4 0x142bd1270
namespace f4m_142bd1270 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd1270()
{
}
}   // namespace f4m_142bd1270

// @f4 0x142bd1280
namespace f4m_142bd1280 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd1280()
{
}
}   // namespace f4m_142bd1280

// @f4 0x142bd1290
namespace f4m_142bd1290 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd1290()
{
}
}   // namespace f4m_142bd1290

// @f4 0x142bd12a0
namespace f4m_142bd12a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68fe0;
void FUN_141b41e60(void *object);

void FUN_142bd12a0() { FUN_141b41e60(&DAT_145a68fe0); }
}   // namespace f4m_142bd12a0

// @f4 0x142bd12b0
namespace f4m_142bd12b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143782c68;
void FUN_140173ae0(void *object);

void FUN_142bd12b0() { FUN_140173ae0(&DAT_143782c68); }
}   // namespace f4m_142bd12b0

// @f4 0x142bd12c0
namespace f4m_142bd12c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68ff0;
void FUN_141b41e60(void *object);

void FUN_142bd12c0() { FUN_141b41e60(&DAT_145a68ff0); }
}   // namespace f4m_142bd12c0

// @f4 0x142bd12d0
namespace f4m_142bd12d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69000;
void FUN_141b41e60(void *object);

void FUN_142bd12d0() { FUN_141b41e60(&DAT_145a69000); }
}   // namespace f4m_142bd12d0

// @f4 0x142bd12e0
namespace f4m_142bd12e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69010;
void FUN_141b41e60(void *object);

void FUN_142bd12e0() { FUN_141b41e60(&DAT_145a69010); }
}   // namespace f4m_142bd12e0

// @f4 0x142bd12f0
namespace f4m_142bd12f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69020;
void FUN_141b41e60(void *object);

void FUN_142bd12f0() { FUN_141b41e60(&DAT_145a69020); }
}   // namespace f4m_142bd12f0

// @f4 0x142bd1300
namespace f4m_142bd1300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69030;
void FUN_141b41e60(void *object);

void FUN_142bd1300() { FUN_141b41e60(&DAT_145a69030); }
}   // namespace f4m_142bd1300

// @f4 0x142bd1310
namespace f4m_142bd1310 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69040;
void FUN_141b41e60(void *object);

void FUN_142bd1310() { FUN_141b41e60(&DAT_145a69040); }
}   // namespace f4m_142bd1310

// @f4 0x142bd1320
namespace f4m_142bd1320 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};


extern Object* DAT_145a68fa8;
extern int DAT_1438cce00;
extern int DAT_145a68fb8;
extern unsigned char DAT_1438cc980[];
void* FUN_1401e7e60(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void FUN_141b11250(void*);

void FUN_142bd1320()
{
    Object2* value11 = (Object2*)DAT_145a68fa8;
    if (DAT_145a68fa8 != 0)
    {
        Object2* value9 = (Object2*)DAT_145a68fa8;
        if (DAT_145a68fb8 != 0)
        {
            int value = DAT_145a68fb8;
            Object2* cur = (Object2*)&DAT_145a68fa8->m10;
            unsigned __int64 cur2 = (unsigned int)value;
            void* value8;
            do
            {
                value8 = cur->m0;
                if (cur->m0 != 0)
                {
                    void* value4 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m0) == 0)
                    {
                        FUN_1401e7e60(value4);
                        if (DAT_1438cce00 != 2)
                        {
                            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                        }
                        FUN_141b0f2e0(DAT_1438cc980, value4, 0);
                    }
                    value8 = value4;
                }
                cur = (Object2*)((uint8_t*)cur + 0x20);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value9 = cur;
        }
        FUN_141b111f0(&DAT_145a68fa8);
        DAT_145a68fb8 = 0;
        value11 = value9;
    }
    FUN_141b10fc0(&DAT_145a68fb8);
    FUN_141b11250(&DAT_145a68fa8);
}
}   // namespace f4m_142bd1320

// @f4 0x142bd13e0
namespace f4m_142bd13e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69050;
void FUN_141b41e60(void *object);

void FUN_142bd13e0() { FUN_141b41e60(&DAT_145a69050); }
}   // namespace f4m_142bd13e0

// @f4 0x142bd13f0
namespace f4m_142bd13f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69060;
void FUN_141b41e60(void *object);

void FUN_142bd13f0() { FUN_141b41e60(&DAT_145a69060); }
}   // namespace f4m_142bd13f0

// @f4 0x142bd1400
namespace f4m_142bd1400 {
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

// The INI setting "bVATSMovementEvents:VATS".
extern SettingT<INISettingCollection> DAT_143782da0;

// Exit-time destructor of the INI setting "bVATSMovementEvents:VATS".  src: STRING "bVATSMovementEvents:VATS" (the setting's key)
void DestroyINISetting_bVATSMovementEvents_VATS()
{
    DAT_143782da0.~SettingT();
}
}   // namespace f4m_142bd1400

// @f4 0x142bd1480
namespace f4m_142bd1480 {
class Setting;

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The game setting "fVATSAPCostWeaponThrown".
extern SettingT<GameSettingCollection> DAT_143782ec0;

// Exit-time destructor of the game setting "fVATSAPCostWeaponThrown".  src: STRING "fVATSAPCostWeaponThrown" (the setting's key)
void DestroyGameSetting_fVATSAPCostWeaponThrown()
{
    DAT_143782ec0.~SettingT();
}
}   // namespace f4m_142bd1480

// @f4 0x142bd1ac0
namespace f4m_142bd1ac0 {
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
void DestroyNiPtrArray_142bd1ac0() {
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
}   // namespace f4m_142bd1ac0

// @f4 0x142bd1b20
namespace f4m_142bd1b20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd1b20()
{
}
}   // namespace f4m_142bd1b20

// @f4 0x142bd1b30
namespace f4m_142bd1b30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd1b30()
{
}
}   // namespace f4m_142bd1b30

// @f4 0x142bd1b40
namespace f4m_142bd1b40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd1b40()
{
}
}   // namespace f4m_142bd1b40

// @f4 0x142bd1b50
namespace f4m_142bd1b50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd1b50()
{
}
}   // namespace f4m_142bd1b50

// @f4 0x142bd1b60
namespace f4m_142bd1b60 {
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
void DestroyNiPtrArray_142bd1b60() {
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
}   // namespace f4m_142bd1b60

// @f4 0x142bd1c30
namespace f4m_142bd1c30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69120;
void FUN_141b41e60(void *object);

void FUN_142bd1c30() { FUN_141b41e60(&DAT_145a69120); }
}   // namespace f4m_142bd1c30

// @f4 0x142bd1d40
namespace f4m_142bd1d40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a690f8;
void FUN_141b41e60(void *object);

void FUN_142bd1d40() { FUN_141b41e60(&DAT_145a690f8); }
}   // namespace f4m_142bd1d40

// @f4 0x142bd1d90
namespace f4m_142bd1d90 {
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
void FUN_142bd1d90()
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
}   // namespace f4m_142bd1d90

// @f4 0x142bd1df0
namespace f4m_142bd1df0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd1df0()
{
}
}   // namespace f4m_142bd1df0

// @f4 0x142bd1e00
namespace f4m_142bd1e00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd1e00()
{
}
}   // namespace f4m_142bd1e00

// @f4 0x142bd1e10
namespace f4m_142bd1e10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd1e10()
{
}
}   // namespace f4m_142bd1e10

// @f4 0x142bd1e20
namespace f4m_142bd1e20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd1e20()
{
}
}   // namespace f4m_142bd1e20

// @f4 0x142bd1e30
namespace f4m_142bd1e30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd1e30()
{
}
}   // namespace f4m_142bd1e30

// @f4 0x142bd1e40
namespace f4m_142bd1e40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd1e40()
{
}
}   // namespace f4m_142bd1e40

// @f4 0x142bd1e50
namespace f4m_142bd1e50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a691a0;
void FUN_141b41e60(void *object);

void FUN_142bd1e50() { FUN_141b41e60(&DAT_145a691a0); }
}   // namespace f4m_142bd1e50

// @f4 0x142bd1e60
namespace f4m_142bd1e60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a691b0;
void FUN_141b41e60(void *object);

void FUN_142bd1e60() { FUN_141b41e60(&DAT_145a691b0); }
}   // namespace f4m_142bd1e60
