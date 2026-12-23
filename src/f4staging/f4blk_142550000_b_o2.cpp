// src/f4staging/f4blk_142550000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14255b010
namespace f4m_14255b010 {
struct Stream_14255b010 {
    virtual void Unused0();
    virtual void Transfer(void* value);
};

// Hands each of the record's three 32-bit values to the stream's second virtual function in turn.
void FUN_14255b010(uint32_t* values, Stream_14255b010* stream)
{
    stream->Transfer(values);
    stream->Transfer(values + 1);
    stream->Transfer(values + 2);
}
}   // namespace f4m_14255b010

// @f4 0x14255b060
namespace f4m_14255b060 {
struct Stream_14255b060 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Write(uint32_t value);
};

void FUN_14250ff60(void* member, Stream_14255b060* stream);

// Writes the object's first 32-bit value to the stream (its fifth virtual function), then the member at +0x4 with
// FUN_14250ff60.
void FUN_14255b060(uint32_t* object, Stream_14255b060* stream)
{
    stream->Write(object[0]);
    FUN_14250ff60(object + 1, stream);
}
}   // namespace f4m_14255b060

// @f4 0x14255b0a0
namespace f4m_14255b0a0 {
struct Stream_14255b0a0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Read(uint32_t* value);
};

void FUN_14250ffb0(void* member, Stream_14255b0a0* stream);

// Reads the object's first 32-bit value from the stream (its fifth virtual function), then the member at +0x4
// (FUN_14250ffb0).
void FUN_14255b0a0(uint32_t* object, Stream_14255b0a0* stream)
{
    uint32_t value;
    stream->Read(&value);
    object[0] = value;
    FUN_14250ffb0(object + 1, stream);
}
}   // namespace f4m_14255b0a0

// @f4 0x14255b0f0
namespace f4m_14255b0f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
};

void FUN_142510020(void*);

void FUN_14255b0f0(Object* apArg1)
{
    FUN_142510020(&apArg1->m4);
}
}   // namespace f4m_14255b0f0

// @f4 0x14255b100
namespace f4m_14255b100 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Cuts the shapes of obstacles out of a navmesh.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSNavmeshObstacleCutter {
public:
    BSNavmeshObstacleCutter();

    void* navmesh;
    uint64_t unknown08;
    BSTArray obstacles;
};

// src: modding community (Buffout 4 PDB)
BSNavmeshObstacleCutter::BSNavmeshObstacleCutter() : navmesh(0)
{
}
}   // namespace f4m_14255b100

// @f4 0x14255b140
namespace f4m_14255b140 {
// A reference-counted object; the count sits after the vtable pointer.  src: reasoned name
class RefObject {
public:
    virtual void Destroy();     // vtable +0
    virtual void Release();     // vtable +8
    volatile long refCount;     // +0x08
};

// Empty allocator and array-base destructors, out of line in the game.  src: reasoned name
extern "C" void FUN_141b10fc0(void* object);
extern "C" void FUN_141b11250(void* object);

// The array embedded in the holder.  src: reasoned name
struct HeapArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// The object being torn down.  src: reasoned name
struct ArrayHolder {
    RefObject* ref;        // +0x00
    char pad08[0x08];      // +0x08
    HeapArray array;       // +0x10
};

// Releases the holder's array storage, its members, and its reference.
void FUN_14255b140(ArrayHolder* self)
{
    HeapArray* array = &self->array;
    RefObject** ref = &self->ref;

    if (array->allocator.data != NULL) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);

    RefObject* object = *ref;
    if (object != NULL) {
        long count = _InterlockedDecrement(&object->refCount);
        if (count == 0)
            object->Release();
    }
}
}   // namespace f4m_14255b140
