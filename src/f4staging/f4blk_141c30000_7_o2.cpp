// src/f4staging/f4blk_141c30000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>

// @f4 0x141c37000
namespace f4m_141c37000 {
void FUN_141c55c40();

void FUN_141c37000(void)
{
    FUN_141c55c40();
    return;
}
}   // namespace f4m_141c37000

// @f4 0x141c37010
namespace f4m_141c37010 {
struct MemoryManager;
struct Object;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141c55c40(Object* object);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void FreeObject(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

Object* FUN_141c37010(Object* object, uint32_t deletionFlags)
{
    FUN_141c55c40(object);
    if (deletionFlags & 1)
        FreeObject(object);
    return object;
}
}   // namespace f4m_141c37010

// @f4 0x141c37070
namespace f4m_141c37070 {
struct NiRTTI;
extern const NiRTTI DAT_145c0b978;

class NiBSplineCompColorInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineCompColorInterpolator::GetRTTI() const
{
    return &DAT_145c0b978;
}
}   // namespace f4m_141c37070

// @f4 0x141c37080
namespace f4m_141c37080 {
void FUN_141c2bd50();

void FUN_141c37080(void)
{
    FUN_141c2bd50();
    return;
}
}   // namespace f4m_141c37080

// @f4 0x141c37090
namespace f4m_141c37090 {
void FUN_141c2bd70();

void FUN_141c37090(void)
{
    FUN_141c2bd70();
    return;
}
}   // namespace f4m_141c37090

// @f4 0x141c370a0
namespace f4m_141c370a0 {
void FUN_141c2bd90();

void FUN_141c370a0(void)
{
    FUN_141c2bd90();
    return;
}
}   // namespace f4m_141c370a0

// @f4 0x141c370b0
namespace f4m_141c370b0 {
void FUN_141c2bd60();

void FUN_141c370b0(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c370b0

// @f4 0x141c370c0
namespace f4m_141c370c0 {
void FUN_141c2bd40();

void FUN_141c370c0(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c370c0

// @f4 0x141c371c0
namespace f4m_141c371c0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
};

void FUN_141c38640();

void FUN_141c371c0(Object* apThis, Arg1* apArg1)
{
	FUN_141c38640();
	apArg1->u38 = apThis->u38;
	unsigned int v0 = apThis->u3c;
	apArg1->u3c = v0;
}
}   // namespace f4m_141c371c0

// @f4 0x141c37200
namespace f4m_141c37200 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 8-byte field at +0x38.  src: reasoned name
struct Record {
    char unknown000[0x38];
    uint64_t value;

    void FUN_141c37200(File* file);
};

void FUN_141c38680(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141c37200(File* file)
{
    FUN_141c38680(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 8);
}
}   // namespace f4m_141c37200

// @f4 0x141c37250
namespace f4m_141c37250 {
void FUN_141c386f0();

void FUN_141c37250(void)
{
    FUN_141c386f0();
    return;
}
}   // namespace f4m_141c37250

// @f4 0x141c37260
namespace f4m_141c37260 {
unsigned char FUN_141c38700();

bool FUN_141c37260()
{
    unsigned char result = FUN_141c38700();
    return result != 0;
}
}   // namespace f4m_141c37260

// @f4 0x141c37280
namespace f4m_141c37280 {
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

// A record with a 8-byte field at +0x38.  src: reasoned name
struct Record {
    char unknown000[0x38];
    uint64_t value;

    void FUN_141c37280(File* file);
};

void FUN_141c38720(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141c37280(File* file)
{
    FUN_141c38720(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 8);
}
}   // namespace f4m_141c37280

// @f4 0x141c373f0
namespace f4m_141c373f0 {
struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
};
void FUN_141c388a0(Object* apThis);
extern void* DAT_142e20e88[];

Object* FUN_141c373f0(Object* apThis)
{
	FUN_141c388a0(apThis);
	apThis->pVtable = DAT_142e20e88;
	apThis->u38 = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace f4m_141c373f0

// @f4 0x141c37430
namespace f4m_141c37430 {
struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
};
void FUN_141c388e0(Object* apThis);
extern void* DAT_142e20e88[];

Object* FUN_141c37430(Object* apThis)
{
	FUN_141c388e0(apThis);
	apThis->pVtable = DAT_142e20e88;
	apThis->u38 = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace f4m_141c37430

// @f4 0x141c375a0
namespace f4m_141c375a0 {
class NiBSplineCompFloatInterpolator;

bool FUN_141c375a0(const NiBSplineCompFloatInterpolator*)
{
    return true;
}
}   // namespace f4m_141c375a0

// @f4 0x141c375b0
namespace f4m_141c375b0 {
void FUN_141c37330();

void FUN_141c375b0(void)
{
    FUN_141c37330();
    return;
}
}   // namespace f4m_141c375b0

// @f4 0x141c375c0
namespace f4m_141c375c0 {
void FUN_141c55c40();

void FUN_141c375c0(void)
{
    FUN_141c55c40();
    return;
}
}   // namespace f4m_141c375c0

// @f4 0x141c375d0
namespace f4m_141c375d0 {
void FUN_141c55c40();

void FUN_141c375d0(void)
{
    FUN_141c55c40();
    return;
}
}   // namespace f4m_141c375d0

// @f4 0x141c375e0
namespace f4m_141c375e0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct Object141c375e0;

void FUN_141c55c40(Object141c375e0* object);

// Deleting destructor: destroys the object and frees it when asked to.
Object141c375e0* FUN_141c375e0(Object141c375e0* object, uint32_t flags)
{
    FUN_141c55c40(object);
    if (flags & 1)
        FUN_141b0f2e0(GetMemoryManager(), object, false);
    return object;
}
}   // namespace f4m_141c375e0

// @f4 0x141c37640
namespace f4m_141c37640 {
struct NiRTTI;
extern const NiRTTI DAT_145c0b988;

class NiBSplineCompFloatInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineCompFloatInterpolator::GetRTTI() const
{
    return &DAT_145c0b988;
}
}   // namespace f4m_141c37640

// @f4 0x141c37650
namespace f4m_141c37650 {
void FUN_141c2bd80();

void FUN_141c37650(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c37650

// @f4 0x141c37660
namespace f4m_141c37660 {
// src: PC_PDB_2019 0x141c37660
class NiObjectNET;

class NiInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);
};

class NiBSplineFloatInterpolator : public NiInterpolator
{
};

class NiBSplineCompFloatInterpolator : public NiBSplineFloatInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue) override;
};

// src: PC_PDB_2019 0x141c37660
bool NiBSplineCompFloatInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue)
{
    return NiInterpolator::Update(fTime, pkInterpTarget, kValue);
}
}   // namespace f4m_141c37660

// @f4 0x141c37670
namespace f4m_141c37670 {
void FUN_141c2bd90();

void FUN_141c37670(void)
{
    FUN_141c2bd90();
    return;
}
}   // namespace f4m_141c37670

// @f4 0x141c37680
namespace f4m_141c37680 {
void FUN_141c2bd60();

void FUN_141c37680(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c37680

// @f4 0x141c37690
namespace f4m_141c37690 {
void FUN_141c2bd40();

void FUN_141c37690(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c37690

// @f4 0x141c37790
namespace f4m_141c37790 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x40];
	unsigned int u40;
	unsigned int u44;
};

struct Arg1
{
	char pad00[0x40];
	unsigned int u40;
	unsigned int u44;
};

void FUN_141c38cc0();

void FUN_141c37790(Object* apThis, Arg1* apArg1)
{
	FUN_141c38cc0();
	apArg1->u40 = apThis->u40;
	unsigned int v0 = apThis->u44;
	apArg1->u44 = v0;
}
}   // namespace f4m_141c37790

// @f4 0x141c377d0
namespace f4m_141c377d0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 8-byte field at +0x40.  src: reasoned name
struct Record {
    char unknown000[0x40];
    uint64_t value;

    void FUN_141c377d0(File* file);
};

void FUN_141c38d00(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141c377d0(File* file)
{
    FUN_141c38d00(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 8);
}
}   // namespace f4m_141c377d0

// @f4 0x141c37820
namespace f4m_141c37820 {
void FUN_141c38d50();

void FUN_141c37820(void)
{
    FUN_141c38d50();
    return;
}
}   // namespace f4m_141c37820

// @f4 0x141c37830
namespace f4m_141c37830 {
unsigned char FUN_141c38d60();

bool FUN_141c37830()
{
    unsigned char result = FUN_141c38d60();
    return result != 0;
}
}   // namespace f4m_141c37830

// @f4 0x141c37850
namespace f4m_141c37850 {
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

// A record with a 8-byte field at +0x40.  src: reasoned name
struct Record {
    char unknown000[0x40];
    uint64_t value;

    void FUN_141c37850(File* file);
};

void FUN_141c38d80(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141c37850(File* file)
{
    FUN_141c38d80(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 8);
}
}   // namespace f4m_141c37850

// @f4 0x141c37900
namespace f4m_141c37900 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        const unsigned int fence = DAT_1438cce00;
        if (fence != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kBSplineCompPoint3Interpolator = 0x74
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiBSplineData;
class NiBSplineBasisData;

class NiBSplineInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiBSplineInterpolator(NiBSplineData* data, NiBSplineBasisData* basis);

private:
    char interpState[32];
};

struct NiPoint3
{
    NiPoint3() : x(0.0f), y(0.0f), z(0.0f) {}
    float x, y, z;
};

class NiBSplinePoint3Interpolator : public NiBSplineInterpolator
{
public:
    __declspec(nothrow) NiBSplinePoint3Interpolator(NiBSplineData* data, unsigned int handle, NiBSplineBasisData* basis);
    virtual ~NiBSplinePoint3Interpolator();

private:
    NiPoint3 m_kPoint3Value;
    unsigned int m_kPoint3CPHandle;
};

class NiBSplineCompPoint3Interpolator : public NiBSplinePoint3Interpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBSplineCompPoint3Interpolator();

private:
    NiBSplineCompPoint3Interpolator()
        : NiBSplinePoint3Interpolator(nullptr, 0xffff, nullptr)
    {
        for (int i = 0; i < 2; ++i)
            m_afCompScalars[i] = FLT_MAX;
    }

    float m_afCompScalars[2];
};

// src: PC_PDB_2019 0x141c37900
NiObject* NiBSplineCompPoint3Interpolator::CreateObject()
{
    AutoMemContext context(kBSplineCompPoint3Interpolator);
    NiBSplineCompPoint3Interpolator* object = new NiBSplineCompPoint3Interpolator;
    return object;
}
}   // namespace f4m_141c37900

// @f4 0x141c379c0
namespace f4m_141c379c0 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
};
void FUN_141c38f00(Object* apThis);
extern void* DAT_142e210c8[];

Object* FUN_141c379c0(Object* apThis)
{
	FUN_141c38f00(apThis);
	apThis->pVtable = DAT_142e210c8;
	apThis->u40 = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace f4m_141c379c0

// @f4 0x141c37a00
namespace f4m_141c37a00 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
};
void FUN_141c38f50(Object* apThis);
extern void* DAT_142e210c8[];

Object* FUN_141c37a00(Object* apThis)
{
	FUN_141c38f50(apThis);
	apThis->pVtable = DAT_142e210c8;
	apThis->u40 = 0x7f7fffff7f7fffff;
	return apThis;
}
}   // namespace f4m_141c37a00

// @f4 0x141c37bb0
namespace f4m_141c37bb0 {
class NiBSplineCompPoint3Interpolator;

bool FUN_141c37bb0(const NiBSplineCompPoint3Interpolator*)
{
    return true;
}
}   // namespace f4m_141c37bb0

// @f4 0x141c37bc0
namespace f4m_141c37bc0 {
void FUN_141c37900();

void FUN_141c37bc0(void)
{
    FUN_141c37900();
    return;
}
}   // namespace f4m_141c37bc0

// @f4 0x141c37bd0
namespace f4m_141c37bd0 {
void FUN_141c55c40();

void FUN_141c37bd0(void)
{
    FUN_141c55c40();
    return;
}
}   // namespace f4m_141c37bd0

// @f4 0x141c37be0
namespace f4m_141c37be0 {
void FUN_141c55c40();

void FUN_141c37be0(void)
{
    FUN_141c55c40();
    return;
}
}   // namespace f4m_141c37be0

// @f4 0x141c37bf0
namespace f4m_141c37bf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c55c40(void*, int);

void* FUN_141c37bf0(void* apArg1, int apArg2)
{
    FUN_141c55c40(apArg1, apArg2);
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
}   // namespace f4m_141c37bf0

// @f4 0x141c37c50
namespace f4m_141c37c50 {
struct NiRTTI;
extern const NiRTTI DAT_145c0b998;

class NiBSplineCompPoint3Interpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineCompPoint3Interpolator::GetRTTI() const
{
    return &DAT_145c0b998;
}
}   // namespace f4m_141c37c50

// @f4 0x141c37c60
namespace f4m_141c37c60 {
void FUN_141c2bd50();

void FUN_141c37c60(void)
{
    FUN_141c2bd50();
    return;
}
}   // namespace f4m_141c37c60

// @f4 0x141c37c70
namespace f4m_141c37c70 {
void FUN_141c2bd80();

void FUN_141c37c70(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c37c70

// @f4 0x141c37c80
namespace f4m_141c37c80 {
void FUN_141c2bd90();

void FUN_141c37c80(void)
{
    FUN_141c2bd90();
    return;
}
}   // namespace f4m_141c37c80

// @f4 0x141c37c90
namespace f4m_141c37c90 {
void FUN_141c2bd60();

void FUN_141c37c90(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c37c90

// @f4 0x141c37ca0
namespace f4m_141c37ca0 {
void FUN_141c2bd40();

void FUN_141c37ca0(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c37ca0

// @f4 0x141c37dd0
namespace f4m_141c37dd0 {
extern "C" void FUN_141c393a0(void* self, void* other);

struct FUN_141c37dd0_Struct
{
    uint8_t unk00[0x60];
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
    uint32_t unk70;
    uint32_t unk74;
};

extern "C" void FUN_141c37dd0(FUN_141c37dd0_Struct* self, FUN_141c37dd0_Struct* other)
{
    FUN_141c393a0(self, other);
    other->unk60 = self->unk60;
    other->unk64 = self->unk64;
    other->unk68 = self->unk68;
    other->unk6c = self->unk6c;
    other->unk70 = self->unk70;
    other->unk74 = self->unk74;
}
}   // namespace f4m_141c37dd0

// @f4 0x141c37e20
namespace f4m_141c37e20 {
struct SplineInterp;

struct TransformInterpArg {
    char pad00[0x398];
    SplineInterp* spline;
};

struct TransformInterp {
    char pad00[0x60];
    char buffer[0x18];
};

struct SplineInterp {
    void** vtable;
    int64_t total;
};

typedef int64_t (*SplineFn)(SplineInterp*, void*, unsigned int);

void FUN_141c39410(TransformInterp*, TransformInterpArg*);

void FUN_141c37e20(TransformInterp* self, TransformInterpArg* arg)
{
    FUN_141c39410(self, arg);
    SplineInterp* spline = arg->spline;
    spline->total += ((SplineFn)spline->vtable[5])(spline, self->buffer, 0x18u);
}
}   // namespace f4m_141c37e20

// @f4 0x141c37e70
namespace f4m_141c37e70 {
void FUN_141c394b0();

void FUN_141c37e70(void)
{
    FUN_141c394b0();
    return;
}
}   // namespace f4m_141c37e70

// @f4 0x141c37e80
namespace f4m_141c37e80 {
// Virtual slot 29: forwards to FUN_141c394c0 and returns its byte result as a bool.

class NiBSplineCompTransformInterpolator  // src: RTTI
{
public:
	uint8_t FUN_141c394c0();
	bool FUN_141c37e80();
};

bool NiBSplineCompTransformInterpolator::FUN_141c37e80()
{
	return FUN_141c394c0() != 0;
}
}   // namespace f4m_141c37e80

// @f4 0x141c37ea0
namespace f4m_141c37ea0 {
// FUN_141c37ea0: NiBSplineCompTransformInterpolator, virtual function slot 30 (save). Saves the
// base interpolator, then writes the 0x18 bytes of compression data at +0x60 to the stream's file
// and advances the file position.

class NiBinaryFile
{
public:
    virtual void Unk_00(); virtual void Unk_01(); virtual void Unk_02(); virtual void Unk_03();
    virtual void Unk_04(); virtual void Unk_05();
    virtual uint64_t Write(const void* a_data, uint32_t a_size);

    uint64_t position;
};

struct NiStream
{
    unsigned char pad000[0x3a0];
    NiBinaryFile* file;
};

class NiBSplineTransformInterpolator
{
public:
    virtual void Unk_00();

    void FUN_141c394e0(NiStream* a_stream);
};

class NiBSplineCompTransformInterpolator : public NiBSplineTransformInterpolator
{
public:
    void FUN_141c37ea0(NiStream* a_stream);

    unsigned char pad008[0x58];
    unsigned char compressionData[0x18];
};

void NiBSplineCompTransformInterpolator::FUN_141c37ea0(NiStream* a_stream)
{
    NiBSplineTransformInterpolator::FUN_141c394e0(a_stream);
    NiBinaryFile* file = a_stream->file;
    file->position += file->Write(compressionData, sizeof(compressionData));
}
}   // namespace f4m_141c37ea0
