#include <stddef.h>
#include <stdint.h>

// The block move from the C runtime; declared here so it binds to this image.
extern "C" void* memmove(void* dst, const void* src, size_t count);

// Placement new, without pulling in the CRT headers that declare the
// import-library memmove.  src: standard
inline void* operator new(size_t, void* apWhere) throw()
{
    return apWhere;
}

inline void operator delete(void*, void*) throw()
{
}

// A reference counted object whose count sits after its header.  src: reasoned name
struct RefCountedObject {
    unsigned char unknown00[8];
    long refCount;  // +0x08
};

// A pointer that adds a reference when copied.  src: reasoned name
struct RefPointer {
    RefCountedObject* object;  // +0x00

    RefPointer()
        : object(0)
    {
    }

    RefPointer(const RefPointer& aOther)
    {
        if (aOther.object)
            ++aOther.object->refCount;
        object = aOther.object;
    }
};

// One stored record.  src: reasoned name
struct Element {
    uint32_t id;        // +0x00
    RefPointer pointer;  // +0x08
};

// The dynamic array the records live in.  src: reasoned name
struct ElementArray {
    Element* items;   // +0x00
    size_t size;      // +0x08
    size_t capacity;  // +0x10
};

// Grows or shrinks the array block.  src: reasoned name
extern "C" void FUN_1420caf10(ElementArray* self, ElementArray* context, size_t newSize);

// Inserts a record before the given index, shifting the rest up by one.
// src: reasoned name
void ElementArray_Insert(ElementArray* self, size_t index, const Element* value)
{
    size_t oldSize = self->size;
    size_t newSize = oldSize + 1;
    FUN_1420caf10(self, self, newSize);
    if (newSize > oldSize)
    {
        Element* item = self->items + oldSize;
        size_t count = newSize - oldSize;
        while (count != 0)
        {
            new (item) Element;
            ++item;
            --count;
        }
    }
    if (index < self->size - 1)
        memmove(&self->items[index + 1], &self->items[index], (self->size - index - 1) * sizeof(Element));
    new (&self->items[index]) Element(*value);
}
