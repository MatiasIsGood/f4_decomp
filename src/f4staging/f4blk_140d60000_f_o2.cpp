// src/f4staging/f4blk_140d60000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x140d6f440
namespace f4m_140d6f440 {
class Actor;
class ActiveEffect;
class BGSDialogueBranch;
class BGSKeyword;
class BGSLocation;
class CombatController;
class NiAVObject;
class SpellItem;
class TESBoundObject;
class TESFaction;
class TESForm;
class TESPackage;
class TESRace;
class TESObjectREFR;
class MovementControllerNPC;

// src: reasoned name based on the editor ID check.
struct ReferenceBaseData {
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    unsigned int actorFlags; // src: reasoned name based on the unique actor check.

    bool IsUniqueActor() const
    {
        return static_cast<unsigned char>(actorFlags >> 5) & 1;
    }
};

class TESNPC {
public:
    static void ClearUniqueActor(Actor* actor);
};

class BSSoundHandle {
public:
    BSSoundHandle() : soundID(0xFFFFFFFF), state(0), flags(0) {}
    bool Release(bool stopSound);

    unsigned int soundID; // src: reasoned name, invalidated on construction.
    unsigned char state;
    unsigned char flags;
};

bool FUN_141ac81f0(const BSSoundHandle* handle);

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t owningThread;
    uint32_t lockCount;
};

template <>
struct BSAutoLockDefaultPolicy<BSReadWriteLock> {
    static void Lock(BSReadWriteLock& lock) { lock.LockForWrite(); }
    static void Unlock(BSReadWriteLock& lock) { lock.UnlockWrite(); }
};

class BaseExtraList {
public:
    bool RemoveExtra(unsigned char type);

    class BSExtraData* head; // src: reasoned name based on the list.
    class BSExtraData** tail;
    unsigned char* presence;
};

class ExtraDataList {
public:
    bool GetSound(BSSoundHandle& handle) const;

private:
    struct WriteLock {
        BSReadWriteLock* pointer;

        explicit WriteLock(BSReadWriteLock& lock) : pointer(&lock) { lock.LockForWrite(); }

        void Release() const
        {
            if (pointer)
                pointer->UnlockWrite();
        }
    };

public:
    void RemoveExtra(unsigned char type)
    {
        const WriteLock guard(lock);
        extraList.RemoveExtra(type);
        guard.Release();
    }

    uint64_t unknown000;
    BaseExtraList extraList;
    BSReadWriteLock lock;
};

// src: PC_PDB_2019 0x140dd6d70
namespace BSContainer {
enum ForEachResult : int;
}

// src: reasoned name based on the equipped-item callback's reference capture.
struct Unknown140dd6d70Lambda {
    explicit Unknown140dd6d70Lambda(bool& value) : found(value) {}
    bool& found;
};

class AIProcess {
public:
    ~AIProcess();

    template <class Visitor>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char slot, const Visitor& visitor) const;

    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0A0;
    uint64_t unknown0A8;
    uint64_t unknown0B0;
    uint64_t unknown0B8;
    uint64_t unknown0C0;
    uint64_t unknown0C8;
    uint64_t unknown0D0;
    uint8_t unknown0D8;
    uint8_t unknown0D9;
    uint8_t unknown0DA;
    uint8_t unknown0DB;
    uint8_t unknown0DC;
    uint8_t unknown0DD;
    uint8_t unknown0DE;
    enum ProcessLevel { kHigh, kMiddleHigh, kMiddleLow, kLow, kNone };

    uint8_t processLevel; // src: reasoned name based on the process-level checks.
};

// src: PC_PDB_2019 0x140c6b880
class MagicTarget {
public:
    void Dispel(bool immediate);
    virtual void UnknownVirtual000();

    uint64_t unknown008;
    uint64_t unknown010;
};

// src: reasoned name based on the intrusive reference count.
class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    long refCount;
};

class BipedAnim {
public:
    ~BipedAnim();

    long refCount; // src: reasoned name based on the intrusive reference count.
};

class Perks {
public:
    ~Perks();
};

class MagicItem {
public:
    void Unload(bool immediate);
};

class PlayerCharacter {
public:
    void RemoveActorFromPlayercombatList(Actor* actor);
};

class ProcessLists {
public:
    void RemoveReferenceMuzzleFlash(TESObjectREFR* reference);
    void ReferDestructorNullOut(TESObjectREFR* reference);
    void NullOutTargetRef(TESObjectREFR* reference, bool destroying);
    void NullOutActorInCrimeList(TESObjectREFR* reference);
};

class TESDataHandler {
public:
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0A0;
    uint64_t unknown0A8;
    uint64_t unknown0B0;
    uint64_t unknown0B8;
    uint64_t unknown0C0;
    uint64_t unknown0C8;
    uint64_t unknown0D0;
    uint64_t unknown0D8;
    uint64_t unknown0E0;
    uint64_t unknown0E8;
    uint64_t unknown0F0;
    uint64_t unknown0F8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1A0;
    uint64_t unknown1A8;
    uint64_t unknown1B0;
    uint64_t unknown1B8;
    uint64_t unknown1C0;
    uint64_t unknown1C8;
    uint64_t unknown1D0;
    uint64_t unknown1D8;
    uint64_t unknown1E0;
    uint64_t unknown1E8;
    uint64_t unknown1F0;
    uint64_t unknown1F8;
    uint64_t unknown200;
    uint64_t unknown208;
    uint64_t unknown210;
    uint64_t unknown218;
    uint64_t unknown220;
    uint64_t unknown228;
    uint64_t unknown230;
    uint64_t unknown238;
    uint64_t unknown240;
    uint64_t unknown248;
    uint64_t unknown250;
    uint64_t unknown258;
    uint64_t unknown260;
    uint64_t unknown268;
    uint64_t unknown270;
    uint64_t unknown278;
    uint64_t unknown280;
    uint64_t unknown288;
    uint64_t unknown290;
    uint64_t unknown298;
    uint64_t unknown2A0;
    uint64_t unknown2A8;
    uint64_t unknown2B0;
    uint64_t unknown2B8;
    uint64_t unknown2C0;
    uint64_t unknown2C8;
    uint64_t unknown2D0;
    uint64_t unknown2D8;
    uint64_t unknown2E0;
    uint64_t unknown2E8;
    uint64_t unknown2F0;
    uint64_t unknown2F8;
    uint64_t unknown300;
    uint64_t unknown308;
    uint64_t unknown310;
    uint64_t unknown318;
    uint64_t unknown320;
    uint64_t unknown328;
    uint64_t unknown330;
    uint64_t unknown338;
    uint64_t unknown340;
    uint64_t unknown348;
    uint64_t unknown350;
    uint64_t unknown358;
    uint64_t unknown360;
    uint64_t unknown368;
    uint64_t unknown370;
    uint64_t unknown378;
    uint64_t unknown380;
    uint64_t unknown388;
    uint64_t unknown390;
    uint64_t unknown398;
    uint64_t unknown3A0;
    uint64_t unknown3A8;
    uint64_t unknown3B0;
    uint64_t unknown3B8;
    uint64_t unknown3C0;
    uint64_t unknown3C8;
    uint64_t unknown3D0;
    uint64_t unknown3D8;
    uint64_t unknown3E0;
    uint64_t unknown3E8;
    uint64_t unknown3F0;
    uint64_t unknown3F8;
    uint64_t unknown400;
    uint64_t unknown408;
    uint64_t unknown410;
    uint64_t unknown418;
    uint64_t unknown420;
    uint64_t unknown428;
    uint64_t unknown430;
    uint64_t unknown438;
    uint64_t unknown440;
    uint64_t unknown448;
    uint64_t unknown450;
    uint64_t unknown458;
    uint64_t unknown460;
    uint64_t unknown468;
    uint64_t unknown470;
    uint64_t unknown478;
    uint64_t unknown480;
    uint64_t unknown488;
    uint64_t unknown490;
    uint64_t unknown498;
    uint64_t unknown4A0;
    uint64_t unknown4A8;
    uint64_t unknown4B0;
    uint64_t unknown4B8;
    uint64_t unknown4C0;
    uint64_t unknown4C8;
    uint64_t unknown4D0;
    uint64_t unknown4D8;
    uint64_t unknown4E0;
    uint64_t unknown4E8;
    uint64_t unknown4F0;
    uint64_t unknown4F8;
    uint64_t unknown500;
    uint64_t unknown508;
    uint64_t unknown510;
    uint64_t unknown518;
    uint64_t unknown520;
    uint64_t unknown528;
    uint64_t unknown530;
    uint64_t unknown538;
    uint64_t unknown540;
    uint64_t unknown548;
    uint64_t unknown550;
    uint64_t unknown558;
    uint64_t unknown560;
    uint64_t unknown568;
    uint64_t unknown570;
    uint64_t unknown578;
    uint64_t unknown580;
    uint64_t unknown588;
    uint64_t unknown590;
    uint64_t unknown598;
    uint64_t unknown5A0;
    uint64_t unknown5A8;
    uint64_t unknown5B0;
    uint64_t unknown5B8;
    uint64_t unknown5C0;
    uint64_t unknown5C8;
    uint64_t unknown5D0;
    uint64_t unknown5D8;
    uint64_t unknown5E0;
    uint64_t unknown5E8;
    uint64_t unknown5F0;
    uint64_t unknown5F8;
    uint64_t unknown600;
    uint64_t unknown608;
    uint64_t unknown610;
    uint64_t unknown618;
    uint64_t unknown620;
    uint64_t unknown628;
    uint64_t unknown630;
    uint64_t unknown638;
    uint64_t unknown640;
    uint64_t unknown648;
    uint64_t unknown650;
    uint64_t unknown658;
    uint64_t unknown660;
    uint64_t unknown668;
    uint64_t unknown670;
    uint64_t unknown678;
    uint64_t unknown680;
    uint64_t unknown688;
    uint64_t unknown690;
    uint64_t unknown698;
    uint64_t unknown6A0;
    uint64_t unknown6A8;
    uint64_t unknown6B0;
    uint64_t unknown6B8;
    uint64_t unknown6C0;
    uint64_t unknown6C8;
    uint64_t unknown6D0;
    uint64_t unknown6D8;
    uint64_t unknown6E0;
    uint64_t unknown6E8;
    uint64_t unknown6F0;
    uint64_t unknown6F8;
    uint64_t unknown700;
    uint64_t unknown708;
    uint64_t unknown710;
    uint64_t unknown718;
    uint64_t unknown720;
    uint64_t unknown728;
    uint64_t unknown730;
    uint64_t unknown738;
    uint64_t unknown740;
    uint64_t unknown748;
    uint64_t unknown750;
    uint64_t unknown758;
    uint64_t unknown760;
    uint64_t unknown768;
    uint64_t unknown770;
    uint64_t unknown778;
    uint64_t unknown780;
    uint64_t unknown788;
    uint64_t unknown790;
    uint64_t unknown798;
    uint64_t unknown7A0;
    uint64_t unknown7A8;
    uint64_t unknown7B0;
    uint64_t unknown7B8;
    uint64_t unknown7C0;
    uint64_t unknown7C8;
    uint64_t unknown7D0;
    uint64_t unknown7D8;
    uint64_t unknown7E0;
    uint64_t unknown7E8;
    uint64_t unknown7F0;
    uint64_t unknown7F8;
    uint64_t unknown800;
    uint64_t unknown808;
    uint64_t unknown810;
    uint64_t unknown818;
    uint64_t unknown820;
    uint64_t unknown828;
    uint64_t unknown830;
    uint64_t unknown838;
    uint64_t unknown840;
    uint64_t unknown848;
    uint64_t unknown850;
    uint64_t unknown858;
    uint64_t unknown860;
    uint64_t unknown868;
    uint64_t unknown870;
    uint64_t unknown878;
    uint64_t unknown880;
    uint64_t unknown888;
    uint64_t unknown890;
    uint64_t unknown898;
    uint64_t unknown8A0;
    uint64_t unknown8A8;
    uint64_t unknown8B0;
    uint64_t unknown8B8;
    uint64_t unknown8C0;
    uint64_t unknown8C8;
    uint64_t unknown8D0;
    uint64_t unknown8D8;
    uint64_t unknown8E0;
    uint64_t unknown8E8;
    uint64_t unknown8F0;
    uint64_t unknown8F8;
    uint64_t unknown900;
    uint64_t unknown908;
    uint64_t unknown910;
    uint64_t unknown918;
    uint64_t unknown920;
    uint64_t unknown928;
    uint64_t unknown930;
    uint64_t unknown938;
    uint64_t unknown940;
    uint64_t unknown948;
    uint64_t unknown950;
    uint64_t unknown958;
    uint64_t unknown960;
    uint64_t unknown968;
    uint64_t unknown970;
    uint64_t unknown978;
    uint64_t unknown980;
    uint64_t unknown988;
    uint64_t unknown990;
    uint64_t unknown998;
    uint64_t unknown9A0;
    uint64_t unknown9A8;
    uint64_t unknown9B0;
    uint64_t unknown9B8;
    uint64_t unknown9C0;
    uint64_t unknown9C8;
    uint64_t unknown9D0;
    uint64_t unknown9D8;
    uint64_t unknown9E0;
    uint64_t unknown9E8;
    uint64_t unknown9F0;
    uint64_t unknown9F8;
    uint64_t unknownA00;
    uint64_t unknownA08;
    uint64_t unknownA10;
    uint64_t unknownA18;
    uint64_t unknownA20;
    uint64_t unknownA28;
    uint64_t unknownA30;
    uint64_t unknownA38;
    uint64_t unknownA40;
    uint64_t unknownA48;
    uint64_t unknownA50;
    uint64_t unknownA58;
    uint64_t unknownA60;
    uint64_t unknownA68;
    uint64_t unknownA70;
    uint64_t unknownA78;
    uint64_t unknownA80;
    uint64_t unknownA88;
    uint64_t unknownA90;
    uint64_t unknownA98;
    uint64_t unknownAA0;
    uint64_t unknownAA8;
    uint64_t unknownAB0;
    uint64_t unknownAB8;
    uint64_t unknownAC0;
    uint64_t unknownAC8;
    uint64_t unknownAD0;
    uint64_t unknownAD8;
    uint64_t unknownAE0;
    uint64_t unknownAE8;
    uint64_t unknownAF0;
    uint64_t unknownAF8;
    uint64_t unknownB00;
    uint64_t unknownB08;
    uint64_t unknownB10;
    uint64_t unknownB18;
    uint64_t unknownB20;
    uint64_t unknownB28;
    uint64_t unknownB30;
    uint64_t unknownB38;
    uint64_t unknownB40;
    uint64_t unknownB48;
    uint64_t unknownB50;
    uint64_t unknownB58;
    uint64_t unknownB60;
    uint64_t unknownB68;
    uint64_t unknownB70;
    uint64_t unknownB78;
    uint64_t unknownB80;
    uint64_t unknownB88;
    uint64_t unknownB90;
    uint64_t unknownB98;
    uint64_t unknownBA0;
    uint64_t unknownBA8;
    uint64_t unknownBB0;
    uint64_t unknownBB8;
    uint64_t unknownBC0;
    uint64_t unknownBC8;
    uint64_t unknownBD0;
    uint64_t unknownBD8;
    uint64_t unknownBE0;
    uint64_t unknownBE8;
    uint64_t unknownBF0;
    uint64_t unknownBF8;
    uint64_t unknownC00;
    uint64_t unknownC08;
    uint64_t unknownC10;
    uint64_t unknownC18;
    uint64_t unknownC20;
    uint64_t unknownC28;
    uint64_t unknownC30;
    uint64_t unknownC38;
    uint64_t unknownC40;
    uint64_t unknownC48;
    uint64_t unknownC50;
    uint64_t unknownC58;
    uint64_t unknownC60;
    uint64_t unknownC68;
    uint64_t unknownC70;
    uint64_t unknownC78;
    uint64_t unknownC80;
    uint64_t unknownC88;
    uint64_t unknownC90;
    uint64_t unknownC98;
    uint64_t unknownCA0;
    uint64_t unknownCA8;
    uint64_t unknownCB0;
    uint64_t unknownCB8;
    uint64_t unknownCC0;
    uint64_t unknownCC8;
    uint64_t unknownCD0;
    uint64_t unknownCD8;
    uint64_t unknownCE0;
    uint64_t unknownCE8;
    uint64_t unknownCF0;
    uint64_t unknownCF8;
    uint64_t unknownD00;
    uint64_t unknownD08;
    uint64_t unknownD10;
    uint64_t unknownD18;
    uint64_t unknownD20;
    uint64_t unknownD28;
    uint64_t unknownD30;
    uint64_t unknownD38;
    uint64_t unknownD40;
    uint64_t unknownD48;
    uint64_t unknownD50;
    uint64_t unknownD58;
    uint64_t unknownD60;
    uint64_t unknownD68;
    uint64_t unknownD70;
    uint64_t unknownD78;
    uint64_t unknownD80;
    uint64_t unknownD88;
    uint64_t unknownD90;
    uint64_t unknownD98;
    uint64_t unknownDA0;
    uint64_t unknownDA8;
    uint64_t unknownDB0;
    uint64_t unknownDB8;
    uint64_t unknownDC0;
    uint64_t unknownDC8;
    uint64_t unknownDD0;
    uint64_t unknownDD8;
    uint64_t unknownDE0;
    uint64_t unknownDE8;
    uint64_t unknownDF0;
    uint64_t unknownDF8;
    uint64_t unknownE00;
    uint64_t unknownE08;
    uint64_t unknownE10;
    uint64_t unknownE18;
    uint64_t unknownE20;
    uint64_t unknownE28;
    uint64_t unknownE30;
    uint64_t unknownE38;
    uint64_t unknownE40;
    uint64_t unknownE48;
    uint64_t unknownE50;
    uint64_t unknownE58;
    uint64_t unknownE60;
    uint64_t unknownE68;
    uint64_t unknownE70;
    uint64_t unknownE78;
    uint64_t unknownE80;
    uint64_t unknownE88;
    uint64_t unknownE90;
    uint64_t unknownE98;
    uint64_t unknownEA0;
    uint64_t unknownEA8;
    uint64_t unknownEB0;
    uint64_t unknownEB8;
    uint64_t unknownEC0;
    uint64_t unknownEC8;
    uint64_t unknownED0;
    uint64_t unknownED8;
    uint64_t unknownEE0;
    uint64_t unknownEE8;
    uint64_t unknownEF0;
    uint64_t unknownEF8;
    uint64_t unknownF00;
    uint64_t unknownF08;
    uint64_t unknownF10;
    uint64_t unknownF18;
    uint64_t unknownF20;
    uint64_t unknownF28;
    uint64_t unknownF30;
    uint64_t unknownF38;
    uint64_t unknownF40;
    uint64_t unknownF48;
    uint64_t unknownF50;
    uint64_t unknownF58;
    uint64_t unknownF60;
    uint64_t unknownF68;
    uint64_t unknownF70;
    uint64_t unknownF78;
    uint64_t unknownF80;
    uint64_t unknownF88;
    uint64_t unknownF90;
    uint64_t unknownF98;
    uint64_t unknownFA0;
    uint64_t unknownFA8;
    uint64_t unknownFB0;
    uint64_t unknownFB8;
    uint64_t unknownFC0;
    uint64_t unknownFC8;
    uint64_t unknownFD0;
    uint64_t unknownFD8;
    uint64_t unknownFE0;
    uint64_t unknownFE8;
    uint64_t unknownFF0;
    uint64_t unknownFF8;
    uint64_t unknown1000;
    uint8_t unknown1008;
    uint8_t unknown1009;
    uint8_t unknown100A;
    uint8_t unknown100B;
    uint8_t unknown100C;
    bool shuttingDown; // src: reasoned name based on suppressed process cleanup.
};

extern PlayerCharacter* DAT_145aa4388;
extern TESDataHandler* DAT_1458cf080;
extern ProcessLists* DAT_1458cee98;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* allocation, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

// src: PC_PDB_2019 0x141b11be0
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

protected:
    uint32_t capacityAndFlags;
};

template <class T, size_t InlineCount>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
protected:
    T* Data()
    {
        return capacityAndFlags & 0x80000000 ? inlineStorage : heapStorage;
    }

    union {
        T* heapStorage;
        T inlineStorage[InlineCount];
    };
};

template <class T, size_t InlineCount>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, InlineCount>, public BSTArrayBase {
public:
    void Clear()
    {
        T* items = this->Data();
        if (items) {
            for (uint32_t index = 0; index < size; ++index)
                items[index].~T();
            this->Deallocate();
            size = 0;
        }
    }
};

class TESForm {
public:
    virtual void UnknownVirtual000();
    virtual void UnknownVirtual001();
    virtual void UnknownVirtual002();
    virtual void UnknownVirtual003();
    virtual void UnknownVirtual004();
    virtual void UnknownVirtual005();
    virtual void UnknownVirtual006();
    virtual void UnknownVirtual007();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual009();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual011();
    virtual void UnknownVirtual012();
    virtual void UnknownVirtual013();
    virtual void UnknownVirtual014();
    virtual void UnknownVirtual015();
    virtual void UnknownVirtual016();
    virtual void UnknownVirtual017();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual019();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual021();
    virtual void UnknownVirtual022();
    virtual void UnknownVirtual023();
    virtual void UnknownVirtual024();
    virtual void UnknownVirtual025();
    virtual void UnknownVirtual026();
    virtual void UnknownVirtual027();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual029();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual031();
    virtual void UnknownVirtual032();
    virtual void UnknownVirtual033();
    virtual void UnknownVirtual034();
    virtual void UnknownVirtual035();
    virtual void UnknownVirtual036();
    virtual void UnknownVirtual037();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual039();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual041();
    virtual void UnknownVirtual042();
    virtual void UnknownVirtual043();
    virtual void UnknownVirtual044();
    virtual void UnknownVirtual045();
    virtual void UnknownVirtual046();
    virtual void UnknownVirtual047();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual049();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual051();
    virtual void UnknownVirtual052();
    virtual void UnknownVirtual053();
    virtual void UnknownVirtual054();
    virtual void UnknownVirtual055();
    virtual void UnknownVirtual056();
    virtual void UnknownVirtual057();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual059();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual061();
    virtual void UnknownVirtual062();
    virtual void UnknownVirtual063();
    bool IsDeleted() const
    {
        return static_cast<unsigned char>(formFlags >> 14) & 1;
    }

    uint64_t unknown008;
    unsigned int formFlags; // src: reasoned name based on the form flag check.
    uint32_t unknown014;
    uint64_t unknown018;
};

class TESObjectREFR : public TESForm {
public:
    virtual void UnknownVirtual064();
    virtual void UnknownVirtual065();
    virtual void UnknownVirtual066();
    virtual void UnknownVirtual067();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual069();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual071();
    virtual void UnknownVirtual072();
    virtual void UnknownVirtual073();
    virtual void Predestroy();
    virtual void UnknownVirtual075();
    virtual void UnknownVirtual076();
    virtual void UnknownVirtual077();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual079();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual081();
    virtual void UnknownVirtual082();
    virtual void UnknownVirtual083();
    virtual void UnknownVirtual084();
    virtual void UnknownVirtual085();
    virtual void UnknownVirtual086();
    virtual void UnknownVirtual087();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual089();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual091();
    virtual void UnknownVirtual092();
    virtual void UnknownVirtual093();
    virtual void UnknownVirtual094();
    virtual void UnknownVirtual095();
    virtual void UnknownVirtual096();
    virtual void UnknownVirtual097();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual099();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual101();
    virtual void UnknownVirtual102();
    virtual void UnknownVirtual103();
    virtual void UnknownVirtual104();
    virtual void UnknownVirtual105();
    virtual void UnknownVirtual106();
    virtual void UnknownVirtual107();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual109();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual111();
    virtual void UnknownVirtual112();
    virtual void UnknownVirtual113();
    virtual void UnknownVirtual114();
    virtual void UnknownVirtual115();
    virtual void UnknownVirtual116();
    virtual void UnknownVirtual117();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual119();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual121();
    virtual void UnknownVirtual122();
    virtual void UnknownVirtual123();
    virtual void UnknownVirtual124();
    virtual void UnknownVirtual125();
    virtual void UnknownVirtual126();
    virtual void UnknownVirtual127();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual129();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual131();
    virtual void UnknownVirtual132();
    virtual void UnknownVirtual133();
    virtual void UnknownVirtual134();
    virtual void UnknownVirtual135();
    virtual void Set3D(NiAVObject* object, bool update); // src: PC_PDB_2019 0x140404b30
    virtual void UnknownVirtual137();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual139();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual141();
    virtual void UnknownVirtual142();
    virtual void UnknownVirtual143();
    virtual void UnknownVirtual144();
    virtual void UnknownVirtual145();
    virtual void UnknownVirtual146();
    virtual void UnknownVirtual147();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual149();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual151();
    virtual void UnknownVirtual152();
    virtual void UnknownVirtual153();
    virtual void UnknownVirtual154();
    virtual void UnknownVirtual155();
    virtual void UnknownVirtual156();
    virtual void UnknownVirtual157();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual159();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual161();
    virtual void UnknownVirtual162();
    virtual void UnknownVirtual163();
    virtual void UnknownVirtual164();
    virtual void UnknownVirtual165();
    virtual void UnknownVirtual166();
    virtual void UnknownVirtual167();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual169();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual171();
    virtual void UnknownVirtual172();
    virtual void UnknownVirtual173();
    virtual void UnknownVirtual174();
    virtual void UnknownVirtual175();
    virtual void UnknownVirtual176();
    virtual void UnknownVirtual177();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual179();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual181();
    virtual void UnknownVirtual182();
    virtual void UnknownVirtual183();
    virtual void UnknownVirtual184();
    virtual void UnknownVirtual185();
    virtual void UnknownVirtual186();
    virtual void UnknownVirtual187();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual189();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual191();
    virtual void UnknownVirtual192();
    virtual void UnknownVirtual193();
    virtual void UnknownVirtual194();
    virtual void UnknownVirtual195();
    virtual void UnknownVirtual196();
    virtual void UnknownVirtual197();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual199();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual201();
    virtual void UnknownVirtual202();
    virtual void UnknownVirtual203();
    virtual void UnknownVirtual204();
    virtual void UnknownVirtual205();
    virtual void UnknownVirtual206();
    virtual void UnknownVirtual207();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual209();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual211();
    virtual void UnknownVirtual212();
    virtual void UnknownVirtual213();
    virtual void UnknownVirtual214();
    virtual void UnknownVirtual215();
    virtual void UnknownVirtual216();
    virtual void UnknownVirtual217();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual219();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual221();
    virtual void UnknownVirtual222();
    virtual void UnknownVirtual223();
    virtual void UnknownVirtual224();
    virtual void UnknownVirtual225();
    virtual void UnknownVirtual226();
    virtual void UnknownVirtual227();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual229();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual231();
    virtual void UnknownVirtual232();
    virtual void UnknownVirtual233();
    virtual void UnknownVirtual234();
    TESBoundObject* GetOriginalObjectReference() const;

    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0A0;
    uint64_t unknown0A8;
    uint64_t unknown0B0;
    uint64_t unknown0B8;
    uint64_t unknown0C0;
    uint64_t unknown0C8;
    uint64_t unknown0D0;
    uint64_t unknown0D8;
    uint64_t unknown0E0;
    uint64_t unknown0E8;
    void* referenceData; // src: reasoned name based on the reference data guard.
    uint64_t unknown0F8;
    ExtraDataList* extraList; // src: reasoned name based on the sound lookup.
    uint16_t unknown108;
    uint8_t unknown10A;
    bool predestroyed; // src: reasoned name based on the assignment after base cleanup.
    uint32_t unknown10C;
};

class Actor : public TESObjectREFR, public MagicTarget {
public:
    virtual void Predestroy();
    virtual void UnknownVirtual235();
    virtual void UnknownVirtual236();
    virtual void UnknownVirtual237();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual239();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual241();
    virtual void UnknownVirtual242();
    virtual void UnknownVirtual243();
    virtual void UnknownVirtual244();
    virtual void UnknownVirtual245();
    virtual void UnknownVirtual246();
    virtual void UnknownVirtual247();
    virtual void UnknownVirtual248();
    virtual void UnknownVirtual249();
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual251();
    virtual void UnknownVirtual252();
    virtual void UnknownVirtual253();
    virtual void UnknownVirtual254();
    virtual void UnknownVirtual255();
    virtual void StopCombat(); // src: PC_PDB_2019 0x140dff4d0
    virtual void UnknownVirtual257();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual259();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual261();
    virtual void UnknownVirtual262();
    virtual void UnknownVirtual263();
    virtual void UnknownVirtual264();
    virtual void UnknownVirtual265();
    virtual void UnknownVirtual266();
    virtual void UnknownVirtual267();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual269();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual271();
    virtual void UnknownVirtual272();
    virtual void UnknownVirtual273();
    virtual void UnknownVirtual274();
    virtual void UnknownVirtual275();
    virtual void UnknownVirtual276();
    virtual void UnknownVirtual277();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual279();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual281();
    virtual void UnknownVirtual282();
    virtual void UnknownVirtual283();
    virtual void UnknownVirtual284();
    virtual void UnknownVirtual285();
    virtual void UnknownVirtual286();
    virtual void UnknownVirtual287();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual289();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual291();
    virtual void UnknownVirtual292();
    virtual void UnknownVirtual293();
    virtual void UnknownVirtual294();
    virtual void UnknownVirtual295();
    virtual void UnknownVirtual296();
    virtual void UnknownVirtual297();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual299();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual301();
    virtual void UnknownVirtual302();
    virtual void UnknownVirtual303();

    void CleanUpOtherMobileObjects();
    void ClearMagicCasters();
    void UnloadPermanentMagic();
    ActiveEffect* CheckSummonedActor(bool destroying);

    int GetProcessLevel() const
    {
        const AIProcess* process = pCurrentProcess;
        return process ? process->processLevel : -1;
    }

protected:
    void DeleteCastPowers();

private:
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1A0;
    uint64_t unknown1A8;
    uint64_t unknown1B0;
    uint64_t unknown1B8;
    uint64_t unknown1C0;
    uint64_t unknown1C8;
    uint64_t unknown1D0;
    uint64_t unknown1D8;
    uint64_t unknown1E0;
    uint64_t unknown1E8;
    uint64_t unknown1F0;
    uint64_t unknown1F8;
    uint64_t unknown200;
    uint64_t unknown208;
    uint64_t unknown210;
    uint64_t unknown218;
    uint64_t unknown220;
    uint64_t unknown228;
    uint64_t unknown230;
    uint64_t unknown238;
    uint64_t unknown240;
    uint64_t unknown248;
    uint64_t unknown250;
    uint64_t unknown258;
    uint64_t unknown260;
    uint64_t unknown268;
    uint64_t unknown270;
    uint64_t unknown278;
    uint64_t unknown280;
    uint64_t unknown288;
    uint64_t unknown290;
    uint64_t unknown298;
    uint64_t unknown2A0;
    uint64_t unknown2A8;
    uint64_t unknown2B0;
    uint64_t unknown2B8;
    uint64_t unknown2C0;
    uint64_t unknown2C8;
    uint32_t m_uFlags;
    float fUpdateTargetTimer;
    float EditorLocCoord[3];
    float EditorLocRot[3];
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    class ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    MovementControllerNPC* spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    uint64_t unknown338;
    uint64_t unknown340;
    uint64_t unknown348;
    uint64_t unknown350;
    uint64_t unknown358;
    uint64_t unknown360;
    uint64_t unknown368;
    BGSDialogueBranch* pExclusiveBranch;
    uint32_t eCriticalStage;
    uint32_t hDialogueItemTarget;
    uint32_t hCurrentCombatTarget;
    uint32_t hMyKiller;
    float fCheckMyDeadBodyTimer;
    float fVoiceTimer;
    float fVoiceLengthTotal;
    float fUnderWaterTimer;
    int iThiefCrimeStamp;
    int iActionValue;
    float fTimeronAction;
    uint32_t fCalculateVendorFactionTimer;
    unsigned int iIntimidateBribeDayStamp;
    float fEquippedWeight;
    BSTSmallArray<SpellItem*, 1> AddedSpellsA;
    class ActorMagicCaster* pMagicCastersA[4];
    MagicItem* pSelectedSpell[4];
    class CastPowerItem* pCastPowerItems;
    TESForm* pSelectedPower;
    TESRace* pRace;
    Perks* pPerks;
    BipedAnim* spBiped;
};

template <class T>
inline void DestroyActorAllocation(T* allocation)
{
    allocation->~T();
    MemoryManager::GetSingleton()->Deallocate(allocation, false);
}

// src: reasoned name based on the saved thread allocation context.
class ActorMemoryContext {
public:
    explicit ActorMemoryContext(unsigned int context) : savedContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    unsigned int savedContext;
};

void Actor::Predestroy() // src: PC_PDB_2019 0x140d6f440
{
    const ReferenceBaseData* base =
        reinterpret_cast<const ReferenceBaseData*>(GetOriginalObjectReference());
    if (base && base->IsUniqueActor())
        TESNPC::ClearUniqueActor(this);

    const ActorMemoryContext memoryContext(101);
    {
        BSSoundHandle handle;
        if (extraList->GetSound(handle)) {
            if (FUN_141ac81f0(&handle))
                handle.Release(true);

            extraList->RemoveExtra(0x4E);
        }
    }

    if (pCurrentProcess) {
        struct EquippedWeaponResult {
            bool found;
        } result = {};
        const Unknown140dd6d70Lambda visitor(result.found);
        pCurrentProcess->ForEachEquippedItem(0x2B, visitor);
    }

    MovementControllerNPC* movementController = spMovementController;
    if (movementController) {
        spMovementController = 0;
        if (_InterlockedDecrement(&movementController->refCount) == 0)
            delete movementController;
    }

    if (!IsDeleted() || referenceData) {
        if (DAT_145aa4388)
            DAT_145aa4388->RemoveActorFromPlayercombatList(this);

        if (!DAT_1458cf080->shuttingDown) {
            DAT_1458cee98->RemoveReferenceMuzzleFlash(this);
            Dispel(true);
            CleanUpOtherMobileObjects();
            DAT_1458cee98->ReferDestructorNullOut(this);
            DAT_1458cee98->NullOutTargetRef(this, true);
            DAT_1458cee98->NullOutActorInCrimeList(this);

            if (GetProcessLevel() == AIProcess::kMiddleHigh || GetProcessLevel() == AIProcess::kHigh)
                UnloadPermanentMagic();

            CheckSummonedActor(true);
        }

        if (pCombatController)
            StopCombat();
        DeleteCastPowers();
        Set3D(0, true);
    }

    UnknownVirtual303();

    if (pCurrentProcess)
        DestroyActorAllocation(pCurrentProcess);
    pCurrentProcess = 0;
    ClearMagicCasters();

    AddedSpellsA.Clear();

    TESObjectREFR::Predestroy();
    predestroyed = true;

    MagicItem** spell = pSelectedSpell;
    size_t remaining = sizeof(pSelectedSpell) / sizeof(*spell);
    do {
        if (MagicItem* selected = *spell)
            selected->Unload(true);
        ++spell;
    } while (--remaining);

    BipedAnim* biped = spBiped;
    if (biped) {
        spBiped = 0;
        if (_InterlockedDecrement(&biped->refCount) == 0)
            DestroyActorAllocation(biped);
    }

    if (pPerks)
        DestroyActorAllocation(pPerks);
    pPerks = 0;

    DAT_146a8c9c0 = memoryContext.savedContext;
}
}   // namespace f4m_140d6f440

// @f4 0x140d6f7c0
namespace f4m_140d6f7c0 {
struct Object4_140d6f7c0;
struct Object3_140d6f7c0;

struct String_140d6f7c0 {
    const char* text;                                           
};

extern String_140d6f7c0 DAT_145ac6ab0;
extern uint32_t DAT_145ac6ab8;
extern String_140d6f7c0 DAT_145ac6ac0;
extern String_140d6f7c0 DAT_145ac6ac8;
extern String_140d6f7c0 DAT_14609a098;

struct RegistrationTarget_140d6f7c0 {
    uint8_t unk00;                                              
};

extern RegistrationTarget_140d6f7c0 DAT_142bdd7d0;
extern RegistrationTarget_140d6f7c0 DAT_142bdd7e0;
extern RegistrationTarget_140d6f7c0 DAT_142bdd7f0;

struct BoneMap_140d6f7c0 {
    uint8_t unk00;                                              
};

struct Object3_140d6f7c0 {
    uint8_t unk00[0x10];                                        
    String_140d6f7c0 name;                                    
};

struct Vtable_140d6f7c0 {
    uint64_t unk00[0x458 / 8];                                  
    void* (*unk458)(Object4_140d6f7c0* actor, bool arg);          
    uint64_t unk460[(0x600 - 0x460) / 8];                       
    bool (*unk600)(Object4_140d6f7c0* actor, bool arg);           
    uint64_t unk608[(0x868 - 0x608) / 8];                       
    void (*unk868)(Object4_140d6f7c0* actor);                     
};

struct Part_140d6f7c0 {
    uint8_t unk00[0x1b8];                                       
    void* unk1b8;                                               
};

struct AIProcess_140d6f7c0 {
    uint8_t unk00;                                              
};

struct Object2_140d6f7c0 {
    uint8_t unk00;                                              
};

struct BoneScaleMap_140d6f7c0 {
    uint8_t unk00;                                              
};

struct Object4_140d6f7c0 {
    Vtable_140d6f7c0* vtable;                              
    uint8_t unk08[0xd8];                                        
    Part_140d6f7c0* part;                                  
    uint8_t unkE8[0x218];                                       
    AIProcess_140d6f7c0* aiProcess;                             
    uint8_t unk308[0x110];                                      
    void* unk418;                                               
    uint8_t unk420[0x68];                                       
    uint8_t flags488;                                           
};

extern Object4_140d6f7c0* DAT_1459d6fd0;

void FUN_141b41d40(String_140d6f7c0* string, const char* text);
void FUN_142936bcc(RegistrationTarget_140d6f7c0* target);
Object3_140d6f7c0* FUN_140403470(Object4_140d6f7c0* actor, bool arg);
Object3_140d6f7c0* FUN_141c93980(Object3_140d6f7c0* object, const String_140d6f7c0& name, bool arg3, bool arg4);
BoneMap_140d6f7c0* FUN_141b97a10(const Object3_140d6f7c0* object, const String_140d6f7c0& name);
void FUN_141cdd890(BoneMap_140d6f7c0* boneMap, const String_140d6f7c0& name);
void FUN_141ba1510(Object3_140d6f7c0* root, Object3_140d6f7c0* object);
Object2_140d6f7c0* FUN_140d6fdc0(Object4_140d6f7c0* actor);
void FUN_140e783c0(AIProcess_140d6f7c0* ai, Object3_140d6f7c0* node, Object2_140d6f7c0* data);
BoneScaleMap_140d6f7c0* FUN_140e2a390(AIProcess_140d6f7c0* ai, Object4_140d6f7c0& actor, bool arg, Object3_140d6f7c0* node);
void FUN_140dae080(Object4_140d6f7c0* actor, Object3_140d6f7c0* node, const BoneScaleMap_140d6f7c0* map);
void FUN_140e7a830(AIProcess_140d6f7c0* ai, Object4_140d6f7c0* actor);
void FUN_140e12980(Object4_140d6f7c0* actor, bool arg2, bool arg3);
void FUN_140e79a80(AIProcess_140d6f7c0* ai);
bool FUN_1403f3ae0(Object4_140d6f7c0* actor);
void FUN_1427bc790(void* object, uint32_t code, bool flag, uint32_t zero, uint32_t value);

Object3_140d6f7c0* FUN_140d6f7c0(Object4_140d6f7c0* actor, bool arg)
{
    Object3_140d6f7c0* object = FUN_140403470(actor, arg);
    if (object) {
        if (actor != DAT_1459d6fd0) {
            uint32_t flags = DAT_145ac6ab8;
            if (!(flags & 1)) {
                DAT_145ac6ab8 = flags | 1;
                FUN_141b41d40(&DAT_145ac6ab0, "Camera");
                FUN_142936bcc(&DAT_142bdd7d0);
            }

            Object3_140d6f7c0* camera = FUN_141c93980(object, DAT_145ac6ab0, true, true);
            BoneMap_140d6f7c0* boneMap = FUN_141b97a10(object, DAT_14609a098);
            if (camera) {
                if (boneMap)
                    FUN_141cdd890(boneMap, camera->name);
                FUN_141ba1510(object, camera);

                flags = DAT_145ac6ab8;
                if (!(flags & 2)) {
                    DAT_145ac6ab8 = flags | 2;
                    FUN_141b41d40(&DAT_145ac6ac0, "Camera Control");
                    FUN_142936bcc(&DAT_142bdd7e0);
                }
                Object3_140d6f7c0* control = FUN_141c93980(object, DAT_145ac6ac0, true, true);
                if (control) {
                    if (boneMap)
                        FUN_141cdd890(boneMap, control->name);
                    FUN_141ba1510(object, control);
                }

                flags = DAT_145ac6ab8;
                if (!(flags & 4)) {
                    DAT_145ac6ab8 = flags | 4;
                    FUN_141b41d40(&DAT_145ac6ac8, "CamTargetParent");
                    FUN_142936bcc(&DAT_142bdd7f0);
                }
                Object3_140d6f7c0* parent = FUN_141c93980(object, DAT_145ac6ac8, true, true);
                if (parent) {
                    if (boneMap)
                        FUN_141cdd890(boneMap, parent->name);
                    FUN_141ba1510(object, parent);
                }
            }
        }

        if (actor->aiProcess) {
            Object2_140d6f7c0* data = FUN_140d6fdc0(actor);
            FUN_140e783c0(actor->aiProcess, object, data);
            BoneScaleMap_140d6f7c0* map = FUN_140e2a390(actor->aiProcess, *actor, true, object);
            if (map)
                FUN_140dae080(actor, object, map);
            FUN_140e7a830(actor->aiProcess, actor);
        }

        if (!actor->vtable->unk600(actor, false)) {
            actor->unk418 = actor->part->unk1b8;
            if (!(actor->flags488 & 1))
                FUN_140e12980(actor, true, true);
            if (actor != DAT_1459d6fd0) {
                if (actor->aiProcess)
                    FUN_140e79a80(actor->aiProcess);
                actor->vtable->unk868(actor);
            }
        }
    }

    if (!FUN_1403f3ae0(actor)) {
        void* target = actor->vtable->unk458(actor, false);
        FUN_1427bc790(target, 0x1c, true, 0, 0x36);
    }
    return object;
}
}   // namespace f4m_140d6f7c0

// @f4 0x140d6fd00
namespace f4m_140d6fd00 {
struct ExtraHolder
{
    void* FUN_140ca5ac0(const uint32_t& type, bool arg3, bool arg4);
    void FUN_140405e50();
    void FUN_140d6fd00();
};

void ExtraHolder::FUN_140d6fd00()
{
    if (!FUN_140ca5ac0(0x12, false, false))
        FUN_140405e50();
}
}   // namespace f4m_140d6fd00

// @f4 0x140d6fd40
namespace f4m_140d6fd40 {
struct FlagsObject_140d6fd40
{
    uint8_t unk00[0x2c];                    
    uint32_t flags;                         
};

struct Target_140d6fd40
{
    uint8_t unk00[0x58];                    
    FlagsObject_140d6fd40* unk58;           
};

struct Self_140d6fd40
{
    uint8_t unk00[0x300];                   
    Target_140d6fd40* target;               
};

struct FlagHolder_140d6fd40
{
    uint8_t value;                          
};

void FUN_140e48380(Target_140d6fd40* target, double value);
void FUN_140e78340(Target_140d6fd40* target);
void FUN_140dd6e50(Target_140d6fd40* target, uint8_t code, uint8_t** outFlag);
void FUN_140e78fb0(Target_140d6fd40* target, Self_140d6fd40* self);

void FUN_140d6fd40(Self_140d6fd40* self)
{
    Target_140d6fd40* target = self->target;
    if (target != 0)
    {
        FlagsObject_140d6fd40* flagsObject = target->unk58;
        if (flagsObject != 0)
            flagsObject->flags &= 0xffff7df8u;

        FUN_140e48380(target, 0.0);
        FUN_140e78340(target);

        FlagHolder_140d6fd40 holder = {};
        uint8_t* flagPtr = &holder.value;
        FUN_140dd6e50(target, 0x2b, &flagPtr);

        FUN_140e78fb0(target, self);
    }
}
}   // namespace f4m_140d6fd40

// @f4 0x140d6fdc0
namespace f4m_140d6fdc0 {
// src: PC_PDB_2019 0x140d6fdc0

class BGSBodyPartData;

class Actor {
public:
    BGSBodyPartData* GetBodyPartData() const;
};

extern void* DAT_1459da308;
extern void* DAT_1459d6fd0;
extern void* DAT_1459da300;

void* FUN_140602970(void* p);

BGSBodyPartData* Actor::GetBodyPartData() const
{
    typedef void* (*VirtFn)(const void*);
    void* g = DAT_1459da308;
    void* sel = nullptr;
    if (g && (const void*)this == DAT_1459d6fd0) sel = g;
    void* rax = ((VirtFn)(*(void***)this)[145])(this);
    if (sel == nullptr) {
        sel = nullptr;
        if (rax != nullptr) sel = FUN_140602970(rax);
        if (sel == nullptr) sel = DAT_1459da300;
    }
    return (BGSBodyPartData*)sel;
}
}   // namespace f4m_140d6fdc0

// @f4 0x140d6fef0
namespace f4m_140d6fef0 {
class BGSKeyword;
class TBO_InstanceData;
template <class T> class BSScrapArray;

// src: PC_PDB_2019 TESForm (minimal view)
class TESForm
{
public:
    virtual ~TESForm();
};

class TESRace : public TESForm
{
};

// src: PC_PDB_2019 TESActorBaseData flags seen through TESNPC
enum SEX
{
    MALE = 0,
    FEMALE = 1
};

class TESNPC
{
public:
    // src: PC_PDB_2019 0x1405a2560
    SEX GetSex();
    bool IsOppositeGenderAnims() const { return (uiActorBaseFlags >> 19) & 1; }

    uint8_t pad00[0x70];
    uint32_t uiActorBaseFlags;
};

// src: reasoned view of the object returned by the reference's virtual slot 145
class ActorTemplateData
{
public:
    bool IsFlagSet9() const { return (uiFlags >> 9) & 1; }

    uint8_t pad00[0x1d8];
    uint32_t uiFlags;
};

// src: PC_PDB_2019 AddUnique<BGSKeyword const*, BSScrapArrayAllocator>
unsigned int FUN_14004c8a0(BSScrapArray<const BGSKeyword*>& arArray, const BGSKeyword* const& arItem);

// src: reasoned helper: adds a keyword to the output once, skipping null entries
inline void AddKeyword(BSScrapArray<const BGSKeyword*>& arOutKeywordA, const BGSKeyword* apKeyword)
{
    if (apKeyword)
        FUN_14004c8a0(arOutKeywordA, apKeyword);
}

// src: PC_PDB_2019 BGSKeywordForm
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual BGSKeyword* GetDefaultKeyword() const;

    // src: PC_PDB_2019 0x1401414d0
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);

    void* pad08;
    const BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};


namespace NPCUtils
{
    // src: PC_PDB_2019 0x1405ae620
    const BGSKeyword* GetFemaleKeyword();
}

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arOutKeywordA, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 TESObjectREFR bases before IKeywordFormBase (TESForm .. IAnimationGraphManagerHolder)
class TESObjectREFRPrimary
{
public:
    virtual ~TESObjectREFRPrimary();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08A();
    virtual void Unk08B();
    virtual void Unk08C();
    virtual void Unk08D();
    virtual void Unk08E();
    virtual void Unk08F();
    virtual void Unk090();
    virtual ActorTemplateData* Unk091() const;

    uint8_t pad08[0x48];
};

// src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESObjectREFRPrimary, public IKeywordFormBase
{
public:
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arOutKeywordA, const TBO_InstanceData* apData) const;

    uint8_t pad58[0x88];
    TESNPC* pObjectReference;
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR
{
public:
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arOutKeywordA, const TBO_InstanceData* apData) const;

    inline SEX GetAnimationSex() const
    {
        SEX sex = pObjectReference->GetSex();
        if (pObjectReference && pObjectReference->IsOppositeGenderAnims())
            sex = (SEX)(sex == MALE);
        return sex;
    }

    uint8_t padE8[0x330];
    TESRace* pRace;
};

static_assert(offsetof(Actor, pRace) == 0x418, "Actor race offset");

// src: PC_PDB_2019 0x140d6fef0
void Actor::CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arOutKeywordA, const TBO_InstanceData* apData) const
{
    BGSKeywordForm* pkeywordForm = BGSKeywordForm::GetFormAsKeywordForm(pRace);
    if (pkeywordForm) {
        for (uint32_t i = 0; i < pkeywordForm->uiNumKeywords; ++i)
            AddKeyword(arOutKeywordA, pkeywordForm->pKeywordsA[i]);
        if (BGSKeyword* pdefault = pkeywordForm->GetDefaultKeyword())
            FUN_14004c8a0(arOutKeywordA, (const BGSKeyword*)pdefault);
    }

    ActorTemplateData* ptemplate = Unk091();
    if (!ptemplate || !ptemplate->IsFlagSet9()) {
        if (GetAnimationSex() == FEMALE) {
            const BGSKeyword* pfemaleKeyword = NPCUtils::GetFemaleKeyword();
            AddKeyword(arOutKeywordA, pfemaleKeyword);
        }
    }

    TESObjectREFR::CollectAllKeywords(arOutKeywordA, apData);
}
}   // namespace f4m_140d6fef0
