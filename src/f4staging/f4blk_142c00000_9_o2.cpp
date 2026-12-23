// src/f4staging/f4blk_142c00000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142c09010
namespace f4m_142c09010 {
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


extern int DAT_146722c00;
extern void* DAT_146722bf0;
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);

void FUN_142c09010()
{
    Object* value7 = (Object*)DAT_146722bf0;
    if (DAT_146722bf0 != 0)
    {
        Object* value6 = (Object*)DAT_146722bf0;
        if (DAT_146722c00 != 0)
        {
            void* value = DAT_146722bf0;
            int value2 = DAT_146722c00;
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
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        FUN_141b111f0(&DAT_146722bf0);
        DAT_146722c00 = 0;
        value7 = value6;
    }
    FUN_141b10fc0(&DAT_146722c00);
    FUN_141b11250(&DAT_146722bf0);
}
}   // namespace f4m_142c09010

// @f4 0x142c09090
namespace f4m_142c09090 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* DAT_145b5be58;
extern void* DAT_1438c7b20;
extern unsigned char DAT_142c556f0[];
void FUN_14010a0a0();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bLensFlare:ImageSpace" (the key of the setting at DAT_1438c7b20)
void DestroyINIPrefSetting_bLensFlare_ImageSpace()
{
	DAT_1438c7b20 = DAT_142c556f0;
	FUN_14010a0a0();
	DAT_145b5be58->Remove(reinterpret_cast<Setting*>(&DAT_1438c7b20));
	FUN_141c91ef0(&DAT_1438c7b20);
}
}   // namespace f4m_142c09090

// @f4 0x142c09110
namespace f4m_142c09110 {
struct RefObject_142c09110
{
    virtual ~RefObject_142c09110();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09110* DAT_146722c18;

void FUN_142c09110()
{
    RefObject_142c09110* object = DAT_146722c18;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09110

// @f4 0x142c09130
namespace f4m_142c09130 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c09130()
{
}
}   // namespace f4m_142c09130

// @f4 0x142c09140
namespace f4m_142c09140 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c09140()
{
}
}   // namespace f4m_142c09140

// @f4 0x142c09150
namespace f4m_142c09150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146722d70;
void FUN_141b41e60(void *object);

void FUN_142c09150() { FUN_141b41e60(&DAT_146722d70); }
}   // namespace f4m_142c09150

// @f4 0x142c091b0
namespace f4m_142c091b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c091b0()
{
}
}   // namespace f4m_142c091b0

// @f4 0x142c091c0
namespace f4m_142c091c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c091c0()
{
}
}   // namespace f4m_142c091c0

// @f4 0x142c093a0
namespace f4m_142c093a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c093a0()
{
}
}   // namespace f4m_142c093a0

// @f4 0x142c093b0
namespace f4m_142c093b0 {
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
extern void* DAT_1438c8278;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bForceLowDetailWater:Water" (the key of the setting at DAT_1438c8278)
void DestroyINISetting_bForceLowDetailWater_Water()
{
	DAT_1438c8278 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438c8278));
	FUN_141c91ef0(&DAT_1438c8278);
}
}   // namespace f4m_142c093b0

// @f4 0x142c093f0
namespace f4m_142c093f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c093f0()
{
}
}   // namespace f4m_142c093f0

// @f4 0x142c09400
namespace f4m_142c09400 {
struct RefObject_142c09400
{
    virtual ~RefObject_142c09400();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09400* DAT_1467230b8;

void FUN_142c09400()
{
    RefObject_142c09400* object = DAT_1467230b8;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09400

// @f4 0x142c09420
namespace f4m_142c09420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c09420()
{
}
}   // namespace f4m_142c09420

// @f4 0x142c09480
namespace f4m_142c09480 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c09480()
{
}
}   // namespace f4m_142c09480

// @f4 0x142c09490
namespace f4m_142c09490 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c09490()
{
}
}   // namespace f4m_142c09490

// @f4 0x142c094a0
namespace f4m_142c094a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146723118;
void FUN_141b41e60(void *object);

void FUN_142c094a0() { FUN_141b41e60(&DAT_146723118); }
}   // namespace f4m_142c094a0

// @f4 0x142c094b0
namespace f4m_142c094b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146723138;
void FUN_141b41e60(void *object);

void FUN_142c094b0() { FUN_141b41e60(&DAT_146723138); }
}   // namespace f4m_142c094b0

// @f4 0x142c094c0
namespace f4m_142c094c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c094c0()
{
}
}   // namespace f4m_142c094c0

// @f4 0x142c094d0
namespace f4m_142c094d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c094d0()
{
}
}   // namespace f4m_142c094d0

// @f4 0x142c094e0
namespace f4m_142c094e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146723160;
void FUN_141b41e60(void *object);

void FUN_142c094e0() { FUN_141b41e60(&DAT_146723160); }
}   // namespace f4m_142c094e0

// @f4 0x142c09560
namespace f4m_142c09560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146723180;
void FUN_141b41e60(void *object);

void FUN_142c09560() { FUN_141b41e60(&DAT_146723180); }
}   // namespace f4m_142c09560

// @f4 0x142c09570
namespace f4m_142c09570 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c09570()
{
}
}   // namespace f4m_142c09570

// @f4 0x142c09580
namespace f4m_142c09580 {
struct RefObject_142c09580
{
    virtual ~RefObject_142c09580();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09580* DAT_146723198;

void FUN_142c09580()
{
    RefObject_142c09580* object = DAT_146723198;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09580

// @f4 0x142c095a0
namespace f4m_142c095a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c095a0()
{
}
}   // namespace f4m_142c095a0

// @f4 0x142c095b0
namespace f4m_142c095b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c095b0()
{
}
}   // namespace f4m_142c095b0

// @f4 0x142c095c0
namespace f4m_142c095c0 {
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


extern int DAT_1467239d8;
extern void* DAT_1467239c8;
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);

void FUN_142c095c0()
{
    Object* value7 = (Object*)DAT_1467239c8;
    if (DAT_1467239c8 != 0)
    {
        Object* value6 = (Object*)DAT_1467239c8;
        if (DAT_1467239d8 != 0)
        {
            void* value = DAT_1467239c8;
            int value2 = DAT_1467239d8;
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
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        FUN_141b111f0(&DAT_1467239c8);
        DAT_1467239d8 = 0;
        value7 = value6;
    }
    FUN_141b10fc0(&DAT_1467239d8);
    FUN_141b11250(&DAT_1467239c8);
}
}   // namespace f4m_142c095c0

// @f4 0x142c097c0
namespace f4m_142c097c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146723380;
void FUN_1428dd950(void *object);

void FUN_142c097c0() { FUN_1428dd950(&DAT_146723380); }
}   // namespace f4m_142c097c0

// @f4 0x142c098d0
namespace f4m_142c098d0 {
extern unsigned char DAT_1467236a0[];
extern unsigned char DAT_146723700[];
extern unsigned char DAT_146723738[];
extern unsigned char DAT_146723778[];
extern unsigned char DAT_1467237b8[];

void FUN_14064ac70(void*);
void FUN_14064ad60(void*);
void FUN_141ccd6b0(void*, bool, bool);

void FUN_142c098d0()
{
    FUN_141ccd6b0(DAT_1467236a0, true, true);
    FUN_14064ad60(DAT_1467237b8);
    FUN_14064ad60(DAT_146723778);
    FUN_14064ad60(DAT_146723738);
    FUN_14064ac70(DAT_146723700);
}
}   // namespace f4m_142c098d0

// @f4 0x142c09920
namespace f4m_142c09920 {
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


extern int DAT_1467239c0;
extern void* DAT_1467239b0;
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);

void FUN_142c09920()
{
    Object* value7 = (Object*)DAT_1467239b0;
    if (DAT_1467239b0 != 0)
    {
        Object* value6 = (Object*)DAT_1467239b0;
        if (DAT_1467239c0 != 0)
        {
            void* value = DAT_1467239b0;
            int value2 = DAT_1467239c0;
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
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        FUN_141b111f0(&DAT_1467239b0);
        DAT_1467239c0 = 0;
        value7 = value6;
    }
    FUN_141b10fc0(&DAT_1467239c0);
    FUN_141b11250(&DAT_1467239b0);
}
}   // namespace f4m_142c09920

// @f4 0x142c099a0
namespace f4m_142c099a0 {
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


extern int DAT_146723990;
extern void* DAT_146723980;
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);

void FUN_142c099a0()
{
    Object* value7 = (Object*)DAT_146723980;
    if (DAT_146723980 != 0)
    {
        Object* value6 = (Object*)DAT_146723980;
        if (DAT_146723990 != 0)
        {
            void* value = DAT_146723980;
            int value2 = DAT_146723990;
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
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        FUN_141b111f0(&DAT_146723980);
        DAT_146723990 = 0;
        value7 = value6;
    }
    FUN_141b10fc0(&DAT_146723990);
    FUN_141b11250(&DAT_146723980);
}
}   // namespace f4m_142c099a0

// @f4 0x142c09a20
namespace f4m_142c09a20 {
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


extern int DAT_1467239a8;
extern void* DAT_146723998;
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);

void FUN_142c09a20()
{
    Object* value7 = (Object*)DAT_146723998;
    if (DAT_146723998 != 0)
    {
        Object* value6 = (Object*)DAT_146723998;
        if (DAT_1467239a8 != 0)
        {
            void* value = DAT_146723998;
            int value2 = DAT_1467239a8;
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
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        FUN_141b111f0(&DAT_146723998);
        DAT_1467239a8 = 0;
        value7 = value6;
    }
    FUN_141b10fc0(&DAT_1467239a8);
    FUN_141b11250(&DAT_146723998);
}
}   // namespace f4m_142c09a20

// @f4 0x142c09aa0
namespace f4m_142c09aa0 {
extern unsigned char DAT_1467233c0[];
extern unsigned char DAT_146723420[];
extern unsigned char DAT_146723458[];
extern unsigned char DAT_146723498[];
extern unsigned char DAT_1467234d8[];

void FUN_14064ac70(void*);
void FUN_14064ad60(void*);
void FUN_141ccd6b0(void*, bool, bool);

void FUN_142c09aa0()
{
    FUN_141ccd6b0(DAT_1467233c0, true, true);
    FUN_14064ad60(DAT_1467234d8);
    FUN_14064ad60(DAT_146723498);
    FUN_14064ad60(DAT_146723458);
    FUN_14064ac70(DAT_146723420);
}
}   // namespace f4m_142c09aa0

// @f4 0x142c09af0
namespace f4m_142c09af0 {
extern unsigned char DAT_146723530[];
extern unsigned char DAT_146723590[];
extern unsigned char DAT_1467235c8[];
extern unsigned char DAT_146723608[];
extern unsigned char DAT_146723648[];

void FUN_14064ac70(void*);
void FUN_14064ad60(void*);
void FUN_141ccd6b0(void*, bool, bool);

void FUN_142c09af0()
{
    FUN_141ccd6b0(DAT_146723530, true, true);
    FUN_14064ad60(DAT_146723648);
    FUN_14064ad60(DAT_146723608);
    FUN_14064ad60(DAT_1467235c8);
    FUN_14064ac70(DAT_146723590);
}
}   // namespace f4m_142c09af0

// @f4 0x142c09b40
namespace f4m_142c09b40 {
struct BaseRecordList
{
    uint8_t listState[0x38];
};

struct RecordList
{
    BaseRecordList base;
    uint64_t listFlags;
};

struct Record
{
    uint8_t recordState[0x60];
    BaseRecordList baseList;
    RecordList additionalLists[3];
    uint64_t recordTail[3];
};

struct RecordArray
{
    Record* entries;
    size_t capacity;
    uint32_t count;
};

extern RecordArray DAT_1467233a8;

void FUN_141ccd6b0(Record* record, bool releaseChildren, bool resetFields);
void FUN_14064ac70(BaseRecordList* list);
void FUN_14064ad60(RecordList* list);
void FUN_141b11720(RecordArray* array);
void FUN_141b10fc0(uint32_t* count);
void FUN_141b11790(RecordArray* array);

void FUN_142c09b40()
{
    Record* record = DAT_1467233a8.entries;
    if (record)
    {
        const uint32_t count = DAT_1467233a8.count;
        if (count)
        {
            size_t remaining = count;
            do
            {
                FUN_141ccd6b0(record, true, true);
                FUN_14064ad60(&record->additionalLists[2]);
                FUN_14064ad60(&record->additionalLists[1]);
                FUN_14064ad60(&record->additionalLists[0]);
                FUN_14064ac70(&record->baseList);
                ++record;
            }
            while (--remaining);
        }
        FUN_141b11720(&DAT_1467233a8);
        DAT_1467233a8.count = 0;
    }
    FUN_141b10fc0(&DAT_1467233a8.count);
    FUN_141b11790(&DAT_1467233a8);
}
}   // namespace f4m_142c09b40

// @f4 0x142c09bf0
namespace f4m_142c09bf0 {
extern char DAT_146723810[];
extern char DAT_146723870[];
extern char DAT_1467238a8[];
extern char DAT_1467238e8[];
extern char DAT_146723928[];
extern void FUN_141ccd6b0(void* object, bool releaseA, bool releaseB);
extern void FUN_14064ad60(void* member);
extern void FUN_14064ac70(void* member);

// src: reasoned name (exit-time destructor of the global at 0x146723810: clears it, then its members in reverse)
void DestroyGlobal146723810()
{
    FUN_141ccd6b0(DAT_146723810, true, true);
    FUN_14064ad60(DAT_146723928);
    FUN_14064ad60(DAT_1467238e8);
    FUN_14064ad60(DAT_1467238a8);
    FUN_14064ac70(DAT_146723870);
}
}   // namespace f4m_142c09bf0

// @f4 0x142c09c40
namespace f4m_142c09c40 {
struct RefObject_142c09c40
{
    virtual ~RefObject_142c09c40();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09c40* DAT_1467232f8;

void FUN_142c09c40()
{
    RefObject_142c09c40* object = DAT_1467232f8;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09c40

// @f4 0x142c09c60
namespace f4m_142c09c60 {
struct RefObject_142c09c60
{
    virtual ~RefObject_142c09c60();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09c60* DAT_146723368;

void FUN_142c09c60()
{
    RefObject_142c09c60* object = DAT_146723368;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09c60

// @f4 0x142c09c80
namespace f4m_142c09c80 {
struct RefObject_142c09c80
{
    virtual ~RefObject_142c09c80();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09c80* DAT_146723358;

void FUN_142c09c80()
{
    RefObject_142c09c80* object = DAT_146723358;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09c80

// @f4 0x142c09ca0
namespace f4m_142c09ca0 {
struct RefObject_142c09ca0
{
    virtual ~RefObject_142c09ca0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09ca0* DAT_146723350;

void FUN_142c09ca0()
{
    RefObject_142c09ca0* object = DAT_146723350;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09ca0

// @f4 0x142c09cc0
namespace f4m_142c09cc0 {
struct RefObject_142c09cc0
{
    virtual ~RefObject_142c09cc0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09cc0* DAT_146723370;

void FUN_142c09cc0()
{
    RefObject_142c09cc0* object = DAT_146723370;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09cc0

// @f4 0x142c09ce0
namespace f4m_142c09ce0 {
struct RefObject_142c09ce0
{
    virtual ~RefObject_142c09ce0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09ce0* DAT_146723360;

void FUN_142c09ce0()
{
    RefObject_142c09ce0* object = DAT_146723360;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09ce0

// @f4 0x142c09d00
namespace f4m_142c09d00 {
struct RefObject_142c09d00
{
    virtual ~RefObject_142c09d00();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09d00* DAT_146723378;

void FUN_142c09d00()
{
    RefObject_142c09d00* object = DAT_146723378;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09d00

// @f4 0x142c09d20
namespace f4m_142c09d20 {
struct RefObject_142c09d20
{
    virtual ~RefObject_142c09d20();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09d20* DAT_1467232f0;

void FUN_142c09d20()
{
    RefObject_142c09d20* object = DAT_1467232f0;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09d20

// @f4 0x142c09d40
namespace f4m_142c09d40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c09d40()
{
}
}   // namespace f4m_142c09d40

// @f4 0x142c09da0
namespace f4m_142c09da0 {
struct RefObject_142c09da0
{
    virtual ~RefObject_142c09da0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09da0* DAT_146723a10;

void FUN_142c09da0()
{
    RefObject_142c09da0* object = DAT_146723a10;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09da0

// @f4 0x142c09e10
namespace f4m_142c09e10 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_146723a80;
void FUN_142861a60(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142c09e10()
{
    if (DAT_146723a80.heap.data) {
        FUN_142861a60(&DAT_146723a80, 0, DAT_146723a80.base.size);
        DAT_146723a80.heap.Deallocate();
        DAT_146723a80.base.size = 0;
    }
    FUN_141b10fc0(&DAT_146723a80.base);
    FUN_141b11250(&DAT_146723a80.heap);
}
}   // namespace f4m_142c09e10

// @f4 0x142c09e70
namespace f4m_142c09e70 {
extern int DAT_146723b58;
extern int DAT_146723b70;
extern void* DAT_146723b48;
extern void* DAT_146723b60;
extern void* DAT_146723b78;
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);
void* FUN_142861a70(void*, int, int);
void* FUN_142861a80(void*, int, int);

void FUN_142c09e70()
{
    CloseHandle(DAT_146723b78);
    if (DAT_146723b60 != 0)
    {
        FUN_142861a80(&DAT_146723b60, 0, DAT_146723b70);
        FUN_141b111f0(&DAT_146723b60);
        DAT_146723b70 = 0;
    }
    FUN_141b10fc0(&DAT_146723b70);
    FUN_141b11250(&DAT_146723b60);
    if (DAT_146723b48 != 0)
    {
        FUN_142861a70(&DAT_146723b48, 0, DAT_146723b58);
        FUN_141b111f0(&DAT_146723b48);
        DAT_146723b58 = 0;
    }
    FUN_141b10fc0(&DAT_146723b58);
    FUN_141b11250(&DAT_146723b48);
}
}   // namespace f4m_142c09e70

// @f4 0x142c09fd0
namespace f4m_142c09fd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146723a58;
void FUN_141b41e60(void *object);

void FUN_142c09fd0() { FUN_141b41e60(&DAT_146723a58); }
}   // namespace f4m_142c09fd0

// @f4 0x142c09fe0
namespace f4m_142c09fe0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_146723a68;
void FUN_142861a90(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142c09fe0()
{
    if (DAT_146723a68.heap.data) {
        FUN_142861a90(&DAT_146723a68, 0, DAT_146723a68.base.size);
        DAT_146723a68.heap.Deallocate();
        DAT_146723a68.base.size = 0;
    }
    FUN_141b10fc0(&DAT_146723a68.base);
    FUN_141b11250(&DAT_146723a68.heap);
}
}   // namespace f4m_142c09fe0
