// src/f4staging/f4blk_141bb0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <stddef.h>
#include "NiRefObject.h"

// @f4 0x141bb6090
namespace f4m_141bb6090 {
// TransferTrackedRecord: moves a tracked allocation and the trailing scalar fields
// from one record into another.  // src: reasoned name
extern "C" void FUN_141bb0890(void* a, void* b);
extern "C" void FUN_141bb15e0(void* a, void* p);

struct Allocator {  // src: reasoned name (global memory manager interface)
    virtual void reserve0() = 0;
    virtual void reserve1() = 0;
    virtual void reserve2() = 0;
    virtual void reserve3() = 0;
    virtual void reserve4() = 0;
    virtual void reserve5() = 0;
    virtual void releaseA(void* p) = 0;
    virtual void releaseB(void* p) = 0;
};

extern Allocator* DAT_145c08f08;

struct TrackedRecord {  // src: reasoned name
    char pad0[0x148];
    void* ptr;
    char pad1[0x10];
    int count;
    short flags;
};

void TransferTrackedRecord(TrackedRecord* src, TrackedRecord* dst)  // src: reasoned name
{
    FUN_141bb0890(src, dst);
    if (src->ptr != dst->ptr)
    {
        if (src->ptr)
            DAT_145c08f08->releaseA(src->ptr);
        if (dst->ptr)
            DAT_145c08f08->releaseB(dst->ptr);
        FUN_141bb15e0(dst, src->ptr);
    }
    dst->count = src->count;
    dst->flags = src->flags;
}
}   // namespace f4m_141bb6090

// @f4 0x141bb6340
namespace f4m_141bb6340 {
void FUN_141bb09f0();

void FUN_141bb6340(void)
{
    FUN_141bb09f0();
    return;
}
}   // namespace f4m_141bb6340

// @f4 0x141bb6350
namespace f4m_141bb6350 {
void FUN_141bb0aa0();

void FUN_141bb6350(void)
{
    FUN_141bb0aa0();
    return;
}
}   // namespace f4m_141bb6350

// @f4 0x141bb6360
namespace f4m_141bb6360 {
// src: Gamebryo (NiBinaryStream: the absolute position at 0x8; slot 6 writes)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual unsigned __int64 Read(void* apBuffer, unsigned __int64 auiBytes);
    virtual unsigned __int64 Write(const void* apBuffer, unsigned __int64 auiBytes);   // slot 6

    // Writes the bytes and advances the position by what was written.
    unsigned __int64 BinaryWrite(const void* apBuffer, unsigned __int64 auiBytes)
    {
        const unsigned __int64 uiWritten = Write(apBuffer, auiBytes);
        uiAbsoluteCurrentPos += uiWritten;
        return uiWritten;
    }

    unsigned __int64 uiAbsoluteCurrentPos;   // 0x08
};

// src: PC_PDB_2019 (NiStream: the output stream m_pkOstr at 0x3a0)
class NiStream
{
public:
    virtual ~NiStream();

    char cStreamData[0x3a0 - 0x8];
    NiBinaryStream* m_pkOstr;   // 0x3a0
};

class BSTriShape;

namespace BSGraphics
{
    // src: PC_PDB_2019 (TriShapeDataAccess: CPU access to a shape's vertex and index data)
    class TriShapeDataAccess
    {
    public:
        void* pIndexBuffer;            // 0x00
        char cData08[0x18];
        unsigned int uiIndexOffset;    // 0x20
        char* pVertexData;             // 0x28
        unsigned short* pIndices;      // 0x30

        // The index data: inside the vertex data when the shape has one buffer, otherwise its own copy.
        const void* GetIndexData() const
        {
            return pIndexBuffer ? pVertexData + uiIndexOffset : static_cast<const void*>(pIndices);
        }
    };

    // src: PC_PDB_2019 (BSGraphics::Renderer)
    class Renderer
    {
    public:
        void ReleaseTriShapeDataAccess(TriShapeDataAccess* apAccess);
    };

    namespace Utility
    {
        TriShapeDataAccess* GetTriShapeDataAccess(BSTriShape* apShape, bool abWrite);
    }
}

extern BSGraphics::Renderer DAT_1461e0900;

// src: PC_PDB_2019 (BSGeometry: geometry flags at 0x108, renderer data at 0x148, the geometry type at 0x158)
class BSGeometry
{
public:
    virtual void SaveBinary(NiStream& kStream);

    unsigned __int64 GetVertexDesc() const;
    static unsigned int GetVertexSize(unsigned __int64 auiDesc) { return static_cast<unsigned int>(auiDesc << 2) & 0x3c; }
    bool QFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }

    char cData08[0x108 - 0x8];
    unsigned __int64 uiFlags;       // 0x108
    char cData110[0x148 - 0x110];
    void* pRendererData;            // 0x148
    char cData150[0x158 - 0x150];
    unsigned char ucType;           // 0x158
};

enum
{
    BSGEOM_TYPE_DYNAMIC_TRISHAPE = 0xf,
};

// src: PC_PDB_2019 (BSTriShape: TriangleCount at 0x160, VertexCount at 0x164)
class BSTriShape : public BSGeometry
{
public:
    virtual void SaveBinary(NiStream& kStream);

    unsigned int TriangleCount;    // 0x160
    unsigned short VertexCount;   // 0x164
};

// Saves the counts, then (unless the shape keeps no data) the size of the vertex and index data and the data itself.
// src: PC_PDB_2019 0x141bb6360
void BSTriShape::SaveBinary(NiStream& kStream)
{
    BSGeometry::SaveBinary(kStream);
    kStream.m_pkOstr->BinaryWrite(&TriangleCount, sizeof(TriangleCount));
    kStream.m_pkOstr->BinaryWrite(&VertexCount, sizeof(VertexCount));
    if (!QFlag(9))
    {
        const unsigned int uiVertexSize = GetVertexSize(GetVertexDesc()) * VertexCount;
        const unsigned int uiIndexSize =
            (ucType == BSGEOM_TYPE_DYNAMIC_TRISHAPE ? 4 : 2) * TriangleCount * 3;
        unsigned int uidatasize = pRendererData ? uiIndexSize + uiVertexSize : 0;
        kStream.m_pkOstr->BinaryWrite(&uidatasize, sizeof(uidatasize));
        if (pRendererData)
        {
            BSGraphics::TriShapeDataAccess* pAccess = BSGraphics::Utility::GetTriShapeDataAccess(this, true);
            kStream.m_pkOstr->BinaryWrite(pAccess->pVertexData, uiVertexSize);
            kStream.m_pkOstr->BinaryWrite(pAccess->GetIndexData(), uiIndexSize / 2 * 2);
            DAT_1461e0900.ReleaseTriShapeDataAccess(pAccess);
        }
    }
    else
    {
        unsigned int uidatasize = 0;
        kStream.m_pkOstr->BinaryWrite(&uidatasize, sizeof(uidatasize));
    }
}
}   // namespace f4m_141bb6360

// @f4 0x141bb6510
namespace f4m_141bb6510 {
class BSTriShape;

bool FUN_141bb6510(const BSTriShape*)
{
    return false;
}
}   // namespace f4m_141bb6510

// @f4 0x141bb65f0
namespace f4m_141bb65f0 {
class BSShaderProperty;
class NiAlphaProperty;
class NiSkinInstance;

class __declspec(align(16)) NiAVObject {
public:
    virtual ~NiAVObject();

private:
    unsigned char sceneObjectState[0x118];
};

class BSGeometry : public NiAVObject {
protected:
    enum GeometryType : uint8_t { kTriShape = 3 };
    BSGeometry(void* rendererData, uint64_t vertexDesc);
    ~BSGeometry() override;

private:
    float modelBound[4];
    BSShaderProperty* shaderProperty;
    NiAlphaProperty* alphaProperty;
    NiSkinInstance* skinInstance;
    void* rendererData;
    uint64_t vertexDesc;

protected:
    GeometryType geometryType;

private:
    uint8_t geometryFlags;
};

class BSTriShape : public BSGeometry {
public:
    BSTriShape(void* rendererData, uint64_t vertexDesc, unsigned int vertexCount, unsigned int triangleCount);
    ~BSTriShape() override;

private:
    uint32_t numTriangles;
    uint16_t numVertices;
};

static_assert(sizeof(NiAVObject) == 0x120, "Scene object layout");
static_assert(sizeof(BSGeometry) == 0x160, "Geometry layout");

// src: PC_PDB_2019 0x141bb65f0
BSTriShape::BSTriShape(void* rendererData, uint64_t vertexDesc, unsigned int vertexCount, unsigned int triangleCount)
    : BSGeometry(rendererData, vertexDesc), numTriangles(triangleCount), numVertices(static_cast<uint16_t>(vertexCount))
{
    geometryType = kTriShape;
}
}   // namespace f4m_141bb65f0

// @f4 0x141bb6640
namespace f4m_141bb6640 {
struct Object
{
	void** pVtable;
	char pad08[0x150];
	unsigned char u158;
	char pad159[0x7];
	unsigned int u160;
	unsigned short u164;
};
extern void* DAT_142e16ae8[];
void FUN_141bb0bc0(Object* apThis);

Object* FUN_141bb6640(Object* apThis)
{
	FUN_141bb0bc0(apThis);
	apThis->pVtable = DAT_142e16ae8;
	apThis->u158 = 3;
	apThis->u160 = 0;
	apThis->u164 = 0;
	return apThis;
}
}   // namespace f4m_141bb6640

// @f4 0x141bb6680
namespace f4m_141bb6680 {
extern "C" void* DAT_142e16ae8;
extern "C" void* DAT_145c08f08;
extern "C" void FUN_141bb15e0(void* self, void* ptr);
extern "C" void FUN_141bb0ca0(void* self);

struct BSTriShape_141bb6680 {
    void* vtable;
    uint8_t unk08[0x140];
    void* unk148;
};

extern "C" void FUN_141bb6680(BSTriShape_141bb6680* self)
{
    void* rdx = self->unk148;
    self->vtable = &DAT_142e16ae8;
    if (rdx != nullptr) {
        void* rcx = DAT_145c08f08;
        void** rax = *static_cast<void***>(rcx);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(rax[7]);
        fn(rcx, rdx);
        FUN_141bb15e0(self, nullptr);
    }
    FUN_141bb0ca0(self);
}
}   // namespace f4m_141bb6680

// @f4 0x141bb66e0
namespace f4m_141bb66e0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
};

extern char DAT_145c0a390[];
extern void* DAT_142e16d08[];
void FUN_141b96610(Object*, void*);

Object* FUN_141bb66e0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141b96610(apThis, DAT_145c0a390);
	apThis->u18 = auiArg1;
	apThis->pVtable = DAT_142e16d08;
	return apThis;
}
}   // namespace f4m_141bb66e0

// @f4 0x141bb6720
namespace f4m_141bb6720 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned) throw();

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Engine object base; its teardown runs out of line.
class EngineObject
{
public:
    virtual void* GetRTTI();

    uint8_t pad08[0x10];
};

void FUN_141b96670(EngineObject* object) throw();

// Dynamic vertex position data.  src: RTTI
class BSDynPosData : public EngineObject
{
public:
    virtual ~BSDynPosData()
    {
        GameHeapFree(positions);
        positions = 0;
    }

    void* positions;  // 0x18

    void FUN_141bb6720();
};

// Destructor: frees the position buffer and tears down the base object.
void BSDynPosData::FUN_141bb6720()
{
    this->BSDynPosData::~BSDynPosData();
    FUN_141b96670(this);
}
}   // namespace f4m_141bb6720

// @f4 0x141bb6790
namespace f4m_141bb6790 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e16d08[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b96670(Object*);

Object* FUN_141bb6790(Object* apArg1, int apArg2)
{
    void* value = apArg1->m18;
    apArg1->m0 = DAT_142e16d08;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, value, 0);
    apArg1->m18 = 0;
    FUN_141b96670(apArg1);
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
}   // namespace f4m_141bb6790

// @f4 0x141bb6840
namespace f4m_141bb6840 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x140];
    void* m148; // +0x148
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void* vf7(void*);
};

extern Object2* DAT_145c08f08;
extern int DAT_1438cce00;
extern unsigned char DAT_142e16ae8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, Object*, unsigned char);
void* FUN_141b0f450(void*, void*);
void* FUN_141bb0ca0(Object*);
void* FUN_141bb15e0(Object*, int);

Object* FUN_141bb6840(Object* apArg1, int apArg2)
{
    void* value = apArg1->m148;
    apArg1->m0 = DAT_142e16ae8;
    if (value != 0)
    {
        DAT_145c08f08->vf7(value);
        FUN_141bb15e0(apArg1, 0);
    }
    FUN_141bb0ca0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141bb6840

// @f4 0x141bb68d0
namespace f4m_141bb68d0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a380;

class BSDynPosData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDynPosData::GetRTTI() const
{
    return &DAT_145c0a380;
}
}   // namespace f4m_141bb68d0

// @f4 0x141bb68e0
namespace f4m_141bb68e0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a160;

class BSTriShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTriShape::GetRTTI() const
{
    return &DAT_145c0a160;
}
}   // namespace f4m_141bb68e0

// @f4 0x141bb68f0
namespace f4m_141bb68f0 {
class BSTriShape;

BSTriShape* FUN_141bb68f0(BSTriShape* self)
{
    return self;
}
}   // namespace f4m_141bb68f0

// @f4 0x141bb6a10
namespace f4m_141bb6a10 {
uint64_t FUN_141bb0890();
class DispatchInterface141bb6a10_7f {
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
    virtual void ReservedSlot15() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t FUN_141bb15e0(uint64_t, uint64_t);
class DispatchInterface141bb6a10_63 {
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
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t DAT_145c08f08;

void FUN_141bb6a10(uint64_t arg1, uint64_t arg2)
{
    FUN_141bb0890();
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(arg1 + 0x168);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x148);
    *reinterpret_cast<uint16_t*>(arg2 + 0x168) = static_cast<uint16_t>(static_cast<uint32_t>(value2));
    const uint16_t value5 = *reinterpret_cast<const uint16_t*>(arg1 + 0x16a);
    *reinterpret_cast<uint16_t*>(arg2 + 0x16a) = static_cast<uint16_t>(static_cast<uint32_t>(value5));
    const uint16_t value7 = *reinterpret_cast<const uint16_t*>(arg1 + 0x16c);
    *reinterpret_cast<uint16_t*>(arg2 + 0x16c) = static_cast<uint16_t>(static_cast<uint32_t>(value7));
    const uint16_t value9 = *reinterpret_cast<const uint16_t*>(arg1 + 0x16e);
    *reinterpret_cast<uint16_t*>(arg2 + 0x16e) = static_cast<uint16_t>(static_cast<uint32_t>(value9));
    if (value3 == 0) {
        const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arg1 + 0x148);
        if (value11 == 0) {
            return;
        }
        const uint64_t value12 = DAT_145c08f08;
        const uint64_t value13 = *reinterpret_cast<const uint64_t*>(value12);
        const uint64_t callResult2 = reinterpret_cast<DispatchInterface141bb6a10_7f*>(value12)->Invoke(value11);
        const uint64_t value15 = *reinterpret_cast<const uint64_t*>(arg1 + 0x148);
        const uint64_t callResult3 = FUN_141bb15e0(arg2, value15);
        return;
    }
    const uint64_t value11 = DAT_145c08f08;
    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(value11);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141bb6a10_63*>(value11)->Invoke(value3);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(arg1 + 0x148);
    if (value14 == 0) {
        return;
    }
    const uint64_t value15 = DAT_145c08f08;
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141bb6a10_7f*>(value15)->Invoke(value14);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg1 + 0x148);
    FUN_141bb15e0(arg2, value18);
    return;
}
}   // namespace f4m_141bb6a10

// @f4 0x141bb6ac0
namespace f4m_141bb6ac0 {
struct Object_141bb6ac0;

struct RefObject_141bb6ac0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkF0() = 0;
    virtual void unkF8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140(Object_141bb6ac0* object) = 0;
    uint32_t refCount;
    Object_141bb6ac0* owner;
};

struct Stream_141bb6ac0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual uint64_t unk28(void* destination, size_t count) = 0;
    uint64_t position;
};

struct Object_141bb6ac0 {
    uint8_t unk00[0x100];
    RefObject_141bb6ac0* unk100;
    void* unk108;
    uint8_t unk110[0x58];
    uint16_t unk168;
    uint16_t unk16a;
    uint16_t unk16c;
    uint16_t unk16e;
};

struct SaveData_141bb6ac0 {
    uint8_t unk00[8];
    uint32_t version;
    uint8_t unk0c[0x38c];
    Stream_141bb6ac0* stream;
};

struct StreamData_141bb6ac0 {
    uint8_t unk00[0xf0];
    RefObject_141bb6ac0* unkF0;
    void* unkF8;
    uint8_t unk100[0x40];
};

struct Temp_141bb6ac0 {
    uint8_t unk00[0x10];
    StreamData_141bb6ac0 sub;
};

void FUN_141bc8690(Temp_141bb6ac0* temp);
void FUN_141bc6a80(Temp_141bb6ac0* temp, SaveData_141bb6ac0* data);
void FUN_141bc6e80(Temp_141bb6ac0* temp);
void FUN_141ba4470(Object_141bb6ac0* object, Temp_141bb6ac0* temp);
void FUN_141b97810(Object_141bb6ac0* object, void* out);
void FUN_141bb0980(Object_141bb6ac0* object, SaveData_141bb6ac0* data);
void FUN_141bb9fe0(SaveData_141bb6ac0* data);

void FUN_141bb6ac0(Object_141bb6ac0* object, SaveData_141bb6ac0* data)
{
    if (data->version < 0x64) {
        Temp_141bb6ac0 temp;
        FUN_141bc8690(&temp);
        FUN_141bc6a80(&temp, data);
        FUN_141ba4470(object, &temp);
        FUN_141b97810(object, &temp.sub);

        RefObject_141bb6ac0* incoming = temp.sub.unkF0;
        RefObject_141bb6ac0* previous = object->unk100;
        if (previous != incoming) {
            if (incoming)
                _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));

            object->unk100 = incoming;

            if (previous) {
                long remaining = _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
                if (remaining == 0)
                    previous->unk08();
            }
        }

        RefObject_141bb6ac0* current = object->unk100;
        if (current && current->owner != object)
            current->unk140(object);

        object->unk108 = temp.sub.unkF8;
        FUN_141bc6e80(&temp);
    } else {
        FUN_141bb0980(object, data);
    }

    if (data->version >= 0x49) {
        Stream_141bb6ac0* stream = data->stream;
        stream->position += stream->unk28(&object->unk168, 2);
        stream = data->stream;
        stream->position += stream->unk28(&object->unk16a, 2);
        stream = data->stream;
        stream->position += stream->unk28(&object->unk16c, 2);
        stream = data->stream;
        stream->position += stream->unk28(&object->unk16e, 2);
    }

    if (data->version >= 0x65)
        FUN_141bb9fe0(data);
}
}   // namespace f4m_141bb6ac0

// @f4 0x141bb6c50
namespace f4m_141bb6c50 {
// src: PC_PDB_2019 0x141bb6c50

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount() {
        long lCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (lCount == 0) {
            DeleteThis();
        }
    }
    unsigned int m_uiRefCount;
};

template <class T> class NiPointer {
public:
    NiPointer& operator=(T* pObject) {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject) pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class NiObject : public NiRefObject {};
class NiParticlesData : public NiObject {};
class NiShadeProperty;

struct BSStreamHeader {
    unsigned int uiVersion;
};

class NiStream {
public:
    virtual ~NiStream();
    unsigned int GetVersion() const { return m_BSStreamHeader.uiVersion; }
    NiObject* GetObjectFromLinkID();
    BSStreamHeader m_BSStreamHeader;
};

class NiAVObject : public NiObject {
public:
    virtual void VirtualSlot02(); virtual void VirtualSlot03(); virtual void VirtualSlot04();
    virtual void VirtualSlot05(); virtual void VirtualSlot06(); virtual void VirtualSlot07();
    virtual void VirtualSlot08(); virtual void VirtualSlot09(); virtual void VirtualSlot10();
    virtual void VirtualSlot11(); virtual void VirtualSlot12(); virtual void VirtualSlot13();
    virtual void VirtualSlot14(); virtual void VirtualSlot15(); virtual void VirtualSlot16();
    virtual void VirtualSlot17(); virtual void VirtualSlot18(); virtual void VirtualSlot19();
    virtual void VirtualSlot20(); virtual void VirtualSlot21(); virtual void VirtualSlot22();
    virtual void VirtualSlot23(); virtual void VirtualSlot24(); virtual void VirtualSlot25();
    virtual void VirtualSlot26(); virtual void VirtualSlot27();
    virtual void LinkObject(NiStream& stream);
    virtual void VirtualSlot29(); virtual void VirtualSlot30(); virtual void VirtualSlot31();
    virtual void VirtualSlot32(); virtual void VirtualSlot33(); virtual void VirtualSlot34();
    virtual void VirtualSlot35(); virtual void VirtualSlot36(); virtual void VirtualSlot37();
    virtual void VirtualSlot38(); virtual void VirtualSlot39(); virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42(NiObject* pObject);
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
};

class BSGeometry : public NiAVObject {
public:
    virtual void LinkObject(NiStream& stream);
    void AttachProperty(NiShadeProperty* pProperty);
};

class NiParticles : public BSGeometry {
public:
    virtual void LinkObject(NiStream& stream);
    NiPointer<NiParticlesData> m_spModelData;
    unsigned short sFarFadeBegin;
    unsigned short sFarFadeEnd;
    unsigned short sNearFadeBegin;
    unsigned short sNearFadeEnd;
};

void NiParticles::LinkObject(NiStream& stream)
{
    if (stream.GetVersion() < 0x64) {
        NiAVObject::LinkObject(stream);
        m_spModelData = static_cast<NiParticlesData*>(stream.GetObjectFromLinkID());
        stream.GetObjectFromLinkID();
        if (stream.GetVersion() >= 0x44) {
            AttachProperty(reinterpret_cast<NiShadeProperty*>(stream.GetObjectFromLinkID()));
            VirtualSlot42(stream.GetObjectFromLinkID());
        }
    } else {
        BSGeometry::LinkObject(stream);
        m_spModelData = static_cast<NiParticlesData*>(stream.GetObjectFromLinkID());
    }
}
}   // namespace f4m_141bb6c50

// @f4 0x141bb6d40
namespace f4m_141bb6d40 {
// Registers particles with the stream: their particle data first, then the geometry's own objects.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (BSGeometry)
class BSGeometry : public NiObject
{
public:
    bool FUN_141bb0aa0(NiStream& stream);   // BSGeometry::RegisterStreamables, the base class's own
};

// src: RTTI (NiParticlesData)
class NiParticlesData : public NiObject
{
};

// src: RTTI (NiParticles); its data field named by its RTTI type.
class NiParticles : public BSGeometry
{
public:
    bool FUN_141bb6d40(NiStream& stream);

    unsigned char unknown010[0x150];
    NiParticlesData* particlesData;
};

bool NiParticles::FUN_141bb6d40(NiStream& stream)
{
    particlesData->RegisterStreamables(stream);
    return BSGeometry::FUN_141bb0aa0(stream);
}
}   // namespace f4m_141bb6d40

// @f4 0x141bb6d80
namespace f4m_141bb6d80 {
class Stream_141bb6d80 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t Read(void* destination, uint32_t size);

    uint64_t position;
};

class Loader_141bb6d80 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Apply(void* value);

    uint8_t unk08[0x398];
    Stream_141bb6d80* stream;
};

struct Record_141bb6d80 {
    uint8_t unk00[0x160];
    void* unk160;
    uint16_t value168;
    uint16_t value16a;
    uint16_t value16c;
    uint16_t value16e;
};

void FUN_141bb0b20(Record_141bb6d80* record, Loader_141bb6d80* loader);

void FUN_141bb6d80(Record_141bb6d80* record, Loader_141bb6d80* loader)
{
    FUN_141bb0b20(record, loader);
    Stream_141bb6d80* stream = loader->stream;
    stream->position += stream->Read(&record->value168, 2);
    stream = loader->stream;
    stream->position += stream->Read(&record->value16a, 2);
    stream = loader->stream;
    stream->position += stream->Read(&record->value16c, 2);
    stream = loader->stream;
    stream->position += stream->Read(&record->value16e, 2);
    loader->Apply(record->unk160);
}
}   // namespace f4m_141bb6d80

// @f4 0x141bb6e50
namespace f4m_141bb6e50 {
void FUN_141bb0bb0();

void FUN_141bb6e50(void)
{
    FUN_141bb0bb0();
    return;
}
}   // namespace f4m_141bb6e50

// @f4 0x141bb6e60
namespace f4m_141bb6e60 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern "C" void FUN_141bb1600(void* obj, unsigned __int64 desc);

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kParticles = 0x3b
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0x10, true);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class BSGeometry : public NiObject
{
public:
    __declspec(nothrow) BSGeometry();

    unsigned char m_pad[0xf8];
    unsigned __int64 m_flags;
    unsigned char m_pad2[0x48];
    unsigned char m_flagByte;
    unsigned char m_pad3[7];
};

class NiParticlesData;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_ptr(nullptr) {}

private:
    T* m_ptr;
};

class NiParticles : public BSGeometry
{
public:
    static NiObject* CreateObject();
    virtual ~NiParticles();

private:
    __forceinline NiParticles()
        : m_spModelData(), sFarFadeBegin(0), sFarFadeEnd(0), sNearFadeBegin(0), sNearFadeEnd(0)
    {
        m_flags |= 0x400000000ULL;
        m_flagByte = 1;
        FUN_141bb1600(this, 0x840200002000031ULL);
    }

    NiPointer<NiParticlesData> m_spModelData;
    unsigned short sFarFadeBegin;
    unsigned short sFarFadeEnd;
    unsigned short sNearFadeBegin;
    unsigned short sNearFadeEnd;
};

// src: PC_PDB_2019 0x141bb6e60
NiObject* NiParticles::CreateObject()
{
    AutoMemContext context(kParticles);
    return new NiParticles;
}
}   // namespace f4m_141bb6e60

// @f4 0x141bb6ff0
namespace f4m_141bb6ff0 {
class FUN_141bb6ff0_Manager {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Release(void* block);
};

class FUN_141bb6ff0_RefObject {
public:
    virtual void Unknown00();
    virtual void Destroy();
    volatile long refCount;
};

struct FUN_141bb6ff0_Object {
    void** vtable;
    uint8_t base[0x140];
    void* particles;
    uint8_t reserved[0x10];
    FUN_141bb6ff0_RefObject* shared;
};

void FUN_141bb15e0(FUN_141bb6ff0_Object* object, int flag);
void FUN_141bb0ca0(FUN_141bb6ff0_Object* object);

extern void* DAT_142e16e98[];
extern FUN_141bb6ff0_Manager* DAT_145c08f08;

// Destructor: releases the particle block and the shared reference, then runs the base destructor.
void FUN_141bb6ff0(FUN_141bb6ff0_Object* object)
{
    object->vtable = DAT_142e16e98;
    if (object->particles) {
        DAT_145c08f08->Release(object->particles);
        FUN_141bb15e0(object, 0);
    }
    FUN_141bb6ff0_RefObject* shared = object->shared;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
        shared->Destroy();
    }
    FUN_141bb0ca0(object);
}
}   // namespace f4m_141bb6ff0
