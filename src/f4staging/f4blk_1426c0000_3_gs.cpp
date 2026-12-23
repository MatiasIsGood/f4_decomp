// src/f4staging/f4blk_1426c0000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1426c3a90
namespace f4m_1426c3a90 {
extern void (__cdecl* DAT_1465a34c0)(void*);

namespace bnet
{
    namespace _impl
    {
        template <class T> class StdAllocator {};

        // Heap block of a FixedString (laid out like std::vector<char>).
        struct HeapText
        {
            char* pFirst;
            char* pLast;
            char* pEnd;

            HeapText() : pFirst(0), pLast(0), pEnd(0) {}
            void clear() { pLast = pFirst; }
        };

        // Text with inline storage for N chars; a heap block is used once one is allocated.
        // The storage empties itself as it is made, before the string owns it.
        template <unsigned N>
        struct TextStorage
        {
            HeapText kHeap;
            uint64_t uiSize;
            char aStorage[N];

            TextStorage() : uiSize(0)
            {
                aStorage[0] = 0;
                kHeap.clear();
            }
        };

        template <unsigned N, bool B1, bool B2, class A>
        class FixedString : public TextStorage<N>
        {
        public:
            
            FixedString() {}
            ~FixedString()
            {
                if (this->kHeap.pFirst)
                    DAT_1465a34c0(this->kHeap.pFirst);
            }

            const char* c_str() const { return this->kHeap.pEnd != this->kHeap.pFirst ? this->kHeap.pFirst : this->aStorage; }
            uint64_t size() const { return this->uiSize; }
            void clear()
            {
                this->uiSize = 0;
                this->aStorage[0] = 0;
                this->kHeap.clear();
            }
            FixedString& operator=(const FixedString& arOther);
        };
    }
}

// N = 0x708: the append callee caps inline text at 0x707 chars. The two bool arguments are a guess.
typedef bnet::_impl::FixedString<0x708, true, true, bnet::_impl::StdAllocator<char> > String_1426c3a90;

void FUN_1426074b0(bnet::_impl::TextStorage<0x708>* apString, const char* apText, uint64_t auiLength);   // append
String_1426c3a90 FUN_142674d40(unsigned int auiValue);                                   // format the value

template <unsigned N, bool B1, bool B2, class A>
inline bnet::_impl::FixedString<N, B1, B2, A>& bnet::_impl::FixedString<N, B1, B2, A>::operator=(const FixedString& arOther)
{
    clear();
    FUN_1426074b0(this, arOther.c_str(), arOther.size());
    return *this;
}

// src: reasoned name, 0x1426c3a90. Object whose first member is the text of a formatted value.
struct ResultText_1426c3a90 : bnet::_impl::TextStorage<0x708>
{
    ~ResultText_1426c3a90()
    {
        if (kHeap.pFirst)
            DAT_1465a34c0(kHeap.pFirst);
    }
    ResultText_1426c3a90& operator=(const String_1426c3a90& arOther)
    {
        uiSize = 0;
        aStorage[0] = 0;
        kHeap.clear();
        FUN_1426074b0(this, arOther.c_str(), arOther.size());
        return *this;
    }
};

struct Result_1426c3a90
{
    ResultText_1426c3a90 kText;

    Result_1426c3a90(unsigned int auiValue);
};

Result_1426c3a90::Result_1426c3a90(unsigned int auiValue)
{
    kText = FUN_142674d40(auiValue);
}
}   // namespace f4m_1426c3a90

// @f4 0x1426c3b50
namespace f4m_1426c3b50 {
// A bnet HTTP request set-up step: prepares the request, attaches the session, then builds a URL string from an id and
// hands it to the request.  Real names unknown (neighbours are bnet HttpRequest code); reasoned names.

namespace bnet
{
    class Session;

    // bnet's free hook (set at startup).
    extern void (*DAT_1465a34c0)(void* apMemory);

    // Fixed-capacity string with heap overflow, as built by the URL builders.
    class UrlString
    {
    public:
        ~UrlString()
        {
            if (m_pHeapBegin)
            {
                DAT_1465a34c0(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[0x710];// 20
    };

    UrlString FUN_1426c3a90(int aiId, int aiFlags);

    class HttpRequest_1426c3b50
    {
    public:
        void Setup(const Session* apSession, int aiId);
    };

    void FUN_142675480(HttpRequest_1426c3b50* apThis);
    void FUN_142675300(HttpRequest_1426c3b50* apThis, const Session* apSession);
    void FUN_142607250(HttpRequest_1426c3b50* apThis, const char* apUrl);

    void HttpRequest_1426c3b50::Setup(const Session* apSession, int aiId)
    {
        FUN_142675480(this);
        FUN_142675300(this, apSession);
        FUN_142607250(this, FUN_1426c3a90(aiId, 0).c_str());
    }
}
}   // namespace f4m_1426c3b50
