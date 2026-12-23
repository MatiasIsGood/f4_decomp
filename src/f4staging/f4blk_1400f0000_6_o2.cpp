// src/f4staging/f4blk_1400f0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include "BSTArray.h"

// @f4 0x1400f6590
namespace f4m_1400f6590 {
struct TES;

struct TES
{
    void UpdateLoadedAreaBound(bool);

    uint8_t unknown000[0x18];
    void* unknown018;
    uint8_t unknown020[0x28];
    int iCurrentGridX;
    int iCurrentGridY;
    uint8_t unknown050[0x8];
    void* unknown058;
    uint8_t unknown060[0xd0];
    void* unknown130;
};

void* FUN_1400f89c0(TES*, int, int);  // TES::GetGridCellCell (src: PDB 1.10.155)
void FUN_1406366a0(void*, void*, void*);  // LoadedAreaBound::Update (src: PDB 1.10.155)
void FUN_140637140(void*);  // LoadedAreaBound::Clear (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names, member names)
void TES::UpdateLoadedAreaBound(bool clearFirst)
{
    void* object;

    if (clearFirst)
    {
        FUN_140637140(this->unknown130);
    }
    object = this->unknown058;
    if (object == NULL)
    {
        if (this->iCurrentGridX == 0x7fffffff || this->iCurrentGridY == 0x7fffffff)
        {
            object = NULL;
        }
        else
        {
            object = FUN_1400f89c0(this, this->iCurrentGridX, this->iCurrentGridY);
        }
    }
    FUN_1406366a0(this->unknown130, object, this->unknown018);
}
}   // namespace f4m_1400f6590

// @f4 0x1400f6600
namespace f4m_1400f6600 {
// Grid cell stored in a GridCellArray; its first word is the cell reference.
struct GridCell {
    void* pCell;
};

// GridArray is the polymorphic base of GridCellArray.
struct GridArray {
    virtual ~GridArray();
    virtual bool SetCenter(int x, int y) = 0;
    int iCenterX;
    int iCenterY;
};

struct GridCellArray : public GridArray {
    GridCell* Get(unsigned int x, unsigned int y) const;
};

// Only the fields used by ResizeGrid are modelled.
struct TES {
    void* pBases[2];
    void* pGridDistantA;
    GridCellArray* pGridCellA;

    void ResizeGrid(unsigned int aiNewGridSize);
};

extern unsigned DAT_1436d9b50;
extern unsigned DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern SettingT<INIPrefSettingCollection> uGridsToLoad;

void FUN_141c91e10(const Setting* setting);
void FUN_141b0f450(void* state, void* counter);
void* FUN_141b0efd0(void* manager, size_t size, unsigned int alignment, bool zero);
GridCellArray* FUN_1401d2b20(GridCellArray* self);
bool FUN_1401d27f0(GridArray* self, int x, int y);

// Marks the thread as resizing a grid and restores the previous marker on exit.
struct ScopedContext {
    ScopedContext() throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 86; }
    ~ScopedContext() throw() { DAT_146a8c9c0 = saved; }
    unsigned int saved;
};

// src: PC_PDB_2019 0x1400f6600
void TES::ResizeGrid(unsigned int aiNewGridSize) throw()
{
    ScopedContext context;
    unsigned int u = DAT_1436d9b50;
    TES* tes = this;

    if (u != aiNewGridSize)
    {
        DAT_1436d9b50 = aiNewGridSize;
        FUN_141c91e10(&uGridsToLoad);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x68, 0, false);
        GridCellArray* grid = memory ? FUN_1401d2b20(static_cast<GridCellArray*>(memory)) : nullptr;

        FUN_1401d27f0(grid, tes->pGridCellA->iCenterX, tes->pGridCellA->iCenterY);

        unsigned int v9;
        unsigned int v10;
        if (u < aiNewGridSize)
        {
            v9 = (aiNewGridSize - u) >> 1;
            v10 = 0;
        }
        else
        {
            v10 = (u - aiNewGridSize) >> 1;
            v9 = 0u - v10;
        }
        unsigned int v11 = u - v10;
        unsigned int v12 = v10;
        if (v10 < v11)
        {
            do
            {
                unsigned int v13 = v10;
                do
                {
                    GridCell* dst = grid->Get(v12 + v9, v13 + v9);
                    GridCell* src = tes->pGridCellA->Get(v12, v13++);
                    dst->pCell = src->pCell;
                    src->pCell = nullptr;
                } while (v13 < v11);
                ++v12;
            } while (v12 < v11);
            tes = this;
        }

        GridCellArray* oldGrid = tes->pGridCellA;
        if (oldGrid)
            delete oldGrid;
        tes->pGridCellA = grid;
    }
}
}   // namespace f4m_1400f6600

// @f4 0x1400f67a0
namespace f4m_1400f67a0 {
void FUN_141c97840(void* object);

// Reasoned: runs FUN_141c97840 (with no object) when either flag is set.
struct FUN_1400f67a0_Object
{
    void FUN_1400f67a0(bool force);

    uint8_t unk00[0xca];
    bool    pending; // 0xca
};

void FUN_1400f67a0_Object::FUN_1400f67a0(bool force)
{
    if (pending || force)
        FUN_141c97840(NULL);
}
}   // namespace f4m_1400f67a0

// @f4 0x1400f67c0
namespace f4m_1400f67c0 {
class MemoryManager;
class ScrapHeap;
class TaskQueue;

struct CameraSettings
{
    uint8_t unk000[0x31c];
    float yaw;    // 31C
    float pitch;  // 320
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern float DAT_1458d08b4;
extern void* DAT_1458d0ad0;

void FUN_141b0f450(MemoryManager* manager, int* state);
ScrapHeap* FUN_141b0e470(MemoryManager* manager);
void FUN_141b14720(ScrapHeap* heap);
void FUN_141b14730(ScrapHeap* heap);
void FUN_141cbbb10(float yaw, float pitch);
void FUN_1403ae880(void* object, float delta);
void FUN_1401d35d0(void* list, float delta, TaskQueue* queue);
void* FUN_1404968a0(void* owner);
void FUN_141b503d0(TaskQueue* queue, void (*callback)(), void* data, void* extra);
void FUN_1401d3cf0();
void FUN_1406311d0(void* manager);

struct UpdateOwner
{
    uint8_t unk00[0x18];
    void* list;                // 18
    uint8_t unk20[0x58 - 0x20];
    void* override;            // 58
    uint8_t unk60[0x98 - 0x60];
    CameraSettings* camera;    // 98
    uint8_t unkA0[0xd8 - 0xa0];
    void* root;                // D8

    void FUN_1400f67c0(TaskQueue* queue);
};

void UpdateOwner::FUN_1400f67c0(TaskQueue* queue)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b14720(FUN_141b0e470(&DAT_1438cc980));

    void* target = override;
    if (target)
    {
        FUN_141cbbb10(0.0f, 0.0f);
        FUN_1403ae880(target, DAT_1458d08b4);
    }
    else
    {
        FUN_141cbbb10(camera->yaw, camera->pitch);
        FUN_1401d35d0(list, DAT_1458d08b4, queue);
        if (root)
        {
            void* object = FUN_1404968a0(root);
            if (object)
            {
                if (queue)
                    FUN_141b503d0(queue, FUN_1401d3cf0, object, 0);
                else
                    FUN_1403ae880(object, DAT_1458d08b4);
            }
        }
    }

    FUN_1406311d0(DAT_1458d0ad0);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b14730(FUN_141b0e470(&DAT_1438cc980));
}
}   // namespace f4m_1400f67c0

// @f4 0x1400f68f0
namespace f4m_1400f68f0 {
extern "C" void FUN_1407d6c80(void* self);
extern "C" void FUN_140494d50(void* self);
extern "C" void FUN_1401d38a0(void* self, uint8_t flag);
extern "C" void FUN_1403a8010();
extern "C" void FUN_1401008b0(void* self, uint8_t a, uint32_t b);
extern "C" bool FUN_140100450(void* self, void* cell);
extern "C" void FUN_140113b30(void* self, void* cell);
extern "C" void FUN_140100670(void* self, uint8_t a);
extern "C" void* DAT_1458cf080;

struct Cls_1400f68f0 {
    uint8_t unk00[0x18];
    void* unk18;
    uint8_t unk20[0x38];
    void* unk58;
    uint8_t unk60[0x62];
    uint8_t unk_c2;
    uint8_t unk_c3[0x15];
    void* unk_d8;
};

extern "C" void FUN_1400f68f0(Cls_1400f68f0* self, uint8_t a, uint8_t b)
{
    if (a == 0) {
        FUN_1407d6c80(nullptr);
    } else if (self->unk58 == nullptr) {
        goto skip;
    }
    if (self->unk_d8 != nullptr) {
        FUN_140494d50(self->unk_d8);
    }
skip:
    if (a == 0 || self->unk58 != nullptr) {
        if (DAT_1458cf080 != nullptr) {
            void* rbx = self->unk18;
            FUN_1401d38a0(rbx, 0);
            void** vtbl = *reinterpret_cast<void***>(self->unk18);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(self->unk18);
            FUN_1403a8010();
            FUN_1401d38a0(rbx, 1);
        }
    }
    FUN_1401008b0(self, a, 0);
    void* rbx = self->unk58;
    if (rbx != nullptr && a == 0) {
        if (!FUN_140100450(self, rbx)) {
            FUN_140113b30(DAT_1458cf080, rbx);
        }
    }
    FUN_140100670(self, a);
    self->unk_c2 = 1;
    if (a == 0 && b == 0) {
        self->unk58 = nullptr;
    }
}
}   // namespace f4m_1400f68f0

// @f4 0x1400f69f0
namespace f4m_1400f69f0 {
class TESObjectCELL {
public:
    char formAndComponents[64];
    unsigned short cellFlags;
    unsigned short gameFlags;
    unsigned char cellState;
    void GetDataXandY(int&, int&) const;
    enum { kLoading = 3, kDetaching = 5, kAttachQueued = 6, kAttached = 8 };
    bool isAttached() const { int state = cellState; return state >= kAttachQueued && state <= kAttached; }
    bool isInUse() const { int state = cellState;
        if (state >= kLoading && state <= kDetaching) return false;
        return state >= kLoading && state <= kAttached; }
};
struct GridCell { TESObjectCELL* pCell; };
class GridCellArray {
public:
    virtual ~GridCellArray();
    virtual void DetachAll();
    int centerX, centerY;
    unsigned int gridSize;
    GridCell* Get(unsigned, unsigned) const;
    void EnableQueuedCellAttachDetach(bool);
};
class TESWorldSpace { public: void FreeLoadedWorldData(); };
class TESDataHandler { public: void UnloadCell(TESObjectCELL*); };
extern TESDataHandler* DAT_1458cf080;
extern TESObjectCELL** DAT_1458d0908;
extern BSTArrayBase DAT_1458d0918;
extern int DAT_1436d4870, DAT_1436d4888;
extern unsigned DAT_1436d9b50;
extern void FUN_1403a8010();
class TES {
public:
    void* eventSinks[2];
    void* pGridDistantA;
    GridCellArray* pGridCellA;
    void *pObjRoot, *pLODLandRoot, *pObjLODWaterRoot, *pObjLight, *pObjFog;
    int iCurrentGridX, iCurrentGridY, iCurrentQueuedX, iCurrentQueuedY;
    TESObjectCELL *pInteriorCell, **pInteriorBuffer, **pExteriorBuffer;
    unsigned iTempInteriorBufferSize, iTempExteriorBufferSize;
    int iSaveGridX, iSaveGridY;
    char loadingState[88];
    TESWorldSpace* pWorldSpace;
    void SortExteriorBuffer();
    bool ClearOldestBufferedCell();
};
extern TES* DAT_145aa4288;

// src: PC_PDB_2019 0x1400f69f0
bool TES::ClearOldestBufferedCell()
{
    TESObjectCELL* cell = 0;
    if (!pInteriorCell) {
        for (int i = DAT_1436d4870 - 1; i >= 0; --i) {
            if (pInteriorBuffer[i]) {
                cell = pInteriorBuffer[i];
                pInteriorBuffer[i] = 0;
                break;
            }
        }
        if (!cell) {
            SortExteriorBuffer();
            unsigned nmin = pGridCellA->gridSize * pGridCellA->gridSize;
            for (int i = DAT_1436d4888 - 1; unsigned(i) >= nmin; --i) {
                if (pExteriorBuffer[i]) {
                    if (!pExteriorBuffer[i] || !pExteriorBuffer[i]->isAttached()) {
                        cell = pExteriorBuffer[i];
                        pExteriorBuffer[i] = 0;
                    }
                    break;
                }
            }
        }
    } else {
        unsigned nmin = pGridCellA->gridSize * pGridCellA->gridSize;
        for (int i = DAT_1436d4888 - 1; unsigned(i) >= nmin; --i) {
            if (pExteriorBuffer[i] && !pExteriorBuffer[i]->isInUse()) {
                cell = pExteriorBuffer[i];
                pExteriorBuffer[i] = 0;
                break;
            }
        }
        if (!cell) {
            for (int i = DAT_1436d4870 - 1; i >= 0; --i) {
                if (pInteriorBuffer[i] && pInteriorBuffer[i] != pInteriorCell) {
                    cell = pInteriorBuffer[i];
                    pInteriorBuffer[i] = 0;
                    break;
                }
            }
        }
        if (!cell) {
            for (unsigned i = 0; i < nmin; ++i) {
                if (pExteriorBuffer[i] && !pExteriorBuffer[i]->isInUse()) {
                    cell = pExteriorBuffer[i];
                    pExteriorBuffer[i] = 0;
                    break;
                }
            }
        }
        if (cell && !(cell->cellFlags & 1)) {
            TES* world = DAT_145aa4288;
            int x, y;
            cell->GetDataXandY(x,y);
            int gridX = (DAT_1436d9b50 >> 1) - (world->pInteriorCell ? world->iSaveGridX : world->iCurrentGridX) + x;
            int gridY = (DAT_1436d9b50 >> 1) - (world->pInteriorCell ? world->iSaveGridY : world->iCurrentGridY) + y;
            if (gridX < int(DAT_1436d9b50) && gridY < int(DAT_1436d9b50) && gridX >= 0 && gridY >= 0) {
                GridCell* grid = world->pGridCellA->Get(gridX,gridY);
                if (grid && grid->pCell == cell && DAT_1458cf080) {
                    GridCellArray* array = pGridCellA;
                    array->EnableQueuedCellAttachDetach(false);
                    pGridCellA->DetachAll();
                    FUN_1403a8010();
                    array->EnableQueuedCellAttachDetach(true);
                }
            }
        }
    }
    if (!cell) return false;
    DAT_1458cf080->UnloadCell(cell);
    unsigned found = ~0u;

    for (unsigned i = 0; i < DAT_1458d0918.size && found == ~0u; ++i)
        if (DAT_1458d0908[int(i)] == cell) found = i;
    if (found != ~0u) {
        unsigned tail = DAT_1458d0918.size - found - 1;
        unsigned move = tail < 1 ? tail : 1;
        DAT_1458d0918.MoveItems(DAT_1458d0908, found, DAT_1458d0918.size - move, move, sizeof(cell));
        --DAT_1458d0918.size;
    }
    int count = 0;
    for (ptrdiff_t i = 0; i < DAT_1436d4888; ++i)
        if (pExteriorBuffer[i]) ++count;
    if (!count && pWorldSpace) {
        pWorldSpace->FreeLoadedWorldData();
        pWorldSpace = 0;
    }
    return true;
}
}   // namespace f4m_1400f69f0

// @f4 0x1400f6d40
namespace f4m_1400f6d40 {
class TESObjectCELL
{
public:
    char pad00[0x44];
    uint8_t state;
};

class TES
{
public:
    void LoadCell(TESObjectCELL* cell);
};

struct GridInfo_1400f6d40
{
    char pad00[0x10];
    uint32_t dimension;
};

struct Settings_1400f6d40
{
    char pad000[0xe00];
    uint8_t flags;
};

struct CellLoader_1400f6d40
{
    char pad00[0x18];
    GridInfo_1400f6d40* grid;
    char pad20[0x48];
    TESObjectCELL** cells;
};

extern bool DAT_1436d4df8;
extern Settings_1400f6d40* DAT_145aa4388;
extern int DAT_1436d4888;
extern TES* DAT_1458cf080;
extern TESObjectCELL** DAT_1458d0908;
extern BSTArrayBase DAT_1458d0918;

void FUN_1400f6d40(CellLoader_1400f6d40* self, bool includeBorder)
{
    if (!DAT_1436d4df8 || (DAT_145aa4388->flags & 0x10))
        return;
    uint32_t dimension = self->grid->dimension;
    uint32_t limit = dimension * dimension;
    if (includeBorder)
        limit += dimension * 2 + 1;
    TESObjectCELL* cell = 0;
    for (int i = DAT_1436d4888 - 1; (uint32_t)i >= limit; --i)
    {
        if (cell)
            break;
        TESObjectCELL* candidate = self->cells[i];
        if (candidate)
        {
            int state = candidate->state;
            if (state < 6 || state > 8)
            {
                cell = candidate;
                self->cells[i] = 0;
            }
        }
    }
    if (cell)
    {
        DAT_1458cf080->LoadCell(cell);
        uint32_t size = DAT_1458d0918.size;
        uint32_t found = 0xffffffff;
        for (uint32_t j = 0; j < size && found == 0xffffffff; ++j)
        {
            if (DAT_1458d0908[j] == cell)
                found = j;
        }
        if (found != 0xffffffff)
        {
            uint32_t remaining = size - found - 1;
            uint32_t count = remaining < 1 ? remaining : 1;
            DAT_1458d0918.MoveItems(DAT_1458d0908, found, size - count, count, 8);
            --DAT_1458d0918.size;
        }
    }
}
}   // namespace f4m_1400f6d40

// @f4 0x1400f6e80
namespace f4m_1400f6e80 {
// Types this code only refers to through pointers. // src: PDB 1.10.155
class GridCell;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESObjectCELL;

// The exterior grid of cells around the player. // src: PDB 1.10.155
struct GridArray
{
	void* vftable;
	int iCenterX;
	int iCenterY;
	unsigned int iDimension;
};

// src: PDB 1.10.155
struct GridCellArray : GridArray
{
	GridCell* pGridCellA;
};

// Buffered-cell slot counts kept by the memory level manager.
extern int DAT_1436d4870; // interior buffer slot count
extern int DAT_1436d4888; // exterior buffer slot count

// The cell/terrain manager. // src: PDB 1.10.155
class TES
{
public:
	// Vtables of the BSTEventSink<BSResource::Archive2::StreamOpenedEvent> and
	// BSTEventSink<PositionPlayerEvent> base classes.
	void* vftableStreamOpenedSink;
	void* vftablePositionPlayerSink;
	GridDistantArray* pGridDistantA;
	GridCellArray* pGridCellA;
	NiNode* pObjRoot;
	NiNode* pLODLandRoot;
	NiNode* pObjLODWaterRoot;
	NiDirectionalLight* pObjLight;
	NiFogProperty* pObjFog;
	int iCurrentGridX;
	int iCurrentGridY;
	int iCurrentQueuedX;
	int iCurrentQueuedY;
	TESObjectCELL* pInteriorCell;
	TESObjectCELL** pInteriorBuffer;
	TESObjectCELL** pExteriorBuffer;

	char HasCellToFree();
};

// Reports whether the cell buffers hold a cell that is no longer needed and
// could be freed to reclaim memory. // src: PDB 1.10.155
char TES::HasCellToFree()
{
	__int64 index = 0;
	if (pInteriorCell == nullptr)
	{
		// No interior cell is active, so any buffered interior cell is spare.
		for (; index < DAT_1436d4870; ++index)
		{
			if (pInteriorBuffer[index] != nullptr)
				return 1;
		}

		// Exterior cells outside the active grid extent are spare.
		unsigned int dim = pGridCellA->iDimension * pGridCellA->iDimension;
		__int64 start = dim;
		if (start < DAT_1436d4888)
		{
			TESObjectCELL** pCell = &pExteriorBuffer[dim];
			do
			{
				if (*pCell != nullptr)
					return 1;
				++start;
				++pCell;
			} while (start < DAT_1436d4888);
			return 0;
		}
	}
	else
	{
		// Any buffered exterior cell is spare.
		for (; index < DAT_1436d4888; ++index)
		{
			if (pExteriorBuffer[index] != nullptr)
				return 1;
		}

		// The first interior slot stays reserved; the rest are spare.
		for (__int64 queued = 1; queued < DAT_1436d4870; ++queued)
		{
			if (pInteriorBuffer[queued] != nullptr)
				return 1;
		}
	}
	return 0;
}
}   // namespace f4m_1400f6e80

// @f4 0x1400f6f50
namespace f4m_1400f6f50 {
// A reference-counted object with a vtable.  src: reasoned name
struct RefObject {
    virtual void Slot0();
    virtual void Slot1();
    uint8_t pad008[0x18];
    uint32_t count;   // +0x20
};

// The object torn down here.  src: reasoned name
struct Object {
    uint8_t    pad000[0x18];
    RefObject* field18;   // +0x18
    uint8_t    pad020[0x38];
    void*      field58;   // +0x58
};

// The engine shutdown gate.  src: reasoned name
extern "C" void* DAT_1458cf080;

extern "C" void FUN_1401d38a0(RefObject* object, bool release);
extern "C" void FUN_1403a8010();
extern "C" void FUN_1403bfe60(void* object, bool release, uint32_t flags);

// Releases the referenced object and the owned pointer, then shuts down.
// src: reasoned name
void FUN_1400f6f50(Object* self)
{
    if (DAT_1458cf080 != NULL)
    {
        RefObject* object = self->field18;
        FUN_1401d38a0(object, false);
        self->field18->Slot1();
        FUN_1403a8010();
        FUN_1401d38a0(object, true);
    }

    if (self->field58 != NULL)
        FUN_1403bfe60(self->field58, true, 0);
}
}   // namespace f4m_1400f6f50
