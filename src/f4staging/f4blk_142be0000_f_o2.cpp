// src/f4staging/f4blk_142be0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142bef010
namespace f4m_142bef010 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bef010()
{
}
}   // namespace f4m_142bef010

// @f4 0x142bef020
namespace f4m_142bef020 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bef020()
{
}
}   // namespace f4m_142bef020

// @f4 0x142bef030
namespace f4m_142bef030 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bef030()
{
}
}   // namespace f4m_142bef030

// @f4 0x142bef040
namespace f4m_142bef040 {
struct INISetting
{
    const void* dispatch;
    uint64_t value;
    const char* name;
};

struct INISettingCollection;
struct INISettingCollectionDispatch
{
    void (*destroy)(INISettingCollection* collection);
    bool (*add)(INISettingCollection* collection, INISetting* setting);
    bool (*remove)(INISettingCollection* collection, INISetting* setting);
};

struct INISettingCollection
{
    const INISettingCollectionDispatch* dispatch;
};

extern INISetting DAT_143804b10;
extern INISettingCollection* DAT_145edb528;
extern const char DAT_142c4a930[];

void FUN_140024120();
void FUN_141c91ef0(INISetting* setting);

void FUN_142bef040()
{
    DAT_143804b10.dispatch = DAT_142c4a930;
    FUN_140024120();
    INISettingCollection* collection = DAT_145edb528;
    collection->dispatch->remove(collection, &DAT_143804b10);
    return FUN_141c91ef0(&DAT_143804b10);
}
}   // namespace f4m_142bef040

// @f4 0x142bef140
namespace f4m_142bef140 {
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
extern void* DAT_143804a98;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fOverShoulderHorsePosZ:Camera" (the key of the setting at DAT_143804a98)
void DestroyINISetting_fOverShoulderHorsePosZ_Camera()
{
	DAT_143804a98 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143804a98));
	FUN_141c91ef0(&DAT_143804a98);
}
}   // namespace f4m_142bef140

// @f4 0x142bef240
namespace f4m_142bef240 {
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
void FUN_142bef240()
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
}   // namespace f4m_142bef240

// @f4 0x142bef2a0
namespace f4m_142bef2a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bef2a0()
{
}
}   // namespace f4m_142bef2a0

// @f4 0x142bef2b0
namespace f4m_142bef2b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bef2b0()
{
}
}   // namespace f4m_142bef2b0

// @f4 0x142bef2c0
namespace f4m_142bef2c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bef2c0()
{
}
}   // namespace f4m_142bef2c0

// @f4 0x142bef2d0
namespace f4m_142bef2d0 {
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
void FUN_142bef2d0()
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
}   // namespace f4m_142bef2d0

// @f4 0x142bef330
namespace f4m_142bef330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bef330()
{
}
}   // namespace f4m_142bef330

// @f4 0x142bef340
namespace f4m_142bef340 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bef340()
{
}
}   // namespace f4m_142bef340

// @f4 0x142bef350
namespace f4m_142bef350 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bef350()
{
}
}   // namespace f4m_142bef350

// @f4 0x142bef360
namespace f4m_142bef360 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bef360()
{
}
}   // namespace f4m_142bef360

// @f4 0x142bef370
namespace f4m_142bef370 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bef370()
{
}
}   // namespace f4m_142bef370

// @f4 0x142bef380
namespace f4m_142bef380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bef380()
{
}
}   // namespace f4m_142bef380

// @f4 0x142bef810
namespace f4m_142bef810 {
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
void DestroyNiPtrArray_142bef810() {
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
}   // namespace f4m_142bef810

// @f4 0x142bef870
namespace f4m_142bef870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bef870()
{
}
}   // namespace f4m_142bef870

// @f4 0x142bef880
namespace f4m_142bef880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bef880()
{
}
}   // namespace f4m_142bef880

// @f4 0x142bef890
namespace f4m_142bef890 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bef890()
{
}
}   // namespace f4m_142bef890

// @f4 0x142bef8a0
namespace f4m_142bef8a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bef8a0()
{
}
}   // namespace f4m_142bef8a0

// @f4 0x142bef8b0
namespace f4m_142bef8b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bef8b0()
{
}
}   // namespace f4m_142bef8b0

// @f4 0x142bef8c0
namespace f4m_142bef8c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bef8c0()
{
}
}   // namespace f4m_142bef8c0

// @f4 0x142bef950
namespace f4m_142bef950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb110;
void FUN_141b41e60(void *object);

void FUN_142bef950() { FUN_141b41e60(&DAT_145adb110); }
}   // namespace f4m_142bef950
