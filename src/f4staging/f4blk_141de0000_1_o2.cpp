// src/f4staging/f4blk_141de0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141de1010
namespace f4m_141de1010 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de1010(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1010

// @f4 0x141de1020
namespace f4m_141de1020 {
extern unsigned char DAT_142dfe808[];

void* FUN_141de1020()
{
    return DAT_142dfe808;
}
}   // namespace f4m_141de1020

// @f4 0x141de1030
namespace f4m_141de1030 {
// src: PC_PDB_2019 0x141de1030  hkEnum<hkbCompiledExpressionSet::Token::Operator,signed char>::hkEnum<hkbCompiledExpressionSet::Token::Operator,signed char>()
struct FUN_141de1030
{
    FUN_141de1030();
};

FUN_141de1030::FUN_141de1030()
{
}
}   // namespace f4m_141de1030

// @f4 0x141de1040
namespace f4m_141de1040 {
// src: PC_PDB_2019 0x141de1040  hkArrayBase<hkbCompiledExpressionSet::Token>::hkArrayBase<hkbCompiledExpressionSet::Token>(hkFinishLoadedObjectFlag f)
struct FUN_141de1040
{
    FUN_141de1040();
};

FUN_141de1040::FUN_141de1040()
{
}
}   // namespace f4m_141de1040

// @f4 0x141de1050
namespace f4m_141de1050 {
// src: PC_PDB_2019 0x141de1050  hkbCompiledExpressionSet::Token::Token(hkFinishLoadedObjectFlag)
struct FUN_141de1050
{
    FUN_141de1050();
};

FUN_141de1050::FUN_141de1050()
{
}
}   // namespace f4m_141de1050

// @f4 0x141de1060
namespace f4m_141de1060 {
// src: PC_PDB_2019 0x141de1060  hkEnum<hkbCompiledExpressionSet::Token::TokenType,signed char>::hkEnum<hkbCompiledExpressionSet::Token::TokenType,signed char>()
struct FUN_141de1060
{
    FUN_141de1060();
};

FUN_141de1060::FUN_141de1060()
{
}
}   // namespace f4m_141de1060

// @f4 0x141de1070
namespace f4m_141de1070 {
// src: PC_PDB_2019 0x141de1070  
struct FUN_141de1070
{
    FUN_141de1070();
};

FUN_141de1070::FUN_141de1070()
{
}
}   // namespace f4m_141de1070

// @f4 0x141de1080
namespace f4m_141de1080 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dfe808[];

Object* FUN_141de1080(Object* apArg1)
{
    apArg1->m0 = DAT_142dfe808;
    return apArg1;
}
}   // namespace f4m_141de1080

// @f4 0x141de1090
namespace f4m_141de1090 {
// src: PC_PDB_2019 0x141de1090  static void* hkbCompiledExpressionSet::operator new(unsigned __int64, void* p)
void* FUN_141de1090(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141de1090

// @f4 0x141de10a0
namespace f4m_141de10a0 {
// src: PC_PDB_2019 0x141de10a0  static void* hkbCompiledExpressionSet::operator new(unsigned __int64, void* p)
void* FUN_141de10a0(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141de10a0

// @f4 0x141de10b0
namespace f4m_141de10b0 {
extern unsigned char DAT_146566380[];

void* FUN_141de10b0()
{
    return DAT_146566380;
}
}   // namespace f4m_141de10b0

// @f4 0x141de10c0
namespace f4m_141de10c0 {
void FUN_141ece2f0(void* object);

void FUN_141de10c0(void* object)
{
    if (object != 0)
        FUN_141ece2f0(object);
}
}   // namespace f4m_141de10c0

// @f4 0x141de10e0
namespace f4m_141de10e0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de10e0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de10e0

// @f4 0x141de10f0
namespace f4m_141de10f0 {
// src: REASONED 0x141de10f0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbComputeDirectionModifier
{
public:
    hkbComputeDirectionModifier(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[152];
};

void* getDefaulthkbComputeDirectionModifierName()
{
    hkbComputeDirectionModifier data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}
}   // namespace f4m_141de10f0

// @f4 0x141de1140
namespace f4m_141de1140 {
// Empty stub: returns immediately without touching any state.
void FUN_141de1140() {
}
}   // namespace f4m_141de1140

// @f4 0x141de1150
namespace f4m_141de1150 {
// Empty stub: returns immediately without touching any state.
void FUN_141de1150() {
}
}   // namespace f4m_141de1150

// @f4 0x141de1160
namespace f4m_141de1160 {
extern uint8_t DAT_142dd65c8[];
extern void FUN_1419c8290(void);

void FUN_141de1160(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    FUN_1419c8290();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd65c8);
  }
  return;
}
}   // namespace f4m_141de1160

// @f4 0x141de1190
namespace f4m_141de1190 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de1190(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1190

// @f4 0x141de11a0
namespace f4m_141de11a0 {
// src: PC_PDB_2019 0x141de11a0

// The flag a Havok object is built with when it is created from loaded data.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// The constraint data base; its constructor is external.
class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A wheel constraint's data block, 0xd8 bytes.
class hkpHingeConstraintData : public hkpConstraintData
{
public:
    hkpHingeConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xd8];
};

// src: PC_PDB_2019 0x141de11a0
const void* FUN_141de11a0()
{
    hkpHingeConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141de11a0

// @f4 0x141de11e0
namespace f4m_141de11e0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_1419c8290(ConstructedObject* object);

extern const char DAT_142dd65c8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141de11e0(ConstructedObject* object)
{
    FUN_1419c8290(object);
    object->vtable = &DAT_142dd65c8;
    return object;
}
}   // namespace f4m_141de11e0

// @f4 0x141de1240
namespace f4m_141de1240 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4d008;

void FUN_141de1240(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4d008;
    }
}
}   // namespace f4m_141de1240

// @f4 0x141de1260
namespace f4m_141de1260 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de1260(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1260

// @f4 0x141de1270
namespace f4m_141de1270 {
extern unsigned char DAT_142e4d008[];

void* FUN_141de1270()
{
    return DAT_142e4d008;
}
}   // namespace f4m_141de1270

// @f4 0x141de1280
namespace f4m_141de1280 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e4d008[];

Object* FUN_141de1280(Object* apArg1)
{
    apArg1->m0 = DAT_142e4d008;
    return apArg1;
}
}   // namespace f4m_141de1280

// @f4 0x141de1290
namespace f4m_141de1290 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141de1290(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de1290

// @f4 0x141de12a0
namespace f4m_141de12a0 {
// src: PC_PDB_2019 0x141de12a0  static void* hkbComputeDirectionModifierInternalState::operator new(unsigned __int64, void* p)
void* FUN_141de12a0(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141de12a0

// @f4 0x141de12b0
namespace f4m_141de12b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141de12b0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de12b0

// @f4 0x141de1300
namespace f4m_141de1300 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141de1300(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de1300

// @f4 0x141de1370
namespace f4m_141de1370 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ece5e0(void* apThis);

void FUN_141de1370(void* apThis)
{
	if (apThis)
		FUN_141ece5e0(apThis);
}
}   // namespace f4m_141de1370

// @f4 0x141de1390
namespace f4m_141de1390 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de1390(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1390

// @f4 0x141de13a0
namespace f4m_141de13a0 {
// src: PC_PDB_2019 0x141de13a0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbComputeRotationFromAxisAngleModifier
{
public:
	hkbComputeRotationFromAxisAngleModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x88];
};

void* getVtablehkbComputeRotationFromAxisAngleModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbComputeRotationFromAxisAngleModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141de13a0

// @f4 0x141de13e0
namespace f4m_141de13e0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4d308;

void FUN_141de13e0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4d308;
    }
}
}   // namespace f4m_141de13e0

// @f4 0x141de1400
namespace f4m_141de1400 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de1400(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1400

// @f4 0x141de1410
namespace f4m_141de1410 {
extern unsigned char DAT_142e4d308[];

void* FUN_141de1410()
{
    return DAT_142e4d308;
}
}   // namespace f4m_141de1410

// @f4 0x141de1420
namespace f4m_141de1420 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e4d308[];

Object* FUN_141de1420(Object* apArg1)
{
    apArg1->m0 = DAT_142e4d308;
    return apArg1;
}
}   // namespace f4m_141de1420

// @f4 0x141de1430
namespace f4m_141de1430 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141de1430(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de1430

// @f4 0x141de1440
namespace f4m_141de1440 {
// src: PC_PDB_2019 0x141de1440  static void* hkbComputeRotationFromAxisAngleModifierInternalState::operator new(unsigned __int64, void* p)
void* FUN_141de1440(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141de1440

// @f4 0x141de1450
namespace f4m_141de1450 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141de1450(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de1450

// @f4 0x141de14a0
namespace f4m_141de14a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141de14a0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de14a0

// @f4 0x141de1510
namespace f4m_141de1510 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ece8b0(void* apThis);

void FUN_141de1510(void* apThis)
{
	if (apThis)
		FUN_141ece8b0(apThis);
}
}   // namespace f4m_141de1510

// @f4 0x141de1530
namespace f4m_141de1530 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de1530(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1530

// @f4 0x141de1580
namespace f4m_141de1580 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4d8e8;

void FUN_141de1580(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4d8e8;
    }
}
}   // namespace f4m_141de1580

// @f4 0x141de15a0
namespace f4m_141de15a0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de15a0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de15a0

// @f4 0x141de15b0
namespace f4m_141de15b0 {
extern unsigned char DAT_142e4d8e8[];

void* FUN_141de15b0()
{
    return DAT_142e4d8e8;
}
}   // namespace f4m_141de15b0

// @f4 0x141de15c0
namespace f4m_141de15c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e4d8e8[];

Object* FUN_141de15c0(Object* apArg1)
{
    apArg1->m0 = DAT_142e4d8e8;
    return apArg1;
}
}   // namespace f4m_141de15c0

// @f4 0x141de15d0
namespace f4m_141de15d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141de15d0(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de15d0

// @f4 0x141de15e0
namespace f4m_141de15e0 {
// src: PC_PDB_2019 0x141de15e0  static void* hkbComputeRotationToTargetModifierInternalState::operator new(unsigned __int64, void* p)
void* FUN_141de15e0(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141de15e0

// @f4 0x141de15f0
namespace f4m_141de15f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141de15f0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de15f0

// @f4 0x141de1640
namespace f4m_141de1640 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141de1640(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de1640

// @f4 0x141de16b0
namespace f4m_141de16b0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141eceba0(void* apThis);

void FUN_141de16b0(void* apThis)
{
	if (apThis)
		FUN_141eceba0(apThis);
}
}   // namespace f4m_141de16b0

// @f4 0x141de16d0
namespace f4m_141de16d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de16d0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de16d0

// @f4 0x141de16e0
namespace f4m_141de16e0 {
void FUN_141eceba0(void* out, int value);

void* FUN_141de16e0()
{
    uint8_t buffer[0xb8];
    FUN_141eceba0(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141de16e0

// @f4 0x141de1720
namespace f4m_141de1720 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4e478;

void FUN_141de1720(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4e478;
    }
}
}   // namespace f4m_141de1720

// @f4 0x141de1740
namespace f4m_141de1740 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de1740(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1740

// @f4 0x141de1750
namespace f4m_141de1750 {
extern unsigned char DAT_142e4e478[];

void* FUN_141de1750()
{
    return DAT_142e4e478;
}
}   // namespace f4m_141de1750

// @f4 0x141de1760
namespace f4m_141de1760 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e4e478[];

Object* FUN_141de1760(Object* apArg1)
{
    apArg1->m0 = DAT_142e4e478;
    return apArg1;
}
}   // namespace f4m_141de1760

// @f4 0x141de1770
namespace f4m_141de1770 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141de1770(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de1770

// @f4 0x141de1780
namespace f4m_141de1780 {
class hkbDampingModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbDampingModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de1780

// @f4 0x141de1790
namespace f4m_141de1790 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141de1790(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de1790

// @f4 0x141de17e0
namespace f4m_141de17e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141de17e0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de17e0

// @f4 0x141de1850
namespace f4m_141de1850 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ecf090(void* apThis);

void FUN_141de1850(void* apThis)
{
	if (apThis)
		FUN_141ecf090(apThis);
}
}   // namespace f4m_141de1850

// @f4 0x141de1870
namespace f4m_141de1870 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de1870(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1870

// @f4 0x141de1880
namespace f4m_141de1880 {
// The flag a Havok object constructor is given for a plain construction.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;   // 0x00
};

// A behavior graph modifier: the first member is its table pointer.
class hkbDelayedModifier
{
public:
    hkbDelayedModifier(hkFinishLoadedObjectFlag finishLoadedObjectFlag);

    void* m_first;            // 0x00
    uint8_t m_rest[0x60];     // 0x08
};

// src: PC_PDB_2019 0x141de1880
void* FUN_141de1880()
{
    hkbDelayedModifier obj((hkFinishLoadedObjectFlag()));
    return obj.m_first;
}
}   // namespace f4m_141de1880

// @f4 0x141de18c0
namespace f4m_141de18c0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4e788;

void FUN_141de18c0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4e788;
    }
}
}   // namespace f4m_141de18c0

// @f4 0x141de18e0
namespace f4m_141de18e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de18e0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de18e0

// @f4 0x141de18f0
namespace f4m_141de18f0 {
extern unsigned char DAT_142e4e788[];

void* FUN_141de18f0()
{
    return DAT_142e4e788;
}
}   // namespace f4m_141de18f0

// @f4 0x141de1900
namespace f4m_141de1900 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e4e788[];

Object* FUN_141de1900(Object* apArg1)
{
    apArg1->m0 = DAT_142e4e788;
    return apArg1;
}
}   // namespace f4m_141de1900

// @f4 0x141de1910
namespace f4m_141de1910 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141de1910(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de1910

// @f4 0x141de1920
namespace f4m_141de1920 {
class hkbDelayedModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbDelayedModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de1920

// @f4 0x141de1930
namespace f4m_141de1930 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141de1930(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de1930

// @f4 0x141de1980
namespace f4m_141de1980 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141de1980(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de1980

// @f4 0x141de19f0
namespace f4m_141de19f0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ecf660(void* apThis);

void FUN_141de19f0(void* apThis)
{
	if (apThis)
		FUN_141ecf660(apThis);
}
}   // namespace f4m_141de19f0

// @f4 0x141de1a10
namespace f4m_141de1a10 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de1a10(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1a10

// @f4 0x141de1a20
namespace f4m_141de1a20 {
// src: REASONED 0x141de1a20

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbDetectCloseToGroundModifier
{
public:
    hkbDetectCloseToGroundModifier(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[120];
};

void* getDefaulthkbDetectCloseToGroundModifierName()
{
    hkbDetectCloseToGroundModifier data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}
}   // namespace f4m_141de1a20

// @f4 0x141de1a60
namespace f4m_141de1a60 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4ed40;

void FUN_141de1a60(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4ed40;
    }
}
}   // namespace f4m_141de1a60

// @f4 0x141de1a80
namespace f4m_141de1a80 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de1a80(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1a80

// @f4 0x141de1a90
namespace f4m_141de1a90 {
extern unsigned char DAT_142e4ed40[];

void* FUN_141de1a90()
{
    return DAT_142e4ed40;
}
}   // namespace f4m_141de1a90

// @f4 0x141de1aa0
namespace f4m_141de1aa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e4ed40[];

Object* FUN_141de1aa0(Object* apArg1)
{
    apArg1->m0 = DAT_142e4ed40;
    return apArg1;
}
}   // namespace f4m_141de1aa0

// @f4 0x141de1ab0
namespace f4m_141de1ab0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141de1ab0(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de1ab0

// @f4 0x141de1ac0
namespace f4m_141de1ac0 {
class hkbDetectCloseToGroundModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbDetectCloseToGroundModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de1ac0

// @f4 0x141de1ad0
namespace f4m_141de1ad0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141de1ad0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de1ad0

// @f4 0x141de1b20
namespace f4m_141de1b20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141de1b20(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de1b20

// @f4 0x141de1b90
namespace f4m_141de1b90 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ed0540(void* apThis);

void FUN_141de1b90(void* apThis)
{
	if (apThis)
		FUN_141ed0540(apThis);
}
}   // namespace f4m_141de1b90

// @f4 0x141de1bb0
namespace f4m_141de1bb0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de1bb0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1bb0

// @f4 0x141de1bc0
namespace f4m_141de1bc0 {
// src: PC_PDB_2019 0x141de1bc0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbDockingGenerator
{
public:
    hkbDockingGenerator(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xE0];
};

void* getVtablehkbDockingGenerator()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbDockingGenerator shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141de1bc0

// @f4 0x141de1c00
namespace f4m_141de1c00 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e4f518;

void FUN_141de1c00(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4f518;
    }
}
}   // namespace f4m_141de1c00

// @f4 0x141de1c20
namespace f4m_141de1c20 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141de1c20(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1c20

// @f4 0x141de1c30
namespace f4m_141de1c30 {
extern unsigned char DAT_142e4f518[];

void* FUN_141de1c30()
{
    return DAT_142e4f518;
}
}   // namespace f4m_141de1c30

// @f4 0x141de1c40
namespace f4m_141de1c40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e4f518[];

Object* FUN_141de1c40(Object* apArg1)
{
    apArg1->m0 = DAT_142e4f518;
    return apArg1;
}
}   // namespace f4m_141de1c40

// @f4 0x141de1c50
namespace f4m_141de1c50 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141de1c50(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de1c50

// @f4 0x141de1c60
namespace f4m_141de1c60 {
class hkbDockingGeneratorInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbDockingGeneratorInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de1c60

// @f4 0x141de1c70
namespace f4m_141de1c70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141de1c70(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de1c70

// @f4 0x141de1cc0
namespace f4m_141de1cc0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141de1cc0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de1cc0

// @f4 0x141de1d60
namespace f4m_141de1d60 {
// Empty stub: returns immediately without touching any state.
void FUN_141de1d60() {
}
}   // namespace f4m_141de1d60

// @f4 0x141de1d70
namespace f4m_141de1d70 {
// Empty stub: returns immediately without touching any state.
void FUN_141de1d70() {
}
}   // namespace f4m_141de1d70

// @f4 0x141de1da0
namespace f4m_141de1da0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de1da0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1da0

// @f4 0x141de1db0
namespace f4m_141de1db0 {
// src: REASONED 0x141de1db0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbEvaluateExpressionModifier
{
public:
    hkbEvaluateExpressionModifier(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[120];
};

void* getDefaulthkbEvaluateExpressionModifierName()
{
    hkbEvaluateExpressionModifier data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}
}   // namespace f4m_141de1db0

// @f4 0x141de1e00
namespace f4m_141de1e00 {
void FUN_1414b01c0();

void FUN_141de1e00(void)
{
    FUN_1414b01c0();
    return;
}
}   // namespace f4m_141de1e00

// @f4 0x141de1e10
namespace f4m_141de1e10 {
extern uint8_t DAT_142e4f9e0;

void FUN_141de1e10(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e4f9e0;
    }
}
}   // namespace f4m_141de1e10

// @f4 0x141de1e30
namespace f4m_141de1e30 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141de1e30(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de1e30

// @f4 0x141de1e40
namespace f4m_141de1e40 {
extern unsigned char DAT_142e4f9e0[];

void* FUN_141de1e40()
{
    return DAT_142e4f9e0;
}
}   // namespace f4m_141de1e40

// @f4 0x141de1e50
namespace f4m_141de1e50 {
void FUN_1414b01c0(void* entry);

struct Entry_141de1e50 {
    char unk00[0x18];
};

struct Table_141de1e50 {
    Entry_141de1e50 entries[1];
};

void FUN_141de1e50(Table_141de1e50* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        FUN_1414b01c0(&table->entries[index]);
    }
}
}   // namespace f4m_141de1e50

// @f4 0x141de1ed0
namespace f4m_141de1ed0 {
void FUN_1414b01b0(void*);

void* FUN_141de1ed0(void* apArg1)
{
    FUN_1414b01b0(apArg1);
    return apArg1;
}
}   // namespace f4m_141de1ed0

// @f4 0x141de1f00
namespace f4m_141de1f00 {
// src: PC_PDB_2019 0x141de1f00
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

struct hkbExpressionData
{
public:
	hkStringPtr m_member;
	char m_tail[16];

	~hkbExpressionData() {}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141de1f00
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkbExpressionData, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141de1f00

// @f4 0x141de1fa0
namespace f4m_141de1fa0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        hkMemoryAllocator* allocator = &DAT_14382a4d0;
        return *allocator;
    }
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

template <class T, class Allocator>
class hkArray
{
public:
    void clearAndDeallocate()
    {
        for (int i = m_size - 1; i >= 0; --i)
        {
            m_data[i].~T();
        }
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkbExpressionData
{
    hkStringPtr m_expression;
    int m_assignmentVariableIndex;
    int m_assignmentEventIndex;
    int8_t m_eventMode;
    bool m_raisedEvent;
    bool m_wasTrueInPreviousFrame;
};

// hkBaseObject vtable.
extern const void* DAT_142c4a7c0[];

// hkbExpressionDataArray: hkReferencedObject header, then the expression array.
struct hkbExpressionDataArray
{
    const void* const* vtable;
    uint32_t m_memSizeAndRefCount;
    hkArray<hkbExpressionData, hkContainerHeapAllocator> m_expressionsData;

    void FUN_141de1fa0();
};

// The destructor body: tear down the array, then fall back to the base vtable.
void hkbExpressionDataArray::FUN_141de1fa0()
{
    hkbExpressionData* data = m_expressionsData.m_data;
    for (int i = m_expressionsData.m_size - 1; i >= 0; --i)
    {
        data[i].~hkbExpressionData();
    }
    m_expressionsData.m_size = 0;
    if (m_expressionsData.m_capacityAndFlags >= 0)
    {
        hkContainerHeapAllocator::get().bufFree(m_expressionsData.m_data,
                                                (m_expressionsData.m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hkbExpressionData)));
    }
    m_expressionsData.m_data = 0;
    m_expressionsData.m_capacityAndFlags = 0x80000000;
    const void* const** slot = &vtable;
    *slot = DAT_142c4a7c0;
}
}   // namespace f4m_141de1fa0
