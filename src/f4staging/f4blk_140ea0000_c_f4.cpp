// src/f4staging/f4blk_140ea0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140eacd10
namespace f4m_140eacd10 {
// src: PC_PDB_2019 0x140eacd10 (PlayerCharacter::SaveSharedPlayerData, Game/AI/PlayerCharacter.cpp)
// Streams the player's NPC data and writes it to SharedPlayer.dat.

class TESNPC;

// src: PC_PDB_2019 (TESFileCollection)
class TESFileCollection
{
public:
    ~TESFileCollection();

    char unk00[0x30];
};

namespace BSStreamer
{
    // src: PC_PDB_2019 (BSStreamer::ScrapAllocator)
    class ScrapAllocator
    {
    public:
        ~ScrapAllocator() { Free(); }

        char* pBuffer;      // 00
        uint64_t uiSize;    // 08
        char* pCurrent;     // 10
        uint64_t uiFlags;   // 18

    protected:
        void Free();
    };

    // src: PC_PDB_2019 (BSStreamer::BGSFormStreamer)
    class BGSFormStreamer : public ScrapAllocator
    {
    public:
        BGSFormStreamer(unsigned int auiSize, bool abFlag);

        void WriteHeader();

        TESFileCollection Files;   // 20
        char unk50[0x10];
    };
}

// src: PC_PDB_2019 (NiFile::OpenMode)
class NiFile
{
public:
    enum OpenMode
    {
        READ_ONLY = 0,
        WRITE_ONLY = 1,
        APPEND_ONLY = 2
    };
};

// src: RTTI (BSFile); slot names from the vtable and the shared symbol map
class BSFile
{
public:
    BSFile(const char* apName, NiFile::OpenMode aeMode, unsigned __int64 auiBufferSize, bool abTextMode);
    virtual ~BSFile();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual unsigned __int64 DoWrite(const void* apBuffer, unsigned int auiBytes);
    virtual void Seek(__int64 aiOffset, int aiWhence);
    virtual unsigned __int64 GetFileSize() const;
    virtual bool Open(bool abBackground, bool abQuiet);

    unsigned __int64 Write(const void* apBuffer, unsigned int auiBytes)
    {
        unsigned __int64 uiWritten = DoWrite(apBuffer, auiBytes);
        uiAbsoluteCurrentPos += uiWritten;
        return uiWritten;
    }

    unsigned __int64 uiAbsoluteCurrentPos;   // 08
    char unk10[0x1b0 - 0x10];
};

// src: RTTI (Actor)
class Actor
{
public:
    TESNPC* GetNPC() const;
};

// src: PC_PDB_2019 (TESNPC)
class TESNPC
{
public:
    void SaveSharedPlayerData(BSStreamer::BGSFormStreamer& arStreamer) const;
};

// src: RTTI (PlayerCharacter)
class PlayerCharacter : public Actor
{
public:
    void SaveSharedPlayerData() const;
};

void PlayerCharacter::SaveSharedPlayerData() const
{
    BSStreamer::BGSFormStreamer streamer(0x1000, false);
    streamer.WriteHeader();
    GetNPC()->SaveSharedPlayerData(streamer);

    BSFile file("SharedPlayer.dat", NiFile::WRITE_ONLY, 0x2800, false);
    if (file.Open(false, false))
        file.Write(streamer.pBuffer, (unsigned int)(streamer.pCurrent - streamer.pBuffer));
}
}   // namespace f4m_140eacd10

// @f4 0x140eacde0
namespace f4m_140eacde0 {
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int64_t) = 0;
    virtual uint64_t GetPosition() const;
    struct BufferInfo;
    virtual void GetBufferInfo(BufferInfo&);

    size_t Read(void* buffer, size_t size)
    {
        const size_t count = DoRead(buffer, size);
        position += count;
        return count;
    }

protected:
    virtual size_t DoRead(void*, size_t) = 0;
    virtual size_t DoWrite(const void*, size_t) = 0;

private:
    size_t position;
};

class NiFile : public NiBinaryStream {
public:
    enum OpenMode { kOpenOnRequest };
    virtual bool Open(bool, bool);
    virtual size_t GetFileSize() const;

private:
    unsigned char fileState[0x160];
};

class BSFile : public NiFile {
public:
    BSFile(const char*, OpenMode, size_t, bool);
    ~BSFile() override;
    operator bool() const override;
    void Seek(int64_t) override;
    bool Open(bool, bool) override;
    size_t GetFileSize() const override;

protected:
    size_t DoRead(void*, size_t) override;
    size_t DoWrite(const void*, size_t) override;

private:
    unsigned char archiveState[0x40];
};

class TESFile;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class TESFileCollection {
public:
    ~TESFileCollection();

private:
    BSTArray<TESFile*> files;
    BSTArray<TESFile*> smallFiles;
};

namespace BSStreamer {
class ScrapAllocator {
public:
    ~ScrapAllocator() { Free(); }
    unsigned char* GetBuffer() const { return buffer; }

protected:
    void Free();

private:
    unsigned char* buffer;
    unsigned int size;
    unsigned int allocatorPadding;
};

template <class Allocator> class BaseT : public Allocator {
private:
    unsigned char* cursor;
    unsigned short version;
};

class BGSFormStreamer : public BaseT<ScrapAllocator> {
public:
    BGSFormStreamer(unsigned int, bool);
    void ReadHeader();

private:
    TESFileCollection files;
    bool missingFiles;
};
}

enum RESET_3D_FLAGS { kResetSharedPlayerAppearance = 0x3b };

class AIProcess {
public:
    void Set3DUpdateFlag(RESET_3D_FLAGS);
};

class TESNPC {
public:
    void LoadSharedPlayerData(const BSStreamer::BGSFormStreamer&);
};

class Actor {
public:
    TESNPC* GetNPC() const;

    unsigned char actorData[0x300];
    AIProcess* pCurrentProcess;
};

class PlayerCharacter : public Actor {
public:
    static void LoadSharedPlayerDataOnActor(Actor&);
};

static_assert(sizeof(BSFile) == 0x1b0, "File layout");
static_assert(sizeof(BSStreamer::BGSFormStreamer) == 0x58, "Form streamer layout");

// src: PC_PDB_2019 0x140eacde0
void PlayerCharacter::LoadSharedPlayerDataOnActor(Actor& actor)
{
    BSFile file("SharedPlayer.dat", NiFile::kOpenOnRequest, 0x2800, false);
    if (file.Open(false, false)) {
        const size_t size = file.GetFileSize();
        BSStreamer::BGSFormStreamer stream(static_cast<unsigned int>(size), false);
        if (file.Read(stream.GetBuffer(), size) == size) {
            stream.ReadHeader();
            actor.GetNPC()->LoadSharedPlayerData(stream);
            if (actor.pCurrentProcess)
                actor.pCurrentProcess->Set3DUpdateFlag(kResetSharedPlayerAppearance);
        }
    }
}
}   // namespace f4m_140eacde0
