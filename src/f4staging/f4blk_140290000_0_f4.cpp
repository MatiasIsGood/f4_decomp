// src/f4staging/f4blk_140290000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140290180
namespace f4m_140290180 {
namespace BSStreamer {
class ScrapAllocator {
public:
    void* data;
    unsigned int size;
    ScrapAllocator(unsigned int bytes):size(bytes) {Allocate();}
    ~ScrapAllocator() {Free();}
protected:
    void Allocate();
    void Free();
};
class Reader:public ScrapAllocator {
public:
    const unsigned char* cursor;
    unsigned short version;
    Reader(unsigned int bytes):ScrapAllocator(bytes),cursor(static_cast<const unsigned char*>(data)),version(0) {}
    unsigned char ReadByte() { unsigned char value=*cursor; ++cursor; return value; }
    template<class T>void Read(T& value) {
        unsigned char* bytes=reinterpret_cast<unsigned char*>(&value);
        for(unsigned int i=0;i<sizeof(T);++i)bytes[i]=ReadByte();
    }
};
}
class BGSSoundDescriptorForm;
struct TESRegionSound {
    BGSSoundDescriptorForm* pSound;
    unsigned int uiFlags;
    float fChance;
    void Read(BSStreamer::Reader& stream) {
        unsigned int soundID=0;
        stream.Read(soundID);
        stream.Read(uiFlags);
        stream.Read(fChance);
        pSound=reinterpret_cast<BGSSoundDescriptorForm*>(static_cast<uintptr_t>(soundID));
    }
};
class TESFile {
public:
    unsigned char fileState[688];
    unsigned short version;
    unsigned char chunkState[6];
    unsigned int chunkSize;
    bool GetChunkData(void*,unsigned int);
    template<class T>bool GetChunkDataStructArrayStream(T*,unsigned int);
};
// src: PC_PDB_2019 0x140290180
 template<>bool TESFile::GetChunkDataStructArrayStream<TESRegionSound>(TESRegionSound* apData,unsigned int auiCount) {
    BSStreamer::Reader reader(chunkSize);
    reader.version=version;
    bool result=GetChunkData(reader.data,chunkSize);
    if(result) {
        for(unsigned int i=0;i<auiCount;++i)apData[i].Read(reader);
    }
    return result;
}


}   // namespace f4m_140290180
