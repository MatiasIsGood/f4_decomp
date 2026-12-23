// src/f4staging/f4blk_141df0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1000
namespace f4m_141df1000 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x78];
};

void FUN_141f64ff0(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df1000()
{
    Result result;
    FUN_141f64ff0(&result, 0);
    return result.value;
}
}   // namespace f4m_141df1000

// @f4 0x141df1040
namespace f4m_141df1040 {
// Does nothing (an empty override or callback).
void FUN_141df1040()
{
}
}   // namespace f4m_141df1040

// @f4 0x141df1050
namespace f4m_141df1050 {
// Does nothing (an empty override or callback).
void FUN_141df1050()
{
}
}   // namespace f4m_141df1050

// @f4 0x141df1060
namespace f4m_141df1060 {
// Returns its argument unchanged.
void* FUN_141df1060(void* object)
{
    return object;
}
}   // namespace f4m_141df1060

// @f4 0x141df1070
namespace f4m_141df1070 {
// Returns its second argument unchanged.
void* FUN_141df1070(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df1070

// @f4 0x141df1080
namespace f4m_141df1080 {
extern char DAT_14656e0d0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141df1080() const;
};

const void* BGSProcedureRangeExecState::FUN_141df1080() const
{
    return &DAT_14656e0d0;
}
}   // namespace f4m_141df1080

// @f4 0x141df1090
namespace f4m_141df1090 {
void FUN_141f65240(void* apThis);

void FUN_141df1090(void* apThis)
{
	if (apThis)
		FUN_141f65240(apThis);
}
}   // namespace f4m_141df1090

// @f4 0x141df10b0
namespace f4m_141df10b0 {
struct Object_141df10b0
{
    virtual void Call(uint32_t flags); // slot 0

    void FUN_141df10b0();
};

// Calls virtual function 0 with 0.
void Object_141df10b0::FUN_141df10b0()
{
    Call(0);
}
}   // namespace f4m_141df10b0

// @f4 0x141df10c0
namespace f4m_141df10c0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x58];
};

void FUN_141f65240(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df10c0()
{
    Result result;
    FUN_141f65240(&result, 0);
    return result.value;
}
}   // namespace f4m_141df10c0

// @f4 0x141df1100
namespace f4m_141df1100 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f659e0(void* apThis);

void FUN_141df1100(void* apThis)
{
	if (apThis)
		FUN_141f659e0(apThis);
}
}   // namespace f4m_141df1100

// @f4 0x141df1120
namespace f4m_141df1120 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df1120(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1120

// @f4 0x141df1130
namespace f4m_141df1130 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x1a8];
};

void FUN_141f659e0(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df1130()
{
    Result result;
    FUN_141f659e0(&result, 0);
    return result.value;
}
}   // namespace f4m_141df1130

// @f4 0x141df1170
namespace f4m_141df1170 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f664f0(void* apThis);

void FUN_141df1170(void* apThis)
{
	if (apThis)
		FUN_141f664f0(apThis);
}
}   // namespace f4m_141df1170

// @f4 0x141df1190
namespace f4m_141df1190 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df1190(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1190

// @f4 0x141df11a0
namespace f4m_141df11a0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x88];
};

void FUN_141f664f0(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df11a0()
{
    Result result;
    FUN_141f664f0(&result, 0);
    return result.value;
}
}   // namespace f4m_141df11a0

// @f4 0x141df11e0
namespace f4m_141df11e0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f669d0(void* apThis);

void FUN_141df11e0(void* apThis)
{
	if (apThis)
		FUN_141f669d0(apThis);
}
}   // namespace f4m_141df11e0

// @f4 0x141df1200
namespace f4m_141df1200 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df1200(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1200

// @f4 0x141df1210
namespace f4m_141df1210 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x88];
};

void FUN_141f669d0(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df1210()
{
    Result result;
    FUN_141f669d0(&result, 0);
    return result.value;
}
}   // namespace f4m_141df1210

// @f4 0x141df1250
namespace f4m_141df1250 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f66ff0(void* apThis);

void FUN_141df1250(void* apThis)
{
	if (apThis)
		FUN_141f66ff0(apThis);
}
}   // namespace f4m_141df1250

// @f4 0x141df1270
namespace f4m_141df1270 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df1270(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1270

// @f4 0x141df1280
namespace f4m_141df1280 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x68];
};

void FUN_141f66ff0(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df1280()
{
    Result result;
    FUN_141f66ff0(&result, 0);
    return result.value;
}
}   // namespace f4m_141df1280

// @f4 0x141df12c0
namespace f4m_141df12c0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141e14190(void* apThis);

void FUN_141df12c0(void* apThis)
{
	if (apThis)
		FUN_141e14190(apThis);
}
}   // namespace f4m_141df12c0

// @f4 0x141df12e0
namespace f4m_141df12e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df12e0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df12e0

// @f4 0x141df12f0
namespace f4m_141df12f0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0xc8];
};

void FUN_141e14190(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df12f0()
{
    Result result;
    FUN_141e14190(&result, 0);
    return result.value;
}
}   // namespace f4m_141df12f0

// @f4 0x141df1330
namespace f4m_141df1330 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f67400(void* apThis);

void FUN_141df1330(void* apThis)
{
	if (apThis)
		FUN_141f67400(apThis);
}
}   // namespace f4m_141df1330

// @f4 0x141df1350
namespace f4m_141df1350 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df1350(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1350

// @f4 0x141df1360
namespace f4m_141df1360 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0xa8];
};

void FUN_141f67400(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df1360()
{
    Result result;
    FUN_141f67400(&result, 0);
    return result.value;
}
}   // namespace f4m_141df1360

// @f4 0x141df13a0
namespace f4m_141df13a0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f67b10(void* apThis);

void FUN_141df13a0(void* apThis)
{
	if (apThis)
		FUN_141f67b10(apThis);
}
}   // namespace f4m_141df13a0

// @f4 0x141df13c0
namespace f4m_141df13c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df13c0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df13c0

// @f4 0x141df13d0
namespace f4m_141df13d0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x58];
};

void FUN_141f67b10(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df13d0()
{
    Result result;
    FUN_141f67b10(&result, 0);
    return result.value;
}
}   // namespace f4m_141df13d0

// @f4 0x141df1430
namespace f4m_141df1430 {
// Does nothing (an empty override or callback).
void FUN_141df1430()
{
}
}   // namespace f4m_141df1430

// @f4 0x141df1440
namespace f4m_141df1440 {
extern unsigned char DAT_142e78188[];

void FUN_141df1440(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e78188);
    }
}
}   // namespace f4m_141df1440

// @f4 0x141df1460
namespace f4m_141df1460 {
struct Object_141df1460
{
    virtual void Call(uint32_t flags); // slot 0

    void FUN_141df1460();
};

// Calls virtual function 0 with 0.
void Object_141df1460::FUN_141df1460()
{
    Call(0);
}
}   // namespace f4m_141df1460

// @f4 0x141df1470
namespace f4m_141df1470 {
// src: reasoned name

extern unsigned char DAT_142e78188[];

void* FUN_141df1470()
{
    return DAT_142e78188;
}
}   // namespace f4m_141df1470

// @f4 0x141df1480
namespace f4m_141df1480 {
void FUN_141f67d60(void* apThis);

void FUN_141df1480(void* apThis)
{
	if (apThis)
		FUN_141f67d60(apThis);
}
}   // namespace f4m_141df1480

// @f4 0x141df14a0
namespace f4m_141df14a0 {
struct Object_141df14a0
{
    virtual void Call(uint32_t flags); // slot 0

    void FUN_141df14a0();
};

// Calls virtual function 0 with 0.
void Object_141df14a0::FUN_141df14a0()
{
    Call(0);
}
}   // namespace f4m_141df14a0

// @f4 0x141df14b0
namespace f4m_141df14b0 {
// Stack workspace FUN_141f67d60 initialises in place; 0x98 bytes, first slot holds the
// object's vtable pointer after construction.  src: layout from the constructor's stores.
struct StateManagerModifier {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    void* field80;
    void* field88;
};

extern void FUN_141f67d60(StateManagerModifier* object, int flag);

// Builds a zero-flagged modifier on the stack and yields its first slot.
void* FUN_141df14b0()
{
    StateManagerModifier modifier;
    FUN_141f67d60(&modifier, 0);
    return modifier.field00;
}
}   // namespace f4m_141df14b0

// @f4 0x141df1520
namespace f4m_141df1520 {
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
void FUN_141df1520(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df1520

// @f4 0x141df1570
namespace f4m_141df1570 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSIStateManagerModifierBSIStateManagerStateListener; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSIStateManagerModifierBSIStateManagerStateListener(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 24 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df1570

// @f4 0x141df15e0
namespace f4m_141df15e0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_14164e760(void* apThis);

void FUN_141df15e0(void* apThis)
{
	if (apThis)
		FUN_14164e760(apThis);
}
}   // namespace f4m_141df15e0

// @f4 0x141df1600
namespace f4m_141df1600 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df1600(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1600

// @f4 0x141df1610
namespace f4m_141df1610 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x38];
};

void FUN_14164e760(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df1610()
{
    Result result;
    FUN_14164e760(&result, 0);
    return result.value;
}
}   // namespace f4m_141df1610

// @f4 0x141df1640
namespace f4m_141df1640 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f68850(void* apThis);

void FUN_141df1640(void* apThis)
{
	if (apThis)
		FUN_141f68850(apThis);
}
}   // namespace f4m_141df1640

// @f4 0x141df1660
namespace f4m_141df1660 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df1660(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1660

// @f4 0x141df1670
namespace f4m_141df1670 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x68];
};

void FUN_141f68850(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df1670()
{
    Result result;
    FUN_141f68850(&result, 0);
    return result.value;
}
}   // namespace f4m_141df1670

// @f4 0x141df16b0
namespace f4m_141df16b0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f68b00(void* apThis);

void FUN_141df16b0(void* apThis)
{
	if (apThis)
		FUN_141f68b00(apThis);
}
}   // namespace f4m_141df16b0

// @f4 0x141df16d0
namespace f4m_141df16d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df16d0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df16d0

// @f4 0x141df16e0
namespace f4m_141df16e0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x68];
};

void FUN_141f68b00(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df16e0()
{
    Result result;
    FUN_141f68b00(&result, 0);
    return result.value;
}
}   // namespace f4m_141df16e0

// @f4 0x141df1720
namespace f4m_141df1720 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f68e60(void* apThis);

void FUN_141df1720(void* apThis)
{
	if (apThis)
		FUN_141f68e60(apThis);
}
}   // namespace f4m_141df1720

// @f4 0x141df1740
namespace f4m_141df1740 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df1740(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1740

// @f4 0x141df1750
namespace f4m_141df1750 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0xa8];
};

void FUN_141f68e60(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df1750()
{
    Result result;
    FUN_141f68e60(&result, 0);
    return result.value;
}
}   // namespace f4m_141df1750

// @f4 0x141df1790
namespace f4m_141df1790 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f6ac70(void* apThis);

void FUN_141df1790(void* apThis)
{
	if (apThis)
		FUN_141f6ac70(apThis);
}
}   // namespace f4m_141df1790

// @f4 0x141df17b0
namespace f4m_141df17b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df17b0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df17b0

// @f4 0x141df17c0
namespace f4m_141df17c0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x78];
};

void FUN_141f6ac70(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df17c0()
{
    Result result;
    FUN_141f6ac70(&result, 0);
    return result.value;
}
}   // namespace f4m_141df17c0

// @f4 0x141df1800
namespace f4m_141df1800 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f6c1d0(void* apThis);

void FUN_141df1800(void* apThis)
{
	if (apThis)
		FUN_141f6c1d0(apThis);
}
}   // namespace f4m_141df1800

// @f4 0x141df1820
namespace f4m_141df1820 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df1820(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1820

// @f4 0x141df1830
namespace f4m_141df1830 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x58];
};

void FUN_141f6c1d0(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df1830()
{
    Result result;
    FUN_141f6c1d0(&result, 0);
    return result.value;
}
}   // namespace f4m_141df1830

// @f4 0x141df1870
namespace f4m_141df1870 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f6cc20(void* apThis);

void FUN_141df1870(void* apThis)
{
	if (apThis)
		FUN_141f6cc20(apThis);
}
}   // namespace f4m_141df1870

// @f4 0x141df1890
namespace f4m_141df1890 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df1890(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1890

// @f4 0x141df18a0
namespace f4m_141df18a0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x328];
};

void FUN_141f6cc20(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df18a0()
{
    Result result;
    FUN_141f6cc20(&result, 0);
    return result.value;
}
}   // namespace f4m_141df18a0

// @f4 0x141df1900
namespace f4m_141df1900 {
// Does nothing (an empty override or callback).
void FUN_141df1900()
{
}
}   // namespace f4m_141df1900

// @f4 0x141df1910
namespace f4m_141df1910 {
// Does nothing (an empty override or callback).
void FUN_141df1910()
{
}
}   // namespace f4m_141df1910

// @f4 0x141df1920
namespace f4m_141df1920 {
uint64_t FUN_1419c8290(uint64_t);

extern unsigned char DAT_142dd61a8[];

void FUN_141df1920(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        FUN_1419c8290(arg1);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142dd61a8);
    }
}
}   // namespace f4m_141df1920

// @f4 0x141df1950
namespace f4m_141df1950 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df1950(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1950

// @f4 0x141df1960
namespace f4m_141df1960 {
struct Localm78;

struct Localm78
{
	char pad00[0x68];
};

extern void* DAT_142dd61a8[];
void FUN_1419c8290(void*, unsigned int);

void* FUN_141df1960()
{
	Localm78 kLocalm78;
	FUN_1419c8290(&kLocalm78, 0);
	return DAT_142dd61a8;
}
}   // namespace f4m_141df1960

// @f4 0x141df19a0
namespace f4m_141df19a0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_1419c8290(ConstructedObject* object);

extern const char DAT_142dd61a8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141df19a0(ConstructedObject* object)
{
    FUN_1419c8290(object);
    object->vtable = &DAT_142dd61a8;
    return object;
}
}   // namespace f4m_141df19a0

// @f4 0x141df1a00
namespace f4m_141df1a00 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f6f300(void* apThis);

void FUN_141df1a00(void* apThis)
{
	if (apThis)
		FUN_141f6f300(apThis);
}
}   // namespace f4m_141df1a00

// @f4 0x141df1a20
namespace f4m_141df1a20 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df1a20(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1a20

// @f4 0x141df1a30
namespace f4m_141df1a30 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x78];
};

void FUN_141f6f300(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* FUN_141df1a30()
{
    Result result;
    FUN_141f6f300(&result, 0);
    return result.value;
}
}   // namespace f4m_141df1a30

// @f4 0x141df1a70
namespace f4m_141df1a70 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e7aeb8;

void FUN_141df1a70(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e7aeb8;
    }
}
}   // namespace f4m_141df1a70

// @f4 0x141df1a90
namespace f4m_141df1a90 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df1a90(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1a90

// @f4 0x141df1aa0
namespace f4m_141df1aa0 {
// src: reasoned name

extern unsigned char DAT_142e7aeb8[];

void* FUN_141df1aa0()
{
    return DAT_142e7aeb8;
}
}   // namespace f4m_141df1aa0

// @f4 0x141df1ab0
namespace f4m_141df1ab0 {
void* FUN_141df1ab0(void* value)
{
    return value;
}
}   // namespace f4m_141df1ab0

// @f4 0x141df1ac0
namespace f4m_141df1ac0 {
struct DispatchObject141df1ac0 { const void* dispatch; };
extern const char DAT_142e7aeb8[];

DispatchObject141df1ac0* FUN_141df1ac0(DispatchObject141df1ac0* self)
{
    self->dispatch = DAT_142e7aeb8;
    return self;
}
}   // namespace f4m_141df1ac0

// @f4 0x141df1ad0
namespace f4m_141df1ad0 {
// The destructor of hkBaseObject: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

hkBaseObject::~hkBaseObject()
{
}
}   // namespace f4m_141df1ad0

// @f4 0x141df1ae0
namespace f4m_141df1ae0 {
// Returns its second argument unchanged.
void* FUN_141df1ae0(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df1ae0

// @f4 0x141df1af0
namespace f4m_141df1af0 {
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
void FUN_141df1af0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df1af0

// @f4 0x141df1b40
namespace f4m_141df1b40 {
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

hkObj* target_141df1b40(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141df1b40

// @f4 0x141df1bb0
namespace f4m_141df1bb0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f6fe40(void* apThis);

void FUN_141df1bb0(void* apThis)
{
	if (apThis)
		FUN_141f6fe40(apThis);
}
}   // namespace f4m_141df1bb0

// @f4 0x141df1bd0
namespace f4m_141df1bd0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df1bd0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1bd0

// @f4 0x141df1be0
namespace f4m_141df1be0 {
void FUN_141f6fe40(void* buffer, uint32_t flags);

void* FUN_141df1be0()
{
    uint8_t buffer[0xF0];
    FUN_141f6fe40(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141df1be0

// @f4 0x141df1c30
namespace f4m_141df1c30 {
// Empty stub: returns immediately without touching any state.
void FUN_141df1c30() {
}
}   // namespace f4m_141df1c30

// @f4 0x141df1c40
namespace f4m_141df1c40 {
// Empty stub: returns immediately without touching any state.
void FUN_141df1c40() {
}
}   // namespace f4m_141df1c40

// @f4 0x141df1c50
namespace f4m_141df1c50 {
extern uint8_t DAT_142e7b718[];
extern void FUN_1419c8290(void);

void FUN_141df1c50(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    FUN_1419c8290();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e7b718);
  }
  return;
}
}   // namespace f4m_141df1c50

// @f4 0x141df1c80
namespace f4m_141df1c80 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df1c80(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1c80

// @f4 0x141df1c90
namespace f4m_141df1c90 {
// src: PC_PDB_2019 0x141df1c90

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

// A cog-wheel constraint's data block, 0xb8 bytes.
class hkpCogWheelConstraintData : public hkpConstraintData
{
public:
    hkpCogWheelConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xb0];
};

// src: PC_PDB_2019 0x141df1c90
const void* FUN_141df1c90()
{
    hkpCogWheelConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141df1c90

// @f4 0x141df1ce0
namespace f4m_141df1ce0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e7b718[];
void FUN_1419c8290(void*);

void* FUN_141df1ce0(Object* apArg1)
{
    FUN_1419c8290(apArg1);
    apArg1->m0 = DAT_142e7b718;
    return apArg1;
}
}   // namespace f4m_141df1ce0

// @f4 0x141df1d40
namespace f4m_141df1d40 {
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

void FUN_141df1d40(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141df1d40

// @f4 0x141df1d90
namespace f4m_141df1d90 {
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

hkObj* target_141df1d90(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141df1d90

// @f4 0x141df1e00
namespace f4m_141df1e00 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f716c0(void* apThis);

void FUN_141df1e00(void* apThis)
{
	if (apThis)
		FUN_141f716c0(apThis);
}
}   // namespace f4m_141df1e00

// @f4 0x141df1e20
namespace f4m_141df1e20 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df1e20(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1e20

// @f4 0x141df1e30
namespace f4m_141df1e30 {
// src: PC_PDB_2019 0x141df1e30

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class BSPassByTargetTriggerModifier
{
public:
    BSPassByTargetTriggerModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xb0];
};

void* getVtableBSPassByTargetTriggerModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    BSPassByTargetTriggerModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141df1e30

// @f4 0x141df1e80
namespace f4m_141df1e80 {
// Empty stub: returns immediately without touching any state.
void FUN_141df1e80() {
}
}   // namespace f4m_141df1e80

// @f4 0x141df1e90
namespace f4m_141df1e90 {
// Empty stub: returns immediately without touching any state.
void FUN_141df1e90() {
}
}   // namespace f4m_141df1e90

// @f4 0x141df1ea0
namespace f4m_141df1ea0 {
extern uint8_t DAT_142dd5968[];
extern void FUN_1419c8290(void);

void FUN_141df1ea0(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    FUN_1419c8290();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd5968);
  }
  return;
}
}   // namespace f4m_141df1ea0

// @f4 0x141df1ed0
namespace f4m_141df1ed0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df1ed0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1ed0

// @f4 0x141df1ee0
namespace f4m_141df1ee0 {
// src: PC_PDB_2019 0x141df1ee0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

// The class constructor is reached by its address.
void FUN_1419c8290(void* object, hkFinishLoadedObjectFlag flag);

// The vtable this helper hands out.
extern char DAT_142dd5968;

void* getVtablehkpDeformableFixedConstraintData()
{
    unsigned char storage[0x170];
    hkFinishLoadedObjectFlag flag = { 0 };
    FUN_1419c8290(storage, flag);
    return &DAT_142dd5968;
}
}   // namespace f4m_141df1ee0

// @f4 0x141df1f30
namespace f4m_141df1f30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd5968[];
void FUN_1419c8290(void*);

void* FUN_141df1f30(Object* apArg1)
{
    FUN_1419c8290(apArg1);
    apArg1->m0 = DAT_142dd5968;
    return apArg1;
}
}   // namespace f4m_141df1f30

// @f4 0x141df1fa0
namespace f4m_141df1fa0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f71da0(void* apThis);

void FUN_141df1fa0(void* apThis)
{
	if (apThis)
		FUN_141f71da0(apThis);
}
}   // namespace f4m_141df1fa0

// @f4 0x141df1fc0
namespace f4m_141df1fc0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141df1fc0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df1fc0

// @f4 0x141df1fd0
namespace f4m_141df1fd0 {
// src: PC_PDB_2019 0x141df1fd0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class BSRagdollContactListenerModifier
{
public:
	BSRagdollContactListenerModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtableBSRagdollContactListenerModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	BSRagdollContactListenerModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141df1fd0
