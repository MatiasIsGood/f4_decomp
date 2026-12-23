// src/f4staging/f4blk_1426d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1426da140
namespace f4m_1426da140 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426da140 {
    ~Member_1426da140() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426da140 {
    void* vftable;
    ~Base_1426da140() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426da140 : public Base_1426da140 {
    char unk08[0x215d0];
    Member_1426da140 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426da140() {
        vftable = &DAT_14306ef38;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426da140(HttpRequest_1426da140* p, unsigned int flags) {
    p->~HttpRequest_1426da140();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426da140

// @f4 0x1426daa00
namespace f4m_1426daa00 {
extern "C" void* DAT_1465a34c0;

struct FUN_1426daa00_Struct {
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

extern "C" void FUN_1426daa00(FUN_1426daa00_Struct* self)
{
    if (self->unk20 != 0) {
        void* obj = self->unk00;
        void* arg = self->unk08;
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(vtable[1]);
        fn(obj, arg);
        self->unk20 = 0;
        return;
    }
    void* p = self->unk08;
    if (p != nullptr) {
        typedef void (*FreeFn)(void*);
        FreeFn fn = reinterpret_cast<FreeFn>(DAT_1465a34c0);
        fn(p);
    }
}
}   // namespace f4m_1426daa00

// @f4 0x1426daa50
namespace f4m_1426daa50 {
extern void* (*DAT_1465a34b8)(size_t size);
extern void (*DAT_1465a34c0)(void* p);

void* FUN_142936d44(void* dst, const void* src, size_t n);

class IBufferAllocator_1426daa50
{
public:
    virtual void* GetBuffer();                  // 0x00
    virtual void ReleaseBuffer(void* buffer);   // 0x08
    virtual size_t GetCapacity();               // 0x10
};

class Buffer_1426daa50
{
public:
    void FUN_1426daa50(size_t newSize);

    IBufferAllocator_1426daa50* pAllocator;     // 0x00
    char* pData;                                // 0x08
    size_t size;                                // 0x10
    size_t capacity;                            // 0x18
    bool bUsingAllocator;                       // 0x20
};

void Buffer_1426daa50::FUN_1426daa50(size_t newSize)
{
    if (newSize > capacity)
    {
        if (size == 0 && newSize <= pAllocator->GetCapacity())
        {
            pData = (char*)pAllocator->GetBuffer();
            size_t bufferCapacity = pAllocator->GetCapacity();
            bUsingAllocator = true;
            size = newSize;
            capacity = bufferCapacity;
            return;
        }
        char* newData = (char*)DAT_1465a34b8(newSize);
        FUN_142936d44(newData, pData, size);
        if (bUsingAllocator)
        {
            pAllocator->ReleaseBuffer(pData);
            bUsingAllocator = false;
        }
        else if (pData)
        {
            DAT_1465a34c0(pData);
        }
        pData = newData;
        capacity = newSize;
        size = newSize;
        return;
    }
    size = newSize;
}
}   // namespace f4m_1426daa50

// @f4 0x1426dab20
namespace f4m_1426dab20 {
namespace bnet
{
    class Allocator;

    namespace _impl
    {
        class FixedPoolBase_1426dab20
        {
        public:
            FixedPoolBase_1426dab20() {}
            virtual ~FixedPoolBase_1426dab20();
        };

        template <size_t BlockSize, size_t Count>
        class FixedPool : public FixedPoolBase_1426dab20
        {
        public:
            // src: PDB 1.10.155
            FixedPool(const Allocator& alloc);
            virtual ~FixedPool();

            uint8_t m_member[0x10];
            uint8_t m_blocks[Count][BlockSize];
            void* m_freeHeads[Count];
            uint32_t m_countersLow;
    uint32_t m_countersHigh;
        };
    }
}

void FUN_1425a7e40(void* member, const bnet::Allocator& alloc);

// src: PDB 1.10.155
template <>
bnet::_impl::FixedPool<0x28000, 3>::FixedPool(const bnet::Allocator& alloc)
{
    FUN_1425a7e40(m_member, alloc);
    m_countersLow = 0;
    m_countersHigh = 0;
    m_freeHeads[0] = m_blocks[0];
    m_freeHeads[1] = m_blocks[1];
    m_freeHeads[2] = m_blocks[2];
}
}   // namespace f4m_1426dab20

// @f4 0x1426daba0
namespace f4m_1426daba0 {
void FUN_140003110(void *object);

extern void *DAT_14304b718;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1426daba0(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_14304b718;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_1426daba0

// @f4 0x1426dabd0
namespace f4m_1426dabd0 {
struct Pool_1426dabd0 {
    char pad00[8];
    void* (*allocate)(size_t size);  // 08
    char pad10[0x78008];
    void* cache[3];                  // 78018
    int32_t next;                    // 78030
};

// Takes a cached 0x28000-byte block (rotating through the three slots), else allocates one.
void* FUN_1426dabd0(Pool_1426dabd0* pool)
{
    void** slot = &pool->cache[pool->next];
    void* block = *slot;
    if (!block) {
        return pool->allocate(0x28000);
    }
    *slot = 0;
    ++pool->next;
    pool->next = pool->next >= 3 ? 0 : pool->next;
    return block;
}
}   // namespace f4m_1426dabd0

// @f4 0x1426dac20
namespace f4m_1426dac20 {
struct Pool_1426dac20 {
    char pad00[0x10];
    void (*release)(void* block);    // 10
    char blocks[0x78000];            // 18
    void* cache[3];                  // 78018
    int32_t next;                    // 78030
    int32_t free;                    // 78034
};

// Caches a block from the pool's own storage (rotating through the three slots), else releases it.
void FUN_1426dac20(Pool_1426dac20* pool, char* block)
{
    if (block >= pool->blocks && block < reinterpret_cast<char*>(pool->cache)) {
        pool->cache[pool->free] = block;
        ++pool->free;
        if (pool->free >= 3) {
            pool->free = 0;
        }
        return;
    }
    pool->release(block);
}
}   // namespace f4m_1426dac20

// @f4 0x1426dac70
namespace f4m_1426dac70 {
// Returns the fixed value 0x28000; what the value means is not known yet.
int FUN_1426dac70()
{
    return 0x28000;
}
}   // namespace f4m_1426dac70

// @f4 0x1426dac80
namespace f4m_1426dac80 {
// Advances a counter that cycles through 0, 1 and 2.
void FUN_1426dac80(void* owner, int* index)
{
    if (++*index >= 3) {
        *index = 0;
    }
}
}   // namespace f4m_1426dac80

// @f4 0x1426dac90
namespace f4m_1426dac90 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_1426aca30(void* output, const char* bytes, unsigned int count);
size_t FUN_1426dad70(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_1426dac90(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_1426dad70(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = FUN_14260e980(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        FUN_1426aca30(output, &value, 1);
    }
}
}   // namespace f4m_1426dac90

// @f4 0x1426dad40
namespace f4m_1426dad40 {
namespace FUN_1426db1b0
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

FUN_1426db1b0::Entitlement* FUN_1426dad40(void* ptr, const FUN_1426db1b0::Entitlement& value)
{
    return ::new (ptr) FUN_1426db1b0::Entitlement(value);
}
}   // namespace f4m_1426dad40

// @f4 0x1426dad70
namespace f4m_1426dad70 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426dad70

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_1426aca30(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_1426dad70(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = FUN_14259b7f0(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                FUN_1426aca30(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_1426aca30(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_1426aca30(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_1426aca30(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_1426dad70

// @f4 0x1426daf00
namespace f4m_1426daf00 {
// src: placeholder name FUN_1426daf00 (no PDB entry for this address)
// Construct one element in place (placement new, so the slot is null-tested).
void FUN_1426db1b0(void *dst, void *src);

struct Element {
	Element(Element &other) { FUN_1426db1b0(this, &other); }
};

void FUN_1426daf00(void *allocator, void *unused, Element *ptr, Element *value)
{
	::new (static_cast<void *>(ptr)) Element(*value);
}
}   // namespace f4m_1426daf00

// @f4 0x1426daf30
namespace f4m_1426daf30 {
struct Tag
{
};
void FUN_1426daf70(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_1426daf30(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1426daf70(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426daf30

// @f4 0x1426daf70
namespace f4m_1426daf70 {
// Uninitialized copy of 0x128-byte elements with exception rollback via FUN_142652be0.

struct Elem_1426daf70;
extern void FUN_1426db1b0(Elem_1426daf70* self, const Elem_1426daf70* other);
extern void FUN_142652be0(Elem_1426daf70* self);

struct Elem_1426daf70
{
    Elem_1426daf70(const Elem_1426daf70& other) { FUN_1426db1b0(this, &other); }
    char pad00[0x128];
};

Elem_1426daf70* FUN_1426daf70(Elem_1426daf70* first, Elem_1426daf70* last, Elem_1426daf70* dest)
{
    Elem_1426daf70* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
            new (static_cast<void*>(dest)) Elem_1426daf70(*first);
    }
    catch (...)
    {
        for (; next != dest; ++next)
            if (next)
                FUN_142652be0(next);
        throw;
    }
    return dest;
}
}   // namespace f4m_1426daf70

// @f4 0x1426dafd0
namespace f4m_1426dafd0 {
// FUN_1426dafd0: passes its four arguments on to FUN_1426daf70 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426dafd0 {
};

void FUN_1426daf70(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426dafd0 a_tag);

void FUN_1426dafd0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426dafd0 tag;
    FUN_1426daf70(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426dafd0
