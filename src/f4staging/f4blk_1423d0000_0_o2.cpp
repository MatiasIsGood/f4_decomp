// src/f4staging/f4blk_1423d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423d0080
namespace f4m_1423d0080 {
// An engine object with a plain reference count.  src: reasoned name
struct RefObject {
    char pad00[0x18];
    int32_t refCount;  // +0x18
};

// The 16-byte lookup entry the helper fills in: a request id and the object it
// resolved to.  src: reasoned name
struct LookupEntry {
    uint32_t id;         // +0x00
    uint32_t pad04;      // +0x04
    RefObject* object;   // +0x08
};

// The record lookup source, reached from the host object.  src: reasoned name
struct LookupTable {
    char pad00[0x80];
    void* owner;  // +0x80
};

// The object this function is a member of.  src: reasoned name
struct LookupHost {
    char pad00[0x28];
    LookupTable* table;  // +0x28
};

extern "C" LookupEntry* FUN_14205fb80(LookupEntry* entry, uint32_t id, void* owner);
extern "C" void FUN_1420d83f0(void* owner, LookupEntry* entry);
extern "C" void FUN_1421aca00(RefObject* object);

// Resolves the table's entry 1001, stores it and releases the temporary
// reference.  src: reasoned name
void FUN_1423d0080(LookupHost* self)
{
    void* owner = self->table->owner;
    LookupEntry entry;
    LookupEntry* resolved = FUN_14205fb80(&entry, 0x3e9, owner);
    FUN_1420d83f0(owner, resolved);

    RefObject* object = entry.object;
    if (--object->refCount == 0)
        FUN_1421aca00(object);
}
}   // namespace f4m_1423d0080

// @f4 0x1423d01b0
namespace f4m_1423d01b0 {
struct Movie;
struct ValueStorage
{
    void* dispatch;
    void* context;
    void* value;
    uint32_t references;
};
struct MovieValue
{
    uintptr_t value;
    ValueStorage* storage;
};
struct MenuState
{
    uint8_t stateFields[0x80];
    Movie* movie;
};
struct MenuAction
{
    uint8_t actionFields[0x28];
    MenuState* state;
};

MovieValue* FUN_14205fb80(MovieValue*, uint32_t, Movie*);
void FUN_1420d83f0(Movie*, MovieValue*);
void FUN_1421aca00(ValueStorage*);

void FUN_1423d01b0(MenuAction* action)
{
    Movie* movie = action->state->movie;
    MovieValue value;
    FUN_1420d83f0(movie, FUN_14205fb80(&value, 1001, movie));
    ValueStorage* storage = value.storage;
    if (!--storage->references)
        FUN_1421aca00(storage);
}
}   // namespace f4m_1423d01b0

// @f4 0x1423d06f0
namespace f4m_1423d06f0 {
// 2x4 affine matrix of doubles (rows: x, y; columns: x, y, z, translation).
struct Matrix2x4d
{
    double M[2][4];

    Matrix2x4d(double v0, double v1, double v2, double v3, double v4, double v5)
    {
        M[0][0] = v0;
        M[0][1] = v1;
        M[0][2] = 0;
        M[0][3] = v2;
        M[1][0] = v3;
        M[1][1] = v4;
        M[1][2] = 0;
        M[1][3] = v5;
    }

    Matrix2x4d& FUN_1423cbd90(const Matrix2x4d& m);
};

// AS3 flash.geom.Matrix instance: a, b, c, d, tx, ty.
struct GeomMatrix
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    double a;
    double b;
    double c;
    double d;
    double tx;
    double ty;

    Matrix2x4d GetMatrix() const { return Matrix2x4d(a, c, tx, b, d, ty); }
    void SetMatrix(const Matrix2x4d& m)
    {
        a = m.M[0][0];
        b = m.M[1][0];
        c = m.M[0][1];
        d = m.M[1][1];
        tx = m.M[0][3];
        ty = m.M[1][3];
    }

    void FUN_1423d06f0();
};

// Replaces the matrix with its inverse.
void GeomMatrix::FUN_1423d06f0()
{
    Matrix2x4d m(GetMatrix());
    m.FUN_1423cbd90(GetMatrix());
    SetMatrix(m);
}
}   // namespace f4m_1423d06f0

// @f4 0x1423d07e0
namespace f4m_1423d07e0 {
struct Bounds_1423d07e0 { unsigned char unknown[0x40]; double width, height; };

void FUN_1423d07e0(const Bounds_1423d07e0* self, bool* result)
{
    *result = self->height <= 0.0 || self->width <= 0.0;
}
}   // namespace f4m_1423d07e0

// @f4 0x1423d0800
namespace f4m_1423d0800 {
struct Record_1423d0800
{
    unsigned char unknown[0x50];
    unsigned __int64 value;
};

void FUN_1423d0800(const Record_1423d0800* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423d0800

// @f4 0x1423d0810
namespace f4m_1423d0810 {
struct Bounds_1423d0810 { unsigned char unknown[0x48]; double extent; double position; };

void FUN_1423d0810(Bounds_1423d0810* self, void*, double position)
{
    double old = self->position;
    self->position = position;
    self->extent += old - position;
}
}   // namespace f4m_1423d0810

// @f4 0x1423d0830
namespace f4m_1423d0830 {
// The square root.  src: reasoned name
extern "C" double sqrt(double aValue);

// The measured object.  src: reasoned name
struct Self
{
    char pad000[0x40];
    double m_d40;  // 0x40
    double m_d48;  // 0x48
};

// Reports the length of the two components.
// src: reasoned name
void FUN_1423d0830(Self* self, double* out)
{
    *out = sqrt(self->m_d40 * self->m_d40 + self->m_d48 * self->m_d48);
}
}   // namespace f4m_1423d0830

// @f4 0x1423d0860
namespace f4m_1423d0860 {
extern "C" double FUN_142937ac8(double value);

struct FUN_1423d0860_Struct {
    uint64_t unk00[8];
    double x;
    double y;
    double z;
};

extern "C" void FUN_1423d0860(FUN_1423d0860_Struct* self, double* out)
{
    double y = self->y;
    double x = self->x;
    double z = self->z;
    *out = FUN_142937ac8(x * x + y * y + z * z);
}
}   // namespace f4m_1423d0860

// @f4 0x1423d08a0
namespace f4m_1423d08a0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1423d08a0;
struct Object2_1423d08a0;

struct Object_1423d08a0
{
    uint8_t pad0[0x40];
    double m40; // +0x40
    double m48; // +0x48
    double m50; // +0x50
};

struct Object2_1423d08a0
{
    double m0; // +0x0
};


double FUN_1423d08a0(Object_1423d08a0* apArg1, Object2_1423d08a0* apArg2)
{
    double value = apArg1->m48 * apArg1->m48;
    apArg2->m0 = ((apArg1->m40 * apArg1->m40) + (apArg1->m48 * apArg1->m48)) + (apArg1->m50 * apArg1->m50);
    return value;
}
}   // namespace f4m_1423d08a0

// @f4 0x1423d08d0
namespace f4m_1423d08d0 {
struct Self;
struct Result;
void FUN_1423d08f0(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_1423d08d0(Self* self, Result** out)
{
    *out = 0;
    FUN_1423d08f0(self, out);
    return out;
}
}   // namespace f4m_1423d08d0

// @f4 0x1423d0ea0
namespace f4m_1423d0ea0 {
struct Self;
struct Result;
void FUN_1423d0ec0(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_1423d0ea0(Self* self, Result** out)
{
    *out = 0;
    FUN_1423d0ec0(self, out);
    return out;
}
}   // namespace f4m_1423d0ea0
