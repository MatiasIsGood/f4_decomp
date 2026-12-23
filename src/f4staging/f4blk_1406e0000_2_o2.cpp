// src/f4staging/f4blk_1406e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x1406e2030
namespace f4m_1406e2030 {
// src: RTTI .?AVBGSProcedureGuardArea@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureGuardArea {
public:
    virtual uint32_t FUN_1406e2030();  // vtable slot 17
    virtual bool FUN_1406e3c30();  // vtable slot 32
};

// Returns the constant 5 for this class.
uint32_t BGSProcedureGuardArea::FUN_1406e2030()
{
    return 5;
}
}   // namespace f4m_1406e2030

// @f4 0x1406e2040
namespace f4m_1406e2040 {
// addr: 0x1406e8500
// src: public symbol name, PC_PDB_2019 0x1406e8500
// BGSProcedureLock::CreateExecState

class BGSLoadGameBuffer_1406e8500;
class IProcedureTreeExecState_1406e8500;

// BSFixedString::BSFixedString
void FUN_141b41ca0(void* apString) throw();
// BSFixedString::~BSFixedString
void FUN_141b41e60(void* apString) throw();
// BGSLoadGameBuffer::LoadDataEndian
void FUN_140d06e20(BGSLoadGameBuffer_1406e8500* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
// Reads a string from the save buffer.
void FUN_140d06d40(BGSLoadGameBuffer_1406e8500* apBuffer, void* apString) throw();
// BSCRC32::GenerateCRC
void FUN_141b10830(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

class BSFixedString_1406e8500
{
public:
    BSFixedString_1406e8500() { FUN_141b41ca0(this); }
    ~BSFixedString_1406e8500() { FUN_141b41e60(this); }

    const char* m_pData;
};

class IProcedureTreeExecState_1406e8500
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void LoadGame(BGSLoadGameBuffer_1406e8500* apLoadGameBuffer, void* apCustomData) throw();
};

struct IBSTCreator_1406e8500
{
    virtual void Unk00();
    virtual IProcedureTreeExecState_1406e8500* Create() const throw();
};

struct FactoryEntry_1406e8500
{
    BSFixedString_1406e8500 key;
    IBSTCreator_1406e8500* value;
    FactoryEntry_1406e8500* next;
};

class BSTFactoryManager_1406e8500
{
public:
    const FactoryEntry_1406e8500* FindEntry(const BSFixedString_1406e8500& arKey, unsigned int& uiHash) const
    {
        FUN_141b10830(uiHash, (unsigned __int64)arKey.m_pData, 0);
        const FactoryEntry_1406e8500* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.m_pData == arKey.m_pData)
                            return pEntry;
                        pEntry = pEntry->next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;                         // +0x00
    unsigned int m_uiUnk08;                 // +0x08
    unsigned int m_uiCapacity;              // +0x0c
    void* m_pUnk10;                         // +0x10
    FactoryEntry_1406e8500* m_pSentinel;    // +0x18
    char m_Entries[0x1800];                 // +0x20
    FactoryEntry_1406e8500* m_pTable;       // +0x1820
};

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>>::QInstance
BSTFactoryManager_1406e8500& FUN_1406bf130() throw();

extern BSFixedString_1406e8500 DAT_145a03160;

struct BGSProcedureLock_1406e8500 { void* pad[7]; IProcedureTreeExecState_1406e8500* FUN_1406e2040(); };
IProcedureTreeExecState_1406e8500* BGSProcedureLock_1406e8500::FUN_1406e2040()
{
    unsigned int uiHash;
    IProcedureTreeExecState_1406e8500* pState = 0;
    const FactoryEntry_1406e8500* pEntry = FUN_1406bf130().FindEntry(DAT_145a03160, uiHash);
    if (pEntry)
    {
        IBSTCreator_1406e8500* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace f4m_1406e2040

// @f4 0x1406e20e0
namespace f4m_1406e20e0 {
extern "C" void FUN_1406c0780(void* self, void* a, uint32_t index, void* out);

struct Cls_1406e20e0 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

struct Arg_1406e20e0 {
    uint8_t unk00[8];
    Cls_1406e20e0* unk08;
};

extern "C" void FUN_1406e20e0(void* self, Arg_1406e20e0* arg)
{
    Cls_1406e20e0* s = arg->unk08;
    void* p = s->unk10;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        bool r = reinterpret_cast<bool(*)(void*)>(vtbl[0x13])(p);
        if (r) {
            return;
        }
    }
    FUN_1406c0780(self, arg, 0, &s->unk10);
    FUN_1406c0780(self, arg, 2, &s->unk08);
    FUN_1406c0780(self, arg, 3, &s->unk18);
    FUN_1406c0780(self, arg, 4, &s->unk20);
    if (s->unk20 == nullptr) {
        s->unk20 = s->unk10;
    }
}
}   // namespace f4m_1406e20e0

// @f4 0x1406e2190
namespace f4m_1406e2190 {
extern "C" int DAT_145aa4258;
extern "C" void FUN_1406e23c0(void* self, void* arg);

struct VTable_1406e1da0 {
    uint64_t unk_field_1[9];
    void (*func48)(void*, void*);
    uint64_t unk_field_2[9];
    bool (*func98)(void*);
};

struct Obj_1406e1da0 {
    VTable_1406e1da0* vtable;
};

struct Inner_1406e1da0 {
    uint64_t unk_field_3[2];
    Obj_1406e1da0* obj10;
};

struct Arg_1406e1da0 {
    uint64_t unk_field_4;
    Inner_1406e1da0* inner08;
};

struct ArgVTable_1406e1da0 {
    uint64_t unk_field_5[5];
    uint32_t unk_field_6;
    uint32_t field2c;
};

struct ArgObj_1406e1da0 {
    ArgVTable_1406e1da0* vtable;
};

extern "C" void FUN_1406e2190(Obj_1406e1da0* self, ArgObj_1406e1da0* arg)
{
    if (DAT_145aa4258 != 0) {
        return;
    }

    Arg_1406e1da0* a = reinterpret_cast<Arg_1406e1da0*>(arg);
    Inner_1406e1da0* inner = a->inner08;
    Obj_1406e1da0* obj = inner->obj10;

    bool flag = false;
    if (obj != nullptr) {
        flag = obj->vtable->func98(obj);
    }

    if (!flag) {
        self->vtable->func48(self, arg);
        obj = inner->obj10;
        if (obj == nullptr) {
            return;
        }
        if (!obj->vtable->func98(obj)) {
            return;
        }
    }

    if (arg->vtable->field2c > 1) {
        return;
    }

    FUN_1406e23c0(self, arg);
}
}   // namespace f4m_1406e2190

// @f4 0x1406e2220
namespace f4m_1406e2220 {
class Checkable
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual bool unknown098();
};

struct Node
{
    uint8_t unknown000[0x10];
    Checkable* unknown010;
};

struct Source
{
    uint8_t unknown000[8];
    Node* unknown008;
};

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048(Source* source);
};

bool FUN_1406e2c20(Node* node, Source* source, void* data);

bool FUN_1406e2220(Object* object, Source* source, void* data)
{
    Node* node = source->unknown008;
    Checkable* checkable = node->unknown010;
    if (!checkable || !checkable->unknown098())
        object->unknown048(source);
    return FUN_1406e2c20(node, source, data);
}
}   // namespace f4m_1406e2220

// @f4 0x1406e2290
namespace f4m_1406e2290 {
class BGSProcedureGuardArea; // src: RTTI
class IProcedure;            // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* FUN_141b41d40( BSFixedString* outStr, const char* text );
extern "C" void           FUN_141b41fc0( BSFixedString* dst, const BSFixedString* src );
extern "C" void           FUN_141b41e60( BSFixedString* str );
extern "C" void           FUN_141b10830( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           FUN_140010200(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void FUN_140012400( ProcedureFactoryTable* table );
extern "C" int  FUN_142936bcc( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    FUN_141b41fc0( this, FUN_141b41d40( &temp, text ) );
    FUN_141b41e60( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>    ProcedureGuardAreaCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a03158;
extern "C" uint64_t      DAT_145a054b0;
extern "C" uint32_t      DAT_145a054b8;
extern "C" void          DAT_142bba990();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureGuardAreaFactory() // src: RTTI
{
    DAT_145a03158.Assign( "GuardArea" );

    if ( ( DAT_145a054b8 & 1 ) == 0 )
    {
        DAT_145a054b8 |= 1;
        void* self = new ( &DAT_145a054b0 )
            AutoRegisterFactory<ProcedureGuardAreaCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a03158.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a03158, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a054b0 ) AutoRegisterCreator<BGSProcedureGuardArea, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bba990 );
    }
}
}   // namespace f4m_1406e2290

// @f4 0x1406e23c0
namespace f4m_1406e23c0 {
void* FUN_1406c09e0(void** object, int index, void* value);
void FUN_1406e2450(void* object, void* source);

struct Node
{
    uint8_t unknown000[0x10];
    void* unknown010;
    uint8_t unknown018[0x10];
    void* unknown028;
};

void FUN_1406e23c0(void** object, Node** source)
{
    Node* first = *source;
    Node* second = source[1];
    void* value = first->unknown010;
    void* result = FUN_1406c09e0(object + 1, 1, value);
    if (result != nullptr)
        result = ((Node*)result)->unknown010;
    second->unknown028 = result;
    FUN_1406e2450(second, source);
}
}   // namespace f4m_1406e23c0

// @f4 0x1406e2420
namespace f4m_1406e2420 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
};
extern void* DAT_142cf5b38[];

Object* FUN_1406e2420(Object* apThis)
{
	apThis->pVtable = DAT_142cf5b38;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_1406e2420

// @f4 0x1406e2760
namespace f4m_1406e2760 {
extern void* DAT_142cf5b38[];
extern void* DAT_142c49808[];
void FUN_1406e2790(void* apThis);

void FUN_1406e2760(void** apThis)
{
	*apThis = DAT_142cf5b38;
	FUN_1406e2790(apThis);
	*apThis = DAT_142c49808;
}
}   // namespace f4m_1406e2760

// @f4 0x1406e2790
namespace f4m_1406e2790 {
class Watched
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual const uint64_t& GetKey();  // B8
};

class Handler
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void OnRemoved(Watched* a_object);  // 10
};

struct Owner_140004370;

Owner_140004370* FUN_140005480();
void* ScatterTableFindValue_140004370(Owner_140004370* a_owner, const uint64_t& a_key);

inline void NotifyRemoved(Watched* a_object)
{
	if (a_object) {
		Handler* handler = static_cast<Handler*>(ScatterTableFindValue_140004370(FUN_140005480(), a_object->GetKey()));
		if (handler)
			handler->OnRemoved(a_object);
	}
}

class WatchPair
{
public:
	void FUN_1406e2790();

	uint8_t  unk00[0x10];
	Watched* first;   // 10
	uint64_t unk18;   // 18
	Watched* second;  // 20
};

void WatchPair::FUN_1406e2790()
{
	bool different = first != second;
	NotifyRemoved(first);
	if (different)
		NotifyRemoved(second);
	first = 0;
	second = 0;
}
}   // namespace f4m_1406e2790

// @f4 0x1406e2850
namespace f4m_1406e2850 {
struct FUN_1406e2850_Process;
void FUN_140e760d0(FUN_1406e2850_Process* process, void* argument);

struct FUN_1406e2850_Actor
{
    uint8_t                 unk000[0x300];
    FUN_1406e2850_Process* process; // 0x300
};

// Reasoned: a visitor: runs FUN_140e760d0 on the actor's process (the visitor itself is not used).
struct FUN_1406e2850_Visitor
{
    void FUN_1406e2850(FUN_1406e2850_Actor* const* actor);
};

void FUN_1406e2850_Visitor::FUN_1406e2850(FUN_1406e2850_Actor* const* actor)
{
    if (FUN_1406e2850_Process* p = (*actor)->process)
        FUN_140e760d0(p, NULL);
}
}   // namespace f4m_1406e2850

// @f4 0x1406e2870
namespace f4m_1406e2870 {
class BSFixedString;
class CustomActorPackageData;
class PackageTarget;
struct BGSSaveGameBuffer;
class IAIWorldLocation;

void FUN_140d09b30(BGSSaveGameBuffer* aBuffer, const char* aString, unsigned int aUnusedMetaData);
void FUN_140d0a110(BGSSaveGameBuffer* aBuffer, unsigned int aMinSize);
const char* FUN_141b41fe0(const BSFixedString* aString);

struct BGSSaveLoadBuffer
{
    char* pBuffer;   // 00
};

struct BGSSaveGameBuffer
{
    void** __vftable;              // 00
    BGSSaveLoadBuffer Buffer;      // 08
    unsigned int iBufferSize;      // 10
    unsigned int iBufferPosition;  // 14

    template <class T>
    void SaveSimpleData(T aData, unsigned int& rPosition)
    {
        rPosition = iBufferPosition + 1;
        if (rPosition > iBufferSize)
            FUN_140d0a110(this, rPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = rPosition;
    }

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aUnusedMetaData, unsigned int& rPosition)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData, rPosition);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aUnusedMetaData);
    }

    void SaveDataEndian(const void*, unsigned int, unsigned int, unsigned int);
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

struct IAIWorldLocation_vtbl
{
    void* reservedSlots[23];
    const BSFixedString* (*QType)(const IAIWorldLocation* apThis);
    void (*SaveGame)(const IAIWorldLocation* apThis, BGSSaveFormBuffer* apBuffer);
};

class IAIWorldLocation
{
public:
    IAIWorldLocation_vtbl* __vftable;   // 00
};

namespace IAIWorldLocationSaveLoadUtils
{
    void SaveGame(BGSSaveFormBuffer* apBuffer, const IAIWorldLocation* apLocation);
}

class BGSProcedureGuardExecState
{
public:
    // src: PC_PDB_2019 0x1406e2870 - SaveGame, virtual function slot 6 (RTTI).
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apPackageData);

    const IAIWorldLocation* pWarnOnlyArea;           // 08
    const IAIWorldLocation* pWarnAndAttackArea;      // 10
    const IAIWorldLocation* pAttackImmediatelyArea;  // 18
    const IAIWorldLocation* pWarnFromLoc;            // 20
    PackageTarget* pSuspiciousOf;                    // 28
};

void BGSProcedureGuardExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    bool bhasGuardedArea = pWarnAndAttackArea != nullptr;
    bool bhasWarnFromLocation = pWarnFromLoc != nullptr && pWarnFromLoc != pWarnAndAttackArea;

    unsigned int uiPosition;
    apSaveGameBuffer->SaveData(&bhasGuardedArea, 1, 0, uiPosition);
    apSaveGameBuffer->SaveData(&bhasWarnFromLocation, 1, 0, uiPosition);

    if (bhasGuardedArea)
    {
        FUN_140d09b30(apSaveGameBuffer, FUN_141b41fe0(pWarnAndAttackArea->__vftable->QType(pWarnAndAttackArea)), 0);
        pWarnAndAttackArea->__vftable->SaveGame(pWarnAndAttackArea, apSaveGameBuffer);
    }
    if (bhasWarnFromLocation)
    {
        FUN_140d09b30(apSaveGameBuffer, FUN_141b41fe0(pWarnFromLoc->__vftable->QType(pWarnFromLoc)), 0);
        pWarnFromLoc->__vftable->SaveGame(pWarnFromLoc, apSaveGameBuffer);
    }

    IAIWorldLocationSaveLoadUtils::SaveGame(apSaveGameBuffer, pWarnOnlyArea);
    IAIWorldLocationSaveLoadUtils::SaveGame(apSaveGameBuffer, pAttackImmediatelyArea);
}
}   // namespace f4m_1406e2870

// @f4 0x1406e2990
namespace f4m_1406e2990 {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void FUN_141b41ca0();       // constructor (empty string)
    void FUN_141b41e60();       // destructor

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    void FUN_140d06d40(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

class CustomActorPackageData;

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: symbol map (IBSTCreator<IAIWorldLocation>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    void reset()
    {
        T* pointer = m_pointer;
        if (pointer) {
            m_pointer = 0;
            if (_InterlockedDecrement(&pointer->m_refCount) == 0)
                delete pointer;
        }
    }

    T* m_pointer;
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
};

// src: symbol map (IAIWorldLocationSaveLoadUtils::LoadGame)
namespace IAIWorldLocationSaveLoadUtils
{
    void LoadGame(BGSLoadFormBuffer* buffer, const IAIWorldLocation*& location);
}

class PackageTarget;

// src: PC_PDB_2019 (BGSProcedureGuardExecState)
class BGSProcedureGuardExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pWarnOnlyArea;                  // 08
    const IAIWorldLocation* pWarnAndAttackArea;             // 10
    const IAIWorldLocation* pAttackImmediatelyArea;         // 18
    const IAIWorldLocation* pWarnFromLoc;                   // 20
    PackageTarget* pSuspiciousOf;                           // 28
};

// src: PC_PDB_2019 0x1406e2990
void BGSProcedureGuardExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bhasWarnFromLocation = false;
    bool bhasGuardedArea;
    apLoadGameBuffer->LoadDataEndian(&bhasGuardedArea, sizeof(bhasGuardedArea), sizeof(bhasGuardedArea));
    apLoadGameBuffer->LoadDataEndian(&bhasWarnFromLocation, sizeof(bhasWarnFromLocation), sizeof(bhasWarnFromLocation));
    if (bhasGuardedArea) {
        BSFixedString string;
        string.FUN_141b41ca0();
        apLoadGameBuffer->FUN_140d06d40(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pWarnAndAttackArea = location;
        string.FUN_141b41e60();
    }
    if (bhasWarnFromLocation) {
        BSFixedString string;
        string.FUN_141b41ca0();
        apLoadGameBuffer->FUN_140d06d40(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pWarnFromLoc = location;
        string.FUN_141b41e60();
    } else {
        pWarnFromLoc = pWarnAndAttackArea;
    }
    IAIWorldLocationSaveLoadUtils::LoadGame(apLoadGameBuffer, pWarnOnlyArea);
    IAIWorldLocationSaveLoadUtils::LoadGame(apLoadGameBuffer, pAttackImmediatelyArea);
}
}   // namespace f4m_1406e2990

// @f4 0x1406e2ba0
namespace f4m_1406e2ba0 {
struct Object;
class Type1_10;
class Type2_20;
class Type3_8;
class Type4_18;

struct Object
{
	char pad00[0x8];
	Type3_8* p8;
	Type1_10* p10;
	Type4_18* p18;
	Type2_20* p20;
};

class Type1_10
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
};

class Type2_20
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26(unsigned __int64);
};

class Type3_8
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26(unsigned __int64);
};

class Type4_18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26(unsigned __int64);
};



void FUN_1406e2ba0(Object* apThis, unsigned __int64 auiArg1)
{
	Type1_10* v0 = apThis->p10;
	if (v0)
	{
	v0->V26();
	}
	Type2_20* v1 = apThis->p20;
	if (v1)
	{
	v1->V26(auiArg1);
	}
	Type3_8* v2 = apThis->p8;
	if (v2)
	{
	v2->V26(auiArg1);
	}
	Type4_18* v3 = apThis->p18;
	if (v3)
	{
	v3->V26(auiArg1);
	}
}
}   // namespace f4m_1406e2ba0

// @f4 0x1406e2c20
#pragma push_macro("BGSListForm_1406e2c20")
#pragma push_macro("BGSProcedureGuardExecState_1406e2c20")
#pragma push_macro("BSHandleRefObject_1406e2c20")
#pragma push_macro("IAIWorldLocation_1406e2c20")
#pragma push_macro("SmartPtr_14000ac90_1406e2c20")
namespace f4m_1406e2c20 {
// addr: 0x1406e2c20
// src: Fallout BGSProcedureGuardExecState::CheckGuardWarnTargets (PC_PDB_2019 0x1406e2c20)

#define BSHandleRefObject_1406e2c20 BSHandleRefObject
#define SmartPtr_14000ac90_1406e2c20 SmartPtr_14000ac90
#define IAIWorldLocation_1406e2c20 IAIWorldLocation
#define BGSListForm_1406e2c20 BGSListForm
#define BGSProcedureGuardExecState_1406e2c20 BGSProcedureGuardExecState

class TESForm;
class BGSProcessContext;

class BSHandleRefObject_1406e2c20
{
public:
    virtual ~BSHandleRefObject_1406e2c20();
    volatile long uiRefCountAndHandle;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCountAndHandle) & 0x3ff) == 0)
            DeleteThis();
    }
    virtual void DeleteThis();
};

class TESObjectREFR_1406e2c20
{
public:
    uint8_t pad00[0x20];
    BSHandleRefObject_1406e2c20 kHandleRef;
    uint8_t pad30[0xe0 - 0x30];
    TESForm* pBaseForm;
};

struct SmartPtr_14000ac90_1406e2c20
{
    TESObjectREFR_1406e2c20* pPtr;
};

bool ResolveHandle_14000ac90(const uint32_t* apHandle, SmartPtr_14000ac90_1406e2c20& arPtr);

struct ObjectRefHandle_1406e2c20
{
    uint32_t uiHandle;
    ObjectRefHandle_1406e2c20() : uiHandle(0) {}
    const uint32_t* GetPtr() const { return &uiHandle; }
};

class IAIWorldLocation_1406e2c20
{
public:
    virtual ~IAIWorldLocation_1406e2c20();
    virtual void V08();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void V28();
    virtual void V30();
    virtual void V38();
    virtual TESForm* GetForm() const;
    virtual void V48();
    virtual void V50();
    virtual void V58();
    virtual void V60();
    virtual void V68();
    virtual void V70();
    virtual void V78();
    virtual void V80();
    virtual void V88();
    virtual ObjectRefHandle_1406e2c20 GetRefHandle() const;
};

inline SmartPtr_14000ac90_1406e2c20 GetSmartPointer_1406e2c20(const ObjectRefHandle_1406e2c20& arHandle)
{
    SmartPtr_14000ac90_1406e2c20 spResult;
    spResult.pPtr = 0;
    ResolveHandle_14000ac90(arHandle.GetPtr(), spResult);
    return spResult;
}

class BGSListForm_1406e2c20
{
public:
    int GetItemIndex(const TESForm* apForm) const;
};

class PackageTarget;

class BGSProcedureGuardExecState_1406e2c20
{
public:
    virtual ~BGSProcedureGuardExecState_1406e2c20();
    const IAIWorldLocation_1406e2c20* pWarnOnlyArea;
    const IAIWorldLocation_1406e2c20* pWarnAndAttackArea;
    const IAIWorldLocation_1406e2c20* pAttackImmediatelyArea;
    const IAIWorldLocation_1406e2c20* pWarnFromLoc;
    PackageTarget* pSuspiciousOf;

    bool CheckGuardWarnTargets(BGSProcessContext& arContext, BGSListForm_1406e2c20& arFormList) const;
};

bool BGSProcedureGuardExecState_1406e2c20::CheckGuardWarnTargets(BGSProcessContext& arContext, BGSListForm_1406e2c20& arFormList) const
{
    bool bResult = false;
    const IAIWorldLocation_1406e2c20* pArea = pWarnAndAttackArea;
    if (pArea)
    {
        SmartPtr_14000ac90_1406e2c20 spguardedRef = GetSmartPointer_1406e2c20(pArea->GetRefHandle());
        if (spguardedRef.pPtr)
        {
            bResult = arFormList.GetItemIndex((TESForm*)spguardedRef.pPtr) >= 0 || arFormList.GetItemIndex(spguardedRef.pPtr->pBaseForm) >= 0;
            spguardedRef.pPtr->kHandleRef.DecRefCount();
        }
        else
            bResult = arFormList.GetItemIndex(pArea->GetForm()) >= 0;
    }
    return bResult;
}
}   // namespace f4m_1406e2c20
#pragma pop_macro("BGSListForm_1406e2c20")
#pragma pop_macro("BGSProcedureGuardExecState_1406e2c20")
#pragma pop_macro("BSHandleRefObject_1406e2c20")
#pragma pop_macro("IAIWorldLocation_1406e2c20")
#pragma pop_macro("SmartPtr_14000ac90_1406e2c20")

// @f4 0x1406e2d20
namespace f4m_1406e2d20 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406e2d20(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406e2d20

// @f4 0x1406e2d50
namespace f4m_1406e2d50 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406e2d50(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406e2d50

// @f4 0x1406e2d70
namespace f4m_1406e2d70 {
struct BSFixedString_1406e2d70 {
    const char* data;
};

struct _Obj_1406e2d70 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406e2d70 {
    void** vtbl;
    _Obj_1406e2d70* GetObj() {
        typedef _Obj_1406e2d70* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406e2d70 {
    const char* key;
    _Val_1406e2d70* val;
    _Entry_1406e2d70* next;
};

extern "C" {
    extern BSFixedString_1406e2d70 DAT_145a03150;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406e2d70 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406e2d70* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406e2d70* entries;

    _Entry_1406e2d70* Find(uint32_t h, const BSFixedString_1406e2d70& key) {
        _Entry_1406e2d70* res = 0;
        if (entries) {
            _Entry_1406e2d70* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" _Table_1406e2d70* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406e2d70() {
    _Table_1406e2d70* tbl = FUN_140012080();
    const BSFixedString_1406e2d70& k = DAT_145a03150;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_1406e2d70* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406e2d70* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406e2d70

// @f4 0x1406e2e30
namespace f4m_1406e2e30 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406e2e30(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e2e30

// @f4 0x1406e2eb0
namespace f4m_1406e2eb0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406e2eb0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e2eb0

// @f4 0x1406e2fa0
namespace f4m_1406e2fa0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406e2fa0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406e2fa0

// @f4 0x1406e2fc0
namespace f4m_1406e2fc0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406e2fc0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406e2fc0
