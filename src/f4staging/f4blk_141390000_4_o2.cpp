// src/f4staging/f4blk_141390000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <new>

// @f4 0x141394710
namespace f4m_141394710 {
struct CachedErrorMessage
{
    const void* dispatchTable;
    const char* text;
    const char* cachedText;
};

struct ScriptLog;
typedef void (*ReportError)(ScriptLog*, CachedErrorMessage*, uint32_t, uint32_t);

struct ScriptLogDispatch
{
    void* inheritedSlots[60];
    ReportError reportError;
};

struct ScriptLog
{
    const ScriptLogDispatch* dispatchTable;
};

extern const void* const DAT_142d8dce0[];
CachedErrorMessage* FUN_14270a120(CachedErrorMessage* message);
void FUN_14270a140(CachedErrorMessage* message);
void FUN_141b41ca0(const char** text);
void FUN_141b41e60(const char** text);

void FUN_141394710(ScriptLog* log, const char* text, uint32_t severity, uint32_t stackId)
{
    CachedErrorMessage message;
    FUN_14270a120(&message);
    message.dispatchTable = DAT_142d8dce0;
    message.text = text;
    FUN_141b41ca0(&message.cachedText);
    log->dispatchTable->reportError(log, &message, severity, stackId);
    FUN_141b41e60(&message.cachedText);
    FUN_14270a140(&message);
}
}   // namespace f4m_141394710

// @f4 0x1413949e0
namespace f4m_1413949e0 {
// BSScript::IVirtualMachine::PostErrorToLogger<char const [45]>  // src: PDB 1.10.155
// Posts a cached, stack-identified error to the virtual machine's logger.

// The cached error message object.  // src: PDB 1.10.155
//   +0x00 vftable (ICachedErrorMessage base)
//   +0x08 Message
//   +0x10 sCachedValue
struct CachedErrorMessage
{
    const void* vftable;         // +0x00
    const char* Message;         // +0x08
    BSFixedString sCachedValue;  // +0x10
};

// IVirtualMachine has its vftable at offset zero.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;  // +0x00
};

// vftable of CachedErrorMessageImpl<char const *>.  // src: PDB 1.10.155
extern const unsigned char DAT_142d8dce0[];

extern "C" {
void FUN_14270a120(CachedErrorMessage* self);      // ICachedErrorMessage ctor  // src: PDB 1.10.155
void FUN_14270a140(CachedErrorMessage* self);      // ICachedErrorMessage dtor  // src: PDB 1.10.155
void FUN_141b41ca0(BSFixedString* self);           // BSFixedString ctor  // src: PDB 1.10.155
void FUN_141b41e60(BSFixedString* self);           // BSFixedString dtor  // src: PDB 1.10.155
}

void FUN_1413949e0(IVirtualMachine* self, const char* aFunctorOrString, unsigned int aStackID, int aSeverity)
{
    CachedErrorMessage msg;
    FUN_14270a120(&msg);
    msg.vftable = DAT_142d8dce0;
    msg.Message = aFunctorOrString;
    FUN_141b41ca0(&msg.sCachedValue);

    // PostCachedErrorToLogger is virtual, at slot 0x1e0 / 8 = 60.  // src: PDB 1.10.155
    ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, int))self->__vftable[60])(
        self, &msg, aStackID, aSeverity);

    FUN_141b41e60(&msg.sCachedValue);
    FUN_14270a140(&msg);
}
}   // namespace f4m_1413949e0

// @f4 0x141394b90
namespace f4m_141394b90 {
// Cached BSScript error messages are passed to the sink through a virtual call.
// src: RTTI names in the executable
extern "C" {
void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* storage);
void FUN_141b41e60(void* storage);
}

namespace BSScript {

class __declspec(novtable) ICachedErrorMessage {
public:
    __forceinline ICachedErrorMessage() { FUN_14270a120(this); }
    virtual void GetMessage() = 0;
};

namespace Internal {

template <class T>
struct MessageValue {
    __forceinline explicit MessageValue(T text) : m_text(text) {}
    T m_text;
};

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage, public MessageValue<T> {
public:
    __forceinline explicit CachedErrorMessageImpl(T text) : MessageValue<T>(text) {}
    void GetMessage() override {}
};

}  // namespace Internal
}  // namespace BSScript

struct MessageReference {
    __forceinline explicit MessageReference(void* message) { FUN_141b41ca0(this); }
    void* m_message;
    char m_pad[8];
};


class ErrorSink {
public:
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual void slot21() = 0;
    virtual void slot22() = 0;
    virtual void slot23() = 0;
    virtual void slot24() = 0;
    virtual void slot25() = 0;
    virtual void slot26() = 0;
    virtual void slot27() = 0;
    virtual void slot28() = 0;
    virtual void slot29() = 0;
    virtual void slot30() = 0;
    virtual void slot31() = 0;
    virtual void slot32() = 0;
    virtual void slot33() = 0;
    virtual void slot34() = 0;
    virtual void slot35() = 0;
    virtual void slot36() = 0;
    virtual void slot37() = 0;
    virtual void slot38() = 0;
    virtual void slot39() = 0;
    virtual void slot40() = 0;
    virtual void slot41() = 0;
    virtual void slot42() = 0;
    virtual void slot43() = 0;
    virtual void slot44() = 0;
    virtual void slot45() = 0;
    virtual void slot46() = 0;
    virtual void slot47() = 0;
    virtual void slot48() = 0;
    virtual void slot49() = 0;
    virtual void slot50() = 0;
    virtual void slot51() = 0;
    virtual void slot52() = 0;
    virtual void slot53() = 0;
    virtual void slot54() = 0;
    virtual void slot55() = 0;
    virtual void slot56() = 0;
    virtual void slot57() = 0;
    virtual void slot58() = 0;
    virtual void slot59() = 0;
    virtual void ReportError(BSScript::ICachedErrorMessage* message, uint32_t line, uint32_t column) = 0;

    void FUN_141394b90(char const* text, uint32_t line, uint32_t column);
};

void ErrorSink::FUN_141394b90(char const* text, uint32_t line, uint32_t column) {
    BSScript::Internal::CachedErrorMessageImpl<char const*> message(text);
    MessageReference reference(&message);
    ReportError(&message, line, column);
    FUN_141b41e60(&reference);
    FUN_14270a140(&message);
}
}   // namespace f4m_141394b90

// @f4 0x141394cb0
namespace f4m_141394cb0 {
// Engine functions that construct / release the string and the message base.
void FUN_14270a120(void* base);
void FUN_14270a140(void* base);
void FUN_141b41ca0(BSFixedString* str);
void FUN_141b41e60(BSFixedString* str);

namespace BSScript {
namespace Internal {

// A cached error message with a virtual interface and a source string.  Constructing one
// in place writes its vftable pointer and stores the source string beside it.
template <class T>
struct CachedErrorMessageImpl {
    CachedErrorMessageImpl(T src) : value(src) {}
    virtual void GetMessage();
    T value;
};

} // namespace Internal
} // namespace BSScript

// Storage for the message: vftable pointer, source string, cached fixed string.
struct MessageStorage {
    void* vftable;
    const char* value;
    BSFixedString cached;
};

// The reporting host dispatches through virtual slot 60 (byte offset 0x1e0).
struct ReportHost {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual void slot21() = 0;
    virtual void slot22() = 0;
    virtual void slot23() = 0;
    virtual void slot24() = 0;
    virtual void slot25() = 0;
    virtual void slot26() = 0;
    virtual void slot27() = 0;
    virtual void slot28() = 0;
    virtual void slot29() = 0;
    virtual void slot30() = 0;
    virtual void slot31() = 0;
    virtual void slot32() = 0;
    virtual void slot33() = 0;
    virtual void slot34() = 0;
    virtual void slot35() = 0;
    virtual void slot36() = 0;
    virtual void slot37() = 0;
    virtual void slot38() = 0;
    virtual void slot39() = 0;
    virtual void slot40() = 0;
    virtual void slot41() = 0;
    virtual void slot42() = 0;
    virtual void slot43() = 0;
    virtual void slot44() = 0;
    virtual void slot45() = 0;
    virtual void slot46() = 0;
    virtual void slot47() = 0;
    virtual void slot48() = 0;
    virtual void slot49() = 0;
    virtual void slot50() = 0;
    virtual void slot51() = 0;
    virtual void slot52() = 0;
    virtual void slot53() = 0;
    virtual void slot54() = 0;
    virtual void slot55() = 0;
    virtual void slot56() = 0;
    virtual void slot57() = 0;
    virtual void slot58() = 0;
    virtual void slot59() = 0;
    virtual void report(MessageStorage* msg, int code, int flags) = 0;
};

void FUN_141394cb0(ReportHost* self, const char* message, int code, int flags) {
    MessageStorage storage;
    FUN_14270a120(&storage);
    new (&storage) BSScript::Internal::CachedErrorMessageImpl<const char*>(message);
    FUN_141b41ca0(&storage.cached);
    self->report(&storage, code, flags);
    FUN_141b41e60(&storage.cached);
    FUN_14270a140(&storage);
}
}   // namespace f4m_141394cb0

// @f4 0x141394ef0
namespace f4m_141394ef0 {
extern "C" void FUN_14270a120(void* self);
extern "C" void FUN_141b41ca0(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_14270a140(void* self);
extern "C" uint8_t DAT_142d8dce0[];

struct Cls_141394ef0 {
    uint8_t unk00[0x1e0];
};

struct CachedErrorMessage_141394ef0 {
    void* vftable;
    void* unk08;
    uint8_t unk10[0x10];
};

extern "C" void FUN_141394ef0(Cls_141394ef0* self, void** msg, uint32_t a, uint32_t b)
{
    void* rbx = *msg;
    CachedErrorMessage_141394ef0 obj;
    FUN_14270a120(&obj);
    obj.vftable = DAT_142d8dce0;
    obj.unk08 = rbx;
    FUN_141b41ca0(&obj.unk10);
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*, CachedErrorMessage_141394ef0*, uint32_t, uint32_t)>(vtbl[0x3c])(self, &obj, a, b);
    FUN_141b41e60(&obj.unk10);
    FUN_14270a140(&obj);
}
}   // namespace f4m_141394ef0
