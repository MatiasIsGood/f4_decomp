// src/f4staging/f4blk_142620000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <vector>
#include <new>
#include <stdint.h>
#include <cstdint>

// @f4 0x142623060
namespace f4m_142623060 {
void FUN_142622920(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142623060(void* apArg1, int apArg2)
{
    FUN_142622920(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142623060

// @f4 0x142623090
namespace f4m_142623090 {
// VS2012 CRT aligned-allocation free (direct call, C++ mangled).
void FreeDefaultAlignedAllocation(void*);

// Stand-in (Q5 flagged until include/ has the class): object + release callback.
struct Cls142623090 {
    void* f00;              // +0x00 object handed to the callback
    void (*cb)(void*);      // +0x08 release callback (null checked)

    Cls142623090* FUN_142623090(int flags);
};

Cls142623090* Cls142623090::FUN_142623090(int flags)
{
    if (cb) {
        cb(f00);
    }
    f00 = 0;
    if (flags & 1) {
        FreeDefaultAlignedAllocation(this);
    }
    return this;
}
}   // namespace f4m_142623090

// @f4 0x1426230d0
namespace f4m_1426230d0 {
void FUN_142622cb0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426230d0(void* apArg1, int apArg2)
{
    FUN_142622cb0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426230d0

// @f4 0x1426234b0
namespace f4m_1426234b0 {
extern "C" void* DAT_1465a34c0;

struct Cls_1426234b0 {
    uint8_t unk00[0x18];
    uint64_t count;
};

extern "C" void FUN_1426234b0(Cls_1426234b0* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x120;
        do {
            void* p1 = *reinterpret_cast<void**>(rbx - 0x10);
            if (p1 != nullptr) {
                reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p1);
                *reinterpret_cast<void**>(rbx - 0x10) = nullptr;
                *reinterpret_cast<void**>(rbx - 8) = nullptr;
                *reinterpret_cast<void**>(rbx) = nullptr;
            }
            void* p2 = *reinterpret_cast<void**>(rbx - 0xf8);
            if (p2 != nullptr) {
                reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p2);
                *reinterpret_cast<void**>(rbx - 0xf8) = nullptr;
                *reinterpret_cast<void**>(rbx - 0xf0) = nullptr;
                *reinterpret_cast<void**>(rbx - 0xe8) = nullptr;
            }
            ++i;
            rbx += 0x4f8;
        } while (i < self->count);
    }
}
}   // namespace f4m_1426234b0

// @f4 0x142623550
namespace f4m_142623550 {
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
    void destroy(T* ptr) { if (ptr) ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}

struct FixedString70
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[70];
};

struct FixedString300
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[300];
};

struct MediaImageFile
{
    FixedString300 m_url;
    int m_format;
    unsigned __int64 m_fileSize;
    unsigned __int64 m_size;
    unsigned __int64 m_width;
    unsigned __int64 m_height;
};
}

typedef std::vector<bnet::MediaImageFile, bnet::_impl::StdAllocator<bnet::MediaImageFile> > MediaImageFileVec;

extern void (*DAT_1465a34c0)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    DAT_1465a34c0(ptr);
}

struct MediaImageFileVector : MediaImageFileVec
{
    unsigned __int64 m_size;
    unsigned char m_buffer[1128];

    void FUN_142624590();

    void ClearStaticBuffer()
    {
        for (size_t i = 0; i < m_size; ++i)
            ((bnet::MediaImageFile*)m_buffer)[i].~MediaImageFile();
    }

    void Clear()
    {
        if (this->_Myfirst == this->_Mylast)
            ClearStaticBuffer();
        else
            FUN_142624590();
        m_size = 0;
    }

    ~MediaImageFileVector() { Clear(); }
};

struct MediaImage
{
    bnet::FixedString70 m_name;
    MediaImageFileVector m_files;
};

typedef std::vector<MediaImage, bnet::_impl::StdAllocator<MediaImage> > MediaImageVec;

struct MediaImageVector : MediaImageVec
{
    unsigned __int64 m_size;
    unsigned char m_buffer[12640];

    void FUN_142623550();
};

void MediaImageVector::FUN_142623550()
{
    for (size_t i = 0; i < m_size; ++i)
        ((MediaImage*)m_buffer)[i].~MediaImage();
}
}   // namespace f4m_142623550

// @f4 0x142623690
namespace f4m_142623690 {
// The callback that frees an element's owned resource.  src: reasoned name
extern "C" void (*DAT_1465a34c0)(void* resource);

// One 0x178-byte element: three owned pointers followed by inline payload.  src: reasoned name
struct ArrayElement {
    void* resource;        // 0x00
    void* field08;         // 0x08
    void* field10;         // 0x10
    char payload[0x160];   // 0x18
};

// The owning container: a count at 0x18 and the elements at 0x20.  src: reasoned name
struct ElementContainer {
    char pad00[0x18];
    uint64_t count;        // 0x18
    ArrayElement elements[1];
};

// Releases every element's resource and clears its pointers.  src: reasoned name
void ClearElementResources(ElementContainer* self)
{
    for (uint64_t i = 0; i < self->count; ++i)
    {
        ArrayElement* element = &self->elements[i];
        if (element->resource != NULL)
        {
            DAT_1465a34c0(element->resource);
            element->resource = NULL;
            element->field08 = NULL;
            element->field10 = NULL;
        }
    }
}
}   // namespace f4m_142623690

// @f4 0x142623700
namespace f4m_142623700 {
extern "C" void (*DAT_1465a34c0)(void*);

struct FUN_142623700_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t count;
    uint8_t unk20[0x70];
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
};

extern "C" void FUN_142623700(FUN_142623700_Struct* self)
{
    uint64_t i = 0;
    if (self->count > 0)
    {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x90;
        do
        {
            void* a = *reinterpret_cast<void**>(p);
            if (a != nullptr)
            {
                DAT_1465a34c0(a);
                *reinterpret_cast<void**>(p) = nullptr;
                *reinterpret_cast<void**>(p + 8) = nullptr;
                *reinterpret_cast<void**>(p + 0x10) = nullptr;
            }
            void* b = *reinterpret_cast<void**>(p - 0x70);
            if (b != nullptr)
            {
                DAT_1465a34c0(b);
                *reinterpret_cast<void**>(p - 0x70) = nullptr;
                *reinterpret_cast<void**>(p - 0x68) = nullptr;
                *reinterpret_cast<void**>(p - 0x60) = nullptr;
            }
            ++i;
            p += 0x1c0;
        } while (i < self->count);
    }
}
}   // namespace f4m_142623700

// @f4 0x142623790
namespace f4m_142623790 {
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
    void destroy(T* ptr) { if (ptr) ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}

struct FixedString16
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[16];
};

struct FixedString80
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[80];
};

struct FixedString200
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[200];
};

struct FixedString1000
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[1000];
};

struct CurrencyInfo
{
    FixedString16 m_currency;
    FixedString16 m_currencyType;
    unsigned __int64 m_currencyId;
    FixedString80 m_currencyExternalId;
};

struct OptionalCurrencyInfo
{
    std::_Align_type<double, 216> m_data;
    bool m_hasData;

    ~OptionalCurrencyInfo()
    {
        if (m_hasData)
        {
            ((CurrencyInfo*)&m_data)->~CurrencyInfo();
            m_hasData = false;
        }
    }
};

struct AssociatedMedia
{
    unsigned __int64 m_id;
    FixedString200 m_tag;
    FixedString1000 m_url;
};
}

struct AssociatedMediaVec
{
    bnet::AssociatedMedia* _Myfirst;
    bnet::AssociatedMedia* _Mylast;
    bnet::AssociatedMedia* _Myend;

    void FUN_142623d60(bnet::AssociatedMedia* first, bnet::AssociatedMedia* last);

    ~AssociatedMediaVec()
    {
        if (_Myfirst)
        {
            FUN_142623d60(_Myfirst, _Mylast);
            bnet::_impl::StdAllocator<bnet::AssociatedMedia>().deallocate(_Myfirst, 0);
            _Myfirst = 0;
            _Mylast = 0;
            _Myend = 0;
        }
    }
};

extern void (*DAT_1465a34c0)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    DAT_1465a34c0(ptr);
}

struct AssociatedMediaVector : AssociatedMediaVec
{
    unsigned __int64 m_size;
    unsigned char m_buffer[1272];

    void FUN_1426234b0();

    void Clear()
    {
        if (this->_Myfirst == this->_Mylast)
            FUN_1426234b0();
        else
        {
            FUN_142623d60(this->_Myfirst, this->_Mylast);
            this->_Mylast = this->_Myfirst;
        }
        m_size = 0;
    }

    ~AssociatedMediaVector() { Clear(); }
};

struct Price
{
    unsigned __int64 m_id;
    unsigned __int64 m_amount;
    unsigned __int64 m_originalAmount;
    bool m_isOnSale;
    bnet::FixedString200 m_tag;
    __int64 m_startTime;
    __int64 m_endTime;
    AssociatedMediaVector m_media;
    bnet::OptionalCurrencyInfo m_currencyInfo;
};

typedef std::vector<Price, bnet::_impl::StdAllocator<Price> > PriceVec;

struct PriceVector : PriceVec
{
    unsigned __int64 m_size;
    unsigned char m_buffer[14464];

    void FUN_142623790();
};

void PriceVector::FUN_142623790()
{
    for (size_t i = 0; i < m_size; ++i)
        ((Price*)m_buffer)[i].~Price();
}
}   // namespace f4m_142623790

// @f4 0x1426238f0
namespace f4m_1426238f0 {
void FUN_142622920(void* pEntry);

// One 0xBFE0-byte entry of the array this function tears down.  src: reasoned name
struct EntryBlock
{
    uint8_t m_uiData[0xBFE0];
};

// A counted array of entry blocks.  src: reasoned name
struct EntryArray
{
    uint8_t m_uiUnk00[0x18];
    uint64_t m_uiCount;         // 0x18
    EntryBlock m_kEntries[1];   // 0x20
};

// Releases everything the entry blocks still hold.  src: reasoned name
void ClearEntryArray(EntryArray* pArray)
{
    for (uint64_t i = 0; i < pArray->m_uiCount; ++i)
        FUN_142622920(&pArray->m_kEntries[i]);
}
}   // namespace f4m_1426238f0

// @f4 0x142623940
namespace f4m_142623940 {
extern "C" void FUN_142622cb0(void* self);

struct FUN_142623940_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t count;
    uint8_t  data[0x330];
};

extern "C" void FUN_142623940(FUN_142623940_Struct* self)
{
    uint64_t i = 0;
    if (self->count > i) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x20;
        do {
            FUN_142622cb0(p);
            ++i;
            p += 0x330;
        } while (i < self->count);
    }
}
}   // namespace f4m_142623940

// @f4 0x142623990
namespace f4m_142623990 {
// An object with a byte flag at +0xd8.  src: reasoned name
struct Object {
    char unknown000[0xd8];
    uint8_t flag;

    void FUN_142623990();
};

void FUN_1426121d0(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::FUN_142623990()
{
    FUN_1426121d0(this);
    flag = 0;
}
}   // namespace f4m_142623990

// @f4 0x1426239b0
namespace f4m_1426239b0 {
struct InnerData
{
    uint8_t unknown000[0x258];
    uint8_t unknown258;
};

struct OuterObject
{
    uint8_t unknown000[0x22648];
    InnerData* unknown22648;
};

uint8_t* FUN_14267f480(OuterObject* object);

uint8_t* FUN_1426239b0(OuterObject* object)
{
    InnerData* data = object->unknown22648;
    if (data != NULL)
        return &data->unknown258;
    return FUN_14267f480(object);
}
}   // namespace f4m_1426239b0

// @f4 0x1426239d0
namespace f4m_1426239d0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_1426239d0(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_1426239d0

// @f4 0x1426239f0
namespace f4m_1426239f0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_1426239f0(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426239f0

// @f4 0x142623a00
namespace f4m_142623a00 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_142623a00(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142623a00

// @f4 0x142623a10
namespace f4m_142623a10 {
// Returns the value it is given unchanged.
void* FUN_142623a10(void* value)
{
    return value;
}
}   // namespace f4m_142623a10

// @f4 0x142623a20
namespace f4m_142623a20 {
void* FUN_142623a20(void* value)
{
    return value;
}
}   // namespace f4m_142623a20

// @f4 0x142623a30
namespace f4m_142623a30 {
void* FUN_142623a30(void* value)
{
    return value;
}
}   // namespace f4m_142623a30

// @f4 0x142623a40
namespace f4m_142623a40 {
// Returns its argument unchanged.
void* FUN_142623a40(void* object)
{
    return object;
}
}   // namespace f4m_142623a40

// @f4 0x142623a50
namespace f4m_142623a50 {
void* FUN_142623a50(void* value)
{
    return value;
}
}   // namespace f4m_142623a50

// @f4 0x142623a60
namespace f4m_142623a60 {
void* FUN_142623a60(void* value)
{
    return value;
}
}   // namespace f4m_142623a60

// @f4 0x142623a70
namespace f4m_142623a70 {
// Returns its argument unchanged.
void* FUN_142623a70(void* object)
{
    return object;
}
}   // namespace f4m_142623a70

// @f4 0x142623a80
namespace f4m_142623a80 {
void* FUN_142623a80(void* value)
{
    return value;
}
}   // namespace f4m_142623a80

// @f4 0x142623a90
namespace f4m_142623a90 {
void* FUN_142623a90(void* value)
{
    return value;
}
}   // namespace f4m_142623a90

// @f4 0x142623aa0
namespace f4m_142623aa0 {
void* FUN_142623aa0(void* value)
{
    return value;
}
}   // namespace f4m_142623aa0

// @f4 0x142623ab0
namespace f4m_142623ab0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142623ab0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142623ab0

// @f4 0x142623ac0
namespace f4m_142623ac0 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142623ac0(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142623ac0

// @f4 0x142623ad0
namespace f4m_142623ad0 {
class TESForm {
public:
    bool FUN_142623ad0();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142623ad0()
{
    return vtable != unk08;
}
}   // namespace f4m_142623ad0

// @f4 0x142623ae0
namespace f4m_142623ae0 {
class TESForm {
public:
    bool FUN_142623ae0();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142623ae0()
{
    return vtable != unk08;
}
}   // namespace f4m_142623ae0

// @f4 0x142623af0
namespace f4m_142623af0 {
struct SubObject
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
};

struct Object
{
    uint8_t unknown000[0x248];
    SubObject sub;
};

struct Root
{
    uint8_t unknown000[0x22648];
    Object* unknown22648;
};

void FUN_14260caf0(SubObject* sub);

void FUN_142623af0(Root* root)
{
    Object* object = root->unknown22648;
    if (object->sub.unknown008 != 0)
        return;
    SubObject* sub = &object->sub;
    sub->unknown008 = 0;
    sub->unknown010 = 0;
    FUN_14260caf0(sub);
}
}   // namespace f4m_142623af0

// @f4 0x142623b20
namespace f4m_142623b20 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_142623b20(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_142623b20

// @f4 0x142623b30
namespace f4m_142623b30 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_142621030(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_142623b30(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_142621030(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_142623b30

// @f4 0x142623b70
namespace f4m_142623b70 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142623b70(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142623b70

// @f4 0x142623cd0
namespace f4m_142623cd0 {
void FUN_142623cd0(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142623cd0

// @f4 0x142623ce0
namespace f4m_142623ce0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_142623ce0(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_142623ce0

// @f4 0x142623cf0
namespace f4m_142623cf0 {
struct Obj {
    char m_pad[1];
};
void* FUN_142623cf0(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x4f8; }
}   // namespace f4m_142623cf0

// @f4 0x142623d00
namespace f4m_142623d00 {
struct Obj {
    char m_pad[1];
};
void* FUN_142623d00(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x4f0; }
}   // namespace f4m_142623d00

// @f4 0x142623d10
namespace f4m_142623d10 {
struct Obj {
    char m_pad[1];
};
void* FUN_142623d10(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x178; }
}   // namespace f4m_142623d10

// @f4 0x142623d20
namespace f4m_142623d20 {
struct Obj {
    char m_pad[1];
};
void* FUN_142623d20(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x1c0; }
}   // namespace f4m_142623d20

// @f4 0x142623d30
namespace f4m_142623d30 {
struct Obj {
    char m_pad[1];
};
void* FUN_142623d30(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x710; }
}   // namespace f4m_142623d30

// @f4 0x142623d40
namespace f4m_142623d40 {
struct Obj {
    char m_pad[1];
};
void* FUN_142623d40(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0xbfe0; }
}   // namespace f4m_142623d40

// @f4 0x142623d50
namespace f4m_142623d50 {
struct Obj {
    char m_pad[1];
};
void* FUN_142623d50(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x330; }
}   // namespace f4m_142623d50

// @f4 0x142623e20
namespace f4m_142623e20 {
extern "C" void (__fastcall* DAT_1465a34c0)(void* p);

struct _142623e20_Item {
    void* a;
    void* b;
    void* c;
    uint8_t tail[0x160];
};

// src: reasoned name
void __fastcall DestroyRange_142623e20(_142623e20_Item* unused, _142623e20_Item* first, _142623e20_Item* last) {
    for (_142623e20_Item* it = first; it != last; ++it) {
        if (it && it->a) {
            DAT_1465a34c0(it->a);
            it->a = 0;
            it->b = 0;
            it->c = 0;
        }
    }
}
}   // namespace f4m_142623e20

// @f4 0x142623e80
namespace f4m_142623e80 {
struct _Vec_142623e80 {
    void* first;
    void* last;
    void* end;
};

struct _Elem_142623e80 {
    _Vec_142623e80 a;
    uint8_t pad18[0x58];
    _Vec_142623e80 b;
    uint8_t pad_tail[0x138];
};

extern "C" {
extern void (* const DAT_1465a34c0)(void*);
}

static __forceinline void ClearVec_142623e80(_Vec_142623e80* v) {
    if (v->first) {
        DAT_1465a34c0(v->first);
        v->first = 0;
        v->last = 0;
        v->end = 0;
    }
}

static __forceinline void DestroyElem_142623e80(_Elem_142623e80* e) {
    if (e) {
        ClearVec_142623e80(&e->b);
        ClearVec_142623e80(&e->a);
    }
}

// Destroys vector pairs across [0x70] stride 0x1c0.
// src: reasoned name
void DestroyRange_142623e80(void* unused, _Elem_142623e80* first, _Elem_142623e80* last) {
    for (; first != last; ++first) {
        DestroyElem_142623e80(first);
    }
}
}   // namespace f4m_142623e80

// @f4 0x142623f30
namespace f4m_142623f30 {
extern "C" void FUN_142622920(void* self);

extern "C" void FUN_142623f30(void* unused, uint8_t* begin, uint8_t* end)
{
    if (begin == end) {
        return;
    }
    uint8_t* p = begin;
    do {
        if (p != nullptr) {
            FUN_142622920(p);
        }
        p += 0xBFE0;
    } while (p != end);
}
}   // namespace f4m_142623f30

// @f4 0x142623f70
namespace f4m_142623f70 {
extern "C" void FUN_142622cb0(void* self);

extern "C" void FUN_142623f70(void* self, void* begin, void* end)
{
    if (begin == end) {
        return;
    }
    void* p = begin;
    do {
        if (p != nullptr) {
            FUN_142622cb0(p);
        }
        p = reinterpret_cast<uint8_t*>(p) + 0x330;
    } while (p != end);
}
}   // namespace f4m_142623f70
