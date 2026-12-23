// src/f4staging/f4blk_142500000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142508040
namespace f4m_142508040 {
struct Object;
struct Type1_1b0;

struct Memberd0_Object
{
	char data[0x78];
};

struct Member148_Object
{
	char data[0x28];
};

struct Member170_Object
{
	char data[0x38];
};

struct Object
{
	char pad00[0xd0];
	Memberd0_Object kd0;
	Member148_Object k148;
	Member170_Object k170;
	unsigned int u1a8;
	char pad1ac[0x4];
	Type1_1b0* p1b0;
	char pad1b8[0x20];
	void* p1d8;
};

struct Type1_1b0
{
	char pad00[0x90];
	float f90;
};

unsigned __int64 FUN_142569060(void*, void*, float, void*);

void FUN_142508040(Object* apThis)
{
	Type1_1b0* v0 = apThis->p1b0;
	unsigned __int64 r0 = FUN_142569060(&apThis->kd0, &apThis->k170, apThis->p1b0->f90, &apThis->k148);
	unsigned __int64 v1 = r0;
	apThis->p1d8 = &apThis->kd0;
	apThis->u1a8 = 0xa;
}
}   // namespace f4m_142508040

// @f4 0x1425080a0
namespace f4m_1425080a0 {
struct Object;

struct Memberd0_Object
{
	char data[0x78];
};

struct Member148_Object
{
	char data[0x28];
};

struct Member170_Object
{
	char data[0x38];
};

struct Object
{
	char pad00[0xd0];
	Memberd0_Object kd0;
	Member148_Object k148;
	Member170_Object k170;
	unsigned int u1a8;
	char pad1ac[0x2c];
	void* p1d8;
};

unsigned __int64 FUN_142569060(void*, void*, float, void*);

void FUN_1425080a0(Object* apThis)
{
	unsigned __int64 r0 = FUN_142569060(&apThis->kd0, &apThis->k170, 0.0f, &apThis->k148);
	unsigned __int64 v0 = r0;
	apThis->p1d8 = &apThis->kd0;
	apThis->u1a8 = 8;
}
}   // namespace f4m_1425080a0

// @f4 0x1425080f0
namespace f4m_1425080f0 {
// Reference-counted interface: slot 2 adds a reference, slot 3 drops one and returns the count left.
struct RefCountedInterface
{
    virtual ~RefCountedInterface();
    virtual void Unk01();
    virtual void AddRef();
    virtual int Release();
};

// Holder for a counted reference, released by hand.
struct InterfacePtr
{
    RefCountedInterface* object;

    void Reset()
    {
        RefCountedInterface* current = object;
        if (current && current->Release() == 0)
            delete current;
    }
};

struct Track;
struct Range;
struct Source;

void FUN_142567bd0(Track* track, Source* source, Range* range, const InterfacePtr& owner);

struct Controller
{
    // The reference-counted interface lives at +0x38.
    RefCountedInterface* AsInterface()
    {
        uint8_t* base = reinterpret_cast<uint8_t*>(this);
        if (base)
            base += 0x38;
        return reinterpret_cast<RefCountedInterface*>(base);
    }
    Track* GetTrack() { return reinterpret_cast<Track*>(reinterpret_cast<uint8_t*>(this) + 0x50); }
    Range* GetRange() { return reinterpret_cast<Range*>(reinterpret_cast<uint8_t*>(this) + 0x1c0); }
    uint32_t& State() { return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x1a8); }
    Track*& ActiveTrack() { return *reinterpret_cast<Track**>(reinterpret_cast<uint8_t*>(this) + 0x1d8); }

    void FUN_1425080f0(Source* source);
};

// Passes the member at +0x50, the source and the range at +0x1c0 to FUN_142567bd0 while holding a
// reference to this object, then records that member as active and sets the state to 2.
void Controller::FUN_1425080f0(Source* source)
{
    InterfacePtr self;
    self.object = AsInterface();
    if (self.object)
        self.object->AddRef();
    Track* track = GetTrack();
    FUN_142567bd0(track, source, GetRange(), self);
    ActiveTrack() = track;
    State() = 2;
    self.Reset();
}
}   // namespace f4m_1425080f0

// @f4 0x142508a90
namespace f4m_142508a90 {
struct Component;
struct VectorParameters;
struct ComponentContext;

void FUN_142569060(Component* component, const VectorParameters* vector, float initialValue,
                   ComponentContext* context);

struct ComponentOwner
{
    void FUN_142508a90();

    template<class T>
    T& FieldAt(size_t offset)
    {
        return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset);
    }
};

void ComponentOwner::FUN_142508a90()
{
    const size_t componentOffset = 0xd0;
    const size_t contextOffset = 0x148;
    const size_t vectorOffset = 0x170;
    const size_t modeOffset = 0x1a8;
    const size_t activeComponentOffset = 0x1d8;

    Component& component = FieldAt<Component>(componentOffset);
    FUN_142569060(&component, &FieldAt<VectorParameters>(vectorOffset), 0.0f,
                  &FieldAt<ComponentContext>(contextOffset));
    FieldAt<Component*>(activeComponentOffset) = &component;
    FieldAt<uint32_t>(modeOffset) = 9;
}
}   // namespace f4m_142508a90

// @f4 0x142508ae0
namespace f4m_142508ae0 {
struct Object;

struct Memberd0_Object
{
	char data[0x78];
};

struct Member148_Object
{
	char data[0x28];
};

struct Member170_Object
{
	char data[0x38];
};

struct Object
{
	char pad00[0xd0];
	Memberd0_Object kd0;
	Member148_Object k148;
	Member170_Object k170;
	unsigned int u1a8;
	char pad1ac[0x2c];
	void* p1d8;
};

unsigned __int64 FUN_142569060(void*, void*, float, void*);

void FUN_142508ae0(Object* apThis)
{
	unsigned __int64 r0 = FUN_142569060(&apThis->kd0, &apThis->k170, 0.0f, &apThis->k148);
	unsigned __int64 v0 = r0;
	apThis->p1d8 = &apThis->kd0;
	apThis->u1a8 = 0xb;
}
}   // namespace f4m_142508ae0

// @f4 0x142508b70
namespace f4m_142508b70 {
extern "C" void FUN_1425682d0(void* self);

extern "C" void FUN_142508b70(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint32_t value = 0xD;
    if (*reinterpret_cast<uint32_t*>(p + 0x1A8) == 0x10) {
        value = 4;
    }
    void* ptr = p + 0x90;
    *reinterpret_cast<uint32_t*>(p + 0x1A8) = value;
    FUN_1425682d0(ptr);
    *reinterpret_cast<void**>(p + 0x1D8) = ptr;
}
}   // namespace f4m_142508b70
