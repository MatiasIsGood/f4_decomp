// src/f4staging/f4blk_140310000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140314270
namespace f4m_140314270 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[0x15];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    uint8_t pad30[0x38];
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

class BGSSoundDescriptorForm;
class TESWaterForm;
// An activator.  src: PC_PDB_2019 (class name, bases and field names)
class TESObjectACTI : public TESBoundAnimObject, public TESFullName, public BGSModelMaterialSwap, public TESMagicTargetForm,
                      public BGSDestructibleObjectForm, public BGSOpenCloseForm, public BGSKeywordForm, public BGSPropertySheet,
                      public BGSForcedLocRefType, public BGSNativeTerminalForm, public BGSNavmeshableObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESObjectACTI();
    virtual ~TESObjectACTI();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();

    BGSSoundDescriptorForm* pSoundLoop;      // +128
    BGSSoundDescriptorForm* pSoundActivate;  // +130
    TESWaterForm* pWaterForm;                // +138
    uint16_t uiFlags;                        // +140
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// A BSTArray on the heap (of EntryPointData, of BSFurnitureMarker).  src: PC_PDB_2019 (class name BSTArray)
struct FurnitureArray {
    FurnitureArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    // Frees the block and empties the array.  src: reasoned (the game inlines BSTArray::clear)
    void Clear() { if (allocator.data) { allocator.Deallocate(); base.size = 0; } }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// The parents a form can attach to.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSAttachParentArray {
public:
    // src: PC_PDB_2019 (bound name)
    BGSAttachParentArray();
    ~BGSAttachParentArray();
    uint8_t pad00[0x18];
};

// A workbench's type.  src: PC_PDB_2019 (class name); layout src: reasoned (one byte, cleared)
struct WorkbenchData {
    WorkbenchData() : benchType(0) {}
    uint8_t benchType;
};

// A piece of furniture.  src: PC_PDB_2019 (class name); bases src: the game's vtables
class TESFurniture : public TESObjectACTI {
public:
    // src: PC_PDB_2019 (bound name)
    TESFurniture();
    virtual ~TESFurniture();

    FurnitureArray EntryPointDataArray;   // +148  src: PC_PDB_2019 (layout)
    BGSAttachParentArray AttachParents;   // +160  src: PC_PDB_2019 (layout)
    WorkbenchData WBData;                 // +178  src: PC_PDB_2019 (layout)
    uint32_t iFurnFlags;                  // +17C  src: PC_PDB_2019 (layout)
    TESForm* pAssociatedForm;             // +180  src: PC_PDB_2019 (layout)
    FurnitureArray MarkersArray;          // +188  src: PC_PDB_2019 (layout)
};

// Builds empty furniture: no entry points or markers, then the activator's data defaults, and marks it initialized.
// src: PC_PDB_2019 0x140314270
TESFurniture::TESFurniture()
{
    formType = 0x2a;
    iFurnFlags = 0;
    pAssociatedForm = 0;
    MarkersArray.Clear();
    TESObjectACTI::InitializeData();
    SetInitialized(true);
}
}   // namespace f4m_140314270
