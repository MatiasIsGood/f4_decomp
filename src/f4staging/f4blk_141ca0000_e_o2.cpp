// src/f4staging/f4blk_141ca0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x141cae0b0
namespace f4m_141cae0b0 {
class BSNiNode;
class NiCloningProcess;

// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(rhs.m_pObject);
            Release(pOld);
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSValueNode;
struct NiObject;

class BSNiNode
{
public:
    // src: PC_PDB_2019 0x141cd4700
    void CopyMembers(BSNiNode*, NiCloningProcess&);

    uint8_t unknown000[0x140];
};

class BSValueNode : public BSNiNode
{
public:
    void CopyMembers(BSValueNode*, NiCloningProcess&);

    uint8_t unknown140;
    uint8_t unknown141[0x3];
    uint32_t iValue;
    NiPointer<NiObject> spReservedObject;
};

struct NiObject : NiRefObject
{
};

// src: PC_PDB_2019 0x141cae0b0 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void BSValueNode::CopyMembers(BSValueNode* dest, NiCloningProcess& cloneData)
{
    BSNiNode::CopyMembers(dest, cloneData);
    dest->iValue = this->iValue;
    dest->unknown140 = this->unknown140;
    dest->spReservedObject = this->spReservedObject;
}
}   // namespace f4m_141cae0b0

// @f4 0x141cae130
namespace f4m_141cae130 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSValueNode@@, a NiNode); the fields this function loads (modding community: the value and its flags)
struct ValueNodeStreamView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    uint8_t valueFlags;  // 140
    uint8_t unk141[3];
    int value;           // 144
};

void FUN_141b98560(ValueNodeStreamView* node, PairStream& stream);  // NiNode::LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by BSValueNode) and RTTI. Loads the node, then
// the value (through a local) and its flags byte.
void LoadBinary(ValueNodeStreamView* node, PairStream& stream)
{
    FUN_141b98560(node, stream);
    int value;
    PairLoadBinary(stream, value);
    node->value = value;
    PairLoadBinary(stream, node->valueFlags);
}
}   // namespace f4m_141cae130

// @f4 0x141cae1b0
namespace f4m_141cae1b0 {
void FUN_141b985b0();

void FUN_141cae1b0(void)
{
    FUN_141b985b0();
    return;
}
}   // namespace f4m_141cae1b0

// @f4 0x141cae1c0
namespace f4m_141cae1c0 {
unsigned char FUN_141b98650();

bool FUN_141cae1c0()
{
    unsigned char result = FUN_141b98650();
    return result != 0;
}
}   // namespace f4m_141cae1c0

// @f4 0x141cae1e0
namespace f4m_141cae1e0 {
class BinaryStream_141cae1e0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual size_t Write(const void* data, uint32_t size);

    size_t position;                // 0x08
};

struct Stream_141cae1e0
{
    char pad000[0x3a0];
    BinaryStream_141cae1e0* binary; // 0x3a0
};

class BSValueNode_FUN_141b986e0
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
    virtual void FUN_141cae1e0(Stream_141cae1e0* stream);

    void FUN_141b986e0(Stream_141cae1e0* stream);

    char pad08[0x140 - 0x8];
    uint8_t flag;                   // 0x140
    char pad141[3];
    uint32_t value;                 // 0x144
};

void BSValueNode_FUN_141b986e0::FUN_141cae1e0(Stream_141cae1e0* stream)
{
    FUN_141b986e0(stream);
    uint32_t local = value;
    BinaryStream_141cae1e0* out = stream->binary;
    out->position += out->Write(&local, 4);
    out = stream->binary;
    out->position += out->Write(&flag, 1);
}
}   // namespace f4m_141cae1e0

// @f4 0x141cae260
namespace f4m_141cae260 {
class NiObject;  // src: PC_PDB_2019 0x141cae260

// src: PC_PDB_2019 0x141cae260
class NiNode {
public:
    virtual bool IsEqual(NiObject* apObject);
};

// src: reasoned
class BSNiNode : public NiNode {
public:
    uint8_t padBSNiNode[0x138];  // src: reasoned
};

// src: PC_PDB_2019 0x141cae260
class BSValueNode : public BSNiNode {
public:
    uint8_t m_uFlags;       // src: PC_PDB_2019 0x141cae260
    uint8_t pad141[3];      // src: reasoned
    int32_t iValue;         // src: PC_PDB_2019 0x141cae260
    virtual bool IsEqual(NiObject* apObject);
};

// src: PC_PDB_2019 0x141cae260
bool BSValueNode::IsEqual(NiObject* apObject) {
    bool bEqual = NiNode::IsEqual(apObject);
    if (bEqual) {
        BSValueNode* pOther = (BSValueNode*)apObject;
        if (iValue == pOther->iValue && m_uFlags == pOther->m_uFlags) {
            return true;
        }
        bEqual = false;
    }
    return bEqual;
}
}   // namespace f4m_141cae260

// @f4 0x141cae2c0
namespace f4m_141cae2c0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
class NiCloningProcess_141cae2c0;

class BSValueNodeBase_FUN_141cd4710
{
public:
    BSValueNodeBase_FUN_141cd4710() throw();
    virtual ~BSValueNodeBase_FUN_141cd4710() throw();

    char pad08[0x140 - 0x8];
};

struct ValueData_141cae2c0
{
    ValueData_141cae2c0() : type(0), ptr(0) {}
    uint8_t type;
    uint32_t value;
    void* ptr;
};

// src: RTTI (vtable ??_7BSValueNode@@6B@)
class BSValueNode : public BSValueNodeBase_FUN_141cd4710
{
public:
    BSValueNode() throw()
    {
        data.value = 0;
        uint8_t* t = &data.type; *t = 0;
    }
    virtual ~BSValueNode() throw();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0x10, true);
    }

    void v1(); void v2(); void v3(); void v4(); void v5(); void v6(); void v7(); void v8(); void v9();
    void v10(); void v11(); void v12(); void v13(); void v14(); void v15(); void v16(); void v17();
    void v18(); void v19(); void v20(); void v21(); void v22(); void v23(); void v24(); void v25();

    void FUN_141cae0b0(BSValueNode* clone, NiCloningProcess_141cae2c0* process) throw();

    ValueData_141cae2c0 data;
};

BSValueNode* FUN_141cae2c0()
{
    return new BSValueNode();
}
}   // namespace f4m_141cae2c0

// @f4 0x141cae350
namespace f4m_141cae350 {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	volatile unsigned char u140;
	char pad141[0x3];
	volatile unsigned int u144;
	volatile unsigned __int64 u148;
};
extern void* DAT_142e2ed08[];
void FUN_141cd4710(Object* apThis);

Object* FUN_141cae350(Object* apThis)
{
	FUN_141cd4710(apThis);
	apThis->pVtable = DAT_142e2ed08;
	apThis->u140 = 0;
	apThis->u148 = 0;
	apThis->u144 = 0;
	apThis->u140 = 0;
	return apThis;
}
}   // namespace f4m_141cae350

// @f4 0x141cae3a0
namespace f4m_141cae3a0 {
// The vtable of BSValueNode.  src: symbol (??_7BSValueNode@@6B@)
extern "C" char DAT_142e2ed08[];

// The type descriptor the node looks for in the value's base chain.
// src: reasoned name
extern "C" char DAT_145c0a1f8[];

// The value object: the base-type virtual at slot 0x10, the flag byte at
// +0x140.  src: reasoned name
class ValueObject {
public:
    virtual void Unknown00();   // +0x00
    virtual void Unknown08();   // +0x08
    virtual ValueObject* GetBase();  // +0x10

    char pad08[0x138];          // +0x08
    uint8_t m_ucFlags140;       // +0x140
};

// The value node being built: the flag byte at +0x140, the count at +0x144 and
// the pointer at +0x148.  src: reasoned name
struct ValueNode {
    void* m_pVtable;        // +0x00
    char pad08[0x138];      // +0x08
    union {
        uint8_t m_ucFlags140;          // +0x140
        volatile uint8_t m_ucVolatile; // +0x140
    };
    char pad141[3];         // +0x141
    uint32_t m_uiField144;  // +0x144
    void* m_pField148;      // +0x148
};

// Initialises the common value part.  src: reasoned name
extern "C" void FUN_141cd4740(void* pNode, ValueObject* pValue, uint32_t uiFlags);

// Builds a value node and copies the "is special" flag from the source value.
// src: reasoned name
ValueNode* FUN_141cae3a0(ValueNode* pNode, ValueObject* pValue)
{
    FUN_141cd4740(pNode, pValue, 0);
    pNode->m_pVtable = DAT_142e2ed08;

    pNode->m_ucVolatile = 0;
    pNode->m_pField148 = NULL;
    pNode->m_ucFlags140 = 0;
    pNode->m_uiField144 = 0;

    if (pValue != NULL)
    {
        ValueObject* pInfo = pValue->GetBase();
        if (pInfo != NULL)
        {
            while (pInfo != NULL)
            {
                if (pInfo == (ValueObject*)DAT_145c0a1f8)
                {
                    if ((pValue->m_ucFlags140 & 7) == 5)
                        pNode->m_ucFlags140 |= 1;
                    break;
                }
                pInfo = (ValueObject*)*(void**)((char*)pInfo + 8);
            }
        }
    }
    return pNode;
}
}   // namespace f4m_141cae3a0

// @f4 0x141cae440
namespace f4m_141cae440 {
// src: modding community (BSFixedString: one pooled string)
struct ValueNodeName {
    const char* data;
};

const char* FUN_141b41fe0(const ValueNodeName* name);  // BSFixedString::c_str (modding-community name)

// src: RTTI (.?AVBSValueNode@@, a NiNode); fields from this function, names from the modding community
struct ValueNodeView {
    void* vtable;
    void* unk08;
    ValueNodeName name;  // 10
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    uint32_t unk140;
    int value;           // 144
};

// src: reasoned name: the characters a value suffix is made of ('#', '@' and the digits)
inline bool IsValueCharacter(char c)
{
    switch (c) {
    case '#':
    case '0':
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
    case '9':
    case '@':
        return true;
    default:
        return false;
    }
}

// src: modding community (BSValueNode: its value comes from the number at the end of its name) and RTTI (slot 67).
// Reads the value suffix of the node's name into +0x144 and reports whether there was one.
bool ParseValue(ValueNodeView* node)
{
    bool found = false;
    const char* name = FUN_141b41fe0(&node->name);
    unsigned int length = (unsigned int)strlen(name);
    unsigned int i = 1;
    while (IsValueCharacter(name[length - i]) && i <= length) {
        ++i;
    }
    name += length - i + 1;
    if (*name) {
        found = true;
    }
    node->value = atoi(name);
    return found;
}
}   // namespace f4m_141cae440

// @f4 0x141cae4e0
namespace f4m_141cae4e0 {
struct Child_141cae4e0 {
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
    virtual void* GetObject();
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
    virtual void SetFlag(bool flag);
};

struct Manager_141cae4e0;
extern Manager_141cae4e0* DAT_14609a030;

struct ValueNode_141cae4e0 {
    char pad[0x128];
    Child_141cae4e0** children;
    char pad2[2];
    uint16_t childCount;
    char pad3[0x144 - 0x134];
    uint32_t id;

    void FUN_141cae4e0(bool flag);
};

void FUN_141ba3d30(ValueNode_141cae4e0* node);
void FUN_141cd5e40(Manager_141cae4e0* mgr, uint32_t id, ValueNode_141cae4e0* node);

void ValueNode_141cae4e0::FUN_141cae4e0(bool flag)
{
    FUN_141ba3d30(this);
    if (!flag)
        FUN_141cd5e40(DAT_14609a030, id, this);
    uint32_t i = 0;
    bool done = false;
    while (!done) {
        if (i >= childCount) {
            done = true;
        } else {
            Child_141cae4e0* child = children[i];
            if (child && child->GetObject())
                child->SetFlag(flag);
            i++;
        }
    }
}
}   // namespace f4m_141cae4e0

// @f4 0x141cae580
namespace f4m_141cae580 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x148.  src: reasoned name
struct Holder {
    char unknown000[0x148];
    RefObject* object;

    void FUN_141cae580(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::FUN_141cae580(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_141cae580

// @f4 0x141cae5c0
namespace f4m_141cae5c0 {
struct NiUpdateData;

class NiPoint4
{
public:
    float x, y, z, w;

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    NiPoint4& operator=(const NiPoint4& pt)
    {
        Set(pt.x, pt.y, pt.z, pt.w);
        return *this;
    }
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

extern const NiMatrix3 DAT_143848810; // identity matrix

class NiAVObject
{
public:
    virtual ~NiAVObject();
    void UpdateWorldData(NiUpdateData* apData);

    char pad08[0x70 - 0x8];
    NiMatrix3 m_kWorldRotate;   // 70 (m_kWorld.m_Rotate)
};

class BSValueNode : public NiAVObject
{
protected:
    virtual void UpdateWorldData(NiUpdateData* apData);  // vtable slot 52
public:

    char padA0[0x140 - 0xa0];
    unsigned char m_uFlags;     // 140
};

// src: PC_PDB_2019 0x141cae5c0
void BSValueNode::UpdateWorldData(NiUpdateData* apData)
{
    NiAVObject::UpdateWorldData(apData);
    if (m_uFlags & 1)
        m_kWorldRotate = DAT_143848810;
}
}   // namespace f4m_141cae5c0

// @f4 0x141cae700
namespace f4m_141cae700 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141cae2c0();

void FUN_141cae700(void)
{
    FUN_141cae2c0();
    return;
}
}   // namespace f4m_141cae700

// @f4 0x141cae720
namespace f4m_141cae720 {
extern "C" void* FUN_141cae720(void* self, void* obj)
{
    uint8_t* vtable = *reinterpret_cast<uint8_t**>(obj);
    void* result = reinterpret_cast<void*(*)(void*)>(*reinterpret_cast<void**>(vtable + 0xA0))(obj);
    if (result != nullptr) {
        uint8_t* selfVtable = *reinterpret_cast<uint8_t**>(self);
        uint8_t* objVtable = *reinterpret_cast<uint8_t**>(obj);
        uint8_t value = *selfVtable;
        reinterpret_cast<void(*)(void*, uint8_t)>(*reinterpret_cast<void**>(objVtable + 0x168))(obj, value);
    }
    return reinterpret_cast<void*>(1);
}
}   // namespace f4m_141cae720

// @f4 0x141cae780
namespace f4m_141cae780 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141cae780(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141cae780

// @f4 0x141cae810
namespace f4m_141cae810 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141cae810(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141cae810

// @f4 0x141cae860
namespace f4m_141cae860 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141cae860(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141cae860

// @f4 0x141cae8c0
namespace f4m_141cae8c0 {
namespace BSContainer
{
    enum ForEachResult : uint32_t
    {
        CONTINUE = 1
    };
}

struct NiAVObject140cae8c0;

struct NiAVObjectVtbl140cae8c0
{
    uint8_t pad00[0xA0];
    NiAVObject140cae8c0* (*IsLight)(NiAVObject140cae8c0* obj);
    uint8_t padA8[0xC0];
    void (*SetAppCulled)(NiAVObject140cae8c0* obj, uint8_t value);
};

struct NiAVObject140cae8c0
{
    NiAVObjectVtbl140cae8c0* vtable;
};

// m_kChildren has its storage at +0x128 and its element count at +0x132.
struct NiTObjectArray140cae8c0
{
    uint8_t pad00[0x128];
    NiAVObject140cae8c0** items;
    uint8_t pad130[2];
    uint16_t count;
};

struct NiNode140cae8c0
{
    NiTObjectArray140cae8c0 m_kChildren;
};

struct lambda_314b56da7c7a3f16916a0c129823dea9
{
    uint8_t* bAppCulled;
};

static bool HasNext(NiNode140cae8c0 const* self, uint32_t index)
{
    return index < self->m_kChildren.count && self != nullptr;
}

// Real name (symbols of the 2019-10-20 PC development build):
// NiNode::ForEachChild<<lambda_314b56da7c7a3f16916a0c129823dea9> >
// src: PC_PDB_2019 0x141cae8c0
BSContainer::ForEachResult FUN_141cae8c0(NiNode140cae8c0* self,
                                         lambda_314b56da7c7a3f16916a0c129823dea9 const& aFunctor)
{
    uint32_t index = 0;
    while (HasNext(self, index))
    {
        NiAVObject140cae8c0* child = self->m_kChildren.items[index];
        if (child != nullptr && child->vtable->IsLight(child) != nullptr)
            child->vtable->SetAppCulled(child, *aFunctor.bAppCulled);
        ++index;
    }
    return BSContainer::CONTINUE;
}
}   // namespace f4m_141cae8c0

// @f4 0x141cae940
namespace f4m_141cae940 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void FUN_141cae940(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace f4m_141cae940

// @f4 0x141cae960
namespace f4m_141cae960 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual __int64 Op(const void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void FUN_141cae960(Stream* apThis, const void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace f4m_141cae960

// @f4 0x141cae980
namespace f4m_141cae980 {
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

    void FUN_141cae980(void* buffer);
};

// Reads 1 bytes and moves the stream on by what was read.
void Reader::FUN_141cae980(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 1);
}
}   // namespace f4m_141cae980

// @f4 0x141cae9b0
namespace f4m_141cae9b0 {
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

    void FUN_141cae9b0(void* buffer);
};

// Reads 1 bytes and moves the stream on by what was read.
void Reader::FUN_141cae9b0(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 1);
}
}   // namespace f4m_141cae9b0

// @f4 0x141cae9f0
namespace f4m_141cae9f0 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x148];
	NiRefObject* p148;
};
void FUN_141cd4a20(Object* apThis);

void FUN_141cae9f0(Object* apThis)
{
	if (NiRefObject* p148 = apThis->p148)
	{
		if (_InterlockedDecrement(&p148->m_uiRefCount) == 0)
			p148->DeleteThis();
	}
	FUN_141cd4a20(apThis);
}
}   // namespace f4m_141cae9f0

// @f4 0x141caea40
namespace f4m_141caea40 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

class RefObject_141caea40
{
public:
    virtual ~RefObject_141caea40();
    virtual void DeleteThis();

    uint32_t refCount;      // 0x08
};

class Handle_141caea40
{
public:
    ~Handle_141caea40() throw()
    {
        RefObject_141caea40* p = object;
        if (p && _InterlockedDecrement((long*)&p->refCount) == 0)
            p->DeleteThis();
    }

    RefObject_141caea40* object;
};

class Base_FUN_141cd4a20
{
public:
    virtual void v0();
    ~Base_FUN_141cd4a20() throw();

    char pad08[0x148 - 0x8];
};

class BSValueNode : public Base_FUN_141cd4a20
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, true);
    }

    void* FUN_141caea40(uint32_t flags);

    Handle_141caea40 object;    // 0x148
};

void* BSValueNode::FUN_141caea40(uint32_t flags)
{
    this->BSValueNode::~BSValueNode();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141caea40

// @f4 0x141caeaf0
namespace f4m_141caeaf0 {
struct NiRTTI;
extern const NiRTTI DAT_145fff100;

class BSValueNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSValueNode::GetRTTI() const
{
    return &DAT_145fff100;
}
}   // namespace f4m_141caeaf0

// @f4 0x141caeb00
namespace f4m_141caeb00 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt140Mask1(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[320] |= 0x1;
    } else {
        fields[320] &= ~0x1;
    }
}
}   // namespace f4m_141caeb00

// @f4 0x141caeb20
namespace f4m_141caeb20 {
struct Obj {
    char m_pad[0x144];
    int m_value;
};

void FUN_141caeb20(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_141caeb20

// @f4 0x141caeb30
namespace f4m_141caeb30 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" TargetStruct* FUN_141caeb30(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_141caeb30

// @f4 0x141caeb50
namespace f4m_141caeb50 {
struct DataBlock
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint16_t unk10;
    uint16_t unk12;
};

extern "C" DataBlock* FUN_141caeb50(DataBlock* self, DataBlock* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;
    self->unk0c = source->unk0c;
    self->unk10 = source->unk10;
    self->unk12 = source->unk12;

    return self;
}
}   // namespace f4m_141caeb50

// @f4 0x141caeb80
namespace f4m_141caeb80 {
// Does nothing (an empty override or callback).
void FUN_141caeb80()
{
}
}   // namespace f4m_141caeb80

// @f4 0x141caeb90
namespace f4m_141caeb90 {
struct DataBlock
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint16_t unk10;
    uint16_t unk12;
};

extern "C" DataBlock* FUN_141caeb90(DataBlock* self, DataBlock* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;
    self->unk0c = source->unk0c;
    self->unk10 = source->unk10;
    self->unk12 = source->unk12;

    return self;
}
}   // namespace f4m_141caeb90

// @f4 0x141caebc0
namespace f4m_141caebc0 {
// The four fields this routine writes, back to back with nothing between them: eight bytes, four bytes,
// and two two-byte fields.
struct Block
{
    unsigned long long at0;
    unsigned int at8;
    unsigned short atC;
    unsigned short atE;
};

// FUN_141caebc0  // src: unknown
//
// Starts the block over: the eight-byte field at the front, the four-byte field below it and the first
// of the two two-byte fields are all set to zero - one zero value, each field written at its own width -
// and the last two bytes take the incoming value instead. Then the block is handed back to the caller,
// the same block it came in as: nothing here copies or reallocates it, and nothing reads it before
// overwriting it, so this fills the block out rather than amending what it already held. The eight
// bytes at the front go as one value, the four below them as one value, and the last four as two
// two-byte writes, which is the widest way each of these fields can be written.
Block* FUN_141caebc0(Block* block, unsigned short value)
{
    unsigned long long& head = block->at0;
    head = 0;
    block->at8 = 0;
    block->atC = 0;
    block->atE = value;
    return block;
}
}   // namespace f4m_141caebc0

// @f4 0x141caebe0
namespace f4m_141caebe0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned char uc;
	unsigned char ud;
	unsigned short ue;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned char uc;
	unsigned char ud;
	unsigned short ue;
};



Object* FUN_141caebe0(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = (unsigned char)apArg1->uc;
	apThis->ud = (unsigned char)apArg1->ud;
	apThis->ue = (unsigned short)apArg1->ue;
	return apThis;
}
}   // namespace f4m_141caebe0

// @f4 0x141caec10
namespace f4m_141caec10 {
// Does nothing (an empty override or callback).
void FUN_141caec10()
{
}
}   // namespace f4m_141caec10

// @f4 0x141caec20
namespace f4m_141caec20 {
struct FUN_141caec20_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint16_t unk0e;
};

extern "C" FUN_141caec20_Struct* FUN_141caec20(FUN_141caec20_Struct* self, FUN_141caec20_Struct* src)
{
    self->unk08 = src->unk08;
    uint64_t packed = (static_cast<uint64_t>(src->unk04) << 32) | src->unk00;
    self->unk00 = static_cast<uint32_t>(packed);
    self->unk04 = static_cast<uint32_t>(packed >> 32);
    self->unk0c = src->unk0c;
    self->unk0d = src->unk0d;
    self->unk0e = src->unk0e;
    return self;
}
}   // namespace f4m_141caec20

// @f4 0x141caec60
namespace f4m_141caec60 {
// Returns a pointer to data embedded in the object: the 16-bit relative
// offset stored at +0xE is added to the object's base address.
void* FUN_141caec60(void* obj)
{
    return (char*)obj + *(uint16_t*)((char*)obj + 0xE);
}
}   // namespace f4m_141caec60

// @f4 0x141caec70
namespace f4m_141caec70 {
// An entry of a small record holder: the 16-bit field offsets from the
// entry's base to its record buffer.
struct RecordEntry
{
    void*          unk00;
    int            unk08;
    unsigned short unk0C;
    unsigned short unk0E;
};

static_assert(offsetof(RecordEntry, unk0E) == 0xE, "");

// Returns the entry's record buffer.
unsigned char* FUN_141caec70(RecordEntry* entry)
{
    return (unsigned char*)entry + entry->unk0E;
}
}   // namespace f4m_141caec70

// @f4 0x141caec80
namespace f4m_141caec80 {
struct Entry_141caec80
{
    uint64_t a;         // 0x00
    uint32_t b;         // 0x08
    uint32_t c;         // 0x0c
    uint16_t d;         // 0x10
    uint16_t e;         // 0x12
    char pad14[4];
};

struct Block_141caec80
{
    char pad00[0xd];
    uint8_t count;              // 0x0d
    uint16_t offset;            // 0x0e

    Entry_141caec80* entries() { return (Entry_141caec80*)((char*)this + offset); }
};

void FUN_141caec80(Block_141caec80* dst, Block_141caec80* src)
{
    Entry_141caec80* d = dst->entries();
    Entry_141caec80* s = src->entries();
    uint32_t count = src->count;
    if (count)
    {
        uint64_t n = count;
        do
        {
            Entry_141caec80* p = d++;
            p->a = s->a;
            p->b = s->b;
            p->c = s->c;
            p->d = s->d;
            p->e = s->e;
            ++s;
        } while (--n);
    }
}
}   // namespace f4m_141caec80

// @f4 0x141caece0
namespace f4m_141caece0 {
// name: vtable ??_7TextureModifyBatch@BSTextureStreamer@@6B@

extern const void* const DAT_142e2ef68[];

// src: RTTI BSTextureStreamer::TextureModifyBatch (constructor)
namespace BSTextureStreamer {
class TextureModifyBatch {
public:
    TextureModifyBatch();

    const void* const* vtable;
    void* listHead;
    void* listTail;
};
}

BSTextureStreamer::TextureModifyBatch::TextureModifyBatch()
{
    vtable = DAT_142e2ef68;
    listHead = 0;
    listTail = &listHead;
}
}   // namespace f4m_141caece0

// @f4 0x141caed10
namespace f4m_141caed10 {
// The destructor of BSTextureStreamer::TextureModifyBatch: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSTextureStreamer {
// src: RTTI
class TextureModifyBatch {
public:
    virtual ~TextureModifyBatch();
};
}

BSTextureStreamer::TextureModifyBatch::~TextureModifyBatch()
{
}
}   // namespace f4m_141caed10

// @f4 0x141caed30
namespace f4m_141caed30 {
extern unsigned __int64 DAT_145fff158;
void FUN_141cb8210(unsigned __int64);

void FUN_141caed30()
{
	FUN_141cb8210(DAT_145fff158 + 0x90280);
}
}   // namespace f4m_141caed30

// @f4 0x141caed50
namespace f4m_141caed50 {
// src: the import's mangled name
class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// A list with a few counters, as the batch keeps it.
struct BSTextureStreamer_Queue
{
    BSTextureStreamer_Queue() : head(NULL), tail(&head), unk10(NULL), unk18(NULL), unk20(NULL), unk28(NULL), unk30(0) {}
    void*    head; // 0x00
    void**   tail; // 0x08
    void*    unk10;
    void*    unk18;
    void*    unk20;
    void*    unk28;
    uint32_t unk30;
};

extern void* DAT_142e2f0f0[]; // ??_7TextureModifyBatchNoLimit@BSTextureStreamer@@6B@

namespace BSTextureStreamer
{
    // src: RTTI
    // The part set up before the members: the list head and the vtable.
    struct TextureModifyBatchNoLimit_Head
    {
        TextureModifyBatchNoLimit_Head() throw()
        {
            head = NULL;
            tail = &head;
            vtable = DAT_142e2f0f0;
        }
        void** vtable; // 0x00
        void*  head;   // 0x08
        void** tail;   // 0x10
    };

    class TextureModifyBatchNoLimit : public TextureModifyBatchNoLimit_Head
    {
    public:
        TextureModifyBatchNoLimit() throw() : unk50(NULL), unk58(NULL), unk60(false) {}

        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void  operator delete(void*) {}

        static void FUN_141caed50(TextureModifyBatchNoLimit** out);

        BSTextureStreamer_Queue queue;  // 0x18
        void* unk50;
        void* unk58;
        bool  unk60;
    };

    // Creates a batch.
    void TextureModifyBatchNoLimit::FUN_141caed50(TextureModifyBatchNoLimit** out)
    {
        *out = new TextureModifyBatchNoLimit;
    }
}
}   // namespace f4m_141caed50

// @f4 0x141caedf0
namespace f4m_141caedf0 {
extern unsigned char DAT_145fff160[];
extern void* DAT_145fff158;
void* FUN_141cb2740(void*);

void FUN_141caedf0()
{
    if (DAT_145fff158 == 0)
    {
        DAT_145fff158 = FUN_141cb2740(DAT_145fff160);
    }
}
}   // namespace f4m_141caedf0

// @f4 0x141caee20
namespace f4m_141caee20 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145fff158;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void FUN_141caee20() {
    if (DAT_145fff158) {
        DAT_145fff158->Destroy(false);
        DAT_145fff158 = nullptr;
    }
}
}   // namespace f4m_141caee20

// @f4 0x141caee50
namespace f4m_141caee50 {
extern void* DAT_145fff158;
void FUN_141cb8ce0(void*);

void FUN_141caee50()
{
    FUN_141cb8ce0(DAT_145fff158);
}
}   // namespace f4m_141caee50

// @f4 0x141caee70
namespace f4m_141caee70 {
extern void* DAT_145fff158;
void FUN_141cb69b0(void*, void*, void*);

void FUN_141caee70(void* apArg1, void* apArg2)
{
    FUN_141cb69b0(DAT_145fff158, apArg1, apArg2);
}
}   // namespace f4m_141caee70

// @f4 0x141caee90
namespace f4m_141caee90 {
extern void* DAT_145fff158;
void FUN_141cb6650(void*, void*);

void FUN_141caee90(void* apArg1)
{
    FUN_141cb6650(DAT_145fff158, apArg1);
}
}   // namespace f4m_141caee90

// @f4 0x141caeeb0
namespace f4m_141caeeb0 {
// Forwards the call to the manager singleton.

struct Manager
{
	void* FUN_141cb63e0(void* a_first, void* a_second, void* a_third, bool a_flag, int32_t a_value, bool a_option);
};

extern Manager* DAT_145fff158;

void* FUN_141caeeb0(void* a_first, void* a_second, void* a_third, bool a_flag, int32_t a_value, bool a_option)
{
	return DAT_145fff158->FUN_141cb63e0(a_first, a_second, a_third, a_flag, a_value, a_option);
}
}   // namespace f4m_141caeeb0

// @f4 0x141caeef0
namespace f4m_141caeef0 {
extern unsigned __int64 DAT_145fff158;
void FUN_141cb9760(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned int, unsigned int, unsigned char);

void FUN_141caeef0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned int auiArg4, unsigned int auiArg5, unsigned char auiArg6)
{
	FUN_141cb9760(DAT_145fff158, auiArg0, auiArg1, auiArg2, (unsigned char)auiArg3, (unsigned int)auiArg4, (unsigned int)auiArg5, (unsigned char)((unsigned char)auiArg6));
}
}   // namespace f4m_141caeef0

// @f4 0x141caef40
namespace f4m_141caef40 {
extern void* DAT_145fff158;
void FUN_141cbb510(void*, void*);

void FUN_141caef40(void* apArg1)
{
    FUN_141cbb510(DAT_145fff158, apArg1);
}
}   // namespace f4m_141caef40

// @f4 0x141caef60
namespace f4m_141caef60 {
extern void *DAT_145fff158;
void FUN_141cb65d0(void *global, void *object);

void FUN_141caef60(void *object) {
  void *global = DAT_145fff158;
  FUN_141cb65d0(global, object);
}
}   // namespace f4m_141caef60

// @f4 0x141caef80
namespace f4m_141caef80 {
struct Node_141caef80 {
    void* next;  // 00
};

struct List_141caef80 {
    void* vtable;           // 00
    Node_141caef80 head;    // 08
    Node_141caef80* tail;   // 10
};

// src: reasoned; empties the list (tail points at the head, head next null). Name unknown.
void FUN_141caef80(List_141caef80* list)
{
    list->tail = &list->head;
    list->head.next = 0;
}
}   // namespace f4m_141caef80

// @f4 0x141caefa0
namespace f4m_141caefa0 {
extern void* DAT_145fff158;  // the global manager

bool FUN_141cbad00(void* manager, void* a, void* b, void* c, int d);

// src: reasoned; asks the global manager through FUN_141cbad00 and adds 1 to *count when it succeeds. Name unknown.
void FUN_141caefa0(void* a, void* b, void* c, int* count, int d)
{
    bool found = FUN_141cbad00(DAT_145fff158, a, b, c, d);
    *count += found;
}
}   // namespace f4m_141caefa0

// @f4 0x141caefe0
namespace f4m_141caefe0 {
extern "C" void* DAT_145fff158;
extern "C" void* DAT_142c17500;
extern "C" void FUN_141cb3f90(void* self, void* ptr);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

struct Cls_141caefe0 {
    uint8_t unk00[8];
    void* field08;
    void* field10;
};

extern "C" bool FUN_141caefe0(Cls_141caefe0* self)
{
    void* ptr = self->field08;
    uint8_t* base = static_cast<uint8_t*>(DAT_145fff158);
    void** slot = &self->field08;
    if (ptr != nullptr) {
        FUN_141cb3f90(base + 0x88080, ptr);
        self->field10 = slot;
        *slot = nullptr;
        SetEvent(*reinterpret_cast<void**>(base + 0x98da0));
    }
    return true;
}
}   // namespace f4m_141caefe0
