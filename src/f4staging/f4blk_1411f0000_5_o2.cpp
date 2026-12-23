// src/f4staging/f4blk_1411f0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <cstdint>

// @f4 0x1411f5390
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411f5390 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1411f5390(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411f5390
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411f53b0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_1411f53b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_1411f53b0(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_1411f53b0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1411f53d0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_1411f53d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_1411f53d0(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_1411f53d0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1411f53f0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_1411f53f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_1411f53f0(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_1411f53f0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1411f5410
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411f5410 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1411f5410(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411f5410
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411f5430
namespace f4m_1411f5430 {
// Does nothing (an empty override or callback).
void FUN_1411f5430()
{
}
}   // namespace f4m_1411f5430

// @f4 0x1411f5440
namespace f4m_1411f5440 {
// Does nothing (an empty override or callback).
void FUN_1411f5440()
{
}
}   // namespace f4m_1411f5440

// @f4 0x1411f5450
namespace f4m_1411f5450 {
// Does nothing (an empty override or callback).
void FUN_1411f5450()
{
}
}   // namespace f4m_1411f5450

// @f4 0x1411f5460
namespace f4m_1411f5460 {
// Does nothing (an empty override or callback).
void FUN_1411f5460()
{
}
}   // namespace f4m_1411f5460

// @f4 0x1411f5470
namespace f4m_1411f5470 {
// Does nothing (an empty override or callback).
void FUN_1411f5470()
{
}
}   // namespace f4m_1411f5470

// @f4 0x1411f5480
namespace f4m_1411f5480 {
// BSPathingStart (56 bytes)
struct BSPathingStart {
    // BSPathingStart::~BSPathingStart  // src: modding community (Buffout 4 PDB)
    void FUN_1424891c0();

    uint8_t bytes[56];
};

// BSTArray<BSPathingStart, BSTArrayHeapAllocator>
struct BSPathingStartArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingStartArray::DestructItems(uint32_t start, uint32_t count)
{
    BSPathingStart* item = &static_cast<BSPathingStart*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_1424891c0();
        ++item;
    }
}
}   // namespace f4m_1411f5480

// @f4 0x1411f54c0
namespace f4m_1411f54c0 {
struct Element;
void FUN_1424891c0(Element* element) throw();

// A 0x40-byte element with its own destructor.
struct Element {
    ~Element() { FUN_1424891c0(this); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct ElementArray {
    void FUN_1411f54c0(uint32_t start, uint32_t count);

    Element* data;
};

// Destroys `count` elements starting at index `start`.
void ElementArray::FUN_1411f54c0(uint32_t start, uint32_t count)
{
    Element* elements = &data[start];
    for (uint32_t i = 0; i < count; ++i) {
        elements[i].~Element();
    }
}
}   // namespace f4m_1411f54c0

// @f4 0x1411f5500
namespace f4m_1411f5500 {
struct Handler
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
    virtual bool unk38();
    virtual bool unk40();
    virtual bool unk48();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    Handler* handler;
    char unk178[0x50];
    int status;
};

void FUN_1411f5500(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace f4m_1411f5500

// @f4 0x1411f5530
namespace f4m_1411f5530 {
struct Virtual11
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual bool F10(void* apArg);
};

void FUN_1411f5530(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace f4m_1411f5530

// @f4 0x1411f5560
namespace f4m_1411f5560 {
// CombatPathingRequestStandard::GetBuilderType - class type of the path builder
// this request builds.
// src: PC_PDB_2019 0x1411f5560

// BSCRC32::GenerateCRC - CRC of a class name, written through the result pointer.
void FUN_141b10470(unsigned int* result, const char* name, int caseMode, int startValue);

extern const char DAT_142d090b8[];  // "CombatPathBuilderStandard"
extern unsigned int DAT_145a59514;  // CombatPathBuilderStandard::GetClassType's class type
extern unsigned int DAT_145a59518;  // and the guard of its one-time initialisation

template <class T>
struct CombatFlagsT  // src: PDB 1.10.155
{
    T Flags;
};

struct CombatPathingRequestStandard  // src: PDB 1.10.155
{
    virtual unsigned int GetBuilderType() const;

    char pad008[0x13c];
    CombatFlagsT<int> Flags;
};

// Every builder variant of the standard request is a CombatPathBuilderStandard,
// so each arm hands back its class type, initialised on first use.
unsigned int CombatPathingRequestStandard::GetBuilderType() const
{
    unsigned int uiNoneClassType;
    unsigned int uiLastClassType;
    unsigned int uiFirstClassType;

    if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) != 0)
    {
        if ((DAT_145a59518 & 1) == 0)
        {
            DAT_145a59518 |= 1;
            FUN_141b10470(&uiFirstClassType, DAT_142d090b8, 0, 0);
            DAT_145a59514 = uiFirstClassType;
            return uiFirstClassType;
        }
    }
    else if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) == 0)
    {
        if ((DAT_145a59518 & 1) == 0)
        {
            DAT_145a59518 |= 1;
            FUN_141b10470(&uiLastClassType, DAT_142d090b8, 0, 0);
            DAT_145a59514 = uiLastClassType;
            return uiLastClassType;
        }
    }
    else
    {
        if ((DAT_145a59518 & 1) == 0)
        {
            DAT_145a59518 |= 1;
            FUN_141b10470(&uiNoneClassType, DAT_142d090b8, 0, 0);
            DAT_145a59514 = uiNoneClassType;
            return uiNoneClassType;
        }
    }
    return DAT_145a59514;
}
}   // namespace f4m_1411f5560

// @f4 0x1411f5640
namespace f4m_1411f5640 {
extern uint32_t DAT_145ada664, DAT_145ada660;
extern const char DAT_142d7a598[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathingDebugData; caches the registered type ID.
uint32_t FUN_1411f5640() {
    if (!(DAT_145ada664 & 1)) {
        DAT_145ada664 |= 1;
        return DAT_145ada660 = FUN_14108a550(DAT_142d7a598);
    }
    return DAT_145ada660;
}
}   // namespace f4m_1411f5640

// @f4 0x1411f5680
namespace f4m_1411f5680 {
extern unsigned int DAT_145ada654;
extern unsigned int DAT_145ada650;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingRequestAdapter", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingRequestAdapter()
{
    if (!(DAT_145ada654 & 1))
    {
        DAT_145ada654 |= 1;
        unsigned int crc = 0;
        FUN_141b10470(&crc, "CombatPathingRequestAdapter", 0, 0);
        DAT_145ada650 = crc;
    }
    return DAT_145ada650;
}
}   // namespace f4m_1411f5680

// @f4 0x1411f56d0
namespace f4m_1411f56d0 {
extern unsigned int DAT_145ada65c;
extern unsigned int DAT_145ada658;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingRequestMultiGoal", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingRequestMultiGoal()
{
    if (!(DAT_145ada65c & 1))
    {
        DAT_145ada65c |= 1;
        unsigned int crc = 0;
        FUN_141b10470(&crc, "CombatPathingRequestMultiGoal", 0, 0);
        DAT_145ada658 = crc;
    }
    return DAT_145ada658;
}
}   // namespace f4m_1411f56d0

// @f4 0x1411f5720
namespace f4m_1411f5720 {
extern uint32_t DAT_145ada64c;
extern uint32_t DAT_145ada648;

void FUN_141b10470(uint32_t* hash, const char* text, uint32_t length, uint32_t seed);

// Type identifier of the standard combat pathing request: the hash of its name, computed on first use.
uint32_t FUN_1411f5720()
{
    if (!(DAT_145ada64c & 1))
    {
        DAT_145ada64c |= 1;
        uint32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingRequestStandard", 0, 0);
        DAT_145ada648 = hash;
    }
    return DAT_145ada648;
}
}   // namespace f4m_1411f5720

// @f4 0x1411f5770
namespace f4m_1411f5770 {
extern uint32_t DAT_145ada644, DAT_145ada640;
extern const char DAT_142d7a270[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathingSearchArea; caches the registered type ID.
uint32_t FUN_1411f5770() {
    if (!(DAT_145ada644 & 1)) {
        DAT_145ada644 |= 1;
        return DAT_145ada640 = FUN_14108a550(DAT_142d7a270);
    }
    return DAT_145ada640;
}
}   // namespace f4m_1411f5770

// @f4 0x1411f57b0
namespace f4m_1411f57b0 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0eb90[];
extern uint32_t DAT_145a5ce54;
extern uint32_t DAT_145a5ce50;
}

void* FUN_1411f57b0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce54 & 1)) {
        DAT_145a5ce54 |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d0eb90, 0, 0);
        val = tmp;
        DAT_145a5ce50 = val;
    } else {
        val = DAT_145a5ce50;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_1411f57b0

// @f4 0x1411f5830
namespace f4m_1411f5830 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0eb90[];
extern uint32_t DAT_145a5ce54;
extern uint32_t DAT_145a5ce50;
}

void* FUN_1411f5830(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce54 & 1)) {
        DAT_145a5ce54 |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d0eb90, 0, 0);
        val = tmp;
        DAT_145a5ce50 = val;
    } else {
        val = DAT_145a5ce50;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_1411f5830
