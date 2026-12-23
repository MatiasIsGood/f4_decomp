// src/f4staging/f4blk_140040000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140047620
namespace f4m_140047620 {

// Reads a form's attach parent slots (APPR/PNAM) and their parent groups (GNAM/APGD) from a plugin record.

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    // A temporary block from the scrap heap, freed when it goes out of scope.  src: PC_PDB_2019
    class AutoScrapBuffer {
    public:
        // src: PC_PDB_2019 0x141b0ecc0
        AutoScrapBuffer(size_t size, size_t alignment);
        // src: PC_PDB_2019 0x141b0ed40
        ~AutoScrapBuffer();

        void* GetPtr() const { return data; }

        void* data;
    };
};

// The record chunk types.  src: PC_PDB_2019 (CHUNK_ID; the enumerator names are reasoned)
enum CHUNK_ID {
    kAttachParentGroupChunk = 0x44475041,  // APGD
    kGroupChunk = 0x4D414E47,              // GNAM
    kParentChunk = 0x4D414E50,             // PNAM
    kAttachParentChunk = 0x52505041        // APPR
};

class TESForm;

// A plugin file being loaded.  src: PC_PDB_2019
class TESFile {
public:
    // src: PC_PDB_2019 0x1401316e0
    CHUNK_ID GetTESChunk();
    // src: PC_PDB_2019 0x1401317f0
    bool GetChunkData(void* buffer, uint32_t size);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint32_t actualChunkSize;
};

// The form types.  src: PC_PDB_2019 (ENUM_FORM_ID; the enumerator name is reasoned)
enum ENUM_FORM_ID {
    kKeywordForm = 4  // KYWD
};

// A form record.  src: PC_PDB_2019
class TESForm {
public:
    virtual ~TESForm();

    // src: PC_PDB_2019 0x140153690
    TESFile* GetFile(int index);
    // src: PC_PDB_2019 0x1401549f0
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    // src: PC_PDB_2019 0x140152c90
    static TESForm* GetFormByNumericID(uint32_t formID);

    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
};

// A keyword form.  src: PC_PDB_2019
class BGSKeyword : public TESForm {
};

// The base of all form components.  src: PC_PDB_2019
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// A list of keywords of one keyword type.  src: PC_PDB_2019
template <int KEYWORD_TYPE>
class BGSTypedKeywordValueArray {
public:
    // src: PC_PDB_2019 0x1400491d0 (for type 2)
    void LoadData(TESFile* file, TESForm* form);

    void* array;
    uint32_t size;
};

// The attach parent slots of a form.  src: PC_PDB_2019
class BGSAttachParentArray : public BaseFormComponent, public BGSTypedKeywordValueArray<2> {
public:
    // src: PC_PDB_2019 0x140046f80
    void SetParentGroupNumber(BGSKeyword* keyword, uint32_t group);

    void Load(TESFile* file, TESForm* form);
};

// src: PC_PDB_2019 0x140047620
void BGSAttachParentArray::Load(TESFile* file, TESForm* form)
{
    switch (file->GetTESChunk()) {
    case kAttachParentChunk:
    case kParentChunk:
        LoadData(file, form);
        break;
    case kGroupChunk:
    case kAttachParentGroupChunk: {
        uint32_t size = file->actualChunkSize;
        MemoryManager::AutoScrapBuffer buffer(size, 8);
        uint32_t* data = static_cast<uint32_t*>(buffer.GetPtr());
        uint32_t count = size / 4;
        file->GetChunkData(data, count * 4);
        for (uint32_t i = 0; i < count;) {
            uint32_t keywordID = data[i++];
            uint32_t group = data[i++];
            if (group) {
                TESForm::AddCompileIndex(keywordID, form->GetFile(-1));
                TESForm* keyword = TESForm::GetFormByNumericID(keywordID);
                if (keyword && keyword->formType == kKeywordForm) {
                    SetParentGroupNumber(static_cast<BGSKeyword*>(keyword), group);
                }
            }
        }
        break;
    }
    }
}
}   // namespace f4m_140047620
