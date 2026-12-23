// src/f4staging/f4blk_1421a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421a22f0
namespace f4m_1421a22f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
namespace GFx
{

struct ASStringNode
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

class ASConstString
{
public:
    ASStringNode* node;
    ASStringNode* ToLowerNode(void) const;
};

class ASString : public ASConstString
{
public:
    ASString(ASStringNode* sourceNode) { ++sourceNode->unknown018; node = sourceNode; }
    ASString FUN_1421a22f0(void) const;
};

}
}

Scaleform::GFx::ASString Scaleform::GFx::ASString::FUN_1421a22f0(void) const
{
    return Scaleform::GFx::ASString(ToLowerNode());
}
}   // namespace f4m_1421a22f0

// @f4 0x1421a24a0
namespace f4m_1421a24a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
};

void FUN_142124340(void*, void*, int);

void FUN_1421a24a0(Object* apArg1, void* apArg2)
{
    FUN_142124340(apArg2, apArg1->m40->m0, apArg1->m40->m20);
}
}   // namespace f4m_1421a24a0

// @f4 0x1421a24c0
namespace f4m_1421a24c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
};

void FUN_142124340(void*, void*, int);

void FUN_1421a24c0(Object* apArg1, void* apArg2)
{
    FUN_142124340(apArg2, apArg1->m58->m0, apArg1->m58->m20);
}
}   // namespace f4m_1421a24c0

// @f4 0x1421a24e0
namespace f4m_1421a24e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class StringBuffer;

class XMLComment {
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
    virtual void unknown0c8(StringBuffer& buffer, long indent, uint32_t reserved, uint64_t options);
};

void FUN_1421a24e0(XMLComment* object, StringBuffer& buffer, long indent)
{
    object->unknown0c8(buffer, indent, 0, 0);
}

}
}
}
}
}
}   // namespace f4m_1421a24e0

// @f4 0x1421a2500
namespace f4m_1421a2500 {
struct Child_1421a2500 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0(void* arg, uint32_t value) = 0;
    virtual void unkc8() = 0;
    virtual uint32_t unkd0() = 0;
};

struct Object_1421a2500 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8(void* arg, uint32_t value, uint32_t extra, uint64_t index) = 0;
    uint8_t unk08Pad[0x80]; 
    Child_1421a2500** children; 
    uint64_t childCount; 
};

bool FUN_142194c30(Object_1421a2500* object, void* arg, uint32_t value);

void FUN_1421a2500(Object_1421a2500* object, void* arg, uint32_t value)
{
    if (FUN_142194c30(object, arg, value)) {
        uint64_t count = object->childCount;
        for (uint64_t index = 0; index < count; ++index) {
            Child_1421a2500* child = object->children[index];
            if (child->unkd0() == 2)
                child->unkc0(arg, value);
        }
    } else {
        object->unkc8(arg, value, 0, 0);
    }
}
}   // namespace f4m_1421a2500

// @f4 0x1421a25c0
namespace f4m_1421a25c0 {
extern char DAT_142c4bb83;

struct CheckResult_1421a25c0
{
    uint8_t ok;
};

struct StringBuffer_1421a25c0
{
    char* data;                       
    uint64_t length;                  
    uint64_t unk10;                   
    uint64_t unk18;                   
    uint64_t unk20;                   
    uint64_t unk28;                   
};

struct Value_1421a25c0
{
    uint32_t flags;                   
    uint32_t unk04;                   
    uint64_t unk08;                   
    void* object;                     
    uint64_t unk18;                   
};

struct HashTable_1421a25c0
{
    uint8_t* nodes;                   
};

struct ASStringNode_1421a25c0
{
    const char* text;                 
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint32_t refCount;                
};

struct ASString_1421a25c0
{
    ASStringNode_1421a25c0* node;     
};

struct StringManagerHolder_1421a25c0
{
    uint64_t unk00[65];               
    void* manager;                    
};

struct GlobalData_1421a25c0
{
    uint64_t unk00[2];                
    StringManagerHolder_1421a25c0* stringManager; 
    uint64_t unk18[3];                
    void* heap;                       
};

struct VMHolder_1421a25c0
{
    uint64_t unk00[16];               
    GlobalData_1421a25c0* global;     
};

struct Array_1421a25c0
{
    uint64_t unk00[5];                
    VMHolder_1421a25c0* vm;           
    uint64_t unk30[2];                
    uint64_t length;                  
    uint64_t sparseMin;               
    uint64_t sparseMax;               
    Value_1421a25c0 defaultValue;     
    Value_1421a25c0* denseData;       
    uint64_t denseCount;              
    uint64_t unk88[2];                
    HashTable_1421a25c0 hash;         
};

void FUN_142122f90(StringBuffer_1421a25c0* buffer, void* heap);
void FUN_142123710(StringBuffer_1421a25c0* buffer);
void FUN_142124340(StringBuffer_1421a25c0* buffer, const char* text, int64_t length);
int64_t FUN_142161fd0(const HashTable_1421a25c0* hash, const uint64_t* key);
CheckResult_1421a25c0* FUN_142087eb0(const Value_1421a25c0* value, CheckResult_1421a25c0* result,
                                     StringBuffer_1421a25c0& buffer);
ASStringNode_1421a25c0* FUN_1421ac390(void* manager, const char* text, uint64_t length);

struct FunIdx { uint64_t v; };
union SlotU { uint64_t u; int64_t s; };

ASString_1421a25c0* FUN_1421a25c0(Array_1421a25c0* array, ASString_1421a25c0* result,
                                  const ASString_1421a25c0* separator)
{
    StringBuffer_1421a25c0 buffer;
    FUN_142122f90(&buffer, array->vm->global->heap);

    FunIdx index = {0};
    for (; index.v < array->length; ++index.v)
    {
        CheckResult_1421a25c0 status;

        if (index.v != 0)
            FUN_142124340(&buffer, separator->node->text, -1);

        uint64_t key = index.v;

        const Value_1421a25c0* value;
        if (index.v < array->denseCount)
        {
            value = &array->denseData[index.v];
        }
        else if (index.v >= array->sparseMin && index.v <= array->sparseMax)
        {
            SlotU slotU; slotU.s = FUN_142161fd0(&array->hash, &key);
            uint64_t slot = slotU.u;
            if (slotU.s < 0)
            {
                value = &array->defaultValue;
            }
            else
            {
                uint8_t* node = array->hash.nodes + 0x20 + slot * 0x38;
                if (!node)
                {
                    value = &array->defaultValue;
                }
                else
                {
                    const Value_1421a25c0* candidate = reinterpret_cast<const Value_1421a25c0*>(node + 8);
                    if (candidate)
                        value = candidate;
                    else
                        value = &array->defaultValue;
                }
            }
        }
        else
        {
            value = &array->defaultValue;
        }

        uint32_t type = value->flags & 0x1f;
        if (type != 0)
        {
            if (!((type >= 0xc && type <= 0xf || type == 0xa) && value->object == 0))
            {
                if (!FUN_142087eb0(value, &status, buffer)->ok)
                    break;
            }
        }
    }

    const char* text = buffer.data ? buffer.data : &DAT_142c4bb83;
    StringManagerHolder_1421a25c0* holder = array->vm->global->stringManager;
    void* mgr = holder->manager;
    ASStringNode_1421a25c0* node = FUN_1421ac390(mgr, text, buffer.length);
    ++node->refCount;
    result->node = node;
    FUN_142123710(&buffer);
    return result;
}
}   // namespace f4m_1421a25c0

// @f4 0x1421a2720
namespace f4m_1421a2720 {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    uintptr_t unk00;
    uintptr_t unk08;
    uintptr_t unk10;
    int32_t refCount;    // 0x18
    int32_t unk1C;
};

class ASConstString
{
public:
    ASStringNode* ToUpperNode() const;

    ASStringNode* pNode;    // 0x00
};

class ASString : public ASConstString
{
public:
    ASString ToUpper() const;
};

// src: PC_PDB_2019 0x1421a2720
ASString ASString::ToUpper() const
{
    ASString str;
    ASStringNode* node = ToUpperNode();
    ++node->refCount;
    str.pNode = node;
    return str;
}

}}
}   // namespace f4m_1421a2720

// @f4 0x1421a2740
namespace f4m_1421a2740 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class Object;

    bool IsXMLObject(Object* object);
    bool IsXMLListObject(Object* object);

    template <class T>
    struct SPtr
    {
        T* pObject;

        operator T*() const { return pObject; }
    };

    class Value
    {
    public:
        uint32_t Flags;
        uint64_t Bonus;
        Object* VObj;

        int GetKind() const { return Flags & 0x1f; }
        bool IsObject() const { int kind = GetKind(); return kind >= 12 && kind <= 15; }
        Object* GetObject() const { return VObj; }
    };

    inline bool IsXMLObject(const Value& value) { return value.IsObject() && IsXMLObject(value.GetObject()); }
    inline bool IsXMLListObject(const Value& value) { return value.IsObject() && IsXMLListObject(value.GetObject()); }

namespace Instances
{
namespace fl
{
    class XML;

    struct XMLArray
    {
        SPtr<XML>* Data;
        uint64_t Size;
        uint64_t Policy;

        uint64_t GetSize() const { return Size; }
        const SPtr<XML>& operator[](uint64_t index) const { return Data[index]; }
    };

    // Only the list storage of an XMLList is read here; it sits at +0x58 in the instance.
    inline const XMLArray& GetXMLListItems(Object* list)
    {
        return *reinterpret_cast<const XMLArray*>(reinterpret_cast<const char*>(list) + 0x58);
    }

    class XMLElement
    {
    public:
        XML* ToXML(const Value& value) const;
    };

    // Returns the XML instance held by value, or the single element of a one-item XMLList.
    // src: PC_PDB_2019 0x1421a2740
    XML* XMLElement::ToXML(const Value& value) const
    {
        if (IsXMLObject(value))
            return reinterpret_cast<XML*>(value.GetObject());
        if (IsXMLListObject(value))
        {
            const XMLArray& items = GetXMLListItems(value.GetObject());
            if (items.GetSize() == 1)
                return items[0];
        }
        return 0;
    }
}
}
}
}
}
}   // namespace f4m_1421a2740

// @f4 0x1421a27b0
namespace f4m_1421a27b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
};

void FUN_142124340(void*, void*, int);

void FUN_1421a27b0(Object* apArg1, void* apArg2)
{
    FUN_142124340(apArg2, apArg1->m40->m0, apArg1->m40->m20);
}
}   // namespace f4m_1421a27b0

// @f4 0x1421a27d0
namespace f4m_1421a27d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void FUN_142185cd0(void*, void*);

void FUN_1421a27d0(Object* apArg1, void* apArg2)
{
    FUN_142185cd0(apArg2, &apArg1->m58);
}
}   // namespace f4m_1421a27d0

// @f4 0x1421a27e0
namespace f4m_1421a27e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    uint8_t pad30[0x10];
    Object3* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x53];
    unsigned char m53; // +0x53
    int m54; // +0x54
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
};

Object2* FUN_1420a3b70(void*, void*, int);
void FUN_142124340(void*, void*, int);
void FUN_142180b10(void*, int);

void FUN_1421a27e0(Object* apArg1, void* apArg2, int apArg3)
{
    Object2* result = (Object2*)(FUN_1420a3b70(apArg1->m28, apArg2, apArg3));
    if ((result->m54 >= 0 && result->m53 != 0) && apArg3 > 0)
    {
        FUN_142180b10(apArg2, apArg3);
    }
    FUN_142124340(apArg2, "<!--", 4);
    FUN_142124340(apArg2, apArg1->m40->m0, apArg1->m40->m20);
    FUN_142124340(apArg2, "-->", 3);
}
}   // namespace f4m_1421a27e0
