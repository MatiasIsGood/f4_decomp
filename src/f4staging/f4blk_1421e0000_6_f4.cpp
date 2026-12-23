// src/f4staging/f4blk_1421e0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421e64a0
namespace f4m_1421e64a0 {
namespace Scaleform {
namespace Render {
class ContextImpl {
public:
    class Entry {
    public:
        void AddRef() { ++RefCount; }
        void Release() {
            if (--RefCount == 0)
                destroyHelper();
        }
    protected:
        void destroyHelper();
    public:
        void* pNext;
        size_t RefCount;   // 08
    };
};
class TreeNode : public ContextImpl::Entry {
public:
    float GetRendererFloat() const;
};
}
template <class C>
class Ptr {
public:
    Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
    ~Ptr() { if (pObject) pObject->Release(); }
    C* operator->() const { return pObject; }
    C* pObject;
};
namespace GFx {
class DisplayObjectBase {
public:
    Render::TreeNode* GetRenderNode() const;
    float GetRendererFloat();
};
}
}

// src: PC_PDB_2019 0x1421e64a0
float Scaleform::GFx::DisplayObjectBase::GetRendererFloat() {
    Ptr<Render::TreeNode> node = GetRenderNode();
    return node->GetRendererFloat();
}
}   // namespace f4m_1421e64a0
