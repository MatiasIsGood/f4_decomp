// src/f4staging/f4blk_1404c0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1404c2d70
namespace f4m_1404c2d70 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// A form's texture.  src: PC_PDB_2019 (class name); virtual order src: modding community (CommonLibF4)
class TESTexture : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESTexture();
    virtual ~TESTexture();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    void* textureName;
};
// A shared, case-insensitive string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString();
    ~BSFixedString();
    const char* data;
};
// A reference-counted object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiRefObject {
public:
    virtual ~NiRefObject();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    volatile long m_uiRefCount;
};
// A NetImmerse object.  src: PC_PDB_2019 (class name)
class NiObject : public NiRefObject {
protected:
    // src: PC_PDB_2019 (bound name)
    NiObject();
public:
    virtual ~NiObject();
};
// A set of textures for the renderer.  src: PC_PDB_2019 (class name)
class BSTextureSet : public NiObject {
public:
    virtual ~BSTextureSet();
};
namespace BSResource {
    // A file's identity: file, extension and folder hashes.  src: PC_PDB_2019 (class name); layout src: modding
    // community (CommonLibF4)
    struct ID {
        ID() : file(0), ext(0), dir(0) {}
        uint32_t file;
        uint32_t ext;
        uint32_t dir;
    };
}
// A material's shader settings.  src: PC_PDB_2019 (class name); size src: PC_PDB_2019 (field offsets)
class BSShaderData {
public:
    // src: PC_PDB_2019 (bound name)
    BSShaderData();
    ~BSShaderData();
    void* data00;
    uint8_t pad08[0x1D8];
};
struct DecalData;
// A texture set.  src: PC_PDB_2019 (class name, bases and layout)
class BGSTextureSet : public TESBoundObject, public BSTextureSet {
public:
    // src: PC_PDB_2019 (bound name)
    BGSTextureSet();
    virtual ~BGSTextureSet();

    BSFixedString cMaterialName;          // +78  src: PC_PDB_2019 (layout)
    TESTexture TexturesA[8];              // +80  src: PC_PDB_2019 (layout)
    DecalData* pDecalData;                // +100  src: PC_PDB_2019 (layout)
    uint16_t iFlags;                      // +108  src: PC_PDB_2019 (layout)
    BSResource::ID TextureFileIDA[8];     // +10C  src: PC_PDB_2019 (layout)
    BSShaderData MaterialData;            // +170  src: PC_PDB_2019 (layout)
};

// Builds an empty texture set and takes a reference to it.
// src: PC_PDB_2019 0x1404c2d70
BGSTextureSet::BGSTextureSet()
{
    for (int i = 0; i < 8; ++i)
        TexturesA[i].InitializeDataComponent();
    pDecalData = 0;
    iFlags = 0;
    formType = 9;
    IncRefCount();
}
}   // namespace f4m_1404c2d70

// @f4 0x1404c2fb0
namespace f4m_1404c2fb0 {
// BGSTextureSet::ClearData
// src: PC_PDB_2019 0x1404c2fb0
// src: New Vegas twin BGSTextureSet::ClearData (fnv_decomp fallout_shared/bgstextureset.cpp), CC0

// The thread's current memory context (the TLS slot AutoMemContext switches).
extern __declspec(thread) int DAT_146a8c9c0;

// MemoryManager's singleton storage and its init fence.
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);

inline MemoryManager& GetMemoryManager_1404c2fb0()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
	return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

// The empty string in .rdata.
extern const char DAT_142c4bb83;

enum MEM_CONTEXT
{
	MC_TEXTURESET_1404c2fb0 = 0x62
};

// Switches the thread's memory context for the lifetime of the object.  src: PC_PDB_2019 (constructor 0x1400078e0)
class AutoMemContext
{
public:
	AutoMemContext(MEM_CONTEXT aeContext, bool abPush, const char* apFile, int aiLine)
	{
		eOldContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
		DAT_146a8c9c0 = aeContext;
	}
	~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

	MEM_CONTEXT eOldContext;
};

class BSFixedString
{
public:
	BSFixedString& operator=(const char* apString);

	const char* pString;
};

class BaseFormComponent
{
public:
	virtual ~BaseFormComponent();
	virtual void v01();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
};

class TESTexture : public BaseFormComponent
{
public:
	BSFixedString TextureName;
};

class DecalData
{
public:
	~DecalData();
	void operator delete(void* apMemory) { GetMemoryManager_1404c2fb0().Deallocate(apMemory, false); }
};

class BGSTextureSet
{
public:
	virtual void ClearData();

	uint8_t pad08[0x78 - 0x8];
	BSFixedString cMaterialName;  // 78
	TESTexture TexturesA[8];       // 80
	DecalData* pDecalData;        // 100
	uint16_t iFlags;              // 108
};

void BGSTextureSet::ClearData()
{
	AutoMemContext kContext(MC_TEXTURESET_1404c2fb0, true, 0, 0);
	for (int i = 0; i < 8; i++)
		TexturesA[i].ClearDataComponent();
	delete pDecalData;
	iFlags = 0;
	cMaterialName = &DAT_142c4bb83;
}
}   // namespace f4m_1404c2fb0
