// src/f4staging/f4blk_141c30000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x141c3c110
namespace f4m_141c3c110 {
class NiKeyframeManager;

void FUN_141c3c110(NiKeyframeManager*)
{
}
}   // namespace f4m_141c3c110

// @f4 0x141c3c200
namespace f4m_141c3c200 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x50];
	unsigned short u50;
};

struct Arg1
{
	char pad00[0x50];
	unsigned short u50;
};

void FUN_141c56140();

void FUN_141c3c200(Object* apThis, Arg1* apArg1)
{
	FUN_141c56140();
	unsigned short v0 = apThis->u50;
	apArg1->u50 = (unsigned short)v0;
}
}   // namespace f4m_141c3c200

// @f4 0x141c3c230
namespace f4m_141c3c230 {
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

// A record with a 2-byte field at +0x50.  src: reasoned name
struct Record {
    char unknown000[0x50];
    uint16_t value;

    void FUN_141c3c230(File* file);
};

void FUN_141c56150(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141c3c230(File* file)
{
    FUN_141c56150(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 2);
}
}   // namespace f4m_141c3c230

// @f4 0x141c3c280
namespace f4m_141c3c280 {
void FUN_141c56160();

void FUN_141c3c280(void)
{
    FUN_141c56160();
    return;
}
}   // namespace f4m_141c3c280

// @f4 0x141c3c290
namespace f4m_141c3c290 {
unsigned char FUN_141c56170();

bool FUN_141c3c290()
{
    unsigned char result = FUN_141c56170();
    return result != 0;
}
}   // namespace f4m_141c3c290

// @f4 0x141c3c2b0
namespace f4m_141c3c2b0 {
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

// A record with a 2-byte field at +0x50.  src: reasoned name
struct Record {
    char unknown000[0x50];
    uint16_t value;

    void FUN_141c3c2b0(File* file);
};

void FUN_141c56180(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141c3c2b0(File* file)
{
    FUN_141c56180(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 2);
}
}   // namespace f4m_141c3c2b0

// @f4 0x141c3c300
namespace f4m_141c3c300 {
class NiLightColorController;
bool FUN_141c56190(NiLightColorController* self, NiLightColorController* other);

class NiLightColorController
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual bool FUN_141c3c300(NiLightColorController* other);

    bool GetAmbient() const { return (flags & 1) != 0; }

    char pad08[0x50 - 0x8];
    uint8_t flags;   // 0x50
};

bool NiLightColorController::FUN_141c3c300(NiLightColorController* other)
{
    if (!FUN_141c56190(this, other))
        return false;
    if (GetAmbient() != other->GetAmbient())
        return false;
    return true;
}
}   // namespace f4m_141c3c300

// @f4 0x141c3c340
namespace f4m_141c3c340 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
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
    kLightColorController = 0x74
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

class NiPoint3InterpController : public NiObject
{
protected:
    __declspec(nothrow) NiPoint3InterpController();

private:
    char controllerState[64];
};

template <class T, class Owner>
class NiTFlags
{
public:
    NiTFlags() : flags(0) {}

private:
    T flags;
};

class NiLightColorController : public NiPoint3InterpController
{
public:
    static NiObject* CreateObject();
    virtual ~NiLightColorController();

private:
    NiLightColorController() : m_uFlags() {}

    NiTFlags<unsigned short, NiLightColorController> m_uFlags;
};

// src: PC_PDB_2019 0x141c3c340
NiObject* NiLightColorController::CreateObject()
{
    AutoMemContext context(kLightColorController);
    return new NiLightColorController;
}
}   // namespace f4m_141c3c340

// @f4 0x141c3c400
namespace f4m_141c3c400 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned short u50;
};
extern void* DAT_142e22548[];
void FUN_141c56350(Object* apThis);

Object* FUN_141c3c400(Object* apThis)
{
	FUN_141c56350(apThis);
	apThis->pVtable = DAT_142e22548;
	apThis->u50 = 0;
	return apThis;
}
}   // namespace f4m_141c3c400

// @f4 0x141c3c430
namespace f4m_141c3c430 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	char pad08[0x40];
	NiRefObject* p48;
};
extern void* DAT_142e22548[];
void FUN_141ba6950(Object* apThis);

void FUN_141c3c430(Object* apThis)
{
	apThis->pVtable = DAT_142e22548;
	if (NiRefObject* p48 = apThis->p48)
	{
		if (_InterlockedDecrement(&p48->m_uiRefCount) == 0)
			p48->DeleteThis();
	}
	FUN_141ba6950(apThis);
}
}   // namespace f4m_141c3c430

// @f4 0x141c3c610
namespace f4m_141c3c610 {
extern unsigned char DAT_142e22750[];
extern unsigned char DAT_142e22758[];

uint64_t FUN_141c3c610(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x50);
    if ((value1 & 1) != 0) {
        return reinterpret_cast<uintptr_t>(DAT_142e22750);
    }
    return reinterpret_cast<uintptr_t>(DAT_142e22758);
}
}   // namespace f4m_141c3c610

// @f4 0x141c3c630
namespace f4m_141c3c630 {
struct TypeInfo { const char* name; TypeInfo* parent; };
extern TypeInfo DAT_145c0a148;
struct Object { virtual void slot0(); virtual void slot1(); virtual TypeInfo* getType(); };
struct Controller { bool FUN_141c3c630(Object* object) const; };
// Checks the object's runtime type and its ancestors.
bool Controller::FUN_141c3c630(Object* object) const {
 if(object) {
  TypeInfo* type=object->getType();
  if(type) { do { if(type==&DAT_145c0a148) return true; type=type->parent; } while(type); }
 }
 return false;
}
}   // namespace f4m_141c3c630

// @f4 0x141c3c680
namespace f4m_141c3c680 {
class NiLightColorData
{
public:
    char pad00[0x120];
    float target0[3];
    float target1[3];
};

class NiLightColorController
{
public:
    virtual void GetTargetPoint3Value(NiPoint3& kValue);

private:
    char pad00[0x30];
    NiLightColorData* data;
    char pad40[0x10];
    unsigned short flags;
};

// src: PC_PDB_2019 0x141c3c680
void NiLightColorController::GetTargetPoint3Value(NiPoint3& kValue)
{
    NiLightColorData* lightData = data;
    if (lightData != 0)
    {
        if ((flags & 1) != 0)
        {
            NiPoint3 value;
            value.x = lightData->target0[0];
            value.y = lightData->target0[1];
            value.z = lightData->target0[2];
            kValue = value;
        }
        else
        {
            NiPoint3 value;
            value.x = lightData->target1[0];
            value.y = lightData->target1[1];
            value.z = lightData->target1[2];
            kValue = value;
        }
    }
}
}   // namespace f4m_141c3c680

// @f4 0x141c3c6f0
namespace f4m_141c3c6f0 {
void FUN_141c3c340();

void FUN_141c3c6f0(void)
{
    FUN_141c3c340();
    return;
}
}   // namespace f4m_141c3c6f0

// @f4 0x141c3c700
namespace f4m_141c3c700 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void FUN_141c3c700(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, static_cast<unsigned __int64>(auiCount) * 2);
}
}   // namespace f4m_141c3c700

// @f4 0x141c3c720
namespace f4m_141c3c720 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// src: RTTI (class key)
class NiLightColorController;

// Bit flags stored in a T, owned by class Owner.  src: modding community (Buffout 4 PDB)
template <class T, class Owner>
class NiTFlags {
public:
    T flags;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<NiTFlags<uint16_t, NiLightColorController>>(NiBinaryStream& stream, NiTFlags<uint16_t, NiLightColorController>* values, uint32_t count)
{
    uint32_t elementSize = sizeof(NiTFlags<uint16_t, NiLightColorController>);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_141c3c720

// @f4 0x141c3c740
namespace f4m_141c3c740 {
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

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void FUN_141c3c740(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::FUN_141c3c740(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 2);
}
}   // namespace f4m_141c3c740

// @f4 0x141c3c770
namespace f4m_141c3c770 {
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

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    Stream* stream;

    void FUN_141c3c770(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::FUN_141c3c770(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 2);
}
}   // namespace f4m_141c3c770

// @f4 0x141c3c7b0
namespace f4m_141c3c7b0 {
struct RefCounted
{
	virtual ~RefCounted() {}
	virtual void DeleteThis() {}
	long refCount;

	void DecRef()
	{
		if ( _InterlockedDecrement( &refCount ) == 0 )
		{
			DeleteThis();
		}
	}
};

struct Container
{
	uint64_t unk_field_1;
	uint64_t unk_field_2;
	uint64_t unk_field_3;
	uint64_t unk_field_4;
	uint64_t unk_field_5;
	uint64_t unk_field_6;
	uint64_t unk_field_7;
	uint64_t unk_field_8;
	uint64_t unk_field_9;
	RefCounted* refCountedPtr;
};

extern "C" void FUN_141ba6950(void* param);

void FUN_141c3c7b0(Container* container)
{
	RefCounted* ptr = container->refCountedPtr;
	if ( ptr )
	{
		ptr->DecRef();
	}
	FUN_141ba6950(container);
}
}   // namespace f4m_141c3c7b0

// @f4 0x141c3c7f0
namespace f4m_141c3c7f0 {
extern const unsigned char DAT_142e22548[]; // NiLightColorController vftable
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(unsigned char* cbuffer, unsigned* initFence);
void FUN_141b0f2e0(unsigned char* cbuffer, void* block, bool aligned);
void FUN_141ba6950(void* self); // NiTimeController::~NiTimeController // src: PDB 1.10.155

// NiInterpolator intrusive-refcount base. // src: PDB 1.10.155
struct NiInterpolator
{
    virtual void dtr_NiRefObject(); // vtable slot 0
    virtual void DeleteThis();      // vtable slot 1
    volatile long m_uiRefCount;     // +0x08
};

// NiLightColorController, only the fields this destructor touches. // src: PDB 1.10.155
struct NiLightColorController
{
    const unsigned char* vftable;      // +0x00
    char pad[0x40];                    // +0x08..+0x47
    NiInterpolator* m_spInterpolator;  // +0x48
};

// NiLightColorController::`scalar deleting destructor' // src: PDB 1.10.155
NiLightColorController* FUN_141c3c7f0(NiLightColorController* thisObj, int flags)
{
    thisObj->vftable = DAT_142e22548;

    NiInterpolator* interpolator = thisObj->m_spInterpolator;
    if (interpolator != nullptr && _InterlockedDecrement(&interpolator->m_uiRefCount) == 0)
        interpolator->DeleteThis();

    FUN_141ba6950(thisObj);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, thisObj, false);
    }

    return thisObj;
}
}   // namespace f4m_141c3c7f0

// @f4 0x141c3c8b0
namespace f4m_141c3c8b0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0ba50;

class NiLightColorController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiLightColorController::GetRTTI() const
{
    return &DAT_145c0ba50;
}
}   // namespace f4m_141c3c8b0

// @f4 0x141c3c8c0
namespace f4m_141c3c8c0 {
// An object with 16-bit flags at +0x50.  src: reasoned name
struct Flags {
    char unknown000[0x50];
    uint16_t bits;

    void FUN_141c3c8c0(bool on);
};

// Turns flag 0x1 on or off.
void Flags::FUN_141c3c8c0(bool on)
{
    if (on)
        bits |= 0x1;
    else
        bits &= ~0x1;
}
}   // namespace f4m_141c3c8c0

// @f4 0x141c3c8e0
namespace f4m_141c3c8e0 {
// src: REASONED sets or clears the bits selected by the caller.
void UpdateWordBitsAt0_141c3c8e0(uint16_t* fields, bool enabled, uint16_t mask) {
    if (enabled) {
        fields[0] |= mask;
    } else {
        fields[0] &= ~mask;
    }
}
}   // namespace f4m_141c3c8e0

// @f4 0x141c3c900
namespace f4m_141c3c900 {
// An object carrying a word of option bits.  src: reasoned name
struct FlaggedObject {
    unsigned char unknown00[0x50];
    uint16_t flags;  // +0x50
};

// Sets or clears the given bits.  src: reasoned name
void FlaggedObject_SetBits(FlaggedObject* self, bool aSet, uint16_t aBits)
{
    if (aSet)
        self->flags |= aBits;
    else
        self->flags &= ~aBits;
}
}   // namespace f4m_141c3c900

// @f4 0x141c3c920
namespace f4m_141c3c920 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e22788[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void FUN_141c565e0(void* mem);
void FUN_141c56410(void* self, void* prop, void* arg);
}

struct _141c3c920_Tls {
    uint32_t prev;
    _141c3c920_Tls(uint32_t v) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = v;
    }
    ~_141c3c920_Tls() {
        DAT_146a8c9c0 = prev;
    }
};

struct _141c3c920_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_141c3c920(void* self, void* arg) {
    _141c3c920_Tls guard(0x74);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _141c3c920_Obj* obj = (_141c3c920_Obj*)FUN_141b0efd0(DAT_1438cc980, 0x50, 0, false);
    if (obj) {
        FUN_141c565e0(obj);
        obj->vtbl = DAT_142e22788;
    } else {
        obj = 0;
    }
    FUN_141c56410(self, obj, arg);
    return obj;
}
}   // namespace f4m_141c3c920

// @f4 0x141c3ca00
namespace f4m_141c3ca00 {
void FUN_141c56420();

void FUN_141c3ca00(void)
{
    FUN_141c56420();
    return;
}
}   // namespace f4m_141c3ca00

// @f4 0x141c3ca10
namespace f4m_141c3ca10 {
void FUN_141c56430();

void FUN_141c3ca10(void)
{
    FUN_141c56430();
    return;
}
}   // namespace f4m_141c3ca10

// @f4 0x141c3ca20
namespace f4m_141c3ca20 {
unsigned char FUN_141c56440();

bool FUN_141c3ca20()
{
    unsigned char result = FUN_141c56440();
    return result != 0;
}
}   // namespace f4m_141c3ca20

// @f4 0x141c3ca40
namespace f4m_141c3ca40 {
void FUN_141c56450();

void FUN_141c3ca40(void)
{
    FUN_141c56450();
    return;
}
}   // namespace f4m_141c3ca40

// @f4 0x141c3ca50
namespace f4m_141c3ca50 {
unsigned char FUN_141c56460();

bool FUN_141c3ca50()
{
    unsigned char result = FUN_141c56460();
    return result != 0;
}
}   // namespace f4m_141c3ca50

// @f4 0x141c3ca70
namespace f4m_141c3ca70 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e22788[];
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141c565e0(void* obj);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct AutoTag_141c3ca70 {
    uint32_t prev;
    AutoTag_141c3ca70(uint32_t v) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }
    ~AutoTag_141c3ca70() {
        DAT_146a8c9c0 = prev;
    }
};

struct CreatedObj_141c3ca70 {
    void* vtbl;
};

static inline void* GetMemMgr_141c3ca70() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a NiLightDimmerController instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiLightDimmerController_141c3ca70()
{
    AutoTag_141c3ca70 guard(0x74);
    CreatedObj_141c3ca70* obj = (CreatedObj_141c3ca70*)FUN_141b0efd0(GetMemMgr_141c3ca70(), 0x50, 0, false);
    if (obj) {
        FUN_141c565e0(obj);
        obj->vtbl = DAT_142e22788;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141c3ca70

// @f4 0x141c3cb20
namespace f4m_141c3cb20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e22788[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c3cb20();
};
// Base class constructor.
void FUN_141c565e0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c3cb20()
{
    FUN_141c565e0(this);
    vftable = DAT_142e22788;
    return this;
}
}   // namespace f4m_141c3cb20

// @f4 0x141c3cb50
namespace f4m_141c3cb50 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	char pad08[0x40];
	NiRefObject* p48;
};
extern void* DAT_142e22788[];
void FUN_141ba6950(Object* apThis);

void FUN_141c3cb50(Object* apThis)
{
	apThis->pVtable = DAT_142e22788;
	if (NiRefObject* p48 = apThis->p48)
	{
		if (_InterlockedDecrement(&p48->m_uiRefCount) == 0)
			p48->DeleteThis();
	}
	FUN_141ba6950(apThis);
}
}   // namespace f4m_141c3cb50

// @f4 0x141c3cb90
namespace f4m_141c3cb90 {
extern float DAT_142e1cc08;extern float DAT_142c75d78;struct Data{unsigned field000;unsigned field004;unsigned field008;unsigned field00c;unsigned field010;unsigned field014;unsigned field018;unsigned field01c;unsigned field020;unsigned field024;unsigned field028;unsigned field02c;unsigned field030;unsigned field034;unsigned field038;unsigned field03c;unsigned field040;unsigned field044;unsigned field048;unsigned field04c;unsigned field050;unsigned field054;unsigned field058;unsigned field05c;unsigned field060;unsigned field064;unsigned field068;unsigned field06c;unsigned field070;unsigned field074;unsigned field078;unsigned field07c;unsigned field080;unsigned field084;unsigned field088;unsigned field08c;unsigned field090;unsigned field094;unsigned field098;unsigned field09c;unsigned field0a0;unsigned field0a4;unsigned field0a8;unsigned field0ac;unsigned field0b0;unsigned field0b4;unsigned field0b8;unsigned field0bc;unsigned field0c0;unsigned field0c4;unsigned field0c8;unsigned field0cc;unsigned field0d0;unsigned field0d4;unsigned field0d8;unsigned field0dc;unsigned field0e0;unsigned field0e4;unsigned field0e8;unsigned field0ec;unsigned field0f0;unsigned field0f4;unsigned field0f8;unsigned field0fc;unsigned field100;unsigned field104;unsigned field108;unsigned field10c;unsigned field110;unsigned field114;unsigned field118;unsigned field11c;unsigned field120;unsigned field124;unsigned field128;unsigned field12c;unsigned field130;unsigned field134;unsigned field138;unsigned field13c;unsigned field140;float value;};struct Target{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual Data* GetData();};struct Interpolator{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void v39();virtual void v40();virtual void v41();virtual void v42();virtual void v43();virtual bool Update(float,Target*,float&);virtual void v45();virtual void v46();virtual void v47();virtual void v48();virtual void v49();virtual void v50();virtual void v51();virtual void v52();virtual void v53();virtual void v54();virtual void v55();virtual void v56();virtual bool AlwaysUpdate();};struct Controller{void* vtable;void* field08;unsigned short flags;unsigned short field12;unsigned field14;void* field18;void* field20;void* field28;float time;unsigned field34;Target* target;void* field40;Interpolator* interpolator;bool FUN_141c25c70(float);void FUN_141c3cb90(float&);};void Controller::FUN_141c3cb90(float& input){bool b=(flags&0x20)!=0;if((unsigned char)b&1)time=DAT_142e1cc08;else if(FUN_141c25c70(input)){if(!interpolator || !interpolator->AlwaysUpdate())return;}if(interpolator){float value;if(interpolator->Update(time,target,value)){if(target)target->GetData()->value=value;}}}
}   // namespace f4m_141c3cb90

// @f4 0x141c3cc30
namespace f4m_141c3cc30 {
struct TypeInfo { const char* name; const TypeInfo* base; };
extern TypeInfo DAT_145c0a148;
struct Object
{
    virtual void slot0();
    virtual void slot1();
    virtual TypeInfo* GetType();
};
struct Controller
{
    bool FUN_141c3cc30(Object* target) const;
};
bool Controller::FUN_141c3cc30(Object* target) const
{
    if (target)
    {
        const TypeInfo* type = target->GetType();
        if (type)
        {
            do
            {
                if (type == &DAT_145c0a148)
                    return true;
                type = type->base;
            } while (type);
        }
    }
    return false;
}
}   // namespace f4m_141c3cc30

// @f4 0x141c3cc80
namespace f4m_141c3cc80 {
// The dimmer of the controller's target light, when it has a target; otherwise leaves the value as it is.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiObjectNET)
class NiObjectNET : public NiObject
{
};

// src: RTTI (NiLight; base NiAVObject); the field as the NIF format names it (src: nif.xml (NifTools), Dimmer).
class NiLight : public NiObjectNET
{
public:
    unsigned char unknown010[0x134];
    float dimmer;   // 144
};

// src: RTTI (NiLightDimmerController; bases NiFloatInterpController ... NiTimeController); target after CommonLibF4
// NiTimeController.h
class NiLightDimmerController : public NiObject
{
public:
    void FUN_141c3cc80(float& value) const;

    unsigned char unknown010[0x28];
    NiObjectNET* target;   // 038
};

void NiLightDimmerController::FUN_141c3cc80(float& value) const
{
    if (target)
        value = static_cast<NiLight*>(target)->dimmer;
}
}   // namespace f4m_141c3cc80

// @f4 0x141c3cca0
namespace f4m_141c3cca0 {
void FUN_141c3ca70();

void FUN_141c3cca0(void)
{
    FUN_141c3ca70();
    return;
}
}   // namespace f4m_141c3cca0

// @f4 0x141c3ccb0
namespace f4m_141c3ccb0 {
struct RefCounted
{
	virtual ~RefCounted() {}
	virtual void DeleteThis() {}
	long refCount;

	void DecRef()
	{
		if ( _InterlockedDecrement( &refCount ) == 0 )
		{
			DeleteThis();
		}
	}
};

struct Container
{
	uint64_t unk_field_1;
	uint64_t unk_field_2;
	uint64_t unk_field_3;
	uint64_t unk_field_4;
	uint64_t unk_field_5;
	uint64_t unk_field_6;
	uint64_t unk_field_7;
	uint64_t unk_field_8;
	uint64_t unk_field_9;
	RefCounted* refCountedPtr;
};

extern "C" void FUN_141ba6950(void* param);

void FUN_141c3ccb0(Container* container)
{
	RefCounted* ptr = container->refCountedPtr;
	if ( ptr )
	{
		ptr->DecRef();
	}
	FUN_141ba6950(container);
}
}   // namespace f4m_141c3ccb0

// @f4 0x141c3cce0
namespace f4m_141c3cce0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x40];
	NiRefObject* p48;
};
extern void* DAT_142e22788[];
void FUN_141ba6950(Object* apThis);

Object* FUN_141c3cce0(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142e22788;
	if (NiRefObject* p48 = apThis->p48)
	{
		if (_InterlockedDecrement(&p48->m_uiRefCount) == 0)
			p48->DeleteThis();
	}
	FUN_141ba6950(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141c3cce0

// @f4 0x141c3cd60
namespace f4m_141c3cd60 {
struct NiRTTI;
extern const NiRTTI DAT_145c0ba68;

class NiLightDimmerController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiLightDimmerController::GetRTTI() const
{
    return &DAT_145c0ba68;
}
}   // namespace f4m_141c3cd60

// @f4 0x141c3cd70
namespace f4m_141c3cd70 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e229b8[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void FUN_141c565e0(void* mem);
void FUN_141c56410(void* self, void* prop, void* arg);
}

struct _141c3cd70_Tls {
    uint32_t prev;
    _141c3cd70_Tls(uint32_t v) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = v;
    }
    ~_141c3cd70_Tls() {
        DAT_146a8c9c0 = prev;
    }
};

struct _141c3cd70_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_141c3cd70(void* self, void* arg) {
    _141c3cd70_Tls guard(0x74);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _141c3cd70_Obj* obj = (_141c3cd70_Obj*)FUN_141b0efd0(DAT_1438cc980, 0x50, 0, false);
    if (obj) {
        FUN_141c565e0(obj);
        obj->vtbl = DAT_142e229b8;
    } else {
        obj = 0;
    }
    FUN_141c56410(self, obj, arg);
    return obj;
}
}   // namespace f4m_141c3cd70

// @f4 0x141c3ce50
namespace f4m_141c3ce50 {
void FUN_141c56420();

void FUN_141c3ce50(void)
{
    FUN_141c56420();
    return;
}
}   // namespace f4m_141c3ce50

// @f4 0x141c3ce60
namespace f4m_141c3ce60 {
void FUN_141c56430();

void FUN_141c3ce60(void)
{
    FUN_141c56430();
    return;
}
}   // namespace f4m_141c3ce60

// @f4 0x141c3ce70
namespace f4m_141c3ce70 {
void FUN_141c56440();

void FUN_141c3ce70(void)
{
    FUN_141c56440();
    return;
}
}   // namespace f4m_141c3ce70

// @f4 0x141c3ce80
namespace f4m_141c3ce80 {
void FUN_141c56450();

void FUN_141c3ce80(void)
{
    FUN_141c56450();
    return;
}
}   // namespace f4m_141c3ce80

// @f4 0x141c3ce90
namespace f4m_141c3ce90 {
void FUN_141c56460();

void FUN_141c3ce90(void)
{
    FUN_141c56460();
    return;
}
}   // namespace f4m_141c3ce90

// @f4 0x141c3cea0
namespace f4m_141c3cea0 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e229b8[];
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141c565e0(void* obj);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct AutoTag_141c3cea0 {
    uint32_t prev;
    AutoTag_141c3cea0(uint32_t v) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }
    ~AutoTag_141c3cea0() {
        DAT_146a8c9c0 = prev;
    }
};

struct CreatedObj_141c3cea0 {
    void* vtbl;
};

static inline void* GetMemMgr_141c3cea0() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a NiLightRadiusController instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiLightRadiusController_141c3cea0()
{
    AutoTag_141c3cea0 guard(0x74);
    CreatedObj_141c3cea0* obj = (CreatedObj_141c3cea0*)FUN_141b0efd0(GetMemMgr_141c3cea0(), 0x50, 0, false);
    if (obj) {
        FUN_141c565e0(obj);
        obj->vtbl = DAT_142e229b8;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141c3cea0

// @f4 0x141c3cf50
namespace f4m_141c3cf50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e229b8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c3cf50();
};
// Base class constructor.
void FUN_141c565e0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c3cf50()
{
    FUN_141c565e0(this);
    vftable = DAT_142e229b8;
    return this;
}
}   // namespace f4m_141c3cf50

// @f4 0x141c3cf80
namespace f4m_141c3cf80 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	char pad08[0x40];
	NiRefObject* p48;
};
extern void* DAT_142e229b8[];
void FUN_141ba6950(Object* apThis);

void FUN_141c3cf80(Object* apThis)
{
	apThis->pVtable = DAT_142e229b8;
	if (NiRefObject* p48 = apThis->p48)
	{
		if (_InterlockedDecrement(&p48->m_uiRefCount) == 0)
			p48->DeleteThis();
	}
	FUN_141ba6950(apThis);
}
}   // namespace f4m_141c3cf80
