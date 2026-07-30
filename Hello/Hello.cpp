// Hello.cpp : Defines the entry point for the application.
//

#include "stdafx.h"


static inline DWORD R_RegisterFont(char* FontName, DWORD ImageTrack) {
	return ((DWORD(*)(...))0x82275F78)(FontName, ImageTrack);
}

static inline void R_AddCmdDrawText(char* Text, DWORD MaxLength, DWORD Font, FLOAT X, FLOAT Y, FLOAT xScale, FLOAT yScale, FLOAT Rotation, FLOAT* Colour, DWORD Style) {
	return ((void(*)(...))0x828B8BA0)(Text, MaxLength, Font, X, Y, xScale, yScale, Rotation, Colour, Style);
}

void DrawUI_Text(char* text, char* font, FLOAT x, FLOAT y, FLOAT scale, FLOAT* color) {

	static FLOAT DefaultBackShadowColour[4] = { 0.0f,0.0f,0.0f,1.0f };
	R_AddCmdDrawText(text, strlen(text), R_RegisterFont(font, 22), x - 1, y, scale, scale, 0, DefaultBackShadowColour, 0);
	R_AddCmdDrawText(text, strlen(text), R_RegisterFont(font, 22), x, y, scale, scale, 0, color, 0);

}

struct MapData {
public:
	char* szName;
	char* szInternalName;

	MapData(CHAR* szMapName, CHAR* szInternal) {
		this->szName = szMapName;
		this->szInternalName = szInternal;
	}
};

MapData MapArray[14] = {
	// WAW Maps
	MapData("Nacht der Untoten", "zm_prototype"),
	MapData("Shi No Numa", "zm_sumpf"),
	MapData("Veruckt", "zm_asylum"),
	MapData("Der Riese", "zm_factory"),

	// BO1 maps
	MapData("Kino der Toten", "zm_theater"),
	MapData("Shangri-La", "zm_temple"),
	MapData("Five", "zm_pentagon"),
	MapData("Ascension", "zm_cosmodrome"),
	MapData("Moon", "zm_moon"),

	MapData("Buried", "zm_buried"),

	MapData("Old Mob Of The Dead", "zm_alcatraz"),
	MapData("Origins", "zm_tomb"),

	// Added by Baked Mike
	MapData("Meat Town location", "town"),
	MapData("Meat Tunnel location", "tunnel"),
};

char* va_cb(char* Buffer, char* Format, ...) {
	va_list ArgumentList;
	va_start(ArgumentList, Format);
	vsprintf(Buffer, Format, ArgumentList);
	va_end(ArgumentList);
	return Buffer; 
}

DWORD CurrentMapSelected;
VOID LaunchSelectedMap() {

	if (!CurrentMapSelected) {
		((void(*)(...))0x82458AF0)(0, 1);
		return;
	}
	
	if (CurrentMapSelected - 1 >= ARRAYSIZE(MapArray))
		return;

	char* MapPointer = *(char**)(*(DWORD*)0x83BA288C);
	if (!MapPointer) return;

	if (MapPointer[0] == 0) {
		XNotifyQueueUI(XNOTIFYQUEUEUI_TYPE::XNOTIFYUI_TYPE_AVOID_REVIEW, 0, NULL, L"You must be in the transit lobby!", NULL);
		return;
	}
	
	// Added by Baked Mike
	if (!strcmp(MapArray[CurrentMapSelected - 1].szInternalName, "town") || !strcmp(MapArray[CurrentMapSelected - 1].szInternalName, "tunnel")) {

		static char shitBruvvMeat[1024];
		SecureZeroMemory(shitBruvvMeat, 1024);

		va_cb(shitBruvvMeat, "g_gametype zmeat; ui_gametype zmeat; ui_zm_gamemodegroup zencounter; ui_zm_mapstartlocation %s; map zm_transit_tm;\n",
			MapArray[CurrentMapSelected - 1].szInternalName);

		((void(*)(...))0x824015E0)(0, shitBruvvMeat);

		XNotifyQueueUI(XNOTIFYQUEUEUI_TYPE::XNOTIFYUI_TYPE_PREFERRED_REVIEW, 0, NULL, L"Map set, click 'Start Match' to play!", NULL);
		return;
	}
	
	if (!strcmp(MapArray[CurrentMapSelected - 1].szName, "Buried")) 
		return ((void(*)(...))0x824015E0)(0, "map zm_buried");

	static char shitBruvv[1024];
	SecureZeroMemory(shitBruvv, 1024);

	va_cb(shitBruvv, "set ui_mapname %s;set sv_mapname %s;ui_zm_mapstartlocation default;set_gametype zclassic;\n", 
		MapArray[CurrentMapSelected - 1].szInternalName, MapArray[CurrentMapSelected - 1].szInternalName);

	//strcpy(shitBruvv, "set ui_mapname \""); //set ui_mapname zm_factory;set sv_mapname zm_factory;ui_zm_mapstartlocation default;set_gametype zclassic;
	//strcpy(&shitBruvv[strlen(shitBruvv)], MapArray[CurrentMapSelected - 1].szInternalName);
	//
	//strcpy(&shitBruvv[strlen(shitBruvv)], ";set sv_mapname \""); 
	//strcpy(&shitBruvv[strlen(shitBruvv)], MapArray[CurrentMapSelected - 1].szInternalName);
	//
	//strcpy(&shitBruvv[strlen(shitBruvv)], ";set ui_zm_mapstartlocation \"");
	//strcpy(&shitBruvv[strlen(shitBruvv)], "default");
	//
	//
	//strcpy(&shitBruvv[strlen(shitBruvv)], "\";set_gametype \"zclassic\";\n");

	//DbgPrint(shitBruvv);
	//sprintf(shitBruvv, "set ui_mapname \"%s\";set ui_gametype \"zclassic\";\n", MapArray[CurrentMapSelected].szInternalName);

	((void(*)(...))0x824015E0)(0, shitBruvv);

	XNotifyQueueUI(XNOTIFYQUEUEUI_TYPE::XNOTIFYUI_TYPE_PREFERRED_REVIEW, 0, NULL, L"Map set, click 'Start Match' to play!", NULL);

}

static BOOL IsMenuOpen = false;

//#define XENIA_BINDS

Detour<void> Renderer_Detour;
void Renderer_Hook(QWORD r3) {
	static DWORD LastInput = NULL;

	XINPUT_STATE InputState;
	XInputGetState(0, &InputState);

	if (!LastInput) {
#ifndef XENIA_BINDS
		if (InputState.Gamepad.wButtons & XINPUT_GAMEPAD_BACK
			&& InputState.Gamepad.bLeftTrigger > XINPUT_GAMEPAD_TRIGGER_THRESHOLD) {
			IsMenuOpen ^= TRUE;
		}
#else
		if (InputState.Gamepad.wButtons & XINPUT_GAMEPAD_LEFT_THUMB
			&& InputState.Gamepad.bLeftTrigger > XINPUT_GAMEPAD_TRIGGER_THRESHOLD) {
			IsMenuOpen ^= TRUE;
		}
#endif
	}

	
	
	if (IsMenuOpen) {
		static FLOAT DefaultTextColour[4] = {1.0f, 1.0f, 1.0f, 1.0f};
		static FLOAT SelectedTextColour[4] = {1.0f, 0.0f, 1.0f, 1.0f};

		if (!LastInput) {

			if (InputState.Gamepad.wButtons & XINPUT_GAMEPAD_START)
				LaunchSelectedMap();

			if (InputState.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_DOWN) {
				CurrentMapSelected++;

				if (CurrentMapSelected >= ARRAYSIZE(MapArray) + 1)
					CurrentMapSelected = 0;
			}

			if (InputState.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_UP) {
				if (!CurrentMapSelected)
					CurrentMapSelected = ARRAYSIZE(MapArray) + 1;

				CurrentMapSelected--;
			}

		}

		if (!CurrentMapSelected)
			DrawUI_Text("Fix Black Screen", "fonts/720/normalFont", 15.0f, 100.0f + (23.0f * -1), 1.0f, SelectedTextColour);
		else
			DrawUI_Text("Fix Black Screen", "fonts/720/normalFont", 15.0f, 100.0f + (23.0f * -1), 1.0f, DefaultTextColour);

		for (int i = 0; i < ARRAYSIZE(MapArray); i++) {
			if (CurrentMapSelected == i + 1)
				DrawUI_Text(MapArray[i].szName, "fonts/720/normalFont", 15.0f, 100.0f + (23.0f * i), 1.0f, SelectedTextColour);
			else
				DrawUI_Text(MapArray[i].szName, "fonts/720/normalFont", 15.0f, 100.0f + (23.0f * i), 1.0f, DefaultTextColour);
		}

		//DrawUI_Text("Kino Der Toten", "fonts/smallDevFont", 100.0f, 100.0f, 1.3f, DefaultTextColour);

	}

	LastInput = InputState.Gamepad.wButtons;

	Renderer_Detour.CallOriginal(r3);
}

BOOL IsUnloading = FALSE;
DWORD ThreadMethod() {
	DWORD LastTitle = 0;

	while (!IsUnloading) {
		DWORD CurrentTitle = XamGetCurrentTitleId();

		if ((CurrentTitle != LastTitle)) {
			DbgPrint("MapViewer: Checking Title...\n");
			LastTitle = CurrentTitle;
			
			if (CurrentTitle == 0x415608C3) {
				DbgPrint("MapViewer: BO2 detected, waiting...\n");
				int WaitTimer = 70;

				while (WaitTimer--) {
					Sleep(100);

					DWORD NewTitle = XamGetCurrentTitleId();

					if (NewTitle != CurrentTitle) {
						CurrentTitle = 0;
						DbgPrint("MapViewer: Title change detected...");
						break;
					}


				}

				//Sleep(7000);
				if (CurrentTitle == 0x415608C3) {
					DbgPrint("MapViewer: Attempting to inject...\n");
					if (MmIsAddressValid((void*)0x82000000)) {

						if (*(DWORD*)0x82000BF4 == 0x713D6453) {
							DbgPrint("MapViewer: Setting up detours...\n");
							Renderer_Detour.SetupDetour(0x821BCD28, Renderer_Hook);

							DbgPrint("MapViewer: Patching DLC ownership.\n");
							*(DWORD*)0x82412974 = 0x60000000;
							*(DWORD*)0x82412950 = 0x3860FFFF;

							*(QWORD*)0x8228E3C0 = 0x386000004E800020;
							*(QWORD*)0x82287358 = 0x386000004E800020;
						} else {
							DbgPrint("MapViewer: Incorrect game version!\n");
						}
					}
				}
			}

		}

		Sleep(100);
	}

	return 0;
}


VOID OnAttachProcess() { 
	DbgPrint("Loading MapViewer\n");

	DWORD CurrentTitle = XamGetCurrentTitleId();
	if (CurrentTitle == 0x415608C3) {
		DbgPrint("MapViewer: Attempting to inject...\n");

		if (*(DWORD*)0x82000BF4 == 0x713D6453) {
			DbgPrint("MapViewer: Setting up detours...\n");
			Renderer_Detour.SetupDetour(0x821BCD28, Renderer_Hook);

			DbgPrint("MapViewer: Patching DLC ownership.\n");
			*(DWORD*)0x82412974 = 0x60000000;
			*(DWORD*)0x82412950 = 0x3860FFFF;

			*(QWORD*)0x8228E3C0 = 0x386000004E800020;
			*(QWORD*)0x82287358 = 0x386000004E800020;
		}
		else {
			DbgPrint("MapViewer: Incorrect game version!\n");
		}
		
	}

	//HANDLE ThreadHandle;
	//DWORD ThreadID;
	//
	//ExCreateThread(&ThreadHandle, NULL, &ThreadID, XapiThreadStartup, LPTHREAD_START_ROUTINE(ThreadMethod), NULL, 0x18000424);
	//XSetThreadProcessor(ThreadHandle, 4);
	//SetThreadPriority(ThreadHandle, THREAD_PRIORITY_NORMAL);
	//ResumeThread(ThreadHandle);

}

VOID OnDetachProcess() {

	IsUnloading = TRUE;

	if (XamGetCurrentTitleId() == 0x415608C3)
		Renderer_Detour.TakeDownDetour();

	Sleep(1000);
}

// This is the main entry point to your xex file.
BOOL WINAPI DllMain(HANDLE hInst, DWORD dwReason, LPVOID lpReserved) {
	if (dwReason == DLL_PROCESS_ATTACH) OnAttachProcess(); // Called when your plugin loads.
	if (dwReason == DLL_PROCESS_DETACH) OnDetachProcess(); // Called when your plugin unloads.

	return TRUE; // Returns true, meaning the plugin successfully loaded, or unloaded.
}
