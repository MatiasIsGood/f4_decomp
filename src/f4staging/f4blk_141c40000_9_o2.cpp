// src/f4staging/f4blk_141c40000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c49150
namespace f4m_141c49150 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c48d60();

void FUN_141c49150(void)
{
    FUN_141c48d60();
    return;
}
}   // namespace f4m_141c49150

// @f4 0x141c49160
namespace f4m_141c49160 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t value, uint64_t count);
    uint64_t total;
};

void FUN_141c49160(Object* object, uint64_t value, uint32_t count)
{
    object->total += object->unknown028(value, (uint64_t)count << 2);
}
}   // namespace f4m_141c49160

// @f4 0x141c49180
namespace f4m_141c49180 {
// The same machine code as NiBinaryStreamSave<uint>(NiBinaryStream&,uint*,uint) (0x140541140); the declarations below are named after that copy's types.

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
void FUN_141c49180(NiBinaryStream& stream, uint32_t* values, uint32_t count)
{
    uint32_t elementSize = sizeof(uint32_t);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_141c49180

// @f4 0x141c491b0
namespace f4m_141c491b0 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void FUN_141c491b0(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace f4m_141c491b0

// @f4 0x141c491e0
namespace f4m_141c491e0 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void FUN_141c491e0(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_141c491e0

// @f4 0x141c49220
namespace f4m_141c49220 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c47e30(void*, int);

void* FUN_141c49220(void* apArg1, int apArg2)
{
    FUN_141c47e30(apArg1, apArg2);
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
}   // namespace f4m_141c49220

// @f4 0x141c49280
namespace f4m_141c49280 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bbd8;

class BSLookIKNote {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSLookIKNote::GetRTTI() const
{
    return &DAT_145c0bbd8;
}
}   // namespace f4m_141c49280

// @f4 0x141c49290
namespace f4m_141c49290 {
void FUN_141c1fde0();

void FUN_141c49290(void)
{
    FUN_141c1fde0();
    return;
}
}   // namespace f4m_141c49290

// @f4 0x141c492a0
namespace f4m_141c492a0 {
__int64 FUN_141c1fe90();

__int64 FUN_141c492a0(__int64 obj)
{
    __int64 ptr2;
    __int64 result = FUN_141c1fe90();
    __int64 ptr = *(__int64*)((char*)obj + 0x38);
    if (ptr != 0) {
        result = (unsigned int)*(unsigned short*)((char*)ptr + 0x10);
        ptr2 = *(__int64*)((char*)ptr + 0x28);
        if ((unsigned int)result != 0) {
            *(int*)((char*)obj + 0x48) = (unsigned int)*(int*)((char*)ptr2 + 4);
            *(int*)((char*)obj + 0x4c) = (unsigned int)*(int*)((char*)ptr2 + 8);
            *(int*)((char*)obj + 0x50) = (unsigned int)*(int*)((char*)ptr2 + 0xc);
            result = (unsigned int)*(int*)((char*)ptr2 + 0x10);
            *(int*)((char*)obj + 0x54) = (unsigned int)result;
        }
    }
    return result;
}
}   // namespace f4m_141c492a0

// @f4 0x141c492f0
namespace f4m_141c492f0 {
void FUN_141c1fea0();

void FUN_141c492f0(void)
{
    FUN_141c1fea0();
    return;
}
}   // namespace f4m_141c492f0

// @f4 0x141c49300
namespace f4m_141c49300 {
class NiStream;

class NiTransformInterpolator
{
public:
    virtual void SaveBinary(NiStream& arStream);
};

class BSRotAccumTransfInterpolator : public NiTransformInterpolator
{
public:
    virtual void SaveBinary(NiStream& arStream) override;
};

// src: PC_PDB_2019 0x141c49300
void BSRotAccumTransfInterpolator::SaveBinary(NiStream& arStream)
{
    NiTransformInterpolator::SaveBinary(arStream);
}
}   // namespace f4m_141c49300

// @f4 0x141c49310
namespace f4m_141c49310 {
void FUN_141c1ff30();

void FUN_141c49310(void)
{
    FUN_141c1ff30();
    return;
}
}   // namespace f4m_141c49310

// @f4 0x141c49320
namespace f4m_141c49320 {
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
    kRotAccumTransfInterpolator = 0x74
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

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();

private:
    volatile long m_uiRefCount;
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


struct NiRefData_141c200d0
{
};

class NiTransformInterpolator : public NiObject
{
public:
    __declspec(nothrow) NiTransformInterpolator(NiRefData_141c200d0* data);

private:
    char interpolatorState[56];
};

static_assert(sizeof(NiTransformInterpolator) == 72, "layout");

struct NiQuaternion
{
    unsigned int x, y, z, w;

    NiQuaternion() {}
    NiQuaternion(const NiQuaternion& other)
        : x(other.x), y(other.y), z(other.z), w(other.w) {}
};

extern const NiQuaternion DAT_143848c00;

class BSRotAccumTransfInterpolator : public NiTransformInterpolator
{
public:
    static NiObject* CreateObject();

private:
    BSRotAccumTransfInterpolator()
        : NiTransformInterpolator(nullptr), PrevKeyRot(DAT_143848c00)
    {
    }

    NiQuaternion PrevKeyRot;
};

static_assert(sizeof(BSRotAccumTransfInterpolator) == 88, "layout");

// src: PC_PDB_2019 0x141c49320
NiObject* BSRotAccumTransfInterpolator::CreateObject()
{
    AutoMemContext context(kRotAccumTransfInterpolator);
    return new BSRotAccumTransfInterpolator;
}
}   // namespace f4m_141c49320

// @f4 0x141c49510
namespace f4m_141c49510 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
};

struct Arg1
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
};

void FUN_141c1fd40();

void FUN_141c49510(Object* apThis, Arg1* apArg1)
{
	FUN_141c1fd40();
	apArg1->u48 = apThis->u48;
	apArg1->u4c = apThis->u4c;
	apArg1->u50 = apThis->u50;
	unsigned int v0 = apThis->u54;
	apArg1->u54 = v0;
}
}   // namespace f4m_141c49510

// @f4 0x141c49550
namespace f4m_141c49550 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
};

extern unsigned int DAT_143848c00;
extern unsigned int DAT_143848c04;
extern unsigned int DAT_143848c08;
extern unsigned int DAT_143848c0c;
extern void* DAT_142e24868[];
void FUN_141c200d0(Object*, unsigned int);

Object* FUN_141c49550(Object* apThis)
{
	FUN_141c200d0(apThis, 0);
	apThis->pVtable = DAT_142e24868;
	apThis->u48 = DAT_143848c00;
	apThis->u4c = DAT_143848c04;
	apThis->u50 = DAT_143848c08;
	apThis->u54 = DAT_143848c0c;
	return apThis;
}
}   // namespace f4m_141c49550

// @f4 0x141c495a0
namespace f4m_141c495a0 {
// src: PC_PDB_2019 0x141c495a0 BSRotAccumTransfInterpolator::BSRotAccumTransfInterpolator(NiTransformInterpolator*)

struct NiQuaternion_141c495a0
{
    float w;
    float x;
    float y;
    float z;
};

struct NiRotKey_141c495a0
{
    float m_fTime;
    NiQuaternion_141c495a0 m_quat;
};

class NiTransformData
{
public:
    void* vtbl;
    uint32_t m_uiRefCount;
    uint32_t pad0c;
    uint16_t m_usNumRotKeys;
    uint16_t m_usNumPosKeys;
    uint16_t m_usNumScaleKeys;
    uint32_t m_eRotType;
    uint32_t m_ePosType;
    uint32_t m_eScaleType;
    uint8_t m_ucRotSize;
    uint8_t m_ucPosSize;
    uint8_t m_ucScaleSize;
    NiRotKey_141c495a0* m_pkRotKeys;

    NiRotKey_141c495a0* GetRotAnim(unsigned int& uiNumKeys, uint32_t& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_usNumRotKeys;
        eType = m_eRotType;
        ucSize = m_ucRotSize;
        return m_pkRotKeys;
    }
};

class NiTransformInterpolator
{
public:
    NiTransformInterpolator(NiTransformData* pkData);

    void* vtbl;
    uint8_t pad08[0x30];
    NiTransformData* m_spData;
    uint8_t pad40[0x8];
    NiQuaternion_141c495a0 m_kRotValue;

    NiRotKey_141c495a0* GetRotData(unsigned int& uiNumKeys, uint32_t& eType, unsigned char& ucSize) const
    {
        if (m_spData)
            return m_spData->GetRotAnim(uiNumKeys, eType, ucSize);
        uiNumKeys = 0;
        eType = 0;
        ucSize = 0;
        return 0;
    }
};

extern void* DAT_142e24868[];

class FUN_141c495a0 : public NiTransformInterpolator
{
public:
    FUN_141c495a0(NiTransformInterpolator* pkInterp);
};

FUN_141c495a0::FUN_141c495a0(NiTransformInterpolator* pkInterp)
    : NiTransformInterpolator(pkInterp->m_spData)
{
    vtbl = DAT_142e24868;
    unsigned int uiNumKeys;
    uint32_t eType;
    unsigned char ucSize;
    NiRotKey_141c495a0* pkKeys = GetRotData(uiNumKeys, eType, ucSize);
    if (uiNumKeys)
        m_kRotValue = pkKeys->m_quat;
}
}   // namespace f4m_141c495a0

// @f4 0x141c49600
namespace f4m_141c49600 {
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
	char pad08[0x30];
	NiRefObject* p38;
};
extern void* DAT_142e24868[];
void FUN_141c2c9d0(Object* apThis);

void FUN_141c49600(Object* apThis)
{
	apThis->pVtable = DAT_142e24868;
	if (NiRefObject* p38 = apThis->p38)
	{
		if (_InterlockedDecrement(&p38->m_uiRefCount) == 0)
			p38->DeleteThis();
	}
	FUN_141c2c9d0(apThis);
}
}   // namespace f4m_141c49600

// @f4 0x141c499b0
namespace f4m_141c499b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c49320();

void FUN_141c499b0(void)
{
    FUN_141c49320();
    return;
}
}   // namespace f4m_141c499b0

// @f4 0x141c499c0
namespace f4m_141c499c0 {
// FUN_141c499c0: BSRotAccumTransfInterpolator, virtual function slot 0 (deleting destructor):
// drops the held reference, runs the base interpolator teardown and returns the object to the
// small-block pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

struct InterpRefObject
{
    virtual void Unk_00();
    virtual void DeleteThis();

    long refCount;
};

class BSRotAccumTransfInterpolator
{
public:
    virtual ~BSRotAccumTransfInterpolator() {}

    BSRotAccumTransfInterpolator* FUN_141c499c0(unsigned int a_flags);
    void FUN_141c2c9d0();

    unsigned char pad08[0x30];
    InterpRefObject* accum;
};

BSRotAccumTransfInterpolator* BSRotAccumTransfInterpolator::FUN_141c499c0(unsigned int a_flags)
{
    this->BSRotAccumTransfInterpolator::~BSRotAccumTransfInterpolator();
    InterpRefObject* ref = accum;
    if (ref && _InterlockedDecrement(&ref->refCount) == 0) {
        ref->DeleteThis();
    }
    FUN_141c2c9d0();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_141c499c0

// @f4 0x141c49a40
namespace f4m_141c49a40 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bbf0;

class BSRotAccumTransfInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSRotAccumTransfInterpolator::GetRTTI() const
{
    return &DAT_145c0bbf0;
}
}   // namespace f4m_141c49a40

// @f4 0x141c49a50
namespace f4m_141c49a50 {
void FUN_141c2bd50();

void FUN_141c49a50(void)
{
    FUN_141c2bd50();
    return;
}
}   // namespace f4m_141c49a50

// @f4 0x141c49a60
namespace f4m_141c49a60 {
void FUN_141c2bd80();

void FUN_141c49a60(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c49a60

// @f4 0x141c49a70
namespace f4m_141c49a70 {
void FUN_141c2bd70();

void FUN_141c49a70(void)
{
    FUN_141c2bd70();
    return;
}
}   // namespace f4m_141c49a70

// @f4 0x141c49a80
namespace f4m_141c49a80 {
void FUN_141c2bd60();

void FUN_141c49a80(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c49a80

// @f4 0x141c49a90
namespace f4m_141c49a90 {
void FUN_141c2bd40();

void FUN_141c49a90(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c49a90

// @f4 0x141c49c10
namespace f4m_141c49c10 {
void FUN_141c2c990();

void FUN_141c49c10(void)
{
    FUN_141c2c990();
    return;
}
}   // namespace f4m_141c49c10

// @f4 0x141c49c20
namespace f4m_141c49c20 {
class BSFixedString;

// src: modding community (NiStream: RegisterFixedString is vtable slot 7)
class TreadStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void RegisterFixedString(const BSFixedString& name);  // slot 7
};

// src: modding community (Gamebryo NiObject: RegisterStreamables is vtable slot 29)
class TreadData {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual bool RegisterStreamables(TreadStream& stream);  // slot 29
};

// src: reasoned layout from this function: one 0x48-byte tread, its name at +0x40
struct TreadEntry {
    uint8_t unk00[0x40];
    BSFixedString* nameStorage[1];  // 40 (a BSFixedString)
};

// src: RTTI (.?AVBSTreadTransfInterpolator@@, a NiKeyBasedInterpolator); fields from this function
struct TreadTransfInterpolatorView {
    uint8_t unk00[0x18];
    TreadEntry* treads;    // 18
    uint32_t treadCount;   // 20
    uint32_t unk24;
    void* unk28;
    TreadData* data;       // 30
};

bool FUN_141c2c9a0(TreadTransfInterpolatorView* interpolator, TreadStream& stream);  // the base RegisterStreamables

// src: modding community (NiObject::RegisterStreamables, slot 29, overridden by BSTreadTransfInterpolator) and RTTI.
// Registers the base part, every tread's name, and the data.
bool RegisterStreamables(TreadTransfInterpolatorView* interpolator, TreadStream& stream)
{
    bool result = FUN_141c2c9a0(interpolator, stream);
    if (result) {
        for (unsigned int i = 0; i < interpolator->treadCount; ++i) {
            stream.RegisterFixedString(*reinterpret_cast<BSFixedString*>(interpolator->treads[i].nameStorage));
        }
        if (interpolator->data) {
            interpolator->data->RegisterStreamables(stream);
        }
    }
    return result;
}
}   // namespace f4m_141c49c20

// @f4 0x141c49cb0
namespace f4m_141c49cb0 {
class StreamWriter_141c49cb0 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual uint64_t Write(const void* buffer, uint32_t size);

    uint64_t unk08;
};

class Stream_141c49cb0 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0a();
    virtual void SaveRef(void* object);

    uint64_t unk008, unk010, unk018, unk020;
    uint64_t unk028, unk030, unk038, unk040;
    uint64_t unk048, unk050, unk058, unk060;
    uint64_t unk068, unk070, unk078, unk080;
    uint64_t unk088, unk090, unk098, unk0a0;
    uint64_t unk0a8, unk0b0, unk0b8, unk0c0;
    uint64_t unk0c8, unk0d0, unk0d8, unk0e0;
    uint64_t unk0e8, unk0f0, unk0f8, unk100;
    uint64_t unk108, unk110, unk118, unk120;
    uint64_t unk128, unk130, unk138, unk140;
    uint64_t unk148, unk150, unk158, unk160;
    uint64_t unk168, unk170, unk178, unk180;
    uint64_t unk188, unk190, unk198, unk1a0;
    uint64_t unk1a8, unk1b0, unk1b8, unk1c0;
    uint64_t unk1c8, unk1d0, unk1d8, unk1e0;
    uint64_t unk1e8, unk1f0, unk1f8, unk200;
    uint64_t unk208, unk210, unk218, unk220;
    uint64_t unk228, unk230, unk238, unk240;
    uint64_t unk248, unk250, unk258, unk260;
    uint64_t unk268, unk270, unk278, unk280;
    uint64_t unk288, unk290, unk298, unk2a0;
    uint64_t unk2a8, unk2b0, unk2b8, unk2c0;
    uint64_t unk2c8, unk2d0, unk2d8, unk2e0;
    uint64_t unk2e8, unk2f0, unk2f8, unk300;
    uint64_t unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340;
    uint64_t unk348, unk350, unk358, unk360;
    uint64_t unk368, unk370, unk378, unk380;
    uint64_t unk388, unk390, unk398;
    StreamWriter_141c49cb0* writer;
};

static inline void WriteBytes(Stream_141c49cb0* stream, const void* buffer, uint32_t size)
{
    StreamWriter_141c49cb0* writer = stream->writer;
    writer->unk08 += writer->Write(buffer, size);
}

struct Part_141c49cb0 {
    uint64_t unk00, unk08, unk10, unk18;
};

struct Item_141c49cb0 {
    Part_141c49cb0 first;
    Part_141c49cb0 second;
    uint64_t third;
};

// src: RTTI
class BSTreadTransfInterpolator;
void FUN_141c2c9b0(BSTreadTransfInterpolator* self, Stream_141c49cb0* stream);
void FUN_141bb9af0(Stream_141c49cb0* stream, uint64_t* value);
void FUN_141c1c050(Part_141c49cb0* part, Stream_141c49cb0* stream);

// src: RTTI
class BSTreadTransfInterpolator {
public:
    uint64_t unk00, unk08, unk10;
    Item_141c49cb0* items;
    uint32_t itemCount;
    uint32_t unk24;
    uint64_t unk28;
    void* target;

    void FUN_141c49cb0(Stream_141c49cb0* stream);
};

void BSTreadTransfInterpolator::FUN_141c49cb0(Stream_141c49cb0* stream)
{
    FUN_141c2c9b0(this, stream);
    WriteBytes(stream, &itemCount, 4);
    for (uint32_t i = 0; i < itemCount; i++) {
        FUN_141bb9af0(stream, &items[i].third);
        FUN_141c1c050(&items[i].first, stream);
        FUN_141c1c050(&items[i].second, stream);
    }
    stream->SaveRef(target);
}
}   // namespace f4m_141c49cb0

// @f4 0x141c49d80
namespace f4m_141c49d80 {
void FUN_141c2c9c0();

void FUN_141c49d80(void)
{
    FUN_141c2c9c0();
    return;
}
}   // namespace f4m_141c49d80
