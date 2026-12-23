// src/f4staging/f4blk_142420000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142422080
namespace f4m_142422080 {
// Returns the fixed value 0x4; what the value means is not known yet.
int FUN_142422080()
{
    return 0x4;
}
}   // namespace f4m_142422080

// @f4 0x142422090
namespace f4m_142422090 {
// Returns the fixed value 0x4; what the value means is not known yet.
int FUN_142422090()
{
    return 0x4;
}
}   // namespace f4m_142422090

// @f4 0x1424220a0
namespace f4m_1424220a0 {
// Returns the fixed value 0x1; what the value means is not known yet.
int FUN_1424220a0()
{
    return 0x1;
}
}   // namespace f4m_1424220a0

// @f4 0x1424220b0
namespace f4m_1424220b0 {
struct Object_1424220b0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1424220b0(const Object_1424220b0* object)
{
    return object->value;
}
}   // namespace f4m_1424220b0

// @f4 0x1424220c0
namespace f4m_1424220c0 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword18To0And1CTo4(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[6];
    dest[1] = src[7];
    return dest;
}
}   // namespace f4m_1424220c0

// @f4 0x1424220d0
namespace f4m_1424220d0 {
// src: REASONED reads an unsigned field at a fixed offset.
uint8_t ReadByteAt1A0(const uint8_t* fields) {
    return fields[416];
}
}   // namespace f4m_1424220d0

// @f4 0x1424220e0
namespace f4m_1424220e0 {
// Always true (a trivial override).
bool FUN_1424220e0()
{
    return true;
}
}   // namespace f4m_1424220e0

// @f4 0x142422160
namespace f4m_142422160 {
// FUN_142422160: 23 bytes.

// The callee operates on a stored object at offset +8 of the receiver.
extern "C" void FUN_14245c830(void* object);

struct OwnerHolder {
    void* reserved; // +0x00
    void* object;   // +0x08
};

// src: reasoned name — passes the held object to FUN_14245c830 and reports success.
int FUN_142422160(OwnerHolder* self)
{
    FUN_14245c830(self->object);
    return true;
}
}   // namespace f4m_142422160

// @f4 0x142422230
namespace f4m_142422230 {
struct VObject {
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
    virtual __int64 Unk_0A(int, int);
};
typedef unsigned char (*Callback)(__int64);
typedef void (*Callback2)(__int64);

extern unsigned char DAT_142f1ab90[];
extern __int64 DAT_146577eb0;
unsigned char FUN_142422180(__int64);
void FUN_1424230c0(__int64, __int64, int, int);

__int64 FUN_142422230(__int64 unused, __int64 obj, __int64 obj2)
{
    __int64 ptr;
    __int64 result;
    __int64 value;
    if (obj != 0) {
        if (((Callback)*(__int64*)((char*)*(__int64*)obj + 0x10))(obj) != 0) {
            ptr = ((VObject*)DAT_146577eb0)->Unk_0A((int)(unsigned int)(0 + 72), 0);
            result = ptr;
            if (ptr != 0) {
                FUN_1424230c0(ptr, obj, (unsigned int)*(int*)((char*)obj2 + 0x20), 0);
                value = result;
                *(int*)((char*)result + 0x38) = 0;
                *(__int64*)((char*)result + 0x40) = 0;
                *(__int64*)result = (__int64)DAT_142f1ab90;
                if (FUN_142422180(value) != 0) goto done;
                ((Callback2)*(__int64*)((char*)*(__int64*)result + 0x10))(result);
            }
            result = 0;
            done:
            return result;
        }
    }
    return 0;
}
}   // namespace f4m_142422230

// @f4 0x1424222e0
namespace f4m_1424222e0 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

void FUN_14245c200(unsigned __int64, unsigned __int64, unsigned int);

unsigned int FUN_1424222e0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14245c200(apThis->u8, auiArg1, 0);
	return 1;
}
}   // namespace f4m_1424222e0

// @f4 0x142422300
namespace f4m_142422300 {
struct LibPNGInput;
struct Object2;

struct LibPNGInput
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
    uint8_t pad18[0x180];
    Object2* m198; // +0x198
    unsigned char m1a0; // +0x1a0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void* vf11(int);
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void* vf16();
};

int FUN_142421ef0(void*);
void FUN_1424226a0();
void FUN_142422710();
void* FUN_14245b130(void*);
void* FUN_14245cfc0(const char*, void*, void (*)(), int);
void* FUN_14245cfe0(void*, void*, int);
void* FUN_142465660(void*, void*, void (*)());

bool FUN_142422300(LibPNGInput* apThis)
{
    if (apThis->m1a0 != 0)
    {
        return true;
    }
    apThis->m198->vf16();
    apThis->m198->vf11(8);
    void* result3 = FUN_14245cfc0("1.5.13", &apThis->m8, FUN_1424226a0, 0);
    apThis->m8 = result3;
    if (result3 == 0)
    {
        return 0;
    }
    void* result4 = FUN_14245b130(result3);
    apThis->m10 = result4;
    if (result4 == 0)
    {
        FUN_14245cfe0(&apThis->m8, 0, 0);
        return false;
    }
    FUN_142465660(apThis->m8, apThis->m198, FUN_142422710);
    int result7 = FUN_142421ef0(&apThis->m8);
    if (result7 == 0)
    {
        FUN_14245cfe0(&apThis->m8, &apThis->m10, 0);
        return false;
    }
    apThis->m1a0 = 1;
    return true;
}
}   // namespace f4m_142422300

// @f4 0x1424226a0
namespace f4m_1424226a0 {
struct ErrorReport_1424226a0
{
    uint8_t unk00[0x28];              
    char message[0x64];               
};

void FUN_142936d0e(char* dest, size_t size, const char* src);
void FUN_142936d4a(char* dest, size_t size, const char* src, size_t count);
ErrorReport_1424226a0* FUN_14245f8d0();
void FUN_14245f850(void* context, int code);

void FUN_1424226a0(void* context, const char* msg)
{
    size_t length = strlen(msg);

    ErrorReport_1424226a0* report = FUN_14245f8d0();

    if (length < 100)
        FUN_142936d0e(report->message, 100, msg);
    else {
        FUN_142936d4a(report->message, 100, msg, 99);
        report->message[99] = 0;
    }

    FUN_14245f850(context, 1);
    __debugbreak();
    __assume(0);
}
}   // namespace f4m_1424226a0

// @f4 0x142422710
namespace f4m_142422710 {
class DataStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual int32_t Read(void* buffer, uint32_t size);
};

struct StreamReader;
DataStream* FUN_1424591e0(StreamReader* reader);
__declspec(noreturn) void FUN_14245fc40(StreamReader* reader, const char* message);

// Reads exactly size bytes or fails.
void FUN_142422710(StreamReader* reader, void* buffer, size_t size) {
    int32_t read = FUN_1424591e0(reader)->Read(buffer, static_cast<uint32_t>(size));
    if (read < 0 || static_cast<size_t>(read) != size) {
        FUN_14245fc40(reader, "Read Error.");
    }
}
}   // namespace f4m_142422710

// @f4 0x142422770
namespace f4m_142422770 {
// src: PC_PDB_2019 0x142422770

extern const char DAT_142f1ac00[];
void* FUN_1424591e0(void* self);
__declspec(noreturn) void FUN_14245fc40(void* self, const char* message);

// Scaleform::Render::PNG::png_write_data
void FUN_142422770(void* self, const void* data, size_t length)
{
    void* stream = FUN_1424591e0(self);
    void** vtbl = *(void***)stream;
    int written = ((int (*)(void*, const void*, int))vtbl[9])(stream, data, (int)length);
    if (written < 0 || (size_t)(long long)written != length) {
        FUN_14245fc40(self, DAT_142f1ac00);
    }
}
}   // namespace f4m_142422770

// @f4 0x1424227f0
namespace f4m_1424227f0 {
// Base subobject initialized by FUN_1424230c0 (Scaleform RefCountImplCore-style layout).
struct GFxBase {
    void* vtable;          // 0x00
    uint32_t refCount;     // 0x08
    uint32_t flags;        // 0x0c
    uint32_t handleId;     // 0x10
    uint32_t reserved;     // 0x14
    uint32_t localHandle;  // 0x18
    uint32_t state;        // 0x1c
    void* source;          // 0x20
    void* context;         // 0x28
    void* userData;        // 0x30
};

// Derived object: fixed-capacity array with an inline element buffer.
struct GFxArray : GFxBase {
    uint64_t occupied;     // 0x38
    uint32_t capacity;     // 0x40
    uint32_t alignment;    // 0x44
    void* data;            // 0x48
    uint64_t allocator;    // 0x50
    void* inlineItems[4];  // 0x58
};

extern "C" void FUN_1424230c0(GFxBase* self, void* source, uint32_t handleId, void* userData);
extern "C" char DAT_142f1ac90;

// FUN_1424227f0: constructs a GFxArray, chaining to its base constructor.
GFxArray* FUN_1424227f0(GFxArray* self, void* source, uint32_t handleId)
{
    FUN_1424230c0(self, source, handleId, 0);
    uint32_t* capacity = &self->capacity;
    self->vtable = &DAT_142f1ac90;
    self->occupied = 0;
    self->data = self->inlineItems;
    *capacity = 0x10000;
    self->allocator = 0;
    memset(self->inlineItems, 0, sizeof(self->inlineItems));
    return self;
}
}   // namespace f4m_1424227f0

// @f4 0x142422860
namespace f4m_142422860 {
extern void* const DAT_142f1ac90[];

void FUN_14213d880(void* data);
void FUN_142423400(void* source);

class MemoryHeap {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void* Alloc(unsigned __int64 size, const void* info);
    virtual void* Realloc(void* memory, unsigned __int64 size);
    virtual void Free(void* memory);
};

extern MemoryHeap* DAT_146577eb0;

struct RefCounted
{
    long RefCount;
};

struct ImageData
{
    void* pPlane0;
    void* pPlane1;
    void* pPlane2;
    RefCounted* pImage;
    int PlaneCount;
    int Format;
    int Width;
    int Height;
    int Pitch;
    int Unk3C;
    int Unk40;
    int Unk44;
};

struct FileImageSource
{
    virtual ~FileImageSource();
    void* Unk08;
    void* Unk10;
    void* Unk18;
    void* Unk20;
    void* Unk28;
    void* Unk30;
};

struct SIFHeaderInfo
{
    int Width;
    int Height;
    int Format;
    int Unk0C;
    int Unk10;
    int Unk14;
};

struct SIFFileImageSource : public FileImageSource
{
    virtual ~SIFFileImageSource();
    ImageData Data;
    SIFHeaderInfo HeaderInfo;
};
// src: PC_PDB_2019 0x142422860
void FUN_142422860(SIFFileImageSource* source)
{
    ImageData* pData = &source->Data;
    *reinterpret_cast<void* const**>(source) = DAT_142f1ac90;
    FUN_14213d880(pData);
    RefCounted* pImage = pData->pImage;
    if (pImage && _InterlockedDecrement(&pImage->RefCount) == 0)
        DAT_146577eb0->Free(pImage);
    FUN_142423400(source);
}
}   // namespace f4m_142422860

// @f4 0x1424228b0
namespace f4m_1424228b0 {
extern void* DAT_142f1a740[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_1424228b0(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1a740;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1424228b0

// @f4 0x1424228e0
namespace f4m_1424228e0 {
extern char DAT_142f1a740;

// Frees an allocation made by the aligned allocator (src: reasoned name, mangled symbol in the executable).
void FreeDefaultAlignedAllocation(void* memory);

// Stand-in for a heap-allocated object whose first pointer is a table address.
struct FUN_1424228e0_Object {
	void** table;
};

void* FUN_1424228e0(FUN_1424228e0_Object* object, unsigned char flags)
{
	object->table = (void**)&DAT_142f1a740;
	if (flags & 1)
		FreeDefaultAlignedAllocation(object);
	return object;
}
}   // namespace f4m_1424228e0

// @f4 0x142422990
namespace f4m_142422990 {
// src: Scaleform GFx 4.3.28, Src/Render/ImageFiles/SIF_ImageReader.cpp, SIFFileImageSource::Decode
// src: PC_PDB_2019 0x142422990

namespace Scaleform {

typedef unsigned int       UInt32;
typedef unsigned short     UInt16;
typedef unsigned char      UByte;
typedef unsigned __int64   UPInt;

class MemoryHeap
{
public:
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
    virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
    virtual void m8(); virtual void m9(); virtual void m10();
    virtual void* Realloc(void* p, UPInt size);
    virtual void  Free(void* p);
};
extern MemoryHeap* DAT_146577eb0;           // Memory::pGlobalHeap

namespace Render {

enum ImageFormat { Image_None = 0 };

struct Color
{
    UInt32 Raw;
    static Color FromColor32(UInt32 c) { Color r; r.Raw = c; return r; }
};

class Palette
{
    long            RefCount;
protected:
    UInt16          ColorCount;
    bool            HasAlphaFlag;
    Color           Colors[1];

public:
    Color& operator[] (unsigned i) { return Colors[i]; }

    void AddRef()  { _InterlockedExchangeAdd(&RefCount, 1); }
    void Release() { if ((_InterlockedExchangeAdd(&RefCount, -1) - 1) == 0) DAT_146577eb0->Free(this); }

    static Palette* Create(unsigned colorCount, bool hasAlpha, MemoryHeap* heap = 0);
};

template<class C> class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) {}
    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    C& operator * () const { return *pObject; }
};

struct ImagePlane
{
    UInt32  Width, Height;
    UPInt   Pitch, DataSize;
    UByte*  pData;
};

class ImageData
{
public:
    ImageFormat  Format;
    unsigned     Use;
    UByte        Flags;
    UByte        LevelCount;
    UInt16       RawPlaneCount;
    ImagePlane*  pPlanes;
    Ptr<Palette> pPalette;
    ImagePlane   Plane0;

    UPInt GetPitch() const { return pPlanes[0].Pitch; }
};

class File
{
public:
    virtual ~File();
    virtual void Pad1();
    virtual void Pad2();
    virtual void Pad3();
    virtual void Pad4();
    virtual void Pad5();
    virtual void Pad6();
    virtual void Pad7();
    virtual void Pad8();
    virtual void Pad9();
    virtual int Read(UByte* pbuffer, int numBytes);

    UByte   PRead8()  { UByte  v = 0; Read((UByte*)&v, 1); return v; }
    UInt16  PRead16() { UInt16 v = 0; Read((UByte*)&v, 2); return v; }
    UInt32  PRead32() { UInt32 v = 0; Read((UByte*)&v, 4); return v; }
    UByte   ReadUByte()   { return PRead8(); }
    UInt16  ReadUInt16()  { return PRead16(); }
    UInt32  ReadUInt32()  { return PRead32(); }
};

class ImageSource
{
public:
    virtual ~ImageSource();
    UPInt RefCountPad;
};

class FileImageSource : public ImageSource
{
protected:
    bool            FUN_1424237d0() const;

    ImageFormat     Format;
    struct ImageSize { unsigned Width, Height; } Size;
    unsigned        Use;
    File*           pFile;
    UPInt           FilePos;
    UPInt           FileLen;
    UPInt           ImageId;
};

namespace SIF {

struct SIFHeaderInfo
{
    ImageFormat Format;
    char        pad0[7];
    UByte       Flags;
    UByte       LevelCount;
    UInt16      RawPlaneCount;
    UInt32      Width, Height;
};

class SIFFileImageSource : public FileImageSource
{
public:
    typedef void (*CopyScanlineFunc)(UByte*, const UByte*, UPInt, Palette*, void*);
    virtual bool Decode(ImageData* pdest, CopyScanlineFunc copyScanline, void* arg) const;

    ImageData     Data;
    SIFHeaderInfo HeaderInfo;
};

bool SIFFileImageSource::Decode(ImageData* pdest, CopyScanlineFunc copyScanline, void* arg) const
{
    if (!FUN_1424237d0())
        return false;

    pdest->Flags |= HeaderInfo.Flags;

    UInt32 pitch = pFile->ReadUInt32();
    UInt32 dataSize = pFile->ReadUInt32();

    if (pdest->pPlanes[0].DataSize != dataSize || pdest->GetPitch() != pitch)
        return false;
    for (UPInt j = 0; j < pdest->pPlanes[0].DataSize; ++j)
    {
        pdest->pPlanes[0].pData[j] = pFile->ReadUByte();
    }

    for (UInt16 i = 1; i < pdest->RawPlaneCount; ++i)
    {
        UInt32 width = pFile->ReadUInt32();
        UInt32 height = pFile->ReadUInt32();
        UInt32 pitch = pFile->ReadUInt32();
        UInt32 dataSize = pFile->ReadUInt32();
        if (pdest->pPlanes[0].DataSize != dataSize || pdest->GetPitch() != pitch)
            return false;
        for (UPInt j = 0; j < pdest->pPlanes[i].DataSize; ++j)
        {
            pdest->pPlanes[i].pData[j] = pFile->ReadUByte();
        }
    }

    UInt16 colorCount = pFile->ReadUInt16();
    if (colorCount > 0)
    {
        bool hasAlpha = (pFile->ReadUByte() != 0);
        pdest->pPalette = Palette::Create(colorCount, hasAlpha);
        for (UInt16 i = 0; i < colorCount; ++i)
        {
            (*pdest->pPalette)[i] = Color::FromColor32(pFile->ReadUInt32());
        }
    }
    else
    {
        pdest->pPalette = 0;
    }
    return true;
}

}}}
}   // namespace f4m_142422990

// @f4 0x142422c90
namespace f4m_142422c90 {
// Returns the fixed value 0xb; what the value means is not known yet.
int FUN_142422c90()
{
    return 0xb;
}
}   // namespace f4m_142422c90

// @f4 0x142422ca0
namespace f4m_142422ca0 {
// The target object is only accessed at offset 0x8a; the preceding storage is
// represented by named stand-in fields so the access keeps its real offset.
struct TargetState {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint16_t field88;
    uint8_t  count;
};

// Returns the stored count, with a floor of one.
int FUN_142422ca0(TargetState *a1)
{
    unsigned int value = a1->count;
    return value < 1U ? 1U : value;
}
}   // namespace f4m_142422ca0

// @f4 0x142422cc0
namespace f4m_142422cc0 {
struct Inner_142422cc0
{
    uint8_t unk00[0x8];
    void* value; // 0x08
};

struct Object_142422cc0
{
    void* FUN_142422cc0() const;

    uint8_t unk00[0x10];
    Inner_142422cc0* inner; // 0x10
};

// Returns the inner object's value.
void* Object_142422cc0::FUN_142422cc0() const
{
    return inner->value;
}
}   // namespace f4m_142422cc0

// @f4 0x142422d50
namespace f4m_142422d50 {
// src: Scaleform GFx 4.3.28, Src/Render/ImageFiles/SIF_ImageReader.cpp, SIFFileImageSource::ReadHeader
// src: PC_PDB_2019 0x142422d50


extern "C" int FUN_142936c92(const char*, const char*, unsigned __int64);

namespace Scaleform {
namespace Render {
namespace SIF {

typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef int SInt32;
typedef long long SInt64;

class File {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual SInt64 LTell();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual int Read(UByte* pbuf, int numBytes);
    virtual void v11(); virtual void v12(); virtual void v13();
    virtual int Seek(int offset, int origin);

    UInt32  PRead32() { UInt32 v = 0; Read((UByte*)&v, 4); return v; }
    UInt16  PRead16() { UInt16 v = 0; Read((UByte*)&v, 2); return v; }
    unsigned char PRead8() { unsigned char v = 0; Read((UByte*)&v, 1); return v; }
    inline UByte   ReadUByte()  { return (UByte)PRead8(); }
    inline UInt16  ReadUInt16() { return (UInt16)PRead16(); }
    inline UInt32  ReadUInt32() { return (UInt32)PRead32(); }
    inline SInt32  ReadSInt32() { return (SInt32)PRead32(); }
};

class ImageSize {
public:
    UInt32 Width, Height;
    ImageSize() {}
    ImageSize(UInt32 w, UInt32 h) : Width(w), Height(h) {}
    ImageSize& operator=(const ImageSize& o) { Width = o.Width; Height = o.Height; return *this; }
};

enum { Flag_AllocPlanes = 2 };

struct SIFHeaderInfo {
    SInt32  Format;
    UInt32  Height;
    UInt32  Width;
    UInt16  RawPlaneCount;
    UByte   LevelCount;
    UByte   Flags;
};

class FileImageSource {
public:
    virtual ~FileImageSource();
    UInt32 pad8;
    UInt32 pad0c;
    SInt32 Format;
    ImageSize Size;
    UInt32 Use;
    File* pFile;
    SInt64 FilePos;
    char pad30[8];
};

class SIFFileImageSource : public FileImageSource {
public:
    char Data[0x7c - 0x38];
    SIFHeaderInfo HeaderInfo;
    bool ReadHeader();
};

// src: PC_PDB_2019 0x142422d50
bool SIFFileImageSource::ReadHeader()
{
    UByte  fourcc[4];
    pFile->Read(fourcc, 4);
    if (FUN_142936c92((char*)fourcc, "SIF ", 4))
        return false;
    UByte hsize = pFile->ReadUByte();
    if (hsize != 4 + 1 + 4 + 4 + 1 + 1 + 2)
        return false;
    HeaderInfo.Format = Format = static_cast<SInt32>(pFile->ReadSInt32());
    Use = pFile->ReadUInt32();
    HeaderInfo.Flags = (pFile->ReadUByte() & (~Flag_AllocPlanes));
    HeaderInfo.LevelCount = pFile->ReadUByte();
    HeaderInfo.RawPlaneCount = pFile->ReadUInt16();

    HeaderInfo.Width = pFile->ReadUInt32();
    HeaderInfo.Height = pFile->ReadUInt32();

    Size = ImageSize(HeaderInfo.Width, HeaderInfo.Height);

    FilePos = pFile->LTell();
    return true;
}

}}}
}   // namespace f4m_142422d50

// @f4 0x142422ed0
namespace f4m_142422ed0 {
struct Source_142422ed0 {
    virtual void v0();
    virtual void v1();
    virtual bool IsValid();
};

struct Params_142422ed0 {
    char pad[0x20];
    uint32_t value;
};

struct Object_142422ed0 {
    virtual void v0();
    virtual void v1();
    virtual void Destroy();
};

struct Allocator_142422ed0 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void* Allocate(uint32_t size, uint32_t align);
};

extern Allocator_142422ed0* DAT_146577eb0;

Object_142422ed0* FUN_1424227f0(void* memory, Source_142422ed0* source, uint32_t value);
bool FUN_142422d50(Object_142422ed0* object);

Object_142422ed0* FUN_142422ed0(void* unused, Source_142422ed0* source, Params_142422ed0* params)
{
    if (source && source->IsValid()) {
        void* memory = DAT_146577eb0->Allocate(0x90, 0);
        Object_142422ed0* object;
        if (memory)
            object = FUN_1424227f0(memory, source, params->value);
        else
            object = 0;
        if (object && !FUN_142422d50(object)) {
            object->Destroy();
            return 0;
        }
        return object;
    }
    return 0;
}
}   // namespace f4m_142422ed0

// @f4 0x142422fe0
namespace f4m_142422fe0 {
struct Item_142422fe0;

class Object_142422fe0
{
public:
    virtual void v0();
    virtual void v1();
    virtual bool v2();
    virtual void v3();
    virtual void v4();
    virtual Item_142422fe0* v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int v10(void* arg, int flag);
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15(Item_142422fe0* item, int flag);
};

struct Result_142422fe0
{
    void* value;
};

Result_142422fe0* FUN_142422fe0(Result_142422fe0* out, Object_142422fe0* object, void* first, uint64_t limit, void* second, uint8_t flag)
{
    out->value = 0;
    if (object && object->v2())
    {
        if (first && limit >= flag)
        {
            out->value = first;
        }
        else
        {
            Item_142422fe0* item = object->v5();
            int result = object->v10(second, flag);
            object->v15(item, 0);
            if (result >= flag)
                out->value = second;
        }
    }
    return out;
}
}   // namespace f4m_142422fe0
