// src/f4staging/f4blk_141b90000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <wchar.h>
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x141b98000
namespace f4m_141b98000 {
extern "C" {
bool __fastcall FUN_14042e700(void* self, const char* str, size_t minSize);
}

struct BSStringT_141b98000 {
    uint8_t kBuf[0x100];
    char* pData;
    uint16_t usLen;
    uint16_t usMax;

    uint32_t Length() const {
        if (usLen == 0xffff) {
            return static_cast<uint32_t>(strlen(pData));
        }
        return usLen;
    }

    BSStringT_141b98000& Append(const char* apStr);
};

// Appends a null-terminated string to a BSStringT buffer, resizing if necessary.
// src: PC_PDB_2019 0x141b98000
BSStringT_141b98000& BSStringT_141b98000::Append(const char* apStr) {
    if (apStr) {
        size_t addLen = strlen(apStr);
        size_t newLen = static_cast<size_t>(Length()) + addLen;
        size_t maxLen = usMax;
        if (newLen >= maxLen) {
            FUN_14042e700(this, pData, newLen);
            maxLen = usMax;
            size_t cap = maxLen - 1;
            newLen = (newLen < cap) ? newLen : cap;
            addLen = newLen - Length();
        }
        if (pData) {
            uint32_t curLen = Length();
            size_t remain = maxLen - curLen;
            char* dst = pData + curLen;
            size_t dstSize = (remain < addLen) ? remain : addLen;
            if (apStr + addLen > dst && pData + dstSize > apStr) {
                memmove_s(dst, dstSize, apStr, addLen);
            } else {
                memcpy_s(dst, dstSize, apStr, addLen);
            }
            pData[newLen] = 0;
            usLen = static_cast<uint16_t>(newLen <= 0xffff ? newLen : 0xffff);
        } else {
            FUN_14042e700(this, apStr, 0);
        }
    }
    return *this;
}
}   // namespace f4m_141b98000

// @f4 0x141b98190
namespace f4m_141b98190 {
// Reference: saved FNV nimaterialcolorcontroller.cpp retained-member deleting teardown; target adds pre-cleanup, fixed string lifetime and global object-count decrement.
struct Ref {virtual void slot0();virtual void DeleteThis();long count;};inline void Release(Ref* p){if(p && !_InterlockedDecrement(&p->count))p->DeleteThis();}
struct BSFixedString {void* data;~BSFixedString();};struct MemoryManager {void FUN_141b0f450(int*);void Deallocate(void*,bool);};extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;extern long DAT_145c08e70;extern const unsigned char DAT_142e14668[],DAT_142c4cc38[];
// src: original RTTI NiObjectNET and NiRefObject vtable transitions. Explicit ABI storage prefix.
struct NiObjectNET {const void* vtable;long references;unsigned fieldc;BSFixedString name;Ref* controller;void FUN_141b97ae0();NiObjectNET* FUN_141b98190(unsigned);};
NiObjectNET* NiObjectNET::FUN_141b98190(unsigned flags){vtable=DAT_142e14668;FUN_141b97ae0();Release(controller);name.~BSFixedString();vtable=DAT_142c4cc38;_InterlockedDecrement(&DAT_145c08e70);if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}   // namespace f4m_141b98190

// @f4 0x141b98380
namespace f4m_141b98380 {
struct NiRTTI;
extern const NiRTTI DAT_145c08ea8;

class NiObjectNET {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiObjectNET::GetRTTI() const
{
    return &DAT_145c08ea8;
}
}   // namespace f4m_141b98380

// @f4 0x141b98390
namespace f4m_141b98390 {
struct NameHolder
{
    char pad[0x100];
    const char* name;
    uint16_t length;

    uint64_t FUN_141b98390() const;
};

uint64_t NameHolder::FUN_141b98390() const
{
    if (length == 0xffff)
        return (uint32_t)strlen(name);
    return length;
}
}   // namespace f4m_141b98390

// @f4 0x141b984c0
namespace f4m_141b984c0 {
// Reference: saved FNV nipsysmeshupdatemodifier.cpp child clone loop; target adds destination resize and indexed installation. Interface names remain placeholders.
struct Clone;
struct Child {
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual Child* CreateClone(Clone*);};
struct Array {void* vtable;Child** data;unsigned short capacity,size,occupied,growth;void FUN_1403de4c0(unsigned);};
struct Object:Child {
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual void slot41();
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47();
virtual void slot48();
virtual void slot49();
virtual void slot50();
virtual void slot51();
virtual void slot52();
virtual void slot53();
virtual void slot54();
virtual void slot55();
virtual void slot56();
virtual void slot57();
virtual void slot58();
virtual void slot59();
virtual void slot60();
virtual void slot61();
virtual void slot62();
virtual void slot63();
virtual void slot64();
virtual void SetChild(unsigned,Child*);
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
Array children;void FUN_141ba3730(Object*,Clone*);void FUN_141b984c0(Object*,Clone*);};
void Object::FUN_141b984c0(Object* destination,Clone* clone){FUN_141ba3730(destination,clone);destination->children.FUN_1403de4c0(children.size);for(unsigned i=0;i<children.size;++i){Child* child=children.data[i];if(child){Child* result=child->CreateClone(clone);destination->SetChild(i,result);}}}
}   // namespace f4m_141b984c0

// @f4 0x141b98560
namespace f4m_141b98560 {
// Loads the node as any object, skips its two link IDs (the second only in older streams) and clears flag bit 44.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// BSStreamHeader after CommonLibF4 NiStream.h.
struct BSStreamHeader
{
    uint32_t version;   // 000
};

// src: RTTI (NiStream); bsStreamHeader after CommonLibF4 NiStream.h
class NiStream
{
public:
    virtual ~NiStream();
    void FUN_141bba070();   // skips a link ID

    BSStreamHeader bsStreamHeader;   // 008
};

// src: RTTI (NiAVObject); flags after CommonLibF4 NiAVObject.h
class NiAVObject
{
public:
    virtual ~NiAVObject();
    void FUN_141ba3860(NiStream& stream);   // NiAVObject's LoadBinary

    unsigned char unknown008[0x100];
    uint64_t flags;   // 108
};

// src: RTTI (NiNode)
class NiNode : public NiAVObject
{
public:
    void FUN_141b98560(NiStream& stream);   // LoadBinary
};

void NiNode::FUN_141b98560(NiStream& stream)
{
    NiAVObject::FUN_141ba3860(stream);
    stream.FUN_141bba070();
    if (stream.bsStreamHeader.version < 0x6B)
        stream.FUN_141bba070();
    flags &= ~(1ull << 44);
}
}   // namespace f4m_141b98560

// @f4 0x141b985b0
namespace f4m_141b985b0 {
// Links a node after loading: its base object's links, then its children (the array sized to the stream's count, each
// child set at its index through SetAt), then, for a stream older than version 0x6B, a second list of links that is
// read and dropped.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class NiAVObject;

class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;

// Gamebryo's base object: its virtual slots 00-27 after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI();
    virtual uint32_t GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* group);
    virtual NiControllerManager* IsNiControllerManager();

    uint32_t refCount;   // 008
};

// src: CommonLibF4 NiStream.h (BSStreamHeader)
struct BSStreamHeader
{
    uint32_t version;   // 000
};

// src: RTTI (NiStream), bsStreamHeader after CommonLibF4 NiStream.h
class NiStream
{
public:
    virtual ~NiStream();

    uint32_t FUN_141bba200();      // reads a count of links
    NiObject* FUN_141bba1a0();     // reads one link

    BSStreamHeader bsStreamHeader;   // 008
};

template <class T> class NiPointer;

// src: CommonLibF4 NiTArray.h (the node's array of children)
template <class T>
class NiTObjectArray
{
public:
    void FUN_1403de4c0(uint32_t size);   // sets the array's size

    unsigned char unknown000[0x18];
};

// src: RTTI (NiObjectNET; NiObject first)
class NiObjectNET : public NiObject
{
public:
    unsigned char unknown010[0x18];
};

// src: RTTI (NiAVObject; NiObjectNET first); its own slots 28-39 are named by their offset
class NiAVObject : public NiObjectNET
{
public:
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
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();

    void FUN_141ba3950(NiStream& stream);   // NiAVObject::LinkObject (src: CommonLibF4 NiObject.h, slot 1C)

    unsigned char unknown028[0xF8];
};

// src: RTTI (NiNode; NiAVObject first); slots 3A-40 named by their offset, SetAt (slot 41) and children after CommonLibF4 NiNode.h
class NiNode : public NiAVObject
{
public:
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void SetAt(uint32_t index, NiAVObject* child);

    void LinkObject(NiStream& stream);   // src: CommonLibF4 NiObject.h (NiObject slot 1C; vtable from the f4decomp symbol map)

    NiTObjectArray<NiPointer<NiAVObject> > children;   // 120
};

void NiNode::LinkObject(NiStream& stream)
{
    FUN_141ba3950(stream);
    uint32_t count = stream.FUN_141bba200();
    if (count)
    {
        children.FUN_1403de4c0(count);
        for (uint32_t i = 0; i < count; ++i)
        {
            NiAVObject* child = static_cast<NiAVObject*>(stream.FUN_141bba1a0());
            SetAt(i, child);
        }
    }
    if (stream.bsStreamHeader.version < 0x6B)
    {
        for (uint32_t skipped = stream.FUN_141bba200(); skipped; --skipped)
            stream.FUN_141bba1a0();
    }
}
}   // namespace f4m_141b985b0

// @f4 0x141b98650
namespace f4m_141b98650 {
// Registers a node and then each of its children with the stream.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// The base class's own registration (NiAVObject::RegisterStreamables).
class NiAVObject : public NiObject
{
public:
    bool FUN_141ba39d0(NiStream& stream);
};

// Gamebryo's sparse array (layout after F4SE NiTypes.h).
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_data;
    uint16_t m_arrayBufLen;
    uint16_t m_emptyRunStart;
    uint16_t m_size;
    uint16_t m_growSize;
};

// src: RTTI (NiNode); m_children after F4SE NiNodes.h.
class NiNode : public NiAVObject
{
public:
    bool FUN_141b98650(NiStream& stream);

    unsigned char unknown010[0x110];
    NiTArray<NiAVObject*> m_children;
};

bool NiNode::FUN_141b98650(NiStream& stream)
{
    if (!NiAVObject::FUN_141ba39d0(stream))
        return false;
    for (uint32_t i = 0; i < m_children.m_emptyRunStart; ++i)
    {
        NiAVObject* child = m_children.m_data[i];
        if (child)
            child->RegisterStreamables(stream);
    }
    return true;
}
}   // namespace f4m_141b98650

// @f4 0x141b986e0
namespace f4m_141b986e0 {
// Writes a node: its base class's data, the number of child slots, then a link for each child.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

class NiAVObject : public NiObject
{
public:
    void FUN_141ba3a20(NiStream& stream);   // NiAVObject::SaveBinary, the base class's own
};

// Gamebryo's sparse array (layout after F4SE NiTypes.h).
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_data;
    uint16_t m_arrayBufLen;
    uint16_t m_emptyRunStart;
    uint16_t m_size;
    uint16_t m_growSize;
};

// src: RTTI (NiNode); m_children after F4SE NiNodes.h.
class NiNode : public NiAVObject
{
public:
    void FUN_141b986e0(NiStream& stream);

    unsigned char unknown010[0x110];
    NiTArray<NiAVObject*> m_children;
};

void NiNode::FUN_141b986e0(NiStream& stream)
{
    NiAVObject::FUN_141ba3a20(stream);
    uint32_t count = m_children.m_emptyRunStart;
    stream.ostr->Write(&count, sizeof(count));
    for (uint32_t i = 0; i < count; ++i)
        stream.SaveLinkID(m_children.m_data[i]);
}
}   // namespace f4m_141b986e0

// @f4 0x141b98770
namespace f4m_141b98770 {
// Reference: FNV nipsysmeshemitter.cpp optional-child comparison loop; no unrelated tail comparisons in target.
struct Item {
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual bool Compare(Item*);
};
struct Node {
void* field0;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
Item** children;unsigned short capacity,size;bool FUN_141ba3ac0(Node*);bool FUN_141b98770(Node*);};
bool Node::FUN_141b98770(Node* other){if(!FUN_141ba3ac0(other))return false;unsigned int otherCount=other->size;unsigned int count=size;if(count!=otherCount)return false;for(unsigned int i=0;i<count;++i){Item* a=children[i];Item* b=other->children[i];if(a&& !b)return false;if(!a&&b)return false;if(a&&!a->Compare(b))return false;}return true;}
}   // namespace f4m_141b98770

// @f4 0x141b98920
namespace f4m_141b98920 {
// src: RTTI NiNode/NiTObjectArray<NiPointer<NiAVObject>>; FNV capacity-array constructor reference.
class NiAVObject;template<class T>class NiPointer{public:T* value;};void* FUN_1401c8490(unsigned);
template<class T>class NiTNewInterface{public:static T* Allocate(unsigned count){return (T*)FUN_1401c8490(count);}};
template<class T,class Allocator>class NiTArray{public:virtual ~NiTArray();T* data;unsigned short capacity,size,occupied,growth;NiTArray(unsigned cap,unsigned grow){capacity=(unsigned short)cap;growth=(unsigned short)grow;size=0;occupied=0;if(capacity)data=Allocator::Allocate(capacity);else data=0;}};
template<class T>class NiTObjectArray:public NiTArray<T,NiTNewInterface<T>>{public:NiTObjectArray(unsigned cap,unsigned grow):NiTArray<T,NiTNewInterface<T>>(cap,grow){}virtual ~NiTObjectArray();};
struct __declspec(novtable) Base_FUN_141ba4850{virtual void slot0();void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;Base_FUN_141ba4850();};
struct NiNode:Base_FUN_141ba4850{NiTObjectArray<NiPointer<NiAVObject>> children;void* field138;NiNode(unsigned cap);};
NiNode::NiNode(unsigned cap):children(cap,1),field138(0){}
}   // namespace f4m_141b98920

// @f4 0x141b989c0
namespace f4m_141b989c0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x118];
	void** pVtable120;
	unsigned __int64 u128;
};

extern void* DAT_142e14818[];
extern void* DAT_142e147f0[];
void FUN_141b98df0();
void FUN_1401c8800(unsigned __int64);
void FUN_141ba3b50(Object*);

void FUN_141b989c0(Object* apThis)
{
	apThis->pVtable = DAT_142e14818;
	FUN_141b98df0();
	unsigned __int64 v0 = apThis->u128;
	apThis->pVtable120 = DAT_142e147f0;
	FUN_1401c8800(v0);
	FUN_141ba3b50(apThis);
}
}   // namespace f4m_141b989c0

// @f4 0x141b98ae0
namespace f4m_141b98ae0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
uint64_t FUN_141ba46d0(uint64_t, uint64_t);
uint64_t FUN_141b9a220(uint64_t, uint32_t, uint64_t);
class DispatchInterface141b98ae0_63 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface141b98ae0_54 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_141b98ae0(uint64_t arg1, uint32_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    if (!(arg3 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg3)->value);
        FUN_141ba46d0(arg3, arg1);
        outputValue1 = arg3;
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg3)->value);
        FUN_141b9a220(arg1 + 0x120, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
        const uint32_t atomicValue721 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(arg3)->value));
        if (!(atomicValue721 != 0)) {
            const uint64_t value781 = *reinterpret_cast<const uint64_t*>(arg3);
            reinterpret_cast<DispatchInterface141b98ae0_54*>(arg3)->Invoke();
        }
        const uint32_t atomicValue871 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(arg3)->value));
        if (!(atomicValue871 != 0)) {
            const uint64_t value931 = *reinterpret_cast<const uint64_t*>(arg3);
            reinterpret_cast<DispatchInterface141b98ae0_63*>(arg3)->Invoke();
        }
    }
}
}   // namespace f4m_141b98ae0

// @f4 0x141b98b60
namespace f4m_141b98b60 {
typedef uint64_t (*MemberCallback141b98b60_15)(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141b98b60_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141b98b60(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback141b98b60_15*>(value41 + 0x1e0))(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value271 = outputValue1;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<DispatchInterface141b98b60_2e*>(value271)->Invoke();
            return callResult461;
        }
    }
}
}   // namespace f4m_141b98b60

// @f4 0x141b98ba0
namespace f4m_141b98ba0 {
struct NiAVObject_141b98ba0 {
    virtual void unk00();
    virtual void unk08();
    long refCount;
};

struct NiNode_141b98ba0 {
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
    NiAVObject_141b98ba0** children;
    uint16_t unk130;
    uint16_t childCount;
};


struct NiPointerConv_141b98ba0 {
    NiAVObject_141b98ba0* m_pObject;
    operator NiAVObject_141b98ba0*() const throw() { return m_pObject; }
    NiAVObject_141b98ba0* operator->() const throw() { return m_pObject; }
};

extern "C" void FUN_141ba4840(NiAVObject_141b98ba0* object);
extern "C" void FUN_141b9a390(void* context, NiAVObject_141b98ba0** result, uint32_t index);
extern "C" void FUN_141ba47c0(NiNode_141b98ba0* self);

// src: PC_PDB_2019 0x141b98ba0
void DetachChild_141b98ba0(NiNode_141b98ba0* self, NiAVObject_141b98ba0* target, NiAVObject_141b98ba0** out)
{
    for (uint32_t index = 0; index < self->childCount; ++index)
    {
        NiAVObject_141b98ba0* child = self->children[index];
        if (child == nullptr)
            continue;

        _InterlockedIncrement(&child->refCount);
        if (child == target)
        {
            FUN_141ba4840(child);

            NiPointerConv_141b98ba0 removed;
            FUN_141b9a390(&self->unk120, &removed.m_pObject, index);
            if (removed && _InterlockedDecrement(&removed->refCount) == 0)
                removed->unk08();

            NiAVObject_141b98ba0* previous = *out;
            if (previous != child)
            {
                _InterlockedIncrement(&child->refCount);
                *out = child;
                if (previous != nullptr && _InterlockedDecrement(&previous->refCount) == 0)
                    previous->unk08();
            }

            FUN_141ba47c0(self);
            long count0 = _InterlockedDecrement(&child->refCount);
            if (count0 != 0)
                return;
            child->unk08();
            return;
        }

        if (_InterlockedDecrement(&child->refCount) == 0)
            child->unk08();
    }

    NiAVObject_141b98ba0* old = *out;
    if (old != nullptr)
    {
        *out = nullptr;
        if (_InterlockedDecrement(&old->refCount) == 0)
            old->unk08();
    }
}
}   // namespace f4m_141b98ba0

// @f4 0x141b98cb0
namespace f4m_141b98cb0 {
typedef uint64_t (*MemberCallback141b98cb0_15)(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141b98cb0_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141b98cb0(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback141b98cb0_15*>(value41 + 0x1f0))(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value271 = outputValue1;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<DispatchInterface141b98cb0_2e*>(value271)->Invoke();
            return callResult461;
        }
    }
}
}   // namespace f4m_141b98cb0

// @f4 0x141b98df0
namespace f4m_141b98df0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pObject) {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject) {
                pObject->IncRefCount();
            }
            m_pObject = pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class NiTNewInterface {
};

template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void RemoveAll() {
        for (unsigned short i = 0; i < m_usSize; i++) {
            m_pBase[i] = 0;
        }
        m_usSize = 0;
        m_usESize = 0;
    }

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
};

class NiNode;

class NiAVObject : public NiRefObject {
    friend class NiNode;

public:
    void SetScenegraphChange();

protected:
    void DetachParent();

    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
};

class NiNode : public NiAVObject {
public:
    void DetachAllChildren();

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

// src: PC_PDB_2019 0x141b98df0
void NiNode::DetachAllChildren() {
    for (unsigned int i = 0; i < m_kChildren.GetSize(); i++) {
        NiAVObject* pkChild = m_kChildren.GetAt(i);
        if (pkChild) {
            pkChild->DetachParent();
        }
    }
    SetScenegraphChange();
    m_kChildren.RemoveAll();
}
}   // namespace f4m_141b98df0

// @f4 0x141b98ea0
namespace f4m_141b98ea0 {
typedef uint64_t (*MemberCallback141b98ea0_15)(uint64_t, uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141b98ea0_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141b98ea0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback141b98ea0_15*>(value41 + 0x200))(arg1, arg2, arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value271 = outputValue1;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<DispatchInterface141b98ea0_2e*>(value271)->Invoke();
            return callResult461;
        }
    }
}
}   // namespace f4m_141b98ea0

// @f4 0x141b98ee0
namespace f4m_141b98ee0 {
struct NiNode;

struct NiAVObject {
    virtual void Unk_00();
    virtual void Unk_01();
    long m_uiRefCount;
    uint8_t pad[0x114];

    inline void IncRefCount() {
        _InterlockedIncrement(&m_uiRefCount);
    }
    inline void DecRefCount() {
        long n = _InterlockedDecrement(&m_uiRefCount);
        if (n == 0) {
            Unk_01();
        }
    }
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    inline NiPointer(T* pObject = 0) : m_pObject(pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    inline NiPointer(const NiPointer& ptr) : m_pObject(ptr.m_pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    inline ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    inline NiPointer& operator=(const NiPointer& ptr) {
        if (m_pObject != ptr.m_pObject) {
            T* pOld = m_pObject;
            if (ptr.m_pObject) {
                ptr.m_pObject->IncRefCount();
            }
            m_pObject = ptr.m_pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    inline NiPointer& operator=(T* pObject) {
        if (m_pObject != pObject) {
            T* pOld = m_pObject;
            if (pObject) {
                pObject->IncRefCount();
            }
            m_pObject = pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    inline operator T*() const { return m_pObject; }
};

void FUN_1403de4c0(void*, unsigned int);
void FUN_141b9a460(void*, unsigned int, void*);
void FUN_141ba46d0(NiAVObject*, const NiNode*);
void FUN_141ba47c0(const NiNode*);
void FUN_141ba4840(NiAVObject*);

struct NiTArray {
    void* vftbl;
    NiAVObject** m_pBase;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
    uint16_t m_usPad;

    inline void SetAtGrow(unsigned int index, NiAVObject** elem) {
        if (index >= m_usSize) {
            FUN_1403de4c0(this, m_usPad + index);
        }
        FUN_141b9a460(this, index, elem);
    }
};

struct NiNode : public NiAVObject {
    NiTArray m_kChildren;

    virtual void FUN_141b98ee0(unsigned int i, NiAVObject* pkChild, NiPointer<NiAVObject>& aspAVObject) const;
};

static inline void IncRef(NiAVObject* p)
{
    if (p != 0) {
        _InterlockedIncrement(&p->m_uiRefCount);
    }
}

static inline void DecRef(NiAVObject* p)
{
    if (p != 0) {
        long n = _InterlockedDecrement(&p->m_uiRefCount);
        if (n == 0) {
            p->Unk_01();
        }
    }
}

void NiNode::FUN_141b98ee0(unsigned int i, NiAVObject* pkChild, NiPointer<NiAVObject>& aspAVObject) const
{
    if (m_kChildren.m_usESize <= i) {
        if (pkChild != 0) {
            FUN_141ba46d0(pkChild, this);
        }
        {
            NiAVObject* value2 = pkChild;
            IncRef(pkChild);
            ((NiTArray*)&m_kChildren)->SetAtGrow(i, &value2);
            DecRef(pkChild);
        }
        aspAVObject = (NiAVObject*)0;
    } else {
        NiAVObject* ptr2 = m_kChildren.m_pBase[i];
        if (ptr2 != 0) {
            _InterlockedIncrement(&ptr2->m_uiRefCount);
            FUN_141ba4840(ptr2);
            FUN_141ba47c0(this);
        }
        if (pkChild != 0) {
            FUN_141ba46d0(pkChild, this);
        }
        {
            NiAVObject* locals = pkChild;
            IncRef(pkChild);
            FUN_141b9a460((void*)&m_kChildren, i, &locals);
            DecRef(pkChild);
        }
        aspAVObject = ptr2;
        DecRef(ptr2);
    }
}
}   // namespace f4m_141b98ee0
