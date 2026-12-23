// src/f4staging/f4blk_142290000_9_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142299830
namespace f4m_142299830 {
// Scaleform stand-in declarations (not in include/ yet). Layouts match PC_PDB_2019
// and the Scaleform::MemoryHeapPT vftable at 0x142eb9a40.

namespace Scaleform
{
typedef size_t      UPInt;
typedef __int64     SInt64;

struct MemoryHeap_AllocInfo;

class MemoryHeap;

// Root heap pointer (initialized at run time by CreateRootHeapMH).
extern MemoryHeap* DAT_146577eb0;

// Scaleform::MemoryHeap virtual table layout: Free at slot 12 (0x60), AllocAutoHeap at slot 14 (0x70).
class MemoryHeap
{
public:
    virtual void            slot00();
    virtual void            slot01();
    virtual void            slot02();
    virtual void            slot03();
    virtual void            slot04();
    virtual void            slot05();
    virtual void            slot06();
    virtual void            slot07();
    virtual void            slot08();
    virtual void            slot09();
    virtual void            slot10();
    virtual void            slot11();
    virtual void            Free(void* ptr);
    virtual void*           LookupAndDispatchGlobal(void* heapPtr, UPInt size, UPInt align);
    virtual void*           AllocAutoHeap(const void* ownerAddr, UPInt size, const MemoryHeap_AllocInfo* pallocInfo);
};

UPInt SFwcslen(const wchar_t* str);

namespace UTF8Util
{
    void EncodeString(char* pdest, const wchar_t* pcharStr, SInt64 length = -1);
}

namespace GFx
{
class TextFieldDef;
class ResourceBinding;

// Base class of TextField (0xD8 bytes in PC_PDB_2019).
class InteractiveObject
{
public:
    virtual ~InteractiveObject();
    unsigned char           unk08[0xD0];
};

// Display-list text field (0x148 bytes in PC_PDB_2019).
class TextField : public InteractiveObject
{
public:
    // src: PC_PDB_2019 0x142299830
    void                    SetText(const wchar_t* pnewText, bool reqHtml);
    bool                    SetTextValue(const char* ptext, bool reqHtml, bool fontChanged = true);

    enum FlagConstants
    {
        Flags_HTML          = 0x00000002
    };

    TextFieldDef*           pDef;                  // 0xD8  Ptr<TextFieldDef>
    void*                   pDocument;             // 0xE0  Ptr<Render::Text::DocView>
    ResourceBinding*        pBinding;              // 0xE8
    void*                   pFilters;              // 0xF0  Ptr<Render::FilterSet>
    int                     Alignment;             // 0xF8  TextFieldDef::alignment
    unsigned long           Flags;                 // 0xFC
    void*                   OriginalTextValue;     // 0x100 StringLH
    void*                   pCSSData[2];           // 0x108 AutoPtr<CSSHolderBase>
    void*                   pShadow;               // 0x118
    void*                   pImageDescAssoc;       // 0x120
    unsigned int            FocusedControllerIdx;  // 0x128
    unsigned int            unk12C;
    void*                   TextDocListener[3];    // 0x130
};

// src: PC_PDB_2019 0x142299830
void TextField::SetText(const wchar_t* pnewText, bool reqHtml)
{
    // Q14: extracting the HTML bit into a bool local produces the shr/and/test sequence and single store.
    const bool isHtml = (Flags & Flags_HTML) != 0;
    if (reqHtml)
    {
        if (!isHtml)
            Flags |= Flags_HTML;
    }
    else
    {
        if (isHtml)
            Flags &= ~Flags_HTML;
    }

    // Q14: routing reqHtml through an indexed local keeps the compiler from reserving home slot 3 under /GS
    // while folding back into r14b, matching the game's [rsp+0x18]/[rsp+0x20] home-slot saves and epilogue.
    bool htmlArg;
    (&htmlArg)[0] = reqHtml;

    UPInt textLen = SFwcslen(pnewText);
    UPInt buffLen = textLen * 3 + 1;
    char stackBuff[512];
    char* pbuff;
    if (buffLen <= sizeof(stackBuff))
        pbuff = stackBuff;
    else
        pbuff = (char*)DAT_146577eb0->AllocAutoHeap(this, buffLen, 0);

    UTF8Util::EncodeString(pbuff, pnewText);
    SetTextValue(pbuff, htmlArg);

    if (textLen >= sizeof(stackBuff))
        DAT_146577eb0->Free(pbuff);
}
}
}
}   // namespace f4m_142299830
