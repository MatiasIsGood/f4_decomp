// src/f4staging/f4blk_140430000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"

// @f4 0x140430d30
namespace f4m_140430d30 {
class NiAVObject;
class NiNode;
class BSGeometry;

// Skin instance holding the bone pointers referenced by a skinned geometry.  // src: PC_PDB_2019
namespace BSSkin
{
    class Instance : public NiRefObject
    {
    public:
        BSTArray<NiAVObject*, BSTArrayHeapAllocator> m_kBones;   // 0x10
    };
}

// Intrusive reference-counting pointer for NiRefObject derivatives.  // src: CommonLibF4
template <class T>
class NiPointer
{
public:
    NiPointer(T *apObject = NULL) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer &arOther) : m_pObject(arOther.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }

    T *m_pObject;
};

// Child array stored inside NiNode; m_usSize counts active slots.  // src: PC_PDB_2019
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T *m_pBase;                   // 0x08
    unsigned short m_usMaxSize;   // 0x10
    unsigned short m_usSize;      // 0x12
    unsigned short m_usESize;     // 0x14
    unsigned short m_usGrowBy;    // 0x16
};

// Scene graph base object; virtual type queries sit at fixed vtable slots.  // src: CommonLibF4
class NiAVObject : public NiRefObject
{
public:
    virtual const void *GetRTTI() const;      // 0x10
    virtual void vfunc03();                   // 0x18
    virtual NiNode *IsNode();                 // 0x20
    virtual void *IsSwitchNode();             // 0x28
    virtual void *IsFadeNode();               // 0x30
    virtual void *IsMultiBoundNode();         // 0x38
    virtual BSGeometry *IsGeometry();         // 0x40

    virtual void vfunc09(); virtual void vfunc10(); virtual void vfunc11(); virtual void vfunc12();
    virtual void vfunc13(); virtual void vfunc14(); virtual void vfunc15(); virtual void vfunc16();
    virtual void vfunc17(); virtual void vfunc18();
    virtual void vfunc19(); virtual void vfunc20(); virtual void vfunc21(); virtual void vfunc22();
    virtual void vfunc23(); virtual void vfunc24(); virtual void vfunc25(); virtual void vfunc26();
    virtual void vfunc27(); virtual void vfunc28(); virtual void vfunc29(); virtual void vfunc30();
    virtual void vfunc31(); virtual void vfunc32(); virtual void vfunc33(); virtual void vfunc34();
    virtual void vfunc35(); virtual void vfunc36(); virtual void vfunc37(); virtual void vfunc38();
    virtual void vfunc39(); virtual void vfunc40(); virtual void vfunc41(); virtual void vfunc42();
    virtual void vfunc43(); virtual void vfunc44(); virtual void vfunc45(); virtual void vfunc46();
    virtual void vfunc47(); virtual void vfunc48(); virtual void vfunc49(); virtual void vfunc50();
    virtual void vfunc51(); virtual void vfunc52(); virtual void vfunc53(); virtual void vfunc54();
    virtual void vfunc55(); virtual void vfunc56(); virtual void vfunc57();

    unsigned char pad_0010[0x110];            // 0x10 .. 0x120
};

// Scene graph node holding its children array and attach/detach virtuals.  // src: PC_PDB_2019
class NiNode : public NiAVObject
{
public:
    virtual void AttachChild(NiAVObject *apChild, bool abFirstAvail);   // 0x1d0
    virtual void vfunc59(); virtual void vfunc60(); virtual void vfunc61();
    virtual void vfunc62();
    virtual void DetachChildAt(uint32_t auiIndex);                      // 0x1f8

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

// Renderable geometry carrying a skin instance.  // src: PC_PDB_2019
class BSGeometry : public NiAVObject
{
public:
    unsigned char pad_0120[0x20];                 // 0x120 .. 0x140
    NiPointer<BSSkin::Instance> spSkinInstance;   // 0x140
};

// Begin and end pointers of a BSTArray; both return NULL when empty.  // src: F4SE
template <class T>
inline T **ListBegin(BSTArray<T *, BSTArrayHeapAllocator> &arList)
{
    if (arList.size == 0)
        return NULL;
    return static_cast<T **>(arList.data);
}

template <class T>
inline T **ListEnd(BSTArray<T *, BSTArrayHeapAllocator> &arList)
{
    if (arList.size == 0)
        return NULL;
    return static_cast<T **>(arList.data) + arList.size;
}

// World object reference declaring virtual slot 154.  // src: PC_PDB_2019
class TESObjectREFR
{
protected:
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& arNodeToTest);
};

// Moves skinned children after the bone nodes they depend on, returning false if
// any child had to be reordered.
// src: PC_PDB_2019 0x140430d30
bool TESObjectREFR::CheckAndFixSkinAndBoneOrder(NiNode& arNodeToTest)
{
    bool bRet = false;   // Q14: single return local allocates rdx for the early-break DeleteThis vtable load
    bool bwarn = false;
    const uint32_t size = arNodeToTest.m_kChildren.m_usSize;
    for (uint32_t ichild = 0; ichild < size; ++ichild)
    {
        NiPointer<NiAVObject> child = arNodeToTest.m_kChildren.m_pBase[ichild];
        if (!child)
            continue;

        // Q14: local capture lambda keeps ichild and bwarn in the caller home slots
        auto moveToEnd = [&](NiAVObject* obj)
        {
            arNodeToTest.DetachChildAt(ichild);
            arNodeToTest.AttachChild(obj, false);
            bwarn = true;
        };

        if (child->IsGeometry() && child->IsGeometry()->spSkinInstance)
            moveToEnd(child);
        else if (child->IsNode())
        {
            NiNode* node = child->IsNode();
            if (node->m_kChildren.m_usSize > 0)
            {
                NiAVObject* first = node->m_kChildren.m_pBase[0];
                if (first && first->IsGeometry())
                {
                    BSSkin::Instance* skin = first->IsGeometry()->spSkinInstance;
                    if (skin)
                    {
                        NiAVObject** it = ListBegin(skin->m_kBones);
                        NiAVObject** end = ListEnd(skin->m_kBones);
                        for (; it != end; ++it)
                        {
                            if (*it && *it != child)
                            {
                                moveToEnd(child);
                                break;
                            }
                        }
                    }
                    continue;
                }
            }
            break;   // Q14: single break merges the early-exit child destructor into one block
        }
    }
    if (!bwarn)
        bRet = true;
    return bRet;
}
}   // namespace f4m_140430d30
