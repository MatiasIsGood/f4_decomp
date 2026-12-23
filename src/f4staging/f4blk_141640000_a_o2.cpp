// src/f4staging/f4blk_141640000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>

// @f4 0x14164a090
namespace f4m_14164a090 {
// src: PC_PDB_2019 0x14164a090

class hkbEventBase {
public:
    unsigned char m_reserved[16];
};

struct hkbNode;

class hkbEvent : public hkbEventBase {
public:
    hkbNode* m_sender;
};

template <typename T>
class hkQueue {
public:
    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;

    void setCapacity(int capacity);
};

void FUN_14164a090(hkQueue<hkbEvent>* queue, hkbEvent const& element)
{
    if (queue->m_elementsInUse >= queue->m_capacity) {
        if (queue->m_capacity == 0) {
            queue->setCapacity(8);
        } else {
            queue->setCapacity(queue->m_capacity * 2);
        }
    }
    if (queue->m_tail == queue->m_capacity) {
        queue->m_tail = 0;
    }
    queue->m_data[queue->m_tail] = element;
    ++queue->m_tail;
    ++queue->m_elementsInUse;
}
}   // namespace f4m_14164a090

// @f4 0x14164a260
namespace f4m_14164a260 {
void FUN_14175bb70(void*, const char*);

void FUN_14164a260(void* apArg1, void* apArg2)
{
    FUN_14175bb70(apArg2, "Graph Finish Physics Step");
}
}   // namespace f4m_14164a260

// @f4 0x14164a270
namespace f4m_14164a270 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct Tracks
{
    uint8_t unknown000[0x4];
    int32_t unknown004;
    uint8_t unknown008[0x2a];
    int16_t unknown032;
    uint8_t unknown034[0x8];
    uint8_t unknown03c;
};

struct hkbGeneratorOutput
{
    Tracks* m_tracks;
    bool m_deleteTracks;
};

int FUN_14164a270(const hkbGeneratorOutput* object)
{
    Tracks* tracks = object->m_tracks;
    if (tracks->unknown004 > 2)
    {
        if ((tracks->unknown03c & 0x10) == 0)
            return tracks->unknown032 + 1;
    }
    return 0;
}
}   // namespace f4m_14164a270

// @f4 0x14164a290
namespace f4m_14164a290 {
struct Object;
struct Object2;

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
    virtual Object2* vf10();
};

struct Object2
{
    uint8_t pad0[0x30];
    unsigned short m30; // +0x30
};


int FUN_14164a290(Object* apArg1)
{
    return apArg1->vf10()->m30;
}
}   // namespace f4m_14164a290

// @f4 0x14164a500
namespace f4m_14164a500 {
extern uint32_t DAT_145b02f18;
extern char DAT_142c630d0[];

void FUN_14161c6f0(void* first, void* buffer, void* second);

struct ProfileEvent_14164a500
{
    const char* name;               
    uint32_t time;                  
    uint32_t unk0c;                 
};

struct ProfileData_14164a500
{
    uint64_t unk00;                          
    ProfileEvent_14164a500* current;         
    uint64_t unk10;                          
    ProfileEvent_14164a500* end;             
};

static inline void PushEvent_14164a500(ProfileData_14164a500* data, const char* name)
{
    ProfileEvent_14164a500* event = data->current;
    if (event < data->end)
    {
        event->name = name;
        event->time = (uint32_t)__rdtsc();
        data->current = event + 1;
    }
}

struct Context_14164a500
{
    uint64_t unk00;   
    uint64_t unk08;   
    void* unk10;      
    void* unk18;      
};

void FUN_14164a500(Context_14164a500* context)
{
    uint8_t scratch[0x8000];
    uint8_t* aligned = (uint8_t*)(((uintptr_t)scratch + 15) & ~(uintptr_t)15);

    ProfileData_14164a500* data = (ProfileData_14164a500*)TlsGetValue(DAT_145b02f18);
    PushEvent_14164a500(data, "TthkBSFinishGraphPhysicsStepTask");

    FUN_14161c6f0(context->unk10, aligned, context->unk18);

    data = (ProfileData_14164a500*)TlsGetValue(DAT_145b02f18);
    PushEvent_14164a500(data, DAT_142c630d0);
}
}   // namespace f4m_14164a500

// @f4 0x14164a5c0
namespace f4m_14164a5c0 {
uint64_t FUN_141881380(uint64_t, uint64_t, uint32_t);
uint64_t FUN_141741c70(uint64_t, uint64_t);

void FUN_14164a5c0(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1ac);
    if (value1 == 0) {
        return;
    }
    FUN_141881380(arg1, arg2, 0);
    FUN_141741c70(arg1, arg2);
    return;
}
}   // namespace f4m_14164a5c0

// @f4 0x14164a600
namespace f4m_14164a600 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;

class hkMemoryAllocator_14164a600 {
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void BlockFree(void* memory, int bytes);
};

struct hkMemoryRouter_14164a600 {
    char pad00[0x58];
    hkMemoryAllocator_14164a600* heap;
};

struct Elem_14164a600 { char b[24]; };

struct Array_14164a600 {
    Elem_14164a600* data;
    int size;
};

void FUN_14164a600(Array_14164a600* self) {
    int n = self->size;
    if (n != 0) {
        Elem_14164a600* data = self->data;
        static_cast<hkMemoryRouter_14164a600*>(TlsGetValue(DAT_145b02960))->heap->BlockFree(data, n * 24);
    }
}
}   // namespace f4m_14164a600

// @f4 0x14164a650
namespace f4m_14164a650 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_14164a650(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_14164a650

// @f4 0x14164a6c0
namespace f4m_14164a6c0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_14164a6c0(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_14164a6c0

// @f4 0x14164a730
namespace f4m_14164a730 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_14164a730(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_14164a730

// @f4 0x14164a7a0
namespace f4m_14164a7a0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_14164a7a0(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_14164a7a0

// @f4 0x14164a810
namespace f4m_14164a810 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_14164a810(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_14164a810

// @f4 0x14164a880
namespace f4m_14164a880 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_14164a880(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_14164a880

// @f4 0x14164a8f0
namespace f4m_14164a8f0 {
struct ReferencedResource
{
    virtual void Destroy();
    virtual void* GetClass() const;
    virtual void CalculateStatistics() const;
    virtual void DeleteThis();

    union ReferenceState
    {
        long word;
        struct Counts
        {
            uint16_t references;
            uint16_t allocationSize;
        } counts;
        struct Bits
        {
            unsigned long references : 16;
            unsigned long allocationSize : 16;
        } bits;
    };

    ReferenceState state;

    void Release()
    {
        ReferenceState before;
        ReferenceState after;
        do
        {
            before.word = state.word;
            after.word = before.word;
            --after.bits.references;
        } while (_InterlockedCompareExchange(&state.word, after.word, before.word) != before.word);

        if (!after.counts.references)
            DeleteThis();
    }
};

struct ResourceReference
{
    ReferencedResource* resource;
};

void FUN_14164a8f0(ResourceReference* reference, ReferencedResource* replacement)
{
    ReferencedResource* previous = reference->resource;
    if (previous && previous != replacement && previous->state.counts.allocationSize)
        previous->Release();
    reference->resource = replacement;
}
}   // namespace f4m_14164a8f0

// @f4 0x14164a960
namespace f4m_14164a960 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_14164a960(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_14164a960

// @f4 0x14164a9d0
namespace f4m_14164a9d0 {
struct Object_14164a9d0 {
    void* unk00;   
    void* unk08;   
    void* unk10;   
};

struct Allocator_14164a9d0 {
    virtual void unk00();
    virtual void* unk08(int bytes);
    virtual void unk10(void* ptr, int bytes);
};

struct ThreadContext_14164a9d0 {
    uint8_t unk00[0x58];             
    Allocator_14164a9d0* allocator;  
};

struct RingBuffer_14164a9d0 {
    Object_14164a9d0* entries;  
    int capacity;              
    int start;                 
    int end;                   
    int count;                 
};

extern uint32_t DAT_145b02960;

const int EntrySize_14164a9d0 = 24;

void FUN_1416550a0(void* dest, void* src, int bytes);

static inline void* Allocate_14164a9d0(int bytes)
{
    ThreadContext_14164a9d0* context = (ThreadContext_14164a9d0*)TlsGetValue(DAT_145b02960);
    return context->allocator->unk08(bytes);
}

static inline void Deallocate_14164a9d0(void* ptr, int bytes)
{
    ThreadContext_14164a9d0* context = (ThreadContext_14164a9d0*)TlsGetValue(DAT_145b02960);
    context->allocator->unk10(ptr, bytes);
}

void FUN_14164a9d0(RingBuffer_14164a9d0* buffer, int requested)
{
    int capacity = buffer->capacity;
    int newCapacity = requested;
    if (capacity >= requested)
        return;
    if (capacity * 2 >= requested)
        newCapacity = capacity * 2;

    void* newData = Allocate_14164a9d0(newCapacity * EntrySize_14164a9d0);
    if (newData) {
        Object_14164a9d0* oldData = buffer->entries;
        if (oldData) {
            int count = buffer->count;
            if (count) {
                int end = buffer->end;
                int start = buffer->start;
                if (end <= start) {
                    int first = buffer->capacity - start;
                    FUN_1416550a0(newData, oldData + start, first * EntrySize_14164a9d0);
                    FUN_1416550a0((Object_14164a9d0*)newData + first, buffer->entries, end * EntrySize_14164a9d0);
                } else {
                    FUN_1416550a0(newData, oldData + start, count * EntrySize_14164a9d0);
                }
            }
            buffer->start = 0;
            buffer->end = buffer->count;
        }
    }

    int oldCapacity = buffer->capacity;
    if (oldCapacity)
        Deallocate_14164a9d0(buffer->entries, oldCapacity * EntrySize_14164a9d0);

    buffer->entries = (Object_14164a9d0*)newData;
    buffer->capacity = newCapacity;
}
}   // namespace f4m_14164a9d0

// @f4 0x14164aca0
namespace f4m_14164aca0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_14164aca0 {
    // Takes the new reference, drops the old one.
    __forceinline hkRefPtr_14164aca0& operator=(hkReferencedObject* pointer)
    {
        if (pointer)
            pointer->addReference();
        if (object)
            object->removeReference();
        object = pointer;
        return *this;
    }
    hkReferencedObject* object;
};

// An object holding an hkRefPtr<T> at +0x88.  src: reasoned
struct HavokReferenceOwner_14164aca0 {
    void SetReference(hkReferencedObject* pointer);

    uint8_t unk000[0x88];
    hkRefPtr_14164aca0 object;
};

// src: reasoned name (replaces the held object)
void HavokReferenceOwner_14164aca0::SetReference(hkReferencedObject* pointer)
{
    object = pointer;
}
}   // namespace f4m_14164aca0

// @f4 0x14164ae90
namespace f4m_14164ae90 {
extern unsigned char DAT_145b02ed0[];
extern void* DAT_145b02ec0;
void* FUN_14164b6f0(void*);

void FUN_14164ae90()
{
    if (DAT_145b02ec0 == 0)
    {
        DAT_145b02ec0 = FUN_14164b6f0(DAT_145b02ed0);
    }
}
}   // namespace f4m_14164ae90

// @f4 0x14164aec0
namespace f4m_14164aec0 {
extern void* DAT_145b02ec0;

void FUN_14164b960(void* ptr);

void FUN_14164aec0()
{
    if (DAT_145b02ec0)
    {
        FUN_14164b960((char*)DAT_145b02ec0 + 0x10);
        DAT_145b02ec0 = NULL;
    }
}
}   // namespace f4m_14164aec0

// @f4 0x14164aef0
namespace f4m_14164aef0 {
// src: reasoned name

extern unsigned char DAT_142dbf368[];

void* FUN_14164aef0()
{
    return DAT_142dbf368;
}
}   // namespace f4m_14164aef0

// @f4 0x14164af00
namespace f4m_14164af00 {
extern char DAT_145b02eb8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14164af00() const;
};

const void* BGSProcedureRangeExecState::FUN_14164af00() const
{
    return &DAT_145b02eb8;
}
}   // namespace f4m_14164af00

// @f4 0x14164af10
namespace f4m_14164af10 {
extern void* DAT_145b02ec0;
void* FUN_14164c1e0(void* manager, void* argument);

void* FUN_14164af10(void* argument)
{
    void* manager = DAT_145b02ec0;
    if (manager != NULL)
    {
        return FUN_14164c1e0(manager, argument);
    }
    return NULL;
}
}   // namespace f4m_14164af10

// @f4 0x14164af30
namespace f4m_14164af30 {
extern char DAT_142c4bb83;
extern char DAT_145b02eb8;

// Fixed-size text buffer used to build the animation speed info path.
class FixedStringBuffer260
{
public:
    FixedStringBuffer260() : m_text(0), m_length(0) {}

    const char* c_str() const { return m_text ? m_text : &DAT_142c4bb83; }

    char m_buffer[260];    // 0x000 inline character storage
    char* m_text;          // 0x108 formatted text, null while empty
    uint32_t m_length;     // 0x110
    uint32_t m_capacity;   // 0x114
    void* m_allocator;     // 0x118
};

int FormatFixedString260(FixedStringBuffer260* buffer, const char* format, ...);

int FUN_141b456b0(const char* directory, const char* fileName, FixedStringBuffer260* path);

int FUN_1414a73b0(void* object, const char* path, uint32_t flags, void* param);

// FUN_14164af30: builds Meshes\AnimTextData\AnimationSpeedInfo\<id>.txt and loads it.
void FUN_14164af30(const uint64_t* formID, void* object)
{
    FixedStringBuffer260 name;
    FixedStringBuffer260 path;

    FormatFixedString260(&name, "%llu.txt", *formID);
    FUN_141b456b0("Meshes\\AnimTextData\\AnimationSpeedInfo", name.c_str(), &path);
    FUN_1414a73b0(object, path.c_str(), 0, &DAT_145b02eb8);
}
}   // namespace f4m_14164af30

// @f4 0x14164aff0
namespace f4m_14164aff0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_14164aff0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_14164aff0
