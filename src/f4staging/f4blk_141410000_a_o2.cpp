// src/f4staging/f4blk_141410000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14141a060
namespace f4m_14141a060 {
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1
};
} // namespace BSContainer

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    void* pVTable;
    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& ausUniqueID, unsigned int& auiContainerID) const;
    TESForm* GetOwner() const;
};

// src: PC_PDB_2019 (BGSInventoryItem::Stack)
class InventoryStack
{
public:
    void* pVTable;
    unsigned int uiRefCount;
    InventoryStack* pNextStack;
    ExtraDataList* pExtra;
};

// Finds the faction owner of the stack with a given unique ID.  src: reasoned (lambda in BGSTESObjectREFRBindings.cpp)
struct FindStackFactionOwnerFunctor
{
    BSContainer::ForEachResult FUN_14141a060(const InventoryStack& arStack) const;

    unsigned short usUniqueID;
    TESForm**** ppppOwner;
};

// src: PC_PDB_2019 0x14141a060
BSContainer::ForEachResult FindStackFactionOwnerFunctor::FUN_14141a060(const InventoryStack& arStack) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    unsigned short usitemID = 0;
    unsigned int uicontainerID = 0;
    arStack.pExtra->GetUniqueID(usitemID, uicontainerID);
    if (usitemID == usUniqueID)
    {
        TESForm*** pppOwner = *ppppOwner;
        TESForm* pOwner = arStack.pExtra->GetOwner();
        if (pOwner && pOwner->cFormType == 0xe)
            **pppOwner = pOwner;
        eResult = BSContainer::Stop;
    }
    return eResult;
}
}   // namespace f4m_14141a060

// @f4 0x14141a110
namespace f4m_14141a110 {
struct Item_14141a1c0
{
    char pad00[0x18];
    void* data;                 // 0x18
};

struct Visitor_14141a1c0
{
    uint16_t id;                // 0x00
    bool*** result;             // 0x08
};

void FUN_140097c20(void* data, uint16_t* id, uint32_t* extra);
bool FUN_14008b0d0(void* data);

// Visitor: when the item's id matches, stores FUN_14008b0d0 for it through the result pointer and stops (0);
// otherwise continues (1).
int FUN_14141a110(Visitor_14141a1c0* visitor, Item_14141a1c0* item)
{
    int result = 1;
    uint16_t id = 0;
    uint32_t extra = 0;
    FUN_140097c20(item->data, &id, &extra);
    if (id == visitor->id)
    {
        bool** out = *visitor->result;
        **out = FUN_14008b0d0(item->data);
        result = 0;
    }
    return result;
}
}   // namespace f4m_14141a110

// @f4 0x14141a1c0
namespace f4m_14141a1c0 {
struct Item_14141a1c0
{
    char pad00[0x18];
    void* data;                 // 0x18
};

struct Visitor_14141a1c0
{
    uint16_t id;                // 0x00
    bool*** result;             // 0x08
};

void FUN_140097c20(void* data, uint16_t* id, uint32_t* extra);
bool FUN_1400989a0(void* data);

// Visitor: when the item's id matches, stores FUN_1400989a0 for it through the result pointer and stops (0);
// otherwise continues (1).
int FUN_14141a1c0(Visitor_14141a1c0* visitor, Item_14141a1c0* item)
{
    int result = 1;
    uint16_t id = 0;
    uint32_t extra = 0;
    FUN_140097c20(item->data, &id, &extra);
    if (id == visitor->id)
    {
        bool** out = *visitor->result;
        **out = FUN_1400989a0(item->data);
        result = 0;
    }
    return result;
}
}   // namespace f4m_14141a1c0

// @f4 0x14141a550
namespace f4m_14141a550 {
// The _Func_impl vtable.  src: RTTI (_Func_impl lambda_d82ec403d6fa397ed31c217cc4b28817)
extern "C" char DAT_142db0ea8[];

// The engine's interned string.  src: RTTI (BSFixedString)
class BSFixedString {
public:
    void* m_pData;   // +0x00
    BSFixedString(const BSFixedString& other);
};

// The captured callable.  src: RTTI (_Callable_obj lambda_d82ec403d6fa397ed31c217cc4b28817)
struct Lambda {
    BSFixedString m_name;   // +0x00
    void* m_pList;          // +0x08
};

// The std::function implementation.  src: RTTI (_Func_impl)
struct FuncImpl_14141a550 {
    void* m_pVTable;   // +0x00
    Lambda m_callee;   // +0x08
    FuncImpl_14141a550(const Lambda& callee);
};

// Copies the captured callable into the std::function.  src: reasoned name
FuncImpl_14141a550::FuncImpl_14141a550(const Lambda& callee)
    : m_pVTable(DAT_142db0ea8), m_callee(callee)
{
}
}   // namespace f4m_14141a550

// @f4 0x14141a840
namespace f4m_14141a840 {
void FUN_141b41d70(void*);
void* FUN_14141a840(void* apArg1, void* apArg2)
{
    FUN_141b41d70(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_14141a840

// @f4 0x14141a870
namespace f4m_14141a870 {
void FUN_141b41d70(void*);
void* FUN_14141a870(void* apArg1, void* apArg2)
{
    FUN_141b41d70(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_14141a870

// @f4 0x14141a8a0
namespace f4m_14141a8a0 {
// The _Func_impl vtable.  src: RTTI (_Func_impl lambda_d82ec403d6fa397ed31c217cc4b28817)
extern "C" char DAT_142db0ea8[];

// The engine's interned string.  src: RTTI (BSFixedString)
class BSFixedString {
public:
    void* m_pData;   // +0x00
    BSFixedString(const BSFixedString& other);
};

// The captured callable.  src: RTTI (_Callable_obj lambda_d82ec403d6fa397ed31c217cc4b28817)
struct Lambda {
    BSFixedString m_name;   // +0x00
    void* m_pList;          // +0x08
};

// The std::function implementation.  src: RTTI (_Func_impl)
struct FuncImpl {
    void* m_pVTable;   // +0x00
    Lambda m_callee;   // +0x08
    FuncImpl(const Lambda& callee);
};

// Copies the captured callable into the std::function.  src: reasoned name
FuncImpl::FuncImpl(const Lambda& callee)
    : m_pVTable(DAT_142db0ea8), m_callee(callee)
{
}
}   // namespace f4m_14141a8a0

// @f4 0x14141ace0
namespace f4m_14141ace0 {
void FUN_14141c3c0(void* apThis);

void* FUN_14141ace0(void* apThis)
{
	FUN_14141c3c0(apThis);
	return apThis;
}
}   // namespace f4m_14141ace0

// @f4 0x14141ade0
namespace f4m_14141ade0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// The _Func_impl vtable.  src: RTTI (_Func_impl lambda_d82ec403d6fa397ed31c217cc4b28817)
extern "C" char DAT_142db0ea8[];

// The engine's interned string.  src: RTTI (BSFixedString)
class BSFixedString {
public:
    void* m_pData;   // +0x00
    BSFixedString(const BSFixedString& other);
};

// The captured callable.  src: RTTI (_Callable_obj lambda_d82ec403d6fa397ed31c217cc4b28817)
struct Lambda {
    BSFixedString m_name;   // +0x00
    void* m_pList;          // +0x08
};

// The std::function implementation.  src: RTTI (_Func_impl)
struct FuncImpl_14141ade0 {
    void* m_pVTable;   // +0x00
    Lambda m_callee;   // +0x08
    FuncImpl_14141ade0(const Lambda& callee);
};

// Copies the captured callable into the std::function.  src: reasoned name
FuncImpl_14141ade0::FuncImpl_14141ade0(const Lambda& callee)
    : m_pVTable(DAT_142db0ea8), m_callee(callee)
{
}
}   // namespace f4m_14141ade0

// @f4 0x14141ae50
namespace f4m_14141ae50 {
// GameScript::(anonymous namespace)::WriteStackWrapper: two flags, then the wrapped stack writer.  src: RTTI
struct WriteStackWrapperData {
    void* data[4];
};
struct WriteStackWrapper_14141ae50 {
    const void* const* vtable;
    bool first;
    bool second;
    WriteStackWrapperData writer;
};

// vtable of GameScript::(anonymous namespace)::WriteStackWrapper (src: RTTI)
extern const void* const DAT_142da6e28[];
// constructor of the wrapped writer
void FUN_14141a8f0(WriteStackWrapperData* writer, void* stack);

// src: RTTI (??_7WriteStackWrapper@?A0x98048b72@GameScript@@6B@): one of its per-unit constructor copies
WriteStackWrapper_14141ae50* ConstructWriteStackWrapper_14141ae50(WriteStackWrapper_14141ae50* wrapper, void* stack, bool first, bool second)
{
    wrapper->first = true;
    wrapper->second = false;
    wrapper->vtable = DAT_142da6e28;
    FUN_14141a8f0(&wrapper->writer, stack);
    wrapper->first = first;
    wrapper->second = second;
    return wrapper;
}
}   // namespace f4m_14141ae50

// @f4 0x14141af60
namespace f4m_14141af60 {
// GameScript::(anonymous namespace)::WriteStackWrapper: two flags, then the wrapped stack writer.  src: RTTI
struct WriteStackWrapperData {
    void* data[4];
};
struct WriteStackWrapper_14141af60 {
    const void* const* vtable;
    bool first;
    bool second;
    WriteStackWrapperData writer;
};

// vtable of GameScript::(anonymous namespace)::WriteStackWrapper (src: RTTI)
extern const void* const DAT_142da6e28[];
// constructor of the wrapped writer
void FUN_14141a980(WriteStackWrapperData* writer, void* stack);

// src: RTTI (??_7WriteStackWrapper@?A0x98048b72@GameScript@@6B@): one of its per-unit constructor copies
WriteStackWrapper_14141af60* ConstructWriteStackWrapper_14141af60(WriteStackWrapper_14141af60* wrapper, void* stack, bool first, bool second)
{
    wrapper->first = true;
    wrapper->second = false;
    wrapper->vtable = DAT_142da6e28;
    FUN_14141a980(&wrapper->writer, stack);
    wrapper->first = first;
    wrapper->second = second;
    return wrapper;
}
}   // namespace f4m_14141af60
