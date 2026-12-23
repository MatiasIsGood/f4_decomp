// src/f4staging/f4blk_141470000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141471020
namespace f4m_141471020 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_14146fe40(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_141471020(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_14146fe40(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141471020

// @f4 0x1414710a0
namespace f4m_1414710a0 {
struct Visitor_1414710a0
{
    void* context;
    int* value;
};

int FUN_14146f6e0(void* context, void** item, int value, uint32_t flags);

struct ItemList_1414710a0
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }

    int FUN_1414710a0(Visitor_1414710a0* visitor);
};

int ItemList_1414710a0::FUN_1414710a0(Visitor_1414710a0* visitor)
{
    void** it = begin();
    void** last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = FUN_14146f6e0(visitor->context, it, *visitor->value, 0x5265c00);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1414710a0

// @f4 0x141471130
namespace f4m_141471130 {
struct Element_141471130
{
    char bytes[0x10];
};

struct Context_141471130
{
    void* owner;                // 0x00
    uint32_t* key;             // 0x08
};

int FUN_14146f490(void* owner, Element_141471130* element, uint32_t key, void* extra);

struct ElementList_141471130
{
    Element_141471130* data;    // 0x00
    char pad08[8];
    uint32_t size;              // 0x10

    Element_141471130* begin() { return size == 0 ? 0 : data; }
    Element_141471130* end() { return size == 0 ? 0 : data + size; }

    int FUN_141471130(Context_141471130* context);
};

// Visits every element; stops at the first result other than 1 and returns it.
int ElementList_141471130::FUN_141471130(Context_141471130* context)
{
    Element_141471130* it = begin();
    Element_141471130* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = FUN_14146f490(context->owner, it, *context->key, 0);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141471130

// @f4 0x1414711c0
namespace f4m_1414711c0 {
struct ArrayItem;

struct ItemVisitor {
    int FUN_14146ffb0(ArrayItem* const& item);
};

struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    ArrayItem** begin() {
        ArrayItem** first = 0;
        if (size)
            first = static_cast<ArrayItem**>(data);
        return first;
    }
    ArrayItem** end() {
        ArrayItem** last = 0;
        if (size)
            last = static_cast<ArrayItem**>(data) + size;
        return last;
    }

    int FUN_1414711c0(ItemVisitor& visitor);
};

// Visits every item until the visitor returns something other than 1.
int ItemArray::FUN_1414711c0(ItemVisitor& visitor) {
    int result = 1;
    for (ArrayItem*& item : *this) {
        result = visitor.FUN_14146ffb0(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1414711c0

// @f4 0x141471240
namespace f4m_141471240 {
void FUN_14270a120(void*) throw();
void FUN_14270a140(void*) throw();
void FUN_141b41ca0(void*) throw();
void FUN_141b41e60(void*) throw();
extern unsigned char DAT_142db5998[];

class ErrorLogger {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void Log(void*, int) throw();
};

struct Holder {
    uint64_t pad0;
    uint64_t pad8;
    uint64_t pad10;
    ErrorLogger* logger;
};

struct Functor {
    Holder* holder;
};

class PtrArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct CachedErrorMessage {
    void* vtbl;
    void* lambda;
    const char* text;
};

int FUN_141471240(PtrArray* arr, Functor* functor)
{
    void** item = arr->begin();
    void** end = arr->end();
    void* vt = DAT_142db5998;
    for (; item != end; ++item) {
        if (*item) {
            void** savedItem = item;
            ErrorLogger* logger = functor->holder->logger;
            CachedErrorMessage msg;
            FUN_14270a120(&msg);
            msg.vtbl = vt;
            msg.lambda = &savedItem;
            FUN_141b41ca0(&msg.text);
            logger->Log(&msg, 0);
            FUN_141b41e60(&msg.text);
            FUN_14270a140(&msg);
        }
    }
    return 1;
}
}   // namespace f4m_141471240

// @f4 0x141471310
namespace f4m_141471310 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Visitor
{
    void* unknown000;
    uint32_t* unknown008;
};

uint32_t FUN_14146f490(void* context, Element* element, uint32_t value, int milliseconds);

class ElementArray
{
public:
    uint32_t FUN_141471310(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_141471310(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = FUN_14146f490(visitor->unknown000, element, *visitor->unknown008, 0x5265c00);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141471310

// @f4 0x1414713a0
namespace f4m_1414713a0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_14146ef50(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1414713a0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_14146ef50(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1414713a0

// @f4 0x1414714c0
namespace f4m_1414714c0 {
extern char DAT_142db5a80;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1414714c0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142db5a80;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1414714c0

// @f4 0x141471540
namespace f4m_141471540 {
extern char DAT_142db5a68;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_141471540(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142db5a68;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_141471540

// @f4 0x1414715c0
namespace f4m_1414715c0 {
extern char DAT_142db59b0;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1414715c0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142db59b0;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1414715c0

// @f4 0x141471640
namespace f4m_141471640 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8dce0;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_141471640(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8dce0;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_141471640

// @f4 0x1414716c0
namespace f4m_1414716c0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142db59e0;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_1414716c0(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142db59e0;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_1414716c0

// @f4 0x141471740
namespace f4m_141471740 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142db5998;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_141471740(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142db5998;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_141471740

// @f4 0x1414717c0
namespace f4m_1414717c0 {
// The engine's cached error message: a base error object, the script value the
// message was built from, and a reference-counted payload.  src: RTTI
// (BSScript::Internal::CachedErrorMessageImpl<lambda> vtable at 0x142db5980)
struct CachedErrorMessageImpl {
    void* vtable;     // 0x00
    void* payload;    // 0x08
    void* reference;  // 0x10
};

// The receiver of the message: its vtable pointer, with the reporting entry at
// +0x1e8.  src: reasoned name (BSScript error sink)
struct BSReportTargetVtbl {
    uint8_t pad000[0x1E8];                                            // 0x000
    void (__fastcall* report)(void* self, void* message, uint32_t code);  // 0x1E8
};

struct BSReportTarget {
    BSReportTargetVtbl* vtbl;  // 0x00
};

// The derived vtable of CachedErrorMessageImpl for this call site.
extern unsigned char DAT_142db5980[];

extern "C" void FUN_14270a120(void* message);  // ICachedErrorMessage ctor
extern "C" void FUN_14270a140(void* message);  // ICachedErrorMessage dtor
extern "C" void FUN_141b41ca0(void* reference);  // payload ctor
extern "C" void FUN_141b41e60(void* reference);  // payload dtor

// Builds a cached error message for a script value and reports it through the
// receiver's vtable slot +0x1e8.  src: reasoned name (RTTI:
// BSScript::Internal::CachedErrorMessageImpl at the vtable load)
void BSScript_ReportCachedErrorMessage(BSReportTarget* self, void* payload, uint32_t code)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.payload = payload;
    message.vtable = DAT_142db5980;
    FUN_141b41ca0(&message.reference);

    self->vtbl->report(self, &message, code);

    FUN_141b41e60(&message.reference);
    FUN_14270a140(&message);
}
}   // namespace f4m_1414717c0

// @f4 0x141471840
namespace f4m_141471840 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142db59c8;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_141471840(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142db59c8;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_141471840

// @f4 0x1414718c0
namespace f4m_1414718c0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142db5a28;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_1414718c0(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142db5a28;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_1414718c0

// @f4 0x141471940
namespace f4m_141471940 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142db59f8;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_141471940(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142db59f8;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_141471940

// @f4 0x1414719c0
namespace f4m_1414719c0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142db5950;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_1414719c0(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142db5950;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_1414719c0

// @f4 0x141471a40
namespace f4m_141471a40 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142db5a10;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_141471a40(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142db5a10;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_141471a40

// @f4 0x141471ac0
namespace f4m_141471ac0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142db5968;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_141471ac0(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142db5968;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_141471ac0

// @f4 0x141471b40
namespace f4m_141471b40 {
class Stream_141471b40 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual int Slot04(unsigned int size, void* buffer);
};

// src: reasoned; reads a 32-bit value through slot 4 and stores it in *result on success; returns the read status. Name unknown.
int FUN_141471b40(Stream_141471b40* stream, unsigned int* result)
{
    unsigned int value;
    int error = stream->Slot04(4, &value);
    if (error == 0) {
        *result = value;
    }
    return error;
}
}   // namespace f4m_141471b40

// @f4 0x141471b80
namespace f4m_141471b80 {
// A script timer's intrusive reference count and the two fields the search compares.
namespace GameScript {
namespace Internal {
struct ScriptTimer {
    volatile long refCount;
    uint32_t reserved0;
    uint32_t id;
    uint32_t reserved1;
    void* object;
};
}
}

using GameScript::Internal::ScriptTimer;

struct FindTimerItemWithObjectAndIDFunctor {
    void* object;
    uint32_t id;
    mutable bool found;
};

struct ScriptTimerHeap {
    ScriptTimer** items;
    uint32_t capacity;
    uint32_t reserved;
    uint32_t size;
};

extern "C" void FUN_141473080(ScriptTimer* timer, int flags);
extern "C" void FUN_141473e80(ScriptTimerHeap* heap, uint32_t index);

// Drop one intrusive reference to a timer, destroying it when the count reaches zero.
static inline void ReleaseTimer(ScriptTimer* timer)
{
    if (timer && _InterlockedDecrement(&timer->refCount) == 0)
        FUN_141473080(timer, 1);
}

bool FUN_141471b80(ScriptTimerHeap* heap, const FindTimerItemWithObjectAndIDFunctor& functor)
{
    bool removed = false;

    for (uint32_t index = 0; index < heap->size; ++index) {
        ScriptTimer* const timer = heap->items[index];
        const bool matches = timer->object == functor.object && timer->id == functor.id;
        functor.found = functor.found || matches;
        if (!matches)
            continue;

        const uint32_t last = heap->size - 1;
        if (index == last) {
            ReleaseTimer(heap->items[last]);
            --heap->size;
        } else {
            ScriptTimer** const slot = &heap->items[index];
            ScriptTimer** const lastSlot = &heap->items[last];
            ScriptTimer* const displaced = *slot;
            ScriptTimer* const moved = *lastSlot;
            *slot = moved;
            *lastSlot = displaced;
            ReleaseTimer(heap->items[heap->size - 1]);
            --heap->size;
            FUN_141473e80(heap, index);
        }
        index = heap->size;
        removed = true;
    }
    return removed;
}
}   // namespace f4m_141471b80

// @f4 0x141471c90
namespace f4m_141471c90 {
namespace BSStorageDefs {
enum ErrorCode { kNoError = 0 };

struct StreamBuffer {
  char pad_00[0x10];
  char* cursor;
};
}  // namespace BSStorageDefs

// src: PC_PDB_2019 0x141471c90
class BSStorage;
BSStorageDefs::ErrorCode FUN_140466520(BSStorage* self, unsigned int size);

class BSStorage {
 public:
  virtual ~BSStorage() {}
  virtual void Slot1() {}
  virtual void Slot2() {}
  virtual void Slot3() {}
  virtual void Slot4() {}
  virtual BSStorageDefs::ErrorCode WriteBytes(unsigned int size, const void* data);

  BSStorageDefs::ErrorCode Write(int akValue);

  void* pad_08;
  BSStorageDefs::StreamBuffer* upStreamBuffer;
  bool UseStreamBuffer;
};

BSStorageDefs::ErrorCode BSStorage::Write(int akValue) {
  if (UseStreamBuffer && upStreamBuffer) {
    BSStorageDefs::ErrorCode result = FUN_140466520(this, sizeof(int));
    if (result == BSStorageDefs::kNoError) {
      BSStorageDefs::StreamBuffer* buffer = upStreamBuffer;
      *reinterpret_cast<int*>(buffer->cursor) = akValue;
      buffer->cursor += sizeof(int);
    }
    return result;
  }
  return WriteBytes(sizeof(int), &akValue);
}
}   // namespace f4m_141471c90

// @f4 0x141471d00
namespace f4m_141471d00 {
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries_141471d00(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    FUN_141b10fd0(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    FUN_141b10d50(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_141471d00

// @f4 0x141471d60
namespace f4m_141471d60 {
struct FUN_141471d60_Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// Constructor: initialises the heap allocator and array base, then reserves room for the requested count of 8-byte items.
FUN_141471d60_Array* FUN_141471d60(FUN_141471d60_Array* array, uint32_t reserve)
{
    FUN_141b10fd0(&array->allocator);
    FUN_141b10d00(&array->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    FUN_141b10d50(&array->base, functor, reserve, 8);
    return array;
}
}   // namespace f4m_141471d60

// @f4 0x141471de0
namespace f4m_141471de0 {
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries_141471de0(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    FUN_141b10fd0(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    FUN_141b10d50(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_141471de0

// @f4 0x141471e40
namespace f4m_141471e40 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry_141471e40
{
    void* value;
};

// BSTArray<PointerEntry_141471e40, BSTArrayHeapAllocator>
struct PointerEntryArray_141471e40 : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray_141471e40* FUN_141471e40(PointerEntryArray_141471e40* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry_141471e40));
    return array;
}
}   // namespace f4m_141471e40

// @f4 0x141471ea0
namespace f4m_141471ea0 {
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries_141471ea0(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    FUN_141b10fd0(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    FUN_141b10d50(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_141471ea0

// @f4 0x141471f00
namespace f4m_141471f00 {
// A heap-allocated array of 8-byte elements: the allocator block first, then
// the element count.  src: reasoned name (0x18-byte array object)
struct PointerArray {
    BSTArrayHeapAllocator alloc;  // 0x00
    BSTArrayBase base;            // 0x10
};

extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* alloc);
extern "C" void FUN_141b10d00(BSTArrayBase* base);
extern "C" bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor,
                              uint32_t capacity, uint32_t itemSize);

// Constructs an empty array and reserves room for capacity pointers.
// src: reasoned name (array construction with an initial capacity)
PointerArray* PointerArray_Construct(PointerArray* self, uint32_t capacity)
{
    FUN_141b10fd0(&self->alloc);
    FUN_141b10d00(&self->base);

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->alloc);
    FUN_141b10d50(&self->base, functor, capacity, sizeof(void*));
    return self;
}
}   // namespace f4m_141471f00

// @f4 0x141471f60
namespace f4m_141471f60 {
// One element of the array: two words.  src: reasoned name
struct ArrayEntry
{
    void* key;
    void* value;
};

// BSTArray<ArrayEntry, BSTArrayHeapAllocator>
struct EntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array with room for capacity elements.
EntryArray* FUN_141471f60(EntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(ArrayEntry));
    return array;
}
}   // namespace f4m_141471f60

// @f4 0x141471fc0
namespace f4m_141471fc0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* FUN_141471fc0(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_141471fc0
