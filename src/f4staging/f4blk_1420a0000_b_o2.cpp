// src/f4staging/f4blk_1420a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420ab110
namespace f4m_1420ab110 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*);
};


void* FUN_1420ab110(Object* apArg1, void* apArg2)
{
    apArg1->mc8->vf5(apArg2);
    return apArg2;
}
}   // namespace f4m_1420ab110

// @f4 0x1420ab1d0
namespace f4m_1420ab1d0 {
struct RefTarget_1420ad310;

struct RefObject_1420ab1d0
{
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    long refCount;     
    uint32_t unk1c;    
    uint32_t flags;    
};

struct Holder_1420ab1d0
{
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    uint64_t unk18;    
    uint64_t unk20;    
    uint64_t unk28;    
    uint64_t unk30;    
    RefObject_1420ab1d0* target; 
};

extern uint8_t DAT_142decd28;
extern uint8_t DAT_142c4bb84;

void* FUN_1421ab7c0(RefObject_1420ab1d0** target, RefObject_1420ab1d0** out, void* data);
void FUN_1421ab780(void* token, void** out, RefObject_1420ab1d0** source);
void FUN_1421aca00(RefTarget_1420ad310*);

static inline void releaseIfLast_1420ab1d0(RefObject_1420ab1d0* object)
{
    if (--(&object->refCount)[0] == 0)
        FUN_1421aca00((RefTarget_1420ad310*)object);
}

void** FUN_1420ab1d0(void** out, Holder_1420ab1d0* holder, RefObject_1420ab1d0** source, uint32_t useAlternate)
{
    RefObject_1420ab1d0* current = (&holder->target)[0];
    if (current->flags == 0)
    {
        RefObject_1420ab1d0* incoming = *source;
        *out = incoming;
        ++(&incoming->refCount)[0];
        return out;
    }

    RefObject_1420ab1d0* held;
    if (useAlternate == 0)
    {
        void* data = &DAT_142decd28;
        void* token = FUN_1421ab7c0(&holder->target, &held, data);
        FUN_1421ab780(token, out, source);
    }
    else
    {
        void* data = &DAT_142c4bb84;
        void* token = FUN_1421ab7c0(&holder->target, &held, data);
        FUN_1421ab780(token, out, source);
    }
    releaseIfLast_1420ab1d0(held);
    return out;
}
}   // namespace f4m_1420ab1d0

// @f4 0x1420ab260
namespace f4m_1420ab260 {
// src: PC_PDB_2019 0x1420ab260
namespace Scaleform {
namespace GFx {
class DisplayObjectBase {
public:
    virtual float GetRatio() const;
};
}
}

float Scaleform::GFx::DisplayObjectBase::GetRatio() const
{
    return 0.0f;
}
}   // namespace f4m_1420ab260

// @f4 0x1420ab270
namespace f4m_1420ab270 {
namespace Scaleform {
namespace Render {
namespace ContextImpl {

// src: reasoned layouts for the render context's paged node storage.
struct SnapshotPage;
struct EntryPage;
class EntryTable;
class EntryChange;
class Snapshot;

class EntryData
{
public:
    enum EntryType : uint16_t
    {
        Type_Shape = 3
    };

    virtual ~EntryData();
    EntryType GetType() const { return Type; }

private:
    EntryType Type;
};

class Entry
{
public:
    EntryData* GetNative() const;
    EntryData* GetReadOnlyData() const;

private:
    Entry* pPrev;
    Entry* pNext;
    Entry* pPrevPropagate;
    Entry* pNextPropagate;
    Entry* pParent;
    EntryChange* pChange;
    void* pRenderData;
};

struct SnapshotPage
{
    SnapshotPage* pPrev;
    SnapshotPage* pNext;
    EntryPage* pEntryPage;
    Snapshot* pSnapshot;
    SnapshotPage* pOlderSnapshot;
    EntryData* Entries[72];
};

struct EntryPage
{
    EntryPage* pPrev;
    EntryPage* pNext;
    EntryTable* pTable;
    SnapshotPage* pDisplay;
    SnapshotPage* pActive;
    SnapshotPage* pCaptured;
    SnapshotPage* pFinal;
    Entry Entries[72];
};

inline EntryData* Entry::GetNative() const
{
    const EntryPage* page = reinterpret_cast<const EntryPage*>(
        reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    const SnapshotPage* snapshot = page->pActive;
    const unsigned index = static_cast<unsigned>(this - page->Entries);
    return snapshot->Entries[index];
}

inline EntryData* Entry::GetReadOnlyData() const
{
    const uintptr_t address = reinterpret_cast<uintptr_t>(this);
    const EntryPage* page = reinterpret_cast<const EntryPage*>((address >> 12) << 12);
    return page->pActive->Entries[static_cast<unsigned>(this - page->Entries)];
}

} // namespace ContextImpl

class ShapeMeshProvider;

// src: reasoned names for render node types and the shape's morph state.
class TreeNode : public ContextImpl::Entry
{
public:
    class NodeData : public ContextImpl::EntryData
    {
        struct Rect
        {
            float x1, y1, x2, y2;
        };

        void* Matrix;
        void* States;
        Rect ApproxLocalBounds;
        Rect ApproxParentBounds;
        Rect OriginalBounds;
        float ColorMultiplier[4];
        float ColorOffset[4];
        void* pMask;
        void* pScale9Grid;
        void* pEffects;
        TreeNode* pParent;
    };

    ContextImpl::EntryData::EntryType GetType() const { return GetNative()->GetType(); }
};

class TreeShape : public TreeNode
{
    class NodeData : public TreeNode::NodeData
    {
    public:
        ShapeMeshProvider* pMeshProvider;
        float MorphRatio;
    };

public:
    float GetMorphRatio() const { return static_cast<const NodeData*>(GetReadOnlyData())->MorphRatio; }
};

} // namespace Render

namespace GFx {

class ASMovieRootBase;
class InteractiveObject;
class CharacterHandle;
class MovieDefImpl;

// src: reasoned declaration of the display object's render node member.
class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();

protected:
    Render::TreeNode* GetRenderNode() const { return pRenNode; }

private:
    unsigned RefCount;
    unsigned Flags;
    ASMovieRootBase* pASRoot;
    InteractiveObject* pParent;
    CharacterHandle* pNameHandle;
    MovieDefImpl* pResourceMovieDef;
    void* pGeomData;
    void* pPerspectiveData;
    void* pIndirectTransformData;
    Render::TreeNode* pRenNode;
};

namespace AS3 {

// src: PC_PDB_2019 0x1420ab270
class ShapeObject : public DisplayObjectBase
{
public:
    virtual float GetRatio() const;
};

float ShapeObject::GetRatio() const
{
    if (GetRenderNode() && GetRenderNode()->GetType() == Render::ContextImpl::EntryData::Type_Shape)
        return static_cast<const Render::TreeShape*>(GetRenderNode())->GetMorphRatio();
    return 0.0f;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420ab270

// @f4 0x1420ab300
namespace f4m_1420ab300 {
// src: PC_PDB_2019 0x1420ab300
namespace Scaleform {
namespace GFx {
namespace AS3 {
class AbsoluteIndex {
public:
    __int64 GetRaw() const;
};
}
}
}

__int64 Scaleform::GFx::AS3::AbsoluteIndex::GetRaw() const
{
    return *reinterpret_cast<const __int64*>(reinterpret_cast<const char*>(this));
}
}   // namespace f4m_1420ab300

// @f4 0x1420ab310
namespace f4m_1420ab310 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The AS3 runtime value; the accessor only needs its size, the 32-byte element stride.
class Value {
public:
    unsigned long Flags;        // +0x00
    __int64 Bonus;              // +0x08
    unsigned char m_value[16];  // +0x10
};

// A method-table index: one 64-bit index by value.
class AbsoluteIndex {
public:
    __int64 Index;   // +0x00
};

// A method table: the traits pointer, then the block of methods.
class VTable {
public:
    const Value& GetRaw(AbsoluteIndex ind) const;

private:
    void* pTraits;        // +0x00
    Value* VTMethods;     // +0x08  the method block
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1420ab310
const Scaleform::GFx::AS3::Value& Scaleform::GFx::AS3::VTable::GetRaw(Scaleform::GFx::AS3::AbsoluteIndex ind) const
{
    return VTMethods[(unsigned int)ind.Index];
}
}   // namespace f4m_1420ab310

// @f4 0x1420ab320
namespace f4m_1420ab320 {
namespace Scaleform { namespace GFx { namespace AS3 {

class GASRefCountBase;

// Traced pointer whose low three bits carry tag flags.
class STPtr
{
public:
    GASRefCountBase* GetRawAddr() const;

    GASRefCountBase* pObject;
};

// src: PC_PDB_2019 0x1420ab320
// Returns the pointer with the tag bits cleared.
GASRefCountBase* STPtr::GetRawAddr() const
{
    return reinterpret_cast<GASRefCountBase*>(reinterpret_cast<unsigned __int64>(pObject) & ~7ULL);
}

} } }
}   // namespace f4m_1420ab320

// @f4 0x1420ab680
namespace f4m_1420ab680 {
struct Pair {
    int first;
    int second;
};

struct Source {
    struct VTable {
        void* slots[5];
        Pair* (*Get)(Source* self, Pair* result);
    };

    VTable* vtable;
};

struct Output {
    void* handle;
    int first;
    int second;
};

Output* FUN_1420ab680(Source* source, Output* output)
{
    Pair local;
    Pair* result = source->vtable->Get(source, &local);
    memset(&output->handle, 0, sizeof(output->handle));
    int first = result->first;
    int second = result->second;
    output->second = second;
    output->first = first;
    return output;
}
}   // namespace f4m_1420ab680

// @f4 0x1420ab6b0
namespace f4m_1420ab6b0 {
namespace Scaleform { namespace Render {

typedef unsigned long UInt;

template<class T>
class Size
{
public:
    T Width;
    T Height;
};

template<class T>
class Rect
{
public:
    T x1, y1, x2, y2;

    Rect() { }
    Rect(T x1_, T y1_, const Size<T>& sz)
        : x1(x1_), y1(y1_), x2(sz.Width), y2(sz.Height) { }
};

enum ImageFormat { ImageFormat_None };

class ImageBase
{
public:
    virtual ~ImageBase();
    virtual void AddRef();
    virtual void Release();
    virtual int GetImageType() const;
    virtual ImageFormat GetFormat() const = 0;
    virtual Size<UInt> GetSize() const = 0;
    virtual Rect<UInt> GetRect() const;
};

// src: PC_PDB_2019 0x1420ab6b0
Rect<UInt> ImageBase::GetRect() const
{
    return Rect<UInt>(0, 0, GetSize());
}

}}
}   // namespace f4m_1420ab6b0

// @f4 0x1420ab6e0
namespace f4m_1420ab6e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6(void*);
};


void* FUN_1420ab6e0(Object* apArg1, void* apArg2)
{
    apArg1->m28->vf6(apArg2);
    return apArg2;
}
}   // namespace f4m_1420ab6e0

// @f4 0x1420ab700
namespace f4m_1420ab700 {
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
    virtual void vf61(void*);
};


void* FUN_1420ab700(Object* apArg1, void* apArg2)
{
    apArg1->vf61(apArg2);
    return apArg2;
}
}   // namespace f4m_1420ab700

// @f4 0x1420ab720
namespace f4m_1420ab720 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void FUN_1422061b0(void*, void*);

void* FUN_1420ab720(Object* apArg1, void* apArg2)
{
    FUN_1422061b0(&apArg1->md8, apArg2);
    return apArg2;
}
}   // namespace f4m_1420ab720

// @f4 0x1420ab740
namespace f4m_1420ab740 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_1420ab740(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1420ab740

// @f4 0x1420ab800
namespace f4m_1420ab800 {
namespace Scaleform { namespace GFx {
class ASString;
namespace AS3 {
namespace Instances { namespace fl { class Namespace; } }
namespace ClassTraits { class Traits; }
template <class T, int SID>
class MultinameHash {
public:
    T* Get(const ASString& name, const Instances::fl::Namespace& ns);
    void* pTable;
    uint64_t unk08;
};
class VMAppDomain {
public:
    ClassTraits::Traits** GetClassTrait(const ASString& name, const Instances::fl::Namespace& ns);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    VMAppDomain* ParentDomain;                                    // 28
    MultinameHash<ClassTraits::Traits*, 329> ClassTraitsSet;      // 30
};
class VM {
public:
    const ClassTraits::Traits* GetRegisteredClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain);
};
}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420ab800
const ClassTraits::Traits* VM::GetRegisteredClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain) {
    ClassTraits::Traits** ptr = 0;
    if (appDomain.ParentDomain)
        ptr = appDomain.ParentDomain->GetClassTrait(name, ns);
    if (ptr == 0)
        ptr = appDomain.ClassTraitsSet.Get(name, ns);
    if (ptr)
        return *ptr;
    return 0;
}
}   // namespace f4m_1420ab800

// @f4 0x1420ab870
namespace f4m_1420ab870 {
struct Key_1420ab870;

struct Object_1420ab870 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint64_t unk50; 
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    uint64_t unk70; 
    uint64_t unk78; 
    uint64_t unk80; 
    uint64_t unk88; 
    uint64_t unk90; 
    uint64_t unk98; 
    uint64_t unka0; 
    uint64_t unka8; 
    uint64_t unkb0; 
    uint64_t unkb8; 
    uint64_t unkc0; 
    uint64_t unkc8; 
    uint64_t unkd0; 
    uint64_t unkd8; 
    uint64_t unke0; 
    uint64_t unke8; 
    uint64_t unkf0; 
    uint64_t unkf8; 
    uint64_t unk100; 
    uint64_t unk108; 
    uint64_t unk110; 
    uint64_t unk118; 
    uint64_t unk120; 
    uint64_t unk128; 
    uint64_t unk130; 
    uint64_t unk138; 
    uint64_t unk140; 
    uint64_t unk148; 
    uint64_t unk150; 
    uint64_t unk158; 
    uint64_t unk160; 
    uint64_t unk168; 
    uint64_t unk170; 
    uint64_t unk178; 
    uint64_t unk180; 
    uint64_t unk188; 
    uint64_t unk190; 
    uint64_t unk198; 
    uint64_t unk1a0; 
    uint64_t unk1a8; 
    uint64_t unk1b0; 
    uint64_t unk1b8; 
    uint64_t unk1c0; 
    uint64_t unk1c8; 
    void* value; 
};

struct Context_1420ab870 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    void* container; 
    uint64_t field_30; 
};

bool FUN_1420b2d30(Key_1420ab870* key);
void** FUN_1420a3470(void* container, Key_1420ab870* key);
void** FUN_1420a03e0(void* container, Key_1420ab870* key);

void* FUN_1420ab870(Object_1420ab870* object, Key_1420ab870* key, Context_1420ab870* context)
{
    if (FUN_1420b2d30(key))
        return object->value;

    void* container = context->container;
    void** found = container ? FUN_1420a3470(container, key) : (void**)0;
    if (!found)
        found = FUN_1420a03e0(&context->field_30, key);
    return found ? *found : found;
}
}   // namespace f4m_1420ab870

// @f4 0x1420ab910
namespace f4m_1420ab910 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420ab910();
};

int BGSActionData::FUN_1420ab910() {
    return 0;
}
}   // namespace f4m_1420ab910

// @f4 0x1420ab920
namespace f4m_1420ab920 {
struct Object;

struct Object
{
    uint8_t pad0[0x2fe0];
    unsigned char m2fe0; // +0x2fe0
};


void* FUN_1420ab920(Object* apArg1)
{
    return &apArg1->m2fe0;
}
}   // namespace f4m_1420ab920

// @f4 0x1420ab930
namespace f4m_1420ab930 {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
};


void* FUN_1420ab930(Object* apArg1)
{
    return apArg1->m88;
}
}   // namespace f4m_1420ab930

// @f4 0x1420aba00
namespace f4m_1420aba00 {
namespace Scaleform {
namespace GFx {

class Resource {
public:
    void AddRef();
    void Release();
};

class ResourceBinding;

struct ResourceBindData {
    Resource* pResource;
    ResourceBinding* pBinding;

    ResourceBindData& operator=(const ResourceBindData& src) {
        if (src.pResource)
            src.pResource->AddRef();
        if (pResource)
            pResource->Release();
        pResource = src.pResource;
        pBinding = src.pBinding;
        return *this;
    }
};

class ResourceBinding {
public:
    char pad00[8];
    volatile unsigned int ResourceCount; // +8
    char pad0C[4];
    ResourceBindData* volatile pResources; // +0x10
    char pad18[0x28];
    volatile bool Frozen; // +0x40

    void GetResourceData_Locked(ResourceBindData* pdata, unsigned int index) const;
    void GetResourceData_1420aba00(ResourceBindData* pdata, unsigned int index) const;
};

void ResourceBinding::GetResourceData_1420aba00(ResourceBindData* pdata, unsigned int index) const {
    if (Frozen && index < ResourceCount) {
        *pdata = pResources[index];
        return;
    }
    GetResourceData_Locked(pdata, index);
}

}
}
}   // namespace f4m_1420aba00

// @f4 0x1420aba70
namespace f4m_1420aba70 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void FUN_1421fb4e0(void*, void*, void*);

void FUN_1420aba70(Object2* apArg1, void* apArg2, Object* apArg3)
{
    int tmp;
    void* value = apArg1->m40;
    tmp = apArg3->m0;
    FUN_1421fb4e0(value, apArg2, &tmp);
}
}   // namespace f4m_1420aba70

// @f4 0x1420aba90
namespace f4m_1420aba90 {
namespace Scaleform { namespace GFx {

class MovieDefImpl;

struct MovieRootData
{
    char pad00[0x48];
    MovieDefImpl* pDef;         // 0x48
};

struct MovieRootHolder
{
    char pad00[0x10];
    MovieRootData* pData;       // 0x10
};

struct MovieRoot
{
    char pad00[0x10];
    MovieRootData* pData;
};

namespace AS3 {

struct DefOwner
{
    char pad00[0x98];
    struct { char pad[0x170]; MovieDefImpl* pDef; }* pInfo;   // 0x98
};

class Finder
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual DefOwner* FindOwner();      // 0x38
};

struct TraitsData
{
    char pad00[0x28];
    Finder* pFinder;            // 0x28
};

class Traits
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void Init();        // 0x50
    char pad08[0x88 - 8];
    TraitsData* pData;          // 0x88
};

namespace Instances { namespace fl {
class Object
{
public:
    char pad00[0x28];
    Traits* pTraits;            // 0x28
};
} }

class ASVM
{
public:
    MovieDefImpl* GetResourceMovieDef(Instances::fl::Object* instance) const;
    char pad00[0x2d0];
    MovieRoot* pMovieRoot;      // 0x2d0
};

} } }

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420aba90
Scaleform::GFx::MovieDefImpl* Scaleform::GFx::AS3::ASVM::GetResourceMovieDef(Instances::fl::Object* instance) const
{
    Traits* traits = instance->pTraits;
    if (!traits->pData)
        traits->Init();
    DefOwner* owner = traits->pData->pFinder->FindOwner();
    if (owner)
        return owner->pInfo->pDef;
    return pMovieRoot->pData->pDef;
}
}   // namespace f4m_1420aba90

// @f4 0x1420abb00
namespace f4m_1420abb00 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420abb00(Object* apArg1)
{
    return apArg1->mc8;
}
}   // namespace f4m_1420abb00

// @f4 0x1420abb10
namespace f4m_1420abb10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx {

class MovieDefImpl;

class InteractiveObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual MovieDefImpl* GetResourceMovieDef() const;
};

class DisplayObjectBase
{
public:
    uint8_t unknown000[0x38];
    InteractiveObject* pParentChar;
};

}}

Scaleform::GFx::MovieDefImpl* FUN_1420abb10(const Scaleform::GFx::DisplayObjectBase* object)
{
    Scaleform::GFx::InteractiveObject* parent = object->pParentChar;
    if (parent != nullptr)
        return parent->GetResourceMovieDef();
    return nullptr;
}
}   // namespace f4m_1420abb10

// @f4 0x1420abb30
namespace f4m_1420abb30 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420abb30();
};

int BGSActionData::FUN_1420abb30() {
    return 0;
}
}   // namespace f4m_1420abb30

// @f4 0x1420abb40
namespace f4m_1420abb40 {
namespace Scaleform { namespace GFx {
class Resource {
public:
    enum ResourceType { RT_None = 0 };
    virtual ~Resource();
    virtual void* GetKey();
    virtual unsigned GetResourceTypeCode() const;
    ResourceType GetResourceType() const;
};
}}

// src: PC_PDB_2019 0x1420abb40
Scaleform::GFx::Resource::ResourceType Scaleform::GFx::Resource::GetResourceType() const {
    return static_cast<ResourceType>((GetResourceTypeCode() >> 8) & 0xff);
}
}   // namespace f4m_1420abb40

// @f4 0x1420abb60
namespace f4m_1420abb60 {
struct FlagsOwner1420abb60
{
    char         Unknown000[0x60];
    unsigned int Flags;
};

// Returns the object's flag word with bit 8 set (the stored value is left unchanged).
unsigned int FUN_1420abb60(const FlagsOwner1420abb60* owner)
{
    return owner->Flags | 0x100;
}
}   // namespace f4m_1420abb60

// @f4 0x1420abb70
namespace f4m_1420abb70 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420abb70();
};

int BGSActionData::FUN_1420abb70() {
    return 0;
}
}   // namespace f4m_1420abb70

// @f4 0x1420abb80
namespace f4m_1420abb80 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};


void* FUN_1420abb80(Object* apArg1)
{
    return apArg1->m8->m0;
}
}   // namespace f4m_1420abb80

// @f4 0x1420abb90
namespace f4m_1420abb90 {
struct Inner_1420abb90
{
    uint8_t unk00[0x18];
    int32_t index;               
};

struct Mid_1420abb90
{
    uint8_t unk00[0x04];
    int32_t index;               
};

struct Table_1420abb90
{
    uint8_t unk000[0xb0];
    void* base;                  
    uint8_t unk0b8[0x28];
    void* listE0;                
    uint8_t unk0e8[0x70];
    void* list158;               
};

struct Owner_1420abb90
{
    uint8_t unk00[0x28];
    void* unk28;                 
    int32_t index;               
};

void* FUN_1420abb90(Owner_1420abb90* owner)
{
    Table_1420abb90* table = *(Table_1420abb90**)((uint8_t*)owner->unk28 + 0x98);
    Inner_1420abb90* inner = ((Inner_1420abb90**)table->list158)[owner->index];
    Mid_1420abb90* mid = ((Mid_1420abb90**)table->listE0)[inner->index];
    return (uint8_t*)table->base + ((int64_t)mid->index << 4);
}
}   // namespace f4m_1420abb90

// @f4 0x1420abbd0
namespace f4m_1420abbd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

void FUN_142194020(void*);

void FUN_1420abbd0(Object* apArg1)
{
    FUN_142194020(apArg1->m28);
}
}   // namespace f4m_1420abbd0

// @f4 0x1420abbe0
namespace f4m_1420abbe0 {
struct Source_1420abbe0 {
    int32_t unk00;
    int32_t index;
};

struct Table_1420abbe0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t base;
};

uint64_t FUN_1420abbe0(Source_1420abbe0* source, Table_1420abbe0* table)
{
    return (uint64_t)source->index * 16 + table->base;
}
}   // namespace f4m_1420abbe0

// @f4 0x1420abbf0
namespace f4m_1420abbf0 {
extern "C" bool FUN_1422528b0(void* pObj);

namespace Scaleform
{
namespace GFx
{
struct AvmDisplayObjBase
{
    virtual void vf0();
    virtual AvmDisplayObjBase* GetAvmObj();
};

class DisplayObject
{
public:
    uint8_t pad00[0x38];
    DisplayObject* pParent;
    uint8_t pad40[0x2d];
    uint8_t AvmObjOffset;

    AvmDisplayObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<uint8_t*>(this) + static_cast<size_t>(AvmObjOffset) * 4)->GetAvmObj();
    }
};

namespace AS3
{
class AvmDisplayObj
{
public:
    uint8_t pad00[8];
    void* pAS3CollectiblePtr;
    void* pAS3RawPtr;
    DisplayObject* pDispObj;

    void* GetAS3Obj() const
    {
        uintptr_t p = pAS3RawPtr ? reinterpret_cast<uintptr_t>(pAS3RawPtr) : reinterpret_cast<uintptr_t>(pAS3CollectiblePtr);
        if (p & 1) {
            --p;
        }
        return reinterpret_cast<void*>(p);
    }

    DisplayObject* GetRoot();
};

// src: PC_PDB_2019 0x1420abbf0
DisplayObject* AvmDisplayObj::GetRoot()
{
    if (!this) return 0;
    if (GetAS3Obj() && FUN_1422528b0(GetAS3Obj())) {
        return pDispObj;
    }
    DisplayObject* parent = pDispObj->pParent;
    AvmDisplayObj* next;
    if (parent) {
        AvmDisplayObjBase* avm = parent->GetAvmObjImpl();
        next = avm ? reinterpret_cast<AvmDisplayObj*>(reinterpret_cast<uint8_t*>(avm) - 0x38) : 0;
    } else {
        next = 0;
    }
    return next->GetRoot();
}
}
}
}
}   // namespace f4m_1420abbf0

// @f4 0x1420abcb0
namespace f4m_1420abcb0 {
namespace Scaleform
{
	class String
	{
	public:
		void Clear();
		void operator=(const char* str);
		void* pData;
	};

	namespace GFx
	{
		class MovieDefImpl
		{
		public:
			virtual void Unk00();
			virtual void Unk01();
			virtual void Unk02();
			virtual void Unk03();
			virtual void Unk04();
			virtual void Unk05();
			virtual void Unk06();
			virtual void Unk07();
			virtual void Unk08();
			virtual void Unk09();
			virtual void Unk0A();
			virtual void Unk0B();
			virtual const char* GetFileURL() const;  // 60
		};

		class MovieImpl
		{
		public:
			uint8_t unk00[0x48];
			MovieDefImpl* pMainMovieDef;  // 48
			void* pMainMovie;             // 50
		};

		class URLBuilder
		{
		public:
			static bool ExtractFilePath(String* ppath);
		};

		namespace AS3
		{
			class MovieRoot
			{
			public:
				bool GetRootFilePath(String* ppath) const;

				uint64_t unk00;        // 00
				uint64_t unk08;        // 08
				MovieImpl* pMovieImpl; // 10
			};

			// src: PC_PDB_2019 0x1420abcb0
			bool MovieRoot::GetRootFilePath(String* ppath) const
			{
				if (!pMovieImpl->pMainMovie) {
					ppath->Clear();
					return false;
				}
				*ppath = pMovieImpl->pMainMovieDef->GetFileURL();
				if (!URLBuilder::ExtractFilePath(ppath)) {
					ppath->Clear();
					return false;
				}
				return true;
			}
		}
	}
}
}   // namespace f4m_1420abcb0

// @f4 0x1420abd10
namespace f4m_1420abd10 {
namespace Scaleform
{
namespace GFx
{

class DisplayObject
{
public:
    uint8_t pad00[0x38];
    DisplayObject* parent;
    uint8_t pad40[0x2A];
    uint16_t Flags;
    uint8_t pad6C[1];
    uint8_t Flags6D;
    uint8_t pad6E[0x42];

    bool IsRootMovie() const
    {
        return ((Flags >> 9) & 1) != 0;
    }
};

class DisplayObjContainer : public DisplayObject
{
};

class DisplayObjContainerRoot
{
public:
    DisplayObjContainer* root;
    uint8_t pad08[0x108];
    DisplayObjContainer* fallbackRoot;
};

class ASMovieRootBase
{
public:
    virtual DisplayObjContainer* Unk00();
    virtual DisplayObjContainer* Unk01();
    virtual DisplayObjContainer* Unk02();
    virtual DisplayObjContainer* Unk03();
    virtual DisplayObjContainer* Unk04();
    virtual DisplayObjContainer* Unk05();
    virtual DisplayObjContainer* Unk06();
    virtual DisplayObjContainer* Unk07();
    virtual DisplayObjContainer* Unk08();
    virtual DisplayObjContainer* Unk09();
    virtual DisplayObjContainer* Unk0A();
    virtual DisplayObjContainer* Unk0B();
    virtual DisplayObjContainer* Unk0C();
    virtual DisplayObjContainer* Unk0D();
    virtual DisplayObjContainer* Unk0E();
    virtual DisplayObjContainer* Unk0F();
    virtual DisplayObjContainer* GetRootMovie(DisplayObject* dobj) const;
};

namespace AS3
{

class MovieRoot : public ASMovieRootBase
{
public:
    uint8_t pad08[0x150];
    DisplayObjContainerRoot* pRoot;

    virtual DisplayObjContainer* GetRootMovie(DisplayObject* dobj) const;
};

extern "C" DisplayObjContainer* FUN_1420abbf0(DisplayObject* dobj);

// src: PC_PDB_2019 0x1420abd10
DisplayObjContainer* MovieRoot::GetRootMovie(DisplayObject* dobj) const
{
    if (!dobj)
        return pRoot->fallbackRoot;

    DisplayObjContainer* root = FUN_1420abbf0((DisplayObject*)((uint8_t*)dobj + (uint64_t)dobj->Flags6D * 4));
    if (!root)
        return pRoot->fallbackRoot;

    if (root->IsRootMovie())
        return root;

    return GetRootMovie(root->parent);
}

}
}
}
}   // namespace f4m_1420abd10
