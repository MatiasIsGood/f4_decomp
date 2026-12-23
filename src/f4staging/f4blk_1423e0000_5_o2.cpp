// src/f4staging/f4blk_1423e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <new>

// @f4 0x1423e5080
namespace f4m_1423e5080 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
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
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
		static void Free(void* p) { DAT_146577eb0->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <int Stat>
	class AllocatorBaseDH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { AllocInfo info(Stat); return ((MemoryHeap*)pheapAddr)->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorDH : AllocatorBaseDH<Stat> {
		static bool IsMovable() { return true; }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	namespace Render { namespace Text { namespace StyledText { struct HTMLImageTagInfo { char data[64]; }; } } }

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x1423e5080
	template <>
	void ArrayDataBase<Render::Text::StyledText::HTMLImageTagInfo, AllocatorDH<Render::Text::StyledText::HTMLImageTagInfo, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorDH<Render::Text::StyledText::HTMLImageTagInfo, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (Render::Text::StyledText::HTMLImageTagInfo*)AllocatorDH<Render::Text::StyledText::HTMLImageTagInfo, 2>::Realloc(Data, sizeof(Render::Text::StyledText::HTMLImageTagInfo) * capacity);
			else
				Data = (Render::Text::StyledText::HTMLImageTagInfo*)AllocatorDH<Render::Text::StyledText::HTMLImageTagInfo, 2>::Alloc(pheapAddr, sizeof(Render::Text::StyledText::HTMLImageTagInfo) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace f4m_1423e5080

// @f4 0x1423e5130
namespace f4m_1423e5130 {
extern "C" void FUN_1423e5190(void* self, void* a, void* b);
extern "C" void FUN_1423e35b0(void* self, uint64_t count);

struct Cls_1423e5130 {
    void* data;
    uint64_t count;
    uint64_t unk10;
    void* unk18;
};

extern "C" void FUN_1423e5130(Cls_1423e5130* self, uint64_t index)
{
    uint64_t oldCount = self->count;
    void* p = self->unk18;
    FUN_1423e5190(self, p, reinterpret_cast<void*>(index));
    if (index > oldCount) {
        uint64_t diff = index - oldCount;
        uint8_t* base = static_cast<uint8_t*>(self->data) + oldCount * 0x98;
        FUN_1423e35b0(base, diff);
    }
}
}   // namespace f4m_1423e5130

// @f4 0x1423e5190
namespace f4m_1423e5190 {
// Element layout.  src: PDB 1.10.155
struct ParagraphFormat
{
    unsigned char pad[0x28];
};

struct TextFormat
{
    unsigned char pad[0x50];
};

struct SGMLStackElemDesc
{
    const wchar_t* pElemName;
    unsigned __int64 ElemNameSize;
    const void* pElemDesc;
    unsigned __int64 StartPos;
    TextFormat TextFmt;
    ParagraphFormat ParaFmt;
};

struct ScaleformArrayDataBase
{
    SGMLStackElemDesc* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

void FUN_14226e9b0(ParagraphFormat* paragraphFormat);
void FUN_14226ea00(TextFormat* textFormat);
void FUN_1423e4fd0(ScaleformArrayDataBase* array, void* pheapAddr, unsigned __int64 newSize);

// src: PDB 1.10.155
// Scaleform::ArrayDataBase<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,
//   Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,2>,
//   Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct
void FUN_1423e5190(ScaleformArrayDataBase* array, void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 size = array->Size;
    unsigned __int64 oldSize = newSize;
    ScaleformArrayDataBase* self = array;
    if (newSize < size)
    {
        unsigned __int64 remaining = size - oldSize;
        SGMLStackElemDesc* data = array->Data;
        SGMLStackElemDesc* p = &data[oldSize + remaining - 1];
        if (remaining != 0)
        {
            do
            {
                FUN_14226e9b0(&p->ParaFmt);
                FUN_14226ea00(&p->TextFmt);
                --p;
            } while (--remaining);
        }
        if (oldSize < (self->Capacity >> 1))
        {
            FUN_1423e4fd0(array, pheapAddr, oldSize);
            self->Size = oldSize;
            return;
        }
        self->Size = oldSize;
        return;
    }
    if (oldSize > array->Capacity)
    {
        newSize += newSize >> 2;
        FUN_1423e4fd0(array, pheapAddr, newSize);
        self->Size = oldSize;
        return;
    }
    array->Size = oldSize;
}
}   // namespace f4m_1423e5190

// @f4 0x1423e5260
namespace f4m_1423e5260 {
uint64_t FUN_1423e5080(uint64_t, uint64_t, uint64_t);
uint64_t FUN_142292a20(uint64_t, uint64_t);

void FUN_1423e5260(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(arg3 >= value1)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult1 = FUN_142292a20(((arg3 << 6) + value2), (value1 - arg3));
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(arg3 >= (value4 >> 1))) {
            FUN_1423e5080(arg1, arg2, arg3);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
            return;
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(arg3 <= value2)) {
        const uint64_t callResult1 = FUN_1423e5080(arg1, arg2, ((arg3 >> 2) + arg3));
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
    return;
}
}   // namespace f4m_1423e5260

// @f4 0x1423e5300
namespace f4m_1423e5300 {
// Character class table: one entry per high byte (0 = none, 1 = all, else index of 16 bitmap rows).
extern const uint16_t DAT_142eb4d00[];

// True when the UTF-16 character is in the class.
int FUN_1423e5300(wchar_t ch)
{
    unsigned page = DAT_142eb4d00[ch >> 8];
    if (page == 0)
        return 0;
    if (page == 1)
        return page;
    return (DAT_142eb4d00[page + ((ch >> 4) & 0xf)] & (1 << (ch & 0xf))) != 0;
}
}   // namespace f4m_1423e5300

// @f4 0x1423e5350
namespace f4m_1423e5350 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};

void FUN_1423e5350(UnkObject* self) {
    self->unk48 = 1;
}
}   // namespace f4m_1423e5350

// @f4 0x1423e5360
namespace f4m_1423e5360 {
// Skipping one attribute of an SGML element: the name (alphanumerics up to '='), the '=', and the quoted value;
// the parser state becomes "next attribute", "end of element" or "error".

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned int UInt32;

extern const UInt16 DAT_142eb4d00[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

inline int SFiswalnum(wchar_t charCode)
{
    return UnicodeCharIs(DAT_142eb4d00, charCode);
}

namespace Render { namespace Text {

template <class Char>
class SGMLCharIter
{
public:
    bool IsFinished() const { return pCurChar >= pEnd; }
    UInt32 GetChar() const { return CurChar; }

    void operator++()
    {
        pCurChar = pNextChar;
        if (HandleEscapes && *pCurChar == '&')
            DecodeEscapedChar();
        else if (pCurChar < pEnd)
        {
            CurChar = *pCurChar;
            pNextChar = pCurChar + 1;
        }
    }

private:
    unsigned long DecodeEscapedChar();

public:
    const Char* pCurChar;
    const Char* pNextChar;
    const Char* pEnd;
    UInt32 CurChar;
    bool HandleEscapes;
};

template <class Char>
class SGMLParser
{
public:
    enum ParserState
    {
        SGMLPS_START,
        SGMLPS_ERROR,
        SGMLPS_ATTRIBUTE = 7,
        SGMLPS_VALUE = 8,
        SGMLPS_END_OF_ELEMENT = 9
    };

protected:
    void SkipSpaces();
    void SkipAttribute();

public:
    void* vtable;
    ParserState State;
    SGMLCharIter<Char> SGMLStrIter;
};

template <class Char>
void SGMLParser<Char>::SkipAttribute()
{
    if (State == SGMLPS_ATTRIBUTE)
    {
        SkipSpaces();
        while (!SGMLStrIter.IsFinished() && SFiswalnum((wchar_t)SGMLStrIter.GetChar()) && SGMLStrIter.GetChar() != '=')
            ++SGMLStrIter;
        if (SGMLStrIter.IsFinished())
        {
            State = SGMLPS_ERROR;
            return;
        }
        if (SGMLStrIter.GetChar() == '=')
        {
            ++SGMLStrIter;
            SkipSpaces();
            State = SGMLPS_VALUE;
        }
        else if (SGMLStrIter.GetChar() == '/' || SGMLStrIter.GetChar() == '>')
            State = SGMLPS_END_OF_ELEMENT;
        else
            State = SGMLPS_ERROR;
    }
    if (State == SGMLPS_VALUE)
    {
        UInt32 quote = SGMLStrIter.GetChar();
        if (quote != '\"' && quote != '\'')
        {
            State = SGMLPS_ERROR;
            return;
        }
        do
        {
            ++SGMLStrIter;
        } while (!SGMLStrIter.IsFinished() && SGMLStrIter.GetChar() != quote);
        if (SGMLStrIter.IsFinished())
        {
            State = SGMLPS_ERROR;
            return;
        }
        ++SGMLStrIter;
        SkipSpaces();
        if (SGMLStrIter.GetChar() == '>' || SGMLStrIter.GetChar() == '/')
            State = SGMLPS_END_OF_ELEMENT;
        else
            State = SGMLPS_ATTRIBUTE;
    }
}

// src: PC_PDB_2019 0x1423e5360
template void SGMLParser<wchar_t>::SkipAttribute();

}}
}
}   // namespace f4m_1423e5360

// @f4 0x1423e55b0
namespace f4m_1423e55b0 {
namespace Scaleform {
namespace Render {
namespace Text {

// src: PC_PDB_2019 0x1423e55b0
template <class C>
class SGMLCharIter
{
public:
    const C* pCur;          // 0x00
    const C* pNext;         // 0x08
    const C* pEnd;          // 0x10
    uint32_t CurChar;       // 0x18
    bool Decode;            // 0x1c

private:
    unsigned long DecodeEscapedChar();
public:
    bool IsFinished() const { return pCur >= pEnd; }
    void GetNext()
    {
        pCur = pNext;
        if (Decode && *pCur == '&')
            DecodeEscapedChar();
        else if (pCur < pEnd)
        {
            CurChar = *pCur;
            pNext = pCur + 1;
        }
    }
};

template <class C>
class SGMLParser
{
public:
    void* pHeap;            // 0x00
    int CurState;           // 0x08
    SGMLCharIter<C> Iter;   // 0x10

    void SkipComment();
};

template <>
void SGMLParser<wchar_t>::SkipComment()
{
    int state = 0;
    while (!Iter.IsFinished() && Iter.CurChar != 0 && state != 3)
    {
        Iter.GetNext();
        if (Iter.CurChar == '-')
        {
            if (state < 2)
                state++;
        }
        else if (Iter.CurChar == '>')
        {
            if (state == 2)
                state = 3;
        }
        else
            state = 0;
    }
    if (!Iter.IsFinished() && state == 3)
        Iter.GetNext();
}

}
}
}
}   // namespace f4m_1423e55b0

// @f4 0x1423e56a0
namespace f4m_1423e56a0 {
// Skipping an element name: everything up to '<', '=', '>', '/' or white space.

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned int UInt32;

extern const UInt16 DAT_142eb4d00[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

extern const UInt16 DAT_142eb5e00[];

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(DAT_142eb5e00, charCode);
}

inline int SFiswalnum(wchar_t charCode)
{
    return UnicodeCharIs(DAT_142eb4d00, charCode);
}

namespace Render { namespace Text {

template <class Char>
class SGMLCharIter
{
public:
    bool IsFinished() const { return pCurChar >= pEnd; }
    UInt32 GetChar() const { return CurChar; }

    void operator++()
    {
        pCurChar = pNextChar;
        if (HandleEscapes && *pCurChar == '&')
            DecodeEscapedChar();
        else if (pCurChar < pEnd)
        {
            CurChar = *pCurChar;
            pNextChar = pCurChar + 1;
        }
    }

private:
    unsigned long DecodeEscapedChar();

public:
    const Char* pCurChar;
    const Char* pNextChar;
    const Char* pEnd;
    UInt32 CurChar;
    bool HandleEscapes;
};

template <class Char>
class SGMLParser
{
public:
    enum ParserState
    {
        SGMLPS_START,
        SGMLPS_ERROR,
        SGMLPS_START_ELEMENT,
        SGMLPS_ATTRIBUTE = 7,
        SGMLPS_VALUE = 8,
        SGMLPS_END_OF_ELEMENT = 9
    };

protected:
    void SkipSpaces();
    void SkipAttribute();
    void SkipName();

public:
    void* vtable;
    ParserState State;
    SGMLCharIter<Char> SGMLStrIter;
};

template <class Char>
void SGMLParser<Char>::SkipName()
{
    if (State == SGMLPS_START_ELEMENT)
    {
        while (!SGMLStrIter.IsFinished())
        {
            UInt32 ch = SGMLStrIter.GetChar();
            if (ch == '<' || ch == '=' || ch == '>' || ch == '/' || SFiswspace((wchar_t)ch))
                break;
            ++SGMLStrIter;
        }
    }
}

// src: PC_PDB_2019 0x1423e56a0
template void SGMLParser<wchar_t>::SkipName();

}}
}
}   // namespace f4m_1423e56a0

// @f4 0x1423e5780
namespace f4m_1423e5780 {
// Skipping white space in the SGML text.

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned int UInt32;

extern const UInt16 DAT_142eb4d00[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

extern const UInt16 DAT_142eb5e00[];

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(DAT_142eb5e00, charCode);
}

inline int SFiswalnum(wchar_t charCode)
{
    return UnicodeCharIs(DAT_142eb4d00, charCode);
}

namespace Render { namespace Text {

template <class Char>
class SGMLCharIter
{
public:
    bool IsFinished() const { return pCurChar >= pEnd; }
    UInt32 GetChar() const { return CurChar; }

    void operator++()
    {
        pCurChar = pNextChar;
        if (HandleEscapes && *pCurChar == '&')
            DecodeEscapedChar();
        else if (pCurChar < pEnd)
        {
            CurChar = *pCurChar;
            pNextChar = pCurChar + 1;
        }
    }

private:
    unsigned long DecodeEscapedChar();

public:
    const Char* pCurChar;
    const Char* pNextChar;
    const Char* pEnd;
    UInt32 CurChar;
    bool HandleEscapes;
};

template <class Char>
class SGMLParser
{
public:
    enum ParserState
    {
        SGMLPS_START,
        SGMLPS_ERROR,
        SGMLPS_START_ELEMENT,
        SGMLPS_ATTRIBUTE = 7,
        SGMLPS_VALUE = 8,
        SGMLPS_END_OF_ELEMENT = 9
    };

protected:
    void SkipSpaces();
    void SkipAttribute();
    void SkipName();

public:
    void* vtable;
    ParserState State;
    SGMLCharIter<Char> SGMLStrIter;
};

template <class Char>
void SGMLParser<Char>::SkipSpaces()
{
    while (!SGMLStrIter.IsFinished() && SFiswspace((wchar_t)SGMLStrIter.GetChar()))
        ++SGMLStrIter;
}

// src: PC_PDB_2019 0x1423e5780
template void SGMLParser<wchar_t>::SkipSpaces();

}}
}
}   // namespace f4m_1423e5780

// @f4 0x1423e5860
namespace f4m_1423e5860 {
// src: PC_PDB_2019 0x1423e5860 (function name, class names, parameter names)
// src: PDB 1.10.155 (members, layouts, methods of the stand-in types)
namespace Scaleform
{
    // src: PC_PDB_2019 0x14210fe70
    int SFtowlower(wchar_t charCode);

    namespace Render
    {
        namespace Text
        {
            template <class T>
            class SGMLCharIter;

            // src: PDB 1.10.155 (class, members, ToLower, both StrCompare overloads)
            template <>
            class SGMLCharIter<wchar_t>
            {
            public:
                static unsigned long ToLower(unsigned long c) { return SFtowlower(static_cast<wchar_t>(c)); }
                static int StrCompare(const wchar_t* dst, unsigned __int64 dstlen, const wchar_t* src, unsigned __int64 srclen);
                static int StrCompare(const wchar_t* wstr, const char* str, unsigned __int64 len);

                const wchar_t* pCurChar;
                const wchar_t* pNextChar;
                const wchar_t* pEnd;
                unsigned long CurChar;
                bool DoContentParsing;
            };

            int SGMLCharIter<wchar_t>::StrCompare(const wchar_t* wstr, const char* str, unsigned __int64 len)
            {
                if (len)
                {
                    int f;
                    int l;
                    __int64 slen = static_cast<__int64>(len);
                    const char* start = str;
                    do
                    {
                        f = static_cast<int>(ToLower(static_cast<unsigned long>(*(wstr++))));
                        l = static_cast<int>(ToLower(static_cast<unsigned long>(*(str++))));
                    } while (--len && f && f == l && *str != 0);

                    if (f == l && (len != 0 || *str != 0))
                    {
                        f = static_cast<int>(slen);
                        l = static_cast<int>(strlen(start));
                        return f - l;
                    }
                    return f - l;
                }
                return 0 - static_cast<int>(strlen(str));
            }
        }
    }
}
}   // namespace f4m_1423e5860

// @f4 0x1423e5920
namespace f4m_1423e5920 {
namespace Scaleform
{
	int SFtowlower(wchar_t c);

	namespace Render
	{
		namespace Text
		{
			template <class CharT>
			class SGMLCharIter
			{
			public:
				static int StrCompare(const wchar_t* dst, uint64_t dstlen, const wchar_t* src, uint64_t srclen);
			};
		}
	}
}

// Case-insensitive compare of two character ranges given with their lengths.
// A negative result means dst sorts before src, (dstlen - srclen) means the
// compared characters were equal and only the lengths decided.
// src: PC_PDB_2019 0x1423e5920
int Scaleform::Render::Text::SGMLCharIter<wchar_t>::StrCompare(const wchar_t* dst, uint64_t dstlen, const wchar_t* src, uint64_t srclen)
{
	if (dstlen != 0)
	{
		uint64_t dstLen0 = dstlen;
		uint64_t srcLen0 = srclen;
		ptrdiff_t diff = (const char*)dst - (const char*)src;
		int c1;
		int c2;

		do {
			c1 = Scaleform::SFtowlower(*(const wchar_t*)((const char*)src + diff));
			c2 = Scaleform::SFtowlower(*(const wchar_t*)src);
			++src;
			if (--dstlen == 0 || c1 == 0)
				break;
			if (c1 != c2)
				return c1 - c2;
			--srclen;
		} while (srclen != 0);

		if (c1 != c2 || (dstlen == 0 && srclen == 0))
			return c1 - c2;
		return (int)(dstLen0 - srcLen0);
	}
	return -(int)srclen;
}
}   // namespace f4m_1423e5920

// @f4 0x1423e59f0
namespace f4m_1423e59f0 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_FilterDesc.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423e59f0
extern "C" float sinf(float x);
extern "C" float cosf(float x);

namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
        UByte   Blue;
        UByte   Green;
        UByte   Red;
        UByte   Alpha;
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(UInt32 raw32)                                                { SetColor(raw32); }
    inline void            SetColor(UInt32 raw)                                { Raw = raw; }
    inline UByte           GetAlpha() const        { return Channels.Alpha; }
    inline bool            operator == (Color c) const        { return Raw == c.Raw; }
};
}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }
    inline const Point<T>& operator = (const Point<T> &pt) { SetPoint(pt); return *this; }
};
template <class T>
class RectData
{
};
typedef Point<float> PointF;
}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace Render {
enum FilterType
{
    Filter_Blur             = 0,
    Filter_Shadow           = 1,
    Filter_Glow             = 2,
    Filter_Bevel            = 3,
    Filter_GradientGlow     = 4,
    Filter_GradientBevel    = 5,
    Filter_Blur_End         = Filter_GradientBevel,
    Filter_ColorMatrix      = 8,
    Filter_Convolution      = 9,
    Filter_DisplacementMap  = 10,
    Filter_CacheAsBitmap,
};
struct BlurFilterParams
{
    enum ModeConstants
    {
        Mode_FilterMask     = 0x07,
        Mode_Knockout       = 0x10,
        Mode_Inner          = 0x20,
        Mode_HideObject     = 0x40,
        Mode_Highlight      = 0x80,
        Mode_FlagsMask      = 0xF0
    };
    unsigned            Mode;
    unsigned            Passes;
    float               BlurX, BlurY;
    PointF              Offset;
    float               Strength;
    Color               Colors[2];
    static PointF CalcOffsetByAngleDistance(float angle, float distance)
    {
        return PointF(cosf(angle) * distance, sinf(angle) * distance);
    }
};
}}
namespace Scaleform { namespace Render {
class Filter : public RefCountBase<Filter, Stat_Default_Mem>
{
public:
    FilterType GetFilterType() const { return Type; }
protected:
    FilterType Type;
};
class BlurFilterImpl : public Filter
{
public:
    const BlurFilterParams& GetParams() const { return Params; }
    float   GetDistance() const   { return Distance; }
    float   GetAngle() const      { return Angle; }
protected:
    BlurFilterParams Params;
    float            Distance, Angle;
};
class BlurFilter : public BlurFilterImpl
{
};
}}
namespace Scaleform { namespace Render { namespace Text {
struct TextFilter : public RefCountBaseNTS<TextFilter, StatRender_Text_Mem>
{
    float            BlurX, BlurY;
    float            BlurStrength;
    BlurFilterParams ShadowParams;
    unsigned         ShadowFlags;
    float            ShadowAngle, ShadowDistance;
    UInt8            ShadowAlpha;
    void UpdateShadowOffset()
    {
        ShadowParams.Offset =
            BlurFilterParams::CalcOffsetByAngleDistance(ShadowAngle, ShadowDistance);
    }
    void LoadFilterDesc(const Filter* filter);
};
}}}
namespace Scaleform { namespace Render {
struct GlyphParam
{
    enum FlagsType
    {
        OptRead    = 0x0001,
        AutoFit    = 0x0002,
        Stretch    = 0x0004,
        FauxBold   = 0x0008,
        FauxItalic = 0x0010,
        KnockOut   = 0x0020,
        HideObject = 0x0040,
        FineBlur   = 0x0080,
        BitmapFont = 0x0100,
        UseRaster  = 0x0200,
        ForceVector = 0x0400,
        OutlineMask= 0xF000
    };
};
}}
namespace Scaleform { namespace Render { namespace Text {
void TextFilter::LoadFilterDesc(const Filter* filter)
{
    Render::FilterType filterType = filter->GetFilterType();
    if (filterType == Render::Filter_Blur)
    {
        const BlurFilter* f = (const BlurFilter*)filter;
        const BlurFilterParams &bfp = f->GetParams();
        BlurX        = bfp.BlurX;
        BlurY        = bfp.BlurY;
        BlurStrength = bfp.Strength;
        return;
    }
    else if ((filterType == Render::Filter_Shadow ||
              filterType == Render::Filter_Glow) &&
              (ShadowParams.Colors[0] == 0 || ShadowDistance == 0))
    {
        const BlurFilter* f = (const BlurFilter*)filter;
        const BlurFilterParams &bfp = f->GetParams();
        ShadowFlags = 0;
        if (bfp.Mode & BlurFilterParams::Mode_Knockout)
            ShadowFlags |= GlyphParam::KnockOut;
        if (bfp.Mode & BlurFilterParams::Mode_HideObject)
            ShadowFlags |= GlyphParam::HideObject;
        if (bfp.Passes >= 1)
            ShadowFlags |= GlyphParam::FineBlur;
        ShadowParams.Mode     = 0;
        ShadowParams.BlurX    = bfp.BlurX;
        ShadowParams.BlurY    = bfp.BlurY;
        ShadowParams.Strength = bfp.Strength;
        ShadowParams.Colors[0]= bfp.Colors[0];
        ShadowParams.Colors[1]= bfp.Colors[1];
        ShadowAlpha = ShadowParams.Colors[0].GetAlpha();
        ShadowAngle = f->GetAngle();
        ShadowDistance = f->GetDistance();
        UpdateShadowOffset();
        return;
    }
}
}}}
}   // namespace f4m_1423e59f0

// @f4 0x1423e5af0
namespace f4m_1423e5af0 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_FilterDesc.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423e5af0
extern "C" float sinf(float x);
extern "C" float cosf(float x);

namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned long       UInt32;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(UInt32 raw32)                                                { SetColor(raw32); }
    inline void            SetColor(UInt32 raw)                                { Raw = raw; }
};
}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }
    inline const Point<T>& operator = (const Point<T> &pt) { SetPoint(pt); return *this; }
};
template <class T>
class RectData
{
};
typedef Point<float> PointF;
}}
namespace Scaleform { namespace Render {
struct BlurFilterParams
{
    unsigned            Mode;
    unsigned            Passes;
    float               BlurX, BlurY;
    PointF              Offset;
    float               Strength;
    Color               Colors[2];
    static PointF CalcOffsetByAngleDistance(float angle, float distance)
    {
        return PointF(cosf(angle) * distance, sinf(angle) * distance);
    }
};
}}
namespace Scaleform { namespace Render { namespace Text {
struct TextFilter : public RefCountBaseNTS<TextFilter, StatRender_Text_Mem>
{
    float            BlurX, BlurY;
    float            BlurStrength;
    BlurFilterParams ShadowParams;
    unsigned         ShadowFlags;
    float            ShadowAngle, ShadowDistance;
    UInt8            ShadowAlpha;
    void SetDefaultShadow();
    void UpdateShadowOffset()
    {
        ShadowParams.Offset =
            BlurFilterParams::CalcOffsetByAngleDistance(ShadowAngle, ShadowDistance);
    }
};
}}}
namespace Scaleform { namespace Render {
struct GlyphParam
{
    enum FlagsType
    {
        OptRead    = 0x0001,
        AutoFit    = 0x0002,
        Stretch    = 0x0004,
        FauxBold   = 0x0008,
        FauxItalic = 0x0010,
        KnockOut   = 0x0020,
        HideObject = 0x0040,
        FineBlur   = 0x0080,
        BitmapFont = 0x0100,
        UseRaster  = 0x0200,
        ForceVector = 0x0400,
        OutlineMask= 0xF000
    };
};
}}
namespace Scaleform { namespace Render { namespace Text {
void TextFilter::SetDefaultShadow()
{
    BlurX                 = 0;
    BlurY                 = 0;
    BlurStrength          = 1.0f;
    ShadowParams.Mode     = 0;
    ShadowParams.BlurX    = 0;
    ShadowParams.BlurY    = 0;
    ShadowParams.Strength = 1.0f;
    ShadowParams.Colors[0]= 0;
    ShadowFlags    = GlyphParam::FineBlur;
    ShadowAlpha    = 255;
    ShadowAngle    = 3.1415926535897932384626433832795f / 4.0f;
    ShadowDistance = 4.0;
    UpdateShadowOffset();
}
}}}
}   // namespace f4m_1423e5af0

// @f4 0x1423e5b80
namespace f4m_1423e5b80 {
struct Offset2
{
    float x;
    float y;

    void Set(const float& newX, const float& newY)
    {
        y = newY;
        x = newX;
    }
};

struct OrbitPoint
{
    unsigned char baseState[0x2c];
    Offset2 offset;
    unsigned char animationState[0x10];
    float phase;
    float radius;
};

void FUN_1423e5b80(OrbitPoint* point)
{
    const float x = cosf(point->phase) * point->radius;
    const float y = sinf(point->phase) * point->radius;
    point->offset.Set(x, y);
}
}   // namespace f4m_1423e5b80

// @f4 0x1423e5d30
namespace f4m_1423e5d30 {
struct Allocator_1423e5d30;

template <class T, int N>
struct InlineBuffer_1423e5d30
{
    void Init(Allocator_1423e5d30* a) throw()
    {
        allocator = a;
        count = 0;
        capacity = N;
        data = storage;
    }

    Allocator_1423e5d30* allocator;     // +0x00
    uint64_t count;                     // +0x08
    uint64_t capacity;                  // +0x10
    T storage[N];                       // +0x18
    T* data;
};

struct Header_1423e5d30
{
    void Init() throw() { a = 0; b = 0; flags = 0x100000; }
    uint64_t a;
    uint64_t b;
    uint32_t flags;
    uint32_t pad;
};

struct Object_1423e5d30
{
    Header_1423e5d30 h0;
    Header_1423e5d30 h1;
    uint64_t f30;
    uint32_t f38;
    uint32_t pad3c;
    uint64_t f40;
    uint64_t f48;
    uint64_t f50;
    uint64_t f58;
    InlineBuffer_1423e5d30<uint8_t, 0x400> bytes;      // 0x60
    InlineBuffer_1423e5d30<uint64_t, 0x20> a;          // 0x480
    InlineBuffer_1423e5d30<uint64_t, 0x20> b;          // 0x5a0
    InlineBuffer_1423e5d30<uint64_t, 0x20> c;          // 0x6c0
    uint64_t f7e0;
    float f7e8;
};

Object_1423e5d30* FUN_1423e5d30(Object_1423e5d30* self, Allocator_1423e5d30* allocator)
{
    self->h0.Init();
    self->h1.Init();
    self->f30 = 0;
    self->f38 = 0;
    self->f40 = 0;
    self->f48 = 0;
    self->f50 = 0;
    self->f58 = 0;
    self->bytes.Init(allocator);
    self->a.Init(allocator);
    self->b.Init(allocator);
    self->c.Init(allocator);
    self->f7e0 = 0;
    self->f7e8 = 1.0f;
    return self;
}
}   // namespace f4m_1423e5d30

// @f4 0x1423e5ff0
namespace f4m_1423e5ff0 {
struct Object;
class Type_146577eb0;

struct Object
{
	char* p0;
	char pad08[0x68];
	unsigned __int64 u70;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(unsigned __int64);
};

extern char DAT_142f0f728[];
extern Type_146577eb0* DAT_146577eb0;
void FUN_1423e6740();
void FUN_14210ead0(Object*);

void FUN_1423e5ff0(Object* apThis)
{
	apThis->p0 = DAT_142f0f728;
	FUN_1423e6740();
	unsigned __int64 v0 = apThis->u70;
	DAT_146577eb0->V12(v0);
	FUN_14210ead0(apThis);
}
}   // namespace f4m_1423e5ff0
