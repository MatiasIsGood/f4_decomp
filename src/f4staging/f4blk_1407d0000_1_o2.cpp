// src/f4staging/f4blk_1407d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1407d1010
namespace f4m_1407d1010 {
// Returns the null value.
int32_t FUN_1407d1010()
{
    return 0;
}
}   // namespace f4m_1407d1010

// @f4 0x1407d1020
namespace f4m_1407d1020 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1407d1020(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1407d1020

// @f4 0x1407d1040
namespace f4m_1407d1040 {
extern char DAT_141b45660;
typedef char* BoolType;

struct Handle_FUN_1407d1040
{
    void* ptr;
    operator BoolType() const { return ptr == 0 ? 0 : &DAT_141b45660; }
};

struct Finder_FUN_1407d1040
{
    Handle_FUN_1407d1040* target;
    Handle_FUN_1407d1040** found;
};

bool FUN_1407d1040(Finder_FUN_1407d1040* f, Handle_FUN_1407d1040* h)
{
    if ((BoolType)*h == (BoolType)*f->target)
        *f->found = h;
    return *f->found == 0;
}
}   // namespace f4m_1407d1040

// @f4 0x1407d1250
namespace f4m_1407d1250 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x17];
    Object2* m20; // +0x20
    Object3* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern void* DAT_1458d0ab8;
void FUN_1407d2360(void*);

void FUN_1407d1250(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        apArg1->m20 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m28 != 0)
    {
        Object3* value2 = apArg1->m28;
        apArg1->m28 = 0;
        if (_InterlockedDecrement((long*)&value2->m8) == 0)
        {
            value2->vf1();
        }
    }
    if (apArg1->m28 != 0)
    {
        Object3* value3 = apArg1->m28;
        if (_InterlockedDecrement((long*)&apArg1->m28->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (apArg1->m20 != 0)
    {
        Object2* value4 = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m8) == 0)
        {
            value4->vf1();
        }
    }
    FUN_1407d2360(&apArg1->m8);
    DAT_1458d0ab8 = 0;
}
}   // namespace f4m_1407d1250

// @f4 0x1407d1400
namespace f4m_1407d1400 {
struct MeshPoint {
    float x, y, z;
    void set(float px, float py, float pz) {
        x = px;
        y = py;
        z = pz;
    }
};
struct MeshUV {
    float u, v;
    MeshUV() {}
    MeshUV(float u, float v) : u(u), v(v) {}
};
struct MeshColor {
    float r, g, b, a;
    MeshColor() : r(0), g(0), b(0), a(0) {}
    MeshColor(float r, float g, float b, float a) : r(r), g(g), b(b), a(a) {}
};
struct WaterMesh;
extern WaterMesh *FUN_141d26960(unsigned triangleCount, const unsigned short *indices, unsigned vertexCount,
                                const MeshPoint *positions, const MeshUV *uvs, const MeshUV *secondaryUVs,
                                const MeshPoint *normals, const MeshPoint *tangents,
                                const MeshPoint *bitangents, const MeshColor *colors, const void *weights,
                                const void *boneIndices, const void *extraData, const void *customData,
                                const void *skinData, bool dynamic);
extern MeshPoint DAT_145a579d0;
extern unsigned DAT_145a579dc;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MeshMemoryScope {
    unsigned previous;
    explicit MeshMemoryScope(unsigned mode) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = mode; }
    void restore() const { DAT_146a8c9c0 = previous; }
};
// src: reasoned from the water mesh fallback in the caller
WaterMesh *CreateWaterQuad(float width, float height, unsigned repeats, bool useNormals, bool useColors) {
    MeshMemoryScope scope(0x22);
    MeshPoint positions[4];
    positions[0].set(width * 0.5f, height * 0.5f, 0);
    positions[1].set(width * -0.5f, height * 0.5f, 0);
    positions[2].set(width * -0.5f, height * -0.5f, 0);
    positions[3].set(width * 0.5f, height * -0.5f, 0);
    unsigned short indices[6] = {0, 1, 2, 0, 2, 3};
    if (!(DAT_145a579dc & 1)) {
        DAT_145a579dc |= 1;
        DAT_145a579d0.set(0, 0, 1);
    }
    MeshPoint normals[4];
    if (useNormals) {
        for (unsigned i = 0; i < 4; ++i)
            normals[i] = DAT_145a579d0;
    }
    MeshColor colors[4];
    if (useColors) {
        for (unsigned i = 0; i < 4; ++i)
            colors[i] = MeshColor(1, 1, 1, 1);
    }
    float scale = static_cast<float>(repeats);
    MeshUV uvs[4];
    uvs[0] = MeshUV(scale, 0);
    uvs[1] = MeshUV(0, 0);
    uvs[2] = MeshUV(0, scale);
    uvs[3] = MeshUV(scale, scale);
    WaterMesh *mesh = FUN_141d26960(2, indices, 4, positions, uvs, 0, useNormals ? normals : 0, 0, 0,
                                    useColors ? colors : 0, 0, 0, 0, 0, 0, false);
    scope.restore();
    return mesh;
}
}   // namespace f4m_1407d1400

// @f4 0x1407d16f0
namespace f4m_1407d16f0 {
struct Part;
int FUN_141b94b00(Part* part);

// An object with an optional part at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x28];
    Part* part;

    int FUN_1407d16f0();
};

// Hands the part on when there is one.
int Owner::FUN_1407d16f0()
{
    if (part)
        return FUN_141b94b00(part);
    return 0;
}
}   // namespace f4m_1407d16f0

// @f4 0x1407d1de0
namespace f4m_1407d1de0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407d1de0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407d1de0

// @f4 0x1407d1e60
namespace f4m_1407d1e60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407d1e60(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407d1e60

// @f4 0x1407d1ef0
namespace f4m_1407d1ef0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407d1ef0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407d1ef0

// @f4 0x1407d1f40
namespace f4m_1407d1f40 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern char* DAT_1438ccfd0;
void FUN_1400041b0(void* owner, RefTarget* target);

bool FUN_1407d1f40(RefTarget** targetRef)
{
    char* owner = DAT_1438ccfd0;
    RefTarget* target = *targetRef;
    uint32_t kind = target->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(owner + 0x100, target);
        target->flags;
    }
    return true;
}
}   // namespace f4m_1407d1f40

// @f4 0x1407d1fc0
namespace f4m_1407d1fc0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407d1fc0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407d1fc0

// @f4 0x1407d1fe0
namespace f4m_1407d1fe0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407d1fe0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407d1fe0
