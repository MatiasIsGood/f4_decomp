// src/f4staging/f4blk_140280000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <stdint.h>

// @f4 0x14028b520
namespace f4m_14028b520 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

inline void MemFree_14028b520(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

class TESRegionPointList
{
public:
    ~TESRegionPointList() throw();
    static void operator delete(void* memory) { MemFree_14028b520(memory); }
    char data[0x20];
};

class TESRegionDataList
{
public:
    void Clear();
};

typedef BSSimpleList<TESRegionPointList*> PointListNode;

void FUN_14028bd60(PointListNode* node) throw();     // ~BSSimpleList

class TESRegion
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void ClearData();

    char pad08[0x18];
    TESRegionDataList* pDataList;       // 0x20
    PointListNode* pPointLists;         // 0x28
};

// src: PC_PDB_2019 0x14028b520
void TESRegion::ClearData()
{
    if (pDataList)
        pDataList->Clear();
    if (pPointLists)
    {
        TESRegionPointList* item = pPointLists->m_item;
        while (item)
        {
            PointListNode* list = pPointLists;
            PointListNode* next = list->m_pkNext;
            if (next)
            {
                list->m_pkNext = next->m_pkNext;
                list->m_item = next->m_item;
                next->m_pkNext = 0;
                FUN_14028bd60(next);
                MemFree_14028b520(next);
            }
            else
            {
                list->m_item = 0;
            }
            if (item)
                delete item;
            item = pPointLists->m_item;
        }
    }
}
}   // namespace f4m_14028b520

// @f4 0x14028b620
namespace f4m_14028b620 {
// Resolves the stored world space form ID at +0x30 into the TESWorldSpace pointer (loading it when this form is
// flagged for it and the game is not shutting down), notifies every listener in the list at +0x20, then marks the
// form. Deleted forms are skipped.

class TESForm  // src: RTTI
{
public:
	virtual void Unk00();

	uint64_t unk08;     // 08
	uint32_t flags;     // 10
	uint32_t formID;    // 14
	uint64_t unk18;     // 18
};

class TESWorldSpace : public TESForm  // src: RTTI
{
public:
	void FUN_140493220(bool a_arg);
};

class FormListener
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void OnFormInit(TESForm* a_form);  // 10
};

struct ListenerNode
{
	FormListener* item;   // 00
	ListenerNode* next;   // 08
};

struct GameState
{
	uint64_t unk0000;  // 0000
	uint64_t unk0008;  // 0008
	uint64_t unk0010;  // 0010
	uint64_t unk0018;  // 0018
	uint64_t unk0020;  // 0020
	uint64_t unk0028;  // 0028
	uint64_t unk0030;  // 0030
	uint64_t unk0038;  // 0038
	uint64_t unk0040;  // 0040
	uint64_t unk0048;  // 0048
	uint64_t unk0050;  // 0050
	uint64_t unk0058;  // 0058
	uint64_t unk0060;  // 0060
	uint64_t unk0068;  // 0068
	uint64_t unk0070;  // 0070
	uint64_t unk0078;  // 0078
	uint64_t unk0080;  // 0080
	uint64_t unk0088;  // 0088
	uint64_t unk0090;  // 0090
	uint64_t unk0098;  // 0098
	uint64_t unk00A0;  // 00A0
	uint64_t unk00A8;  // 00A8
	uint64_t unk00B0;  // 00B0
	uint64_t unk00B8;  // 00B8
	uint64_t unk00C0;  // 00C0
	uint64_t unk00C8;  // 00C8
	uint64_t unk00D0;  // 00D0
	uint64_t unk00D8;  // 00D8
	uint64_t unk00E0;  // 00E0
	uint64_t unk00E8;  // 00E8
	uint64_t unk00F0;  // 00F0
	uint64_t unk00F8;  // 00F8
	uint64_t unk0100;  // 0100
	uint64_t unk0108;  // 0108
	uint64_t unk0110;  // 0110
	uint64_t unk0118;  // 0118
	uint64_t unk0120;  // 0120
	uint64_t unk0128;  // 0128
	uint64_t unk0130;  // 0130
	uint64_t unk0138;  // 0138
	uint64_t unk0140;  // 0140
	uint64_t unk0148;  // 0148
	uint64_t unk0150;  // 0150
	uint64_t unk0158;  // 0158
	uint64_t unk0160;  // 0160
	uint64_t unk0168;  // 0168
	uint64_t unk0170;  // 0170
	uint64_t unk0178;  // 0178
	uint64_t unk0180;  // 0180
	uint64_t unk0188;  // 0188
	uint64_t unk0190;  // 0190
	uint64_t unk0198;  // 0198
	uint64_t unk01A0;  // 01A0
	uint64_t unk01A8;  // 01A8
	uint64_t unk01B0;  // 01B0
	uint64_t unk01B8;  // 01B8
	uint64_t unk01C0;  // 01C0
	uint64_t unk01C8;  // 01C8
	uint64_t unk01D0;  // 01D0
	uint64_t unk01D8;  // 01D8
	uint64_t unk01E0;  // 01E0
	uint64_t unk01E8;  // 01E8
	uint64_t unk01F0;  // 01F0
	uint64_t unk01F8;  // 01F8
	uint64_t unk0200;  // 0200
	uint64_t unk0208;  // 0208
	uint64_t unk0210;  // 0210
	uint64_t unk0218;  // 0218
	uint64_t unk0220;  // 0220
	uint64_t unk0228;  // 0228
	uint64_t unk0230;  // 0230
	uint64_t unk0238;  // 0238
	uint64_t unk0240;  // 0240
	uint64_t unk0248;  // 0248
	uint64_t unk0250;  // 0250
	uint64_t unk0258;  // 0258
	uint64_t unk0260;  // 0260
	uint64_t unk0268;  // 0268
	uint64_t unk0270;  // 0270
	uint64_t unk0278;  // 0278
	uint64_t unk0280;  // 0280
	uint64_t unk0288;  // 0288
	uint64_t unk0290;  // 0290
	uint64_t unk0298;  // 0298
	uint64_t unk02A0;  // 02A0
	uint64_t unk02A8;  // 02A8
	uint64_t unk02B0;  // 02B0
	uint64_t unk02B8;  // 02B8
	uint64_t unk02C0;  // 02C0
	uint64_t unk02C8;  // 02C8
	uint64_t unk02D0;  // 02D0
	uint64_t unk02D8;  // 02D8
	uint64_t unk02E0;  // 02E0
	uint64_t unk02E8;  // 02E8
	uint64_t unk02F0;  // 02F0
	uint64_t unk02F8;  // 02F8
	uint64_t unk0300;  // 0300
	uint64_t unk0308;  // 0308
	uint64_t unk0310;  // 0310
	uint64_t unk0318;  // 0318
	uint64_t unk0320;  // 0320
	uint64_t unk0328;  // 0328
	uint64_t unk0330;  // 0330
	uint64_t unk0338;  // 0338
	uint64_t unk0340;  // 0340
	uint64_t unk0348;  // 0348
	uint64_t unk0350;  // 0350
	uint64_t unk0358;  // 0358
	uint64_t unk0360;  // 0360
	uint64_t unk0368;  // 0368
	uint64_t unk0370;  // 0370
	uint64_t unk0378;  // 0378
	uint64_t unk0380;  // 0380
	uint64_t unk0388;  // 0388
	uint64_t unk0390;  // 0390
	uint64_t unk0398;  // 0398
	uint64_t unk03A0;  // 03A0
	uint64_t unk03A8;  // 03A8
	uint64_t unk03B0;  // 03B0
	uint64_t unk03B8;  // 03B8
	uint64_t unk03C0;  // 03C0
	uint64_t unk03C8;  // 03C8
	uint64_t unk03D0;  // 03D0
	uint64_t unk03D8;  // 03D8
	uint64_t unk03E0;  // 03E0
	uint64_t unk03E8;  // 03E8
	uint64_t unk03F0;  // 03F0
	uint64_t unk03F8;  // 03F8
	uint64_t unk0400;  // 0400
	uint64_t unk0408;  // 0408
	uint64_t unk0410;  // 0410
	uint64_t unk0418;  // 0418
	uint64_t unk0420;  // 0420
	uint64_t unk0428;  // 0428
	uint64_t unk0430;  // 0430
	uint64_t unk0438;  // 0438
	uint64_t unk0440;  // 0440
	uint64_t unk0448;  // 0448
	uint64_t unk0450;  // 0450
	uint64_t unk0458;  // 0458
	uint64_t unk0460;  // 0460
	uint64_t unk0468;  // 0468
	uint64_t unk0470;  // 0470
	uint64_t unk0478;  // 0478
	uint64_t unk0480;  // 0480
	uint64_t unk0488;  // 0488
	uint64_t unk0490;  // 0490
	uint64_t unk0498;  // 0498
	uint64_t unk04A0;  // 04A0
	uint64_t unk04A8;  // 04A8
	uint64_t unk04B0;  // 04B0
	uint64_t unk04B8;  // 04B8
	uint64_t unk04C0;  // 04C0
	uint64_t unk04C8;  // 04C8
	uint64_t unk04D0;  // 04D0
	uint64_t unk04D8;  // 04D8
	uint64_t unk04E0;  // 04E0
	uint64_t unk04E8;  // 04E8
	uint64_t unk04F0;  // 04F0
	uint64_t unk04F8;  // 04F8
	uint64_t unk0500;  // 0500
	uint64_t unk0508;  // 0508
	uint64_t unk0510;  // 0510
	uint64_t unk0518;  // 0518
	uint64_t unk0520;  // 0520
	uint64_t unk0528;  // 0528
	uint64_t unk0530;  // 0530
	uint64_t unk0538;  // 0538
	uint64_t unk0540;  // 0540
	uint64_t unk0548;  // 0548
	uint64_t unk0550;  // 0550
	uint64_t unk0558;  // 0558
	uint64_t unk0560;  // 0560
	uint64_t unk0568;  // 0568
	uint64_t unk0570;  // 0570
	uint64_t unk0578;  // 0578
	uint64_t unk0580;  // 0580
	uint64_t unk0588;  // 0588
	uint64_t unk0590;  // 0590
	uint64_t unk0598;  // 0598
	uint64_t unk05A0;  // 05A0
	uint64_t unk05A8;  // 05A8
	uint64_t unk05B0;  // 05B0
	uint64_t unk05B8;  // 05B8
	uint64_t unk05C0;  // 05C0
	uint64_t unk05C8;  // 05C8
	uint64_t unk05D0;  // 05D0
	uint64_t unk05D8;  // 05D8
	uint64_t unk05E0;  // 05E0
	uint64_t unk05E8;  // 05E8
	uint64_t unk05F0;  // 05F0
	uint64_t unk05F8;  // 05F8
	uint64_t unk0600;  // 0600
	uint64_t unk0608;  // 0608
	uint64_t unk0610;  // 0610
	uint64_t unk0618;  // 0618
	uint64_t unk0620;  // 0620
	uint64_t unk0628;  // 0628
	uint64_t unk0630;  // 0630
	uint64_t unk0638;  // 0638
	uint64_t unk0640;  // 0640
	uint64_t unk0648;  // 0648
	uint64_t unk0650;  // 0650
	uint64_t unk0658;  // 0658
	uint64_t unk0660;  // 0660
	uint64_t unk0668;  // 0668
	uint64_t unk0670;  // 0670
	uint64_t unk0678;  // 0678
	uint64_t unk0680;  // 0680
	uint64_t unk0688;  // 0688
	uint64_t unk0690;  // 0690
	uint64_t unk0698;  // 0698
	uint64_t unk06A0;  // 06A0
	uint64_t unk06A8;  // 06A8
	uint64_t unk06B0;  // 06B0
	uint64_t unk06B8;  // 06B8
	uint64_t unk06C0;  // 06C0
	uint64_t unk06C8;  // 06C8
	uint64_t unk06D0;  // 06D0
	uint64_t unk06D8;  // 06D8
	uint64_t unk06E0;  // 06E0
	uint64_t unk06E8;  // 06E8
	uint64_t unk06F0;  // 06F0
	uint64_t unk06F8;  // 06F8
	uint64_t unk0700;  // 0700
	uint64_t unk0708;  // 0708
	uint64_t unk0710;  // 0710
	uint64_t unk0718;  // 0718
	uint64_t unk0720;  // 0720
	uint64_t unk0728;  // 0728
	uint64_t unk0730;  // 0730
	uint64_t unk0738;  // 0738
	uint64_t unk0740;  // 0740
	uint64_t unk0748;  // 0748
	uint64_t unk0750;  // 0750
	uint64_t unk0758;  // 0758
	uint64_t unk0760;  // 0760
	uint64_t unk0768;  // 0768
	uint64_t unk0770;  // 0770
	uint64_t unk0778;  // 0778
	uint64_t unk0780;  // 0780
	uint64_t unk0788;  // 0788
	uint64_t unk0790;  // 0790
	uint64_t unk0798;  // 0798
	uint64_t unk07A0;  // 07A0
	uint64_t unk07A8;  // 07A8
	uint64_t unk07B0;  // 07B0
	uint64_t unk07B8;  // 07B8
	uint64_t unk07C0;  // 07C0
	uint64_t unk07C8;  // 07C8
	uint64_t unk07D0;  // 07D0
	uint64_t unk07D8;  // 07D8
	uint64_t unk07E0;  // 07E0
	uint64_t unk07E8;  // 07E8
	uint64_t unk07F0;  // 07F0
	uint64_t unk07F8;  // 07F8
	uint64_t unk0800;  // 0800
	uint64_t unk0808;  // 0808
	uint64_t unk0810;  // 0810
	uint64_t unk0818;  // 0818
	uint64_t unk0820;  // 0820
	uint64_t unk0828;  // 0828
	uint64_t unk0830;  // 0830
	uint64_t unk0838;  // 0838
	uint64_t unk0840;  // 0840
	uint64_t unk0848;  // 0848
	uint64_t unk0850;  // 0850
	uint64_t unk0858;  // 0858
	uint64_t unk0860;  // 0860
	uint64_t unk0868;  // 0868
	uint64_t unk0870;  // 0870
	uint64_t unk0878;  // 0878
	uint64_t unk0880;  // 0880
	uint64_t unk0888;  // 0888
	uint64_t unk0890;  // 0890
	uint64_t unk0898;  // 0898
	uint64_t unk08A0;  // 08A0
	uint64_t unk08A8;  // 08A8
	uint64_t unk08B0;  // 08B0
	uint64_t unk08B8;  // 08B8
	uint64_t unk08C0;  // 08C0
	uint64_t unk08C8;  // 08C8
	uint64_t unk08D0;  // 08D0
	uint64_t unk08D8;  // 08D8
	uint64_t unk08E0;  // 08E0
	uint64_t unk08E8;  // 08E8
	uint64_t unk08F0;  // 08F0
	uint64_t unk08F8;  // 08F8
	uint64_t unk0900;  // 0900
	uint64_t unk0908;  // 0908
	uint64_t unk0910;  // 0910
	uint64_t unk0918;  // 0918
	uint64_t unk0920;  // 0920
	uint64_t unk0928;  // 0928
	uint64_t unk0930;  // 0930
	uint64_t unk0938;  // 0938
	uint64_t unk0940;  // 0940
	uint64_t unk0948;  // 0948
	uint64_t unk0950;  // 0950
	uint64_t unk0958;  // 0958
	uint64_t unk0960;  // 0960
	uint64_t unk0968;  // 0968
	uint64_t unk0970;  // 0970
	uint64_t unk0978;  // 0978
	uint64_t unk0980;  // 0980
	uint64_t unk0988;  // 0988
	uint64_t unk0990;  // 0990
	uint64_t unk0998;  // 0998
	uint64_t unk09A0;  // 09A0
	uint64_t unk09A8;  // 09A8
	uint64_t unk09B0;  // 09B0
	uint64_t unk09B8;  // 09B8
	uint64_t unk09C0;  // 09C0
	uint64_t unk09C8;  // 09C8
	uint64_t unk09D0;  // 09D0
	uint64_t unk09D8;  // 09D8
	uint64_t unk09E0;  // 09E0
	uint64_t unk09E8;  // 09E8
	uint64_t unk09F0;  // 09F0
	uint64_t unk09F8;  // 09F8
	uint64_t unk0A00;  // 0A00
	uint64_t unk0A08;  // 0A08
	uint64_t unk0A10;  // 0A10
	uint64_t unk0A18;  // 0A18
	uint64_t unk0A20;  // 0A20
	uint64_t unk0A28;  // 0A28
	uint64_t unk0A30;  // 0A30
	uint64_t unk0A38;  // 0A38
	uint64_t unk0A40;  // 0A40
	uint64_t unk0A48;  // 0A48
	uint64_t unk0A50;  // 0A50
	uint64_t unk0A58;  // 0A58
	uint64_t unk0A60;  // 0A60
	uint64_t unk0A68;  // 0A68
	uint64_t unk0A70;  // 0A70
	uint64_t unk0A78;  // 0A78
	uint64_t unk0A80;  // 0A80
	uint64_t unk0A88;  // 0A88
	uint64_t unk0A90;  // 0A90
	uint64_t unk0A98;  // 0A98
	uint64_t unk0AA0;  // 0AA0
	uint64_t unk0AA8;  // 0AA8
	uint64_t unk0AB0;  // 0AB0
	uint64_t unk0AB8;  // 0AB8
	uint64_t unk0AC0;  // 0AC0
	uint64_t unk0AC8;  // 0AC8
	uint64_t unk0AD0;  // 0AD0
	uint64_t unk0AD8;  // 0AD8
	uint64_t unk0AE0;  // 0AE0
	uint64_t unk0AE8;  // 0AE8
	uint64_t unk0AF0;  // 0AF0
	uint64_t unk0AF8;  // 0AF8
	uint64_t unk0B00;  // 0B00
	uint64_t unk0B08;  // 0B08
	uint64_t unk0B10;  // 0B10
	uint64_t unk0B18;  // 0B18
	uint64_t unk0B20;  // 0B20
	uint64_t unk0B28;  // 0B28
	uint64_t unk0B30;  // 0B30
	uint64_t unk0B38;  // 0B38
	uint64_t unk0B40;  // 0B40
	uint64_t unk0B48;  // 0B48
	uint64_t unk0B50;  // 0B50
	uint64_t unk0B58;  // 0B58
	uint64_t unk0B60;  // 0B60
	uint64_t unk0B68;  // 0B68
	uint64_t unk0B70;  // 0B70
	uint64_t unk0B78;  // 0B78
	uint64_t unk0B80;  // 0B80
	uint64_t unk0B88;  // 0B88
	uint64_t unk0B90;  // 0B90
	uint64_t unk0B98;  // 0B98
	uint64_t unk0BA0;  // 0BA0
	uint64_t unk0BA8;  // 0BA8
	uint64_t unk0BB0;  // 0BB0
	uint64_t unk0BB8;  // 0BB8
	uint64_t unk0BC0;  // 0BC0
	uint64_t unk0BC8;  // 0BC8
	uint64_t unk0BD0;  // 0BD0
	uint64_t unk0BD8;  // 0BD8
	uint64_t unk0BE0;  // 0BE0
	uint64_t unk0BE8;  // 0BE8
	uint64_t unk0BF0;  // 0BF0
	uint64_t unk0BF8;  // 0BF8
	uint64_t unk0C00;  // 0C00
	uint64_t unk0C08;  // 0C08
	uint64_t unk0C10;  // 0C10
	uint64_t unk0C18;  // 0C18
	uint64_t unk0C20;  // 0C20
	uint64_t unk0C28;  // 0C28
	uint64_t unk0C30;  // 0C30
	uint64_t unk0C38;  // 0C38
	uint64_t unk0C40;  // 0C40
	uint64_t unk0C48;  // 0C48
	uint64_t unk0C50;  // 0C50
	uint64_t unk0C58;  // 0C58
	uint64_t unk0C60;  // 0C60
	uint64_t unk0C68;  // 0C68
	uint64_t unk0C70;  // 0C70
	uint64_t unk0C78;  // 0C78
	uint64_t unk0C80;  // 0C80
	uint64_t unk0C88;  // 0C88
	uint64_t unk0C90;  // 0C90
	uint64_t unk0C98;  // 0C98
	uint64_t unk0CA0;  // 0CA0
	uint64_t unk0CA8;  // 0CA8
	uint64_t unk0CB0;  // 0CB0
	uint64_t unk0CB8;  // 0CB8
	uint64_t unk0CC0;  // 0CC0
	uint64_t unk0CC8;  // 0CC8
	uint64_t unk0CD0;  // 0CD0
	uint64_t unk0CD8;  // 0CD8
	uint64_t unk0CE0;  // 0CE0
	uint64_t unk0CE8;  // 0CE8
	uint64_t unk0CF0;  // 0CF0
	uint64_t unk0CF8;  // 0CF8
	uint64_t unk0D00;  // 0D00
	uint64_t unk0D08;  // 0D08
	uint64_t unk0D10;  // 0D10
	uint64_t unk0D18;  // 0D18
	uint64_t unk0D20;  // 0D20
	uint64_t unk0D28;  // 0D28
	uint64_t unk0D30;  // 0D30
	uint64_t unk0D38;  // 0D38
	uint64_t unk0D40;  // 0D40
	uint64_t unk0D48;  // 0D48
	uint64_t unk0D50;  // 0D50
	uint64_t unk0D58;  // 0D58
	uint64_t unk0D60;  // 0D60
	uint64_t unk0D68;  // 0D68
	uint64_t unk0D70;  // 0D70
	uint64_t unk0D78;  // 0D78
	uint64_t unk0D80;  // 0D80
	uint64_t unk0D88;  // 0D88
	uint64_t unk0D90;  // 0D90
	uint64_t unk0D98;  // 0D98
	uint64_t unk0DA0;  // 0DA0
	uint64_t unk0DA8;  // 0DA8
	uint64_t unk0DB0;  // 0DB0
	uint64_t unk0DB8;  // 0DB8
	uint64_t unk0DC0;  // 0DC0
	uint64_t unk0DC8;  // 0DC8
	uint64_t unk0DD0;  // 0DD0
	uint64_t unk0DD8;  // 0DD8
	uint64_t unk0DE0;  // 0DE0
	uint64_t unk0DE8;  // 0DE8
	uint64_t unk0DF0;  // 0DF0
	uint64_t unk0DF8;  // 0DF8
	uint64_t unk0E00;  // 0E00
	uint64_t unk0E08;  // 0E08
	uint64_t unk0E10;  // 0E10
	uint64_t unk0E18;  // 0E18
	uint64_t unk0E20;  // 0E20
	uint64_t unk0E28;  // 0E28
	uint64_t unk0E30;  // 0E30
	uint64_t unk0E38;  // 0E38
	uint64_t unk0E40;  // 0E40
	uint64_t unk0E48;  // 0E48
	uint64_t unk0E50;  // 0E50
	uint64_t unk0E58;  // 0E58
	uint64_t unk0E60;  // 0E60
	uint64_t unk0E68;  // 0E68
	uint64_t unk0E70;  // 0E70
	uint64_t unk0E78;  // 0E78
	uint64_t unk0E80;  // 0E80
	uint64_t unk0E88;  // 0E88
	uint64_t unk0E90;  // 0E90
	uint64_t unk0E98;  // 0E98
	uint64_t unk0EA0;  // 0EA0
	uint64_t unk0EA8;  // 0EA8
	uint64_t unk0EB0;  // 0EB0
	uint64_t unk0EB8;  // 0EB8
	uint64_t unk0EC0;  // 0EC0
	uint64_t unk0EC8;  // 0EC8
	uint64_t unk0ED0;  // 0ED0
	uint64_t unk0ED8;  // 0ED8
	uint64_t unk0EE0;  // 0EE0
	uint64_t unk0EE8;  // 0EE8
	uint64_t unk0EF0;  // 0EF0
	uint64_t unk0EF8;  // 0EF8
	uint64_t unk0F00;  // 0F00
	uint64_t unk0F08;  // 0F08
	uint64_t unk0F10;  // 0F10
	uint64_t unk0F18;  // 0F18
	uint64_t unk0F20;  // 0F20
	uint64_t unk0F28;  // 0F28
	uint64_t unk0F30;  // 0F30
	uint64_t unk0F38;  // 0F38
	uint64_t unk0F40;  // 0F40
	uint64_t unk0F48;  // 0F48
	uint64_t unk0F50;  // 0F50
	uint64_t unk0F58;  // 0F58
	uint64_t unk0F60;  // 0F60
	uint64_t unk0F68;  // 0F68
	uint64_t unk0F70;  // 0F70
	uint64_t unk0F78;  // 0F78
	uint64_t unk0F80;  // 0F80
	uint64_t unk0F88;  // 0F88
	uint64_t unk0F90;  // 0F90
	uint64_t unk0F98;  // 0F98
	uint64_t unk0FA0;  // 0FA0
	uint64_t unk0FA8;  // 0FA8
	uint64_t unk0FB0;  // 0FB0
	uint64_t unk0FB8;  // 0FB8
	uint64_t unk0FC0;  // 0FC0
	uint64_t unk0FC8;  // 0FC8
	uint64_t unk0FD0;  // 0FD0
	uint64_t unk0FD8;  // 0FD8
	uint64_t unk0FE0;  // 0FE0
	uint64_t unk0FE8;  // 0FE8
	uint64_t unk0FF0;  // 0FF0
	uint64_t unk0FF8;  // 0FF8
	uint64_t unk1000;  // 1000
	uint64_t unk1008;  // 1008
	bool shuttingDown;  // 1010
};

extern GameState* DAT_1458cf080;

void* FUN_1401549f0(uint32_t* a_formID, void* a_file);
TESForm* FUN_140152c90(uint32_t a_formID);

class Form14028b620 : public TESForm
{
public:
	void FUN_14028b620();
	void* FUN_140153690(int32_t a_index);
	void FUN_140153d70(bool a_arg);

	bool IsDeleted() const { return ((flags >> 3) & 1) != 0; }
	bool IsFlag6() const { return ((flags >> 6) & 1) != 0; }

	ListenerNode* listeners;  // 20
	uint64_t unk28;           // 28
	union {
		uint32_t worldSpaceID;
		TESWorldSpace* worldSpace;
	};                        // 30
};

void Form14028b620::FUN_14028b620()
{
	if (IsDeleted())
		return;
	uint32_t formID = worldSpaceID;
	FUN_1401549f0(&formID, FUN_140153690(-1));
	TESWorldSpace* resolved = dynamic_cast<TESWorldSpace*>(FUN_140152c90(formID));
	if (resolved) {
		worldSpace = resolved;
		if (IsFlag6() && !DAT_1458cf080->shuttingDown)
			resolved->FUN_140493220(true);
	}
	for (ListenerNode* node = listeners; node && node->item; node = node->next)
		node->item->OnFormInit(this);
	FUN_140153d70(true);
}
}   // namespace f4m_14028b620

// @f4 0x14028b730
namespace f4m_14028b730 {
extern "C" void* DAT_1436df5d0;
extern "C" void* DAT_1436df5a8;
extern "C" void* FUN_14028da80(void* self, int type);
extern "C" void* FUN_142936c62(void* obj, void* type, void* srcType, void* targetType, int flag);
extern "C" void* FUN_14048f730(void* self, int value);

struct Cls_14028b730 {
    uint8_t unk00[0x20];
    void* ptr20;
};

extern "C" void* FUN_14028b730(Cls_14028b730* self, int value)
{
    void* p = self->ptr20;
    if (p != nullptr) {
        void* obj = FUN_14028da80(p, 3);
        void* result = FUN_142936c62(obj, nullptr, &DAT_1436df5a8, &DAT_1436df5d0, 0);
        if (result != nullptr) {
            return FUN_14048f730(reinterpret_cast<uint8_t*>(result) + 0x10, value);
        }
    }
    return nullptr;
}
}   // namespace f4m_14028b730

// @f4 0x14028b790
namespace f4m_14028b790 {
struct ListEntry {
    uint8_t unk00[0x10];
    uint8_t data[8];
};

struct EntryList;
ListEntry* FUN_14028da80(EntryList* list, uint32_t type);
bool FUN_14048f7a0(void* data, void* candidate);
void* FUN_14048f660(void* data);

struct Selector {
    void FUN_14028b790(void* candidate);

    uint8_t unk00[0x20];
    EntryList* list;
    uint8_t unk28[0x10];
    void* current;
};

// Selects the candidate when the type-3 entry accepts it, else that entry's default.
void Selector::FUN_14028b790(void* candidate) {
    if (list) {
        ListEntry* entry = FUN_14028da80(list, 3);
        if (entry && FUN_14048f7a0(entry->data, candidate)) {
            current = candidate;
            return;
        }
    }
    void* result = 0;
    if (list) {
        ListEntry* entry = FUN_14028da80(list, 3);
        if (entry) {
            result = FUN_14048f660(entry->data);
        }
    }
    current = result;
}
}   // namespace f4m_14028b790

// @f4 0x14028b810
namespace f4m_14028b810 {
struct Inner_14028b810
{
    char pad00[0x10];
    char sub[1];            // 0x10
};

struct Child_14028b810
{
    char pad00[0x20];
    void* child;            // 0x20

    void* FUN_14028b810();
};

Inner_14028b810* FUN_14028da80(void* child, uint32_t type);
void* FUN_14048f660(void* sub);

void* Child_14028b810::FUN_14028b810()
{
    if (child)
    {
        Inner_14028b810* inner = FUN_14028da80(child, 3);
        if (inner)
            return FUN_14048f660(inner->sub);
    }
    return 0;
}
}   // namespace f4m_14028b810

// @f4 0x14028b850
namespace f4m_14028b850 {
extern "C" void* FUN_14028da80(void* self, uint32_t type);
extern "C" bool FUN_14048f7a0(void* self, void* arg);

extern "C" bool FUN_14028b850(void* self, void* arg)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (obj != nullptr) {
        void* result = FUN_14028da80(obj, 3);
        if (result != nullptr) {
            return FUN_14048f7a0(reinterpret_cast<uint8_t*>(result) + 0x10, arg);
        }
    }
    return false;
}
}   // namespace f4m_14028b850

// @f4 0x14028b8f0
namespace f4m_14028b8f0 {
extern float DAT_142c4b1f4;

float FUN_140297b50(void* object);

struct Node
{
    void* unknown000;
    Node* unknown008;
};

struct Object
{
    uint8_t unknown000[0x28];
    Node* unknown028;
};

float FUN_14028b8f0(Object* object)
{
    float best = DAT_142c4b1f4;
    for (Node* node = object->unknown028; node; node = node->unknown008) {
        void* entry = node->unknown000;
        if (!entry)
            break;
        float value = FUN_140297b50(entry);
        if (value > best)
            best = value;
    }
    return best;
}
}   // namespace f4m_14028b8f0

// @f4 0x14028b9b0
namespace f4m_14028b9b0 {
extern "C" float FUN_140297bd0(void* self);
extern "C" float DAT_142c4b1f4;

struct Node_14028b8f0 {
    void* unk00;
    Node_14028b8f0* next;
};

struct Cls_14028b8f0 {
    uint8_t unk00[0x28];
    Node_14028b8f0* head;
};

extern "C" float FUN_14028b9b0(Cls_14028b8f0* self)
{
    Node_14028b8f0* node = self->head;
    float best = DAT_142c4b1f4;
    if (node != nullptr) {
        do {
            void* item = node->unk00;
            if (item == nullptr) {
                break;
            }
            float v = FUN_140297bd0(item);
            if (v > best) {
                best = v;
            }
            node = node->next;
        } while (node != nullptr);
    }
    return best;
}
}   // namespace f4m_14028b9b0

// @f4 0x14028ba10
namespace f4m_14028ba10 {
// Checks a region: false when it has no point lists or no data list, when its data list fails its check, or when a
// point list before the first empty entry fails its check.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESRegionDataList
{
public:
    bool FUN_14028daf0();
};

class TESRegionPointList
{
public:
    bool FUN_140298090(bool flag);
};

// Bethesda's singly linked list (layout after CommonLibF4 BSTList.h).
template <class T>
class BSSimpleList
{
public:
    struct node_type
    {
        T value;
        node_type* next;
    };

    node_type _listHead;
};

// src: RTTI (TESRegion); fields after CommonLibF4 TESForms.h.
class TESRegion
{
public:
    bool FUN_14028ba10();

    unsigned char unknown000[0x20];
    TESRegionDataList* dataList;
    BSSimpleList<TESRegionPointList*>* pointLists;
};

bool TESRegion::FUN_14028ba10()
{
    BSSimpleList<TESRegionPointList*>* lists = pointLists;
    if (!lists || !dataList || !dataList->FUN_14028daf0())
        return false;
    BSSimpleList<TESRegionPointList*>::node_type* node = &lists->_listHead;
    do
    {
        if (!node->value)
            break;
        if (!node->value->FUN_140298090(true))
            return false;
        node = node->next;
    } while (node);
    return true;
}
}   // namespace f4m_14028ba10

// @f4 0x14028ba80
namespace f4m_14028ba80 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14028ba80(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14028ba80

// @f4 0x14028bb00
namespace f4m_14028bb00 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14028bb00(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14028bb00

// @f4 0x14028bb90
namespace f4m_14028bb90 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14028bb90(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14028bb90

// @f4 0x14028bbb0
namespace f4m_14028bbb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14028bbb0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14028bbb0

// @f4 0x14028bc40
namespace f4m_14028bc40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14028bc40(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14028bc40

// @f4 0x14028bc90
namespace f4m_14028bc90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14028bc90(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14028bc90

// @f4 0x14028bd30
namespace f4m_14028bd30 {
class TESForm;
class TESRegion;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESRegion, 61>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(61, this);
}
}   // namespace f4m_14028bd30

// @f4 0x14028bd60
namespace f4m_14028bd60 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_14028bd60(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_14028bd60(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_14028bd60

// @f4 0x14028be00
namespace f4m_14028be00 {
class TESRegion;

// src: RTTI
class IFormFactory
{
public:
    virtual ~IFormFactory();
};

void FUN_140151c30(uint8_t formType);         // unregisters the factory for the form type
void FUN_140151af0(IFormFactory* factory);    // base class destructor

// src: RTTI
template <class Form, uint32_t FormType>
class ConcreteFormFactory : public IFormFactory
{
public:
    ConcreteFormFactory() {}
    virtual ~ConcreteFormFactory();

    void FUN_14028be00();
};

// Destructor: unregisters the factory, then runs the base destructor.
template <>
void ConcreteFormFactory<TESRegion, 0x3D>::FUN_14028be00()
{
    // A destructor first reinstalls its own vtable; the trivial constructor does exactly that.
    this->ConcreteFormFactory::ConcreteFormFactory();
    FUN_140151c30(0x3D);
    FUN_140151af0(this);
}
}   // namespace f4m_14028be00

// @f4 0x14028be30
namespace f4m_14028be30 {
// FUN_14028be30: the deleting
// destructor). Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

class PooledObject
{
public:
    virtual PooledObject* FUN_14028be30(unsigned int a_flags);

    void FUN_14028bd60();
};

PooledObject* PooledObject::FUN_14028be30(unsigned int a_flags)
{
    FUN_14028bd60();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_14028be30

// @f4 0x14028be90
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14028be90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESRegion;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESRegion, 61>* FUN_14028be90(ConcreteFormFactory<TESRegion, 61>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESRegion, 61>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14028be90
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14028bf00
namespace f4m_14028bf00 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14028adf0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14028bf00(void* object, uint32_t flags)
{
    FUN_14028adf0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14028bf00

// @f4 0x14028bf60
namespace f4m_14028bf60 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14028d500(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14028bf60(void* object, uint32_t flags)
{
    FUN_14028d500(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14028bf60

// @f4 0x14028bfc0
namespace f4m_14028bfc0 {
// FUN_14028bfc0: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

class CombatValueNode
{
public:
    virtual CombatValueNode* FUN_14028bfc0(unsigned int a_flags);

    void FUN_140297040();
};

CombatValueNode* CombatValueNode::FUN_14028bfc0(unsigned int a_flags)
{
    FUN_140297040();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_14028bfc0
