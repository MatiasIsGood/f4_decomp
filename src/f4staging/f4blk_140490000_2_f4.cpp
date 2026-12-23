// src/f4staging/f4blk_140490000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140492870
namespace f4m_140492870 {
// addr: 0x140492870
// src: reasoned; PC_PDB_2019 0x140492870 (TESWorldSpace::UnLoadCell)

struct TESForm;
struct TESFile;
struct TESObjectCELL140492870;
struct TESDataHandler;
struct BGSSaveLoadGame;
struct BGSLargeRefData;

extern __declspec(thread) unsigned int DAT_146a8c9c0;

struct ContextGuard140492870
{
    unsigned int saved;
    ContextGuard140492870(unsigned int id) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~ContextGuard140492870() { DAT_146a8c9c0 = saved; }
};

struct TESWorldSpace140492870
{
    char pad0[0x258];
    char largeRefData[8];
    void FUN_140492870(TESObjectCELL140492870* apCell);
};

struct TESObjectCELL140492870
{
    virtual void Destroy(unsigned int auiFlags);
    char pad8[0x14 - 8];
    unsigned int iFormID;
    char pad18[0x40 - 0x18];
    unsigned char cCellFlags;
    char pad41[0xc8 - 0x41];
    TESWorldSpace140492870* pWorldSpace;
};

void FUN_140375800(void* apLargeRefData, TESObjectCELL140492870* apCell);
TESFile* FUN_140153690(TESObjectCELL140492870* apForm, int aiIndex);
bool FUN_140131f50(const TESFile* apFile);
bool FUN_14011b060(TESDataHandler* apHandler, unsigned int aiFormID);
void FUN_140cdc9d0(BGSSaveLoadGame* apSaveLoad, TESObjectCELL140492870* apForm, bool abFlag);
void FUN_1404940f0(TESWorldSpace140492870* apWorld, TESObjectCELL140492870* apCell);

extern TESDataHandler* DAT_1458cf080;
extern BGSSaveLoadGame* DAT_145a73360;

void TESWorldSpace140492870::FUN_140492870(TESObjectCELL140492870* apCell)
{
    ContextGuard140492870 guard(0x67);
    if (apCell)
    {
        TESWorldSpace140492870* pWorld = (apCell->cCellFlags & 1) ? 0 : apCell->pWorldSpace;
        if (pWorld == this)
        {
            FUN_140375800(largeRefData, apCell);
            TESFile* pFile = FUN_140153690(apCell, -1);
            if (!pFile || FUN_140131f50(pFile))
            {
                if (!FUN_14011b060(DAT_1458cf080, apCell->iFormID))
                    FUN_140cdc9d0(DAT_145a73360, apCell, false);
                FUN_1404940f0(this, apCell);
                apCell->Destroy(1);
            }
        }
    }
}
}   // namespace f4m_140492870

// @f4 0x140492950
namespace f4m_140492950 {
// src: FO3 world-cell editor-ID grid-search reference. Target file/grid layouts, coordinate floor conversion, CELL63 and heap/TLS bindings recovered from FO4.
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};
extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);void FUN_141b0f2e0(void*,bool);};extern Heap DAT_1438cc980;
inline void* Allocate(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0(n,0,false);}inline void Free(void* p){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(p,false);}
struct File{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;void* field1d0;void* field1d8;void* field1e0;void* field1e8;void* field1f0;void* field1f8;void* field200;void* field208;void* field210;void* field218;void* field220;void* field228;void* field230;void* field238;void* field240;void* field248;void* field250;void* field258;void* field260;void* field268;void* field270;void* field278;void* field280;void* field288;void* field290;void* field298;void* field2a0;void* field2a8;void* field2b0;int chunkSize;File* FUN_1401322b0(unsigned);void FUN_140131330(unsigned);unsigned FUN_1401312a0();unsigned FUN_1401316e0();void FUN_140131a50(void*);};
struct Grid{unsigned* offsets;void* field8;float minX,minY,maxX,maxY;unsigned base;};struct FileList{void* data;unsigned count;};
inline int Coordinate(float value){float integer=(float)(int)value;if(!(value-integer>=0.f))integer-=1.f;return (int)integer>>12;}
struct World{void* field0;FileList* sources;File* FUN_140153690(unsigned);Grid* FUN_1404981f0(File*);int FUN_140492270(File*,int,int);bool FUN_140492950(const char*,int*,int*);};
bool World::FUN_140492950(const char* name,int* outX,int* outY){Tag tag(0x68);unsigned count=sources?sources->count:0;for(unsigned i=0;i<count;++i){File* file=FUN_140153690(i)->FUN_1401322b0(0x4000);Grid* grid=FUN_1404981f0(file);if(!grid)continue;int x=Coordinate(grid->minX);int startY=Coordinate(grid->minY);int endX=Coordinate(grid->maxX);int endY=Coordinate(grid->maxY);for(;x<=endX;++x){for(int y=startY;y<=endY;++y){int index=FUN_140492270(file,x,y);if(index==-1)continue;unsigned offset=grid->offsets[(unsigned)index];if(!offset)continue;file->FUN_140131330(offset+grid->base);if(file->FUN_1401312a0()!=63)continue;if(file->FUN_1401316e0()!=0x44494445)continue;int bytes=file->chunkSize+1;char* buffer=(char*)Allocate(bytes);memset(buffer,0,bytes);file->FUN_140131a50(buffer);if(_stricmp(buffer,name)!=0){Free(buffer);continue;}*outX=x;*outY=y;Free(buffer);return true;}}}return false;}
}   // namespace f4m_140492950
