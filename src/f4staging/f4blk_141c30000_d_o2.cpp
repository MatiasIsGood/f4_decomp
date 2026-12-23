// src/f4staging/f4blk_141c30000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiRefObject.h"

// @f4 0x141c3d0c0
namespace f4m_141c3d0c0 {
struct TypeInfo { const char* name; TypeInfo* parent; };
extern TypeInfo DAT_145c0a148;
struct Object { virtual void slot0(); virtual void slot1(); virtual TypeInfo* getType(); };
struct Controller { bool FUN_141c3d0c0(Object* object) const; };
// Checks the object's runtime type and its ancestors.
bool Controller::FUN_141c3d0c0(Object* object) const {
 if(object) {
  TypeInfo* type=object->getType();
  if(type) { do { if(type==&DAT_145c0a148) return true; type=type->parent; } while(type); }
 }
 return false;
}
}   // namespace f4m_141c3d0c0

// @f4 0x141c3d110
namespace f4m_141c3d110 {
struct Data_141c3d110 {
    char unk000[0x138];
    unsigned int value;  // 138
};

struct Object_141c3d110 {
    char unk00[0x38];
    Data_141c3d110* data;  // 38
};

// src: reasoned; copies the data +0x138 value into *result when there is data. Name unknown.
void FUN_141c3d110(const Object_141c3d110* object, unsigned int* result)
{
    Data_141c3d110* data = object->data;
    if (data) {
        *result = data->value;
    }
}
}   // namespace f4m_141c3d110

// @f4 0x141c3d130
namespace f4m_141c3d130 {
void FUN_141c3cea0();

void FUN_141c3d130(void)
{
    FUN_141c3cea0();
    return;
}
}   // namespace f4m_141c3d130

// @f4 0x141c3d140
namespace f4m_141c3d140 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x40];
	NiRefObject* p48;
};
extern void* DAT_142e229b8[];
void FUN_141ba6950(Object* apThis);

Object* FUN_141c3d140(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142e229b8;
	if (NiRefObject* p48 = apThis->p48)
	{
		if (_InterlockedDecrement(&p48->m_uiRefCount) == 0)
			p48->DeleteThis();
	}
	FUN_141ba6950(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141c3d140

// @f4 0x141c3d1c0
namespace f4m_141c3d1c0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0ba80;

class NiLightRadiusController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiLightRadiusController::GetRTTI() const
{
    return &DAT_145c0ba80;
}
}   // namespace f4m_141c3d1c0

// @f4 0x141c3d2f0
namespace f4m_141c3d2f0 {
class NiAVObject;

// Clone context.  src: PC_PDB_2019 (NiCloningProcess, 120 bytes)
class NiCloningProcess
{
public:
    char m_pad000[0x78];
};

// Animation controller base (0x48 bytes).  src: PC_PDB_2019 (NiTimeController)
class NiTimeController
{
public:
    char m_pad000[0x48];

    void CopyMembers(NiTimeController* pkDest, NiCloningProcess& kCloning);
};

// A typed flag word.  src: PC_PDB_2019 (NiTFlags<unsigned short, T>)
template <class FLAG_TYPE, class T>
class NiTFlags
{
public:
    FLAG_TYPE m_uFlags;

    bool GetBit(unsigned int auiIndex) const
    {
        return (m_uFlags & (FLAG_TYPE)(1u << auiIndex)) != 0;
    }

    void SetBit(unsigned int auiIndex, bool abValue)
    {
        if (abValue)
            m_uFlags = (FLAG_TYPE)(m_uFlags | (1u << auiIndex));
        else
            m_uFlags = (FLAG_TYPE)(m_uFlags & ~(1u << auiIndex));
    }

    void SetFlags(FLAG_TYPE uiFlags, FLAG_TYPE uiMask)
    {
        m_uFlags = (FLAG_TYPE)((m_uFlags & ~uiMask) | (uiFlags & uiMask));
    }

    FLAG_TYPE GetFlags(FLAG_TYPE uiMask) const
    {
        return (FLAG_TYPE)(m_uFlags & uiMask);
    }

};

// A look-at controller.  src: PC_PDB_2019 (NiLookAtController, 88 bytes)
class NiLookAtController : public NiTimeController
{
public:
    NiTFlags<unsigned short, NiLookAtController> m_uFlags;   // 0x48
    char m_pad04a[6];
    NiAVObject* m_pkLookAt;                                   // 0x50

    void CopyMembers(NiLookAtController* pkDest, NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 0x141c3d2f0
void NiLookAtController::CopyMembers(NiLookAtController* pkDest, NiCloningProcess& kCloning)
{
    NiTimeController::CopyMembers(pkDest, kCloning);

    pkDest->m_uFlags = m_uFlags;
    pkDest->m_uFlags.SetBit(0, m_uFlags.GetBit(0));
    pkDest->m_uFlags.SetFlags(m_uFlags.GetFlags(6), 6);
    pkDest->m_pkLookAt = m_pkLookAt;
}
}   // namespace f4m_141c3d2f0

// @f4 0x141c3d350
namespace f4m_141c3d350 {
// A stream of bytes the engine loads from.  src: modding community (NiBinaryStream)
class NiBinaryStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual size_t DoRead(void* buffer, size_t bytes);

    void Read(void* buffer, size_t bytes) { position += DoRead(buffer, bytes); }

    uint64_t position;
};

struct NiStream;

// Returns the binary stream a NiStream reads from.
inline NiBinaryStream* GetInput(NiStream* stream) {
    return *reinterpret_cast<NiBinaryStream**>(reinterpret_cast<char*>(stream) + 0x398);
}

class NiLookAtController;
void FUN_141ba6580(NiLookAtController* controller, NiStream* stream);
void FUN_141bb9fe0(NiStream* stream);

// A controller that turns its target toward another object.  src: RTTI
class NiLookAtController {
public:
    void LoadBinary(NiStream* stream);
};

// Loads the time controller part, the 16-bit flags, then the link to the look-at target.  src: modding community (NiObject::LoadBinary)
void NiLookAtController::LoadBinary(NiStream* stream) {
    FUN_141ba6580(this, stream);
    GetInput(stream)->Read(reinterpret_cast<char*>(this) + 0x48, 2);
    FUN_141bb9fe0(stream);
}
}   // namespace f4m_141c3d350

// @f4 0x141c3d3b0
namespace f4m_141c3d3b0 {
// Links a look-at controller after loading: its base class's links, then the object it looks at.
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

    NiObject* FUN_141bba1a0();   // the next linked object of the stream being loaded

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiTimeController)
class NiTimeController : public NiObject
{
public:
    void FUN_141ba6680(NiStream& stream);   // NiTimeController::LinkObject, the base class's own
};

// src: RTTI (NiAVObject)
class NiAVObject : public NiObject
{
};

// src: RTTI (NiLookAtController); the look-at field as the NIF format names it (NifTools nif.xml).
class NiLookAtController : public NiTimeController
{
public:
    void FUN_141c3d3b0(NiStream& stream);

    unsigned char unknown010[0x40];
    NiAVObject* lookAt;
};

void NiLookAtController::FUN_141c3d3b0(NiStream& stream)
{
    NiTimeController::FUN_141ba6680(stream);
    lookAt = static_cast<NiAVObject*>(stream.FUN_141bba1a0());
}
}   // namespace f4m_141c3d3b0

// @f4 0x141c3d3f0
namespace f4m_141c3d3f0 {
// Registers a look-at controller with the stream: its base class's objects, then the object it looks at.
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

// src: RTTI (NiTimeController)
class NiTimeController : public NiObject
{
public:
    bool FUN_141ba66e0(NiStream& stream);   // NiTimeController::RegisterStreamables, the base class's own
};

// src: RTTI (NiAVObject)
class NiAVObject : public NiObject
{
};

// src: RTTI (NiLookAtController); the look-at field as the NIF format names it (NifTools nif.xml).
class NiLookAtController : public NiTimeController
{
public:
    bool FUN_141c3d3f0(NiStream& stream);

    unsigned char unknown010[0x40];
    NiAVObject* lookAt;
};

bool NiLookAtController::FUN_141c3d3f0(NiStream& stream)
{
    if (!NiTimeController::FUN_141ba66e0(stream))
        return false;
    if (lookAt)
        lookAt->RegisterStreamables(stream);
    return true;
}
}   // namespace f4m_141c3d3f0

// @f4 0x141c3d440
namespace f4m_141c3d440 {
extern "C" void FUN_141ba6730(void* self);

struct Cls_141c3d440 {
    uint8_t unk00[0x48];
    uint64_t unk48;
    uint64_t unk50;
};

struct Cls_141c3d440_arg2 {
    uint8_t unk00[0x3a0];
    void* ptr3a0;
};

extern "C" void FUN_141c3d440(Cls_141c3d440* self, Cls_141c3d440_arg2* arg)
{
    FUN_141ba6730(self);
    void* rbx = arg->ptr3a0;
    void** vtable = *reinterpret_cast<void***>(rbx);
    typedef uint64_t (*Fn30)(void*, uint64_t*, uint32_t);
    uint64_t result = reinterpret_cast<Fn30>(vtable[6])(rbx, &self->unk48, 2);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx) + 8) += result;
    void** argVtable = *reinterpret_cast<void***>(arg);
    typedef void (*Fn58)(void*, uint64_t);
    reinterpret_cast<Fn58>(argVtable[11])(arg, self->unk50);
}
}   // namespace f4m_141c3d440

// @f4 0x141c3d4a0
namespace f4m_141c3d4a0 {
// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class NiLookAtTarget {
public:
    virtual ~NiLookAtTarget();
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
    virtual bool IsEqual(NiLookAtTarget* other);
};

// src: RTTI (.?AVNiLookAtController@@); fields from this function, names from the modding community (Gamebryo)
class NiLookAtController {
public:
    virtual ~NiLookAtController();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    NiLookAtTarget* lookAtTarget;  // 50
};

bool FUN_141ba6840(NiLookAtController* controller, NiLookAtController* other);  // the base IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiLookAtController) and RTTI. Equal when the base is equal and
// both hold an equal look-at target, or neither holds one.
bool IsEqual(NiLookAtController* controller, NiLookAtController* other)
{
    if (!FUN_141ba6840(controller, other)) {
        return false;
    }
    if ((controller->lookAtTarget && !other->lookAtTarget) || (!controller->lookAtTarget && other->lookAtTarget)) {
        return false;
    }
    if (controller->lookAtTarget && !controller->lookAtTarget->IsEqual(other->lookAtTarget)) {
        return false;
    }
    return true;
}
}   // namespace f4m_141c3d4a0

// @f4 0x141c3d510
namespace f4m_141c3d510 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kLookAtController = 0x74
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiTimeController : public NiObject
{
public:
    __declspec(nothrow) NiTimeController();

    unsigned short m_controllerFlags;
    unsigned char m_pad[54];
};

class NiAVObject;

template <class T, class Owner>
class NiTFlags
{
public:
    NiTFlags() : flags(0) {}
    void ClearBits(T mask) { flags &= ~mask; }

private:
    T flags;
};

class NiLookAtController : public NiTimeController
{
public:
    static NiObject* CreateObject();
    virtual ~NiLookAtController();

private:
    NiLookAtController()
        : m_uFlags(), m_pkLookAt(nullptr)
    {
        m_uFlags.ClearBits(7);
        m_controllerFlags &= ~0x40;
    }

    NiTFlags<unsigned short, NiLookAtController> m_uFlags;
    unsigned char m_pad[6];
    NiAVObject* m_pkLookAt;
};

// src: PC_PDB_2019 0x141c3d510
NiObject* NiLookAtController::CreateObject()
{
    AutoMemContext context(kLookAtController);
    return new NiLookAtController;
}
}   // namespace f4m_141c3d510

// @f4 0x141c3dc20
namespace f4m_141c3dc20 {
// NiLookAtController::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
void FUN_141ba6f70(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        FUN_141b10830(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct NiLookAtController {
    char pad00[0x50];
    NiObject* lookAt;   // +0x50
};

void FUN_141c3dc20(NiLookAtController* self, NiCloningProcess* cloning)
{
    FUN_141ba6f70((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiLookAtController* dest = (NiLookAtController*)clone;
    if (self->lookAt) {
        NiObject* lookAtClone;
        bool cloned = cloning->cloneMap.Lookup(self->lookAt, lookAtClone);
        dest->lookAt = cloned ? lookAtClone : self->lookAt;
    }
}
}   // namespace f4m_141c3dc20

// @f4 0x141c3dd30
namespace f4m_141c3dd30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c3d510();

void FUN_141c3dd30(void)
{
    FUN_141c3d510();
    return;
}
}   // namespace f4m_141c3dd30

// @f4 0x141c3dd40
namespace f4m_141c3dd40 {
// NiBinaryStream // src: PDB 1.10.155
struct NiBinaryStream
{
    void *vtbl;
    uint64_t m_uiAbsoluteCurrentPos; // offset 0x8
};

// NiTFlags<unsigned short,NiLookAtController> // src: PDB 1.10.155
struct NiTFlags_NiLookAtController;

// NiBinaryStreamLoad<NiTFlags<unsigned short,NiLookAtController> > // src: PDB 1.10.155
void __fastcall FUN_141c3dd40(NiBinaryStream *stream, NiTFlags_NiLookAtController *apValue, uint32_t auiNumEls)
{
    stream->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint64_t))((void **)stream->vtbl)[0x28 / 8])(stream, apValue, (uint64_t)auiNumEls * 2);
}
}   // namespace f4m_141c3dd40

// @f4 0x141c3dd60
namespace f4m_141c3dd60 {
class Stream_141c3dd60
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual uint64_t Write(const void* buffer, uint64_t size);

    void FUN_141c3dd60(const void* buffer, uint32_t count);

    uint64_t total;     // 0x08
};

void Stream_141c3dd60::FUN_141c3dd60(const void* buffer, uint32_t count)
{
    total += Write(buffer, count * 2);
}
}   // namespace f4m_141c3dd60

// @f4 0x141c3dd80
namespace f4m_141c3dd80 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void FUN_141c3dd80(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::FUN_141c3dd80(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 2);
}
}   // namespace f4m_141c3dd80

// @f4 0x141c3ddb0
namespace f4m_141c3ddb0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    Stream* stream;

    void FUN_141c3ddb0(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::FUN_141c3ddb0(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 2);
}
}   // namespace f4m_141c3ddb0

// @f4 0x141c3ddf0
namespace f4m_141c3ddf0 {
extern uint8_t DAT_142e22be8[];
void FUN_141ba68d0();

uint64_t * FUN_141c3ddf0(uint64_t *argument1)

{
  FUN_141ba68d0();
  *argument1 = (uint64_t)DAT_142e22be8;
  *(uint16_t *)(argument1 + 9) = 0;
  argument1[10] = 0;
  *(uint16_t *)(argument1 + 9) = *(uint16_t *)(argument1 + 9) & 0xfff8;
  *(uint16_t *)(argument1 + 2) = *(uint16_t *)(argument1 + 2) & 0xffbf;
  return argument1;
}
}   // namespace f4m_141c3ddf0

// @f4 0x141c3de50
namespace f4m_141c3de50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141ba6950(void*, int);

void* FUN_141c3de50(void* apArg1, int apArg2)
{
    FUN_141ba6950(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c3de50

// @f4 0x141c3deb0
namespace f4m_141c3deb0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0ba98;

class NiLookAtController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiLookAtController::GetRTTI() const
{
    return &DAT_145c0ba98;
}
}   // namespace f4m_141c3deb0

// @f4 0x141c3dec0
namespace f4m_141c3dec0 {
class NiLookAtController;

bool FUN_141c3dec0(const NiLookAtController*)
{
    return true;
}
}   // namespace f4m_141c3dec0

// @f4 0x141c3ded0
namespace f4m_141c3ded0 {
// NiLookAtController::SetAxis  // src: PDB 1.10.155
struct NiLookAtController
{
    char reserved[0x48];
    unsigned short flags;
};

void FUN_141c3ded0(NiLookAtController *controller, unsigned short axis)
{
    controller->flags &= 0xfff9u;
    controller->flags |= (unsigned short)(axis * 2u);
}
}   // namespace f4m_141c3ded0

// @f4 0x141c3def0
namespace f4m_141c3def0 {
// src: REASONED sets or clears the bits selected by the caller.
void UpdateWordBitsAt0_141c3def0(uint16_t* fields, bool enabled, uint16_t mask) {
    if (enabled) {
        fields[0] |= mask;
    } else {
        fields[0] &= ~mask;
    }
}
}   // namespace f4m_141c3def0

// @f4 0x141c3df10
namespace f4m_141c3df10 {
// src: REASONED sets or clears the bits selected by the caller.
void UpdateWordBitsAt48(uint16_t* fields, bool enabled, uint16_t mask) {
    if (enabled) {
        fields[36] |= mask;
    } else {
        fields[36] &= ~mask;
    }
}
}   // namespace f4m_141c3df10

// @f4 0x141c3df30
namespace f4m_141c3df30 {
// Merges bits into the 16-bit field at the start of the object: the masked-out
// bits of the third argument keep their old value, the second argument is shifted
// in by the fourth.
// src: reasoned name

class BitFieldMerge_141c3df30
{
public:
    BitFieldMerge_141c3df30* Merge(unsigned short value, unsigned short clear, unsigned char shift);

    unsigned short m_field;   // +0x00
};

BitFieldMerge_141c3df30* BitFieldMerge_141c3df30::Merge(unsigned short value, unsigned short clear, unsigned char shift)
{
    m_field = (unsigned short)((m_field & ~clear) | (value << shift));
    return this;
}
}   // namespace f4m_141c3df30

// @f4 0x141c3df50
namespace f4m_141c3df50 {
struct Object_141c3df50 {
    char unk00[0x48];
    unsigned short flags;  // 48
};

// src: reasoned; replaces the masked bits of the +0x48 flags with value << shift, returning the object. Name unknown.
Object_141c3df50* FUN_141c3df50(Object_141c3df50* object, unsigned short value, unsigned short mask, unsigned char shift)
{
    object->flags = (value << shift) | (object->flags & ~mask);
    return object;
}
}   // namespace f4m_141c3df50

// @f4 0x141c3df70
namespace f4m_141c3df70 {
// NiTFlags<unsigned short,NiLookAtController>  // src: PDB 1.10.155
struct NiTFlags
{
    unsigned short Flags;
};

// NiLookAtController  // src: PDB 1.10.155
struct NiLookAtController
{
    char _pad0[0x48];
    NiTFlags m_uFlags;
};

// NiLookAtController::SetFlip  // src: PDB 1.10.155
void FUN_141c3df70(NiLookAtController* this_, bool bFlip)
{
    if (bFlip)
        this_->m_uFlags.Flags |= 1u;
    else
        this_->m_uFlags.Flags &= ~1u;
}
}   // namespace f4m_141c3df70

// @f4 0x141c3df90
namespace f4m_141c3df90 {
struct C {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    long long value;
};

// src: reasoned - trivial 8-byte field setter at offset 0x50
void FUN_141c3df90(C* self, long long value)
{
    self->value = value;
}
}   // namespace f4m_141c3df90

// @f4 0x141c3dfa0
namespace f4m_141c3dfa0 {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node DAT_145c08f38;

bool FUN_141c3dfa0(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &DAT_145c08f38)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace f4m_141c3dfa0
