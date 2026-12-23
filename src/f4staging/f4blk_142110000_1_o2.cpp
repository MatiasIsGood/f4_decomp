// src/f4staging/f4blk_142110000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x1421110a0
namespace f4m_1421110a0 {
uint64_t FUN_140046b70(uint64_t, uint64_t, uint64_t);
uint64_t FUN_142114c40(uint64_t);

extern unsigned char DAT_142eb93f0[];
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142eb9408[];
extern unsigned char DAT_142eb9418[];
extern unsigned char DAT_142eb9428[];

uint64_t FUN_1421110a0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_140046b70(arg3, reinterpret_cast<uintptr_t>(DAT_142eb93f0), arg2);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg3 + 0x108);
    const uint64_t callResult631 = FUN_142114c40((value391 != 0) ? value391 : reinterpret_cast<uintptr_t>(DAT_142c4bb83));
    if (static_cast<uint8_t>(callResult631) != 0) {
        return callResult631;
    } else {
        FUN_140046b70(arg3, reinterpret_cast<uintptr_t>(DAT_142eb9408), arg2);
        const uint64_t value941 = *reinterpret_cast<const uint64_t*>(arg3 + 0x108);
        const uint64_t callResult1111 = FUN_142114c40((value941 != 0) ? value941 : reinterpret_cast<uintptr_t>(DAT_142c4bb83));
        if (static_cast<uint8_t>(callResult1111) != 0) {
            return callResult1111;
        } else {
            FUN_140046b70(arg3, reinterpret_cast<uintptr_t>(DAT_142eb9418), arg2);
            const uint64_t value1381 = *reinterpret_cast<const uint64_t*>(arg3 + 0x108);
            const uint64_t callResult1551 = FUN_142114c40((value1381 != 0) ? value1381 : reinterpret_cast<uintptr_t>(DAT_142c4bb83));
            if (static_cast<uint8_t>(callResult1551) != 0) {
                return callResult1551;
            } else {
                FUN_140046b70(arg3, reinterpret_cast<uintptr_t>(DAT_142eb9428), arg2);
                const uint64_t value1821 = *reinterpret_cast<const uint64_t*>(arg3 + 0x108);
                const uint64_t callResult1991 = FUN_142114c40((value1821 != 0) ? value1821 : reinterpret_cast<uintptr_t>(DAT_142c4bb83));
                return callResult1991;
            }
        }
    }
}
}   // namespace f4m_1421110a0

// @f4 0x142111190
namespace f4m_142111190 {
namespace Scaleform { namespace GFx {

class MovieDef;

class Loader {
public:
    MovieDef* CreateMovie(const char* path, unsigned int flags, unsigned long long arena);
};

} }

void FUN_142041120();
void FUN_1421281b0(Scaleform::GFx::MovieDef* movie);
void FUN_142128e20(Scaleform::GFx::MovieDef* movie);

struct MovieLoader_142111190 {
    char pad[0x10];
    Scaleform::GFx::Loader* loader;     // 0x10

    bool FUN_142111190(Scaleform::GFx::MovieDef** out, const char* path);
};

bool MovieLoader_142111190::FUN_142111190(Scaleform::GFx::MovieDef** out, const char* path)
{
    if (path && *path) {
        Scaleform::GFx::MovieDef* movie = loader->CreateMovie(path, 0x82, 0);
        if (movie) {
            FUN_1421281b0(movie);
            if (*out)
                FUN_142128e20(*out);
            *out = movie;
            FUN_142128e20(movie);
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_142111190

// @f4 0x142111a90
namespace f4m_142111a90 {
extern const char DAT_142c4bb83[];

struct NamedObject {
    bool FUN_142111a90(const char* characters);


    uint8_t unk00[0x30];
    char* data;
    uint16_t length;
    uint16_t capacity;
};

// Whether every one of the characters occurs in the name.
bool NamedObject::FUN_142111a90(const char* characters) {
    size_t count = strlen(characters);
    bool found = count != 0;
    const char* text = data ? data : DAT_142c4bb83;
    if (found) {
        do {
            char c = *characters;
            if (!c) {
                break;
            }
            found = false;
            uint32_t i = 0;
            do {
                if (i >= (length == 0xffff ? static_cast<uint32_t>(strlen(data)) : length)) {
                    break;
                }
                if (c == text[i]) {
                    found = true;
                }
                ++i;
            } while (!found);
            ++characters;
        } while (found);
    }
    return found;
}
}   // namespace f4m_142111a90

// @f4 0x142111b60
namespace f4m_142111b60 {
namespace Scaleform
{
	namespace UTF8Util
	{
		unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
		inline unsigned long DecodeNextChar(const char** putf8Buffer)
		{
			unsigned long ch = DecodeNextChar_Advance0(putf8Buffer);
			if (ch == 0)
				(*putf8Buffer)--;
			return ch;
		}
	}
}

extern const char DAT_142c4bb83[];  // ""

class BSScaleformManager
{
public:
	bool IsNameValidUTF8(const char* astrName);
	uint8_t unk00[0x30];
	const char* pValidNameChars;  // 30
};

// src: PC_PDB_2019 0x142111b60
bool BSScaleformManager::IsNameValidUTF8(const char* astrName)
{
	bool bValid = strlen(astrName) != 0;
	const char* pchar = astrName;
	unsigned long c = Scaleform::UTF8Util::DecodeNextChar(&pchar);
	while (bValid) {
		if (!c)
			break;
		bValid = false;
		const char* pvalidChar = pValidNameChars ? pValidNameChars : "";
		unsigned long v = Scaleform::UTF8Util::DecodeNextChar(&pvalidChar);
		while (!bValid && v) {
			if (c == v)
				bValid = true;
			v = Scaleform::UTF8Util::DecodeNextChar(&pvalidChar);
		}
		c = Scaleform::UTF8Util::DecodeNextChar(&pchar);
	}
	return bValid;
}
}   // namespace f4m_142111b60

// @f4 0x142111d30
namespace f4m_142111d30 {
// src: reasoned
struct StreamInfo {
    unsigned long long a;
    unsigned long long size;
    unsigned long long c, d, e, f;
};

// src: reasoned
class IStream {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void GetInfo(StreamInfo* info);  // slot 4, 0x20
};

// src: reasoned
class BSStreamParserData {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual IStream* GetStream();  // slot 3, 0x18
};

// src: PC_PDB_2019 0x142111d30
template <class T>
class BSStreamParser {
public:
    T pReadBufferA[256];
    T* pReadPosition;
    BSStreamParserData* pData;
    unsigned long long StreamSizeInBytes;
    BSStreamParser(BSStreamParserData* apParserData);
};

template <class T>
BSStreamParser<T>::BSStreamParser(BSStreamParserData* apParserData)
    : pReadPosition(0), pData(apParserData), StreamSizeInBytes(0) {
    pReadBufferA[0] = 0;
    IStream* s = pData->GetStream();
    if (s) {
        StreamInfo info = {0, 0, 0, 0, 0, 0};
        s->GetInfo(&info);
        StreamSizeInBytes = info.size;
    }
}

template BSStreamParser<char>::BSStreamParser(BSStreamParserData*);
}   // namespace f4m_142111d30

// @f4 0x142111db0
namespace f4m_142111db0 {
// Types below follow the 1.10.155 PDB layouts.  // src: PDB 1.10.155

class NiBinaryStream
{
public:
	class BufferInfo
	{
	public:
		void* pvBuffer;                     // 00
		unsigned __int64 uiTotalSize;       // 08
		unsigned __int64 uiBufferAllocSize; // 10
		unsigned __int64 uiBufferReadSize;  // 18
		unsigned __int64 uiBufferPos;       // 20
		unsigned __int64 uiStreamPos;       // 28
	};

	virtual ~NiBinaryStream();
	virtual bool operatorBool() const;
	virtual void Seek(__int64 a_offset);
	virtual unsigned __int64 GetPosition() const;
	virtual void GetBufferInfo(BufferInfo& a_info);
};

class BSStreamParserData
{
public:
	virtual ~BSStreamParserData();
	virtual bool Begin();
	virtual void End();
	virtual NiBinaryStream* GetStream();
};

// Streaming text parser over a BSStreamParserData source.  // src: PDB 1.10.155
// FUN_142111db0 is BSStreamParser<wchar_t>::BSStreamParser<wchar_t>, the wide-character
// constructor (the char twin sits at 0x142111d30).  // src: PDB 1.10.155
template <class T>
struct BSStreamParser
{
	T pReadBufferA[256];                // 000
	T* pReadPosition;                   // 200 for wchar_t, 100 for char
	BSStreamParserData* pData;          // 208 / 108
	unsigned __int64 StreamSizeInBytes; // 210 / 110

	BSStreamParser<T>* FUN_142111db0(BSStreamParserData* apParserData);
};

template <>
BSStreamParser<wchar_t>* BSStreamParser<wchar_t>::FUN_142111db0(BSStreamParserData* apParserData)
{
	pData = apParserData;
	pReadPosition = 0;
	StreamSizeInBytes = 0;
	pReadBufferA[0] = 0;

	NiBinaryStream* stream = pData->GetStream();
	if (stream)
	{
		NiBinaryStream::BufferInfo info;
		info.pvBuffer = 0;
		info.uiTotalSize = 0;
		info.uiBufferAllocSize = 0;
		info.uiBufferReadSize = 0;
		info.uiBufferPos = 0;
		info.uiStreamPos = 0;
		stream->GetBufferInfo(info);
		StreamSizeInBytes = info.uiTotalSize;
	}
	return this;
}
}   // namespace f4m_142111db0
