// src/f4staging/f4blk_142800000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <d3d11.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142801030
namespace f4m_142801030 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_142801030(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142801030

// @f4 0x142801090
namespace f4m_142801090 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_142801090(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142801090

// @f4 0x1428010f0
namespace f4m_1428010f0 {
struct MemoryManager;
class BSImagespaceShaderTemporalAAPowerArmorPipboy;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* object, bool aligned);
void FUN_1428c8290(BSImagespaceShaderTemporalAAPowerArmorPipboy* shader);

BSImagespaceShaderTemporalAAPowerArmorPipboy* FUN_1428010f0(
    BSImagespaceShaderTemporalAAPowerArmorPipboy* shader, uint32_t deleteFlags)
{
    FUN_1428c8290(shader);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, shader, false);
    }
    return shader;
}
}   // namespace f4m_1428010f0

// @f4 0x142801150
namespace f4m_142801150 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_142801150(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142801150

// @f4 0x1428011b0
namespace f4m_1428011b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_1428011b0(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428011b0

// @f4 0x142801210
namespace f4m_142801210 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, int32_t alignment);

struct BSImagespaceShaderVLSApplication;
void FUN_1428c8290(BSImagespaceShaderVLSApplication* application);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Scalar deleting destructor: destroys the application and frees it when bit 0 of the flags is set.
BSImagespaceShaderVLSApplication* FUN_142801210(BSImagespaceShaderVLSApplication* application, uint32_t flags)
{
    FUN_1428c8290(application);
    if (flags & 1)
    {
        FreeMemory(application);
    }
    return application;
}
}   // namespace f4m_142801210

// @f4 0x142801270
namespace f4m_142801270 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_142801270(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142801270

// @f4 0x1428012d0
namespace f4m_1428012d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_1428012d0(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428012d0

// @f4 0x142801330
namespace f4m_142801330 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_142801330(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142801330

// @f4 0x142801390
namespace f4m_142801390 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_142801390(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142801390

// @f4 0x1428013f0
namespace f4m_1428013f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_1428013f0(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428013f0

// @f4 0x142801450
namespace f4m_142801450 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_142801450(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142801450

// @f4 0x1428014b0
namespace f4m_1428014b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_1428014b0(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428014b0

// @f4 0x142801510
namespace f4m_142801510 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_142801510(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142801510

// @f4 0x142801570
namespace f4m_142801570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_142801570(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142801570

// @f4 0x1428015d0
namespace f4m_1428015d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_1428015d0(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428015d0

// @f4 0x142801630
namespace f4m_142801630 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_142801630(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142801630

// @f4 0x142801690
namespace f4m_142801690 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_142801690(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142801690

// @f4 0x1428016f0
namespace f4m_1428016f0 {
struct ImagespaceShader;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1428c8290(ImagespaceShader* object);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, uint32_t options);

ImagespaceShader* FUN_1428016f0(ImagespaceShader* object, uint32_t deleteFlags)
{
    FUN_1428c8290(object);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1428016f0

// @f4 0x142801750
namespace f4m_142801750 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_142801750(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142801750

// @f4 0x1428017b0
namespace f4m_1428017b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_1428017b0(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428017b0

// @f4 0x142801810
namespace f4m_142801810 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_142801810(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142801810

// @f4 0x142801870
namespace f4m_142801870 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_142801870(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142801870

// @f4 0x1428018d0
namespace f4m_1428018d0 {
struct MemoryManager;
struct ImagespaceShader;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1428c8290(ImagespaceShader* shader);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

ImagespaceShader* FUN_1428018d0(ImagespaceShader* shader, uint32_t destructionFlags)
{
    FUN_1428c8290(shader);
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, shader, false);
    }
    return shader;
}
}   // namespace f4m_1428018d0

// @f4 0x142801930
namespace f4m_142801930 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_142801930(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142801930

// @f4 0x142801990
namespace f4m_142801990 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14048eb00(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_142801990(void* apArg1, int apArg2)
{
    FUN_14048eb00(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142801990

// @f4 0x1428019f0
namespace f4m_1428019f0 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(char* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t CharPtrArray::Add(char* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(char*));
    if (index != (uint32_t)-1) {
        new (&static_cast<char**>(data)[index]) char*(item);
    }
    return index;
}
}   // namespace f4m_1428019f0

// @f4 0x142801a70
namespace f4m_142801a70 {
// src: PC_PDB_2019 0x142801a70

// Private stand-ins until include/ has the types.

namespace BSGraphics
{
// src: PDB 1.10.155 (enumerators)
enum ConstantGroupLevel
{
    CONSTANT_GROUP_LEVEL_TECHNIQUE = 0,
    CONSTANT_GROUP_LEVEL_MATERIAL = 1,
    CONSTANT_GROUP_LEVEL_GEOMETRY = 2,
    CONSTANT_GROUP_LEVEL_COUNT = 3
};

// src: PDB 1.10.155 (member)
class ConstantGroup
{
public:
    ID3D11Buffer* pBuffer;
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (member, size 0x910)
struct RendererShadowState
{
    uint8_t unknown000[0x638];
    ID3D11Buffer* pPixelConstantBuffer[3];
    uint8_t unknown650[0x2C0];
};

// src: PDB 1.10.155 (member)
class Context
{
public:
    uint8_t unknown0000[0x1B70];
    RendererShadowState ShadowState;
    uint8_t unknown2480[0xB70];
};

// src: PDB 1.10.155 (CheckCurrentThread)
void CheckCurrentThread();
}

extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;  // BSGraphics::pCurContext (src: PDB 1.10.155)
extern BSGraphics::Context* DAT_1461ddc68;                     // BSGraphics::pDefaultContext (src: PDB 1.10.155)
extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;  // this thread's device context

namespace BSGraphics
{
// The renderer state of this thread's context, else of the default context.
inline RendererShadowState& GetRendererShadowState()
{
    Context* pcontext = DAT_146a8cb20;
    return pcontext ? pcontext->ShadowState : DAT_1461ddc68->ShadowState;
}

// src: PDB 1.10.155 (ApplyConstantGroupPS and its parameters)
class Renderer
{
public:
    void ApplyConstantGroupPS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel);
};

void Renderer::ApplyConstantGroupPS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel)
{
    CheckCurrentThread();
    RendererShadowState& rState = GetRendererShadowState();
    if (aeLevel >= CONSTANT_GROUP_LEVEL_COUNT || apConstantGroup->pBuffer != rState.pPixelConstantBuffer[aeLevel])
    {
        DAT_146a8cb18->PSSetConstantBuffers(aeLevel, 1, &apConstantGroup->pBuffer);
        if (aeLevel < CONSTANT_GROUP_LEVEL_COUNT)
            rState.pPixelConstantBuffer[aeLevel] = apConstantGroup->pBuffer;
    }
}
}
}   // namespace f4m_142801a70

// @f4 0x142801b10
namespace f4m_142801b10 {
// src: PC_PDB_2019 0x142801b10
// void BSGraphics::Renderer::ApplyConstantGroupVSPS(ConstantGroup*, ConstantGroup*, ConstantGroupLevel)
// (BSShader/ImageSpaceManager.cpp): binds the vertex and pixel shader constant buffers of a group level on the
// thread's device context, skipping a stage whose buffer the shadow state already holds.

struct ID3D11Buffer;

// src: Direct3D 11 SDK (ID3D11DeviceContext, vtable order up to PSSetConstantBuffers; arguments of the
// methods not used here are left out)
struct ID3D11DeviceContext
{
    virtual long __stdcall QueryInterface() = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual void __stdcall GetDevice() = 0;
    virtual long __stdcall GetPrivateData() = 0;
    virtual long __stdcall SetPrivateData() = 0;
    virtual long __stdcall SetPrivateDataInterface() = 0;
    virtual void __stdcall VSSetConstantBuffers(unsigned int StartSlot, unsigned int NumBuffers,
        ID3D11Buffer* const* ppConstantBuffers) = 0;
    virtual void __stdcall PSSetShaderResources() = 0;
    virtual void __stdcall PSSetShader() = 0;
    virtual void __stdcall PSSetSamplers() = 0;
    virtual void __stdcall VSSetShader() = 0;
    virtual void __stdcall DrawIndexed() = 0;
    virtual void __stdcall Draw() = 0;
    virtual long __stdcall Map() = 0;
    virtual void __stdcall Unmap() = 0;
    virtual void __stdcall PSSetConstantBuffers(unsigned int StartSlot, unsigned int NumBuffers,
        ID3D11Buffer* const* ppConstantBuffers) = 0;
};

namespace BSGraphics {

// src: PC_PDB_2019 (BSGraphics::ConstantGroup, 24 bytes)
class ConstantGroup
{
public:
    ID3D11Buffer* pBuffer;         // 00
    float* pData;                  // 08
    bool DataIsCpuWorkBuffer;      // 10
};

enum ConstantGroupLevel
{
};

// Renderer state as last set (layout reduced to what this needs).
struct RendererShadowState
{
    char unk000[0x620];
    ID3D11Buffer* VSConstantBuffers[3];   // 620
    ID3D11Buffer* PSConstantBuffers[3];   // 638
};

// The renderer context; the shadow state sits at +0x1b70.
struct Context
{
    char unk0000[0x1b70];
    RendererShadowState ShadowState;   // 1b70
};

void CheckCurrentThread();

}   // namespace BSGraphics

extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;   // the thread's current renderer context
extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;   // the thread's device context
extern BSGraphics::Context* DAT_1461ddc68;                       // the default renderer context

namespace BSGraphics {

inline RendererShadowState* GetCurrentShadowState()
{
    Context* context = DAT_146a8cb20;
    if (context)
        return &context->ShadowState;
    return &DAT_1461ddc68->ShadowState;
}

// src: PC_PDB_2019 (BSGraphics::Renderer)
class Renderer
{
public:
    void ApplyConstantGroupVSPS(ConstantGroup* apConstantGroupVS, ConstantGroup* apConstantGroupPS,
        ConstantGroupLevel aeLevel);
};

void Renderer::ApplyConstantGroupVSPS(ConstantGroup* apConstantGroupVS, ConstantGroup* apConstantGroupPS,
    ConstantGroupLevel aeLevel)
{
    CheckCurrentThread();
    RendererShadowState* pState = GetCurrentShadowState();
    if (aeLevel >= 3 || apConstantGroupVS->pBuffer != pState->VSConstantBuffers[aeLevel])
    {
        DAT_146a8cb18->VSSetConstantBuffers(aeLevel, 1, &apConstantGroupVS->pBuffer);
        if (aeLevel < 3)
            pState->VSConstantBuffers[aeLevel] = apConstantGroupVS->pBuffer;
    }
    if (aeLevel >= 3 || apConstantGroupPS->pBuffer != pState->PSConstantBuffers[aeLevel])
    {
        DAT_146a8cb18->PSSetConstantBuffers(aeLevel, 1, &apConstantGroupPS->pBuffer);
        if (aeLevel < 3)
            pState->PSConstantBuffers[aeLevel] = apConstantGroupPS->pBuffer;
    }
}

}   // namespace BSGraphics
}   // namespace f4m_142801b10

// @f4 0x142801c50
namespace f4m_142801c50 {
class BSImagespaceShaderVatsTargetDebug;

void FUN_142801c50(BSImagespaceShaderVatsTargetDebug*)
{
}
}   // namespace f4m_142801c50

// @f4 0x142801c60
namespace f4m_142801c60 {
struct RenderState_142801c60 {
    uint32_t flags;             // 0x00
    char pad04[0x10];
    uint32_t dirty;             // 0x14
    char pad18[0x11];
    uint8_t clean;              // 0x29
    char pad2a[0x3e0 - 0x2a];
    void* values[32];           // 0x3e0
};

struct Context_142801c60 {
    char pad[0x1b70];
    RenderState_142801c60 state;
};

extern __declspec(thread) Context_142801c60* DAT_146a8cb20;
extern Context_142801c60* DAT_1461ddc68;

void FUN_142801c60(void* unused, uint32_t index)
{
    RenderState_142801c60& s = DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
    if (s.values[index] != 0) {
        s.values[index] = 0;
        s.clean = 0;
        s.dirty |= 1 << index;
        s.flags |= 1;
    }
}
}   // namespace f4m_142801c60

// @f4 0x142801cd0
namespace f4m_142801cd0 {
// src: PC_PDB_2019 0x142801cd0 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint8_t DAT_146a8cb20[];
extern uint64_t DAT_1461ddc68;
extern uint64_t DAT_1467220e8;
extern uint8_t DAT_14384fd30[];
extern uint8_t DAT_1461e0900[];
bool FUN_14287fb00(uint32_t, uint8_t*);
void FUN_141d0bfb0(uint8_t*, uint8_t*, uint32_t, uint32_t);
void FUN_141d318b0(uint8_t*, int32_t, int32_t, int32_t);
void FUN_141d31b20(uint8_t*);
void FUN_141d31e50(uint8_t*, uint32_t, int32_t, bool);
void FUN_14287fbb0();
void FUN_142892020(uint8_t*);

void FUN_142801cd0(uint8_t* self, int32_t a1, int32_t a2)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    FUN_141d318b0(DAT_14384fd30, 0, a1, 3);
    FUN_141d31b20(DAT_14384fd30);
    FUN_14287fb00(0, self);
    FUN_141d31e50(DAT_14384fd30, 0, a2, false);
    FUN_141d0bfb0(DAT_1461e0900, (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)DAT_1467220e8 + 0x28) + 0x148), 0, *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)DAT_1467220e8 + 0x28) + 0x160));
    if ((*(uint64_t*)(DAT_146a8cb20) != (uint64_t)0)) {
        v0 = (*(uint64_t*)(DAT_146a8cb20) + (uint64_t)0x1b70);
    } else {
        v0 = (DAT_1461ddc68 + (uint64_t)0x1b70);
    }
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x3e0) != (uint64_t)0)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x14) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x14) | 1);
        *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x3e0) = (uint64_t)0;
    }
    if ((*(uint64_t*)(DAT_146a8cb20) != (uint64_t)0)) {
        v1 = (*(uint64_t*)(DAT_146a8cb20) + (uint64_t)0x1b70);
    } else {
        v1 = (DAT_1461ddc68 + (uint64_t)0x1b70);
    }
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xd0) != 1)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)v1) = (*(uint32_t*)((uint8_t*)(uint8_t*)v1) | 0x10);
        *(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xd0) = 1;
    }
    if ((*(uint64_t*)(DAT_146a8cb20) != (uint64_t)0)) {
        v2 = (*(uint64_t*)(DAT_146a8cb20) + (uint64_t)0x1b70);
    } else {
        v2 = (DAT_1461ddc68 + (uint64_t)0x1b70);
    }
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)v2 + 0xa8) != 3)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)v2) = (*(uint32_t*)((uint8_t*)(uint8_t*)v2) | 4);
        *(uint32_t*)((uint8_t*)(uint8_t*)v2 + 0xa8) = 3;
    }
    FUN_142892020(self);
    FUN_14287fbb0();
}
}   // namespace f4m_142801cd0

// @f4 0x142801e40
namespace f4m_142801e40 {
uint64_t FUN_141d1ebb0();
class DispatchInterface142801e40_66 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface142801e40_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

extern __declspec(thread) uint64_t DAT_146a8cb18;

void FUN_142801e40(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_141d1ebb0();
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value261 == 0)) {
        const uint64_t value611 = DAT_146a8cb18;
        const uint64_t value651 = *reinterpret_cast<const uint64_t*>(value611);
        reinterpret_cast<DispatchInterface142801e40_44*>(value611)->Invoke(value261, 0);
    }
    const uint64_t value711 = *reinterpret_cast<const uint64_t*>(arg3);
    if (!(value711 == 0)) {
        const uint64_t value951 = DAT_146a8cb18;
        const uint64_t value991 = *reinterpret_cast<const uint64_t*>(value951);
        reinterpret_cast<DispatchInterface142801e40_66*>(value951)->Invoke(value711, 0);
    }
}
}   // namespace f4m_142801e40

// @f4 0x142801ed0
namespace f4m_142801ed0 {
class BSImagespaceShaderVatsTargetDebug;

int FUN_142801ed0(const BSImagespaceShaderVatsTargetDebug*)
{
    return 0;
}
}   // namespace f4m_142801ed0

// @f4 0x142801ee0
namespace f4m_142801ee0 {
// Per-thread graphics state block; .tls + 0xb20 (template VA 0x146a8cb20).
extern __declspec(thread) void* DAT_146a8cb20;

namespace BSGraphics {
class PixelShader;
struct ConstantGroup;
enum ConstantGroupLevel : int {
    kLow = 0,
    kMedium = 1,
    kHigh = 2
};
ConstantGroup& GetConstantGroup(PixelShader* apShader, ConstantGroupLevel aeLevel);
}

extern "C" BSGraphics::ConstantGroup& FUN_141d09a70(
    void* group, BSGraphics::PixelShader* shader, int level);

// src: PC_PDB_2019 0x142801ee0
BSGraphics::ConstantGroup& BSGraphics::GetConstantGroup(
    PixelShader* apShader, ConstantGroupLevel aeLevel)
{
    return FUN_141d09a70(DAT_146a8cb20, apShader, (int)aeLevel);
}
}   // namespace f4m_142801ee0

// @f4 0x142801f10
namespace f4m_142801f10 {
struct Object_142801f10 {
    char pad00[0x90];
    __m128 value;  // 90
};

// Copies the 16-byte vector at +0x90 out to result.
__m128* FUN_142801f10(Object_142801f10* object, __m128* result)
{
    *result = object->value;
    return result;
}
}   // namespace f4m_142801f10

// @f4 0x142801f20
namespace f4m_142801f20 {
struct Pair142801f20 {
    void* first;
    void* second;
};

// src: reasoned - zero-initialises a two-pointer object and returns it.
Pair142801f20* FUN_142801f20(void* self, Pair142801f20* out)
{
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142801f20

// @f4 0x142801f30
namespace f4m_142801f30 {
struct Pair142801f30 {
    void* first;
    void* second;
};

// src: reasoned - zero-initialises a two-pointer object and returns it.
Pair142801f30* FUN_142801f30(void* self, Pair142801f30* out)
{
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142801f30

// @f4 0x142801f40
namespace f4m_142801f40 {
struct Pair142801f40 {
    void* first;
    void* second;
};

// src: reasoned - zero-initialises a two-pointer object and returns it.
Pair142801f40* FUN_142801f40(void* self, Pair142801f40* out)
{
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142801f40

// @f4 0x142801f50
namespace f4m_142801f50 {
struct Descriptor
{
    const char* unknown000;
    unsigned char* unknown008;
    void* unknown010;
    void* unknown018;
};

extern unsigned char DAT_143087a08[];

Descriptor* FUN_142801f50(void* object, Descriptor* descriptor)
{
    descriptor->unknown000 = "TEXTAP";
    descriptor->unknown008 = DAT_143087a08;
    descriptor->unknown010 = nullptr;
    descriptor->unknown018 = nullptr;
    return descriptor;
}
}   // namespace f4m_142801f50

// @f4 0x142801f80
namespace f4m_142801f80 {
struct Table;
extern const Table DAT_143087b78;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* FUN_142801f80(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &DAT_143087b78;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142801f80

// @f4 0x142801fb0
namespace f4m_142801fb0 {
struct Table;
extern const Table DAT_143087ce8;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "TEXTAP" entry.  src: STRING "TEXTAP"
Descriptor* FUN_142801fb0(Describer* describer, Descriptor* out)
{
    out->name = "TEXTAP";
    out->table = &DAT_143087ce8;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_142801fb0

// @f4 0x142801fe0
namespace f4m_142801fe0 {
struct BSGraphics_ShaderMacro // src: PDB 1.10.155
{
    const char *Name;
    const char *Definition;
};

extern const char DAT_143087464[];  // "TEXTAP"
extern const char DAT_143087460[];  // "3"

// BSImagespaceShaderBlur3::GetImagespaceFXMacros  // src: PDB 1.10.155
BSGraphics_ShaderMacro *FUN_142801fe0(
    void *thisPtr,
    BSGraphics_ShaderMacro *apMacros)
{
    apMacros->Name = DAT_143087464;
    apMacros->Definition = DAT_143087460;
    apMacros[1].Name = nullptr;
    apMacros[1].Definition = nullptr;
    return apMacros;
}
}   // namespace f4m_142801fe0
