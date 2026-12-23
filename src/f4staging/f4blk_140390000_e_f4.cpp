// src/f4staging/f4blk_140390000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x14039ef40
namespace f4m_14039ef40 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern const float DAT_142c56184;
extern const float DAT_1459d6b38[];
extern const float DAT_1459d6b48[];

class MemoryManager {
public:
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class DynamicMemoryManagementPol;

template <class Char, int Capacity, class Policy>
class BSStringT {
public:
    BSStringT() : text(nullptr), stringLength(0), capacity(0) {}

    bool Set(const Char* value, size_t length);
    Char* data() const { return text; }

    const Char* c_str() const { return text ? text : ""; }
    unsigned int length() const
    {
        return stringLength == 0xffff ? static_cast<unsigned int>(strlen(text)) : stringLength;
    }

private:
    Char* text;
    uint16_t stringLength;
    uint16_t capacity;
};

class BSString : public BSStringT<char, -1, DynamicMemoryManagementPol> {};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int64_t offset) = 0;
    virtual uint64_t GetPosition() const;
    struct BufferInfo;
    virtual void GetBufferInfo(BufferInfo& info);

    size_t Write(const void* buffer, size_t size)
    {
        const size_t count = DoWrite(buffer, size);
        position += count;
        return count;
    }

protected:
    virtual size_t DoRead(void* buffer, size_t size) = 0;
    virtual size_t DoWrite(const void* buffer, size_t size) = 0;

private:
    size_t position;
};

class NiFile : public NiBinaryStream {
public:
    enum OpenMode { kReadOnly, kWriteOnly, kAppend };
    operator bool() const override;
    void Seek(int64_t offset) override;
    virtual void Seek(int64_t offset, int origin);
    virtual size_t GetFileSize() const;

protected:
    size_t DoRead(void* buffer, size_t size) override;
    size_t DoWrite(const void* buffer, size_t size) override;

private:
    unsigned char fileState[0x160];
};

class BSFile : public NiFile {
public:
    BSFile(const char* fileName, OpenMode mode, size_t bufferSize, bool useArchive);
    ~BSFile() override;
    void Close();

private:
    unsigned char archiveState[0x40];
};

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void FormSlot01();
    virtual void FormSlot02();
    virtual void FormSlot03();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void FormSlot06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void FormSlot09();
    virtual void FormSlot10();
    virtual void FormSlot11();
    virtual void FormSlot12();
    virtual void FormSlot13();
    virtual void FormSlot14();
    virtual void FormSlot15();
    virtual void FormSlot16();
    virtual void FormSlot17();
    virtual void FormSlot18();
    virtual void FormSlot19();
    virtual void FormSlot20();
    virtual void FormSlot21();
    virtual void FormSlot22();
    virtual void FormSlot23();
    virtual void FormSlot24();
    virtual void FormSlot25();
    virtual void GetFormDetailedString(char* buffer, unsigned int capacity) const;
    virtual void FormSlot27();
    virtual void FormSlot28();
    virtual void FormSlot29();
    virtual void FormSlot30();
    virtual void FormSlot31();
    virtual void FormSlot32();
    virtual void FormSlot33();
    virtual void FormSlot34();
    virtual void FormSlot35();
    virtual void FormSlot36();
    virtual void FormSlot37();
    virtual void FormSlot38();
    virtual void FormSlot39();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void FormSlot42();
    virtual void FormSlot43();
    virtual void FormSlot44();
    virtual void FormSlot45();
    virtual void FormSlot46();
    virtual void FormSlot47();
    virtual void FormSlot48();
    virtual void FormSlot49();
    virtual void FormSlot50();
    virtual void FormSlot51();
    virtual void FormSlot52();
    virtual void FormSlot53();
    virtual void FormSlot54();
    virtual void FormSlot55();
    virtual void FormSlot56();
    virtual void FormSlot57();
    virtual const char* GetFormEditorID() const;

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESWorldSpace : public TESForm {
public:
    float GetDefaultLandHeight();
};

class TESObjectCELL : public TESForm {
public:
    int GetDataX() const;
    int GetDataY() const;
    TESWorldSpace* GetWorldSpace() const { return (cellFlags & 1) ? nullptr : worldSpace; }

private:
    uint8_t cellComponents[0x20];
    uint16_t cellFlags;
    uint8_t cellData[0x86];
    TESWorldSpace* worldSpace;
};

class TESLandTexture : public TESForm {};

class TESObjectLAND : public TESForm {
public:
    void OutputToFile(const char* suffix);

private:
    enum { kBlockCount = 4, kBlockWidth = 17, kVertexCount = kBlockWidth * kBlockWidth, kTextureCount = 12 };

    struct LoadedLandData {
        uint8_t state[0x20];
        float vertexHeights[kBlockCount][kVertexCount];
        uint8_t textureWeights[kBlockCount][kVertexCount][kTextureCount];
        uint8_t geometryData[0x63e0 - 0x4860];
        TESLandTexture* textures[kBlockCount][kTextureCount];
        int gridX;
        int gridY;
        float baseHeight;
    };

    TESLandTexture* GetTexture(uint8_t block, uint16_t layer) const
    {
        if (block >= kBlockCount || layer >= kTextureCount || !loadedData)
            return nullptr;
        return loadedData->textures[block][layer];
    }

    void GetVertex(unsigned int block, int vertex, NiPoint3& point) const
    {
        if (!loadedData) {
            float height = DAT_142c56184;
            TESWorldSpace* world = parentCell ? parentCell->GetWorldSpace() : nullptr;
            if (world)
                height = world->GetDefaultLandHeight();
            point.x = 0.0f;
            point.y = 0.0f;
            point.z = height;
        } else {
            point.x = static_cast<float>((vertex % kBlockWidth) * 128) + DAT_1459d6b38[block];
            point.y = static_cast<float>((vertex / kBlockWidth) * 128) + DAT_1459d6b48[block];
            point.z = loadedData->vertexHeights[block][vertex];
            point.z += loadedData->baseHeight;
        }
    }

    float GetTexturePercent(uint8_t block, uint16_t vertex, uint16_t layer)
    {
        float weight = 0.0f;
        if (block < kBlockCount && vertex < kVertexCount && layer < kTextureCount && loadedData)
            weight = loadedData->textureWeights[block][vertex][layer] * (1.0f / 255.0f);
        return weight;
    }

    uint8_t landState[0x10];
    TESObjectCELL* parentCell;
    uint8_t cellState[8];
    LoadedLandData* loadedData;
};

static_assert(sizeof(BSFile) == 0x1b0, "BSFile layout");
static_assert(sizeof(TESForm) == 0x20, "TESForm layout");

int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);
int FormatBSString(BSString* text, const char* format, ...);

inline int IsEmpty(const char* text)
{
    return !text || !*text;
}

// src: PC_PDB_2019 0x14039ef40
void TESObjectLAND::OutputToFile(const char* suffix)
{
    char fileName[260];
    const int suffixEmpty = IsEmpty(suffix);
    const int separatorEmpty = IsEmpty(suffix);
    TESObjectCELL* cell = parentCell;
    const uint32_t landID = formID;
    const uint32_t cellID = cell->formID;
    FormatTextBuffer(fileName, sizeof(fileName), "Land_%08X_%08X_%d_%d%s%s.txt", cellID, landID,
                     cell->GetDataX(), cell->GetDataY(), (separatorEmpty & 0xff) == 0 ? "_" : "",
                     (suffixEmpty & 0xff) == 0 ? suffix : "");
    BSFile file(fileName, NiFile::kWriteOnly, 10240, false);
    BSString text;
    // The export owns the string buffer until the file has closed.
    char* buffer;

    for (uint8_t block = 0; block < kBlockCount; ++block) {
        text.Set("----------------------------------------\n", 0);
        file.Write(text.c_str(), text.length());
        const unsigned int blockNumber = block;
        FormatBSString(&text, "----------------Block %u----------------\n", blockNumber);
        file.Write(text.c_str(), text.length());
        text.Set("----------------------------------------\n", 0);
        file.Write(text.c_str(), text.length());
        text.Set("-----Textures-----\n", 0);
        file.Write(text.c_str(), text.length());

        for (uint16_t layer = 0; layer < kTextureCount; ++layer) {
            TESLandTexture* texture = GetTexture(block, layer);
            if (texture) {
                const uint32_t textureID = texture->formID;
                FormatBSString(&text, "%u: %08x '%s'\n", layer, textureID, texture->GetFormEditorID());
                file.Write(text.c_str(), text.length());
            } else {
                FormatBSString(&text, "%u:\n", layer);
                file.Write(text.c_str(), text.length());
            }
        }

        text.Set("-----Vertices-----\n", 0);
        file.Write(text.c_str(), text.length());
        for (uint16_t row = 0; row < kBlockWidth; ++row) {
            FormatBSString(&text, "%02u:", row);
            file.Write(text.c_str(), text.length());
            const int rowBase = row * kBlockWidth;
            for (uint16_t column = 0; column < kBlockWidth; ++column) {
                NiPoint3 point;
                GetVertex(blockNumber, rowBase + column, point);
                FormatBSString(&text, " %04.02f", point.z);
                file.Write(text.c_str(), text.length());
            }
            FormatBSString(&text, "\n");
            file.Write(text.c_str(), text.length());
        }

        text.Set("-----Texture percents-----\n", 0);
        file.Write(text.c_str(), text.length());
        for (uint16_t row = 0; row < kBlockWidth; ++row) {
            for (uint16_t column = 0; column < kBlockWidth; ++column) {
                FormatBSString(&text, "%02u, %02u:", row, column);
                file.Write(text.c_str(), text.length());
                for (uint16_t layer = 0; layer < kTextureCount; ++layer) {
                    FormatBSString(&text, " %04.02f", GetTexturePercent(block, column + row * kBlockWidth, layer));
                    file.Write(text.c_str(), text.length());
                }
                FormatBSString(&text, "\n");
                file.Write(text.c_str(), text.length());
            }
        }
        FormatBSString(&text, "\n");
        buffer = text.data();
        file.Write(buffer ? buffer : "", text.length());
    }
    file.Close();
    if (buffer)
        MemoryManager::GetSingleton()->Deallocate(buffer, false);
}
}   // namespace f4m_14039ef40
