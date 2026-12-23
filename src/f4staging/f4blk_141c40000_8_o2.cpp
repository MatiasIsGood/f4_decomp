// src/f4staging/f4blk_141c40000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141c48030
namespace f4m_141c48030 {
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

class NiObject;

// src: modding community (NiStream: SaveLinkID is vtable slot 11; its output stream at +0x3A0)
class AnimNotesStream {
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
    virtual void SaveLinkID(NiObject* object);  // slot 11

    uint8_t unk008[0x3a0 - 8];
    PairBinaryStream* output;  // 3A0
};

// src: RTTI (.?AVBSAnimNotes@@, a NiObject); fields from this function
struct AnimNotesSaveView {
    void* vtable;
    void* unk08;
    NiObject** notes;      // 10
    uint16_t noteCount;    // 18
};

void FUN_141b94a80(AnimNotesSaveView* notes, AnimNotesStream& stream);  // NiObject::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSAnimNotes) and RTTI. Saves the base part,
// the note count, and a link to each note.
void SaveBinary(AnimNotesSaveView* notes, AnimNotesStream& stream)
{
    FUN_141b94a80(notes, stream);
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&notes->noteCount, sizeof(notes->noteCount));
    for (unsigned int i = 0; i < notes->noteCount; ++i) {
        stream.SaveLinkID(notes->notes[i]);
    }
}
}   // namespace f4m_141c48030

// @f4 0x141c480c0
namespace f4m_141c480c0 {
void FUN_141b94a90();

void FUN_141c480c0(void)
{
    FUN_141b94a90();
    return;
}
}   // namespace f4m_141c480c0

// @f4 0x141c480d0
namespace f4m_141c480d0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141b0f450(void* manager, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext_141c480d0
{
    explicit ScopedMemoryContext_141c480d0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141c480d0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiObject_FUN_141b94ee0
{
public:
    NiObject_FUN_141b94ee0() throw();
    virtual void Slot0();
    long references;
    char unknown0c[4];
};

class BSAnimNote;

class NiObject : public NiObject_FUN_141b94ee0 {};

class BSAnimNotes : public NiObject
{
public:
    BSAnimNotes() throw() : NoteA(0), usNumNotes(0) {}
    virtual void Slot0();

    static NiObject* CreateObject();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    BSAnimNote** NoteA;         // 0x10
    uint16_t usNumNotes;        // 0x18
};

// src: PC_PDB_2019 0x141c480d0
NiObject* BSAnimNotes::CreateObject()
{
    ScopedMemoryContext_141c480d0 context(0x74);
    return new BSAnimNotes;
}
}   // namespace f4m_141c480d0

// @f4 0x141c48190
namespace f4m_141c48190 {
class BSAnimNotes;

BSAnimNotes* FUN_141c48190(BSAnimNotes* self)
{
    return self;
}
}   // namespace f4m_141c48190

// @f4 0x141c481a0
namespace f4m_141c481a0 {
class NiCloningProcess;
class BSAnimNote;

// src: PC_PDB_2019 0x141c481a0
class NiObject : public NiRefObject
{
public:
    void CopyMembers(NiObject* pDest, NiCloningProcess& arCloneData);
};

class BSAnimNotes : public NiObject
{
public:
    void CopyMembers(BSAnimNotes* pDest, NiCloningProcess& arCloneData);

    BSAnimNote** NoteA;
    unsigned short usNumNotes;
};

// src: PC_PDB_2019 0x141c481a0
void BSAnimNotes::CopyMembers(BSAnimNotes* pDest, NiCloningProcess& arCloneData)
{
    NiObject::CopyMembers(pDest, arCloneData);
}
}   // namespace f4m_141c481a0

// @f4 0x141c481b0
namespace f4m_141c481b0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned short u18;
};
extern void* DAT_142e242d8[];
void FUN_141b94ee0(Object* apThis);

Object* FUN_141c481b0(Object* apThis)
{
	FUN_141b94ee0(apThis);
	apThis->pVtable = DAT_142e242d8;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_141c481b0

// @f4 0x141c481f0
namespace f4m_141c481f0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern volatile long DAT_145c08e70;   // live NiRefObject count

void FUN_141b0f450(void* manager, int* state) throw();

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&DAT_145c08e70); }
    virtual void DeleteThis() throw();

    volatile long refCount;   // 0x08
};

class BSAnimNote
{
public:
    virtual ~BSAnimNote() throw();
};

// src: RTTI
class BSAnimNotes : public NiRefObject
{
public:
    virtual ~BSAnimNotes() throw();

    BSAnimNote** notes;   // 0x10
    uint16_t count;       // 0x18
};

BSAnimNotes::~BSAnimNotes() throw()
{
    for (uint32_t i = 0; i < count; ++i)
    {
        BSAnimNote* note = notes[i];
        if (note)
            delete note;
    }
    BSAnimNote** data = notes;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(data, false);
}
}   // namespace f4m_141c481f0

// @f4 0x141c482c0
namespace f4m_141c482c0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c480d0();

void FUN_141c482c0(void)
{
    FUN_141c480d0();
    return;
}
}   // namespace f4m_141c482c0

// @f4 0x141c482d0
namespace f4m_141c482d0 {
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

void FUN_141c482d0(Object* object, uint64_t value, uint32_t count)
{
    object->total += object->unknown028(value, (uint64_t)count << 2);
}
}   // namespace f4m_141c482d0

// @f4 0x141c482f0
namespace f4m_141c482f0 {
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
void FUN_141c482f0(NiBinaryStream& stream, uint32_t* values, uint32_t count)
{
    uint32_t elementSize = sizeof(uint32_t);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_141c482f0

// @f4 0x141c48320
namespace f4m_141c48320 {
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

void FUN_141c48320(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace f4m_141c48320

// @f4 0x141c48350
namespace f4m_141c48350 {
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

void FUN_141c48350(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_141c48350

// @f4 0x141c48380
namespace f4m_141c48380 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c481f0(void*, int);

void* FUN_141c48380(void* apArg1, int apArg2)
{
    FUN_141c481f0(apArg1, apArg2);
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
}   // namespace f4m_141c48380

// @f4 0x141c483e0
namespace f4m_141c483e0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bbb8;

class BSAnimNotes {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSAnimNotes::GetRTTI() const
{
    return &DAT_145c0bbb8;
}
}   // namespace f4m_141c483e0

// @f4 0x141c483f0
namespace f4m_141c483f0 {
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

// src: RTTI (.?AVBSGrabIKNote@@); the fields this function streams
struct BSGrabIKNoteStreamView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t value18;  // 18
    uint32_t value1C;  // 1C
    uint32_t value20;  // 20
};

void FUN_141c47c80(BSGrabIKNoteStreamView* object, PairStream& stream);  // the base class's LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by BSGrabIKNote) and RTTI. Streams the base part, then
// 3 fields in the order the format keeps them.
void LoadBinary(BSGrabIKNoteStreamView* object, PairStream& stream)
{
    FUN_141c47c80(object, stream);
    PairLoadBinary(stream, object->value18);
    PairLoadBinary(stream, object->value1C);
    PairLoadBinary(stream, object->value20);
}
}   // namespace f4m_141c483f0

// @f4 0x141c48480
namespace f4m_141c48480 {
void FUN_141c47cf0();

void FUN_141c48480(void)
{
    FUN_141c47cf0();
    return;
}
}   // namespace f4m_141c48480

// @f4 0x141c48490
namespace f4m_141c48490 {
unsigned char FUN_141c47d00();

bool FUN_141c48490()
{
    unsigned char result = FUN_141c47d00();
    return result != 0;
}
}   // namespace f4m_141c48490

// @f4 0x141c484b0
namespace f4m_141c484b0 {
// Binary input/output stream the object loader reads from.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t DoRead(void* buffer, size_t bytes);

    uint64_t absoluteCurrentPos;
};

// The engine's object stream; only the input stream is named.  src: RTTI
struct NiStreamInput {
    char unknown000[0x3a0];
    NiBinaryStream* input;
};

// An object that loads three 32-bit values after its base class data.  src: reasoned name
struct StreamedTripleObject {
    char base[0x18];
    uint32_t values[3];
};

void FUN_141c47d20(StreamedTripleObject* object, NiStreamInput* stream);

// LoadBinary: reads the base class data, then three 32-bit values.  src: reasoned name
void FUN_141c484b0(StreamedTripleObject* object, NiStreamInput* stream)
{
    FUN_141c47d20(object, stream);
    NiBinaryStream* input = stream->input;
    input->absoluteCurrentPos += input->DoRead(&object->values[0], 4);
    input = stream->input;
    input->absoluteCurrentPos += input->DoRead(&object->values[1], 4);
    input = stream->input;
    input->absoluteCurrentPos += input->DoRead(&object->values[2], 4);
}
}   // namespace f4m_141c484b0

// @f4 0x141c48660
namespace f4m_141c48660 {
// src: PC_PDB_2019 0x141c48660
// NiObject* BSGrabIKNote::CreateClone(NiCloningProcess& arCloneData) (Gamebryo/CoreLibs/NiAnimation/BSGrabIKNote.cpp):
// makes a new note and copies this note's settings into it.

extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class NiCloningProcess;

// src: PC_PDB_2019 (NiObject)
class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

protected:
    NiObject() throw();
};

// src: PC_PDB_2019 (BSAnimNote)
class BSAnimNote : public NiObject
{
public:
    enum ANIM_NOTE_TYPE
    {
        ANT_INVALID = 0,
        ANT_GRABIK = 1,
        ANT_LOOKIK = 2
    };

    BSAnimNote(ANIM_NOTE_TYPE aeType) : eType(aeType), fTime(0.0f) {}

    void CopyMembers(BSAnimNote* apDest, NiCloningProcess& arCloneData);

    ANIM_NOTE_TYPE eType;   // 10
    float fTime;            // 14
};

// src: PC_PDB_2019 (BSGrabIKNote)
class BSGrabIKNote : public BSAnimNote
{
public:
    enum GRABIK_ARM
    {
        GRABIK_LEFT = 0,
        GRABIK_RIGHT = 1
    };

    enum GRABIK_STATE
    {
        GRABIK_OFF = 0,
        GRABIK_ON = 1
    };

    BSGrabIKNote() : BSAnimNote(ANT_GRABIK), eArm(GRABIK_LEFT), fGain(0.0f), eState(GRABIK_OFF) {}

    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

    void CopyMembers(BSGrabIKNote* apDest, NiCloningProcess& arCloneData)
    {
        BSAnimNote::CopyMembers(apDest, arCloneData);
        apDest->eArm = eArm;
        apDest->fGain = fGain;
        apDest->eState = eState;
    }

    GRABIK_ARM eArm;        // 18
    float fGain;            // 1c
    GRABIK_STATE eState;    // 20
};

NiObject* BSGrabIKNote::CreateClone(NiCloningProcess& arCloneData)
{
    BSGrabIKNote* pClone = new BSGrabIKNote;
    CopyMembers(pClone, arCloneData);
    return pClone;
}
}   // namespace f4m_141c48660

// @f4 0x141c48710
namespace f4m_141c48710 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

void FUN_141c47df0();

void FUN_141c48710(Object* apThis, Arg1* apArg1)
{
	FUN_141c47df0();
	apArg1->u18 = apThis->u18;
	apArg1->u1c = apThis->u1c;
	unsigned int v0 = apThis->u20;
	apArg1->u20 = v0;
}
}   // namespace f4m_141c48710

// @f4 0x141c48750
namespace f4m_141c48750 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	float f14;
	unsigned int u18;
	float f1c;
	unsigned int u20;
};

extern void* DAT_142e24588[];
void FUN_141b94ee0();

Object* FUN_141c48750(Object* apThis, float afArg1, unsigned int auiArg2, float afArg3, unsigned int auiArg4)
{
	FUN_141b94ee0();
	apThis->f14 = afArg1;
	apThis->pVtable = DAT_142e24588;
	apThis->f1c = afArg3;
	apThis->u18 = (unsigned int)auiArg2;
	apThis->u20 = (unsigned int)auiArg4;
	apThis->u10 = 1;
	return apThis;
}
}   // namespace f4m_141c48750

// @f4 0x141c487c0
namespace f4m_141c487c0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	float f14;
	unsigned __int64 u18;
	unsigned int u20;
};

extern void* DAT_142e24588[];
void FUN_141b94ee0();

Object* FUN_141c487c0(Object* apThis, float afArg1)
{
	FUN_141b94ee0();
	apThis->u10 = 1;
	apThis->f14 = afArg1;
	apThis->pVtable = DAT_142e24588;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_141c487c0

// @f4 0x141c48810
namespace f4m_141c48810 {
struct BSGrabIKNote;

struct BSGrabIKNote
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    __int64 m10; // +0x10
    void* m18; // +0x18
    unsigned int m20; // +0x20
    BSGrabIKNote() throw();
};

extern uint8_t DAT_142e24588[];
void FUN_141b94ee0(void*);

BSGrabIKNote::BSGrabIKNote()
{
    FUN_141b94ee0(this);
    (&this->m18)[0] = 0;
    (&this->m0)[0] = DAT_142e24588;
    (&this->m10)[0] = 1;
    this->m20 = 0;
}
}   // namespace f4m_141c48810

// @f4 0x141c489b0
namespace f4m_141c489b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c485a0();

void FUN_141c489b0(void)
{
    FUN_141c485a0();
    return;
}
}   // namespace f4m_141c489b0

// @f4 0x141c489c0
namespace f4m_141c489c0 {
class Stream_141c489c0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual uint64_t Write(const void* data, uint64_t size);

    uint64_t position;      // 0x08

    void WriteDwords(const void* data, uint32_t count)
    {
        position += Write(data, (uint64_t)count * 4);
    }
};

void FUN_141c489c0(Stream_141c489c0* self, const void* data, uint32_t count)
{
    self->WriteDwords(data, count);
}
}   // namespace f4m_141c489c0

// @f4 0x141c489e0
namespace f4m_141c489e0 {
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

void FUN_141c489e0(Object* object, uint64_t value, uint32_t count)
{
    object->total += object->unknown028(value, (uint64_t)count << 2);
}
}   // namespace f4m_141c489e0

// @f4 0x141c48a00
namespace f4m_141c48a00 {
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
void FUN_141c48a00(NiBinaryStream& stream, uint32_t* values, uint32_t count)
{
    uint32_t elementSize = sizeof(uint32_t);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_141c48a00

// @f4 0x141c48a30
namespace f4m_141c48a30 {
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

// src: RTTI
class BSGrabIKNote {
public:
    // src: modding community (Buffout 4 PDB)
    enum GRABIK_STATE {
    };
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
void NiBinaryStreamSave<BSGrabIKNote::GRABIK_STATE>(NiBinaryStream& stream, BSGrabIKNote::GRABIK_STATE* values, uint32_t count)
{
    uint32_t elementSize = sizeof(BSGrabIKNote::GRABIK_STATE);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_141c48a30

// @f4 0x141c48a60
namespace f4m_141c48a60 {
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

void FUN_141c48a60(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace f4m_141c48a60

// @f4 0x141c48a90
namespace f4m_141c48a90 {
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

void FUN_141c48a90(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace f4m_141c48a90

// @f4 0x141c48ac0
namespace f4m_141c48ac0 {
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

void FUN_141c48ac0(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_141c48ac0

// @f4 0x141c48af0
namespace f4m_141c48af0 {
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

void FUN_141c48af0(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_141c48af0

// @f4 0x141c48b20
namespace f4m_141c48b20 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	float f14;
};

extern void* DAT_142e24438[];
void FUN_141b94ee0();

Object* FUN_141c48b20(Object* apThis, unsigned int auiArg1, float afArg2)
{
	FUN_141b94ee0();
	apThis->f14 = afArg2;
	apThis->u10 = (unsigned int)auiArg1;
	apThis->pVtable = DAT_142e24438;
	return apThis;
}
}   // namespace f4m_141c48b20

// @f4 0x141c48b80
namespace f4m_141c48b80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c47e30(void*, int);

void* FUN_141c48b80(void* apArg1, int apArg2)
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
}   // namespace f4m_141c48b80

// @f4 0x141c48be0
namespace f4m_141c48be0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bba8;

class BSAnimNote {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSAnimNote::GetRTTI() const
{
    return &DAT_145c0bba8;
}
}   // namespace f4m_141c48be0

// @f4 0x141c48bf0
namespace f4m_141c48bf0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bbc8;

class BSGrabIKNote {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSGrabIKNote::GetRTTI() const
{
    return &DAT_145c0bbc8;
}
}   // namespace f4m_141c48bf0

// @f4 0x141c48c00
namespace f4m_141c48c00 {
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

// src: RTTI (.?AVBSLookIKNote@@); the two fields this function streams
struct BSLookIKNoteView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t value18;  // 18
    uint32_t value1C;  // 1C
};

void FUN_141c47c80(BSLookIKNoteView* object, PairStream& stream);  // the base class's LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by BSLookIKNote) and RTTI. Streams the base part, then
// the fields at +0x18 and +0x1C.
void LoadBinary(BSLookIKNoteView* object, PairStream& stream)
{
    FUN_141c47c80(object, stream);
    PairLoadBinary(stream, object->value18);
    PairLoadBinary(stream, object->value1C);
}
}   // namespace f4m_141c48c00

// @f4 0x141c48c70
namespace f4m_141c48c70 {
void FUN_141c47cf0();

void FUN_141c48c70(void)
{
    FUN_141c47cf0();
    return;
}
}   // namespace f4m_141c48c70

// @f4 0x141c48c80
namespace f4m_141c48c80 {
unsigned char FUN_141c47d00();

bool FUN_141c48c80()
{
    unsigned char result = FUN_141c47d00();
    return result != 0;
}
}   // namespace f4m_141c48c80

// @f4 0x141c48ca0
namespace f4m_141c48ca0 {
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

// src: RTTI (.?AVBSLookIKNote@@); the two fields this function streams
struct BSLookIKNoteView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t value18;  // 18
    uint32_t value1C;  // 1C
};

void FUN_141c47d20(BSLookIKNoteView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSLookIKNote) and RTTI. Streams the base part, then
// the fields at +0x18 and +0x1C.
void SaveBinary(BSLookIKNoteView* object, PairStream& stream)
{
    FUN_141c47d20(object, stream);
    PairSaveBinary(stream, object->value18);
    PairSaveBinary(stream, object->value1C);
}
}   // namespace f4m_141c48ca0

// @f4 0x141c48e20
namespace f4m_141c48e20 {
class NiCloningProcess;

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: reasoned name for the allocator stored in the initialization buffer
inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

// src: PC_PDB_2019 0x141b94ee0
class NiObject
{
public:
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

protected:
    NiObject() throw();

private:
    unsigned int refCount; // src: modding community
};

// src: PC_PDB_2019 0x141c47df0
class BSAnimNote : public NiObject
{
public:
    void CopyMembers(BSAnimNote* clone, NiCloningProcess& arCloneData);

protected:
    enum AnimNoteType
    {
        kLookIK = 2
    };

    explicit BSAnimNote(AnimNoteType type) : eType(type), fTime(0.0f) {}

private:
    AnimNoteType eType; // src: reasoned name from the note type passed to construction
    float fTime; // src: reasoned name for an animation note timestamp
};

// src: PC_PDB_2019 0x141c48e20
class BSLookIKNote : public BSAnimNote
{
public:
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

    void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

    BSLookIKNote() : BSAnimNote(kLookIK), fGain(0.0f), eState(kInactive) {}

private:
    enum LOOKIK_STATE
    {
        kInactive = 0 // src: reasoned name for the initial state
    };

    float fGain;
    LOOKIK_STATE eState;
};

// src: PC_PDB_2019 0x141c48e20
NiObject* BSLookIKNote::CreateClone(NiCloningProcess& arCloneData)
{
    BSLookIKNote* clone = new BSLookIKNote;
    BSAnimNote::CopyMembers(clone, arCloneData);
    clone->fGain = fGain;
    clone->eState = eState;
    return clone;
}
}   // namespace f4m_141c48e20

// @f4 0x141c48ed0
namespace f4m_141c48ed0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
};

void FUN_141c47df0();

void FUN_141c48ed0(Object* apThis, Arg1* apArg1)
{
	FUN_141c47df0();
	apArg1->u18 = apThis->u18;
	unsigned int v0 = apThis->u1c;
	apArg1->u1c = v0;
}
}   // namespace f4m_141c48ed0

// @f4 0x141c48f10
namespace f4m_141c48f10 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	float f14;
	float f18;
	unsigned int u1c;
};

extern void* DAT_142e246e8[];
void FUN_141b94ee0();

Object* FUN_141c48f10(Object* apThis, float afArg1, float afArg2, unsigned int auiArg3)
{
	FUN_141b94ee0();
	apThis->f14 = afArg1;
	apThis->pVtable = DAT_142e246e8;
	apThis->f18 = afArg2;
	apThis->u10 = 2;
	apThis->u1c = (unsigned int)auiArg3;
	return apThis;
}
}   // namespace f4m_141c48f10

// @f4 0x141c48f80
namespace f4m_141c48f80 {
// The engine object base: a vftable pointer, a reference count, then padding.
// Its constructor is external; the decorated name binds to the game's base ctor.
class NiObject {
public:
    virtual void LinkObject(void* stream);
    virtual bool IsEqual(const NiObject* other);

protected:
    NiObject();

    unsigned int m_uiRefCount;
};

// src: RTTI (vftable ??_7BSLookIKNote@@6B@ and the constructor's own decorated name).
// A look-at animation note; the enum selects the note type, the float its duration.
class BSLookIKNote : public NiObject {
public:
    BSLookIKNote(float duration);

    virtual bool ParseTextKey(const void* textKey);
    virtual void LinkObject(void* stream);
    virtual bool IsEqual(const NiObject* other);

    unsigned int m_noteType;
    float m_duration;
    unsigned int m_targetIndex;
    unsigned int m_flags;
};

BSLookIKNote::BSLookIKNote(float duration)
    : m_noteType(2), m_duration(duration), m_targetIndex(0), m_flags(0)
{
}
}   // namespace f4m_141c48f80

// @f4 0x141c48fd0
namespace f4m_141c48fd0 {
class NiObject
{
protected:
    NiObject();
public:
    virtual ~NiObject();

    uint32_t m_uiRefCount;      // 0x08
};

class BSAnimNote : public NiObject
{
public:
    enum AnimNoteType { ANT_DEFAULT = 0, ANT_GRABIK = 1, ANT_LOOKIK = 2 };

    BSAnimNote(AnimNoteType aeType = ANT_DEFAULT) : eType(aeType), fTime(0.0f) {}

    AnimNoteType eType;         // 0x10
    float fTime;                // 0x14
};

class BSLookIKNote : public BSAnimNote
{
public:
    enum LOOKIK_STATE { LOOKIK_STATE_0 = 0 };

    BSLookIKNote();
    virtual ~BSLookIKNote();

    float fGain;                // 0x18
    LOOKIK_STATE eState;        // 0x1c
};

// src: PC_PDB_2019 0x141c48fd0
BSLookIKNote::BSLookIKNote() : BSAnimNote(ANT_LOOKIK), fGain(0.0f), eState(LOOKIK_STATE_0)
{
}
}   // namespace f4m_141c48fd0
