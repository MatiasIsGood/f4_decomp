// src/f4staging/f4blk_141ba0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <new>
#include <stdlib.h>

// @f4 0x141ba2380
namespace f4m_141ba2380 {
class NiNode : public NiRefObject {};
template<class T>
class NiPointer {
    T* object;
public:
    NiPointer& operator=(T* next) {
        if (next != object) {
            if (next) next->IncRefCount();
            T* old = object;
            object = next;
            if (old) old->DecRefCount();
        }
        return *this;
    }
};
class NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};
class BSFixedString {
    const char* data;
public:
    BSFixedString(const char*);
    BSFixedString& operator=(const BSFixedString&);
};

class BSFlattenedBoneTree {
public:
    struct FlattenedBone {
        NiTransform Local, World;
        short iParent, iFirstChild;
        unsigned short uiChildCount;
        short iNextSibling;
        NiPointer<NiNode> spGBNode;
        BSFixedString Name;
        bool bDeferredAttach;
        void Clear();
    };
};

extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
void DAT_142b57d10();

// src: PC_PDB_2019 0x141ba2380
void BSFlattenedBoneTree::FlattenedBone::Clear()
{
    spGBNode = nullptr;
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString("");
        atexit(DAT_142b57d10);
    }
    Name = DAT_1458d4170;
    uiChildCount = 0;
    bDeferredAttach = false;
    iParent = -1;
    iFirstChild = -1;
}
}   // namespace f4m_141ba2380
