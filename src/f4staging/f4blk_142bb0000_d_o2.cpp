// src/f4staging/f4blk_142bb0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142bbd050
namespace f4m_142bbd050 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd050()
{
}
}   // namespace f4m_142bbd050

// @f4 0x142bbd060
namespace f4m_142bbd060 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd060()
{
}
}   // namespace f4m_142bbd060

// @f4 0x142bbd070
namespace f4m_142bbd070 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd070()
{
}
}   // namespace f4m_142bbd070

// @f4 0x142bbd080
namespace f4m_142bbd080 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd080()
{
}
}   // namespace f4m_142bbd080

// @f4 0x142bbd090
namespace f4m_142bbd090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd090()
{
}
}   // namespace f4m_142bbd090

// @f4 0x142bbd0a0
namespace f4m_142bbd0a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd0a0()
{
}
}   // namespace f4m_142bbd0a0

// @f4 0x142bbd0b0
namespace f4m_142bbd0b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd0b0()
{
}
}   // namespace f4m_142bbd0b0

// @f4 0x142bbd0c0
namespace f4m_142bbd0c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd0c0()
{
}
}   // namespace f4m_142bbd0c0

// @f4 0x142bbd0d0
namespace f4m_142bbd0d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd0d0()
{
}
}   // namespace f4m_142bbd0d0

// @f4 0x142bbd0e0
namespace f4m_142bbd0e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd0e0()
{
}
}   // namespace f4m_142bbd0e0

// @f4 0x142bbd0f0
namespace f4m_142bbd0f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd0f0()
{
}
}   // namespace f4m_142bbd0f0

// @f4 0x142bbd100
namespace f4m_142bbd100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a05db8;
void FUN_141b41e60(void *object);

void FUN_142bbd100() { FUN_141b41e60(&DAT_145a05db8); }
}   // namespace f4m_142bbd100

// @f4 0x142bbd110
namespace f4m_142bbd110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a05d98;
void FUN_141b41e60(void *object);

void FUN_142bbd110() { FUN_141b41e60(&DAT_145a05d98); }
}   // namespace f4m_142bbd110

// @f4 0x142bbd120
namespace f4m_142bbd120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a05db0;
void FUN_141b41e60(void *object);

void FUN_142bbd120() { FUN_141b41e60(&DAT_145a05db0); }
}   // namespace f4m_142bbd120

// @f4 0x142bbd130
namespace f4m_142bbd130 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a05da8;
void FUN_141b41e60(void *object);

void FUN_142bbd130() { FUN_141b41e60(&DAT_145a05da8); }
}   // namespace f4m_142bbd130

// @f4 0x142bbd140
namespace f4m_142bbd140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a05da0;
void FUN_141b41e60(void *object);

void FUN_142bbd140() { FUN_141b41e60(&DAT_145a05da0); }
}   // namespace f4m_142bbd140

// @f4 0x142bbd150
namespace f4m_142bbd150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a05dc0;
void FUN_141b41e60(void *object);

void FUN_142bbd150() { FUN_141b41e60(&DAT_145a05dc0); }
}   // namespace f4m_142bbd150

// @f4 0x142bbd180
namespace f4m_142bbd180 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);

extern "C" uint8_t DAT_145a05dd0;
extern "C" uint8_t DAT_145a05df0[0x60];
extern "C" uint64_t DAT_145a05e18;
extern "C" uint64_t DAT_1437437d8;
extern "C" uint8_t DAT_142c5afb8[];

extern "C" void FUN_142bbd180()
{
    if (DAT_145a05dd0 == 0) {
        FUN_142936d38(DAT_145a05df0, 0, 0x60);
        DAT_145a05dd0 = 1;
    }
    DAT_145a05e18 = 0;
    DAT_1437437d8 = reinterpret_cast<uint64_t>(DAT_142c5afb8);
}
}   // namespace f4m_142bbd180

// @f4 0x142bbd1d0
namespace f4m_142bbd1d0 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);

extern "C" uint8_t DAT_145a05dd0;
extern "C" uint8_t DAT_145a05df0[0x60];
extern "C" uint64_t DAT_145a05e28;
extern "C" uint64_t DAT_1437437c0;
extern "C" uint8_t DAT_142c5afb8[];

extern "C" void FUN_142bbd1d0()
{
    if (DAT_145a05dd0 == 0) {
        FUN_142936d38(DAT_145a05df0, 0, 0x60);
        DAT_145a05dd0 = 1;
    }
    DAT_145a05e28 = 0;
    DAT_1437437c0 = reinterpret_cast<uint64_t>(DAT_142c5afb8);
}
}   // namespace f4m_142bbd1d0

// @f4 0x142bbd220
namespace f4m_142bbd220 {
extern const unsigned char DAT_142c5afb8[];
extern unsigned __int64 DAT_1437437d0;
extern unsigned char DAT_145a05dd0;
extern unsigned char DAT_145a05df0[];
extern unsigned __int64 DAT_145a05e10;
void FUN_142936d38(__int64, int, int);

// dynamic atexit destructor for sParticleTempEffectFactory // src: PDB 1.10.155
const void* FUN_142bbd220()
{
    if (!DAT_145a05dd0)
    {
        FUN_142936d38((__int64)DAT_145a05df0, 0, 0x60);
        DAT_145a05dd0 = 1;
    }
    DAT_145a05e10 = 0;
    DAT_1437437d0 = (unsigned __int64)DAT_142c5afb8;
    return DAT_142c5afb8;
}
}   // namespace f4m_142bbd220

// @f4 0x142bbd270
namespace f4m_142bbd270 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);

extern "C" uint8_t DAT_145a05dd0;
extern "C" uint8_t DAT_145a05df0[0x60];
extern "C" uint64_t DAT_145a05df8;
extern "C" uint64_t DAT_1437437c8;
extern "C" uint8_t DAT_142c5afb8[];

extern "C" void FUN_142bbd270()
{
    if (DAT_145a05dd0 == 0) {
        FUN_142936d38(DAT_145a05df0, 0, 0x60);
        DAT_145a05dd0 = 1;
    }
    DAT_145a05df8 = 0;
    DAT_1437437c8 = reinterpret_cast<uint64_t>(DAT_142c5afb8);
}
}   // namespace f4m_142bbd270

// @f4 0x142bbd2c0
namespace f4m_142bbd2c0 {
struct Node_142bbd2c0 {
    Node_142bbd2c0* next;                                       
};

struct VTable_142bbd2c0 {
    void* unk00;                                                
    void* unk08;                                                
    void (*unk10)(void* list, Node_142bbd2c0* node);             
};

extern VTable_142bbd2c0* DAT_143743920;
extern Node_142bbd2c0* DAT_143743928;
extern Node_142bbd2c0* DAT_143743930;
extern uint32_t DAT_143743938;
extern VTable_142bbd2c0 DAT_142cfd2f8;
extern VTable_142bbd2c0 DAT_142cfd2d8;

void FUN_142bbd2c0()
{
    Node_142bbd2c0* node = DAT_143743928;
    DAT_143743920 = &DAT_142cfd2f8;
    while (node != 0) {
        Node_142bbd2c0* current = node;
        node = node->next;
        DAT_143743920->unk10(&DAT_143743920, current);
    }
    DAT_143743938 = 0;
    DAT_143743928 = 0;
    DAT_143743930 = 0;
    DAT_143743920 = &DAT_142cfd2d8;
}
}   // namespace f4m_142bbd2c0

// @f4 0x142bbd330
namespace f4m_142bbd330 {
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
void FUN_142bbd330()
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
}   // namespace f4m_142bbd330

// @f4 0x142bbd390
namespace f4m_142bbd390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd390()
{
}
}   // namespace f4m_142bbd390

// @f4 0x142bbd3a0
namespace f4m_142bbd3a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd3a0()
{
}
}   // namespace f4m_142bbd3a0

// @f4 0x142bbd3b0
namespace f4m_142bbd3b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd3b0()
{
}
}   // namespace f4m_142bbd3b0

// @f4 0x142bbd3c0
namespace f4m_142bbd3c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd3c0()
{
}
}   // namespace f4m_142bbd3c0

// @f4 0x142bbd3d0
namespace f4m_142bbd3d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd3d0()
{
}
}   // namespace f4m_142bbd3d0

// @f4 0x142bbd3e0
namespace f4m_142bbd3e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd3e0()
{
}
}   // namespace f4m_142bbd3e0

// @f4 0x142bbd3f0
namespace f4m_142bbd3f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd3f0()
{
}
}   // namespace f4m_142bbd3f0

// @f4 0x142bbd400
namespace f4m_142bbd400 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd400()
{
}
}   // namespace f4m_142bbd400

// @f4 0x142bbd410
namespace f4m_142bbd410 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd410()
{
}
}   // namespace f4m_142bbd410

// @f4 0x142bbd420
namespace f4m_142bbd420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd420()
{
}
}   // namespace f4m_142bbd420

// @f4 0x142bbd470
namespace f4m_142bbd470 {
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142cfd788[];
extern void* DAT_143743aa8;
void FUN_14072e4d0(unsigned char);

void* FUN_142bbd470()
{
    DAT_143743aa8 = DAT_142cfd788;
    FUN_14072e4d0(3);
    DAT_143743aa8 = DAT_142c5afb8;
    return DAT_142c5afb8;
}
}   // namespace f4m_142bbd470

// @f4 0x142bbd4f0
namespace f4m_142bbd4f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143743bb0;
void FUN_140738320(void *object);

void FUN_142bbd4f0() { FUN_140738320(&DAT_143743bb0); }
}   // namespace f4m_142bbd4f0

// @f4 0x142bbd500
namespace f4m_142bbd500 {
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
void DestroyNiPtrArray_142bbd500() {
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
}   // namespace f4m_142bbd500

// @f4 0x142bbd560
namespace f4m_142bbd560 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd560()
{
}
}   // namespace f4m_142bbd560

// @f4 0x142bbd570
namespace f4m_142bbd570 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd570()
{
}
}   // namespace f4m_142bbd570

// @f4 0x142bbd580
namespace f4m_142bbd580 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd580()
{
}
}   // namespace f4m_142bbd580

// @f4 0x142bbd590
namespace f4m_142bbd590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd590()
{
}
}   // namespace f4m_142bbd590

// @f4 0x142bbd5a0
namespace f4m_142bbd5a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd5a0()
{
}
}   // namespace f4m_142bbd5a0

// @f4 0x142bbd5b0
namespace f4m_142bbd5b0 {
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142cfde00[];
extern void* DAT_143743c08;
void FUN_14072e4d0(unsigned char);

void* FUN_142bbd5b0()
{
    DAT_143743c08 = DAT_142cfde00;
    FUN_14072e4d0(6);
    DAT_143743c08 = DAT_142c5afb8;
    return DAT_142c5afb8;
}
}   // namespace f4m_142bbd5b0

// @f4 0x142bbd5e0
namespace f4m_142bbd5e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143743c90;
void FUN_140739d00(void *object);

void FUN_142bbd5e0() { FUN_140739d00(&DAT_143743c90); }
}   // namespace f4m_142bbd5e0

// @f4 0x142bbd6f0
namespace f4m_142bbd6f0 {
struct ReferenceObject {
    virtual ~ReferenceObject();
    virtual void DeleteThis();

    volatile long referenceBits;
};

struct HandleEntry {
    ReferenceObject* object;
    uint32_t handle;
    uint32_t nextFree;

    ~HandleEntry() {
        ReferenceObject* held = object;
        if (held) {
            const long remaining = _InterlockedExchangeAdd(&held->referenceBits, -1) - 1;
            if ((remaining & 0x3ff) == 0) {
                held->DeleteThis();
            }
        }
    }
};

const int32_t handleCount = 0x200000;
extern HandleEntry DAT_1458cd038[];

void FUN_142bbd6f0() {
    // The global end marker follows the last handle entry.
    int32_t index = handleCount - 1;
    HandleEntry* entry = DAT_1458cd038;
    do {
        (--entry)->~HandleEntry();
    } while (--index >= 0);
}
}   // namespace f4m_142bbd6f0

// @f4 0x142bbd7a0
namespace f4m_142bbd7a0 {
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142cfe3c0[];
extern void* DAT_143743d98;
void FUN_14072e4d0(int);

void* FUN_142bbd7a0()
{
    DAT_143743d98 = DAT_142cfe3c0;
    FUN_14072e4d0(0);
    DAT_143743d98 = DAT_142c5afb8;
    return DAT_142c5afb8;
}
}   // namespace f4m_142bbd7a0

// @f4 0x142bbd7d0
namespace f4m_142bbd7d0 {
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
void DestroyNiPtrArray_142bbd7d0() {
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
}   // namespace f4m_142bbd7d0

// @f4 0x142bbd830
namespace f4m_142bbd830 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd830()
{
}
}   // namespace f4m_142bbd830

// @f4 0x142bbd840
namespace f4m_142bbd840 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd840()
{
}
}   // namespace f4m_142bbd840

// @f4 0x142bbd850
namespace f4m_142bbd850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd850()
{
}
}   // namespace f4m_142bbd850

// @f4 0x142bbd860
namespace f4m_142bbd860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd860()
{
}
}   // namespace f4m_142bbd860

// @f4 0x142bbd870
namespace f4m_142bbd870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd870()
{
}
}   // namespace f4m_142bbd870

// @f4 0x142bbd8f0
namespace f4m_142bbd8f0 {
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

// The INI setting "uNavmeshTriangleCountInteriorWarnThreshold:NavMeshGeneration".
extern SettingT<INISettingCollection> DAT_143743f00;

// Exit-time destructor of the INI setting "uNavmeshTriangleCountInteriorWarnThreshold:NavMeshGeneration".  src: STRING "uNavmeshTriangleCountInteriorWarnThreshold:NavMeshGeneration" (the setting's key)
void DestroyINISetting_uNavmeshTriangleCountInteriorWarnThreshold_NavMeshGeneration()
{
    DAT_143743f00.~SettingT();
}
}   // namespace f4m_142bbd8f0

// @f4 0x142bbd930
namespace f4m_142bbd930 {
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

// The INI setting "uNavmeshTriangleCountWarnThreshold:NavMeshGeneration".
extern SettingT<INISettingCollection> DAT_143743ee8;

// Exit-time destructor of the INI setting "uNavmeshTriangleCountWarnThreshold:NavMeshGeneration".  src: STRING "uNavmeshTriangleCountWarnThreshold:NavMeshGeneration" (the setting's key)
void DestroyINISetting_uNavmeshTriangleCountWarnThreshold_NavMeshGeneration()
{
    DAT_143743ee8.~SettingT();
}
}   // namespace f4m_142bbd930

// @f4 0x142bbd970
namespace f4m_142bbd970 {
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
void DestroyNiPtrArray_142bbd970() {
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
}   // namespace f4m_142bbd970

// @f4 0x142bbd9d0
namespace f4m_142bbd9d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd9d0()
{
}
}   // namespace f4m_142bbd9d0

// @f4 0x142bbd9e0
namespace f4m_142bbd9e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd9e0()
{
}
}   // namespace f4m_142bbd9e0

// @f4 0x142bbd9f0
namespace f4m_142bbd9f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbd9f0()
{
}
}   // namespace f4m_142bbd9f0

// @f4 0x142bbda00
namespace f4m_142bbda00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbda00()
{
}
}   // namespace f4m_142bbda00

// @f4 0x142bbda10
namespace f4m_142bbda10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbda10()
{
}
}   // namespace f4m_142bbda10

// @f4 0x142bbda20
namespace f4m_142bbda20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143743fe8;
void FUN_1400ab2d0(void *object);

void FUN_142bbda20() { FUN_1400ab2d0(&DAT_143743fe8); }
}   // namespace f4m_142bbda20

// @f4 0x142bbdab0
namespace f4m_142bbdab0 {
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
void DestroyNiPtrArray_142bbdab0() {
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
}   // namespace f4m_142bbdab0

// @f4 0x142bbdb10
namespace f4m_142bbdb10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdb10()
{
}
}   // namespace f4m_142bbdb10

// @f4 0x142bbdb20
namespace f4m_142bbdb20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdb20()
{
}
}   // namespace f4m_142bbdb20

// @f4 0x142bbdb30
namespace f4m_142bbdb30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdb30()
{
}
}   // namespace f4m_142bbdb30

// @f4 0x142bbdb40
namespace f4m_142bbdb40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdb40()
{
}
}   // namespace f4m_142bbdb40

// @f4 0x142bbdb50
namespace f4m_142bbdb50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdb50()
{
}
}   // namespace f4m_142bbdb50

// @f4 0x142bbdb60
namespace f4m_142bbdb60 {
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
void FUN_142bbdb60()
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
}   // namespace f4m_142bbdb60

// @f4 0x142bbdbc0
namespace f4m_142bbdbc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdbc0()
{
}
}   // namespace f4m_142bbdbc0

// @f4 0x142bbdbd0
namespace f4m_142bbdbd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdbd0()
{
}
}   // namespace f4m_142bbdbd0

// @f4 0x142bbdbe0
namespace f4m_142bbdbe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdbe0()
{
}
}   // namespace f4m_142bbdbe0

// @f4 0x142bbdbf0
namespace f4m_142bbdbf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdbf0()
{
}
}   // namespace f4m_142bbdbf0

// @f4 0x142bbdc00
namespace f4m_142bbdc00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdc00()
{
}
}   // namespace f4m_142bbdc00

// @f4 0x142bbdc10
namespace f4m_142bbdc10 {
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

// The INI setting "bFixNavmeshInfosOnLoad:Pathfinding".
extern SettingT<INISettingCollection> DAT_143744030;

// Exit-time destructor of the INI setting "bFixNavmeshInfosOnLoad:Pathfinding".  src: STRING "bFixNavmeshInfosOnLoad:Pathfinding" (the setting's key)
void DestroyINISetting_bFixNavmeshInfosOnLoad_Pathfinding()
{
    DAT_143744030.~SettingT();
}
}   // namespace f4m_142bbdc10

// @f4 0x142bbdc50
namespace f4m_142bbdc50 {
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

// The INI setting "bUseTaskletsToRecomputeBounds:Pathfinding".
extern SettingT<INISettingCollection> DAT_143744048;

// Exit-time destructor of the INI setting "bUseTaskletsToRecomputeBounds:Pathfinding".  src: STRING "bUseTaskletsToRecomputeBounds:Pathfinding" (the setting's key)
void DestroyINISetting_bUseTaskletsToRecomputeBounds_Pathfinding()
{
    DAT_143744048.~SettingT();
}
}   // namespace f4m_142bbdc50

// @f4 0x142bbdcd0
namespace f4m_142bbdcd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdcd0()
{
}
}   // namespace f4m_142bbdcd0

// @f4 0x142bbdce0
namespace f4m_142bbdce0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdce0()
{
}
}   // namespace f4m_142bbdce0

// @f4 0x142bbdcf0
namespace f4m_142bbdcf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdcf0()
{
}
}   // namespace f4m_142bbdcf0

// @f4 0x142bbdd00
namespace f4m_142bbdd00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdd00()
{
}
}   // namespace f4m_142bbdd00

// @f4 0x142bbdd10
namespace f4m_142bbdd10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdd10()
{
}
}   // namespace f4m_142bbdd10

// @f4 0x142bbdd20
namespace f4m_142bbdd20 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION DAT_145a06018;

void FUN_142bbdd20()
{
    DeleteCriticalSection(&DAT_145a06018);
}
}   // namespace f4m_142bbdd20

// @f4 0x142bbddb0
namespace f4m_142bbddb0 {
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

// The INI setting "fObstacleManagerMinHeight:Pathfinding".
extern SettingT<INISettingCollection> DAT_1437442f0;

// Exit-time destructor of the INI setting "fObstacleManagerMinHeight:Pathfinding".  src: STRING "fObstacleManagerMinHeight:Pathfinding" (the setting's key)
void DestroyINISetting_fObstacleManagerMinHeight_Pathfinding()
{
    DAT_1437442f0.~SettingT();
}
}   // namespace f4m_142bbddb0

// @f4 0x142bbddf0
namespace f4m_142bbddf0 {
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

// The INI setting "fObstacleManagerMinWidth:Pathfinding".
extern SettingT<INISettingCollection> DAT_143744308;

// Exit-time destructor of the INI setting "fObstacleManagerMinWidth:Pathfinding".  src: STRING "fObstacleManagerMinWidth:Pathfinding" (the setting's key)
void DestroyINISetting_fObstacleManagerMinWidth_Pathfinding()
{
    DAT_143744308.~SettingT();
}
}   // namespace f4m_142bbddf0

// @f4 0x142bbdeb0
namespace f4m_142bbdeb0 {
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
void DestroyNiPtrArray_142bbdeb0() {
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
}   // namespace f4m_142bbdeb0

// @f4 0x142bbdf10
namespace f4m_142bbdf10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdf10()
{
}
}   // namespace f4m_142bbdf10

// @f4 0x142bbdf20
namespace f4m_142bbdf20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdf20()
{
}
}   // namespace f4m_142bbdf20

// @f4 0x142bbdf30
namespace f4m_142bbdf30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdf30()
{
}
}   // namespace f4m_142bbdf30

// @f4 0x142bbdf40
namespace f4m_142bbdf40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdf40()
{
}
}   // namespace f4m_142bbdf40

// @f4 0x142bbdf50
namespace f4m_142bbdf50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdf50()
{
}
}   // namespace f4m_142bbdf50

// @f4 0x142bbdf60
namespace f4m_142bbdf60 {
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
void DestroyNiPtrArray_142bbdf60() {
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
}   // namespace f4m_142bbdf60

// @f4 0x142bbdfc0
namespace f4m_142bbdfc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdfc0()
{
}
}   // namespace f4m_142bbdfc0

// @f4 0x142bbdfd0
namespace f4m_142bbdfd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdfd0()
{
}
}   // namespace f4m_142bbdfd0

// @f4 0x142bbdfe0
namespace f4m_142bbdfe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdfe0()
{
}
}   // namespace f4m_142bbdfe0

// @f4 0x142bbdff0
namespace f4m_142bbdff0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbdff0()
{
}
}   // namespace f4m_142bbdff0
