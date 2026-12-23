// src/f4staging/f4blk_141980000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141986080
namespace f4m_141986080 {
extern unsigned char DAT_145b082b0[];

void* FUN_141986080()
{
    return DAT_145b082b0;
}
}   // namespace f4m_141986080

// @f4 0x141986090
namespace f4m_141986090 {
extern unsigned char DAT_145b08030[];

void* FUN_141986090()
{
    return DAT_145b08030;
}
}   // namespace f4m_141986090

// @f4 0x1419860a0
namespace f4m_1419860a0 {
extern unsigned char DAT_145b08130[];

void* FUN_1419860a0()
{
    return DAT_145b08130;
}
}   // namespace f4m_1419860a0

// @f4 0x1419860b0
namespace f4m_1419860b0 {
extern unsigned char DAT_145b080b0[];

void* FUN_1419860b0()
{
    return DAT_145b080b0;
}
}   // namespace f4m_1419860b0

// @f4 0x1419860c0
namespace f4m_1419860c0 {
extern unsigned char DAT_145b081b0[];

void* FUN_1419860c0()
{
    return DAT_145b081b0;
}
}   // namespace f4m_1419860c0

// @f4 0x1419860d0
namespace f4m_1419860d0 {
extern unsigned char DAT_145b07f30[];

void* FUN_1419860d0()
{
    return DAT_145b07f30;
}
}   // namespace f4m_1419860d0

// @f4 0x1419860e0
namespace f4m_1419860e0 {
extern uint8_t DAT_142dbecb0;

void FUN_1419860e0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dbecb0;
    }
}
}   // namespace f4m_1419860e0

// @f4 0x141986100
namespace f4m_141986100 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141986100(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141986100

// @f4 0x141986110
namespace f4m_141986110 {
extern unsigned char DAT_142dbecb0[];

void* FUN_141986110()
{
    return DAT_142dbecb0;
}
}   // namespace f4m_141986110

// @f4 0x141986120
namespace f4m_141986120 {
extern uint8_t DAT_142dcc208;

void FUN_141986120(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dcc208;
    }
}
}   // namespace f4m_141986120

// @f4 0x141986140
namespace f4m_141986140 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141986140(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141986140

// @f4 0x141986150
namespace f4m_141986150 {
extern unsigned char DAT_142dcc208[];

void* FUN_141986150()
{
    return DAT_142dcc208;
}
}   // namespace f4m_141986150

// @f4 0x141986160
namespace f4m_141986160 {
extern uint8_t DAT_142de1be0;

void FUN_141986160(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de1be0;
    }
}
}   // namespace f4m_141986160

// @f4 0x141986180
namespace f4m_141986180 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141986180(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141986180

// @f4 0x141986190
namespace f4m_141986190 {
extern unsigned char DAT_142de1be0[];

void* FUN_141986190()
{
    return DAT_142de1be0;
}
}   // namespace f4m_141986190

// @f4 0x1419861a0
namespace f4m_1419861a0 {
extern void* DAT_142de1c08;

void FUN_1414b01b0(void* p);

void FUN_1419861a0(void* self)
{
    if (self != 0)
    {
        *(void**)self = &DAT_142de1c08;
        FUN_1414b01b0((char*)self + 0x10);
    }
}
}   // namespace f4m_1419861a0

// @f4 0x1419861d0
namespace f4m_1419861d0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_1419861d0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419861d0

// @f4 0x1419861e0
namespace f4m_1419861e0 {
// src: PC_PDB_2019 0x1419861e0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

private:
    char m_pad[8];
};

class hkbNamedEventPayload
{
public:
    hkbNamedEventPayload(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

    virtual void Slot0();

private:
    char m_pad[8];
    hkStringPtr m_name;
};

const void* getVtablehkbNamedEventPayload()
{
    hkbNamedEventPayload u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_1419861e0

// @f4 0x141986210
namespace f4m_141986210 {
// src: PC_PDB_2019 0x141986210
extern "C" void FUN_1414b01b0(void* self);
extern const unsigned char DAT_142de1c08[];
extern const unsigned char DAT_142de1c58[];

struct hkbNamedIntEventPayload {
    const void* m_vtable;       // +0x00
    const void* m_pad;          // +0x08
    const void* m_name;         // +0x10
};

void FUN_141986210(hkbNamedIntEventPayload* p)
{
    if (!p)
        return;
    p->m_vtable = DAT_142de1c08;
    FUN_1414b01b0(&p->m_name);
    p->m_vtable = DAT_142de1c58;
}
}   // namespace f4m_141986210

// @f4 0x141986250
namespace f4m_141986250 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141986250(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141986250

// @f4 0x141986260
namespace f4m_141986260 {
extern unsigned char DAT_142de1c08[];
extern unsigned char DAT_142de1c58[];

// src: PC_PDB_2019 0x141986260
extern "C" void* FUN_1414b01b0(void* out, int zero);

struct U_141986260 {
    void* vt;
    void* pad;
    unsigned char rest[8];
};

void* FUN_141986260()
{
    U_141986260 u;
    u.vt = DAT_142de1c08;
    FUN_1414b01b0(u.rest, 0);
    return DAT_142de1c58;
}
}   // namespace f4m_141986260

// @f4 0x141986290
namespace f4m_141986290 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142de1c08[];
extern unsigned char DAT_142de1c30[];
void FUN_1414b01b0(void*);

void FUN_141986290(Object* apArg1)
{
    if (apArg1 != 0)
    {
        apArg1->m0 = DAT_142de1c08;
        FUN_1414b01b0(&apArg1->m10);
        apArg1->m0 = DAT_142de1c30;
    }
}
}   // namespace f4m_141986290

// @f4 0x1419862d0
namespace f4m_1419862d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1419862d0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419862d0

// @f4 0x1419862e0
namespace f4m_1419862e0 {
extern unsigned char DAT_142de1c08[];
extern unsigned char DAT_142de1c30[];

// src: PC_PDB_2019 0x1419862e0
extern "C" void* FUN_1414b01b0(void* out, int zero);

struct U_1419862e0 {
    void* vt;
    void* pad;
    unsigned char rest[8];
};

void* FUN_1419862e0()
{
    U_1419862e0 u;
    u.vt = DAT_142de1c08;
    FUN_1414b01b0(u.rest, 0);
    return DAT_142de1c30;
}
}   // namespace f4m_1419862e0

// @f4 0x141986310
namespace f4m_141986310 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag) throw();
    const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};

class hkbEventPayload : public hkReferencedObject
{
public:
    virtual ~hkbEventPayload();
};

class hkbNamedEventPayload : public hkbEventPayload
{
public:
    hkbNamedEventPayload(hkFinishLoadedObjectFlag flag) throw() : m_name(flag) {}
    virtual ~hkbNamedEventPayload();
    hkStringPtr m_name;                 // 0x10
};

class hkbNamedStringEventPayload : public hkbNamedEventPayload
{
public:
    hkbNamedStringEventPayload(hkFinishLoadedObjectFlag flag) throw() : hkbNamedEventPayload(flag), m_data(flag) {}
    virtual ~hkbNamedStringEventPayload();
    hkStringPtr m_data;                 // 0x18
};

// src: PC_PDB_2019 0x141986310
void finishLoadedObjecthkbNamedStringEventPayload(void* p, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    if (p)
        new (p) hkbNamedStringEventPayload(flag);
}
}   // namespace f4m_141986310

// @f4 0x141986360
namespace f4m_141986360 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141986360(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141986360

// @f4 0x141986370
namespace f4m_141986370 {
// addr: 0x141986370
// src: RTTI (hkbNamedStringEventPayload finish-constructed vtable getter)

struct hkFinishLoadedObjectFlag_141986370
{
    int m_finishing;
};

struct NamedStringEventPayload_141986370
{
    const void* vtable;
    uint64_t m_memSizeAndRefCount;
    const char* m_name;
    const char* m_data;
};

extern "C" {
    void FUN_1414b01b0(void* self, hkFinishLoadedObjectFlag_141986370 flag);
    extern const void* const DAT_142de1c08[];
    extern const void* const DAT_142de1c80[];
}

const void* FUN_141986370()
{
    NamedStringEventPayload_141986370 payload;
    hkFinishLoadedObjectFlag_141986370 flag;

    flag.m_finishing = 0;
    payload.vtable = DAT_142de1c08;
    FUN_1414b01b0(&payload.m_name, flag);
    payload.vtable = DAT_142de1c80;
    FUN_1414b01b0(&payload.m_data, flag);
    return payload.vtable;
}
}   // namespace f4m_141986370

// @f4 0x1419863c0
namespace f4m_1419863c0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142de1bb8;

void FUN_1419863c0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de1bb8;
    }
}
}   // namespace f4m_1419863c0

// @f4 0x1419863e0
namespace f4m_1419863e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1419863e0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419863e0

// @f4 0x1419863f0
namespace f4m_1419863f0 {
extern unsigned char DAT_142de1bb8[];

void* FUN_1419863f0()
{
    return DAT_142de1bb8;
}
}   // namespace f4m_1419863f0

// @f4 0x141986400
namespace f4m_141986400 {
extern void* DAT_142dbecd8;

void FUN_1414b01b0(void* p);

void FUN_141986400(void* self)
{
    if (self != 0)
    {
        *(void**)self = &DAT_142dbecd8;
        FUN_1414b01b0((char*)self + 0x10);
    }
}
}   // namespace f4m_141986400

// @f4 0x141986430
namespace f4m_141986430 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141986430(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141986430

// @f4 0x1419864f0
namespace f4m_1419864f0 {
// src: PC_PDB_2019 0x1419864f0
// hkbNamedRealEventPayload's constructor (the same code serves the int payload, whose vtable is stored last).
class hkFinishLoadedObjectFlag {
public:
	int m_finishing;
};

class hkStringPtr {
public:
	hkStringPtr(hkFinishLoadedObjectFlag flag) throw();
	const char *m_stringAndFlag;
};

class hkbEventPayload {
public:
	virtual ~hkbEventPayload();
	void *refCountAndSize;
};

class hkbNamedEventPayload : public hkbEventPayload {
public:
	hkbNamedEventPayload(hkFinishLoadedObjectFlag flag) : m_name(flag) {}
	hkStringPtr m_name;
};

class hkbNamedIntEventPayload : public hkbNamedEventPayload {
public:
	hkbNamedIntEventPayload(hkFinishLoadedObjectFlag flag) : hkbNamedEventPayload(flag) {}
	int m_data;
};

hkbNamedIntEventPayload *FUN_1419864f0(hkbNamedIntEventPayload *self, hkFinishLoadedObjectFlag flag)
{
	self->hkbNamedIntEventPayload::hkbNamedIntEventPayload(flag);
	return self;
}
}   // namespace f4m_1419864f0

// @f4 0x141986520
namespace f4m_141986520 {
// src: PC_PDB_2019 0x141986520

// hkStringPtr's finish-loaded constructor: an empty string pointer.
extern "C" void FUN_1414b01b0(void* self);

// The two vtables, written out because the staging pack declares no shared types for this unit.
extern const void* const DAT_142de1c08[];
extern const void* const DAT_142de1c30[];

struct hkFinishLoadedObjectFlag {
    int m_finishing;
};

struct hkbNamedEventPayload {
    virtual ~hkbNamedEventPayload();
    void* unk08;
};

struct hkStringPtr {
    void* unk00;
};

struct hkbNamedRealEventPayload : hkbNamedEventPayload {
    hkStringPtr m_name;
    float m_data;
    hkbNamedRealEventPayload(hkFinishLoadedObjectFlag flag);
};

// A finish-loaded constructor: the base vtable is installed, the name's string pointer is
// constructed in place, then the final vtable replaces the base one before returning this.
hkbNamedRealEventPayload::hkbNamedRealEventPayload(hkFinishLoadedObjectFlag flag)
{
    *(const void**)(this) = DAT_142de1c08;
    FUN_1414b01b0(&m_name);
    *(const void**)(this) = DAT_142de1c30;
}
}   // namespace f4m_141986520

// @f4 0x141986550
namespace f4m_141986550 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag) throw();
    const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};

class hkbEventPayload : public hkReferencedObject
{
public:
    virtual ~hkbEventPayload();
};

class hkbNamedEventPayload : public hkbEventPayload
{
public:
    hkbNamedEventPayload(hkFinishLoadedObjectFlag flag) throw() : m_name(flag) {}
    virtual ~hkbNamedEventPayload();
    hkStringPtr m_name;                 // 0x10
};

class hkbNamedStringEventPayload : public hkbNamedEventPayload
{
public:
    hkbNamedStringEventPayload(hkFinishLoadedObjectFlag flag) throw();
    virtual ~hkbNamedStringEventPayload();
    hkStringPtr m_data;                 // 0x18
};

// src: PC_PDB_2019 0x141986550
hkbNamedStringEventPayload::hkbNamedStringEventPayload(hkFinishLoadedObjectFlag flag) throw()
    : hkbNamedEventPayload(flag), m_data(flag)
{
}
}   // namespace f4m_141986550

// @f4 0x1419865e0
namespace f4m_1419865e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
void FUN_1414b01c0(void*);

void* FUN_1419865e0(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1419865e0

// @f4 0x141986610
namespace f4m_141986610 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
void FUN_1414b01c0(void*);

void* FUN_141986610(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141986610

// @f4 0x141986640
namespace f4m_141986640 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
void FUN_1414b01c0(void*);

void* FUN_141986640(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141986640

// @f4 0x141986670
namespace f4m_141986670 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142c4a7c0[];
void FUN_1414b01c0(void*);

void* FUN_141986670(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m18);
    FUN_1414b01c0(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141986670

// @f4 0x141986740
namespace f4m_141986740 {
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

void FUN_141986740(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141986740

// @f4 0x141986790
namespace f4m_141986790 {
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

void FUN_141986790(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141986790

// @f4 0x1419867e0
namespace f4m_1419867e0 {
// src: PC_PDB_2019 0x1419867e0

// Thread-local storage lookup, imported from the system DLL.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok's memory allocator interface: a payload is handed back with blockFree.
class MemoryAllocator
{
public:
    virtual ~MemoryAllocator();                    // 0x00
    virtual void* BlockAlloc(int numBytes);        // 0x08
    virtual void BlockFree(void* p, int numBytes); // 0x10
};

// The per-thread memory state; the allocator the thread allocates from hangs
// off it.
class ThreadMemory
{
public:
    unsigned char unknown_00[0x58]; // 0x00: thread memory state
    MemoryAllocator* pAllocator;    // 0x58
};

// The TLS index of the thread memory state.
extern unsigned long DAT_145b02960;

class hkbNamedIntEventPayload
{
public:
    static void operator delete(void* p, unsigned __int64 nbytes);

private:
    unsigned char unknown_00[0x0a]; // 0x00: event payload header
    unsigned short m_sizeHint;      // 0x0a
    unsigned char unknown_0c[0x0c]; // 0x0c
    int m_data;                     // 0x18
};

// Returns the payload's block to the thread's allocator, with the size the
// payload itself records when it carries one.
void hkbNamedIntEventPayload::operator delete(void* p, unsigned __int64 nbytes)
{
    hkbNamedIntEventPayload* pThis = static_cast<hkbNamedIntEventPayload*>(p);
    unsigned int numBytes = static_cast<unsigned int>(nbytes);
    unsigned short hint = pThis->m_sizeHint;
    if (hint != 0xFFFF)
        numBytes = hint;

    ThreadMemory* pThreadMemory = static_cast<ThreadMemory*>(TlsGetValue(DAT_145b02960));
    pThreadMemory->pAllocator->BlockFree(p, numBytes);
}
}   // namespace f4m_1419867e0

// @f4 0x141986830
namespace f4m_141986830 {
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

void FUN_141986830(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141986830

// @f4 0x141986880
namespace f4m_141986880 {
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

void FUN_141986880(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141986880

// @f4 0x1419868d0
namespace f4m_1419868d0 {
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

void FUN_1419868d0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419868d0

// @f4 0x141986920
namespace f4m_141986920 {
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

hkObj* target_141986920(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141986920

// @f4 0x1419869f0
namespace f4m_1419869f0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkbNamedIntEventPayload;
struct hkMemoryRouter;
struct hkMemoryAllocator;

struct hkbNamedIntEventPayload
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short m_memSize; // +0xa, upper half of m_memSizeAndRefCount
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct hkMemoryRouter
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m_heap; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void vf1();
    virtual void* blockFree(void*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142c4a7c0[];
void* FUN_1414b01c0(void*, int);
extern "C" __declspec(dllimport) hkMemoryRouter* __stdcall TlsGetValue(int);

// src: PC_PDB_2019 0x1419869f0 (hkbNamedIntEventPayload vector deleting destructor)
void* hkbNamedIntEventPayload_VectorDeletingDestructor(hkbNamedIntEventPayload* self, int flags)
{
    FUN_1414b01c0(&self->m10, flags);
    self->m0 = DAT_142c4a7c0;
    int value5 = flags;
    if ((flags & 1) != 0)
    {
        int value2 = 0x20;
        if (self->m_memSize != 0xffff)
        {
            value2 = self->m_memSize;
        }
        hkMemoryRouter* result2 = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
        result2->m_heap->blockFree(self, value2);
        value5 = value2;
    }
    return self;
}
}   // namespace f4m_1419869f0

// @f4 0x141986a60
namespace f4m_141986a60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142c4a7c0[];
void* FUN_1414b01c0(void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* FUN_141986a60(Object* apArg1, int apArg2)
{
    FUN_1414b01c0(&apArg1->m10, apArg2);
    apArg1->m0 = DAT_142c4a7c0;
    int value5 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value2 = 0x20;
        if (apArg1->ma != 0xffff)
        {
            value2 = apArg1->ma;
        }
        Object2* result2 = (Object2*)TlsGetValue(DAT_145b02960);
        result2->m58->vf2(apArg1, value2);
        value5 = value2;
    }
    return apArg1;
}
}   // namespace f4m_141986a60

// @f4 0x141986b40
namespace f4m_141986b40 {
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

hkObj* target_141986b40(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141986b40

// @f4 0x141986bf0
namespace f4m_141986bf0 {
struct hkStringMapOperations {};

template <typename Ops, typename Alloc>
class hkCachedHashMap {
public:
    hkCachedHashMap(Ops ops) throw();
    char m_storage[24];
};

template <typename T>
struct hkaArrayView {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getSize() const { return m_size; }
    const T* begin() const { return m_data; }
};

class hkaSkeleton : public hkReferencedObject {
public:
    char m_name[8];
    hkaArrayView<short> m_parentIndices;
    hkaArrayView<char> m_bones;
    char m_pad[0x78 - 0x38 - 8 + 8];
    hkaArrayView<char> m_partitions;
};

class hkaMirroredSkeleton : public hkReferencedObject {
public:
    hkaMirroredSkeleton(const hkaSkeleton* skeleton) throw();

    short* m_bonePairMap;
    short* m_partitionPairMap;
    const hkaSkeleton* m_skeleton;
    const short* m_parentIndices;
    int m_numBones;
    hkQuaternionf* m_boneInvariants;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_annotationNameMap;
    const void* m_partitions;
    short m_numPartitions;
};

extern const hkQuaternionf DAT_143828650;

template <typename T>
static __forceinline T* hkAllocateChunk(int numElements)
{
    return (T*)hkMemoryRouter::alignedAlloc(hkMemoryRouter::getInstance().heap(), numElements * (int)sizeof(T), 16);
}

// src: PC_PDB_2019 0x141986bf0
hkaMirroredSkeleton::hkaMirroredSkeleton(const hkaSkeleton* skeleton) throw()
    : m_skeleton(skeleton),
      m_parentIndices(skeleton->m_parentIndices.begin()),
      m_annotationNameMap(hkStringMapOperations())
{
    m_numPartitions = (short)(signed char)skeleton->m_partitions.getSize();
    m_partitions = skeleton->m_partitions.begin();
    m_partitionPairMap = hkAllocateChunk<short>(m_numPartitions);
    for (signed char p = 0; p < m_numPartitions; p++)
        m_partitionPairMap[p] = p;

    int numBones = skeleton->m_bones.getSize();
    m_numBones = numBones;
    m_bonePairMap = hkAllocateChunk<short>(numBones);
    m_boneInvariants = hkAllocateChunk<hkQuaternionf>(m_numBones + 1);
    for (short i = 0; i < m_numBones; i++) {
        m_bonePairMap[i] = i;
        m_boneInvariants[i] = DAT_143828650;
    }
    m_boneInvariants[m_numBones] = DAT_143828650;
}
}   // namespace f4m_141986bf0

// @f4 0x141986d50
namespace f4m_141986d50 {
extern uint8_t DAT_142c4a7c0[];
extern uint8_t DAT_142de1e68[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1414ae9c0(uint64_t, uint64_t);
extern void FUN_1417c8910(uint64_t);

void FUN_141986d50(uint64_t *argument1)
{
  uint64_t value1;
  int64_t value2;

  value1 = argument1[3];
  *argument1 = reinterpret_cast<uint64_t>(DAT_142de1e68);
  value2 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  FUN_1414ae9c0((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value1));
  value1 = argument1[2];
  value2 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  FUN_1414ae9c0((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value1));
  value1 = argument1[7];
  value2 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  FUN_1414ae9c0((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value1));
  FUN_1417c8910((uint64_t)(argument1 + 8));
  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  return;
}
}   // namespace f4m_141986d50

// @f4 0x141986e20
namespace f4m_141986e20 {
void FUN_141986e40(void*, void*, int, unsigned char);

void FUN_141986e20(void* apArg1, void* apArg2)
{
    FUN_141986e40(apArg1, apArg2, 0, 1);
}
}   // namespace f4m_141986e20
