// src/f4staging/f4blk_142270000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142275040
namespace f4m_142275040 {
extern "C" void FUN_14210ecb0(void*);

namespace Scaleform {
namespace Render {
class TreeContainer;
class TreeNode {
public:
    char pad_00[0x20];
    TreeContainer* pParent;
};
class TreeContainer : public TreeNode {
public:
    size_t GetSize() const;
    void Remove(unsigned __int64, unsigned __int64);
};
}

namespace GFx {
class DisplayObjectBase {
public:
    char pad_v[0x6a];
    unsigned char Flags;
    char pad_tail[5];
};

class InteractiveObject : public DisplayObjectBase {
public:
    char pad_io[0xd8 - 0x70];
};

typedef void (*PFN)(DisplayObjectBase*);

class ButtonDef;

class Button : public InteractiveObject {
public:
    struct Entry {
        DisplayObjectBase* p;
        char pad[8];
    };
    struct StateCharacters {
        Entry* m_entries;
        size_t m_count;
        char pad[16];
    };

    ButtonDef* pDef;
    StateCharacters States[4];
    int LastMouseFlags;
    int mMouseFlags;
    int MouseState;

    // src: PC_PDB_2019 0x142275040
    virtual void RemoveDisplayObject(DisplayObjectBase* chToRemove);
};
}
}

void Scaleform::GFx::Button::RemoveDisplayObject(Scaleform::GFx::DisplayObjectBase* chToRemove)
{
    size_t z = 0;
    StateCharacters* sc = States;
    for (size_t n = 4; n; --n, ++sc) {
        size_t i = z;
        if (i >= sc->m_count) continue;
        size_t off = z;
        do {
            DisplayObjectBase* ch = *(DisplayObjectBase**)((char*)*((Entry**)&sc->m_entries) + off);
            if (ch) {
                unsigned char f = ch->Flags;
                unsigned char s = f >> 7;
                unsigned char* q = &s;
                DisplayObjectBase* match = ((*q) & 1) ? ch : 0;
                if (match == chToRemove) {
                    PFN* vt = *(PFN**)match;
                    vt[0x258 / 8](match);
                    DisplayObjectBase** slot = (DisplayObjectBase**)((char*)*((Entry**)&sc->m_entries) + off);
                    if (*slot) FUN_14210ecb0(*slot);
                    *slot = 0;
                }
            }
            ++i;
            off += 0x10;
        } while (i < sc->m_count);
    }
}
}   // namespace f4m_142275040

// @f4 0x142275100
namespace f4m_142275100 {
struct Character;

struct Entry
{
    Character* pCharacter;
    void* unk8;
};

struct StateGroup
{
    Entry* data;
    unsigned __int64 size;
};

struct Character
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
};

struct Button
{
    void FUN_142275100();
};

void Button::FUN_142275100()
{
    *(uint32_t*)((uint8_t*)this + 0x160) = 0;
    *(uint32_t*)((uint8_t*)this + 0x164) = 0;
    *(uint32_t*)((uint8_t*)this + 0x168) = 0;
    *((uint8_t*)this + 0xc0) = 0;

    StateGroup* group = (StateGroup*)((uint8_t*)this + 0xe8);
    for (__int64 outer = 4; outer != 0; outer--)
    {
        for (unsigned __int64 i = 0; i < group->size; i++)
        {
            Character* c = group->data[i].pCharacter;
            if (c != 0)
            {
                c->vf70();
            }
        }
        group = (StateGroup*)((uint8_t*)group + 0x20);
    }
}
}   // namespace f4m_142275100

// @f4 0x142275270
namespace f4m_142275270 {
struct Object_142275270 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278(uint8_t flag);
};

struct Slot_142275270 {
    Object_142275270* entry;
    uint64_t unk08;
};

struct Group_142275270 {
    Slot_142275270* slots;
    uint64_t count;
    uint64_t unk10;
    uint64_t unk18;
};

struct Owner_142275270 {
    uint8_t unk00[0xb8];
    uint32_t flags;          
    uint8_t unkBC[0x2c];
    Group_142275270 groups[4]; 
};

void FUN_142275270(Owner_142275270* owner, uint8_t flag)
{
    owner->flags = (owner->flags & 0xfff0ffff) | ((flag & 0xf) << 16);

    for (int g = 0; g < 4; ++g)
    {
        Group_142275270* group = &owner->groups[g];
        for (uint64_t i = 0; i < group->count; ++i)
        {
            Object_142275270* entry = group->slots[i].entry;
            if (entry)
                entry->unk278(flag);
        }
    }
}
}   // namespace f4m_142275270

// @f4 0x142275310
namespace f4m_142275310 {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    char pad00[0x2f80];
    unsigned long Flags;        // 0x2f80
    bool IsAdvanceAllowedFlag() const { return (Flags >> 11) & 1; }
};

struct MovieRoot
{
    char pad00[0x10];
    MovieImpl* pMovie;          // 0x10
};

class DisplayObjectBase
{
public:
    virtual void v000();
protected:
    void SetVisibleFlag(bool visible);
};

class InteractiveObject;

class DisplayObjContainer;

class Button;

class InteractiveObject : public DisplayObjectBase
{
public:
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual void v02e();
    virtual void v02f();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v03a();
    virtual void v03b();
    virtual void v03c();
    virtual void v03d();
    virtual void v03e();
    virtual void v03f();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v04a();
    virtual void v04b();
    virtual void v04c();
    virtual void v04d();
    virtual void v04e();
    virtual void v04f();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v05a();
    virtual void v05b();
    virtual void v05c();
    virtual void v05d();
    virtual void v05e();
    virtual void v05f();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void ParentVisibilityChanged();   // 0x340
    template <class T> void ModifyOptimizedPlayListLocal();

    bool IsNoAdvanceLocal() const { return (Flags >> 3) & 1; }
    void SetNoAdvanceLocal(bool b)
    {
        if (b)
            Flags |= 0x8;
        else
            Flags &= ~0x8u;
    }

    char pad08[0x20 - 0x08];
    MovieRoot* pRoot;           // 0x20
    char pad28[0x38 - 0x28];
    InteractiveObject* pParent; // 0x38
    char pad40[0xb8 - 0x40];
    unsigned long Flags;        // 0xb8
};

class Button : public InteractiveObject
{
public:
    // src: PC_PDB_2019 0x142275310
    virtual void SetVisible(bool visible);
};

void Button::SetVisible(bool visible)
{
    SetVisibleFlag(visible);
    MovieImpl* pMovie = pRoot->pMovie;
    if (pMovie)
    {
        bool noAdvance = !visible && pMovie->IsAdvanceAllowedFlag();
        if (noAdvance != IsNoAdvanceLocal())
        {
            SetNoAdvanceLocal(noAdvance);
            ModifyOptimizedPlayListLocal<Button>();
            if (pParent && !pParent->IsNoAdvanceLocal())
                ParentVisibilityChanged();
        }
    }
}

}}
}   // namespace f4m_142275310

// @f4 0x1422753b0
namespace f4m_1422753b0 {
struct Result_1422753b0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8(uint32_t value);
};

struct Object_1422753b0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual Result_1422753b0 *unk18();
};

struct Holder_1422753b0
{
    uint8_t unk00[0x6d];
    uint8_t index;                  
    uint8_t unk6e[0x168 - 0x6e];
    uint32_t value;                 
};

void FUN_1422753b0(Holder_1422753b0 *holder)
{
    uint8_t index = holder->index;
    if (index)
    {
        uint64_t slotIndex = index;
        Object_1422753b0 *object = (Object_1422753b0 *)((uint8_t *)holder + slotIndex * 4);
        Result_1422753b0 *result = object->unk18();
        result->unkc8(holder->value);
    }
}
}   // namespace f4m_1422753b0

// @f4 0x1422753f0
namespace f4m_1422753f0 {
extern "C" {
void FUN_1420cad90(void* self, void* array, unsigned __int64 newSize);
void FUN_14210ecb0(void* pObject);
void FUN_1421ceb60(void* container, int index, unsigned __int64 count);
}

namespace Scaleform {
namespace GFx {

struct DisplayObjectVtbl
{
    void* slots0[0x228 / 8];
    void* (__fastcall* GetRenderContainer)(void* object);  // +0x228
    void* slots1[(0x250 - 0x230) / 8];
    bool (__fastcall* IsCharacter)(void* object);          // +0x250
    void (__fastcall* UnloadCharacter)(void* object);      // +0x258
};

struct DisplayObjectBase
{
    char pad0[0x6a];
    unsigned short flags;  // +0x6a

};

struct CharToRec
{
    DisplayObjectBase* pObject;
    char pad0[8];
};

struct ArrayData
{
    CharToRec* Data;
    unsigned __int64 Size;
};

struct TreeNode
{
    char pad0[0x20];
    void* field20;
};

struct NodeInfo
{
    char pad0[0x90];
    void* flag;     // +0x90
    void* field98;  // +0x98
};

struct StateCharacters
{
    TreeNode* field0;  // +0x00
    ArrayData Characters;  // +0x08
    char pad0[8];
};

class Button
{
public:
    enum ButtonState : int
    {
        ButtonUp = 0,
        ButtonOver = 1,
        ButtonDown = 2,
        ButtonDisabled = 3
    };

    void UnloadCharactersForState(ButtonState state);

    char pad0[0xe0];
    StateCharacters States[4];
};

void Button::UnloadCharactersForState(ButtonState state)  // src: PC_PDB_2019 0x1422753f0
{
    unsigned __int64 v2 = 0;
    unsigned __int64 count = 0;
    ArrayData* characters = &this->States[state].Characters;

    if (characters->Size > 0)
    {
        __int64 offset = 0;
        do
        {
            DisplayObjectBase* object = *(DisplayObjectBase**)((char*)characters->Data + offset);
            DisplayObjectBase* candidate = (((unsigned char)((unsigned int)object->flags >> 7)) & 1) ? object : nullptr;
            if (candidate != nullptr && ((DisplayObjectVtbl*)*(void**)object)->IsCharacter(object))
                ((DisplayObjectVtbl*)*(void**)object)->UnloadCharacter(object);

            CharToRec* data = characters->Data;
            DisplayObjectBase* old = *(DisplayObjectBase**)((char*)data + offset);
            if (old != nullptr)
                FUN_14210ecb0(old);
            *(void**)((char*)data + offset) = nullptr;
            ++count;
            offset += 0x10;
        } while (count < characters->Size);
    }

    FUN_1420cad90(characters, characters, 0);

    TreeNode* node = this->States[state].field0;
    if (node != nullptr)
    {
        unsigned __int64 page = (unsigned __int64)node & 0xFFFFFFFFFFFFF000ull;
        void* base = *(void**)((char*)page + 0x20);
        unsigned int slot = (unsigned int)(((__int64)((unsigned __int64)node - page - 56)) / 56);
        NodeInfo* info = *(NodeInfo**)((char*)base + (size_t)slot * 8 + 0x28);
        void* flag = info->flag;
        if (flag != nullptr)
        {
            if (((unsigned __int64)flag & 1) != 0)
                v2 = *(unsigned __int64*)(((unsigned __int64)flag & ~1ull) + 8);
            else
            {
                v2 = (info->field98 != nullptr) ? 1 : 0;
                ++v2;
            }
        }
        FUN_1421ceb60(node, 0, v2);
        if (this->States[state].field0->field20 != nullptr)
        {
            void* render = ((DisplayObjectVtbl*)*(void**)this)->GetRenderContainer(this);
            FUN_1421ceb60(render, 0, 1);
        }
    }
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422753f0

// @f4 0x142275860
namespace f4m_142275860 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

class MsgFormat;
class String;

struct StackMemPool {
    MemoryHeap* pHeap;        // +0x000
    char Buff[512];           // +0x008
    char* BuffPtr;            // +0x208
    unsigned __int64 BuffSize; // +0x210

    void* Alloc(unsigned __int64 size) {
        if (BuffSize >= size) {
            void* ptr = BuffPtr;
            BuffPtr = reinterpret_cast<char*>(((reinterpret_cast<unsigned __int64>(BuffPtr + size - 1) & ~7ULL) + 8));
            unsigned __int64 used = static_cast<unsigned __int64>(BuffPtr - Buff);
            BuffSize = (used < 512) ? (512 - used) : 0;
            return ptr;
        }
        if (pHeap) {
            return pHeap->Alloc(size, 8, 0);
        }
        return DAT_146577eb0->Alloc(size, 8, 0);
    }
};

class Formatter {
public:
    char pad00[0x28];
    void* operator new(unsigned __int64 size, StackMemPool& pool) {
        return pool.Alloc(size);
    }
    void operator delete(void*, StackMemPool&) {}
};

class StrFormatter : public Formatter {
public:
    StrFormatter(MsgFormat& f, const String& v) throw();
};

class MsgFormat {
public:
    char pad00[0x09];
    unsigned char DataSize; // +0x09
    char pad0a[0x1d6];
    StackMemPool MemPool;   // +0x1e0

private:
    bool NextFormatter();
    void Bind(Formatter* f, bool allocated);

public:
    void FormatD1_142275860(const String& v);
};

void MsgFormat::FormatD1_142275860(const String& v) {
    while (NextFormatter()) {
        Bind(new (MemPool) StrFormatter(*this, v), true);
    }
    ++DataSize;
}

}
}   // namespace f4m_142275860

// @f4 0x142275950
namespace f4m_142275950 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

class MsgFormat;
class String;

struct StackMemPool {
    MemoryHeap* pHeap;        // +0x000
    char Buff[512];           // +0x008
    char* BuffPtr;            // +0x208
    unsigned __int64 BuffSize; // +0x210

    void* Alloc(unsigned __int64 size) {
        if (BuffSize >= size) {
            void* ptr = BuffPtr;
            BuffPtr = reinterpret_cast<char*>(((reinterpret_cast<unsigned __int64>(BuffPtr + size - 1) & ~7ULL) + 8));
            unsigned __int64 used = static_cast<unsigned __int64>(BuffPtr - Buff);
            BuffSize = (used < 512) ? (512 - used) : 0;
            return ptr;
        }
        if (pHeap) {
            return pHeap->Alloc(size, 8, 0);
        }
        return DAT_146577eb0->Alloc(size, 8, 0);
    }
};

class Formatter {
public:
    char pad00[0x28];
    void* operator new(unsigned __int64 size, StackMemPool& pool) {
        return pool.Alloc(size);
    }
    void operator delete(void*, StackMemPool&) {}
};

class StrFormatter : public Formatter {
public:
    StrFormatter(MsgFormat& f, const String& v) throw();
};

class MsgFormat {
public:
    char pad00[0x09];
    unsigned char DataSize; // +0x09
    char pad0a[0x1d6];
    StackMemPool MemPool;   // +0x1e0

private:
    bool NextFormatter();
    void Bind(Formatter* f, bool allocated);

public:
    void FUN_142275950(const String& v);
};

void MsgFormat::FUN_142275950(const String& v) {
    while (NextFormatter()) {
        Bind(new (MemPool) StrFormatter(*this, v), true);
    }
    ++DataSize;
}

}
}   // namespace f4m_142275950

// @f4 0x142275a40
namespace f4m_142275a40 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

class MsgFormat;

struct StackMemPool {
    MemoryHeap* pHeap;        // +0x000
    char Buff[512];           // +0x008
    char* BuffPtr;            // +0x208
    unsigned __int64 BuffSize; // +0x210

    void* Alloc(unsigned __int64 size) {
        if (BuffSize >= size) {
            void* ptr = BuffPtr;
            BuffPtr = reinterpret_cast<char*>(((reinterpret_cast<unsigned __int64>(BuffPtr + size - 1) & ~7ULL) + 8));
            unsigned __int64 used = static_cast<unsigned __int64>(BuffPtr - Buff);
            BuffSize = (used < 512) ? (512 - used) : 0;
            return ptr;
        }
        if (pHeap) {
            return pHeap->Alloc(size, 8, 0);
        }
        return DAT_146577eb0->Alloc(size, 8, 0);
    }
};

class Formatter {
public:
    char pad00[0x30];
    void* operator new(unsigned __int64 size, StackMemPool& pool) {
        return pool.Alloc(size);
    }
    void operator delete(void*, StackMemPool&) {}
};

class BoolFormatter : public Formatter {
public:
    BoolFormatter(MsgFormat& f, bool v) throw();
};

class MsgFormat {
public:
    char pad00[0x09];
    unsigned char DataSize; // +0x09
    char pad0a[0x1d6];
    StackMemPool MemPool;   // +0x1e0

private:
    bool NextFormatter();
    void Bind(Formatter* f, bool allocated);

public:
    void FormatD1_142275a40(const bool& v);
};

void MsgFormat::FormatD1_142275a40(const bool& v) {
    while (NextFormatter()) {
        Bind(new (MemPool) BoolFormatter(*this, v), true);
    }
    ++DataSize;
}

}
}   // namespace f4m_142275a40

// @f4 0x142275b30
namespace f4m_142275b30 {
extern void FUN_142275b50(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_142275b30(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  FUN_142275b50((uint64_t)(argument1), (uint64_t)(0), (uint64_t)(*(uint64_t *)(argument1 + 8)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_142275b30

// @f4 0x142275b50
namespace f4m_142275b50 {
namespace Scaleform { namespace Render { namespace Text { struct Paragraph; } } }

struct ParagraphPtrWrapper142275b50 {
    Scaleform::Render::Text::Paragraph* ptr;
};

struct ArrayData142275b50 {
    ParagraphPtrWrapper142275b50* data;
    uint8_t pad08[0x10];
};

struct ArrayLH142275b50 {
    ArrayData142275b50 data;
};

namespace Scaleform { namespace Alg {

// src: PC_PDB_2019 0x142275b50
uint64_t LowerBoundSliced(const ArrayLH142275b50& arr, uint64_t start, uint64_t end, const uint64_t& val,
                          int (*less)(const Scaleform::Render::Text::Paragraph*, uint64_t))
{
    int64_t count = static_cast<int64_t>(end - start);
    uint64_t result = start;
    if (count > 0) {
        do {
            int64_t half = count >> 1;
            uint64_t middle = static_cast<uint64_t>(half) + result;
            Scaleform::Render::Text::Paragraph* item = arr.data.data[middle].ptr;
            if (less(item, val)) {
                result = middle + 1;
                count -= half + 1;
            } else {
                count = half;
            }
        } while (count > 0);
    }
    return result;
}

} }
}   // namespace f4m_142275b50

// @f4 0x142275bf0
namespace f4m_142275bf0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_142278220(Object*, void*, void*);

void* FUN_142275bf0(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    FUN_142278220(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_142275bf0

// @f4 0x142275c60
namespace f4m_142275c60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_142278220(Object*, void*, void*);

void* FUN_142275c60(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    FUN_142278220(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_142275c60

// @f4 0x142275d30
namespace f4m_142275d30 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_142278220(Object*, void*, void*);

void* FUN_142275d30(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    FUN_142278220(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_142275d30

// @f4 0x142275ea0
namespace f4m_142275ea0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_142278220(Object*, void*, void*);

void* FUN_142275ea0(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    FUN_142278220(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_142275ea0

// @f4 0x142275f80
namespace f4m_142275f80 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142275f80
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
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
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
struct AllocInfo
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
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
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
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
namespace Scaleform {
class String
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
};
}
namespace Scaleform {
class Range
{
public:
    SPInt    Index;
    UPInt    Length;
    SPInt LastIndex() const { return Index + Length - 1; }
    bool    Contains(SPInt index) const         { return (index >= Index && index <= LastIndex()); }
};
template <class T>
class RangeData : public Range
{
    T       Data;
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
    UPInt FindNearestRangeIndex(SPInt index) const;
public:
    typedef RangeData<T>                            TypedRangeData;
    typedef Array                                   RangeArrayType;
    RangeArrayType Ranges;
    const TypedRangeData& operator[](UPInt position) const { return Ranges[position]; }
    UPInt Count() const { return Ranges.GetSize(); }
    class ConstIterator
    {
        friend class RangeDataArray<T, Array>;
        const RangeDataArray<T, Array>* pArray;
        SPInt                           Index;
        explicit ConstIterator(const RangeDataArray<T, Array>& arr) : pArray(&arr), Index(0) {}
    public:
        ConstIterator(const ConstIterator& it) : pArray(it.pArray), Index(it.Index) {}
        ConstIterator& operator++()
        {
            if (Index < (SPInt)pArray->Count())
                ++Index;
            return *this;
        }
        const TypedRangeData* operator->() const { return &(*pArray)[Index]; }
        ConstIterator operator+(SPInt delta) const
        {
            ConstIterator it(*this);
            if (Index + delta < 0)
                it.Index = 0;
            else if (UPInt(Index + delta) >= pArray->Count())
                it.Index = pArray->Count() - 1;
            else
                it.Index += delta;
            return it;
        }
        bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->Count(); }
    };
    ConstIterator Begin() const { return ConstIterator(*this); }
    ConstIterator GetIteratorByNearestIndex(SPInt index) const;
};
template <class T, class Array>
typename RangeDataArray<T, Array>::ConstIterator RangeDataArray<T, Array>::GetIteratorByNearestIndex(SPInt index) const
{
    return Begin() + FindNearestRangeIndex(index);
}
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    void AddRef() const  ;
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    };
public:
    struct CharacterInfo
    {
        Ptr<TextFormat>     pFormat;
        UPInt               Index;
        wchar_t             Character;
        CharacterInfo() : pFormat(0), Index(0), Character(0) {}
    };
    class CharactersIterator
    {
        CharacterInfo                       PlaceHolder;
        const TextFormatArrayType*          pFormatInfo;
        TextFormatArrayType::ConstIterator  FormatIterator;
        const TextBuffer*                   pText;
        UPInt                               CurTextIndex;
    public:
        CharactersIterator(const Paragraph* pparagraph, UPInt index);
    };
private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
Paragraph::CharactersIterator::CharactersIterator(const Paragraph* pparagraph, UPInt index) :
pFormatInfo(&pparagraph->FormatInfo), FormatIterator(pFormatInfo->GetIteratorByNearestIndex(index)),
pText(&pparagraph->Text), CurTextIndex(index)
{
    if (!FormatIterator.IsFinished())
    {
        if (!FormatIterator->Contains(index) && (int)index > FormatIterator->Index)
        {
            ++FormatIterator;
        }
    }
}
}}}
}   // namespace f4m_142275f80
