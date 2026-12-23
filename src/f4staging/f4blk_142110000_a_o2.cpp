// src/f4staging/f4blk_142110000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stdarg.h>

// @f4 0x14211a0b0
namespace f4m_14211a0b0 {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey DAT_143867680;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* FUN_1401dc240(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&DAT_143867680);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&DAT_143867680);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = node;
            best = ref;
        }
        if (key < *ref.key)
            node = node->left;
        else if (key > *ref.key)
            node = node->right;
    }
    return result;
}
}   // namespace f4m_14211a0b0

// @f4 0x14211a1e0
namespace f4m_14211a1e0 {
namespace BSResource {

struct ID {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;

    uint64_t FileID() const {
        return (static_cast<uint64_t>(ext) << 32) | file;
    }

    bool operator==(const ID& rhs) const {
        return (FileID() == rhs.FileID()) & (dir == rhs.dir);
    }
};

struct CacheEntry {
    ID id;
};

struct EntryCache {
    uint64_t reserved00;
    CacheEntry** entries;
    uint32_t capacity;

    CacheEntry** FUN_14211a1e0(const ID& arID, const CacheEntry* const apTombstone) const;
};

CacheEntry** EntryCache::FUN_14211a1e0(const ID& arID, const CacheEntry* const apTombstone) const
{
    CacheEntry** result = 0;
    uint32_t remaining = capacity;
    uint32_t mask = remaining - 1;
    uint32_t index = arID.file & mask;
    do {
        CacheEntry** slot = &entries[index];
        CacheEntry* entry = *slot;
        if (!entry) {
            if (!result) {
                result = slot;
            }
            remaining = 1;
        } else if (entry == apTombstone) {
            if (!result) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else if (entry->id == arID) {
            result = slot;
            remaining = 1;
        } else {
            index = (index * 5 + 1) & mask;
        }
    } while (--remaining != 0);
    return result;
}

}
}   // namespace f4m_14211a1e0

// @f4 0x14211a2a0
namespace f4m_14211a2a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct MemoryFile
{
    uint8_t unknown000[0x20];
    int currentPosition;
    int seekPosition;
};

int FUN_14211a2a0(MemoryFile* object, int offset, int origin)
{
    switch (origin)
    {
    case 0:
        object->seekPosition = offset;
        return offset;
    case 1:
        object->seekPosition += offset;
        break;
    case 2:
        object->seekPosition = object->currentPosition - offset;
        return object->seekPosition;
    }
    return object->seekPosition;
}
}   // namespace f4m_14211a2a0

// @f4 0x14211a2d0
namespace f4m_14211a2d0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(int, int);
};


void FUN_14211a2d0(Object* apArg1)
{
    apArg1->vf14(0, 0);
}
}   // namespace f4m_14211a2d0

// @f4 0x14211a2e0
namespace f4m_14211a2e0 {
struct FlagHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t uiFlags;   // 28
};

// Sets or clears bit 0 of the 64-bit flags at +0x28
void FUN_14211a2e0(FlagHolder* apObj, bool abSet) {
    if (abSet)
        apObj->uiFlags |= 1;
    else
        apObj->uiFlags &= ~static_cast<uint64_t>(1);
}
}   // namespace f4m_14211a2e0

// @f4 0x14211a2f0
namespace f4m_14211a2f0 {
struct Obj_14211a2f0
{
    char pad[16];
    __int64 f;
};

void FUN_14211a2f0(Obj_14211a2f0* p, __int64 v)
{
    p->f = v;
}
}   // namespace f4m_14211a2f0

// @f4 0x14211a300
namespace f4m_14211a300 {
// Object that keeps a reference-counted pointer at 0x18; the leading fields are not known yet.
class RefPtrHandle14257bd20 {
public:
    void FUN_14211a300(void* object);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Stores the object pointer without taking a reference.
void RefPtrHandle14257bd20::FUN_14211a300(void* object) {
    unk18 = object;
}
}   // namespace f4m_14211a300

// @f4 0x14211a310
namespace f4m_14211a310 {
// src: PC_PDB_2019 0x14211a310
// RightLeft helper: relink the parent's "other" side to the given child.
struct StreamRequest
{
    void* pLeft;   // 0x00
    void* pRight;  // 0x08
    void* pOther;  // 0x10
};

void FUN_14211a310(StreamRequest* apParent, StreamRequest* apChild)
{
    apParent->pOther = apChild;
}
}   // namespace f4m_14211a310

// @f4 0x14211a320
namespace f4m_14211a320 {
// src: PC_PDB_2019 0x14211a320
struct StreamRequest {
    uintptr_t unk00;
    uintptr_t unk08;
    uintptr_t unk10;
    uintptr_t unk18;
    uintptr_t unk20;
    uintptr_t parentAndFlag; // +0x28
};

void FUN_14211a320(StreamRequest* apReq, StreamRequest* apParent)
{
    apReq->parentAndFlag &= 1;
    apReq->parentAndFlag |= reinterpret_cast<uintptr_t>(apParent);
}
}   // namespace f4m_14211a320

// @f4 0x14211a330
namespace f4m_14211a330 {
// src: PC_PDB_2019 0x14211a330
//
// StreamRequest::SetPriority: the priority fills the high half of the request's
// 64-bit id/priority word, and the low half is set to all ones.

namespace ScaleformFile
{
struct FileData;
struct DBTraits;
}

namespace BSResource
{
template <class Traits>
class EntryDB
{
};

template <class Traits, class TDB>
struct EntryDBTraits
{
	struct CArgs
	{
	};
};

template <class T, class Args, class TDB>
class Entry
{
};

template <class T, int N>
class RHandleType
{
};

template <class T, int N>
class StreamerTraits
{
public:
	class StreamRequest
	{
	public:
		void SetPriority(unsigned int aPriority);

		unsigned __int64 m_priority;   // +0
	};
};
}

void BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs, BSResource::EntryDB<ScaleformFile::DBTraits> >, 2>, 2>::StreamRequest::SetPriority(unsigned int aPriority)
{
	m_priority = (m_priority & 0xFFFFFFFFull) | ((unsigned __int64)aPriority << 32);
}
}   // namespace f4m_14211a330

// @f4 0x14211a350
namespace f4m_14211a350 {
// src: REASONED 0x14211a350
//
// Sets or clears bit 0 of the 64-bit word at +0x28 according to the argument.
// Nothing in the executable names the class or the flag, so both are named for
// what the code does.

class FlagWord
{
public:
	void SetFlag(bool a_bValue);

private:
	unsigned char      m_reserved[0x28];
	unsigned long long m_flags;        // +0x28
};

void FlagWord::SetFlag(bool a_bValue)
{
	if (a_bValue)
		m_flags &= ~1ull;
	else
		m_flags |= 1ull;
}
}   // namespace f4m_14211a350

// @f4 0x14211a360
namespace f4m_14211a360 {
// Object that keeps a reference-counted pointer at 0x18; the leading fields are not known yet.
class RefPtrHandle14257bd20 {
public:
    void FUN_14211a360(void* object);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Stores the object pointer without taking a reference.
void RefPtrHandle14257bd20::FUN_14211a360(void* object) {
    unk18 = object;
}
}   // namespace f4m_14211a360

// @f4 0x14211a370
namespace f4m_14211a370 {
struct Obj_14211a370
{
    __int64 f;
    void FUN_14211a370(__int64 v);
};

void Obj_14211a370::FUN_14211a370(__int64 v)
{
    f = v;
}
}   // namespace f4m_14211a370

// @f4 0x14211a380
namespace f4m_14211a380 {
struct Obj_14211a380
{
    char pad[32];
    __int64 f;
};

void FUN_14211a380(Obj_14211a380* p, __int64 v)
{
    p->f = v;
}
}   // namespace f4m_14211a380

// @f4 0x14211a390
namespace f4m_14211a390 {
struct Obj_14211a390
{
    char pad[16];
    __int64 f;
};

void FUN_14211a390(Obj_14211a390* p, __int64 v)
{
    p->f = v;
}
}   // namespace f4m_14211a390

// @f4 0x14211a3a0
namespace f4m_14211a3a0 {
// Object that keeps a reference-counted pointer at 0x18; the leading fields are not known yet.
class RefPtrHandle14257bd20 {
public:
    void FUN_14211a3a0(void* object);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Stores the object pointer without taking a reference.
void RefPtrHandle14257bd20::FUN_14211a3a0(void* object) {
    unk18 = object;
}
}   // namespace f4m_14211a3a0

// @f4 0x14211a3b0
namespace f4m_14211a3b0 {
struct BufferState_14211a3b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t capacity;   
    uint32_t size;       
};

uint32_t FUN_14211a3b0(BufferState_14211a3b0* state, uint32_t count)
{
    uint32_t size = state->size;
    uint32_t capacity = state->capacity;

    if ((int)(size + count) > (int)capacity)
        count = capacity - size;

    state->size = size + count;
    return count;
}
}   // namespace f4m_14211a3b0

// @f4 0x14211a3e0
namespace f4m_14211a3e0 {
// Empty stub: returns immediately without touching any state.
void FUN_14211a3e0() {
}
}   // namespace f4m_14211a3e0

// @f4 0x14211a3f0
namespace f4m_14211a3f0 {
struct StreamEntry
{
    uint8_t unknown000[0x30];
    StreamEntry** slot;
    uint64_t unknown038;
};

struct StreamSlotArray
{
    StreamEntry* slots[4];
    uint8_t unknown020[0x6f8];
    StreamEntry* sentinel;
    uint32_t count;
};

void FUN_14211a3f0(StreamSlotArray* object, StreamEntry* entry)
{
    uint32_t chosen = 4;
    uint32_t index = (uint32_t)(entry->unknown038 >> 4) & 3;
    uint32_t remaining = 4;
    while (chosen == 4 && remaining != 0)
    {
        StreamEntry* current = object->slots[index];
        if (current == NULL || current == object->sentinel)
            chosen = index;
        index = (index + 1) & 3;
        --remaining;
    }
    StreamEntry** slot = &object->slots[chosen];
    entry->slot = slot;
    *slot = entry;
    ++object->count;
}
}   // namespace f4m_14211a3f0

// @f4 0x14211a450
namespace f4m_14211a450 {
void FUN_14211a450(int64_t argument1,int64_t argument2)
{
  **(uint64_t **)(argument2 + 0x30) = *(uint64_t *)(argument1 + 0x718);
  *(uint64_t *)(argument2 + 0x30) = 0;
  *(int *)(argument1 + 0x720) = *(int *)(argument1 + 0x720) + -1;
  return;
}
}   // namespace f4m_14211a450

// @f4 0x14211a470
namespace f4m_14211a470 {
// src: PC_PDB_2019 0x14211a470
namespace Scaleform {
class MemoryFile {
public:
    virtual int Tell();
};
}

int Scaleform::MemoryFile::Tell()
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x24);
}
}   // namespace f4m_14211a470

// @f4 0x14211a480
namespace f4m_14211a480 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal_140198ac0 {
    volatile long raw;
};

bool FUN_14211a480(LockVal_140198ac0* lockVal, uint32_t* spinCount) {
    LockVal_140198ac0 desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal_140198ac0 expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*spinCount < 10000) {
            ++(*spinCount);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace f4m_14211a480

// @f4 0x14211a540
namespace f4m_14211a540 {
struct Object;

struct Object
{
    uint8_t pad0[0x710];
    void* m710; // +0x710
};

void* FUN_142115410(void*, void*);
void FUN_142119650(void*);

void FUN_14211a540(Object* apArg1, void* apArg2)
{
    if (apArg2 == apArg1->m710)
    {
        apArg1->m710 = FUN_142115410(apArg2, apArg2);
    }
    FUN_142119650(apArg2);
}
}   // namespace f4m_14211a540

// @f4 0x14211a5b0
namespace f4m_14211a5b0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_14211a5b0();
};

int BGSActionData::FUN_14211a5b0() {
    return 0;
}
}   // namespace f4m_14211a5b0

// @f4 0x14211a5c0
namespace f4m_14211a5c0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_14211a5c0();
};

int BGSActionData::FUN_14211a5c0() {
    return 0;
}
}   // namespace f4m_14211a5c0

// @f4 0x14211a970
namespace f4m_14211a970 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned __int64 DAT_146578a00;
extern unsigned DAT_1467347b4;
extern __declspec(thread) int DAT_146a8c9c0;

extern "C" void FUN_141b0f450(void* cbuffer, unsigned* fence);
extern "C" void* FUN_141b0efd0(void* pool, unsigned __int64 size, unsigned alignment, bool aligned);
extern "C" void* FUN_14211a5d0(void* memory);

struct AllocationTagScope {
    int saved;
    AllocationTagScope(int aTag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = aTag; }
    ~AllocationTagScope() { DAT_146a8c9c0 = saved; }
};

// src: PC_PDB_2019 0x14211a970
unsigned __int64 FUN_14211a970(bool abCreate)
{
    AllocationTagScope scope(7);
    unsigned __int64 result = DAT_146578a00;

    if (!result && abCreate)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

        void* memory = FUN_141b0efd0(DAT_1438cc980, 0x60, 0, false);
        if (memory)
        {
            result = reinterpret_cast<unsigned __int64>(FUN_14211a5d0(memory));
            DAT_146578a00 = result;
            return result;
        }

        DAT_146578a00 = 0;
        result = 0;
    }

    return result;
}
}   // namespace f4m_14211a970

// @f4 0x14211aa30
namespace f4m_14211aa30 {
class DispatchInterface14211aa30_18 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t DAT_146578a00;

void FUN_14211aa30()
{
    const uint64_t value1 = DAT_146578a00;
    if (value1 == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface14211aa30_18*>(value1)->Invoke(1);
    DAT_146578a00 = 0;
    return;
}
}   // namespace f4m_14211aa30

// @f4 0x14211aaa0
namespace f4m_14211aaa0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_14211aaa0
{
    explicit ScopedMemoryContext_14211aaa0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14211aaa0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class BSFixedString;

enum UI_MESSAGE_TYPE { UI_MESSAGE_TYPE_SHOW = 1, UI_MESSAGE_TYPE_HIDE = 3 };

class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& aMenuName, UI_MESSAGE_TYPE aType) throw();
};

namespace InterfaceStrings
{
    const BSFixedString& QDebugTextMenu() throw();
}

extern bool DAT_146578a08;
extern bool DAT_146578a09;
extern UIMessageQueue* DAT_1458d0ac8;

class DebugText
{
public:
    static DebugText* Instance(bool abCreate) throw();
    void DeleteAllDebugText() throw();
    static void ResetDebugMenu();
};

// src: PC_PDB_2019 0x14211aaa0
void DebugText::ResetDebugMenu()
{
    ScopedMemoryContext_14211aaa0 context(7);
    Instance(true)->DeleteAllDebugText();
    UI_MESSAGE_TYPE type;
    if (DAT_146578a08 || DAT_146578a09)
        type = UI_MESSAGE_TYPE_SHOW;
    else
        type = UI_MESSAGE_TYPE_HIDE;
    UIMessageQueue* queue = DAT_1458d0ac8;
    queue->AddMessage(InterfaceStrings::QDebugTextMenu(), type);
}
}   // namespace f4m_14211aaa0

// @f4 0x14211ab40
namespace f4m_14211ab40 {
// A refcounted object looked up once.
struct Object;

// A pair of floats produced by the lookup.
struct Float2
{
    float x;                  // 0x00
    float y;                  // 0x04
};

extern "C" void* DAT_1458de410;
extern "C" uint8_t DAT_14657c270;
extern "C" float DAT_146578a0c;

extern "C" void FUN_142110df0(void* manager, Object** out);
extern "C" void FUN_14210ecb0(Object* object);
extern "C" Float2* FUN_1422ec2a0(Object* object, Float2* out, const char* name, float value, void* extra);

// Looks the setting up once and caches it.
extern "C" float FUN_14211ab40()
{
    if (DAT_14657c270 == 0)
    {
        Object* object = 0;
        FUN_142110df0(DAT_1458de410, &object);
        Float2 result;
        FUN_1422ec2a0(object, &result, "Test", 0.0f, 0);
        DAT_14657c270 = 1;
        DAT_146578a0c = result.y;
        if (object != 0)
            FUN_14210ecb0(object);
    }
    return DAT_146578a0c;
}
}   // namespace f4m_14211ab40

// @f4 0x14211abc0
namespace f4m_14211abc0 {
extern char DAT_146578a08;
extern int DAT_143867c10;
extern int DAT_143867c28;
extern int DAT_146541f68;

class DebugText
{
public:
    virtual void Unk00();
    virtual void FUN_14211abc0();

    float FUN_14211ab40();

    char pad08[0x38];
    int cellSize;           // 0x40
    int columns[3];         // 0x44
    int field50;
    int field54;
    int field58;
};

void DebugText::FUN_14211abc0()
{
    cellSize = (int)FUN_14211ab40();
    for (int i = 0; i < 3; ++i)
        columns[i] = (DAT_146578a08 ? 4 : 1) * cellSize + DAT_143867c10;
    int height = DAT_146541f68 - DAT_143867c28;
    field54 = height;
    field50 = DAT_143867c28;
    field58 = ((height - DAT_143867c28) >> 1) + DAT_143867c28;
}
}   // namespace f4m_14211abc0

// @f4 0x14211ac70
namespace f4m_14211ac70 {
// Reasoned: adds count times the unit (0x40) to total i (0x44).
struct FUN_14211ac70_Object
{
    void FUN_14211ac70(int32_t index, int32_t count);

    uint8_t unk00[0x40];
    int32_t unit;      // 0x40
    int32_t totals[1]; // 0x44
};

void FUN_14211ac70_Object::FUN_14211ac70(int32_t index, int32_t count)
{
    totals[index] += unit * count;
}
}   // namespace f4m_14211ac70

// @f4 0x14211ac90
namespace f4m_14211ac90 {
struct Log_14211ac90
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void Print(void* channel, int a, int b, const char* format, va_list args, void* extra); // slot 5
};

// printf-style front end for slot 5.
void FUN_14211ac90(Log_14211ac90* log, void* channel, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    log->Print(channel, 0, 1, format, args, NULL);
}
}   // namespace f4m_14211ac90

// @f4 0x14211acd0
namespace f4m_14211acd0 {
struct FUN_14211acd0_object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028(uint64_t first, uint64_t second, uint64_t third, uint64_t fourth, uint64_t* source, uint64_t reserved);
};

void FUN_14211acd0(FUN_14211acd0_object* object, uint64_t first, uint64_t second, uint64_t third, uint64_t fourth, uint64_t source)
{
    object->unknown028(first, second, third, fourth, &source, 0);
}
}   // namespace f4m_14211acd0

// @f4 0x14211ad10
namespace f4m_14211ad10 {
extern "C" __declspec(dllimport) int __cdecl _vsnprintf(char* buffer, size_t count, const char* format, va_list arguments);

struct DebugText
{
    const int32_t* RowPositions() const
    {
        const size_t rowPositionsOffset = 0x44;
        return reinterpret_cast<const int32_t*>(
            reinterpret_cast<const uint8_t*>(this) + rowPositionsOffset);
    }

    void FUN_14211ad10(int32_t x, int32_t row, uint32_t color,
                       const char* format, va_list arguments, void* context);
};

void FUN_14211b2f0(DebugText* display, const char* text, float x, float y,
                   uint32_t color, int32_t font, float duration, uint32_t flags, void* context);

void DebugText::FUN_14211ad10(int32_t x, int32_t row, uint32_t color,
                             const char* format, va_list arguments, void* context)
{
    char buffer[256];
    _vsnprintf(buffer, sizeof(buffer), format, arguments);
    FUN_14211b2f0(this, buffer, static_cast<float>(x), static_cast<float>(RowPositions()[row]),
                  color, -1, -1.0f, 0, context);
}
}   // namespace f4m_14211ad10

// @f4 0x14211adc0
namespace f4m_14211adc0 {
class Object
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void Dispatch(void* a, void* b, uint64_t c, uint64_t* args, uint64_t extra);
    void FUN_14211adc0(void* a, void* b, uint64_t c, ...);
};

void Object::FUN_14211adc0(void* a, void* b, uint64_t c, ...)
{
    va_list ap;
    va_start(ap, c);
    Dispatch(a, b, c, (uint64_t*)ap, 0);
}
}   // namespace f4m_14211adc0

// @f4 0x14211adf0
namespace f4m_14211adf0 {
// src: the C runtime (msvcr110), declared here without the deprecation the CRT header attaches
extern "C" __declspec(dllimport) int __cdecl _vsnprintf(char* buffer, size_t count, const char* format, va_list args);

// src: RTTI (.?AVDebugText@@, an IDebugText); fields from this function
struct DebugTextView {
    uint8_t unk00[0x40];
    int lineHeight;   // 40
    int lineY[3];     // 44 the next line's position for each corner
    int lineX[3];     // 50
};

uint32_t FUN_14211b2f0(DebugTextView* text, const char* line, float x, float y, uint32_t color, int unk1, float duration,
                   int unk2, void* unk3);  // queues one line of debug text; returns its ID

// src: RTTI (slot 7 of DebugText's vtable); the function's name is not known. Formats the line,
// queues it at the corner's position, moves the corner down one line and returns the queued line's ID.
uint32_t FUN_14211adf0(DebugTextView* text, int corner, uint32_t color, const char* format, va_list args, void* extra)
{
    char line[256];
    _vsnprintf(line, sizeof(line), format, args);
    uint32_t id = FUN_14211b2f0(text, line, (float)text->lineX[corner], (float)text->lineY[corner], color, -1, -1.0f, 0, extra);
    text->lineY[corner] += text->lineHeight;
    return id;
}
}   // namespace f4m_14211adf0

// @f4 0x14211aea0
namespace f4m_14211aea0 {
class Object {
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028(void* context, int flag, int level, const char* format, va_list args, void* source);
};

void FUN_14211aea0(Object* object, void* context, void* source, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    object->unknown028(context, 0, 1, format, args, source);
    va_end(args);
}
}   // namespace f4m_14211aea0

// @f4 0x14211aee0
namespace f4m_14211aee0 {
struct Callback
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028(uint64_t firstValue, uint32_t thirdValue, uint32_t fourthValue, uint64_t fifthValue, uint64_t* context, uint64_t secondValue);
};

void FUN_14211aee0(Callback* object, uint64_t firstValue, uint64_t secondValue, uint32_t thirdValue, uint32_t fourthValue, uint64_t fifthValue, uint64_t contextValue)
{
    object->unknown028(firstValue, thirdValue, fourthValue, fifthValue, &contextValue, secondValue);
}
}   // namespace f4m_14211aee0

// @f4 0x14211af20
namespace f4m_14211af20 {
// The debug text object's vtable: slot 7 is the variadic formatter.
// src: RTTI (DebugText)
struct DebugTextVtbl {
    void* m_pad00[7];
    void (*slot7)(void* self, int iX, int iY, const char* pFormat,
                  va_list pArguments, int64_t iExtra);   // +0x38
};

// The debug text object.  src: RTTI (DebugText)
struct DebugText {
    DebugTextVtbl* m_pVTable;   // +0x00
};

// Formats text at a position and forwards the variadic arguments.
// src: RTTI (DebugText, virtual function slot 10)
//
// The function is variadic: `va_start` on the fifth named parameter makes the
// va_list point at the first stack argument (E+0x30), which is what the game
// stores as the callee's fifth argument.
void FUN_14211af20(DebugText* self, int64_t iExtra, int iX, int iY,
                   const char* pFormat, ...)
{
    va_list kArguments;
    va_start(kArguments, pFormat);

    self->m_pVTable->slot7(self, iX, iY, pFormat, kArguments, iExtra);

    va_end(kArguments);
}
}   // namespace f4m_14211af20

// @f4 0x14211af60
namespace f4m_14211af60 {
struct Object_14211af60
{
    uint32_t FUN_14211af60(int32_t index) const;

    uint8_t unk00[0x44];
    uint32_t values[1]; // 0x44
};

// Returns the value at the index.
uint32_t Object_14211af60::FUN_14211af60(int32_t index) const
{
    return values[index];
}
}   // namespace f4m_14211af60

// @f4 0x14211af70
namespace f4m_14211af70 {
struct Object_14211af70
{
    uint8_t unk00[0x40];
    uint32_t value; // 0x40
};

// Returns the 32-bit field at offset 0x40.
uint32_t FUN_14211af70(const Object_14211af70* object)
{
    return object->value;
}
}   // namespace f4m_14211af70

// @f4 0x14211af80
namespace f4m_14211af80 {
// src: PC_PDB_2019 0x14211af80
struct DebugText
{
    uint8_t unk00[0x40];
    int base;         // 0x40
    uint32_t starts[0x3];    // 0x44
    int widths[0x4];    // 0x50
    const char* GetText(int32_t index, int line, int32_t offset);
};

const char* FUN_14211b8e0(DebugText* self, float width, float offset, int64_t line);

const char* DebugText::GetText(int32_t index, int line, int32_t offset)
{
    float width = (float)this->widths[index];
    if (0 > offset)
        offset = this->starts[index] - (&this->base)[0];
    return FUN_14211b8e0(this, width, (float)offset, (uint32_t)line);
}
}   // namespace f4m_14211af80
