// src/f4staging/f4blk_141620000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141628000
namespace f4m_141628000 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern __declspec(thread) char DAT_146a8d539;       // thread already holds the world lock

void FUN_141d6d890(void* target) throw();   // lock for read
void FUN_141d6d8b0(void* target) throw();   // unlock read
void FUN_141d6d8f0(void* target) throw();   // unlock write

struct ScopedMemoryContext_141628000
{
    explicit ScopedMemoryContext_141628000(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141628000() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct World_141628000
{
    char pad00[0x18];
    void* lock;                 // 0x18
};

struct Cell_141628000
{
    char pad00[0x18];
    World_141628000* world;     // 0x18
};

// Holds the world lock for reading unless this thread already holds it.
struct WorldLock_141628000
{
    void* target;
    int mode;

    explicit WorldLock_141628000(Cell_141628000* cell) throw()
    {
        target = 0;
        mode = 2;
        if (cell)
        {
            World_141628000* world = cell->world;
            if (world)
            {
                void* lock = world->lock;
                if (!DAT_146a8d539 && lock)
                {
                    FUN_141d6d890(lock);
                    target = lock;
                    mode = 1;
                }
            }
        }
    }

    ~WorldLock_141628000() throw()
    {
        if (target)
        {
            if (mode == 0)
                FUN_141d6d8f0(target);
            else
                FUN_141d6d8b0(target);
        }
    }
};

Cell_141628000* FUN_141734f80(void* object) throw();

struct Owner_141628000
{
    char pad00[0x48];
    void* object;               // 0x48

    void FUN_14187efe0(void* arg) throw();
    void FUN_141628000(void* arg);
};

void Owner_141628000::FUN_141628000(void* arg)
{
    Cell_141628000* cell = FUN_141734f80(object);
    WorldLock_141628000 lock(cell);
    ScopedMemoryContext_141628000 context(0x73);
    FUN_14187efe0(arg);
}
}   // namespace f4m_141628000

// @f4 0x1416280e0
namespace f4m_1416280e0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 16-byte value block
struct Block_1416280e0 {
    char data[16];
};

class Object_1416280e0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void* Slot04(const Block_1416280e0* block);
};

// src: CRT import (memcpy_s); copies the value into a local block and hands it to vtable slot 4. Name unknown.
void* FUN_1416280e0(Object_1416280e0* object, const void* value)
{
    Block_1416280e0 block;
    memcpy_s(&block, 16, value, 16);
    return object->Slot04(&block);
}
}   // namespace f4m_1416280e0

// @f4 0x141628120
namespace f4m_141628120 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 16-byte value block
struct Block_141628120 {
    char data[16];
};

class Object_141628120 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05(Block_141628120* block);
};

// src: CRT import (memcpy_s); reads the value through vtable slot 5 into a local block and copies it out. Name unknown.
int FUN_141628120(Object_141628120* object, void* result)
{
    Block_141628120 block;
    object->Slot05(&block);
    return memcpy_s(result, 16, &block, 16);
}
}   // namespace f4m_141628120

// @f4 0x141628160
namespace f4m_141628160 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 16-byte value block
struct Block_141628160 {
    char data[16];
};

class Object_141628160 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* Slot03(const Block_141628160* block);
};

// src: CRT import (memcpy_s); copies the value into a local block and hands it to vtable slot 3. Name unknown.
void* FUN_141628160(Object_141628160* object, const void* value)
{
    Block_141628160 block;
    memcpy_s(&block, 16, value, 16);
    return object->Slot03(&block);
}
}   // namespace f4m_141628160

// @f4 0x1416281a0
namespace f4m_1416281a0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 16-byte value block
struct Block_1416281a0 {
    char data[16];
};

class Object_1416281a0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04(Block_1416281a0* block);
};

// src: CRT import (memcpy_s); reads the value through vtable slot 4 into a local block and copies it out. Name unknown.
int FUN_1416281a0(Object_1416281a0* object, void* result)
{
    Block_1416281a0 block;
    object->Slot04(&block);
    return memcpy_s(result, 16, &block, 16);
}
}   // namespace f4m_1416281a0

// @f4 0x1416281e0
namespace f4m_1416281e0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 48-byte value block
struct Block_1416281e0 {
    char data[48];
};

class Object_1416281e0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void* Slot02(const Block_1416281e0* block);
};

// src: CRT import (memcpy_s); copies the value into a local block and hands it to vtable slot 2. Name unknown.
void* FUN_1416281e0(Object_1416281e0* object, const void* value)
{
    Block_1416281e0 block;
    memcpy_s(&block, 48, value, 48);
    return object->Slot02(&block);
}
}   // namespace f4m_1416281e0

// @f4 0x141628220
namespace f4m_141628220 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 48-byte value block
struct Block_141628220 {
    char data[48];
};

class Object_141628220 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03(Block_141628220* block);
};

// src: CRT import (memcpy_s); reads the value through vtable slot 3 into a local block and copies it out. Name unknown.
int FUN_141628220(Object_141628220* object, void* result)
{
    Block_141628220 block;
    object->Slot03(&block);
    return memcpy_s(result, 48, &block, 48);
}
}   // namespace f4m_141628220

// @f4 0x141628260
namespace f4m_141628260 {
struct hkVector4
{
    float x;
    float y;
    float z;
    float w;
};

typedef hkVector4 hkQuaternion;

struct hkMatrix3
{
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
};

struct SavedLookAtModifierBoneData
{
    hkVector4 translation;       // 0x00
    hkQuaternion rotation;       // 0x10
    float f20;                   // 0x20
    float f24;                   // 0x24
    float f28;                   // 0x28
    hkMatrix3 matrix0;           // 0x2c
    hkMatrix3 matrix1;           // 0x5c
    float f8c;                   // 0x8c
    float f90;                   // 0x90
    hkMatrix3 matrix2;           // 0x94
    hkMatrix3 matrix3;           // 0xc4
    float fF4;                   // 0xf4
    float fF8;                   // 0xf8
};

struct IAnimationStreamWrite
{
    virtual void WriteBool(bool value) = 0;                                // 0x00
    virtual void WriteInt32(int32_t value) = 0;                            // 0x08
    virtual void WriteMatrix3(const hkMatrix3& value) = 0;                 // 0x10
    virtual void WriteQuaternion(const hkQuaternion& value) = 0;           // 0x18
    virtual void WriteVector4(const hkVector4& value) = 0;                 // 0x20
    virtual void WriteUnknown(const void* value) = 0;                      // 0x28
    virtual void WriteFloat(const float& value) = 0;                       // 0x30
};

// src: PC_PDB_2019 0x141628260
void WriteSavedLookAtModifierBoneData(IAnimationStreamWrite& arWriteTo, const SavedLookAtModifierBoneData& arBoneDataC)
{
    {
        hkVector4 vec;
        hkMatrix3 mat;

        memcpy_s(&vec, sizeof(vec), &arBoneDataC.translation, sizeof(vec));
        arWriteTo.WriteVector4(vec);

        memcpy_s(&vec, sizeof(vec), &arBoneDataC.rotation, sizeof(vec));
        arWriteTo.WriteQuaternion(vec);

        arWriteTo.WriteFloat(arBoneDataC.f20);
        arWriteTo.WriteFloat(arBoneDataC.f24);
        arWriteTo.WriteFloat(arBoneDataC.f28);

        memcpy_s(&mat, sizeof(mat), &arBoneDataC.matrix0, sizeof(mat));
        arWriteTo.WriteMatrix3(mat);

        memcpy_s(&mat, sizeof(mat), &arBoneDataC.matrix1, sizeof(mat));
        arWriteTo.WriteMatrix3(mat);

        arWriteTo.WriteFloat(arBoneDataC.f8c);
        arWriteTo.WriteFloat(arBoneDataC.f90);

        memcpy_s(&mat, sizeof(mat), &arBoneDataC.matrix2, sizeof(mat));
        arWriteTo.WriteMatrix3(mat);

        memcpy_s(&mat, sizeof(mat), &arBoneDataC.matrix3, sizeof(mat));
        arWriteTo.WriteMatrix3(mat);
    }

    arWriteTo.WriteFloat(arBoneDataC.fF4);
    arWriteTo.WriteFloat(arBoneDataC.fF8);
}
}   // namespace f4m_141628260

// @f4 0x1416283d0
namespace f4m_1416283d0 {
class Stream_FUN_1416283d0
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void ReadMatrix(void *out);
    virtual void ReadVector4(void *out);
    virtual void ReadQuaternion(void *out);
    virtual void Unk_06();
    virtual void ReadFloat(void *out);
};

struct Quad_FUN_1416283d0 { uint8_t bytes[16]; };
struct Mat_FUN_1416283d0 { uint8_t bytes[48]; };

inline void ReadQuat(Stream_FUN_1416283d0 *s, uint8_t *dst)
{
    Quad_FUN_1416283d0 tmp;
    s->ReadQuaternion(&tmp);
    memcpy_s(dst, sizeof(tmp), &tmp, sizeof(tmp));
}

inline void ReadVec(Stream_FUN_1416283d0 *s, uint8_t *dst)
{
    Quad_FUN_1416283d0 tmp;
    s->ReadVector4(&tmp);
    memcpy_s(dst, sizeof(tmp), &tmp, sizeof(tmp));
}

inline void ReadMat(Stream_FUN_1416283d0 *s, uint8_t *dst)
{
    Mat_FUN_1416283d0 tmp;
    s->ReadMatrix(&tmp);
    memcpy_s(dst, sizeof(tmp), &tmp, sizeof(tmp));
}

void FUN_1416283d0(Stream_FUN_1416283d0 *a1, uint8_t *a2)
{
    ReadQuat(a1, a2);
    ReadVec(a1, a2 + 0x10);
    a1->ReadFloat(a2 + 0x20);
    a1->ReadFloat(a2 + 0x24);
    a1->ReadFloat(a2 + 0x28);
    ReadMat(a1, a2 + 0x2c);
    ReadMat(a1, a2 + 0x5c);
    a1->ReadFloat(a2 + 0x8c);
    a1->ReadFloat(a2 + 0x90);
    ReadMat(a1, a2 + 0x94);
    ReadMat(a1, a2 + 0xc4);
    a1->ReadFloat(a2 + 0xf4);
    a1->ReadFloat(a2 + 0xf8);
}
}   // namespace f4m_1416283d0

// @f4 0x141628540
namespace f4m_141628540 {
// The owner.  src: reasoned name
struct Self
{
    char* m_p0;  // 0x00
};

// Fills the indexed 32-bit run with the value's bits.
// src: reasoned name
void FUN_141628540(Self* self, float value, int count)
{
    char* base = self->m_p0;
    long long row = *(short*)(base + 0x32);
    long long col = *(short*)(base + 0x34);
    int* p = (int*)(base + row * 0x30 + col);

    for (int i = 0; i < count; ++i)
        p[i] = *(int*)&value;
}
}   // namespace f4m_141628540
