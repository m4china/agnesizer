/*
* Agnesizer: An Agnesser.
* Copyright (C) 2026 m4china
*
* This program is free software: you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation, either version 3 of the License, or
* any later version.
*
* This program is distributed in the hope that it will be useful,
* but WITHOUT ANY WARRANTY; without even implied warranty of
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
* GNU General Public License for Details.
*
* You should have received a copy of the GNU General Public License
* along with this program. If not, see https://www.gnu.org/licenses/gpl-v3.0.html.
*/

#include <QuickDraw.h>
#include <Windows.h>
#include <Events.h>
#include <Fonts.h>
#include <Menus.h>
#include <Dialogs.h>
#include <TextEdit.h>
#include <Controls.h>
#include <TextUtils.h>
#include <stdio.h>
#include <ToolUtils.h>
#include <Devices.h>
#include <Sound.h>
#define SCORE_FILE "Macintosh HD:agnesized.scores"
#define mApple 128
#define mFile 129

static void Init(void)
{
	InitGraf(&qd.thePort);
	InitFonts();
	InitWindows();
	InitMenus();
	TEInit();
	InitDialogs(NULL);
	InitCursor();
}

	static long gCount = 0;
	
	static void DrawCounter(WindowPtr win)
	{
		Str255 msg = "\pHave been guinea pigged: "; /* ben bir gine domuzuyum ben bir gine domuzuyum ben bir gine domuzuyum */
		Str255 num;
		Rect area;
		
		NumToString(gCount, num); /* bastiriyok */
		BlockMoveData(num + 1, msg + 1 + msg[0], num[0]);
		msg[0] += num[0];
		
		SetRect(&area, 0, 0, win->portRect.right, 28); /* temizliq */
		EraseRect(&area);
		MoveTo(win->portRect.right - StringWidth(msg) - 10, 20);
		DrawString(msg);
	}
	
	static void DrawTachyon(WindowPtr win) /* basardim, ama ne ugruna? */
	{
		PicHandle pic;
		Rect      r;
		short     w, h;
		
		pic = GetPicture(128);
		if (pic == NULL) {
			SysBeep(10); /* resource azsa veya bellek azsa biptir git kardesim */
			return;
		}
		r = (**pic).picFrame;
		w = r.right - r.left;
		h = r.bottom - r.top;
		OffsetRect(&r,
					(win->portRect.right - w) / 2 - r.left,
					30 + (380 - h) / 2 - r.top);
		DrawPicture(pic, &r); /* bastiriyok part 2 */
	}
	
	static void MakeMenus(void) /* 67 deli zurna durum menusu etmese de bir menu */
	{
		MenuHandle apple;
		MenuHandle file;
		
		apple = NewMenu(mApple, "\p\x14"); /* epol */
		AppendMenu(apple, "\pAbout Agnesizer...;(-");
		AppendResMenu(apple, 'DRVR');
		InsertMenu(apple, 0);
		
		file = NewMenu(mFile, "\pFile");
		AppendMenu(file, "\pHighest Score;About Agnesizer...;(-;Quit/Q");
		InsertMenu(file, 0);
		
		DrawMenuBar();
	}
	
	static void SaveScore(void) /* skor kaydi */
	{
		FILE *f;
		
		f = fopen(SCORE_FILE, "a"); /* sona yapistir babus */
		if (f == NULL) {
			SysBeep(10); /* faillarsa biple */
			return;
		}
		fprintf(f, "%ld\n", gCount);
		fclose(f);
	}
	
	static void ShowHighest(void) /* sidik yaristirmak icin */
	{
		FILE  *f;
		long   n;
		long   best;
		Str255 num;
		
		best = gCount; /* simdiyi de say */
		f = fopen(SCORE_FILE, "r");
		if (f != NULL) {
			while (fscanf(f, "%ld", &n) == 1) {
				if (n > best)
					best = n;
			}
			fclose(f);
		}
		NumToString(best, num);
		ParamText(num, "\p", "\p", "\p");
		Alert(129, NULL);
	}
	
	static Boolean DoMenu(long choice) /* quitlerken true don adamim */
	{
		short   menu;
		short   item;
		Str255  name;
		Boolean quit = false;
		
		menu = HiWord(choice); /* ayna ayna hangi menudeyim soyle bana!!! */
		item = LoWord(choice); /* ayna ayna hangi itemdayim soyle bana!!! */
		
		if (menu == mApple) { /* su kadar basit bir seyi yazmak niye bu kadar uzun suruyor aq */
			if (item == 1) {
				Alert(128, NULL);
			} else {
				GetMenuItemText(GetMenuHandle(mApple), item, name);
				OpenDeskAcc(name);
			}
		} else if (menu == mFile) {
			if (item == 1)
				ShowHighest();
			else if (item == 2)
				Alert(128, NULL);
			else if (item == 4) /* ucuz dingiller yani the uc ayirici cizgi */
				quit = true;
		}
		HiliteMenu(0);
		return quit;
	}

int main(void)
{
	WindowPtr     win;
	EventRecord   e;
	WindowPtr     hit;
	Rect          r;
	Boolean       done = false;
	ControlHandle button;
	ControlHandle c;
	Point         pt;
	
	Init();
	MakeMenus(); /* menu olustur */
	SetRect(&r, 100, 60, 500, 520); /* sollan ust, saglan alt */
	win = NewCWindow(NULL, &r, "\pAgnesizer", true,
					noGrowDocProc, (WindowPtr)-1L, true, 0);
	SetPort(win);
	
	SetRect (&r, 140, 420, 260, 442); /* gine domuzu tusu!!! */
	button = NewControl(win, &r, "\pGuinea Pig!", true,
						0, 0, 1, pushButProc, 0);
	
	while (!done) {
		if (!WaitNextEvent(everyEvent, &e, 30, NULL))
			continue;

	switch (e.what) {
	case mouseDown:
		switch (FindWindow(e.where, &hit)) {
		case inDrag:
			DragWindow(hit, e.where, &qd.screenBits.bounds);
			break;
		case inGoAway:
			if (TrackGoAway(hit, e.where))
				done = true;
			break;
		case inContent:
			SetPort(hit);
			pt = e.where;
			GlobalToLocal(&pt);
			if (FindControl(pt, hit, &c) && c == button) {
				if (TrackControl(c, pt, NULL)) {
					gCount++;
					DrawCounter(hit);
				}
			}
			break;
		case inMenuBar:
			if (DoMenu(MenuSelect(e.where)))
				done = true;
			break;
		}
		break;
	case keyDown:
		if (e.modifiers & cmdKey) {
			if (DoMenu(MenuKey((char)(e.message & charCodeMask))))
				done = true;
			}
		break;
	case updateEvt:
		BeginUpdate(win);
		SetPort(win);
		DrawTachyon(win); /* caaafe cafe caaaafe omoshiroso no koto wa nai ka */
		DrawCounter(win); /* i lowk wanna be tachyon's guinea pig */
		DrawControls(win);
		EndUpdate(win);
		break;
		}
	}
SaveScore();
DisposeWindow(win);
return 0;
}