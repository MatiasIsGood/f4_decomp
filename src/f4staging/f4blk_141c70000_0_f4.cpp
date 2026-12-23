// src/f4staging/f4blk_141c70000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c703c0
namespace f4m_141c703c0 {

struct Object {
    void* vtable;
};

extern __declspec(thread) int DAT_146a8c9c0;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142e29628;
void FUN_141b0f450(char* manager, int* state);
void* FUN_141b0efd0(char* manager, size_t size, unsigned int alignment, bool aligned);
void FUN_141c80240(Object* object);

// Sets the thread allocation tag for the scope and restores it on exit.
struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = tag; }
    ~AllocationTagScope() { DAT_146a8c9c0 = previous; }
};

// Allocates and constructs an object under a temporary allocation tag.
Object* FUN_141c703c0()
{
    AllocationTagScope scope(0x3e);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Object* object = static_cast<Object*>(FUN_141b0efd0(&DAT_1438cc980, 0x60, 0, false));    Object* result = 0;
    if (object) {
        FUN_141c80240(object);
        object->vtable = &DAT_142e29628;
        result = object;
    }
    return result;
}

}   // namespace f4m_141c703c0

// @f4 0x141c70770
namespace f4m_141c70770 {

struct Object {
    void* vtable;
};

extern __declspec(thread) int DAT_146a8c9c0;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142e29868;
void FUN_141b0f450(char* manager, int* state);
void* FUN_141b0efd0(char* manager, size_t size, unsigned int alignment, bool aligned);
void FUN_141c80240(Object* object);

// Sets the thread allocation tag for the scope and restores it on exit.
struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = tag; }
    ~AllocationTagScope() { DAT_146a8c9c0 = previous; }
};

// Allocates and constructs an object under a temporary allocation tag.
Object* FUN_141c70770()
{
    AllocationTagScope scope(0x3e);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Object* object = static_cast<Object*>(FUN_141b0efd0(&DAT_1438cc980, 0x60, 0, false));    Object* result = 0;
    if (object) {
        FUN_141c80240(object);
        object->vtable = &DAT_142e29868;
        result = object;
    }
    return result;
}

}   // namespace f4m_141c70770

// @f4 0x141c70b10
namespace f4m_141c70b10 {

struct Object {
    void* vtable;
};

extern __declspec(thread) int DAT_146a8c9c0;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142e29aa8;
void FUN_141b0f450(char* manager, int* state);
void* FUN_141b0efd0(char* manager, size_t size, unsigned int alignment, bool aligned);
void FUN_141c80240(Object* object);

// Sets the thread allocation tag for the scope and restores it on exit.
struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = tag; }
    ~AllocationTagScope() { DAT_146a8c9c0 = previous; }
};

// Allocates and constructs an object under a temporary allocation tag.
Object* FUN_141c70b10()
{
    AllocationTagScope scope(0x3e);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Object* object = static_cast<Object*>(FUN_141b0efd0(&DAT_1438cc980, 0x60, 0, false));    Object* result = 0;
    if (object) {
        FUN_141c80240(object);
        object->vtable = &DAT_142e29aa8;
        result = object;
    }
    return result;
}

}   // namespace f4m_141c70b10

// @f4 0x141c70ec0
namespace f4m_141c70ec0 {

struct Object {
    void* vtable;
};

extern __declspec(thread) int DAT_146a8c9c0;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142e29ce8;
void FUN_141b0f450(char* manager, int* state);
void* FUN_141b0efd0(char* manager, size_t size, unsigned int alignment, bool aligned);
void FUN_141c80240(Object* object);

// Sets the thread allocation tag for the scope and restores it on exit.
struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = tag; }
    ~AllocationTagScope() { DAT_146a8c9c0 = previous; }
};

// Allocates and constructs an object under a temporary allocation tag.
Object* FUN_141c70ec0()
{
    AllocationTagScope scope(0x3e);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Object* object = static_cast<Object*>(FUN_141b0efd0(&DAT_1438cc980, 0x60, 0, false));    Object* result = 0;
    if (object) {
        FUN_141c80240(object);
        object->vtable = &DAT_142e29ce8;
        result = object;
    }
    return result;
}

}   // namespace f4m_141c70ec0
