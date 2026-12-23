// src/f4staging/f4blk_141c60000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include "NiPoint3.h"

// @f4 0x141c6c5c0
namespace f4m_141c6c5c0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c6b7b0();

void FUN_141c6c5c0(void)
{
    FUN_141c6b7b0();
    return;
}
}   // namespace f4m_141c6c5c0

// @f4 0x141c6c5d0
namespace f4m_141c6c5d0 {
// The engine heap: the one-time setup state and the manager block.  src: modding community
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(void* heap, uint32_t* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The base modifier's destructor.  src: shared symbol map (NiPSysModifier vtable)
void FUN_141c65250(void* modifier);

// Returns a block to the engine heap, setting it up the first time.  src: modding community
inline void FreeBlock(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, block, false);
}

// One bound kept per particle-system target: a centre and a radius, 16 bytes.
// src: reasoned name (the array the modifier allocates and this destructor frees)
struct NiBound {
    float x;
    float y;
    float z;
    float radius;
};

// The bound-update modifier of a particle system.  src: RTTI (??_7NiPSysBoundUpdateModifier@@6B@)
class NiPSysBoundUpdateModifier {
public:
    virtual void Update(float deltaTime);
    ~NiPSysBoundUpdateModifier();

    uint32_t refCount;      // 0x08
    uint32_t unk0C;         // 0x0c
    void* name;             // 0x10
    void* unk18;            // 0x18
    void* target;           // 0x20
    uint32_t unk28;         // 0x28
    uint32_t unk2C;         // 0x2c
    uint16_t boundCount;    // 0x30
    uint16_t unk32;         // 0x32
    uint32_t unk34;         // 0x34
    NiBound* bounds;        // 0x38
};

NiPSysBoundUpdateModifier::~NiPSysBoundUpdateModifier()
{
    FreeBlock(bounds);
    FUN_141c65250(this);
}

// src: RTTI (slot 0 of ??_7NiPSysBoundUpdateModifier@@6B@: the deleting destructor)
void* FUN_141c6c5d0(NiPSysBoundUpdateModifier* self, uint32_t flags)
{
    self->~NiPSysBoundUpdateModifier();

    if (flags & 1)
        FreeBlock(self);

    return self;
}
}   // namespace f4m_141c6c5d0

// @f4 0x141c6c6c0
namespace f4m_141c6c6c0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c000;

class NiPSysBoundUpdateModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysBoundUpdateModifier::GetRTTI() const
{
    return &DAT_145c0c000;
}
}   // namespace f4m_141c6c6c0

// @f4 0x141c6c6d0
namespace f4m_141c6c6d0 {
struct WrappedRange_141c6c6d0
{
    char reserved[0x10];
    int count;
};

// src: reasoned name (next index, wrapped into [0, count) with a non-negative modulo)
int WrappedRange_Next_141c6c6d0(const WrappedRange_141c6c6d0* range, int index)
{
    int wrapped = (index + 1) % range->count;
    if (wrapped < 0)
        wrapped += range->count;
    return wrapped;
}
}   // namespace f4m_141c6c6d0

// @f4 0x141c6c6f0
namespace f4m_141c6c6f0 {
// Returns the smaller of two signed values.
int NiMin(int a, int b)
{
    return a < b ? a : b;
}
}   // namespace f4m_141c6c6f0

// @f4 0x141c6c700
namespace f4m_141c6c700 {
struct WrappedRange_141c6c700
{
    char reserved[0x10];
    int count;
};

// src: reasoned name (index wrapped into [0, count) with a non-negative modulo)
int WrappedRange_Wrap_141c6c700(const WrappedRange_141c6c700* range, int index)
{
    int wrapped = index % range->count;
    if (wrapped < 0)
        wrapped += range->count;
    return wrapped;
}
}   // namespace f4m_141c6c700

// @f4 0x141c6c720
namespace f4m_141c6c720 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    char unk20;
};

void* FUN_141c6c720(C* self)
{
    return &self->unk20;
}
}   // namespace f4m_141c6c720

// @f4 0x141c6c730
namespace f4m_141c6c730 {
struct Obj {
    char m_pad[0x19d];
    unsigned char m_value;
};

void FUN_141c6c730(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_141c6c730

// @f4 0x141c6c740
namespace f4m_141c6c740 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void FUN_141b0f450(HeapManager*, unsigned*);
void* FUN_141b0efd0(HeapManager*, size_t, unsigned, bool);
void FUN_141b0f2e0(HeapManager*, void*, bool);

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};
extern const NiPoint3 DAT_145c08da0;

struct NiBound {
    NiPoint3 center;
    float radius;
    NiBound() : center(DAT_145c08da0), radius(0.0f) {}
    void clear() {
        center = DAT_145c08da0;
        radius = 0.0f;
    }
    static void* operator new[](size_t size) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete[](void* data) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, data, false);
    }
};
struct NiPSysBoundUpdateModifier {
    char modifierData[0x30];
    short updateSkip;
    NiBound* bounds;
};

void FUN_141c6c740(NiPSysBoundUpdateModifier* modifier, short updateSkip) {
    modifier->updateSkip = updateSkip;
    delete[] modifier->bounds;
    short count = updateSkip > 1 ? updateSkip : short(1);
    modifier->bounds = new NiBound[count];
    for (int i = 0; i < count; ++i)
        modifier->bounds[i].clear();
}
}   // namespace f4m_141c6c740

// @f4 0x141c6ca80
namespace f4m_141c6ca80 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x78];
	unsigned int u78;
	unsigned int u7c;
	unsigned int u80;
};

struct Arg1
{
	char pad00[0x78];
	unsigned int u78;
	unsigned int u7c;
	unsigned int u80;
};

void FUN_141c7f600();

void FUN_141c6ca80(Object* apThis, Arg1* apArg1)
{
	FUN_141c7f600();
	apArg1->u78 = apThis->u78;
	apArg1->u7c = apThis->u7c;
	unsigned int v0 = apThis->u80;
	apArg1->u80 = v0;
}
}   // namespace f4m_141c6ca80

// @f4 0x141c6cac0
namespace f4m_141c6cac0 {
// NiPSysBoxEmitter::LoadBinary (vtable slot 27): loads the base volume
// emitter data, then the width, height and depth.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void FUN_141bb9fe0(NiStream* stream);
void FUN_141b8f960(NiPoint3* point, NiStream* stream);
struct NiPSysBoxEmitter
{
	char pad00[0x78];
	float width;   // +0x78
	float height;  // +0x7C
	float depth;   // +0x80
};

void FUN_141c7f610(NiPSysBoxEmitter* self, NiStream* stream);

void FUN_141c6cac0(NiPSysBoxEmitter* self, NiStream* stream)
{
	FUN_141c7f610(self, stream);
	StreamRead(stream, &self->width, 4);
	StreamRead(stream, &self->height, 4);
	StreamRead(stream, &self->depth, 4);
}
}   // namespace f4m_141c6cac0

// @f4 0x141c6cb50
namespace f4m_141c6cb50 {
void FUN_141c7f640();

void FUN_141c6cb50(void)
{
    FUN_141c7f640();
    return;
}
}   // namespace f4m_141c6cb50

// @f4 0x141c6cb60
namespace f4m_141c6cb60 {
void FUN_141c7f680();

void FUN_141c6cb60(void)
{
    FUN_141c7f680();
    return;
}
}   // namespace f4m_141c6cb60

// @f4 0x141c6cb70
namespace f4m_141c6cb70 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVNiPSysBoxEmitter@@); the fields this function streams
struct NiPSysBoxEmitterStreamView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    uint32_t value78;  // 78
    uint32_t value7C;  // 7C
    uint32_t value80;  // 80
};

void FUN_141c7f690(NiPSysBoxEmitterStreamView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiPSysBoxEmitter) and RTTI. Streams the base part, then
// 3 fields in the order the format keeps them.
void SaveBinary(NiPSysBoxEmitterStreamView* object, PairStream& stream)
{
    FUN_141c7f690(object, stream);
    PairSaveBinary(stream, object->value78);
    PairSaveBinary(stream, object->value7C);
    PairSaveBinary(stream, object->value80);
}
}   // namespace f4m_141c6cb70

// @f4 0x141c6cd10
namespace f4m_141c6cd10 {
class NiAVObject;

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class NiPSysVolumeEmitter
{
public:
    virtual void Anchor();
    unsigned __int64 m_uiUnknown08;
    unsigned __int64 m_uiUnknown10;
    unsigned __int64 m_uiUnknown18;
    unsigned __int64 m_uiUnknown20;
    unsigned __int64 m_uiUnknown28;
    unsigned __int64 m_uiUnknown30;
    unsigned __int64 m_uiUnknown38;
    unsigned __int64 m_uiUnknown40;
    unsigned __int64 m_uiUnknown48;
    unsigned __int64 m_uiUnknown50;
    unsigned __int64 m_uiUnknown58;
    unsigned __int64 m_uiUnknown60;
    unsigned __int64 m_uiUnknown68;
    unsigned __int64 m_uiUnknown70;
protected:
    NiPSysVolumeEmitter(char const* pcName, NiAVObject* pkEmitterObj,
        float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar,
        float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor,
        float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);
};

class NiPSysBoxEmitter : public NiPSysVolumeEmitter
{
public:
    NiPSysBoxEmitter(char const* pcName, NiAVObject* pkEmitterObj,
        float fEmitterWidth, float fEmitterHeight, float fEmitterDepth,
        float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar,
        float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor,
        float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);
    virtual void Anchor();
private:
    float m_fEmitterWidth;
    float m_fEmitterHeight;
    float m_fEmitterDepth;
};

// src: PC_PDB_2019 0x141c6cd10
NiPSysBoxEmitter::NiPSysBoxEmitter(char const* pcName, NiAVObject* pkEmitterObj,
    float fEmitterWidth, float fEmitterHeight, float fEmitterDepth,
    float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar,
    float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor,
    float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar)
    : NiPSysVolumeEmitter(pcName, pkEmitterObj, fSpeed, fSpeedVar, fDeclination,
        fDeclinationVar, fPlanarAngle, fPlanarAngleVar, kInitialColor,
        fInitialRadius, fLifeSpan, fLifeSpanVar, fRadiusVar),
      m_fEmitterWidth(fEmitterWidth), m_fEmitterHeight(fEmitterHeight),
      m_fEmitterDepth(fEmitterDepth)
{
}
}   // namespace f4m_141c6cd10

// @f4 0x141c6ce20
namespace f4m_141c6ce20 {
void FUN_141c7f730();

void FUN_141c6ce20(void)
{
    FUN_141c7f730();
    return;
}
}   // namespace f4m_141c6ce20

// @f4 0x141c6ce30
namespace f4m_141c6ce30 {
struct Object
{
	void** pVtable;
	char pad08[0x70];
	unsigned __int64 u78;
	unsigned int u80;
};
extern void* DAT_142e28cc8[];
void FUN_141c7f930(Object* apThis);

Object* FUN_141c6ce30(Object* apThis)
{
	FUN_141c7f930(apThis);
	apThis->pVtable = DAT_142e28cc8;
	apThis->u78 = 0;
	apThis->u80 = 0;
	return apThis;
}
}   // namespace f4m_141c6ce30
