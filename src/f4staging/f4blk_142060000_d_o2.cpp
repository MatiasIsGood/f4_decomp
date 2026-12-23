// src/f4staging/f4blk_142060000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <stdint.h>

// @f4 0x14206d1b0
namespace f4m_14206d1b0 {
// FUN_14206d1b0: runs FUN_14206ccf0 on its part at +0x138, then FUN_14206d050 on itself.
// src: reasoned (name unknown)
struct Inner_14206d1b0 {
    uint64_t unk00;  // 00

    void FUN_14206ccf0();
};

struct Object_14206d1b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    Inner_14206d1b0 part;  // 138

    void FUN_14206d050();
    void FUN_14206d1b0();
};

void Object_14206d1b0::FUN_14206d1b0()
{
    part.FUN_14206ccf0();
    FUN_14206d050();
}
}   // namespace f4m_14206d1b0

// @f4 0x14206d1e0
namespace f4m_14206d1e0 {
// FUN_14206d1e0: runs FUN_14206ccf0 on its part at +0x148, then FUN_14206d100 on itself.
// src: reasoned (name unknown)
struct Inner_14206d1e0 {
    uint64_t unk00;  // 00

    void FUN_14206ccf0();
};

struct Object_14206d1e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    Inner_14206d1e0 part;  // 148

    void FUN_14206d100();
    void FUN_14206d1e0();
};

void Object_14206d1e0::FUN_14206d1e0()
{
    part.FUN_14206ccf0();
    FUN_14206d100();
}
}   // namespace f4m_14206d1e0

// @f4 0x14206d210
namespace f4m_14206d210 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x138];
    unsigned char m148;
    uint8_t pad149[0x2f];
    unsigned char m178;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    Object3* m8;
    void* m10;
    void* m18;
};

struct Object3
{
    int m0;
};

struct Object4
{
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
    virtual void vf12(void*);
};

extern Object4* DAT_146577eb0;
extern "C" void FUN_14206ccf0(void*);
extern "C" void FUN_14206d050(Object*);
extern "C" void FUN_1420c6890(Object2*, unsigned int);

void FUN_14206d210(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->m178;
    int flags = sub->m0;
    if ((flags & 0x1f) > 9)
    {
        unsigned int shifted = (unsigned int)flags >> 9;
        if ((shifted & 1) != 0)
        {
            Object3* ref = sub->m8;
            if (--ref->m0 == 0)
            {
                DAT_146577eb0->vf12(ref);
            }
            sub->m8 = 0;
            sub->m0 &= -0x220;
            sub->m10 = 0;
            sub->m18 = 0;
        }
        else
        {
            FUN_1420c6890(sub, shifted);
        }
    }
    FUN_14206ccf0(&apArg1->m148);
    FUN_14206d050(apArg1);
}
}   // namespace f4m_14206d210

// @f4 0x14206d290
namespace f4m_14206d290 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x148];
    unsigned char m148;
    uint8_t pad149[0x2f];
    unsigned char m178;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    Object3* m8;
    void* m10;
    void* m18;
};

struct Object3
{
    int m0;
};

struct Object4
{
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
    virtual void vf12(void*);
};

extern Object4* DAT_146577eb0;
extern "C" void FUN_14206ccf0(void*);
extern "C" void FUN_14206d100(Object*);
extern "C" void FUN_1420c6890(Object2*, unsigned int);

void FUN_14206d290(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->m178;
    int flags = sub->m0;
    if ((flags & 0x1f) > 9)
    {
        unsigned int shifted = (unsigned int)flags >> 9;
        if ((shifted & 1) != 0)
        {
            Object3* ref = sub->m8;
            if (--ref->m0 == 0)
            {
                DAT_146577eb0->vf12(ref);
            }
            sub->m8 = 0;
            sub->m0 &= -0x220;
            sub->m10 = 0;
            sub->m18 = 0;
        }
        else
        {
            FUN_1420c6890(sub, shifted);
        }
    }
    FUN_14206ccf0(&apArg1->m148);
    FUN_14206d100(apArg1);
}
}   // namespace f4m_14206d290

// @f4 0x14206d310
namespace f4m_14206d310 {
// FUN_14206d310: runs FUN_14206ccf0 on its part at +0x138, then FUN_14206d050 on itself.
// src: reasoned (name unknown)
struct Inner_14206d310 {
    uint64_t unk00;  // 00

    void FUN_14206ccf0();
};

struct Object_14206d310 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    Inner_14206d310 part;  // 138

    void FUN_14206d050();
    void FUN_14206d310();
};

void Object_14206d310::FUN_14206d310()
{
    part.FUN_14206ccf0();
    FUN_14206d050();
}
}   // namespace f4m_14206d310

// @f4 0x14206d3c0
namespace f4m_14206d3c0 {
// Destructor of a Scaleform AS3 object with a Value member at +0x140 (class name unknown): releases the value (a
// weak reference drops its proxy and clears the value; other reference kinds go through ReleaseInternal), then the
// base part's destructor (FUN_14206d100).

namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* block);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace GFx { namespace AS3 {

class Value;
void FUN_1420c6890(Value* value) throw();  // ReleaseInternal

// src: Scaleform SDK (AS3 weak proxy: reference count first)
struct WeakProxy
{
    int32_t RefCount;
};

// src: Scaleform SDK (AS3::Value: flags with the kind in the low 5 bits, then the value storage)
class Value
{
public:
    ~Value() throw()
    {
        if ((int)kind > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    void ReleaseWeakRef() throw()
    {
        WeakProxy* p = proxy;
        if (--p->RefCount == 0)
            DAT_146577eb0->Free(p);
        kind = 0;
        weakRef = 0;
        proxy = 0;
        value = 0;
        value2 = 0;
    }

    union
    {
        uint32_t flags;  // 00
        struct
        {
            uint32_t kind : 5;
            uint32_t unknown : 4;
            uint32_t weakRef : 1;
        };
    };
    bool IsWeakRef() const { return weakRef != 0; }

    WeakProxy* proxy;   // 08
    void* value;        // 10
    void* value2;       // 18
};

}}  // GFx::AS3

class ObjectBase14206d3c0;
void FUN_14206d100(ObjectBase14206d3c0* object) throw();

class ObjectBase14206d3c0
{
public:
    ~ObjectBase14206d3c0() throw() { FUN_14206d100(this); }

    char unk000[0x140];
};

class Object14206d3c0 : public ObjectBase14206d3c0
{
public:
    ~Object14206d3c0() throw();

    GFx::AS3::Value member;   // 140
};

Object14206d3c0::~Object14206d3c0() throw()
{
}

}  // Scaleform
}   // namespace f4m_14206d3c0

// @f4 0x14206d450
namespace f4m_14206d450 {
class MemoryHeap
{
public:
	virtual void Unk00();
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
	virtual void Free(void* a_memory);  // 60
};

extern MemoryHeap* DAT_146577eb0;  // Scaleform::Memory::pGlobalHeap

struct WeakProxy
{
	void Release()
	{
		if (--refCount == 0)
			DAT_146577eb0->Free(this);
	}

	int32_t refCount;  // 00
};

class Value
{
public:
	void FUN_1420c6890();  // release a strong reference

	int8_t GetKind() const { return static_cast<int8_t>(flags & 0x1F); }
	bool IsWeakRef() const { return ((flags >> 9) & 1) != 0; }

	void ReleaseWeak()
	{
		proxy->Release();
		flags &= 0xFFFFFDE0;
		proxy = 0;
		object = 0;
		unk18 = 0;
	}

	static bool IsWeakFlag(uint32_t a_flags) { return ((a_flags >> 9) & 1) != 0; }

	void Release()
	{
		uint32_t f = flags;
		if (static_cast<int32_t>(f & 0x1F) > 9) {
			if (IsWeakFlag(f))
				ReleaseWeak();
			else
				FUN_1420c6890();
		}
	}

	uint32_t   flags;   // 00
	uint32_t   pad04;   // 04
	WeakProxy* proxy;   // 08
	void*      object;  // 10
	uint64_t   unk18;   // 18
};

class ValueOwner
{
public:
	void FUN_14206d340();
	void FUN_14206d450();

	uint8_t unk000[0x158];
	Value   value;  // 158
};

void ValueOwner::FUN_14206d450()
{
	value.Release();
	FUN_14206d340();
}
}   // namespace f4m_14206d450

// @f4 0x14206d4d0
namespace f4m_14206d4d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object2
{
    int32_t flags;
    uint8_t pad4[0x4];
    Object3* ref;
    void* field10;
    void* field18;
};

struct Object
{
    uint8_t pad0[0x160];
    Object2 value;
};

struct Object3
{
    int32_t count;
};

struct Object4
{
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
    virtual void vf12(void*);
};

extern Object4* DAT_146577eb0;
extern "C" void FUN_14206d3c0(Object*);
extern "C" void FUN_1420c6890(Object2*, uint32_t);

void FUN_14206d4d0(Object* apArg1)
{
    Object2* value = (Object2*)((uint8_t*)apArg1 + 0x160);
    int32_t flags = value->flags;
    if ((flags & 0x1f) > 9)
    {
        uint32_t shifted = (uint32_t)flags >> 9;
        if ((shifted & 1) != 0)
        {
            Object3* ref = value->ref;
            if (--ref->count == 0)
            {
                DAT_146577eb0->vf12(ref);
            }
            value->flags &= 0xfffffde0;
            value->ref = 0;
            value->field10 = 0;
            value->field18 = 0;
            FUN_14206d3c0(apArg1);
            return;
        }
        FUN_1420c6890(value, shifted);
    }
    FUN_14206d3c0(apArg1);
}
}   // namespace f4m_14206d4d0

// @f4 0x14206d570
namespace f4m_14206d570 {
// The engine's global memory heap. Only the slot this code calls is known; the others keep placeholder names.
struct MemoryHeap {
    virtual void Unk00();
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
    virtual void Free(void* block);
};

extern MemoryHeap* DAT_146577eb0;

struct WeakProxy {
    int32_t refCount;
};

// A script value: the low five bits of flags give its kind, bit 9 marks a weak reference.
struct ScriptValue {
    uint32_t flags;
    WeakProxy* weakProxy;
    void* object;
    uint64_t extra;
};

void FUN_1420c6890(ScriptValue* value);

inline int32_t GetKind(const ScriptValue& value) {
    return value.flags & 0x1F;
}

inline bool IsWeakRef(const ScriptValue& value) {
    return (value.flags >> 9) & 1;
}

struct ValueHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ScriptValue value;
};

// Releases the held value; a weak reference is dropped here and the value reset to undefined.
void FUN_14206d570(ValueHolder* holder) {
    ScriptValue& value = holder->value;
    if (GetKind(value) > 9) {
        if (IsWeakRef(value)) {
            WeakProxy* proxy = value.weakProxy;
            if (--proxy->refCount == 0) {
                DAT_146577eb0->Free(proxy);
            }
            value.weakProxy = 0;
            value.object = 0;
            value.extra = 0;
            value.flags &= 0xFFFFFDE0;
        } else {
            FUN_1420c6890(&value);
        }
    }
}
}   // namespace f4m_14206d570

// @f4 0x14206d650
namespace f4m_14206d650 {
// The global heap; slot 12 frees a block.  src: modding community (Scaleform MemoryHeap)
class MemoryHeap {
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
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* block);
};

extern MemoryHeap* DAT_146577eb0;

// A weak reference's shared proxy.  src: modding community (Scaleform WeakProxy)
struct WeakProxy {
    int32_t refCount;
};

// A script value: kind in the low five bits, weak flag at bit 9.  src: modding community (Scaleform AS3 Value)
struct ScriptValue;

// Releases a counted value's object.  src: reasoned name
void FUN_1420c6890(ScriptValue* value) throw();

// src: modding community (Scaleform AS3 Value)
struct ScriptValue {
    uint32_t flags;
    char unknown004[4];
    WeakProxy* weakProxy;
    void* first;
    void* second;

    int32_t Kind() const { return flags & 0x1f; }
    bool IsRefCounted() const { return Kind() > 9; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }

    void ReleaseWeakRef()
    {
        WeakProxy* proxy = weakProxy;
        if (--proxy->refCount == 0)
            DAT_146577eb0->Free(proxy);
        weakProxy = 0;
        flags &= 0xfffffde0;
        first = 0;
        second = 0;
    }

    void Release()
    {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
};

// An object holding a script value at +0x18.  src: reasoned name
struct ValueHolder {
    char unknown000[0x18];
    ScriptValue value;

    void FUN_14206d650();
};

// Releases the held value.
void ValueHolder::FUN_14206d650()
{
    value.Release();
}
}   // namespace f4m_14206d650

// @f4 0x14206d6b0
namespace f4m_14206d6b0 {
// The global heap; slot 12 frees a block.  src: modding community (Scaleform MemoryHeap)
class MemoryHeap {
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
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* block);
};

extern MemoryHeap* DAT_146577eb0;

// A weak reference's shared proxy.  src: modding community (Scaleform WeakProxy)
struct WeakProxy {
    int32_t refCount;
};

// A script value: kind in the low five bits, weak flag at bit 9.  src: modding community (Scaleform AS3 Value)
struct ScriptValue;

// Releases a counted value's object.  src: reasoned name
void FUN_1420c6890(ScriptValue* value) throw();

// src: modding community (Scaleform AS3 Value)
struct ScriptValue {
    uint32_t flags;
    char unknown004[4];
    WeakProxy* weakProxy;
    void* first;
    void* second;

    int32_t Kind() const { return flags & 0x1f; }
    bool IsRefCounted() const { return Kind() > 9; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }

    void ReleaseWeakRef()
    {
        WeakProxy* proxy = weakProxy;
        if (--proxy->refCount == 0)
            DAT_146577eb0->Free(proxy);
        weakProxy = 0;
        flags &= 0xfffffde0;
        first = 0;
        second = 0;
    }

    void Release()
    {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
};

// An object holding a script value at +0x10.  src: reasoned name
struct ValueHolder {
    char unknown000[0x10];
    ScriptValue value;

    void FUN_14206d6b0();
};

// Releases the held value.
void ValueHolder::FUN_14206d6b0()
{
    value.Release();
}
}   // namespace f4m_14206d6b0

// @f4 0x14206d710
namespace f4m_14206d710 {
// The global heap; slot 12 frees a block.  src: modding community (Scaleform MemoryHeap)
class MemoryHeap {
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
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* block);
};

extern MemoryHeap* DAT_146577eb0;

// A weak reference's shared proxy.  src: modding community (Scaleform WeakProxy)
struct WeakProxy {
    int32_t refCount;
};

// A script value: kind in the low five bits, weak flag at bit 9.  src: modding community (Scaleform AS3 Value)
struct ScriptValue;

// Releases a counted value's object.  src: reasoned name
void FUN_1420c6890(ScriptValue* value) throw();

// src: modding community (Scaleform AS3 Value)
struct ScriptValue {
    uint32_t flags;
    char unknown004[4];
    WeakProxy* weakProxy;
    void* first;
    void* second;

    int32_t Kind() const { return flags & 0x1f; }
    bool IsRefCounted() const { return Kind() > 9; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }

    void ReleaseWeakRef()
    {
        WeakProxy* proxy = weakProxy;
        if (--proxy->refCount == 0)
            DAT_146577eb0->Free(proxy);
        weakProxy = 0;
        flags &= 0xfffffde0;
        first = 0;
        second = 0;
    }

    void Release()
    {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
};

// An object holding a script value at +0x18.  src: reasoned name
struct ValueHolder {
    char unknown000[0x18];
    ScriptValue value;

    void FUN_14206d710();
};

// Releases the held value.
void ValueHolder::FUN_14206d710()
{
    value.Release();
}
}   // namespace f4m_14206d710

// @f4 0x14206d770
namespace f4m_14206d770 {
class Allocator_14206d770
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_14206d770* DAT_146577eb0;

namespace Scaleform { namespace GFx { namespace AS3 {

struct Value_14206d770
{
    uint32_t flags;         // 0x00
    uint32_t pad04;
    static bool IsOwned(uint32_t f) { return (f >> 9) & 1; }
    static int Kind(uint32_t f) { int k = f & 0x1f; return k; }
    int* shared;            // 0x08
    void* second;           // 0x10
    void* third;            // 0x18
};

void FUN_1420c6890(Value_14206d770* value);

struct Multiname_FUN_14206ccf0
{
    ~Multiname_FUN_14206ccf0() throw();
    char data[0x30];
};

struct ReadValue
{
    char pad00[0x10];
    Value_14206d770 value;  // 0x10

    ~ReadValue() throw()
    {
        Value_14206d770* v = &value;
        uint32_t f = v->flags;
        if (Value_14206d770::Kind(f) > 9)
        {
            if (Value_14206d770::IsOwned(f))
            {
                int* shared = v->shared;
                if (--*shared == 0)
                    DAT_146577eb0->Free(shared);
                v->shared = 0;
                v->second = 0;
                v->third = 0;
                v->flags &= 0xfffffde0;
            }
            else
            {
                FUN_1420c6890(v);
            }
        }
    }
};

struct ReadValueMn : public ReadValue
{
    Multiname_FUN_14206ccf0 ArgMN;      // 0x30

    ~ReadValueMn() throw();
};

// src: PC_PDB_2019 0x14206d770
ReadValueMn::~ReadValueMn() throw()
{
}

} } }
}   // namespace f4m_14206d770

// @f4 0x14206d7e0
namespace f4m_14206d7e0 {
struct ValueAllocator;
struct ValueAllocatorDispatch
{
    void* inheritedMethods[12];
    void (*freeValue)(ValueAllocator*, void*);
};

struct ValueAllocator
{
    const ValueAllocatorDispatch* dispatch;
};

extern ValueAllocator* DAT_146577eb0;

struct ScriptValue
{
    int32_t flags;
    int32_t* referenceCount;
    void* payload;
    void* auxiliary;

    void ReleaseReference()
    {
        int32_t* count = referenceCount;
        if (--*count == 0)
        {
            ValueAllocator* allocator = DAT_146577eb0;
            allocator->dispatch->freeValue(allocator, count);
        }
        referenceCount = 0;
        flags &= ~0x21f;
        payload = 0;
        auxiliary = 0;
    }
};

struct DisplayState;
void FUN_14206ccf0(DisplayState* display);
void FUN_1420c6890(ScriptValue* value);

struct DisplayValue
{
    std::aligned_storage<0x18, 8>::type objectState;
    ScriptValue value;
    void* owner;

    void FUN_14206d7e0();
};

void DisplayValue::FUN_14206d7e0()
{
    FUN_14206ccf0(reinterpret_cast<DisplayState*>(this + 1));
    const int32_t flags = value.flags;
    if ((flags & 0x1f) > 9)
    {
        if ((static_cast<uint8_t>(static_cast<uint32_t>(flags) >> 9) & 1) ? true : false)
            value.ReleaseReference();
        else
            return FUN_1420c6890(&value);
    }
}
}   // namespace f4m_14206d7e0

// @f4 0x14206d850
namespace f4m_14206d850 {
class Allocator_14206d850
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_14206d850* DAT_146577eb0;

namespace Scaleform { namespace GFx { namespace AS3 {

struct Value_14206d850;
void FUN_1420c6890(Value_14206d850* value);

struct Value_14206d850
{
    uint32_t flags;         // 0x00
    uint32_t pad04;
    static bool IsOwned(uint32_t f) { return (f >> 9) & 1; }
    static int Kind(uint32_t f) { int k = f & 0x1f; return k; }
    int* shared;            // 0x08
    void* second;           // 0x10
    void* third;            // 0x18

    ~Value_14206d850() throw()
    {
        uint32_t f = flags;
        if (Kind(f) > 9)
        {
            if (IsOwned(f))
            {
                int* block = shared;
                if (--*block == 0)
                    DAT_146577eb0->Free(block);
                shared = 0;
                second = 0;
                third = 0;
                flags &= 0xfffffde0;
            }
            else
            {
                FUN_1420c6890(this);
            }
        }
    }
};

struct ReadValueMn
{
    ~ReadValueMn() throw();
    char data[0x60];
};

struct ReadValueMnObject : public ReadValueMn
{
    ~ReadValueMnObject() throw();
    Value_14206d850 ArgObject;      // 0x60
};

// src: PC_PDB_2019 0x14206d850
ReadValueMnObject::~ReadValueMnObject() throw()
{
}

} } }
}   // namespace f4m_14206d850

// @f4 0x14206d8d0
namespace f4m_14206d8d0 {
struct Allocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* p);
};

extern Allocator* DAT_146577eb0;

struct Shared {
    int32_t flags;
    uint32_t pad1;
    int32_t* refs;
    void* second;
    void* third;

    void FUN_1420c6890();
};

struct Target {
    uint8_t pad0[0x70];
    Shared shared;

    void FUN_14206d7e0();
    void FUN_14206d8d0();
};

void Target::FUN_14206d8d0()
{
    Shared* s = &shared;
    if ((s->flags & 0x1f) > 9) {
        bool owned = (bool)(((uint32_t)s->flags >> 9) & 1);
        if (owned) {
            int32_t* p = s->refs;
            if (--*p == 0)
                DAT_146577eb0->Free(p);
            s->flags &= 0xfffffde0;
            s->refs = 0;
            s->second = 0;
            s->third = 0;
            FUN_14206d7e0();
            return;
        }
        s->FUN_1420c6890();
    }
    FUN_14206d7e0();
}
}   // namespace f4m_14206d8d0

// @f4 0x14206da10
namespace f4m_14206da10 {
struct MemoryHeap {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void FreeMem(void* block);
};
extern MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace GFx {
namespace AS3 {

void FUN_1420c6890(void* value);

struct Value {
    int flags;
    int* refCount;
    void* extra0;
    void* extra1;

    bool IsRefCounted() const { return (((unsigned)flags >> 9) & 1) != 0; }

    ~Value() throw()
    {
        if ((flags & 0x1f) > 9) {
            if (IsRefCounted()) {
                int* count = refCount;
                if (--*count == 0)
                    DAT_146577eb0->FreeMem(count);
                flags &= ~0x21f;
                refCount = 0;
                extra0 = 0;
                extra1 = 0;
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

namespace TR {

struct ReadValue {
    void* first;
    void* second;
    void* third;
    Value result;
};

struct ReadValueObject : ReadValue {
    Value ArgObject;
    ~ReadValueObject() throw();
};

// src: PC_PDB_2019 0x14206da10
ReadValueObject::~ReadValueObject() throw() {}

} // namespace TR
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14206da10

// @f4 0x14206dc90
namespace f4m_14206dc90 {
extern "C" void* DAT_146577eb0;

struct Cls_14206dc90 {
    void** data;
    uint64_t count;
};

extern "C" void FUN_14206dc90(Cls_14206dc90* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        do {
            void* item = self->data[i];
            if (item != nullptr) {
                void* mgr = DAT_146577eb0;
                void* vtbl = *reinterpret_cast<void**>(mgr);
                reinterpret_cast<void(*)(void*, void*)>(reinterpret_cast<void**>(vtbl)[0xc])(mgr, *reinterpret_cast<void**>(item));
                mgr = DAT_146577eb0;
                vtbl = *reinterpret_cast<void**>(mgr);
                reinterpret_cast<void(*)(void*, void*)>(reinterpret_cast<void**>(vtbl)[0xc])(mgr, item);
            }
            ++i;
        } while (i < self->count);
    }
    void* mgr = DAT_146577eb0;
    void* vtbl = *reinterpret_cast<void**>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(reinterpret_cast<void**>(vtbl)[0xc])(mgr, self->data);
}
}   // namespace f4m_14206dc90

// @f4 0x14206dd10
namespace f4m_14206dd10 {
extern "C" void* DAT_146577eb0;
extern "C" void FUN_1420674f0(void* self);
extern "C" void FUN_1420672e0(void* self);
extern "C" void FUN_14210ead0(void* self);

struct Cls_14206dd10 {
    uint8_t unk00[0x18];
    uint64_t unk18;
    uint8_t unk20[0x48];
    void* ptr68;
};

extern "C" void FUN_14206dd10(Cls_14206dd10* self)
{
    void* p = self->ptr68;
    if (p != nullptr) {
        void* obj = DAT_146577eb0;
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xC])(obj, p);
    }
    FUN_1420674f0(reinterpret_cast<uint8_t*>(self) + 0x30);
    FUN_1420672e0(reinterpret_cast<uint8_t*>(self) + 0x18);
    FUN_14210ead0(self);
}
}   // namespace f4m_14206dd10

// @f4 0x14206dd60
namespace f4m_14206dd60 {
uint64_t FUN_14206b7c0(uint64_t);
uint64_t FUN_1421e3ef0(uint64_t);
uint64_t FUN_142128e20(uint64_t);
uint64_t FUN_14210ecb0(uint64_t);

extern unsigned char DAT_142eb0520[];
extern unsigned char DAT_142eb07c8[];
extern unsigned char DAT_142eb07e0[];

uint64_t FUN_14206dd60(uint64_t arg1)
{
    *reinterpret_cast<uint8_t*>(arg1 + 0x6d) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eb0520);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(DAT_142eb07c8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x90) = reinterpret_cast<uintptr_t>(DAT_142eb07e0);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0xd0);
    if (value5 == 0) {
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc8);
        if (value6 == 0) {
            const uint64_t callResult1 = FUN_14206b7c0(arg1 + 0x90);
            return FUN_1421e3ef0(arg1);
        }
        const uint64_t callResult1 = FUN_142128e20(value6);
        const uint64_t callResult2 = FUN_14206b7c0(arg1 + 0x90);
        return FUN_1421e3ef0(arg1);
    }
    const uint64_t callResult1 = FUN_14210ecb0(value5);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc8);
    if (value7 == 0) {
        const uint64_t callResult2 = FUN_14206b7c0(arg1 + 0x90);
        return FUN_1421e3ef0(arg1);
    }
    const uint64_t callResult2 = FUN_142128e20(value7);
    FUN_14206b7c0(arg1 + 0x90);
    return FUN_1421e3ef0(arg1);
}
}   // namespace f4m_14206dd60

// @f4 0x14206dde0
namespace f4m_14206dde0 {
extern "C" void FUN_1420c6790(void* self);

struct Cls_14206dde0 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    void* unk18;
};

struct RefCounted_14206dde0 {
    uint8_t unk00[0x20];
    uint32_t refCount;
};

static inline void DecRef_14206dde0(void* ptr)
{
    RefCounted_14206dde0* rc = static_cast<RefCounted_14206dde0*>(ptr);
    uint32_t v = rc->refCount;
    if ((v & 0x3fffffU) != 0) {
        rc->refCount = v - 1;
        FUN_1420c6790(ptr);
    }
}

extern "C" void FUN_14206dde0(Cls_14206dde0* self)
{
    void* p18 = self->unk18;
    if (p18 != nullptr) {
        if (reinterpret_cast<uintptr_t>(p18) & 1) {
            self->unk18 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p18) - 1);
        } else {
            DecRef_14206dde0(p18);
        }
    }
    void* p10 = self->unk10;
    if (p10 != nullptr) {
        if (reinterpret_cast<uintptr_t>(p10) & 1) {
            self->unk10 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p10) - 1);
        } else {
            DecRef_14206dde0(p10);
        }
    }
    void* p08 = self->unk08;
    if (p08 != nullptr) {
        if (reinterpret_cast<uintptr_t>(p08) & 1) {
            self->unk08 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p08) - 1);
        } else {
            DecRef_14206dde0(p08);
        }
    }
}
}   // namespace f4m_14206dde0

// @f4 0x14206de80
namespace f4m_14206de80 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x10 and +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    First first;
    char unknown011[0x17];
    Second second;

    void FUN_14206de80();
};

void FUN_142069560(Second* second);
void FUN_142067450(First* first);

// Tears the members down, last first.
void Owner::FUN_14206de80()
{
    FUN_142069560(&second);
    FUN_142067450(&first);
}
}   // namespace f4m_14206de80

// @f4 0x14206dea0
namespace f4m_14206dea0 {
extern const void* const DAT_142eb1960[];   // primary vtable
extern const void* const DAT_142eb1d48[];   // vtable of the second base

// Shared object with a plain (non-atomic) reference count.
struct SharedState
{
    char     pad00[0x18];
    int32_t  refCount;      // 18
};

struct Resource;

void FUN_1421aca00(SharedState* state);
void FUN_14210ecb0(Resource* resource);

struct ResourceHolder;
void FUN_142208840(ResourceHolder* object);

struct ResourceHolder
{
    const void* const* vtable;          // 000
    uint64_t           unk008;          // 008
    uint64_t           unk010;          // 010
    const void* const* secondVtable;    // 018
    char               pad020[0x110 - 0x20];
    Resource*          first;           // 110
    Resource*          second;          // 118
    SharedState*       state;           // 120

    void FUN_14206dea0();
};

// Destructor body: releases the shared state and both resources, then runs the base destructor.
void ResourceHolder::FUN_14206dea0()
{
    vtable = DAT_142eb1960;
    secondVtable = DAT_142eb1d48;
    SharedState* shared = state;
    if (--shared->refCount == 0)
        FUN_1421aca00(shared);
    if (second)
        FUN_14210ecb0(second);
    if (first)
        FUN_14210ecb0(first);
    FUN_142208840(this);
}
}   // namespace f4m_14206dea0

// @f4 0x14206df00
namespace f4m_14206df00 {
// A heap object reached through its function table; slot 12 frees a block.
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

extern HeapInterface* DAT_146577eb0;

// Destroys the elements in [first, last).
void FUN_14208f620(void* first, void* last);

// A heap-allocated range: first, last, end of storage, then the heap it came from.
struct HeapRange {
    void* first;
    void* last;
    void* storageEnd;
    void* heap;
};

struct HeapRangeOwner {
    char header[0x18];
    HeapRange ranges[3];
    void* block;
};

// src: reasoned name (frees the owned block, then destroys and frees each of the three ranges in reverse order)
void HeapRangeOwner_Destroy(HeapRangeOwner* owner)
{
    DAT_146577eb0->functions[12](DAT_146577eb0, owner->block);
    FUN_14208f620(owner->ranges[2].first, owner->ranges[2].last);
    DAT_146577eb0->functions[12](DAT_146577eb0, owner->ranges[2].first);
    FUN_14208f620(owner->ranges[1].first, owner->ranges[1].last);
    DAT_146577eb0->functions[12](DAT_146577eb0, owner->ranges[1].first);
    FUN_14208f620(owner->ranges[0].first, owner->ranges[0].last);
    DAT_146577eb0->functions[12](DAT_146577eb0, owner->ranges[0].first);
}
}   // namespace f4m_14206df00

// @f4 0x14206dff0
namespace f4m_14206dff0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Value;

struct Value
{
    int32_t m0; // +0x0
    uint8_t pad4[0x4];
    Object2* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object
{
    void* m0; // +0x0
    Object4* m8; // +0x8
    uint8_t pad10[0x10];
    Value m20; // +0x20
};

struct Object2
{
    unsigned int m0; // +0x0
};

struct Object3
{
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
    virtual void vf12(void*);
};

struct Object4
{
    uint8_t pad0[0x18];
    unsigned int m18; // +0x18
};

extern Object3* DAT_146577eb0;
extern unsigned char DAT_142eb0e08[];
void FUN_1420c6890(Value*, uint32_t);
void FUN_1421aca00(void*);

void FUN_14206dff0(Object* apArg1)
{
    Value* sub = &apArg1->m20;
    int flags = sub->m0;
    if (((int)(0x1f & flags)) > 9)
    {
        if ((1 & ((uint32_t)flags >> 9)) != 0)
        {
            void* __restrict value = sub->m8;
            if (--sub->m8->m0 == 0)
            {
                DAT_146577eb0->vf12(value);
            }
            sub->m8 = 0;
            sub->m0 &= -0x220;
            sub->m10 = 0;
            sub->m18 = 0;
        }
        else
        {
            FUN_1420c6890(sub, (uint32_t)flags >> 9);
        }
    }
    Object4* value6 = apArg1->m8;
    apArg1->m0 = DAT_142eb0e08;
    if (--value6->m18 == 0)
    {
        FUN_1421aca00(value6);
    }
}
}   // namespace f4m_14206dff0
