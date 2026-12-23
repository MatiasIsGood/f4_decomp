#include "BSTArray.h"
#include <intrin.h>
class Actor;
class BSTArrayHeapAllocator;
class BackgroundScreenModel;
class HUDModeType;
class ImageSpaceManager;
class LoadingMenu;
class NiAVObject;
extern void FUN_1409e5be0(BackgroundScreenModel *self, class NiAVObject * apObj);
extern void * FUN_1409e5b00(BackgroundScreenModel *self);
extern void FUN_140ae6290(void *self);
extern void FUN_1409e5ba0(BackgroundScreenModel *self);
extern void * FUN_140195840(void *self, void * apRhs);
extern void FUN_140d69ea0(class NiAVObject * apRoot, bool aUndo, bool aWait);
extern class HUDModeType const & FUN_140a50200();
extern void FUN_140ae2030(class HUDModeType const & arHUDMode);
extern void FUN_141298430(LoadingMenu *self);
extern void FUN_1401e82a0(bool abClearTargets);
extern void FUN_1427dad90(ImageSpaceManager *self, struct ImageSpaceLUTData const * apLUTData);
extern bool FUN_1409cc980(class Actor const & arActor);
extern void FUN_1427b02f0(bool abEnable);
extern bool FUN_141b6e100(void * apEntry);
extern void FUN_14000e6f0(void *self, void * apEntry);
extern void FUN_141b111f0(BSTArrayHeapAllocator *self);

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    long refCount;
};
class SWFToCodeFunctionHandler { public: virtual ~SWFToCodeFunctionHandler(); unsigned refCount; };
class BSInputEventUser { public: virtual ~BSInputEventUser(); };
class GameMenuBase : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
protected:
    virtual ~GameMenuBase();
    char menuState[200];
};
class ProcessObjectsCheck {
    void* state[2];
public:
    ~ProcessObjectsCheck();
};
struct ImageSpaceLUTData { char state[112]; ~ImageSpaceLUTData(); };
extern void FUN_141b10fc0(BSTArrayBase*);
extern void FUN_141b11250(BSTArrayHeapAllocator*);
template<class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};
struct EntryQueue { void* queueState[3]; };
struct ReleaseQueue { EntryQueue Buckets[512]; volatile unsigned uiStep;
    void Push(void* entry, unsigned delay) {
        delay += uiStep;
        delay &= 511;
        FUN_14000e6f0(&Buckets[delay], entry);
    }
};
struct ModelCache {
    char cacheState[0x88600];
    ReleaseQueue releases;
};
struct ModelDB {
    char databaseState[0x100];
    ModelCache cache;
};
extern ModelDB* DAT_1458cd0a0;
extern void FUN_1400e78b0(ReleaseQueue*, ModelCache**);
struct ModelHandle {
    void* entry;
    ~ModelHandle() {
        if (entry) {
            ModelDB* db = DAT_1458cd0a0;
            void* releasing = entry;
            if (FUN_141b6e100(releasing)) {
                db->cache.releases.Push(releasing, 511);
            }
        }
    }
};
class TESLoadScreen;
class LoadingMenu : public GameMenuBase {
public:
    void* pLoadLocation;
    TESLoadScreen* pArtScreen;
    ProcessObjectsCheck Upgrader;
    BSTArray<TESLoadScreen*> ValidScreensA;
    ModelHandle hForegroundModel;
    NiAVObject* pZoomTarget;
    ImageSpaceLUTData LUT;
    virtual ~LoadingMenu();
};
extern BackgroundScreenModel* DAT_145a5f890;
extern bool DAT_145adbe0d, DAT_145adbe0e, DAT_145adbe0f, DAT_145adbe10, DAT_1458df4c2, DAT_146732e05;
extern NiAVObject* DAT_145adbe38;
extern ImageSpaceManager* DAT_1467220e8;
extern Actor* DAT_145aa4388;

// src: PC_PDB_2019 0x141296d40
LoadingMenu::~LoadingMenu()
{
    if (DAT_145a5f890) {
        FUN_1409e5be0(DAT_145a5f890, 0);
        FUN_140ae6290(FUN_1409e5b00(DAT_145a5f890));
        if (!DAT_145adbe0d)
            FUN_1409e5ba0(DAT_145a5f890);
    }
    DAT_145adbe0d = false;
    DAT_145adbe0e = false;
    if (DAT_145adbe10)
        FUN_140195840(&hForegroundModel, 0);
    DAT_145adbe10 = false;
    if (DAT_145adbe38) {
        FUN_140d69ea0(DAT_145adbe38, true, false);
        NiAVObject* previous = DAT_145adbe38;
        if (previous) {
            DAT_145adbe38 = 0;
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->DeleteThis();
        }
    }
    FUN_140ae2030(FUN_140a50200());
    FUN_141298430(this);
    FUN_1401e82a0(true);
    DAT_1458df4c2 = false;
    FUN_1427dad90(DAT_1467220e8, 0);
    ModelCache* cache = &DAT_1458cd0a0->cache;
    ReleaseQueue* queue = &cache->releases;
    for (unsigned i = 0; i < 512; ++i)
        FUN_1400e78b0(queue, &cache);
    DAT_146732e05 = DAT_145aa4388 && FUN_1409cc980(*DAT_145aa4388);
    FUN_1427b02f0(DAT_146732e05);
    DAT_145adbe0f = false;
}
