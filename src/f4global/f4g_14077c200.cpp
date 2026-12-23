#include "f4_common.h"

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    void* unk00;                     
};

struct BSPathingStreamRead { virtual void unk00base(); };

class PathingStreamMasterFileRead
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void readCount(uint32_t* count);
    char* current;                   
    void* pFile;

private:
    virtual bool DoRead(BSFixedString& arRetText);
};

extern "C" {
    __declspec(dllimport) errno_t memcpy_s(void*, rsize_t, const void*, rsize_t);
    void FUN_141b41fc0(BSFixedString*, const BSFixedString&);
    void FUN_141b41ed0(BSFixedString*, const BSFixedString&);
    void FUN_142936bcc(void*);
    extern BSFixedString DAT_1458d4170;
    extern uint32_t DAT_1458d4178;
    extern const char DAT_142c4bb83[];
    extern uint8_t DAT_142b57d10;
}

inline void* operator new(size_t, void* address) { return address; }
inline void operator delete(void*, void*) {}

// src: PC_PDB_2019 0x14077c200
bool PathingStreamMasterFileRead::DoRead(BSFixedString& arRetText)
{
    uint32_t count = 0;
    this->readCount(&count);

    if (count != 0)
    {
        char buffer[260];
        memcpy_s(buffer, sizeof(buffer) - 1, this->current, count);
        uint32_t length = count < 259 ? count : 259;
        buffer[length] = 0;
        this->current += count;
        FUN_141b41fc0(&arRetText, BSFixedString(buffer));
        return true;
    }

    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }
    FUN_141b41ed0(&arRetText, DAT_1458d4170);
    return true;
}
