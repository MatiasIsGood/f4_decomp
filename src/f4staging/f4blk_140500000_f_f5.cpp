// src/f4staging/f4blk_140500000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x14050fe60
namespace f4m_14050fe60 {
class ConsoleLog { public: void PrintLine(const char*, ...); };
extern ConsoleLog* DAT_1458e0ae0;

struct MatchResult_14050fe60 {
    uint8_t unk00[0x28];          
    void* key;                    
};

struct Item_14050fe60 {
    virtual void unk00();
    virtual void Release();
    virtual void unk10(); virtual void unk18(); virtual void unk20(); virtual void unk28();
    virtual void unk30(); virtual void unk38(); virtual void unk40(); virtual void unk48();
    virtual void unk50(); virtual void unk58(); virtual void unk60(); virtual void unk68();
    virtual void unk70(); virtual void unk78(); virtual void unk80(); virtual void unk88();
    virtual void unk90(); virtual void unk98(); virtual void unkA0(); virtual void unkA8();
    virtual void unkB0(); virtual void unkB8(); virtual void unkC0(); virtual void unkC8();
    virtual void unkD0(); virtual void unkD8(); virtual void unkE0(); virtual void unkE8();
    virtual void unkF0(); virtual void unkF8(); virtual void unk100(); virtual void unk108();
    virtual void unk110(); virtual void unk118(); virtual void unk120(); virtual void unk128();
    virtual void unk130(); virtual void unk138(); virtual void unk140(); virtual void unk148();
    virtual void unk150();
    virtual MatchResult_14050fe60* getKey();

    long refCount;                
    uint8_t unk0C[0x1C];          
};

typedef BSSimpleList<Item_14050fe60*> ImageSpaceList;

struct Registry_14050fe60 {
    uint8_t unk00[0xa0];          
    ImageSpaceList list;
};

extern Registry_14050fe60* DAT_145aa4288;

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER*, const char*, unsigned&, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, ...);
    static bool IsImageSpaceActiveFunction(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, float&, unsigned&);
};

class ImageSpaceRef {
public:
    Item_14050fe60* item;
    ImageSpaceRef(Item_14050fe60* p) : item(p) { if (p) _InterlockedIncrement(&p->refCount); }
    ~ImageSpaceRef() { if (item && !_InterlockedDecrement(&item->refCount)) item->Release(); }
};

// src: PC_PDB_2019 0x14050fe60
bool Script::IsImageSpaceActiveFunction(const SCRIPT_PARAMETER* parameters, const char* compiled, TESObjectREFR* ref, TESObjectREFR* container, Script* script, ScriptLocals* locals, float& output, unsigned& offset)
{
    float fstrength = 1.0f;
    void* pmod = 0;
    output = 0.0f;

    if (!ParseParameters(parameters, compiled, offset, ref, container, script, locals, &pmod, &fstrength))
        return false;

    Registry_14050fe60* registry = DAT_145aa4288;
    ImageSpaceList* node = &registry->list;
    if (node) {
        do {
            ImageSpaceRef current(node->m_item);
            if (current.item) {
                MatchResult_14050fe60* result = current.item->getKey();
                if (result && result->key == pmod) {
                    output = 1.0f;
                    break;
                }
            }
            node = node->m_pkNext;
        } while (node);
    }

    if (output != 0.0f) DAT_1458e0ae0->PrintLine("ImageSpace is active ");
    else DAT_1458e0ae0->PrintLine("ImageSpace is not active ");
    return true;
}
}   // namespace f4m_14050fe60
