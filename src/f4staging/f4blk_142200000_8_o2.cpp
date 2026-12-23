// src/f4staging/f4blk_142200000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142208020
namespace f4m_142208020 {
namespace Scaleform {
    namespace Alg {
        template <typename T>
        inline void Swap(T& a, T& b) {
            T t = a;
            a = b;
            b = t;
        }
    }

    namespace Render {
        class TreeContainer;

        class TreeNode {
        public:
            char pad_00[0x20];
            TreeContainer* pParent;

            TreeContainer* GetParent() const { return pParent; }
        };

        class TreeContainer : public TreeNode {
        public:
            void Remove(unsigned __int64 index, unsigned __int64 count);
            bool Insert(unsigned __int64 index, TreeNode* node);
        };
    }

    namespace GFx {
        class DisplayObjectBase {
        public:
            char pad_00[104];
            unsigned short ClipDepth;
            unsigned short Flags;

            bool HasIndirectTransform() const {
                return (Flags & 0x8000) != 0;
            }

            Render::TreeNode* GetRenderNode() const;
        };

        class DisplayList {
        public:
            struct DisplayEntry {
                DisplayObjectBase* pCharacter;
                unsigned int Depth;
                unsigned int ClipDepth;
            };

            struct DisplayObjectArrayType {
                DisplayEntry* Data;
                unsigned __int64 Size;
                unsigned __int64 Policy;

                DisplayEntry& operator[](unsigned __int64 idx) {
                    return Data[idx];
                }
            };

            DisplayObjectArrayType DisplayObjectArray;

        private:
            void RemoveFromRenderTree(DisplayObjectBase* owner, unsigned __int64 index);
            void InsertIntoRenderTree(DisplayObjectBase* owner, unsigned __int64 index);

            // src: PC_PDB_2019 0x142208020
            bool SwapRenderTreeNodes(DisplayObjectBase* owner, unsigned __int64 index1, unsigned __int64 index2);
        };
    }
}

bool Scaleform::GFx::DisplayList::SwapRenderTreeNodes(
    DisplayObjectBase* owner,
    unsigned __int64 index1,
    unsigned __int64 index2)
{
    DisplayEntry& entry1 = DisplayObjectArray[index1];
    DisplayEntry& entry2 = DisplayObjectArray[index2];

    if (entry1.pCharacter->HasIndirectTransform() || entry2.pCharacter->HasIndirectTransform())
        return false;

    Render::TreeNode* node1 = entry1.pCharacter->GetRenderNode();
    unsigned __int64 idx1 = (entry1.ClipDepth != (unsigned int)-1) ? entry1.ClipDepth : entry1.Depth;
    Render::TreeContainer* parent1 = node1->GetParent();

    Render::TreeNode* node2 = entry2.pCharacter->GetRenderNode();
    unsigned __int64 idx2 = (entry2.ClipDepth != (unsigned int)-1) ? entry2.ClipDepth : entry2.Depth;
    Render::TreeContainer* parent2 = node2->GetParent();

    if (entry1.pCharacter->ClipDepth != 0 || entry2.pCharacter->ClipDepth != 0)
    {
        Alg::Swap(entry1.Depth, entry2.Depth);
        Alg::Swap(entry1.ClipDepth, entry2.ClipDepth);
        RemoveFromRenderTree(owner, index1);
        RemoveFromRenderTree(owner, index2);
        InsertIntoRenderTree(owner, index1);
        InsertIntoRenderTree(owner, index2);
    }
    else
    {
        if (parent1 == parent2)
        {
            if (idx1 < idx2)
            {
                parent1->Remove(idx1, 1);
                parent2->Remove(idx2 - 1, 1);
                parent1->Insert(idx1, node2);
                parent2->Insert(idx2, node1);
            }
            else
            {
                parent2->Remove(idx2, 1);
                parent1->Remove(idx1 - 1, 1);
                parent2->Insert(idx2, node1);
                parent1->Insert(idx1, node2);
            }
        }
        else
        {
            parent1->Remove(idx1, 1);
            parent2->Remove(idx2, 1);
            parent1->Insert(idx1, node2);
            parent2->Insert(idx2, node1);
        }

        Alg::Swap(entry1.Depth, entry2.Depth);
        Alg::Swap(entry1.ClipDepth, entry2.ClipDepth);
    }

    return true;
}
}   // namespace f4m_142208020

// @f4 0x1422085c0
namespace f4m_1422085c0 {
// src: PC_PDB_2019 0x1422085c0
// Scaleform::GFx::DisplayList::UnloadMarkedObjects

namespace Scaleform
{
namespace GFx
{

class DisplayObjectBase
{
public:
    unsigned char pad_00[0x6A];   // +0x00
    unsigned short Flags;         // +0x6A
};

struct DisplayEntry
{
    void* pObject;                // +0x00
    unsigned __int64 uiUnused;    // +0x08
};

class DisplayList
{
public:
    DisplayEntry* pData;             // +0x00
    unsigned __int64 uiSize;         // +0x08
    unsigned char pad_10[0x08];      // +0x10
    void* pDepthToIndexMap;          // +0x18
    DisplayObjectBase* pCachedChar;  // +0x20
    unsigned short ModId;            // +0x28
    unsigned char Flags;             // +0x2A

    bool FUN_142208440(DisplayObjectBase* pOwner, unsigned __int64 auiIndex);
    void UnloadMarkedObjects(DisplayObjectBase* owner);
};

void DisplayList::UnloadMarkedObjects(DisplayObjectBase* owner)
{
    pCachedChar = 0;

    for (unsigned __int64 i = 0; i < uiSize; ++i)
    {
        DisplayObjectBase* pchar = (DisplayObjectBase*)pData[i].pObject;
        bool bMarked = (pchar->Flags >> 6) & 1;
        if (bMarked)
        {
            unsigned short* pFlags = &pchar->Flags;
            *pFlags &= 0xFFBF;
            if (FUN_142208440(owner, i))
                --i;
        }
    }

    ++ModId;
    pCachedChar = 0;
}

}
}
}   // namespace f4m_1422085c0

// @f4 0x142208720
namespace f4m_142208720 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_142208720(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        FUN_14210ebf0(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_142208720

// @f4 0x142208760
namespace f4m_142208760 {
struct Base;
struct Member;

// A 4-byte handle with a user copy, so it is passed by address.  src: reasoned name
struct Handle {
    uint32_t value;
    Handle(const Handle& other) : value(other.value) {}
};

void FUN_142203d50(Base* base, void* a, void* b, void* c, Handle handle) throw();
void FUN_142205070(Member* member) throw();

// src: reasoned name
extern void* DAT_142ecaf30[];
extern void* DAT_142ecb310[];

// src: reasoned name
struct Base {
    void** vtable;
    char unknown008[0x10];
    void** vtable2;
    char unknown020[0x4a];
    uint16_t flags;
    char unknown06c[0xd8 - 0x6c];
    Base(void* a, void* b, void* c, Handle handle) { FUN_142203d50(this, a, b, c, handle); }
};

// src: reasoned name
struct Head : Base {
    Head(void* a, void* b, void* c, const Handle& handle) : Base(a, b, c, handle)
    {
        vtable = DAT_142ecaf30;
        vtable2 = DAT_142ecb310;
    }
};

// src: reasoned name
struct Member {
    char unknown000[0x30];
    Member() { FUN_142205070(this); }
};

// src: reasoned name
struct Object : Head {
    Member member;
    void* unknown108;

    Object(void* a, void* b, void* c, const Handle& handle);
};

Object::Object(void* a, void* b, void* c, const Handle& handle)
    : Head(a, b, c, handle), unknown108(0)
{
    flags |= 0x200;
}
}   // namespace f4m_142208760

// @f4 0x1422087f0
namespace f4m_1422087f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
void FUN_142205110(Object*);

void FUN_1422087f0(Object* apArg1)
{
    void* value2 = apArg1->m18;
    if (apArg1->m18 != 0)
    {
        void* value = apArg1->m18;
        DAT_146577eb0->vf12(apArg1->m18->m0);
        DAT_146577eb0->vf12(value);
        value2 = value;
    }
    FUN_142205110(apArg1);
}
}   // namespace f4m_1422087f0

// @f4 0x142208840
namespace f4m_142208840 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t DAT_142ecaf30[];
extern uint8_t DAT_142ecb310[];
extern int64_t * DAT_146577eb0;
extern void FUN_1421e84a0(uint64_t);
extern void FUN_142203e10(uint64_t);
extern void FUN_142205110(uint64_t);
extern void FUN_1422054c0(uint64_t, uint64_t);

void FUN_142208840(uint64_t *argument1)
{
  int *value1;
  int64_t value2;
  uint64_t *value3;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142ecaf30);
  argument1[3] = reinterpret_cast<uint64_t>(DAT_142ecb310);
  if (argument1[0x21] != 0) {
    value1 = (int *)(argument1[0x21] + 0x18);
    *value1 = *value1 + -1;
    value2 = argument1[0x21];
    if (*(int *)(value2 + 0x18) == 0) {
      *(uint64_t *)(*(int64_t *)(value2 + 8) + 0x10) = *(uint64_t *)(value2 + 0x10);
      *(uint64_t *)(*(int64_t *)(value2 + 0x10) + 8) = *(uint64_t *)(value2 + 8);
      value3 = (uint64_t *)argument1[0x21];
      if (value3 != (uint64_t *)0x0) {
        ((Callback2V)(*(uint64_t *)*value3))((uint64_t)(value3), (uint64_t)(1));
      }
    }
  }
  FUN_1422054c0((uint64_t)(argument1 + 0x1b), (uint64_t)(argument1));
  FUN_1421e84a0((uint64_t)(argument1));
  value3 = (uint64_t *)argument1[0x1e];
  if (value3 != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(*value3));
    ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value3));
  }
  FUN_142205110((uint64_t)(argument1 + 0x1b));
  FUN_142203e10((uint64_t)(argument1));
  return;
}
}   // namespace f4m_142208840

// @f4 0x142208940
namespace f4m_142208940 {
namespace Scaleform {
class RefCountVImpl { public: virtual ~RefCountVImpl(); void FUN_14210ec90(); /* Release */ };
template <class C>
class Ptr {
public:
    const Ptr<C>& operator=(C& robj) {
        if (pObject)
            pObject->FUN_14210ec90();
        pObject = &robj;
        return *this;
    }
    C* pObject;
};
namespace GFx { class FontManager : public RefCountVImpl {}; }
}

using namespace Scaleform;

// src: PC_PDB_2019 0x142208940
template const Ptr<GFx::FontManager>& Ptr<GFx::FontManager>::operator=(GFx::FontManager& robj);
}   // namespace f4m_142208940

// @f4 0x1422089d0
namespace f4m_1422089d0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct Object2
{
    void* m0; // +0x0
};

extern Object* DAT_146577eb0;

void* FUN_1422089d0(Object2* apArg1, int apArg2)
{
    DAT_146577eb0->vf12(apArg1->m0);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422089d0

// @f4 0x142208a20
namespace f4m_142208a20 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_142208840(void*, int);

void* FUN_142208a20(void* apArg1, int apArg2)
{
    FUN_142208840(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142208a20

// @f4 0x142208bd0
namespace f4m_142208bd0 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class Allocator, class Policy>
class ArrayDataBase {
public:
    void Reserve(void const* poldAddr, uint64_t newCapacity);
};

template <class T, int SID, class Policy>
class Array : public ArrayDataBase<T, AllocatorGH<T, SID>, Policy> {
public:
    T*       pData;
    uint64_t Size;
    uint64_t Capacity;
};

namespace Render {

template <class T>
class Point {
public:
    T x;
    T y;
};

template <class T>
class Matrix2x4 {
public:
    void TransformByInverse(Point<T>* pout, Point<T> const& pt) const;

    float M[2][4];
};

}

namespace GFx {

class DisplayObjectBase;

struct DisplayListEntry {
    DisplayObjectBase* pObject;
    uint64_t           Unused08;
};

class DisplayObjectBase {
public:
    virtual void UnusedV00();
    virtual void UnusedV01();
    virtual Render::Matrix2x4<float>* GetMatrix();
    virtual void UnusedA03();
    virtual void UnusedA04();
    virtual void UnusedA05();
    virtual void UnusedA06();
    virtual void UnusedA07();
    virtual void UnusedA08();
    virtual void UnusedA09();
    virtual void UnusedA10();
    virtual void UnusedA11();
    virtual void UnusedA12();
    virtual void UnusedA13();
    virtual void UnusedA14();
    virtual void UnusedA15();
    virtual void UnusedA16();
    virtual void UnusedA17();
    virtual void UnusedA18();
    virtual void UnusedA19();
    virtual void UnusedA20();
    virtual void UnusedA21();
    virtual void UnusedA22();
    virtual void UnusedA23();
    virtual void UnusedA24();
    virtual void UnusedA25();
    virtual void UnusedA26();
    virtual void UnusedA27();
    virtual void UnusedA28();
    virtual void UnusedA29();
    virtual void UnusedA30();
    virtual void UnusedA31();
    virtual void UnusedA32();
    virtual void UnusedA33();
    virtual void UnusedA34();
    virtual void UnusedA35();
    virtual void UnusedA36();
    virtual void UnusedA37();
    virtual void UnusedA38();
    virtual void UnusedA39();
    virtual void UnusedA40();
    virtual void UnusedA41();
    virtual void UnusedA42();
    virtual void UnusedA43();
    virtual void UnusedA44();
    virtual void UnusedA45();
    virtual void UnusedA46();
    virtual void UnusedA47();
    virtual void UnusedA48();
    virtual void UnusedA49();
    virtual void UnusedA50();
    virtual void UnusedA51();
    virtual void UnusedA52();
    virtual void UnusedA53();
    virtual void UnusedA54();
    virtual void UnusedA55();
    virtual void UnusedA56();
    virtual void UnusedA57();
    virtual void UnusedA58();
    virtual void UnusedA59();
    virtual void UnusedA60();
    virtual void UnusedA61();
    virtual void UnusedA62();
    virtual unsigned char HitTest(Render::Point<float>* ppt, bool testShape);

    uint8_t  UnusedData08[0x24];
    int32_t  Depth;
    uint8_t  UnusedData30[0x38];
    uint16_t Mask;
};

class DisplayList {
public:
    DisplayListEntry* pEntry;
    uint64_t          Size;
    uint64_t          Capacity;
    uint8_t           Unused18[0x18];
};

class DisplayObjContainer {
public:
    // src: PC_PDB_2019 0x142208bd0
    void CalcDisplayListHitTestMaskArray(Array<unsigned char, 2, ArrayDefaultPolicy>* phitTest,
                                         Render::Point<float> const& pt, bool testShape) const;

    uint8_t     Unused00[0xd8];
    DisplayList mDisplayList;
    void*       pRootNode;
};

}
}

// src: PC_PDB_2019 0x142208bd0
void Scaleform::GFx::DisplayObjContainer::CalcDisplayListHitTestMaskArray(
        Scaleform::Array<unsigned char, 2, Scaleform::ArrayDefaultPolicy>* phitTest,
        Scaleform::Render::Point<float> const& pt, bool testShape) const
{
    uint64_t n = mDisplayList.Size;
    uint64_t i = 0;

    if (!n)
        return;

    do
    {
        DisplayObjectBase* m = mDisplayList.pEntry[i].pObject;
        if (m->Mask > 0)
        {
            if (!phitTest->Size)
            {
                if (n > phitTest->Capacity)
                    phitTest->Reserve(phitTest, n + (n >> 2));
                uint64_t* psz = &phitTest->Size;
                *psz = n;
                memset(phitTest->pData, 1, *psz);
            }
            Render::Matrix2x4<float>  mtx;
            Render::Matrix2x4<float>* __restrict pmat = m->GetMatrix();
            mtx.M[0][0] = pmat->M[0][0];
            mtx.M[0][1] = pmat->M[0][1];
            mtx.M[0][2] = pmat->M[0][2];
            mtx.M[0][3] = pmat->M[0][3];
            mtx.M[1][0] = pmat->M[1][0];
            mtx.M[1][1] = pmat->M[1][1];
            mtx.M[1][2] = pmat->M[1][2];
            mtx.M[1][3] = pmat->M[1][3];

            Render::Point<float> ptLocal;
            mtx.TransformByInverse(&ptLocal, pt);

            unsigned char* phitData = phitTest->pData;
            unsigned char* pslot = phitData + i;
            *pslot = m->HitTest(&ptLocal, true);

            uint64_t j;
            for (j = i + 1; j < n; ++j)
            {
                DisplayObjectBase* p = mDisplayList.pEntry[j].pObject;
                if (p && p->Depth > (int)m->Mask)
                    break;
                phitTest->pData[j] = phitTest->pData[i];
            }
            i = j - 1;
        }
        ++i;
    } while (i < n);
}
}   // namespace f4m_142208bd0

// @f4 0x142208d80
namespace f4m_142208d80 {
void FUN_14210ebf0(void* value);

struct ReferenceHolder
{
    void* unknown000;
};

void FUN_142208d80(ReferenceHolder* object, ReferenceHolder* source)
{
    if (object == NULL)
        return;
    void* value = source->unknown000;
    if (value != NULL)
        FUN_14210ebf0(value);
    object->unknown000 = source->unknown000;
}
}   // namespace f4m_142208d80

// @f4 0x142208dc0
namespace f4m_142208dc0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObjContainer.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142208dc0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class   WeakPtrProxy;
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy*   pWeakProxy;
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace GFx {
class InteractiveObject;
}}
namespace Scaleform { namespace Render {
class FilterSet;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjContainer;
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
protected:
    enum FlagMasks
    {
        Mask_Scale9GridExists   = 0x01,
        Mask_TopmostLevel       = 0x02,
        Mask_HitTestNegative    = 0x04,
        Mask_HitTestPositive    = 0x08,
        Mask_HitTest            = Mask_HitTestNegative | Mask_HitTestPositive,
        Mask_Unloaded           = 0x10,
        Mask_JustLoaded         = 0x20,
        Mask_MarkedForRemove    = 0x40,
        Mask_InteractiveObject  = 0x80,
        Mask_ScriptableObject   = 0x100,
        Mask_DisplayObjContainer= 0x200,
        Mask_Sprite             = 0x400,
        Mask_MovieClip          = 0x800,
        Mask_Unloading          = 0x1000,
        Mask_Loaded             = 0x2000,
        Mask_Visible            = 0x4000,
        Mask_IndirectTransform  = 0x8000
    };
public:
    InteractiveObject*      GetParent() const                   { return pParent; }
public:
    bool                        IsDisplayObjContainer() const
    {
        return (Flags & Mask_DisplayObjContainer) != 0;
    }
    DisplayObjContainer*        CharToDisplayObjContainer();
protected:
    ASMovieRootBase*        pASRoot;
    ResourceId              Id;
    int                     Depth;
    unsigned                CreateFrame;
    union
    {
        InteractiveObject*  pParent;
        DisplayObjectBase*  pParentChar;
    };
    mutable float           LastHitTestX;
    mutable Ptr<Render::TreeNode> pRenNode;
    GeomDataType*           pGeomData;
    PerspectiveDataType*    pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    UInt16                  ClipDepth;
    mutable UInt16          Flags;
};
class CharacterHandle : public NewOverrideBase<StatMV_MovieClip_Mem>
{
};
class DisplayObject : public DisplayObjectBase
{
protected:
    mutable Ptr<CharacterHandle>    pNameHandle;
    union
    {
        DisplayObject*              pMaskCharacter;
        DisplayObject*              pMaskOwner;
    };
    struct ScrollRectInfo : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    ScrollRectInfo*                 pScrollRect;
    UInt16                          Flags;
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
public:
    InteractiveObject*  pPlayNext;
    InteractiveObject*  pPlayPrev;
    union
    {
        InteractiveObject* pPlayNextOpt;
        InteractiveObject* pNextUnloaded;
    };
    InteractiveObject*  pPlayPrevOpt;
protected:
    Ptr<MovieDefImpl>               pDefImpl;
    UInt32      Flags;
    SInt16      TabIndex;
    UInt16      FocusGroupMask;
    UInt8       RollOverCnt;
public:
    void                    (__cdecl *pDisplayCallback)(void*);
    void*                   DisplayCallbackUserPtr;
};
}}
namespace Scaleform { namespace GFx {
class DisplayList : public NewOverrideBase<StatMV_MovieClip_Mem>
{
public:
    class DisplayEntry
    {
    private:
        DisplayObjectBase*          pCharacter;
    public:
        unsigned                    TreeIndex;
    public:
        DisplayObjectBase* GetDisplayObject() const
        {
            return pCharacter;
        }
    };
private:
    ArrayLH<DisplayEntry>  DisplayObjectArray;
public:
    UPInt           GetCount() const        { return DisplayObjectArray.GetSize(); }
    DisplayObjectBase*  GetDisplayObject(UPInt index) const  { return DisplayObjectArray[index].GetDisplayObject(); }
};
}}
namespace Scaleform { namespace GFx {
class DisplayObjContainer : public InteractiveObject
{
protected:
    DisplayList         mDisplayList;
public:
    bool                Contains(DisplayObjectBase* ch) const;
};
inline
DisplayObjContainer* DisplayObjectBase::CharToDisplayObjContainer()
{
    return IsDisplayObjContainer() ? static_cast<DisplayObjContainer*>(this) : 0;
}
}}
namespace Scaleform { namespace GFx {
bool DisplayObjContainer::Contains(DisplayObjectBase* ch) const
{
    if (this == ch)
        return true;
    if (ch && ch->GetParent() == this)
        return true;
    for (UPInt i = 0, n = mDisplayList.GetCount(); i < n; ++i)
    {
        DisplayObjectBase* pch = mDisplayList.GetDisplayObject(i);
        DisplayObjContainer* cont = pch->CharToDisplayObjContainer();
        if (cont && cont->Contains(ch))
            return true;
    }
    return false;
}
}}
}   // namespace f4m_142208dc0
