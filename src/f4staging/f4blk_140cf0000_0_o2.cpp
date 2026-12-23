// src/f4staging/f4blk_140cf0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140cf0050
namespace f4m_140cf0050 {
struct Object_140cf0050
{
    bool FUN_140cf0050() const;

    uint8_t unk00[0x60];
    void* value; // 0x60
};

// Whether the field is set.
bool Object_140cf0050::FUN_140cf0050() const
{
    return value ? true : false;
}
}   // namespace f4m_140cf0050

// @f4 0x140cf0060
#pragma push_macro("MemoryManager_140cf0060")
namespace f4m_140cf0060 {
// addr: 0x140cf0060
// src: reasoned from PC_PDB_2019 0x140cf0060 (BGSSaveLoadManager::SetMostRecentSaveGame)

#define MemoryManager_140cf0060 MemoryManager

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) unsigned int DAT_146a8c9c0;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext_140cf0060 {
public:
    explicit ScopedMemoryContext_140cf0060(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext_140cf0060() { DAT_146a8c9c0 = uiPrevious; }

private:
    unsigned int uiPrevious;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager_140cf0060 {
public:
    static MemoryManager_140cf0060& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager_140cf0060*>(DAT_1438cc980);
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned) throw();
    void Deallocate(void* apMemory, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

struct BGSSaveLoadFileEntry_140cf0060;

class BGSSaveLoadManager_140cf0060 {
public:
    void* pEventSinkVTable;              // 0x00
    void* SaveGameListA[3];              // 0x08
    bool bIsSaveListBuilt;               // 0x20
    unsigned int iSaveGameCount;         // 0x24
    unsigned int iCurrentSaveGameNumber; // 0x28
    unsigned int uiReserved;             // 0x2c
    unsigned __int64 SaveGameListBuildID;// 0x30
    unsigned int uiCurrentAutoSaveNumber;// 0x38
    bool bSimulatedMode;                 // 0x3c
    bool bAutosaveDisabledForDiskspace;  // 0x3d
    unsigned int uiQueuedTasks;          // 0x40
    unsigned int SaveOperationDelayCounter; // 0x44
    BGSSaveLoadFileEntry_140cf0060* pQueuedEntryToLoad; // 0x48
    unsigned __int64 uiLastSaveTime;     // 0x50
    bool bSavingAllowed;                 // 0x58
    char* pMostRecentSaveGame;           // 0x60
    int iMostRecentSaveGameDeviceID;     // 0x68

    // SetMostRecentSaveGame
    void FUN_140cf0060(const char* apSaveFileName, int aiDeviceID);
};

void BGSSaveLoadManager_140cf0060::FUN_140cf0060(const char* apSaveFileName, int aiDeviceID)
{
    ScopedMemoryContext_140cf0060 memoryContext(0x58);
    if (apSaveFileName)
    {
        char* pOldName = pMostRecentSaveGame;
        if (pOldName == apSaveFileName)
            return;
        MemoryManager_140cf0060::GetSingleton().Deallocate(pOldName, false);
        size_t uiLength = strlen(apSaveFileName) + 1;
        pMostRecentSaveGame = (char*)MemoryManager_140cf0060::GetSingleton().Allocate(uiLength, 0, false);
        strcpy_s(pMostRecentSaveGame, uiLength, apSaveFileName);
        iMostRecentSaveGameDeviceID = aiDeviceID;
    }
}
}   // namespace f4m_140cf0060
#pragma pop_macro("MemoryManager_140cf0060")

// @f4 0x140cf0170
namespace f4m_140cf0170 {
bool FUN_140cf3a70(char*, char*, uint32_t, uint32_t, uint8_t, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140cf0170(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x60));
    if (value1 == 0) {
        return false;
    }
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x68));
    bool result3 = FUN_140cf3a70(arg0, value1, value2, 0, 0x1, 0x0);
    return result3;
}
}   // namespace f4m_140cf0170

// @f4 0x140cf01b0
namespace f4m_140cf01b0 {
struct SaveManager;
struct SaveStream;
struct SaveFile;
struct Details;
struct SaveJob;
struct Allocator;
struct Platform;
extern Allocator DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(Allocator*,unsigned*);
extern void* FUN_141b0efd0(Allocator*,size_t,unsigned,bool);
extern void FUN_141b0f2e0(Allocator*,void*,bool),FUN_141b0e360(Allocator*,bool);
inline Allocator* Heap() {
    if (DAT_1438cce00!=2) FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);
    return &DAT_1438cc980;
}
struct FileOps {
    void* base[8]; size_t (*Length)(SaveFile*);
    void* accessors[9]; void (*Seek)(SaveFile*,size_t);
};
struct ImageInfo { unsigned width,height,format; void* pixels; };
struct SaveFile {
    FileOps* ops; char header[0x1a8];
    char filename[256]; bool replace;
    char title[128],description[1024];
    char player[0x11f]; ImageInfo primary;
    char thumbnail[0x200]; ImageInfo secondary;
    size_t state;
    void (*callback)();
};
struct SaveJob { char archive[0x108]; SaveFile* file; };
struct Details {
    char fields[0x18]; const char* location;
    char gameData[0x44]; bool resolved;
    const char* Location();
};
extern void FUN_140cdad80(Details*);
inline const char* Details::Location() {if(!location) FUN_140cdad80(this); return location;}
struct SaveRequest { unsigned kind; SaveJob* job; size_t flags; void* name; };
struct SaveQueue { virtual ~SaveQueue(); virtual bool Push(SaveRequest*); };
struct SaveManager {
    char header[0x28]; int pending;
    char counters[0xc]; unsigned autoSlot;
    char gameInfo[0x94]; uint64_t player;
    char headerData[0x58]; SaveJob* active; bool done;
    char flags[0x2f]; ImageInfo secondary,primary;
    char background[0xc0]; void* event;
    char scheduling[0x20]; SaveQueue queue;
};
struct SaveService {
    virtual ~SaveService();
    virtual void m1(); virtual void m2(); virtual void m3(); virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
    virtual void Save(SaveFile*);
    char backing[0x248]; unsigned busy,failed;
};
extern Platform* FUN_1414813f0();
extern SaveService* FUN_14292c110();
inline SaveService* Service() { FUN_1414813f0(); return FUN_14292c110(); }
extern void FUN_14292c7d0(Platform*,bool);
extern void FUN_140cef520(SaveManager*,char*,unsigned,int),FUN_140cf1e50(SaveManager*),FUN_140cf1fa0(SaveManager*);
extern void* DAT_145a73360;
extern void FUN_140cdd220(void*);
extern SaveJob* FUN_140cda2f0(void*,const char*,bool,unsigned);
extern void FUN_140cda690(SaveJob*,const char*),FUN_140cda3c0(SaveJob*);
extern unsigned char FUN_140ced400(SaveManager*,SaveJob*,int,bool,bool);
extern void FUN_140cda6b0(Details*,const char*,unsigned),FUN_140ce9160(SaveJob*,Details*),FUN_140cda780(Details*);
extern const char *FUN_140cdaa60(Details*),*FUN_140cdaa00(Details*);
extern unsigned FUN_140cdaa30(Details*);
extern const char DAT_142d381b0[]; // "%08X"
extern const char DAT_142d38270[]; // "-SAVE-PLAYER-"
extern const char DAT_142d38260[]; // "-SAVE-EXIT"
extern const char DAT_142d38254[]; // "%s-%s"
extern const char DAT_142d38248[]; // "-SAVE-QUICK"
extern const char DAT_142d38230[]; // "-SAVE-AUTO"
extern const char DAT_142d38240[]; // "%s%u-%s"
extern const char DAT_142d38280[]; // "%s  %s"
extern const char DAT_142c837f8[]; // "Location"
extern const char DAT_142c4bb83[],DAT_142c5f3f8[],DAT_142c5f418[],DAT_142d38288[],DAT_142d382a0[];
extern unsigned DAT_143789b1c,DAT_143789b18;
extern const char *DAT_143731858,*DAT_143731840,*DAT_143731828,*DAT_1437318b8,*DAT_143731870,*DAT_143731330;
extern bool DAT_1458d08b3;
extern void FUN_140cf30a0(),FUN_140cf9230(const char*);
extern int FormatTextBuffer(char*,size_t,const char*,...);
extern void FUN_141b41ca0(void*),FUN_141b41e60(void*);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void*);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

// src: save prefixes for player, auto, quick and exit saves.
bool FUN_140cf01b0(SaveManager* manager,int type,unsigned char background) {
    if(Service()->busy) return false;
    if(type==1) background=true;
    else if(!background) FUN_14292c7d0(FUN_1414813f0(),true);
    char buffer[260];
    FUN_140cef520(manager,buffer,0,type);
    FUN_140cf1e50(manager);
    FUN_140cdd220(DAT_145a73360);
    void* memory=FUN_141b0efd0(Heap(),0x118,0,false);
    SaveJob* job=memory?FUN_140cda2f0(memory,buffer,true,0x2800):0;
    FUN_140cda690(job,buffer);
    SaveFile* file=job->file;
    manager->active=job;
    manager->done=false;
    bool success=false;
    if(FUN_140ced400(manager,job,-1,false,true)==1) {
        file->ops->Seek(file,file->ops->Length(file));
        Details details;
        FUN_140cda6b0(&details,DAT_142c4bb83,0);
        FUN_140ce9160(job,&details);
        details.resolved=true;
        char id[16];
        FormatTextBuffer(id,sizeof(id),DAT_142d381b0,manager->player);
        if((manager->player>>32)&DAT_143789b1c) strcat_s(id,sizeof(id),DAT_142c5f3f8);
        if((manager->player>>32)&DAT_143789b18) strcat_s(id,sizeof(id),DAT_142c5f418);
        switch(type) {
        case 1:
            FormatTextBuffer(buffer,sizeof(buffer),DAT_142d38240,DAT_142d38230,manager->autoSlot,id);
            strcpy_s(file->filename,sizeof(file->filename),buffer);
            file->replace=true;
            break;
        case 2:
            FormatTextBuffer(buffer,sizeof(buffer),DAT_142d38254,DAT_142d38248,id);
            strcpy_s(file->filename,sizeof(file->filename),buffer);
            file->replace=true;
            break;
        case 3:
            FormatTextBuffer(buffer,sizeof(buffer),DAT_142d38254,DAT_142d38260,id);
            strcpy_s(file->filename,sizeof(file->filename),buffer);
            file->replace=true;
            break;
        default: strcpy_s(file->filename,sizeof(file->filename),DAT_142d38270); break;
        }

        const char* location=details.Location();
        size_t length=location?strlen(details.Location()):0;
        if(length) {
            switch(type) {
            case 1:
                FormatTextBuffer(buffer,sizeof(buffer),DAT_142d38280,DAT_143731828,details.Location());
                strcpy_s(file->title,sizeof(file->title),buffer);
                break;
            case 2:
                FormatTextBuffer(buffer,sizeof(buffer),DAT_142d38280,DAT_143731840,details.Location());
                strcpy_s(file->title,sizeof(file->title),buffer);
                break;
            case 3:
                FormatTextBuffer(buffer,sizeof(buffer),DAT_142d38280,DAT_143731858,details.Location());
                strcpy_s(file->title,sizeof(file->title),buffer);
                break;
            default: strcpy_s(file->title,sizeof(file->title),details.Location()); break;
            }
        } else strcpy_s(file->title,sizeof(file->title),DAT_142c837f8);
        const char* time=FUN_140cdaa60(&details)?FUN_140cdaa60(&details):DAT_1437318b8;
        const char* player=FUN_140cdaa00(&details)?FUN_140cdaa00(&details):DAT_143731870;
        const char* label=DAT_143731330;
        unsigned level=FUN_140cdaa30(&details);
        FormatTextBuffer(buffer,sizeof(buffer),DAT_142d38288,player,label,level,DAT_1437318b8,time);
        strcpy_s(file->description,sizeof(file->description),buffer);
        file->primary.width=manager->primary.width;
        file->primary.height=manager->primary.height;
        file->primary.format=manager->primary.format;
        file->primary.pixels=manager->primary.pixels;
        file->secondary.width=manager->secondary.width;
        file->secondary.height=manager->secondary.height;
        file->secondary.format=manager->secondary.format;
        file->secondary.pixels=manager->secondary.pixels;
        file->callback=FUN_140cf30a0;
        if(background==1) {
            SaveRequest request;
            request.kind=0; request.job=0; request.flags=0;
            FUN_141b41ca0(&request.name);
            request.kind=2; request.job=manager->active;
            while(!manager->queue.Push(&request)) {}
            SetEvent(manager->event);
            if(DAT_1458d08b3 || type==3) while(Service()->busy) Sleep(100);
            FUN_141b41e60(&request.name);
        } else {
            Service()->Save(file);
            if(Service()->failed) --manager->pending;
        }
        success=true;
        FUN_140cda780(&details);
    } else {
        FUN_140cf9230(DAT_142d382a0);
        manager->active=0;
        FUN_140cda3c0(job);
        FUN_141b0f2e0(Heap(),job,false);
    }
    FUN_141b0e360(Heap(),false);
    FUN_140cf1fa0(manager);
    return success;
}
}   // namespace f4m_140cf01b0

// @f4 0x140cf0ab0
namespace f4m_140cf0ab0 {
class MemoryManager {
public:
    void FUN_141b0e360(bool flag);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

extern const char DAT_142d38310[];
void FUN_140cf9230(const char* message);

struct SaveManager {
    bool FUN_140cf0ab0(bool flag);
    void FUN_140d3c220();
    bool FUN_140cf3a70(void* file, int32_t slot, void* extra, bool notify, bool flag);
    void FUN_140cf1de0();

    uint8_t unk000[0x130];
    void* file;
    uint8_t unk138;
    uint8_t pending;
};

// Finishes a pending save.
bool SaveManager::FUN_140cf0ab0(bool flag) {
    if (pending == 1) {
    pending = 0;
    FUN_140d3c220();
    bool saved = FUN_140cf3a70(file, -1, 0, true, flag);
    if (!saved) {
        FUN_140cf9230(DAT_142d38310);
    }
    FUN_140cf1de0();
    GetMemoryManager()->FUN_141b0e360(false);
    return saved;
    }
    return false;
}
}   // namespace f4m_140cf0ab0

// @f4 0x140cf0b60
namespace f4m_140cf0b60 {
struct Obj
{
    void** m_pVt;
};

typedef void (*VFunc)(Obj* self, int arg);

struct Self
{
    uint8_t  m_auGap00[0x7c];
    uint32_t m_uField7c;   // 0x7c
    uint32_t m_uField80;   // 0x80
};

extern "C" void* FUN_1414813f0();
extern "C" void FUN_14292c7d0(void* p, bool b);
extern "C" Obj* FUN_14292c110();

bool FUN_140cf0b60(Self* self)
{
    int n = self->m_uField7c - self->m_uField80;
    if (n)
    {
        FUN_14292c7d0(FUN_1414813f0(), 1);
        Obj* b = FUN_14292c110();
        ((VFunc)b->m_pVt[0xa])(b, 0);
    }
    return true;
}
}   // namespace f4m_140cf0b60
