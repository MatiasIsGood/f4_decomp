// src/f4staging/f4blk_140b30000_2_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>

// @f4 0x140b324e0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140b324e0 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arOther);
    void* pData;
};

class BSReadWriteLock
{
public:
    BSReadWriteLock() throw();   // Q14: nothrow, as for IMenu()
    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class BSTAlignedHeapArrayAllocatorBase
{
public:
    BSTAlignedHeapArrayAllocatorBase() throw();   // Q14: nothrow, as for IMenu()
    void* pData;
    uint32_t uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T>
class BSTOptional
{
public:
    BSTOptional() : bInitialized(false) {}
    T Value;
    bool bInitialized;
};

struct HUDModeType { BSFixedString Name; };

class SWFToCodeFunctionHandler
{
public:
    virtual void Func_SWFToCodeFunctionHandler();
    uint64_t unk08;
};

class BSInputEventUser
{
public:
    virtual void Func_BSInputEventUser();
    uint64_t unk08;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    IMenu() throw();   // Q14: nothrow keeps the frame without unwind states
    virtual void Func_IMenu();
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    BSFixedString MenuName;     // 48
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

class BSGFxShaderFXTarget { public: virtual void Func_BSGFxShaderFXTarget(); };
class ButtonHintBar { public: virtual void Func_ButtonHintBar(); };
struct UIShaderFXInfo { uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; };

struct UIStrings
{
    uint64_t unk00;
    uint64_t unk08;
    BSFixedString GameMenuBaseName;   // 10
};
extern UIStrings* DAT_145a600f0;

class GameMenuBase : public IMenu
{
protected:
    GameMenuBase();
public:
    virtual void Func_GameMenuBase();

    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjectsA;                                   // 70
    BSGFxShaderFXTarget* pFilterHolder;                                                        // 88
    ButtonHintBar* pButtonHintBar_mc;                                                          // 90
    BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocatorBase> CachedColorFXInfosA;                 // 98
    BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocatorBase> CachedBackgroundFXInfosA;            // b0
    BSReadWriteLock CachedQuadsLock;                                                                           // c8
    BSTOptional<HUDModeType> MenuHUDMode;                                                                      // d0
};

// src: PC_PDB_2019 0x140b324e0
GameMenuBase::GameMenuBase() : pFilterHolder(0), pButtonHintBar_mc(0)
{
    MenuName = DAT_145a600f0->GameMenuBaseName;
}
}   // namespace f4m_140b324e0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
