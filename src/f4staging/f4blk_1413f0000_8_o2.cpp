// src/f4staging/f4blk_1413f0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1413f8570
namespace f4m_1413f8570 {
struct Record_1413f8570
{
    unsigned char unknown[0x44];
    unsigned char value;
};

bool FUN_1413f8570(void*, void*, const Record_1413f8570* self)
{
    return self->value == 8;
}
}   // namespace f4m_1413f8570

// @f4 0x1413f8580
namespace f4m_1413f8580 {
struct Record_1413f8580
{
    unsigned char unknown[0x40];
    unsigned char value;
};

unsigned char FUN_1413f8580(void*, void*, const Record_1413f8580* self)
{
    return (self->value & 0x1u) != 0;
}
}   // namespace f4m_1413f8580

// @f4 0x1413f8590
namespace f4m_1413f8590 {
void FUN_1403b33d0(void*, void*);

void FUN_1413f8590(void*, void*, void* object, void* value)
{
    FUN_1403b33d0(object, value);
}
}   // namespace f4m_1413f8590

// @f4 0x1413f85b0
namespace f4m_1413f85b0 {
void FUN_1403b33d0(void*, void*);

void FUN_1413f85b0(void*, void*, void* object, void* value)
{
    FUN_1403b33d0(object, value);
}
}   // namespace f4m_1413f85b0

// @f4 0x1413f85d0
namespace f4m_1413f85d0 {
// Same code as 0x1413f1340 (matched). Original name unknown.

void FUN_1403b0de0(void* a_target, float a_value);

void FUN_1413f85d0(void* a_context, void* a_source, void* a_target, float a_value)
{
	FUN_1403b0de0(a_target, a_value);
}
}   // namespace f4m_1413f85d0

// @f4 0x1413f85f0
namespace f4m_1413f85f0 {
void FUN_1403b5560(void*, bool);

void FUN_1413f85f0(void*, void*, void* object, bool value)
{
    FUN_1403b5560(object, value);
}
}   // namespace f4m_1413f85f0

// @f4 0x1413f8620
namespace f4m_1413f8620 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413f8620(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413f8620

// @f4 0x1413f86b0
namespace f4m_1413f86b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1413f86b0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413f86b0

// @f4 0x1413f86d0
namespace f4m_1413f86d0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1413f86d0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1413f86d0

// @f4 0x1413f8ba0
namespace f4m_1413f8ba0 {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct Payload {
    virtual ~Payload();
    volatile long references;   // +0x08
    int pad0c;
    void* value;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    Payload* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct PayloadResolver {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct PayloadSource {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void FUN_1426e3bc0(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void FUN_1413f8ba0(PayloadLink** self, void* key, PayloadResolver* resolver,
                   PayloadSource* source)
{
    int id = 0;
    Payload* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (source->vm12(&held->value, &id)) {
        void* handle = resolver->vm07(0x2d, key);
        if (resolver->vm01(id, handle) || handle == resolver->vm06()) {
            FUN_1426e3bc0(source->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace f4m_1413f8ba0

// @f4 0x1413f8c70
namespace f4m_1413f8c70 {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct Payload {
    virtual ~Payload();
    volatile long references;   // +0x08
    int pad0c;
    void* value;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    Payload* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct PayloadResolver {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct PayloadSource {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void FUN_1426e3bc0(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void FUN_1413f8c70(PayloadLink** self, void* key, PayloadResolver* resolver,
                   PayloadSource* source)
{
    int id = 0;
    Payload* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (source->vm12(&held->value, &id)) {
        void* handle = resolver->vm07(0xe, key);
        if (resolver->vm01(id, handle) || handle == resolver->vm06()) {
            FUN_1426e3bc0(source->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace f4m_1413f8c70

// @f4 0x1413f8f00
namespace f4m_1413f8f00 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da6608[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = DAT_146a8c9c0; DAT_146a8c9c0 = auiContext; }
	~ContextScope() { DAT_146a8c9c0 = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* FUN_1413f8f00(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da6608;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413f8f00

// @f4 0x1413f8f80
namespace f4m_1413f8f80 {
extern char DAT_142da6528;
extern __declspec(thread) int DAT_146a8c9c0;
void FUN_14270da50(void* object, void* first, void* second, int third, int fourth);

struct TypeCode {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeCode() { raw = 0; }
    union {
        uint64_t raw;
        Fields fields;
    };
};

struct ScopedTag {
    int previous;
    ScopedTag(int tag) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    ~ScopedTag() { DAT_146a8c9c0 = previous; }
};

struct Function {
    void* vtable;
    char field_08[0x20];
    TypeCode returnType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* FUN_1413f8f80(Function* object, void* first, void* second, void* callback) {
    FUN_14270da50(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &DAT_142da6528;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace f4m_1413f8f80
