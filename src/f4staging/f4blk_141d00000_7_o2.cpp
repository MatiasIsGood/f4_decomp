// src/f4staging/f4blk_141d00000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141d07bc0
namespace f4m_141d07bc0 {
bool FUN_141b10f40(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t, uint32_t);

template<class T>
struct ScratchArray {
    BSScrapArrayAllocator storage;
    BSTArrayBase base;

    void Reserve(uint32_t capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&storage);
        FUN_141b10f40(&base, &allocator, storage.capacity, capacity, sizeof(T));
    }

    void Append(const T& value) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&storage);
        uint32_t index = base.AddUninitialized(allocator, storage.capacity, sizeof(T));
        new (static_cast<T*>(storage.data) + index) T(value);
    }
};

struct Vertex {
    float x, y, z;
    Vertex(const Vertex& other) : x(other.x), y(other.y), z(other.z) {}
    Vertex(float xPosition, float yPosition, float zPosition)
        : x(xPosition), y(yPosition), z(zPosition) {}
};

struct Arrow {
    void* vtable;
    float height;
    float width;
    float shoulderFraction;
};

bool FUN_141d07bc0(Arrow* arrow, ScratchArray<Vertex>* vertices, void*, ScratchArray<uint16_t>* indices) {
    vertices->Reserve(7);
    indices->Reserve(15);
    vertices->Append(Vertex(arrow->width * 0.5f, 0, 0));
    vertices->Append(Vertex(arrow->width * 0.5f, arrow->height * arrow->shoulderFraction, 0));
    vertices->Append(Vertex(arrow->width * 0.75f, arrow->height * arrow->shoulderFraction, 0));
    vertices->Append(Vertex(0, arrow->height, 0));
    vertices->Append(Vertex(arrow->width * -0.75f, arrow->height * arrow->shoulderFraction, 0));
    vertices->Append(Vertex(arrow->width * -0.5f, arrow->height * arrow->shoulderFraction, 0));
    vertices->Append(Vertex(arrow->width * -0.5f, 0, 0));

    indices->Append(1);
    indices->Append(0);
    indices->Append(6);
    indices->Append(1);
    indices->Append(6);
    indices->Append(5);
    indices->Append(1);
    indices->Append(3);
    indices->Append(2);
    indices->Append(1);
    indices->Append(5);
    indices->Append(3);
    indices->Append(5);
    indices->Append(4);
    indices->Append(3);
    return true;
}
}   // namespace f4m_141d07bc0
