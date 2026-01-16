#include "pch.h"
#include "TMFieldScene.h"
#include "TMGlobal.h"
#include "TMLog.h"
#include "dsutil.h"
#include "DirShow.h"
#include "SControlContainer.h"
#include "SGrid.h"
#include "Mission.h"
#include "MrItemMix.h"
#include "TMGround.h"
#include "TMHuman.h"
#include "TMObjectContainer.h"
#include "TMCamera.h"
#include "TMSun.h"
#include "TMSky.h"
#include "TMSnow.h"
#include "TMRain.h"
#include "TMSkinMesh.h"
#include "TMEffectMesh.h"
#include "TMEffectBillBoard2.h"
#include "TMEffectBillBoard.h"
#include "TMUtil.h"
#include "TMHouse.h"
#include "TMEffectBillBoard4.h"
#include "TMSkillMagicArrow.h"
#include "TMEffectStart.h"
#include "TMSkillJudgement.h"
#include "TMSkillTownPortal.h"
#include "TMEffectLevelUp.h"
#include "TMEffectSkinMesh.h"
#include "SGrid.h"
#include "ItemEffect.h"
#include "TMUtil.h"
#include "TMEffectSWSwing.h"
#include "TMEffectSpark.h"
#include "TMSkillHolyTouch.h"
#include "TMEffectParticle.h"
#include "TMSkillMeteorStorm.h"
#include "TMSkillThunderBolt.h"
#include "TMSkillSlowSlash.h"
#include "TMSkillMagicShield.h"
#include "TMSkillFreezeBlade.h"
#include "TMArrow.h"
#include "TMShade.h"
#include "TMSkillPoison.h"
#include "TMFont3.h"
#include "TMSkillHeavenDust.h"
#include "TMSkillFlash.h"
#include "TMItem.h"
#include "TMCannon.h"
#include "TMEffectCharge.h"
#include "TMSkillExplosion2.h"
#include "TMEffectDust.h"
#include "TMGate.h"
#include <WinInet.h>

void TMFieldScene::DropListUpdate()
{
	auto ListBox = (SListBox*)m_pControlContainer->FindControl(478472);

	if (ListBox)
	{
		ListBox->Empty();
		ListBox->m_bSelectEnable = 1;
		ListBox->m_bSelectEnable = 1;

		//if (ListBox->m_pScrollBar)
		//	ListBox->m_pScrollBar->SetCurrentPos(0);

		for (auto& i : _HudControl.DropListEvent.Drop)
		{
			//auto labelname = new SText(-1, i.name, 0xFFFFFFAA, 0.0f, 0.0f, 0.0f, 0.0f, 0, -1, 1u, 1);
			auto labelname = (new SListBoxItem(i.name, 0xFFFFFFFF, 0.0f, 0.0f, 100.0f, 16.0f, 0, 0x77777777, 1, 0));

			labelname->m_dwAlignType = 1;
			ListBox->AddItem(labelname);
		}

		if (ListBox->m_nNumItem > 0)
		{
			ListBox->m_nSelectedItem = 0;
			UpdateGridDropList(0);

		}
	}
}


void TMFieldScene::UpdateGridDropList(int page)
{
	auto ListBox = (SListBox*)m_pControlContainer->FindControl(478472);
	auto GridDrop = (SGridControl*)m_pControlContainer->FindControl(478473);


	int selected = ListBox->m_nSelectedItem;
	int total = ListBox->m_nNumItem;

	if (selected < 0 || selected > total || !total) return;

	auto item = ListBox->m_pItemList[selected];

	if (!item) return;

	auto lstName = item->GetText();


	auto it = std::find_if(_HudControl.DropListEvent.Drop.begin(), _HudControl.DropListEvent.Drop.end(), [&lstName](stDropList const& c)
		{
			if (!strcmp(c.name, lstName))
			return true;

	return false;
		}
	);

	if (it == _HudControl.DropListEvent.Drop.end())
		return;

	if (page == 0)
	{
		int lb[] = { 478487, 478489, 478490 };
		char str[80];

		for (int i = 0; i < 3; i++)
		{
			memset(str, 0, sizeof(str));

			if (lb[i] == 478487)
				sprintf(str, "%s", lstName);
			else if (lb[i] == 478489)
				sprintf(str, " %d", it->gold);
			else if (lb[i] == 478490)
				sprintf(str, " %d", it->exp);

			auto _lb = (SText*)m_pControlContainer->FindControl(lb[i]);
			if (_lb)
				_lb->SetText(str, 0);
		}
	}

	//onde fica?


	if (strcmp(_HudControl.DropListEvent.DropSelected.Name, lstName))
	{
		strcpy(_HudControl.DropListEvent.DropSelected.Name, lstName);
		_HudControl.DropListEvent.DropSelected.LastSlot = 0;
		memset(&_HudControl.DropListEvent.DropSelected.Slot, 0, sizeof(_HudControl.DropListEvent.DropSelected.Slot));
	}


	GridDrop->m_eGridType = TMEGRIDTYPE::GRID_DEFAULT;

	//memset(GridDrop->m_pbFilled, 0, GridDrop->m_nColumnGridCount * sizeof(int) * GridDrop->m_nRowGridCount);
	//memset(GridDrop->m_pItemList, 0, sizeof(GridDrop->m_pItemList));
	//GridDrop->m_nNumItem = 0;
	//g_pCursor->m_pAttachedItem = 0;


	memset(GridDrop->m_pbFilled, 0, GridDrop->m_nColumnGridCount * sizeof(int) * GridDrop->m_nRowGridCount);
	for (int i = 0; i < GridDrop->m_nNumItem; ++i)
	{
		if (g_pCursor->m_pAttachedItem && g_pCursor->m_pAttachedItem == GridDrop->m_pItemList[i])
			g_pCursor->m_pAttachedItem = 0;

		memset(GridDrop->m_pItemList, 0, sizeof(GridDrop->m_pItemList));
	}

	GridDrop->m_nNumItem = 0;


	int start = page == 0 ? 0 : _HudControl.DropListEvent.DropSelected.LastSlot + 1;
	_HudControl.DropListEvent.DropPage = page;

	int column = 0;
	int row = 0;
	int slot = 0;

	GridDrop->m_eGridType = TMEGRIDTYPE::GRID_SKILLB;


	int g_pDropRate[64] =
	{
		900, 900, 900, 900, 900, 900, 900, 900, 4, 4, 4,  4, 900, 900, 900, 900, 20000, 20000, 20000, 20000,
		20000, 20000, 20000, 20000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000,
		2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 2000, 3000, 3000, 3000, 3000, 3000,
		3000, 3000, 3000, 1, 35, 500, 2500, 5000, 5000, 10000, 20000
	};


	for (int i = start; i < 64; i++)
	{
		if (slot == 35)
			return;

		if (it->carry[i].sIndex == 0)
			continue;


		auto ItemDrop = new SGridControlItem(0, &it->carry[i], 0.0f, 0.0f);

		GridDrop->AddItem(ItemDrop, column, row);

		ItemDrop->m_nHeight = 35;
		ItemDrop->m_nWidth = 35;
		

		_HudControl.DropListEvent.DropSelected.LastSlot = i;
		_HudControl.DropListEvent.DropSelected.Slot[slot] = i;


		slot++;
		column++;

		if (column == 5)
		{
			column = 0;
			row++;
		}
	}

	return;

	int end = 0;

	for (int i = start; i < end; i++)
	{
		if (it->carry[i].sIndex == 0)
		{
			slot++;
			continue;
		}


		auto ItemDrop = new SGridControlItem(0, &it->carry[i], 0.0f, 0.0f);


		GridDrop->AddItem(ItemDrop, column, row);

		ItemDrop->m_nHeight = 35;
		ItemDrop->m_nWidth = 35;

		slot++;
		column++;

		if (column == 5)
		{
			column = 0;
			row++;
		}
	}
}

int TMFieldScene::OnPacketDropList(MSG_DropList* pStd)
{
	_HudControl.DropListEvent.Drop.clear();

	for (int i = 0; i < pStd->amount; i++)
	{
		stDropList Temp;
		memcpy(&Temp, &pStd->Drop[i], sizeof(MSG_DropList::_Drop));
		_HudControl.DropListEvent.Drop.push_back(Temp);
	}

	DropListUpdate();
	return 1;
}