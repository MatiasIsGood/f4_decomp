// src/f4staging/f4blk_141480000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <exception>
#include <string>
#include <algorithm>
#include <cstdlib>
#include <map>
#include <utility>
#include <xutility>
#include <string.h>

// @f4 0x14148a020
namespace f4m_14148a020 {
// Does nothing (an empty override or callback).
void FUN_14148a020()
{
}
}   // namespace f4m_14148a020

// @f4 0x14148a030
namespace f4m_14148a030 {
// Does nothing (an empty override or callback).
void FUN_14148a030()
{
}
}   // namespace f4m_14148a030

// @f4 0x14148a040
namespace f4m_14148a040 {
// Does nothing (an empty override or callback).
void FUN_14148a040()
{
}
}   // namespace f4m_14148a040

// @f4 0x14148a050
namespace f4m_14148a050 {
// Does nothing (an empty override or callback).
void FUN_14148a050()
{
}
}   // namespace f4m_14148a050

// @f4 0x14148a060
namespace f4m_14148a060 {
// Does nothing (an empty override or callback).
void FUN_14148a060()
{
}
}   // namespace f4m_14148a060

// @f4 0x14148a070
namespace f4m_14148a070 {
// Does nothing (an empty override or callback).
void FUN_14148a070()
{
}
}   // namespace f4m_14148a070

// @f4 0x14148a080
namespace f4m_14148a080 {
void FreeDefaultAlignedAllocation(void* block); // the engine's default free

// src: reasoned (a list node: next first)
struct Node_14148a080
{
    Node_14148a080* next;
};

// src: reasoned (a list iterator)
struct Iterator_14148a080
{
    Iterator_14148a080() {}
    Node_14148a080* node;
};

// src: reasoned (VS2012 std::list layout on the engine allocator: the head node first)
struct List_14148a080
{
    void               FUN_14148a080();
    Iterator_14148a080 FUN_141494f90(Node_14148a080* first, Node_14148a080* last); // erase

    Node_14148a080* head; // 0x00
};

// Destructor: erases every node, then frees the head node.
void List_14148a080::FUN_14148a080()
{
    FUN_141494f90(head->next, head);
    FreeDefaultAlignedAllocation(head);
}
}   // namespace f4m_14148a080

// @f4 0x14148a0b0
namespace f4m_14148a0b0 {
void FUN_140003110(void* memory);  // operator delete

// src: reasoned layout: a list whose head node starts with its first-node pointer
struct Node_14148edf0 {
    Node_14148edf0* next;  // 00
};

struct List_14148edf0 {
    Node_14148edf0* head;  // 00
};

void FUN_1414954a0(List_14148edf0* list, void** result, Node_14148edf0* first, Node_14148edf0* last);

// src: reasoned (std::list destructor): erases [head->next, head), then frees the head node. Name unknown.
void FUN_14148a0b0(List_14148edf0* list)
{
    {
        void* result;
        FUN_1414954a0(list, &result, list->head->next, list->head);
    }
    FUN_140003110(list->head);
}
}   // namespace f4m_14148a0b0

// @f4 0x14148a120
namespace f4m_14148a120 {
void FUN_140003110(void*);

void FUN_14148a120(void* apArg1)
{
    FUN_140003110(*(void**)apArg1);
}
}   // namespace f4m_14148a120

// @f4 0x14148a130
namespace f4m_14148a130 {
void FUN_140003110(void*);

void FUN_14148a130(void* apArg1)
{
    FUN_140003110(*(void**)apArg1);
}
}   // namespace f4m_14148a130

// @f4 0x14148a140
namespace f4m_14148a140 {
struct FUN_14148a140_VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" void FUN_14148a140_VirtualMethod(void* rdx, int32_t edx);

extern "C" void FUN_14148a140(void* rcx)
{
    void* obj = *(void**)rcx;

    if (obj != nullptr)
    {
        FUN_14148a140_VirtualTable* vtable = *(FUN_14148a140_VirtualTable**)obj;
        void* method_ptr = vtable->unk00;
        ((void (*)(void*, int32_t))method_ptr)(obj, 1);
    }
}
}   // namespace f4m_14148a140

// @f4 0x14148a160
namespace f4m_14148a160 {
struct RefCounted {
  virtual ~RefCounted();
};

struct Holder {
  RefCounted *object;
};

void FUN_14148a160(Holder *holder) {
  RefCounted *object = holder->object;
  if (object) {
    delete object;
  }
}
}   // namespace f4m_14148a160

// @f4 0x14148a180
namespace f4m_14148a180 {
extern "C" void* DAT_142db8cc0;
extern "C" void FUN_14054ab00(void* self);
extern "C" void* DAT_142c17680;

extern "C" void FUN_14148a180(void* self)
{
    uint8_t* p = static_cast<uint8_t*>(self);
    void* vtable = *reinterpret_cast<void**>(p - 0x88);
    int offset = *reinterpret_cast<int*>(static_cast<uint8_t*>(vtable) + 4);
    *reinterpret_cast<void**>(static_cast<uint8_t*>(self) - 0x80 + offset - 8) = &DAT_142db8cc0;
    void* vtable2 = *reinterpret_cast<void**>(p - 0x88);
    int offset2 = *reinterpret_cast<int*>(static_cast<uint8_t*>(vtable2) + 4);
    *reinterpret_cast<int*>(static_cast<uint8_t*>(self) - 0x80 + offset2 - 0xc) = offset2 - 0x88;
    FUN_14054ab00(static_cast<uint8_t*>(self) - 0x80);
    reinterpret_cast<void(*)(void*)>(DAT_142c17680)(static_cast<uint8_t*>(self) - 0x78);
}
}   // namespace f4m_14148a180

// @f4 0x14148a1d0
namespace f4m_14148a1d0 {
void FUN_14148ee10(void* container);
void FUN_140003110(void* memory);  // operator delete

struct Container_14148a1d0 {
    void* storage;  // 00
};

// src: reasoned; clears the container (FUN_14148ee10), frees its storage and nulls it. Name unknown.
void FUN_14148a1d0(Container_14148a1d0* container)
{
    FUN_14148ee10(container);
    FUN_140003110(container->storage);
    container->storage = 0;
}
}   // namespace f4m_14148a1d0

// @f4 0x14148a200
namespace f4m_14148a200 {
void FUN_140003110(void* memory);  // operator delete

// src: reasoned layout: a list whose head node starts with its first-node pointer
struct Node_14148edd0 {
    Node_14148edd0* next;  // 00
};

struct List_14148edd0 {
    Node_14148edd0* head;  // 00
};

void FUN_141494f90(List_14148edd0* list, void** result, Node_14148edd0* first, Node_14148edd0* last);

// src: reasoned (std::list destructor, a second element type): erases [head->next, head), then frees the head. Name unknown.
void FUN_14148a200(List_14148edd0* list)
{
    {
        void* result;
        FUN_141494f90(list, &result, list->head->next, list->head);
    }
    FUN_140003110(list->head);
}
}   // namespace f4m_14148a200

// @f4 0x14148a230
namespace f4m_14148a230 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)


namespace Json
{
    class Value
    {
    public:
        ~Value();
    };

    class CZString
    {
    public:
        ~CZString()
        {
            if (pointer != NULL && index == 1)
                free(pointer);
        }
        void* pointer;
        uint32_t index : 2;
        uint32_t length : 30;
    };
}

struct Pair
{
    const Json::CZString first;
    Json::Value second;
};

void FUN_14148a230(Pair* object)
{
    object->~Pair();
}
}   // namespace f4m_14148a230

// @f4 0x14148a280
namespace f4m_14148a280 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)


namespace Json
{
    class Value
    {
    public:
        ~Value();
    };

    class CZString
    {
    public:
        ~CZString()
        {
            if (pointer != NULL && index == 1)
                free(pointer);
        }
        void* pointer;
        uint32_t index : 2;
        uint32_t length : 30;
    };
}

struct Pair
{
    const Json::CZString first;
    Json::Value second;
};

void FUN_14148a280(Pair* object)
{
    object->~Pair();
}
}   // namespace f4m_14148a280

// @f4 0x14148a2d0
namespace f4m_14148a2d0 {
// addr: 0x14148a2d0
// src: reasoned name — tears down the held object and frees its storage.

struct HeldObject_14148a2d0
{
    void* m_pField00;  // +0x00
};

void FUN_1414954a0(void** aHolder, void* aScratch, void* aField00, void* aObject);
void FreeDefaultAlignedAllocation(void* aBlock);

void FUN_14148a2d0(HeldObject_14148a2d0** aHolder)
{
    {
        HeldObject_14148a2d0* object = *aHolder;
        void* scratch;
        FUN_1414954a0((void**)aHolder, &scratch, object->m_pField00, object);
    }
    FreeDefaultAlignedAllocation(*aHolder);
}
}   // namespace f4m_14148a2d0

// @f4 0x14148a300
namespace f4m_14148a300 {
extern "C" {
    void FUN_140003110(void* param);
}

struct TargetStruct {
    void* ptr_0;
    void* ptr_8;
    void* ptr_10;
};

void FUN_14148a300(TargetStruct* self) {
    void* sub_ptr = self->ptr_0;
    if (sub_ptr != nullptr) {
        FUN_140003110(sub_ptr);
        self->ptr_0 = nullptr;
        self->ptr_8 = nullptr;
        self->ptr_10 = nullptr;
    }
}
}   // namespace f4m_14148a300

// @f4 0x14148a330
namespace f4m_14148a330 {
void FUN_14148ef00();

void FUN_14148a330(void)
{
    FUN_14148ef00();
    return;
}
}   // namespace f4m_14148a330

// @f4 0x14148a340
namespace f4m_14148a340 {
void FUN_14148ef90();

void FUN_14148a340(void)
{
    FUN_14148ef90();
    return;
}
}   // namespace f4m_14148a340

// @f4 0x14148a350
namespace f4m_14148a350 {
void FUN_14148f020();

void FUN_14148a350(void)
{
    FUN_14148f020();
    return;
}
}   // namespace f4m_14148a350

// @f4 0x14148a360
namespace f4m_14148a360 {
void FUN_14148f0a0();

void FUN_14148a360(void)
{
    FUN_14148f0a0();
    return;
}
}   // namespace f4m_14148a360

// @f4 0x14148a470
namespace f4m_14148a470 {
extern "C" __declspec(dllimport) void free(void* memory);

// src: reasoned layout: an owned buffer and its mode bits
struct Buffer_14148a470 {
    void* data;           // 00
    unsigned int mode : 2;  // 08
};

// src: CRT import (free); frees the buffer when it is set and its low two mode bits say 1 (owned). Name unknown.
void FUN_14148a470(Buffer_14148a470* buffer)
{
    if (buffer->data && buffer->mode == 1) {
        free(buffer->data);
    }
}
}   // namespace f4m_14148a470

// @f4 0x14148a490
namespace f4m_14148a490 {
// The destructor of Json::CharReader: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace Json {
// src: RTTI
class CharReader {
public:
    virtual ~CharReader();
};
}

Json::CharReader::~CharReader()
{
}
}   // namespace f4m_14148a490

// @f4 0x14148a4a0
namespace f4m_14148a4a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Json {

class Value
{
public:
    ~Value();
};

class CharReader
{
public:
    class Factory
    {
    public:
        virtual ~Factory() {}
    };
};

class CharReaderBuilder : public CharReader::Factory
{
public:
    virtual ~CharReaderBuilder() {}
    Value settings;
};

}

void FUN_14148a4a0(Json::CharReaderBuilder* object)
{
    object->CharReaderBuilder::~CharReaderBuilder();
}
}   // namespace f4m_14148a4a0

// @f4 0x14148a4e0
namespace f4m_14148a4e0 {
namespace Json {

class Value
{
public:
    struct CommentInfo
    {
        ~CommentInfo();
        char* comment_;
    };
};

Value::CommentInfo::~CommentInfo()
{
    if (comment_)
        free(comment_);
}

}
}   // namespace f4m_14148a4e0

// @f4 0x14148a500
namespace f4m_14148a500 {
void FUN_140003110(void* memory);  // operator delete

// src: reasoned (std::string at +0x18 of the object)
struct Object_14148a500 {
    char unk00[0x18];
    union {
        char buffer[16];
        char* pointer;
    };                           // 18
    unsigned long long size;     // 28
    unsigned long long reserve;  // 30
};

// src: reasoned (std::string _Tidy(true)); frees a heap buffer and leaves the string empty. Name unknown.
void FUN_14148a500(Object_14148a500* object)
{
    if (object->reserve >= 16) {
        FUN_140003110(object->pointer);
    }
    object->reserve = 15;
    object->size = 0;
    object->buffer[0] = 0;
}
}   // namespace f4m_14148a500

// @f4 0x14148a540
namespace f4m_14148a540 {
void FreeDefaultAlignedAllocation(void* block); // the engine's default free

// src: reasoned (std::string on the engine allocator: inline buffer of 16, size at +0x10, capacity at +0x18)
struct String_14148a540
{
    ~String_14148a540()
    {
        if (capacity >= 16)
            FreeDefaultAlignedAllocation(buffer.pointer);
        capacity = 15;
        size = 0;
        buffer.local[0] = 0;
    }

    union
    {
        char  local[16];
        char* pointer;
    } buffer;
    size_t size;
    size_t capacity;
};

namespace Json
{
// src: RTTI (jsoncpp)
class Exception : public std::exception
{
public:
    virtual ~Exception() throw();

    String_14148a540 message; // 0x18
};
}

// Destructor: frees the message, then the std::exception part.
Json::Exception::~Exception() throw()
{
}
}   // namespace f4m_14148a540

// @f4 0x14148a590
namespace f4m_14148a590 {
// The destructor of Json::CharReader::Factory: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace Json {
namespace CharReader {
// src: RTTI
class Factory {
public:
    virtual ~Factory();
};
}
}

Json::CharReader::Factory::~Factory()
{
}
}   // namespace f4m_14148a590

// @f4 0x14148a5a0
namespace f4m_14148a5a0 {
// The destructor of Json::StreamWriter::Factory: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace Json {
namespace StreamWriter {
// src: RTTI
class Factory {
public:
    virtual ~Factory();
};
}
}

Json::StreamWriter::Factory::~Factory()
{
}
}   // namespace f4m_14148a5a0

// @f4 0x14148a5b0
namespace f4m_14148a5b0 {
// src: PC_PDB_2019 0x14148a5b0
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (LogicError, implicit destructor)

namespace Json {
class Exception : public std::exception {
public:
  Exception(std::string const& msg) : msg_(msg) {}
  virtual ~Exception() {}
  virtual char const* what() const { return msg_.c_str(); }
protected:
  std::string const msg_;
};
class RuntimeError : public Exception {
public:
  RuntimeError(std::string const& msg);
  virtual ~RuntimeError();
};
class LogicError : public Exception {
public:
  LogicError(std::string const& msg);
  virtual ~LogicError();
};


LogicError::~LogicError() {}
}
}   // namespace f4m_14148a5b0

// @f4 0x14148a600
namespace f4m_14148a600 {
extern void* DAT_142db8750[];
void FUN_14148a630(void* apThis);

void FUN_14148a600(void** apThis)
{
	FUN_14148a630(apThis + 2);
	*apThis = DAT_142db8750;
}
}   // namespace f4m_14148a600

// @f4 0x14148a630
namespace f4m_14148a630 {
// A string with a 16-byte small buffer, a size and a capacity.  src: reasoned name
struct SmallString {
    char buffer[0x10];  // +0x00 (a heap pointer once capacity exceeds 15)
    size_t size;        // +0x10
    size_t capacity;    // +0x18
};

// The object being torn down.  src: reasoned name
struct LargeObject {
    void* block00;        // +0x00
    char pad08[0x20];
    void* block28;        // +0x28
    char pad30[0x20];
    SmallString first;    // +0x50
    char pad70[0x28];
    SmallString second;   // +0x98
};

// Releases one default-aligned block.  src: reasoned name
extern "C" void FUN_140003110(void* block);

// Releases the sub-object at +0x28.  src: reasoned name
extern "C" void FUN_14148ee10(void* member);

// Releases the nested object.  src: reasoned name
extern "C" void FUN_1401d2120(LargeObject* self);

// Releases the strings, the +0x28 sub-object and the two blocks.
// src: reasoned name
void FUN_14148a630(LargeObject* self)
{
    if (self->second.capacity >= 0x10)
        FUN_140003110(*reinterpret_cast<void**>(self->second.buffer));
    self->second.capacity = 0xF;
    self->second.size = 0;
    self->second.buffer[0] = 0;

    if (self->first.capacity >= 0x10)
        FUN_140003110(*reinterpret_cast<void**>(self->first.buffer));
    self->first.capacity = 0xF;
    self->first.size = 0;
    self->first.buffer[0] = 0;

    FUN_14148ee10(&self->block28);
    FUN_140003110(self->block28);
    self->block28 = NULL;

    FUN_1401d2120(self);

    FUN_140003110(self->block00);
    self->block00 = NULL;
}
}   // namespace f4m_14148a630

// @f4 0x14148a6d0
namespace f4m_14148a6d0 {
void FUN_140003110(void* memory);  // operator delete

// src: reasoned (std::string layout)
struct String_14148a6d0 {
    union {
        char buffer[16];
        char* pointer;
    };
    unsigned long long size;     // 10
    unsigned long long reserve;  // 18
};

// src: reasoned (std::string _Tidy(true)); frees a heap buffer and leaves the string empty. Name unknown.
void FUN_14148a6d0(String_14148a6d0* text)
{
    if (text->reserve >= 16) {
        FUN_140003110(text->pointer);
    }
    text->reserve = 15;
    text->size = 0;
    text->buffer[0] = 0;
}
}   // namespace f4m_14148a6d0

// @f4 0x14148a710
namespace f4m_14148a710 {
// src: PC_PDB_2019 0x14148a710
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (RuntimeError, implicit destructor)

namespace Json {
class Exception : public std::exception {
public:
  Exception(std::string const& msg) : msg_(msg) {}
  virtual ~Exception() {}
  virtual char const* what() const { return msg_.c_str(); }
protected:
  std::string const msg_;
};
class RuntimeError : public Exception {
public:
  RuntimeError(std::string const& msg);
  virtual ~RuntimeError();
};
class LogicError : public Exception {
public:
  LogicError(std::string const& msg);
  virtual ~LogicError();
};


RuntimeError::~RuntimeError() {}
}
}   // namespace f4m_14148a710

// @f4 0x14148a760
namespace f4m_14148a760 {
// The destructor of Json::StreamWriter: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace Json {
// src: RTTI
class StreamWriter {
public:
    virtual ~StreamWriter();
};
}

Json::StreamWriter::~StreamWriter()
{
}
}   // namespace f4m_14148a760

// @f4 0x14148a7b0
namespace f4m_14148a7b0 {
void FUN_140003110(void* memory);  // operator delete

// src: reasoned (std::string at +0x10 of the object)
struct Object_14148a7b0 {
    void* unk00;                 // 00
    void* unk08;                 // 08
    union {
        char buffer[16];
        char* pointer;
    };                           // 10
    unsigned long long size;     // 20
    unsigned long long reserve;  // 28
};

// src: reasoned (std::string _Tidy(true)); frees a heap buffer and leaves the string empty. Name unknown.
void FUN_14148a7b0(Object_14148a7b0* object)
{
    if (object->reserve >= 16) {
        FUN_140003110(object->pointer);
    }
    object->reserve = 15;
    object->size = 0;
    object->buffer[0] = 0;
}
}   // namespace f4m_14148a7b0

// @f4 0x14148a7f0
namespace f4m_14148a7f0 {
// A 32-byte in-place string: a 16-byte buffer that doubles as the heap pointer,
// the size at 0x20 and the capacity at 0x28.  src: reasoned name
struct InlineString {
    uint8_t pad000[0x10];
    union {
        char buffer[0x10];  // 0x10
        char* heap;         // 0x10
    };
    size_t size;      // 0x20
    size_t capacity;  // 0x28
};

// Releases the heap buffer, if any, and returns the string to its empty inline form.
extern "C" void FUN_140003110(void* block);

// src: reasoned name
void FUN_14148a7f0(InlineString* self)
{
    if (self->capacity >= 0x10)
        FUN_140003110(self->heap);
    self->capacity = 0xf;
    self->size = 0;
    self->buffer[0] = 0;
}
}   // namespace f4m_14148a7f0

// @f4 0x14148a830
namespace f4m_14148a830 {
void FreeDefaultAlignedAllocation(void* p);

struct String_14148a830
{
    union
    {
        char buf[16];
        char* ptr;
    };
    uint64_t size;          // 0x10
    uint64_t capacity;      // 0x18

    ~String_14148a830() throw()
    {
        if (capacity >= 16)
            FreeDefaultAlignedAllocation(ptr);
        capacity = 15;
        size = 0;
        buf[0] = 0;
    }
};

struct ChildValues_FUN_14148f020
{
    ~ChildValues_FUN_14148f020() throw();
    void* first;
    void* last;
    void* end;
};

namespace Json
{
class Writer
{
public:
    virtual ~Writer() throw() {}
    virtual void write() = 0;
};

class StyledWriter : public Writer // src: RTTI Json::StyledWriter : Json::Writer
{
public:
    virtual ~StyledWriter() throw();
    virtual void write();

private:
    ChildValues_FUN_14148f020 childValues;  // 0x08
    String_14148a830 document;              // 0x20
    String_14148a830 indentString;          // 0x40
};

StyledWriter::~StyledWriter() throw()
{
}
}
}   // namespace f4m_14148a830

// @f4 0x14148a8b0
namespace f4m_14148a8b0 {
extern "C" __declspec(dllimport) void free(void*);
extern "C" __declspec(dllimport) void _wassert(const wchar_t* expression, const wchar_t* file, unsigned line);

struct AllocationHeader_14148a8b0
{
    uint32_t size;                          
    uint32_t unk04;                         
};

struct Variant_14148a8b0
{
    void* data;                             
    union
    {
        uint32_t kind;                      
        int8_t type;                        
    };
    uint32_t unk0c;                         
    AllocationHeader_14148a8b0* owned;      
};

extern const wchar_t DAT_142db8ee8[];
extern const wchar_t DAT_142db8898[];
extern void DAT_14148a4e0(void*);

extern "C" void FUN_141494f90(void* data, uint32_t* local, void* second, void* first);
extern "C" void FUN_140003110(void* block);
void FUN_1429372a8(void* object, uint32_t alignment, uint32_t count, void (*callback)(void*));
void FUN_140021bd0(void* block);

void FUN_14148a8b0(Variant_14148a8b0* value)
{
    switch (value->type)
    {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case 4:
        if (value->kind & 0x100)
            free(value->data);
        break;
    case 5:
        break;
    case 6:
    case 7:
    {
        void* ptr = value->data;
        if (ptr)
        {
            void* first = *(void**)ptr;
            uint32_t local;
            FUN_141494f90(ptr, &local, *(void**)first, first);
            FUN_140003110(*(void**)ptr);
            FUN_140003110(ptr);
        }
        break;
    }
    default:
        _wassert(DAT_142db8ee8, DAT_142db8898, 0xb20);
        break;
    }

    if (value->owned)
    {
        uint32_t count = value->owned[-1].size;
        AllocationHeader_14148a8b0* block = value->owned - 1;
        FUN_1429372a8(value->owned, 8, count, DAT_14148a4e0);
        FUN_140021bd0(block);
    }
}
}   // namespace f4m_14148a8b0

// @f4 0x14148a9a0
namespace f4m_14148a9a0 {
// The destructor of Json::Writer: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace Json {
// src: RTTI
class Writer {
public:
    virtual ~Writer();
};
}

Json::Writer::~Writer()
{
}
}   // namespace f4m_14148a9a0

// @f4 0x14148a9b0
namespace f4m_14148a9b0 {
// Does nothing (an empty override or callback).
void FUN_14148a9b0()
{
}
}   // namespace f4m_14148a9b0

// @f4 0x14148a9c0
namespace f4m_14148a9c0 {
// Does nothing (an empty override or callback).
void FUN_14148a9c0()
{
}
}   // namespace f4m_14148a9c0

// @f4 0x14148a9d0
namespace f4m_14148a9d0 {
struct CZStringSwap {
    char* cstr_;
    unsigned int storage_;
};

CZStringSwap* FUN_14148a9d0(CZStringSwap* self, CZStringSwap* other)
{
    std::swap(self->cstr_, other->cstr_);
    std::swap(self->storage_, other->storage_);

    if (other->cstr_ && (other->storage_ & 3u) == 1u)
        free(other->cstr_);

    return self;
}
}   // namespace f4m_14148a9d0

// @f4 0x14148aa20
namespace f4m_14148aa20 {
extern "C" void FUN_140262680(void* dst, void* src, uint64_t count, uint64_t index);

struct Data
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018[0x20];
    uint64_t unknown038;
};

Data* FUN_14148aa20(Data* object, Data* source)
{
    object->unknown000 = source->unknown000;
    object->unknown008 = source->unknown008;
    object->unknown010 = source->unknown010;
    if (object->unknown018 != source->unknown018)
        FUN_140262680(object->unknown018, source->unknown018, 0, -1);
    object->unknown038 = source->unknown038;
    return object;
}
}   // namespace f4m_14148aa20

// @f4 0x14148aa80
namespace f4m_14148aa80 {
extern "C" void FUN_140262680(void* dst, void* src, uint64_t count, uint64_t index);

struct Data
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018[0x20];
    uint64_t unknown038;
};

Data* FUN_14148aa80(Data* object, Data* source)
{
    object->unknown000 = source->unknown000;
    object->unknown008 = source->unknown008;
    object->unknown010 = source->unknown010;
    if (object->unknown018 != source->unknown018)
        FUN_140262680(object->unknown018, source->unknown018, 0, -1);
    object->unknown038 = source->unknown038;
    return object;
}
}   // namespace f4m_14148aa80

// @f4 0x14148aae0
namespace f4m_14148aae0 {
// src: PC_PDB_2019 0x14148aae0
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::operator=)

extern wchar_t DAT_142db8898[];
extern wchar_t DAT_142db8ee8[];
extern void (__cdecl* DAT_142c17b18)(const wchar_t*, const wchar_t*, unsigned int);

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
class Value {
public:
  class CZString {
  public:
    bool operator<(const CZString& other) const;
  private:
    const char* cstr_;
    unsigned int index_;
  };
  typedef std::map<CZString, Value> ObjectValues;
  Value& operator=(Value other);
  ~Value();
  void swapPayload(Value& other) {
    ValueType temp = type_;
    type_ = other.type_;
    other.type_ = temp;
    std::swap(value_, other.value_);
    int temp2 = allocated_;
    allocated_ = other.allocated_;
    other.allocated_ = temp2;
  }
  void swap(Value& other) {
    swapPayload(other);
    std::swap(comments_, other.comments_);
    std::swap(start_, other.start_);
    std::swap(limit_, other.limit_);
  }
private:
  class CommentInfo {
  public:
    ~CommentInfo();
    char* comment_;
  };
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
  CommentInfo* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};
Value& Value::operator=(Value other) {
  swap(other);
  return *this;
}
}
}   // namespace f4m_14148aae0

// @f4 0x14148abc0
namespace f4m_14148abc0 {
// std::_Iterator_base12::operator= — the debug-iterator assignment, built with
// the level-0 body (the game's build had the proxy fields but no iterator-chain
// update).  src: PC_PDB_2019 0x14148abc0
std::_Iterator_base12& FUN_14148abc0(std::_Iterator_base12& l, const std::_Iterator_base12& r)
{
    if (l._Myproxy != r._Myproxy)
    {
        if (r._Myproxy != 0 && r._Myproxy->_Mycont != 0)
            l._Myproxy = r._Myproxy->_Mycont->_Myproxy;
        else
        {
            std::_Lockit lock(3);
        }
    }

    return l;
}
}   // namespace f4m_14148abc0

// @f4 0x14148aea0
namespace f4m_14148aea0 {
// FUN_14148aea0: compares two packed buffers: without data only the packed lengths are
// compared; otherwise the lengths (low 2 bits ignored) must agree and the bytes must match.

struct PackedBuffer
{
    bool FUN_14148aea0(const PackedBuffer& a_other) const;

    const void* data;
    unsigned int packedLength;
};

bool PackedBuffer::FUN_14148aea0(const PackedBuffer& a_other) const
{
    if (!data) {
        return packedLength == a_other.packedLength;
    }
    unsigned int length = packedLength >> 2;
    if (length != a_other.packedLength >> 2) {
        return false;
    }
    return memcmp(data, a_other.data, length) == 0;
}
}   // namespace f4m_14148aea0

// @f4 0x14148aef0
namespace f4m_14148aef0 {
// src: PC_PDB_2019 0x14148aef0
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::operator==)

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
bool Value::operator==(const Value& other) const {
  int temp = other.type_;
  if (type_ != temp)
    return false;
  switch (type_) {
  case nullValue:
    return true;
  case intValue:
    return value_.int_ == other.value_.int_;
  case uintValue:
    return value_.uint_ == other.value_.uint_;
  case realValue:
    return value_.real_ == other.value_.real_;
  case booleanValue:
    return value_.bool_ == other.value_.bool_;
  case stringValue:
  {
    if ((value_.string_ == 0) || (other.value_.string_ == 0)) {
      return (value_.string_ == other.value_.string_);
    }
    unsigned this_len;
    unsigned other_len;
    char const* this_str;
    char const* other_str;
    decodePrefixedString(this->allocated_, this->value_.string_, &this_len, &this_str);
    decodePrefixedString(other.allocated_, other.value_.string_, &other_len, &other_str);
    if (this_len != other_len) return false;
    int comp = memcmp(this_str, other_str, this_len);
    return comp == 0;
  }
  case arrayValue:
  case objectValue:
    return value_.map_->size() == other.value_.map_->size() &&
           (*value_.map_) == (*other.value_.map_);
  default:
    if (!(false)) DAT_142c17b18(DAT_142db8ee8, DAT_142db8898, 2978);
  }
  return false;
}
}
}   // namespace f4m_14148aef0
