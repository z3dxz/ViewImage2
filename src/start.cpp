
#define _CRT_SECURE_NO_WARNINGS
#define NOMINMAX

#include <windows.h>
#include <iostream>
#include <thread>
#include <string>
#include "../reswin/resource.h"
#include <cstdint>
#include "dpi.h"
#include "headers/ops.hpp"
//#include <dwmapi.h>
#include <uxtheme.h>
#include "headers/globalvar.hpp"
#include "headers/imgload.hpp"
#include "headers/events.hpp"
#include "rendering/opengl.hpp"

#include "resman.h"
// draw vars

GlobalParams gp;

GlobalParams* mv = &gp;
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);


/*
 ▄               ▄  ▄▄▄▄▄▄▄▄▄▄▄  ▄▄▄▄▄▄▄▄▄▄▄  ▄         ▄  ▄▄▄▄▄▄▄▄▄▄▄  ▄▄       ▄▄  ▄▄▄▄▄▄▄▄▄▄▄  ▄▄▄▄▄▄▄▄▄▄▄  ▄▄▄▄▄▄▄▄▄▄▄
▐░▌             ▐░▌▐░░░░░░░░░░░▌▐░░░░░░░░░░░▌▐░▌       ▐░▌▐░░░░░░░░░░░▌▐░░▌     ▐░░▌▐░░░░░░░░░░░▌▐░░░░░░░░░░░▌▐░░░░░░░░░░░▌
 ▐░▌           ▐░▌  ▀▀▀▀█░█▀▀▀▀ ▐░█▀▀▀▀▀▀▀▀▀ ▐░▌       ▐░▌ ▀▀▀▀█░█▀▀▀▀ ▐░▌░▌   ▐░▐░▌▐░█▀▀▀▀▀▀▀█░▌▐░█▀▀▀▀▀▀▀▀▀ ▐░█▀▀▀▀▀▀▀▀▀
  ▐░▌         ▐░▌       ▐░▌     ▐░▌          ▐░▌       ▐░▌     ▐░▌     ▐░▌▐░▌ ▐░▌▐░▌▐░▌       ▐░▌▐░▌          ▐░▌
   ▐░▌       ▐░▌        ▐░▌     ▐░█▄▄▄▄▄▄▄▄▄ ▐░▌   ▄   ▐░▌     ▐░▌     ▐░▌ ▐░▐░▌ ▐░▌▐░█▄▄▄▄▄▄▄█░▌▐░▌ ▄▄▄▄▄▄▄▄ ▐░█▄▄▄▄▄▄▄▄▄
	▐░▌     ▐░▌         ▐░▌     ▐░░░░░░░░░░░▌▐░▌  ▐░▌  ▐░▌     ▐░▌     ▐░▌  ▐░▌  ▐░▌▐░░░░░░░░░░░▌▐░▌▐░░░░░░░░▌▐░░░░░░░░░░░▌
	 ▐░▌   ▐░▌          ▐░▌     ▐░█▀▀▀▀▀▀▀▀▀ ▐░▌ ▐░▌░▌ ▐░▌     ▐░▌     ▐░▌   ▀   ▐░▌▐░█▀▀▀▀▀▀▀█░▌▐░▌ ▀▀▀▀▀▀█░▌▐░█▀▀▀▀▀▀▀▀▀
	  ▐░▌ ▐░▌           ▐░▌     ▐░▌          ▐░▌▐░▌ ▐░▌▐░▌     ▐░▌     ▐░▌       ▐░▌▐░▌       ▐░▌▐░▌       ▐░▌▐░▌
	   ▐░▐░▌        ▄▄▄▄█░█▄▄▄▄ ▐░█▄▄▄▄▄▄▄▄▄ ▐░▌░▌   ▐░▐░▌ ▄▄▄▄█░█▄▄▄▄ ▐░▌       ▐░▌▐░▌       ▐░▌▐░█▄▄▄▄▄▄▄█░▌▐░█▄▄▄▄▄▄▄▄▄
		▐░▌        ▐░░░░░░░░░░░▌▐░░░░░░░░░░░▌▐░░▌     ▐░░▌▐░░░░░░░░░░░▌▐░▌       ▐░▌▐░▌       ▐░▌▐░░░░░░░░░░░▌▐░░░░░░░░░░░▌
		 ▀          ▀▀▀▀▀▀▀▀▀▀▀  ▀▀▀▀▀▀▀▀▀▀▀  ▀▀       ▀▀  ▀▀▀▀▀▀▀▀▀▀▀  ▀         ▀  ▀         ▀  ▀▀▀▀▀▀▀▀▀▀▀  ▀▀▀▀▀▀▀▀▀▀▀

 Welcome! The program starts here. If you have any questions about the code, please talk to me at github.com

 Note: Although the code is C++, the code is mostly in C style. Object oriented programming is not apparent and "classes" are just
 structs being passed through arguments


Thank you Sean T. Barrett for making stb_image(_resize/_write) and this entire image viewer possible


*/

bool SupportsAero() {
    bool dwmEnabled = false;

    HMODULE hDwm = LoadLibrary(TEXT("dwmapi.dll"));
    if (hDwm) {
        typedef HRESULT (WINAPI *DwmIsComp_t)(BOOL*);
        DwmIsComp_t pDwmIsCompositionEnabled = (DwmIsComp_t)GetProcAddress(hDwm, "DwmIsCompositionEnabled");
        
        BOOL enabled = FALSE;
        if (pDwmIsCompositionEnabled) {
            if (SUCCEEDED(pDwmIsCompositionEnabled(&enabled))) {
                dwmEnabled = (enabled == TRUE);
            }
        }
        FreeLibrary(hDwm);
    }

    OSVERSIONINFOEX osvi;
    ZeroMemory(&osvi, sizeof(OSVERSIONINFOEX));
    osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEX);

    if (!GetVersionEx((OSVERSIONINFO*)&osvi)) {
        return false;
    }

    bool isVistaOr7 = (osvi.dwMajorVersion == 6 && (osvi.dwMinorVersion == 0 || osvi.dwMinorVersion == 1));

    return (isVistaOr7 && dwmEnabled);
}

void QueryAeroMode(bool initial){
	bool want_aero_mode = 0;
	// get aero info
	if(!initial) {
		gp.aeromode = false;
	}
	if(SupportsAero()) {
		if (strcmp(BUILD_TYPE, "Debug") != 0) {
			if(initial) {
				gp.aeromode = want_aero_mode;
			} else {
				gp.glBlendFuncSeparate = (PFNGLBLENDFUNCSEPARATEPROC)wglGetProcAddress("glBlendFuncSeparate");
    
				if (!gp.glBlendFuncSeparate) {
					gp.glBlendFuncSeparate = (PFNGLBLENDFUNCSEPARATEPROC)wglGetProcAddress("glBlendFuncSeparateEXT");
				}

				if(gp.glBlendFuncSeparate) {
					gp.aeromode = want_aero_mode;
				}
			}
			
    	}
	}
}


int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nShowCmd) {

	float uis = getuiscale();
	std::cout << "UI Scale: " << uis << "\n";
	gp.uiscale = uis;
	if(gp.ui_s_test) {
		// dpi test override
		gp.uiscale = gp.uiscale_test_am;
	}

	QueryAeroMode(true);
	// get argument info
	int argc;
	LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);

	gp.width = 1000*gp.uiscale;
	gp.height = 563*gp.uiscale;

	std::string CLASS_NAME = gp.name_full + " Primary Class";
	std::string WINDOW_NAME = gp.name_full + " (Loading)";

	WNDCLASSEX wc = { 0 };
	wc.cbSize = sizeof(WNDCLASSEX);
	wc.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICON1));
	wc.hbrBackground = NULL;
	wc.lpszClassName = CLASS_NAME.c_str();
	wc.lpfnWndProc = WndProc;
	wc.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;

	RegisterClassEx(&wc);

	RECT ws = { 0, 0, gp.width, gp.height };
	AdjustWindowRectEx(&ws, WS_OVERLAPPEDWINDOW, FALSE, 0);
	int w_width = ws.right - ws.left;
	int w_height = ws.bottom - ws.top;
	 
	uint32_t w = GetSystemMetrics(SM_CXSCREEN);
	uint32_t h = GetSystemMetrics(SM_CYSCREEN);

	uint32_t px = (w / 2) - (gp.width / 2);
	uint32_t py = (h / 2) - (gp.height / 2);


	// RIGHT HERE: WIDTH = 1024

	gp.hwnd = CreateWindowEx(0, CLASS_NAME.c_str(), WINDOW_NAME.c_str(), WS_OVERLAPPEDWINDOW | WS_VISIBLE, px, py, w_width, w_height, NULL, NULL, NULL, NULL);

	// RIGHT HERE: WIDTH = 0

	gp.hdc = GetDC(gp.hwnd);

    InitializeResourceManager();
	
	// Initialize OpenGL
	InitializeOpenGL(&gp);

	QueryAeroMode(false);

	// Initialize Resources
	if (!Initialization(&gp, argc, argv)) {
		return 0;
	}

	MSG msg{};

	bool running = true;

	while (running) {
		while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
			if (msg.message == WM_QUIT) {
				running = false;
				break;
			}
			TranslateMessage(&msg);
			DispatchMessage(&msg);
    	}

		PerformWASDMagic(&gp);

		int pr = PerformRedraw(&gp);
		if(!pr) {
			MsgWaitForMultipleObjects(0, NULL, FALSE, 1, QS_ALLINPUT);
		}
	}
	return 0;
}


LRESULT CALLBACK WndProcNormal(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);
LRESULT CALLBACK WndProcDialogDrawText(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);


LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
	LRESULT retv = 0;
	if(!gp.drawtext_access_dialog_hwnd) {
		retv = WndProcNormal(hwnd, msg, wparam, lparam);
	} else {
		retv = WndProcDialogDrawText(hwnd, msg, wparam, lparam);
	}
	return retv;
}

LRESULT CALLBACK CheckEssential(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
	switch(msg) {
		case WM_GETMINMAXINFO: {
			LPMINMAXINFO lpMMI = (LPMINMAXINFO)lparam;
			lpMMI->ptMinTrackSize.x = 505*gp.uiscale;
			lpMMI->ptMinTrackSize.y = 220*gp.uiscale;
			break;
		}
		case WM_ERASEBKGND: {
			return 1;
		}
		case WM_SIZE: {
			Size(&gp);
			break;
		}
		case 0x031E: { // Desktop comp changed
			bool enabledtodisable = gp.aeromode&&(!SupportsAero());
			if(enabledtodisable) {
				gp.aeromode = false;
				// nonreplace image
				RedrawSurface(&gp);
				InvalidateRect(hwnd, NULL, TRUE);
			}
			break;
		}
		case WM_MOUSEWHEEL: {
			MouseWheel(&gp, wparam, lparam);
			break;
		}
		case WM_CLOSE: {
			if (doIFSave(&gp)) {
				gp.loading = true;
				// nonreplace image
				RedrawSurface(&gp);
				DeleteTempFiles(&gp, gp.undofolder);
				DestroyWindow(hwnd);
			}
			break;
		}
		case WM_DESTROY: {
			PostQuitMessage(0);
			return 0;
		}\
		case WM_PAINT: {
			RedrawSurface(&gp);
			return DefWindowProc(hwnd, msg, wparam, lparam);
		}
		case WM_SETFOCUS: {
			RedrawSurface(&gp);
			break;
		}\
		case WM_KILLFOCUS: {
			break;
		}
	}
	
	return 0;
}

bool md_dt = false;
LRESULT CALLBACK WndProcDialogDrawText(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
	
	CheckEssential(hwnd, msg, wparam, lparam);
	switch(msg) {
		case WM_RBUTTONDOWN:
		case WM_MBUTTONDOWN:
		case WM_LBUTTONDOWN: {
			gp.drawtext_ghostmode = true;
			PerformDrawTextRealignment();
			md_dt = true;
			break;
		}
		case WM_MBUTTONUP:
		case WM_RBUTTONUP:
		case WM_LBUTTONUP: {
			gp.drawtext_ghostmode = false;
			md_dt = false;
			HWND dtd = gp.drawtext_access_dialog_hwnd;
			if(dtd) {
    			HWND adtdb = GetDlgItem(dtd, ActualDrawTextDialogBox);
				SetFocus(adtdb);
			}

			break;
		}
		case WM_MOUSEMOVE: {
			SetCursor(LoadCursor(NULL, IDC_SIZEALL));
			if(md_dt) {
				PerformDrawTextRealignment();
			}
			break;
		}
		default: {
			return DefWindowProc(hwnd, msg, wparam, lparam);
		}
		
	}
	return 0;
}

LRESULT CALLBACK WndProcNormal(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {

	CheckEssential(hwnd, msg, wparam, lparam);

	switch (msg) {
	case WM_CREATE: {


		//BOOL enable = TRUE;
		//DwmSetWindowAttribute(hwnd, 20, &enable, sizeof(enable));

		DwmDarken(hwnd);

		break;
	}
	case WM_DROPFILES: {
		// drag and drop, that was easy!

		HDROP hDrop = (HDROP)wparam;
		
		UINT count = DragQueryFileA(hDrop, 0xFFFFFFFF, nullptr, 0);
		if (count > 0)
		{
			char path[MAX_PATH];
			if (DragQueryFileA(hDrop, 0, path, MAX_PATH))
			{
				OpenImageFromPath(&gp, path, false);
			}
		}
		
		DragFinish(hDrop);
		// nonreplace image
		RedrawSurface(&gp);
		return 0;
	}
	case WM_LBUTTONDOWN:
	{
		return MouseDown(&gp);
	}
	case WM_LBUTTONUP: {
		MouseUp(&gp);
		break;
	}
	case WM_MBUTTONDOWN: {
		MiddleDown(&gp);
		break;
	}
	case WM_MBUTTONUP: {
		MiddleUp(&gp);
		break;
	}
	case WM_RBUTTONDOWN: {
		if(!gp.drawtext_access_dialog_hwnd) {
			RightDown(&gp);
		}
		break;
	}
	case WM_RBUTTONUP: {

		RightUp(&gp);

		break;
	}
	case WM_MOUSEMOVE: {
		MouseMove(&gp);
		break;
	}
	case WM_SYSKEYUP:
		if (wparam == VK_MENU)
			return 0;
		break;

	case WM_KEYDOWN: {
		KeyDown(&gp, wparam, lparam);
		break;
	}
	case WM_KEYUP: {
		// nonreplace image
		RedrawSurface(&gp);
		break;
	}
	case WM_MOUSEWHEEL: {
		break;
	}
	
	default: {
		return DefWindowProc(hwnd, msg, wparam, lparam);
	}
	}


	return 0;
}
