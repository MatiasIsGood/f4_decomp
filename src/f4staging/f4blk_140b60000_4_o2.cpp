// src/f4staging/f4blk_140b60000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"

// @f4 0x140b642d0
namespace f4m_140b642d0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const char* DAT_145a67c08;  // stbi__g_failure_reason

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed (STBI_FREE).
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// stb_image decoder input state; only the image description is used here.  src: stb_image (public domain library)
struct stbi__context
{
    uint32_t img_x;
    uint32_t img_y;
    int img_n;      // 0x08
    int img_out_n;  // 0x0c
};

// stb_image PNG decoder state.  src: stb_image
struct stbi__png
{
    stbi__context* s;
    uint8_t* idata;     // 0x08
    uint8_t* expanded;  // 0x10
    uint8_t* out;       // 0x18
};

enum
{
    STBI__SCAN_load = 0
};

int FUN_140b638c0(stbi__png* z, int scan, int req_comp);                                          // stbi__parse_png_file
uint8_t* FUN_140b60c30(uint8_t* data, int img_n, int req_comp, uint32_t x, uint32_t y);           // stbi__convert_format

// stbi__do_png: decodes the PNG, converting it to req_comp channels when asked.
uint8_t* FUN_140b642d0(stbi__png* p, int* x, int* y, int* n, int req_comp)
{
    uint8_t* result = 0;
    if (req_comp < 0 || req_comp > 4)
    {
        DAT_145a67c08 = "bad req_comp";
        return 0;
    }
    if (FUN_140b638c0(p, STBI__SCAN_load, req_comp))
    {
        result = p->out;
        p->out = 0;
        if (req_comp && req_comp != p->s->img_out_n)
        {
            result = FUN_140b60c30(result, p->s->img_out_n, req_comp, p->s->img_x, p->s->img_y);
            p->s->img_out_n = req_comp;
            if (result == 0)
                return result;
        }
        *x = p->s->img_x;
        *y = p->s->img_y;
        if (n)
            *n = p->s->img_out_n;
    }
    GameHeapFree(p->out);
    p->out = 0;
    GameHeapFree(p->expanded);
    p->expanded = 0;
    GameHeapFree(p->idata);
    p->idata = 0;

    return result;
}
}   // namespace f4m_140b642d0

// @f4 0x140b64460
namespace f4m_140b64460 {
struct GFxValue;

struct GFxObjectInterface
{
    bool FUN_1420a8060(void* object, const char* name, GFxValue* value, bool isDisplayObject) const throw();
    void FUN_1420b9c80(GFxValue* value, void* object) throw();
};

struct GFxValue
{
    GFxObjectInterface* objectInterface;
    uint32_t type;
    union
    {
        void* object;
        int32_t intValue;
        const char* string;
        const char** managedString;
    };
    uint64_t dataAux;

    GFxValue() : objectInterface(0), type(0)
    {
    }

    ~GFxValue()
    {
        if (IsManaged())
        {
            objectInterface->FUN_1420b9c80(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    bool IsManaged() const
    {
        return (type & 0x40) != 0;
    }

    uint32_t GetType() const
    {
        return type & 0x8F;
    }

    bool IsDisplayObject() const
    {
        return GetType() == 10;
    }

    int32_t GetInt() const
    {
        return intValue;
    }

    const char* GetString() const
    {
        return IsManaged() ? *managedString : string;
    }

    bool GetMember(const char* name, GFxValue* value) const
    {
        return objectInterface->FUN_1420a8060(object, name, value, IsDisplayObject());
    }
};

struct ManifestMembers
{
    GFxValue contentId;
    GFxValue version;
};

struct BSFixedString
{
    const void* entry;

    BSFixedString& FUN_141b41e70(const char* text) throw();
};

struct ManifestPathString
{
    char buffer[0x104];
    char* data;
    uint16_t size;
    uint16_t capacity;

    ManifestPathString() : data(0), size(0), capacity(0)
    {
    }

    void FUN_140046b70(const char* format, ...) throw();

    const char* c_str() const
    {
        return data ? data : "";
    }
};

struct BSGameDataSystemUtility
{
    void** vtable;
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
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint32_t unk448;
    char dataPath[0x104];
};

BSGameDataSystemUtility* FUN_14292ca40() throw();

extern const char* DAT_14377fe48;

// Builds the manifest path of a Creation Club entry from its contentId and version members.
void FUN_140b64460(const GFxValue* entry, BSFixedString* manifestPath)
{
    ManifestPathString path;
    ManifestMembers members;
    const char* id = 0;
    int32_t number = 0;
    bool found = false;
    if (entry->GetMember("contentId", &members.contentId) && entry->GetMember("localVersion", &members.version) && members.version.GetType() == 3)
    {
        number = members.version.GetInt();
        id = members.contentId.GetString();
        found = true;
    }
    else if (entry->GetMember("contentId", &members.contentId) && entry->GetMember("version", &members.version) && members.version.GetType() == 3)
    {
        number = members.version.GetInt();
        id = members.contentId.GetString();
        found = true;
    }
    if (found)
    {
        const char* prefix = DAT_14377fe48;
        const char* dataPath = FUN_14292ca40()->dataPath;
        path.FUN_140046b70("%s%s/%s-%d.manifest", dataPath, prefix, id, number);
    }
    manifestPath->FUN_141b41e70(path.c_str());
}
}   // namespace f4m_140b64460

// @f4 0x140b64c80
namespace f4m_140b64c80 {
// src: PC_PDB_2019 0x140b64c80
// unsigned int ModManagerPluginUtility::GetNumberOfModsInDataFolder() (Game/Interface/Menus/MainMenu_ModManager.cpp):
// counts the loaded files that are neither DLC masters nor Creation Club files, minus the game master.

// src: PC_PDB_2019 (TESFile, reduced)
class TESFile
{
public:
    char unk00[0x70];
    char cFileName[260];   // 70
};

// src: PC_PDB_2019 (TESDataHandler, reduced)
class TESDataHandler
{
public:
    char unk000[0xfb0];
    BSSimpleList<TESFile*> listFiles;   // fb0
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::pinstanceS

// src: PC_PDB_2019 (BSGameDataSystemUtility)
class BSGameDataSystemUtility
{
public:
    static bool IsDLCMasterOrCCFile(const char* apFileName);
};

// src: PC_PDB_2019 (ModManagerPluginUtility)
class ModManagerPluginUtility
{
public:
    static unsigned int GetNumberOfModsInDataFolder();
};

unsigned int ModManagerPluginUtility::GetNumberOfModsInDataFolder()
{
    unsigned int count = 0;
    for (BSSimpleList<TESFile*>* node = &DAT_1458cf080->listFiles; node; node = node->m_pkNext) {
        if (!node->m_pkNext && !node->m_item)
            break;
        if (!BSGameDataSystemUtility::IsDLCMasterOrCCFile(node->m_item->cFileName))
            ++count;
    }
    if (count)
        --count;
    return count;
}
}   // namespace f4m_140b64c80

// @f4 0x140b64cf0
namespace f4m_140b64cf0 {
// src: modding community
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    bool operator==(const BSFixedString& arString) const { return pString == arString.pString; }

    const char* pString;
};

// src: PC_PDB_2019 (layout: listMasters at +0x338)
class TESFile {
public:
    bool HasAllMasters() const;

    char unk000[0x338];
    BSSimpleList<char*> listMasters;
};

// The names of the plugins already installed (a BSTArray<BSFixedString>: data, then the count at +0x10).
extern BSFixedString* DAT_145a67b98;
extern uint32_t DAT_145a67ba8;

inline int FindInstalledPlugin(const BSFixedString& arName) {
    int index = -1;
    for (uint32_t i = 0; i < DAT_145a67ba8 && index == -1; ++i) {
        if (DAT_145a67b98[i] == arName)
            index = i;
    }
    return index;
}

namespace ModManager {

// A plugin can be installed when all its masters are present and none of them is already installed.
// src: PC_PDB_2019 0x140b64cf0
bool CanInstallPlugin(TESFile* apPluginFile) {
    if (!apPluginFile || !apPluginFile->HasAllMasters())
        return false;
    BSSimpleList<char*>* pNode = &apPluginFile->listMasters;
    if (pNode) {
        while (pNode->m_pkNext || pNode->m_item) {
            if (FindInstalledPlugin(BSFixedString(pNode->m_item)) != -1)
                return false;
            pNode = pNode->m_pkNext;
            if (!pNode)
                break;
        }
        return true;
    }
    return true;
}

}
}   // namespace f4m_140b64cf0

// @f4 0x140b64dc0
namespace f4m_140b64dc0 {
class Unknown140b64dc0Value;

// The interface a managed value calls to hold or release its data.
class Unknown140b64dc0ObjectInterface {
public:
    void FUN_1420b9c30(Unknown140b64dc0Value* value, void* data);
    void FUN_1420b9c80(Unknown140b64dc0Value* value, void* data);
};

// A user-interface value: an interface, a type whose bit 6 marks managed data, the data and one more field.
class Unknown140b64dc0Value {
public:
    bool IsManaged() const
    {
        return ((type >> 6) & 1) != 0;
    }

    Unknown140b64dc0Value& operator=(const Unknown140b64dc0Value& other)
    {
        if (this != &other) {
            if (IsManaged()) {
                objectInterface->FUN_1420b9c80(this, data);
                objectInterface = nullptr;
            }
            type = other.type;
            data = other.data;
            unk18 = other.unk18;
            if (other.IsManaged()) {
                objectInterface = other.objectInterface;
                objectInterface->FUN_1420b9c30(this, data);
            }
        }
        return *this;
    }

    Unknown140b64dc0ObjectInterface* objectInterface;
    uint32_t type;
    void* data;
    uint64_t unk18;
};

struct Unknown145a679f0 {
    uint64_t unk00;
    uint16_t unk08;
    bool unk0A;
};

extern Unknown145a679f0* DAT_145a679f0;
void FUN_142576c90(Unknown145a679f0* object, uint32_t mode);
void FUN_142572260(Unknown145a679f0* object, void* unknown1, void* unknown2);

extern Unknown140b64dc0Value DAT_145a67a40;
extern Unknown140b64dc0Value DAT_145a67a60;
extern Unknown140b64dc0Value DAT_145a67a80;
extern uint32_t DAT_145a67a30;
extern uint32_t DAT_145a67a2c;

void FUN_140b65330(const char* text);

// Stores the three values, clears the counter and starts with the initializing text.
void FUN_140b64dc0(const Unknown140b64dc0Value& first, const Unknown140b64dc0Value& second, const Unknown140b64dc0Value& third)
{
    FUN_142576c90(DAT_145a679f0, 2);
    if (!DAT_145a679f0->unk0A) {
        FUN_142572260(DAT_145a679f0, nullptr, nullptr);
    }
    DAT_145a67a40 = first;
    DAT_145a67a60 = second;
    DAT_145a67a80 = third;
    DAT_145a67a30 = 0;
    FUN_140b65330("$Initializing...");
    DAT_145a67a2c |= 1;
}
}   // namespace f4m_140b64dc0
