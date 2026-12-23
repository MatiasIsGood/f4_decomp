// src/f4staging/f4blk_142b60000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x142b69020
namespace f4m_142b69020 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69020()
{
}
}   // namespace f4m_142b69020

// @f4 0x142b69030
namespace f4m_142b69030 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69030()
{
}
}   // namespace f4m_142b69030

// @f4 0x142b69040
namespace f4m_142b69040 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69040()
{
}
}   // namespace f4m_142b69040

// @f4 0x142b69050
namespace f4m_142b69050 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69050()
{
}
}   // namespace f4m_142b69050

// @f4 0x142b69060
namespace f4m_142b69060 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69060()
{
}
}   // namespace f4m_142b69060

// @f4 0x142b69070
namespace f4m_142b69070 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69070()
{
}
}   // namespace f4m_142b69070

// @f4 0x142b69080
namespace f4m_142b69080 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69080()
{
}
}   // namespace f4m_142b69080

// @f4 0x142b69090
namespace f4m_142b69090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69090()
{
}
}   // namespace f4m_142b69090

// @f4 0x142b690a0
namespace f4m_142b690a0 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "fSeenDataUpdateRadius" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e9b20;

void SettingDestructor_fSeenDataUpdateRadius()
{
    DAT_1436e9b20 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e9b20);

    FUN_141c91ef0(&DAT_1436e9b20);
}
}   // namespace f4m_142b690a0

// @f4 0x142b690e0
namespace f4m_142b690e0 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "fSkyCellRefProcessDistanceMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e9b80;

void SettingDestructor_fSkyCellRefProcessDistanceMult()
{
    DAT_1436e9b80 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e9b80);

    FUN_141c91ef0(&DAT_1436e9b80);
}
}   // namespace f4m_142b690e0

// @f4 0x142b69120
namespace f4m_142b69120 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "iHoursToClearCorpses" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e9b38;

void SettingDestructor_iHoursToClearCorpses()
{
    DAT_1436e9b38 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e9b38);

    FUN_141c91ef0(&DAT_1436e9b38);
}
}   // namespace f4m_142b69120

// @f4 0x142b69160
namespace f4m_142b69160 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "iHoursToRespawnCell" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e9b50;

void SettingDestructor_iHoursToRespawnCell()
{
    DAT_1436e9b50 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e9b50);

    FUN_141c91ef0(&DAT_1436e9b50);
}
}   // namespace f4m_142b69160

// @f4 0x142b691a0
namespace f4m_142b691a0 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "iHoursToRespawnCellCleared" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e9b68;

void SettingDestructor_iHoursToRespawnCellCleared()
{
    DAT_1436e9b68 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e9b68);

    FUN_141c91ef0(&DAT_1436e9b68);
}
}   // namespace f4m_142b691a0

// @f4 0x142b691e0
namespace f4m_142b691e0 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "sDefaultCellName" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e9b08;

void SettingDestructor_sDefaultCellName()
{
    DAT_1436e9b08 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e9b08);

    FUN_141c91ef0(&DAT_1436e9b08);
}
}   // namespace f4m_142b691e0

// @f4 0x142b69220
namespace f4m_142b69220 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "sDefaultCubeMap" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e9b98;

void SettingDestructor_sDefaultCubeMap()
{
    DAT_1436e9b98 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e9b98);

    FUN_141c91ef0(&DAT_1436e9b98);
}
}   // namespace f4m_142b69220

// @f4 0x142b69260
namespace f4m_142b69260 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1459d6d38;
extern void* DAT_1459d6d28;
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);

void FUN_142b69260()
{
    Object* value7 = (Object*)DAT_1459d6d28;
    if (DAT_1459d6d28 != 0)
    {
        Object* value6 = (Object*)DAT_1459d6d28;
        if (DAT_1459d6d38 != 0)
        {
            void* value = DAT_1459d6d28;
            int value2 = DAT_1459d6d38;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x18);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        FUN_141b111f0(&DAT_1459d6d28);
        DAT_1459d6d38 = 0;
        value7 = value6;
    }
    FUN_141b10fc0(&DAT_1459d6d38);
    FUN_141b11250(&DAT_1459d6d28);
}
}   // namespace f4m_142b69260

// @f4 0x142b692e0
namespace f4m_142b692e0 {
extern void* DAT_1436e9d10;
extern void* DAT_142c87358[];
extern void* DAT_142c87340[];
void FUN_140434fc0(void* apThis);

void FUN_142b692e0()
{
	DAT_1436e9d10 = DAT_142c87358;
	FUN_140434fc0(&DAT_1436e9d10);
	DAT_1436e9d10 = DAT_142c87340;
}
}   // namespace f4m_142b692e0

// @f4 0x142b69320
namespace f4m_142b69320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6c50;
void FUN_1402d1cf0(void *object);

void FUN_142b69320() { FUN_1402d1cf0(&DAT_1459d6c50); }
}   // namespace f4m_142b69320

// @f4 0x142b69330
namespace f4m_142b69330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6cc0;
void FUN_1402d1cf0(void *object);

void FUN_142b69330() { FUN_1402d1cf0(&DAT_1459d6cc0); }
}   // namespace f4m_142b69330

// @f4 0x142b69340
namespace f4m_142b69340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6c88;
void FUN_1402d1cf0(void *object);

void FUN_142b69340() { FUN_1402d1cf0(&DAT_1459d6c88); }
}   // namespace f4m_142b69340

// @f4 0x142b69350
namespace f4m_142b69350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6c18;
void FUN_1402d1cf0(void *object);

void FUN_142b69350() { FUN_1402d1cf0(&DAT_1459d6c18); }
}   // namespace f4m_142b69350

// @f4 0x142b69460
namespace f4m_142b69460 {
struct Node_142b69460 {
    Node_142b69460* next;   
    uint64_t unk08;         
    void* unk10;            
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern Node_142b69460* DAT_1459d6d98;
extern void* DAT_1459d6da0;
extern uint32_t DAT_1459d6da8;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);

void FUN_142b69460()
{
    Node_142b69460* next = DAT_1459d6d98;
    while (next != 0)
    {
        Node_142b69460* node = next;
        next = next->next;
        node->unk10 = 0;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(node, false);
    }
    DAT_1459d6da8 = 0;
    DAT_1459d6d98 = 0;
    DAT_1459d6da0 = 0;
}
}   // namespace f4m_142b69460

// @f4 0x142b694f0
namespace f4m_142b694f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6d88;
void FUN_141b41e60(void *object);

void FUN_142b694f0() { FUN_141b41e60(&DAT_1459d6d88); }
}   // namespace f4m_142b694f0

// @f4 0x142b69680
namespace f4m_142b69680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6d70;
void FUN_141b41e60(void *object);

void FUN_142b69680() { FUN_141b41e60(&DAT_1459d6d70); }
}   // namespace f4m_142b69680

// @f4 0x142b69690
namespace f4m_142b69690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6d80;
void FUN_141b41e60(void *object);

void FUN_142b69690() { FUN_141b41e60(&DAT_1459d6d80); }
}   // namespace f4m_142b69690

// @f4 0x142b696a0
namespace f4m_142b696a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6d10;
void FUN_141b41e60(void *object);

void FUN_142b696a0() { FUN_141b41e60(&DAT_1459d6d10); }
}   // namespace f4m_142b696a0

// @f4 0x142b696b0
namespace f4m_142b696b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6d18;
void FUN_141b41e60(void *object);

void FUN_142b696b0() { FUN_141b41e60(&DAT_1459d6d18); }
}   // namespace f4m_142b696b0

// @f4 0x142b696c0
namespace f4m_142b696c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6d20;
void FUN_141b41e60(void *object);

void FUN_142b696c0() { FUN_141b41e60(&DAT_1459d6d20); }
}   // namespace f4m_142b696c0

// @f4 0x142b697c0
namespace f4m_142b697c0 {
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
void DestroyNiPtrArray_142b697c0() {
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
}   // namespace f4m_142b697c0

// @f4 0x142b69820
namespace f4m_142b69820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69820()
{
}
}   // namespace f4m_142b69820

// @f4 0x142b69830
namespace f4m_142b69830 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69830()
{
}
}   // namespace f4m_142b69830

// @f4 0x142b69840
namespace f4m_142b69840 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69840()
{
}
}   // namespace f4m_142b69840

// @f4 0x142b69850
namespace f4m_142b69850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69850()
{
}
}   // namespace f4m_142b69850

// @f4 0x142b69860
namespace f4m_142b69860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69860()
{
}
}   // namespace f4m_142b69860

// @f4 0x142b69870
namespace f4m_142b69870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69870()
{
}
}   // namespace f4m_142b69870

// @f4 0x142b69880
namespace f4m_142b69880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69880()
{
}
}   // namespace f4m_142b69880

// @f4 0x142b69890
namespace f4m_142b69890 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69890()
{
}
}   // namespace f4m_142b69890

// @f4 0x142b698a0
namespace f4m_142b698a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b698a0()
{
}
}   // namespace f4m_142b698a0

// @f4 0x142b698b0
namespace f4m_142b698b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436ea028;
void FUN_1403e7520(void *object);

void FUN_142b698b0() { FUN_1403e7520(&DAT_1436ea028); }
}   // namespace f4m_142b698b0

// @f4 0x142b698c0
namespace f4m_142b698c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6e30;
void FUN_141b41e60(void *object);

void FUN_142b698c0() { FUN_141b41e60(&DAT_1459d6e30); }
}   // namespace f4m_142b698c0

// @f4 0x142b698d0
namespace f4m_142b698d0 {
// A handle-table slot: the object it points at; slots are 16 bytes apart.
struct HandleEntry {
    void* object;
    uint64_t pad08;
};

// A reference-counted object with a virtual "delete this" at vtable slot 1.
struct RefObject {
    virtual void Unused00();
    virtual void DeleteThis();
    uint32_t refCount;
};

extern HandleEntry DAT_1458cd038[];

// Releases every object still held by the global handle table.
void FUN_142b698d0()
{
    int i = 0x1FFFFF;
    HandleEntry* slot = DAT_1458cd038;
    for (; i >= 0; --i)
    {
        --slot;
        RefObject* object = (RefObject*)slot->object;
        if (object && ((uint32_t)_InterlockedDecrement((long*)&object->refCount) & 0x3FF) == 0)
            object->DeleteThis();
    }
}
}   // namespace f4m_142b698d0

// @f4 0x142b69930
namespace f4m_142b69930 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69930()
{
}
}   // namespace f4m_142b69930

// @f4 0x142b69940
namespace f4m_142b69940 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69940()
{
}
}   // namespace f4m_142b69940

// @f4 0x142b69950
namespace f4m_142b69950 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69950()
{
}
}   // namespace f4m_142b69950

// @f4 0x142b69960
namespace f4m_142b69960 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69960()
{
}
}   // namespace f4m_142b69960

// @f4 0x142b69970
namespace f4m_142b69970 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69970()
{
}
}   // namespace f4m_142b69970

// @f4 0x142b69980
namespace f4m_142b69980 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69980()
{
}
}   // namespace f4m_142b69980

// @f4 0x142b69990
namespace f4m_142b69990 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b69990()
{
}
}   // namespace f4m_142b69990

// @f4 0x142b699a0
namespace f4m_142b699a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b699a0()
{
}
}   // namespace f4m_142b699a0

// @f4 0x142b699b0
namespace f4m_142b699b0 {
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

// The INI setting "bPrimitivesOn".
extern SettingT<INISettingCollection> DAT_1436ea130;

// Exit-time destructor of the INI setting "bPrimitivesOn".  src: STRING "bPrimitivesOn" (the setting's key)
void DestroyINISetting_bPrimitivesOn()
{
    DAT_1436ea130.~SettingT();
}
}   // namespace f4m_142b699b0

// @f4 0x142b699f0
namespace f4m_142b699f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7480;
void FUN_141b41e60(void *object);

void FUN_142b699f0() { FUN_141b41e60(&DAT_1459d7480); }
}   // namespace f4m_142b699f0

// @f4 0x142b69a00
namespace f4m_142b69a00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7498;
void FUN_1402d1cf0(void *object);

void FUN_142b69a00() { FUN_1402d1cf0(&DAT_1459d7498); }
}   // namespace f4m_142b69a00

// @f4 0x142b69a10
namespace f4m_142b69a10 {
extern "C" void* DAT_142c89338;
extern "C" void* DAT_142c892f8;
extern "C" void* DAT_1459d7580;
extern "C" void* DAT_1459d7590;
extern "C" void FUN_14042def0(void* self);
extern "C" void FUN_141b3d920(void* self);

extern "C" void FUN_142b69a10()
{
    DAT_1459d7580 = &DAT_142c89338;
    FUN_14042def0(&DAT_1459d7580);
    DAT_1459d7580 = &DAT_142c892f8;
    FUN_14042def0(&DAT_1459d7580);
    FUN_141b3d920(DAT_1459d7590);
}
}   // namespace f4m_142b69a10

// @f4 0x142b69a60
namespace f4m_142b69a60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7050;
void FUN_1402d1cf0(void *object);

void FUN_142b69a60() { FUN_1402d1cf0(&DAT_1459d7050); }
}   // namespace f4m_142b69a60

// @f4 0x142b69a70
namespace f4m_142b69a70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d71a8;
void FUN_1402d1cf0(void *object);

void FUN_142b69a70() { FUN_1402d1cf0(&DAT_1459d71a8); }
}   // namespace f4m_142b69a70

// @f4 0x142b69a80
namespace f4m_142b69a80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d71e0;
void FUN_1402d1cf0(void *object);

void FUN_142b69a80() { FUN_1402d1cf0(&DAT_1459d71e0); }
}   // namespace f4m_142b69a80

// @f4 0x142b69a90
namespace f4m_142b69a90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7170;
void FUN_1402d1cf0(void *object);

void FUN_142b69a90() { FUN_1402d1cf0(&DAT_1459d7170); }
}   // namespace f4m_142b69a90

// @f4 0x142b69aa0
namespace f4m_142b69aa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7410;
void FUN_1402d1cf0(void *object);

void FUN_142b69aa0() { FUN_1402d1cf0(&DAT_1459d7410); }
}   // namespace f4m_142b69aa0

// @f4 0x142b69ab0
namespace f4m_142b69ab0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7088;
void FUN_1402d1cf0(void *object);

void FUN_142b69ab0() { FUN_1402d1cf0(&DAT_1459d7088); }
}   // namespace f4m_142b69ab0

// @f4 0x142b69ac0
namespace f4m_142b69ac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7560;
void FUN_141b41e60(void *object);

void FUN_142b69ac0() { FUN_141b41e60(&DAT_1459d7560); }
}   // namespace f4m_142b69ac0

// @f4 0x142b69ad0
namespace f4m_142b69ad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7448;
void FUN_1402d1cf0(void *object);

void FUN_142b69ad0() { FUN_1402d1cf0(&DAT_1459d7448); }
}   // namespace f4m_142b69ad0

// @f4 0x142b69ae0
namespace f4m_142b69ae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7018;
void FUN_1402d1cf0(void *object);

void FUN_142b69ae0() { FUN_1402d1cf0(&DAT_1459d7018); }
}   // namespace f4m_142b69ae0

// @f4 0x142b69af0
namespace f4m_142b69af0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d70c8;
void FUN_1402d1cf0(void *object);

void FUN_142b69af0() { FUN_1402d1cf0(&DAT_1459d70c8); }
}   // namespace f4m_142b69af0

// @f4 0x142b69b00
namespace f4m_142b69b00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7218;
void FUN_1402d1cf0(void *object);

void FUN_142b69b00() { FUN_1402d1cf0(&DAT_1459d7218); }
}   // namespace f4m_142b69b00

// @f4 0x142b69b10
namespace f4m_142b69b10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7250;
void FUN_1402d1cf0(void *object);

void FUN_142b69b10() { FUN_1402d1cf0(&DAT_1459d7250); }
}   // namespace f4m_142b69b10

// @f4 0x142b69b20
namespace f4m_142b69b20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7100;
void FUN_1402d1cf0(void *object);

void FUN_142b69b20() { FUN_1402d1cf0(&DAT_1459d7100); }
}   // namespace f4m_142b69b20

// @f4 0x142b69b30
namespace f4m_142b69b30 {
extern unsigned char DAT_1436ea3f0[];
void FUN_1404227a0(void*, void (*)(), unsigned char);
void FUN_140426ce0(void*);
void FUN_14042bfa0();

void FUN_142b69b30()
{
    FUN_1404227a0(DAT_1436ea3f0, FUN_14042bfa0, 1);
    FUN_140426ce0(DAT_1436ea3f0);
}
}   // namespace f4m_142b69b30

// @f4 0x142b69b60
namespace f4m_142b69b60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7138;
void FUN_1402d1cf0(void *object);

void FUN_142b69b60() { FUN_1402d1cf0(&DAT_1459d7138); }
}   // namespace f4m_142b69b60

// @f4 0x142b69b70
namespace f4m_142b69b70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d72f8;
void FUN_1402d1cf0(void *object);

void FUN_142b69b70() { FUN_1402d1cf0(&DAT_1459d72f8); }
}   // namespace f4m_142b69b70

// @f4 0x142b69b80
namespace f4m_142b69b80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d72c0;
void FUN_1402d1cf0(void *object);

void FUN_142b69b80() { FUN_1402d1cf0(&DAT_1459d72c0); }
}   // namespace f4m_142b69b80

// @f4 0x142b69b90
namespace f4m_142b69b90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7330;
void FUN_1402d1cf0(void *object);

void FUN_142b69b90() { FUN_1402d1cf0(&DAT_1459d7330); }
}   // namespace f4m_142b69b90

// @f4 0x142b69ba0
namespace f4m_142b69ba0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7288;
void FUN_1402d1cf0(void *object);

void FUN_142b69ba0() { FUN_1402d1cf0(&DAT_1459d7288); }
}   // namespace f4m_142b69ba0

// @f4 0x142b69bb0
namespace f4m_142b69bb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7368;
void FUN_1402d1cf0(void *object);

void FUN_142b69bb0() { FUN_1402d1cf0(&DAT_1459d7368); }
}   // namespace f4m_142b69bb0

// @f4 0x142b69bc0
namespace f4m_142b69bc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d73a0;
void FUN_1402d1cf0(void *object);

void FUN_142b69bc0() { FUN_1402d1cf0(&DAT_1459d73a0); }
}   // namespace f4m_142b69bc0

// @f4 0x142b69bd0
namespace f4m_142b69bd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d73d8;
void FUN_1402d1cf0(void *object);

void FUN_142b69bd0() { FUN_1402d1cf0(&DAT_1459d73d8); }
}   // namespace f4m_142b69bd0

// @f4 0x142b69be0
namespace f4m_142b69be0 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "bDogmeatDropNonCarryItem" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436ea3d0;

void SettingDestructor_bDogmeatDropNonCarryItem()
{
    DAT_1436ea3d0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436ea3d0);

    FUN_141c91ef0(&DAT_1436ea3d0);
}
}   // namespace f4m_142b69be0

// @f4 0x142b69ce0
namespace f4m_142b69ce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d70c0;
void FUN_141b41e60(void *object);

void FUN_142b69ce0() { FUN_141b41e60(&DAT_1459d70c0); }
}   // namespace f4m_142b69ce0

// @f4 0x142b69cf0
namespace f4m_142b69cf0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_14042a9b0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_1459d7528;
extern ElementArray DAT_1459d7510;
extern ElementArray DAT_1459d74f8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        FUN_14042a9b0(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Exit-time teardown of three static arrays.
void FUN_142b69cf0() {
    DestroyArray(&DAT_1459d7528);
    DestroyArray(&DAT_1459d7510);
    DestroyArray(&DAT_1459d74f8);
}
}   // namespace f4m_142b69cf0

// @f4 0x142b69de0
namespace f4m_142b69de0 {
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

// The INI setting "fDefaultWaterfallCurrentVelocity:HAVOK".
extern SettingT<INISettingCollection> DAT_1436ea370;

// Exit-time destructor of the INI setting "fDefaultWaterfallCurrentVelocity:HAVOK".  src: STRING "fDefaultWaterfallCurrentVelocity:HAVOK" (the setting's key)
void DestroyINISetting_fDefaultWaterfallCurrentVelocity_HAVOK()
{
    DAT_1436ea370.~SettingT();
}
}   // namespace f4m_142b69de0
