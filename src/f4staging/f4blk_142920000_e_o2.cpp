// src/f4staging/f4blk_142920000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdio.h>

// @f4 0x14292ea50
namespace f4m_14292ea50 {
// Stand-in for the VS2012 std::string layout; the copy constructor's assign is called by address.
struct GameString
{
	GameString(const GameString& a_rhs)
	{
		reserved = 15;
		size = 0;
		buffer[0] = 0;
		FUN_140262680(a_rhs, 0, static_cast<uint64_t>(-1));
	}

	GameString& FUN_140262680(const GameString& a_rhs, uint64_t a_pos, uint64_t a_count);  // assign

	char     buffer[16];  // 00
	uint64_t size;        // 10
	uint64_t reserved;    // 18
};

void FUN_14292da50(int32_t a_level, GameString a_fileName);  // report a file error

// src: RTTI owner (FutBinaryFileC, virtual function slot 5) - writes a_count items; on failure reports and closes.
class FutBinaryFileC
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual bool Write(const void* a_data, uint32_t a_size, uint32_t a_count);  // 28
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Close();  // 50

	GameString fileName;  // 08
	uint64_t   unk28;     // 28
	uint64_t   unk30;     // 30
	uint64_t   unk38;     // 38
	uint64_t   unk40;     // 40
	FILE*      file;      // 48
};

bool FutBinaryFileC::Write(const void* a_data, uint32_t a_size, uint32_t a_count)
{
	if (!file)
		return false;
	if (fwrite(a_data, a_size, a_count, file) != a_count) {
		FUN_14292da50(6, fileName);
		Close();
		return false;
	}
	return true;
}
}   // namespace f4m_14292ea50

// @f4 0x14292eaf0
namespace f4m_14292eaf0 {
struct _iobuf;

extern void* DAT_142c17b80;

extern "C" size_t __cdecl fread(void*, size_t, size_t, _iobuf*);

extern "C" void FUN_140262680(void* result, const void* source, size_t pos, size_t count);
extern "C" void FUN_14292da50(unsigned int code, const void* message);

class FutBinaryFileC
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual bool readHeader(void* data, unsigned int size, unsigned int num);
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();

    uint8_t pad08[0x40];
    _iobuf* fptr;
};

// src: PC_PDB_2019 0x14292eaf0
bool FutBinaryFileC::readHeader(void* data, unsigned int size, unsigned int num)
{
    _iobuf* stream = fptr;
    if (stream == 0)
        return false;

    size_t count = num;
    if (((size_t (__cdecl *)(void*, size_t, size_t, _iobuf*))DAT_142c17b80)(data, size, count, stream) != count)
    {
        char message[0x20];
        *(size_t*)(message + 0x18) = 0xF;
        *(size_t*)(message + 0x10) = 0;
        message[0] = 0;
        FUN_140262680(message, (uint8_t*)this + 8, 0, (size_t)-1);
        FUN_14292da50(1, message);
        void** vtable = *(void***)this;
        ((void (__fastcall *)(FutBinaryFileC*))vtable[10])(this);
        return false;
    }
    return true;
}
}   // namespace f4m_14292eaf0

// @f4 0x14292eb90
namespace f4m_14292eb90 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void FUN_14292eb90(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s5();
    return;
}
}   // namespace f4m_14292eb90

// @f4 0x14292eba0
namespace f4m_14292eba0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
};


void FUN_14292eba0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s6();
    return;
}
}   // namespace f4m_14292eba0

// @f4 0x14292ebb0
namespace f4m_14292ebb0 {
// The runtime library's narrow string (16-byte inline buffer, size, capacity).
struct FileName {
	union {
		char buffer[16];
		char* pointer;
	} text;
	size_t size;
	size_t capacity;

	FileName(const FileName& other)
	{
		capacity = 15;
		size = 0;
		text.buffer[0] = 0;
		FUN_140262680(other, 0, static_cast<size_t>(-1));
	}

	FileName& FUN_140262680(const FileName& other, size_t position, size_t count);
};

void FUN_14292da50(int code, FileName message);

class FutBinaryFileC
{
public:
	virtual ~FutBinaryFileC();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual bool FUN_14292ebb0(long offset);
	virtual void Close();

	FileName name;  // 0x08
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	FILE* file;  // 0x48
};

// Moves to an absolute offset; on failure records error 7 with the file's name and closes the file.
bool FutBinaryFileC::FUN_14292ebb0(long offset)
{
	if (!file)
		return false;
	if (fseek(file, offset, SEEK_SET) != 0) {
		FUN_14292da50(7, name);
		Close();
		return false;
	}
	return true;
}
}   // namespace f4m_14292ebb0

// @f4 0x14292ec30
namespace f4m_14292ec30 {
extern char DAT_142c4bb83[];
struct Object_14292ec30 {
    char pad00[8];
    char name[0x40];  // 08
    FILE* file;       // 48
};
void FUN_1402627d0(void* name, const char* text, uint32_t length);

// Closes the file (when open) and clears the name.
void FUN_14292ec30(Object_14292ec30* object)
{
    if (object->file) {
        fclose(object->file);
    }
    FUN_1402627d0(object->name, DAT_142c4bb83, 0);
    object->file = 0;
}
}   // namespace f4m_14292ec30

// @f4 0x14292ec80
namespace f4m_14292ec80 {
// A file handle owner.
struct FileHolder_14292ec80
{
	FILE* m_file;  // 00

	void FUN_14292ec80();
};

// Closes the file when one is open.
void FileHolder_14292ec80::FUN_14292ec80()
{
	if (m_file)
		fclose(m_file);
}
}   // namespace f4m_14292ec80

// @f4 0x14292eca0
namespace f4m_14292eca0 {
struct UnkObject {
    void* unk00;
};

void* FUN_14292eca0(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_14292eca0

// @f4 0x14292ecb0
namespace f4m_14292ecb0 {
// Closes the held file, if any, and clears the holder.
void FUN_14292ecb0(FILE** holder)
{
    if (*holder) {
        fclose(*holder);
    }
    *holder = 0;
}
}   // namespace f4m_14292ecb0
