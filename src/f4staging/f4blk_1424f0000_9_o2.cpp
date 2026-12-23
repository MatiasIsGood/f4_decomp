// src/f4staging/f4blk_1424f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424f9020
namespace f4m_1424f9020 {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementTweenerAgentFixedDelta, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementTweenerAgentFixedDelta_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1424f9020

// @f4 0x1424f9070
namespace f4m_1424f9070 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1424f9070(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_1424f9070(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f9070

// @f4 0x1424f90c0
namespace f4m_1424f90c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1424f90c0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_1424f90c0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f90c0

// @f4 0x1424f9110
namespace f4m_1424f9110 {
class MovementAgent;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementTweenerAgentFixedDelta_MovementAgent_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1424f9110

// @f4 0x1424f9160
namespace f4m_1424f9160 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementQueryTweenerState, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryTweenerState
{
public:
	virtual ~IMovementQueryTweenerState() { FUN_1424ef0d0(this); }

	void* FUN_1424f9160(unsigned int flags);
};

void* IMovementQueryTweenerState::FUN_1424f9160(unsigned int flags)
{
	this->IMovementQueryTweenerState::~IMovementQueryTweenerState();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f9160

// @f4 0x1424f91c0
namespace f4m_1424f91c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementSetCorrectionData, vtable slot 0 is its scalar deleting destructor)
class IMovementSetCorrectionData
{
public:
	virtual ~IMovementSetCorrectionData() { FUN_1424ef0d0(this); }

	void* FUN_1424f91c0(unsigned int flags);
};

void* IMovementSetCorrectionData::FUN_1424f91c0(unsigned int flags)
{
	this->IMovementSetCorrectionData::~IMovementSetCorrectionData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f91c0

// @f4 0x1424f9220
namespace f4m_1424f9220 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424f8060(void*, int);

void* FUN_1424f9220(void* apArg1, int apArg2)
{
    FUN_1424f8060(apArg1, apArg2);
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
}   // namespace f4m_1424f9220

// @f4 0x1424f9280
namespace f4m_1424f9280 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementTweenerAgentFixedDelta;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* FUN_1424f7f00(void* memory);  // MovementTweenerAgentFixedDelta's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementTweenerAgentFixedDelta on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xa0, 0, false);
    if (memory) {
        return FUN_1424f7f00(memory);
    }
    return 0;
}
}   // namespace f4m_1424f9280

// @f4 0x1424f92d0
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_1424f92d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_1424f92d0(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_1424f92d0
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x1424f92f0
namespace f4m_1424f92f0 {
struct Obj {
    int m_value;
};

void FUN_1424f92f0(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1424f92f0

// @f4 0x1424f9300
namespace f4m_1424f9300 {
class BSPathingStreamRead;

bool FUN_1424f9300(const BSPathingStreamRead*)
{
    return false;
}
}   // namespace f4m_1424f9300

// @f4 0x1424f9310
namespace f4m_1424f9310 {
class BSPathingStreamRead;

bool FUN_1424f9310(const BSPathingStreamRead*)
{
    return false;
}
}   // namespace f4m_1424f9310

// @f4 0x1424f9320
namespace f4m_1424f9320 {
class BSPathingStreamRead;

bool FUN_1424f9320(const BSPathingStreamRead*)
{
    return false;
}
}   // namespace f4m_1424f9320

// @f4 0x1424f9330
namespace f4m_1424f9330 {
class BSPathingStreamWrite;

bool FUN_1424f9330(const BSPathingStreamWrite*)
{
    return false;
}
}   // namespace f4m_1424f9330

// @f4 0x1424f9340
namespace f4m_1424f9340 {
class BSPathingStreamWrite;

bool FUN_1424f9340(const BSPathingStreamWrite*)
{
    return false;
}
}   // namespace f4m_1424f9340

// @f4 0x1424f9350
namespace f4m_1424f9350 {
class BSPathingStreamWrite;

bool FUN_1424f9350(const BSPathingStreamWrite*)
{
    return false;
}
}   // namespace f4m_1424f9350

// @f4 0x1424f9360
namespace f4m_1424f9360 {
extern int DAT_1465947b4;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1424f9360()
{
    if (DAT_1465947b4 == 0)
    {
        FUN_141b10470(&DAT_1465947b4, "BSPathingStreamSimpleBufferRead", 0, 0);
    }
    return DAT_1465947b4;
}
}   // namespace f4m_1424f9360

// @f4 0x1424f93a0
namespace f4m_1424f93a0 {
class BSPathingStreamSimpleBufferRead;

struct Buffer_1424f93a0 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 10 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a char
// (1 byte) into *value when the buffer still holds one; answers whether it did.
bool FUN_1424f93a0(Buffer_1424f93a0* stream, char* value)
{
    bool available = stream->HasData(sizeof(char));
    if (available) {
        *value = *reinterpret_cast<char*>(stream->cursor);
        stream->cursor += sizeof(char);
    }
    return available;
}
}   // namespace f4m_1424f93a0

// @f4 0x1424f93d0
namespace f4m_1424f93d0 {
class BSPathingStreamSimpleBufferRead;

struct Buffer_1424f93d0 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 9 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a unsigned char
// (1 byte) into *value when the buffer still holds one; answers whether it did.
bool FUN_1424f93d0(Buffer_1424f93d0* stream, unsigned char* value)
{
    bool available = stream->HasData(sizeof(unsigned char));
    if (available) {
        *value = *reinterpret_cast<unsigned char*>(stream->cursor);
        stream->cursor += sizeof(unsigned char);
    }
    return available;
}
}   // namespace f4m_1424f93d0

// @f4 0x1424f9400
namespace f4m_1424f9400 {
class BSPathingStreamSimpleBufferRead;

struct Buffer_1424f9400 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 8 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a bool
// (1 byte) into *value when the buffer still holds one; answers whether it did.
bool FUN_1424f9400(Buffer_1424f9400* stream, bool* value)
{
    bool available = stream->HasData(sizeof(bool));
    if (available) {
        *value = *reinterpret_cast<bool*>(stream->cursor);
        stream->cursor += sizeof(bool);
    }
    return available;
}
}   // namespace f4m_1424f9400

// @f4 0x1424f9430
namespace f4m_1424f9430 {
class BSPathingStreamSimpleBufferRead;

struct Buffer_1424f9430 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 7 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a uint16_t
// (2 bytes) into *value when the buffer still holds one; answers whether it did.
bool FUN_1424f9430(Buffer_1424f9430* stream, uint16_t* value)
{
    bool available = stream->HasData(sizeof(uint16_t));
    if (available) {
        *value = *reinterpret_cast<uint16_t*>(stream->cursor);
        stream->cursor += sizeof(uint16_t);
    }
    return available;
}
}   // namespace f4m_1424f9430

// @f4 0x1424f9470
namespace f4m_1424f9470 {
class BSPathingStreamSimpleBufferRead;

struct Buffer_1424f9470 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 6 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a int16_t
// (2 bytes) into *value when the buffer still holds one; answers whether it did.
bool FUN_1424f9470(Buffer_1424f9470* stream, int16_t* value)
{
    bool available = stream->HasData(sizeof(int16_t));
    if (available) {
        *value = *reinterpret_cast<int16_t*>(stream->cursor);
        stream->cursor += sizeof(int16_t);
    }
    return available;
}
}   // namespace f4m_1424f9470

// @f4 0x1424f94b0
namespace f4m_1424f94b0 {
class BSPathingStreamSimpleBufferRead;

struct Buffer_1424f94b0 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 5 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a uint32_t
// (4 bytes) into *value when the buffer still holds one; answers whether it did.
bool FUN_1424f94b0(Buffer_1424f94b0* stream, uint32_t* value)
{
    bool available = stream->HasData(sizeof(uint32_t));
    if (available) {
        *value = *reinterpret_cast<uint32_t*>(stream->cursor);
        stream->cursor += sizeof(uint32_t);
    }
    return available;
}
}   // namespace f4m_1424f94b0

// @f4 0x1424f94e0
namespace f4m_1424f94e0 {
class BSPathingStreamSimpleBufferRead;

struct Buffer_1424f94e0 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 4 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a int32_t
// (4 bytes) into *value when the buffer still holds one; answers whether it did.
bool FUN_1424f94e0(Buffer_1424f94e0* stream, int32_t* value)
{
    bool available = stream->HasData(sizeof(int32_t));
    if (available) {
        *value = *reinterpret_cast<int32_t*>(stream->cursor);
        stream->cursor += sizeof(int32_t);
    }
    return available;
}
}   // namespace f4m_1424f94e0

// @f4 0x1424f9510
namespace f4m_1424f9510 {
class BSPathingStreamSimpleBufferRead;

struct Buffer_1424f9510 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 3 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a uint64_t
// (8 bytes) into *value when the buffer still holds one; answers whether it did.
bool FUN_1424f9510(Buffer_1424f9510* stream, uint64_t* value)
{
    bool available = stream->HasData(sizeof(uint64_t));
    if (available) {
        *value = *reinterpret_cast<uint64_t*>(stream->cursor);
        stream->cursor += sizeof(uint64_t);
    }
    return available;
}
}   // namespace f4m_1424f9510

// @f4 0x1424f9540
namespace f4m_1424f9540 {
class BSPathingStreamSimpleBufferRead;

struct Buffer_1424f9540 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 2 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a int64_t
// (8 bytes) into *value when the buffer still holds one; answers whether it did.
bool FUN_1424f9540(Buffer_1424f9540* stream, int64_t* value)
{
    bool available = stream->HasData(sizeof(int64_t));
    if (available) {
        *value = *reinterpret_cast<int64_t*>(stream->cursor);
        stream->cursor += sizeof(int64_t);
    }
    return available;
}
}   // namespace f4m_1424f9540

// @f4 0x1424f9570
namespace f4m_1424f9570 {
class BSPathingStreamSimpleBufferRead;

struct Buffer_1424f9570 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 1 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a float
// (4 bytes) into *value when the buffer still holds one; answers whether it did.
bool FUN_1424f9570(Buffer_1424f9570* stream, float* value)
{
    bool available = stream->HasData(sizeof(float));
    if (available) {
        *value = *reinterpret_cast<float*>(stream->cursor);
        stream->cursor += sizeof(float);
    }
    return available;
}
}   // namespace f4m_1424f9570

// @f4 0x1424f95a0
namespace f4m_1424f95a0 {
class BSPathingStreamSimpleBufferRead;

struct Buffer_1424f95a0 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 12 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a uint32_t
// (4 bytes) into *value when the buffer still holds one; answers whether it did.
bool FUN_1424f95a0(Buffer_1424f95a0* stream, uint32_t* value)
{
    bool available = stream->HasData(sizeof(uint32_t));
    if (available) {
        *value = *reinterpret_cast<uint32_t*>(stream->cursor);
        stream->cursor += sizeof(uint32_t);
    }
    return available;
}
}   // namespace f4m_1424f95a0

// @f4 0x1424f95d0
namespace f4m_1424f95d0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
};


void FUN_1424f95d0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s12();
    return;
}
}   // namespace f4m_1424f95d0

// @f4 0x1424f95e0
namespace f4m_1424f95e0 {
// src: modding community (BSFixedString: one pooled string)
struct PathingStreamString {
    const char* data;
};

PathingStreamString* FUN_141b41d40(PathingStreamString* string, const char* text);            // BSFixedString::BSFixedString(const char*)
void FUN_141b41fc0(PathingStreamString* string, const PathingStreamString* other);           // BSFixedString::operator=
void FUN_141b41e60(PathingStreamString* string);                                             // BSFixedString::~BSFixedString

// src: RTTI (.?AVBSPathingStreamSimpleBufferRead@@); fields from this function
struct PathingStreamSimpleBufferReadView {
    void* vtable;
    char* buffer;       // 08
    char* cursor;       // 10
    uint32_t size;      // 18

    bool HasRoom(uint32_t bytes) const
    {
        return cursor < buffer + size - bytes;
    }
};

// src: RTTI (slot 0 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a
// length-prefixed string into the output when the buffer holds it, and reports whether it did.
bool FUN_1424f95e0(PathingStreamSimpleBufferReadView* stream, PathingStreamString* result)
{
    bool ok = stream->HasRoom(4);
    if (ok) {
        uint32_t length = *reinterpret_cast<uint32_t*>(stream->cursor);
        stream->cursor += 4;
        ok = stream->HasRoom(length);
        if (ok) {
            PathingStreamString text;
            FUN_141b41fc0(result, FUN_141b41d40(&text, stream->cursor));
            FUN_141b41e60(&text);
            stream->cursor += length;
        }
    }
    return ok;
}
}   // namespace f4m_1424f95e0

// @f4 0x1424f9670
namespace f4m_1424f9670 {
class BSPathingStreamSimpleBufferRead;

int FUN_1424f9670(const BSPathingStreamSimpleBufferRead*)
{
    return 0;
}
}   // namespace f4m_1424f9670

// @f4 0x1424f9680
namespace f4m_1424f9680 {
class BSPathingStreamSimpleBufferRead;

int FUN_1424f9680(const BSPathingStreamSimpleBufferRead*)
{
    return 0;
}
}   // namespace f4m_1424f9680

// @f4 0x1424f9690
namespace f4m_1424f9690 {
extern int DAT_1465947b8;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1424f9690()
{
    if (DAT_1465947b8 == 0)
    {
        FUN_141b10470(&DAT_1465947b8, "BSPathingStreamSimpleBufferWrite", 0, 0);
    }
    return DAT_1465947b8;
}
}   // namespace f4m_1424f9690

// @f4 0x1424f96d0
namespace f4m_1424f96d0 {
class BSPathingStreamSimpleBufferWrite;

struct Buffer_1424f96d0 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasRoom() const
    {
        return cursor <= begin + size - 1;
    }
};

// src: RTTI (slot 10 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends one byte
// when the buffer has room for it; answers whether it did.
bool FUN_1424f96d0(Buffer_1424f96d0* stream, char value)
{
    bool room = stream->HasRoom();
    if (room) {
        *stream->cursor = value;
        ++stream->cursor;
    }
    return room;
}
}   // namespace f4m_1424f96d0

// @f4 0x1424f9700
namespace f4m_1424f9700 {
class BSPathingStreamSimpleBufferWrite;

struct Buffer_1424f9700 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasRoom() const
    {
        return cursor <= begin + size - 1;
    }
};

// src: RTTI (slot 9 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends one
// unsigned byte when there is room left in the buffer; answers whether it was written.
bool FUN_1424f9700(Buffer_1424f9700* stream, unsigned char value)
{
    bool room = stream->HasRoom();
    if (room) {
        *stream->cursor = value;
        ++stream->cursor;
    }
    return room;
}
}   // namespace f4m_1424f9700

// @f4 0x1424f9730
namespace f4m_1424f9730 {
class BSPathingStreamSimpleBufferWrite;

struct Buffer_1424f9730 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasRoom() const
    {
        return cursor <= begin + size - 1;
    }
};

// src: RTTI (slot 8 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a bool
// as one byte while the buffer has room; answers whether it fit.
bool FUN_1424f9730(Buffer_1424f9730* stream, bool value)
{
    bool room = stream->HasRoom();
    if (room) {
        *stream->cursor = value;
        ++stream->cursor;
    }
    return room;
}
}   // namespace f4m_1424f9730

// @f4 0x1424f9760
namespace f4m_1424f9760 {
class BSPathingStreamSimpleBufferWrite;

struct Buffer_1424f9760 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasRoom(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 7 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a uint16_t
// (two bytes) when the buffer has room for it; answers whether it was written.
bool FUN_1424f9760(Buffer_1424f9760* stream, uint16_t value)
{
    bool room = stream->HasRoom(sizeof(uint16_t));
    if (room) {
        *reinterpret_cast<uint16_t*>(stream->cursor) = value;
        stream->cursor += sizeof(uint16_t);
    }
    return room;
}
}   // namespace f4m_1424f9760

// @f4 0x1424f9790
namespace f4m_1424f9790 {
class BSPathingStreamSimpleBufferWrite;

struct Buffer_1424f9790 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasRoom(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 6 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a int16_t
// (two bytes) when the buffer has room for it; answers whether it was written.
bool FUN_1424f9790(Buffer_1424f9790* stream, int16_t value)
{
    bool room = stream->HasRoom(sizeof(int16_t));
    if (room) {
        *reinterpret_cast<int16_t*>(stream->cursor) = value;
        stream->cursor += sizeof(int16_t);
    }
    return room;
}
}   // namespace f4m_1424f9790

// @f4 0x1424f97c0
namespace f4m_1424f97c0 {
class BSPathingStreamSimpleBufferWrite;

struct Buffer_1424f97c0 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasRoom(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 5 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a uint32_t
// (four bytes) when the buffer has room for it; answers whether it was written.
bool FUN_1424f97c0(Buffer_1424f97c0* stream, uint32_t value)
{
    bool room = stream->HasRoom(sizeof(uint32_t));
    if (room) {
        *reinterpret_cast<uint32_t*>(stream->cursor) = value;
        stream->cursor += sizeof(uint32_t);
    }
    return room;
}
}   // namespace f4m_1424f97c0

// @f4 0x1424f97f0
namespace f4m_1424f97f0 {
class BSPathingStreamSimpleBufferWrite;

struct Buffer_1424f97f0 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasRoom(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 4 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a int32_t
// (four bytes) when the buffer has room for it; answers whether it was written.
bool FUN_1424f97f0(Buffer_1424f97f0* stream, int32_t value)
{
    bool room = stream->HasRoom(sizeof(int32_t));
    if (room) {
        *reinterpret_cast<int32_t*>(stream->cursor) = value;
        stream->cursor += sizeof(int32_t);
    }
    return room;
}
}   // namespace f4m_1424f97f0

// @f4 0x1424f9820
namespace f4m_1424f9820 {
class BSPathingStreamSimpleBufferWrite;

struct Buffer_1424f9820 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasRoom(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 3 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a uint64_t
// (eight bytes) when the buffer has room for it; answers whether it was written.
bool FUN_1424f9820(Buffer_1424f9820* stream, uint64_t value)
{
    bool room = stream->HasRoom(sizeof(uint64_t));
    if (room) {
        *reinterpret_cast<uint64_t*>(stream->cursor) = value;
        stream->cursor += sizeof(uint64_t);
    }
    return room;
}
}   // namespace f4m_1424f9820

// @f4 0x1424f9850
namespace f4m_1424f9850 {
struct ByteWriter
{
    void* vtable;
    uint8_t* buffer;
    uint8_t* cursor;
    uint32_t capacity;

    bool FUN_1424f9850(uint64_t value);
};

bool ByteWriter::FUN_1424f9850(uint64_t value)
{
    bool fits = cursor <= buffer + (static_cast<size_t>(capacity) - sizeof(value));
    if (fits)
    {
        *reinterpret_cast<uint64_t*>(cursor) = value;
        cursor += sizeof(value);
    }
    return fits;
}
}   // namespace f4m_1424f9850

// @f4 0x1424f9880
namespace f4m_1424f9880 {
class BSPathingStreamSimpleBufferWrite;

struct Buffer_1424f9880 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasRoom(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 1 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a float
// (four bytes) when the buffer has room for it; answers whether it was written.
bool FUN_1424f9880(Buffer_1424f9880* stream, float value)
{
    bool room = stream->HasRoom(sizeof(float));
    if (room) {
        *reinterpret_cast<float*>(stream->cursor) = value;
        stream->cursor += sizeof(float);
    }
    return room;
}
}   // namespace f4m_1424f9880

// @f4 0x1424f98b0
namespace f4m_1424f98b0 {
class BSPathingStreamSimpleBufferWrite;

struct Buffer_1424f98b0 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasRoom(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 11 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a uint32_t
// (four bytes) when the buffer has room for it; answers whether it was written.
bool FUN_1424f98b0(Buffer_1424f98b0* stream, uint32_t value)
{
    bool room = stream->HasRoom(sizeof(uint32_t));
    if (room) {
        *reinterpret_cast<uint32_t*>(stream->cursor) = value;
        stream->cursor += sizeof(uint32_t);
    }
    return room;
}
}   // namespace f4m_1424f98b0

// @f4 0x1424f98e0
namespace f4m_1424f98e0 {
extern "C" int FUN_141b42170(const char* str);
extern "C" const char* FUN_141b41fe0(const char* str);
extern "C" void* DAT_142c17fe0;

struct Cls_1424f98e0 {
    uint8_t unk00[8];
    uint64_t unk08;
    char* __restrict unk10;
    uint32_t unk18;
};

extern "C" bool FUN_1424f98e0(Cls_1424f98e0* self, const char* str)
{
    int len = FUN_141b42170(str);
    uint32_t size = static_cast<uint32_t>(len + 1);
    uint64_t cap = self->unk18;
    uint64_t r8 = cap + self->unk08;
    char* cur = self->unk10;
    r8 -= size;
    r8 -= 4;
    bool ok = cur < reinterpret_cast<char*>(r8);
    if (ok) {
        *reinterpret_cast<uint32_t*>(cur) = size;
        self->unk10 += 4;
        const char* src = FUN_141b41fe0(str);
        reinterpret_cast<int(__cdecl*)(char*, size_t, const char*)>(DAT_142c17fe0)(self->unk10, size, src);
        self->unk10 += size;
    }
    return ok;
}
}   // namespace f4m_1424f98e0

// @f4 0x1424f9cb0
namespace f4m_1424f9cb0 {
extern int DAT_1465947b4;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1424f9cb0()
{
    if (DAT_1465947b4 == 0)
    {
        FUN_141b10470(&DAT_1465947b4, "BSPathingStreamSimpleBufferRead", 0, 0);
    }
    return DAT_1465947b4;
}
}   // namespace f4m_1424f9cb0

// @f4 0x1424f9cf0
namespace f4m_1424f9cf0 {
extern int DAT_1465947b8;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1424f9cf0()
{
    if (DAT_1465947b8 == 0)
    {
        FUN_141b10470(&DAT_1465947b8, "BSPathingStreamSimpleBufferWrite", 0, 0);
    }
    return DAT_1465947b8;
}
}   // namespace f4m_1424f9cf0

// @f4 0x1424f9d70
namespace f4m_1424f9d70 {
struct Pair_1424f9d70
{
    uint16_t low;
    uint16_t high;
    uint32_t extra;
    Pair_1424f9d70() : low(0), high(0), extra(0) {}
    Pair_1424f9d70(uint16_t l, uint16_t h) : low(l), high(h), extra(0) {}
};

Pair_1424f9d70* FUN_1424f9d70(Pair_1424f9d70* self, uint16_t l, uint16_t h)
{
    uint16_t* w = &self->low;
    self->extra = 0;
    w[0] = l;
    w[1] = h;
    return self;
}
}   // namespace f4m_1424f9d70

// @f4 0x1424f9e70
namespace f4m_1424f9e70 {
extern volatile const float DAT_142c4c1a0;

// src: reasoned - scales input by DAT_142c4c1a0 and truncates to int64
long long FUN_1424f9e70(float value)
{
    return (long long)(value * DAT_142c4c1a0);
}
}   // namespace f4m_1424f9e70

// @f4 0x1424f9e90
namespace f4m_1424f9e90 {
// BSNavmeshCoverEdge::Write  // src: PDB 1.10.155

struct BSPathingStreamWrite;

struct BSPathingStreamWriteVTable
{
    void* unusedSlots[4];
    void (*doWrite5)(BSPathingStreamWrite*, unsigned int);
    void* unusedSlot5;
    void (*doWrite7)(BSPathingStreamWrite*, unsigned short);
};

struct BSPathingStreamWrite
{
    BSPathingStreamWriteVTable* vtable;
};

struct BSNavmeshCoverEdge
{
    unsigned short usVertexArray[2];
    unsigned int uiData;
};

void FUN_1424f9e90(BSNavmeshCoverEdge* edge, BSPathingStreamWrite* stream)
{
    stream->vtable->doWrite7(stream, edge->usVertexArray[0]);
    stream->vtable->doWrite7(stream, edge->usVertexArray[1]);
    stream->vtable->doWrite5(stream, edge->uiData);
}
}   // namespace f4m_1424f9e90

// @f4 0x1424f9ee0
namespace f4m_1424f9ee0 {
struct FUN_1424f9ee0_VTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void (*unk20)(void* self, void* dst);
    void* unk28;
    void (*unk30)(void* self, void* dst);
};

struct FUN_1424f9ee0_Object {
    FUN_1424f9ee0_VTable* vtable;
};

extern "C" void FUN_1424f9ee0(void* dst, FUN_1424f9ee0_Object* obj)
{
    FUN_1424f9ee0_VTable* vt = obj->vtable;
    vt->unk30(obj, dst);
    vt = obj->vtable;
    vt->unk30(obj, static_cast<uint8_t*>(dst) + 2);
    vt = obj->vtable;
    vt->unk20(obj, static_cast<uint8_t*>(dst) + 4);
}
}   // namespace f4m_1424f9ee0

// @f4 0x1424f9f30
namespace f4m_1424f9f30 {
extern uint32_t DAT_1438a55c8;  // the field's mask
extern uint32_t DAT_1438a55cc;  // the field's position
extern uint32_t DAT_1438a55d0;  // the shift applied to the value first

// Stores a value into the bit field of the 32-bit word at offset 4 that the globals DAT_1438a55c8/cc/d0 describe.
void FUN_1424f9f30(uint32_t* object, uint32_t value)
{
    object[1] = (object[1] & ~DAT_1438a55c8) | ((value >> DAT_1438a55d0) << DAT_1438a55cc);
}
}   // namespace f4m_1424f9f30

// @f4 0x1424f9f60
namespace f4m_1424f9f60 {
extern uint32_t DAT_1438a55d8;
extern uint32_t DAT_1438a55dc;
extern uint32_t DAT_1438a55e8;
extern uint32_t DAT_1438a55ec;
extern uint32_t DAT_1438a55f8;
extern uint32_t DAT_1438a55fc;
extern uint32_t DAT_1438a5600;
extern uint32_t DAT_1438a5608;
extern uint32_t DAT_1438a560c;
extern uint32_t DAT_1438a5610;
extern uint32_t DAT_1438a5618;
extern uint32_t DAT_1438a561c;

class BSNavmeshCoverEdge {
protected:
    uint16_t usVertexArray[2];
    uint32_t uiData;

    void SetConnectionData(bool abContinuousLeft, bool abContinuousRight, unsigned int auiConnectedHeightLeft, unsigned int auiConnectedHeightRight, bool abConnectedStart);
};

// src: PC_PDB_2019 0x1424f9f60
void BSNavmeshCoverEdge::SetConnectionData(bool abContinuousLeft, bool abContinuousRight, unsigned int auiConnectedHeightLeft, unsigned int auiConnectedHeightRight, bool abConnectedStart)
{
    uint32_t& ruiData = uiData;
    unsigned int uiLeftHeight = (auiConnectedHeightLeft == 16) ? 1 : (auiConnectedHeightLeft >> DAT_1438a5600);
    unsigned int uiRightHeight = (auiConnectedHeightRight == 16) ? 1 : (auiConnectedHeightRight >> DAT_1438a5610);

    ruiData = (ruiData & ~DAT_1438a55d8) | (static_cast<unsigned int>(abContinuousLeft) << DAT_1438a55dc);
    ruiData = (ruiData & ~DAT_1438a55e8) | (static_cast<unsigned int>(abContinuousRight) << DAT_1438a55ec);
    ruiData = (ruiData & ~DAT_1438a55f8) | (uiLeftHeight << DAT_1438a55fc);
    ruiData = (ruiData & ~DAT_1438a5608) | (uiRightHeight << DAT_1438a560c);
    ruiData = (ruiData & ~DAT_1438a5618) | (static_cast<unsigned int>(abConnectedStart) << DAT_1438a561c);
}
}   // namespace f4m_1424f9f60
