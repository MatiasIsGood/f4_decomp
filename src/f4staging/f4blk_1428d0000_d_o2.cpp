// src/f4staging/f4blk_1428d0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1428dd050
namespace f4m_1428dd050 {
class BSIStream;

class BSReloadShaderI {
public:
    virtual void ReloadShaders(BSIStream* apStream) = 0;
};

class BSComputeShader : public NiRefObject, public BSReloadShaderI {
public:
    unsigned int LoadTechniquesFromStream(BSIStream* apStream);
    virtual void ReloadShaders(BSIStream* apStream);
};

// src: PC_PDB_2019 0x1428dd050
void BSComputeShader::ReloadShaders(BSIStream* apStream) {
    LoadTechniquesFromStream(apStream);
}
}   // namespace f4m_1428dd050

// @f4 0x1428dd060
namespace f4m_1428dd060 {
extern unsigned char DAT_1461e0900[];
extern void __fastcall FUN_141d11140(void* renderer, void* shader); // src: PDB 1.10.155 BSGraphics::Renderer::DestroyShader

// One entry of the compute-shader scatter table.
struct ComputeShaderEntry {
    void* shader;
    void* next;
};

// BSShaderTechniqueIDMap::MapType<BSGraphics::ComputeShader *>.  src: PDB 1.10.155
struct ComputeShaderMapType {
    unsigned char unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
    unsigned char unk18;
    ComputeShaderEntry* pTable;
    unsigned __int64 unk28;
};

// BSComputeShader.  src: PDB 1.10.155
struct BSComputeShader {
    void* vtable;
    unsigned int refCount;
    unsigned int unk0c;
    void* unk10;
    void* unk18;
    const char* pFXPFilename;
    ComputeShaderMapType ComputeShaderMap;
};

// BSComputeShader::FreeComputeShaders  // src: PDB 1.10.155
void FUN_1428dd060(BSComputeShader* self)
{
    ComputeShaderEntry* entry = self->ComputeShaderMap.pTable;
    if (entry != nullptr)
    {
        for (unsigned int count = self->ComputeShaderMap.uiSize; count != 0; ++entry)
        {
            --count;
            if (entry->next != nullptr)
            {
                FUN_141d11140(DAT_1461e0900, entry->shader);
                entry->next = nullptr;
            }
        }
    }
    else
    {
        self->ComputeShaderMap.uiSize = 0;
    }

    unsigned int size = self->ComputeShaderMap.uiSize;
    self->ComputeShaderMap.uiFree = size;
    self->ComputeShaderMap.uiLastFree = size;
}
}   // namespace f4m_1428dd060

// @f4 0x1428dd0e0
namespace f4m_1428dd0e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    uint8_t pad20[0x8];
    unsigned char m28; // +0x28
};


extern int DAT_1438cce00;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_14309ed78[];
extern unsigned char DAT_14309ed98[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_1427d6ee0(void*, int);
void* FUN_1428939d0(void*);

void* FUN_1428dd0e0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_14309ed78;
    apArg1->m10 = DAT_14309ed98;
    if (apArg1->m18 != 0)
    {
        FUN_1427d6ee0(apArg1->m18, apArg2);
    }
    FUN_1428939d0(&apArg1->m28);
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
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
}   // namespace f4m_1428dd0e0

// @f4 0x1428dd2a0
namespace f4m_1428dd2a0 {
class NiCloningProcess;

class BSMultiIndexTriShape
{
public:
    void CopyMembers(BSMultiIndexTriShape* pkDest, NiCloningProcess& kCloning);

    char pad[496];
};

class BSLODMultiIndexTriShape : public BSMultiIndexTriShape
{
public:
    void CopyMembers(BSLODMultiIndexTriShape* pkDest, NiCloningProcess& kCloning);

    unsigned int uiNumPrimitivesA[3][2];
};

// src: PC_PDB_2019 0x1428dd2a0
void BSLODMultiIndexTriShape::CopyMembers(BSLODMultiIndexTriShape* pkDest, NiCloningProcess& kCloning)
{
    BSMultiIndexTriShape::CopyMembers(pkDest, kCloning);
    for (int j = 0; j < 2; j++)
    {
        for (int i = 0; i < 3; i++)
            pkDest->uiNumPrimitivesA[i][j] = uiNumPrimitivesA[i][j];
    }
}
}   // namespace f4m_1428dd2a0

// @f4 0x1428dd300
namespace f4m_1428dd300 {
extern uint8_t DAT_14309edb8;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
uint8_t FUN_1428bdeb0(uint8_t *, uint8_t *);


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
uint8_t * FUN_1428dd300(uint8_t *self,uint8_t *a1,uint32_t *a2)
{

    FUN_1428bdeb0((uint8_t *)self,(uint8_t *)a1);
    *(uint8_t ***)self = (uint8_t **)(&DAT_14309edb8);
    MemoryContextScope ctx0(0x24);
    *(uint32_t *)(self + 0x1f0) = *(uint32_t *)(a1 + 0x170);
    *(uint32_t *)(self + 500) = *a2;
    *(uint32_t *)(self + 0x1f8) = *(uint32_t *)(a1 + 0x174);
    *(uint32_t *)(self + 0x1fc) = a2[1];
    *(uint32_t *)(self + 0x200) = *(uint32_t *)(a1 + 0x178);
    *(uint32_t *)(self + 0x204) = a2[2];
    self[0x158] = (uint8_t)0x6;
    return self;
}
}   // namespace f4m_1428dd300

// @f4 0x1428dd3b0
namespace f4m_1428dd3b0 {
struct Object
{
	void** pVtable;
	char pad08[0x150];
	volatile unsigned char u158;
	char pad159[0x97];
	volatile unsigned __int64 u1f0;
	volatile unsigned __int64 u1f8;
	volatile unsigned __int64 u200;
};
void FUN_1428be020(Object* apThis);
extern void* DAT_14309edb8[];

Object* FUN_1428dd3b0(Object* apThis)
{
	FUN_1428be020(apThis);
	apThis->u158 = 6;
	apThis->pVtable = DAT_14309edb8;
	apThis->u1f0 = 0;
	apThis->u1f8 = 0;
	apThis->u200 = 0;
	return apThis;
}
}   // namespace f4m_1428dd3b0

// @f4 0x1428dd400
namespace f4m_1428dd400 {
void FUN_1428dd640(void*, void*, int);

void FUN_1428dd400(void* apArg1, void* apArg2)
{
    FUN_1428dd640(apArg1, apArg2, 0);
}
}   // namespace f4m_1428dd400

// @f4 0x1428dd410
namespace f4m_1428dd410 {
struct ChannelSet {
    uint32_t FUN_1428dd640(uint32_t channel, uint32_t mask);
    bool FUN_1428dd410(uint32_t first, uint32_t second, uint32_t mask, bool checkSecond);
};

// True when either channel matches the mask.
bool ChannelSet::FUN_1428dd410(uint32_t first, uint32_t second, uint32_t mask, bool checkSecond) {
    bool firstMatch = FUN_1428dd640(first, mask) != 0;
    bool secondMatch = checkSecond;
    if (checkSecond) {
        secondMatch = FUN_1428dd640(second, mask) != 0;
    }
    return firstMatch || secondMatch;
}
}   // namespace f4m_1428dd410

// @f4 0x1428dd5a0
namespace f4m_1428dd5a0 {
int FUN_1428dd5a0(__int64 obj, int value, int value2)
{
    unsigned int value4;
    unsigned int value5;
    unsigned int value6;
    unsigned int value7;
    __int64 value8;
    unsigned int value9;
    __int64 value10;
    unsigned int value11;
    __int64 cursor;
    __int64 value12;
    __int64 count;
    unsigned int value3 = 0;
    if ((value & (unsigned int)128) > 0) {
        value4 = (unsigned int)value & -129;
        value5 = value3;
        value6 = value3;
        value7 = value3;
        value8 = value3;
        if ((int)value4 >= 2) {
            value9 = value4 + -2;
            value10 = (__int64)(unsigned int)value2 + 126;
            value11 = value9 >> 1;
            cursor = obj + (value10 << 2);
            value12 = value11 + 1;
            count = (unsigned int)value12;
            value7 = (unsigned int)value12 + (unsigned int)value12;
            value8 = value12 + value12;
            do {
                value5 += *(int*)((char*)cursor - 8);
                value6 += *(int*)cursor;
                cursor += 16;
                --count;
            } while (count != 0);
        }
        if (value7 < value4) {
            value3 = *(int*)((char*)obj + ((unsigned int)value2 + (value8 << 1)) * 4 + 496);
        }
        value3 += value6 + value5;
    }
    return value3 + (value3 << 1);
}
}   // namespace f4m_1428dd5a0

// @f4 0x1428dd640
namespace f4m_1428dd640 {
struct Pad64 {
    uint64_t a, b, c, d, e, f, g, h;
};

class BSMultiIndexTriShape {
public:
    Pad64 p000;
    Pad64 p040;
    Pad64 p080;
    Pad64 p0c0;
    Pad64 p100;
    Pad64 p140;
    Pad64 p180;
    uint64_t p1c0;
    uint64_t p1c8;
    uint64_t p1d0;
    uint64_t p1d8;
    uint64_t p1e0;
    uint64_t p1e8;
};

class BSLODMultiIndexTriShape : public BSMultiIndexTriShape {
public:
    unsigned int uiNumPrimitivesA[3][2];

    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLODMode, unsigned int auiMaterial) const;
};

// src: PC_PDB_2019 0x1428dd640
unsigned int BSLODMultiIndexTriShape::GetNumPrimitivesAtLodMode(unsigned int auiLODMode, unsigned int auiMaterial) const
{
    unsigned int uiNumPrimitives = 0;
    if ((auiLODMode & 0x80) > 0) {
        uiNumPrimitives = uiNumPrimitivesA[auiLODMode & ~0x80][auiMaterial];
    } else {
        for (unsigned int i = 0; i < auiLODMode; ++i) {
            uiNumPrimitives += uiNumPrimitivesA[i][auiMaterial];
        }
    }
    return uiNumPrimitives;
}
}   // namespace f4m_1428dd640

// @f4 0x1428dd700
namespace f4m_1428dd700 {
struct AlignedResource;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1428be0a0(AlignedResource* resource);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

AlignedResource* FUN_1428dd700(AlignedResource* resource, uint32_t flags)
{
    FUN_1428be0a0(resource);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, resource, true);
    }
    return resource;
}
}   // namespace f4m_1428dd700

// @f4 0x1428dd760
namespace f4m_1428dd760 {
class NiRTTI;
class BSLODMultiIndexTriShape;
extern const NiRTTI DAT_1467336a8;

// src: RTTI identifies the receiver of FUN_1428dd760. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSLODMultiIndexTriShape_GetRTTI(const BSLODMultiIndexTriShape*)
{
    return &DAT_1467336a8;
}
}   // namespace f4m_1428dd760

// @f4 0x1428dd770
namespace f4m_1428dd770 {
namespace BSGraphics
{
    class StructuredBuffer;

    class Renderer
    {
    public:
        StructuredBuffer* CreateStructuredBuffer(unsigned int auiElementSize, unsigned int auiElements, bool abUnorderedAccess, bool abReadBack, const void* apData, bool abShaderResource, bool abDynamic);
        void UpdateStructuredBuffer(StructuredBuffer* apBuffer, const void* apData, unsigned int auiElementSize, unsigned int auiElements);
    };
}

extern BSGraphics::Renderer DAT_1461e0900;

class BSDecalStructuredBufferManager
{
public:
    struct DecalBuffersDesc
    {
        uint32_t InputBufferElementSize;   // +0x0
        uint32_t OutputBufferElementSize;  // +0x4
        uint32_t ElementCount;             // +0x8
        const void* pInputData;            // +0x10
    };

    void AcquireBuffers(const DecalBuffersDesc& arDesc, BSGraphics::StructuredBuffer** apInputBuffer, BSGraphics::StructuredBuffer** apOutputBuffer);

private:
    void CheckBuffers(unsigned int auiElementCount);

    BSGraphics::StructuredBuffer* pInputBuffer[2];  // +0x0
    BSGraphics::StructuredBuffer* pOutputBuffer;    // +0x10
    uint32_t BufferSize;                            // +0x18
    uint32_t AverageSize;                           // +0x1c
    uint32_t RemainingFrameCount;                   // +0x20
    uint32_t BufferIndex;                           // +0x24
};

// src: PC_PDB_2019 0x1428dd770
void BSDecalStructuredBufferManager::AcquireBuffers(const DecalBuffersDesc& arDesc, BSGraphics::StructuredBuffer** apInputBuffer, BSGraphics::StructuredBuffer** apOutputBuffer)
{
    CheckBuffers(arDesc.ElementCount);
    uint32_t uiSize = BufferSize;

    pInputBuffer[BufferIndex] = (pInputBuffer[BufferIndex] == nullptr) ? DAT_1461e0900.CreateStructuredBuffer(arDesc.InputBufferElementSize, uiSize, false, false, (uiSize != arDesc.ElementCount) ? nullptr : arDesc.pInputData, true, true) : pInputBuffer[BufferIndex];
    if (arDesc.pInputData && pInputBuffer[BufferIndex])
    {
        DAT_1461e0900.UpdateStructuredBuffer(pInputBuffer[BufferIndex], arDesc.pInputData, arDesc.InputBufferElementSize, arDesc.ElementCount);
    }

    pOutputBuffer = pOutputBuffer ? pOutputBuffer : DAT_1461e0900.CreateStructuredBuffer(arDesc.OutputBufferElementSize, uiSize, true, false, nullptr, true, false);

    *apInputBuffer = pInputBuffer[BufferIndex];
    *apOutputBuffer = pOutputBuffer;
}
}   // namespace f4m_1428dd770

// @f4 0x1428dd880
namespace f4m_1428dd880 {
struct Object_1428dd880 {
    char pad00[0x24];
    uint32_t parity;  // 24
};

// Flips the low bit of the counter at +0x24.
void FUN_1428dd880(Object_1428dd880* object)
{
    object->parity = (object->parity - 1) & 1;
}
}   // namespace f4m_1428dd880

// @f4 0x1428dd8a0
namespace f4m_1428dd8a0 {
extern int DAT_1461e0900;

void FUN_141d0e940(void* manager, void* handle);

struct HandleOwner_1428dd8a0 {
    void* handles[2];
    void* extra;
};

void FUN_1428dd8a0(HandleOwner_1428dd8a0* owner)
{
    void** slot = owner->handles;
    uint64_t remaining = 2;
    while (remaining != 0)
    {
        void* handle = *slot;
        if (handle != 0)
        {
            FUN_141d0e940(&DAT_1461e0900, handle);
            *slot = 0;
        }
        ++slot;
        --remaining;
    }

    void* extra = owner->extra;
    if (extra != 0)
    {
        FUN_141d0e940(&DAT_1461e0900, extra);
        owner->extra = 0;
    }
}
}   // namespace f4m_1428dd8a0

// @f4 0x1428dd920
namespace f4m_1428dd920 {
uint64_t * FUN_1428dd920(uint64_t *argument1)



{

  *(uint32_t *)(argument1 + 3) = 100;

  *(uint32_t *)((int64_t)argument1 + 0x1c) = 100;

  argument1[2] = 0;

  argument1[4] = 0x78;

  *argument1 = 0;

  argument1[1] = 0;

  return argument1;

}
}   // namespace f4m_1428dd920

// @f4 0x1428dd950
namespace f4m_1428dd950 {
void FUN_1428dd8a0();

void FUN_1428dd950(void)
{
    FUN_1428dd8a0();
    return;
}
}   // namespace f4m_1428dd950

// @f4 0x1428dd960
namespace f4m_1428dd960 {
extern char DAT_1461e0900[];
struct Object_1428dd960 {
    void* targets[4];  // 00
    char pad20[4];
    uint32_t index;    // 24
};
void FUN_141d0e460(void* renderer, void* target, void* data, uint32_t a, uint32_t b);

// Hands the data to the renderer at 0x1461e0900 for the current target, when both exist.
void FUN_1428dd960(Object_1428dd960* object, uint32_t a, uint32_t b, void* data)
{
    void* target = object->targets[object->index];
    if (target && data) {
        FUN_141d0e460(DAT_1461e0900, target, data, a, b);
    }
}
}   // namespace f4m_1428dd960

// @f4 0x1428dd9a0
namespace f4m_1428dd9a0 {
struct HandleOwner_1428dd8a0
{
    uint8_t unk00[0x18];   
    uint32_t unk18;        
    uint32_t unk1c;        
    uint32_t unk20;        
};

void FUN_1428dd8a0(HandleOwner_1428dd8a0* buffer);

void FUN_1428dd9a0(HandleOwner_1428dd8a0* buffer, uint32_t amount)
{
    uint32_t pos = buffer->unk18;
    if (amount > pos)
    {
        FUN_1428dd8a0(buffer);
        uint32_t block = buffer->unk1c;
        uint32_t remainder = amount % block;
        buffer->unk20 = 0x78;
        buffer->unk18 = amount + (block - remainder);
        return;
    }

    uint32_t block = buffer->unk1c;
    if (pos > block && amount < pos - block)
    {
        if (--buffer->unk20 != 0)
            return;
        FUN_1428dd8a0(buffer);
        buffer->unk18 -= buffer->unk1c;
    }
    buffer->unk20 = 0x78;
}
}   // namespace f4m_1428dd9a0

// @f4 0x1428dda30
namespace f4m_1428dda30 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1428dda30(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428dda30

// @f4 0x1428ddac0
namespace f4m_1428ddac0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1428ddac0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428ddac0

// @f4 0x1428ddae0
namespace f4m_1428ddae0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1428ddae0(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428ddae0

// @f4 0x1428ddfd0
namespace f4m_1428ddfd0 {
// One preprocessor define handed to the shader compiler: a name and its value, the list ending with an
// all-null entry.
struct ShaderDefine_1428ddfd0
{
    const char* name;        // 0x00
    const char* definition;  // 0x08
};

extern char DAT_1467336c8[20];         // text of the batch instance limit
extern const char* DAT_1467336b8;      // points at that text once it is built
extern uint32_t DAT_1467336c0;         // bit 0: the text has been built
extern bool DAT_146721bc6;             // emissive output goes to its own render target

int FUN_1428de600(char* buffer, size_t bufferSize, const char* format, ...);

// Fills the define list for a lighting shader technique from its flag bits and returns the list.
ShaderDefine_1428ddfd0* FUN_1428ddfd0(uint32_t technique, ShaderDefine_1428ddfd0* defines)
{
    uint32_t count = 0;

    if (technique & 0x1)
    {
        count = 1;
        defines[0].name = "VC";
        defines[0].definition = "";
    }
    if (technique & 0x2)
    {
        defines[count].name = "TEXTURE";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x4)
    {
        defines[count].name = "SKINNED";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x8)
    {
        defines[count].name = "NORMALS";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x10)
    {
        defines[count].name = "BINORMAL_TANGENT";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x20)
    {
        defines[count].name = "LANDSCAPE";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x40)
    {
        defines[count].name = "EYE";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x80)
    {
        defines[count].name = "GRASS";
        defines[count].definition = "";
        ++count;
        defines[count].name = "MAX_ACTOR_VEGETATION_COLLISION";
        defines[count].definition = "4";
        ++count;
    }
    if (technique & 0x100)
    {
        defines[count].name = "ALPHA_TEST";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x200)
    {
        defines[count].name = "LOD_LANDSCAPE";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x400)
    {
        if (technique & 0x800000)
        {
            defines[count].definition = "";
            defines[count].name = "SPLINE";
            ++count;
        }
        else
        {
            defines[count].definition = "";
            defines[count].name = "TREE_ANIM";
            ++count;
        }
    }
    if (technique & 0x1000)
    {
        defines[count].name = "CHARACTER_LIGHT_MASK";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x2000)
    {
        defines[count].name = "MODELSPACENORMALS";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x4000)
    {
        defines[count].name = "GLOWMAP";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x8000)
    {
        defines[count].name = "BLEND";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x800)
    {
        if (technique & 0x10000)
        {
            defines[count].definition = "";
            defines[count].name = "SKEW_SPECULAR_ALPHA";
            ++count;
        }
        else
        {
            defines[count].definition = "";
            defines[count].name = "LOD_OBJECT_INSTANCED";
            ++count;
        }
    }
    if ((technique & 0x10000) && !(technique & 0x800))
    {
        defines[count].name = "MENU_SCREEN";
        defines[count].definition = "";
        ++count;
    }
    if ((technique & 0x800000) && !(technique & 0x400))
    {
        defines[count].name = "PIPBOY_SCREEN";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x40000)
    {
        defines[count].name = "SKIN_TINT";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x80000)
    {
        defines[count].name = "TESSELLATE_DISP_HEIGHT";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x100000)
    {
        defines[count].name = "TESSELLATE_DISP_NORMALS";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x200000)
    {
        defines[count].name = "DISMEMBERMENT";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x400000)
    {
        defines[count].name = "DISMEMBERMENT_MEATCUFF";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x1000000)
    {
        defines[count].name = "ADDITIONAL_ALPHA_MASK";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x2000000)
    {
        defines[count].name = "LAND_LOD_BLEND";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x8000000)
    {
        if (technique & 0x10000000)
        {
            defines[count].name = "MERGE_INSTANCED";
            defines[count].definition = "";
            ++count;
        }
        else
        {
            defines[count].name = "INSTANCED";
            defines[count].definition = "";
            ++count;
            if (!(DAT_1467336c0 & 1))
            {
                DAT_1467336c0 |= 1;
                FUN_1428de600(DAT_1467336c8, sizeof(DAT_1467336c8), "%u", 455);
                DAT_1467336b8 = DAT_1467336c8;
            }
            defines[count].definition = DAT_1467336b8;
            defines[count].name = "WIN32_MAX_BATCH_INSTANCES";
            ++count;
        }
    }
    else if (technique & 0x10000000)
    {
        defines[count].definition = "";
        defines[count].name = "COMBINED";
        ++count;
    }
    if (technique & 0x4000000)
    {
        defines[count].name = "GRADIENT_REMAP";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x20000000)
    {
        defines[count].name = "CLIP_VOLUME";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x40000000)
    {
        defines[count].name = "BONE_TINTING";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x80000000)
    {
        defines[count].name = "FACE";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x20000)
    {
        defines[count].name = "HAIR";
        defines[count].definition = "";
        ++count;
    }
    if (DAT_146721bc6)
    {
        defines[count].name = "RGBEMIT";
        defines[count].definition = "";
        ++count;
    }
    defines[count].name = "MOTION_VECTORS";
    defines[count].definition = "";
    const uint32_t end = count + 1;
    defines[end].name = NULL;
    defines[end].definition = NULL;
    return defines;
}
}   // namespace f4m_1428ddfd0
