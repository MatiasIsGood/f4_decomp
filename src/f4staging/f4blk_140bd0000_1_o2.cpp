// src/f4staging/f4blk_140bd0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <wchar.h>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x140bd1000
namespace f4m_140bd1000 {
void FUN_141b42770(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140bd1000(char* arg0, char* arg1)
{
    FUN_141b42770(arg0);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x8));
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = value2;
    uint8_t value3 = *reinterpret_cast<uint8_t*>((arg1 + 0xC));
    *reinterpret_cast<uint8_t*>((arg0 + 0xC)) = value3;
    return arg0;
}
}   // namespace f4m_140bd1000

// @f4 0x140bd1030
namespace f4m_140bd1030 {
struct FixedString
{
    const void* entry;
};

struct NamedEntry
{
    FixedString name;
    uint32_t index;
    bool initialized;
};

FixedString* FUN_141b42770(FixedString* destination, const FixedString& source);

NamedEntry* FUN_140bd1030(NamedEntry* entry, const FixedString& name, uint32_t index)
{
    FUN_141b42770(&entry->name, name);
    entry->index = index;
    entry->initialized = false;
    return entry;
}
}   // namespace f4m_140bd1030

// @f4 0x140bd10a0
namespace f4m_140bd10a0 {
struct BGSTerminal;  // BGSTerminal
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSTerminal*, BSTArrayHeapAllocator>
struct BGSTerminalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140bd10a0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSTerminalPtrArray::FUN_140bd10a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140bd10a0

// @f4 0x140bd10e0
namespace f4m_140bd10e0 {
struct TerminalMenu_ListItem;  // TerminalMenu::ListItem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TerminalMenu::ListItem, BSTArrayHeapAllocator>
struct TerminalMenu_ListItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140bd10e0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TerminalMenu_ListItemArray::FUN_140bd10e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140bd10e0

// @f4 0x140bd1120
namespace f4m_140bd1120 {
extern void FUN_141b427e0(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_140bd1120(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_141b427e0(data);
                data += 0x10;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_140bd1120

// @f4 0x140bd1190
namespace f4m_140bd1190 {
extern void FUN_141b427e0(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_140bd1190(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_141b427e0(data);
                data += 0x8;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_140bd1190

// @f4 0x140bd1200
namespace f4m_140bd1200 {
void FUN_140bd2280(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_140bd1200(void* apArg1)
{
    FUN_140bd2280(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_140bd1200

// @f4 0x140bd1390
namespace f4m_140bd1390 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_140bd2d10(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_140bd1390(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_140bd2d10(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140bd1390

// @f4 0x140bd14b0
namespace f4m_140bd14b0 {
extern void* DAT_142d26d30[];
void FUN_140434490(void* apThis);
void FUN_140434360(void* apThis);

void FUN_140bd14b0(void** apThis)
{
	*apThis = DAT_142d26d30;
	FUN_140434490(apThis);
	FUN_140434360(apThis);
}
}   // namespace f4m_140bd14b0

// @f4 0x140bd1510
namespace f4m_140bd1510 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" void* DAT_142c632f8[];
extern "C" void FUN_141b10fc0(void* p);
extern "C" void FUN_141b11250(void* p);

struct _140bb4e30_Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t pad14;

    void Clear() {
        if (alloc.data) {
            alloc.Deallocate();
            base.size = 0;
        }
    }
};

struct _140bb4e30_ExtraObj_140bd1510 {
    void* vtbl;
    uint64_t pad08[1];
    _140bb4e30_Arr arr;

    // Releases array storage and restores the base vtable.
    // src: reasoned name
    ~_140bb4e30_ExtraObj_140bd1510();
};

_140bb4e30_ExtraObj_140bd1510::~_140bb4e30_ExtraObj_140bd1510() {
    arr.Clear();
    FUN_141b10fc0(&arr.base);
    FUN_141b11250(&arr.alloc);
    vtbl = DAT_142c632f8;
}
}   // namespace f4m_140bd1510

// @f4 0x140bd1580
namespace f4m_140bd1580 {
struct BSFixedStringCS
{
    void* value;
};

void FUN_141b427e0(BSFixedStringCS*);
void FUN_141b111f0(void*);
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);

struct WordBucketData
{
    BSFixedStringCS* data;
    uint8_t pad08[8];
    uint32_t size;
};

namespace HackingGame
{
    class WordBucket
    {
    public:
        uint64_t uiID;
        WordBucketData DataA;
        ~WordBucket();
    };
}

// src: PC_PDB_2019 0x140bd1580
HackingGame::WordBucket::~WordBucket()
{
    WordBucketData* data = &DataA;
    BSFixedStringCS* item = data->data;
    if (item != 0)
    {
        uint32_t count = data->size;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                FUN_141b427e0(item);
                ++item;
                --remaining;
            } while (remaining != 0);
        }
        FUN_141b111f0(data);
        data->size = 0;
    }
    FUN_141b10fc0(&data->size);
    FUN_141b11250(data);
}
}   // namespace f4m_140bd1580

// @f4 0x140bd1610
namespace f4m_140bd1610 {
void FUN_141b42850(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140bd1610(char* arg0, char* arg1)
{
    FUN_141b42850(arg0);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x8));
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = value2;
    uint8_t value3 = *reinterpret_cast<uint8_t*>((arg1 + 0xC));
    *reinterpret_cast<uint8_t*>((arg0 + 0xC)) = value3;
    return arg0;
}
}   // namespace f4m_140bd1610

// @f4 0x140bd1780
namespace f4m_140bd1780 {
class PinnedArrayAllocator;
void FUN_140bce770(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_140bd1780();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_140bd1780()
{
    FUN_140bce770(allocator);
}
}   // namespace f4m_140bd1780

// @f4 0x140bd1790
namespace f4m_140bd1790 {
// TerminalMenuUtils::HolotapeSelectionCallback is the terminal's holotape list callback.
// src: RTTI (class and vtable); the method name is reasoned from what the callback does.
namespace TerminalMenuUtils {

class HolotapeSelectionCallback {
public:
    // Reports the holotape chosen at `index` from the menu's selection table.
    void HandleHolotapeSelection(signed char index);

    uint32_t unk00[4];      // 0x00
    int32_t* selections;    // 0x10
    uint32_t unk18[2];      // 0x18
    uint32_t count;         // 0x20
};

}

// Returns the terminal menu that holotape selection messages are sent to.
void* FUN_14204c570();

// Queues one UI message of the given type, carrying one integer value.
void FUN_14204f590(void* target, uint32_t type, int32_t value);

void TerminalMenuUtils::HolotapeSelectionCallback::HandleHolotapeSelection(signed char index)
{
    uint32_t slot = (uint32_t)index;
    if (slot >= this->count)
        return;
    int32_t* selections = this->selections;
    FUN_14204f590(FUN_14204c570(), 6, selections[slot]);
}
}   // namespace f4m_140bd1790

// @f4 0x140bd17e0
namespace f4m_140bd17e0 {
void FUN_140bd3170();
extern char* DAT_145b5b6d8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140bd17e0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value1 != 0) {
        char* value2 = DAT_145b5b6d8;
        if (value2 < value1) {
            FUN_140bd3170();
        }
        return;
    }
    FUN_140bd3170();
}
}   // namespace f4m_140bd17e0

// @f4 0x140bd1800
namespace f4m_140bd1800 {
void FUN_140bd1820(void* apThis);

void* FUN_140bd1800(void* apThis)
{
	FUN_140bd1820(apThis);
	return apThis;
}
}   // namespace f4m_140bd1800

// @f4 0x140bd1820
namespace f4m_140bd1820 {
extern "C" {
bool __fastcall FUN_140bd31f0(void* self, const char* str, size_t minSize);
}

struct BSStringT_140bd1820 {
    uint8_t kBuf[0x18];
    char* pData;
    uint16_t usLen;
    uint16_t usMax;

    uint32_t Length() const {
        if (usLen == 0xffff) {
            return static_cast<uint32_t>(strlen(pData));
        }
        return usLen;
    }

    BSStringT_140bd1820& Append(const char* apStr);
};

// Appends a null-terminated string to a BSStringT buffer, resizing if necessary.
// src: PC_PDB_2019 0x140bd1820
BSStringT_140bd1820& BSStringT_140bd1820::Append(const char* apStr) {
    if (apStr) {
        size_t addLen = strlen(apStr);
        size_t newLen = static_cast<size_t>(Length()) + addLen;
        size_t maxLen = usMax;
        if (newLen >= maxLen) {
            FUN_140bd31f0(this, pData, newLen);
            maxLen = usMax;
            size_t cap = maxLen - 1;
            newLen = (newLen < cap) ? newLen : cap;
            addLen = newLen - Length();
        }
        if (pData) {
            uint32_t curLen = Length();
            size_t remain = maxLen - curLen;
            char* dst = pData + curLen;
            size_t dstSize = (remain < addLen) ? remain : addLen;
            if (apStr + addLen > dst && pData + dstSize > apStr) {
                memmove_s(dst, dstSize, apStr, addLen);
            } else {
                memcpy_s(dst, dstSize, apStr, addLen);
            }
            pData[newLen] = 0;
            usLen = static_cast<uint16_t>(newLen <= 0xffff ? newLen : 0xffff);
        } else {
            FUN_140bd31f0(this, apStr, 0);
        }
    }
    return *this;
}
}   // namespace f4m_140bd1820

// @f4 0x140bd19b0
namespace f4m_140bd19b0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_140bd19b0(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140bd19b0

// @f4 0x140bd1a00
namespace f4m_140bd1a00 {
void FUN_140434490(void* object);
extern const void* const DAT_142d26d30[];
void FUN_140434360(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteEventCallbackFactoryOfTerminalRunResultsCallback; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteEventCallbackFactoryOfTerminalRunResultsCallback(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d26d30;
    FUN_140434490(object);
    FUN_140434360(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140bd1a00

// @f4 0x140bd1a70
namespace f4m_140bd1a70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c51f90[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140bd1a70(void** self, uint32_t flags) {
    *self = DAT_142c51f90;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140bd1a70

// @f4 0x140bd1ac0
namespace f4m_140bd1ac0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    int m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c632f8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*, int);
void* FUN_141b11250(void*);

Object* FUN_140bd1ac0(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        FUN_141b111f0(&apArg1->m10, apArg2);
        apArg1->m20 = 0;
    }
    FUN_141b10fc0(&apArg1->m20);
    FUN_141b11250(&apArg1->m10);
    apArg1->m0 = DAT_142c632f8;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140bd1ac0

// @f4 0x140bd1b50
namespace f4m_140bd1b50 {
extern "C" void FUN_140bc70c0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_140bd1b50(unsigned int flag);
};

void *ObjectStub::FUN_140bd1b50(unsigned int flag)
{
    FUN_140bc70c0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140bd1b50

// @f4 0x140bd1b90
namespace f4m_140bd1b90 {
extern "C" void FUN_140b325a0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_140bd1b90(unsigned int flag);
};

void *ObjectStub::FUN_140bd1b90(unsigned int flag)
{
    FUN_140b325a0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140bd1b90

// @f4 0x140bd1bd0
namespace f4m_140bd1bd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class TerminalRunResultsCallback;

void FUN_1404340a0(TerminalRunResultsCallback* object);  // TerminalRunResultsCallback's destructor

// src: RTTI (slot 0 of TerminalRunResultsCallback's vtable, .?AVTerminalRunResultsCallback@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TerminalRunResultsCallback* object, unsigned int flags)
{
    FUN_1404340a0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140bd1bd0

// @f4 0x140bd1c30
namespace f4m_140bd1c30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140bd1580(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140bd1c30(void* apArg1, int apArg2)
{
    FUN_140bd1580(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140bd1c30

// @f4 0x140bd1c90
namespace f4m_140bd1c90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b427e0(void*, int);

void* FUN_140bd1c90(void* apArg1, int apArg2)
{
    FUN_141b427e0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140bd1c90

// @f4 0x140bd1d30
namespace f4m_140bd1d30 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140bd1d30(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140bd1d30

// @f4 0x140bd1d90
namespace f4m_140bd1d90 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern unsigned int FUN_141b10d80(void* pThis, void* pFunctor, unsigned int uiCapacity, unsigned int uiElementSize);
extern void FUN_141b42770(void* pDst, void* pSrc);

struct Elem_140bd1d90 {
    void* m_o00;
    unsigned int m_o08;
    unsigned char m_o0c;
};

struct Struct_140bd1d90 {
    Elem_140bd1d90* m_o00;
    unsigned int m_o08;
    unsigned int m_o0c;
    char m_o10[1];
};

struct Functor_140bd1d90 {
    void* vftable;
    void* m_o08;
};

unsigned int FUN_140bd1d90(Struct_140bd1d90* pThis, Elem_140bd1d90* pSrc) {
    Functor_140bd1d90 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_o08 = pThis;
    unsigned int idx = FUN_141b10d80(pThis->m_o10, &functor, pThis->m_o08, 0x10);
    functor.vftable = &DAT_142c496c8;
    Elem_140bd1d90* elem = pThis->m_o00 + idx;
    if (elem) {
        FUN_141b42770(elem, pSrc);
        elem->m_o08 = pSrc->m_o08;
        elem->m_o0c = pSrc->m_o0c;
    }
    return idx;
}
}   // namespace f4m_140bd1d90

// @f4 0x140bd1e20
namespace f4m_140bd1e20 {
extern "C" void* DAT_142c4a948;
extern "C" void* DAT_142c496c8;
extern "C" void FUN_141b42770(void* dst, void* src);

struct Cls_140bd1e20 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

extern "C" uint32_t FUN_140bd1e20(Cls_140bd1e20* self, void* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    functor.allocator = reinterpret_cast<BSTArrayHeapAllocator*>(self);
    *reinterpret_cast<void**>(&functor) = &DAT_142c4a948;
    uint32_t index = reinterpret_cast<BSTArrayBase*>(&self->size)->AddUninitialized(functor, self->capacity, 8);
    *reinterpret_cast<void**>(&functor) = &DAT_142c496c8;
    if (index != 0xFFFFFFFFU) {
        void* slot = reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(index) * 8;
        if (slot != nullptr) {
            FUN_141b42770(slot, item);
        }
    }
    return index;
}
}   // namespace f4m_140bd1e20

// @f4 0x140bd1ea0
namespace f4m_140bd1ea0 {
uint64_t FUN_140bd30d0();
uint64_t FUN_141b42770(uint64_t, uint64_t);

uint32_t FUN_140bd1ea0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_140bd30d0();
    if (callResult1 == 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        return (value2 - 1);
    }
    FUN_141b42770(callResult1, arg2);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    return (value3 - 1);
}
}   // namespace f4m_140bd1ea0

// @f4 0x140bd1ee0
namespace f4m_140bd1ee0 {
struct BGSTerminal;  // BGSTerminal

// BSTArray<BGSTerminal*, BSTArrayHeapAllocator>
struct BGSTerminalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSTerminalPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSTerminal*));
}
}   // namespace f4m_140bd1ee0

// @f4 0x140bd1f20
namespace f4m_140bd1f20 {
struct TerminalMenu_ListItem;  // TerminalMenu::ListItem

// BSTArray<TerminalMenu::ListItem, BSTArrayHeapAllocator>
struct TerminalMenu_ListItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TerminalMenu_ListItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(TerminalMenu::ListItem) */);
}
}   // namespace f4m_140bd1f20

// @f4 0x140bd1f60
namespace f4m_140bd1f60 {
struct HackingGame_WordMapping;  // HackingGame::WordMapping

// BSTArray<HackingGame::WordMapping, BSTArrayHeapAllocator>
struct HackingGame_WordMappingArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HackingGame_WordMappingArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(HackingGame::WordMapping) */);
}
}   // namespace f4m_140bd1f60

// @f4 0x140bd1fa0
namespace f4m_140bd1fa0 {
struct BSFixedStringCS;  // BSFixedStringCS

// BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>
struct BSFixedStringCSArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFixedStringCSArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSFixedStringCS) */);
}
}   // namespace f4m_140bd1fa0

// @f4 0x140bd1fe0
namespace f4m_140bd1fe0 {
struct HackingGame_WordBucket;  // HackingGame::WordBucket

// BSTArray<HackingGame::WordBucket, BSTArrayHeapAllocator>
struct HackingGame_WordBucketArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HackingGame_WordBucketArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(HackingGame::WordBucket) */);
}
}   // namespace f4m_140bd1fe0
