// src/f4staging/f4blk_140600000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14060c050
namespace f4m_14060c050 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_14060c050(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_14060c050

// @f4 0x14060c080
namespace f4m_14060c080 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_14060c080(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_14060c080

// @f4 0x14060c0f0
namespace f4m_14060c0f0 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_14060c0f0(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_14060c0f0(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_14060c0f0

// @f4 0x14060c130
namespace f4m_14060c130 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_14060c130(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_14060c130(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_14060c130

// @f4 0x14060c270
namespace f4m_14060c270 {
class TESForm;
class TESRace;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESRace, 17>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(17, this);
}
}   // namespace f4m_14060c270

// @f4 0x14060c320
namespace f4m_14060c320 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);

uint64_t FUN_14060c320(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    FUN_141b41d70((arg1 + 8), arg3);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value3 == 0) {
        return arg1;
    }
    *reinterpret_cast<uint8_t*>(value3) = 0;
    return arg1;
}
}   // namespace f4m_14060c320

// @f4 0x14060c350
namespace f4m_14060c350 {
extern char DAT_142cbc038;

struct VtableObject {
    void* vtable;
};

void FUN_14015fd20(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_14060c350(VtableObject* object)
{
    FUN_14015fd20(object);
    object->vtable = &DAT_142cbc038;
    return object;
}
}   // namespace f4m_14060c350

// @f4 0x14060c380
namespace f4m_14060c380 {
extern char DAT_142cbbfd8;

struct VtableObject {
    void* vtable;
};

void FUN_14015fd20(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_14060c380(VtableObject* object)
{
    FUN_14015fd20(object);
    object->vtable = &DAT_142cbbfd8;
    return object;
}
}   // namespace f4m_14060c380

// @f4 0x14060c420
namespace f4m_14060c420 {
void FUN_141b41d70(void*, void*);

void* FUN_14060c420(void* apArg1, void* apArg2, void* apArg3)
{
    *reinterpret_cast<void**>(apArg1) = apArg2;
    void* temp = apArg1;
    apArg1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    apArg2 = apArg3;
    FUN_141b41d70(apArg1, apArg2);
    return temp;
}
}   // namespace f4m_14060c420

// @f4 0x14060c450
namespace f4m_14060c450 {
struct Object;

struct Member60_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	float f50;
	float f54;
	float f58;
	char pad5c[0x4];
	Member60_Object k60;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void FUN_141b41ca0(void*, float);

Object* FUN_14060c450(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->f50 = DAT_145c08da0;
	float v0 = DAT_145c08da4;
	apThis->f54 = v0;
	float v1 = DAT_145c08da8;
	apThis->f58 = v1;
	FUN_141b41ca0(&apThis->k60, v0);
	return apThis;
}
}   // namespace f4m_14060c450

// @f4 0x14060c4c0
namespace f4m_14060c4c0 {
// The transform the regions default to and the empty scatter-table sentinel, as the executable names them.
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern unsigned char DAT_14371607c[];

// The engine constructors this one calls, by the placeholders the symbol map resolves.
extern "C" void FUN_1401b2cf0(void* string);                       // BGSLocalizedString::BGSLocalizedString
extern "C" void FUN_141b41ca0(void* string);                       // BSFixedString::BSFixedString
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
extern "C" void FUN_141b10d00(BSTArrayBase* base);                 // BSTArrayBase::BSTArrayBase

namespace BGSCharacterTint {
    // BGSCharacterTint::EntrySlot
    enum EntrySlot {
        kEntrySlot_Invalid = 0x1a
    };
}

namespace BGSHeadPart {
    // BGSHeadPart::HeadPartType
    enum HeadPartType {
        kHeadPartType_Invalid = 0xa
    };
}

// The engine's interned string handle (PC_PDB_2019: 8 bytes).
class BSFixedString {
public:
    BSFixedString()
    {
        FUN_141b41ca0(this);
    }

    void* pData;              // 0x0
};

// A localized string: an interned string handle, set up by the engine's own constructor.
class BGSLocalizedString {
public:
    BGSLocalizedString()
    {
        FUN_1401b2cf0(this);
    }

    void* pData;              // 0x0
};

namespace BGSCharacterMorph {

// A bone region's default transform: three rows of the region's default axes and its scale.
class Transform {
public:
    Transform()
    {
        fRotation[0] = DAT_145c08da0;
        fRotation[1] = DAT_145c08da4;
        fRotation[2] = DAT_145c08da8;
        fRotation[3] = DAT_145c08da0;
        fRotation[4] = DAT_145c08da4;
        fRotation[5] = DAT_145c08da8;
        fRotation[6] = DAT_145c08da0;
        fRotation[7] = DAT_145c08da4;
        fRotation[8] = DAT_145c08da8;
    }

    float fRotation[9];       // 0x00
    float fScale;             // 0x24
};

// A bone's morph range table in the state a fresh region starts in: no entries, no free slots, no
// sentinel chain, and the engine's empty sentinel entry.
class BoneMinMaxMap {
public:
    BoneMinMaxMap()
        : pEmpty(DAT_14371607c)
        , uiCapacity(0)
        , uiScatterHash(0)
        , uiFreeCount(0)
        , pSentinel(0)
    {
    }

    void* pEntries;           // 0x00
    uint32_t uiSize;          // 0x08
    uint32_t uiCapacity;      // 0x0c
    uint32_t uiScatterHash;   // 0x10
    uint32_t uiFreeCount;     // 0x14
    const void* pEmpty;       // 0x18
    void* pTable;             // 0x20
    void* pSentinel;          // 0x28
};

// BSTArray<unsigned int, BSTArrayHeapAllocator>: an empty heap block and an empty element count.
class MorphSlidersArray {
public:
    MorphSlidersArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10
};

// A bone region of the character morph system: the transform its bones default to, its two names, the
// tint slot and head part it is attached to, its bone ranges, the morph sliders it drives and its ID.
class FacialBoneRegion {
public:
    FacialBoneRegion(unsigned int auiID);

    Transform DefaultTransform;                          // 0x00
    BGSLocalizedString Name;                             // 0x28
    BSFixedString cAssociatedMorphGroupName;             // 0x30
    BGSCharacterTint::EntrySlot AssociatedTintSlot;      // 0x38
    BGSHeadPart::HeadPartType eAssociatedHeadPartType;   // 0x3c
    BoneMinMaxMap BoneMinMaxMap;                         // 0x40
    MorphSlidersArray AssociatedMorphSlidersA;           // 0x70
    const uint32_t uiID;                                 // 0x88
};

// src: PC_PDB_2019 0x14060c4c0
FacialBoneRegion::FacialBoneRegion(unsigned int auiID)
    : AssociatedTintSlot(BGSCharacterTint::kEntrySlot_Invalid)
    , eAssociatedHeadPartType(BGSHeadPart::kHeadPartType_Invalid)
    , uiID(auiID)
{
}

}
}   // namespace f4m_14060c4c0

// @f4 0x14060c5b0
namespace f4m_14060c5b0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_14060c5b0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_14060c5b0() throw() {}
};

struct BSFixedString_14060c5b0
{
    const char* data;
};
void FUN_141b41ca0(BSFixedString_14060c5b0* self) throw();

struct FixedStringDefault_14060c5b0 : BSFixedString_14060c5b0
{
    FixedStringDefault_14060c5b0() throw() { FUN_141b41ca0(this); }
};

struct Record_14060c5b0
{
    Record_14060c5b0() throw();

    FixedStringDefault_14060c5b0 name;      // 0x00
    BSTArray_14060c5b0<void*> first;        // 0x08
    BSTArray_14060c5b0<void*> second;       // 0x20
    uint16_t id;                            // 0x38
};

Record_14060c5b0::Record_14060c5b0() throw()
{
    id = 0xffff;
}
}   // namespace f4m_14060c5b0

// @f4 0x14060c600
namespace f4m_14060c600 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14060c600(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14060c600

// @f4 0x14060c630
namespace f4m_14060c630 {
struct LoadedSubGraphData;
struct Object2;
struct Object3;

struct LoadedSubGraphData
{
    void* m0;
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
    uint8_t pad19[0x7];
    uint8_t pad21[0x1f];
    unsigned char m20;
    unsigned char m40;
    uint8_t pad41[0x7];
    unsigned char m48;
    uint8_t pad49[0x7];
    unsigned char m50;
    uint8_t pad51[0x7];
    void* m58;
    void* m60;
    void* m68;
    void* m70;
    void* m78;
    int m80;
    void* FUN_14060c630();
};

struct Object2
{
    void* m0;
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object3
{
    void* m0;
};

struct StackObj20
{
    void* __restrict m0;
    void* m8;
};

extern int DAT_143715f60;
extern unsigned char DAT_142c49db8[];
void FUN_14060ec60(void*);
void FUN_141b10d00(void*) throw();
void FUN_141b10d50(void*, void*, int, int32_t);
void FUN_141b13830(void*);
void FUN_141b41ca0(void*);

void* LoadedSubGraphData::FUN_14060c630()
{
    StackObj20 tmp;
    uint32_t value = DAT_143715f60;
    void* zero = 0;
    this->m0 = zero;
    this->m8 = zero;
    this->m10 = 0;
    FUN_141b10d00((uint8_t*)this + 0x18);
    tmp.m0 = DAT_142c49db8;
    tmp.m8 = this;
    auto t1 = (uint8_t*)this;
    FUN_141b10d50(t1 + 0x18, &tmp, value, 8);
    int value2 = DAT_143715f60;
    Object2* sub;
    sub = (Object2*)(0x20 + (uint8_t*)this);
    sub->m0 = zero;
    sub->m8 = zero;
    sub->m10 = 0;
    FUN_141b10d00((uint8_t*)sub + 0x18);
    tmp.m0 = DAT_142c49db8;
    tmp.m8 = sub;
    auto t3 = (uint8_t*)sub;
    FUN_141b10d50(t3 + 0x18, &tmp, value2, 8);
    auto t4 = (uint8_t*)this;
    FUN_141b41ca0((t4) + 0x40);
    auto t2 = (uint8_t*)this;
    FUN_141b13830(t2 + 0x48);
    Object3* __restrict sub2 = (Object3*)(0x50 + (uint8_t*)this);
    void* rcxValue = this;
    this->m60 = zero;
    this->m68 = zero;
    this->m70 = zero;
    sub2->m0 = zero;
    this->m58 = sub2;
    this->m78 = zero;
    this->m80 = 0;
    FUN_14060ec60(rcxValue);
    return this;
}
}   // namespace f4m_14060c630

// @f4 0x14060c790
namespace f4m_14060c790 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);

struct Cls_14060c790 {
    uint64_t unk00;
    uint8_t unk08[0x70];
};

extern "C" Cls_14060c790* FUN_14060c790(Cls_14060c790* self)
{
    self->unk00 = 0;
    uint32_t* p = reinterpret_cast<uint32_t*>(self->unk08);
    for (int i = 0; i < 0x1C; ++i) {
        p[i] = 0;
    }
    FUN_142936d38(self->unk08, 0, 0x70);
    return self;
}
}   // namespace f4m_14060c790

// @f4 0x14060c820
namespace f4m_14060c820 {
extern "C" void FUN_141b42770(void* self, void* other);
extern "C" void FUN_141b41d70(void* self, const void* other);

struct Cls_14060c820 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint16_t unk1a;
    uint32_t unk1c;
};

extern "C" Cls_14060c820* FUN_14060c820(Cls_14060c820* self, Cls_14060c820* other)
{
    FUN_141b42770(self, other);
    FUN_141b41d70(&self->unk08, &other->unk08);
    self->unk10 = other->unk10;
    self->unk18 = other->unk18;
    self->unk1c = other->unk1c;
    return self;
}
}   // namespace f4m_14060c820

// @f4 0x14060c870
namespace f4m_14060c870 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 u10;
	unsigned char u18;
	char pad19[0x3];
	unsigned int u1c;
};

void FUN_1401b2cf0();
void FUN_141b41ca0(void*);

Object* FUN_14060c870(Object* apThis, unsigned int auiArg1)
{
	FUN_1401b2cf0();
	FUN_141b41ca0(&apThis->k8);
	apThis->u1c = (unsigned int)auiArg1;
	apThis->u10 = 0;
	apThis->u18 = 1;
	return apThis;
}
}   // namespace f4m_14060c870

// @f4 0x14060c8c0
namespace f4m_14060c8c0 {
extern "C" void FUN_141b41ca0(void* self);

struct Cls_14060c8c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" Cls_14060c8c0* FUN_14060c8c0(Cls_14060c8c0* self, uint32_t value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    int i = 1;
    do {
        FUN_141b41ca0(p);
        p += 8;
        --i;
    } while (i >= 0);
    self->unk10 = value;
    return self;
}
}   // namespace f4m_14060c8c0

// @f4 0x14060c910
namespace f4m_14060c910 {
extern "C" void __fastcall FUN_141b114b0(void* arr);
extern "C" void __fastcall FUN_141b10fc0(void* base);

extern "C" void __fastcall FUN_141b41e60(void* p);

struct _14060c910_Elem {
    uint8_t pad0[0x18];
    void* name;
    uint8_t tail[0x8];
};

struct _14060c910_Arr {
    uint64_t pad0;
    _14060c910_Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void _14060c910_Arr::Clear() {
    _14060c910_Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            FUN_141b41e60(&p[i].name);
        }
        FUN_141b114b0(this);
        size = 0;
    }
    FUN_141b10fc0(&size);
}
}   // namespace f4m_14060c910

// @f4 0x14060c970
namespace f4m_14060c970 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_14060c970(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_14060c970

// @f4 0x14060c9b0
namespace f4m_14060c9b0 {
struct BGSColorForm;  // BGSColorForm
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSColorForm*, BSTArrayHeapAllocator>
struct BGSColorFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14060c9b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSColorFormPtrArray::FUN_14060c9b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14060c9b0

// @f4 0x14060c9f0
namespace f4m_14060c9f0 {
struct BGSTextureSet;  // BGSTextureSet
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>
struct BGSTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14060c9f0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSTextureSetPtrArray::FUN_14060c9f0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14060c9f0

// @f4 0x14060ca30
namespace f4m_14060ca30 {
struct BGSCharacterMorph_FacialBoneRegion;  // BGSCharacterMorph::FacialBoneRegion
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterMorph::FacialBoneRegion*, BSTArrayHeapAllocator>
struct BGSCharacterMorph_FacialBoneRegionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14060ca30();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterMorph_FacialBoneRegionPtrArray::FUN_14060ca30()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14060ca30

// @f4 0x14060ca70
namespace f4m_14060ca70 {
struct TESNPC;  // TESNPC
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESNPC*, BSTArrayHeapAllocator>
struct TESNPCPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14060ca70();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESNPCPtrArray::FUN_14060ca70()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14060ca70

// @f4 0x14060cab0
namespace f4m_14060cab0 {
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

// The array's heap block, ended by the engine's destructor for it.
struct HeapBlock : BSTArrayHeapAllocator {
    ~HeapBlock() throw() { FUN_141b11250(this); }
};

// The array's element count, ended by the engine's destructor for it.
struct ElementCount : BSTArrayBase {
    ~ElementCount() throw() { FUN_141b10fc0(this); }
};

struct ItemPart;
void FUN_1416afed0(ItemPart* part) throw();

// The part of an element that needs ending; 36 bytes.
struct ItemPart {
    ~ItemPart() throw() { FUN_1416afed0(this); }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
};

// A 40-byte element: a number and the part after it.
struct Item {
    uint32_t unk00;
    ItemPart part;
};

// An array of the elements, laid out as the engine's dynamic array.
struct ItemArray : HeapBlock, ElementCount {
    ~ItemArray() throw();

    // Ends a run of elements.
    static void Destroy(Item* items, uint32_t count) throw()
    {
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~Item();
        }
    }
};

// Ends the elements and frees the storage, then ends the count and the heap block.
ItemArray::~ItemArray() throw()
{
    if (data) {
        Destroy(static_cast<Item*>(data), size);
        Deallocate();
        size = 0;
    }
}
}   // namespace f4m_14060cab0

// @f4 0x14060cb20
namespace f4m_14060cb20 {
// The engine's pooled string handle.  src: PC_PDB_2019 (class name)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// An element of the array; its fields are not identified yet.
struct EquipSlotData
{
    uint64_t unk00;
    BSFixedString unk08;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x14060cb20
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}

template BSTArray<EquipSlotData, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_14060cb20

// @f4 0x14060cb90
namespace f4m_14060cb90 {
extern "C" void __fastcall FUN_141b114b0(void* arr);
extern "C" void __fastcall FUN_141b10fc0(void* base);

extern "C" void __fastcall FUN_141b41e60(void* p);

struct _14060cb90_Elem {
    uint8_t pad0[0x18];
    void* name;
    uint8_t tail[0x8];
};

struct _14060cb90_Arr {
    uint64_t pad0;
    _14060cb90_Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void _14060cb90_Arr::Clear() {
    _14060cb90_Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            FUN_141b41e60(&p[i].name);
        }
        FUN_141b114b0(this);
        size = 0;
    }
    FUN_141b10fc0(&size);
}
}   // namespace f4m_14060cb90

// @f4 0x14060cbf0
namespace f4m_14060cbf0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_14060cbf0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_14060cbf0

// @f4 0x14060cc30
namespace f4m_14060cc30 {
void FUN_141b41e60(uint64_t);
void FUN_141b427e0(uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_14060cc30(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_141b41e60((uint64_t)(value1 + 8));
        FUN_141b427e0((uint64_t)(value1));
        value1 = value1 + 0x20;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_14060cc30

// @f4 0x14060ce20
namespace f4m_14060ce20 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_14060fbb0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_14060ce20(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_14060fbb0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14060ce20

// @f4 0x14060cee0
namespace f4m_14060cee0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_14060fbc0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_14060cee0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_14060fbc0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14060cee0

// @f4 0x14060cfa0
namespace f4m_14060cfa0 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_14060fbd0(TableEntry* entry, void** value);
void FUN_141b41e60(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_14060cfa0(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_14060fbd0(entry, &entry->value);
                entry->next = NULL;
                FUN_141b41e60(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_14060cfa0
