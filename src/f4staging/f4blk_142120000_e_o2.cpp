// src/f4staging/f4blk_142120000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>
#include <new>

// @f4 0x14212e580
namespace f4m_14212e580 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14212e580()
{
    return true;
}
}   // namespace f4m_14212e580

// @f4 0x14212e590
namespace f4m_14212e590 {
// src: PC_PDB_2019 0x14212e590
// Scaleform::GFx::ParseControl::IsVerboseParse
// The 24-byte State base occupies offsets 0..0x17; ParseFlags lives at 0x18.
namespace Scaleform {
namespace GFx {

class State {
    char _pad[24];
};

class ParseControl : public State {
public:
    unsigned int ParseFlags; // offset 0x18

    bool IsVerboseParse() const;
};

bool ParseControl::IsVerboseParse() const
{
    return (ParseFlags & 1u) != 0;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14212e590

// @f4 0x14212e5a0
namespace f4m_14212e5a0 {
namespace Scaleform
{
	int SFtowlower(wchar_t c);

	namespace Render
	{
		namespace Text
		{
			class WordWrapHelper
			{
			public:
				static bool IsVowel(wchar_t c);
			};
		}
	}
}

// src: PC_PDB_2019 0x14212e5a0
bool Scaleform::Render::Text::WordWrapHelper::IsVowel(wchar_t c)
{
	wchar_t lower = (wchar_t)Scaleform::SFtowlower(c);

	if (lower == L'a' || lower == L'e' || lower == L'i' || lower == L'o' || lower == L'u')
		return true;
	return false;
}
}   // namespace f4m_14212e5a0

// @f4 0x14212e700
namespace f4m_14212e700 {
namespace Scaleform
{
// src: PC_PDB_2019 0x1421afb00
class LogMessageId
{
public:
    explicit LogMessageId(unsigned id) : Id(id) {}
    LogMessageId(const LogMessageId& other) : Id(other.Id) {}

private:
    // src: reasoned name for the message identifier.
    unsigned Id;
};

// src: RTTI
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    // src: reasoned name for the object's reference count.
    int RefCount;
};

// src: RTTI
class RefCountImpl : public RefCountImplCore
{
};

// src: RTTI
template <class Base, int Stat>
class RefCountBaseStatImpl : public Base
{
};

// src: RTTI
template <class T, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};

// src: PC_PDB_2019 0x1421af8f0
class Log : public RefCountBase<Log, 2>
{
public:
    virtual ~Log();
    // src: PC_PDB_2019 0x1421afb00
    virtual void LogMessageVarg(LogMessageId messageId, const char* pfmt, va_list args);
};

extern "C" void* FUN_1421afab0();

namespace GFx
{
// src: RTTI
class State : public RefCountBase<State, 2>
{
public:
    virtual ~State();

private:
    // src: reasoned name for the state discriminator.
    unsigned Type;
};

// src: PC_PDB_2019 0x14212e700
template <class T>
class LogBase
{
public:
    void LogError(const char* pfmt, ...) const;

protected:
    // src: PC_PDB_2019 0x14212a040
    virtual bool IsVerboseActionErrors() const;
};

// src: PC_PDB_2019 0x142129bb0
class LogState : public State, public LogBase<LogState>
{
public:
    // src: PC_PDB_2019 0x1420a7dd0
    Log* GetLog() const
    {
        if (!pLog)
            return static_cast<Log*>(FUN_1421afab0());
        return pLog;
    }

private:
    // src: reasoned name for the logger held by this state.
    Log* pLog;
};

// src: PC_PDB_2019 0x14212e700
template <>
void LogBase<LogState>::LogError(const char* pfmt, ...) const
{
    va_list args;
    va_start(args, pfmt);

    const void* stateAddress = this;
    if (this)
        stateAddress = &static_cast<const LogState&>(*this);

    const LogState* state = static_cast<const LogState*>(stateAddress);
    Log* log = state->GetLog();

    // src: reasoned name for the general error message identifier.
    const LogMessageId logError(0x31000);
    log->LogMessageVarg(logError, pfmt, args);

    va_end(args);
}
}
}
}   // namespace f4m_14212e700

// @f4 0x14212e760
namespace f4m_14212e760 {
struct Formatter_14212e760
{
    virtual void unk00();
    virtual void format(void* out, const char* format, void* args);
};

void FUN_14212e760(Formatter_14212e760* self, const char* format, ...)
{
    void* args = &format + 1;
    uint32_t flags = 0x1000;
    self->format(&flags, format, args);
}
}   // namespace f4m_14212e760

// @f4 0x14212e7a0
namespace f4m_14212e7a0 {
// src: PC_PDB_2019 0x14212e7a0

namespace Scaleform
{
    namespace GFx
    {
        class Stream
        {
        };

        // A log sink; the parse log takes printf-style arguments.
        template <class T>
        class LogBase
        {
        public:
            void LogParse(char const* pfmt, ...) const;
        };

        template <class T>
        void LogBase<T>::LogParse(char const* pfmt, ...) const
        {
            va_list args;
            va_start(args, pfmt);
            va_end(args);
        }

        template class LogBase<Stream>;
    }
}
}   // namespace f4m_14212e7a0

// @f4 0x14212e7c0
namespace f4m_14212e7c0 {
// Empty stub: returns immediately without touching any state.
void FUN_14212e7c0() {
}
}   // namespace f4m_14212e7c0

// @f4 0x14212e7d0
namespace f4m_14212e7d0 {
// Empty stub: returns immediately without touching any state.
void FUN_14212e7d0() {
}
}   // namespace f4m_14212e7d0

// @f4 0x14212e7e0
namespace f4m_14212e7e0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_LoaderImpl.cpp, Translator::OnBidirectionalText
// src: PC_PDB_2019 0x14212e7e0

extern const unsigned short DAT_142eb6900[];   // UnicodeDirectionNeutralBits
extern const unsigned short DAT_142eb6fe0[];   // UnicodeRightToLeftBits

typedef size_t UPInt;

inline int UnicodeCharIs(const unsigned short* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0) return 0;
    if (offset == 1) return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}
inline int SFisRightToLeft(wchar_t charCode) { return UnicodeCharIs(DAT_142eb6fe0, charCode); }
inline int SFisDirNeutral(wchar_t charCode) { return UnicodeCharIs(DAT_142eb6900, charCode); }

namespace Scaleform { namespace GFx {

class Translator
{
public:
    virtual bool OnBidirectionalText(const wchar_t* text, UPInt textLen, wchar_t* newText,
                                     unsigned* indexMap, bool* mirrorBits);
};

bool Translator::OnBidirectionalText(const wchar_t* text, UPInt textLen, wchar_t* newText,
                                     unsigned* indexMap, bool* mirrorBits)
{
    bool retv = false;
    int prevR2L = false;
    for (UPInt i = 0, j = textLen - 1; i < textLen; )
    {
        int r2l = SFisRightToLeft(text[i]);
        retv = r2l || retv;
        int neut = SFisDirNeutral(text[i]);
        int nextR2L = r2l;
        if (i + 1 < textLen)
            nextR2L = SFisRightToLeft(text[i + 1]);
        if (r2l || neut)
        {
            if ((prevR2L || nextR2L) && neut)
            {
                switch(text[i])
                {
                case '(': newText[j] = ')'; break;
                case ')': newText[j] = '('; break;
                case '[': newText[j] = ']'; break;
                case ']': newText[j] = '['; break;
                case '<': newText[j] = '>'; break;
                case '>': newText[j] = '<'; break;
                case '{': newText[j] = '}'; break;
                case '}': newText[j] = '{'; break;
                default:
                    newText[j] = text[i];
                }
            }
            else
                newText[j] = text[i];
            indexMap[j] = (unsigned)i;
            mirrorBits[j] = false;
            --j; ++i;
        }
        else
        {
            UPInt lrTxtLen = 1;
            UPInt trailingNeutrals = 0;
            for (UPInt k = i + 1; k < textLen && !SFisRightToLeft(text[k]); ++k, ++lrTxtLen)
            {
                if (SFisDirNeutral(text[k]))
                    ++trailingNeutrals;
                else
                    trailingNeutrals = 0;
            }
            lrTxtLen -= trailingNeutrals;
            for (UPInt jj = j - lrTxtLen + 1; jj <= j; ++jj, ++i)
            {
                newText[jj] = text[i];
                indexMap[jj] = (unsigned)i;
                mirrorBits[jj] = false;
            }
            j -= lrTxtLen;
        }
        if (!neut)
            prevR2L = r2l;
    }
    return retv;
}

}}
}   // namespace f4m_14212e7e0

// @f4 0x14212ebf0
namespace f4m_14212ebf0 {
// src: PC_PDB_2019 0x14212ebf0
// virtual bool Scaleform::GFx::Translator::OnWordWrapping(Scaleform::GFx::Translator::LineFormatDesc* pdesc)

namespace Scaleform
{
int FUN_14210fe70(wchar_t c); // SFtowlower
int FUN_14212f5a0(wchar_t c); // SFiswspace

namespace Render
{
namespace Text
{
class WordWrapHelper
{
public:
    // FindWordWrapPos
    static size_t FUN_1422f6f30(unsigned wwMode, size_t wordWrapPos, const wchar_t* pparaText, size_t paraLen,
                                size_t lineStartPos, size_t lineLen);
};
}
}

namespace GFx
{
class Translator
{
public:
    enum WordWrappingType
    {
        WWT_Default = 0,
        WWT_Asian = 1,
        WWT_Prohibition = 2,
        WWT_NoHangulWrap = 4,
        WWT_Hyphenation = 8
    };

    struct LineFormatDesc
    {
        const wchar_t* pParaText;
        size_t ParaTextLen;
        const float* pWidths;
        size_t LineStartPos;
        size_t NumCharsInLine;
        float VisibleRectWidth;
        float CurrentLineWidth;
        float LineWidthBeforeWordWrap;
        float DashSymbolWidth;
        uint8_t Alignment;
        size_t ProposedWordWrapPoint;
        bool UseHyphenation;
    };

    bool OnWordWrapping(LineFormatDesc* pdesc);

    void* pStateVtable;
    int32_t RefCount;
    int32_t StateType;
    void* pStateData;
    unsigned WWMode;
};

bool Translator::OnWordWrapping(LineFormatDesc* pdesc)
{
    if (WWMode == WWT_Default)
        return false;

    if ((WWMode & (WWT_Asian | WWT_Prohibition | WWT_NoHangulWrap)) && pdesc->NumCharsInLine > 0)
    {
        const size_t wordWrapPos = Render::Text::WordWrapHelper::FUN_1422f6f30(
            WWMode, pdesc->ProposedWordWrapPoint, pdesc->pParaText, pdesc->ParaTextLen, pdesc->LineStartPos,
            pdesc->NumCharsInLine);
        if (wordWrapPos != size_t(-1))
        {
            pdesc->ProposedWordWrapPoint = wordWrapPos;
            return true;
        }
        return false;
    }
    if ((WWMode & WWT_Hyphenation) && pdesc->ProposedWordWrapPoint > 0)
    {
        const size_t proposedPos = pdesc->ProposedWordWrapPoint;
        const wchar_t* pstr = pdesc->pParaText + pdesc->LineStartPos;
        size_t i = pdesc->NumCharsInLine;
        const size_t wordStartPos = FUN_14212f5a0(pstr[proposedPos - 1]) ? proposedPos : 0;
        for (; i > wordStartPos; --i)
        {
            const wchar_t c = static_cast<wchar_t>(FUN_14210fe70(pstr[i - 1]));
            if (c == L'a' || c == L'e' || c == L'i' || c == L'o' || c == L'u')
            {
                if (pdesc->VisibleRectWidth > pdesc->pWidths[i - 1] + pdesc->DashSymbolWidth)
                {
                    pdesc->ProposedWordWrapPoint = i;
                    pdesc->UseHyphenation = true;
                    return true;
                }
            }
        }
    }
    return false;
}
}
}
}   // namespace f4m_14212ebf0

// @f4 0x14212ed30
namespace f4m_14212ed30 {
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

        // src: PC_PDB_2019 0x14212ed30
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<unsigned long, AllocatorGH<unsigned long, 2>, ArrayDefaultPolicy>::PushBack(unsigned long const& val);
}
}   // namespace f4m_14212ed30
