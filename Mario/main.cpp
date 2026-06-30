//gaba gaba goo
#include <windows.h>
#include <d3d10.h>
#include <d3dx10.h>
#include <list>

#include "debug.h"
#include "Game.h"
#include "GameObject.h"
#include "Textures.h"
#include "Animation.h"
#include "Animations.h"

#include "Mario.h"
#include "Brick.h"
#include "Goomba.h"
#include "Coin.h"
#include "Platform.h"

#include "UI_Panel_PlayScene.h"

#include "SampleKeyEventHandler.h"

#include "AssetIDs.h"
#include "SaveGame.h"

#define WINDOW_CLASS_NAME L"SampleWindow"
#define MAIN_WINDOW_TITLE L"04 - Collision"
#define WINDOW_ICON_PATH L"mario.ico"

#define DEFAULT_BACKGROUND_COLOR D3DXCOLOR(200.0f/255, 200.0f/255, 255.0f/255, 0.0f)

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240

bool IsUnlocked(int stage)
{
	if (stage == 1) return true;
	return completed[stage - 1];
}

LRESULT CALLBACK WinProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message) {
	case WM_DESTROY:
	{
		PostQuitMessage(0);
		break;
	}
	case WM_LBUTTONDOWN:
	{
		int mouseX = LOWORD(lParam);
		int mouseY = HIWORD(lParam);

		RECT rect;
		GetClientRect(hWnd, &rect);

		float scaleX = (float)CGame::GetInstance()->GetBackBufferWidth() / rect.right;
		float scaleY = (float)CGame::GetInstance()->GetBackBufferHeight() / rect.bottom;

		int x = mouseX * scaleX;
		int y = mouseY * scaleY;

		// intro
		if (CGame::GetInstance()->GetCurrentSceneId() == 0)
		{
			if (x >= 123 && x <= 197 &&
				y >= 76 && y <= 104)
			{
				CGame::GetInstance()->InitiateSwitchScene(7);
			}
		}

		// stage select
		else if (CGame::GetInstance()->GetCurrentSceneId() == 7)
		{
			// stage 1
			if (x >= 30 && x <= 150 && y >= 38 && y <= 72 && IsUnlocked(1))
				CGame::GetInstance()->InitiateSwitchScene(1);

			// stage 2
			else if (x >= 160 && x <= 280 && y >= 38 && y <= 72 && IsUnlocked(2))
				CGame::GetInstance()->InitiateSwitchScene(2);

			// stage 3
			else if (x >= 30 && x <= 150 && y >= 82 && y <= 116 && IsUnlocked(3))
				CGame::GetInstance()->InitiateSwitchScene(3);

			// stage 4
			else if (x >= 160 && x <= 280 && y >= 82 && y <= 116 && IsUnlocked(4))
				CGame::GetInstance()->InitiateSwitchScene(4);

			// stage 5
			else if (x >= 30 && x <= 150 && y >= 126 && y <= 160 && IsUnlocked(5))
				CGame::GetInstance()->InitiateSwitchScene(5);

			// stage 6
			else if (x >= 160 && x <= 280 && y >= 126 && y <= 160 && IsUnlocked(6))
				CGame::GetInstance()->InitiateSwitchScene(6);

			// back button
			else if (x >= 18 && x <= 82 &&
				y >= 166 && y <= 194)
			{
				CGame::GetInstance()->InitiateSwitchScene(0);
			}
		}
		// game over
		else if (CGame::GetInstance()->GetCurrentSceneId() == 8)
		{
			if (x >= 128 && x <= 192 && y >= 106 && y <= 134)
			{
				CGame::GetInstance()->InitiateSwitchScene(7); // go back to stage select
			}
		}
		
		break;
	}
	case WM_MOUSEMOVE:
	{
		
	}
	default:
		return DefWindowProc(hWnd, message, wParam, lParam);
	}

	return 0;
}

/*
	Update world status for this frame
	dt: time period between beginning of last frame and beginning of this frame
*/
void Update(DWORD dt)
{
	CGame::GetInstance()->GetCurrentScene()->Update(dt);
}

/*
	Render a frame 
*/
void Render()
{
	CGame* g = CGame::GetInstance();

	ID3D10Device* pD3DDevice = g->GetDirect3DDevice();
	IDXGISwapChain* pSwapChain = g->GetSwapChain();
	ID3D10RenderTargetView* pRenderTargetView = g->GetRenderTargetView();
	ID3DX10Sprite* spriteHandler = g->GetSpriteHandler();

	float cam_x, cam_y;
	CGame::GetInstance()->GetCamPos(cam_x, cam_y);

	D3DXCOLOR bgColor = DEFAULT_BACKGROUND_COLOR;

	pD3DDevice->ClearRenderTargetView(
		pRenderTargetView,
		bgColor
	);

	spriteHandler->Begin(D3DX10_SPRITE_SORT_TEXTURE);

	FLOAT NewBlendFactor[4] = { 0,0,0,0 };
	pD3DDevice->OMSetBlendState(g->GetAlphaBlending(), NewBlendFactor, 0xffffffff);

	CGame::GetInstance()->GetCurrentScene()->Render();

	spriteHandler->End();
	pSwapChain->Present(0, 0);
}

HWND CreateGameWindow(HINSTANCE hInstance, int nCmdShow, int ScreenWidth, int ScreenHeight)
{
	WNDCLASSEX wc;
	wc.cbSize = sizeof(WNDCLASSEX);

	wc.style = CS_HREDRAW | CS_VREDRAW;
	wc.hInstance = hInstance;

	wc.lpfnWndProc = (WNDPROC)WinProc;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hIcon = (HICON)LoadImage(hInstance, WINDOW_ICON_PATH, IMAGE_ICON, 0, 0, LR_LOADFROMFILE);
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);
	wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
	wc.lpszMenuName = NULL;
	wc.lpszClassName = WINDOW_CLASS_NAME;
	wc.hIconSm = NULL;

	RegisterClassEx(&wc);

	HWND hWnd =
		CreateWindow(
			WINDOW_CLASS_NAME,
			MAIN_WINDOW_TITLE,
			WS_OVERLAPPEDWINDOW, // WS_EX_TOPMOST | WS_VISIBLE | WS_POPUP,
			CW_USEDEFAULT,
			CW_USEDEFAULT,
			ScreenWidth,
			ScreenHeight,
			NULL,
			NULL,
			hInstance,
			NULL);

	if (!hWnd) 
	{
		OutputDebugString(L"[ERROR] CreateWindow failed");
		DWORD ErrCode = GetLastError();
		return FALSE;
	}

	ShowWindow(hWnd, nCmdShow);
	UpdateWindow(hWnd);

	return hWnd;
}

int Run()
{
	MSG msg;
	int done = 0;
	ULONGLONG frameStart = GetTickCount64();
	DWORD tickPerFrame = 1000 / MAX_FRAME_RATE;

	while (!done)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT) done = 1;

			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}

		ULONGLONG now = GetTickCount64();

		// dt: the time between (beginning of last frame) and now
		// this frame: the frame we are about to render
		DWORD dt = (DWORD)(now - frameStart);

		if (dt >= tickPerFrame)
		{
			frameStart = now;

			CGame::GetInstance()->ProcessKeyboard();			
			Update(dt);
			Render();

			CGame::GetInstance()->SwitchScene();
		}
		else
			Sleep(tickPerFrame - dt);	
	}

	return 1;
}

int WINAPI WinMain(
	_In_ HINSTANCE hInstance,
	_In_opt_ HINSTANCE hPrevInstance,
	_In_ LPSTR lpCmdLine,
	_In_ int nCmdShow
) {
	HWND hWnd = CreateGameWindow(hInstance, nCmdShow, SCREEN_WIDTH, SCREEN_HEIGHT);

	SetDebugWindow(hWnd);

	UI_Panel_PlayScene* panel = UI_Panel_PlayScene::GetInstance();
	panel->Initialize();

	LPGAME game = CGame::GetInstance();
	game->Init(hWnd, hInstance);
	game->InitKeyboard();

	




	//IMPORTANT: this is the only place where a hardcoded file name is allowed ! 
	game->Load(L"mario-sample.txt");  
	LoadSave();

	SetWindowPos(hWnd, 0, 0, 0, SCREEN_WIDTH*2, SCREEN_HEIGHT*2, SWP_NOMOVE | SWP_NOOWNERZORDER | SWP_NOZORDER);

	Run();

	return 0;
}