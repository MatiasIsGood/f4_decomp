// src/f4staging/f4blk_141d20000_c_o2_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x141d2c9c0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141d2c9c0 {
// src: PC_PDB_2019 0x141d2c9c0
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSTriShape;
class NiAVObject;
class NiNode;
class BSFadeNode;

class BSFixedString {
public:
    BSFixedString(const char* apStr);
    ~BSFixedString();
    const char* QString() const;

    void* pData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

template <class T, unsigned int N>
class FixedLengthMemoryManagementPol {
public:
    char cBuffer[N];
};

struct _140c9ea80_StaticString {
    bool Set_140c9ea80(const char* apStr, size_t auiMaxLen);
};

template <class T, unsigned int N, template <class, unsigned int> class Pol>
class BSStringT : public Pol<T, N> {
public:
    BSStringT() : pData(nullptr), usLength(0), usMaxLength(0) {}
    explicit BSStringT(const char* apStr) : pData(nullptr), usLength(0), usMaxLength(0)
    {
        reinterpret_cast<_140c9ea80_StaticString*>(this)->Set_140c9ea80(apStr, 0);
    }
    ~BSStringT() { if (pData) { pData = nullptr; } }

    BSStringT& operator+=(const char* apStr);

    const char* c_str() const
    {
        return pData ? pData : "";
    }

    char* pData;
    unsigned short usLength;
    unsigned short usMaxLength;
};

class BSStaticString10 {
public:
    explicit BSStaticString10(const char* apStr)
    {
        usLength = 0;
        usMaxLength = 10;
        pData = cBuffer;
        const size_t uiLen = 8;
        if (apStr + uiLen > cBuffer && cBuffer + uiLen > apStr) {
            memmove_s(cBuffer, uiLen, apStr, uiLen);
        } else {
            memcpy_s(cBuffer, uiLen, apStr, uiLen);
        }
        pData[uiLen] = '\0';
        usLength = static_cast<unsigned short>(uiLen);
    }

    const char* c_str() const
    {
        return pData ? pData : "";
    }

    char cBuffer[16];
    char* pData;
    unsigned short usLength;
    unsigned short usMaxLength;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual BSFadeNode* IsFadeNode(); // +0x30 (slot 6)
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual void VFunc51();
    virtual void VFunc52();
    virtual void VFunc53();
    virtual void VFunc54();
    virtual void VFunc55();
    virtual void VFunc56();
    virtual void VFunc57();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail); // +0x1d0 (slot 58)

    unsigned char pad08[0x08];
    BSFixedString m_kName; // +0x10
};

class NiNode : public NiAVObject {
public:
    unsigned char pad18[0x128];
};

class BSCombinedNode : public NiNode {
public:
    BSCombinedNode();
    void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0x10, true);
    }
};

class BSFadeNode : public NiNode {
public:
    BSFadeNode();
    void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0x10, true);
    }
    unsigned char pad140[0x80];
};

void FUN_141d2edd0(NiNode* apNode, void* apVisitor);
void FUN_141b97810(NiNode* apNode, const BSFixedString& arName);
void FUN_141d2ed10(NiNode* apNode, void* apVisitor);

class BSShaderUtil {
public:
    static void CombineObjects(NiNode* apNode, BSScrapArray<BSTriShape*>& arShapes, unsigned int auiCount, bool abFlag, unsigned int auiUnk);
};

namespace BSGraphics {
namespace Utility {

// src: PC_PDB_2019 0x141d2c9c0
void CombineIntoCombinedTriShapes(NiNode* apNode, bool abFlag, unsigned int* apuiBeforeCount, unsigned int* apuiAfterCount)
{
    BSScrapArray<BSTriShape*> kShapes;
    struct CollectVisitor {
        BSScrapArray<BSTriShape*>* pShapes;
    } kCollector = { &kShapes };

    FUN_141d2edd0(apNode, &kCollector);
    if (kShapes.size > 1) {
        NiNode* pTarget = new BSCombinedNode();

        {
            BSStringT<char, 128, FixedLengthMemoryManagementPol> kName(apNode->m_kName.QString());
            BSStaticString10 kSuffix("Combined");
            kName += kSuffix.c_str();
            BSFixedString kFixedName(kName.c_str());
            FUN_141b97810(pTarget, kFixedName);
        }

        if (!apNode->IsFadeNode()) {
            pTarget = new BSFadeNode();
            pTarget->AttachChild(pTarget, true);
        }

        apNode->AttachChild(pTarget, true);

        BSShaderUtil::CombineObjects(pTarget, kShapes, kShapes.size, abFlag, 0);

        struct CountVisitor {
            unsigned int* pCount;
        } kCounter = { apuiAfterCount };

        if (apuiBeforeCount) {
            *apuiBeforeCount = kShapes.size;
        }
        if (apuiAfterCount) {
            FUN_141d2ed10(pTarget, &kCounter);
        }
    }
}

}
}
}   // namespace f4m_141d2c9c0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
