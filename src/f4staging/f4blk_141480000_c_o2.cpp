// src/f4staging/f4blk_141480000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <string>
#include <map>
#include <algorithm>
#include <stdlib.h>
#include <type_traits>
#include <stdint.h>
#include <exception>
#include <new>

// @f4 0x14148c000
namespace f4m_14148c000 {
// A red-black tree node of a std::map (VS2012 layout).
struct TreeNode_14148c000 {
    TreeNode_14148c000* left;
    TreeNode_14148c000* parent;
    TreeNode_14148c000* right;
    char color;
    char isNil;
};

struct TreeIterator_14148c000 {
    TreeNode_14148c000* ptr;

    TreeIterator_14148c000& operator--();
};

// src: reasoned name (std::_Tree iterator operator--: steps to the in-order predecessor)
TreeIterator_14148c000& TreeIterator_14148c000::operator--()
{
    if (ptr->isNil) {
        ptr = ptr->right;
    } else if (!ptr->left->isNil) {
        TreeNode_14148c000* node = ptr->left;
        while (!node->right->isNil)
            node = node->right;
        ptr = node;
    } else {
        TreeNode_14148c000* node;
        while (!(node = ptr->parent)->isNil && ptr == node->left)
            ptr = node;
        if (!ptr->isNil)
            ptr = node;
    }
    return *this;
}
}   // namespace f4m_14148c000

// @f4 0x14148c080
namespace f4m_14148c080 {
// FUN_14148c080: distance between two records, from the 64-bit value each stores at 0x10.
// src: reasoned - the function reads the second record's value, then the first record's,
// and returns the difference.
struct Record_14148c080
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    volatile unsigned __int64 value10;
};

unsigned __int64 FUN_14148c080(const Record_14148c080* left, const Record_14148c080* right)
{
    unsigned __int64 rightValue = right->value10;
    unsigned __int64 leftValue = left->value10;
    return leftValue - rightValue;
}
}   // namespace f4m_14148c080

// @f4 0x14148c090
namespace f4m_14148c090 {
// FUN_14148c090: distance between two records, from the 64-bit value each stores at 0x10.
// src: reasoned - the function reads the second record's value, then the first record's,
// and returns the difference.
struct Record_14148c080
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    volatile unsigned __int64 value10;
};

unsigned __int64 FUN_14148c090(const Record_14148c080* left, const Record_14148c080* right)
{
    unsigned __int64 rightValue = right->value10;
    unsigned __int64 leftValue = left->value10;
    return leftValue - rightValue;
}
}   // namespace f4m_14148c090

// @f4 0x14148c170
namespace f4m_14148c170 {
extern "C" void* DAT_142c17858;
extern "C" void* DAT_142c17860;

struct Node_14148c170 {
    Node_14148c170* unk00;
    Node_14148c170* unk08;
};

struct Cls_14148c170 {
    Node_14148c170* unk00;
    uint8_t unk08[8];
    uint64_t unk10;
};

struct Out_14148c170 {
    Node_14148c170* unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Out_14148c170* FUN_14148c170(Cls_14148c170* self, Out_14148c170* out, uint64_t offset)
{
    Node_14148c170* node = self->unk00;
    Node_14148c170* found = nullptr;
    if (node != nullptr) {
        Node_14148c170* inner = node->unk00;
        if (inner == nullptr) {
            char lockit[8];
            reinterpret_cast<void(__fastcall*)(char*, int)>(DAT_142c17858)(lockit, 3);
            reinterpret_cast<void(__fastcall*)(char*)>(DAT_142c17860)(lockit);
        } else {
            found = inner->unk00;
        }
    }
    uint64_t base = self->unk10 + offset;
    out->unk00 = nullptr;
    out->unk08 = 0;
    if (found != nullptr) {
        Node_14148c170* inner2 = found->unk00;
        if (inner2 == nullptr) {
            char lockit[8];
            reinterpret_cast<void(__fastcall*)(char*, int)>(DAT_142c17858)(lockit, 3);
            reinterpret_cast<void(__fastcall*)(char*)>(DAT_142c17860)(lockit);
        } else {
            out->unk00 = inner2->unk00;
        }
    }
    out->unk10 = base;
    return out;
}
}   // namespace f4m_14148c170

// @f4 0x14148c220
namespace f4m_14148c220 {
extern "C" void* DAT_142c17858;
extern "C" void* DAT_142c17860;

struct Node_14148c170 {
    Node_14148c170* unk00;
    Node_14148c170* unk08;
};

struct Cls_14148c170 {
    Node_14148c170* unk00;
    uint8_t unk08[8];
    uint64_t unk10;
};

struct Out_14148c170 {
    Node_14148c170* unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Out_14148c170* FUN_14148c220(Cls_14148c170* self, Out_14148c170* out, uint64_t offset)
{
    Node_14148c170* node = self->unk00;
    Node_14148c170* found = nullptr;
    if (node != nullptr) {
        Node_14148c170* inner = node->unk00;
        if (inner == nullptr) {
            char lockit[8];
            reinterpret_cast<void(__fastcall*)(char*, int)>(DAT_142c17858)(lockit, 3);
            reinterpret_cast<void(__fastcall*)(char*)>(DAT_142c17860)(lockit);
        } else {
            found = inner->unk00;
        }
    }
    uint64_t base = self->unk10 + offset;
    out->unk00 = nullptr;
    out->unk08 = 0;
    if (found != nullptr) {
        Node_14148c170* inner2 = found->unk00;
        if (inner2 == nullptr) {
            char lockit[8];
            reinterpret_cast<void(__fastcall*)(char*, int)>(DAT_142c17858)(lockit, 3);
            reinterpret_cast<void(__fastcall*)(char*)>(DAT_142c17860)(lockit);
        } else {
            out->unk00 = inner2->unk00;
        }
    }
    out->unk10 = base;
    return out;
}
}   // namespace f4m_14148c220

// @f4 0x14148c2e0
namespace f4m_14148c2e0 {
struct StringKey_14148c2e0
{
    const char* data;       // 0x00
    uint32_t pad08;
    uint32_t lengthAndFlags;
};

struct StringKey2_14148c2e0
{
    const char* data;       // 0x00
    uint32_t lengthAndFlags;    // 0x08
};

template <class T>
static const T& Min_14148c2e0(const T& a, const T& b)
{
    return b < a ? b : a;
}

bool FUN_14148c2e0(const StringKey2_14148c2e0* lhs, const StringKey2_14148c2e0* rhs)
{
    if (!lhs->data)
        return lhs->lengthAndFlags < rhs->lengthAndFlags;
    uint32_t a = lhs->lengthAndFlags >> 2;
    uint32_t b = rhs->lengthAndFlags >> 2;
    int cmp = memcmp(lhs->data, rhs->data, Min_14148c2e0(a, b));
    if (cmp < 0)
        return true;
    if (cmp > 0)
        return false;
    return a < b;
}
}   // namespace f4m_14148c2e0

// @f4 0x14148c380
namespace f4m_14148c380 {
// src: PC_PDB_2019 0x14148c380
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::operator<)

extern wchar_t DAT_142db8898[];
extern void (__cdecl* DAT_142c17b18)(const wchar_t*, const wchar_t*, unsigned int);

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
class Value {
public:
  class CZString {
  public:
    bool operator<(const CZString& other) const;
    bool operator==(const CZString& other) const;
    unsigned int index() const { return index_; }
  private:
    const char* cstr_;
    unsigned int index_;
  };
  typedef std::map<CZString, Value> ObjectValues;
  unsigned int size() const;
  bool operator==(const Value& other) const;
  bool operator<(const Value& other) const;
private:
  union ValueHolder {
    long long int_;
    unsigned long long uint_;
    double real_;
    bool bool_;
    char* string_;
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};
extern wchar_t DAT_142db8ee8[];
inline static void decodePrefixedString(bool isPrefixed, char const* prefixed, unsigned* length, char const** value) {
  if (!isPrefixed) {
    *length = unsigned(strlen(prefixed));
    *value = prefixed;
  } else {
    *length = *reinterpret_cast<unsigned const*>(prefixed);
    *value = prefixed + sizeof(unsigned);
  }
}
bool Value::operator<(const Value& other) const {
  int typeDelta = type_ - other.type_;
  if (typeDelta)
    return typeDelta < 0 ? true : false;
  switch (type_) {
  case nullValue:
    return false;
  case intValue:
    return value_.int_ < other.value_.int_;
  case uintValue:
    return value_.uint_ < other.value_.uint_;
  case realValue:
    return value_.real_ < other.value_.real_;
  case booleanValue:
    return value_.bool_ < other.value_.bool_;
  case stringValue:
  {
    if ((value_.string_ == 0) || (other.value_.string_ == 0)) {
      if (other.value_.string_) return true;
      else return false;
    }
    unsigned this_len;
    unsigned other_len;
    char const* this_str;
    char const* other_str;
    decodePrefixedString(this->allocated_, this->value_.string_, &this_len, &this_str);
    decodePrefixedString(other.allocated_, other.value_.string_, &other_len, &other_str);
    unsigned min_len = std::min(this_len, other_len);
    int comp = memcmp(this_str, other_str, min_len);
    if (comp < 0) return true;
    if (comp > 0) return false;
    return (this_len < other_len);
  }
  case arrayValue:
  case objectValue: {
    int delta = int(value_.map_->size() - other.value_.map_->size());
    if (delta)
      return delta < 0;
    return (*value_.map_) < (*other.value_.map_);
  }
  default:
    if (!(false)) DAT_142c17b18(DAT_142db8ee8, DAT_142db8898, 2928);
  }
  return false;
}
}
}   // namespace f4m_14148c380

// @f4 0x14148c550
namespace f4m_14148c550 {
uint8_t FUN_14148c380(void*, void*);

bool FUN_14148c550(void* object, void* object2)
{
    return FUN_14148c380(object2, object) == 0;
}
}   // namespace f4m_14148c550

// @f4 0x14148c580
namespace f4m_14148c580 {
unsigned char FUN_14148c380();

bool FUN_14148c580()
{
    unsigned char result = FUN_14148c380();
    return result == 0;
}
}   // namespace f4m_14148c580

// @f4 0x14148c5a0
namespace f4m_14148c5a0 {
int FUN_141491ae0(void* a, void* b);

// src: reasoned; true when FUN_141491ae0 on the last two arguments is negative (a less-than functor). Name unknown.
bool FUN_14148c5a0(void* unused, void* a, void* b)
{
    return FUN_141491ae0(a, b) < 0;
}
}   // namespace f4m_14148c5a0

// @f4 0x14148c6d4
namespace f4m_14148c6d4 {
void FUN_14148c760(void* p);

void FUN_14148c6d4(void* p)
{
    int offset = *(int*)((uint8_t*)p - 4);
    FUN_14148c760((uint8_t*)p - offset);
}
}   // namespace f4m_14148c6d4

// @f4 0x14148c6e0
namespace f4m_14148c6e0 {
// src: reasoned name from the owned buffer released during destruction
struct AlignedBuffer {
    void* data;
};

// src: reasoned name from the element count before an array allocation
struct ArrayAllocationHeader {
    size_t elementCount;
};

void FreeDefaultAlignedAllocation(void* allocation);
void FUN_140021bd0(void* allocation);
void FUN_14148a4e0(AlignedBuffer* buffer);
void FUN_1429372a8(AlignedBuffer* buffers, size_t stride, unsigned int count,
                  void (*destroy)(AlignedBuffer*));

// src: reasoned name from the scalar and array deletion flags
void* DeleteAlignedBuffer(AlignedBuffer* buffer, unsigned int flags)
{
    const unsigned int freeStorage = 1;
    const unsigned int destroyArray = 2;

    if (flags & destroyArray) {
        ArrayAllocationHeader* header = reinterpret_cast<ArrayAllocationHeader*>(buffer) - 1;
        FUN_1429372a8(buffer, sizeof(*buffer), static_cast<unsigned int>(header->elementCount),
                      FUN_14148a4e0);
        if (flags & freeStorage) {
            FUN_140021bd0(header);
        }
        return header;
    }

    if (buffer->data) {
        free(buffer->data);
    }
    if (flags & freeStorage) {
        FreeDefaultAlignedAllocation(buffer);
    }
    return buffer;
}
}   // namespace f4m_14148c6e0

// @f4 0x14148c760
namespace f4m_14148c760 {
struct OutputStreamState {
    void* dispatch;
};

struct StringOutputStream {
    const int32_t* virtualBaseOffsets;
    std::aligned_storage<0x80, 8>::type streamBuffer;
    OutputStreamState ioState;
};

extern void FUN_14148c660(StringOutputStream* stream);
extern void FUN_140003110(void* memory);

StringOutputStream* FUN_14148c760(OutputStreamState* state, uint32_t deletionFlags) {
    StringOutputStream* stream = reinterpret_cast<StringOutputStream*>(
        reinterpret_cast<char*>(state) - offsetof(StringOutputStream, ioState));
    FUN_14148c660(stream);
    if (deletionFlags & 1)
        FUN_140003110(stream);
    return stream;
}
}   // namespace f4m_14148c760

// @f4 0x14148c7a0
namespace f4m_14148c7a0 {
extern "C" void FUN_140003110(void* ptr);

struct Cls_14148c7a0 {
    uint8_t unk00[0x10];
    uint64_t size;
    uint64_t capacity;
};

extern "C" Cls_14148c7a0* FUN_14148c7a0(Cls_14148c7a0* self, uint32_t flags)
{
    if (self->capacity >= 0x10) {
        FUN_140003110(*reinterpret_cast<void**>(self));
    }
    self->capacity = 0xF;
    self->size = 0;
    *reinterpret_cast<uint8_t*>(self) = 0;
    if (flags & 1) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_14148c7a0

// @f4 0x14148c7f0
namespace f4m_14148c7f0 {
void FUN_141494f90(uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_140003110(uint64_t);

uint64_t * FUN_14148c7f0(uint64_t *argument1,uint32_t argument2)



{

  uint8_t auStackX_8 [8];

  

  FUN_141494f90((uint64_t)(argument1),(uint64_t)(auStackX_8),(uint64_t)(*(uint64_t *)*argument1),(uint64_t)((uint64_t *)*argument1));

  FUN_140003110((uint64_t)(*argument1));

  if ((argument2 & 1) != 0) {

    FUN_140003110((uint64_t)(argument1));

  }

  return argument1;

}
}   // namespace f4m_14148c7f0

// @f4 0x14148c840
namespace f4m_14148c840 {
extern "C" __declspec(dllimport) void __cdecl free(void*);
void FreeDefaultAlignedAllocation(void*);

namespace Json
{
class Value
{
public:
    ~Value() throw(...);
    class CZString
    {
    public:
        char const* cstr_;
        unsigned int index_;
        ~CZString() throw(...)
        {
            if (cstr_ != 0 && (index_ & 3) == 1)
                free(const_cast<char*>(cstr_));
        }
    };
};
}

struct PairObject
{
    Json::Value::CZString first_;
    Json::Value second_;
};

void* FUN_14148c840(PairObject* self, unsigned int flags)
{
    self->~PairObject();
    if ((flags & 1) != 0)
        FreeDefaultAlignedAllocation(self);
    return self;
}
}   // namespace f4m_14148c840

// @f4 0x14148c8a0
namespace f4m_14148c8a0 {
void FUN_14148a370(void* object, uint32_t flags);
void FreeDefaultAlignedAllocation(void* block);

void* FUN_14148c8a0(void* object, uint32_t flags)
{
    FUN_14148a370(object, flags);
    if (flags & 1)
        FreeDefaultAlignedAllocation(object);
    return object;
}
}   // namespace f4m_14148c8a0

// @f4 0x14148c8d0
namespace f4m_14148c8d0 {
// Json::CharReader's scalar deleting destructor re-installs the vftable and,
// when the deleting flag is set, releases the object through the game's
// aligned allocator.
// src: RTTI

void FUN_140003110(void* p);

namespace Json {

class CharReader {
public:
    virtual ~CharReader() {}

    static void operator delete(void* p) { FUN_140003110(p); }
};

}  // namespace Json

Json::CharReader g_reader;
}   // namespace f4m_14148c8d0

// @f4 0x14148c960
namespace f4m_14148c960 {
// The allocating counterpart is not used by this function; its name here is a stand-in.
void* AllocateDefaultAligned(size_t size);
// src: shared symbol map
void FreeDefaultAlignedAllocation(void* block);

// Standard-library allocator over the engine's default aligned heap.
template <class Type>
class DefaultAlignedAllocator {
public:
    typedef Type value_type;
    typedef Type* pointer;
    typedef const Type* const_pointer;
    typedef Type& reference;
    typedef const Type& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class Other>
    struct rebind {
        typedef DefaultAlignedAllocator<Other> other;
    };

    DefaultAlignedAllocator() {}
    template <class Other>
    DefaultAlignedAllocator(const DefaultAlignedAllocator<Other>&) {}

    pointer address(reference value) const { return &value; }
    const_pointer address(const_reference value) const { return &value; }
    pointer allocate(size_type count) { return static_cast<pointer>(AllocateDefaultAligned(count * sizeof(Type))); }
    void deallocate(pointer block, size_type) { FreeDefaultAlignedAllocation(block); }
    void construct(pointer place, const Type& value) { new (place) Type(value); }
    void destroy(pointer place) { place->~Type(); }
    size_type max_size() const { return static_cast<size_type>(-1) / sizeof(Type); }
};

typedef std::basic_string<char, std::char_traits<char>, DefaultAlignedAllocator<char> > AlignedString;

// A record holding a string after 0x18 bytes of plain data.
struct NamedRecord {
    NamedRecord* FUN_14148c960(uint32_t flags);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    AlignedString name;
};

// Destroys the record and, when bit 0 of `flags` is set, frees its memory; returns the record's address.
NamedRecord* NamedRecord::FUN_14148c960(uint32_t flags)
{
    this->~NamedRecord();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(this);
    }
    return this;
}
}   // namespace f4m_14148c960

// @f4 0x14148c9b0
namespace f4m_14148c9b0 {
void FUN_140003110(void* allocation) throw();

template <class T>
struct GameAllocator : std::allocator<T>
{
    template <class U>
    struct rebind
    {
        typedef GameAllocator<U> other;
    };

    void deallocate(T* allocation, size_t) throw()
    {
        FUN_140003110(allocation);
    }
};

namespace Json
{
    class Exception : public std::exception
    {
    public:
        virtual ~Exception() throw() {}
        Exception* FUN_14148c9b0(uint32_t flags);

    private:
        std::basic_string<char, std::char_traits<char>, GameAllocator<char> > message;
    };

    Exception* Exception::FUN_14148c9b0(uint32_t flags)
    {
        this->Exception::~Exception();
        if ((flags & 1) != 0)
            FUN_140003110(this);
        return this;
    }
}
}   // namespace f4m_14148c9b0

// @f4 0x14148ca20
namespace f4m_14148ca20 {
extern const void* const DAT_142db8738[];
void FUN_140003110(void* storage);

// src: RTTI JsonCharReaderFactory; REASONED destroys the object and conditionally releases its storage.
void* DeleteJsonCharReaderFactory(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142db8738;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_14148ca20

// @f4 0x14148ca50
namespace f4m_14148ca50 {
extern const void* const DAT_142db8780[];
void FUN_140003110(void* storage);

// src: RTTI JsonStreamWriterFactory; REASONED destroys the object and conditionally releases its storage.
void* DeleteJsonStreamWriterFactory(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142db8780;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_14148ca50

// @f4 0x14148caf0
namespace f4m_14148caf0 {
extern "C" void FUN_14148a630(void* self);
extern "C" void FUN_140003110(void* ptr);
extern "C" void* DAT_142db8750;

struct Json_CharReader_14148caf0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Json_CharReader_14148caf0* FUN_14148caf0(Json_CharReader_14148caf0* self, uint32_t flags)
{
    FUN_14148a630(reinterpret_cast<uint8_t*>(self) + 0x10);
    self->vtable = &DAT_142db8750;
    if (flags & 1) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_14148caf0

// @f4 0x14148cb30
namespace f4m_14148cb30 {
void FreeDefaultAlignedAllocation(void* memory);

// Narrow string with a 16-byte small buffer (std::string layout).
struct SmallString
{
    union
    {
        char buffer[16];
        char* pointer;
    };
    size_t size;      // 0x10
    size_t capacity;  // 0x18

    ~SmallString()
    {
        if (capacity >= 16)
            FreeDefaultAlignedAllocation(pointer);
        capacity = 15;
        size = 0;
        buffer[0] = 0;
    }

    SmallString* FUN_14148cb30(uint32_t flags);
};

// Deleting destructor: releases the heap buffer, then frees the string when asked to.
SmallString* SmallString::FUN_14148cb30(uint32_t flags)
{
    this->~SmallString();
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}
}   // namespace f4m_14148cb30

// @f4 0x14148cb80
namespace f4m_14148cb80 {
void FUN_140003110(void* memory) throw();

template <class Character>
struct MessageAllocator : std::allocator<Character>
{
    template <class Other>
    struct rebind { typedef MessageAllocator<Other> other; };

    void deallocate(Character* memory, size_t) throw()
    {
        FUN_140003110(memory);
    }
};

namespace Json
{
class Exception : public std::exception
{
public:
    ~Exception() throw();
    Exception* FUN_14148cb80(uint32_t flags);

private:
    std::basic_string<char, std::char_traits<char>, MessageAllocator<char> > message;
};

__forceinline Exception::~Exception() throw()
{

}

Exception* Exception::FUN_14148cb80(uint32_t flags)
{
    this->Exception::~Exception();
    if (flags & 1)
        FUN_140003110(this);
    return this;
}
}
}   // namespace f4m_14148cb80

// @f4 0x14148cbf0
namespace f4m_14148cbf0 {
extern const void* const DAT_142db8798[];
void FUN_140003110(void* storage);

// src: RTTI JsonStreamWriter; REASONED destroys the object and conditionally releases its storage.
void* DeleteJsonStreamWriter(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142db8798;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_14148cbf0

// @f4 0x14148cc80
namespace f4m_14148cc80 {
extern "C" void FUN_140003110(void* ptr);

struct Cls_14148cc80 {
    uint8_t unk00[0x10];
    char buf10;
    uint8_t unk11[0xf];
    uint64_t size20;
    uint64_t cap28;
};

extern "C" Cls_14148cc80* FUN_14148cc80(Cls_14148cc80* self, uint32_t flags)
{
    if (self->cap28 >= 0x10) {
        FUN_140003110(*reinterpret_cast<void**>(&self->buf10));
    }
    self->cap28 = 0xF;
    self->size20 = 0;
    self->buf10 = 0;
    if (flags & 1) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_14148cc80

// @f4 0x14148ccd0
namespace f4m_14148ccd0 {
extern "C" void FUN_140003110(void* ptr);

struct Cls_14148cc80 {
    uint8_t unk00[0x10];
    char buf10;
    uint8_t unk11[0xf];
    uint64_t size20;
    uint64_t cap28;
};

extern "C" Cls_14148cc80* FUN_14148ccd0(Cls_14148cc80* self, uint32_t flags)
{
    if (self->cap28 >= 0x10) {
        FUN_140003110(*reinterpret_cast<void**>(&self->buf10));
    }
    self->cap28 = 0xF;
    self->size20 = 0;
    self->buf10 = 0;
    if (flags & 1) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_14148ccd0

// @f4 0x14148cd20
namespace f4m_14148cd20 {
void FUN_14148a830(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14148cd20(void* apArg1, int apArg2)
{
    FUN_14148a830(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14148cd20

// @f4 0x14148cd50
namespace f4m_14148cd50 {
extern const void* const DAT_142db87c8[];
void FUN_140003110(void* storage);

// src: RTTI JsonWriter; REASONED destroys the object and conditionally releases its storage.
void* DeleteJsonWriter(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142db87c8;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_14148cd50

// @f4 0x14148cd80
namespace f4m_14148cd80 {
extern "C" __declspec(dllimport) double __cdecl modf(double value, double* integer);

// src: CRT import (modf); true when the value has no fractional part. Name unknown.
bool FUN_14148cd80(double value)
{
    double integer;
    return modf(value, &integer) == 0.0;
}
}   // namespace f4m_14148cd80

// @f4 0x14148cdb0
namespace f4m_14148cdb0 {
extern "C" __declspec(dllimport) void __stdcall FUN_142c17858(void* lock, int flag);
extern "C" __declspec(dllimport) void __stdcall FUN_142c17860(void* lock);

extern "C" void FUN_14148cdb0(void* self, void* src)
{
    if (src == nullptr) {
        char lock[8];
        FUN_142c17858(lock, 3);
        FUN_142c17860(lock);
        return;
    }
    *reinterpret_cast<uint64_t*>(self) = *reinterpret_cast<uint64_t*>(src);
}
}   // namespace f4m_14148cdb0

// @f4 0x14148cdf0
namespace f4m_14148cdf0 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();

    template <class T> class allocator {};
    template <class T, class A> struct _Deque_base_types {};
    template <class T> struct _Deque_simple_types {};

    struct _Container_base12;
    struct _Iterator_base12;

    struct _Container_proxy
    {
        _Container_proxy() : _Mycont(0), _Myfirstiter(0) {}

        const _Container_base12* _Mycont;
        _Iterator_base12* _Myfirstiter;
    };

    struct _Container_base12
    {
        _Container_proxy* _Myproxy;
    };

    template <class _Ty> inline
    _Ty* _Allocate(size_t _Count, _Ty*)
    {
        void* _Ptr = 0;

        if (_Count == 0)
            ;
        else if (((size_t)(-1) / sizeof(_Ty) < _Count)
            || (_Ptr = ::operator new(_Count * sizeof(_Ty))) == 0)
            _Xbad_alloc();

        return ((_Ty*)_Ptr);
    }

    template <class _Ty> inline
    void _Construct(_Ty* _Ptr, _Ty&& _Val)
    {
        ::new ((void*)_Ptr) _Ty(static_cast<_Ty&&>(_Val));
    }

    template <class T>
    class _Deque_val : public _Container_base12
    {
    };

    template <int Cat, class Types>
    class _Deque_alloc;
}

namespace Json { class OurReader { public: class ErrorInfo; }; }

namespace std
{
    template <>
    class _Deque_alloc<0, _Deque_base_types<Json::OurReader::ErrorInfo, allocator<Json::OurReader::ErrorInfo> > >
        : public _Deque_val<_Deque_simple_types<Json::OurReader::ErrorInfo> >
    {
    public:
        void _Alloc_proxy();
    };

    // src: PC_PDB_2019 0x14148cdf0
    void _Deque_alloc<0, _Deque_base_types<Json::OurReader::ErrorInfo, allocator<Json::OurReader::ErrorInfo> > >::_Alloc_proxy()
    {
        this->_Myproxy = _Allocate(1, (_Container_proxy*)0);
        _Construct(this->_Myproxy, _Container_proxy());
        this->_Myproxy->_Mycont = this;
    }
}
}   // namespace f4m_14148cdf0

// @f4 0x14148ce30
namespace f4m_14148ce30 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)


namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();

    template <class T> class allocator {};
    template <class T, class A> struct _Deque_base_types {};
    template <class T> struct _Deque_simple_types {};

    struct _Container_base12;
    struct _Iterator_base12;

    struct _Container_proxy
    {
        _Container_proxy() : _Mycont(0), _Myfirstiter(0) {}

        const _Container_base12* _Mycont;
        _Iterator_base12* _Myfirstiter;
    };

    struct _Container_base12
    {
        _Container_proxy* _Myproxy;
    };

    template <class _Ty> inline
    _Ty* _Allocate(size_t _Count, _Ty*)
    {
        void* _Ptr = 0;

        if (_Count == 0)
            ;
        else if (((size_t)(-1) / sizeof(_Ty) < _Count)
            || (_Ptr = ::operator new(_Count * sizeof(_Ty))) == 0)
            _Xbad_alloc();

        return ((_Ty*)_Ptr);
    }

    template <class _Ty> inline
    void _Construct(_Ty* _Ptr, _Ty&& _Val)
    {
        ::new ((void*)_Ptr) _Ty(static_cast<_Ty&&>(_Val));
    }

    template <class T>
    class _Deque_val : public _Container_base12
    {
    };

    template <int Cat, class Types>
    class _Deque_alloc;
}

namespace Json { class OurReader { public: class ErrorInfo; }; }

namespace std
{
    template <>
    class _Deque_alloc<0, _Deque_base_types<Json::OurReader::ErrorInfo, allocator<Json::OurReader::ErrorInfo> > >
        : public _Deque_val<_Deque_simple_types<Json::OurReader::ErrorInfo> >
    {
    public:
        void _Alloc_proxy_14148ce30();
    };

    // src: PC_PDB_2019 0x14148ce30
    void _Deque_alloc<0, _Deque_base_types<Json::OurReader::ErrorInfo, allocator<Json::OurReader::ErrorInfo> > >::_Alloc_proxy_14148ce30()
    {
        this->_Myproxy = _Allocate(1, (_Container_proxy*)0);
        _Construct(this->_Myproxy, _Container_proxy());
        this->_Myproxy->_Mycont = this;
    }
}
}   // namespace f4m_14148ce30
