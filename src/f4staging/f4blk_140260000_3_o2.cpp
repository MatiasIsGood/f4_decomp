// src/f4staging/f4blk_140260000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdio>
#include <stdio.h>
#include <intrin.h>

// @f4 0x140263410
namespace f4m_140263410 {
// Stand-in for the stream buffer base: only the layout and the imported read
// pointer accessor are needed here.  src: RTTI
namespace std {
    template<class _Elem> struct char_traits;

    template<class _Elem, class _Traits>
    class basic_streambuf
    {
    protected:
        __declspec(dllimport) _Elem* gptr() const;

    public:
        void* _vfptr;
        void* _fields[12];
    };

    template<> struct char_traits<char> { };

    extern __declspec(dllimport) const long long _BADOFF;
}

// File position with its conversion state.  src: RTTI
struct StreamPosition
{
    StreamPosition(long long position) : offset(position), fileOffset(0), state(0) {}
    StreamPosition(int conversionState, fpos_t position)
        : offset(0), fileOffset(position), state(conversionState) {}

    long long offset;
    fpos_t fileOffset;
    int state;
    int padding;
};

enum SeekDir { SeekBeg = 0, SeekCur = 1, SeekEnd = 2 };

// Flush step and putback reset of the file buffer, out of line in the executable.
extern "C" bool FUN_140261f30(void* self);
extern "C" void FUN_1402623b0(void* self);

// The file buffer members this step touches.  src: RTTI
class FileBuffer : public std::basic_streambuf<char, std::char_traits<char> >
{
public:
    StreamPosition seekoff(long long off, int way);

private:
    char* _Set_eback;
    char* _Set_egptr;
    const void* _Pcvt;
    char _Mychar;
    bool _Wrotesome;
    int _State;
    bool _Closef;
    FILE* _Myfile;
};

// Changes the file position by off in the given direction.  src: RTTI
StreamPosition FileBuffer::seekoff(long long off, int way)
{
    fpos_t fileposition;

    if (gptr() == &_Mychar
        && way == SeekCur
        && _Pcvt == 0)
        off -= (long long)sizeof(char);

    if (_Myfile == 0 || !FUN_140261f30(this)
        || ((off != 0 || way != SeekCur)
            && _fseeki64(_Myfile, off, way) != 0)
        || fgetpos(_Myfile, &fileposition) != 0)
        return StreamPosition(std::_BADOFF);

    FUN_1402623b0(this);
    return StreamPosition(_State, fileposition);
}
}   // namespace f4m_140263410

// @f4 0x1402634f0
namespace f4m_1402634f0 {
namespace std {
__declspec(dllimport) extern const long long _BADOFF;
}

struct StreamPos {
    long long offset;
    fpos_t position;
    int state;

    StreamPos(long long off, fpos_t pos, int st) : offset(off), position(pos), state(st) {}
};

struct FileBuf {
    char pad[0x84];
    int state;
    char pad2[0x90 - 0x88];
    FILE* file;

    StreamPos SeekPos(StreamPos pos);
};

bool FUN_140261f30(FileBuf* buf);
void FUN_1402623b0(FileBuf* buf);

// src: reasoned name (standard library file buffer, seek to a stored position)
StreamPos FileBuf::SeekPos(StreamPos pos)
{
    fpos_t filePosition = pos.position;
    long long offset = pos.offset;
    if (this->file == 0 || !FUN_140261f30(this)
        || fsetpos(this->file, &filePosition) != 0
        || (offset != 0 && _fseeki64(this->file, offset, SEEK_CUR) != 0)
        || fgetpos(this->file, &filePosition) != 0) {
        return StreamPos(std::_BADOFF, 0, 0);
    }
    this->state = pos.state;
    FUN_1402623b0(this);
    return StreamPos(0, filePosition, this->state);
}
}   // namespace f4m_1402634f0

// @f4 0x1402635e0
namespace f4m_1402635e0 {
struct _iobuf {
    char* _ptr;
    int   _cnt;
    char* _base;
    int   _flag;
    int   _file;
    int   _charbuf;
    int   _bufsiz;
    char* _tmpfname;
};
typedef struct _iobuf FILE;

namespace std {
template <class C> struct char_traits;
template <class C, class T> struct basic_streambuf {
    void* __vftable;
    char* _Gfirst;
    char* _Pfirst;
    char** _IGfirst;
    char** _IPfirst;
    char* _Gnext;
    char* _Pnext;
    char** _IGnext;
    char** _IPnext;
    int _Gcount;
    int _Pcount;
    int* _IGcount;
    int* _IPcount;
    void* _Plocale;

protected:
    __declspec(dllimport) void _Init();
};

template <class C, class T> struct basic_filebuf : basic_streambuf<C, T> {
    char* _Set_eback;
    char* _Set_egptr;
    const void* _Pcvt;
    char _Mychar;
    bool _Wrotesome;
    unsigned int _State;
    bool _Closef;
    FILE* _Myfile;

    basic_streambuf<C, T>* setbuf(char* _Buffer, __int64 _Count);
};
}

// Initial state of filebuf conversion. // src: PDB 1.10.155
extern unsigned int DAT_1458e1150;

extern "C" __declspec(dllimport) int setvbuf(FILE* stream, char* buffer, int mode, size_t size);

// std::basic_filebuf<char,std::char_traits<char> >::setbuf // src: PDB 1.10.155
std::basic_streambuf<char, std::char_traits<char> >*
std::basic_filebuf<char, std::char_traits<char> >::setbuf(char* _Buffer, __int64 _Count)
{
    if (this->_Myfile == nullptr || setvbuf(this->_Myfile, _Buffer,
        _Buffer == nullptr && _Count == 0 ? 4 : 0,
        (size_t)_Count) != 0)
        return nullptr;
    else
    {
        FILE* myfile = this->_Myfile;
        this->_Closef = true;
        this->_Wrotesome = false;
        this->_Init();
        if (myfile != nullptr)
        {
            this->_IGnext = &myfile->_ptr;
            this->_IPnext = &myfile->_ptr;
            this->_IGfirst = &myfile->_base;
            this->_IPfirst = &myfile->_base;
            this->_IGcount = &myfile->_cnt;
            this->_IPcount = &myfile->_cnt;
        }
        this->_Myfile = myfile;
        this->_State = DAT_1458e1150;
        this->_Pcvt = nullptr;
        return this;
    }
}
}   // namespace f4m_1402635e0

// @f4 0x1402636c0
namespace f4m_1402636c0 {
// The file stream buffer of the C++ runtime, as far as this function uses it.
struct FileBuffer_1402636c0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual int  overflow(int character); // slot 3

    int FUN_1402636c0();

    uint8_t unk08[0x88];
    FILE*   file; // 0x90
};

// sync: flushes the put area and the C stream; -1 only when the C stream fails to flush.
int FileBuffer_1402636c0::FUN_1402636c0()
{
    return (file == NULL || overflow(EOF) == EOF || 0 <= fflush(file)) ? 0 : -1;
}
}   // namespace f4m_1402636c0

// @f4 0x140263a50
namespace f4m_140263a50 {
extern char* (*DAT_142c17610)(void* streamBuf);
extern char* (*DAT_142c17620)(void* streamBuf);

struct StreamBuffer_140263a50 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(int value);
    virtual void unk28();
    virtual void unk30();
    virtual int unk38();
};

int FUN_140263a50(StreamBuffer_140263a50* streamBuf)
{
    if (DAT_142c17610(streamBuf) != 0) {
        char* end = DAT_142c17620(streamBuf);
        if (DAT_142c17610(streamBuf) < end)
            return (unsigned char)*DAT_142c17610(streamBuf);
    }
    int result = streamBuf->unk38();
    if (result == -1)
        return result;
    streamBuf->unk20(result);
    return result;
}
}   // namespace f4m_140263a50

// @f4 0x140263af0
namespace f4m_140263af0 {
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
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41(int, __int64);
};

extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142c67588[];
extern unsigned char DAT_1436de024[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern __int64 DAT_1458e1160;
extern unsigned char DAT_145c08e70[];
extern __int64 DAT_146721b70;
__int64 FUN_141b0efd0(__int64, int, int, unsigned char);
void FUN_141b0f450(__int64, __int64);
__int64 FUN_141b98920(__int64, int);

__int64 FUN_140263af0(__int64 obj, __int64 unused, __int64 unused2, unsigned char unused3)
{
    __int64 ptr;
    __int64 value = obj + 16;
    if (value != 0) {
        DAT_1458e1160 = value + -16;
    } else {
        DAT_1458e1160 = 0;
    }
    *(int*)((char*)obj + 8) = (unsigned int)(__int64)(unsigned int)0;
    *(__int64*)obj = (__int64)DAT_142c4cc38;
    _InterlockedIncrement((long*)(__int64)DAT_145c08e70);
    *(__int64*)obj = (__int64)DAT_142c67588;
    if (*(int*)DAT_1438cce00 != 2) {
        FUN_141b0f450((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
    }
    __int64 value2 = FUN_141b0efd0((__int64)DAT_1438cc980, 320, 16, 1);
    if (value2 != 0) {
        ptr = FUN_141b98920(value2, 64);
    } else {
        ptr = 0;
    }
    *(__int64*)((char*)obj + 0x18) = ptr;
    if (ptr != 0) {
        _InterlockedIncrement((long*)((char*)ptr + 8));
    }
    *(__int64*)((char*)obj + 0x2c) = 0;
    *(int*)((char*)obj + 0x34) = (unsigned int)(__int64)(unsigned int)0;
    *(__int64*)((char*)obj + 0x48) = 0;
    *(__int64*)((char*)obj + 0x38) = (__int64)DAT_1436de024;
    __int64 ptr2 = *(__int64*)((char*)obj + 0x18);
    *(__int64*)((char*)ptr2 + 0x108) |= (__int64)2048;
    *(int*)((char*)ptr2 + 0xbc) = 1065353216;
    ((VObject*)DAT_146721b70)->Unk_41(10, *(__int64*)((char*)obj + 0x18));
    return obj;
}
}   // namespace f4m_140263af0

// @f4 0x140263bf0
namespace f4m_140263bf0 {
extern long DAT_145c08e70;
extern void* DAT_1458e1160;

struct NiRefObject {
    virtual ~NiRefObject()
    {
        _InterlockedDecrement(&DAT_145c08e70);
        DAT_1458e1160 = 0;
    }
    virtual void DeleteThis() {}
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }
    long refCount;
    int refPad;
};
struct FlexList {
    char data;
};

namespace NVFlex {
struct DebrisInstanceManager : NiRefObject {
    virtual ~DebrisInstanceManager() throw();
    void* reserved10;
    NiRefObject* resource;
    void* reserved20;
    FlexList list;
};
} // namespace NVFlex

void FUN_141b98df0(NiRefObject* obj);
void FUN_140264d30(FlexList* list);

// src: RTTI DebrisInstanceManager@NVFlex
NVFlex::DebrisInstanceManager::~DebrisInstanceManager() throw()
{
    FUN_141b98df0(resource);
    FUN_140264d30(&list);
    if (resource)
        resource->DecRef();
}
}   // namespace f4m_140263bf0

// @f4 0x140263c60
namespace f4m_140263c60 {
struct DebrisInstanceManager;
struct Object2;
struct Object3;

struct DebrisInstanceManager
{
    uint8_t pad0[0x18];
    void* m18;
    uint8_t pad20[0xc];
    int m2c;
    uint32_t m30;
    int m34;
    bool pad38[0x10];
    void* m48;
    void FUN_140263c60();
};

struct Object2
{
    uint8_t pad0[8];
    Object3* m8;
    void* m10;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void FUN_1402655c0(void*, void*);
void FUN_141b98df0(void*);

void DebrisInstanceManager::FUN_140263c60()
{
    int cur2;
    Object2* cur;
    Object3* value7;
    if (this->m18)
    {
        FUN_141b98df0((this->m18));
    }
    Object2* value10;
    if (0 != this->m48) {
        if (!this->m2c)
        {
            goto L_83;
        }
        cur = (Object2*)this->m48;
        cur2 = this->m2c;
        do
        {
            --cur2;
            if (cur->m10 != nullptr)
            {
                FUN_1402655c0(cur, ((uint8_t*)cur) + 0x8);
                value7 = cur->m8;
                cur->m10 = 0;
                if (value7)
                {
                    long count0;
                    count0 = _InterlockedDecrement((long*)&value7->m8);
                    if (0 == count0)
                    {
                        value7->vf1();
                    }
                }
            }
            cur = (Object2*)(0x18 + ((char*)cur));
        } while ((cur2) != 0);
        value10 = cur;
    } else {
        cur2 = 0;
        this->m2c = cur2;
        L_83: ;
    }
    this->m30 = this->m2c;
    value10 = (Object2*)this->m48;
    this->m34 = this->m2c;
}
}   // namespace f4m_140263c60
