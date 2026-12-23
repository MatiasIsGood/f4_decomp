// src/f4staging/f4blk_142290000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142299090
namespace f4m_142299090 {
class Allocator_142299090
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_142299090* DAT_146577eb0;
inline Allocator_142299090& GetAllocator_142299090() { return *DAT_146577eb0; }

inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

namespace Scaleform {

class String
{
public:
    struct DataDesc
    {
        volatile long RefCount;         // hidden above
    };
    struct Data
    {
        char pad[8];
        volatile long RefCount;         // 0x08
    };

    String(const char* s);
    ~String() throw()
    {
        Data* d = (Data*)(HeapTypeBits & ~(size_t)3);
        if (AtomicDecrement(&d->RefCount) == 0)
            GetAllocator_142299090().Free(d);
    }

    size_t HeapTypeBits;
};

namespace GFx { namespace Text { class EditorKit; } }

template <class T>
class Ptr
{
public:
    Ptr() throw() : pObject(0) {}
    ~Ptr() throw()
    {
        if (pObject)
            FUN_14210ec90(pObject);
    }
    T* pObject;
    static void FUN_14210ec90(T* p) throw();
};

namespace GFx {

class ASStringNode
{
public:
    const char* pData;
};

class ASString
{
public:
    const char* ToCStr() const { return pNode->pData; }
    ASStringNode* pNode;
};

namespace Text {
class EditorKit
{
public:
    bool SetRestrict(const String& restrStr);
};
}

struct DocView
{
    char pad[0xd8];
    Text::EditorKit* pEditorKit;        // 0xd8
};

class TextField
{
public:
    Ptr<Text::EditorKit> CreateEditorKit();
    bool SetRestrict(const ASString& restrStr);

    char pad00[0xe0];
    DocView* pDocument;                 // 0xe0
};

// src: PC_PDB_2019 0x142299090
bool TextField::SetRestrict(const ASString& restrStr)
{
    if (!pDocument->pEditorKit)
        CreateEditorKit();
    const char* text = restrStr.ToCStr();
    Text::EditorKit* kit = pDocument->pEditorKit;
    return kit->SetRestrict(String(text));
}

}
}
}   // namespace f4m_142299090

// @f4 0x142299930
namespace f4m_142299930 {
struct Manager_142290290;
struct Outer_142297c60;

struct SubComponent_142299930 {
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    void* data;      
};

struct Component_142299930 {
    uint64_t unk00;               
    uint64_t unk08;               
    SubComponent_142299930* sub;  
};

struct MainObject_142299930 {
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
    Component_142299930* component;  
    uint64_t unke8;  
    uint64_t unkf0;  
    uint32_t unkf8;  
    uint32_t flags;  
};

struct Provider_142299930 {
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0a();
    virtual void unk0b();
    virtual void unk0c();
    virtual void unk0d();
    virtual void unk0e();
    virtual void* unk78(MainObject_142299930* object);
};

extern Manager_142290290* DAT_146577eb0;

void FUN_14226e920(void* state, void* source);
void FUN_14226ea00(void* state);
void FUN_14228dbf0(Component_142299930* component, void* state, uint32_t arg3, int64_t arg4);
void FUN_142277550(void* state, void* data);
void FUN_142280090(SubComponent_142299930* sub, void* state);
void* FUN_1421e6400(Outer_142297c60*);
void* FUN_1423f2a90(void*);

struct ColorState_142299930 {
    ColorState_142299930(void* source) { FUN_14226e920(this, source); }
    ~ColorState_142299930() { FUN_14226ea00(this); }

    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint32_t color;  
    uint32_t unk44;  
    uint16_t unk48;  
    uint16_t flags;  
};

static inline void UpdateColor_142299930(ColorState_142299930* state, uint32_t rgb)
{
    uint32_t color = state->color;
    state->flags |= 1;
    state->color = (color & 0xff000000) | (rgb & 0xffffff);
}

void FUN_142299930(MainObject_142299930* object, uint32_t rgb)
{
    ColorState_142299930 state((*reinterpret_cast<Provider_142299930**>(&DAT_146577eb0))->unk78(object));

    UpdateColor_142299930(&state, rgb);
    FUN_14228dbf0(object->component, &state, 0, -1);

    FUN_142277550(&state, object->component->sub->data);

    UpdateColor_142299930(&state, rgb);
    FUN_142280090(object->component->sub, &state);

    object->flags |= 0x10000;
    FUN_1423f2a90(FUN_1421e6400(reinterpret_cast<Outer_142297c60*>(object)));
}
}   // namespace f4m_142299930
