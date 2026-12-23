// src/f4staging/f4blk_140010000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140014210
namespace f4m_140014210 {
// src: PC_PDB_2019 0x140014210
// Shared/AI/BGSProcedurePlayIdle.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class TESObjectREFR;
class BGSAction;
class TESIdleForm;

// Only ActionInput's size matters here: its destructor is called out of line.  src: modding community (layout, names)
class ActionInput
{
public:
    virtual ~ActionInput();

    NiPointer<TESObjectREFR> spSource;
    NiPointer<TESObjectREFR> spTarget;
    BGSAction* pAction;
    unsigned int uiInputType;
};

// src: modding community (layout, names)
class ActionOutput
{
public:
    BSFixedString strAnimEvent;
    BSFixedString strTargetAnimEvent;
    unsigned int uiResult;
    TESIdleForm* pSequence;
    TESIdleForm* pAnimObjIdle;
    unsigned int uiSequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    virtual ~BGSActionData() {}

    unsigned int uiFlags;
};

class TESActionData : public BGSActionData
{
public:
    virtual ~TESActionData() {}
};

// BGSActionData::`scalar deleting destructor'
void* FUN_140014210(BGSActionData* p, unsigned int uiFlags)
{
    p->BGSActionData::~BGSActionData();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_140014210

// @f4 0x140014380
namespace f4m_140014380 {
// src: PC_PDB_2019 0x140014380
// Shared/AI/BGSProcedurePlayIdle.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class TESObjectREFR;
class BGSAction;
class TESIdleForm;

// Only ActionInput's size matters here: its destructor is called out of line.  src: modding community (layout, names)
class ActionInput
{
public:
    virtual ~ActionInput();

    NiPointer<TESObjectREFR> spSource;
    NiPointer<TESObjectREFR> spTarget;
    BGSAction* pAction;
    unsigned int uiInputType;
};

// src: modding community (layout, names)
class ActionOutput
{
public:
    BSFixedString strAnimEvent;
    BSFixedString strTargetAnimEvent;
    unsigned int uiResult;
    TESIdleForm* pSequence;
    TESIdleForm* pAnimObjIdle;
    unsigned int uiSequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    virtual ~BGSActionData() {}

    unsigned int uiFlags;
};

class TESActionData : public BGSActionData
{
public:
    virtual ~TESActionData() {}
};

// TESActionData::`scalar deleting destructor'
void* FUN_140014380(TESActionData* p, unsigned int uiFlags)
{
    p->TESActionData::~TESActionData();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_140014380

// @f4 0x1400144e0
namespace f4m_1400144e0 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);

struct UnkArray_1400144e0
{
    UnkArray_1400144e0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList_1400144e0
{
    UnkList_1400144e0() { unk18 = false; }

    UnkArray_1400144e0 unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    UnkList_1400144e0 unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedurePlayIdle : public BGSProcedureBase
{
public:
    virtual ~BGSProcedurePlayIdle();
};

BGSProcedureBase* FUN_1400144e0()
{
    return new BGSProcedurePlayIdle();
}
}   // namespace f4m_1400144e0

// @f4 0x140014580
namespace f4m_140014580 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
	__forceinline static MemoryManager& GetSingleton()
	{
		if (DAT_1438cce00 != 2)
			UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
		return DAT_1438cc980;
	}
	void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
	static void UpdateInitState(char* apManager, unsigned int* apState);
};

class BSFixedString
{
public:
	BSFixedString& operator=(const BSFixedString& rhs);
	void* pData;
};

struct ActionInput
{
	virtual ~ActionInput();
	void CopyTo(ActionInput* apTarget);
	void* pad08[4];
};

struct ActionOutput
{
	BSFixedString strAnimEvent;
	BSFixedString strTargetEvent;
	unsigned int uiResult;
	unsigned int pad14;
	void* pSequence;
	void* pAnimGraph;
	unsigned int uiSequenceIndex;
	unsigned int pad2c;

	ActionOutput& operator=(const ActionOutput& rhs)
	{
		strAnimEvent = rhs.strAnimEvent;
		uiResult = rhs.uiResult;
		void* pSeq = rhs.pSequence;
		unsigned int uiIndex = rhs.uiSequenceIndex;
		pSequence = pSeq;
		uiSequenceIndex = uiIndex;
		return *this;
	}
	void CopyTo(ActionOutput* apTarget) const
	{
		*apTarget = *this;
	}
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
	__forceinline static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
	virtual BGSActionData* CreateCopy() const;
	unsigned int uiFlags;
protected:
	BGSActionData();
};

// src: PC_PDB_2019 0x140014580
BGSActionData* BGSActionData::CreateCopy() const
{
	BGSActionData* pCopy = new BGSActionData();
	const_cast<BGSActionData*>(this)->ActionInput::CopyTo(pCopy);
	ActionOutput::CopyTo(pCopy);
	return pCopy;
}
}   // namespace f4m_140014580
