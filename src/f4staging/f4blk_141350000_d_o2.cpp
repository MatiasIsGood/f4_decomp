// src/f4staging/f4blk_141350000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x14135d490
namespace f4m_14135d490 {
// src: PC_PDB_2019 0x14135d490

extern "C" {
    extern uint32_t _tls_index;
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern char DAT_142c4bb83[];
    void FUN_14136c5f0(void*, const char*, const char*, const char*);
    void FUN_141b41ca0(void*);
    void FUN_141b41e60(void*);
    void FUN_141b41e70(void*, const char*);
    const char* FUN_141b41fe0(const void*);
}

struct ErrorBuffer {
    char data[520];
    const char* ptr;
    uint32_t length;
};

struct MessageObject;
struct ScriptContext;

struct Holder {
    ScriptContext* object;
    const char* name;
};

struct ScriptContext {
    virtual void p00(), p01(), p02(), p03(), p04(), p05(), p06(), p07(), p08(), p09();
    virtual void p10(), p11(), p12(), p13(), p14(), p15(), p16(), p17(), p18(), p19();
    virtual void p20(), p21(), p22(), p23(), p24(), p25(), p26(), p27(), p28(), p29();
    virtual void p30(), p31(), p32(), p33(), p34(), p35(), p36(), p37(), p38(), p39();
    virtual void p40(), p41(), p42(), p43(), p44(), p45(), p46(), p47(), p48(), p49();
    virtual void p50();
    virtual MessageObject* getMessage();
    const char* name;
};

struct MessageObject {
    virtual void q00(), q01(), q02(), q03(), q04(), q05(), q06(), q07(), q08(), q09();
    virtual void q10(), q11(), q12(), q13(), q14();
    virtual void format(const char*, BSFixedString&);
};

struct Captures {
    Holder* holder;
    const char* name;
};

void FUN_14135d490(Captures* self, BSFixedString& result)
{
    BSFixedString messageBuffer;
    FUN_141b41ca0(&messageBuffer);

    Holder* holder = self->holder;
    const uint32_t previousContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 18;

    MessageObject* messageObject = holder->object->getMessage();
    messageObject->format(holder->name, messageBuffer);

    DAT_146a8c9c0 = previousContext;

    char objectName[260];
    strncpy_s(objectName, sizeof(objectName), self->name, sizeof(objectName) - 1);

    objectName[259] = 0;
    ErrorBuffer errorBuffer;
    errorBuffer.ptr = 0;
    errorBuffer.length = 0;

    const char* messageText = FUN_141b41fe0(&messageBuffer);
    FUN_14136c5f0(&errorBuffer, "%s: %s.", messageText, objectName);

    const char* text = errorBuffer.ptr ? errorBuffer.ptr : DAT_142c4bb83;
    FUN_141b41e70(&result, text);

    errorBuffer.ptr = 0;
    FUN_141b41e60(&messageBuffer);
}
}   // namespace f4m_14135d490

// @f4 0x14135d5b0
namespace f4m_14135d5b0 {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void FUN_1426e3bc0(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void FUN_14135d5b0(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            FUN_1426e3bc0(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace f4m_14135d5b0

// @f4 0x14135d680
namespace f4m_14135d680 {
// Binds a script object to the handle of a native object: if the virtual machine knows the object's script type
// and the handle is of that type (or empty), the bind policy attaches the object to the handle.

class ScriptTypeInfo
{
public:
	virtual ~ScriptTypeInfo();

	long refCount;       // 08
	BSFixedString name;  // 10
};

struct ScriptTypeInfoRef
{
	ScriptTypeInfoRef(const ScriptTypeInfoRef& a_rhs) :
		ptr(0)
	{
		if (a_rhs.ptr) {
			ptr = a_rhs.ptr;
			_InterlockedIncrement(&ptr->refCount);
		}
	}

	void Release()
	{
		if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
			delete ptr;
	}

	ScriptTypeInfo* ptr;
};

struct ScriptObject
{
	uint64_t unk00;          // 00
	ScriptTypeInfoRef type;  // 08
};

struct ScriptObjectPtr
{
	ScriptObject* ptr;  // 00
};

class IObjectHandlePolicy
{
public:
	virtual ~IObjectHandlePolicy();
	virtual bool HandleIsType(uint32_t a_typeID, uint64_t a_handle);
	virtual void Unk10();
	virtual void Unk18();
	virtual void Unk20();
	virtual void Unk28();
	virtual uint64_t EmptyHandle();
	virtual uint64_t GetHandleForObject(uint32_t a_typeID, const void* a_object);
};

struct ObjectBindPolicy
{
	void FUN_1426e3bc0(ScriptObjectPtr& a_object, uint64_t a_handle);
};

class IVirtualMachine
{
public:
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void Unk20();
	virtual void Unk28();
	virtual void Unk30();
	virtual void Unk38();
	virtual void Unk40();
	virtual void Unk48();
	virtual void Unk50();
	virtual void Unk58();
	virtual bool GetScriptObjectType(const BSFixedString& a_name, uint32_t& a_typeID);
	virtual void Unk68();
	virtual void Unk70();
	virtual void Unk78();
	virtual void Unk80();
	virtual void Unk88();
	virtual void Unk90();
	virtual void Unk98();
	virtual void UnkA0();
	virtual void UnkA8();
	virtual void UnkB0();
	virtual void UnkB8();
	virtual void UnkC0();
	virtual void UnkC8();
	virtual void UnkD0();
	virtual void UnkD8();
	virtual void UnkE0();
	virtual void UnkE8();
	virtual void UnkF0();
	virtual void UnkF8();
	virtual void Unk100();
	virtual void Unk108();
	virtual void Unk110();
	virtual void Unk118();
	virtual void Unk120();
	virtual void Unk128();
	virtual void Unk130();
	virtual void Unk138();
	virtual void Unk140();
	virtual void Unk148();
	virtual void Unk150();
	virtual void Unk158();
	virtual void Unk160();
	virtual void Unk168();
	virtual void Unk170();
	virtual void Unk178();
	virtual void Unk180();
	virtual void Unk188();
	virtual void Unk190();
	virtual void Unk198();
	virtual void Unk1A0();
	virtual ObjectBindPolicy* GetObjectBindPolicy();
};

void FUN_14135d680(ScriptObjectPtr& a_object, const void* a_native, IObjectHandlePolicy& a_policy,
	IVirtualMachine& a_vm)
{
	uint32_t typeID = 0;
	ScriptTypeInfoRef type(a_object.ptr->type);
	if (a_vm.GetScriptObjectType(type.ptr->name, typeID)) {
		uint64_t handle = a_policy.GetHandleForObject(0, a_native);
		if (a_policy.HandleIsType(typeID, handle) || handle == a_policy.EmptyHandle()) {
			a_vm.GetObjectBindPolicy()->FUN_1426e3bc0(a_object, handle);
		}
	}
	type.Release();
}
}   // namespace f4m_14135d680

// @f4 0x14135d750
namespace f4m_14135d750 {
namespace BSScript {

class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();

    volatile long refCount; // 08
    BSFixedString name;     // 10
};

class Object {
public:
    void* unk00;              // 00
    ObjectTypeInfo* typeInfo; // 08
};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t typeId, uint64_t handle);
    virtual bool IsHandleObjectAvailable(uint64_t handle);
    virtual bool Unk03();
    virtual bool Unk04();
    virtual bool Unk05();
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t typeId, const void* object);
};

class IObjectBindPolicy;

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual bool GetTypeIDForScriptObject(const BSFixedString& className, uint32_t& typeId);
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual IObjectBindPolicy* GetObjectBindPolicy();
};

} // namespace BSScript

void FUN_1426e3bc0(BSScript::IObjectBindPolicy* policy, BSScript::Object** object, uint64_t handle);

// src: reasoned name (binds a script object to the handle of its native object when the handle fits the script type)
void BindScriptObjectToNative_14135d750(BSScript::Object** object, const void* native, BSScript::IObjectHandlePolicy* handlePolicy,
                              BSScript::IVirtualMachine* vm)
{
    uint32_t typeId = 0;
    BSScript::ObjectTypeInfo* typeInfo = 0;
    if ((*object)->typeInfo) {
        typeInfo = (*object)->typeInfo;
        _InterlockedIncrement(&typeInfo->refCount);
    }
    if (vm->GetTypeIDForScriptObject(typeInfo->name, typeId)) {
        uint64_t handle = handlePolicy->GetHandleForObject(0x6b, native);
        if (handlePolicy->HandleIsType(typeId, handle) || handle == handlePolicy->EmptyHandle()) {
            FUN_1426e3bc0(vm->GetObjectBindPolicy(), object, handle);
        }
    }
    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0) {
        delete typeInfo;
    }
}
}   // namespace f4m_14135d750

// @f4 0x14135d820
namespace f4m_14135d820 {
class Target_14135d820
{
public:
    void FUN_1426e3bc0(void* self, uint64_t value);
};

class Stream_14135d820
{
public:
    virtual void d0();
    virtual bool Check(uint32_t value, uint64_t pos);
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual uint64_t GetEnd();
    virtual uint64_t Seek(uint32_t count, uint64_t pos);
};

class Owner_14135d820
{
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual bool Lookup(void* key, uint32_t* out);
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual Target_14135d820* GetTarget();
};

class Counted_14135d820
{
public:
    virtual void* Destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t pad0c;
    char key[1];
};

struct Inner_14135d820
{
    uint64_t pad;
    Counted_14135d820* counted;
};

struct Holder_14135d820
{
    Inner_14135d820* inner;

    void FUN_14135d820(uint64_t pos, Stream_14135d820* stream, Owner_14135d820* owner);
};

void Holder_14135d820::FUN_14135d820(uint64_t pos, Stream_14135d820* stream, Owner_14135d820* owner)
{
    Counted_14135d820* c = 0;
    uint32_t value = 0;
    if (inner->counted)
    {
        c = inner->counted;
        _InterlockedIncrement((long*)&c->refCount);
    }
    if (owner->Lookup(c->key, &value))
    {
        uint64_t p = stream->Seek(4, pos);
        if (stream->Check(value, p) || p == stream->GetEnd())
            owner->GetTarget()->FUN_1426e3bc0(this, p);
    }
    if (c && _InterlockedDecrement((long*)&c->refCount) == 0)
        c->Destroy(1);
}
}   // namespace f4m_14135d820
