// src/f4staging/f4blk_1412f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1412f32d0
namespace f4m_1412f32d0 {
void FUN_1412f2e90(char*, void*);
extern char DAT_142d8ea68[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_1412f32d0(char* p0, char* p1, char* p2, void* p3)
{
    *reinterpret_cast<char**>((p0 + 0x8)) = p1;
    *reinterpret_cast<char**>((p0 + 0x10)) = p2;
    *reinterpret_cast<char**>(p0) = DAT_142d8ea68;
    FUN_1412f2e90((p0 + 0x18), p3);
    return p0;
}
}   // namespace f4m_1412f32d0

// @f4 0x1412f33e0
namespace f4m_1412f33e0 {
void FUN_1412f6800(char*, void*);
extern char DAT_142d8ea50[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_1412f33e0(char* p0, char* p1, char* p2, void* p3)
{
    *reinterpret_cast<char**>((p0 + 0x8)) = p1;
    *reinterpret_cast<char**>((p0 + 0x10)) = p2;
    *reinterpret_cast<char**>(p0) = DAT_142d8ea50;
    FUN_1412f6800((p0 + 0x18), p3);
    return p0;
}
}   // namespace f4m_1412f33e0

// @f4 0x1412f3470
namespace f4m_1412f3470 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_1412f3470(Arg* b, Arg* c, Arg* d);
};

void FUN_1412fd200(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_1412f3470(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_1412fd200(this, d, &scratch);
    return this;
}
}   // namespace f4m_1412f3470

// @f4 0x1412f3490
namespace f4m_1412f3490 {
void FUN_1412f2f50(char*, void*);
extern char DAT_142d8ea80[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_1412f3490(char* p0, char* p1, char* p2, void* p3)
{
    *reinterpret_cast<char**>((p0 + 0x8)) = p1;
    *reinterpret_cast<char**>((p0 + 0x10)) = p2;
    *reinterpret_cast<char**>(p0) = DAT_142d8ea80;
    FUN_1412f2f50((p0 + 0x18), p3);
    return p0;
}
}   // namespace f4m_1412f3490

// @f4 0x1412f3700
namespace f4m_1412f3700 {
void FUN_1412f6b60(void* apThis);

void* FUN_1412f3700(void* apThis)
{
	FUN_1412f6b60(apThis);
	return apThis;
}
}   // namespace f4m_1412f3700

// @f4 0x1412f3780
namespace f4m_1412f3780 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* FUN_1412f3780(Arg* b, Arg* c, Arg* d);
};

void FUN_1412fd430(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::FUN_1412f3780(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    FUN_1412fd430(this, d, &scratch);
    return this;
}
}   // namespace f4m_1412f3780
