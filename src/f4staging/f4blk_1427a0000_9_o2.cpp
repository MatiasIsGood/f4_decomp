// src/f4staging/f4blk_1427a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x1427a9050
namespace f4m_1427a9050 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279d910(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a9050(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279d910(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a9050

// @f4 0x1427a90d0
namespace f4m_1427a90d0 {
struct InternedText;

struct FixedString
{
    const InternedText* text;
};

struct ErrorFormatter;
extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void FUN_141b41d40(FixedString* destination, const char* text);
FixedString* FUN_141b41ed0(FixedString* destination, const FixedString* source);
void FUN_14279d4b0(const ErrorFormatter* formatter, FixedString* output);
void FUN_142b57d10();
int FUN_142936bcc(void (*cleanup)());

inline const FixedString& EmptyMessage()
{
    const uint32_t initialized = 1;
    if (!(DAT_1458d4178 & initialized))
    {
        DAT_1458d4178 |= initialized;
        FUN_141b41d40(&DAT_1458d4170, "");
        FUN_142936bcc(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

struct CachedErrorMessage
{
    virtual ~CachedErrorMessage();
    const ErrorFormatter* formatter;
    FixedString message;

    FixedString* FUN_1427a90d0(FixedString* output);
};

FixedString* CachedErrorMessage::FUN_1427a90d0(FixedString* output)
{
    if (message.text == EmptyMessage().text)
        FUN_14279d4b0(formatter, &message);

    return FUN_141b41ed0(output, &message);
}
}   // namespace f4m_1427a90d0

// @f4 0x1427a9150
namespace f4m_1427a9150 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279c650(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a9150(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279c650(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a9150

// @f4 0x1427a91d0
namespace f4m_1427a91d0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279d350(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a91d0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279d350(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a91d0

// @f4 0x1427a9250
namespace f4m_1427a9250 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279f040(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a9250(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279f040(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a9250

// @f4 0x1427a92d0
namespace f4m_1427a92d0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279e110(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a92d0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279e110(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a92d0

// @f4 0x1427a9350
namespace f4m_1427a9350 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279c550(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a9350(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279c550(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a9350

// @f4 0x1427a93d0
namespace f4m_1427a93d0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279c6f0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a93d0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279c6f0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a93d0

// @f4 0x1427a9450
namespace f4m_1427a9450 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279d870(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a9450(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279d870(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a9450

// @f4 0x1427a94d0
namespace f4m_1427a94d0 {
struct InternedText;

struct FixedString
{
    const InternedText* text;
};

struct ErrorFormatter;
extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void FUN_141b41d40(FixedString* destination, const char* text);
FixedString* FUN_141b41ed0(FixedString* destination, const FixedString* source);
void FUN_14279fa50(const ErrorFormatter* formatter, FixedString* output);
void FUN_142b57d10();
int FUN_142936bcc(void (*cleanup)());

inline const FixedString& EmptyMessage()
{
    const uint32_t initialized = 1;
    if (!(DAT_1458d4178 & initialized))
    {
        DAT_1458d4178 |= initialized;
        FUN_141b41d40(&DAT_1458d4170, "");
        FUN_142936bcc(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

struct CachedErrorMessage
{
    virtual ~CachedErrorMessage();
    const ErrorFormatter* formatter;
    FixedString message;

    FixedString* FUN_1427a94d0(FixedString* output);
};

FixedString* CachedErrorMessage::FUN_1427a94d0(FixedString* output)
{
    if (message.text == EmptyMessage().text)
        FUN_14279fa50(formatter, &message);

    return FUN_141b41ed0(output, &message);
}
}   // namespace f4m_1427a94d0

// @f4 0x1427a9550
namespace f4m_1427a9550 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279db20(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a9550(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279db20(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a9550

// @f4 0x1427a95d0
namespace f4m_1427a95d0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279ee90(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a95d0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279ee90(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a95d0

// @f4 0x1427a9650
namespace f4m_1427a9650 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279efb0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a9650(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279efb0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a9650

// @f4 0x1427a96d0
namespace f4m_1427a96d0 {
// The error object this cache reads its message parts from. Only the members this function
// touches are named; the rest of its layout is unknown.
struct ErrorInfo {
    void* m_unk00;
    void* m_unk08;
    void* m_unk10;
};

// A lazily formatted script error message. src: RTTI
// (?$CachedErrorMessageImpl@V<lambda_...>@@@Internal@BSScript, virtual function slot 1).
struct CachedErrorMessageImpl {
    void* m_unk00;                 // +0x00
    ErrorInfo* m_errorInfo;        // +0x08 the error whose parts fill the message
    BSFixedString m_message;       // +0x10 cached message text
};

extern uint32_t DAT_1458d4178;     // guard for the shared empty-string sentinel
extern BSFixedString DAT_1458d4170;  // the empty string every fresh cache starts from
extern const char DAT_142c4bb83;   // ""
extern "C" void DAT_142b57d10();   // release of the sentinel at exit

BSFixedString* FUN_141b41d40(BSFixedString* self, const char* text);
int FUN_142936bcc(void (*fn)());
void FUN_14279e250(ErrorInfo* info, BSFixedString* result);
BSFixedString* FUN_141b41ed0(BSFixedString* dest, const BSFixedString* source);

// Returns the cached warning text, formatting it on first use, and copies it to the caller's string.
BSFixedString* FUN_1427a96d0(CachedErrorMessageImpl* self, BSFixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }
    if (self->m_message.pData == DAT_1458d4170.pData)
        FUN_14279e250(self->m_errorInfo, &self->m_message);
    return FUN_141b41ed0(result, &self->m_message);
}
}   // namespace f4m_1427a96d0

// @f4 0x1427a9750
namespace f4m_1427a9750 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279d3f0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a9750(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279d3f0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a9750

// @f4 0x1427a97d0
namespace f4m_1427a97d0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279fd80(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a97d0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279fd80(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a97d0

// @f4 0x1427a9850
namespace f4m_1427a9850 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279cc70(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a9850(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279cc70(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a9850

// @f4 0x1427a98d0
namespace f4m_1427a98d0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279ef20(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a98d0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279ef20(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a98d0

// @f4 0x1427a9950
namespace f4m_1427a9950 {
// BSScript error-message plumbing.  src: RTTI
// ICachedErrorMessage@BSScript is the abstract base every cached error message derives from.

struct BSFixedString
{
    void* entry;

    bool operator==(const BSFixedString& other) const { return entry == other.entry; }
};

// Context the error text is formatted from.  src: RTTI (class key)
struct CachedErrorSource;

class ICachedErrorMessage
{
public:
    virtual BSFixedString& GetErrorMessage(BSFixedString& out) = 0;
};

// Holds a formatter's context and the message it produced the first time it ran.
// src: RTTI (?$CachedErrorMessageImpl@V<lambda_...>@@@Internal@BSScript)
class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    virtual BSFixedString& GetErrorMessage(BSFixedString& out);

    CachedErrorSource* source;   // +0x08
    BSFixedString message;       // +0x10
};

extern BSFixedString DAT_1458d4170;   // the interned empty string every message is compared against
extern uint32_t DAT_1458d4178;        // set once DAT_1458d4170 has been built

void DAT_142b57d10();                 // releases the interned empty string at shutdown
void FUN_141b41d40(BSFixedString* text, const char* chars);
int FUN_142936bcc(void (*release)());
void FUN_14279f8c0(CachedErrorSource* source, BSFixedString& out);
BSFixedString& FUN_141b41ed0(BSFixedString& dst, const BSFixedString& src);

// Builds the error text once, then hands back the cached copy.  src: symbol CachedErrorMessageImpl_GetErrorMessage
BSFixedString& CachedErrorMessageImpl::GetErrorMessage(BSFixedString& out)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        FUN_142936bcc(DAT_142b57d10);
    }

    if (message == DAT_1458d4170)
        FUN_14279f8c0(source, message);

    return FUN_141b41ed0(out, message);
}
}   // namespace f4m_1427a9950

// @f4 0x1427a99d0
namespace f4m_1427a99d0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279d570(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a99d0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279d570(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a99d0

// @f4 0x1427a9a50
namespace f4m_1427a9a50 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279fc00(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a9a50(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279fc00(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a9a50

// @f4 0x1427a9ad0
namespace f4m_1427a9ad0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279f820(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a9ad0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279f820(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a9ad0

// @f4 0x1427a9b50
namespace f4m_1427a9b50 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279fee0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a9b50(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279fee0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a9b50

// @f4 0x1427a9bd0
namespace f4m_1427a9bd0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279fcd0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a9bd0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279fcd0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a9bd0

// @f4 0x1427a9c50
namespace f4m_1427a9c50 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_14279e1b0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1427a9c50(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14279e1b0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1427a9c50

// @f4 0x1427a9ce0
namespace f4m_1427a9ce0 {
// BSTScatterTableEntry<BSFixedString, BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::IFunction,BSTSmartPointerIntrusiveRefCount>>*>: one slot of the hash table.
struct BSFixedStringBSTScrapHashMapBSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTScrapHashMapBSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::IFunction,BSTSmartPointerIntrusiveRefCount>>*: the counts of a hash table.
struct BSFixedStringBSTScrapHashMapBSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTScrapHashMapBSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTScrapHashMapBSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTScrapHashMapBSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTScrapHashMapBSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTScrapHashMapBSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTScrapHashMapBSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1427a9ce0

// @f4 0x1427a9d40
namespace f4m_1427a9d40 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSScript::IFunction,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<BSScript::IFunction,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerBSScript_IFunctionBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1427a9d40

// @f4 0x1427a9da0
namespace f4m_1427a9da0 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* FUN_1427a9da0(BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntryKernel::FUN_1427a9da0(BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1427a9da0

// @f4 0x1427a9e00
namespace f4m_1427a9e00 {
namespace BSStringPool { class Entry; }

class BSFixedString {
    BSStringPool::Entry* pData;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefPolicy> class BSTSmartPointer {
    T* ptr;
};

namespace BSScript {
class IFunction;
class TypeInfo {
    uintptr_t typeAndFlags;
};

class PropertyTypeInfo {
    enum Permissions : int;
    BSFixedString parentObjectName;
    BSFixedString propertyName;
    TypeInfo type;
    Permissions permissions;
    BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> getFunction;
    BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> setFunction;
    unsigned autoVarIndex;
    unsigned userFlags;
    BSFixedString docString;
};
}

template <class Key, class Value> struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> class BSTScatterTableScrapAllocator;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Storage, class Hash, class Allocator,
          unsigned InitialSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;

public:
    Entry* GetNewEntry(Entry* apTable);

private:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<BSFixedString, BSScript::PropertyTypeInfo,
                             BSTScatterTableDefaultKVStorage> PropertyEntry;
typedef BSTScatterTableTraits<BSFixedString, BSScript::PropertyTypeInfo,
                              BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<PropertyEntry>, 8> PropertyTraits;

// src: PC_PDB_2019 0x1427a9e00
template <> PropertyEntry* BSTScatterTableKernel<PropertyTraits>::GetNewEntry(PropertyEntry* apTable)
{
    Entry* result = nullptr;
    if (uiFree) {
        const unsigned mask = uiSize - 1;
        do {
            Entry* entry = apTable + (uiLastFree = (uiLastFree - 1) & mask);
            if (!entry->pNext)
                result = entry;
        } while (!result);
        --uiFree;
    }
    return result;
}
}   // namespace f4m_1427a9e00

// @f4 0x1427a9e60
namespace f4m_1427a9e60 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_1427a9e60(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_1427a9e60(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1427a9e60

// @f4 0x1427a9f20
namespace f4m_1427a9f20 {
struct ScriptStringEntry;
struct ScriptStringKey { ScriptStringEntry *entry; };

struct ScriptStringTreeNode {
    ScriptStringKey entries[6];
    ScriptStringTreeNode *branches[7];
    unsigned count;

    void copy(unsigned dest, const ScriptStringTreeNode *source, unsigned first, unsigned amount) {
        if (amount) {
            size_t bytes = sizeof(ScriptStringKey) * amount;
            memcpy_s(entries + dest, bytes,
                     source->entries + first, bytes);
            bytes = sizeof(ScriptStringTreeNode *) * amount;
            memcpy_s(branches + 1 + dest, bytes,
                     source->branches + 1 + first, bytes);
        }
    }
    void move(unsigned dest, unsigned first, unsigned amount) {
        if (amount) {
            size_t bytes = sizeof(ScriptStringKey) * amount;
            memmove_s(entries + dest, bytes,
                     entries + first, bytes);
            bytes = sizeof(ScriptStringTreeNode *) * amount;
            memmove_s(branches + 1 + dest, bytes,
                     branches + 1 + first, bytes);
        }
    }
};
struct ScriptStringTree {
    void *storage;
    unsigned size;
    ScriptStringTreeNode *root;
    ScriptStringTreeNode *freeNodes;

    // src: REASONED, repairs an underfull child in the script string search tree.
    void FUN_1427a9f20(ScriptStringTreeNode *parent, ScriptStringTreeNode *node, unsigned &underflow, unsigned index);
};

void ScriptStringTree::FUN_1427a9f20(ScriptStringTreeNode *parent, ScriptStringTreeNode *node,
                                  unsigned &underflow, unsigned index) {
    if (index < parent->count) {
        ScriptStringTreeNode *right = parent->branches[index + 1];
        unsigned transfer = (right->count - 2) / 2;
        node->copy(2, parent, index, 1);
        node->branches[3] = right->branches[0];
        if (transfer) {
            unsigned remain = right->count - transfer;
            if (transfer - 1) {
                memcpy_s(node->entries + 3, (transfer - 1) * sizeof(ScriptStringKey),
                         right->entries, (transfer - 1) * sizeof(ScriptStringKey));
                memcpy_s(node->branches + 4, (transfer - 1) * sizeof(ScriptStringTreeNode *),
                         right->branches + 1, (transfer - 1) * sizeof(ScriptStringTreeNode *));
            }
            parent->copy(index, right, transfer - 1, 1);
            right->branches[0] = parent->branches[index + 1];
            parent->branches[index + 1] = right;
            if (remain) {
                memmove_s(right->entries, remain * sizeof(ScriptStringKey),
                         right->entries + transfer, remain * sizeof(ScriptStringKey));
                memmove_s(right->branches + 1, remain * sizeof(ScriptStringTreeNode *),
                         right->branches + 1 + transfer, remain * sizeof(ScriptStringTreeNode *));
            }
            right->count = remain;
            node->count = transfer + 2;
            underflow = 0;
        } else {
            unsigned count = parent->count - 1;
            node->copy(3, right, 0, 3);
            right->branches[0] = freeNodes;
            right->count = 0;
            freeNodes = right;
            if (count - index) {
                memmove_s(parent->entries + index, (count - index) * sizeof(ScriptStringKey),
                         parent->entries + index + 1, (count - index) * sizeof(ScriptStringKey));
                memmove_s(parent->branches + 1 + index, (count - index) * sizeof(ScriptStringTreeNode *),
                         parent->branches + 2 + index, (count - index) * sizeof(ScriptStringTreeNode *));
            }
            parent->count = count;
            node->count = 6;
            underflow = count < 3;
        }
    } else {
        --index;
        ScriptStringTreeNode *left = parent->branches[index];
        unsigned count = left->count;
        unsigned transfer = (count - 2) / 2;
        if (transfer) {
            unsigned remain = count - transfer;
            node->move(transfer, 0, 2);
            node->copy(transfer - 1, parent, index, 1);
            node->branches[transfer] = node->branches[0];
            unsigned firstMoved = remain + 1;
            if (transfer - 1) {
                memcpy_s(node->entries, (transfer - 1) * sizeof(ScriptStringKey),
                         left->entries + firstMoved, (transfer - 1) * sizeof(ScriptStringKey));
                memcpy_s(node->branches + 1, (transfer - 1) * sizeof(ScriptStringTreeNode *),
                         left->branches + 1 + firstMoved, (transfer - 1) * sizeof(ScriptStringTreeNode *));
            }
            parent->copy(index, left, remain, 1);
            node->branches[0] = parent->branches[index + 1];
            parent->branches[index + 1] = node;
            node->count = transfer + 2;
            left->count = remain;
            underflow = 0;
        } else {
            parent->branches[index + 1] = node->branches[0];
            left->copy(3, parent, index, 1);
            left->copy(4, node, 0, 2);
            node->branches[0] = freeNodes;
            node->count = 0;
            freeNodes = node;
            left->count = 6;
            unsigned parentCount = parent->count - 1;
            parent->count = parentCount;
            underflow = parentCount < 3;
        }
    }
}
}   // namespace f4m_1427a9f20
