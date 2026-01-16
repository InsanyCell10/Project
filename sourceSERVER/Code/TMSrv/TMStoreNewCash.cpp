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

void TMFieldScene::BuyItemNewStore(int idwControlID)
{
	struct
	{
		MSG_STANDARD	Header;
		char			Cmd[16];
		char			Msg[100];
	}Packet;
	memset(&Packet, 0x0, sizeof(Packet));

	Packet.Header.Size = sizeof(Packet);
	Packet.Header.Type = 0x334;
	Packet.Header.ID = g_pObjectManager->m_dwCharID;

	strcpy(Packet.Cmd, "xLojaDonateX");
	strcpy(Packet.Msg, strfmt("%d %d %d",
		ControlLojaDonateInfor.Type,
		ControlLojaDonateInfor.Page,
		ControlLojaDonateInfor.Slot
	));

	SendOneMessage((char*)&Packet, sizeof(Packet));
}


void TMFieldScene::UpdateNewStore(int idwControlID)
{
	auto GuiAlvo = (SPanel*)m_pControlContainer->FindControl(3000011); //inicio da loja donate

	if (GuiAlvo == NULL || !GuiAlvo->m_bVisible)
		return;

	if (idwControlID == 3000060)
		GuiAlvo->m_bVisible = false;

#pragma region Type_Produt_Change
	if (idwControlID >= 3000064 && idwControlID <= 3000067)
	{
		ControlLojaDonateInfor.Type = idwControlID - 3000064;
		ControlLojaDonateInfor.Page = 0;

		for (int i = 0; i < 9; i++)
		{
			auto GuildSlotEmpty = (SGridControl*)m_pControlContainer->FindControl(3000012 + (i * 4));

			GuildSlotEmpty->Empty();

			auto LabelPrice = (SText*)m_pControlContainer->FindControl(3000013 + (i * 4));
			auto LabelEstoque = (SText*)m_pControlContainer->FindControl(3000014 + (i * 4));
			char str[80];

			sprintf(str, "");
			LabelPrice->SetText(str, 0);
			LabelEstoque->SetText(str, 0);
		}

		for (auto& i : ControlLojaDonate)
		{
			try
			{
				if (i.type != ControlLojaDonateInfor.Type || i.page != ControlLojaDonateInfor.Page)
					continue;

				if (i.item.sIndex == NULL)
					continue;

				int SlotGui = i.slot - 1;


				auto GuiItem = (SGridControl*)m_pControlContainer->FindControl(3000012 + (SlotGui * 4));

				GuiItem->Empty();

				auto LabelPrice = (SText*)m_pControlContainer->FindControl(3000013 + (SlotGui * 4));
				auto LabelEstoque = (SText*)m_pControlContainer->FindControl(3000014 + (SlotGui * 4));

				auto pREQItem = new STRUCT_ITEM;
				memset(pREQItem, 0, sizeof(STRUCT_ITEM));
				pREQItem->sIndex = i.item.sIndex;

				auto pItem = new SGridControlItem(0, pREQItem, 0.0f, 0.0f);
				GuiItem->AddItem(pItem, 0, 0);

				pItem->m_nHeight = 35;
				pItem->m_nWidth = 35;


				char str[80];
				char str1[80];

				sprintf(str, "%d", i.price);
				LabelPrice->SetText(str, 0);

				sprintf(str1, "Qtd: %d", i.stuck);
				LabelEstoque->SetText(str1, 0);
			}
			catch (...)
			{

			}

		}
	}
#pragma endregion
#pragma region Page_Produt_Change		
	if (idwControlID >= 3000061 && idwControlID <= 3000063)
	{
		ControlLojaDonateInfor.Page = idwControlID - 3000061;

		for (int i = 0; i < 9; i++)
		{
			auto GuildSlotEmpty = (SGridControl*)m_pControlContainer->FindControl(3000012 + (i * 4));

			GuildSlotEmpty->Empty();

			auto LabelPrice = (SText*)m_pControlContainer->FindControl(3000013 + (i * 4));
			auto LabelEstoque = (SText*)m_pControlContainer->FindControl(3000014 + (i * 4));
			char str[80];

			sprintf(str, "");
			LabelPrice->SetText(str, 0);
			LabelEstoque->SetText(str, 0);
		}

		for (auto& i : ControlLojaDonate)
		{
			try
			{
				if (i.type != ControlLojaDonateInfor.Type || i.page != ControlLojaDonateInfor.Page)
					continue;

				if (i.item.sIndex == NULL)
					continue;

				int SlotGui = i.slot - 1;

				auto GuiItem = (SGridControl*)m_pControlContainer->FindControl(3000012 + (SlotGui * 4));
				auto LabelPrice = (SText*)m_pControlContainer->FindControl(3000013 + (SlotGui * 4));
				auto LabelEstoque = (SText*)m_pControlContainer->FindControl(3000014 + (SlotGui * 4));


				auto pREQItem = new STRUCT_ITEM;
				memset(pREQItem, 0, sizeof(STRUCT_ITEM));
				pREQItem->sIndex = i.item.sIndex;

				auto pItem = new SGridControlItem(0, pREQItem, 0.0f, 0.0f);
				GuiItem->AddItem(pItem, 0, 0);


				pItem->m_nHeight = 35;
				pItem->m_nWidth = 35;


				char str[80];
				char str1[80]{};

				sprintf(str, "$: %d", i.price);
				LabelPrice->SetText(str, 0);

				sprintf(str, "Qtd: %d", i.stuck);
				LabelEstoque->SetText(str, 0);


			}
			catch (...)
			{

			}
		}
	}
#pragma endregion

#pragma region Button_Buy
	int Buttons[] =
	{
		3000015,
		3000019,
		3000023,
		3000027,
		3000031,
		3000035,
		3000039,
		3000043,
		3000047
	};

	for (int i = 0; i < sizeof(Buttons); i++)
	{
		/* Handle */
		if (Buttons[i] == idwControlID)
		{
			int ButtonIndex = ((idwControlID - 3000015) / 4) + 1;
			int GridIndex = idwControlID - 3;
			auto GridSlot = (SGridControl*)m_pControlContainer->FindControl(GridIndex);

			ControlLojaDonateInfor.Slot = ButtonIndex;

			auto Item = GridSlot->GetItem(0, 0);

			if (Item != NULL)
			{
				char msg[102] = { 0, };
				char msg2[102] = { 0, };

				/*sprintf_s(msg, 102, "Deseja adquirir o item %s", g_pItemList[Item->m_pItem->sIndex].Name);
				sprintf_s(msg2, 102, "Valor do cash será descontado.");

				m_pMessageBox->SetMessage(msg, 0x301, msg2);
				m_pMessageBox->SetVisible(1);*/


				auto panelbuy = (SPanel*)m_pControlContainer->FindControl(3000080);
				panelbuy->m_bVisible = true;

				auto labelbuyitem = (SText*)m_pControlContainer->FindControl(3000083);

				sprintf_s(msg, 102, "Buy item %s", g_pItemList[Item->m_pItem->sIndex].Name);
				labelbuyitem->SetText(msg, 0);

			}
			break;
		}
	}

	return;
}

int TMFieldScene::OnPacketNewCashRev(PacketRevDonate* P)
{
	for (auto& i : ControlLojaDonate)
	{
		if (i.type != P->type)
			continue;

		if (i.page != P->page)
			continue;

		if (i.slot != P->slot)
			continue;

		i.stuck = P->stuck;
		i.price = P->price;
		memcpy_s(&i.item, sizeof(STRUCT_ITEM), &P->item, sizeof(STRUCT_ITEM));
		break;
	}

	if (ControlLojaDonateInfor.Type == P->type)
		if (ControlLojaDonateInfor.Page == P->page)

		{
			int SlotGui = P->slot - 1;
			auto GuiItem = (SGridControl*)m_pControlContainer->FindControl(3000012 + (SlotGui * 4));
			auto LabelPrice = (SText*)m_pControlContainer->FindControl(3000013 + (SlotGui * 4));
			auto LabelEstoque = (SText*)m_pControlContainer->FindControl(3000014 + (SlotGui * 4));
			auto pREQItem = new STRUCT_ITEM;
			memset(pREQItem, 0, sizeof(STRUCT_ITEM));
			pREQItem->sIndex = P->item.sIndex;

			auto pItem = new SGridControlItem(0, pREQItem, 0.0f, 0.0f);
			GuiItem->AddItem(pItem, 0, 0);
			pItem->m_nHeight = 35; pItem->m_nWidth = 35;

			char str[80];
			char str1[80]{};

			sprintf(str, "$: %d", P->price);
			LabelPrice->SetText(str, 0);

			sprintf(str, "Qtd: %d", P->stuck);
			LabelEstoque->SetText(str, 0);


		}

	return 1;
}

int TMFieldScene::OnPacketNewBuyCash(MSG_STANDARD* pStd)
{
	struct
	{
		MSG_STANDARD	Header;
		char			Cmd[16];
		char			Msg[100];
	}Packet;
	memset(&Packet, 0x0, sizeof(Packet));

	Packet.Header.Size = sizeof(Packet);
	Packet.Header.Type = 0x334;
	Packet.Header.ID = g_pObjectManager->m_dwCharID;

	strcpy(Packet.Cmd, "xLojaDonateX");
	strcpy(Packet.Msg, strfmt("%d %d %d",
		ControlLojaDonateInfor.Type,
		ControlLojaDonateInfor.Page,
		ControlLojaDonateInfor.Slot
	));

	SendOneMessage((char*)&Packet, sizeof(Packet));
	return 1;
}

int TMFieldScene::OnPacketNewCashRev2(PacketRevDonate2* pStd)
{
	ControlLojaDonate.clear();

	for (int i = 0; i < pStd->quantidade; i++)
	{
		auto Temp = LojaDonate(
			pStd->Produts[i].type,
			pStd->Produts[i].page,
			pStd->Produts[i].item,
			pStd->Produts[i].price,
			pStd->Produts[i].stuck,
			pStd->Produts[i].slot
		);

		ControlLojaDonate.push_back(Temp);
	}

	return 1;
}