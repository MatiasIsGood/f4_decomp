// src/f4staging/f4blk_142620000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <new>

// @f4 0x142621000
namespace f4m_142621000 {
namespace bnet {

class BaseTarget_142621000 {};
class DerivedSource_142621000 : public BaseTarget_142621000 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_142621000> FUN_142621000(
    bnet::UniquePtr<bnet::DerivedSource_142621000>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142621000*))
{
    bnet::UniquePtr<bnet::DerivedSource_142621000> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142621000>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142621000>(static_cast<bnet::BaseTarget_142621000*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142621000

// @f4 0x142621030
namespace f4m_142621030 {
extern const char DAT_1425fbb30[];
void FUN_142621000(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142621030(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142621000(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_142621030

// @f4 0x142621120
namespace f4m_142621120 {
extern void (*DAT_1465a34c0)(void*);
void FUN_1426240b0(void* self);
void FUN_142624590(void* self);

struct RawVec142621120
{
	void* m_begin;
	void* m_end;
	void* m_cap;

	__forceinline void Tidy()
	{
		if (m_begin) {
			DAT_1465a34c0(m_begin);
			m_begin = nullptr;
			m_end = nullptr;
			m_cap = nullptr;
		}
	}
};

struct Vec142621120 : RawVec142621120
{
	__forceinline ~Vec142621120() { Tidy(); }
};

struct Entry142621120
{
	RawVec142621120 data;
	char body[0x178 - sizeof(RawVec142621120)];
};

struct TableBase142621120
{
	__forceinline ~TableBase142621120() { FUN_1426240b0(this); }
};

struct Table142621120 : TableBase142621120
{
	void* first;
	void* last;
	char pad10[0x8];
	uint64_t count;
	Entry142621120 entries[1];

	__forceinline ~Table142621120()
	{
		if (first == last) {
			for (uint64_t i = 0; i < count; ++i)
				entries[i].data.Tidy();
		} else {
			FUN_142624590(this);
		}
		count = 0;
	}
};

struct Record142621120
{
	Vec142621120 data;
	char head[0x68 - sizeof(RawVec142621120)];
	Table142621120 table;
	char tail[0x4f0 - 0x68 - sizeof(Table142621120)];
	__forceinline ~Record142621120() {}
};

// src: PC_PDB_2019 0x142621120
void FUN_142621120(Record142621120* first, Record142621120* last)
{
	for (; first != last; ++first) {
		if (first)
			first->~Record142621120();
	}
}
}   // namespace f4m_142621120

// @f4 0x142621200
namespace f4m_142621200 {
// One entry of the array walked by FUN_142621200: a reference-counted block whose
// first three pointers are cleared once its payload has been released.  src: reasoned name
struct Entry
{
    void* m_pPayload;       // +0x00
    void* m_pUnknown08;     // +0x08
    void* m_pUnknown10;     // +0x10
    uint8_t m_unknown18[0x160];
};

// Releases the payload of one entry.  src: reasoned name
extern "C" void (*DAT_1465a34c0)(void*);

// Releases the payloads of an array of entries.  src: reasoned name
void FUN_142621200(Entry* first, Entry* last)
{
    for (Entry* entry = first; entry != last; ++entry)
    {
        if (entry != NULL && entry->m_pPayload != NULL)
        {
            DAT_1465a34c0(entry->m_pPayload);
            entry->m_pPayload = NULL;
            entry->m_pUnknown08 = NULL;
            entry->m_pUnknown10 = NULL;
        }
    }
}
}   // namespace f4m_142621200

// @f4 0x142621260
namespace f4m_142621260 {
struct BufferOwner
{
    char* begin;
    char* end;
    char* capacityEnd;

    void Release()
    {
        if (begin)
        {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }

    static void (*DAT_1465a34c0)(void*);
};

void FUN_142621260(char* first, char* last)
{
    const size_t recordSize = 0x178;
    for (; first != last; first += recordSize)
    {
        BufferOwner* buffer = reinterpret_cast<BufferOwner*>(first);
        if (buffer)
            buffer->Release();
    }
}
}   // namespace f4m_142621260

// @f4 0x1426212d0
namespace f4m_1426212d0 {
struct _Vec_1426212d0 {
    void* first;
    void* last;
    void* end;
};

struct _Elem_1426212d0 {
    _Vec_1426212d0 a;
    uint8_t pad18[0x58];
    _Vec_1426212d0 b;
    uint8_t pad_tail[0x138];
};

extern "C" {
extern void (* const DAT_1465a34c0)(void*);
}

static __forceinline void ClearVec_1426212d0(_Vec_1426212d0* v) {
    if (v->first) {
        DAT_1465a34c0(v->first);
        v->first = 0;
        v->last = 0;
        v->end = 0;
    }
}

static __forceinline void DestroyElem_1426212d0(_Elem_1426212d0* e) {
    if (e) {
        ClearVec_1426212d0(&e->b);
        ClearVec_1426212d0(&e->a);
    }
}

// Destroys vector pairs across [0x70] stride 0x1c0.
// src: reasoned name
void DestroyRange_1426212d0(_Elem_1426212d0* first, _Elem_1426212d0* last) {
    for (; first != last; ++first) {
        DestroyElem_1426212d0(first);
    }
}
}   // namespace f4m_1426212d0

// @f4 0x142621370
namespace f4m_142621370 {
extern void (*DAT_1465a34c0)(void* allocation);

struct BufferStorage
{
    ~BufferStorage() throw() // Q14: The buffer release is nonthrowing.
    {
        if (begin)
        {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* begin;
    void* end;
    void* capacity;
};

struct InlineItem;
struct InlineItemStorage;
struct ItemStorage;

void FUN_1426234b0(InlineItemStorage* storage, InlineItem* first, InlineItem* last);
void FUN_142623d60(ItemStorage* storage, InlineItem* first, InlineItem* last);

struct ItemStorage
{
    ~ItemStorage()
    {
        if (first)
        {
            FUN_142623d60(this, first, last);
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    InlineItem* first;
    InlineItem* last;
    InlineItem* limit;
};

struct InlineItemStorage : ItemStorage
{
    ~InlineItemStorage()
    {
        InlineItem* begin = first;
        InlineItem* end = last;
        if (begin == end)
            FUN_1426234b0(this, begin, end);
        else
        {
            FUN_142623d60(this, begin, end);
            last = first;
        }
        inlineCount = 0;
    }

    size_t inlineCount;
    uint64_t inlineStorage[0x4F8 / sizeof(uint64_t)];
};

struct OptionalBuffers
{
    BufferStorage firstBuffer;
    char pad18[0x18];
    BufferStorage secondBuffer;
    char pad48[0x20];
    BufferStorage thirdBuffer;
    char pad80[0x58];
};

template <class T>
struct OptionalStorage
{
    ~OptionalStorage()
    {
        if (engaged)
        {
            reinterpret_cast<T*>(storage)->~T();
            engaged = false;
        }
    }

    uint64_t storage[sizeof(T) / sizeof(uint64_t)];
    bool engaged;
};

struct RangeElement
{
    char pad00[0x20];
    BufferStorage buffer;
    char pad38[0xE0];
    InlineItemStorage items;
    OptionalStorage<OptionalBuffers> optionalBuffers;
};

void FUN_142621370(RangeElement* first, RangeElement* last)
{
    for (; first != last; ++first)
    {
        if (first)
            first->~RangeElement();
    }
}
}   // namespace f4m_142621370

// @f4 0x1426214d0
namespace f4m_1426214d0 {
typedef uint8_t SlotStorageBFE0[0xbfe0];
extern void FUN_142622920(SlotStorageBFE0*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStrideBFE0(SlotStorageBFE0* begin, SlotStorageBFE0* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            FUN_142622920(begin);
        }
    }
}
}   // namespace f4m_1426214d0

// @f4 0x142621510
namespace f4m_142621510 {
typedef uint8_t SlotStorageBFE0[0xbfe0];
extern void FUN_142622920(SlotStorageBFE0*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStrideBFE0_142621510(SlotStorageBFE0* begin, SlotStorageBFE0* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            FUN_142622920(begin);
        }
    }
}
}   // namespace f4m_142621510

// @f4 0x142621550
namespace f4m_142621550 {
typedef uint8_t SlotStorage330[0x330];
extern void FUN_142622cb0(SlotStorage330*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride330(SlotStorage330* begin, SlotStorage330* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            FUN_142622cb0(begin);
        }
    }
}
}   // namespace f4m_142621550

// @f4 0x142621590
namespace f4m_142621590 {
typedef uint8_t SlotStorage330[0x330];
extern void FUN_142622cb0(SlotStorage330*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride330_142621590(SlotStorage330* begin, SlotStorage330* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            FUN_142622cb0(begin);
        }
    }
}
}   // namespace f4m_142621590

// @f4 0x1426215d0
namespace f4m_1426215d0 {
extern "C" void (*DAT_1465a34c0)(void*);

struct FUN_1426215d0_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20[0x1a];
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
};

extern "C" void FUN_1426215d0(FUN_1426215d0_Struct* self, void* param_rdx, FUN_1426215d0_Struct* param_r8)
{
    if (param_r8 == nullptr)
        return;

    uint64_t ptr = param_r8->unkF0;
    if (ptr != 0)
    {
        DAT_1465a34c0(reinterpret_cast<void*>(ptr));
        param_r8->unkF0 = 0;
        param_r8->unkF8 = 0;
        param_r8->unk100 = 0;
    }

    uint64_t ptr2 = param_r8->unk08;
    if (ptr2 != 0)
    {
        DAT_1465a34c0(reinterpret_cast<void*>(ptr2));
        param_r8->unk08 = 0;
        param_r8->unk10 = 0;
        param_r8->unk18 = 0;
    }
}
}   // namespace f4m_1426215d0

// @f4 0x142621650
namespace f4m_142621650 {
struct ArrayBuffer
{
    void* data;
    uint64_t unknown008;
    uint64_t unknown010;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void FUN_142621650(void* object, void* context, ArrayBuffer* buffer)
{
    if (buffer != NULL)
    {
        if (buffer->data != NULL)
        {
            DAT_1465a34c0(buffer->data);
            buffer->data = NULL;
            buffer->unknown008 = 0;
            buffer->unknown010 = 0;
        }
    }
}
}   // namespace f4m_142621650

// @f4 0x142621680
namespace f4m_142621680 {
extern "C" void (*DAT_1465a34c0)(void*);

struct FUN_142621680_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
};

extern "C" void FUN_142621680(FUN_142621680_Struct* self, void* param_rdx, FUN_142621680_Struct* param_r8)
{
    if (param_r8 == nullptr)
        return;

    void* p70 = reinterpret_cast<void*>(param_r8->unk70);
    if (p70 != nullptr)
    {
        DAT_1465a34c0(p70);
        param_r8->unk70 = 0;
        param_r8->unk78 = 0;
        param_r8->unk80 = 0;
    }

    void* p00 = reinterpret_cast<void*>(param_r8->unk00);
    if (p00 != nullptr)
    {
        DAT_1465a34c0(p00);
        param_r8->unk00 = 0;
        param_r8->unk08 = 0;
        param_r8->unk10 = 0;
    }
}
}   // namespace f4m_142621680

// @f4 0x142621780
namespace f4m_142621780 {
extern "C" void* DAT_1465a34c0;

struct Cls_142621780 {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
    void* ptr18;
    uint8_t unk20[0xd0];
    void* ptrf0;
    void* ptrf8;
    void* ptr100;
};

extern "C" void FUN_142621780(Cls_142621780* self, Cls_142621780* obj)
{
    if (obj == nullptr) {
        return;
    }
    void* p = obj->ptrf0;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        obj->ptrf0 = nullptr;
        obj->ptrf8 = nullptr;
        obj->ptr100 = nullptr;
    }
    void* q = obj->ptr08;
    if (q != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(q);
        obj->ptr08 = nullptr;
        obj->ptr10 = nullptr;
        obj->ptr18 = nullptr;
    }
}
}   // namespace f4m_142621780

// @f4 0x1426217f0
namespace f4m_1426217f0 {
extern "C" void* DAT_1465a34c0;

struct Cls_142621780 {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
    void* ptr18;
    uint8_t unk20[0xd0];
    void* ptrf0;
    void* ptrf8;
    void* ptr100;
};

extern "C" void FUN_1426217f0(Cls_142621780* self, Cls_142621780* obj)
{
    if (obj == nullptr) {
        return;
    }
    void* p = obj->ptrf0;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        obj->ptrf0 = nullptr;
        obj->ptrf8 = nullptr;
        obj->ptr100 = nullptr;
    }
    void* q = obj->ptr08;
    if (q != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(q);
        obj->ptr08 = nullptr;
        obj->ptr10 = nullptr;
        obj->ptr18 = nullptr;
    }
}
}   // namespace f4m_1426217f0

// @f4 0x142621880
namespace f4m_142621880 {
typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

struct ArrayBuffer
{
    void* data;
    uint64_t unknown008;
    uint64_t unknown010;
};

void FUN_142621880(void* userData, ArrayBuffer* buffer)
{
    if (buffer != NULL)
    {
        if (buffer->data != NULL)
        {
            DAT_1465a34c0(buffer->data);
            buffer->data = NULL;
            buffer->unknown008 = 0;
            buffer->unknown010 = 0;
        }
    }
}
}   // namespace f4m_142621880

// @f4 0x1426218b0
namespace f4m_1426218b0 {
extern void* DAT_1465a34c0;

void FUN_1426218b0(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace f4m_1426218b0

// @f4 0x1426218e0
namespace f4m_1426218e0 {
// The heap release routine reached through this global slot.
extern unsigned __int64 DAT_1465a34c0;

// A heap block owned by the object: the allocation plus its bookkeeping.
struct OwnedBlock
{
    void* data;
    unsigned __int64 count;
    unsigned __int64 capacity;
};

struct OwnerObject
{
    OwnedBlock primary;                // 0x000
    char pad_18[0x58];                 // 0x018
    OwnedBlock secondary;              // 0x070
};

// Clears both owned blocks; a null object is ignored.
void FUN_1426218e0(void* a1, OwnerObject* self)
{
    if (self != nullptr)
    {
        if (self->secondary.data != nullptr)
        {
            ((void (*)(void*))DAT_1465a34c0)(self->secondary.data);
            self->secondary.data = nullptr;
            self->secondary.count = 0;
            self->secondary.capacity = 0;
        }
        if (self->primary.data != nullptr)
        {
            ((void (*)(void*))DAT_1465a34c0)(self->primary.data);
            self->primary.data = nullptr;
            self->primary.count = 0;
            self->primary.capacity = 0;
        }
    }
}
}   // namespace f4m_1426218e0

// @f4 0x142621940
namespace f4m_142621940 {
extern "C" void (__fastcall *DAT_1465a34c0)(void* ptr);

struct _Vec_142621940 {
    void* ptr;
    void* end;
    void* cap;
};

struct _Pair_142621940 {
    _Vec_142621940 a;
    uint8_t pad18[0x58];
    _Vec_142621940 b;
};

// Releases both vector buffers in the pair if non-null and zeroes their bounds.
// src: reasoned name
void FreePair_142621940(void* unused, _Pair_142621940* p) {
    if (p) {
        if (p->b.ptr) {
            DAT_1465a34c0(p->b.ptr);
            p->b.ptr = 0;
            p->b.end = 0;
            p->b.cap = 0;
        }
        if (p->a.ptr) {
            DAT_1465a34c0(p->a.ptr);
            p->a.ptr = 0;
            p->a.end = 0;
            p->a.cap = 0;
        }
    }
}
}   // namespace f4m_142621940

// @f4 0x142621a40
namespace f4m_142621a40 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_142625850;
void FUN_14260e0f0(SmallVec_142625850* self, size_t cap);
void FUN_142610640(SmallVec_142625850* self, const char* const* val);

struct SmallVec_142625850 {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            FUN_142610640(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                FUN_14260e0f0(this, next);
                FUN_142610640(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_142625850 {
    uint8_t unk00[0x18];
    ~CbSlot_142625850();
};

struct CbBase_142625850 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142625850 Clone() const;
};

struct Member215d8_142625850;
void FUN_142674c80(Member215d8_142625850* self);
struct Member215d8_142625850 {
    uint8_t unk00[0x1070];
    Member215d8_142625850() { FUN_142674c80(this); }
    ~Member215d8_142625850();
};

struct HttpRequestBase_142625850;
void FUN_14267e320(HttpRequestBase_142625850* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142625850 {
    virtual ~HttpRequestBase_142625850();
    uint8_t unk08[0x1158];
    SmallVec_142625850 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142625850(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142623100 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector_142621a40 {};
}
class HttpResponseInfo;
class UgcPagedContentListResult;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class HttpRequest : public HttpRequestBase_142625850 {
public:
    Member215d8_142625850 m_215d8;
    CbSlot_142625850 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7)
    : HttpRequestBase_142625850(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142623100*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_142621a40

// @f4 0x142621ee0
namespace f4m_142621ee0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142621ee0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142621ee0

// @f4 0x142621f10
namespace f4m_142621f10 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142621f10(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142621f10

// @f4 0x142621f40
namespace f4m_142621f40 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142621f40(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142621f40

// @f4 0x142621f70
namespace f4m_142621f70 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142621f70(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142621f70

// @f4 0x142621fa0
namespace f4m_142621fa0 {
extern void (*DAT_1465a34c0)(void* memory);   // free routine

struct Buffer_142621fa0
{
    void* data;                 // 0x00
    uint64_t size;              // 0x08
    uint64_t capacity;          // 0x10
};

// Frees the buffer's memory through the free routine and clears it.
void FUN_142621fa0(Buffer_142621fa0* buffer)
{
    if (buffer->data)
    {
        DAT_1465a34c0(buffer->data);
        buffer->data = 0;
        buffer->size = 0;
        buffer->capacity = 0;
    }
}
}   // namespace f4m_142621fa0

// @f4 0x142621fd0
namespace f4m_142621fd0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142621fd0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142621fd0
