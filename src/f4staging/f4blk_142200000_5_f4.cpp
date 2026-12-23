// src/f4staging/f4blk_142200000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142205f40
namespace f4m_142205f40 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

extern "C" void FUN_1421aca00(ASStringNode* pNode);
extern "C" void FUN_1421acab0(ASStringNode* pNode);

class ASString {
public:
    ASStringNode* pNode;

    ASString() {}
    ~ASString() {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0) {
            FUN_1421aca00(node);
        }
    }

    bool Compare_CaseInsensitive_Resolved(const ASString& str) const {
        if (!pNode->pLower)
            FUN_1421acab0(pNode);
        return str.pNode->pLower == pNode->pLower;
    }
};

class DisplayObject;

class DisplayObjectBase {
public:
    char pad[0x6b];
    unsigned char Flags;
};

class DisplayObject : public DisplayObjectBase {
public:
    ASString FUN_1421e6210() const;
};

class DisplayList {
public:
    struct DisplayEntry {
        DisplayObjectBase* pCharacter;
        unsigned int TreeIndex;
        unsigned int MaskTreeIndex;
    };

    struct DisplayArrayData {
        DisplayEntry* Data;
        unsigned __int64 Size;
        unsigned __int64 Policy;
    };

    struct DisplayArray {
        DisplayArrayData Data;
    };

    DisplayArray DisplayObjectArray;
    void* DepthToIndexMap;
    mutable DisplayObject* pCachedChar;
    unsigned short ModId;
    unsigned char Flags;

    // src: PC_PDB_2019 0x142205f40
    DisplayObject* GetDisplayObjectByName(const ASString& name, bool caseSensitive) const;
};

// src: PC_PDB_2019 0x142205f40
DisplayObject* DisplayList::GetDisplayObjectByName(const ASString& name, bool caseSensitive) const
{
    if (name.pNode->Size == 0)
        return nullptr;

    DisplayObjectBase* pCharacter = nullptr;

    if (caseSensitive) {
        if (pCachedChar && pCachedChar->FUN_1421e6210().pNode == name.pNode)
            return pCachedChar;

        const unsigned __int64 size = DisplayObjectArray.Data.Size;
        for (unsigned __int64 i = 0; i < size; ++i) {
            DisplayObjectBase* pEntryChar = DisplayObjectArray.Data.Data[i].pCharacter;
            if (pEntryChar && (pEntryChar->Flags & 1) != 0 &&
                ((DisplayObject*)pEntryChar)->FUN_1421e6210().pNode == name.pNode) {
                pCharacter = pEntryChar;
                break;
            }
        }
    } else {
        if (!name.pNode->pLower)
            FUN_1421acab0(name.pNode);

        if (pCachedChar && pCachedChar->FUN_1421e6210().Compare_CaseInsensitive_Resolved(name))
            return pCachedChar;

        const unsigned __int64 size = DisplayObjectArray.Data.Size;
        for (unsigned __int64 i = 0; i < size; ++i) {
            DisplayObjectBase* pEntryChar = DisplayObjectArray.Data.Data[i].pCharacter;
            if (pEntryChar && (pEntryChar->Flags & 1) != 0 &&
                ((DisplayObject*)pEntryChar)->FUN_1421e6210().Compare_CaseInsensitive_Resolved(name)) {
                pCharacter = pEntryChar;
                break;
            }
        }
    }

    if (pCharacter) {
        pCachedChar = (DisplayObject*)pCharacter;
    } else {
        pCachedChar = nullptr;
    }
    return pCachedChar;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142205f40
