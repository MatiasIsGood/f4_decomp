// src/f4staging/f4blk_142bf0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSTArray.h"

// @f4 0x142bf0260
namespace f4m_142bf0260 {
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
void FUN_142bf0260()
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
}   // namespace f4m_142bf0260

// @f4 0x142bf0300
namespace f4m_142bf0300 {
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
extern void* DAT_1438054f8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fCameraCasterMinTargetHeight:Camera" (the key of the setting at DAT_1438054f8)
void DestroyINISetting_fCameraCasterMinTargetHeight_Camera()
{
	DAT_1438054f8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438054f8));
	FUN_141c91ef0(&DAT_1438054f8);
}
}   // namespace f4m_142bf0300

// @f4 0x142bf0380
namespace f4m_142bf0380 {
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
void DestroyNiPtrArray_142bf0380() {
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
}   // namespace f4m_142bf0380

// @f4 0x142bf03e0
namespace f4m_142bf03e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf03e0()
{
}
}   // namespace f4m_142bf03e0

// @f4 0x142bf03f0
namespace f4m_142bf03f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf03f0()
{
}
}   // namespace f4m_142bf03f0

// @f4 0x142bf0400
namespace f4m_142bf0400 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf0400()
{
}
}   // namespace f4m_142bf0400

// @f4 0x142bf0410
namespace f4m_142bf0410 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf0410()
{
}
}   // namespace f4m_142bf0410

// @f4 0x142bf0420
namespace f4m_142bf0420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf0420()
{
}
}   // namespace f4m_142bf0420

// @f4 0x142bf0430
namespace f4m_142bf0430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf0430()
{
}
}   // namespace f4m_142bf0430

// @f4 0x142bf0440
namespace f4m_142bf0440 {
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
extern NiPointer<ReferenceObject> DAT_145adb1d8;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void FUN_142bf0440()
{
    DAT_145adb1d8.~NiPointer<ReferenceObject>();
}
}   // namespace f4m_142bf0440

// @f4 0x142bf0470
namespace f4m_142bf0470 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145adb1c8;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142bf0470()
{
    void* rbx = DAT_145adb1c8;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
        DAT_145adb1c8 = 0;
    }
}
}   // namespace f4m_142bf0470

// @f4 0x142bf04d0
namespace f4m_142bf04d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb2d0;
void FUN_141b41e60(void *object);

void FUN_142bf04d0() { FUN_141b41e60(&DAT_145adb2d0); }
}   // namespace f4m_142bf04d0

// @f4 0x142bf04e0
namespace f4m_142bf04e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb2e0;
void FUN_141b41e60(void *object);

void FUN_142bf04e0() { FUN_141b41e60(&DAT_145adb2e0); }
}   // namespace f4m_142bf04e0

// @f4 0x142bf08f0
namespace f4m_142bf08f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb2f0;
void FUN_141259e30(void *object);

void FUN_142bf08f0() { FUN_141259e30(&DAT_145adb2f0); }
}   // namespace f4m_142bf08f0

// @f4 0x142bf0900
namespace f4m_142bf0900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb228;
void FUN_141b41e60(void *object);

void FUN_142bf0900() { FUN_141b41e60(&DAT_145adb228); }
}   // namespace f4m_142bf0900

// @f4 0x142bf0910
namespace f4m_142bf0910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb230;
void FUN_141b41e60(void *object);

void FUN_142bf0910() { FUN_141b41e60(&DAT_145adb230); }
}   // namespace f4m_142bf0910

// @f4 0x142bf0920
namespace f4m_142bf0920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb220;
void FUN_141b41e60(void *object);

void FUN_142bf0920() { FUN_141b41e60(&DAT_145adb220); }
}   // namespace f4m_142bf0920

// @f4 0x142bf0930
namespace f4m_142bf0930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb240;
void FUN_141b41e60(void *object);

void FUN_142bf0930() { FUN_141b41e60(&DAT_145adb240); }
}   // namespace f4m_142bf0930

// @f4 0x142bf0940
namespace f4m_142bf0940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb238;
void FUN_141b41e60(void *object);

void FUN_142bf0940() { FUN_141b41e60(&DAT_145adb238); }
}   // namespace f4m_142bf0940

// @f4 0x142bf0950
namespace f4m_142bf0950 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145adb488;
void FUN_140029990(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bf0950()
{
    if (DAT_145adb488.heap.data) {
        FUN_140029990(&DAT_145adb488, 0, DAT_145adb488.base.size);
        DAT_145adb488.heap.Deallocate();
        DAT_145adb488.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145adb488.base);
    FUN_141b11250(&DAT_145adb488.heap);
}
}   // namespace f4m_142bf0950

// @f4 0x142bf09b0
namespace f4m_142bf09b0 {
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
void FUN_142bf09b0()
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
}   // namespace f4m_142bf09b0

// @f4 0x142bf0a70
namespace f4m_142bf0a70 {
struct Form
{
    void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct ScriptHeader
{
    uint32_t variableCount;
    uint32_t referenceCount;
    uint32_t bytecodeSize;
    uint32_t lastId;
    bool questScript;
    bool magicEffectScript;
    bool compiled;
};
struct ScriptList
{
    void* value;
    ScriptList* next;
};
struct Script : Form
{
    ScriptHeader header;
    char* source;
    uint8_t* bytecode;
    float profilerTimer;
    float questDelay;
    float elapsedSeconds;
    void* quest;
    ScriptList references;
    ScriptList variables;
};

struct ScriptPair
{
    Script first;
    Script second;
};

extern ScriptPair* DAT_145adb4b0;
extern uint32_t DAT_145adb4c0;
void FUN_1404e16f0(Script* script);
void FUN_141b111f0(ScriptPair** data);
void FUN_141b10fc0(uint32_t* count);
void FUN_141b11250(ScriptPair** data);

void FUN_142bf0a70()
{
    if (ScriptPair* pair = DAT_145adb4b0)
    {
        uint32_t count = DAT_145adb4c0;
        if (count)
        {
            size_t remaining = count;
            do
            {
                FUN_1404e16f0(&pair->second);
                FUN_1404e16f0(&pair->first);
                ++pair;
            } while (--remaining);
        }
        FUN_141b111f0(&DAT_145adb4b0);
        DAT_145adb4c0 = 0;
    }
    FUN_141b10fc0(&DAT_145adb4c0);
    return FUN_141b11250(&DAT_145adb4b0);
}
}   // namespace f4m_142bf0a70

// @f4 0x142bf0af0
namespace f4m_142bf0af0 {
struct RefObject_142bf0af0
{
    virtual ~RefObject_142bf0af0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bf0af0* DAT_145adb4a0;

void FUN_142bf0af0()
{
    RefObject_142bf0af0* object = DAT_145adb4a0;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bf0af0

// @f4 0x142bf0b10
namespace f4m_142bf0b10 {
extern BSTArrayHeapAllocator DAT_145adb468;
extern BSTArrayBase DAT_145adb478;
void FUN_141261860(void* item);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145adb468: its items (FUN_141261860), its block, then the base and allocator.
void FUN_142bf0b10()
{
    char* item = static_cast<char*>(DAT_145adb468.data);
    if (item) {
        uint32_t count = DAT_145adb478.size;
        if (count) {
            size_t n = count;
            do {
                FUN_141261860(item);
                item += 0x30;
            } while (--n);
        }
        DAT_145adb468.Deallocate();
        DAT_145adb478.size = 0;
    }
    FUN_141b10fc0(&DAT_145adb478);
    FUN_141b11250(&DAT_145adb468);
}
}   // namespace f4m_142bf0b10

// @f4 0x142bf0b80
namespace f4m_142bf0b80 {
// `dynamic atexit destructor for 'ConsoleMacroArray'`  // src: PDB 1.10.155

extern unsigned __int64 DAT_145adb450; // ConsoleMacroArray data buffer
extern unsigned DAT_145adb460;         // ConsoleMacroArray element count

void FUN_141261930(void* element);                    // ~ConsoleMacro
void FUN_141b111f0(BSTArrayHeapAllocator* allocator); // Deallocate
void FUN_141b10fc0(BSTArrayBase* base);               // ~BSTArrayBase
void FUN_141b11250(BSTArrayHeapAllocator* allocator); // ~BSTArrayHeapAllocator

void FUN_142bf0b80()
{
    unsigned char (*pBuffer)[0x30] = (unsigned char (*)[0x30])DAT_145adb450; // src: PDB 1.10.155
    if (pBuffer != nullptr) {
        unsigned count = DAT_145adb460;
        if (count != 0) {
            __int64 remaining = count;
            do {
                FUN_141261930(pBuffer++);
                --remaining;
            } while (remaining != 0);
        }
        FUN_141b111f0((BSTArrayHeapAllocator*)&DAT_145adb450);
        DAT_145adb460 = 0;
    }
    FUN_141b10fc0((BSTArrayBase*)&DAT_145adb460);
    FUN_141b11250((BSTArrayHeapAllocator*)&DAT_145adb450);
}
}   // namespace f4m_142bf0b80

// @f4 0x142bf0bf0
namespace f4m_142bf0bf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb4f0;
void FUN_141b41e60(void *object);

void FUN_142bf0bf0() { FUN_141b41e60(&DAT_145adb4f0); }
}   // namespace f4m_142bf0bf0

// @f4 0x142bf0c00
namespace f4m_142bf0c00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adb500;
void FUN_141b41e60(void *object);

void FUN_142bf0c00() { FUN_141b41e60(&DAT_145adb500); }
}   // namespace f4m_142bf0c00

// @f4 0x142bf0c10
namespace f4m_142bf0c10 {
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
extern void* DAT_1438058d8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bUseConsoleHotkeys:Menu" (the key of the setting at DAT_1438058d8)
void DestroyINISetting_bUseConsoleHotkeys_Menu()
{
	DAT_1438058d8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438058d8));
	FUN_141c91ef0(&DAT_1438058d8);
}
}   // namespace f4m_142bf0c10

// @f4 0x142bf0c50
namespace f4m_142bf0c50 {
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
extern void* DAT_143805860;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "iConsoleHistoryCharBufferSize:Menu" (the key of the setting at DAT_143805860)
void DestroyINISetting_iConsoleHistoryCharBufferSize_Menu()
{
	DAT_143805860 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143805860));
	FUN_141c91ef0(&DAT_143805860);
}
}   // namespace f4m_142bf0c50

// @f4 0x142bf0c90
namespace f4m_142bf0c90 {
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
extern void* DAT_143805878;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "iConsoleSelectedRefColor:Menu" (the key of the setting at DAT_143805878)
void DestroyINISetting_iConsoleSelectedRefColor_Menu()
{
	DAT_143805878 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143805878));
	FUN_141c91ef0(&DAT_143805878);
}
}   // namespace f4m_142bf0c90

// @f4 0x142bf0cd0
namespace f4m_142bf0cd0 {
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
extern void* DAT_143805800;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "iConsoleSizeScreenPercent:Menu" (the key of the setting at DAT_143805800)
void DestroyINISetting_iConsoleSizeScreenPercent_Menu()
{
	DAT_143805800 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143805800));
	FUN_141c91ef0(&DAT_143805800);
}
}   // namespace f4m_142bf0cd0

// @f4 0x142bf0d10
namespace f4m_142bf0d10 {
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
extern void* DAT_143805830;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "iConsoleTextSize:Menu" (the key of the setting at DAT_143805830)
void DestroyINISetting_iConsoleTextSize_Menu()
{
	DAT_143805830 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143805830));
	FUN_141c91ef0(&DAT_143805830);
}
}   // namespace f4m_142bf0d10

// @f4 0x142bf0d50
namespace f4m_142bf0d50 {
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

extern SettingT<INISettingCollection> DAT_143805848;

// Exit-time destructor of one INI setting; its name is not known yet.
void FUN_142bf0d50()
{
    DAT_143805848.~SettingT();
}
}   // namespace f4m_142bf0d50

// @f4 0x142bf0d90
namespace f4m_142bf0d90 {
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
extern void* DAT_143805818;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "rConsoleTextColor:Menu" (the key of the setting at DAT_143805818)
void DestroyINISetting_rConsoleTextColor_Menu()
{
	DAT_143805818 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143805818));
	FUN_141c91ef0(&DAT_143805818);
}
}   // namespace f4m_142bf0d90

// @f4 0x142bf0dd0
namespace f4m_142bf0dd0 {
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
extern void* DAT_1438058a8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "sConsoleDefaultINI:Menu" (the key of the setting at DAT_1438058a8)
void DestroyINISetting_sConsoleDefaultINI_Menu()
{
	DAT_1438058a8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438058a8));
	FUN_141c91ef0(&DAT_1438058a8);
}
}   // namespace f4m_142bf0dd0

// @f4 0x142bf0e10
namespace f4m_142bf0e10 {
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
extern void* DAT_143805890;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "sConsoleINI:Menu" (the key of the setting at DAT_143805890)
void DestroyINISetting_sConsoleINI_Menu()
{
	DAT_143805890 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143805890));
	FUN_141c91ef0(&DAT_143805890);
}
}   // namespace f4m_142bf0e10

// @f4 0x142bf0e50
namespace f4m_142bf0e50 {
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
extern void* DAT_1438058c0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "sConsoleNetworkPath:Menu" (the key of the setting at DAT_1438058c0)
void DestroyINISetting_sConsoleNetworkPath_Menu()
{
	DAT_1438058c0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438058c0));
	FUN_141c91ef0(&DAT_1438058c0);
}
}   // namespace f4m_142bf0e50

// @f4 0x142bf0e90
namespace f4m_142bf0e90 {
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
void DestroyNiPtrArray_142bf0e90() {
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
}   // namespace f4m_142bf0e90

// @f4 0x142bf0ef0
namespace f4m_142bf0ef0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf0ef0()
{
}
}   // namespace f4m_142bf0ef0

// @f4 0x142bf0f00
namespace f4m_142bf0f00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf0f00()
{
}
}   // namespace f4m_142bf0f00

// @f4 0x142bf0f10
namespace f4m_142bf0f10 {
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
void DestroyNiPtrArray_142bf0f10() {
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
}   // namespace f4m_142bf0f10

// @f4 0x142bf0fd0
namespace f4m_142bf0fd0 {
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
extern void* DAT_143805cb0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fPackratRatio:Interface" (the key of the setting at DAT_143805cb0)
void DestroyINISetting_fPackratRatio_Interface()
{
	DAT_143805cb0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143805cb0));
	FUN_141c91ef0(&DAT_143805cb0);
}
}   // namespace f4m_142bf0fd0
