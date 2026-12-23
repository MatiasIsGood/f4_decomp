// src/f4staging/f4blk_142460000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14246a400
namespace f4m_14246a400 {
struct _Alloc_14246a400 {
    void** vtbl;
    void Free(void* p) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[12])(this, p);
    }
};

extern "C" extern _Alloc_14246a400* DAT_146577eb0;

struct _Buf_14246a400 {
    uint64_t unk00;
    uint64_t size;
    uint8_t unk10[0x8];
    uint8_t inlineBuf[0x40];
    uint8_t* ptr;

    // Frees heap-backed buffer if out-of-line and resets cursor to inline storage.
    // src: reasoned name
    void Reset_14246a400();
};

void _Buf_14246a400::Reset_14246a400() {
    if (ptr != inlineBuf) {
        DAT_146577eb0->Free(ptr);
    }
    ptr = inlineBuf;
    size = 0;
}
}   // namespace f4m_14246a400

// @f4 0x14246a460
namespace f4m_14246a460 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
    Object3* m10;
    uint8_t pad18[0x8];
    int m20;
    uint8_t pad24[0x24];
    unsigned char m48;
    uint8_t pad49[0x1f];
    void* m68;
    void* m70;
    void* m78;
    uint8_t pad80[0x10];
    void* m90;
    void* m98;
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object4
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
    virtual void vf12(void*);
};

extern Object4* DAT_146577eb0;
void FUN_14246a5e0(void*);
void FUN_14246a6c0(void*);
void FUN_14246b670(void*, void*);
void FUN_14246d3e0(void*);
void FUN_142479220(void*, void*);

void FUN_14246a460(Object* apArg1)
{
    if ((apArg1->m20 & 6) != 0)
    {
        apArg1->m20 &= ~2;
        if ((apArg1->m20 & 6) == 4)
        {
            apArg1->m20 &= ~4;
            FUN_14246d3e0(apArg1);
        }
        apArg1->m8->m10 = apArg1->m10;
        apArg1->m10->m8 = apArg1->m8;
        (*(__int64*)&apArg1->m8) = -1;
        (*(__int64*)&apArg1->m10) = -1;
    }
    if (apArg1->m90 != 0)
    {
        FUN_142479220(apArg1->m90, apArg1->m98);
        apArg1->m90 = 0;
        apArg1->m98 = 0;
    }
    FUN_14246a6c0(apArg1);
    FUN_14246a5e0(&apArg1->m48);
    FUN_14246b670(apArg1->m68, apArg1->m70);
    DAT_146577eb0->vf12(apArg1->m68);
    apArg1->m68 = 0;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
}
}   // namespace f4m_14246a460

// @f4 0x14246a530
namespace f4m_14246a530 {
struct Interface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* data);
};

struct Object
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
};

extern Interface* DAT_146577eb0;

void FUN_14246a530(Object* object)
{
    DAT_146577eb0->unknown060(object->unknown000);
    object->unknown000 = nullptr;
    object->unknown008 = nullptr;
    object->unknown010 = nullptr;
}
}   // namespace f4m_14246a530

// @f4 0x14246a570
namespace f4m_14246a570 {
struct Object
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
};

struct Dispatcher
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* resource);
};

extern Dispatcher* DAT_146577eb0;

void FUN_14246b670(void* first, void* second);

void FUN_14246a570(Object* object)
{
    FUN_14246b670(object->unknown000, object->unknown008);
    void* resource = object->unknown000;
    DAT_146577eb0->unknown060(resource);
    object->unknown000 = nullptr;
    object->unknown008 = nullptr;
    object->unknown010 = nullptr;
}
}   // namespace f4m_14246a570

// @f4 0x14246a5b0
namespace f4m_14246a5b0 {
struct Interface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* data);
};

struct Object
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
};

extern Interface* DAT_146577eb0;

void FUN_14246a5b0(Object* object)
{
    DAT_146577eb0->unknown060(object->unknown000);
    object->unknown000 = nullptr;
    object->unknown008 = nullptr;
    object->unknown010 = nullptr;
}
}   // namespace f4m_14246a5b0

// @f4 0x14246a5e0
namespace f4m_14246a5e0 {
struct Allocator_14246a5e0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern Allocator_14246a5e0* DAT_146577eb0;

struct Counted_14246a5e0;

void FUN_14210ecb0(Counted_14246a5e0* object); // releases a reference

struct Entry_14246a5e0
{
    ~Entry_14246a5e0()
    {
        if (counted)
        {
            FUN_14210ecb0(counted);
        }
    }

    uint64_t           unk00;
    Counted_14246a5e0* counted; // 0x08
    uint64_t           unk10;
    uint64_t           unk18;
    uint64_t           unk20;
};

struct Array_14246a5e0
{
    void FUN_14246a5e0();

    Entry_14246a5e0* data;     // 0x00
    uint64_t         size;     // 0x08
    uint64_t         capacity; // 0x10
};

// Destroys the entries, frees the storage and empties the array.
void Array_14246a5e0::FUN_14246a5e0()
{
    uint64_t count = size;
    Entry_14246a5e0* entry = data + count - 1;
    if (count)
    {
        do
        {
            entry->~Entry_14246a5e0();
            --entry;
        } while (--count);
    }
    DAT_146577eb0->Free(data);
    data = NULL;
    size = 0;
    capacity = 0;
}
}   // namespace f4m_14246a5e0

// @f4 0x14246a660
namespace f4m_14246a660 {
struct Object
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
};

struct Dispatcher
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* resource);
};

extern Dispatcher* DAT_146577eb0;

void FUN_14246b670(void* first, void* second);

void FUN_14246a660(Object* object)
{
    FUN_14246b670(object->unknown000, object->unknown008);
    void* resource = object->unknown000;
    DAT_146577eb0->unknown060(resource);
    object->unknown000 = nullptr;
    object->unknown008 = nullptr;
    object->unknown010 = nullptr;
}
}   // namespace f4m_14246a660

// @f4 0x14246a6c0
namespace f4m_14246a6c0 {
// src: PC_PDB_2019 0x14246a6c0

extern "C" void* const DAT_146577eb0;

namespace Scaleform {
class RefCountVImpl {
public:
    void Release();
};
class RefCountNTSImpl {
public:
    void Release() const;
};
namespace Render {
struct TextNotifier;
class GlyphQueue {
public:
    void RemoveNotifier(TextNotifier*);
};
class GlyphCache {
public:
    char pad[0x1098];
    GlyphQueue queue;
};
struct TextMeshEntry {
    unsigned short flags;
    unsigned short pad0;
    RefCountNTSImpl* nts;
    RefCountVImpl* v;
    char pad1[0x10];
};
struct PointerArray {
    void* data;
    unsigned __int64 size;
    unsigned __int64 capacity;
};
struct NotifierArray {
    TextNotifier** data;
    unsigned __int64 size;
    unsigned __int64 capacity;
};
struct EntryArray {
    TextMeshEntry* data;
    unsigned __int64 size;
    unsigned __int64 capacity;
    __forceinline void clear()
    {
        size_t count = size;
        TextMeshEntry* current = data + count;
        if (count) {
            do {
                RefCountNTSImpl* nts = *(RefCountNTSImpl**)((char*)current - 0x20);
                if (nts) nts->Release();
                --current;
                --count;
            } while (count);
        }
        void* allocator = DAT_146577eb0;
        void** vt = *(void***)allocator;
        ((void (*)(void*, void*))vt[12])(allocator, data);
        data = 0;
        size = 0;
        capacity = 0;
    }
};
class TextMeshProvider {
public:
    char pad0[0x18];
    GlyphCache* pCache;
    unsigned int Flags;
    unsigned int padFlags;
    NotifierArray Notifiers;
    char padAfter[8];
    EntryArray Entries;
    void ClearEntries();
};
}
}

extern "C" void* const DAT_146577eb0;

namespace Scaleform { namespace Render {
void TextMeshProvider::ClearEntries()
{
    unsigned __int64 zero = 0;
    size_t i = zero;
    if (i < Notifiers.size) {
        do {
            pCache->queue.RemoveNotifier(Notifiers.data[i]);
            ++i;
        } while (i < Notifiers.size);
    }
    void* allocator = DAT_146577eb0;
    void** vt = *(void***)allocator;
    ((void (*)(void*, void*))vt[12])(allocator, Notifiers.data);
    Notifiers.data = 0;
    Notifiers.size = zero;
    Notifiers.capacity = zero;

    i = zero;
    unsigned short mask = 0xfffb;
    if (i < Entries.size) {
        size_t offset = zero;
        do {
            TextMeshEntry* entry = (TextMeshEntry*)((char*)Entries.data + offset);
            if (((unsigned short)(entry->flags - 8) & mask) == 0)
                entry->v->Release();
            ++i;
            offset += sizeof(TextMeshEntry);
        } while (i < Entries.size);
    }

    Entries.clear();
    Flags &= 0xfffffe1f;
}
}}
}   // namespace f4m_14246a6c0
