// src/f4staging/f4blk_141b50000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPointer_NiTexture.h"
#include <string.h>
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x141b5f040
namespace f4m_141b5f040 {
class ArchiveFile;

int FUN_141b5f040(const ArchiveFile*)
{
    return 0;
}
}   // namespace f4m_141b5f040

// @f4 0x141b5f050
namespace f4m_141b5f050 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x1b8];
	unsigned __int64 u1c0;
	unsigned __int64 u1c8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e103b8[];
void FUN_141b586a0(unsigned __int64);
void FUN_141b0f450(void*, void*);
void FUN_141b5e8c0(Object*);

void FUN_141b5f050(Object* apThis)
{
	unsigned __int64 v0 = apThis->u1c0;
	apThis->pVtable = DAT_142e103b8;
	if (v0)
	{
	FUN_141b586a0(v0);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	}
	unsigned __int64 v1 = apThis->u1c8;
	if (v1)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v1, false);
	}
	FUN_141b5e8c0(apThis);
}
}   // namespace f4m_141b5f050

// @f4 0x141b5f100
namespace f4m_141b5f100 {
extern "C" void* FUN_140042ee0(void* self);

struct FUN_141b5e960_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    uint8_t unk4c;
};

extern "C" uint8_t FUN_141b5f100(FUN_141b5e960_Struct* self)
{
    if (self->unk30 == 0) {
        self->unk20 = 0;
        self->unk18 = 0;
        self->unk30 = 0;
        if (self->unk10 != nullptr) {
            self->unk30 = (uint64_t)FUN_140042ee0(self->unk10);
        }
        self->unk4c = 1;
    }
    return 1;
}
}   // namespace f4m_141b5f100

// @f4 0x141b5f150
namespace f4m_141b5f150 {
class Stream_141b5f150 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void* Slot07(void* value, unsigned int count);
};

// src: reasoned; vtable slot 7 with the value and a count of 1 (a second stream type). Name unknown.
void* FUN_141b5f150(Stream_141b5f150* stream, void* value)
{
    return stream->Slot07(value, 1);
}
}   // namespace f4m_141b5f150

// @f4 0x141b5f170
namespace f4m_141b5f170 {
// A file stream over a compressed archive entry.  src: RTTI
class CompressedArchiveFile {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual uint64_t Read(void* buffer, uint64_t size);
    virtual void Unk06();
    virtual void FUN_141b5f170(uint64_t size);

    uint64_t position;
};

// Skips size bytes by reading them into nowhere.
void CompressedArchiveFile::FUN_141b5f170(uint64_t size) {
    position += Read(0, size);
}
}   // namespace f4m_141b5f170

// @f4 0x141b5f1a0
namespace f4m_141b5f1a0 {
struct Obj {
    char m_pad_0x0[0x1d0];
    void* m_value;
};

void* FUN_141b5f1a0(Obj* self) { return self->m_value; }
}   // namespace f4m_141b5f1a0

// @f4 0x141b5f1b0
namespace f4m_141b5f1b0 {
struct Obj {
    char m_pad_0x0[0x1d0];
    void* m_value;
};

void* FUN_141b5f1b0(Obj* self) { return self->m_value; }
}   // namespace f4m_141b5f1b0

// @f4 0x141b5f1c0
namespace f4m_141b5f1c0 {
struct Obj {
    char m_pad_0x0[0x1b0];
    void* m_value;
};

bool FUN_141b5f1c0(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_141b5f1c0

// @f4 0x141b5f1e0
namespace f4m_141b5f1e0 {
extern "C" {
    struct VTable_140135ec0 {
        void* unk_0x00;
        void* unk_0x08;
        void* unk_0x10;
        void* unk_0x18;
        void* unk_0x20;
        uint64_t (*func_0x28)(void*);
    };
}

void FUN_141b5f1e0(void* self) {
    VTable_140135ec0* vtable = *(VTable_140135ec0**)self;
    uint64_t result = vtable->func_0x28(self);
    uint64_t* field_ptr = (uint64_t*)((uint8_t*)self + 8);
    *field_ptr += result;
}
}   // namespace f4m_141b5f1e0

// @f4 0x141b5f3f0
namespace f4m_141b5f3f0 {
struct internal_state;

// src: zlib 1.2.7 stream declaration and status constants
struct z_stream_s
{
    unsigned char* next_in;
    unsigned int avail_in;
    unsigned long total_in;
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned long total_out;
    char* msg;
    internal_state* state;
    void* (*zalloc)(void*, unsigned int, unsigned int);
    void (*zfree)(void*, void*);
    void* opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
};

extern "C" int inflate(z_stream_s* stream, int flush);
extern "C" int inflateEnd(z_stream_s* stream);

enum ZlibStatus
{
    Z_STREAM_ERROR = -2,
    Z_DATA_ERROR = -3,
    Z_MEM_ERROR = -4,
    Z_STREAM_END = 1,
    Z_NEED_DICT = 2
};

enum ZlibFlush
{
    Z_SYNC_FLUSH = 2
};

// src: PDB 1.10.155 (class and size)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();

protected:
    unsigned __int64 streamState; // src: reasoned name for the remaining base storage
};

// src: PDB 1.10.155 (class, size and buffer members)
class NiFile : public NiBinaryStream
{
protected:
    bool Flush(); // src: PC_PDB_2019 0x141b3ed00

    unsigned __int64 m_uiBufferAllocSize;
    unsigned __int64 m_uiBufferReadSize;
    unsigned __int64 m_uiPos;
    unsigned __int64 m_uiCurrentFilePos;
    char* m_pBuffer;
    unsigned __int64 fileStateLow; // src: reasoned name for unclassified file state
    unsigned __int64 fileStateHigh;
    int m_eMode;
    bool m_bGood;
};

// src: PDB 1.10.155 (class, size and file members)
class BSFile : public NiFile
{
protected:
    bool bUseAuxBuffer;
    char* m_pAuxBuffer;
    int iAuxTrueFilePos;
    unsigned int iAuxBufferMinIndex;
    unsigned int iAuxBufferMaxIndex;
    char pFileName[260];
    unsigned __int64 uiResult;
    unsigned __int64 uiIOSize;
    unsigned __int64 uiTrueFilePos;
    unsigned __int64 uiFileSize;
    bool bVirtualAlloc;
    unsigned __int64 fileStateFirst; // src: reasoned name for unclassified derived file state
    unsigned __int64 fileStateSecond;
    unsigned __int64 fileStateThird;
};

class Archive;

// src: PDB 1.10.155 (smart pointer layout)
template <> class NiPointer<Archive>
{
public:
    Archive* m_pObject;
};

// src: PDB 1.10.155 (class, base and archive members)
class ArchiveFile : public BSFile
{
public:
    unsigned __int64 ReadFromArchive(void* apReadBuffer, unsigned __int64 auiByteCount, __int64 aiOffset); // src: PC_PDB_2019 0x141b5ec30

protected:
    NiPointer<Archive> spArchive;
    __int64 iArchiveOffset;
};

// src: PC_PDB_2019 0x141b5f3f0
class CompressedArchiveFile : public ArchiveFile
{
protected:
    unsigned __int64 StandardReadF(void* apReadBuffer, unsigned __int64 auiByteCount);

    void* pZStream;
    char* pUncompressedBuffer;
    unsigned __int64 uiUncompressedFileSize;
    unsigned __int64 uiUncompressedBufferSize;
    unsigned __int64 uiUncompressedBufferPos;
    unsigned __int64 uiUncompressedBufferReadSize;
};

// src: PC_PDB_2019 0x141b5f3f0
unsigned __int64 CompressedArchiveFile::StandardReadF(void* apReadBuffer, unsigned __int64 auiByteCount)
{
    // src: reasoned names for the stream and buffered read progress.
    unsigned __int64 uiRemaining = auiByteCount;
    unsigned __int64 uiBuffered = uiUncompressedBufferReadSize;
    z_stream_s* pStream = static_cast<z_stream_s*>(pZStream);
    auiByteCount = uiUncompressedBufferPos; // Q14: Reuse the byte-count storage for the buffer offset.
    unsigned __int64 uiBytesRead = 0;
    uiBuffered -= auiByteCount;
    if (uiRemaining > uiBuffered)
    {
        if (uiBuffered)
        {
            if (apReadBuffer)
            {
                memcpy(apReadBuffer, pUncompressedBuffer + auiByteCount, uiBuffered);
                apReadBuffer = static_cast<char*>(apReadBuffer) + uiBuffered;
            }
            uiRemaining -= uiBuffered;
            uiBytesRead = uiBuffered;
        }
        uiUncompressedBufferPos = 0;
        uiUncompressedBufferReadSize = 0;
        while (uiRemaining)
        {
            pStream->avail_out = static_cast<unsigned int>(uiUncompressedBufferSize);
            pStream->next_out = reinterpret_cast<unsigned char*>(pUncompressedBuffer);
            while (pStream->avail_out)
            {
                unsigned __int64 uiAvailable = m_uiBufferReadSize - m_uiPos;
                pStream->avail_in = static_cast<unsigned int>(uiAvailable);
                pStream->next_in = reinterpret_cast<unsigned char*>(m_pBuffer + m_uiPos);
                if (uiAvailable)
                {
                    int iStatus = inflate(pStream, Z_SYNC_FLUSH);
                    if (iStatus == Z_DATA_ERROR || iStatus == Z_STREAM_ERROR || iStatus == Z_NEED_DICT || iStatus == Z_MEM_ERROR)
                    {
                        inflateEnd(pStream);
                        uiRemaining = 0;
                        break;
                    }
                    if (iStatus == Z_STREAM_END)
                        break;
                }
                m_uiPos += uiAvailable - pStream->avail_in;
                uiTrueFilePos += uiAvailable - pStream->avail_in;
                if (pStream->avail_in == 0)
                {
                    Flush();
                    m_uiBufferReadSize = ReadFromArchive(m_pBuffer, m_uiBufferAllocSize, 0);
                }
            }
            uiUncompressedBufferReadSize = uiUncompressedBufferSize - pStream->avail_out;
            if (!uiUncompressedBufferReadSize)
                break;
            if (uiRemaining > uiUncompressedBufferReadSize)
            {
                uiRemaining -= uiUncompressedBufferReadSize;
                uiBytesRead += uiUncompressedBufferReadSize;
                if (apReadBuffer)
                {
                    memcpy(apReadBuffer, pUncompressedBuffer, uiUncompressedBufferReadSize);
                    apReadBuffer = static_cast<char*>(apReadBuffer) + uiUncompressedBufferReadSize;
                }
            }
            else
            {
                if (apReadBuffer)
                    memcpy(apReadBuffer, pUncompressedBuffer, uiRemaining);
                uiUncompressedBufferPos += uiRemaining;
                return uiBytesRead + uiRemaining;
            }
        }
    }
    else
    {
        if (apReadBuffer)
            memcpy(apReadBuffer, pUncompressedBuffer + auiByteCount, uiRemaining);
        uiUncompressedBufferPos += uiRemaining;
        return uiRemaining;
    }
    return uiBytesRead;
}
}   // namespace f4m_141b5f3f0

// @f4 0x141b5f5e0
namespace f4m_141b5f5e0 {
class CompressedArchiveFile;

int FUN_141b5f5e0(const CompressedArchiveFile*)
{
    return 0;
}
}   // namespace f4m_141b5f5e0

// @f4 0x141b5f5f0
namespace f4m_141b5f5f0 {
class CompressedArchiveFile;

int FUN_141b5f5f0(const CompressedArchiveFile*)
{
    return 0;
}
}   // namespace f4m_141b5f5f0

// @f4 0x141b5f600
namespace f4m_141b5f600 {
void FUN_141b5f3f0();

void FUN_141b5f600(void)
{
    FUN_141b5f3f0();
    return;
}
}   // namespace f4m_141b5f600

// @f4 0x141b5f610
namespace f4m_141b5f610 {
class CompressedArchiveFile;

int FUN_141b5f610(const CompressedArchiveFile*)
{
    return 0;
}
}   // namespace f4m_141b5f610

// @f4 0x141b5f620
namespace f4m_141b5f620 {
// src: PC_PDB_2019 0x141b5f620
void StandardizeDataPath(char const* apFileName, char* apStandardizedFileName, unsigned __int64 auiOutSize)
{
    size_t length = strlen(apFileName);

    const char* source = apFileName;
    if (length > 3 && apFileName[1] == ':')
        source += 3;

    if (_strnicmp(source, "data\\", 5) == 0)
        source += 5;

    strcpy_s(apStandardizedFileName, auiOutSize, source);
}
}   // namespace f4m_141b5f620

// @f4 0x141b5f6a0
namespace f4m_141b5f6a0 {
// src: PC_PDB_2019 0x141b5f6a0
// src: fnv_decomp (src/bssystem/archive.cpp, QuickSortSortKeys; names and structure only)

struct BSHash
{
    unsigned char cLast;
    unsigned char cLast2;
    unsigned char cLength;
    unsigned char cFirst;
    unsigned int iCRC;
};

static inline unsigned __int64 HashValue(const BSHash* h)
{
    return *reinterpret_cast<const unsigned __int64*>(h);
}

static inline int CompareHashes(const BSHash* a, const BSHash* b)
{
    if (HashValue(a) < HashValue(b))
        return -1;
    else if (HashValue(a) > HashValue(b))
        return 1;
    return 0;
}

void QuickSortHashArray(BSHash** apHashArray, int aiLeft, int aiRight)
{
    int iLeftStart = aiLeft;
    int iRightStart = aiRight;
    int iPivot = aiLeft;
    BSHash* pPivot = apHashArray[iPivot];
    while (aiLeft < aiRight)
    {
        while (CompareHashes(apHashArray[aiRight], pPivot) >= 0 && aiLeft < aiRight)
            --aiRight;
        if (aiLeft != aiRight)
        {
            apHashArray[aiLeft] = apHashArray[aiRight];
            ++aiLeft;
        }
        while (CompareHashes(apHashArray[aiLeft], pPivot) <= 0 && aiLeft < aiRight)
            ++aiLeft;
        if (aiLeft != aiRight)
        {
            apHashArray[aiRight] = apHashArray[aiLeft];
            --aiRight;
        }
    }
    apHashArray[aiLeft] = pPivot;
    iPivot = aiLeft;
    aiLeft = iLeftStart;
    aiRight = iRightStart;
    if (aiLeft < iPivot)
        QuickSortHashArray(apHashArray, aiLeft, iPivot - 1);
    if (aiRight > iPivot)
        QuickSortHashArray(apHashArray, iPivot + 1, aiRight);
}
}   // namespace f4m_141b5f6a0

// @f4 0x141b5f790
namespace f4m_141b5f790 {
struct Object_141b5f790
{
    char pad[0x1b8];
    volatile long refCount;     // 0x1b8
};

struct Elem_141b5f790
{
    Elem_141b5f790(Object_141b5f790* o) : object(o)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    Object_141b5f790* object;
};
class Array_141b5f790 : public BSTArrayHeapAllocator
{
public:
    uint32_t FUN_141b5f790(Object_141b5f790* value);

    BSTArrayBase base;
};

uint32_t Array_141b5f790::FUN_141b5f790(Object_141b5f790* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(Elem_141b5f790));
    if (index != 0xffffffff)
        new ((Elem_141b5f790*)data + index) Elem_141b5f790(value);
    return index;
}
}   // namespace f4m_141b5f790

// @f4 0x141b5f840
namespace f4m_141b5f840 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141b5f840(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b5f840

// @f4 0x141b5f890
namespace f4m_141b5f890 {
// The same machine code as Find<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&) (0x14001cf40); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_141b5f890(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b5f890

// @f4 0x141b5f970
namespace f4m_141b5f970 {
extern "C" bool FUN_141b10e10(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, void*, uint32_t, uint32_t, uint32_t);

struct Archive {
    char pad[0x1b8];
    volatile long m_uiRefCount;
};

class ArchiveArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool FUN_141b5f970(uint32_t aiIndex, Archive* aP0); // src: PDB 1.10.155
};

bool ArchiveArray::FUN_141b5f970(uint32_t aiIndex, Archive* aP0)
{
    uint32_t iAllocSize = capacity;
    void* pBuffer = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> arFunctor(this);
    bool result = FUN_141b10e10(this, &arFunctor, pBuffer, iAllocSize, aiIndex, 8u);
    if (result) {
        Archive** slot = &((Archive**)data)[aiIndex];
        if (slot != nullptr) {
            *slot = aP0;
            if (aP0 != nullptr)
                _InterlockedIncrement(&aP0->m_uiRefCount);
        }
    }
    return result;
}
}   // namespace f4m_141b5f970

// @f4 0x141b5fa00
namespace f4m_141b5fa00 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141b5fa00: construct the array allocator and base, then return it.
void* FUN_141b5fa00(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b5fa00

// @f4 0x141b5fa20
namespace f4m_141b5fa20 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141b5fa20: construct the array allocator and base, then return it.
void* FUN_141b5fa20(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b5fa20

// @f4 0x141b5fad0
namespace f4m_141b5fad0 {
struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
};
void FUN_141b69a30(Object* apThis);

Object* FUN_141b5fad0(Object* apThis)
{
	FUN_141b69a30(apThis);
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_141b5fad0

// @f4 0x141b5fb20
namespace f4m_141b5fb20 {
struct BSHash;  // BSHash
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSHash*, BSTArrayHeapAllocator>
struct BSHashPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b5fb20();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSHashPtrArray::FUN_141b5fb20()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141b5fb20

// @f4 0x141b5fb60
namespace f4m_141b5fb60 {
// src: PC_PDB_2019 0x141b5fb60
// BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::~BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>
// Original source file: BSSystem/Archive.cpp
//
// Releases every handle in the block, frees the block through the allocator, clears the count, then
// runs the destructors of the two bases. The allocator's deallocator and both base destructors are
// bound to their own addresses in the shared symbols, so they are called by their placeholder names
// as free functions taking the object pointer, as the shared header convention allows.

// The reference-counted head of every referred object: its own vtable pointer, the destroy routine at
// vtable slot 1, and the reference count at 8.
class BSReferredObject
{
public:
	virtual ~BSReferredObject();
	virtual void Destroy();

	unsigned int uiReferenceCount;
};

class Archive
{
public:
	virtual void Function0();

	void* pPad[53];

	BSReferredObject referred;
};

// The intrusive reference-counted handle: one object pointer; the count lives in the object.
template <class T>
class NiPointer
{
public:
	T* pointer;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	~BSTArray();
};

extern "C" void FUN_141b111f0(void* pAllocator);   // BSTArrayHeapAllocator::Deallocate
extern "C" void FUN_141b10fc0(void* pBase);        // BSTArrayBase::~BSTArrayBase
extern "C" void FUN_141b11250(void* pBase);        // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
	if (this->data) {
		if (this->size) {
			Archive** iter = static_cast<Archive**>(this->data);
			for (size_t i = this->size; i > 0; --i) {
				Archive* pObj = *iter;
				if (pObj) {
					// Releasing the last reference asks the object to destroy itself.
					BSReferredObject* pRef = &pObj->referred;
					long lCount = _InterlockedDecrement((long*)&pRef->uiReferenceCount);
					if (lCount == 0) {
						pRef->Destroy();
					}
				}
				++iter;
			}
		}
		FUN_141b111f0(this);
		this->size = 0;
	}
	FUN_141b10fc0(&this->size);
	FUN_141b11250(this);
}

template class BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>;
}   // namespace f4m_141b5fb60

// @f4 0x141b5fc20
namespace f4m_141b5fc20 {
// The reference-counted interface embedded at 0x1b0.
struct RefCounted_14160b4e0
{
    virtual void unk00();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

struct Object_14160b4e0
{
    uint8_t              unk000[0x1b0];
    RefCounted_14160b4e0 ref; // 0x1b0
};

// A counted pointer to an object.
struct Pointer_14160b4e0
{
    Pointer_14160b4e0* FUN_14160b4e0(const Pointer_14160b4e0& other); // operator=

    Object_14160b4e0* ptr;
};

Pointer_14160b4e0* Pointer_14160b4e0::FUN_14160b4e0(const Pointer_14160b4e0& other)
{
    Object_14160b4e0* old = ptr;
    Object_14160b4e0* p = other.ptr;
    if (old != p)
    {
        if (p)
        {
            _InterlockedIncrement(&p->ref.refCount);
        }
        ptr = p;
        if (old)
        {
            RefCounted_14160b4e0* r = &old->ref;
            if (_InterlockedDecrement(&r->refCount) == 0)
            {
                r->DeleteThis();
            }
        }
    }
    return this;
}
}   // namespace f4m_141b5fc20

// @f4 0x141b5fc70
namespace f4m_141b5fc70 {
struct RefBlock_141b5fc70
{
    virtual void Unused();
    virtual void Destroy();

    volatile long refCount;     // 0x08

    void Release() { if (_InterlockedDecrement(&refCount) == 0) Destroy(); }
};

struct Object_141b5fc70
{
    uint8_t pad[0x1b0];
    RefBlock_141b5fc70 block;   // 0x1b0
};

struct Handle_141b5fc70
{
    Handle_141b5fc70* FUN_141b5fc70(Object_141b5fc70* newObject);

    Object_141b5fc70* object;
};

Handle_141b5fc70* Handle_141b5fc70::FUN_141b5fc70(Object_141b5fc70* newObject)
{
    Object_141b5fc70* old = object;
    if (old != newObject) {
        if (newObject)
            _InterlockedIncrement(&newObject->block.refCount);
        object = newObject;
        if (old)
            old->block.Release();
    }
    return this;
}
}   // namespace f4m_141b5fc70

// @f4 0x141b5fd70
namespace f4m_141b5fd70 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_141b5fd70(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141b5fd70

// @f4 0x141b5fdf0
namespace f4m_141b5fdf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b5fb60(void*, int);

void* FUN_141b5fdf0(void* apArg1, int apArg2)
{
    FUN_141b5fb60(apArg1, apArg2);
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
}   // namespace f4m_141b5fdf0

// @f4 0x141b5fe50
namespace f4m_141b5fe50 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x1b0];
    unsigned char m1b0; // +0x1b0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141b5fe50(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        Object3* sub = (Object3*)&apArg1->m0->m1b0;
        if (_InterlockedDecrement((long*)&sub->m8) == 0)
        {
            sub->vf1(apArg2);
        }
    }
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
}   // namespace f4m_141b5fe50

// @f4 0x141b5fec0
namespace f4m_141b5fec0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Archive;

void FUN_141b5d220(Archive* object);  // Archive's destructor

// src: RTTI (slot 0 of Archive's vtable, .?AVArchive@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(Archive* object, unsigned int flags)
{
    FUN_141b5d220(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b5fec0

// @f4 0x141b5ff20
namespace f4m_141b5ff20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ArchiveFile;

void FUN_141b5e8c0(ArchiveFile* object);  // ArchiveFile's destructor

// src: RTTI (slot 0 of ArchiveFile's vtable, .?AVArchiveFile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ArchiveFile* object, unsigned int flags)
{
    FUN_141b5e8c0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b5ff20

// @f4 0x141b5ff80
namespace f4m_141b5ff80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CompressedArchiveFile;

void FUN_141b5f050(CompressedArchiveFile* object);  // CompressedArchiveFile's destructor

// src: RTTI (slot 0 of CompressedArchiveFile's vtable, .?AVCompressedArchiveFile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CompressedArchiveFile* object, unsigned int flags)
{
    FUN_141b5f050(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b5ff80
