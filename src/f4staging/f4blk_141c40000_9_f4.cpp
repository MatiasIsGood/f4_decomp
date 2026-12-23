// src/f4staging/f4blk_141c40000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stddef.h>
#include <new>

// @f4 0x141c49010
namespace f4m_141c49010 {
// src: PC_PDB_2019 NiTextKey, size 0x10: m_fTime at 0x0, m_kText at 0x8
class NiTextKey
{
public:
	float m_fTime;
	BSFixedString m_kText;
};

// src: PC_PDB_2019 NiString, size 0x8: m_kHandle at 0x0
class NiString
{
public:
	NiString(const char* pcStr);
	~NiString();
	bool ToFloat(float& f);

private:
	char* m_kHandle;
};

// src: PC_PDB_2019 BSAnimNote, size 0x18: eType at 0x10, fTime at 0x14
class BSAnimNote
{
public:
	virtual bool ParseTextKey(const NiTextKey* apTextKey);

protected:
	char pad_08[8];
	int eType;
	float fTime;
};

// src: PC_PDB_2019 BSLookIKNote, size 0x20: fGain at 0x18, eState (LOOKIK_STATE) at 0x1c
class BSLookIKNote : public BSAnimNote
{
public:
	virtual bool ParseTextKey(const NiTextKey* apTextKey);

	float fGain;
	int eState;
};

// src: PC_PDB_2019 0x141c49010
bool BSLookIKNote::ParseTextKey(const NiTextKey* apTextKey)
{
	bool bret = BSAnimNote::ParseTextKey(apTextKey);
	const char* ptext = apTextKey->m_kText.QString();

	if (strncmp(ptext, "LookIK", 6) == 0)
	{
		ptext += 6;
		if (!bret || *ptext != ' ')
			return false;
		ptext++;

		char gain[5];
		strncpy_s(gain, ptext, 4);
		{
			NiString gainStr(gain);
			if (!gainStr.ToFloat(fGain))
				bret = false;
			ptext += 4;
		}

		if (bret && *ptext == ' ')
		{
			ptext++;
			if (strncmp(ptext, "Start", 5) == 0)
				eState = 1;
			if (strncmp(ptext, "Stop", 4) != 0)
				return bret;
			eState = 2;
			return bret;
		}
	}
	return bret;
}
}   // namespace f4m_141c49010

// @f4 0x141c49400
namespace f4m_141c49400 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void FUN_141b0f450(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// Sets the thread's memory context for the allocations made while it is in scope.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

class NiCloningProcess;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pOld = m_pObject;
        T* pNew = arPointer.m_pObject;
        if (pOld != pNew)
        {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
};

class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

extern const NiQuaternion DAT_143848c00;   // NiQuaternion::IDENTITY

// the transform data a NiTransformInterpolator starts from (named as in the shared symbol map)
struct NiRefData_141c200d0;

class NiTransformInterpolator : public NiObject
{
public:
    NiTransformInterpolator(NiRefData_141c200d0* apData);
    void CopyMembers(NiTransformInterpolator* apDest, NiCloningProcess& arCloning);
    char cUnk10[0x38];
};

class BSRotAccumTransfInterpolator : public NiTransformInterpolator
{
public:
    BSRotAccumTransfInterpolator() : NiTransformInterpolator(0), m_kRotation(DAT_143848c00) {}
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    void CopyMembers(BSRotAccumTransfInterpolator* apDest, NiCloningProcess& arCloning)
    {
        NiTransformInterpolator::CopyMembers(apDest, arCloning);
        apDest->m_kRotation = m_kRotation;
    }
    NiQuaternion m_kRotation;
};

// src: PC_PDB_2019 0x141c49400
NiObject* BSRotAccumTransfInterpolator::CreateClone(NiCloningProcess& arCloning)
{
    MemoryContextScope kContext(0x74);
    BSRotAccumTransfInterpolator* pkClone = new BSRotAccumTransfInterpolator;
    CopyMembers(pkClone, arCloning);
    return pkClone;
}
}   // namespace f4m_141c49400

// @f4 0x141c49aa0
namespace f4m_141c49aa0 {
class NiBinaryStream {
public:
    struct Methods {
        void* operations[5];
        size_t (*read)(NiBinaryStream*, void*, size_t);
    } *methods;
    size_t absolutePosition;
    void Read(void* destination, size_t bytes) {
        absolutePosition += methods->read(this, destination, bytes);
    }
};
class NiStream {
public:
    char streamState[0x398];
    NiBinaryStream* m_pkIstr;
    template<class T> void Read(T& value) { m_pkIstr->Read(&value, sizeof(T)); }
};
class BSFixedString;
class MemoryManager;
class NiKeyBasedInterpolator;
class NiObject;
class NiQuatTransform;
class NiStream;
extern void FUN_141c2c980(NiKeyBasedInterpolator *self, class NiStream & kStream);
extern void FUN_141b0f450(char * apInstanceBuffer, unsigned int * apuiInitFence);
extern void * FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern void FUN_141bb9a50(NiStream *self, class BSFixedString & kString);
extern void FUN_141c1c000(NiQuatTransform *self, class NiStream & kStream);
extern class NiObject * FUN_141bba130(NiStream *self);

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (!newRefCount) DeleteThis();
    }
};
class NiFloatData : public NiObject {};
class NiKeyBasedInterpolator {
    char interpolationState[24];
};
class NiQuatTransform {
    float translate[3], rotation[4], scale;
};
class BSFixedString { const char* entry; };
class BSTreadTransfInterpolator : public NiKeyBasedInterpolator {
    struct LinkInfo {
        LinkInfo();
        ~LinkInfo();
        static void* operator new[](size_t size) {
            if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            return FUN_141b0efd0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), size, 0, false);
        }
        NiQuatTransform first, second;
        BSFixedString name;
    };
    LinkInfo* Links;
    unsigned uiNumLinks;
    float fCurrLerp, fDiffLerp;
    unsigned uiLastLerpIdx;
    NiFloatData* spLerpData;
public:
    void LoadBinary(NiStream&);
};

// src: PC_PDB_2019 0x141c49aa0
void BSTreadTransfInterpolator::LoadBinary(NiStream& arStream)
{
    FUN_141c2c980(this, arStream);
    arStream.Read(uiNumLinks);
    Links = new LinkInfo[uiNumLinks];
    for (unsigned i = 0; i < uiNumLinks; ++i) {
        FUN_141bb9a50(&arStream, Links[i].name);
        FUN_141c1c000(&Links[i].first, arStream);
        FUN_141c1c000(&Links[i].second, arStream);
    }
    NiFloatData* data = static_cast<NiFloatData*>(FUN_141bba130(&arStream));
    NiFloatData* old = spLerpData;
    if (old != data) {
        if (data) _InterlockedIncrement(&data->refCount);
        spLerpData = data;
        if (old) old->DecRefCount();
    }
}
}   // namespace f4m_141c49aa0

// @f4 0x141c49d90
namespace f4m_141c49d90 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
class NiObject {
public:
    virtual ~NiObject();
protected:
    uint32_t refCount;
};

// src: RTTI
class NiKeyBasedInterpolator : public NiObject {
protected:
    // NiKeyBasedInterpolator::NiKeyBasedInterpolator  // src: PC_PDB_2019 0x141c2cc50
    NiKeyBasedInterpolator();
    uint8_t pad010[0x8];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSTreadTransfInterpolator : public NiKeyBasedInterpolator {
public:
    BSTreadTransfInterpolator() : field018(0), field020(0), field028(0), field030(0), field034(0.0f) {}
    static NiObject* CreateObject();

    void* field018;  // src: reasoned (+0x18)
    void* field020;  // src: reasoned (+0x20)
    void* field028;  // src: reasoned (+0x28)
    uint32_t field030;  // src: reasoned (+0x30)
    float field034;  // src: reasoned (+0x34)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c49d90
NiObject* BSTreadTransfInterpolator::CreateObject()
{
    MemoryContextScope context(0x74);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(BSTreadTransfInterpolator), 0, false);
    if (memory) {
        return new (memory) BSTreadTransfInterpolator;
    }
    return 0;
}
}   // namespace f4m_141c49d90

// @f4 0x141c49e50
namespace f4m_141c49e50 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& Instance() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, uint32_t alignment, bool alignmentRequired);

protected:
    static void UpdateInitState(char* buffer, uint32_t* initFence);
};

// Sets the thread's memory context for the lifetime of the scope.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiCloningProcess;
class NiFloatData;

class NiRefObject {
public:
    virtual void* DeleteThis(uint32_t flags);

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* p);

    uint32_t m_uiRefCount; // +0x08
};

class NiObject : public NiRefObject {
public:
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
};

class NiInterpolator : public NiObject {
public:
    float m_fLastTime; // +0x10
};

class NiKeyBasedInterpolator : public NiInterpolator {
protected:
    NiKeyBasedInterpolator();
};

class BSTreadTransfInterpolator : public NiKeyBasedInterpolator {
public:
    struct LinkInfo;

    BSTreadTransfInterpolator()
        : Links(0), uiNumLinks(0), fCurrLerp(0.0f), fDiffLerp(0.0f), uiLastLerpIdx(0), spLerpData(0) {}

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(BSTreadTransfInterpolator* pkDest, NiCloningProcess& kCloning);

    LinkInfo* Links;          // +0x18
    uint32_t uiNumLinks;      // +0x20
    float fCurrLerp;          // +0x24
    float fDiffLerp;          // +0x28
    uint32_t uiLastLerpIdx;   // +0x2C
    NiFloatData* spLerpData;  // +0x30
};

// Creates an empty interpolator of the same type and copies this one's members into it.
NiObject* BSTreadTransfInterpolator::CreateClone(NiCloningProcess& kCloning) // src: PC_PDB_2019 0x141c49e50
{
    MemoryContextScope context(0x74);
    BSTreadTransfInterpolator* pkClone = new BSTreadTransfInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
}   // namespace f4m_141c49e50
