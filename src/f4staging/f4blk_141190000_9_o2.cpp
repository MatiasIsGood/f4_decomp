// src/f4staging/f4blk_141190000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1411990b0
namespace f4m_1411990b0 {
extern "C" void FUN_14108bbf0(void* self, void* arg);
extern "C" void FUN_140e8f060(void* self, void* arg);
extern "C" void FUN_14000ab60(void* out, void* in);
extern "C" void FUN_140d09aa0(void* self, void* arg, uint32_t flags);

struct Cls_1411990b0 {
    void* unk00;
    uint32_t unk08;
    uint8_t unk0c[0x14];
};

struct RefCounted_1411990b0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_1411990b0(Cls_1411990b0* self, void* arg)
{
    FUN_14108bbf0(arg, self->unk00);
    FUN_140e8f060(&self->unk0c, arg);

    uint32_t val = self->unk08;
    void* out = nullptr;
    FUN_14000ab60(&val, &out);

    void* ptr = out;
    FUN_140d09aa0(arg, ptr, 0);

    if (ptr != nullptr) {
        RefCounted_1411990b0* rc = reinterpret_cast<RefCounted_1411990b0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long v = old - 1;
        if ((v & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace f4m_1411990b0

// @f4 0x141199140
namespace f4m_141199140 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two floats read from a source by FUN_140e8f110 (which then adjusts the first when it is out of range).
struct FloatPair
{
	float m_first;   // 0
	float m_second;  // 4
};

NiRefObject* FUN_14108b190(void* a_source);
void FUN_140e8f110(FloatPair* a_pair, void* a_source);
void FUN_140009f10(void* a_source, unsigned int* a_value);

// A reference-counted pointer at +0, a four-byte value at +8 and a float pair at +0xc, all set from one source by
// FUN_141199140.
struct PointerValuePair_141199140
{
	NiPointer<NiRefObject> m_pointer;  // 00
	unsigned int           m_value;    // 08
	FloatPair              m_pair;     // 0C

	void FUN_141199140(void* a_source);
};

void PointerValuePair_141199140::FUN_141199140(void* a_source)
{
	NiRefObject* object = FUN_14108b190(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	FUN_140e8f110(&m_pair, a_source);
	FUN_140009f10(a_source, &m_value);
}
}   // namespace f4m_141199140

// @f4 0x141199430
namespace f4m_141199430 {
extern "C" {
    void FUN_1410c50d0(void* param);
    void FUN_14108bbf0(void* param1, void* param2);
}

struct TargetObject {
    void* vtable;
    void* unk_field_8;
};

void FUN_141199430(TargetObject* self, void* param_rdx) {
    void* param_rdi = param_rdx;
    TargetObject* param_rbx = self;

    FUN_1410c50d0(self);

    void* arg_rdx = param_rbx->unk_field_8;
    FUN_14108bbf0(param_rdi, arg_rdx);
}
}   // namespace f4m_141199430

// @f4 0x141199470
namespace f4m_141199470 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct LoadSource;

NiRefObject* FUN_14108b190(LoadSource* a_source);

class LoadedObject_141199470;

void FUN_1410c50e0(LoadedObject_141199470* a_object, LoadSource* a_source);

// Loads the first part through FUN_1410c50e0, then the object pointer at +0x8 from the source.
class LoadedObject_141199470
{
public:
	void FUN_141199470(LoadSource* a_source);

	void*                  unk00;     // 00
	NiPointer<NiRefObject> m_object;  // 08
};

void LoadedObject_141199470::FUN_141199470(LoadSource* a_source)
{
	FUN_1410c50e0(this, a_source);
	NiRefObject* object = FUN_14108b190(a_source);
	NiRefObject* old = m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace f4m_141199470

// @f4 0x141199d90
namespace f4m_141199d90 {
extern "C" void FUN_1411d9840(void* object);
extern "C" void FUN_14089ed60(void* object);

// The per-thread manager slot at .tls offset 0x8f0.
// src: reasoned name
extern "C" __declspec(thread) void* DAT_146a8c8f0;

// The manager's active node.
// src: reasoned name
struct ManagerNode {
    char pad0[0x68];
    void* value;  // +0x68
};

// The per-thread manager.
// src: reasoned name
struct Manager {
    char pad0[0x158];
    ManagerNode* node;  // +0x158
};

// Releases the slot's object and forwards the manager's value.
// src: reasoned name
void ReleaseAndForward(void** slot)
{
    if (*slot != NULL)
        FUN_1411d9840(*slot);
    Manager* manager = static_cast<Manager*>(DAT_146a8c8f0);
    FUN_14089ed60(manager->node->value);
}
}   // namespace f4m_141199d90

// @f4 0x141199de0
namespace f4m_141199de0 {
struct Object;

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	Member28_Object k28;
};

void FUN_14108bbf0(unsigned __int64, unsigned __int64);
void FUN_140e8f060(void*, unsigned __int64);

void FUN_141199de0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14108bbf0(auiArg1, apThis->u0);
	FUN_14108bbf0(auiArg1, apThis->u8);
	FUN_14108bbf0(auiArg1, apThis->u10);
	FUN_14108bbf0(auiArg1, apThis->u18);
	FUN_14108bbf0(auiArg1, apThis->u20);
	FUN_140e8f060(&apThis->k28, auiArg1);
}
}   // namespace f4m_141199de0

// @f4 0x141199e50
namespace f4m_141199e50 {
// src: PC_PDB_2019 0x141199e50 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_14108b190(uint8_t*);
void FUN_140e8f110(uint8_t*, uint8_t*);

void FUN_141199e50(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* r0;
    uint64_t t1;
    int32_t r2;
    uint8_t* r3;
    uint64_t t4;
    int32_t r5;
    uint8_t* r6;
    uint64_t t7;
    int32_t r8;
    uint8_t* r9;
    uint64_t t10;
    int32_t r11;
    uint8_t* r12;
    uint64_t t13;
    int32_t r14;
    r0 = FUN_14108b190(a1);
    t1 = *(uint64_t*)(self);
    if ((t1 != (uint64_t)r0)) {
        if (((uint64_t)r0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r0 + 0x8));
            v0 = r0;
        } else {
            v0 = 0;
        }
        *(uint64_t*)(self) = (uint64_t)v0;
        if ((t1 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
            }
        }
    }
    r3 = FUN_14108b190(a1);
    t4 = *(uint64_t*)(self + 0x8);
    if ((t4 != (uint64_t)r3)) {
        if (((uint64_t)r3 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r3 + 0x8));
            v1 = r3;
        } else {
            v1 = 0;
        }
        *(uint64_t*)(self + 0x8) = (uint64_t)v1;
        if ((t4 != (uint64_t)0)) {
            r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            if ((r5 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))();
            }
        }
    }
    r6 = FUN_14108b190(a1);
    t7 = *(uint64_t*)(self + 0x10);
    if ((t7 != (uint64_t)r6)) {
        if (((uint64_t)r6 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r6 + 0x8));
            v2 = r6;
        } else {
            v2 = 0;
        }
        *(uint64_t*)(self + 0x10) = (uint64_t)v2;
        if ((t7 != (uint64_t)0)) {
            r8 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t7 + 0x8));
            if ((r8 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t7) + 0x8))();
            }
        }
    }
    r9 = FUN_14108b190(a1);
    t10 = *(uint64_t*)(self + 0x18);
    if ((t10 != (uint64_t)r9)) {
        if (((uint64_t)r9 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r9 + 0x8));
            v3 = r9;
        } else {
            v3 = 0;
        }
        *(uint64_t*)(self + 0x18) = (uint64_t)v3;
        if ((t10 != (uint64_t)0)) {
            r11 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t10 + 0x8));
            if ((r11 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t10) + 0x8))();
            }
        }
    }
    r12 = FUN_14108b190(a1);
    t13 = *(uint64_t*)(self + 0x20);
    if ((t13 != (uint64_t)r12)) {
        if (((uint64_t)r12 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r12 + 0x8));
            v4 = r12;
        } else {
            v4 = 0;
        }
        *(uint64_t*)(self + 0x20) = (uint64_t)v4;
        if ((t13 != (uint64_t)0)) {
            r14 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t13 + 0x8));
            if ((r14 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t13) + 0x8))();
            }
        }
    }
    FUN_140e8f110((self + 0x28), a1);
}
}   // namespace f4m_141199e50

// @f4 0x141199f80
namespace f4m_141199f80 {
struct Node_141199f80
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_141199f80* a_node, Node_141199f80* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_141199f80
{
    Node_141199f80* node;
};

uint32_t FUN_141199f80(NodeRef_141199f80* a_this, Node_141199f80* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_141199f80

// @f4 0x141199ff0
namespace f4m_141199ff0 {
struct Node_141199ff0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_141199ff0* a_node, Node_141199ff0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_141199ff0
{
    Node_141199ff0* node;
};

uint32_t FUN_141199ff0(NodeRef_141199ff0* a_this, Node_141199ff0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_141199ff0
