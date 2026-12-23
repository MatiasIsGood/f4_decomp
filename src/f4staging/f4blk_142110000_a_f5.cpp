// src/f4staging/f4blk_142110000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14211afc0
namespace f4m_14211afc0 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (DEBUGTEXT_JUSTIFY)
enum DEBUGTEXT_JUSTIFY
{
    DEBUGTEXT_JUSTIFY_LEFT = 0
};

class DynamicMemoryManagementPol;

// src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>; Set bound in the shared map)
template <class CharT, int N, class Policy>
class BSStringT
{
public:
    bool Set(const CharT* apText, unsigned __int64 auiLength = 0);

    CharT* pString;
    unsigned short usLen;
    unsigned short usMax;
};

// src: reasoned (the text's on-screen object; slot 3 (+0x18) takes the new text and its length, -1 = to the terminator)
class DebugTextDisplay
{
public:
    virtual ~DebugTextDisplay();
    virtual void unknown_1();
    virtual void unknown_2();
    virtual void SetText(const char* apText, __int64 aiLength);
};

// src: reasoned layout (one printed text: position, justification, the text at +0x18, its display object at +0x40)
struct DebugTextData
{
    float fXPos;                    // 0x00
    float fYPos;                    // 0x04
    DEBUGTEXT_JUSTIFY eJustify;     // 0x08
    unsigned char pad0c[0x0c];
    BSStringT<char, -1, DynamicMemoryManagementPol> sText;   // 0x18
    unsigned char pad28[0x18];
    DebugTextDisplay* pDisplay;     // 0x40
};

// src: reasoned name (the iterators' common base with a user destructor)
// Q14: the destructor keeps the iterator in its home slot through the optimizer, as the game's code does
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

// src: modding community, typed view of the array allocator
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator : public BSTIteratorBase
    {
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
        T* pItem;
    };
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& aFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = aFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (NiTList<T>: head, tail, allocator; only its size matters here)
template <class T>
class NiTList
{
public:
    void* pHead;
    void* pTail;
    void* pAllocator;
};

// src: PC_PDB_2019 (IDebugText: the interface, one vftable pointer)
class IDebugText
{
public:
    virtual ~IDebugText();
    virtual bool ClearText(int aiXPos, int aiYPos, DEBUGTEXT_JUSTIFY aeJustify) = 0;
};

// src: PC_PDB_2019 (DebugText, 0x60 bytes)
class DebugText : public IDebugText
{
public:
    // src: reasoned layout (a printed line: its text data)
    struct sPrintData
    {
        DebugTextData* pData;
    };

    virtual bool ClearText(int aiXPos, int aiYPos, DEBUGTEXT_JUSTIFY aeJustify);

    NiTList<DebugTextData*> xFloatingTextList;      // 0x08
    BSTArray<sPrintData*> xPrintData;               // 0x20
    BSSpinLock PrintLock;                           // 0x38
    int iFontHeight;                                // 0x40
    int iHeight[3];                                 // 0x44
    int iXLocation[3];                              // 0x50
};

// src: reasoned name, the closure of the clearing lambda (captures aiXPos, aiYPos, aeJustify and btextCleared by
// reference; takes the element by value)
struct ClearTextFunctor
{
    BSContainer::ForEachResult operator()(DebugText::sPrintData* apPrint) const
    {
        // Q14: every access spelled through apPrint->pData (a pData local drops the game's dead copy of the pointer)
        if (apPrint->pData && static_cast<float>(aiXPos) == apPrint->pData->fXPos && static_cast<float>(aiYPos) == apPrint->pData->fYPos && apPrint->pData->eJustify == aeJustify)
        {
            if (apPrint->pData->pDisplay)
                apPrint->pData->pDisplay->SetText("", -1);
            apPrint->pData->sText.Set("");
            btextCleared = true;
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
    int& aiXPos;
    int& aiYPos;
    DEBUGTEXT_JUSTIFY& aeJustify;
    bool& btextCleared;
};

// src: PC_PDB_2019 0x14211afc0
bool DebugText::ClearText(int aiXPos, int aiYPos, DEBUGTEXT_JUSTIFY aeJustify)
{
    BSAutoLock<BSSpinLock> kLock(PrintLock);
    bool btextCleared = false;
    ClearTextFunctor kClear = {aiXPos, aiYPos, aeJustify, btextCleared};
    xPrintData.ForEach(kClear);
    return btextCleared;
}
}   // namespace f4m_14211afc0
