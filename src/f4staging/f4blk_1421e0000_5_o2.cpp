// src/f4staging/f4blk_1421e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <math.h>

// @f4 0x1421e5320
namespace f4m_1421e5320 {
// Scaleform string node, reference counted at 0x18. // src: PDB 1.10.155
struct ASStringNode {
    void* pData;        // 0x00
    void* pManager;     // 0x08
    void* pLink;        // 0x10
    int RefCount;       // 0x18
};

void __fastcall FUN_1421aca00(ASStringNode* pNode);  // ASStringNode::ReleaseNode // src: PDB 1.10.155

// Reference counted handle on a string node. // src: PDB 1.10.155
struct ASString {
    ASStringNode* pNode;  // 0x00
};

struct MovieImpl;

// Builds a fresh instance name into the string and returns it. // src: PDB 1.10.155
ASString* __fastcall FUN_1420ff370(MovieImpl* pMovieImpl, ASString* result);

// ActionScript side of the player; carries the movie it serves at 0x10. // src: PDB 1.10.155
struct ASMovieRootBase {
    void* __vftable;         // 0x00
    void* pUnk08;            // 0x08
    MovieImpl* pMovieImpl;   // 0x10
};

// Character base; pASRoot lives at 0x20. // src: PDB 1.10.155
struct DisplayObjectBase {
    void* __vftable;          // 0x00
    void* pUnk08;             // 0x08
    void* pUnk10;             // 0x10
    void* pUnk18;             // 0x18
    ASMovieRootBase* pASRoot; // 0x20
};

struct DisplayObject : DisplayObjectBase {
    // src: PC_PDB_2019 0x1421e5320
    ASString* __fastcall CreateNewInstanceName(ASString* result) const;
};

ASString* __fastcall DisplayObject::CreateNewInstanceName(ASString* result) const
{
    ASString tempName;
    ASMovieRootBase* pRoot = pASRoot;
    MovieImpl* pMovieImpl = pRoot->pMovieImpl;
    ASString* pName = FUN_1420ff370(pMovieImpl, &tempName);

    ASStringNode* pNode = pName->pNode;
    result->pNode = pNode;
    ++pNode->RefCount;

    ASStringNode* pTemp = tempName.pNode;
    if (--pTemp->RefCount == 0)
        FUN_1421aca00(pTemp);

    return result;
}
}   // namespace f4m_1421e5320

// @f4 0x1421e5530
namespace f4m_1421e5530 {
extern void FUN_142141350(uint64_t);
extern void FUN_1421cdb20(uint64_t, uint64_t);
extern uint64_t FUN_1421e6400(void);

void FUN_1421e5530(uint64_t argument1,uint8_t argument2)
{
  int64_t *value1;
  int64_t value2;

  value2 = FUN_1421e6400();
  if (value2 != 0) {
    *(int64_t *)(value2 + 8) = *(int64_t *)(value2 + 8) + 1;
  }
  FUN_1421cdb20((uint64_t)(value2), (uint64_t)(argument2));
  if (value2 != 0) {
    value1 = (int64_t *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      FUN_142141350((uint64_t)(value2));
    }
  }
  return;
}
}   // namespace f4m_1421e5530

// @f4 0x1421e55e0
namespace f4m_1421e55e0 {
namespace Scaleform {
namespace Render { class TreeNode; }
namespace GFx {
class ASMovieRootBase;
class InteractiveObject;
class DisplayObjectBase {
public:
    struct GeomDataType {
        int X, Y;
        double XScale, YScale, Rotation;
        __m128 matrixRow0, matrixRow1;
        double Z, ZScale, XRotation, YRotation;

        GeomDataType()
            : matrixRow0(_mm_setr_ps(1, 0, 0, 0)), matrixRow1(_mm_setr_ps(0, 1, 0, 0))
        {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0;
            Z = 0;
            ZScale = 100.0;
            XRotation = YRotation = 0;
        }
    };

    GeomDataType& GetGeomData(GeomDataType& data) const;
    void* weakSupportVTable;
    int refCount;
    void* weakProxy;
    void* logVTable;
    ASMovieRootBase* pASRoot;
    unsigned Id;
    int Depth;
    unsigned CreateFrame;
    InteractiveObject* pParent;
    float LastHitTestX, LastHitTestY;
    Render::TreeNode* pRenNode;
    GeomDataType* pGeomData;

    void SetGeomData(const GeomDataType& data);
    void EnsureGeomDataCreated();
};

// src: PC_PDB_2019 0x1421e55e0
void DisplayObjectBase::EnsureGeomDataCreated()
{
    if (!pGeomData) {
        GeomDataType geomData;
        SetGeomData(GetGeomData(geomData));
    }
}
}
}
}   // namespace f4m_1421e55e0

// @f4 0x1421e5660
namespace f4m_1421e5660 {
namespace Scaleform
{
namespace GFx
{
class MovieImpl;

class ASMovieRootBase
{
public:
    void* m_vtable;          // +0x00
    unsigned long m_refCount; // +0x08
    MovieImpl* pMovieImpl;   // +0x10
};

class DisplayObjectBase
{
public:
    MovieImpl* FindMovieImpl() const;

    unsigned char m_base_0000[0x20];    // engine base classes
    ASMovieRootBase* pASRoot;           // +0x20
    unsigned char m_identity[0x10];     // +0x28: ResourceId, Depth, CreateFrame
    DisplayObjectBase* pParentChar;     // +0x38
    float LastHitTestX;                 // +0x40
    float LastHitTestY;                 // +0x44
    void* pRenNode;                     // +0x48
    void* pGeomData;                    // +0x50
    void* pPerspectiveData;             // +0x58
    void* pIndXFormData;                // +0x60
    unsigned short ClipDepth;           // +0x68
    unsigned short Flags;               // +0x6a
};

// src: PC_PDB_2019 0x1421e5660
MovieImpl* DisplayObjectBase::FindMovieImpl() const
{
    const DisplayObjectBase* pObject = this;
    while (pObject)
    {
        const bool bHasMovie = ((pObject->Flags >> 7) & 1) != 0;
        if (bHasMovie)
            return pObject->pASRoot->pMovieImpl;
        pObject = pObject->pParentChar;
    }
    return nullptr;
}
}
}
}   // namespace f4m_1421e5660

// @f4 0x1421e5690
namespace f4m_1421e5690 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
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
};


void FUN_1421e5690(Object* apArg1)
{
    apArg1->m18->vf8();
}
}   // namespace f4m_1421e5690

// @f4 0x1421e56a0
namespace f4m_1421e56a0 {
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
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8(void*, void*);
};

struct Object3
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};


void FUN_1421e56a0(Object3* apArg1, Object* apArg2)
{
    apArg2->m18->vf8(&apArg1->m18, apArg1);
}
}   // namespace f4m_1421e56a0

// @f4 0x1421e56c0
namespace f4m_1421e56c0 {
// src: PC_PDB_2019 0x1421e56c0

namespace Scaleform
{
    namespace GFx
    {
        // The AVM object of a display object: its AVM version byte sits at 0x20.
        class AvmObj
        {
        public:
            uint8_t m_reserved[0x20];
            uint8_t AVMVersion;
        };

        // A display object; the AVM object pointer sits at 0x20.
        class DisplayObject
        {
        public:
            int GetAVMVersion() const;

        private:
            uint8_t m_reserved[0x20];
            AvmObj* pAvmObj;
        };

        // src: PC_PDB_2019 0x1421e56c0
        int DisplayObject::GetAVMVersion() const
        {
            return pAvmObj->AVMVersion;
        }
    }
}
}   // namespace f4m_1421e56c0

// @f4 0x1421e56d0
namespace f4m_1421e56d0 {
// src: PC_PDB_2019 0x1421e56d0

namespace Scaleform {

class String;

namespace GFx {

class ASMovieRootBase;
class InteractiveObject;

// Interface of the AVM (ActionScript) implementation a display object carries.
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual void Destroy();
    virtual void SetVisible(bool visible);
    virtual void SetX(double x);
    virtual void SetY(double y);
    virtual void SetAlpha(double alpha);
    virtual char const* GetAbsolutePath(String* ppath) const;
};

// Reference counting shared by display objects.
class RefCountHelper
{
public:
    virtual ~RefCountHelper();

private:
    long  RefCount;        // 0x08
    long  RefCountFlags;   // 0x0c
    void* pWeakRefSupport; // 0x10
};

// Support for weak references to display objects.
class RefCountWeakSupport
{
public:
    virtual ~RefCountWeakSupport();
};

class DisplayObjectBase : public RefCountHelper, public RefCountWeakSupport
{
public:
    DisplayObjectBase(ASMovieRootBase* pmovieRoot, InteractiveObject* piobj, int resourceId);
    virtual ~DisplayObjectBase();

    // The AVM implementation this object carries: BindAvmObj() stores its
    // distance from the start of the object in AvmObjOffset, in units of
    // four bytes.
    AvmDisplayObjBase* GetAvmObj() const
    {
        return (AvmDisplayObjBase*)((unsigned int*)this + AvmObjOffset);
    }
    bool HasAvmObj() const
    {
        return AvmObjOffset != 0;
    }

private:
    ASMovieRootBase*   pMovieRoot;         // 0x20
    int                ResourceId;         // 0x28
    int                Depth;              // 0x2c
    int                StageObjectId;      // 0x30
    InteractiveObject* pInteractiveObject; // 0x38
    void*              pGeomData;          // 0x40
    void*              pCxformData;        // 0x48
    void*              pMatrixData;        // 0x50
    void*              pIndirectData;      // 0x58
    void*              pPerspectiveData;   // 0x60
    unsigned int       Flags;              // 0x68
    unsigned char      AVMFlags;           // 0x6c
    unsigned char      AvmObjOffset;       // 0x6d
};

class CharacterHandle;

class DisplayObject : public DisplayObjectBase
{
public:
    char const* GetAbsolutePath(String* ppath) const;

private:
    CharacterHandle* pNameHandle;    // 0x70
    DisplayObject*   pMaskCharacter; // 0x78
    void*            pScrollRect;    // 0x80
    unsigned short   Flags;          // 0x88
};

// src: PC_PDB_2019 0x1421e56d0
char const* DisplayObject::GetAbsolutePath(String* ppath) const
{
    if (HasAvmObj())
        return GetAvmObj()->GetAbsolutePath(ppath);
    return "";
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421e56d0

// @f4 0x1421e56f0
namespace f4m_1421e56f0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1421e56f0()
{
    return true;
}
}   // namespace f4m_1421e56f0

// @f4 0x1421e5700
namespace f4m_1421e5700 {
// src: PC_PDB_2019 0x1421e5700

namespace Scaleform {
namespace Render {

// The blend modes a display object can be given.
enum BlendMode
{
    BlendMode_None = 0,
    BlendMode_Normal,
    BlendMode_Add
};

} // namespace Render

namespace GFx {

class ASMovieRootBase;

// Display-list object base; only the slots and fields this accessor needs are
// described here.
class DisplayObjectBase
{
public:
    // Virtual slots in front of the blend mode accessor, kept in order so the
    // accessor keeps its place in the object's virtual table.
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();

    virtual Render::BlendMode GetBlendMode() const; // 0x78

    unsigned int   RefCount;        // 0x08
    unsigned int   RefCountFlags;   // 0x0c
    void*          pWeakRefSupport; // 0x10
    void*          pLog;            // 0x18
    ASMovieRootBase* pASRoot;       // 0x20
    int            ResourceId;      // 0x28
    int            Depth;           // 0x2c
    unsigned int   CreateFrame;     // 0x30
    unsigned int   f34;             // 0x34
    DisplayObjectBase* pParent;     // 0x38
    float          LastHitTestX;    // 0x40
    float          LastHitTestY;    // 0x44
    void*          pRenNode;        // 0x48
    void*          pGeomData;       // 0x50
    void*          pPerspectiveData; // 0x58
    void*          pIndXFormData;   // 0x60
    unsigned short ClipDepth;       // 0x68
    unsigned short Flags;           // 0x6a
    unsigned char  BlendMode;       // 0x6c
    unsigned char  AvmObjOffset;    // 0x6d

    Render::BlendMode GetActiveBlendMode() const;
};

// Walks up the parent chain until an object reports an advanced blend mode;
// simple modes are inherited from the nearest ancestor that has one.
Render::BlendMode DisplayObjectBase::GetActiveBlendMode() const
{
    Render::BlendMode mode = Render::BlendMode_None;
    const DisplayObjectBase* pobj = this;
    while (pobj)
    {
        mode = pobj->GetBlendMode();
        if (mode > Render::BlendMode_Add)
            return mode;
        pobj = pobj->pParent;
    }
    return mode;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421e5700

// @f4 0x1421e5730
namespace f4m_1421e5730 {
namespace Scaleform {

template <class T>
class Ptr {
public:
    T* pObject;
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

namespace Render {

class Cxform {
public:
    float M[2][4];
};

struct NodeData {
    char pad[0x50];
    Cxform Cx;
};

struct SnapshotPage {
    char pad[0x28];
    NodeData* pData[1];
};

struct EntryPage {
    char pad[0x20];
    SnapshotPage* pSnapshot;
    char pad2[56 - 0x28];
};

class Entry {
public:
    char pad[56];
};

class TreeNode : public Entry {
public:
    const Cxform& GetCxform() const {
        EntryPage* page = (EntryPage*)((uintptr_t)this & ~(uintptr_t)0xFFF);
        unsigned int index = (unsigned int)((const Entry*)this - (const Entry*)(page + 1));
        return page->pSnapshot->pData[index]->Cx;
    }
};

} // namespace Render

extern "C" const Render::Cxform DAT_14386c780;

namespace GFx {

class DisplayObjectBase {
public:
    char pad[0x48];
    Ptr<Render::TreeNode> pRenNode;

    const Render::Cxform& GetCxform() const {
        if (pRenNode)
            return pRenNode->GetCxform();
        return DAT_14386c780;
    }

    // src: PC_PDB_2019 0x1421e5730
    double GetAlpha() const;
};

double DisplayObjectBase::GetAlpha() const {
    return (double)(GetCxform().M[0][3] * 100.0f);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421e5730

// @f4 0x1421e57a0
namespace f4m_1421e57a0 {
// src: PC_PDB_2019 0x1421e57a0 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_1421ce100(uint8_t*, int32_t);
uint8_t* FUN_1421e6400(uint8_t*);

int32_t FUN_1421e57a0(uint8_t* self)
{
    uint8_t* r0 = FUN_1421e6400(self);
    if (((uint64_t)r0 != (uint64_t)0)) {
        uint8_t* r1 = FUN_1421e6400(self);
        uint8_t* r2 = FUN_1421ce100(r1, 1);
        if (((uint64_t)r2 != (uint64_t)0)) {
            return (int32_t)*(uint32_t*)(r2 + 0x8);
        } else {
            return (int32_t)r2;
        }
    } else {
        return (int32_t)(uint32_t)*(uint8_t*)(self + 0x6c);
    }
}
}   // namespace f4m_1421e57a0

// @f4 0x1421e5940
namespace f4m_1421e5940 {
namespace Scaleform {
namespace Render {

enum StateType
{
    State_None,
    State_Filter = 3
};

class State {};

class FilterSet
{
public:
    bool FUN_142328b40() const;
};

class FilterState : public State
{
public:
    const FilterSet* GetFilters() const;
};

class TreeNode
{
public:
    const State* GetState(StateType type) const;
};

}

namespace GFx {

class DisplayObjectBase
{
public:
    virtual bool GetCacheAsBitmap() const;
    Render::TreeNode* GetRenderNode() const;
};

// src: PC_PDB_2019 0x1421e5940
bool DisplayObjectBase::GetCacheAsBitmap() const
{
    if (GetRenderNode())
    {
        const Render::FilterState* fs = static_cast<const Render::FilterState*>(GetRenderNode()->GetState(Render::State_Filter));
        if (fs)
        {
            const Render::FilterSet* filters = fs->GetFilters();
            if (filters)
                return filters->FUN_142328b40();
        }
    }
    return false;
}

}
}
}   // namespace f4m_1421e5940

// @f4 0x1421e5990
namespace f4m_1421e5990 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1421e5990()
{
    return false;
}
}   // namespace f4m_1421e5990

// @f4 0x1421e59a0
namespace f4m_1421e59a0 {
struct HeapPageLookup_1421e59a0;

struct HeapRegion_1421e59a0 {
    uint8_t unk00[0x20];
    HeapPageLookup_1421e59a0* lookup;  
};

struct HeapPageLookup_1421e59a0 {
    uint8_t unk00[0x28];
    void* slots[1];                    
};

struct Object_1421e59a0 {
    uint8_t unk00[0x48];
    void* block;                       
};

extern uint8_t DAT_14386c780;

void* FUN_1421e59a0(Object_1421e59a0* object)
{
    void* block = object->block;
    if (block != 0)
    {
        uintptr_t address = (uintptr_t)block;
        HeapRegion_1421e59a0* region = (HeapRegion_1421e59a0*)(address & 0xfffffffffffff000ULL);
        int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
        int64_t index = offset / 56;
        uint8_t* owner = (uint8_t*)region->lookup->slots[(uint32_t)index];
        return owner + 0x50;
    }
    return &DAT_14386c780;
}
}   // namespace f4m_1421e59a0

// @f4 0x1421e59f0
namespace f4m_1421e59f0 {
struct HeapPageLookup_1421e59f0;

struct HeapRegion_1421e59f0 {
    uint8_t unk00[0x20];
    HeapPageLookup_1421e59f0* lookup;  
};

struct HeapPageLookup_1421e59f0 {
    uint8_t unk00[0x28];
    void* slots[1];                    
};

struct HeapSlotOwner_1421e59f0 {
    uint8_t unk00[0x50];
    uint8_t data50;                    
};

uint8_t* FUN_1421e59f0(void* block)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion_1421e59f0* region = (HeapRegion_1421e59f0*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner_1421e59f0* owner = (HeapSlotOwner_1421e59f0*)region->lookup->slots[(uint32_t)index];
    return &owner->data50;
}
}   // namespace f4m_1421e59f0

// @f4 0x1421e5a30
namespace f4m_1421e5a30 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    uint8_t unknown000[0x58];
    struct PerspectiveDataType
    {
        double fov;
    };
    PerspectiveDataType* pPerspectiveData;
};

} }

double FUN_1421e5a30(const Scaleform::GFx::DisplayObjectBase* object)
{
    Scaleform::GFx::DisplayObjectBase::PerspectiveDataType* perspectiveData = object->pPerspectiveData;
    if (perspectiveData != nullptr)
        return perspectiveData->fov;
    return 0.0;
}
}   // namespace f4m_1421e5a30

// @f4 0x1421e5a50
namespace f4m_1421e5a50 {
extern "C" void* FUN_1421e6400(void* object);
extern "C" void* FUN_1421ce100(void* object, uint32_t kind);
extern "C" void* FUN_142326500(void* result);

void* FUN_1421e5a50(void* object)
{
    if (FUN_1421e6400(object) != 0)
    {
        void* value = FUN_1421e6400(object);
        void* result = FUN_1421ce100(value, 3);
        if (result != 0)
            return FUN_142326500(result);
    }
    return 0;
}
}   // namespace f4m_1421e5a50

// @f4 0x1421e5aa0
namespace f4m_1421e5aa0 {
extern uint64_t FUN_1421ce100(uint64_t, uint64_t);
extern void FUN_142326500(uint64_t);

void FUN_1421e5aa0(uint64_t argument1)
{
  int64_t value1;

  value1 = FUN_1421ce100((uint64_t)(argument1), (uint64_t)(3));
  if (value1 == 0) {
    return;
  }
  FUN_142326500((uint64_t)(value1));
  return;
}
}   // namespace f4m_1421e5aa0

// @f4 0x1421e5ad0
namespace f4m_1421e5ad0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    uint8_t unknown000[0x50];
    struct PerspectiveDataType
    {
        uint8_t unknown000[8];
        double unknown008;
    };
    PerspectiveDataType* pPerspectiveData;
    uint8_t unknown060[0x10];

    virtual double GetFocalLength(void) const;
};

}}

double FUN_1421e5ad0(const Scaleform::GFx::DisplayObjectBase* const object)
{
    Scaleform::GFx::DisplayObjectBase::PerspectiveDataType* data = object->pPerspectiveData;
    if (data != NULL)
        return data->unknown008;
    return 0.0;
}
}   // namespace f4m_1421e5ad0

// @f4 0x1421e5d50
namespace f4m_1421e5d50 {
struct Transform_1421e5d50
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

struct Object_1421e5d50
{
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
};

void FUN_14204f140(void* destination, void* source);

void FUN_1421e5d50(Object_1421e5d50* object, Transform_1421e5d50* out)
{
    void* child = *(void**)((uint8_t*)object + 0x38);

    if (child != nullptr)
    {
        FUN_1421e5d50((Object_1421e5d50*)child, out);

        void* result = object->unk10();
        FUN_14204f140(out, result);
        return;
    }

    uint32_t zero = 0;
    *(uint64_t*)((uint8_t*)out + 0x00) = 0x3f800000;
    *(uint64_t*)((uint8_t*)out + 0x08) = zero;
    *(uint32_t*)((uint8_t*)out + 0x10) = zero;
    *(uint32_t*)((uint8_t*)out + 0x1c) = zero;
    *(uint64_t*)((uint8_t*)out + 0x14) = 0x3f800000;
}
}   // namespace f4m_1421e5d50

// @f4 0x1421e5dc0
namespace f4m_1421e5dc0 {
namespace Scaleform {

class Log;

namespace GFx {

class MovieImpl
{
public:
    Log* GetCachedLog() const;
};

class ASMovieRootBase
{
public:
    uint8_t pad00[0x10];
    MovieImpl* pMovieImpl;
};

class DisplayObjectBase
{
public:
    virtual void vf00();
    uint8_t pad08[0x18];
    ASMovieRootBase* pASRoot;
    uint8_t pad28[0x10];
    DisplayObjectBase* pParentChar;
    uint8_t pad40[0x2a];
    uint16_t Flags;

    virtual Log* GetLog() const;
};

extern "C" Log* FUN_1420a2930(const MovieImpl* movie);

// src: PC_PDB_2019 0x1421e5dc0
Log* DisplayObjectBase::GetLog() const
{
    const DisplayObjectBase* obj = this;
    while (obj)
    {
        uint16_t flags = obj->Flags;
        uint8_t flag = static_cast<uint8_t>(flags >> 7);
        if ((flag & 1U) != 0U)
        {
            ASMovieRootBase* root = obj->pASRoot;
            MovieImpl* movie = root->pMovieImpl;
            return FUN_1420a2930(movie);
        }
        obj = obj->pParentChar;
    }
    return FUN_1420a2930(0);
}

}

}
}   // namespace f4m_1421e5dc0

// @f4 0x1421e5df0
namespace f4m_1421e5df0 {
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual unsigned char vf78();
    uint8_t pad8[0x70];
    void* m78; // +0x78
};


void* FUN_1421e5df0(Object* apArg1)
{
    if (apArg1->m78 != 0)
    {
        if (apArg1->vf78() == 0)
        {
            return apArg1->m78;
        }
    }
    return 0;
}
}   // namespace f4m_1421e5df0

// @f4 0x1421e5e20
namespace f4m_1421e5e20 {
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual unsigned char vf78();
    uint8_t pad8[0x70];
    void* m78; // +0x78
};


void* FUN_1421e5e20(Object* apArg1)
{
    if (apArg1->m78 != 0)
    {
        if (apArg1->vf78() != 0)
        {
            return apArg1->m78;
        }
    }
    return 0;
}
}   // namespace f4m_1421e5e20

// @f4 0x1421e5e50
namespace f4m_1421e5e50 {
// src: PC_PDB_2019 0x1421e5e50
// Returns the overridden matrix, else the render tree node's matrix, else identity.
namespace Scaleform {
namespace Render {
template <class T> class Matrix3x4
{
public:
    T M[0x30 / sizeof(T)];
};

// Render tree node: nodes live in 4 KB pages of 0x38-byte slots after a 0x38-byte page header; the page's
// data table (at header +0x20) holds a pointer per slot to the node's read-only data (matrix at +0x10).
class TreeNode
{
public:
    const char* GetReadOnlyData() const
    {
        const char* page = (const char*)((unsigned __int64)this & ~(unsigned __int64)0xfff);
        unsigned int index = (unsigned int)(((const char*)this - page - 0x38) / 0x38);
        const char* const* table = (const char* const*)(*(const char* const*)(page + 0x20) + 0x28);
        return table[index];
    }
};
}

extern Render::Matrix3x4<float> DAT_1458d0810; // identity

namespace GFx {
struct OverrideData_0x1421e5e50 { char pad[0x30]; Render::Matrix3x4<float> Matrix; };

class DisplayObject
{
public:
    virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
    char pad[0x40];
    Render::TreeNode* pRenNode;          // 0x48
    char pad50[0x10];
    const Render::Matrix3x4<float>* pMatrix;    // 0x60
    char pad68[0x18];
    const OverrideData_0x1421e5e50* pOverride;    // 0x80
};

const Render::Matrix3x4<float>& DisplayObject::GetMatrix3D() const
{
    if (!pOverride)
    {
        if (pMatrix)
            return *pMatrix;
        if (pRenNode)
            return *(const Render::Matrix3x4<float>*)(pRenNode->GetReadOnlyData() + 0x10);
        return DAT_1458d0810;
    }
    return pOverride->Matrix;
}
}
}
}   // namespace f4m_1421e5e50

// @f4 0x1421e5ec0
namespace f4m_1421e5ec0 {
extern uint8_t DAT_1458d0810[];

uint32_t * FUN_1421e5ec0(int64_t argument1)
{
  uint64_t value1;
  uint32_t *value2;

  value2 = *(uint32_t **)(argument1 + 0x60);
  if (value2 == (uint32_t *)0x0) {
    value1 = *(uint64_t *)(argument1 + 0x48);
    if (value1 != 0) {
      return (uint32_t *)
             (*(int64_t *)
               (*(int64_t *)((value1 & 0xfffffffffffff000) + 0x20) + 0x28 +
               ((int64_t)((value1 - (value1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) * 8
               ) + 0x10);
    }
    value2 = (uint32_t *)DAT_1458d0810;
  }
  return value2;
}
}   // namespace f4m_1421e5ec0

// @f4 0x1421e5f20
namespace f4m_1421e5f20 {
// src: PC_PDB_2019 0x1421e5f20
// Returns the overridden matrix, else the render tree node's matrix, else identity.
namespace Scaleform {
namespace Render {
template <class T> class Matrix2x4
{
public:
    T M[0x20 / sizeof(T)];
};

// Render tree node: nodes live in 4 KB pages of 0x38-byte slots after a 0x38-byte page header; the page's
// data table (at header +0x20) holds a pointer per slot to the node's read-only data (matrix at +0x10).
class TreeNode
{
public:
    const char* GetReadOnlyData() const
    {
        const char* page = (const char*)((unsigned __int64)this & ~(unsigned __int64)0xfff);
        unsigned int index = (unsigned int)(((const char*)this - page - 0x38) / 0x38);
        const char* const* table = (const char* const*)(*(const char* const*)(page + 0x20) + 0x28);
        return table[index];
    }
};
}

extern Render::Matrix2x4<float> DAT_1436d4300; // identity

namespace GFx {
struct OverrideData_0x1421e5f20 { char pad[0x30]; Render::Matrix2x4<float> Matrix; };

class DisplayObject
{
public:
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
    char pad[0x40];
    Render::TreeNode* pRenNode;          // 0x48
    char pad50[0x10];
    const Render::Matrix2x4<float>* pMatrix;    // 0x60
    char pad68[0x18];
    const OverrideData_0x1421e5f20* pOverride;    // 0x80
};

const Render::Matrix2x4<float>& DisplayObject::GetMatrix() const
{
    if (!pOverride)
    {
        if (pMatrix)
            return *pMatrix;
        if (pRenNode)
            return *(const Render::Matrix2x4<float>*)(pRenNode->GetReadOnlyData() + 0x10);
        return DAT_1436d4300;
    }
    return pOverride->Matrix;
}
}
}
}   // namespace f4m_1421e5f20

// @f4 0x1421e5f90
namespace f4m_1421e5f90 {
extern uint8_t DAT_1436d4300[];

uint32_t * FUN_1421e5f90(int64_t argument1)
{
  uint64_t value1;
  uint32_t *value2;

  value2 = *(uint32_t **)(argument1 + 0x60);
  if (value2 == (uint32_t *)0x0) {
    value1 = *(uint64_t *)(argument1 + 0x48);
    if (value1 != 0) {
      return (uint32_t *)
             (*(int64_t *)
               (*(int64_t *)((value1 & 0xfffffffffffff000) + 0x20) + 0x28 +
               ((int64_t)((value1 - (value1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) * 8
               ) + 0x10);
    }
    value2 = (uint32_t *)DAT_1436d4300;
  }
  return value2;
}
}   // namespace f4m_1421e5f90

// @f4 0x1421e5ff0
namespace f4m_1421e5ff0 {
namespace Scaleform
{
    typedef double Double;

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(T x_, T y_) : x(x_), y(y_) {}
            Point(const Point& p) : x(p.x), y(p.y) {}

            T x, y;
        };
        typedef Point<float> PointF;

        template <class T>
        class Rect
        {
        public:
            T Width() const { return x2 - x1; }
            T Height() const { return y2 - y1; }

            T x1, y1, x2, y2;
        };

        template <class T>
        class Matrix2x4;

        class ScreenToWorld
        {
        public:
            void SetNormalizedScreenCoords(float nx, float ny) { Sx = nx; Sy = ny; }

            float Sx, Sy;
        };
    }

    namespace GFx
    {
        template <class T>
        inline T PixelsToTwips(T x) { return x * 20.0f; }
        inline Double TwipsToPixels(Double x) { return x * 0.05; }

        class MouseState
        {
        public:
            Render::PointF GetLastPosition() const { return Render::PointF(LastPosition.x, LastPosition.y); }

            Render::PointF LastPosition;
        };

        class MovieImpl
        {
        public:
            const MouseState* GetMouseState(unsigned) const { return &mMouseState; }
            void SetNormalizedScreenCoords(const Render::PointF& pt)
            {
                const float w = VisibleFrameRect.Width();
                const float h = VisibleFrameRect.Height();
                // Q14: the conversion is written as one in-place step per statement to get the x/y register choice.
                float nx = pt.x - PixelsToTwips(mViewport.x1); // Q14: step order
                float ny = pt.y - PixelsToTwips(mViewport.y1); // Q14: step order
                nx /= w; // Q14
                ny /= h; // Q14
                nx *= 2.0f; // Q14
                ny *= 2.0f; // Q14
                nx -= 1.0f; // Q14
                ny -= 1.0f; // Q14
                ScreenToWorld.SetNormalizedScreenCoords(nx, -ny);
            }

            char pad00[0xe0];
            Render::Rect<float> mViewport;
            Render::Rect<float> VisibleFrameRect;
            char pad100[0x130 - 0x100];
            Render::ScreenToWorld ScreenToWorld;
            char pad138[0x2208 - 0x138];
            MouseState mMouseState;
        };

        class ASMovieRootBase
        {
        public:
            void* unk00[2];
            MovieImpl* pMovieImpl;
        };

        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();

            MovieImpl* GetMovieImpl() const { return pASRoot->pMovieImpl; }
            void TransformPointToLocal(Render::PointF* p, const Render::PointF& pt, bool ptInParentSpace = false, const Render::Matrix2x4<float>* pmat = 0) const;

            void* unk08[3];
            ASMovieRootBase* pASRoot;
        };

        class DisplayObject : public DisplayObjectBase
        {
        public:
            virtual Double GetMouseX() const;
        };

        // src: PC_PDB_2019 0x1421e5ff0
        Double DisplayObject::GetMouseX() const
        {
            MovieImpl* proot = GetMovieImpl();
            {
                Render::PointF a = proot->GetMouseState(0)->GetLastPosition();
                proot->SetNormalizedScreenCoords(a);
                Render::PointF b;
                TransformPointToLocal(&b, a);
                return TwipsToPixels(floor(b.x + 0.5));
            }
        }
    }
}
}   // namespace f4m_1421e5ff0
