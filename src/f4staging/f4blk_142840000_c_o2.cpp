// src/f4staging/f4blk_142840000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14284c180
namespace f4m_14284c180 {
// Opaque transform block.
struct Transform
{
    float data[16];
};

// Scene object whose world transform sits at 0x70.
struct TransformNode
{
    uint8_t headerData[0x70];
    Transform world;  // 0x70
};

// Per-part record: local transform at 0x40, optional attached node at 0x88.
struct PartRecord
{
    uint8_t headerData[0x40];
    Transform local;          // 0x40
    uint8_t pad80[8];
    TransformNode* attached;  // 0x88
    uint8_t pad90[0x10];
};

// Owner of the parts: its own world transform at 0x70 and the part records at 0x148.
struct PartOwner
{
    uint8_t headerData[0x70];
    Transform world;          // 0x70
    uint8_t padb0[0x98];
    PartRecord* parts;        // 0x148
};

// Handle to a part: the owner and the part index (negative for the owner itself).
struct PartHandle
{
    PartOwner* owner;
    int index;  // 0x08
};

extern const Transform DAT_143848810;

// Transform the handle refers to; the shared default when the handle is empty.
const Transform* FUN_14284c180(const PartHandle* handle)
{
    PartOwner* owner = handle->owner;
    if (owner)
    {
        if (handle->index >= 0)
        {
            PartRecord* part = &owner->parts[handle->index];
            return part->attached ? &part->attached->world : &part->local;
        }
        return &owner->world;
    }
    return &DAT_143848810;
}
}   // namespace f4m_14284c180

// @f4 0x14284c1d0
namespace f4m_14284c1d0 {
// The object this accessor reads from; the byte it returns sits at 0x70.
struct Rec14284c1d0 {
    uint64_t unk00;   // 0x00
    uint64_t unk08;   // 0x08
    uint64_t unk10;   // 0x10
    uint64_t unk18;   // 0x18
    uint64_t unk20;   // 0x20
    uint64_t unk28;   // 0x28
    uint64_t unk30;   // 0x30
    uint64_t unk38;   // 0x38
    uint64_t unk40;   // 0x40
    uint64_t unk48;   // 0x48
    uint64_t unk50;   // 0x50
    uint64_t unk58;   // 0x58
    uint64_t unk60;   // 0x60
    uint64_t unk68;   // 0x68
    uint8_t unk70;    // 0x70
};

uint8_t FUN_14284c1d0(Rec14284c1d0* self)
{
    return self->unk70;
}
}   // namespace f4m_14284c1d0

// @f4 0x14284c1e0
namespace f4m_14284c1e0 {
struct BoneEntry {
    char reserved00[0x70];
    NiPoint3 localTranslate;
    char reserved7c[0x88 - 0x7c];
    BoneEntry* linked;
    char reserved90[0xa0 - 0x90];
};

struct FlattenedBoneTree {
    char reserved00[0xa0];
    NiPoint3 rootTranslate;
    char reservedac[0x148 - 0xac];
    BoneEntry* bones;
};

struct BSFlattenedBoneRef {
    FlattenedBoneTree* tree;
    int32_t boneIndex;
};

struct BSFlattenedBoneSmartRef {
    BSFlattenedBoneRef BaseRef;
    NiPoint3 const& GetWorldTranslate() const;
};

extern NiPoint3 DAT_145c08da0;

// src: PC_PDB_2019 0x14284c1e0
NiPoint3 const& BSFlattenedBoneSmartRef::GetWorldTranslate() const
{
    FlattenedBoneTree* tree = BaseRef.tree;
    if (tree != nullptr) {
        int32_t index = BaseRef.boneIndex;
        if (index >= 0) {
            BoneEntry& entry = tree->bones[index];
            return entry.linked ? *(NiPoint3 const*)((char const*)entry.linked + 0xa0) : entry.localTranslate;
        }
        return tree->rootTranslate;
    }
    return DAT_145c08da0;
}
}   // namespace f4m_14284c1e0

// @f4 0x14284c230
namespace f4m_14284c230 {
struct Counted_14284c230 {
    char pad00[8];
    volatile long refCount;  // 08
};

// Adds a reference to the object the holder points to, if any.
void FUN_14284c230(Counted_14284c230** holder)
{
    Counted_14284c230* object = *holder;
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
}
}   // namespace f4m_14284c230

// @f4 0x14284c3d0
namespace f4m_14284c3d0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_14284c3d0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14284c3d0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 32);
}
}   // namespace f4m_14284c3d0

// @f4 0x14284c410
namespace f4m_14284c410 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
	volatile long m_uiRefCount;  // 08
};

class NiNode : public NiRefObject
{
};

template <class T> class NiPointer
{
public:
	T* m_pObject;

	bool operator==(const NiPointer& p) const { return m_pObject == p.m_pObject; }
	bool operator!=(const NiPointer& p) const { return m_pObject != p.m_pObject; }
	NiPointer& operator=(const NiPointer& p)
	{
		T* old = m_pObject;
		T* next = p.m_pObject;
		if (old != next) {
			if (next)
				_InterlockedIncrement(&next->m_uiRefCount);
			m_pObject = next;
			if (old)
				old->DecRefCount();
		}
		return *this;
	}
};

extern "C" {
	extern unsigned int DAT_1467231a0;
	extern NiPointer<NiNode> DAT_146723198;
	void FUN_142c09580();
	int FUN_142936bcc(void (*)());
}

class NiTArrayNiNode
{
public:
	void* vtable;
	NiPointer<NiNode>* m_pBase;
	unsigned short m_usMaxSize;
	unsigned short m_usSize;
	unsigned short m_usESize;
	unsigned short m_usGrowBy;

	void SetAt(unsigned int uiIndex, const NiPointer<NiNode>& element);
};

// src: PC_PDB_2019 0x14284c410
void NiTArrayNiNode::SetAt(unsigned int uiIndex, const NiPointer<NiNode>& element)
{
	if (!(DAT_1467231a0 & 1)) {
		DAT_1467231a0 |= 1;
		DAT_146723198.m_pObject = 0;
		FUN_142936bcc(FUN_142c09580);
	}
	if (uiIndex >= m_usSize) {
		m_usSize = (unsigned short)(uiIndex + 1);
		if (element != DAT_146723198)
			++m_usESize;
	} else if (element != DAT_146723198) {
		if (m_pBase[uiIndex] == DAT_146723198)
			++m_usESize;
	} else if (m_pBase[uiIndex] != DAT_146723198) {
		--m_usESize;
	}
	m_pBase[uiIndex] = element;
}
}   // namespace f4m_14284c410

// @f4 0x14284c4e0
namespace f4m_14284c4e0 {
struct StringArray
{
    virtual ~StringArray();
    char** data;
    unsigned short capacity, size, occupied, growth;
    void FUN_14284c530(unsigned int capacity);
    void FUN_14284c410(unsigned int index, char* const& element);
    unsigned int FUN_14284c4e0(unsigned int index, char* const& element);
};

// src: New Vegas growable array reference.
unsigned int StringArray::FUN_14284c4e0(unsigned int index, char* const& element)
{
    if (index >= capacity)
        FUN_14284c530(index + growth);
    FUN_14284c410(index, element);
    return index;
}
}   // namespace f4m_14284c4e0

// @f4 0x14284c680
namespace f4m_14284c680 {
#pragma pack(push, 1)
struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned __int64 u2c;
	unsigned __int64 u34;
	unsigned __int64 u3c;
	unsigned __int64 u44;
	unsigned __int64 u4c;
	unsigned int u54;
};
#pragma pack(pop)

Object* FUN_14284c680(Object* apThis)
{
	apThis->u0 = 0x40400000;
	apThis->u4 = 0x40e00000;
	apThis->u34 = 0;
	apThis->u3c = 0;
	apThis->u44 = 0;
	apThis->u54 = 0;
	apThis->u8 = 0x3f19999a;
	apThis->uc = 0x3f000000;
	apThis->u10 = 0x3e19999a;
	apThis->u14 = 0x3e19999a;
	apThis->u1c = 0x3fc00000;
	apThis->u18 = 0x3fe66666;
	apThis->u20 = 0x40600000;
	apThis->u24 = 0x3f666666;
	apThis->u28 = 0x3fc00000;
	apThis->u2c = 0x3f8ccccd;
	apThis->u4c = 0x40000000;
	return apThis;
}
}   // namespace f4m_14284c680

// @f4 0x14284c700
namespace f4m_14284c700 {
struct Object2
{
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    float m2c;
    float m30;
    float m34;
    float m38;
    float m3c;
    float m40;
    float m44;
    float m48;
    float m4c;
    float m50;
    float m54;
};

struct Object
{
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    float m2c;
    float m30;
    float m34;
    float m38;
    float m3c;
    float m40;
    float m44;
    float m48;
    float m4c;
    float m50;
    float m54;
};

void FUN_14284c700(Object2* apArg1, Object* apArg2, float apArg3)
{
    apArg1->m0 = (apArg3 * apArg2->m0) + apArg1->m0;
    apArg1->m4 = (apArg3 * apArg2->m4) + apArg1->m4;
    apArg1->m8 = (apArg3 * apArg2->m8) + apArg1->m8;
    apArg1->mc = (apArg3 * apArg2->mc) + apArg1->mc;
    apArg1->m10 = (apArg3 * apArg2->m10) + apArg1->m10;
    apArg1->m14 = (apArg3 * apArg2->m14) + apArg1->m14;
    apArg1->m18 = (apArg3 * apArg2->m18) + apArg1->m18;
    apArg1->m1c = (apArg3 * apArg2->m1c) + apArg1->m1c;
    apArg1->m20 = (apArg3 * apArg2->m20) + apArg1->m20;
    apArg1->m24 = (apArg3 * apArg2->m24) + apArg1->m24;
    apArg1->m28 = (apArg3 * apArg2->m28) + apArg1->m28;
    apArg1->m2c = (apArg3 * apArg2->m2c) + apArg1->m2c;
    apArg1->m30 = (apArg3 * apArg2->m30) + apArg1->m30;
    apArg1->m34 = (apArg3 * apArg2->m34) + apArg1->m34;
    apArg1->m38 = (apArg3 * apArg2->m38) + apArg1->m38;
    apArg1->m3c = (apArg3 * apArg2->m3c) + apArg1->m3c;
    apArg1->m40 = (apArg3 * apArg2->m40) + apArg1->m40;
    apArg1->m44 = (apArg3 * apArg2->m44) + apArg1->m44;
    apArg1->m48 = (apArg3 * apArg2->m48) + apArg1->m48;
    apArg1->m50 = (apArg3 * apArg2->m50) + apArg1->m50;
    apArg1->m54 = (apArg3 * apArg2->m54) + apArg1->m54;

    uint32_t uiDst = (uint32_t)(__int64)(&apArg1->m4c)[0];
    uint32_t uiSrc = (uint32_t)(__int64)(&apArg2->m4c)[0];
    (&apArg1->m4c)[0] = (float)(__int64)((((uint32_t)((float)(__int64)(uiSrc >> 3) * apArg3 + (float)(__int64)(uiDst >> 3)) << 3) | ((uiSrc | uiDst) & 0xffffff87u)));
}
}   // namespace f4m_14284c700

// @f4 0x14284c8d0
namespace f4m_14284c8d0 {
struct ImageSpaceBaseData {
  struct HDR {
    float eyeAdaptSpeed, bloomBlurRadius, bloomThreshold, bloomScale;
    float receiveBloomThreshold, white, sunlightScale, skyScale,
        eyeAdaptStrength;
  } hdrData;

  struct Cinematic {
    float saturation, brightness, contrast;
  } cinematicData;

  struct Tint {
    float amount;
    struct Color {
      float red, green, blue;
    } color;
  } tintData;

  float dofData[6];
};

// src: modding community, ImageSpaceBaseData layout; interpolation inferred
// from the caller.
void FUN_14284c8d0(ImageSpaceBaseData &result, const ImageSpaceBaseData &from,
                   const ImageSpaceBaseData &to, float fraction) {
  const float remaining = 1.0f - fraction;
  result.hdrData.eyeAdaptSpeed = remaining * from.hdrData.eyeAdaptSpeed +
                                 fraction * to.hdrData.eyeAdaptSpeed;
  result.hdrData.bloomBlurRadius = remaining * from.hdrData.bloomBlurRadius +
                                   fraction * to.hdrData.bloomBlurRadius;
  result.hdrData.bloomThreshold = remaining * from.hdrData.bloomThreshold +
                                  fraction * to.hdrData.bloomThreshold;
  result.hdrData.bloomScale =
      remaining * from.hdrData.bloomScale + fraction * to.hdrData.bloomScale;
  result.hdrData.receiveBloomThreshold =
      remaining * from.hdrData.receiveBloomThreshold +
      fraction * to.hdrData.receiveBloomThreshold;
  result.hdrData.white =
      remaining * from.hdrData.white + fraction * to.hdrData.white;
  result.hdrData.sunlightScale = remaining * from.hdrData.sunlightScale +
                                 fraction * to.hdrData.sunlightScale;
  result.hdrData.skyScale =
      remaining * from.hdrData.skyScale + fraction * to.hdrData.skyScale;
  result.hdrData.eyeAdaptStrength = remaining * from.hdrData.eyeAdaptStrength +
                                    fraction * to.hdrData.eyeAdaptStrength;
  result.cinematicData.saturation = remaining * from.cinematicData.saturation +
                                    fraction * to.cinematicData.saturation;
  result.cinematicData.brightness = remaining * from.cinematicData.brightness +
                                    fraction * to.cinematicData.brightness;
  result.cinematicData.contrast = remaining * from.cinematicData.contrast +
                                  fraction * to.cinematicData.contrast;
  result.tintData.amount =
      remaining * from.tintData.amount + fraction * to.tintData.amount;
  result.tintData.color.red =
      remaining * from.tintData.color.red + fraction * to.tintData.color.red;
  result.tintData.color.green = remaining * from.tintData.color.green +
                                fraction * to.tintData.color.green;
  result.tintData.color.blue =
      remaining * from.tintData.color.blue + fraction * to.tintData.color.blue;
  for (unsigned i = 0; i < 6; ++i)
    result.dofData[i] = remaining * from.dofData[i] + fraction * to.dofData[i];
}
}   // namespace f4m_14284c8d0

// @f4 0x14284cb20
namespace f4m_14284cb20 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFieldsACAnd58And60And68And70And8CAndA4And98(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 172) = 0;
    *reinterpret_cast<uint64_t*>(fields + 88) = 0;
    *reinterpret_cast<uint64_t*>(fields + 96) = 0;
    *reinterpret_cast<uint64_t*>(fields + 104) = 0;
    *reinterpret_cast<uint32_t*>(fields + 112) = 0;
    *reinterpret_cast<uint32_t*>(fields + 140) = 0;
    *reinterpret_cast<uint32_t*>(fields + 164) = 0;
    *reinterpret_cast<uint64_t*>(fields + 152) = 0;
}
}   // namespace f4m_14284cb20

// @f4 0x14284cb60
namespace f4m_14284cb60 {
struct LightParams {
    uint32_t values[22];
};

struct Color {
    __forceinline void operator*=(const float& scale) {
        red *= scale;
        green *= scale;
        blue *= scale;
    }

    float red;
    float green;
    float blue;
};

struct LightState {
    void FUN_14284cb60(const LightParams& params);

    union {
        LightParams params;
        struct {
            uint8_t unk00[0x30];
            float intensity;
            Color color;
        };
    };
    uint8_t unk58[0x50];
    float savedIntensity;
};

// Copies the parameters and premultiplies the colour by the intensity.
void LightState::FUN_14284cb60(const LightParams& source) {
    params = source;
    savedIntensity = intensity;
    color *= savedIntensity;
}
}   // namespace f4m_14284cb60

// @f4 0x14284cd30
namespace f4m_14284cd30 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;

struct BlendParameters
{
    float channels[9];
    float color[3];
    float weight;
    float weightedColor[3];
};

struct BlendState : BlendParameters
{
    float otherParameters[26];
    float maximumWeight;
};

void FUN_14284cd30(BlendState& state, const BlendParameters& scale,
                   const BlendParameters& offset, float amount)
{
    const unsigned int previousContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 31;

    for (int i = 0; i < 9; ++i)
        state.channels[i] -= (state.channels[i] - (state.channels[i] * scale.channels[i] + offset.channels[i])) * amount;
    for (int i = 0; i < 3; ++i)
        state.color[i] -= (state.color[i] - (state.color[i] * scale.color[i] + offset.color[i])) * amount;

    if (scale.weight > state.maximumWeight)
        state.maximumWeight = scale.weight;
    const float weight = scale.weight;
    state.weight += weight;
    for (int i = 0; i < 3; ++i)
        state.weightedColor[i] += weight * scale.weightedColor[i];

    DAT_146a8c9c0 = previousContext;
}
}   // namespace f4m_14284cd30

// @f4 0x14284cf90
namespace f4m_14284cf90 {
struct Src_14284cf90 {
    float f00;
    float f04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    uint32_t u1c;
    uint32_t u20;
    uint32_t u24;
    uint32_t u28;
    uint32_t u2c;
    uint32_t u30;
    float f34;
    uint32_t u38;
    uint32_t u3c;
    float f40;
    float f44;
    uint32_t u48;
    float f4c;
};

struct Dst_14284cf90 {
    uint8_t unk00[0x58];
    float f58;
    float f5c;
    float f60;
    float f64;
    float f68;
    float f6c;
    float f70;
    uint32_t u74;
    uint32_t u78;
    uint32_t u7c;
    uint32_t u80;
    uint32_t u84;
    uint32_t u88;
    float f8c;
    uint32_t u90;
    uint32_t u94;
    float f98;
    float f9c;
    uint32_t ua0;
    float fa4;
    uint32_t ua8;
    float fac;
};

extern "C" void FUN_14284cf90(Dst_14284cf90* self, Src_14284cf90* src)
{
    float v = src->f00;
    if (v > self->fac) {
        self->fac = v;
    }

    float x = src->f00;
    self->f58 = x + self->f58;
    self->f5c = x * src->f04 + self->f5c;
    self->f60 = x * src->f08 + self->f60;
    self->f64 = x * src->f0c + self->f64;

    float v10 = src->f10;
    if (v10 > self->f68) {
        self->f68 = v10;
    }

    float v14 = src->f14;
    if (v14 > self->f6c) {
        self->f6c = v14;
    }

    float v18 = src->f18;
    if (v18 > self->f70) {
        self->f70 = v18;
        self->u74 = src->u1c;
        self->u78 = src->u20;
        self->u7c = src->u24;
        self->u80 = src->u28;
        self->u84 = src->u2c;
        self->u88 = src->u30;
    }

    float v34 = src->f34;
    if (v34 > self->f8c) {
        self->f8c = v34;
        self->u90 = src->u38;
        self->u94 = src->u3c;
        self->ua0 = src->u48;
    }

    float v98 = self->f98;
    float v40 = src->f40;
    if (!(v40 > v98)) {
        v40 = v98;
    }
    self->f98 = v40;

    float v9c = self->f9c;
    float v44 = src->f44;
    if (!(v44 > v9c)) {
        v44 = v9c;
    }
    self->f9c = v44;

    self->fa4 = src->f4c * self->fa4;
}
}   // namespace f4m_14284cf90
