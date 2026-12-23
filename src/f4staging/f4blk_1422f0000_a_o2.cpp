// src/f4staging/f4blk_1422f0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x1422fa020
namespace f4m_1422fa020 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    uint8_t pad28[0x8];
    void* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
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
    virtual void vf11();
    virtual void* vf12(Object2*);
};


extern Object3* DAT_146577eb0;
extern unsigned char DAT_142ee9088[];
extern unsigned char DAT_142ee9098[];
void* FUN_140003110(Object*);
void* FUN_14210ec90(void*);

Object* FUN_1422fa020(Object* apArg1, int apArg2)
{
    unsigned __int64 value = ((unsigned __int64)apArg1->m30) & 0xfffffffffffffffc;
    apArg1->m0 = DAT_142ee9098;
    Object2* sub = (Object2*)value;
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        DAT_146577eb0->vf12(sub);
    }
    if (apArg1->m20 != 0)
    {
        FUN_14210ec90(apArg1->m20);
    }
    apArg1->m0 = DAT_142ee9088;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422fa020

// @f4 0x1422fa090
namespace f4m_1422fa090 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eaf310[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422fa090(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eaf310;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422fa090

// @f4 0x1422fa0e0
namespace f4m_1422fa0e0 {
namespace Scaleform { namespace GFx {
class Stream {
public:
    void CloseTag();
    void SetPosition(int pos);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
    uint8_t UnusedBits;            // 29
    uint16_t unk2a;
    uint32_t unk2c;
    uint64_t unk30;
    uint64_t unk38;
    int TagStack[2];               // 40
    unsigned TagStackEntryCount;   // 48
};
}}

// src: PC_PDB_2019 0x1422fa0e0
void Scaleform::GFx::Stream::CloseTag() {
    --TagStackEntryCount;
    SetPosition(TagStack[TagStackEntryCount]);
    UnusedBits = 0;
}
}   // namespace f4m_1422fa0e0

// @f4 0x1422fa150
namespace f4m_1422fa150 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1422fa150();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1422fa150()
{
    return form;
}
}   // namespace f4m_1422fa150

// @f4 0x1422fa160
namespace f4m_1422fa160 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1422fa160();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1422fa160()
{
    return form;
}
}   // namespace f4m_1422fa160

// @f4 0x1422fa170
namespace f4m_1422fa170 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class Stream
{
public:
    uint8_t unknown000[0x40];
    int TagStack[2];
    uint32_t TagStackEntryCount;
};

}
}

int FUN_1422fa170(Scaleform::GFx::Stream* const object)
{
    uint32_t index = object->TagStackEntryCount - 1;
    if (index < 2)
        return object->TagStack[index];
    return 0;
}
}   // namespace f4m_1422fa170

// @f4 0x1422fa190
namespace f4m_1422fa190 {
struct StreamState_1422fa190 {
    uint8_t unk00[0x29];           
    uint8_t flag;                  
    uint8_t unk2a[0x22];           
    uint32_t readPos;              
    uint32_t endPos;               
    uint8_t unk54[0x0c];           
    uint8_t* buffer;               
};

struct ReaderState_1422fa190 {
    uint8_t unk00[0x08];           
    StreamState_1422fa190* stream; 
};

void FUN_1422fa590(void* stream, int amount);

void FUN_1422fa190(ReaderState_1422fa190* reader, uint8_t* output, uint64_t count)
{
    for (uint64_t i = 0; i < count; ++i)
    {
        StreamState_1422fa190* stream = reader->stream;
        uint32_t endPos = stream->endPos;
        stream->flag = 0;
        int available = (int)(endPos - stream->readPos);
        if (available < 1)
            FUN_1422fa590(stream, 1);
        uint8_t value = stream->buffer[stream->readPos++];
        output[i] = value;
    }
}
}   // namespace f4m_1422fa190

// @f4 0x1422fa220
namespace f4m_1422fa220 {
// src: PC_PDB_2019 0x1422fa220 (Scaleform/GFx/GFx_Stream.cpp)
// Stream::Initialize: attaches the stream to a file, a log and a parse control and resets the read state.

namespace Scaleform {

class RefCountVImpl;

// RefCountVImpl::AddRef / Release (PC_PDB_2019 names; not bound in the shared map, so called by address).
void FUN_14210ebf0(RefCountVImpl* object);
void FUN_14210ec90(RefCountVImpl* object);

// src: Scaleform SDK (RefCountVImpl)
class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();

    void AddRef() { FUN_14210ebf0(this); }
    void Release() { FUN_14210ec90(this); }

    int RefCount;  // 08
};

// src: Scaleform SDK (Ptr<C>, assignment from a raw pointer)
template <class C>
class Ptr
{
public:
    void operator=(C* pobj)
    {
        if (pobj)
            pobj->AddRef();
        if (pObject)
            pObject->Release();
        pObject = pobj;
    }

    C* pObject;
};

// src: Scaleform SDK (File, the virtual functions used here)
class File : public RefCountVImpl
{
public:
    virtual const char* GetFilePath() = 0;
    virtual bool IsValid() = 0;
    virtual bool IsWritable() = 0;
    virtual int Tell() = 0;
};

class Log : public RefCountVImpl
{
};

class MemoryHeap;

// src: Scaleform SDK (String)
class String
{
public:
    void operator=(const char* pstr);
    void Clear();

    void* pData;  // 00
};

// src: Scaleform SDK (StringDH: a String with its own heap)
class StringDH : public String
{
public:
    void operator=(const char* pstr) { String::operator=(pstr); }

    MemoryHeap* pHeap;  // 08
};

namespace GFx {

// src: Scaleform SDK (GFx::State)
class State : public RefCountVImpl
{
public:
    int SType;  // 10
};

// src: PC_PDB_2019 (Scaleform::GFx::ParseControl, the field used here)
class ParseControl : public State
{
public:
    unsigned GetParseFlags() const { return ParseFlags; }

    unsigned ParseFlags;  // 18
};

// src: PC_PDB_2019 (Scaleform::GFx::Stream, the fields used here)
class Stream
{
public:
    void Initialize(File* pinput, Log* plog, ParseControl* pparseControl);

    void* pLogBase;                 // 00 (LogBase<Stream>)
    Log* pLog;                      // 08
    ParseControl* pParseControl;    // 10
    unsigned ParseFlags;            // 18
    Ptr<File> pInput;               // 20
    unsigned char CurrentByte;      // 28
    unsigned char UnusedBits;       // 29
    StringDH FileName;              // 30
    int TagStack[2];                // 40
    unsigned TagStackEntryCount;    // 48
    unsigned Pos;                   // 4c
    unsigned DataSize;              // 50
    unsigned FilePos;               // 54
    bool ResyncFile;                // 58
};

// src: PC_PDB_2019 0x1422fa220
void Stream::Initialize(File* pinput, Log* plog, ParseControl* pparseControl)
{
    pInput = pinput;
    pLog = plog;
    pParseControl = pparseControl;
    ParseFlags = pparseControl ? pparseControl->GetParseFlags() : 0;
    CurrentByte = 0;
    UnusedBits = 0;

    if (pinput)
        FileName = pinput->GetFilePath();
    else
        FileName.Clear();

    TagStackEntryCount = 0;
    TagStack[0] = 0;
    TagStack[1] = 0;
    Pos = 0;
    DataSize = 0;
    ResyncFile = false;
    FilePos = pinput ? pinput->Tell() : 0;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422fa220

// @f4 0x1422fa2f0
namespace f4m_1422fa2f0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1422fa2f0()
{
    return true;
}
}   // namespace f4m_1422fa2f0

// @f4 0x1422fa300
namespace f4m_1422fa300 {
// src: PC_PDB_2019 0x1422fa300

namespace Scaleform
{

class Log;

namespace GFx
{

class ParseControl;

class Stream
{
public:
    bool IsVerboseParse() const;

private:
    void *unk00;                   // 0x00
    Scaleform::Log *pLog;          // 0x08
    ParseControl *pParseControl;   // 0x10
    unsigned int ParseFlags;       // 0x18
};

bool Stream::IsVerboseParse() const
{
    return (ParseFlags & 1) != 0;
}

}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_1422fa300

// @f4 0x1422fa310
namespace f4m_1422fa310 {
// src: PC_PDB_2019 0x1422fa310

namespace Scaleform
{
    namespace GFx
    {
        // The SWF tag stream; only the verbose-parse bit of its parse flags is read here.
        class Stream
        {
        public:
            bool IsVerboseParseAction() const;

        private:
            uint8_t m_reserved[0x18];
            unsigned int ParseFlags;
        };

        // src: PC_PDB_2019 0x1422fa310
        bool Stream::IsVerboseParseAction() const
        {
            return ((ParseFlags >> 1) & 1) != 0;
        }
    }
}
}   // namespace f4m_1422fa310

// @f4 0x1422fa320
namespace f4m_1422fa320 {
namespace Scaleform
{
class Log;

namespace GFx
{
class ParseControl;

// Base class that routes parse messages to the log; only its size matters here.
template <class T>
class LogBase
{
public:
    virtual ~LogBase();

protected:
    virtual bool IsVerboseActionErrors() const;
};

class Stream : public LogBase<Stream>
{
public:
    bool IsVerboseParseShape() const;

    Scaleform::Log* pLog;          // 0x08
    ParseControl* pParseControl;   // 0x10
    unsigned int ParseFlags;       // 0x18
};
}
}

// src: PC_PDB_2019 0x1422fa320
bool Scaleform::GFx::Stream::IsVerboseParseShape() const
{
    return (ParseFlags >> 5) & 1;
}
}   // namespace f4m_1422fa320

// @f4 0x1422fa330
namespace f4m_1422fa330 {
namespace Scaleform {
namespace GFx {

class Stream {
public:
    // src: PC_PDB_2019 0x1422fa330
    bool FUN_1422fa330() const;

private:
    void* unk00;             // 0  LogBase<Stream> stand-in
    void* pLog;              // 8
    void* pParseControl;     // 16
    unsigned int ParseFlags; // 24
};

// src: PC_PDB_2019 0x1422fa330
bool Stream::FUN_1422fa330() const
{
    return (ParseFlags >> 4) & 1u;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422fa330

// @f4 0x1422fa340
namespace f4m_1422fa340 {
extern const char DAT_142ee90b8[];
namespace Scaleform {
namespace GFx {

typedef int TagType;

struct TagInfo {
    TagType TagType;
    int TagOffset;
    int TagLength;
    int TagDataOffset;
};

template <class T>
class LogBase {
public:
    virtual ~LogBase();
    void LogParse(const char* pfmt, ...) const;
};


class Stream : public LogBase<Stream> {
private:
    bool PopulateBuffer(int necessarySize);
public:
    TagType OpenTag(TagInfo* pTagInfo);

    __forceinline unsigned int ReadU16()
    {
        if ((int)(DataSize - Pos) < 2) {
            PopulateBuffer(2);
        }
        unsigned short val = pBuffer[Pos + 1];
        val = (unsigned short)(val << 8);
        val |= pBuffer[Pos];
        Pos += 2;
        return val;
    }

    __forceinline unsigned int ReadU32Raw()
    {
        if ((int)(DataSize - Pos) < 4) {
            PopulateBuffer(4);
        }
        unsigned int result = pBuffer[Pos + 3];
        result = (result << 8) | pBuffer[Pos + 2];
        result = (result << 8) | pBuffer[Pos + 1];
        result = (result << 8) | pBuffer[Pos];
        Pos += 4;
        return result;
    }

    __forceinline int Tell() const { return FilePos - DataSize + Pos; }

    void* pLog;
    void* pParseControl;
    unsigned int ParseFlags;
    unsigned int pad1;
    void* pInput;
    unsigned char CurrentByte;
    unsigned char UnusedBits;
    unsigned char pad2[6];
    char FileName[16];
    int TagStack[2];
    unsigned int TagStackEntryCount;
    unsigned int Pos;
    unsigned int DataSize;
    unsigned int FilePos;
    bool ResyncFile;
    unsigned char* pBuffer;
};

// src: PC_PDB_2019 0x1422fa340
TagType Stream::OpenTag(TagInfo* pTagInfo)
{
    UnusedBits = 0;
    int tagOffset = Tell();
    int header = ReadU16();
    TagType tagType = header >> 6;
    int tagLength = header & 0x3f;
    if (tagLength == 0x3f) {
        UnusedBits = 0;
        tagLength = ReadU32Raw();
    }
    pTagInfo->TagOffset = tagOffset;
    pTagInfo->TagType = tagType;
    pTagInfo->TagLength = tagLength;
    pTagInfo->TagDataOffset = Tell();
    if (ParseFlags & 1) {
        LogParse(DAT_142ee90b8, tagType, tagLength, tagOffset);
    }
    TagStack[TagStackEntryCount++] = Tell() + tagLength;
    return tagType;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422fa340

// @f4 0x1422fa480
namespace f4m_1422fa480 {
namespace Scaleform {
namespace GFx {

template<class T>
class LogBase {
public:
    void LogParse(const char* pfmt, ...) const throw();
};

extern const char DAT_142ee90f8[];

class Stream : public LogBase<Stream> {
    bool PopulateBuffer(int size) throw();
public:
    char pad00[0x18];
    unsigned char LogFlags;           // +0x18
    char pad19[0x10];
    unsigned char UnusedBits;         // +0x29
    char pad2a[0x16];
    int TagStack[2];                  // +0x40
    unsigned int TagStackEntryCount;  // +0x48
    unsigned int Pos;                 // +0x4c
    unsigned int DataSize;            // +0x50
    unsigned int FilePos;             // +0x54
    char pad58[0x08];
    unsigned char* pBuffer;           // +0x60

    __forceinline unsigned short ReadU16() {
        UnusedBits = 0;
        if (static_cast<int>(DataSize - Pos) < 2) {
            PopulateBuffer(2);
        }
        unsigned short val = static_cast<unsigned short>(pBuffer[Pos + 1]);
        val = static_cast<unsigned short>((val << 8) | pBuffer[Pos]);
        Pos += 2;
        return val;
    }

    __forceinline unsigned int ReadU32() {
        UnusedBits = 0;
        if (static_cast<int>(DataSize - Pos) < 4) {
            PopulateBuffer(4);
        }
        unsigned int val = pBuffer[Pos + 3];
        val = (val << 8) | pBuffer[Pos + 2];
        val = (val << 8) | pBuffer[Pos + 1];
        val = (val << 8) | pBuffer[Pos];
        Pos += 4;
        return val;
    }

    int OpenTag_1422fa480();
};

int Stream::OpenTag_1422fa480() {
    int tagHeader = ReadU16();
    int tagType = tagHeader >> 6;
    int tagLength = tagHeader & 0x3F;
    if (tagLength == 0x3F) {
        tagLength = static_cast<int>(ReadU32());
    }

    if (LogFlags & 1) {
        LogParse(DAT_142ee90f8, tagType, tagLength);
    }

    int endPos = static_cast<int>(FilePos - DataSize + Pos) + tagLength;
    TagStack[TagStackEntryCount] = endPos;
    ++TagStackEntryCount;
    return tagType;
}

}
}
}   // namespace f4m_1422fa480

// @f4 0x1422fa580
namespace f4m_1422fa580 {
void FUN_1422fa590(void*, int);

void FUN_1422fa580(void* apArg1)
{
    FUN_1422fa590(apArg1, 1);
}
}   // namespace f4m_1422fa580

// @f4 0x1422fa6c0
namespace f4m_1422fa6c0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorGH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1422fa6c0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<char, AllocatorGH<char, 2>, ArrayDefaultPolicy>::PushBack(char const& val);
}
}   // namespace f4m_1422fa6c0

// @f4 0x1422fa730
namespace f4m_1422fa730 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace Render
    {
        template<class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Rect : public RectData<T>
        {
        };

        class Cxform
        {
        public:
            enum { R, G, B, A };

            void FUN_1421adc40();

            float M[2][4];
        };

        template<class T>
        struct Matrix2x4Data
        {
            T M[2][4];
        };

        template<class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            void SetIdentity()
            {
                this->M[0][0] = 1;
                this->M[0][1] = 0;
                this->M[0][2] = 0;
                this->M[0][3] = 0;
                this->M[1][0] = 0;
                this->M[1][1] = 1;
                this->M[1][2] = 0;
                this->M[1][3] = 0;
            }

            T& Sx() { return this->M[0][0]; }
            T& Shx() { return this->M[0][1]; }
            T& Tx() { return this->M[0][3]; }
            T& Shy() { return this->M[1][0]; }
            T& Sy() { return this->M[1][1]; }
            T& Ty() { return this->M[1][3]; }
        };
    }

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            void ReadRect(Render::Rect<float>* pr);
            void ReadCxformRgb(Render::Cxform* pcxform);
            void ReadCxformRgba(Render::Cxform* pcxform);
            unsigned ReadUInt1();
            unsigned ReadUInt(unsigned bitcount);

            void Align() { UnusedBits = 0; }

            int ReadSInt(unsigned bitcount)
            {
                int value = int(ReadUInt(bitcount));
                if (value & (1 << (bitcount - 1)))
                    value |= -1 << bitcount;
                return value;
            }

            UByte ReadU8()
            {
                UnusedBits = 0;
                EnsureBufferSize(1);
                return pBuffer[Pos++];
            }

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a SWF CXFORM record (no alpha): optional 8.8 multiply terms and optional add terms, then normalizes the add row.
// src: PC_PDB_2019 0x1422fa730
void Scaleform::GFx::Stream::ReadCxformRgb(Render::Cxform* pcxform)
{
    Align();
    int hasAdd = ReadUInt1();
    int hasMult = ReadUInt1();
    unsigned nbits = ReadUInt(4);
    if (hasMult)
    {
        pcxform->M[0][Render::Cxform::R] = float(ReadSInt(nbits)) / 256.0f;
        pcxform->M[0][Render::Cxform::G] = float(ReadSInt(nbits)) / 256.0f;
        pcxform->M[0][Render::Cxform::B] = float(ReadSInt(nbits)) / 256.0f;
        pcxform->M[0][Render::Cxform::A] = 1.0f;
    }
    else
    {
        for (int i = 0; i < 4; i++)
            pcxform->M[0][i] = 1.0f;
    }
    if (hasAdd)
    {
        pcxform->M[1][Render::Cxform::R] = float(ReadSInt(nbits));
        pcxform->M[1][Render::Cxform::G] = float(ReadSInt(nbits));
        pcxform->M[1][Render::Cxform::B] = float(ReadSInt(nbits));
        pcxform->M[1][Render::Cxform::A] = 1.0f;
    }
    else
    {
        for (int i = 0; i < 4; i++)
            pcxform->M[1][i] = 0.0f;
    }
    pcxform->FUN_1421adc40();
}
}   // namespace f4m_1422fa730

// @f4 0x1422fa8e0
namespace f4m_1422fa8e0 {
namespace Scaleform {
namespace Render {

class Cxform
{
public:
    float M[2][4];
};

void FUN_1421adc40(Cxform* cxform);

}

namespace GFx {

struct StreamContext
{
    const unsigned char* pData;
    unsigned __int64 DataSize;
    unsigned __int64 CurByteIndex;
    unsigned CurBitIndex;

    unsigned ReadUInt(unsigned bitcount);

    void Align()
    {
        if (CurBitIndex != 0)
            ++CurByteIndex;
        CurBitIndex = 0;
    }

    int ReadSInt(unsigned bitcount)
    {
        int value = static_cast<int>(ReadUInt(bitcount));
        if (value & (1 << (bitcount - 1)))
            value |= -1 << bitcount;
        return value;
    }

    bool ReadUInt1()
    {
        unsigned value = pData[CurByteIndex] & (1 << (7 - CurBitIndex));
        ++CurBitIndex;
        if (CurBitIndex >= 8)
        {
            CurBitIndex = 0;
            ++CurByteIndex;
        }
        return value != 0;
    }

    void ReadCxformRgb(Render::Cxform* pcxform);
};

// src: PC_PDB_2019 0x1422fa8e0
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Stream.cpp, StreamContext::ReadCxformRgb
void StreamContext::ReadCxformRgb(Render::Cxform* pcxform)
{
    Align();
    unsigned hasAdd = ReadUInt1();
    unsigned hasMult = ReadUInt1();
    unsigned nbits = ReadUInt(4);

    if (hasMult)
    {
        pcxform->M[0][0] = ReadSInt(nbits) / 256.0f;
        pcxform->M[0][1] = ReadSInt(nbits) / 256.0f;
        pcxform->M[0][2] = ReadSInt(nbits) / 256.0f;
        pcxform->M[0][3] = 1.0f;
    }
    else
    {
        for (unsigned i = 0; i < 4; ++i)
            pcxform->M[0][i] = 1.0f;
    }

    if (hasAdd)
    {
        pcxform->M[1][0] = static_cast<float>(ReadSInt(nbits));
        pcxform->M[1][1] = static_cast<float>(ReadSInt(nbits));
        pcxform->M[1][2] = static_cast<float>(ReadSInt(nbits));
        pcxform->M[1][3] = 1.0f;
    }
    else
    {
        for (unsigned i = 0; i < 4; ++i)
            pcxform->M[1][i] = 0.0f;
    }

    Render::FUN_1421adc40(pcxform);
}

}
}
}   // namespace f4m_1422fa8e0

// @f4 0x1422faaa0
namespace f4m_1422faaa0 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace Render
    {
        template<class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Rect : public RectData<T>
        {
        };

        class Cxform
        {
        public:
            enum { R, G, B, A };

            void FUN_1421adc40();

            float M[2][4];
        };

        template<class T>
        struct Matrix2x4Data
        {
            T M[2][4];
        };

        template<class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            void SetIdentity()
            {
                this->M[0][0] = 1;
                this->M[0][1] = 0;
                this->M[0][2] = 0;
                this->M[0][3] = 0;
                this->M[1][0] = 0;
                this->M[1][1] = 1;
                this->M[1][2] = 0;
                this->M[1][3] = 0;
            }

            T& Sx() { return this->M[0][0]; }
            T& Shx() { return this->M[0][1]; }
            T& Tx() { return this->M[0][3]; }
            T& Shy() { return this->M[1][0]; }
            T& Sy() { return this->M[1][1]; }
            T& Ty() { return this->M[1][3]; }
        };
    }

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            void ReadRect(Render::Rect<float>* pr);
            void ReadCxformRgb(Render::Cxform* pcxform);
            void ReadCxformRgba(Render::Cxform* pcxform);
            unsigned ReadUInt1();
            unsigned ReadUInt(unsigned bitcount);

            void Align() { UnusedBits = 0; }

            int ReadSInt(unsigned bitcount)
            {
                int value = int(ReadUInt(bitcount));
                if (value & (1 << (bitcount - 1)))
                    value |= -1 << bitcount;
                return value;
            }

            UByte ReadU8()
            {
                UnusedBits = 0;
                EnsureBufferSize(1);
                return pBuffer[Pos++];
            }

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a SWF CXFORMWITHALPHA record: optional 8.8 multiply terms and optional add terms, then normalizes the add row.
// src: PC_PDB_2019 0x1422faaa0
void Scaleform::GFx::Stream::ReadCxformRgba(Render::Cxform* pcxform)
{
    Align();
    int hasAdd = ReadUInt1();
    int hasMult = ReadUInt1();
    unsigned nbits = ReadUInt(4);
    if (hasMult)
    {
        pcxform->M[0][Render::Cxform::R] = float(ReadSInt(nbits)) / 256.0f;
        pcxform->M[0][Render::Cxform::G] = float(ReadSInt(nbits)) / 256.0f;
        pcxform->M[0][Render::Cxform::B] = float(ReadSInt(nbits)) / 256.0f;
        pcxform->M[0][Render::Cxform::A] = float(ReadSInt(nbits)) / 256.0f;
    }
    else
    {
        for (int i = 0; i < 4; i++)
            pcxform->M[0][i] = 1.0f;
    }
    if (hasAdd)
    {
        pcxform->M[1][Render::Cxform::R] = float(ReadSInt(nbits));
        pcxform->M[1][Render::Cxform::G] = float(ReadSInt(nbits));
        pcxform->M[1][Render::Cxform::B] = float(ReadSInt(nbits));
        pcxform->M[1][Render::Cxform::A] = float(ReadSInt(nbits));
    }
    else
    {
        for (int i = 0; i < 4; i++)
            pcxform->M[1][i] = 0.0f;
    }
    pcxform->FUN_1421adc40();
}
}   // namespace f4m_1422faaa0

// @f4 0x1422fac90
#pragma push_macro("SF_INLINE")
namespace f4m_1422fac90 {
// src: PC_PDB_2019 0x1422fac90
// Scaleform::GFx::StreamContext::ReadCxformRgba
// Reads a bit-packed color transform (RGBA) from the context and normalizes it.

#define SF_INLINE __forceinline

extern "C" void FUN_1421adc40(void* pcxform);   // Scaleform::Render::Cxform::Normalize

namespace Scaleform {

namespace Render {

class Cxform
{
public:
    float M[2][4];   // [multiply, add][RGBA]
};

} // namespace Render

namespace GFx {

typedef unsigned char      UByte;
typedef unsigned long long UPInt;
typedef unsigned           UInt32;
typedef int                SInt32;

struct StreamContext
{
    const UByte*    pData;
    UPInt           DataSize;
    UPInt           CurByteIndex;
    unsigned        CurBitIndex;

    unsigned    ReadUInt(unsigned bitcount);
    int         ReadSInt(unsigned bitcount);
    bool        ReadUInt1();
    void        Align();
    void        ReadCxformRgba(Render::Cxform* pcxform);
};

SF_INLINE void StreamContext::Align()
{
    if (CurBitIndex != 0)
        ++CurByteIndex;
    CurBitIndex = 0;
}

SF_INLINE bool StreamContext::ReadUInt1()
{
    unsigned v = pData[CurByteIndex] & (1 << (7 - CurBitIndex));
    ++CurBitIndex;
    if (CurBitIndex >= 8)
    {
        CurBitIndex = 0;
        ++CurByteIndex;
    }
    return v != 0;
}

SF_INLINE int StreamContext::ReadSInt(unsigned bitcount)
{
    SInt32 value = (SInt32) ReadUInt(bitcount);

    if (value & (1 << (bitcount - 1)))
    {
        value |= -1 << bitcount;
    }

    return value;
}

void StreamContext::ReadCxformRgba(Render::Cxform* pcxform)
{
    Align();

    unsigned hasAdd = ReadUInt1();
    unsigned hasMult = ReadUInt1();
    unsigned nbits = ReadUInt(4);

    if (hasMult)
    {
        // The divisor value must be 256,
        // since multiply factor 1.0 has value 0x100, not 0xFF
        pcxform->M[0][0] = ReadSInt(nbits) / 256.0f;
        pcxform->M[0][1] = ReadSInt(nbits) / 256.0f;
        pcxform->M[0][2] = ReadSInt(nbits) / 256.0f;
        pcxform->M[0][3] = ReadSInt(nbits) / 256.0f;
    }
    else
    {
        for (int i = 0; i < 4; i++) { pcxform->M[0][i] = 1.0f; }
    }
    if (hasAdd)
    {
        pcxform->M[1][0] = (float) ReadSInt(nbits);
        pcxform->M[1][1] = (float) ReadSInt(nbits);
        pcxform->M[1][2] = (float) ReadSInt(nbits);
        pcxform->M[1][3] = (float) ReadSInt(nbits);
    }
    else
    {
        for (int i = 0; i < 4; i++) { pcxform->M[1][i] = 0.0f; }
    }
    FUN_1421adc40(pcxform);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422fac90
#pragma pop_macro("SF_INLINE")

// @f4 0x1422fae90
namespace f4m_1422fae90 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;
    typedef unsigned __int64 UInt64;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            double ReadDouble();

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// Reads a little-endian 64-bit double at the byte-aligned position.
// src: PC_PDB_2019 0x1422fae90
double Scaleform::GFx::Stream::ReadDouble()
{
    UnusedBits = 0;
    EnsureBufferSize(8);
    union
    {
        UInt64 I;
        double D;
    } u;
    u.I = UInt64(pBuffer[Pos++]);
    u.I |= UInt64(pBuffer[Pos++]) << 8;
    u.I |= UInt64(pBuffer[Pos++]) << 16;
    u.I |= UInt64(pBuffer[Pos++]) << 24;
    u.I |= UInt64(pBuffer[Pos++]) << 32;
    u.I |= UInt64(pBuffer[Pos++]) << 40;
    u.I |= UInt64(pBuffer[Pos++]) << 48;
    u.I |= UInt64(pBuffer[Pos++]) << 56;
    return u.D;
}
}   // namespace f4m_1422fae90

// @f4 0x1422faf60
namespace f4m_1422faf60 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;

    class Log;
    class File;
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class StringDH
    {
    public:
        void* pData;
        MemoryHeap* pHeap;
    };

    namespace Render
    {
        template<class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Rect : public RectData<T>
        {
        };

        template<class T>
        struct Matrix2x4Data
        {
            T M[2][4];
        };

        template<class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            void SetIdentity()
            {
                this->M[0][0] = 1;
                this->M[0][1] = 0;
                this->M[0][2] = 0;
                this->M[0][3] = 0;
                this->M[1][0] = 0;
                this->M[1][1] = 1;
                this->M[1][2] = 0;
                this->M[1][3] = 0;
            }

            T& Sx() { return this->M[0][0]; }
            T& Shx() { return this->M[0][1]; }
            T& Tx() { return this->M[0][3]; }
            T& Shy() { return this->M[1][0]; }
            T& Sy() { return this->M[1][1]; }
            T& Ty() { return this->M[1][3]; }
        };
    }

    namespace GFx
    {
        class ParseControl;

        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}
        };

        class Stream : public LogBase<Stream>
        {
        public:
            void ReadRect(Render::Rect<float>* pr);
            void ReadMatrix(Render::Matrix2x4<float>* pm);
            unsigned ReadUInt1();
            unsigned ReadUInt(unsigned bitcount);

            void Align() { UnusedBits = 0; }

            int ReadSInt(unsigned bitcount)
            {
                int value = int(ReadUInt(bitcount));
                if (value & (1 << (bitcount - 1)))
                    value |= -1 << bitcount;
                return value;
            }

            UByte ReadU8()
            {
                UnusedBits = 0;
                EnsureBufferSize(1);
                return pBuffer[Pos++];
            }

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            Log* pLog;
            ParseControl* pParseControl;
            unsigned ParseFlags;
            Ptr<File> pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            StringDH FileName;
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };
    }
}

// 1.0f / 65536.0f (16.16 fixed point)
extern const float DAT_142e3b4b0;

// Reads a SWF MATRIX record: optional 16.16 scale, optional 16.16 rotate/skew, then the translation in twips.
// src: PC_PDB_2019 0x1422faf60
void Scaleform::GFx::Stream::ReadMatrix(Render::Matrix2x4<float>* pm)
{
    Align();
    pm->SetIdentity();

    int hasScale = ReadUInt1();
    const float fixedToFloat = DAT_142e3b4b0;
    if (hasScale)
    {
        unsigned scaleNbits = ReadUInt(5);
        pm->Sx() = float(ReadSInt(scaleNbits)) * fixedToFloat;
        pm->Sy() = float(ReadSInt(scaleNbits)) * fixedToFloat;
    }

    int hasRotate = ReadUInt1();
    if (hasRotate)
    {
        unsigned rotateNbits = ReadUInt(5);
        pm->Shy() = float(ReadSInt(rotateNbits)) * fixedToFloat;
        pm->Shx() = float(ReadSInt(rotateNbits)) * fixedToFloat;
    }

    int translateNbits = ReadUInt(5);
    if (translateNbits > 0)
    {
        pm->Tx() = float(ReadSInt(translateNbits));
        pm->Ty() = float(ReadSInt(translateNbits));
    }
}
}   // namespace f4m_1422faf60
