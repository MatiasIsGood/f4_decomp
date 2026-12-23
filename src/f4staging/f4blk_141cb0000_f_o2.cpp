// src/f4staging/f4blk_141cb0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141cbfb00
namespace f4m_141cbfb00 {
extern unsigned char DAT_146098c20[];
void FUN_141cbfb70(void*, void*, void*);

void FUN_141cbfb00(void* apArg1, void* apArg2)
{
    FUN_141cbfb70(apArg1, DAT_146098c20, apArg2);
}
}   // namespace f4m_141cbfb00

// @f4 0x141cbfb10
namespace f4m_141cbfb10 {
extern "C" void* DAT_142c4cc38;
extern "C" volatile long DAT_145c08e70;
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" void* FUN_141cbfb10(void* self, uint8_t flags)
{
    *(void**)self = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, true);
    }
    return self;
}
}   // namespace f4m_141cbfb10

// @f4 0x141cbfb70
namespace f4m_141cbfb70 {
// src: PC_PDB_2019 0x141cbfb70

struct NiPlane {
    NiPoint3 m_kNormal;
    float m_fConstant;
    NiPlane& operator=(const NiPlane& o) {
        m_kNormal.x = o.m_kNormal.x;
        m_kNormal.y = o.m_kNormal.y;
        m_kNormal.z = o.m_kNormal.z;
        m_fConstant = o.m_fConstant;
        return *this;
    }
};

class NiFrustumPlanes {
public:
    NiPlane m_akPlanes[6];          // 0x00..0x5f
    unsigned int m_uiActivePlanes;  // 0x60
    unsigned int f64;               // 0x64
    unsigned int f68;               // 0x68
    unsigned int f6c;               // 0x6c

    void CopyToViewOffset(NiFrustumPlanes& dst, const NiPoint3& offset) const;
};

void NiFrustumPlanes::CopyToViewOffset(NiFrustumPlanes& dst, const NiPoint3& offset) const {
    dst = *this;
    if (m_uiActivePlanes & 1) {
        dst.m_akPlanes[0].m_fConstant = m_akPlanes[0].m_fConstant -
            (offset.x * m_akPlanes[0].m_kNormal.x + offset.y * m_akPlanes[0].m_kNormal.y + offset.z * m_akPlanes[0].m_kNormal.z);
    }
    if (m_uiActivePlanes & 2) {
        dst.m_akPlanes[1].m_fConstant = m_akPlanes[1].m_fConstant -
            (m_akPlanes[1].m_kNormal.x * offset.x + m_akPlanes[1].m_kNormal.y * offset.y + m_akPlanes[1].m_kNormal.z * offset.z);
    }
    dst.m_akPlanes[2].m_fConstant = 0.0f;
    dst.m_akPlanes[3].m_fConstant = 0.0f;
    dst.m_akPlanes[4].m_fConstant = 0.0f;
    dst.m_akPlanes[5].m_fConstant = 0.0f;
}
}   // namespace f4m_141cbfb70

// @f4 0x141cbfca0
namespace f4m_141cbfca0 {
struct NiRTTI;
extern const NiRTTI DAT_146098c10;

class BSOcclusionShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSOcclusionShape::GetRTTI() const
{
    return &DAT_146098c10;
}
}   // namespace f4m_141cbfca0

// @f4 0x141cbfcb0
namespace f4m_141cbfcb0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
};
void FUN_141cbfcb0(UnknownRecord* record, int value)
{
    record->unk50 = value;
}
}   // namespace f4m_141cbfcb0

// @f4 0x141cbfcc0
namespace f4m_141cbfcc0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

class NiCloningProcess_141cbfcc0;

// Stand-in for the BSRangeNode base class (constructor FUN_141cd4710, copy helper FUN_141cd4700).
class BSRangeNodeBase_FUN_141cd4710
{
public:
    BSRangeNodeBase_FUN_141cd4710() throw();
    virtual ~BSRangeNodeBase_FUN_141cd4710() throw();

    void FUN_141cd4700(BSRangeNodeBase_FUN_141cd4710* clone, NiCloningProcess_141cbfcc0* process) throw();

    char pad08[0x140 - 0x8];
};

// src: RTTI (vtable ??_7BSRangeNode@@6B@)
class BSRangeNode : public BSRangeNodeBase_FUN_141cd4710
{
public:
    BSRangeNode() throw() : value(0xff000001) {}
    virtual ~BSRangeNode() throw();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0x10, true);
    }
    static void operator delete(void* memory);

    void FUN_141cc00e0(uint32_t flag) throw();

    BSRangeNode* FUN_141cbfcc0(NiCloningProcess_141cbfcc0* process);

    uint32_t value;     // 0x140 (bytes 0x141..0x143 are flags)
    char pad144[0x150 - 0x144];
};

BSRangeNode* BSRangeNode::FUN_141cbfcc0(NiCloningProcess_141cbfcc0* process)
{
    BSRangeNode* clone = new BSRangeNode();
    FUN_141cd4700(clone, process);
    ((uint8_t*)clone)[0x142] = ((uint8_t*)this)[0x142];
    ((uint8_t*)clone)[0x143] = ((uint8_t*)this)[0x143];
    clone->FUN_141cc00e0(((uint8_t*)this)[0x141]);
    return clone;
}
}   // namespace f4m_141cbfcc0

// @f4 0x141cbfd90
namespace f4m_141cbfd90 {
extern "C" void FUN_141cd4700(void* self);
extern "C" void FUN_141cc00e0(void* self, uint8_t value);

extern "C" void FUN_141cbfd90(void* self, void* other)
{
    uint8_t* src = reinterpret_cast<uint8_t*>(self);
    uint8_t* dst = reinterpret_cast<uint8_t*>(other);
    FUN_141cd4700(self);
    dst[0x142] = src[0x142];
    dst[0x143] = src[0x143];
    uint8_t value = src[0x141];
    FUN_141cc00e0(other, value);
}
}   // namespace f4m_141cbfd90

// @f4 0x141cbfde0
namespace f4m_141cbfde0 {
uint64_t FUN_141b98560();
class DispatchInterface141cbfde0_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cbfde0_5c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cbfde0_86 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t FUN_141cc00e0(uint64_t, uint32_t);

uint64_t FUN_141cbfde0(uint64_t arg1, uint64_t arg2)
{
    uint8_t outputValue1;
    FUN_141b98560();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141cbfde0_32*>(value2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 1);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint8_t value6 = outputValue1;
    *reinterpret_cast<uint8_t*>(arg1 + 0x142) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141cbfde0_5c*>(value8)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 1);
    *reinterpret_cast<uint64_t*>(value8 + 0x8) = (*reinterpret_cast<const uint64_t*>(value8 + 0x8) + callResult3);
    const uint8_t value12 = outputValue1;
    *reinterpret_cast<uint8_t*>(arg1 + 0x143) = static_cast<uint8_t>(static_cast<uint32_t>(value12));
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141cbfde0_86*>(value14)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 1);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult4);
    const uint8_t value18 = outputValue1;
    const uint64_t callResult5 = FUN_141cc00e0(arg1, static_cast<uint32_t>(value18));
    return callResult5;
}
}   // namespace f4m_141cbfde0

// @f4 0x141cbfe90
namespace f4m_141cbfe90 {
void FUN_141b985b0();

void FUN_141cbfe90(void)
{
    FUN_141b985b0();
    return;
}
}   // namespace f4m_141cbfe90

// @f4 0x141cbfea0
namespace f4m_141cbfea0 {
unsigned char FUN_141b98650();

bool FUN_141cbfea0()
{
    unsigned char result = FUN_141b98650();
    return result != 0;
}
}   // namespace f4m_141cbfea0

// @f4 0x141cbfec0
namespace f4m_141cbfec0 {
// src: modding community (NiBinaryStream: Write is slot 6, the count so far at +8)
class RangeNodeBinaryStream {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05();
    virtual size_t Write(const void* buffer, size_t bytes);   // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its output stream at +0x3A0)
struct RangeNodeStream {
    uint8_t unk000[0x3a0];
    RangeNodeBinaryStream* output;   // 3A0
};

// src: modding community (NiStreamSaveBinary, inlined)
template <class T>
inline void RangeNodeSaveBinary(RangeNodeStream& stream, const T& value)
{
    RangeNodeBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSRangeNode@@, an NiNode); the fields this function saves
struct BSRangeNodeView {
    uint8_t unk000[0x141];
    uint8_t unk141;   // 141
    uint8_t unk142;   // 142
    uint8_t unk143;   // 143
};

void FUN_141b986e0(BSRangeNodeView* node, RangeNodeStream& stream);   // NiNode::SaveBinary

// src: RTTI (slot 30 of BSRangeNode's vtable) and Gamebryo (SaveBinary): the base node, then the bytes at +0x142,
// +0x143 and +0x141.
void SaveBinary(BSRangeNodeView* node, RangeNodeStream& stream)
{
    FUN_141b986e0(node, stream);
    uint8_t value = node->unk142;
    RangeNodeSaveBinary(stream, value);
    value = node->unk143;
    RangeNodeSaveBinary(stream, value);
    value = node->unk141;
    RangeNodeSaveBinary(stream, value);
}
}   // namespace f4m_141cbfec0

// @f4 0x141cbff70
namespace f4m_141cbff70 {
class NiObject
{
public:
    virtual ~NiObject();
    virtual bool IsEqual(NiObject* object);
};

class NiNode : public NiObject
{
public:
    virtual bool IsEqual(NiObject* object);

    uint8_t pad08[0x138];
};

class BSRangeNode : public NiNode
{
public:
    virtual bool IsEqual(NiObject* object);

    uint8_t cFlags;    // +0x140
    uint8_t cMin;      // +0x141
    uint8_t cMax;      // +0x142
    uint8_t cCurrent;  // +0x143
};

// src: PC_PDB_2019 0x141cbff70
bool BSRangeNode::IsEqual(NiObject* object)
{
    bool equal = NiNode::IsEqual(object);
    if (equal)
    {
        BSRangeNode* node = static_cast<BSRangeNode*>(object);
        equal = cMax == node->cMax && cCurrent == node->cCurrent && cMin == node->cMin;
    }
    return equal;
}
}   // namespace f4m_141cbff70

// @f4 0x141cbffe0
namespace f4m_141cbffe0 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x138];
	unsigned int u140;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e2f448[];
void FUN_141b0f450(void*, void*);
void FUN_141cd4710(Result1*);

Result1* FUN_141cbffe0()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x150, 0x10, true));
	if (r1)
	{
	FUN_141cd4710(r1);
	r1->u140 = 0xff000001;
	r1->pVtable = DAT_142e2f448;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141cbffe0
