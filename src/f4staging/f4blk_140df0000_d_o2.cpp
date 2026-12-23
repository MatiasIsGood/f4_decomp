// src/f4staging/f4blk_140df0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140dfd140
namespace f4m_140dfd140 {
// Heap-backed formatted string filled by FormatBSString.
class BSString {
public:
    BSString() : data(0), length(0), capacity(0) {}
    char* data;
    uint16_t length;
    uint16_t capacity;
};

// Interned string handle.
struct StringHandle {
    const char* value;
};

// Scene graph object; only the two virtuals used here are named.
class SceneNode {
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
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void SetHidden(bool hidden);
    virtual SceneNode* FindByName(const StringHandle& name);
};

struct ModelEntry;
struct ModelOwner;

struct ModelRoot {
    void* unk00;
    void* resources;
    void* GetResources() const { return resources; }
};

struct ModelHolder {
    ModelRoot* root;
};

extern int DAT_1436e2c58;
extern StringHandle DAT_1458d4f10;
extern StringHandle DAT_1458d4f18;
extern StringHandle DAT_1458d4f68;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

int FormatBSString(BSString* string, const char* format, ...);
ModelEntry* FUN_140db4ea0(ModelOwner* owner, int index);
int FUN_1403fb480(ModelOwner* owner, ModelEntry* entry);
SceneNode* FUN_141c93980(void* resources, StringHandle* name, bool first, bool second);
const char* FUN_141b41fe0(StringHandle* name);
StringHandle* FUN_141b41d40(StringHandle* out, const char* text);
void FUN_141b41e60(StringHandle* handle);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Shows the base part of an entry's model and the numbered parts below the entry's count, hiding the rest.
void FUN_140dfd140(ModelOwner* owner, ModelHolder* holder, int index, SceneNode* node)
{
    ModelEntry* entry = FUN_140db4ea0(owner, index);
    if (!entry || (*((uint8_t*)entry + 0x16c) & 4) == 0)
        return;
    int count = FUN_1403fb480(owner, entry);
    SceneNode* root = node ? node : FUN_141c93980(holder->root->GetResources(), &DAT_1458d4f18, true, true);
    if (!root)
        return;
    SceneNode* base = root->FindByName(DAT_1458d4f68);
    if (base)
        base->SetHidden(false);
    for (int i = 1; i < DAT_1436e2c58; i++) {
        BSString name;
        FormatBSString(&name, "%s%d", FUN_141b41fe0(&DAT_1458d4f10), i);
        StringHandle handle;
        char* buffer = name.data;
        const char* text = buffer ? buffer : "";
        SceneNode* part = root->FindByName(*FUN_141b41d40(&handle, text));
        FUN_141b41e60(&handle);
        if (part)
            part->SetHidden(i >= count);
        if (buffer) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, buffer, 0);
            name.data = 0;
        }
    }
}
}   // namespace f4m_140dfd140

// @f4 0x140dfd2e0
namespace f4m_140dfd2e0 {
extern void FUN_140e0ac90(void*, void*);

// Stand-in (Q5 flagged until include/ has the class).
struct Cls140dfd2e0 {
    char pad1[0x300];       // Q4 debt (0x00-0x2ff)
    void* f300;             // +0x300
};

void FUN_140dfd2e0(Cls140dfd2e0* p1)
{
    if (p1->f300) {
        Cls140dfd2e0* v = p1;
        FUN_140e0ac90(p1, &v);
    }
}
}   // namespace f4m_140dfd2e0
