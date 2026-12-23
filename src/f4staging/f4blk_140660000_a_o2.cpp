// src/f4staging/f4blk_140660000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string>
#include <stdint.h>
#include <string.h>
#include <stddef.h>
#include <new>
#include "MemoryManager.h"
#include <stdexcept>

// @f4 0x14066a1a0
namespace f4m_14066a1a0 {
extern "C" int FUN_141b7d440(void* a, void* b, int c, int d);
extern "C" bool FUN_140669e00(void* self, void* a, void* b);

struct Cls_14066a1a0 {
    uint8_t unk00[0x18];
    uint64_t unk18;
};

struct Ref_14066a1a0 {
    void** vtbl;
    uint8_t unk08[4];
    volatile long refCount;
};

extern "C" bool FUN_14066a1a0(Cls_14066a1a0* self, Cls_14066a1a0* other)
{
    bool result = false;
    void* local = nullptr;
    void* ptr;
    if (other->unk18 >= 0x10) {
        ptr = *reinterpret_cast<void**>(other);
    } else {
        ptr = other;
    }
    if (FUN_141b7d440(ptr, &local, 0, 0) == 0) {
        result = FUN_140669e00(self, other, &local);
    }
    Ref_14066a1a0* rc = static_cast<Ref_14066a1a0*>(local);
    if (rc != nullptr) {
        long eax = rc->refCount;
        long edx;
        long r8d;
        do {
            edx = eax;
            r8d = eax - 0x1000;
            eax = _InterlockedCompareExchange(&rc->refCount, r8d, eax);
        } while (eax != edx);
        if ((r8d & 0xfffff000) == 0) {
            void** vtbl = rc->vtbl;
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    return result;
}
}   // namespace f4m_14066a1a0

// @f4 0x14066a250
namespace f4m_14066a250 {
class BSResourceNiBinaryStream
{
public:
    virtual ~BSResourceNiBinaryStream();
    virtual bool IsValid() const;
    virtual void Seek(unsigned __int64 auiOffset);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(void* apBufferInfo);
    virtual unsigned __int64 DoRead(void* apData, unsigned __int64 auiSize);
    unsigned __int64 bytesTransferred;
    bool Read(void* apData, unsigned int auiSize, unsigned int auiNum)
    {
        unsigned int uiBytes = auiSize * auiNum;
        unsigned __int64 uiRead;
        switch (auiSize)
        {
            case 1:
            case 2:
            case 4:
                uiRead = DoRead(apData, uiBytes);
                break;
            default:
                uiRead = DoRead(apData, uiBytes);
                break;
        }
        bytesTransferred += uiRead;
        return uiBytes == (unsigned int)uiRead;
    }
};

class FutBinaryFileC
{
public:
    virtual ~FutBinaryFileC();
    std::string fileName;
    std::string fileId;
    void* pFile;
};

class BSResourceFaceGenBinaryFile : public FutBinaryFileC
{
    BSResourceNiBinaryStream* pStream;
public:
    virtual bool read(void* apData, unsigned int auiSize, unsigned int auiNum);
};

// src: PC_PDB_2019 0x14066a250
bool BSResourceFaceGenBinaryFile::read(void* apData, unsigned int auiSize, unsigned int auiNum)
{
    bool bResult = false;
    BSResourceNiBinaryStream* pStream = this->pStream;
    if (pStream)
    {
        bResult = pStream->Read(apData, auiSize, auiNum);
    }
    return bResult;
}
}   // namespace f4m_14066a250

// @f4 0x14066a2a0
namespace f4m_14066a2a0 {
struct Str_14066a2a0
{
    char buf[16];
    uint64_t size;
    uint64_t cap;
};

void FUN_140262680(Str_14066a2a0* dst, const void* src, uint64_t off, uint64_t count);
void FUN_14292da50(int code, Str_14066a2a0* s);

class BSResourceFaceGenBinaryFile
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool FUN_14066a2a0(void* buffer, uint32_t a, uint32_t b);
    virtual void v7();
    virtual bool Read(void* buffer, uint32_t flag, uint32_t size);
    virtual void v9();
    virtual void Fail();

    char fileName[0x50 - 0x8];   // 0x08
    void* handle;       // 0x50
};

bool BSResourceFaceGenBinaryFile::FUN_14066a2a0(void* buffer, uint32_t a, uint32_t b)
{
    if (handle)
    {
        bool ok = Read(buffer, 1, a * b);
        if (!ok)
        {
            Str_14066a2a0 s;
            s.cap = 0xf;
            s.size = 0;
            s.buf[0] = ok;
            FUN_140262680(&s, fileName, 0, (uint64_t)-1);
            FUN_14292da50(1, &s);
            Fail();
        }
        return ok;
    }
    return false;
}
}   // namespace f4m_14066a2a0

// @f4 0x14066a330
namespace f4m_14066a330 {
class DispatchInterface14066a330_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(int64_t) = 0;
};

uint8_t FUN_14066a330(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
        reinterpret_cast<DispatchInterface14066a330_13*>(value1)->Invoke(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2))));
        return 1;
    }
    return 0;
}
}   // namespace f4m_14066a330

// @f4 0x14066a360
namespace f4m_14066a360 {
class DispatchInterface14066a360_1a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void FUN_14066a360(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (value1 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x50) = 0;
        return;
    }
    reinterpret_cast<DispatchInterface14066a360_1a*>(value1)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = 0;
    return;
}
}   // namespace f4m_14066a360

// @f4 0x14066a390
namespace f4m_14066a390 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_14066a390(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14066a390

// @f4 0x14066a3a0
namespace f4m_14066a3a0 {
struct InnerData
{
    uint8_t unk00[0x8];
    int32_t value;
};

struct OuterData
{
    uint8_t unk00[0x10];
    InnerData* inner;
};

struct TargetStruct
{
    uint8_t unk00[0x50];
    OuterData* outer;
};

extern "C" int32_t FUN_14066a3a0(TargetStruct* self)
{
    if (self->outer != nullptr)
    {
        if (self->outer->inner != nullptr)
        {
            return self->outer->inner->value;
        }
    }

    return 0;
}
}   // namespace f4m_14066a3a0

// @f4 0x14066a3c0
namespace f4m_14066a3c0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14066a3c0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14066a3c0

// @f4 0x14066a3d0
namespace f4m_14066a3d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14066a3d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14066a3d0

// @f4 0x14066a460
namespace f4m_14066a460 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_14066a460(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14066a460

// @f4 0x14066a4b0
namespace f4m_14066a4b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14066a4b0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14066a4b0

// @f4 0x14066a520
namespace f4m_14066a520 {
extern uint32_t FUN_14066b170(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

bool FUN_14066a520(int64_t argument1,char *argument2)
{
  int value1;
  int64_t value2;

  if (*argument2 == '\0') {
    value2 = 0;
  }
  else {
    value2 = strlen(argument2);
  }
  value1 = FUN_14066b170((uint64_t)(argument1), (uint64_t)(0), (uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument2), (uint64_t)(value2));
  return value1 == 0;
}
}   // namespace f4m_14066a520

// @f4 0x14066a570
namespace f4m_14066a570 {
// A std::string-like value (VS2012 layout: buffer, then size at 0x10).
struct String_14066a570
{
    bool FUN_14066a570(const char* text) const; // operator!=

    char   buffer[0x10]; // 0x00
    size_t size;         // 0x10
    size_t capacity;     // 0x18
};

int FUN_14066b170(const String_14066a570* string, size_t offset, size_t count, const char* text, size_t length); // compare

bool String_14066a570::FUN_14066a570(const char* text) const
{
    size_t length = *text == 0 ? 0 : strlen(text);
    return FUN_14066b170(this, 0, size, text, length) != 0;
}
}   // namespace f4m_14066a570

// @f4 0x14066a5e0
namespace f4m_14066a5e0 {
extern "C" void* DAT_142c17928;

extern "C" void* FUN_14066a5e0(void* dst, void* src, void* end)
{
    size_t count = reinterpret_cast<uint8_t*>(src) - reinterpret_cast<uint8_t*>(dst);
    void* result = reinterpret_cast<uint8_t*>(end) + count;
    memmove(end, dst, count);
    return result;
}
}   // namespace f4m_14066a5e0

// @f4 0x14066a620
namespace f4m_14066a620 {
extern "C" void* DAT_142c17928;

extern "C" void* FUN_14066a620(void* dst, void* src, void* end)
{
    size_t count = reinterpret_cast<uint8_t*>(src) - reinterpret_cast<uint8_t*>(dst);
    void* result = reinterpret_cast<uint8_t*>(end) + count;
    memmove(end, dst, count);
    return result;
}
}   // namespace f4m_14066a620

// @f4 0x14066a6b0
namespace f4m_14066a6b0 {
void* FUN_14066a6b0(void* unused, char* first, char* last, char* dest)
{
    size_t n = last - first;
    return (char*)memmove(dest, first, n) + n;
}
}   // namespace f4m_14066a6b0

// @f4 0x14066a720
namespace f4m_14066a720 {
char* FUN_14066a720(const char* begin, const char* end, char* destination) {
    size_t count = end - begin;
    return (char*)memmove(destination, begin, count) + count;
}
}   // namespace f4m_14066a720

// @f4 0x14066a790
namespace f4m_14066a790 {
char* FUN_14066a790(const char* begin, const char* end, char* destination) {
    size_t count = end - begin;
    return (char*)memmove(destination, begin, count) + count;
}
}   // namespace f4m_14066a790

// @f4 0x14066a8b0
namespace f4m_14066a8b0 {
struct StringStorage
{
    enum { InlineCapacity = 15 };
    union
    {
        char inlineText[InlineCapacity + 1];
        char* heapText;
    };
    size_t length;
    size_t capacity;
};

StringStorage& FUN_140262680(StringStorage* destination, const StringStorage& source,
                            size_t offset, size_t count);

StringStorage* FUN_14066a8b0(StringStorage* destination, const StringStorage& source)
{
    destination->capacity = StringStorage::InlineCapacity;
    destination->length = 0;
    destination->inlineText[0] = '\0';
    FUN_140262680(destination, source, 0, static_cast<size_t>(-1));
    return destination;
}
}   // namespace f4m_14066a8b0

// @f4 0x14066a8f0
namespace f4m_14066a8f0 {
struct ByteVector_14066a8f0
{
    ByteVector_14066a8f0* FUN_14066a8f0(const ByteVector_14066a8f0* other);
    bool FUN_14066ad50(uint64_t count) throw();

    char* first;        // 0x00
    char* last;         // 0x08
    char* end;          // 0x10
};

struct ConstIterator_14066a8f0
{
    explicit ConstIterator_14066a8f0(const char* p) : ptr(p) {}
    const char& operator*() const { return *ptr; }
    ConstIterator_14066a8f0& operator++() { ++ptr; return *this; }
    bool operator!=(const ConstIterator_14066a8f0& o) const { return ptr != o.ptr; }
    const char* ptr;
};

static char* UninitializedCopy(ConstIterator_14066a8f0 src, ConstIterator_14066a8f0 srcEnd, char* dest)
{
    for (; src != srcEnd; ++dest, ++src)
        new (dest) char(*src);
    return dest;
}

ByteVector_14066a8f0* ByteVector_14066a8f0::FUN_14066a8f0(const ByteVector_14066a8f0* other)
{
    first = 0;
    last = 0;
    end = 0;
    if (FUN_14066ad50(other->last - other->first))
    {
        last = UninitializedCopy(ConstIterator_14066a8f0(other->first), ConstIterator_14066a8f0(other->last), first);
    }
    return this;
}
}   // namespace f4m_14066a8f0

// @f4 0x14066a960
namespace f4m_14066a960 {
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};
void FUN_14066b320(Object* apThis);

Object* FUN_14066a960(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	FUN_14066b320(apThis);
	return apThis;
}
}   // namespace f4m_14066a960

// @f4 0x14066a990
namespace f4m_14066a990 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);

namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

struct VectorHolder_14066a990 : public std::_Container_base0 {
    void* first;
    void* last;
    void* end;

    void FUN_14066a990();
};

void VectorHolder_14066a990::FUN_14066a990()
{
    if (first)
    {
        _Orphan_all();
        void* block = first;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(block, false);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_14066a990

// @f4 0x14066aa00
namespace f4m_14066aa00 {
extern "C" void* DAT_142cea548;
extern "C" void FUN_14066aa40(void* self);

struct BSResourceFaceGenBinaryFile_14066aa00 {
    void* vtable;
    uint8_t unk08[0x48];
    void* ptr50;
};

extern "C" void FUN_14066aa00(BSResourceFaceGenBinaryFile_14066aa00* self)
{
    self->vtable = &DAT_142cea548;
    void* p = self->ptr50;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, int);
        reinterpret_cast<Fn>(vtbl[0])(p, 1);
    }
    self->ptr50 = nullptr;
    FUN_14066aa40(self);
}
}   // namespace f4m_14066aa00

// @f4 0x14066aa40
namespace f4m_14066aa40 {
struct FUN_14066aa40_String {
    union {
        char buffer[16];
        char* pointer;
    };
    uint64_t size;
    uint64_t capacity;
};

struct FUN_14066aa40_Object {
    void** vtable;
    FUN_14066aa40_String first;
    FUN_14066aa40_String second;
};

void FUN_14292ec30(FUN_14066aa40_Object* object);
void FUN_141b0f450(void* pool, void* flag);
void FUN_141b0f2e0(void* pool, void* block, int alignment);

extern void* DAT_142cea4d8[];
extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Destructor: runs the base destructor body, then releases and empties both string members.
void FUN_14066aa40(FUN_14066aa40_Object* object)
{
    object->vtable = DAT_142cea4d8;
    FUN_14292ec30(object);
    if (object->second.capacity >= 0x10) {
        char* heap = object->second.pointer;
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, heap, 0);
    }
    object->second.capacity = 0xf;
    object->second.size = 0;
    object->second.buffer[0] = 0;
    if (object->first.capacity >= 0x10) {
        char* heap = object->first.pointer;
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, heap, 0);
    }
    object->first.capacity = 0xf;
    object->first.size = 0;
    object->first.buffer[0] = 0;
}
}   // namespace f4m_14066aa40

// @f4 0x14066ab10
namespace f4m_14066ab10 {
uint64_t FUN_140262680(uint64_t, uint64_t, uint32_t, uint64_t);

uint64_t FUN_14066ab10(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (arg1 == arg2) {
        return arg1;
    }
    FUN_140262680(arg1, arg2, 0, (arg4 | 0xffffffffffffffffULL));
    return arg1;
}
}   // namespace f4m_14066ab10

// @f4 0x14066ac00
namespace f4m_14066ac00 {
extern "C" {
void FUN_14066aa40(void* self);
void FUN_141b0f2e0(void* pool, void* obj, void* zero);
void FUN_141b0f450(void* pool, void* global);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
}

struct ReleasedResource {
    virtual void Release(int) = 0;
};

struct BSResourceFaceGenBinaryFile {
    virtual void vfn0();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    ReleasedResource* resource;

    BSResourceFaceGenBinaryFile(int flags);
};

// src: RTTI vtable and type descriptor for BSResourceFaceGenBinaryFile in the executable
BSResourceFaceGenBinaryFile::BSResourceFaceGenBinaryFile(int flags) {
    if (resource) {
        resource->Release(1);
    }
    resource = nullptr;
    FUN_14066aa40(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, nullptr);
    }
}
}   // namespace f4m_14066ac00

// @f4 0x14066ac80
namespace f4m_14066ac80 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14066aa40(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14066ac80(void* object, uint32_t flags)
{
    FUN_14066aa40(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14066ac80

// @f4 0x14066acf0
namespace f4m_14066acf0 {
struct ObjectInterface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(void* source, uint32_t expected);
};

struct Object : ObjectInterface
{
    uint64_t unknown008;
};

bool FUN_14066acf0(Object* object, void* source, uint32_t size, uint32_t count)
{
    uint32_t expected = size * count;
    uint64_t added;
    uint64_t compared;
    if (size == 1 || size == 2 || size == 4)
    {
        added = object->unknown028(source, expected);
        compared = added;
    }
    else
    {
        added = object->unknown028(source, expected);
        compared = (uint32_t)added;
    }
    object->unknown008 += added;
    return expected == (uint32_t)compared;
}
}   // namespace f4m_14066acf0

// @f4 0x14066ad50
namespace f4m_14066ad50 {
struct Object_14066ad50
{
    void* begin;        
    void* end;          
    void* endCap;       
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142c67f50[];

extern "C" void FUN_141b0f450(void* allocator, int* lockState);
extern "C" void* FUN_141b0efd0(void* manager, size_t count, unsigned int itemSize, bool aligned);

namespace std {
    __declspec(dllimport, noreturn) void _Xlength_error(const char* message);
    __declspec(dllimport, noreturn) void _Xbad_alloc();
}

bool FUN_14066ad50(Object_14066ad50* vector, size_t count)
{
    vector->begin = 0;
    vector->end = 0;
    vector->endCap = 0;

    if (count == 0)
        return false;

    if (count > (size_t)-1)
        std::_Xlength_error(DAT_142c67f50);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = FUN_141b0efd0(&DAT_1438cc980, count, 0, false);
    if (memory != 0)
    {
        vector->begin = memory;
        vector->end = memory;
        vector->endCap = (char*)memory + count;
        return true;
    }

    std::_Xbad_alloc();
}
}   // namespace f4m_14066ad50

// @f4 0x14066ae10
namespace f4m_14066ae10 {
uint64_t FUN_142936d38(uint64_t, int32_t, uint64_t);

uint64_t FUN_14066ae10(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_142936d38(arg1, static_cast<int32_t>(static_cast<int8_t>(static_cast<uint8_t>(arg3))), arg2);
    return arg1 + arg2;
}
}   // namespace f4m_14066ae10

// @f4 0x14066afa0
namespace f4m_14066afa0 {
// std::vector<char>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct char_Vector {
    // char: 1 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[1];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // Grows by half, or at least to count.  src: modding community (Buffout 4 PDB)
    size_t _Grow_to(size_t count) const
    {
        size_t newCapacity = capacity();
        newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
        if (newCapacity < count)
            newCapacity = count;
        return newCapacity;
    }
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void FUN_14066aea0(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void char_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        FUN_14066aea0(_Grow_to(size() + count));
    }
}
}   // namespace f4m_14066afa0
