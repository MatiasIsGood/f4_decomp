// src/f4staging/f4blk_141d90000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141d91060
namespace f4m_141d91060 {
// True when the named object under `root` (or `root` itself when no name is given or nothing has that name) has a
// positive value at +0x88. Looks the name up with the node's virtual GetObjectByName (slot 46). Real names unknown.

// src: symbol map (BSFixedString constructor and destructor are bound)
class BSFixedString
{
public:
    BSFixedString(const char* string) throw();
    ~BSFixedString() throw();

    const char* data;
};

// src: RTTI (NiAVObject)
class NiAVObject141d91060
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
    virtual void Unk45();
    virtual NiAVObject141d91060* GetObjectByName(const BSFixedString& name) throw();   // slot 46

    char unk08[0x88 - 0x08];
    float unk88;   // 88
};

struct Query141d91060
{
    bool IsPositive(NiAVObject141d91060* root, const char* name) throw();
};

bool Query141d91060::IsPositive(NiAVObject141d91060* root, const char* name) throw()
{
    if (root) {
        NiAVObject141d91060* object;
        if (name) {
            object = root->GetObjectByName(BSFixedString(name));
            if (!object)
                object = root;
        } else {
            object = root;
        }
        if (object->unk88 > 0.0f)
            return true;
        return false;
    }
    return false;
}
}   // namespace f4m_141d91060

// @f4 0x141d910d0
namespace f4m_141d910d0 {
class Str_FUN_141b41e60;
Str_FUN_141b41e60* FUN_141b41d40(Str_FUN_141b41e60* self, const char* s) throw();
class Str_FUN_141b41e60
{
public:
    const char* data;
};

void FUN_141b41e60(Str_FUN_141b41e60* self) throw();

class Node_141d910d0
{
public:
    char pad[0x98];
    float value;    // 0x98
};

class Obj_141d910d0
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual Node_141d910d0* Lookup(Str_FUN_141b41e60* name) throw();   // slot 46
};

bool FUN_141d910d0(void* self, Obj_141d910d0* obj, const char* name)
{
    bool result = false;
    if (obj)
    {
        Node_141d910d0* node;
        if (name)
        {
            Str_FUN_141b41e60 tmp;
            node = obj->Lookup(FUN_141b41d40(&tmp, name));
            FUN_141b41e60(&tmp);
            if (!node)
                node = (Node_141d910d0*)obj;
        }
        else
            node = (Node_141d910d0*)obj;
        result = 0.0f < node->value;
    }
    return result;
}
}   // namespace f4m_141d910d0
