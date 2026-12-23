// src/f4staging/f4blk_141c70000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141c77000
namespace f4m_141c77000 {
struct DispatchObject141c77000 { const void* dispatch; };
extern const char DAT_142e2bee8[];
void FUN_141c65180(DispatchObject141c77000* self);

DispatchObject141c77000* FUN_141c77000(DispatchObject141c77000* self)
{
    FUN_141c65180(self);
    self->dispatch = DAT_142e2bee8;
    return self;
}
}   // namespace f4m_141c77000

// @f4 0x141c77030
namespace f4m_141c77030 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c76e30();

void FUN_141c77030(void)
{
    FUN_141c76e30();
    return;
}
}   // namespace f4m_141c77030

// @f4 0x141c77050
namespace f4m_141c77050 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c65250(void*, int);

void* FUN_141c77050(void* apArg1, int apArg2)
{
    FUN_141c65250(apArg1, apArg2);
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
}   // namespace f4m_141c77050

// @f4 0x141c770b0
namespace f4m_141c770b0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c270;

class NiPSysPositionModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysPositionModifier::GetRTTI() const
{
    return &DAT_145c0c270;
}
}   // namespace f4m_141c770b0

// @f4 0x141c771a0
namespace f4m_141c771a0 {
// NiPSysRadialFieldModifier::LoadBinary (vtable slot 27): loads the base
// field-modifier data, then the radial type.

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
struct NiPSysRadialFieldModifier
{
	char pad00[0x50];
	uint32_t radialType;  // +0x50
};

void FUN_141c80340(NiPSysRadialFieldModifier* self, NiStream* stream);

void FUN_141c771a0(NiPSysRadialFieldModifier* self, NiStream* stream)
{
	FUN_141c80340(self, stream);
	StreamRead(stream, &self->radialType, 4);
}
}   // namespace f4m_141c771a0

// @f4 0x141c771f0
namespace f4m_141c771f0 {
void FUN_141c80410();

void FUN_141c771f0(void)
{
    FUN_141c80410();
    return;
}
}   // namespace f4m_141c771f0

// @f4 0x141c77200
namespace f4m_141c77200 {
void FUN_141c80450();

void FUN_141c77200(void)
{
    FUN_141c80450();
    return;
}
}   // namespace f4m_141c77200

// @f4 0x141c77210
namespace f4m_141c77210 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x50.  src: reasoned name
struct Record {
    char unknown000[0x50];
    uint32_t value;

    void FUN_141c77210(File* file);
};

void FUN_141c80460(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141c77210(File* file)
{
    FUN_141c80460(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141c77210

// @f4 0x141c77260
namespace f4m_141c77260 {
// NiPSysRadialFieldModifier::IsEqual (vtable slot 31): equal when the base
// field-modifier data matches.

struct NiPSysRadialFieldModifier;

bool FUN_141c80520(NiPSysRadialFieldModifier* self, NiPSysRadialFieldModifier* other);

bool FUN_141c77260(NiPSysRadialFieldModifier* self, NiPSysRadialFieldModifier* other)
{
	if (!FUN_141c80520(self, other))
		return false;
	return true;
}
}   // namespace f4m_141c77260

// @f4 0x141c77760
namespace f4m_141c77760 {
// NiPSysRadialFieldModifier::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
void FUN_141c65080(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        FUN_141b10830(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct NiPSysRadialFieldModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void FUN_141c77760(NiPSysRadialFieldModifier* self, NiCloningProcess* cloning)
{
    FUN_141c65080((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysRadialFieldModifier* dest = (NiPSysRadialFieldModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace f4m_141c77760

// @f4 0x141c77870
namespace f4m_141c77870 {
// The constructor of NiPSysRadialFieldModifier: builds the base part, sets its own vtable and clears the 32-bit value at +0x50.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141c80760, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_141c77870 {
public:
    Base_141c77870() { FUN_141c80760(); }
    virtual ~Base_141c77870();

    void FUN_141c80760();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
};

// src: RTTI
class NiPSysRadialFieldModifier : public Base_141c77870 {
public:
    NiPSysRadialFieldModifier();
    virtual ~NiPSysRadialFieldModifier();

    uint32_t value;  // 50
};

NiPSysRadialFieldModifier::NiPSysRadialFieldModifier() : value(0)
{
}
}   // namespace f4m_141c77870

// @f4 0x141c77b70
namespace f4m_141c77b70 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c77280();

void FUN_141c77b70(void)
{
    FUN_141c77280();
    return;
}
}   // namespace f4m_141c77b70

// @f4 0x141c77b90
namespace f4m_141c77b90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c65250(void*, int);

void* FUN_141c77b90(void* apArg1, int apArg2)
{
    FUN_141c65250(apArg1, apArg2);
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
}   // namespace f4m_141c77b90

// @f4 0x141c77bf0
namespace f4m_141c77bf0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c288;

class NiPSysRadialFieldModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysRadialFieldModifier::GetRTTI() const
{
    return &DAT_145c0c288;
}
}   // namespace f4m_141c77bf0

// @f4 0x141c77c00
namespace f4m_141c77c00 {
struct Cls_141c77c00 {
    uint8_t unk00[0x50];
    float value;
};

extern "C" float DAT_142c48d60;

extern "C" void FUN_141c77c00(Cls_141c77c00* self, float v)
{
    self->value = v;
    float x = 0.0f;
    if (v >= 0.0f) {
        x = v;
    }
    float limit = DAT_142c48d60;
    self->value = x;
    if (x > limit) {
        self->value = limit;
    } else {
        self->value = x;
    }
}
}   // namespace f4m_141c77c00

// @f4 0x141c77d10
namespace f4m_141c77d10 {
void FUN_141ba6580();

void FUN_141c77d10(void)
{
    FUN_141ba6580();
    return;
}
}   // namespace f4m_141c77d10

// @f4 0x141c77d20
namespace f4m_141c77d20 {
void FUN_141ba6680();

void FUN_141c77d20(void)
{
    FUN_141ba6680();
    return;
}
}   // namespace f4m_141c77d20

// @f4 0x141c77d30
namespace f4m_141c77d30 {
void FUN_141ba66e0();

void FUN_141c77d30(void)
{
    FUN_141ba66e0();
    return;
}
}   // namespace f4m_141c77d30

// @f4 0x141c77d40
namespace f4m_141c77d40 {
void FUN_141ba6730();

void FUN_141c77d40(void)
{
    FUN_141ba6730();
    return;
}
}   // namespace f4m_141c77d40

// @f4 0x141c77d50
namespace f4m_141c77d50 {
void FUN_141ba6840();

void FUN_141c77d50(void)
{
    FUN_141ba6840();
    return;
}
}   // namespace f4m_141c77d50

// @f4 0x141c77d60
namespace f4m_141c77d60 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct TimeController
{
    const void* const* vtable;
    uint32_t refCount;
    uint32_t controllerId;
    uint16_t flags;
    float frequency;
    float phase;
    float startTime;
    float stopTime;
    float lastTime;
    float scaledTime;
    float currentTime;
    float previousTime;
    TimeController* next;
    void* target;
};

struct NiPSysResetOnLoopCtlr : TimeController
{
    float lastResetTime;
};

extern const void* DAT_142e2c208[];
TimeController* FUN_141ba68d0(TimeController* controller);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

NiPSysResetOnLoopCtlr* FUN_141c77d60()
{
    AllocationContextScope scope;
    scope.Enter(0x3e);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    NiPSysResetOnLoopCtlr* controller = static_cast<NiPSysResetOnLoopCtlr*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysResetOnLoopCtlr), 0, false));
    if (controller)
    {
        FUN_141ba68d0(controller);
        controller->lastResetTime = -FLT_MAX;
        controller->vtable = DAT_142e2c208;
    }
    scope.Leave();
    return controller;
}
}   // namespace f4m_141c77d60

// @f4 0x141c77e10
namespace f4m_141c77e10 {
struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned int uiValue;
};
extern void* DAT_142e2c208[];
void FUN_141ba68d0(Object* apThis);

Object* FUN_141c77e10(Object* apThis)
{
	FUN_141ba68d0(apThis);
	apThis->pVtable = DAT_142e2c208;
	apThis->uiValue = 0xff7fffff;
	return apThis;
}
}   // namespace f4m_141c77e10

// @f4 0x141c77eb0
namespace f4m_141c77eb0 {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node DAT_145c0bd50;

bool FUN_141c77eb0(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &DAT_145c0bd50)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace f4m_141c77eb0

// @f4 0x141c77f00
namespace f4m_141c77f00 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c77d60();

void FUN_141c77f00(void)
{
    FUN_141c77d60();
    return;
}
}   // namespace f4m_141c77f00

// @f4 0x141c77f20
namespace f4m_141c77f20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141ba6950(void*, int);

void* FUN_141c77f20(void* apArg1, int apArg2)
{
    FUN_141ba6950(apArg1, apArg2);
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
}   // namespace f4m_141c77f20

// @f4 0x141c77f80
namespace f4m_141c77f80 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c2a0;

class NiPSysResetOnLoopCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysResetOnLoopCtlr::GetRTTI() const
{
    return &DAT_145c0c2a0;
}
}   // namespace f4m_141c77f80
