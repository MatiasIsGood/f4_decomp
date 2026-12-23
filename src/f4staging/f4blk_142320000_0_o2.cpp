// src/f4staging/f4blk_142320000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142320120
namespace f4m_142320120 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
};



unsigned __int64 FUN_142320120(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->V7();
	return auiArg1;
}
}   // namespace f4m_142320120

// @f4 0x142320140
namespace f4m_142320140 {
// Owner of an 8-byte pointer at 0x28; the class is not identified yet.
class Unknown142320140 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;

    void* FUN_142320140();
};

// Returns the pointer stored at 0x28.
void* Unknown142320140::FUN_142320140()
{
    return unk28;
}
}   // namespace f4m_142320140

// @f4 0x142320150
namespace f4m_142320150 {
// Always false (a trivial override).
bool FUN_142320150()
{
    return false;
}
}   // namespace f4m_142320150

// @f4 0x142320160
namespace f4m_142320160 {
struct FUN_142320160_Part
{
    uint8_t unk00[0x18];
    uint8_t flags; // 0x18
};

// Reasoned: whether either part (0x28, 0x30) has flag 4.
struct FUN_142320160_Object
{
    bool FUN_142320160() const;

    uint8_t              unk00[0x28];
    FUN_142320160_Part* first;  // 0x28
    FUN_142320160_Part* second; // 0x30
};

bool FUN_142320160_Object::FUN_142320160() const
{
    if ((first->flags & 4) || (second->flags & 4))
        return true;
    return false;
}
}   // namespace f4m_142320160

// @f4 0x142320180
namespace f4m_142320180 {
extern "C" void FUN_142321ed0(void* self, void* a, uint64_t count);
extern "C" void FUN_14210ebf0(void* ptr);

struct Cls_142320180 {
    void* data;
    uint64_t size;
};

struct Elem_142320180 {
    uint32_t unk00;
    uint32_t pad04;
    void* ptr08;
};

extern "C" void FUN_142320180(Cls_142320180* self, Elem_142320180* item)
{
    uint64_t count = self->size + 1;
    FUN_142321ed0(self, self, count);
    uint64_t n = self->size;
    uint8_t* base = static_cast<uint8_t*>(self->data) - 0x10;
    Elem_142320180* slot = reinterpret_cast<Elem_142320180*>(base + (n << 4));
    if (slot != nullptr) {
        slot->unk00 = item->unk00;
        void* p = item->ptr08;
        if (p != nullptr) {
            FUN_14210ebf0(p);
        }
        slot->ptr08 = item->ptr08;
    }
}
}   // namespace f4m_142320180

// @f4 0x1423201e0
namespace f4m_1423201e0 {
// A counted object.
struct Counted {
    void FUN_14210ebf0() throw();
};

// A counted pointer.
struct CountedPointer {
    CountedPointer(const CountedPointer& other) throw()
    {
        if (other.object) {
            other.object->FUN_14210ebf0();
        }
        object = other.object;
    }

    Counted* object;
};

// A number together with a counted object.
struct NumberedObject {
    NumberedObject(const NumberedObject& other) throw() : number(other.number), object(other.object) {}

    uint32_t number;
    CountedPointer object;
};

// The storage of a growing array of the pairs.
struct NumberedObjectArray {
    void FUN_142321ed0(const void* heapAddress, size_t newSize);
    void FUN_1423201e0(const NumberedObject& value);

    NumberedObject* data;
    size_t size;
};

// Appends a copy of the value.
void NumberedObjectArray::FUN_1423201e0(const NumberedObject& value)
{
    FUN_142321ed0(this, size + 1);
    new (&data[size - 1]) NumberedObject(value);
}
}   // namespace f4m_1423201e0
