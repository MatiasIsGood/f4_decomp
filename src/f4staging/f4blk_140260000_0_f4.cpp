// src/f4staging/f4blk_140260000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140260a70
namespace f4m_140260a70 {
extern "C" int DAT_1458e1150;

namespace std {

template <class T>
struct char_traits {
    typedef T char_type;
    typedef int int_type;
    typedef int state_type;
};

class ios_base {
public:
    virtual ~ios_base();
};

template <class C, class T>
class basic_ios : public ios_base {
protected:
    __declspec(dllimport) basic_ios();

public:
    __declspec(dllimport) void setstate(int state, bool reraise);
    virtual void _Add_vtordisp1();
    virtual void _Add_vtordisp2();
};

template <class C, class T>
class basic_streambuf {
public:
    virtual ~basic_streambuf();

protected:
    __declspec(dllimport) basic_streambuf();
    __declspec(dllimport) void _Init();

private:
    char _padding[0x60];
};

template <class C, class T>
class basic_filebuf : public basic_streambuf<C, T> {
public:
    basic_filebuf();
    virtual ~basic_filebuf();

    basic_filebuf *open(const char *filename, int mode, int prot);

private:
    char _putback_begin[8];
    char _putback_end[8];
    const void *_codecvt;
    C _putback_char;
    bool _wrote_some;
    char _align_state[2];
    int _state;
    bool _close_file;
    char _align_file[7];
    void *_file;
};

template <class C, class T>
class basic_ostream : virtual public basic_ios<C, T> {
public:
    __declspec(dllimport) basic_ostream(basic_streambuf<C, T> *buffer, bool noskipws);
};

template <class C, class T>
class basic_ofstream : public basic_ostream<C, T> {
public:
    basic_ofstream(const char *filename, int mode, int prot);
    virtual ~basic_ofstream();
    virtual void _Add_vtordisp1();
    virtual void _Add_vtordisp2();

private:
    basic_filebuf<C, T> _filebuffer;
};

template <class C, class T>
basic_filebuf<C, T>::basic_filebuf() : basic_streambuf<C, T>()
{
    this->_close_file = false;
    this->_wrote_some = false;
    this->_Init();
    this->_file = 0;
    this->_state = DAT_1458e1150;
    this->_codecvt = 0;
}

// src: PC_PDB_2019 0x140260a70
template <class C, class T>
basic_ofstream<C, T>::basic_ofstream(const char *filename, int mode, int prot)
    : basic_ostream<C, T>(&this->_filebuffer, false)
{
    if (this->_filebuffer.open(filename, mode | 2, prot) == 0)
        this->setstate(2, false);
}

}  // namespace std

template std::basic_ofstream<char, std::char_traits<char> >::basic_ofstream(
    const char *, int, int);
}   // namespace f4m_140260a70
