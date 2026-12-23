// src/f4staging/f4blk_140540000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>

// @f4 0x140549340
namespace f4m_140549340 {
// The console script code built a string stream from the C++ library's templates. The library's own layout
// is declared here the way the executable uses it.

namespace std
{
    template <class E> struct char_traits;
    template <class E> class allocator;

    // flags and settings that every stream shares
    class ios_base
    {
    public:
        virtual ~ios_base();

        unsigned long long _Stdstr;   // 0x08
        int _Mystate;                 // 0x10
        int _Except;                  // 0x14
        int _Fmtfl;                   // 0x18
        unsigned long long _Prec;     // 0x20
        unsigned long long _Wide;     // 0x28
        void* _Arr;                   // 0x30
        void* _Calls;                 // 0x38
        void* _Ploc;                  // 0x40
    };

    // the buffer that every other stream buffer builds on; its default constructor is the C++ library's own
    namespace FUN_142c175e0
    {
        template <class E>
        class streambuf_base
        {
        public:
            virtual ~streambuf_base();

            __declspec(dllimport) streambuf_base();

        protected:
            E* _Gfirst;      // 0x08
            E* _Pfirst;      // 0x10
            E** _IGfirst;    // 0x18
            E** _IPfirst;    // 0x20
            E* _Gnext;       // 0x28
            E* _Pnext;       // 0x30
            E** _IGnext;     // 0x38
            E** _IPnext;     // 0x40
            int _Gcount;     // 0x48
            int _Pcount;     // 0x4c
            int* _IGcount;   // 0x50
            int* _IPcount;   // 0x58
            void* _Plocale;  // 0x60
        };
    }

    // a stream buffer that keeps its characters in a string of its own
    template <class E, class T, class A>
    class basic_stringbuf : public FUN_142c175e0::streambuf_base<E>
    {
    public:
        basic_stringbuf(int _Mode)
        {
            _Init(_Getstate(_Mode));
        }

        virtual ~basic_stringbuf();

    private:
        // readable, writable, appending, positioned at the end
        static int _Getstate(int _Mode)
        {
            int _State = 0;
            if (!(_Mode & 0x01))
                _State |= 0x04;
            if (!(_Mode & 0x02))
                _State |= 0x02;
            if (_Mode & 0x08)
                _State |= 0x08;
            if (_Mode & 0x04)
                _State |= 0x10;
            return _State;
        }

        void _Init(int _State)
        {
            _Seekhigh = 0;
            _Mystate = _State;
        }

        unsigned long long _Seekhigh;   // 0x68
        int _Mystate;                   // 0x70
    };

    // the state an input stream and an output stream share
    template <class E, class T>
    class basic_ios : public ios_base
    {
    public:
        virtual ~basic_ios();
        virtual void _Add_vtordisp1();
        virtual void _Add_vtordisp2();

        void* _Mystrbuf;   // 0x48
        void* _Tiestr;     // 0x50
        E _Fillch;         // 0x58

    protected:
        __declspec(dllimport) basic_ios();
    };

    // the stream buffer as the library's stream pair sees it
    namespace FUN_142c17750
    {
        struct streambuf;
    }

    template <class E, class T>
    class basic_istream : public virtual basic_ios<E, T>
    {
    public:
        virtual ~basic_istream();
        virtual void _Add_vtordisp1();

    protected:
        unsigned long long _Chcount;   // 0x08
    };

    template <class E, class T>
    class basic_ostream : public virtual basic_ios<E, T>
    {
    public:
        virtual ~basic_ostream();
        virtual void _Add_vtordisp2();
    };

    // a stream that reads and writes
    template <class E, class T>
    class basic_iostream : public basic_istream<E, T>, public basic_ostream<E, T>
    {
    public:
        __declspec(dllimport) basic_iostream(FUN_142c17750::streambuf* _Strbuf);

        virtual ~basic_iostream();
        virtual void _Add_vtordisp1();
        virtual void _Add_vtordisp2();
    };

    // a stream over a string of its own
    template <class E, class T, class A>
    class basic_stringstream : public basic_iostream<E, T>
    {
    public:
        basic_stringstream(int _Mode)
            : basic_iostream<E, T>((FUN_142c17750::streambuf*)&_Stringbuffer), _Stringbuffer(_Mode)
        {
        }

        virtual ~basic_stringstream();
        virtual void _Add_vtordisp1();
        virtual void _Add_vtordisp2();

        basic_stringbuf<E, T, A> _Stringbuffer;   // 0x18
    };
}

// src: PC_PDB_2019 0x140549340
template std::basic_stringstream<char, std::char_traits<char>, std::allocator<char>>::basic_stringstream(int _Mode);
}   // namespace f4m_140549340

// @f4 0x140549970
namespace f4m_140549970 {
class BSFixedString {
    const char* text;
public:
    BSFixedString();
    BSFixedString(const char*);
    BSFixedString& operator=(BSFixedString&&);
    ~BSFixedString();
};
namespace BSScript { class IVirtualMachine { public: void* methods; volatile long references; }; }
struct VMReference {
    BSScript::IVirtualMachine* ptr;
    VMReference(const VMReference& other) : ptr(other.ptr) {
        if (other.ptr) _InterlockedIncrement(&other.ptr->references);
    }
};
class SetPapyrusVarFunctor {
    VMReference vm;
    BSFixedString name;
    const char* value;
public:
    SetPapyrusVarFunctor(const VMReference&, char*, const char*);
};
// src: PC_PDB_2019 0x140549970
SetPapyrusVarFunctor::SetPapyrusVarFunctor(const VMReference& machine, char* varName, const char* varValue)
    : vm(machine), value(varValue) {
    if (varName) {
        char* suffix = strstr(varName, "_var");
        if (suffix) *suffix = 0;
    }
    name = BSFixedString(varName);
}
}   // namespace f4m_140549970
