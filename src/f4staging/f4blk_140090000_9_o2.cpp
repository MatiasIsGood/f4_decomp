// src/f4staging/f4blk_140090000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>

// @f4 0x140099000
namespace f4m_140099000 {
extern "C" { void* FUN_1400436a0(void* a1, uint8_t type); }
uint32_t FUN_140099000(void* a1)
{
    void* p = FUN_1400436a0(a1, 0x9b);
    if (p) return *(uint16_t*)((char*)p + 0x18);
    return 0;
}
}   // namespace f4m_140099000

// @f4 0x140099030
namespace f4m_140099030 {
extern "C" { void* FUN_1400436a0(void* a1, uint8_t type); }
uint32_t FUN_140099030(void* a1)
{
    void* p = FUN_1400436a0(a1, 0x9b);
    if (p) return *(uint8_t*)((char*)p + 0x1a);
    return 0;
}
}   // namespace f4m_140099030

// @f4 0x140099060
namespace f4m_140099060 {
extern "C" {
uint8_t* FUN_1400436a0(void* form, uint8_t type);
const char* FUN_141b41fe0(const void* name);
extern const char* DAT_1436e9ba0;
}

// src: reasoned name from the nonempty name check and fallback.
const char* GetFormNameOrDefault(void* form)
{
    const uint8_t* component = FUN_1400436a0(form, 0xA6);
    if (component) {
        const void* name = component + 0x20;
        const char* text = FUN_141b41fe0(name);
        if (text && *text)
            return FUN_141b41fe0(name);
    }
    return DAT_1436e9ba0;
}
}   // namespace f4m_140099060

// @f4 0x1400990b0
namespace f4m_1400990b0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_1400990b0
{
    explicit ScopedMemoryContext_1400990b0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1400990b0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

// src: modding community (shared symbol map)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();

    const char* data;
};

struct NameExtra_1400990b0
{
    char pad00[0x20];
    BSFixedString name;     // 0x20
};

struct BSExtraData;

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

NameExtra_1400990b0* FUN_1400a8f20(void* memory) throw();
void FUN_140042fa0(ExtraDataList* list, NameExtra_1400990b0* extra) throw();
void FUN_140043ea0(ExtraDataList* list, uint8_t type) throw();

void FUN_1400990b0(ExtraDataList* list, const char* name)
{
    if (name && *name)
    {
        NameExtra_1400990b0* extra = (NameExtra_1400990b0*)list->GetByType(0xa6);
        if (!extra)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x28, 0, false);
            extra = memory ? FUN_1400a8f20(memory) : 0;
            FUN_140042fa0(list, extra);
        }
        ScopedMemoryContext_1400990b0 scope(0x62);
        extra->name = name;
    }
    else
    {
        FUN_140043ea0(list, 0xa6);
    }
}
}   // namespace f4m_1400990b0

// @f4 0x1400991b0
namespace f4m_1400991b0 {
struct ExtraDataList;
struct SourceObject;

struct ExtraSource
{
    void* vtable;
    ExtraSource* next;
    uint8_t type;
    uint32_t flags;
    SourceObject* source;
    uint32_t sourceId;
};

ExtraSource* FUN_1400436a0(const ExtraDataList* list, uint8_t type);

bool FUN_1400991b0(const ExtraDataList* list, SourceObject*& source, uint32_t& sourceId)
{
    const ExtraSource* extra = FUN_1400436a0(list, 0xb2);
    if (extra)
    {
        source = extra->source;
        sourceId = extra->sourceId;
    }
    else
    {
        source = 0;
        sourceId = 0;
    }
    return source && sourceId;
}
}   // namespace f4m_1400991b0

// @f4 0x140099200
namespace f4m_140099200 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kGIDBuffer type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveGIDBufferExtraData(ExtraDataList* list)
{
    const unsigned char gIDBufferType = 0xb2;
    return FUN_140043ea0(list, gIDBufferType);
}
}   // namespace f4m_140099200

// @f4 0x1400996d0
namespace f4m_1400996d0 {
class NiRefObject {
public:
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount;
};

// A counted pointer.  src: modding community (NiPointer)
class NiObjectPointer {
public:
    NiObjectPointer& operator=(NiRefObject* incoming) {
        NiRefObject* old = object;
        if (incoming != old) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return *this;
    }

    NiRefObject* object;
};

struct ExtraHolder {
    uint8_t unk00[0x18];
    NiRefObject** current;
    uint8_t unk20[8];
    uint32_t count;
};

class ExtraDataList;
extern BSSpinLock DAT_1458d0658;
void FUN_1400244d0(BSSpinLock* lock, uint32_t unused);
ExtraHolder* FUN_1400436a0(ExtraDataList* list, uint8_t type);

// Copies the current object from the list's 0xa9 extra data into out, under the global lock.
void FUN_1400996d0(ExtraDataList* list, NiObjectPointer* out) {
    FUN_1400244d0(&DAT_1458d0658, 0);
    ExtraHolder* holder = FUN_1400436a0(list, 0xa9);
    if (holder && holder->count) {
        *out = *holder->current;
    }
    uint32_t count = DAT_1458d0658.lockCount;
    if (count - 1 == 0) {
        DAT_1458d0658.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_1458d0658.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&DAT_1458d0658.lockCount);
    }
}
}   // namespace f4m_1400996d0

// @f4 0x140099780
namespace f4m_140099780 {
extern "C" {
uint8_t* FUN_1400436a0(void* form, uint8_t type);
void FUN_1400a5b50(void* entries, void*** entry);
}

// src: reasoned name
void AddEntryToTypedForm(void* form, void* entry)
{
    uint8_t* typedForm = FUN_1400436a0(form, 0xA9);
    if (entry && typedForm) {
        void** entryRef = &entry;
        FUN_1400a5b50(typedForm + 0x18, &entryRef);
    }
}
}   // namespace f4m_140099780

// @f4 0x1400997c0
namespace f4m_1400997c0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_1400997c0
{
    explicit BSAutoLock_1400997c0(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_1400997c0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern BSSpinLock DAT_1458d0658;
void FUN_141b0f450(MemoryManager*, int*) throw();

struct Value_1400997c0
{
    void* ptr;
};

struct BSExtraData
{
    char pad00[0x18];
    char value[0x18];       // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

void FUN_1400b0bf0(void* dst, Value_1400997c0* src) throw();
BSExtraData* FUN_1400c3c20(void* memory, Value_1400997c0* src) throw();
void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra) throw();

void FUN_1400997c0(ExtraDataList* list, Value_1400997c0* value)
{
    if (value->ptr)
    {
        BSAutoLock_1400997c0 guard(&DAT_1458d0658);
        BSExtraData* extra = list->GetByType(0xa9);
        if (extra)
        {
            FUN_1400b0bf0(extra->value, value);
        }
        else
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = DAT_1438cc980.Allocate(0x30, 0, false);
            extra = memory ? FUN_1400c3c20(memory, value) : 0;
            FUN_140042fa0(list, extra);
        }
    }
}
}   // namespace f4m_1400997c0

// @f4 0x140099a60
namespace f4m_140099a60 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;
struct ObjectRefHandle
{
    uint32_t id;

    ObjectRefHandle& operator=(const ObjectRefHandle& other) throw() { id = other.id; return *this; }
};

extern const ObjectRefHandle DAT_1438cce04;      // the null handle

struct ScopedMemoryContext_140099a60
{
    explicit ScopedMemoryContext_140099a60(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140099a60() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct BSExtraData
{
    char pad00[0x18];
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

// src: RTTI
class ExtraPowerArmor : public BSExtraData
{
public:
    ExtraPowerArmor() throw();

    ObjectRefHandle handle; // 0x18
    int32_t index;          // 0x1c
    uint64_t unknown20;     // 0x20
    bool flag28;            // 0x28
    bool flag29;            // 0x29
};

void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra) throw();

void FUN_140099a60(ExtraDataList* list)
{
    ScopedMemoryContext_140099a60 scope(0x5e);
    ExtraPowerArmor* extra = (ExtraPowerArmor*)list->GetByType(0xbb);
    if (extra)
    {
        extra->handle = DAT_1438cce04;
        extra->index = -1;
        extra->unknown20 = 0;
        extra->flag28 = false;
        extra->flag29 = true;
    }
    else
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x30, 0, false);
        FUN_140042fa0(list, memory ? new (memory) ExtraPowerArmor() : 0);
    }
}
}   // namespace f4m_140099a60

// @f4 0x140099b40
namespace f4m_140099b40 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kPowerArmor type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemovePowerArmorExtraData(ExtraDataList* list)
{
    const unsigned char powerArmorType = 0xbb;
    return FUN_140043ea0(list, powerArmorType);
}
}   // namespace f4m_140099b40

// @f4 0x140099b50
namespace f4m_140099b50 {
// Looks the entry up by key.  src: reasoned name
extern "C" void* FUN_1400436a0(void* aSelf, unsigned char aKey);

// The map entry.  src: reasoned name
struct Entry
{
    char pad000[0x18];
    int m_i18;  // 0x18
};

// Stores the value in the entry for key 0xbb.
// src: reasoned name
bool FUN_140099b50(void* self, int* value)
{
    bool result = false;
    Entry* entry = (Entry*)FUN_1400436a0(self, 0xbb);
    if (entry != NULL)
    {
        entry->m_i18 = *value;
        result = true;
    }
    return result;
}
}   // namespace f4m_140099b50

// @f4 0x140099b90
namespace f4m_140099b90 {
extern "C" void* FUN_1400436a0(void* self, uint8_t c);
extern "C" int DAT_1438cce04;

struct Result
{
    uint8_t m_auGap00[0x18];
    int32_t m_iField18;   // 0x18
};

bool FUN_140099b90(void* self, int* out)
{
    Result* p = (Result*)FUN_1400436a0(self, 0xbb);
    bool ok = false;
    if (p)
    {
        *out = p->m_iField18;
        ok = true;
    }
    else
    {
        *out = DAT_1438cce04;
    }
    return ok;
}
}   // namespace f4m_140099b90

// @f4 0x140099bd0
namespace f4m_140099bd0 {
extern "C" { void* FUN_1400436a0(void* a1, uint8_t type); }
void FUN_140099bd0(void* a1, uint32_t v)
{
    void* p = FUN_1400436a0(a1, 0xbb);
    if (p) *(uint32_t*)((char*)p + 0x1c) = v;
}
}   // namespace f4m_140099bd0

// @f4 0x140099c00
namespace f4m_140099c00 {
extern "C" { void* FUN_1400436a0(void* a1, uint8_t type); }
bool FUN_140099c00(void* a1, uint32_t* out)
{
    void* p = FUN_1400436a0(a1, 0xbb);
    if (p) { *out = *(uint32_t*)((char*)p + 0x1c); return true; }
    return false;
}
}   // namespace f4m_140099c00

// @f4 0x140099c30
namespace f4m_140099c30 {
extern "C" { void* FUN_1400436a0(void* a1, uint8_t type); }
void FUN_140099c30(void* a1, void* v)
{
    void* p = FUN_1400436a0(a1, 0xbb);
    if (p) *(void**)((char*)p + 0x20) = v;
}
}   // namespace f4m_140099c30

// @f4 0x140099c60
namespace f4m_140099c60 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
void* FUN_140099c60(void* a)
{
    void* r = FUN_1400436a0(a, 0xbb);
    if (r) return *(void**)((char*)r + 0x20);
    return nullptr;
}
}   // namespace f4m_140099c60

// @f4 0x140099c90
namespace f4m_140099c90 {
struct Found
{
    unsigned char pad28[0x28];
    int8_t kind;              // 0x28
};

extern "C" Found* FUN_1400436a0(void* owner, uint8_t kind);

extern "C" int8_t FUN_140099c90(void* owner)
{
    Found* found = FUN_1400436a0(owner, 0xbb);
    int v = 7;
    if (found != 0)
        v = found->kind;
    return (int8_t)v;
}
}   // namespace f4m_140099c90

// @f4 0x140099cc0
namespace f4m_140099cc0 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
void FUN_140099cc0(void* a, uint8_t v)
{
    uint8_t t = v;
    void* r = FUN_1400436a0(a, 0xbb);
    if (r) *(uint8_t*)((char*)r + 0x28) = t;
}
}   // namespace f4m_140099cc0

// @f4 0x140099cf0
namespace f4m_140099cf0 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
uint8_t FUN_140099cf0(void* a)
{
    void* r = FUN_1400436a0(a, 0xbb);
    if (r) return *(uint8_t*)((char*)r + 0x29);
    return 1;
}
}   // namespace f4m_140099cf0

// @f4 0x140099d20
namespace f4m_140099d20 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
void FUN_140099d20(void* a, uint8_t v)
{
    uint8_t t = v;
    void* r = FUN_1400436a0(a, 0xbb);
    if (r) *(uint8_t*)((char*)r + 0x29) = t;
}
}   // namespace f4m_140099d20

// @f4 0x140099d50
namespace f4m_140099d50 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140099d50
{
    explicit ScopedMemoryContext_140099d50(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140099d50() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class RefTarget_1400c3e40
{
public:
    virtual void* DeleteThis(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

template <class T>
class NiPointer_140099d50
{
public:
    NiPointer_140099d50& operator=(T* p) throw()
    {
        T* old = object;
        if (p != old)
        {
            if (p)
                _InterlockedIncrement(&p->refCount);
            object = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis(1);
        }
        return *this;
    }
    T* object;
};

struct BSExtraData
{
    virtual ~BSExtraData() throw();

    BSExtraData* next;      // 0x08
    uint16_t flags;         // 0x10
    uint8_t type;           // 0x12
};

// src: RTTI (class name)
class ExtraWaterData : public BSExtraData
{
public:
    ExtraWaterData(RefTarget_1400c3e40* water) throw();

    NiPointer_140099d50<RefTarget_1400c3e40> ref;   // 0x18
    void* block;                                    // 0x20
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra) throw();

void FUN_140099d50(ExtraDataList* list, RefTarget_1400c3e40* water)
{
    ScopedMemoryContext_140099d50 scope(0x5e);
    ExtraWaterData* extra = (ExtraWaterData*)list->GetByType(0xaa);
    if (extra)
    {
        extra->ref = water;
    }
    else if (water)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x28, 0, false);
        extra = memory ? new (memory) ExtraWaterData(0) : 0;
        extra->ref = water;
        FUN_140042fa0(list, extra);
    }
}
}   // namespace f4m_140099d50

// @f4 0x140099e90
namespace f4m_140099e90 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
void* FUN_140099e90(void* a)
{
    void* r = FUN_1400436a0(a, 0xaa);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace f4m_140099e90
