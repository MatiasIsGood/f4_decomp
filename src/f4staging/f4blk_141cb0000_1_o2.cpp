// src/f4staging/f4blk_141cb0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <type_traits>
#include <string.h>
#include <new>
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x141cb1060
namespace f4m_141cb1060 {
struct TaggedRBNode_141cb1060 {
    TaggedRBNode_141cb1060** rootPtr;
    uint64_t entryField0;
    TaggedRBNode_141cb1060* left;
    TaggedRBNode_141cb1060* right;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    uintptr_t parentAndColor;

    TaggedRBNode_141cb1060* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141cb1060*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141cb1060* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void FUN_141cb18e0(TaggedRBNode_141cb1060*& root, TaggedRBNode_141cb1060* node);
extern void FUN_141cb19f0(TaggedRBNode_141cb1060*& root, TaggedRBNode_141cb1060* node);

static inline void RotateInline(TaggedRBNode_141cb1060*& root, TaggedRBNode_141cb1060* node) {
    TaggedRBNode_141cb1060* y = node->left;
    TaggedRBNode_141cb1060* p = node->GetParent();
    TaggedRBNode_141cb1060* yl = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, right case)
bool FixupTaggedRBDeleteRight_141cb1060(TaggedRBNode_141cb1060*& root, TaggedRBNode_141cb1060*& x, TaggedRBNode_141cb1060*& xParent) {
    TaggedRBNode_141cb1060* w = xParent->left;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->left;
    }
    TaggedRBNode_141cb1060* wl = w->right;
    TaggedRBNode_141cb1060* wr = w->left;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            FUN_141cb18e0(root, w);
            w = xParent->left;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->left != 0) {
            w->left->parentAndColor |= 1;
        }
        FUN_141cb19f0(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace f4m_141cb1060

// @f4 0x141cb11a0
namespace f4m_141cb11a0 {
class RBNodeLocal;

extern "C" {
void __fastcall FUN_141cb1a60(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
void __fastcall FUN_141cb1950(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
}

class RBNodeLocal {
public:
    uint8_t pad00[0x90];
    uint64_t uiParentPtrAndBlackBit;
    RBNodeLocal* pLeftChild;
    RBNodeLocal* pRightChild;

    __forceinline bool IsBlack() const { return (uiParentPtrAndBlackBit & 1ULL) != 0; }
    __forceinline bool IsRed() const { return !(uiParentPtrAndBlackBit & 1ULL); }
    __forceinline void SetBlack() { uiParentPtrAndBlackBit |= 1ULL; }
    __forceinline void SetRed() { uiParentPtrAndBlackBit &= ~1ULL; }
    __forceinline void SetBlack(bool abBlack) {
        uiParentPtrAndBlackBit = abBlack ? (uiParentPtrAndBlackBit | 1ULL) : (uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline RBNodeLocal* GetParent() const {
        return reinterpret_cast<RBNodeLocal*>(uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline void SetParent(RBNodeLocal* apParent) {
        uiParentPtrAndBlackBit &= 1ULL;
        uiParentPtrAndBlackBit |= reinterpret_cast<uint64_t>(apParent);
    }
};

struct DirLR {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pLeftChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pRightChild; }
};

struct DirRL {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pRightChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pLeftChild; }
};

template <typename Dir>
static __forceinline void RotateInline(RBNodeLocal*& arpTreeRoot, RBNodeLocal* apNode) {
    RBNodeLocal* pPivot = Dir::Right(apNode);
    RBNodeLocal* pParent = apNode->GetParent();
    RBNodeLocal* pSub = Dir::Left(pPivot);
    Dir::Left(pPivot) = apNode;
    apNode->SetParent(pPivot);
    Dir::Right(apNode) = pSub;
    if (pSub) {
        pSub->SetParent(apNode);
    }
    if (!pParent) {
        arpTreeRoot = pPivot;
    } else if (Dir::Left(pParent) == apNode) {
        Dir::Left(pParent) = pPivot;
    } else {
        Dir::Right(pParent) = pPivot;
    }
    pPivot->SetParent(pParent);
}

// src: PC_PDB_2019 0x141cb11a0
bool RebalanceAfterRemove(RBNodeLocal*& arpTreeRoot, RBNodeLocal*& arpChild, RBNodeLocal*& arpParent) {
    RBNodeLocal* pSibling = DirRL::Right(arpParent);
    if (pSibling->IsRed()) {
        pSibling->SetBlack();
        arpParent->SetRed();
        FUN_141cb1a60(&arpTreeRoot, arpParent);
        pSibling = DirRL::Right(arpParent);
    }
    RBNodeLocal* pNear = DirRL::Left(pSibling);
    RBNodeLocal* pFar = DirRL::Right(pSibling);
    bool bDone = false;
    if ((!pNear || pNear->IsBlack()) && (!pFar || pFar->IsBlack())) {
        pSibling->SetRed();
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (!pFar || pFar->IsBlack()) {
            pNear->SetBlack();
            pSibling->SetBlack(false);
            FUN_141cb1950(&arpTreeRoot, pSibling);
            pSibling = DirRL::Right(arpParent);
        }
        pSibling->SetBlack(arpParent->IsBlack());
        arpParent->SetBlack();
        if (DirRL::Right(pSibling)) {
            DirRL::Right(pSibling)->SetBlack();
        }
        FUN_141cb1a60(&arpTreeRoot, arpParent);
        bDone = true;
    }
    return bDone;
}
}   // namespace f4m_141cb11a0

// @f4 0x141cb13e0
namespace f4m_141cb13e0 {
struct TaggedRBNode_141cb13e0 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_141cb13e0* left;
    TaggedRBNode_141cb13e0* right;
    uint64_t entryField2;
    uint64_t entryField3;
    uint64_t entryField4;
    uintptr_t parentAndColor;

    TaggedRBNode_141cb13e0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141cb13e0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141cb13e0* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

static inline void RotateInner(TaggedRBNode_141cb13e0*& root, TaggedRBNode_141cb13e0* node) {
    TaggedRBNode_141cb13e0* y = node->right;
    TaggedRBNode_141cb13e0* p = node->GetParent();
    TaggedRBNode_141cb13e0* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

static inline void RotateOuter(TaggedRBNode_141cb13e0*& root, TaggedRBNode_141cb13e0* node) {
    TaggedRBNode_141cb13e0* y = node->left;
    TaggedRBNode_141cb13e0* p = node->GetParent();
    TaggedRBNode_141cb13e0* yr = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yr;
    if (yr != 0) {
        yr->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree insert fixup, left case)
bool FixupTaggedRBInsertLeft_141cb13e0(TaggedRBNode_141cb13e0*& root, TaggedRBNode_141cb13e0*& x, TaggedRBNode_141cb13e0*& xParent, TaggedRBNode_141cb13e0* grandParent) {
    TaggedRBNode_141cb13e0* uncle = grandParent->right;
    if (uncle != 0 && uncle->IsRed()) {
        xParent->parentAndColor |= 1;
        uncle->parentAndColor |= 1;
        xParent = grandParent->GetParent();
        if (xParent == 0) {
            return true;
        }
        x = grandParent;
        grandParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        return (xParent->parentAndColor & 1) ? true : false;
    } else {
        if (x == xParent->right) {
            RotateInner(root, xParent);
            TaggedRBNode_141cb13e0* tmp = xParent;
            xParent = x;
            x = tmp;
        }
        xParent->parentAndColor |= 1;
        grandParent->SetBlackMasked(false);
        RotateOuter(root, grandParent);
        return true;
    }
}
}   // namespace f4m_141cb13e0

// @f4 0x141cb1530
namespace f4m_141cb1530 {
// src: PC_PDB_2019 0x141cb1530

namespace BSTextureStreamer {
struct TextureRequest {
    uint8_t unk00[0x90];
    union {
        uint64_t parentAndColor;
        uint8_t colorBit : 1;
    };
    TextureRequest* left;
    TextureRequest* right;

    inline TextureRequest* parent() const {
        return (TextureRequest*)(parentAndColor & ~1ULL);
    }
    inline void setParent(TextureRequest* p) {
        parentAndColor = (parentAndColor & 1ULL) | (uint64_t)p;
    }
    inline bool isBlack() const {
        return colorBit;
    }
    inline bool isRed() const {
        return ((~(uint8_t)parentAndColor) & 1) != 0;
    }
    inline void setBlack() {
        parentAndColor |= 1ULL;
    }
    inline void setRed() {
        parentAndColor &= ~1ULL;
    }
};
struct TextureRequestAccess {};
}

template <class T, class K, class A>
class BSTIntrusiveRBTree {
public:
    struct RightLeft {};
    struct LeftRight {};
private:
    template <class Dir>
    static void Rotate(T*& root, T* node);
    friend bool target_141cb1530(T** root, T** curPtr, T** parentPtr, T* gp);
};

typedef BSTextureStreamer::TextureRequest RBNode;
typedef BSTIntrusiveRBTree<RBNode, uint64_t, BSTextureStreamer::TextureRequestAccess> TreeType;

bool target_141cb1530(RBNode** root, RBNode** curPtr, RBNode** parentPtr, RBNode* gp) {
    RBNode* uncle = gp->right;
    if (uncle && uncle->isRed()) {
        (*parentPtr)->setBlack();
        uncle->setBlack();
        RBNode* ggp = gp->parent();
        *parentPtr = ggp;
        if (!ggp) {
            return true;
        }
        *curPtr = gp;
        gp->setRed();
        return (*parentPtr)->isBlack();
    }

    RBNode* p = *parentPtr;
    RBNode* r = p->right;
    if (*curPtr == r) {
        RBNode* rl = r->left;
        RBNode* pParent = p->parent();
        r->left = p;
        p->setParent(r);
        p->right = rl;
        if (rl) {
            rl->setParent(p);
        }
        if (!pParent) {
            *root = r;
        } else if (pParent->left == p) {
            pParent->left = r;
        } else {
            pParent->right = r;
        }
        r->setParent(pParent);
        RBNode* oldCur = *curPtr;
        RBNode* oldPar = *parentPtr;
        *parentPtr = oldCur;
        *curPtr = oldPar;
    }

    (*parentPtr)->setBlack();
    gp->setRed();
    TreeType::Rotate<TreeType::RightLeft>(*root, gp);
    return true;
}
}   // namespace f4m_141cb1530

// @f4 0x141cb1660
namespace f4m_141cb1660 {
struct TaggedRBNode_141cb1660 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_141cb1660* left;
    TaggedRBNode_141cb1660* right;
    uint64_t entryField2;
    uint64_t entryField3;
    uint64_t entryField4;
    uintptr_t parentAndColor;

    TaggedRBNode_141cb1660* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141cb1660*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141cb1660* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

static inline void RotateInner(TaggedRBNode_141cb1660*& root, TaggedRBNode_141cb1660* node) {
    TaggedRBNode_141cb1660* y = node->left;
    TaggedRBNode_141cb1660* p = node->GetParent();
    TaggedRBNode_141cb1660* yl = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

static inline void RotateOuter(TaggedRBNode_141cb1660*& root, TaggedRBNode_141cb1660* node) {
    TaggedRBNode_141cb1660* y = node->right;
    TaggedRBNode_141cb1660* p = node->GetParent();
    TaggedRBNode_141cb1660* yr = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yr;
    if (yr != 0) {
        yr->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree insert fixup, right case)
bool FixupTaggedRBInsertRight_141cb1660(TaggedRBNode_141cb1660*& root, TaggedRBNode_141cb1660*& x, TaggedRBNode_141cb1660*& xParent, TaggedRBNode_141cb1660* grandParent) {
    TaggedRBNode_141cb1660* uncle = grandParent->left;
    if (uncle != 0 && uncle->IsRed()) {
        xParent->parentAndColor |= 1;
        uncle->parentAndColor |= 1;
        xParent = grandParent->GetParent();
        if (xParent == 0) {
            return true;
        }
        x = grandParent;
        grandParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        return (xParent->parentAndColor & 1) ? true : false;
    } else {
        if (x == xParent->left) {
            RotateInner(root, xParent);
            TaggedRBNode_141cb1660* tmp = xParent;
            xParent = x;
            x = tmp;
        }
        xParent->parentAndColor |= 1;
        grandParent->SetBlackMasked(false);
        RotateOuter(root, grandParent);
        return true;
    }
}
}   // namespace f4m_141cb1660

// @f4 0x141cb17b0
namespace f4m_141cb17b0 {
// src: PC_PDB_2019 0x141cb17b0

namespace BSTextureStreamer {
struct TextureRequest {
    uint8_t unk00[0x90];
    union {
        uint64_t parentAndColor;
        uint8_t colorBit : 1;
    };
    TextureRequest* left;
    TextureRequest* right;

    inline TextureRequest* parent() const {
        return (TextureRequest*)(parentAndColor & ~1ULL);
    }
    inline void setParent(TextureRequest* p) {
        parentAndColor = (parentAndColor & 1ULL) | (uint64_t)p;
    }
    inline bool isBlack() const {
        return colorBit;
    }
    inline bool isRed() const {
        return ((~(uint8_t)parentAndColor) & 1) != 0;
    }
    inline void setBlack() {
        parentAndColor |= 1ULL;
    }
    inline void setRed() {
        parentAndColor &= ~1ULL;
    }
};
struct TextureRequestAccess {};
}

template <class T, class K, class A>
class BSTIntrusiveRBTree {
public:
    struct RightLeft {};
    struct LeftRight {};
private:
    template <class Dir>
    static void Rotate(T*& root, T* node);
    friend bool target_141cb17b0(T** root, T** curPtr, T** parentPtr, T* gp);
};

typedef BSTextureStreamer::TextureRequest RBNode;
typedef BSTIntrusiveRBTree<RBNode, uint64_t, BSTextureStreamer::TextureRequestAccess> TreeType;

bool target_141cb17b0(RBNode** root, RBNode** curPtr, RBNode** parentPtr, RBNode* gp) {
    RBNode* uncle = gp->left;
    if (uncle && uncle->isRed()) {
        (*parentPtr)->setBlack();
        uncle->setBlack();
        RBNode* ggp = gp->parent();
        *parentPtr = ggp;
        if (!ggp) {
            return true;
        }
        *curPtr = gp;
        gp->setRed();
        return (*parentPtr)->isBlack();
    }

    RBNode* p = *parentPtr;
    RBNode* l = p->left;
    if (*curPtr == l) {
        RBNode* lr = l->right;
        RBNode* pParent = p->parent();
        l->right = p;
        p->setParent(l);
        p->left = lr;
        if (lr) {
            lr->setParent(p);
        }
        if (!pParent) {
            *root = l;
        } else if (pParent->right == p) {
            pParent->right = l;
        } else {
            pParent->left = l;
        }
        l->setParent(pParent);
        RBNode* oldCur = *curPtr;
        RBNode* oldPar = *parentPtr;
        *parentPtr = oldCur;
        *curPtr = oldPar;
    }

    (*parentPtr)->setBlack();
    gp->setRed();
    TreeType::Rotate<TreeType::LeftRight>(*root, gp);
    return true;
}
}   // namespace f4m_141cb17b0

// @f4 0x141cb18e0
namespace f4m_141cb18e0 {
struct TreeNode
{
    void* key;
    void* value;
    TreeNode* left;
    TreeNode* right;
    std::aligned_storage<0x18, 8>::type subtreeState;
    uintptr_t parentAndColor;

    TreeNode* Parent() const
    {
        return reinterpret_cast<TreeNode*>(parentAndColor & ~uintptr_t(1));
    }

    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uintptr_t>(parent);
    }
};

struct Tree
{
    TreeNode* root;
    void FUN_141cb18e0(TreeNode* node);
};

void Tree::FUN_141cb18e0(TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* parent = node->Parent();
    TreeNode* moved = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = moved;
    if (moved)
        moved->SetParent(node);

    if (!parent)
        root = pivot;
    else if (parent->left == node)
        parent->left = pivot;
    else
        parent->right = pivot;

    pivot->SetParent(parent);
}
}   // namespace f4m_141cb18e0

// @f4 0x141cb1950
namespace f4m_141cb1950 {
// Node of BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest, unsigned __int64,
// BSTextureStreamer::TextureRequestAccess>.  // src: PDB 1.10.155
struct TextureRequest
{
    char pad0[0x90];
    uint64_t uiParentAndBlack;  // parent pointer with the black flag in bit 0
    TextureRequest* pLeft;
    TextureRequest* pRight;
};

// Rotate a left-right step of an intrusive red-black tree.  // src: PDB 1.10.155
void FUN_141cb1950(TextureRequest** arpTreeRoot, uint64_t apNode)
{
    TextureRequest* node = (TextureRequest*)apNode;
    TextureRequest* pivot = node->pRight;
    uint64_t oldParentAndBlack = node->uiParentAndBlack;
    TextureRequest* innerLeft = pivot->pLeft;
    pivot->pLeft = node;
    node->uiParentAndBlack = (node->uiParentAndBlack & 1) | (uint64_t)pivot;
    uint64_t parent = oldParentAndBlack & 0xFFFFFFFFFFFFFFFEull;
    node->pRight = innerLeft;

    if (innerLeft != nullptr)
    {
        innerLeft->uiParentAndBlack = (innerLeft->uiParentAndBlack & 1) | apNode;
    }

    if (parent == 0)
    {
        *arpTreeRoot = pivot;
        pivot->uiParentAndBlack = (pivot->uiParentAndBlack & 1) | (oldParentAndBlack & 0xFFFFFFFFFFFFFFFEull);
    }
    else
    {
        TextureRequest* parentNode = (TextureRequest*)parent;
        if (parentNode->pLeft == node)
            parentNode->pLeft = pivot;
        else
            parentNode->pRight = pivot;
        pivot->uiParentAndBlack = (pivot->uiParentAndBlack & 1) | parent;
    }
}
}   // namespace f4m_141cb1950

// @f4 0x141cb19f0
namespace f4m_141cb19f0 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt38_141cb19f0(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[2]);
    const uintptr_t oldParentAndColor = node[7];
    const uintptr_t moved = pivot[3];
    pivot[3] = reinterpret_cast<uintptr_t>(node);
    node[7] = (node[7] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[2] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[7] = (child[7] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[3] == original) {
        parent[3] = replacement;
    } else {
        parent[2] = replacement;
    }
    pivot[7] = (pivot[7] & 1) | oldParent;
}
}   // namespace f4m_141cb19f0

// @f4 0x141cb1a60
namespace f4m_141cb1a60 {
struct RBNode {
    char unk0[0x90];
    unsigned long long parentColor;
    RBNode* right;
    RBNode* left;
};

void __fastcall fn_141cb1a60(RBNode** root, RBNode* x) {
    RBNode* y = x->right;
    unsigned long long pRaw = x->parentColor;
    RBNode* r = y->left;
    y->left = x;
    x->parentColor = (x->parentColor & 1ULL) | (unsigned long long)y;
    RBNode* p = (RBNode*)(pRaw & ~1ULL);
    x->right = r;
    if (r) {
        r->parentColor = (r->parentColor & 1ULL) | (unsigned long long)x;
    }
    if (!p) {
        *root = y;
    } else if (p->left == x) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->parentColor = (y->parentColor & 1ULL) | (unsigned long long)p;
}
}   // namespace f4m_141cb1a60

// @f4 0x141cb1b00
namespace f4m_141cb1b00 {
struct ResID_141cb1b00 {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;

    ResID_141cb1b00(const ResID_141cb1b00& o) : file(o.file), ext(o.ext), dir(o.dir) {}

    bool operator==(const ResID_141cb1b00& o) const {
        uint64_t a = (static_cast<uint64_t>(ext) << 32) | file;
        uint64_t b = (static_cast<uint64_t>(o.ext) << 32) | o.file;
        return (a == b) & (dir == o.dir);
    }
};

struct ScatterEntry_141cb1b00 {
    ResID_141cb1b00 key;
    uint32_t unk0c;
    ScatterEntry_141cb1b00* next;

    ScatterEntry_141cb1b00(const ResID_141cb1b00& newKey, ScatterEntry_141cb1b00* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_141cb1b00;
extern "C" ScatterEntry_141cb1b00* FUN_140d0f7b0(ScatterTable_141cb1b00* table, ScatterEntry_141cb1b00* entries);
extern "C" void FUN_141b10740(uint32_t* outHash, const void* key, uint32_t keySize, uint32_t seed);

struct ScatterTable_141cb1b00 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141cb1b00* sentinel;

    int32_t SetAtIfNotPresent(ScatterEntry_141cb1b00* entries, uint32_t hash, const ResID_141cb1b00* key, const ResID_141cb1b00* unusedVal);
};

// src: PC_PDB_2019 0x141cb1b00
int32_t ScatterTable_141cb1b00::SetAtIfNotPresent(ScatterEntry_141cb1b00* entries, uint32_t hash, const ResID_141cb1b00* key, const ResID_141cb1b00* unusedVal) {
    int32_t result = 0;
    if (entries) {
        ScatterEntry_141cb1b00* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141cb1b00(*key, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_141cb1b00* cur = entry;
            do {
                if (cur->key == *key) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141cb1b00* freeEntry = FUN_140d0f7b0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10740(&existingHash, &entry->key, sizeof(ResID_141cb1b00), 0);
                    ScatterEntry_141cb1b00* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141cb1b00(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141cb1b00), entry, sizeof(ScatterEntry_141cb1b00));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141cb1b00(*key, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141cb1b00

// @f4 0x141cb1ca0
namespace f4m_141cb1ca0 {
struct Table_141cb1ca0
{
    char pad[0x20];
    void* entries;          // 0x20
};

void FUN_141b10740(uint32_t* outHash, const void* key, uint32_t seed, uint32_t size);
void FUN_140d10740(Table_141cb1ca0* self);
int FUN_141cb1b00(Table_141cb1ca0* self, void* entries, uint32_t hash, const void* key, void* a, void* b);

bool FUN_141cb1ca0(Table_141cb1ca0* self, const void* key, void* a, void* b)
{
    uint32_t hash;
    FUN_141b10740(&hash, key, 12, 0);
    uint32_t h = hash;
    int result = FUN_141cb1b00(self, self->entries, h, key, a, b);
    while (result == 0)
    {
        FUN_140d10740(self);
        result = FUN_141cb1b00(self, self->entries, h, key, a, b);
    }
    return result == 1;
}
}   // namespace f4m_141cb1ca0

// @f4 0x141cb1d80
namespace f4m_141cb1d80 {
// src: reasoned name
struct Owner;

// A 0x1000-byte block whose last dword holds flags.  src: reasoned name
struct Block {
    char unknown000[0xffc];
    uint32_t flags;
};

bool FUN_141b59db0(Owner* owner, Block** block, void** cursor, uint32_t* isNew);

// The walk position.  src: reasoned name
struct WalkState141cb1d80 {
    Block* block;
    void* cursor;
    WalkState141cb1d80() : block(0) {}
};

// Walks an owner's blocks.  src: reasoned name
struct BlockWalker141cb1d80 {
    Owner* owner;
    WalkState141cb1d80 state;
    uint32_t index;
    uint32_t count;

    BlockWalker141cb1d80(Owner* owner);
};

BlockWalker141cb1d80::BlockWalker141cb1d80(Owner* owner)
    : owner(owner), index(0), count(0)
{
    state.cursor = 0;
    Block* first = 0;
    uint32_t isNew = 0;
    bool found = FUN_141b59db0(this->owner, &first, &state.cursor, &isNew);
    state.block = first;
    if (isNew)
        first->flags = 0x80000000;
    count += found;
}
}   // namespace f4m_141cb1d80

// @f4 0x141cb1df0
namespace f4m_141cb1df0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_141cb1df0(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141cb1df0

// @f4 0x141cb1ed0
namespace f4m_141cb1ed0 {
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern "C" void FUN_141b10d00(BSTArrayBase*);
class ArrayAllocatorConstructor:public BSTArrayHeapAllocator {public:ArrayAllocatorConstructor(){FUN_141b10fd0(this);}};
class ArrayBaseConstructor:public BSTArrayBase {public:ArrayBaseConstructor(){FUN_141b10d00(this);}};
template<class T,class Allocator>class BSTArray:public ArrayAllocatorConstructor,public ArrayBaseConstructor {};
class BSTSmartPointerIntrusiveRefCount;
template<class T,class RefPolicy>class BSTSmartPointer {public:T* pPtr;};
namespace BSResource {
 class Stream;
 struct FileID {unsigned int uiFile,uiExt;FileID():uiFile(0),uiExt(0){}};
 struct ID:FileID {unsigned int uiDir;ID():uiDir(0){}};
}
class BSReadWriteLock {
public:unsigned int uiWriterThread;
 // bscore/bsreadwritelock.h:33 PC_PDB_2019 measured volatile lock word.
 volatile unsigned int uiLock;
 BSReadWriteLock();
};
struct BSTSmallIndexScatterTableUtil {};
extern unsigned int DAT_143845978[2];
template<class T,class Access>struct BSTSmallIndexScatterTableTraits {typedef Access AccessType;};
template<class Traits>class BSTSmallIndexScatterTable:public BSTSmallIndexScatterTableUtil,public Traits::AccessType {
public:unsigned int* pTableA;unsigned int uiSize,uiMask,uiAvail,uiLastFree;
 BSTSmallIndexScatterTable():pTableA(DAT_143845978),uiSize(2),uiMask(1),uiAvail(0),uiLastFree(0){}
};
namespace BSBTreeFile {
 class MemoryPager {public:unsigned int uiPageSize;bool AcquireRoot(void*&,unsigned __int64&,unsigned int&);};
 template<class Key,unsigned int PageSize>struct PageBasics {
  static unsigned int& Header(void* page){return static_cast<unsigned int*>(page)[PageSize/sizeof(unsigned int)-1];}
 };
 template<class Desc,class Key,unsigned int PageSize>struct PGFSEDL:PageBasics<Key,PageSize> {};
 template<class Pager,class Policy,unsigned int CacheSize>class BPTree:public Policy {
 public:
  class PagePtr {public:union{void* pV;};PagePtr():pV(0){}};
  Pager* pFPol;PagePtr pRoot;unsigned __int64 uiRootPageIndex;unsigned int uiActive,uiDepth;
  BPTree(Pager* pager):pFPol(pager),uiRootPageIndex(0),uiActive(0),uiDepth(0){
   void* root=0;unsigned int created=0;
   bool acquired=pFPol->AcquireRoot(root,uiRootPageIndex,created);
   pRoot.pV=root;
   if(created)Policy::Header(root)=0x80000000u;
   uiDepth+=acquired;
  }
 };
}
namespace BSTextureStreamer {class Pager:public BSBTreeFile::MemoryPager {};template<class T>struct NativeDesc;}
namespace BSGraphics {struct TextureHeader;}
namespace BSTextureIndex {
 template<class Pager,class Header>class Index {
 public:
  struct NameIDAccess {};
  BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID*,NameIDAccess> > NameTable;
  BSTArray<BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator> DataFileA;
  BSResource::ID DataFileNameIDA[256];
  BSBTreeFile::BPTree<Pager,BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<Header>,BSResource::ID,4096>,16> Tr;
  BSReadWriteLock RWLock;
  Index(Pager* apPager);
 };
}
// src: PC_PDB_2019 0x141cb1ed0
template<>BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>::Index(BSTextureStreamer::Pager* apPager):Tr(apPager){}
static_assert(sizeof(BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>)==3168,"Index layout");
}   // namespace f4m_141cb1ed0

// @f4 0x141cb1fb0
namespace f4m_141cb1fb0 {
// BSFixedString copy constructor.  // src: PDB 1.10.155
void FUN_141b41d70(BSFixedString* dst, const BSFixedString* src);

namespace BSResource
{
    struct FileID
    {
        uint32_t uiFile;
        uint32_t uiExt;
    };

    struct ID : FileID
    {
        uint32_t uiDir;
    };
}

namespace BSGraphics
{
    struct TextureHeader
    {
        uint64_t ui64;
    };
}

namespace BSTextureStreamer
{
    struct TextureDescHeader
    {
        BSResource::ID ID;
        uint8_t ucDataFileIndex;
        uint8_t ucChunkCount;
        uint16_t usChunkOffset;
    };

    struct ChunkDesc
    {
        uint64_t uiDataFileOffset;
        uint32_t uiSize;
        uint32_t uiUncompressedSize;
        uint16_t usMipFirst;
        uint16_t usMipLast;
        uint32_t uiPadding;

        ChunkDesc()
            : uiDataFileOffset(0),
              uiSize(0),
              uiUncompressedSize(0),
              usMipFirst(0),
              usMipLast(0)
        {
        }

        ChunkDesc& operator=(const ChunkDesc& rhs)
        {
            uiDataFileOffset = rhs.uiDataFileOffset;
            uiSize = rhs.uiSize;
            uiUncompressedSize = rhs.uiUncompressedSize;
            usMipFirst = rhs.usMipFirst;
            usMipLast = rhs.usMipLast;
            return *this;
        }
    };

    template <class T>
    struct NativeDesc : TextureDescHeader
    {
        T Info;
        ChunkDesc ChunkA[4];
        BSFixedString StreamName;
    };
}

// BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>::NativeDesc<BSGraphics::TextureHeader>  // src: PDB 1.10.155
BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>* FUN_141cb1fb0(
    BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>* self,
    const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>* arRhs)
{
    self->ID.uiFile = arRhs->ID.uiFile;
    self->ID.uiExt = arRhs->ID.uiExt;
    self->ID.uiDir = arRhs->ID.uiDir;
    self->ucDataFileIndex = arRhs->ucDataFileIndex;
    self->ucChunkCount = arRhs->ucChunkCount;
    self->usChunkOffset = arRhs->usChunkOffset;
    self->Info = arRhs->Info;
    for (int i = 0; i < 4; ++i)
    {
        self->ChunkA[i].uiDataFileOffset = 0;
        self->ChunkA[i].uiSize = 0;
        self->ChunkA[i].uiUncompressedSize = 0;
        self->ChunkA[i].usMipFirst = 0;
        self->ChunkA[i].usMipLast = 0;
    }
    FUN_141b41d70(&self->StreamName, &arRhs->StreamName);

    BSTextureStreamer::ChunkDesc* dstChunks =
        (BSTextureStreamer::ChunkDesc*)((char*)self + self->usChunkOffset);
    const BSTextureStreamer::ChunkDesc* srcChunks =
        (const BSTextureStreamer::ChunkDesc*)((const char*)arRhs + arRhs->usChunkOffset);

    uint32_t chunkCount = arRhs->ucChunkCount;
    if (chunkCount != 0)
    {
        size_t count = chunkCount;
        do
        {
            *dstChunks++ = *srcChunks++;
        } while (--count);
    }

    return self;
}
}   // namespace f4m_141cb1fb0
