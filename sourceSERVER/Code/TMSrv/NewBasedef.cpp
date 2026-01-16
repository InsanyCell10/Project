#pragma once

#include "ProcessClientMessage.h"
#include <iostream>
#include <cstdlib>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <random>
#include <ctime>
#include "SendFunc.h"
#include "Functions.h"

int g_pMountBonus2[30][5] =
{
	// AttackAdd, MagicAdd, Evasion, Resistence, Speed

	{10, 1, 0, 0, 4},//Porco
	{10, 1, 0, 0, 4},//Javali
	{50, 1, 0, 0, 5},//Lobo
	{80, 15, 0, 0, 5},//Dragão menor
	{100, 20, 0, 0, 4},//Urso
	{150, 25, 0, 0, 5},//Dente de sabre
	{250, 50, 40, 0, 6},//Cavalo s/sela N
	{300, 60, 50, 0, 6},//Fantasma N
	{350, 65, 60, 0, 6},//Leve N
	{400, 70, 70, 0, 6},//Equip N
	{500, 85, 80, 0, 6},//Andaluz N
	{250, 50, 0, 16, 6},//Cavalo s/sela B
	{300, 60, 0, 20, 6},//Fantasma B
	{350, 65, 0, 24, 6},//Leve B
	{400, 70, 0, 28, 6},//Equip B
	{500, 80, 0, 32, 6},//Andaluz B
	{550, 85, 0, 0, 6},//Fenrir
	{600, 90, 0, 0, 6},//Dragao
	{550, 90, 0, 20, 6},//Fenrir das sombras
	{650, 100, 60, 28, 6},//Tigre de fogo
	{750, 110, 80, 32, 6},//Dragão vermelho
	{570, 90, 20, 16, 6},//Unicórnio
	{570, 90, 30, 8, 6},//Pegasus
	{570, 90, 40, 12, 6},//Unisus
	{590, 90, 30, 20, 6},//Grifo
	{615, 90, 40, 16, 6},//HipoGrifo
	{615, 90, 50, 16, 6},//Sangrento
	{620, 35, 60, 28, 6},//Svaldfire
	{250, 95, 60, 28, 6},//Sleipnir
	{150, 10, 0, 20, 6}//Pantera negra
};

int g_pMountTempBonus2[20][5] =
{
	// AttackAdd, MagicAdd, Evasion, Resistence, Speed

	{ 35, 7, 0, 0, 6 },//Shire 3D
	{ 350, 55, 10, 28, 6 },//Thoroughbred 3D
	{ 450, 55, 0, 0, 6 },//Klazedale 3D
	{ 35, 7, 0, 0, 6 },//Shire 15D
	{ 450, 72, 10, 28, 6 },//Thoroughbred 15D
	{ 450, 72, 0, 0, 6 },//Klazedale 15D
	{ 35, 7, 0, 0, 6 },//Shire 30D
	{ 450, 72, 10, 28, 6 },//Thoroughbred 30D
	{ 450, 72, 0, 0, 6 },//Klazedale 30D
	{ 325, 35, 16, 28, 6 },//Gulfaxi 30D
	{ 350, 45, 10, 4, 6 },//Tigre de Fogo
	{ 250, 25, 0, 31, 6 },//Dragão Vermelho
	{ 80, 15, 0, 31, 6 },//Dragão Menor
	{ 950, 145, 60, 20, 6 },//Dragão Akelo
	{ 950, 145, 60, 20, 6 },//Dragão Hekalo
};

void NewBaseDef(STRUCT_MOB& MOB, int conn) {

	if (conn < MAX_USER && pUser[conn].Mode == USER_PLAY) {
		//novos slots
		for (int i = 0; i < 2; i++) {
			int slot = 0;
			slot = pUser[conn].Slot;
			MOB.CurrentScore.Ac += BASE_GetItemAbility(&pUser[conn].Joias[slot][i], EF_AC);
			//MOB.Magic += BASE_GetItemAbility(&pUser[conn].Joias[slot][i], EF_MAGIC);
			MOB.CurrentScore.MaxHp += MOB.CurrentScore.MaxHp * BASE_GetItemAbility(&pUser[conn].Joias[slot][i], EF_HPADD) / 100;
			MOB.CurrentScore.MaxMp += MOB.CurrentScore.MaxMp * BASE_GetItemAbility(&pUser[conn].Joias[slot][i], EF_MPADD) / 100;
			MOB.CurrentScore.Damage += BASE_GetItemAbility(&pUser[conn].Joias[slot][i], EF_DAMAGE);

			MOB.CurrentScore.Ac += BASE_GetBonusItemAbility(&pUser[conn].Joias[slot][i], EF_AC);
			//MOB.Magic += BASE_GetBonusItemAbility(&pUser[conn].Joias[slot][i], EF_MAGIC);
			MOB.CurrentScore.MaxHp += MOB.CurrentScore.MaxHp * BASE_GetBonusItemAbility(&pUser[conn].Joias[slot][i], EF_HPADD) / 100;
			MOB.CurrentScore.MaxMp += MOB.CurrentScore.MaxMp * BASE_GetBonusItemAbility(&pUser[conn].Joias[slot][i], EF_MPADD) / 100;
			MOB.CurrentScore.Damage += BASE_GetBonusItemAbility(&pUser[conn].Joias[slot][i], EF_DAMAGE);
		}		
		//BALANCEAMENTO Skills
			//Huntress
		if (MOB.Class == 3) {
			int Evo = pMob[conn].extra.ClassMaster;

			// Sobrevivência
			if (MOB.LearnedSkill & 128)
			{
				if (Evo == MORTAL) {
					MOB.CurrentScore.Damage += 300;
					MOB.CurrentScore.Ac += 100;
					MOB.Critical += (MOB.Critical / 100) * 100; // 10 = 1%, 100 = 10% etc
					pMob[conn].Parry += (pMob[conn].Parry / 100) * 50; //Evasão 10 = 1%, 100 = 10% etc
				}
				if (Evo == ARCH) {
					MOB.CurrentScore.Damage += 600;
					MOB.CurrentScore.Ac += 200;
					MOB.Critical += (MOB.Critical / 100) * 100; // 10 = 1%, 100 = 10% etc
					pMob[conn].Parry += (pMob[conn].Parry / 100) * 50; //Evasão 10 = 1%, 100 = 10% etc
				}
				if (Evo >= CELESTIAL) {
					MOB.CurrentScore.Damage += 900;
					MOB.CurrentScore.Ac += 250;
					MOB.Critical += (MOB.Critical / 100) * 100; // 10 = 1%, 100 = 10% etc
					pMob[conn].Parry += (pMob[conn].Parry / 100) * 50; //Evasão 10 = 1%, 100 = 10% etc
				}
			}
			//Troca
			if (MOB.LearnedSkill & 32768) {
				int tpos = BASE_GetItemAbility(&MOB.Equip[6], EF_POS);

				if (tpos == 192) {
					if (Evo == MORTAL) {
						MOB.CurrentScore.Damage += 400;
						MOB.CurrentScore.Ac += 100;
						MOB.Critical -= (MOB.Critical / 100) * 10;
					}
					if (Evo == ARCH) {
						MOB.CurrentScore.Damage += 800;
						MOB.CurrentScore.Ac += 200;
						MOB.Critical -= (MOB.Critical / 100) * 10;
					}
					if (Evo >= CELESTIAL) {
						MOB.CurrentScore.Damage += 1200;
						MOB.CurrentScore.Ac += 250;
						MOB.Critical -= (MOB.Critical / 100) * 10;
					}
				}
			}
			//Captura
			if (MOB.LearnedSkill & 8388608)
			{
				int Type = BASE_GetItemAbility(&MOB.Equip[6], EF_WTYPE);
				if (Type == 41) {
					if (Evo == MORTAL) {
						MOB.CurrentScore.Ac += 200;
					}
					if (Evo == ARCH) {
						MOB.CurrentScore.Ac += 400;
					}
					if (Evo >= CELESTIAL) {
						MOB.CurrentScore.Ac += 600;
					}
				}
			}
		}
		//Foema
		if (MOB.Class == 1) {
			int Evo = pMob[conn].extra.ClassMaster;

			//Magia Branca
			if (MOB.LearnedSkill & 128)
			{
				if (Evo == MORTAL) {
					MOB.CurrentScore.MaxHp += 500;
					MOB.CurrentScore.Ac += 200;
				}
				if (Evo == ARCH) {
					MOB.CurrentScore.MaxHp += 1000;
					MOB.CurrentScore.Ac += 400;
				}
				if (Evo >= CELESTIAL) {
					MOB.CurrentScore.MaxHp += 1500;
					MOB.CurrentScore.Ac += 600;
				}
			}
			//Magia Negra
			if (MOB.LearnedSkill & 32768)
			{
				if (Evo == MORTAL) {
					MOB.Magic += 5;
				}
				if (Evo == ARCH) {
					MOB.Magic += 10;
				}
				if (Evo >= CELESTIAL) {
					MOB.Magic += 15;
				}
			}
			// Magia Especial
			if (MOB.LearnedSkill & 8388608)
			{
				int Type = BASE_GetItemAbility(&MOB.Equip[6], EF_WTYPE);

				if (Evo == MORTAL) {
					MOB.CurrentScore.Damage += 200;
					MOB.CurrentScore.Ac += 100;
				}
				if (Evo == ARCH) {
					MOB.CurrentScore.Damage += 400;
					MOB.CurrentScore.Ac += 200;
				}
				if (Evo >= CELESTIAL) {
					MOB.CurrentScore.Damage += 600;
					MOB.CurrentScore.Ac += 300;
				}
			}
		}
		//BeastMaster
		if (MOB.Class == 2) {
			int Evo = pMob[conn].extra.ClassMaster;

			// Elemental
			if (MOB.LearnedSkill & 128)
			{
				if (Evo == MORTAL) {
					//MOB.Magic += 5;
					MOB.CurrentScore.Ac += 50;
					MOB.Critical -= (MOB.Critical / 100) * 10;

				}
				if (Evo == ARCH) {
					//MOB.Magic += 10;
					MOB.CurrentScore.Ac += 100;
					MOB.Critical -= (MOB.Critical / 100) * 10;
				}
				if (Evo >= CELESTIAL) {
					//MOB.Magic += 15;
					MOB.CurrentScore.Ac += 150;
					MOB.Critical -= (MOB.Critical / 100) * 10;
				}
			}
			// Evocação
			if (MOB.LearnedSkill & 32768)
			{
				if (Evo == MORTAL) {
					MOB.CurrentScore.Damage += 200;
					MOB.CurrentScore.Ac += 100;
					MOB.Critical -= (MOB.Critical / 100) * 10;
				}
				if (Evo == ARCH) {
					MOB.CurrentScore.Damage += 400;
					MOB.CurrentScore.Ac += 200;
					MOB.Critical -= (MOB.Critical / 100) * 10;
				}
				if (Evo >= CELESTIAL) {
					MOB.CurrentScore.Damage += 600;
					MOB.CurrentScore.Ac += 300;
					MOB.Critical -= (MOB.Critical / 100) * 10;
				}
			}
			// Natureza
			if (MOB.LearnedSkill & 8388608)
			{
				if (Evo == MORTAL) {
					MOB.CurrentScore.MaxHp += 500;
					MOB.CurrentScore.Ac += 150;
					//MOB.Magic += 0;
					MOB.Critical -= (MOB.Critical / 100) * 10;
				}
				if (Evo == ARCH) {
					MOB.CurrentScore.MaxHp += 1000;
					MOB.CurrentScore.Ac += 300;
					MOB.Critical -= (MOB.Critical / 100) * 10;
					//MOB.Magic += 0;
				}
				if (Evo >= CELESTIAL) {
					MOB.CurrentScore.MaxHp += 1500;
					MOB.CurrentScore.Ac += 450;
					MOB.Critical -= (MOB.Critical / 100) * 10;
					//MOB.Magic += 0;
				}
			}
		}
		//Transknight
		if (MOB.Class == 0) {
			int Evo = pMob[conn].extra.ClassMaster;

			// Confiança
			if (MOB.LearnedSkill & 128)
			{
				if (Evo == MORTAL) {
					MOB.CurrentScore.MaxHp += 500;
					MOB.CurrentScore.Ac += 150;
					//MOB.Magic += 0;
				}
				if (Evo == ARCH) {
					MOB.CurrentScore.MaxHp += 1000;
					MOB.CurrentScore.Ac += 300;
					//MOB.Magic += 0;
				}
				if (Evo >= CELESTIAL) {
					MOB.CurrentScore.MaxHp += 1500;
					MOB.CurrentScore.Ac += 450;
					//MOB.Magic += 0;
				}
			}
			// Espada Mágica
			if (MOB.LearnedSkill & 8388608)
			{
				if (Evo == MORTAL) {
					MOB.CurrentScore.MaxHp += 500;
					MOB.CurrentScore.Ac += 150;
					//MOB.Magic += 0;
				}
				if (Evo == ARCH) {
					MOB.CurrentScore.MaxHp += 1000;
					MOB.CurrentScore.Ac += 300;
					//MOB.Magic += 0;
				}
				if (Evo >= CELESTIAL) {
					MOB.CurrentScore.MaxHp += 1500;
					MOB.CurrentScore.Ac += 450;
					//MOB.Magic += 0;
				}
			}
			// Trans
			if (MOB.LearnedSkill & 32768)
			{
				if (Evo == MORTAL) {
					MOB.CurrentScore.Damage += 200;
					MOB.CurrentScore.Ac += 100;
					MOB.Critical += (MOB.Critical / 100) * 30;
				}
				if (Evo == ARCH) {
					MOB.CurrentScore.Damage += 400;
					MOB.CurrentScore.Ac += 200;
					MOB.Critical += (MOB.Critical / 100) * 30;
				}
				if (Evo >= CELESTIAL) {
					MOB.CurrentScore.Damage += 600;
					MOB.CurrentScore.Ac += 300;
					MOB.Critical += (MOB.Critical / 100) * 30;
				}
			}
		}
	}
}

void BASE_GetCurrentScore(STRUCT_MOB& MOB, STRUCT_AFFECT* Affect, STRUCT_MOBEXTRA* extra, int* ExpBonus, int* ForceMobDamage, int isSummon, int* Accuracy, int* AbsHp, int* ForceDamage, int conn)
{
	MOB.Rsv = 0;
	int hp = MOB.CurrentScore.Hp;
	int mp = MOB.CurrentScore.Mp;
	bool congelado = false;
	MOB.CurrentScore = MOB.BaseScore;
	MOB.CurrentScore.Hp = hp;
	MOB.CurrentScore.Mp = mp;

	//int killer_pkpoint = GetPKPoint(&GetEmptyUser);

	int acadd = BASE_GetMobAbility(&MOB, EF_AC) + BASE_GetMobAbility(&MOB, EF_ACADD);

	MOB.CurrentScore.Ac += acadd;
	MOB.CurrentScore.Damage += BASE_GetMobAbility(&MOB, EF_DAMAGE);

	MOB.CurrentScore.MaxHp += BASE_GetMobAbility(&MOB, EF_HP);
	MOB.CurrentScore.MaxMp += BASE_GetMobAbility(&MOB, EF_MP);

	MOB.CurrentScore.Str += BASE_GetMobAbility(&MOB, EF_STR);
	MOB.CurrentScore.Int += BASE_GetMobAbility(&MOB, EF_INT);
	MOB.CurrentScore.Dex += BASE_GetMobAbility(&MOB, EF_DEX);
	MOB.CurrentScore.Con += BASE_GetMobAbility(&MOB, EF_CON);

	int isKibitaSoul = 0;

	if (extra->EMPTY[0] == 1)
	{
		MOB.CurrentScore.Str /= 2;
		MOB.CurrentScore.Dex /= 2;
		MOB.CurrentScore.Int /= 2;
		MOB.CurrentScore.Con /= 2;
	}

	else if (extra->EMPTY[1] == 1)
	{
		MOB.CurrentScore.Str /= 4;
		MOB.CurrentScore.Dex /= 4;
		MOB.CurrentScore.Int /= 4;
		MOB.CurrentScore.Con /= 4;
	}

	if (isSummon == 0)
	{
#pragma region Soul Hp/Mp add
		int bInt = MOB.CurrentScore.Int;
		int bCon = MOB.CurrentScore.Con;

		for (int i = 0; i < MAX_AFFECT; i++)
		{
			int Type = Affect[i].Type;

			if (Type == 29 && extra->ClassMaster != MORTAL && extra->ClassMaster != ARCH)//Soul
			{
				if (extra->Soul == SOUL_I)
				{
					MOB.CurrentScore.MaxMp += (int)(bInt * 2.20f);

					if (MOB.CurrentScore.MaxMp > MAX_MP)
						MOB.CurrentScore.MaxMp = MAX_MP;
				}

				if (extra->Soul == SOUL_C)
				{
					MOB.CurrentScore.MaxHp += (int)(bCon * 2.20f);

					if (MOB.CurrentScore.MaxHp > MAX_HP)
						MOB.CurrentScore.MaxHp = MAX_HP;
				}

				else if (extra->Soul == SOUL_FI)
				{
					MOB.CurrentScore.MaxMp += (int)(bInt * 1.40f);

					if (MOB.CurrentScore.MaxMp > MAX_MP)
						MOB.CurrentScore.MaxMp = MAX_MP;
				}

				else if (extra->Soul == SOUL_FC)
				{
					MOB.CurrentScore.MaxHp += (int)(bCon * 1.40f);

					if (MOB.CurrentScore.MaxHp > MAX_HP)
						MOB.CurrentScore.MaxHp = MAX_HP;
				}


				else if (extra->Soul == SOUL_IF)
				{
					MOB.CurrentScore.MaxMp += (int)(bInt * 1.80f);

					if (MOB.CurrentScore.MaxMp > MAX_MP)
						MOB.CurrentScore.MaxMp = MAX_MP;
				}

				else if (extra->Soul == SOUL_ID)
				{
					MOB.CurrentScore.MaxMp += (int)(bInt * 1.80f);

					if (MOB.CurrentScore.MaxMp > MAX_MP)
						MOB.CurrentScore.MaxMp = MAX_MP;
				}


				else if (extra->Soul == SOUL_IC)
				{
					MOB.CurrentScore.MaxMp += (int)(bInt * 1.80f);
					MOB.CurrentScore.MaxHp += (int)(bCon * 1.40f);

					if (MOB.CurrentScore.MaxHp > MAX_HP)
						MOB.CurrentScore.MaxHp = MAX_HP;

					if (MOB.CurrentScore.MaxMp > MAX_MP)
						MOB.CurrentScore.MaxMp = MAX_MP;
				}

				else if (extra->Soul == SOUL_DI)
				{
					MOB.CurrentScore.MaxMp += (int)(bInt * 1.40f);

					if (MOB.CurrentScore.MaxMp > MAX_MP)
						MOB.CurrentScore.MaxMp = MAX_MP;
				}

				else if (extra->Soul == SOUL_DC)
				{
					MOB.CurrentScore.MaxHp += (int)(bCon * 1.40f);

					if (MOB.CurrentScore.MaxHp > MAX_HP)
						MOB.CurrentScore.MaxHp = MAX_HP;
				}


				else if (extra->Soul == SOUL_CF)
				{
					MOB.CurrentScore.MaxHp += (int)(bCon * 1.80f);

					if (MOB.CurrentScore.MaxHp > MAX_HP)
						MOB.CurrentScore.MaxHp = MAX_HP;
				}


				else if (extra->Soul == SOUL_CI)
				{
					MOB.CurrentScore.MaxHp += (int)(bCon * 1.80f);
					MOB.CurrentScore.MaxMp += (int)(bInt * 1.40f);

					if (MOB.CurrentScore.MaxHp > MAX_HP)
						MOB.CurrentScore.MaxHp = MAX_HP;

					if (MOB.CurrentScore.MaxMp > MAX_MP)
						MOB.CurrentScore.MaxMp = MAX_MP;
				}

				else if (extra->Soul == SOUL_CD)
				{
					MOB.CurrentScore.MaxHp += (int)(bCon * 1.80f);

					if (MOB.CurrentScore.MaxHp > MAX_HP)
						MOB.CurrentScore.MaxHp = MAX_HP;
				}
			}

			else if (Type == 29 && extra->ClassMaster == MORTAL && MOB.CurrentScore.Level < 369)//Soul Kibita
				isKibitaSoul = 1;

			else if (Type == 29 && extra->ClassMaster == MORTAL)//Soul
			{
				if (extra->Soul == SOUL_I)
				{
					MOB.CurrentScore.MaxMp += (int)(bInt * 1.80f);

					if (MOB.CurrentScore.MaxMp > MAX_MP)
						MOB.CurrentScore.MaxMp = MAX_MP;
				}

				if (extra->Soul == SOUL_C)
				{
					MOB.CurrentScore.MaxHp += (int)(bCon * 1.80f);

					if (MOB.CurrentScore.MaxHp > MAX_HP)
						MOB.CurrentScore.MaxHp = MAX_HP;
				}

				else if (extra->Soul == SOUL_FI)
				{
					MOB.CurrentScore.MaxMp += (int)(bInt * 1.40f);

					if (MOB.CurrentScore.MaxMp > MAX_MP)
						MOB.CurrentScore.MaxMp = MAX_MP;
				}

				else if (extra->Soul == SOUL_FC)
				{
					MOB.CurrentScore.MaxHp += (int)(bCon * 1.40f);

					if (MOB.CurrentScore.MaxHp > MAX_HP)
						MOB.CurrentScore.MaxHp = MAX_HP;
				}


				else if (extra->Soul == SOUL_IF)
				{
					MOB.CurrentScore.MaxMp += (int)(bInt * 1.60f);

					if (MOB.CurrentScore.MaxMp > MAX_MP)
						MOB.CurrentScore.MaxMp = MAX_MP;
				}

				else if (extra->Soul == SOUL_ID)
				{
					MOB.CurrentScore.MaxMp += (int)(bInt * 1.60f);

					if (MOB.CurrentScore.MaxMp > MAX_MP)
						MOB.CurrentScore.MaxMp = MAX_MP;
				}


				else if (extra->Soul == SOUL_IC)
				{
					MOB.CurrentScore.MaxMp += (int)(bInt * 1.60f);
					MOB.CurrentScore.MaxHp += (int)(bCon * 1.40f);

					if (MOB.CurrentScore.MaxHp > MAX_HP)
						MOB.CurrentScore.MaxHp = MAX_HP;

					if (MOB.CurrentScore.MaxMp > MAX_MP)
						MOB.CurrentScore.MaxMp = MAX_MP;
				}

				else if (extra->Soul == SOUL_DI)
				{
					MOB.CurrentScore.MaxMp += (int)(bInt * 1.40f);

					if (MOB.CurrentScore.MaxMp > MAX_MP)
						MOB.CurrentScore.MaxMp = MAX_MP;
				}

				else if (extra->Soul == SOUL_DC)
				{
					MOB.CurrentScore.MaxHp += (int)(bCon * 1.40f);

					if (MOB.CurrentScore.MaxHp > MAX_HP)
						MOB.CurrentScore.MaxHp = MAX_HP;
				}


				else if (extra->Soul == SOUL_CF)
				{
					MOB.CurrentScore.MaxHp += (int)(bCon * 1.60f);

					if (MOB.CurrentScore.MaxHp > MAX_HP)
						MOB.CurrentScore.MaxHp = MAX_HP;
				}


				else if (extra->Soul == SOUL_CI)
				{
					MOB.CurrentScore.MaxHp += (int)(bCon * 1.60f);
					MOB.CurrentScore.MaxMp += (int)(bInt * 1.40f);

					if (MOB.CurrentScore.MaxHp > MAX_HP)
						MOB.CurrentScore.MaxHp = MAX_HP;

					if (MOB.CurrentScore.MaxMp > MAX_MP)
						MOB.CurrentScore.MaxMp = MAX_MP;
				}

				else if (extra->Soul == SOUL_CD)
				{
					MOB.CurrentScore.MaxHp += (int)(bCon * 1.60f);

					if (MOB.CurrentScore.MaxHp > MAX_HP)
						MOB.CurrentScore.MaxHp = MAX_HP;
				}
			}

			if (MOB.CurrentScore.MaxHp > MAX_HP)
				MOB.CurrentScore.MaxHp = MAX_HP;

			if (MOB.CurrentScore.MaxMp > MAX_MP)
				MOB.CurrentScore.MaxMp = MAX_MP;
		}
#pragma endregion
	}

	int special0 = MOB.CurrentScore.Special[0] + BASE_GetMobAbility(&MOB, EF_SPECIAL1);

	if (special0 > 320)
		special0 = 320;

	int special1 = MOB.CurrentScore.Special[1] + BASE_GetMobAbility(&MOB, EF_SPECIAL2) + BASE_GetMobAbility(&MOB, EF_SPECIALALL);

	if (special1 > 320)
		special1 = 320;

	int special2 = MOB.CurrentScore.Special[2] + BASE_GetMobAbility(&MOB, EF_SPECIAL3) + BASE_GetMobAbility(&MOB, EF_SPECIALALL);

	if (special2 > 320)
		special2 = 320;

	int special3 = MOB.CurrentScore.Special[3] + BASE_GetMobAbility(&MOB, EF_SPECIAL4) + BASE_GetMobAbility(&MOB, EF_SPECIALALL); //PONTOS DE SKILL LIMITE

	if (special3 > 320)
		special3 = 320;

	MOB.CurrentScore.Special[0] = special0;
	MOB.CurrentScore.Special[1] = special1;
	MOB.CurrentScore.Special[2] = special2;
	MOB.CurrentScore.Special[3] = special3;

	MOB.SaveMana = BASE_GetMobAbility(&MOB, EF_SAVEMANA);

	int magic = BASE_GetMobAbility(&MOB, EF_MAGIC) + BASE_GetMobAbility(&MOB, EF_MAGICADD);
	magic = (magic + 1) / 4;

	int Run = MOB.CurrentScore.AttackRun & 15;
	Run += BASE_GetMobAbility(&MOB, EF_RUNSPEED);

	int Att = MOB.BaseScore.AttackRun / 16 * 10;
	Att += BASE_GetMobAbility(&MOB, EF_ATTSPEED);

	if (Run > 6)
		Run = 6;

	int RegenHP = BASE_GetMobAbility(&MOB, EF_REGENHP);
	int RegenMP = BASE_GetMobAbility(&MOB, EF_REGENMP);

	int Critical = (BASE_GetMobAbility(&MOB, EF_CRITICAL) / 4);

	int face = MOB.Equip[0].sIndex / 10;

	if (face < 4)
	{
		MOB.Equip[0].stEffect[0].cEffect = 43;
		MOB.Equip[0].stEffect[0].cValue = 0;

		if (MOB.Clan == 7 || MOB.Clan == 8 || MOB.Clan == 9)
			MOB.Clan = 0;
	}

	int mantle = MOB.Equip[15].sIndex;

	if (MOB.Clan != 4 && (mantle == 543 || mantle == 545))
		MOB.Clan = 7;

	if (MOB.Clan != 4 && (mantle == 544 || mantle == 546))
		MOB.Clan = 8;

	if (MOB.Clan != 4 && (mantle == 734 || mantle == 736))
		MOB.Clan = 7;

	if (MOB.Clan != 4 && (mantle == 735 || mantle == 737))
		MOB.Clan = 8;

	if (MOB.Clan != 4 && (mantle == 3191 || mantle == 3194))
		MOB.Clan = 7;

	if (MOB.Clan != 4 && (mantle == 3192 || mantle == 3195))
		MOB.Clan = 8;

	if (MOB.Clan != 4 && (mantle == 3197 || mantle == 1767))
		MOB.Clan = 7;

	if (MOB.Clan != 4 && (mantle == 3198 || mantle == 1770))
		MOB.Clan = 8;


	if (MOB.Class == 0)
	{

		//Armadura Crítica
		if (MOB.LearnedSkill & 0x8000)
		{
			MOB.CurrentScore.Ac = (int)(MOB.CurrentScore.Ac * 1.2f);
			MOB.CurrentScore.Ac += 50;
			Critical += 24;
		}

		// Mestre das Armas
		if (extra->SecLearnedSkill & 0x20)
			MOB.Critical += 25;

		// Espelho Mágico
		if (extra->SecLearnedSkill & 0x100)
		{
			int calculo = (MOB.CurrentScore.Special[3]) / 10;

			int totalmp = ((MOB.CurrentScore.MaxMp / 100) * calculo) + MOB.CurrentScore.MaxMp;

			if (totalmp > MAX_MP)
				MOB.CurrentScore.MaxMp = MAX_MP;
			else
				MOB.CurrentScore.MaxMp = totalmp;
		}
	}

	if (MOB.Class == 2)
	{
		// Concha Resistente
		if (MOB.Equip[0].sIndex >= 20 && MOB.Equip[0].sIndex < 30 || MOB.Equip[0].sIndex == 32)
		{
			if (extra->SecLearnedSkill & 0x100)
				MOB.Critical += 6;
		}
	}

	if (MOB.Class == 3)
	{
		//Aggressividade
		if (MOB.LearnedSkill & 0x4)
		{
			int tpos = BASE_GetItemAbility(&MOB.Equip[6], EF_POS);

			if (tpos == 64)
			{
				int fightadd = special1 + 10;
				MOB.CurrentScore.Damage += fightadd;
			}
		}

		//Pericia do caçador (nova)
		if (MOB.LearnedSkill & 0x400) {
			int tpos = BASE_GetItemAbility(&MOB.Equip[6], EF_POS);

			if (tpos == 192)
				MOB.CurrentScore.Damage += (special2 / 2);
		}

		//Proteção das sombras
		if (MOB.LearnedSkill & 0x400000)
		{
			int Type = BASE_GetItemAbility(&MOB.Equip[6], EF_WTYPE);

			if (Type == 41) {
				int sombraadd = (special3 / 3) + 10;
				MOB.CurrentScore.Ac += sombraadd;
			}
		}
	}

	int HpAdd = BASE_GetMobAbility(&MOB, EF_HPADD) + BASE_GetMobAbility(&MOB, EF_HPADD2) + 100;

	long long curHP = MOB.CurrentScore.MaxHp;
	long long maxHP = curHP * HpAdd / 100;

	if (maxHP >= MAX_HP && conn < MAX_USER)
		MOB.CurrentScore.MaxHp = MAX_HP;

	else
		MOB.CurrentScore.MaxHp = (int)maxHP;

	int MpAdd = BASE_GetMobAbility(&MOB, EF_MPADD) + BASE_GetMobAbility(&MOB, EF_MPADD2) + 100;

	long long curMP = MOB.CurrentScore.MaxMp;
	long long maxMP = curMP * MpAdd / 100;

	if (maxMP > MAX_MP)
		MOB.CurrentScore.MaxMp = MAX_MP;

	else
		MOB.CurrentScore.MaxMp = (int)maxMP;

	if (isSummon == 0)
	{
		// Pergaminho de Transformação
		if ((MOB.Equip[0].sIndex == 316 || MOB.Equip[0].sIndex == 317 || MOB.Equip[0].sIndex == 297 ||
			MOB.Equip[0].sIndex == 202 || MOB.Equip[0].sIndex == 297 || MOB.Equip[0].sIndex == 209 ||
			MOB.Equip[0].sIndex == 212 || MOB.Equip[0].sIndex == 230 || MOB.Equip[0].sIndex == 228))
			MOB.Equip[0].sIndex = extra->ClassMaster == MORTAL ? extra->MortalFace : extra->MortalFace + 5 + MOB.Class;

		// Transformação BeastMaster
		if ((MOB.Equip[0].sIndex >= 20 && MOB.Equip[0].sIndex < 30 || MOB.Equip[0].sIndex == 32))
			MOB.Equip[0].sIndex = extra->ClassMaster == MORTAL ? extra->MortalFace : extra->MortalFace + 5 + MOB.Class;
	}

	int AttackSpeedBonus = 0;
	int RunSpeedBonus = 0;
	int DAMAGEMULTI = 100;

	int Sagrado = MOB.Resist[0];
	int Trovao = MOB.Resist[1];
	int Fogo = MOB.Resist[2];
	int Gelo = MOB.Resist[3];

#pragma region Buff Loop //Adicionar Flags buffs aqui
	for (int i = 0; i < MAX_AFFECT; i++)
	{
		if (Affect == 0)
			continue;

		int Type = Affect[i].Type;

		if (Type == 0)
			continue;

		int Value = Affect[i].Value;
		int Level = Affect[i].Level;

#pragma region Buffs
		if (Type == 1) // Lentidão (?)
		{
			Run -= Value;

			int tmp = 30;
			congelado = true;
			Att -= tmp;

			if (MOB.Equip[0].sIndex > 50)
			{
				int tempint = MOB.CurrentScore.Int;
				tempint -= tmp + 10;
				MOB.CurrentScore.Int = tempint;
				congelado = true;
			}
		}
		if (!Type == 1)// nao esta buffado letidao.
		{
			congelado = false;
		}
		else if (Type == 2)
		{
			Run += Value;

			MOB.Rsv |= RSV_HASTE;
		}
		else if (Type == 3)
		{
			int val1 = 0;
			int tval = Value;

			if (MOB.Equip[0].sIndex < 50)
				tval /= 2;

			Sagrado -= tval;
			Fogo -= tval;
			Trovao -= tval;
			Gelo -= tval;
		}
		else if (Type == 4)
		{
			DAMAGEMULTI += 4;
			MOB.CurrentScore.Damage += 30;
			magic += 5;
		}
		else if (Type == 5)
		{
			float fValue = (100 - Value) / 100.0f;
			MOB.CurrentScore.Dex = (short)(MOB.CurrentScore.Dex * fValue);
		}
		else if (Type == 6)
		{
			float fValue = (Value + 100) / 100.0f;
			MOB.CurrentScore.Dex = (short)(MOB.CurrentScore.Dex * fValue);
		}
		else if (Type == 7)
		{

			int tmp = Level / 10 + 10;
			Att -= tmp;

			if (MOB.Equip[0].sIndex > 50)
			{
				int tempint = MOB.CurrentScore.Int;
				tempint -= (tmp + 10);
				MOB.CurrentScore.Int = tempint;
			}
		}

		else if (Type == 8)
		{
			//Resistencia
			if ((Level & (1 << 1)) != 0)
			{
				Sagrado += 25;
				Fogo += 25;
				Trovao += 25;
				Gelo += 25;
			}

			//Abs
			if ((Level & (1 << 3)) != 0)
				*AbsHp += 20;

			//+HP DEF
			if ((Level & (1 << 4)) != 0)
			{
				int totalhp = ((MOB.CurrentScore.MaxHp / 100) * 10) + MOB.CurrentScore.MaxHp;

				if (totalhp >= MAX_HP)
					MOB.CurrentScore.MaxHp = MAX_HP;
				else
					MOB.CurrentScore.MaxHp = totalhp;

				int totalac = ((MOB.CurrentScore.Ac / 100) * 10) + MOB.CurrentScore.Ac;

				MOB.CurrentScore.Ac = totalac;
			}

			//+HP ATK
			if ((Level & (1 << 5)) != 0)
			{
				int totalhp = ((MOB.CurrentScore.MaxHp / 100) * 10) + MOB.CurrentScore.MaxHp;

				if (totalhp >= MAX_HP)
					MOB.CurrentScore.MaxHp = MAX_HP;
				else
					MOB.CurrentScore.MaxHp = totalhp;

				int totaldam = ((MOB.CurrentScore.Damage / 100) * 10) + MOB.CurrentScore.Damage;

				MOB.CurrentScore.Damage = totaldam;
			}

			//Precisão
			if ((Level & (1 << 6)) != 0)
				*Accuracy += 50;

			//JOIA DA MAGIA
			//MP = HP
			if ((Level & (1 << 7)) != 0)    //MAX HP
			{
				int mana = ((MOB.CurrentScore.MaxMp + 1) / 2);
				int hp = ((MOB.CurrentScore.MaxMp + 1) / 2);

				MOB.CurrentScore.MaxHp += hp;
				MOB.CurrentScore.MaxMp -= mana;

				if (conn < MAX_USER) {
					if (MOB.CurrentScore.MaxHp >= 100000)
						MOB.CurrentScore.MaxHp = 100000;
				}
			}
		}

		else if (Type == 9)
		{
			int add = Level * 5 / 20 + Value;
			add = add * 3 / 2;

			DAMAGEMULTI += 5;

			if (MOB.Class == 1)
			{
				if (MOB.LearnedSkill & 0x80000)
				{
					add *= 3;
					DAMAGEMULTI += 10;
				}
			}

			MOB.CurrentScore.Damage += add;
		}
		else if (Type == 10)
		{
			int sub = Level / 5 + Value;

			MOB.CurrentScore.Damage -= sub;
		}
		else if (Type == 11)
		{
			int add = Level / 3 + Value;

			MOB.CurrentScore.Ac += add;
		}
		else if (Type == 12)
		{
			float fvalue = (100 - Value) / 100.0f;

			MOB.CurrentScore.Ac = (int)(MOB.CurrentScore.Ac * fvalue);
		}
		else if (Type == 13)
		{
			int tv = Level / 10 + Value;

			DAMAGEMULTI += tv;

			tv = MOB.CurrentScore.Ac;
			tv = tv * 9 / 10;

			MOB.CurrentScore.Ac = tv;
		}
		else if (Type == 14) //samaritano 
		{
			int value = Level * 3 / 4 + Value;

			if (extra->ClassMaster != ARCH && extra->ClassMaster != MORTAL)
				value *= 3;

			MOB.CurrentScore.MaxHp += value * 8;

			int tv = MOB.CurrentScore.Con + value;

			MOB.CurrentScore.Con = tv;
		}
		if (Type == 15) // Toque de Athena
		{
			int value = Level / 10 + Value;

			int tv = MOB.CurrentScore.Special[0] + value;

			if (tv > 320)
				tv = 320;

			MOB.CurrentScore.Special[0] = tv;

			tv = MOB.CurrentScore.Special[1] + value;

			if ((1 << 0) & extra->SecLearnedSkill)
			{
				if (tv > 320)
					tv = 320;
			}
			else
				if (tv > 320)
					tv = 320;

			MOB.CurrentScore.Special[1] = tv;

			tv = MOB.CurrentScore.Special[2] + value;

			if ((1 << 4) & extra->SecLearnedSkill)
			{
				if (tv > 320)
					tv = 320;
			}
			else
				if (tv > 320)
					tv = 320;

			MOB.CurrentScore.Special[2] = tv;

			tv = MOB.CurrentScore.Special[3] + value;

			if ((1 << 8) & extra->SecLearnedSkill)
			{
				if (tv > 320)
					tv = 320;
			}
			else
				if (tv > 320)
					tv = 320;

			MOB.CurrentScore.Special[3] = tv;
		}

		// Transformações
		else if (Affect[i].Type == 16)
		{
			int value = Affect[i].Value - 1;
			if (Affect[i].Time < 3)
				Affect[i].Time = 30; // tempo?

			if (value < 0 || value >= 5 || MOB.Class != 2)
				continue;

			auto& traje = MOB.Equip[12];

			int TransFace = value == 4 ? 32 : value + 22;

			int sanc = (special3 + (extra->ClassMaster != ARCH && extra->ClassMaster != MORTAL ? MOB.CurrentScore.Level + MAX_LEVEL : MOB.CurrentScore.Level) * 2) / 3;
			sanc = (sanc - pTransBonus[value].Unk17) / 12;

			if (sanc <= 0)
				sanc = 0;

			if (sanc > 9)
				sanc = 9;

			if (traje.sIndex < 4150 || traje.sIndex > 4467) {

				MOB.Equip[0].sIndex = TransFace;

				MOB.Equip[0].stEffect[0].cEffect = EF_SANC;
				MOB.Equip[0].stEffect[0].cValue = sanc;
			}
			if (TransFace == 24)
			{
				MOB.Equip[0].sIndex = TransFace;

				MOB.Equip[0].stEffect[0].cEffect = EF_SANC;
				MOB.Equip[0].stEffect[0].cValue = sanc;
			}

			int DamAdd = 0;
			int HpAdd = 0;
			int AcAdd = 0;
			int AttAdd = 0;
			int IsWolf = MOB.LearnedSkill & 0x20000;
			int IsBear = MOB.LearnedSkill & 0x80000;
			int IsAsta = MOB.LearnedSkill & 0x200000;
			int RegAdd = 0;

			////MinDam, MaxDam, MinAc, MaxAc, MinHp, MaxHp, RunSpeed, UNK, AttackSpeed
			//{ 110, 130, 95, 105, 95, 105, 1, 0, 20, 0, 100, 100, 100, 100, 100, 100, 15 }, //lobo
			//{ 80, 100, 100, 110, 110, 140, 0, 0, 0, 0, 100, 100, 100, 100, 100, 100, 60 }, //urso
			//{ 100, 120, 105, 115, 100, 120, 1, 0, 20, 0, 100, 100, 100, 100, 100, 100, 115 }, //astaroth
			//{ 90, 110, 110, 125, 105, 110, 0, 0, 20, 0, 100, 100, 100, 100, 100, 100, 155 }, //tita
			//{ 105, 120, 110, 120, 105, 115, 3, 0, 20, 0, 100, 100, 100, 100, 100, 100, 155 } //eden

			int Metamorfose = 0;

			if ((MOB.LearnedSkill & 2097152) != 0)
				Metamorfose = 1;

			if (TransFace == 22 && IsWolf != 0)
			{
				if (Metamorfose) {
					DamAdd = 25;
					//Critical += 11;
				}
				else {
					DamAdd = 20;
					//Critical += 7;
				}
			}
			else if (TransFace == 23 && IsBear != 0)
			{
				if (Metamorfose) {
					HpAdd = 35;
					RegAdd += 20;
					AttAdd += 20;
				}
				else {
					HpAdd = 25;
					RegAdd += 15;
					AttAdd += 15;
				}
			}
			else if (TransFace == 24 && IsAsta != 0)
			{
				if (Metamorfose) {
					DamAdd = 30;
					AcAdd = 3;
					HpAdd = 5;
					RegAdd += 20;
					AttAdd += 15;
				}
				else {
					DamAdd = 25;
					AcAdd = 1;
					HpAdd = 2;
					RegAdd += 15;
					AttAdd += 10;
				}
			}
			else if (TransFace == 25)
			{
				if (Metamorfose) {
					AcAdd = 10;
				}
				else {
					AcAdd = 7;
				}
			}
			else if (TransFace == 32)
			{
				if (Metamorfose) {
					DamAdd = 35;
					HpAdd = 30;
					RegAdd += 5;
					AttAdd += 17;
					//Critical += 5;
					AcAdd = 5;
				}
				else {
					DamAdd = 30;
					HpAdd = 20;
					RegAdd += 3;
					AttAdd += 12;
					//Critical += 3;
					AcAdd = 2;
				}
			}

			int min = DamAdd + pTransBonus[value].Unk;
			int max = DamAdd + pTransBonus[value].Unk2;
			int delta = max - min;
			int multi = delta * Affect[i].Level / 200 + min;
			int tv = MOB.CurrentScore.Damage;

			if (MOB.Equip[0].sIndex == 22)
				tv += 10;

			MOB.CurrentScore.Damage = tv;

			DAMAGEMULTI = DAMAGEMULTI + multi - 100;

			min = AcAdd + pTransBonus[value].Unk3;
			max = AcAdd + pTransBonus[value].Unk4;
			delta = max - min;
			multi = delta * Affect[i].Level / 200 + min;
			tv = MOB.CurrentScore.Ac;
			tv = tv * multi / 100;

			if (MOB.Equip[0].sIndex == 22)
				tv += 5;

			MOB.CurrentScore.Ac = tv;

			min = HpAdd + pTransBonus[value].Unk5;
			max = HpAdd + pTransBonus[value].Unk6;
			delta = max - min;
			multi = delta * Affect[i].Level / 200 + min;
			tv = MOB.CurrentScore.MaxHp;
			tv = tv * multi / 100;
			MOB.CurrentScore.MaxHp = tv;

			Sagrado += RegAdd;
			Fogo += RegAdd;
			Trovao += RegAdd;
			Gelo += RegAdd;

			AttackSpeedBonus = pTransBonus[value].Unk9 + AttAdd;
			RunSpeedBonus = pTransBonus[value].Unk7;
		}
		else if (Type == 19)
			MOB.Rsv |= RSV_BLOCK;

		else if (Type == 21)
		{
			int add = Level / 3 + 10;

			MOB.CurrentScore.Ac -= add;

			int tv = Level / 12 + Value;

			DAMAGEMULTI += tv;
		}
		else if (Type == 24)
		{
			int add = MOB.CurrentScore.Ac / 4 + Value;

			MOB.CurrentScore.Ac += add;
		}
		// Proteção Elemental
		else if (Type == 25)
		{
			//int add = (Value + Level / 4) / 10;
			int addac = (MOB.CurrentScore.Special[1] + 1) / 3;

			//if (Level >= 255)
			//	add += 0;

			MOB.CurrentScore.Ac += addac;

			//Fogo += add;
			//Trovao += add;
			//Gelo += add;
			//Sagrado += add;
		}
#pragma endregion
		else if (Type == 26)
			MOB.Rsv |= RSV_PARRY;
		else if (Type == 27 && BASE_GetItemAbility(&MOB.Equip[6], EF_WTYPE) == 101)
			MOB.Rsv |= RSV_FROST;
		/*else if (Affect[i].Type == 27 && BASE_GetItemAbility(&MOB.Equip[6], EF_WTYPE) == 101)
		MOB.Rsv |= RSV_FROST;*/
		else if (Type == 28)
			MOB.Rsv |= RSV_HIDE;

		else if (Type == 36 && BASE_GetItemAbility(&MOB.Equip[6], EF_WTYPE) == 41)
			MOB.Rsv |= RSV_DRAIN;

		//cancelamento tempo
		else if (Type == 32) {
			if (Affect[i].Time > 2)
				Affect[i].Time = 2;
		}

		else if (Type == 29 && extra->ClassMaster != MORTAL)//Soul distribuição de pontos
		{
			if (extra->Soul == SOUL_F)
				MOB.CurrentScore.Str = (int)(MOB.CurrentScore.Str * 2.2f);

			else if (extra->Soul == SOUL_I)
				MOB.CurrentScore.Int = (int)(MOB.CurrentScore.Int * 2.2f);

			else if (extra->Soul == SOUL_D)
				MOB.CurrentScore.Dex = (int)(MOB.CurrentScore.Dex * 2.2f);

			else if (extra->Soul == SOUL_C)
				MOB.CurrentScore.Con = (int)(MOB.CurrentScore.Con * 2.2f);

			else if (extra->Soul == SOUL_FI)
			{
				MOB.CurrentScore.Str = (int)(MOB.CurrentScore.Str * 1.80f);
				MOB.CurrentScore.Int = (int)(MOB.CurrentScore.Int * 1.40f);
			}

			else if (extra->Soul == SOUL_FD)
			{
				MOB.CurrentScore.Str = (int)(MOB.CurrentScore.Str * 1.80f);
				MOB.CurrentScore.Dex = (int)(MOB.CurrentScore.Dex * 1.40f);
			}

			else if (extra->Soul == SOUL_FC)
			{
				MOB.CurrentScore.Str = (int)(MOB.CurrentScore.Str * 1.80f);
				MOB.CurrentScore.Con = (int)(MOB.CurrentScore.Con * 1.40f);
			}

			else if (extra->Soul == SOUL_IF)
			{
				MOB.CurrentScore.Int = (int)(MOB.CurrentScore.Int * 1.80f);
				MOB.CurrentScore.Str = (int)(MOB.CurrentScore.Str * 1.40f);
			}

			else if (extra->Soul == SOUL_ID)
			{
				MOB.CurrentScore.Int = (int)(MOB.CurrentScore.Int * 1.80f);
				MOB.CurrentScore.Dex = (int)(MOB.CurrentScore.Dex * 1.40f);
			}

			else if (extra->Soul == SOUL_IC)
			{
				MOB.CurrentScore.Int = (int)(MOB.CurrentScore.Int * 1.80f);
				MOB.CurrentScore.Con = (int)(MOB.CurrentScore.Con * 1.40f);
			}

			else if (extra->Soul == SOUL_DF)
			{
				MOB.CurrentScore.Dex = (int)(MOB.CurrentScore.Dex * 1.80f);
				MOB.CurrentScore.Str = (int)(MOB.CurrentScore.Str * 1.40f);
			}

			else if (extra->Soul == SOUL_DI)
			{
				MOB.CurrentScore.Dex = (int)(MOB.CurrentScore.Dex * 1.80f);
				MOB.CurrentScore.Int = (int)(MOB.CurrentScore.Int * 1.40f);
			}

			else if (extra->Soul == SOUL_DC)
			{
				MOB.CurrentScore.Dex = (int)(MOB.CurrentScore.Dex * 1.80f);
				MOB.CurrentScore.Con = (int)(MOB.CurrentScore.Con * 1.40f);
			}

			else if (extra->Soul == SOUL_CF)
			{
				MOB.CurrentScore.Con = (int)(MOB.CurrentScore.Con * 1.80f);
				MOB.CurrentScore.Str = (int)(MOB.CurrentScore.Str * 1.40f);
			}

			else if (extra->Soul == SOUL_CI)
			{
				MOB.CurrentScore.Con = (int)(MOB.CurrentScore.Con * 1.80f);
				MOB.CurrentScore.Int = (int)(MOB.CurrentScore.Int * 1.40f);
			}

			else if (extra->Soul == SOUL_CD)
			{
				MOB.CurrentScore.Con = (int)(MOB.CurrentScore.Con * 1.80f);
				MOB.CurrentScore.Dex = (int)(MOB.CurrentScore.Dex * 1.40f);
			}
		}

		else if (Type == 29 && extra->ClassMaster == MORTAL)//Soul
		{
			if (extra->Soul == SOUL_F)
				MOB.CurrentScore.Str = (int)(MOB.CurrentScore.Str * 1.8f);

			else if (extra->Soul == SOUL_I)
				MOB.CurrentScore.Int = (int)(MOB.CurrentScore.Int * 1.8f);

			else if (extra->Soul == SOUL_D)
				MOB.CurrentScore.Dex = (int)(MOB.CurrentScore.Dex * 1.8f);

			else if (extra->Soul == SOUL_C)
				MOB.CurrentScore.Con = (int)(MOB.CurrentScore.Con * 1.8f);

			else if (extra->Soul == SOUL_FI)
			{
				MOB.CurrentScore.Str = (int)(MOB.CurrentScore.Str * 1.60f);
				MOB.CurrentScore.Int = (int)(MOB.CurrentScore.Int * 1.40f);
			}

			else if (extra->Soul == SOUL_FD)
			{
				MOB.CurrentScore.Str = (int)(MOB.CurrentScore.Str * 1.60f);
				MOB.CurrentScore.Dex = (int)(MOB.CurrentScore.Dex * 1.40f);
			}

			else if (extra->Soul == SOUL_FC)
			{
				MOB.CurrentScore.Str = (int)(MOB.CurrentScore.Str * 1.60f);
				MOB.CurrentScore.Con = (int)(MOB.CurrentScore.Con * 1.40f);
			}

			else if (extra->Soul == SOUL_IF)
			{
				MOB.CurrentScore.Int = (int)(MOB.CurrentScore.Int * 1.60f);
				MOB.CurrentScore.Str = (int)(MOB.CurrentScore.Str * 1.40f);
			}

			else if (extra->Soul == SOUL_ID)
			{
				MOB.CurrentScore.Int = (int)(MOB.CurrentScore.Int * 1.60f);
				MOB.CurrentScore.Dex = (int)(MOB.CurrentScore.Dex * 1.40f);
			}

			else if (extra->Soul == SOUL_IC)
			{
				MOB.CurrentScore.Int = (int)(MOB.CurrentScore.Int * 1.60f);
				MOB.CurrentScore.Con = (int)(MOB.CurrentScore.Con * 1.40f);
			}

			else if (extra->Soul == SOUL_DF)
			{
				MOB.CurrentScore.Dex = (int)(MOB.CurrentScore.Dex * 1.60f);
				MOB.CurrentScore.Str = (int)(MOB.CurrentScore.Str * 1.40f);
			}

			else if (extra->Soul == SOUL_DI)
			{
				MOB.CurrentScore.Dex = (int)(MOB.CurrentScore.Dex * 1.60f);
				MOB.CurrentScore.Int = (int)(MOB.CurrentScore.Int * 1.40f);
			}

			else if (extra->Soul == SOUL_DC)
			{
				MOB.CurrentScore.Dex = (int)(MOB.CurrentScore.Dex * 1.60f);
				MOB.CurrentScore.Con = (int)(MOB.CurrentScore.Con * 1.40f);
			}

			else if (extra->Soul == SOUL_CF)
			{
				MOB.CurrentScore.Con = (int)(MOB.CurrentScore.Con * 1.60f);
				MOB.CurrentScore.Str = (int)(MOB.CurrentScore.Str * 1.40f);
			}

			else if (extra->Soul == SOUL_CI)
			{
				MOB.CurrentScore.Con = (int)(MOB.CurrentScore.Con * 1.60f);
				MOB.CurrentScore.Int = (int)(MOB.CurrentScore.Int * 1.40f);
			}

			else if (extra->Soul == SOUL_CD)
			{
				MOB.CurrentScore.Con = (int)(MOB.CurrentScore.Con * 1.60f);
				MOB.CurrentScore.Dex = (int)(MOB.CurrentScore.Dex * 1.40f);
			}
		}

		else if (Type == 30)
			*ForceMobDamage += 2000;

		else if (Type == 33)//Transformacoes
		{
			switch (Value)
			{
			case 1: // Javali
				MOB.Equip[0].sIndex = 316;
				break;

			case 2: // Lobo
				MOB.Equip[0].sIndex = 317;
				break;

			case 3: // Golem
				MOB.Equip[0].sIndex = 297;
				break;

			case 4: // Grem
				MOB.Equip[0].sIndex = 202;
				break;

			case 5: // OrcA
				MOB.Equip[0].sIndex = 209;
				break;

			case 6: // Troll
				MOB.Equip[0].sIndex = 212;
				break;

			case 7: // Carbun
				MOB.Equip[0].sIndex = 230;
				break;

			case 8: // Golem
				MOB.Equip[0].sIndex = 228;
				break;
			}
		}

		// Poção Divina
		else if (Affect[i].Type == 34)
		{
			int HP = MOB.CurrentScore.MaxHp * 15 / 100;
			int MP = MOB.CurrentScore.MaxMp * 15 / 100;
			int Dano = MOB.CurrentScore.Damage * 15 / 100;
			int Magia = MOB.Magic * 15 / 10;
			//*ExpBonus += 100;
			//*ForceMobDamage += 2000;

			if (HP >= MAX_HP)
				MOB.CurrentScore.MaxHp = MAX_HP;
			else
				MOB.CurrentScore.MaxHp += HP;

			if (MP >= MAX_MP)
				MOB.CurrentScore.MaxMp = MAX_MP;
			else
				MOB.CurrentScore.MaxMp += MP;

			int totaldn = ((MOB.CurrentScore.Damage * 32) / 100) + MOB.CurrentScore.Damage;

			if (totaldn >= MAX_DAMAGE)
				MOB.CurrentScore.Damage = MAX_DAMAGE;
			else
				MOB.CurrentScore.Damage = totaldn;

			int totalmg = ((magic * 21) / 100); // *10/100

			if (totalmg >= MAX_DAMAGE_MG)
				MOB.Magic = MAX_DAMAGE_MG;

			else
				magic += totalmg;
		}

		else if (Type == 35)//Vigor
		{
			int totalhp = ((MOB.CurrentScore.MaxHp / 100) * 10) + MOB.CurrentScore.MaxHp;

			if (totalhp >= MAX_HP)
				MOB.CurrentScore.MaxHp = MAX_HP;
			else
				MOB.CurrentScore.MaxHp = totalhp;

			int totalmp = ((MOB.CurrentScore.MaxMp / 100) * 10) + MOB.CurrentScore.MaxMp;

			if (totalmp > MAX_MP)
				MOB.CurrentScore.MaxMp = MAX_MP;
			else
				MOB.CurrentScore.MaxMp = totalmp;
		}
		//ligação espectral (nova)
		else if (Type == 37) {
			int tpos = BASE_GetItemAbility(&MOB.Equip[6], EF_POS);
			int Type = BASE_GetItemAbility(&MOB.Equip[6], EF_WTYPE);

			if (tpos == 64 && Type == 101)
				MOB.CurrentScore.Damage += (special2 / 2);
		}

		else if (Type == HT_ESCUDO_DOURADO)
		{
			int incDefense = (Level >> 1) + Value;
			MOB.CurrentScore.Ac = MOB.CurrentScore.Ac + incDefense;
		}

		else if (Type == 38)
		{
			int mana = MOB.CurrentScore.MaxMp / 2;

			MOB.CurrentScore.MaxHp += mana;
			MOB.CurrentScore.MaxMp -= mana;
		}

		else if (Type == 39)
			*ExpBonus += 100;
	}
	//Visão do Caçador
	if (MOB.LearnedSkill & 0x40000)
	{
		int criticaladd = ((special3 + 1) / 10) + (MOB.CurrentScore.Dex / 75);

		if (criticaladd < 4)
			criticaladd = 4;

		Critical += criticaladd;
	}
#pragma endregion
	/*#pragma region Loop affect2
		for (int i = 0; i < MAX_AFFECT; i++)
		{
			if (Affect == 0)
				continue;

			int Type = Affect[i].Type;

			if (Type == 0)
				continue;

			int Value = Affect[i].Value;
			int Level = Affect[i].Level;

			if (Type == 8)
			{
				//Resistencia
				if ((Level & (1 << 1)) != 0)
				{
					Sagrado += 25;
					Fogo += 25;
					Trovao += 25;
					Gelo += 25;
				}

				//Abs
				if ((Level & (1 << 3)) != 0)
					*AbsHp += 20;

				//+HP DEF
				if ((Level & (1 << 4)) != 0)
				{
					int totalhp = ((MOB.CurrentScore.MaxHp / 100) * 10) + MOB.CurrentScore.MaxHp;

					if (totalhp >= MAX_HP)
						MOB.CurrentScore.MaxHp = MAX_HP;
					else
						MOB.CurrentScore.MaxHp = totalhp;

					int totalac = ((MOB.CurrentScore.Ac / 100) * 10) + MOB.CurrentScore.Ac;

					MOB.CurrentScore.Ac = totalac;
				}

				//+HP ATK
				if ((Level & (1 << 5)) != 0)
				{
					int totalhp = ((MOB.CurrentScore.MaxHp / 100) * 10) + MOB.CurrentScore.MaxHp;

					if (totalhp >= MAX_HP)
						MOB.CurrentScore.MaxHp = MAX_HP;
					else
						MOB.CurrentScore.MaxHp = totalhp;

					int totaldam = ((MOB.CurrentScore.Damage / 100) * 10) + MOB.CurrentScore.Damage;

					MOB.CurrentScore.Damage = totaldam;
				}

				//Precisão
				if ((Level & (1 << 6)) != 0)
					*Accuracy += 50;

				//MP = HP
				if ((Level & (1 << 7)) != 0)
				{
					int mana = ((MOB.CurrentScore.MaxMp + 1) / 2);

					MOB.CurrentScore.MaxHp += mana;
					MOB.CurrentScore.MaxMp -= mana;

					if (MOB.CurrentScore.MaxHp >= 100000)
						MOB.CurrentScore.MaxHp = 100000;
				}
			}
			else if (Type == 34)//Divina
			{
				int totalhp = ((MOB.CurrentScore.MaxHp / 100) * 20) + MOB.CurrentScore.MaxHp;

				if (totalhp > MAX_HP)
					MOB.CurrentScore.MaxHp = MAX_HP;
				else
					MOB.CurrentScore.MaxHp = totalhp;

				int totalmp = ((MOB.CurrentScore.MaxMp / 100) * 20) + MOB.CurrentScore.MaxMp;

				if (totalmp > MAX_MP)
					MOB.CurrentScore.MaxMp = MAX_MP;
				else
					MOB.CurrentScore.MaxMp = totalmp;

				int totaldn = ((MOB.CurrentScore.Damage / 100) * 20) + MOB.CurrentScore.Damage; //20

				MOB.CurrentScore.Damage = totaldn;

				int totalmg = ((MOB.Magic / 100) * 10) + MOB.Magic; // 10

				MOB.Magic = totalmg;

				/*int totaldn = ((MOB.CurrentScore.Damage / 100) * 20) + MOB.CurrentScore.Damage; //20

				if (totaldn > MAX_DAMAGE)
				MOB.CurrentScore.Damage = MAX_DAMAGE;
				else
				MOB.CurrentScore.Damage = totaldn;

				int totalmg = ((MOB.Magic / 100) * 10) + MOB.Magic; // 10

				if (totalmg > MAX_DAMAGE_MG)
				MOB.Magic = MAX_DAMAGE_MG;
				else
				MOB.Magic = totalmg;
			}

			else if (Type == 35)//Vigor
			{
				int totalhp = ((MOB.CurrentScore.MaxHp / 100) * 10) + MOB.CurrentScore.MaxHp;

				if (totalhp >= MAX_HP)
					MOB.CurrentScore.MaxHp = MAX_HP;
				else
					MOB.CurrentScore.MaxHp = totalhp;

				int totalmp = ((MOB.CurrentScore.MaxMp / 100) * 10) + MOB.CurrentScore.MaxMp;

				if (totalmp > MAX_MP)
					MOB.CurrentScore.MaxMp = MAX_MP;
				else
					MOB.CurrentScore.MaxMp = totalmp;
			}

			else if (Type == 33)//Transformacoes
			{
				switch (Value)
				{
				case 1: // Javali
					MOB.Equip[0].sIndex = 316;
					break;

				case 2: // Lobo
					MOB.Equip[0].sIndex = 317;
					break;

				case 3: // Golem
					MOB.Equip[0].sIndex = 297;
					break;

				case 4: // Grem
					MOB.Equip[0].sIndex = 202;
					break;

				case 5: // OrcA
					MOB.Equip[0].sIndex = 209;
					break;

				case 6: // Troll
					MOB.Equip[0].sIndex = 212;
					break;

				case 7: // Carbun
					MOB.Equip[0].sIndex = 230;
					break;

				case 8: // Golem
					MOB.Equip[0].sIndex = 228;
					break;
				}
			}
		}
	#pragma endregion*/

	for (int p = 1; p <= 7; p++)
	{
		int idx = MOB.Equip[p].sIndex;

		if (idx <= 0 || idx > MAX_ITEMLIST)
			continue;

		int sa = BASE_GetItemSanc(&MOB.Equip[p]);

		if (sa < 9)
			continue;

		int nPos = g_pItemList[idx].nPos;

		if (nPos == 4)
			MOB.CurrentScore.Ac += 25;
		else if (nPos == 8)
			MOB.CurrentScore.Ac += 25;
		else if (nPos == 16)
			MOB.Rsv |= RSV_CAST;
		else if (nPos == 128)
			MOB.CurrentScore.Ac += 25;

		else if (nPos == 64 || nPos == 192)
		{
			int nu = g_pItemList[idx].nUnique;

			if (nu == 47)
				magic += 8;
			else
				MOB.CurrentScore.Damage += 40;
		}
	}

	if (extra->ClassMaster >= CELESTIAL)
	{
		if (MOB.Class == 0)
		{
			if (extra->QuestInfo.Arch.Cristal == 1) {
				MOB.CurrentScore.MaxHp += 1600;
				MOB.CurrentScore.MaxMp += 380;
			}
			else if (extra->QuestInfo.Arch.Cristal == 2) {
				MOB.CurrentScore.MaxHp += 1600;
				MOB.CurrentScore.MaxMp += 380;
			}
			else if (extra->QuestInfo.Arch.Cristal == 3) {
				MOB.CurrentScore.MaxHp += 1680;
				MOB.CurrentScore.MaxMp += 380;
			}
			else if (extra->QuestInfo.Arch.Cristal == 4) {
				MOB.CurrentScore.MaxHp += 1740;
				MOB.CurrentScore.MaxMp += 440;
			}
			else
			{
				MOB.CurrentScore.MaxHp += 1600;
				MOB.CurrentScore.MaxMp += 300;
			}
		}
		if (MOB.Class == 1)
		{
			if (extra->QuestInfo.Arch.Cristal == 1) {
				MOB.CurrentScore.MaxHp += 800;
				MOB.CurrentScore.MaxMp += 1780;
			}
			else if (extra->QuestInfo.Arch.Cristal == 2) {
				MOB.CurrentScore.MaxHp += 800;
				MOB.CurrentScore.MaxMp += 1780;
			}
			else if (extra->QuestInfo.Arch.Cristal == 3) {
				MOB.CurrentScore.MaxHp += 880;
				MOB.CurrentScore.MaxMp += 1780;
			}
			else if (extra->QuestInfo.Arch.Cristal == 4) {
				MOB.CurrentScore.MaxHp += 940;
				MOB.CurrentScore.MaxMp += 1840;
			}
			else
			{
				MOB.CurrentScore.MaxHp += 800;
				MOB.CurrentScore.MaxMp += 1700;
			}
		}
		if (MOB.Class == 2)
		{
			if (extra->QuestInfo.Arch.Cristal == 1) {
				MOB.CurrentScore.MaxHp += 800;
				MOB.CurrentScore.MaxMp += 1380;
			}
			else if (extra->QuestInfo.Arch.Cristal == 2) {
				MOB.CurrentScore.MaxHp += 800;
				MOB.CurrentScore.MaxMp += 1380;
			}
			else if (extra->QuestInfo.Arch.Cristal == 3) {
				MOB.CurrentScore.MaxHp += 880;
				MOB.CurrentScore.MaxMp += 1380;
			}
			else if (extra->QuestInfo.Arch.Cristal == 4) {
				MOB.CurrentScore.MaxHp += 940;
				MOB.CurrentScore.MaxMp += 1440;
			}
			else
			{
				MOB.CurrentScore.MaxHp += 800;
				MOB.CurrentScore.MaxMp += 1300;
			}
		}
		if (MOB.Class == 3)
		{
			if (extra->QuestInfo.Arch.Cristal == 1) {
				MOB.CurrentScore.MaxHp += 800;
				MOB.CurrentScore.MaxMp += 780;
			}
			else if (extra->QuestInfo.Arch.Cristal == 2) {
				MOB.CurrentScore.MaxHp += 800;
				MOB.CurrentScore.MaxMp += 780;
			}
			else if (extra->QuestInfo.Arch.Cristal == 3) {
				MOB.CurrentScore.MaxHp += 880;
				MOB.CurrentScore.MaxMp += 780;
			}
			else if (extra->QuestInfo.Arch.Cristal == 4) {
				MOB.CurrentScore.MaxHp += 940;
				MOB.CurrentScore.MaxMp += 840;
			}
			else
			{
				MOB.CurrentScore.MaxHp += 800;
				MOB.CurrentScore.MaxMp += 700;
			}
		}
	}

	//balanceamento de classes
	if (extra->ClassMaster == MORTAL)
	{
		//TK
		if (MOB.Class == 0)
		{
			//MOB.CurrentScore.Damage += MOB.CurrentScore.Damage * 5 / 100;
			//MOB.CurrentScore.Ac += MOB.CurrentScore.Ac * 5 / 100;
			MOB.CurrentScore.Damage -= MOB.CurrentScore.Damage * 3 / 100;
			magic -= magic * 5 / 100;
		}
		//FM
		if (MOB.Class == 1)
		{
			MOB.CurrentScore.Damage += MOB.CurrentScore.Damage * 5 / 100;
			//MOB.CurrentScore.MaxMp += MOB.CurrentScore.MaxMp * 10 / 100;
		}
		//BM
		if (MOB.Class == 2)
		{
			magic -= magic * 5 / 100;
			MOB.CurrentScore.Damage -= MOB.CurrentScore.Damage * 21 / 100;
			//MOB.CurrentScore.Damage -= MOB.CurrentScore.Damage * 15 / 100;
			//MOB.CurrentScore.Ac -= MOB.CurrentScore.Ac * 15 / 100;
		}
		//HT
		if (MOB.Class == 3)
		{
			//MOB.CurrentScore.Damage += MOB.CurrentScore.Damage * 10 / 100;
			//MOB.CurrentScore.Damage -= MOB.CurrentScore.Damage * 15 / 100;
			//MOB.CurrentScore.MaxHp -= MOB.CurrentScore.MaxHp * 15 / 100;
			//MOB.CurrentScore.Ac -= MOB.CurrentScore.Ac * 15 / 100;
		}
	}
	if (extra->ClassMaster == ARCH)
	{
		//TK
		if (MOB.Class == 0)
		{
			magic -= magic * 10 / 100;
			MOB.CurrentScore.Damage += MOB.CurrentScore.Damage * 5 / 100;
			//MOB.CurrentScore.Ac += MOB.CurrentScore.Ac * 5 / 100;
		}
		//FM
		if (MOB.Class == 1)
		{
			MOB.CurrentScore.Damage += MOB.CurrentScore.Damage * 10 / 100;
			//MOB.CurrentScore.MaxMp -= MOB.CurrentScore.MaxMp * 5 / 100;
		}
		//BM
		if (MOB.Class == 2)
		{
			magic -= magic * 10 / 100;
			MOB.CurrentScore.Damage += MOB.CurrentScore.Damage * 5 / 100;
			MOB.CurrentScore.Damage -= MOB.CurrentScore.Damage * 6 / 100;
			//MOB.CurrentScore.Ac -= MOB.CurrentScore.Ac * 15 / 100;
		}
		//HT
		if (MOB.Class == 3)
		{
			MOB.CurrentScore.Damage += MOB.CurrentScore.Damage * 15 / 100;
			MOB.CurrentScore.MaxHp += MOB.CurrentScore.MaxHp * 10 / 100;
		}
	}
	if (extra->ClassMaster >= CELESTIAL)
	{
		//TK
		if (MOB.Class == 0)
		{
			magic -= magic * 10 / 100;
		}
		//FM
		if (MOB.Class == 1)
		{
			MOB.CurrentScore.Damage += MOB.CurrentScore.Damage * 10 / 100;
		}
		//BM
		if (MOB.Class == 2)
		{
			magic -= magic * 10 / 100;
			//MOB.CurrentScore.Ac -= MOB.CurrentScore.Ac * 15 / 100;
			MOB.CurrentScore.Damage -= MOB.CurrentScore.Damage * 6 / 100;
		}
		//HT
		if (MOB.Class == 3)
		{
			MOB.CurrentScore.Damage += MOB.CurrentScore.Damage * 10 / 100;
		}

	}


	//COMENTAR PARA COMPILAR DB
	NewBaseDef(MOB, conn);

	if (isKibitaSoul)
	{
		MOB.CurrentScore.Str = 2000;
		MOB.CurrentScore.Int = 2000;

		MOB.CurrentScore.MaxHp = 10000;

		int ItemInt = MOB.CurrentScore.Int - MOB.BaseScore.Int > 2000 ? 2000 : MOB.BaseScore.Int;

		int MPDelta = ItemInt * 2;
		unsigned int mmp = MOB.CurrentScore.MaxMp + MPDelta;

		MOB.CurrentScore.MaxMp += mmp;
	}

	if (face < 4)
		MOB.CurrentScore.Damage += (MOB.CurrentScore.Str / 2) + (MOB.CurrentScore.Dex / 4) + MOB.CurrentScore.Special[0] + (extra->ClassMaster == ARCH || extra->ClassMaster == MORTAL ? MOB.CurrentScore.Level : MOB.CurrentScore.Level + MAX_LEVEL);

	if (DAMAGEMULTI != 100)
		MOB.CurrentScore.Damage = MOB.CurrentScore.Damage * DAMAGEMULTI / 100;

	if (RegenHP < 0)
		RegenHP = 0;

	if (RegenHP > 255)
		RegenHP = 255;

	MOB.RegenHP = RegenHP;

	if (RegenMP < 0)
		RegenMP = 0;

	if (RegenMP > 255)
		RegenMP = 255;

	MOB.RegenMP = RegenMP;

	MOB.CurrentScore.Merchant = (MOB.CurrentScore.Merchant & 240) | MOB.Merchant;

	Att += AttackSpeedBonus + MOB.CurrentScore.Dex / 5;
	Run += RunSpeedBonus;

	int mount = MOB.Equip[14].sIndex;

	if (face <= 4 && (mount >= 2360 && mount <= 2390 || mount >= 3980 && mount <= 3994))
	{
		if (mount >= 3980 && mount <= 3994)
		{
			int code = mount - 3980;
			if (congelado == false)
				if (Run < g_pMountTempBonus2[code][4])
					Run = g_pMountTempBonus2[code][4];
		}

		else if (MOB.Equip[14].stEffect[0].sValue > 0)
		{
			int code = mount - 2360;
			if (congelado == false)
				if (Run < g_pMountBonus2[code][4])
					Run = g_pMountBonus2[code][4];
		}
	}

	if (Run <= 0)
		Run = 0;
	if (Run > 6)
		Run = 6;

	if (Att < 0)
		Att = 0;
	if (Att > 150)
		Att = 150;

	Att /= 10;

	MOB.CurrentScore.AttackRun = Att * 16 + Run;

	if (MOB.CurrentScore.Hp < 0)
		MOB.CurrentScore.Hp = 0;

	if (MOB.CurrentScore.Mp < 0)
		MOB.CurrentScore.Mp = 0;

	if (MOB.CurrentScore.Hp > MOB.CurrentScore.MaxHp)
		MOB.CurrentScore.Hp = MOB.CurrentScore.MaxHp;

	if (MOB.CurrentScore.Mp > MOB.CurrentScore.MaxMp)
		MOB.CurrentScore.Mp = MOB.CurrentScore.MaxMp;

	MOB.Magic = magic;

	if (Critical >= 255)
		Critical = 255;

	MOB.Critical = Critical;

	if (Sagrado < 0)
		Sagrado = 0;

	if (Sagrado > 100)
		Sagrado = 100;

	MOB.Resist[0] = Sagrado;

	if (Trovao < 0)
		Trovao = 0;

	if (Trovao > 100)
		Trovao = 100;

	MOB.Resist[1] = Trovao;

	if (Fogo < 0)
		Fogo = 0;

	if (Fogo > 100)
		Fogo = 100;

	MOB.Resist[2] = Fogo;

	if (Gelo < 0)
		Gelo = 0;

	if (Gelo > 100)
		Gelo = 100;

	MOB.Resist[3] = Gelo;

	if (conn < MAX_USER) {
		if (MOB.CurrentScore.MaxHp > 100000)
			MOB.CurrentScore.MaxHp = 100000;

		if (MOB.CurrentScore.Hp > 100000)
			MOB.CurrentScore.Hp = 100000;

		if (MOB.CurrentScore.MaxMp > 100000)
			MOB.CurrentScore.MaxMp = 100000;

		if (MOB.CurrentScore.Mp > 100000)
			MOB.CurrentScore.Mp = 100000;
	}

}