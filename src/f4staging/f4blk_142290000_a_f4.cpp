// src/f4staging/f4blk_142290000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14229aac0
namespace f4m_14229aac0 {
namespace Scaleform { namespace GFx {

class Translator
{
public:
    virtual void v0();
    virtual unsigned int GetCaps();
    char pad08[0x18 - 0x08];
    int WordWrapping;           // 0x18
};

void FUN_14210ec90(Translator* t);      // Release

class TranslatorSource
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual Translator* GetTranslator(int flag);
};

struct MovieHolder
{
    char pad00[0x10];
    TranslatorSource source;            // 0x10
};

struct MovieRoot
{
    char pad00[0x10];
    MovieHolder* pMovie;                // 0x10
};

class TextField
{
public:
    char pad00[0x20];
    MovieRoot* pRoot;                   // 0x20
    char pad28[0x130 - 0x28];

    class TextDocumentListener
    {
    public:
        void TranslatorChanged();

        void* vptr;
        char pad08[0x10 - 0x08];
        unsigned char Flags;            // 0x10
    };
    TextDocumentListener TextDocListener;   // 0x130
};

struct TranslatorPtr
{
    Translator* p;
    TranslatorPtr(Translator* t) throw() : p(t) {}
    ~TranslatorPtr() throw()
    {
        if (p)
            FUN_14210ec90(p);
    }
};

// src: PC_PDB_2019 0x14229aac0
void TextField::TextDocumentListener::TranslatorChanged()
{
    TextField* field = (TextField*)((char*)this - 0x130);
    TranslatorPtr ptr(field->pRoot->pMovie->source.GetTranslator(1));
    Translator* trans = ptr.p;
    if (trans && trans->WordWrapping)
        Flags |= 1;
    else
        Flags &= 0xfe;
    if (trans && (bool)((trans->GetCaps() >> 2) & 1))
        Flags |= 0x10;
    else
        Flags &= 0xef;
}

} }
}   // namespace f4m_14229aac0
