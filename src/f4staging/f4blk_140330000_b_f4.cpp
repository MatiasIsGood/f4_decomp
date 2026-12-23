// src/f4staging/f4blk_140330000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include <stddef.h>

// @f4 0x14033b140
namespace f4m_14033b140 {
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear(bool release)
    {
        if (data) {
            if (release)
                Deallocate();
            size = 0;
        }
    }
};

class BSFixedStringCS {
public:
    BSFixedStringCS& operator=(const BSFixedStringCS&);
    BSStringPool::Entry* pData;
};

class BGSLocalizedString {
public:
    BGSLocalizedString(const char*);
    BSFixedStringCS StringData;
};

class TESObject : public TESForm {};
namespace BGSMod { namespace Template {
    class Items : public BaseFormComponent { BSTArray<void*> uiUnknown08; /* meaning unknown */ };
}}
class BGSTransform;
class BGSPreviewTransform : public BaseFormComponent { BGSTransform* uiUnknown08; /* meaning unknown */ };
class BGSSoundTagComponent : public BaseFormComponent {};
class TESBoundObject : public TESObject {
    struct BOUND_DATA {
        short uiUnknown00;  // meaning unknown
        short uiUnknown02;  // meaning unknown
        short uiUnknown04;  // meaning unknown
        short uiUnknown06;  // meaning unknown
        short uiUnknown08;  // meaning unknown
        short uiUnknown0A;  // meaning unknown
    } BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

class TESFullName : public BaseFormComponent { BGSLocalizedString uiUnknown08; /* meaning unknown */ };
namespace BSResource { struct ID; }
class TESModel : public BaseFormComponent {
    BSFixedString cModel;
    BSResource::ID* pTexturesA;
    BSResource::ID* pMaterialsA;
    unsigned* pAddonsA;
    unsigned char uiNumTextures, uiNumTexturesSRGB, uiNumAddons, NumMaterials, cFlags;
};
class BGSMaterialSwap;
class BGSModelMaterialSwap : public TESModel {
    BGSMaterialSwap* uiUnknown30; /* meaning unknown */
    float uiUnknown38; /* meaning unknown */
};
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class BGSKeyword;
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
    BGSKeyword** pKeywordsA;
    unsigned uiNumKeywords;
};

class TESBoundAnimObject : public TESBoundObject {};
class TESMagicCasterForm {};
class TESMagicTargetForm {};
class DestructibleObjectData;
class BGSSoundDescriptorForm;
class BGSDestructibleObjectForm : public BaseFormComponent { DestructibleObjectData* pData; };
class BGSOpenCloseForm : public BaseFormComponent {};
class BGSNativeTerminalForm : public BaseFormComponent { uint64_t uiUnknown08; /* meaning unknown */ };

class TESObjectDOOR : public TESBoundAnimObject, public TESFullName, public BGSModelMaterialSwap,
                      public TESMagicCasterForm, public TESMagicTargetForm, public BGSDestructibleObjectForm,
                      public BGSOpenCloseForm, public BGSKeywordForm, public BGSNativeTerminalForm {
public:
    virtual void ClearData();
    BGSLocalizedString AltOpenText;
    BGSLocalizedString AltCloseText;
    BGSSoundDescriptorForm* pOpenSound;
    BGSSoundDescriptorForm* pCloseSound;
    BGSSoundDescriptorForm* pLoopSound;
    unsigned char cFlags;
    BSTArray<TESForm*> RandomTeleports;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

extern unsigned int DAT_1458d0698;
extern BGSLocalizedString DAT_1458d0690;  // empty
extern void FUN_142b543e0();  // destroys empty at exit

// src: PC_PDB_2019 0x14033b140
void TESObjectDOOR::ClearData()
{
    AutoMemContext doorContext(static_cast<MEM_CONTEXT>(98), false, 0, 0);
    {
        AutoMemContext arrayContext(static_cast<MEM_CONTEXT>(98), false, 0, 0);
        RandomTeleports.Clear(true);
    }

    if (!(DAT_1458d0698 & 1)) {
        DAT_1458d0698 |= 1;
        new (&DAT_1458d0690) BGSLocalizedString("");
        atexit(FUN_142b543e0);
    }
    AltOpenText = DAT_1458d0690;
    if (!(DAT_1458d0698 & 1)) {
        DAT_1458d0698 |= 1;
        new (&DAT_1458d0690) BGSLocalizedString("");
        atexit(FUN_142b543e0);
    }
    AltCloseText = DAT_1458d0690;
}
}   // namespace f4m_14033b140

// @f4 0x14033b720
namespace f4m_14033b720 {
extern __declspec(thread) int DAT_146a8c9c0;
struct Context { int previous;Context(int value):previous(DAT_146a8c9c0){DAT_146a8c9c0=value;}~Context(){DAT_146a8c9c0=previous;} };
struct Form_FUN_14033b720;
struct LinkFunctor_FUN_14033b720 { Form_FUN_14033b720* owner;unsigned* id; };
struct Container_FUN_1403409f0 { void FUN_1403409f0(LinkFunctor_FUN_14033b720*,bool); };
void FUN_1401549f0(unsigned&,void*);void* FUN_14082f6b0(unsigned);
struct Form_FUN_14033b720 { char first[16];unsigned flags;char rest[0x104];void* sound1;void* sound2;void* sound3;void* p130;Container_FUN_1403409f0 links;
 bool IsDeleted()const{return(flags>>3)&1;}void* FUN_140153690(int);void FUN_140153d70(bool);void FUN_14033b720(); };
void Form_FUN_14033b720::FUN_14033b720(){Context context(0x62);if(!IsDeleted()){unsigned id=0;LinkFunctor_FUN_14033b720 linker={this,&id};links.FUN_1403409f0(&linker,true);
 id=(unsigned)(size_t)sound1;if(id){FUN_1401549f0(id,FUN_140153690(-1));sound1=FUN_14082f6b0(id);}
 id=(unsigned)(size_t)sound2;if(id){FUN_1401549f0(id,FUN_140153690(-1));sound2=FUN_14082f6b0(id);}
 id=(unsigned)(size_t)sound3;if(id){FUN_1401549f0(id,FUN_140153690(-1));sound3=FUN_14082f6b0(id);}
 FUN_140153d70(true);}}
}   // namespace f4m_14033b720
