// src/f4staging/f4blk_141c40000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141c46230
namespace f4m_141c46230 {
void FUN_141b974b0();

void FUN_141c46230(void)
{
    FUN_141b974b0();
    return;
}
}   // namespace f4m_141c46230

// @f4 0x141c46240
namespace f4m_141c46240 {
void FUN_141b97500();

void FUN_141c46240(void)
{
    FUN_141b97500();
    return;
}
}   // namespace f4m_141c46240

// @f4 0x141c46250
namespace f4m_141c46250 {
void FUN_141b975d0();

void FUN_141c46250(void)
{
    FUN_141b975d0();
    return;
}
}   // namespace f4m_141c46250

// @f4 0x141c46260
namespace f4m_141c46260 {
void FUN_141b97640();

void FUN_141c46260(void)
{
    FUN_141b97640();
    return;
}
}   // namespace f4m_141c46260

// @f4 0x141c46270
namespace f4m_141c46270 {
void FUN_141b976f0();

void FUN_141c46270(void)
{
    FUN_141b976f0();
    return;
}
}   // namespace f4m_141c46270

// @f4 0x141c46280
namespace f4m_141c46280 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e23d78[];
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141b97f10(void* obj);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct AutoTag_141c46280 {
    uint32_t prev;
    AutoTag_141c46280(uint32_t v) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }
    ~AutoTag_141c46280() {
        DAT_146a8c9c0 = prev;
    }
};

struct CreatedObj_141c46280 {
    void* vtbl;
};

static inline void* GetMemMgr_141c46280() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a NiSequenceStreamHelper instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiSequenceStreamHelper_141c46280()
{
    AutoTag_141c46280 guard(0x74);
    CreatedObj_141c46280* obj = (CreatedObj_141c46280*)FUN_141b0efd0(GetMemMgr_141c46280(), 0x28, 0, false);
    if (obj) {
        FUN_141b97f10(obj);
        obj->vtbl = DAT_142e23d78;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141c46280

// @f4 0x141c46330
namespace f4m_141c46330 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c46280();

void FUN_141c46330(void)
{
    FUN_141c46280();
    return;
}
}   // namespace f4m_141c46330

// @f4 0x141c46340
namespace f4m_141c46340 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141b97f10(ConstructedObject* object);

extern const char DAT_142e23d78;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141c46340(ConstructedObject* object)
{
    FUN_141b97f10(object);
    object->vtable = &DAT_142e23d78;
    return object;
}
}   // namespace f4m_141c46340

// @f4 0x141c46380
namespace f4m_141c46380 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b977b0(void*, int);

void* FUN_141c46380(void* apArg1, int apArg2)
{
    FUN_141b977b0(apArg1, apArg2);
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
}   // namespace f4m_141c46380

// @f4 0x141c463e0
namespace f4m_141c463e0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bb68;

class NiSequenceStreamHelper {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiSequenceStreamHelper::GetRTTI() const
{
    return &DAT_145c0bb68;
}
}   // namespace f4m_141c463e0

// @f4 0x141c463f0
namespace f4m_141c463f0 {
struct NiStream;
struct Entry;
struct NiStringPalette;

struct NiStream
{
    uint8_t unknown000[0x398];
    Entry* unknown398;
};

struct Entry
{
    virtual void unknown000();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int64_t unknown028(void*, int);

    int64_t unknown008;
};

struct NiStringPalette
{
    void LoadBinary(NiStream*);

    uint8_t unknown000[0x10];
    void* unknown010;
    uint32_t m_uiAllocatedSize;
    uint8_t unknown01c[0x8];
};

void* FUN_141b3d6c0(uint64_t);  // _NiMalloc (src: PDB 1.10.155)
void FUN_141b94a40(NiStringPalette*, NiStream*);  // NiObject::LoadBinary (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names, member names)
void NiStringPalette::LoadBinary(NiStream* stream)
{
    Entry* entry;
    int64_t value;
    void* object;

    FUN_141b94a40(this, stream);
    entry = stream->unknown398;
    value = entry->unknown028(&this->m_uiAllocatedSize, 4);
    entry->unknown008 = entry->unknown008 + value;
    if (this->m_uiAllocatedSize != 0)
    {
        object = FUN_141b3d6c0((uint64_t)this->m_uiAllocatedSize);
        this->unknown010 = object;
        entry = stream->unknown398;
        value = entry->unknown028(object, this->m_uiAllocatedSize);
        entry->unknown008 = entry->unknown008 + value;
    }
    entry = stream->unknown398;
    value = entry->unknown028(this->unknown01c, 4);
    entry->unknown008 = entry->unknown008 + value;
}
}   // namespace f4m_141c463f0

// @f4 0x141c464a0
namespace f4m_141c464a0 {
void FUN_141b94a50();

void FUN_141c464a0(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141c464a0

// @f4 0x141c464b0
namespace f4m_141c464b0 {
void FUN_141b94a60();

void FUN_141c464b0(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_141c464b0

// @f4 0x141c464c0
namespace f4m_141c464c0 {
// src: PC_PDB_2019 0x141c464c0

class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(ptrdiff_t offset);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* buffer, size_t bytes);

    virtual size_t DoWrite(const void* buffer, size_t bytes);
    template<class T> void Write(const T& value) { absoluteCurrentPos += DoWrite(&value, sizeof(T)); }
    template<class T> void WriteArray(const T* values, unsigned int count) { absoluteCurrentPos += DoWrite(values, count * static_cast<unsigned int>(sizeof(T))); }
    size_t absoluteCurrentPos;
};

class NiStream
{
public:
    unsigned char prefix[8];
    struct { unsigned int version; } m_BSStreamHeader;
    unsigned char state[0x38c];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    unsigned char remaining[0x350];
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void SaveBinary(NiStream& stream);
    unsigned int refCount;
};
class NiStringPalette : public NiObject
{
public:
    virtual void SaveBinary(NiStream& kStream);
    char* m_pcBuffer;
    unsigned int m_uiAllocatedSize, m_uiEndOfBuffer;
};
static_assert(sizeof(NiStringPalette) == 32, "packet layout");

void NiStringPalette::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
    unsigned int uiStreamedSize = m_uiEndOfBuffer;
    kStream.m_pkOstr->Write(uiStreamedSize);
    if (uiStreamedSize)
        kStream.m_pkOstr->WriteArray(m_pcBuffer, uiStreamedSize);
    kStream.m_pkOstr->Write(m_uiEndOfBuffer);
}
}   // namespace f4m_141c464c0

// @f4 0x141c46570
namespace f4m_141c46570 {
// src: PC_PDB_2019 0x141c46570
// NiStringPalette equality: the palette data matches when the object base state,
// the buffer capacity and the used length are the same and the buffers hold the
// same bytes.


// Base class of every game object: a vtable pointer plus the reference count.
// Declared here in the shape the shared headers give it (16 bytes).
class NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    unsigned int m_uiRefCount;   // 0x08
    unsigned int m_uiUnknown;    // 0x0c
};

// A string palette owns a character buffer of a fixed capacity and records how
// much of it is used.
class NiStringPalette : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    char* m_pcBuffer;                  // 0x10: buffer holding the palette text
    unsigned int m_uiAllocatedSize;    // 0x18: capacity of the buffer
    unsigned int m_uiEndOfBuffer;      // 0x1c: length of the text in the buffer
};

bool NiStringPalette::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiStringPalette* pkOther = (NiStringPalette*)pkObject;
    unsigned int uiSize = m_uiAllocatedSize;
    if (pkOther->m_uiAllocatedSize == uiSize
        && pkOther->m_uiEndOfBuffer == m_uiEndOfBuffer
        && (uiSize == 0 ||
            memcmp(pkOther->m_pcBuffer, m_pcBuffer, uiSize) == 0))
        return true;
    return false;
}
}   // namespace f4m_141c46570

// @f4 0x141c465e0
namespace f4m_141c465e0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct PalettePair {
    void* a;
    void* b;
    PalettePair() { memset(this, 0, sizeof(*this)); }
};

class NiObject_FUN_141b94ee0 {
public:
    NiObject_FUN_141b94ee0() throw();
    virtual void Unk00();
    void* unk08;
};

class NiStringPalette : public NiObject_FUN_141b94ee0 {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    NiStringPalette() {}
    virtual ~NiStringPalette() {}
    PalettePair pair;
};

NiStringPalette* FUN_141c465e0()
{
    ContextSave context(0x74);
    NiStringPalette* result = new NiStringPalette();
    context.Restore();
    return result;
}
}   // namespace f4m_141c465e0

// @f4 0x141c466a0
namespace f4m_141c466a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c465e0();

void FUN_141c466a0(void)
{
    FUN_141c465e0();
    return;
}
}   // namespace f4m_141c466a0

// @f4 0x141c466b0
namespace f4m_141c466b0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 u18;
};
extern void* DAT_142e23ec8[];
void FUN_141b94ee0(Object* apThis);

Object* FUN_141c466b0(Object* apThis)
{
	FUN_141b94ee0(apThis);
	apThis->pVtable = DAT_142e23ec8;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_141c466b0

// @f4 0x141c466e0
namespace f4m_141c466e0 {
uint64_t FUN_141b3d920(uint64_t);

extern unsigned char DAT_142e23ec8[];
extern unsigned char DAT_142c4cc38[];
extern volatile long DAT_145c08e70;

uint64_t FUN_141c466e0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e23ec8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    FUN_141b3d920(value2);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    _InterlockedDecrement(&DAT_145c08e70);
    return reinterpret_cast<uintptr_t>(DAT_142c4cc38);
}
}   // namespace f4m_141c466e0

// @f4 0x141c46720
namespace f4m_141c46720 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};


extern int DAT_1438cce00;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142e23ec8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b3d920(void*, int);

void* FUN_141c46720(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e23ec8;
    FUN_141b3d920(apArg1->m10, apArg2);
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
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
}   // namespace f4m_141c46720

// @f4 0x141c467a0
namespace f4m_141c467a0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bb78;

class NiStringPalette {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiStringPalette::GetRTTI() const
{
    return &DAT_145c0bb78;
}
}   // namespace f4m_141c467a0

// @f4 0x141c46af0
namespace f4m_141c46af0 {
void FUN_141b96440();

void FUN_141c46af0(void)
{
    FUN_141b96440();
    return;
}
}   // namespace f4m_141c46af0

// @f4 0x141c46b00
namespace f4m_141c46b00 {
// Validates the owner before iterating.  src: reasoned name
extern "C" bool FUN_141b96450(void* self, void* arg2);
// Applies arg2 to one element.  src: reasoned name
extern "C" void FUN_141c56c60(void* element, void* arg2);

// One 0x10-byte element.  src: reasoned name
struct Element {
    char pad000[0x10];
};

// Owner of the element block.  src: reasoned name
struct Obj {
    char pad000[0x18];
    uint32_t count;     // +0x18
    char pad01c[4];
    Element* data;      // +0x20
};

// Applies the argument to every element of the block.  src: reasoned name
bool FUN_141c46b00(Obj* self, void* arg2)
{
    if (!FUN_141b96450(self, arg2))
        return false;

    for (uint32_t i = 0; i < self->count; ++i)
        FUN_141c56c60(&self->data[i], arg2);
    return true;
}
}   // namespace f4m_141c46b00

// @f4 0x141c46b70
namespace f4m_141c46b70 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: modding community (Gamebryo NiTextKey: a time and a string, 0x10 bytes)
struct TextKeySaveKey {
    float time;
    uint32_t pad04;
    const char* text;
};

void FUN_141c56c00(TextKeySaveKey* key, PairStream& stream);  // NiTextKey::SaveBinary

// src: RTTI (.?AVNiTextKeyExtraData@@, a NiExtraData); fields from this function, names from the modding community
struct TextKeyExtraDataSaveView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t numKeys;       // 18
    uint32_t unk1C;
    TextKeySaveKey* keys;   // 20
};

void FUN_141b964a0(TextKeyExtraDataSaveView* data, PairStream& stream);  // NiExtraData::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiTextKeyExtraData) and RTTI. Saves the base
// part, the key count, then each key.
void SaveBinary(TextKeyExtraDataSaveView* data, PairStream& stream)
{
    FUN_141b964a0(data, stream);
    PairSaveBinary(stream, data->numKeys);
    for (unsigned int i = 0; i < data->numKeys; ++i) {
        FUN_141c56c00(&data->keys[i], stream);
    }
}
}   // namespace f4m_141c46b70

// @f4 0x141c46d50
namespace f4m_141c46d50 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c46c90();

void FUN_141c46d50(void)
{
    FUN_141c46c90();
    return;
}
}   // namespace f4m_141c46d50

// @f4 0x141c46d60
namespace f4m_141c46d60 {
void FUN_141b41ca0(void*);

void* FUN_141c46d60(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141b41ca0(ptr);
    return apArg1;
}
}   // namespace f4m_141c46d60

// @f4 0x141c46d80
namespace f4m_141c46d80 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
};
extern void* DAT_142e24018[];
void FUN_141b965e0(Object* apThis);

Object* FUN_141c46d80(Object* apThis)
{
	FUN_141b965e0(apThis);
	apThis->pVtable = DAT_142e24018;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_141c46d80

// @f4 0x141c46db0
namespace f4m_141c46db0 {
struct NiObject
{
    void *m_vftable;
    unsigned int m_uiRefCount;
    unsigned int m_uiPad0;
};

struct NiExtraData : NiObject
{
    BSFixedString m_kName;
};

struct NiTextKey
{
    float m_fTime;
    BSFixedString m_kText;
};

struct NiTextKeyExtraData : NiExtraData
{
    unsigned int m_uiNumKeys;
    NiTextKey *m_pKeys;

    ~NiTextKeyExtraData();
};

extern const unsigned char DAT_142e24018[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f2e0(unsigned char *buffer, void *ptr, bool flag);
void FUN_141b0f450(unsigned char *buffer, unsigned *initFence);
void FUN_141b96670(NiObject *obj);
void FUN_141c56b00(NiTextKey *key);

// Sets the class vtable, destroys the key array (element count in the four bytes before it, freed with the
// memory manager) and runs the base destructor.
NiTextKeyExtraData::~NiTextKeyExtraData()
{
    this->m_vftable = (void *)DAT_142e24018;

    NiTextKey *keys = this->m_pKeys;
    if (keys != nullptr)
    {
        int iCount = *(int *)((char *)keys - 8);
        NiTextKey *key = &keys[iCount];
        for (--iCount; iCount >= 0; --iCount)
        {
            --key;
            FUN_141c56b00(key);
        }

        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, (char *)keys - 8, false);
    }

    FUN_141b96670(this);
}
}   // namespace f4m_141c46db0

// @f4 0x141c46e70
namespace f4m_141c46e70 {
struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state) throw();  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned) throw();

	static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;  // the MemoryManager singleton
extern int32_t DAT_1438cce00;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
	return DAT_1438cc980;
}

// src: reasoned - vector deleting destructor of a 16-byte element type (count stored 8 bytes before the array).
struct PooledElement
{
	~PooledElement() { FUN_141c56b00(); }

	void FUN_141c56b00() throw();  // destructor body
	void* FUN_141c46e70(uint32_t a_flags);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

void* PooledElement::FUN_141c46e70(uint32_t a_flags)
{
	if (a_flags & 2) {
		int32_t* header = reinterpret_cast<int32_t*>(this) - 2;
		int32_t count = *header;
		PooledElement* element = this + count;
		while (--count >= 0)
			(--element)->~PooledElement();
		if (a_flags & 1)
			MemoryManager::GetSingleton().Deallocate(header, false);
		return header;
	}
	this->~PooledElement();
	if (a_flags & 1)
		MemoryManager::GetSingleton().Deallocate(this, false);
	return this;
}
}   // namespace f4m_141c46e70

// @f4 0x141c46f60
namespace f4m_141c46f60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c46db0(void*, int);

void* FUN_141c46f60(void* apArg1, int apArg2)
{
    FUN_141c46db0(apArg1, apArg2);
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
}   // namespace f4m_141c46f60

// @f4 0x141c46fc0
namespace f4m_141c46fc0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bb88;

class NiTextKeyExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTextKeyExtraData::GetRTTI() const
{
    return &DAT_145c0bb88;
}
}   // namespace f4m_141c46fc0

// @f4 0x141c46fd0
namespace f4m_141c46fd0 {
class NiTextKeyExtraData;

bool FUN_141c46fd0(const NiTextKeyExtraData*)
{
    return true;
}
}   // namespace f4m_141c46fd0

// @f4 0x141c46fe0
namespace f4m_141c46fe0 {
struct Record_141c46fe0
{
    unsigned __int64 field00, field08, field10;
    unsigned int value;
    unsigned int field1c;
    void* object;
};

// src: reasoned - assigns the record's 32-bit value and pointer.
void SetRecordValueAndPointer(Record_141c46fe0* record, void* object, unsigned int value)
{
    record->value = value;
    record->object = object;
}
}   // namespace f4m_141c46fe0

// @f4 0x141c46ff0
namespace f4m_141c46ff0 {
struct Self141c46ff0 {
    float value;
};

// src: reasoned - float field setter at offset 0
void FUN_141c46ff0(Self141c46ff0* self, float value)
{
    self->value = value;
}
}   // namespace f4m_141c46ff0
