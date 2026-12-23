// src/f4staging/f4blk_141730000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <string.h>
#include <intrin.h>

// @f4 0x141731020
namespace f4m_141731020 {
// FUN_141731020: initialises an empty scrap-heap array and reserves room for a_count
// 252-byte elements.

void FUN_141b10d00(BSTArrayBase* a_base);
void FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count,
                   uint32_t a_itemSize);

struct ScrapEntryArray
{
    ScrapEntryArray* FUN_141731020(uint32_t a_count);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

ScrapEntryArray* ScrapEntryArray::FUN_141731020(uint32_t a_count)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    FUN_141b10d00(&base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 0xfc);
    return this;
}
}   // namespace f4m_141731020

// @f4 0x141731090
namespace f4m_141731090 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>
class BShkbUtils_SavedLookAtModifierBoneDataScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BShkbUtils_SavedLookAtModifierBoneDataScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BShkbUtils_SavedLookAtModifierBoneDataScrapBSTArray* BShkbUtils_SavedLookAtModifierBoneDataScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 252  /* sizeof(BShkbUtils::SavedLookAtModifierBoneData) */);
    return this;
}
}   // namespace f4m_141731090

// @f4 0x141731100
namespace f4m_141731100 {
void FUN_141b41d70(void* object, void* source);

struct Object_141731100 {
    void* unk00;          // 00
    unsigned short value; // 08
};

// src: reasoned; copies the base part (FUN_141b41d70), then the 16-bit value; returns the object. Name unknown.
Object_141731100* FUN_141731100(Object_141731100* object, void* source, const unsigned short* value)
{
    FUN_141b41d70(object, source);
    object->value = *value;
    return object;
}
}   // namespace f4m_141731100

// @f4 0x141731130
namespace f4m_141731130 {
void FUN_141b41d70(void*, void*);

void* FUN_141731130(void* apArg1, void* apArg2)
{
    FUN_141b41d70(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_141731130

// @f4 0x141731160
namespace f4m_141731160 {
// The engine's fixed-size string handle; only its copy constructor matters here.
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther);

    unsigned char m_pad_0000[8];            // +0x00
};

namespace BShkbUtils
{
struct ClipGeneratorSaveData
{
    BSFixedString m_name;                   // +0x00
    int m_value;                            // +0x08
};
}

template <class A, class B>
struct BSTTuple
{
    A First;                                // +0x00
    B Second;                               // +0x08

    BSTTuple(const BSTTuple& arOtherPair)
        : First(arOtherPair.First), Second(arOtherPair.Second)
    {
    }
};

template struct BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>;
}   // namespace f4m_141731160

// @f4 0x1417311a0
namespace f4m_1417311a0 {
// Initializes a name/value entry: copies a_name into +0x00, and a_source's string and 32-bit value into +0x08/+0x10.

struct BSFixedString
{
	void FUN_141b41d70(const BSFixedString& a_source);

	const char* data;  // 00
};

struct NamedValue
{
	void Copy(const NamedValue& a_source)
	{
		name.FUN_141b41d70(a_source.name);
		value = a_source.value;
	}

	BSFixedString name;  // 00
	uint32_t value;      // 08
};

struct NamedEntry
{
	NamedEntry* FUN_1417311a0(const BSFixedString& a_name, const NamedValue& a_source);

	BSFixedString name;  // 00
	NamedValue value;    // 08
};

NamedEntry* NamedEntry::FUN_1417311a0(const BSFixedString& a_name, const NamedValue& a_source)
{
	name.FUN_141b41d70(a_name);
	value.Copy(a_source);
	return this;
}
}   // namespace f4m_1417311a0

// @f4 0x1417311e0
namespace f4m_1417311e0 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther);

    const char* pData;
};

struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

namespace BShkbUtils
{
// Saved direct-at modifier state, copied as a plain 0x88-byte value.
struct SavedDirectAtModifierData
{
    NiPoint4 kTargetPosition;
    NiPoint4 kSourcePosition;
    NiPoint4 kUpAxis;
    NiPoint4 kForwardAxis;
    NiPoint4 kRightAxis;
    NiPoint4 kCurrentHeadDirection;
    NiPoint4 kCurrentEyeDirection;
    NiPoint4 kSmoothedTarget;
    uint32_t uiTargetHandle;
    float fGain;
};
}

template <class T1, class T2>
struct BSTTuple
{
    T1 First;
    T2 Second;

    BSTTuple(const BSTTuple& arOtherPair);
};

// src: PC_PDB_2019 0x1417311e0
template <>
BSTTuple<BSFixedString, BShkbUtils::SavedDirectAtModifierData>::BSTTuple(const BSTTuple& arOtherPair)
    : First(arOtherPair.First), Second(arOtherPair.Second)
{
}
}   // namespace f4m_1417311e0

// @f4 0x141731290
namespace f4m_141731290 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& arString);
	~BSFixedString();

	void* pData;
};

namespace BShkbUtils
{
	struct SavedHavokVectorData
	{
		float fData[4];
	};

	struct SavedHavokQsTransformData
	{
		SavedHavokVectorData Translation;
		SavedHavokVectorData Rotation;
		SavedHavokVectorData Scale;
	};

	struct SavedDirectAtModifierData
	{
		bool bFirstModify;
		float fHeadingOffset;
		float fPitchOffset;
		bool bUseSourceBonePoseCapture;
		float fSourceBonePoseGain;
		SavedHavokQsTransformData SourceBonePoseCapture;
		SavedHavokQsTransformData SourceBonePose;
		SavedHavokVectorData SourceBoneDirWS;
		bool SnapToTarget;
	};
}

template <class T1, class T2>
class BSTTuple
{
public:
	BSTTuple(const T1& arFirst, const T2& arSecond);

	T1 First;
	T2 Second;
};

// src: PC_PDB_2019 0x141731290
template <class T1, class T2>
BSTTuple<T1, T2>::BSTTuple(const T1& arFirst, const T2& arSecond) :
	First(arFirst),
	Second(arSecond)
{
}

template class BSTTuple<BSFixedString, BShkbUtils::SavedDirectAtModifierData>;
}   // namespace f4m_141731290

// @f4 0x141731350
namespace f4m_141731350 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_141731350(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_141731350

// @f4 0x141731380
namespace f4m_141731380 {
uint64_t FUN_141b41d70();
uint64_t FUN_14162fbb0(uint64_t, uint64_t);

uint64_t FUN_141731380(uint64_t arg1, uint64_t arg2)
{
    FUN_141b41d70();
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value2));
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg2 + 0x9);
    *reinterpret_cast<uint8_t*>(arg1 + 0x9) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>(arg2 + 0xa);
    *reinterpret_cast<uint8_t*>(arg1 + 0xa) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value8;
    const uint8_t value10 = *reinterpret_cast<const uint8_t*>(arg2 + 0x10);
    *reinterpret_cast<uint8_t*>(arg1 + 0x10) = static_cast<uint8_t>(static_cast<uint32_t>(value10));
    FUN_14162fbb0(arg1 + 0x18, arg2 + 0x18);
    FUN_14162fbb0(arg1 + 0x38, arg2 + 0x38);
    return arg1;
}
}   // namespace f4m_141731380

// @f4 0x1417313e0
namespace f4m_1417313e0 {
extern "C" void FUN_141b41d70(void* self);
extern "C" void FUN_14162fbb0(void* dst, void* src);

struct Cls_1417313e0 {
    uint8_t unk00[8];
    uint8_t b08;
    uint8_t b09;
    uint8_t b0a;
    uint8_t pad0b;
    uint32_t d0c;
    uint8_t b10;
    uint8_t unk_field_1[7];
    uint8_t unk18[0x20];
    uint8_t unk38[0x20];
};

struct Src_1417313e0 {
    uint8_t b00;
    uint8_t b01;
    uint8_t b02;
    uint8_t pad03;
    uint32_t d04;
    uint8_t b08;
    uint8_t unk_field_2[7];
    uint8_t unk10[0x20];
    uint8_t unk30[0x20];
};

extern "C" Cls_1417313e0* FUN_1417313e0(Cls_1417313e0* self, void* a2, Src_1417313e0* src)
{
    FUN_141b41d70(self);
    self->b08 = src->b00;
    self->b09 = src->b01;
    self->b0a = src->b02;
    self->d0c = src->d04;
    self->b10 = src->b08;
    FUN_14162fbb0(self->unk18, src->unk10);
    FUN_14162fbb0(self->unk38, src->unk30);
    return self;
}
}   // namespace f4m_1417313e0

// @f4 0x141731440
namespace f4m_141731440 {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    void* pData;
};

namespace BShkbUtils {
struct SavedManualSelectorGeneratorData
{
    BSFixedString CurrentGeneratorName;
    short CurrentGeneratorIndex;
    uint16_t ActiveTransitionInfoArrayIndex;
    uint16_t NumActiveTransitions;
};
}

template <class T, class U>
struct BSTTuple
{
    BSTTuple(const T& arFirst, const U& arSecond);
    T First;
    U Second;
};

// src: PC_PDB_2019 0x141731440
BSTTuple<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData>::BSTTuple(
    const BSFixedString& arFirst,
    const BShkbUtils::SavedManualSelectorGeneratorData& arSecond)
    : First(arFirst), Second(arSecond)
{
}
}   // namespace f4m_141731440

// @f4 0x1417314a0
namespace f4m_1417314a0 {
// src: PDB 1.10.155
struct SavedPoseMatchingGenData
{
    int iCurrentMatch;
    int iBestMatch;
    float fTimeSinceBetterMatch;
    float fError;
    __int16 sMode;
    bool bResetCurrentMatchLocalTime;
};

// src: PDB 1.10.155
struct BSTTuple_BSFixedString_SavedPoseMatchingGenData
{
    BSFixedString First;
    SavedPoseMatchingGenData Second;
};

// src: PDB 1.10.155 (BSFixedString::BSFixedString(const BSFixedString&))
void FUN_141b41d70(BSFixedString* apThis, const BSFixedString* apOther);

typedef BSTTuple_BSFixedString_SavedPoseMatchingGenData Tuple;

Tuple* FUN_1417314a0(Tuple* apThis, const Tuple* apOtherPair)
{
    FUN_141b41d70(&apThis->First, &apOtherPair->First);
    apThis->Second = apOtherPair->Second;
    return apThis;
}
}   // namespace f4m_1417314a0

// @f4 0x1417314f0
namespace f4m_1417314f0 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_141631770 {
    void* data;
};

struct Struct_141631770 {
    BSFixedString_141631770 name;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" Struct_141631770* FUN_1417314f0(Struct_141631770* self, const BSFixedString_141631770* name, const uint32_t* src)
{
    FUN_141b41d70(&self->name, name);
    self->unk08 = src[0];
    self->unk0c = src[1];
    self->unk10 = src[2];
    self->unk14 = src[3];
    self->unk18 = src[4];
    return self;
}
}   // namespace f4m_1417314f0

// @f4 0x141731530
namespace f4m_141731530 {
// The engine's pooled string.  src: RTTI
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    const char* data;
};

namespace BShkbUtils {
struct SavedStateMachineData {
    BSFixedString Name;
    void* pData;
    uint32_t uiValue;
    uint16_t usA;
    uint16_t usB;
    uint16_t usC;
    uint16_t usD;
};
}

template <class A, class B>
struct BSTTuple {
    A First;
    B Second;
    BSTTuple(const BSTTuple& arOtherPair);
};

// src: PC_PDB_2019 0x141731530
template <class A, class B>
BSTTuple<A, B>::BSTTuple(const BSTTuple& arOtherPair) : First(arOtherPair.First), Second(arOtherPair.Second) {}

template BSTTuple<BSFixedString, BShkbUtils::SavedStateMachineData>::BSTTuple(const BSTTuple&);
}   // namespace f4m_141731530

// @f4 0x1417315a0
namespace f4m_1417315a0 {
// The engine's pooled string.  src: RTTI
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    const char* data;
};

namespace BShkbUtils {
struct SavedStateMachineData {
    BSFixedString Name;
    void* pData;
    uint32_t uiValue;
    uint16_t usA;
    uint16_t usB;
    uint16_t usC;
    uint16_t usD;
};
}

template <class A, class B>
struct BSTTuple {
    A First;
    B Second;
    BSTTuple(const A& arFirst, const B& arSecond);
};

// src: PC_PDB_2019 0x1417315a0
template <class A, class B>
BSTTuple<A, B>::BSTTuple(const A& arFirst, const B& arSecond) : First(arFirst), Second(arSecond) {}

template BSTTuple<BSFixedString, BShkbUtils::SavedStateMachineData>::BSTTuple(const BSFixedString&, const BShkbUtils::SavedStateMachineData&);
}   // namespace f4m_1417315a0

// @f4 0x141731610
namespace f4m_141731610 {
struct Object_141731610 {
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    void FUN_141b41d70(Object_141731610*);
    Object_141731610* FUN_141731610(Object_141731610*);
};
Object_141731610* Object_141731610::FUN_141731610(Object_141731610* other) {
    FUN_141b41d70(other);
    unk08 = other->unk08;
    unk0c = other->unk0c;
    unk10 = other->unk10;
    unk14 = other->unk14;
    unk18 = other->unk18;
    unk1c = other->unk1c;
    unk20 = other->unk20;
    unk24 = other->unk24;
    unk28 = other->unk28;
    unk2c = other->unk2c;
    unk30 = other->unk30;
    unk34 = other->unk34;
    unk38 = other->unk38;
    unk3c = other->unk3c;
    unk40 = other->unk40;
    unk44 = other->unk44;
    unk48 = other->unk48;
    unk4c = other->unk4c;
    unk50 = other->unk50;
    unk54 = other->unk54;
    unk58 = other->unk58;
    unk5c = other->unk5c;
    unk60 = other->unk60;
    unk64 = other->unk64;
    unk68 = other->unk68;
    unk6c = other->unk6c;
    return this;
}
}   // namespace f4m_141731610

// @f4 0x1417316d0
namespace f4m_1417316d0 {
struct Source_1417316d0 {
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
};
struct Object_1417316d0 {
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    void FUN_141b41d70(void*);
    Object_1417316d0* FUN_1417316d0(void*, Source_1417316d0*);
};
Object_1417316d0* Object_1417316d0::FUN_1417316d0(void* base, Source_1417316d0* source) {
    FUN_141b41d70(base);
    unk08 = source->unk00;
    unk0c = source->unk04;
    unk10 = source->unk08;
    unk14 = source->unk0c;
    unk18 = source->unk10;
    unk1c = source->unk14;
    unk20 = source->unk18;
    unk24 = source->unk1c;
    unk28 = source->unk20;
    unk2c = source->unk24;
    unk30 = source->unk28;
    unk34 = source->unk2c;
    unk38 = source->unk30;
    unk3c = source->unk34;
    unk40 = source->unk38;
    unk44 = source->unk3c;
    unk48 = source->unk40;
    unk4c = source->unk44;
    unk50 = source->unk48;
    unk54 = source->unk4c;
    unk58 = source->unk50;
    unk5c = source->unk54;
    unk60 = source->unk58;
    unk64 = source->unk5c;
    unk68 = source->unk60;
    unk6c = source->unk64;
    return this;
}
}   // namespace f4m_1417316d0

// @f4 0x141731810
namespace f4m_141731810 {
uint64_t FUN_141b41d70();

uint64_t FUN_141731810(uint64_t arg1, uint64_t arg2, float arg3)
{
    FUN_141b41d70();
    *reinterpret_cast<float*>(arg1 + 0x8) = arg3;
    return arg1;
}
}   // namespace f4m_141731810

// @f4 0x141731a30
namespace f4m_141731a30 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);

uint64_t FUN_141731a30(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    FUN_141b41d70((arg1 + 8), (arg2 + 8));
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value4;
    FUN_141b41d70(arg1 + 0x18, arg2 + 0x18);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value7;
    FUN_141b41d70(arg1 + 0x28, arg2 + 0x28);
    FUN_141b41d70(arg1 + 0x30, arg2 + 0x30);
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = value11;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(arg2 + 0x3c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = value13;
    const uint16_t value15 = *reinterpret_cast<const uint16_t*>(arg2 + 0x40);
    *reinterpret_cast<uint16_t*>(arg1 + 0x40) = static_cast<uint16_t>(static_cast<uint32_t>(value15));
    const uint16_t value17 = *reinterpret_cast<const uint16_t*>(arg2 + 0x42);
    *reinterpret_cast<uint16_t*>(arg1 + 0x42) = static_cast<uint16_t>(static_cast<uint32_t>(value17));
    const uint16_t value19 = *reinterpret_cast<const uint16_t*>(arg2 + 0x44);
    *reinterpret_cast<uint16_t*>(arg1 + 0x44) = static_cast<uint16_t>(static_cast<uint32_t>(value19));
    const uint8_t value21 = *reinterpret_cast<const uint8_t*>(arg2 + 0x46);
    *reinterpret_cast<uint8_t*>(arg1 + 0x46) = static_cast<uint8_t>(static_cast<uint32_t>(value21));
    const uint8_t value23 = *reinterpret_cast<const uint8_t*>(arg2 + 0x47);
    *reinterpret_cast<uint8_t*>(arg1 + 0x47) = static_cast<uint8_t>(static_cast<uint32_t>(value23));
    return arg1;
}
}   // namespace f4m_141731a30

// @f4 0x141731ad0
namespace f4m_141731ad0 {
// FUN_141731ad0: constructor-style initializer that copies nine arguments into
// a fixed object layout. The three array blocks are copied with memcpy_s.
struct FUN_141731ad0 {
    char flag;
    float first;
    float second;
    char mode;
    float third;
    char blockA[0x30];
    char blockB[0x30];
    char blockC[0x10];
    char tail;

    FUN_141731ad0(char aFlag, float aFirst, float aSecond,
                  char aMode, float aThird,
                  const void* aBlockA, const void* aBlockB,
                  const void* aBlockC, char aTail);
};

FUN_141731ad0::FUN_141731ad0(char aFlag, float aFirst, float aSecond,
                             char aMode, float aThird,
                             const void* aBlockA, const void* aBlockB,
                             const void* aBlockC, char aTail)
{
    flag = aFlag;
    first = aFirst;
    second = aSecond;
    mode = aMode;
    third = aThird;
    memcpy_s(blockA, 0x30, aBlockA, 0x30);
    memcpy_s(blockB, 0x30, aBlockB, 0x30);
    memcpy_s(blockC, 0x10, aBlockC, 0x10);
    tail = aTail;
}
}   // namespace f4m_141731ad0

// @f4 0x141731b60
namespace f4m_141731b60 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 48-byte value block
struct Block_141731b60 {
    char data[48];
};

// src: CRT import (memcpy_s); copies the block (a copy constructor) and returns the destination. Name unknown.
Block_141731b60* FUN_141731b60(Block_141731b60* destination, const Block_141731b60* source)
{
    memcpy_s(destination, 48, source, 48);
    return destination;
}
}   // namespace f4m_141731b60

// @f4 0x141731b90
namespace f4m_141731b90 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 16-byte value block
struct Block_141731b90 {
    char data[16];
};

// src: CRT import (memcpy_s); copies the block (a copy constructor) and returns the destination. Name unknown.
Block_141731b90* FUN_141731b90(Block_141731b90* destination, const Block_141731b90* source)
{
    memcpy_s(destination, 16, source, 16);
    return destination;
}
}   // namespace f4m_141731b90

// @f4 0x141731bc0
namespace f4m_141731bc0 {
// A 16-byte value copied byte for byte (a copy assignment written through memcpy_s).
struct Block16
{
	unsigned int m_word00;
	unsigned int m_word04;
	unsigned int m_word08;
	unsigned int m_word0C;

	Block16* FUN_141731bc0(const Block16* a_source);
};

Block16* Block16::FUN_141731bc0(const Block16* a_source)
{
	memcpy_s(this, sizeof(Block16), a_source, sizeof(Block16));
	return this;
}
}   // namespace f4m_141731bc0

// @f4 0x141731bf0
namespace f4m_141731bf0 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);

uint64_t FUN_141731bf0(uint64_t arg1, uint64_t arg2)
{
    FUN_141b41d70(arg1, arg2);
    FUN_141b41d70(arg1 + 0x8, arg2 + 0x8);
    const uint8_t value341 = *reinterpret_cast<const uint8_t*>(arg2 + 0x10);
    *reinterpret_cast<uint8_t*>(arg1 + 0x10) = static_cast<uint8_t>(static_cast<uint32_t>(value341));
    const uint8_t value411 = *reinterpret_cast<const uint8_t*>(arg2 + 0x11);
    *reinterpret_cast<uint8_t*>(arg1 + 0x11) = static_cast<uint8_t>(static_cast<uint32_t>(value411));
    const uint8_t value481 = *reinterpret_cast<const uint8_t*>(arg2 + 0x12);
    *reinterpret_cast<uint8_t*>(arg1 + 0x12) = static_cast<uint8_t>(static_cast<uint32_t>(value481));
    return arg1;
}
}   // namespace f4m_141731bf0

// @f4 0x141731c40
namespace f4m_141731c40 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct Cls_141731c40 {
    void* unk00;
    float unk08;
    uint8_t unk0c;
};

extern "C" Cls_141731c40* FUN_141731c40(Cls_141731c40* self, const void* src, float value, uint8_t flag)
{
    FUN_141b41d70(self, src);
    self->unk0c = flag;
    self->unk08 = value;
    return self;
}
}   // namespace f4m_141731c40

// @f4 0x141731c90
namespace f4m_141731c90 {
struct Object;

struct Member10_Object
{
	char data[0x10];
};

struct Member2c_Object
{
	char data[0x30];
};

struct Member5c_Object
{
	char data[0x30];
};

struct Member94_Object
{
	char data[0x30];
};

struct Memberc4_Object
{
	char data[0x30];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	float f20;
	float f24;
	float f28;
	Member2c_Object k2c;
	Member5c_Object k5c;
	float f8c;
	float f90;
	Member94_Object k94;
	Memberc4_Object kc4;
	float ff4;
	float ff8;
};

extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

Object* FUN_141731c90(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, float afArg3, float afArg4, float afArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7, float afArg8, float afArg9, unsigned __int64 auiArg10, unsigned __int64 auiArg11, float afArg12, float afArg13)
{
	memcpy_s(apThis, 0x10, (const void*)auiArg1, 0x10);
	memcpy_s(&apThis->k10, 0x10, (const void*)auiArg2, 0x10);
	apThis->f20 = afArg3;
	apThis->f24 = afArg4;
	apThis->f28 = afArg5;
	memcpy_s(&apThis->k2c, 0x30, (const void*)auiArg6, 0x30);
	memcpy_s(&apThis->k5c, 0x30, (const void*)auiArg7, 0x30);
	apThis->f8c = afArg8;
	apThis->f90 = afArg9;
	memcpy_s(&apThis->k94, 0x30, (const void*)auiArg10, 0x30);
	memcpy_s(&apThis->kc4, 0x30, (const void*)auiArg11, 0x30);
	apThis->ff4 = afArg12;
	apThis->ff8 = afArg13;
	return apThis;
}
}   // namespace f4m_141731c90

// @f4 0x141731db0
namespace f4m_141731db0 {
struct Sub_141731db0 { char data[0x20]; };

struct Obj_141731db0
{
    uint8_t a;          // 0x00
    uint8_t b;          // 0x01
    uint8_t c;          // 0x02
    char pad03;
    float f;            // 0x04
    uint8_t d;          // 0x08
    char pad09[7];
    Sub_141731db0 s1;   // 0x10
    Sub_141731db0 s2;   // 0x30
};

void FUN_14162fbb0(Sub_141731db0* self, void* arg) throw();

Obj_141731db0* FUN_141731db0(Obj_141731db0* self, uint8_t a, uint8_t b, uint8_t c, float f, uint8_t d, void* p1, void* p2)
{
    self->a = a;
    self->b = b;
    self->f = f;
    self->d = d;
    self->c = c;
    FUN_14162fbb0(&self->s1, p1);
    FUN_14162fbb0(&self->s2, p2);
    return self;
}
}   // namespace f4m_141731db0

// @f4 0x141731e00
namespace f4m_141731e00 {
// src: PC_PDB_2019 0x141731e00 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class BSFixedString
{
public:
    BSFixedString(BSFixedString const&);
    ~BSFixedString();

    uint8_t data[0x8];
};

namespace BShkbUtils {
class SavedManualSelectorGeneratorData
{
public:
    SavedManualSelectorGeneratorData(BSFixedString const&, short, unsigned int, unsigned int);

    BSFixedString CurrentGeneratorName;   // 00
    short CurrentGeneratorIndex;   // 08
    unsigned short ActiveTransitionInfoArrayIndex;   // 0A
    unsigned short NumActiveTransitions;   // 0C
};
}


BShkbUtils::SavedManualSelectorGeneratorData::SavedManualSelectorGeneratorData(BSFixedString const& arCurrentGeneratorName, short aCurrentGeneratorIndex, unsigned int aActiveTransitionInfoArrayIndex, unsigned int aNumActiveTransitions)
    : CurrentGeneratorName(arCurrentGeneratorName), CurrentGeneratorIndex((short)aCurrentGeneratorIndex), ActiveTransitionInfoArrayIndex((unsigned short)aActiveTransitionInfoArrayIndex), NumActiveTransitions((unsigned short)aNumActiveTransitions)
{
}
}   // namespace f4m_141731e00

// @f4 0x141731ec0
namespace f4m_141731ec0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void FUN_141731ec0(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141731ec0

// @f4 0x141731f40
namespace f4m_141731f40 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_141731f40(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace f4m_141731f40

// @f4 0x141731f80
namespace f4m_141731f80 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141731f80(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141731f80
