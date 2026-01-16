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
#include <string.h>
#include "Server.h"

using namespace std;

void GerarRecaptcha()
{
    //srand(time(NULL));
    random_words = 0;
}

void VerificarRecaptcha(int conn, int word) {

    if (conn <= 0 || conn >= MAX_USER)
        return;

    if (pUser[conn].Mode != USER_PLAY)
        return;

    if (pUser[conn].cSock.Sock == 0)
        return;
        
    if (word < 0 || word > 5)
        return;

 /*   if (pUser[conn].CaptchaDelay != 0)
    {
        int isTime = GetTickCount64() - pUser[conn].CaptchaDelay;

        if (isTime < 120000) {
            SendClientMessage(conn, "Aguarde 2 Minutos para nova tentativa");
            return;
        }

    }*/

    int wordsPos = word;
    int keywordsPos = pUser[conn].Carptcha;

    char words[6][7] = {
        "AVIÃO", "NAVIO", "MOTO", "BIKE", "CARRO", "TREM"
    };

    bool Correct = false;

    if (random_words == 0) {
        if (!strcmp(words[wordsPos], Keywords[keywordsPos]))
            Correct = true;
    }
    if (random_words == 1) {
        if (!strcmp(words[wordsPos], Keywords1[keywordsPos]))
            Correct = true;
    }
    if (random_words == 2) {
        if (!strcmp(words[wordsPos], Keywords2[keywordsPos]))
            Correct = true;
    }
    if (!strcmp(words[wordsPos], Keywords[keywordsPos]))
        Correct = true;
    if (Correct == true) {

        //pUser[conn].CaptchaDelay = 0;
        if (pUser[conn].Territorio == 1) {

            if (pMob[conn].MOB.BaseScore.Level < 350) {
                SendClientMessage(conn, "Apenas Lv 351+");
                return;
            }       

            int retn = 0;           
           
            for (int i = 0; i < MAX_USER; i++) {

                if (pMob[i].LanNFlag == 1)
                {
                    if (pUser[i].Mode == 22)
                        if (!strcmp(pUser[conn].MacAddress, pUser[i].MacAddress))
                            retn++;
                }
            }
            if (retn >= 1) {
                SendClientMessage(conn, "Apenas uma conta por Mac");
                return;
            }
            
            DoTeleport(conn, (3639 + rand() % 5 - 3), (3639 + rand() % 5 - 3));
            pMob[conn].LanNFlag = 1;
            pUser[conn].Territorio = 0;
            return;
        }
        if (pUser[conn].Territorio == 2) {           

            int retn = 0;

            for (int i = 0; i < MAX_USER; i++) {

                if (pMob[i].LanMFlag == 1)
                {
                    if (pUser[i].Mode == 22)
                        if (!strcmp(pUser[conn].MacAddress, pUser[i].MacAddress))
                            retn++;
                }
            }
            if (retn >= 1) {
                SendClientMessage(conn, "Apenas uma conta por Mac");
                return;
            }

            DoTeleport(conn, (3782 + rand() % 5 - 3), (3527 + rand() % 5 - 3));
            pMob[conn].LanMFlag = 1;
            pUser[conn].Territorio = 0;
            return;
        }
        if (pUser[conn].Territorio == 3) {                  
           
            int retn = 0;

            for (int i = 0; i < MAX_USER; i++) {

                if (pMob[i].LanAFlag == 1)
                {
                    if (pUser[i].Mode == 22)
                        if (!strcmp(pUser[conn].MacAddress, pUser[i].MacAddress))
                            retn++;
                }
            }
            if (retn >= 1) {
                SendClientMessage(conn, "Apenas uma conta por Mac");
                return;
            }

            DoTeleport(conn, (3911 + rand() % 5 - 3), (3655 + rand() % 5 - 3));
            pMob[conn].LanAFlag = 1;
            pUser[conn].Territorio = 0;
            return;
        }
        if (pUser[conn].Territorio == 4) {

            if (EventStatus == 0) {
                SendClientMessage(conn, "Evento Desativado");
                return;
            }
           
            SendMsgExp(conn, "Bem Vindo ao Evento Hit", TNColor::Default, false);
            int _rand = rand() % 2;
            if (_rand == 0) {
                DoTeleport(conn, 1311 + rand() % 2, 1499 + rand() % 2);
            }
            else {
                DoTeleport(conn, 1372 + rand() % 2, 1499 + rand() % 2);
            }
            
            pUser[conn].DiariaState = 1;
            pUser[conn].Territorio = 0;
            return;
        }
    }
    //pUser[conn].CaptchaDelay = GetTickCount64();
    SendClientMessage(conn, "Desculpe, resposta incorreta");
}

void SendRecaptcha(int conn, int territorio) {

    if (conn <= 0 || conn >= MAX_USER)
        return;

    if (pUser[conn].Mode != USER_PLAY)
        return;

    if (pUser[conn].cSock.Sock == 0)
        return;

    MSG_Recaptcha sm;

    memset(&sm, 0, sizeof(MSG_Recaptcha));

    sm.Type = _MSG_Recaptcha;
    sm.Size = sizeof(MSG_Recaptcha);
    sm.ID = conn;

   // srand(time(NULL));
    int Word = rand() % 30;

    pUser[conn].Carptcha = Word;
    pUser[conn].Territorio = territorio;

    sm.state = random_words;
    sm.word = Word;

    int Size = sm.Size;

    if (Size > sizeof(MSG_Recaptcha))
    {
        sm.Size = 0;
        return;
    }

    if (!pUser[conn].cSock.AddMessage((char*)&sm, sizeof(MSG_Recaptcha)))
        CloseUser(conn);
}