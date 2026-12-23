// src/f4staging/f4blk_142620000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <new>

// @f4 0x142628020
namespace f4m_142628020 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142628020(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142628020

// @f4 0x142628060
namespace f4m_142628060 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142628060(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142628060

// @f4 0x1426280a0
namespace f4m_1426280a0 {
void FUN_14260cf40(void* self);

struct WidgetData {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    uint16_t unk20;
};

WidgetData* FUN_1426280a0(WidgetData* self)
{
    self->unk18 = 0;
    self->unk20 = 0;
    self->unk08 = self->unk00;
    FUN_14260cf40(self);
    return self;
}
}   // namespace f4m_1426280a0

// @f4 0x1426280d0
namespace f4m_1426280d0 {
void FUN_14260cf40(void*);

void* FUN_1426280d0(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0x18) = nullptr;
    *(uint16_t*)((uint8_t*)apArg1 + 0x20) = 0;
    void* ptr = *(void**)apArg1;
    *(void**)((uint8_t*)apArg1 + 8) = ptr;
    FUN_14260cf40(apArg1);
    return apArg1;
}
}   // namespace f4m_1426280d0

// @f4 0x142628100
namespace f4m_142628100 {
__int64 FUN_14259b740(const void* apString);
void FUN_1426287e0(void* apThis, const void* apString, __int64 aiLength);

void* FUN_142628100(void* apThis, const void* apString)
{
	FUN_1426287e0(apThis, apString, FUN_14259b740(apString) + 1);
	return apThis;
}
}   // namespace f4m_142628100

// @f4 0x142628140
namespace f4m_142628140 {
// Layout of the object operated on by FUN_142628140.
// Offset 0x00 and 0x08 hold pointers, 0x10 is unused here,
// 0x18 holds a 64-bit field and 0x20 a 16-bit field.
struct FUN_142628140_Target {
    void* first;
    void* second;
    uint64_t unused10;
    uint64_t clear18;
    uint16_t clear20;
};

// src: callee at 0x14260cf40, invoked with the object pointer in rcx.
extern "C" void FUN_14260cf40(FUN_142628140_Target* object);

FUN_142628140_Target* FUN_142628140(FUN_142628140_Target* object) {
    object->clear18 = 0;
    object->clear20 = 0;
    object->second = object->first;
    FUN_14260cf40(object);
    return object;
}
}   // namespace f4m_142628140

// @f4 0x142628170
namespace f4m_142628170 {
__int64 FUN_14259b740(const void* apString);
void FUN_1426287e0(void* apThis, const void* apString, __int64 aiLength);

void* FUN_142628170(void* apThis, const void* apString)
{
	FUN_1426287e0(apThis, apString, FUN_14259b740(apString) + 1);
	return apThis;
}
}   // namespace f4m_142628170

// @f4 0x1426281d0
namespace f4m_1426281d0 {
extern "C" {
    extern void* DAT_143053548;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426281d0 {
    ~Member_1426281d0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426281d0 {
    void* vftable;
    ~Base_1426281d0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426281d0 : public Base_1426281d0 {
    char unk08[0x215d0];
    Member_1426281d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426281d0() {
        vftable = &DAT_143053548;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426281d0(HttpRequest_1426281d0* p, unsigned int flags) {
    p->~HttpRequest_1426281d0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426281d0

// @f4 0x142628250
namespace f4m_142628250 {
void FUN_142627f90(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142628250(void* apArg1, int apArg2)
{
    FUN_142627f90(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142628250

// @f4 0x142628280
namespace f4m_142628280 {
void FUN_142627f90(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142628280(void* apArg1, int apArg2)
{
    FUN_142627f90(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142628280

// @f4 0x142628390
namespace f4m_142628390 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 4047;
    }

    void FUN_142628390(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[4048];
};

void FixedString::FUN_142628390(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_142628390

// @f4 0x142628580
namespace f4m_142628580 {
struct HttpResp_142628a10 {
    unsigned int transportState;
    int status;
};

class ReqHandler_142628a10 {
public:
    void OnHttpError(HttpResp_142628a10*);
};

int FUN_142682670(const HttpResp_142628a10*);
bool FUN_142682e30(const HttpResp_142628a10*);
unsigned __int64 FUN_142679c70(int, int);

namespace bnet {

class BaseCallback;

template<class T>
class UniquePtr {
public:
    T* pointer;
    UniquePtr(UniquePtr&&);
    ~UniquePtr();
};

struct UploadCallback {
    unsigned char callbackBase[16];
    bool hasStatus;
    unsigned int status;
    unsigned __int64 error;
    void SetStatus(unsigned int value) {
        hasStatus = true;
        status = value;
    }
};

}

bnet::UniquePtr<bnet::BaseCallback> FUN_142627b30(bnet::UniquePtr<bnet::UploadCallback>&&);

namespace bnet {

template<class Callback>
class UgcUploadRequest {
public:
    virtual ~UgcUploadRequest();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual UniquePtr<BaseCallback> OnError(unsigned __int64);

    unsigned char requestState[0x22640];
    UniquePtr<Callback> callback;

    UniquePtr<BaseCallback> ApplyResponse(HttpResp_142628a10&& response);
};

// src: RTTI ?$UgcUploadRequest@V?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@bnet@@@bnet
template<>
UniquePtr<BaseCallback> UgcUploadRequest<UploadCallback>::ApplyResponse(HttpResp_142628a10&& response) {
    reinterpret_cast<ReqHandler_142628a10*>(this)->OnHttpError(&response);
    int status = response.status;
    int code = FUN_142682670(&response);
    unsigned __int64 error = FUN_142679c70(status, code);
    if (FUN_142682e30(&response)) {
        if (response.status == 403) {
            callback.pointer->SetStatus(25);
        } else {
            callback.pointer->SetStatus(26);
        }
        return OnError(error);
    }
    callback.pointer->error = error;
    callback.pointer->SetStatus(24);
    return FUN_142627b30(static_cast<UniquePtr<UploadCallback>&&>(callback));
}

}
}   // namespace f4m_142628580

// @f4 0x1426286a0
namespace f4m_1426286a0 {
struct LargeObject
{
    uint8_t pad00[0x22648];
    void* unk22648;
};

void* FUN_14267f480();

void* FUN_1426286a0(LargeObject* obj)
{
    if (obj->unk22648 != 0)
        return (char*)obj->unk22648 + 0x248;
    return FUN_14267f480();
}
}   // namespace f4m_1426286a0

// @f4 0x1426286c0
namespace f4m_1426286c0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_1426286c0(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_1426286c0

// @f4 0x1426286e0
namespace f4m_1426286e0 {
struct Obj {
    char m_pad_0x0[0x22668];
    void* m_value;
};

void* FUN_1426286e0(Obj* self) { return self->m_value; }
}   // namespace f4m_1426286e0

// @f4 0x1426286f0
namespace f4m_1426286f0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_1426286f0(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426286f0

// @f4 0x142628700
namespace f4m_142628700 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint64_t SubtractQwordFieldsAt22670And22668(const uint64_t* fields) {
    return fields[17614] - fields[17613];
}
}   // namespace f4m_142628700

// @f4 0x142628710
namespace f4m_142628710 {
// Answers the block's secondary link.
void* FUN_142628710(void** block)
{
    return block[1];
}
}   // namespace f4m_142628710

// @f4 0x142628720
namespace f4m_142628720 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_142628720(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142628720

// @f4 0x142628730
namespace f4m_142628730 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142628730(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142628730

// @f4 0x142628740
namespace f4m_142628740 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* FUN_142628740(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_142628740

// @f4 0x142628750
namespace f4m_142628750 {
// Always true (a trivial override).
bool FUN_142628750()
{
    return true;
}
}   // namespace f4m_142628750

// @f4 0x142628760
namespace f4m_142628760 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142628760(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142628760

// @f4 0x142628770
namespace f4m_142628770 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_142628770() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_142628770() const
{
    return current - start != 0;
}
}   // namespace f4m_142628770

// @f4 0x142628780
namespace f4m_142628780 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void FUN_142628780(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace f4m_142628780

// @f4 0x1426287a0
namespace f4m_1426287a0 {
uint64_t FUN_14259b740(void* source);
uint64_t FUN_1426287e0(void* object, void* source, uint64_t count);

uint64_t FUN_1426287a0(void* object, void* source)
{
    uint64_t count = FUN_14259b740(source);
    return FUN_1426287e0(object, source, count + 1);
}
}   // namespace f4m_1426287a0

// @f4 0x142628980
namespace f4m_142628980 {
struct SubObject
{
    uint8_t unknown000[8];
    uint64_t unknown238;
    uint8_t unknown240;
};

struct Object
{
    uint8_t unknown000[0x238];
    SubObject sub;
};

struct Root
{
    uint8_t unknown000[0x22648];
    Object* unknown22648;
};

void FUN_14260caf0(SubObject* sub);

void FUN_142628980(Root* root)
{
    Object* object = root->unknown22648;
    if (object->sub.unknown238 != 0)
        return;
    SubObject* sub = &object->sub;
    sub->unknown238 = 0;
    sub->unknown240 = 0;
    FUN_14260caf0(sub);
}
}   // namespace f4m_142628980

// @f4 0x1426289b0
namespace f4m_1426289b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void FUN_1426289b0(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_1426289b0

// @f4 0x1426289c0
namespace f4m_1426289c0 {
struct Nested {
    uint8_t unknown000[0x18];
    void* unknown018;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_142627b30(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_1426289c0(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown018 = value;
    FUN_142627b30(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_1426289c0

// @f4 0x142628a00
namespace f4m_142628a00 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142628a00(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142628a00

// @f4 0x142628b60
namespace f4m_142628b60 {
void FUN_142628b60(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142628b60

// @f4 0x142628b70
namespace f4m_142628b70 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1425fc200(void*);

void FUN_142628b70(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m20);
}
}   // namespace f4m_142628b70

// @f4 0x142628b80
namespace f4m_142628b80 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_142628b80(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_142628b80

// @f4 0x142628b90
namespace f4m_142628b90 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOrFCF(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0xfcf;
}
}   // namespace f4m_142628b90

// @f4 0x142628bb0
namespace f4m_142628bb0 {
struct SmallBuffer_142628bb0
{
    uint16_t* begin;                 
    void* unk08;                     
    uint16_t* end;                   
    void* unk18;                     
    uint16_t inlineData[8];          
};

uint16_t* FUN_142628bb0(SmallBuffer_142628bb0* container)
{
    uint16_t* begin = container->begin;
    uint16_t* end = container->end;
    if ((size_t)(end - begin) > 0)
        return begin;
    return container->inlineData;
}
}   // namespace f4m_142628bb0

// @f4 0x142628bd0
namespace f4m_142628bd0 {
__int64 FUN_142628bd0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_142628bd0

// @f4 0x142628be0
namespace f4m_142628be0 {
// A block whose third pointer slot sits at offset 0x18.
struct OwnedBlockE {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the block's pointer field at 0x18.
void* FUN_142628be0(OwnedBlockE* self)
{
    return self->unk18;
}
}   // namespace f4m_142628be0

// @f4 0x142628bf0
namespace f4m_142628bf0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142628bf0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142628bf0

// @f4 0x142628c30
namespace f4m_142628c30 {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

typedef std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t> > WideVec;

void FUN_142609cc0(wchar_t* first, size_t count, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> >& al, wchar_t* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> > WideAlloc;

inline void UninitDefFillN(wchar_t* first, size_t count, WideAlloc& al, wchar_t* val, std::_Scalar_ptr_iterator_tag)
{
    FUN_142609cc0(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct WideVector : WideVec
{
    void FUN_14260f7e0(size_t count);
    void FUN_142610b40(size_t _Newsize);

};

struct FixedWideString_142628c30 : WideVector
{
    size_t m_size;
    wchar_t m_buffer[4048];

    void FUN_142628c30(size_t a_newSize);
};

void FixedWideString_142628c30::FUN_142628c30(size_t a_newSize)
{
    if (capacity() > 0)
    {
        FUN_142610b40(a_newSize + 1);
        m_size = a_newSize;
        return;
    }
    if (a_newSize > 4047)
    {
        FUN_142610b40(a_newSize + 1);
        memcpy(&*begin(), m_buffer, m_size + 1);
        m_size = a_newSize;
        return;
    }
    if (a_newSize > m_size)
    {
        memset(&m_buffer[m_size], 0, a_newSize - m_size + 1);
        m_size = a_newSize;
        return;
    }
    m_buffer[a_newSize] = 0;
    m_size = a_newSize;
}
}   // namespace f4m_142628c30

// @f4 0x142628de0
namespace f4m_142628de0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern char DAT_143053738[];
extern void* DAT_1430537b8[];
void FUN_142627d20(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* FUN_142628de0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	FUN_142627d20(apThis, auiArg1, auiArg2, auiArg3, auiArg4, auiArg5, auiArg6, DAT_143053738, auiArg7);
	apThis->pVtable = DAT_1430537b8;
	return apThis;
}
}   // namespace f4m_142628de0

// @f4 0x142628e60
namespace f4m_142628e60 {
void FUN_142627f90(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142628e60(void* apArg1, int apArg2)
{
    FUN_142627f90(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142628e60

// @f4 0x142628e90
namespace f4m_142628e90 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_1426848d0(Url* url, const char* key, const char* value);

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace UploadImageFile
{
// src: PDB 1.10.155 0x142628e90
Url BuildUrl(const char* mediaId)
{
    Url url("/ugc-content/upload-image");
    FUN_1426848d0(&url, "media_id", mediaId);
    return url;
}
}
}
}   // namespace f4m_142628e90

// @f4 0x142628ef0
namespace f4m_142628ef0 {
struct Headers_142628ef0 { char pad[1]; };

namespace bnet {
struct UgcRequestBase_FUN_14260aed0 {
    UgcRequestBase_FUN_14260aed0(int kind, void* p, const char* path, int flag, void* extra, bool b);
    virtual void v0();
    virtual ~UgcRequestBase_FUN_14260aed0();
    char pad[0x215d8 - 8];
    Headers_142628ef0 headers;
};

void FUN_14267e800(void* r);
void FUN_14267e8f0(void* r);
void FUN_14267eca0(void* r, void* url, bool b);
void FUN_14267e8d0(void* r, const char* ct);
void FUN_142675f20(Headers_142628ef0* h);
void FUN_142606a30(Headers_142628ef0* h, const char* name, void* value);
void FUN_142676060(Headers_142628ef0* h);

// src: RTTI
struct UgcAddVideoRequest : UgcRequestBase_FUN_14260aed0 {
    UgcAddVideoRequest(void* url, void* p, void* contentId, void* videoUrl, void* extra);
    virtual ~UgcAddVideoRequest();
};

UgcAddVideoRequest::UgcAddVideoRequest(void* url, void* p, void* contentId, void* videoUrl, void* extra)
    : UgcRequestBase_FUN_14260aed0(6, p, "/ugc-content/media/add-video", 1, extra, true)
{
    FUN_14267e800(this);
    FUN_14267e8f0(this);
    FUN_14267eca0(this, url, true);
    FUN_14267e8d0(this, "application/json");
    FUN_142675f20(&headers);
    FUN_142606a30(&headers, "content_id", contentId);
    FUN_142606a30(&headers, "video_url", videoUrl);
    FUN_142676060(&headers);
}
}
}   // namespace f4m_142628ef0

// @f4 0x142628fe0
namespace f4m_142628fe0 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142628fe0 {
    ~Member_142628fe0() {
        FUN_14260c2a0(this);
    }
};

struct Base_142628fe0 {
    void* vftable;
    ~Base_142628fe0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142628fe0 : public Base_142628fe0 {
    char unk08[0x215d0];
    Member_142628fe0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142628fe0();
};

// src: PDB 1.10.155
HttpRequest_142628fe0::~HttpRequest_142628fe0() {
    vftable = &DAT_143050228;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142628fe0
