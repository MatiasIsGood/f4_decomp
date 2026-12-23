// src/f4staging/f4blk_142720000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142724640
namespace f4m_142724640 {
extern char DAT_14307c1b0[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_141b41e70(void*, const char*);

void FUN_142724640(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307c1b0, v2);
    FUN_141b41e70(apArg2, buffer);
}
}   // namespace f4m_142724640

// @f4 0x1427246a0
namespace f4m_1427246a0 {
extern char DAT_14307c1d8[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_141b41e70(void*, const char*);

void FUN_1427246a0(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307c1d8, v2);
    FUN_141b41e70(apArg2, buffer);
}
}   // namespace f4m_1427246a0

// @f4 0x142724700
namespace f4m_142724700 {
extern char DAT_14307c2a0[];
struct Reader_142724700 {
    const uint8_t* position;
};
void FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Builds the message (format at 0x14307c2a0) for the two bytes at +0x30 of the reader's position.
void FUN_142724700(Reader_142724700* reader, void* message)
{
    char text[0x400];
    FUN_1400431d0(text, 0x400, DAT_14307c2a0, 3, 9, reader->position[0x30], reader->position[0x31]);
    FUN_141b41e70(message, text);
}
}   // namespace f4m_142724700

// @f4 0x142724780
namespace f4m_142724780 {
// A one-pointer string value.  src: reasoned name
class BSFixedString {
public:
    BSFixedString& operator=(const char* text) throw();

    void* data;
};

// A version record: a 0x30-byte header followed by the major and minor bytes.
// src: reasoned name
struct VersionRecord {
    char pad00[0x30];  // +0x00
    uint8_t major;     // +0x30
    uint8_t minor;     // +0x31
};

// The "version too old" format string.  src: a string in the executable
extern "C" char DAT_14307c2e0[];

// Formats text into a caller buffer.  src: reasoned name
int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

// Builds the "version number is too old" message for the record behind the
// handle.  src: a string in the executable
void BuildVersionMessage(void** handle, BSFixedString* message)
{
    VersionRecord* record = (VersionRecord*)*handle;
    char buffer[0x400];
    FormatTextBuffer(buffer, 0x400, DAT_14307c2e0, record->major, record->minor);
    *message = buffer;
}
}   // namespace f4m_142724780

// @f4 0x1427247e0
namespace f4m_1427247e0 {
extern char DAT_14307c320[];
struct Reader_1427247e0 {
    const uint16_t* position;
};
void FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Builds the message (format at 0x14307c320) for the 16-bit value at the reader's position.
void FUN_1427247e0(Reader_1427247e0* reader, void* message)
{
    char text[0x400];
    FUN_1400431d0(text, 0x400, DAT_14307c320, 2, *reader->position);
    FUN_141b41e70(message, text);
}
}   // namespace f4m_1427247e0

// @f4 0x142724850
namespace f4m_142724850 {
extern uint8_t DAT_14307c810[];
uint64_t FUN_141b41fe0(uint64_t);
void FUN_1400431d0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_141b41e70(uint64_t, uint64_t);

void FUN_142724850(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;
  uint8_t value4 [1024];
  
  value1 = FUN_141b41fe0((uint64_t)(argument1[1]));
  value2 = FUN_141b41fe0((uint64_t)(argument1[1] + 8));
  value3 = FUN_141b41fe0((uint64_t)(*argument1));
  FUN_1400431d0((uint64_t)(value4),(uint64_t)(0x400),(uint64_t)(DAT_14307c810),(uint64_t)(value3),(uint64_t)(value2),(uint64_t)(value1));
  FUN_141b41e70((uint64_t)(argument2),(uint64_t)(value4));
  return;
}
}   // namespace f4m_142724850

// @f4 0x1427248f0
namespace f4m_1427248f0 {
extern "C" const char* FUN_141b41fe0(void* self);
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" void* FUN_141b41e70(void* self, const char* str);
extern "C" const char DAT_14307c890[];

struct FUN_1427248f0_Struct {
    void* unk00;
};

extern "C" void* FUN_1427248f0(FUN_1427248f0_Struct* self, void* out)
{
    const char* a = FUN_141b41fe0(self->unk00);
    const char* b = FUN_141b41fe0(reinterpret_cast<uint8_t*>(self->unk00) + 8);
    char buffer[0x400];
    FUN_1400431d0(buffer, 0x400, DAT_14307c890, b, a);
    return FUN_141b41e70(out, buffer);
}
}   // namespace f4m_1427248f0

// @f4 0x142724990
namespace f4m_142724990 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
const char* FUN_141b41fe0(void* name);

struct Owner_142724990
{
    char pad[8];
    char name[8];       // 0x08
};

struct Info_142724990
{
    void* varName;              // 0x00
    Owner_142724990* owner;     // 0x08

    void FUN_142724990(BSFixedString* result);
};

void Info_142724990::FUN_142724990(BSFixedString* result)
{
    char buffer[0x400];
    const char* objectName = FUN_141b41fe0(owner);
    const char* structName = FUN_141b41fe0(owner->name);
    const char* name = FUN_141b41fe0(varName);
    FormatTextBuffer(buffer, sizeof(buffer), "Warning: Var \"%s\" in struct order info \"%s\" for object \"%s\" appears more then once. Ignoring second appearance", name, structName, objectName);
    *result = buffer;
}
}   // namespace f4m_142724990

// @f4 0x142724a30
namespace f4m_142724a30 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern const char DAT_14307c960[]; // the "%s %s"-style format

const char* FUN_141b41fe0(const void* str); // the text of a fixed string
void        FUN_141b41e70(void* str, const char* text); // sets a fixed string

// src: reasoned (two names)
struct NamePair_142724a30
{
    uint8_t first[8];  // 0x00
    uint8_t second[8]; // 0x08
};

// src: reasoned
struct Holder_142724a30
{
    void FUN_142724a30(void* out) const;

    NamePair_142724a30* names; // 0x00
};

// Formats the two names into the output string.
void Holder_142724a30::FUN_142724a30(void* out) const
{
    const char* first = FUN_141b41fe0(names->first);
    const char* second = FUN_141b41fe0(names->second);
    char buffer[0x400];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307c960, second, first);
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_142724a30

// @f4 0x142724ac0
namespace f4m_142724ac0 {
struct NamedHandle {
    void* name;
};

struct FixedNameString;

extern const char DAT_14307cad0[];
const char* FUN_141b41fe0(void* name);
int FUN_1400431d0(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_141b41e70(FixedNameString* out, const char* text);

// Formats the handle's name into a fixed string
// src: reasoned name
void FUN_142724ac0(NamedHandle* handle, FixedNameString* out)
{
    char buffer[0x400];
    FUN_1400431d0(buffer, sizeof(buffer), DAT_14307cad0, FUN_141b41fe0(handle->name));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_142724ac0

// @f4 0x142724b30
namespace f4m_142724b30 {
struct FixedString
{
    const char* entry;
};

struct ScriptObject
{
    uint8_t objectState[0xc0];
    FixedString name;
};

const char* FUN_141b41fe0(const FixedString* string);
void FUN_1400431d0(char* buffer, size_t capacity, const char* format, ...);
void FUN_141b41e70(FixedString* string, const char* text);

struct DuplicateProperty
{
    const FixedString* property;
    const ScriptObject* owner;

    void FUN_142724b30(FixedString* result) const;
};

void DuplicateProperty::FUN_142724b30(FixedString* result) const
{
    const char* ownerName = FUN_141b41fe0(&owner->name);
    const char* propertyName = FUN_141b41fe0(property);
    char message[1024];
    FUN_1400431d0(message, sizeof(message), "Duplicate property \"%s\" in object \"%s\"", propertyName, ownerName);
    FUN_141b41e70(result, message);
}
}   // namespace f4m_142724b30

// @f4 0x142724bd0
namespace f4m_142724bd0 {
extern "C" void* FUN_141b41fe0(void* self);
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" void* FUN_141b41e70(void* self, const char* str);
extern "C" const char DAT_14307ccc0[];

extern "C" void FUN_142724bd0(void* self, void* out)
{
    char buffer[0x400];
    void* a = FUN_141b41fe0(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8)) + 0xC0);
    void* b = FUN_141b41fe0(*reinterpret_cast<void**>(self));
    FUN_1400431d0(buffer, 0x400, DAT_14307ccc0, b, a);
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_142724bd0

// @f4 0x142724c70
namespace f4m_142724c70 {
// src: the imports' mangled names
class BSFixedString
{
public:
    BSFixedString& operator=(const char* text);
    void* data;
};
int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

const char* FUN_141b41fe0(const void* name); // the text of a name

extern const char DAT_14307ccf0[]; // "Variable \"%s\" in object \"%s\" cannot have a non-constant initial value"

struct FUN_142724c70_Object
{
    uint8_t unk00[0xc0];
    uint8_t name[8]; // 0xc0
};

// Reasoned: the error for a script variable whose initial value is not constant.
struct FUN_142724c70_Variable
{
    void*                 name;   // 0x00
    FUN_142724c70_Object* object; // 0x08

    void FUN_142724c70(BSFixedString& message) const;
};

void FUN_142724c70_Variable::FUN_142724c70(BSFixedString& message) const
{
    char buffer[0x400];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307ccf0, FUN_141b41fe0(name), FUN_141b41fe0(object->name));
    message = buffer;
}
}   // namespace f4m_142724c70

// @f4 0x142724d10
namespace f4m_142724d10 {
extern "C" void* FUN_141b41fe0(void* self);
extern "C" void FUN_141b41e70(void* self, const char* text);
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" const char DAT_14307cc98[];

struct Cls_142724d10 {
    void* unk00;
    void* unk08;
};

extern "C" void FUN_142724d10(Cls_142724d10* self, void* out)
{
    char buffer[0x400];
    void* a = FUN_141b41fe0(static_cast<uint8_t*>(self->unk08) + 0xC0);
    void* b = FUN_141b41fe0(self->unk00);
    FUN_1400431d0(buffer, 0x400, DAT_14307cc98, b, a);
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_142724d10

// @f4 0x142724da0
namespace f4m_142724da0 {
struct Object_142724da0 {
    char pad00[0xc0];
    char name[8];  // C0
};
const char* FUN_141b41fe0(void* name);
void FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Builds the "Duplicate empty state" message for the object's name.
void FUN_142724da0(Object_142724da0** object, void* message)
{
    char text[0x400];
    FUN_1400431d0(text, 0x400, "Duplicate empty state in object \"%s\"", FUN_141b41fe0((*object)->name));
    FUN_141b41e70(message, text);
}
}   // namespace f4m_142724da0

// @f4 0x142724e10
namespace f4m_142724e10 {
extern char DAT_14307cd60[];
struct Owner_14279cc70 {
    char pad00[0xc0];
    char name[8];  // C0
};
struct Context_14279cc70 {
    void* name;            // 00
    Owner_14279cc70* owner;       // 08
};
const char* FUN_141b41fe0(void* name);
void FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Builds the message (format at 0x143082a00) for the context's name and its owner's name.
void FUN_142724e10(Context_14279cc70* context, void* message)
{
    char text[0x400];
    FUN_1400431d0(text, 0x400, DAT_14307cd60, FUN_141b41fe0(context->name), FUN_141b41fe0(context->owner->name));
    FUN_141b41e70(message, text);
}
}   // namespace f4m_142724e10

// @f4 0x142724ea0
namespace f4m_142724ea0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
const char* FUN_141b41fe0(void* object);

struct ScriptObject_142724ea0
{
    char pad00[0xC0];
    char name[8];       // 0xC0
};

void FUN_142724ea0(ScriptObject_142724ea0** object, BSFixedString* result)
{
    char buffer[0x400];
    FormatTextBuffer(buffer, 0x400, "Object \"%s\" must have at least the empty state", FUN_141b41fe0((*object)->name));
    *result = buffer;
}
}   // namespace f4m_142724ea0

// @f4 0x142724f10
namespace f4m_142724f10 {
extern "C" const char* FUN_141b41fe0(const void* self);
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" void* FUN_141b41e70(void* self, const char* str);

struct Struct_142724f10 {
    const void* unk00;
    const void* unk08;
    const void* unk10;
};

extern "C" void* FUN_142724f10(Struct_142724f10* self, void* out)
{
    const char* a = FUN_141b41fe0(self->unk10);
    const char* b = FUN_141b41fe0(self->unk08);
    const char* c = FUN_141b41fe0(self->unk00);
    char buffer[0x400];
    FUN_1400431d0(buffer, 0x400, "Duplicate variable \"%s\" in struct \"%s\" in object \"%s\"", c, b, a);
    return FUN_141b41e70(out, buffer);
}
}   // namespace f4m_142724f10

// @f4 0x142724fc0
namespace f4m_142724fc0 {
extern char DAT_14307ce50[];
struct Context_142724fc0 {
    void* a;  // 00
    void* b;  // 08
    void* c;  // 10
};
const char* FUN_141b41fe0(void* name);
void FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Builds the message (format at 0x14307ce50) for the context's three names.
void FUN_142724fc0(Context_142724fc0* context, void* message)
{
    char text[0x400];
    FUN_1400431d0(text, 0x400, DAT_14307ce50, FUN_141b41fe0(context->a), FUN_141b41fe0(context->b), FUN_141b41fe0(context->c));
    FUN_141b41e70(message, text);
}
}   // namespace f4m_142724fc0
